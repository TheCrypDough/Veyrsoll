// Two simultaneous clients use the same wire and authoritative reducers as
// the Unreal game. Run only on a fresh, isolated lab module. No player saves.
import assert from 'node:assert/strict'
import { setTimeout as wait } from 'node:timers/promises'
import WebSocket from 'ws'

const seats=[]
async function until(test,msg,limit=3500){
  const start=Date.now()
  while(!test()){
    assert(Date.now()-start<limit,msg)
    await wait(16)
  }
}
async function seat(role=0,key=''){
  const ws=new WebSocket('ws://127.0.0.1:3757/play',{headers:{'x-veyrsoll-build':'2'}})
  const p={ws,id:0,role,key,errors:[],posts:[],send:o=>ws.send(JSON.stringify(o))}
  seats.push(p)
  ws.on('open',()=>p.send({t:'login',key,role}))
  ws.on('message',bytes=>{
    const msg=JSON.parse(bytes)
    if(msg.t==='signed'){
      assert(msg.world.startsWith('veyrsoll-test-'),'No personal world')
      p.key=msg.key
    }
    if(msg.t==='state'){
      p.page=msg.book;p.shop=msg.shop;p.near=msg.figures
      if(!p.id){p.id=msg.book.id;p.position=msg.here.slice(0,3)}
      p.here=msg.here
    }
    if(msg.t==='refused')p.errors.push(msg)
    if(msg.t==='receipt')p.posts.push(msg.serial)
  })
  ws.on('error',()=>p.errors.push({note:'closed'}))
  await until(()=>p.id,'Connection timed out',7500)
  p.quit=async()=>{ws.close();await until(()=>ws.readyState===WebSocket.CLOSED,'Socket did not close')}
  p.act=async(kind,value=0,reason=null,extra={})=>{
    const n=p.page.sequence+1
    assert(!p.errors.length,JSON.stringify(p.errors))
    p.posts.length=0
    p.send({t:'act',kind,value,seen:p.shop.revision,serial:n,...extra})
    await until(()=>p.posts.length||p.errors.length,kind+' no acknowledgement')
    if(reason){
      assert(p.errors.length,kind+' was unexpectedly accepted')
      assert.match(p.errors.shift().note,reason)
    }else{
      assert(!p.errors.length,kind+' '+JSON.stringify(p.errors))
      assert.equal(p.posts[0],extra.serial??n)
      assert.equal(p.page.sequence,extra.serial??n)
    }
  }
  p.go=async(x,y,z=89)=>{
    const [a,b,c]=p.position
    const d=Math.hypot(x-a,y-b,z-c)
    const n=Math.max(1,Math.ceil(d/67))
    for(let i=1;i<=n;i++){
      await wait(Math.ceil(d/n/.551)+6)
      const q={x:a+(x-a)*i/n,y:b+(y-b)*i/n,z:c+(z-c)*i/n}
      p.send({t:'walk',...q,yaw:0})
      if(p.errors.length)throw Error('Movement refused at '+[Math.round(q.x),Math.round(q.y),Math.round(q.z)]+': '+p.errors[0].note)
    }
    p.position=[x,y,z]
    await wait(28)
    p.send({t:'read'})
    await until(()=>p.errors.length||Math.hypot(p.here[0]-x,p.here[1]-y,p.here[2]-z)<1,'Position not committed '+[x,y,z])
    assert(!p.errors.length,JSON.stringify(p.errors))
  }
  return p
}
const pads=[[305,410],[2350,694],[2962,694]]
async function stairs(p,site,up=true){
  const [x,y]=pads[site]
  const path=[[0,-154,89],[0,72,89],[201,72,89],[201,108,89],[201,500,365],[201,553,365],[-58,553,365],[-58,354,365]]
  for(const [u,v,w] of (up?path:path.reverse()))await p.go(x+u,y+v,w)
}
function shared(a,b,home,carried,paid=0){
  assert.deepEqual(a.shop,b.shop)
  const h=a.shop
  assert.deepEqual([h.building,h.title,h.resident,h.job],['Qassurek','Yssavet','Yssavet','Q1'])
  assert.deepEqual([h.site,h.carrier,h.trading,h.revenue,h.escrow],[home,carried,!carried,paid,9-paid])
  assert(a.id!==b.id)
}
async function both(a,b,where,carrier=0,paid=0){
  await until(()=>a.shop.revision===b.shop.revision,'Monitors disagree on revision')
  shared(a,b,where,carrier,paid)
}
async function prove(){
  let a=await seat(0),b=await seat(1)
  assert(a.key&&b.key&&a.key!==b.key)
  assert.equal(a.shop.trips,0,'Use a fresh isolated test realm')
  await until(()=>a.near.some(p=>p[0]===b.id)&&b.near.some(p=>p[0]===a.id),'Cannot see the other traveller')
  shared(a,b,0,0)
  await a.act('examine',0,/upstairs/)
  await Promise.all([a.go(1070,115),b.go(1040,133)])
  await a.act('invite',b.id)
  await until(()=>b.page.invited===a.id,'No appointment')
  await b.act('meet')
  assert.equal(b.page.work,0)
  await b.act('survey')
  await a.act('survey',0,/checker/)
  await Promise.all([a.go(305,215),b.go(305,216)])
  await Promise.all([stairs(a,0),stairs(b,0)])
  await a.act('examine');await b.act('examine')
  await a.act('promise')
  await a.act('grant')
  await b.act('grant',0,/already named/)
  await stairs(a,0,false)
  await a.act('lift',0,/last visitor/)
  await stairs(b,0,false)
  await b.act('lift',0,/carrier/)
  await a.act('lift')
  await both(a,b,0,a.id)
  console.log('PASS distinct accounts, voluntary meeting, exclusive rights, occupied visitor and shared carry')
  await Promise.all([a.go(1080,0),b.go(1080,57)])
  await Promise.all([a.go(1660,0),b.go(2221,67)])
  await a.act('place',2,/public path/)
  await b.go(2350,460);await b.act('measure',1)
  await b.go(2962,460);await b.act('measure',2)
  await b.go(2221,243);await b.act('submit')
  const n=b.page.sequence
  await b.act('submit',0,null,{serial:n})
  assert.equal(b.page.money,3)
  const prev=b
  await b.quit();b=await seat(1,prev.key)
  assert.equal(b.page.sequence,n);assert.equal(b.page.money,3)
  assert.equal(b.id,prev.id);assert.equal(a.page.money,0)
  await both(a,b,0,a.id)
  await b.act('submit',0,/readings|paid/)
  await a.go(2350,10);await a.go(2962,455)
  await a.act('place',2,/address changed/,{seen:1})
  await a.act('place',2)
  await both(a,b,2)
  const trip=a.shop.trips
  await a.act('place',2,/hands/)
  await a.act('finish',1)
  await a.act('tread')
  await a.act('load',2)
  await a.act('load',2,/upper door/)
  assert.equal(a.page.money,2)
  await stairs(a,2)
  await a.act('examine')
  await stairs(a,2,false)
  await a.go(2962,973);await a.go(2808,976)
  await a.act('accept')
  await a.act('accept',0,/settled/)
  await both(a,b,2,0,9)
  assert.equal(a.shop.trips,trip);assert.equal(a.shop.finish,1)
  assert.equal(a.shop.allocated,15)
  assert.equal(a.shop.serviceDue,1)
  assert.equal(!!(b.page.work&4),false)
  await b.go(1085,114);await b.act('aftercare')
  await b.go(2221,104);await b.go(2962,480);await b.act('load',1)
  assert.equal(b.page.money,4)
  assert.equal(a.shop.revenue+b.page.money+a.page.money,15)
  console.log('PASS blocked path, private survey receipt after reconnect, stale placement, one job, 9+3+2+1 settlement')
  await a.go(2962,978);await a.go(2962,493)
  await a.act('lift')
  await both(a,b,2,a.id,9)
  const old=a
  await a.quit()
  await until(()=>b.shop.trading,'Unsettled shop after carrier dropped')
  a=await seat(0,old.key)
  await both(a,b,2,0,9)
  assert.equal(a.page.right,false);assert.equal(a.page.money,2)
  assert.equal(a.shop.trips,trip)
  await a.go(1040,50);await a.go(2322,99);await a.go(2962,461)
  await stairs(a,2);await a.act('grant');await stairs(a,2,false)
  await a.act('lift')
  await a.go(2250,3);await a.go(1010,54);await a.go(305,172)
  await a.act('place',0)
  await both(a,b,0,0,9)
  assert.equal(b.shop.finish,1)
  assert.equal(b.shop.trips,trip+1)
  console.log('PASS disconnect during transit, protected return, reverse move in alternate finish')
}
try{await prove()}finally{for(const p of seats)p.ws.close()}
