// Unreal speaks a small JSON protocol. The relay translates to the official
// SpacetimeDB client. Each connection signs in as itself, never the operator.
// The one shared reader watches public figures only, avoiding an all-to-all
// fan-out of raw position events. Work and receipts stay on the private link.
import { WebSocketServer, WebSocket } from 'ws'
import { once } from 'node:events'
import { DbConnection } from './generated/index.ts'
const wait=(ms)=>new Promise(resolve=>setTimeout(resolve,ms))
const isKey=(s)=>typeof s==='string'&&s.length<4096&&/^[A-Za-z0-9_.-]+$/.test(s)
const clean=(e)=>typeof e?.message==='string'&&/^[\p{L}0-9 .,!?’'–-]{1,138}$/u.test(e.message)
  ?e.message:'The landing could not confirm that action. Try again.'
function sign(url,world,key,ended){
  return new Promise((resolve,reject)=>{
    let active=true
    const fail=()=>{if(active){active=false;clearTimeout(timer);reject(Error('Unable to sign in to this world.'))}}
    const timer=setTimeout(fail,8000)
    let maker=DbConnection.builder().withUri(url).withDatabaseName(world)
    if(key)maker=maker.withToken(key)
    maker.onConnect((db,_id,token)=>{
      if(!active){db.disconnect();return}
      active=false;clearTimeout(timer);resolve({db,token})
    }).onConnectError(fail).onDisconnect(ended).build()
  })
}
function subscribe(db,queries){
  return new Promise((resolve,reject)=>{
    db.subscriptionBuilder().onApplied(resolve)
      .onError(()=>reject(Error('The landing could not open its register.'))).subscribe(queries)
  })
}
export async function listen({host,port,url,world}){
  const gate=new WebSocketServer({host,port,path:'/play',perMessageDeflate:false,maxPayload:6400,
    verifyClient:({req})=>req.headers['x-veyrsoll-build']==='2'&&req.headers.host===host+':'+port})
  await once(gate,'listening')
  const places=new Map()
  let closing=false
  const {db:board}=await sign(url,world,null,()=>{
    if(!closing){for(const sock of gate.clients)sock.close(1011,'Street unavailable')}
  })
  await subscribe(board,['SELECT * FROM figure'])
  function note(p){
    const book=p.db.db.notebook.iter().next().value
    const shop=p.db.db.company.id.find(1)
    return {book,shop}
  }
  const send=(sock,row)=>{
    if(sock.readyState===WebSocket.OPEN&&sock.bufferedAmount<262144)sock.send(JSON.stringify(row))
  }
  function picture(p,force=false){
    if(!p.entered||!p.db?.isActive)return
    const {book,shop}=note(p)
    if(!book||!shop)return
    const me=board.db.figure.id.find(book.id)
    if(!me)return
    const others=[]
    for(const k of [me.col-2,me.col-1,me.col,me.col+1,me.col+2]){
      for(const it of board.db.figure.byColumn.filter(k)){
        if(it.id===book.id||!it.active)continue
        const distance=(it.x-me.x)**2+(it.y-me.y)**2+(it.z-me.z)**2
        if(distance>1800**2&&it.id!==shop.carrier)continue
        others.push({p:it,distance})
      }
    }
    others.sort((a,b)=>a.distance-b.distance||a.p.id-b.p.id)
    const figures=others.slice(0,32).map(({p})=>[p.id,p.name,p.style,p.x,p.y,p.z,p.yaw,p.motion])
    let wire=JSON.stringify([book.sequence,book.invited,book.right,shop.revision,figures])
    if(p.prev!==wire||force){
      p.prev=wire
      send(p.sock,{t:'state',book,shop,figures,here:[me.x,me.y,me.z,me.yaw]})
    }
  }
  const sendFrames=setInterval(()=>{for(const p of places.values())picture(p)},76)
  const heart=setInterval(()=>{
    for(const sock of gate.clients){
      if(sock.up===false){sock.terminate();continue}
      sock.up=false
      sock.ping()
    }
  },16000)
  gate.on('connection',sock=>{
    const p={sock,queue:Promise.resolve(),waiting:0,entered:false,closed:false,last:0}
    const timer=setTimeout(()=>{if(!p.entered)sock.close(1008,'Sign in first')},11600)
    sock.on('pong',()=>{sock.up=true})
    sock.on('error',()=>sock.terminate())
    sock.on('close',()=>{
      p.closed=true;clearTimeout(timer)
      if(places.get(p.id)===p)places.delete(p.id)
      if(p.db)p.db.disconnect()
    })
    async function accept(m){
      if(p.closed)return
      if(!p.entered){
        if(m.t!=='login'||!Number.isInteger(m.role)||m.role<0||m.role>2||
           (m.key!==''&&!isKey(m.key))){sock.close(1008,'Invalid journey');return}
        const {db,token}=await sign(url,world,m.key,()=>{if(!p.closed)sock.close(1011,'Rejoin the walk')})
        p.db=db
        if(p.closed){db.disconnect();return}
        await db.reducers.enter({role:m.role})
        await subscribe(db,['SELECT * FROM notebook','SELECT * FROM company'])
        const {book}=note(p)
        p.id=book.id
        const old=places.get(book.id)
        if(old)old.sock.close(1000,'Signed in elsewhere')
        if(p.closed)return
        p.entered=true
        places.set(p.id,p)
        clearTimeout(timer)
        send(sock,{t:'signed',key:token,world})
        picture(p,true)
        return
      }
      if(m.t==='walk'){
        if(![m.x,m.y,m.z,m.yaw].every(Number.isFinite))throw Error('Choose a point on the walk.')
        await p.db.reducers.walk({x:m.x,y:m.y,z:m.z,yaw:m.yaw})
      }else if(m.t==='act'){
        if(!/^[a-z]{2,18}$/.test(m.kind)||![m.value,m.serial,m.seen].every(x=>Number.isInteger(x)&&x>=0&&x<=4294967295))
          throw Error('Choose a valid action.')
        await p.db.reducers.act({kind:m.kind,value:m.value,seen:m.seen,serial:m.serial})
        picture(p,true)
        send(sock,{t:'receipt',serial:m.serial})
      }else if(m.t==='read')picture(p,true)
      else sock.close(1008,'Unknown request')
    }
    sock.on('message',(data,binary)=>{
      if(binary||p.waiting>14){sock.close(1008,'Slow down');return}
      let m
      try{m=JSON.parse(data.toString())}catch{sock.close(1008,'Incomplete letter');return}
      if(!m||typeof m.t!=='string'){sock.close(1008,'Invalid letter');return}
      p.waiting++
      p.queue=p.queue.then(()=>accept(m)).catch(e=>{
        if(!p.entered){sock.close(1008,'Sign in declined');return}
        const pos=board.db.figure.id.find(p.id)
        send(sock,{t:'refused',op:m.t,note:clean(e),here:pos?[pos.x,pos.y,pos.z,pos.yaw]:[]})
        picture(p,true)
      }).finally(()=>p.waiting--)
    })
  })
  return async()=>{
    closing=true;clearInterval(sendFrames);clearInterval(heart)
    for(const sock of gate.clients)sock.close(1001,'End of visit')
    gate.close()
    await wait(210)
    for(const sock of gate.clients)sock.terminate()
    board.disconnect()
  }
}
