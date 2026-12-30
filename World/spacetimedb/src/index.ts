import { schema, table, t, SenderError, type ReducerCtx, type InferSchema } from 'spacetimedb/server'
import { pads, legalStep, inHouse, onMat, named, type Point } from './street'

// One canonical row for the building, even while it is in somebody's hands.
// Public rows never contain identities, bearer tokens or a guest's diary.
const db = schema({
  company: table({public:true}, {
    id:t.u8().primaryKey(), revision:t.u32(), site:t.u8(), finish:t.u8(), carrier:t.u32(),
    trips:t.u32(), order:t.u8(), trading:t.bool(), building:t.string(), title:t.string(),
    resident:t.string(), job:t.string(), survey:t.u8(), fitting:t.u8(), aftercare:t.u8(),
    revenue:t.u32(), escrow:t.u32(), serviceDue:t.u32(), allocated:t.u32(),
  }),
  duty: table({}, {
    id:t.u8().primaryKey(), permit:t.u32(), by:t.f64(), surveyor:t.u32(), hold:t.f64(),
    fitter:t.u32(), check:t.u32(), due:t.f64(), checker:t.u32(), lastCarrier:t.u32(),
    closed:t.u8(), inTrust:t.bool(), fitterUntil:t.f64(),
  }),
  diary: table({}, {
    guest:t.identity().primaryKey(), id:t.u32().unique().autoInc(), session:t.string(),
    role:t.u8(), work:t.u32(), money:t.u32(), visit:t.u32(), marks:t.u8(), ending:t.u8(),
    sequence:t.u32(), latest:t.string(), way:t.u8(), showed:t.u32(),
    home:t.u8(), account:t.string(), guestOf:t.u32(), survey:t.u8(), stamp:t.u32(),
  }),
  figure: table({
    public:true,indexes:[{accessor:'byColumn',algorithm:'btree',columns:['col']}],
  },{
    id:t.u32().primaryKey(), name:t.string(), style:t.u8(), x:t.f32(), y:t.f32(), z:t.f32(),
    yaw:t.f32(), col:t.i32(), active:t.bool(), at:t.f64(), carrying:t.bool(), motion:t.u8(),
  }),
  journey:table({},{
    guest:t.identity().primaryKey(), home:t.f64(), split:t.f64(), side:t.i8(), pulse:t.f64(),
    recent:t.f64(), distance:t.f64(), settled:t.f64(),
  }),
  appointment:table({},{
    host:t.u32().primaryKey(), visitor:t.u32(), made:t.f64(),
  }),
})
export default db
type Ctx = ReducerCtx<InferSchema<typeof db>>
const seconds=(c: Ctx)=>Number(c.timestamp.microsSinceUnixEpoch)/1e6
const socket=(c: Ctx)=>c.connectionId?.toHexString()??''
function insist(ok:unknown,note:string): asserts ok {if(!ok)throw new SenderError(note)}
const business=(c:Ctx)=>c.db.company.id.find(1)!
const policy=(c:Ctx)=>c.db.duty.id.find(1)!
const district=(x:number)=>Math.floor((x+700)/900)
const keeper=0
export const firstNight=db.init(c=>{
  c.db.company.insert({id:1,revision:1,site:0,finish:0,carrier:0,trips:0,order:0,trading:true,
    building:"Qassurek",title:"Yssavet",resident:"Yssavet",job:"Q1",survey:0,fitting:0,aftercare:0,
    revenue:0,escrow:9,serviceDue:5,allocated:14})
  c.db.duty.insert({id:1,permit:0,by:0,surveyor:0,hold:0,fitter:0,check:0,due:0,checker:0,
    lastCarrier:0,closed:0,inTrust:false,fitterUntil:0})
})
function member(c:Ctx){
  const row=c.db.diary.guest.find(c.sender)
  insist(row&&row.session&&row.session===socket(c),'This journey is open in another window.')
  return row
}
function sight(c:Ctx){
  const me=member(c)
  const actor=c.db.figure.id.find(me.id)
  insist(actor&&actor.active,'Step onto Dhorvess Walk first.')
  return {me,actor}
}
function visitor(c:Ctx,site:number,except=0){
  // Three columns cover the whole parcel, including the back door and eaves.
  const k=district(pads[site][0])
  for(const col of [k-1,k,k+1])for(const actor of c.db.figure.byColumn.filter(col))
    if(actor.id!==except&&actor.active&&inHouse(actor,site,35))return true
  return false
}
function announce(c:Ctx,row:ReturnType<typeof business>){
  row.revision++
  insist(row.escrow+row.revenue===9,'The customer and the seller must balance.')
  insist(row.trading===(!row.carrier&&row.site<3),'There can only be one counter.')
  c.db.company.id.update(row)
}
export const enter=db.reducer({role:t.u8()},(c,{role})=>{
  insist(socket(c)&&role<3,'Choose a travelling trade.')
  const old=c.db.diary.guest.find(c.sender)
  const today=seconds(c)
  const me=old??c.db.diary.insert({guest:c.sender,id:0,session:socket(c),role,work:0,money:0,
    visit:0,marks:0,ending:0,sequence:0,latest:'Welcome to the public landing.',way:0,showed:0,
    home:0,account:'',guestOf:0,survey:0,stamp:0})
  me.session=socket(c)
  me.visit++
  me.account=named(me.id)
  c.db.diary.guest.update(me)
  const prior=c.db.figure.id.find(me.id)
  const shop=business(c)
  const back=prior&&prior.active
  const origin={x:-277,y:(me.id%3-1)*72,z:89,yaw:0}
  const spot=back?prior:origin
  const p={id:me.id,name:me.account,style:me.role,x:spot.x,y:spot.y,z:spot.z,yaw:spot.yaw,
    active:true,at:today,col:district(spot.x),carrying:shop.carrier===me.id,motion:0}
  if(prior)c.db.figure.id.update(p)
  else c.db.figure.insert(p)
  const clock=c.db.journey.guest.find(c.sender)
  const watch={guest:c.sender,home:today,split:0,side:0,pulse:today,recent:today,distance:0,settled:0}
  if(!clock)c.db.journey.insert(watch)
  else c.db.journey.guest.update(watch)
})
function safeSite(c:Ctx,origin:number,closed:number){
  for(const candidate of [origin,0])if(!(closed&(1<<candidate))&&!visitor(c,candidate))return candidate
  return 3
}
export const depart=db.clientDisconnected(c=>{
  const me=c.db.diary.guest.find(c.sender)
  if(!me||me.session!==socket(c))return
  c.db.figure.id.delete(me.id)
  c.db.appointment.host.delete(me.id)
  me.session=''
  const shop=business(c),rights=policy(c)
  if(shop.carrier===me.id){
    // A lost carrier can't strand a villager or open a duplicate service.
    shop.site=safeSite(c,shop.site,rights.closed)
    rights.inTrust=shop.site===3
    rights.permit=0
    shop.carrier=keeper
    shop.trading=!rights.inTrust
    me.work&=~4
    me.latest=rights.inTrust?'Yssavet and the order are safe with the keeper.':'The Maskhouse returned safely to its reserved site.'
    c.db.duty.id.update(rights)
    announce(c,shop)
  }
  c.db.diary.guest.update(me)
})
export const walk=db.reducer({x:t.f32(),y:t.f32(),z:t.f32(),yaw:t.f32()},(c,pos)=>{
  const {actor}=sight(c),shop=business(c)
  const t=seconds(c), life=c.db.journey.guest.find(c.sender)!
  const dt=Math.min(.82,Math.max(0,t-life.pulse))
  const dist=Math.hypot(pos.x-actor.x,pos.y-actor.y)
  const budget=Math.min(531,life.distance+dt*655)
  insist(dist<=budget+27&&Math.abs(pos.z-actor.z)<=dt*680+55,'Walk to the next point.')
  insist(legalStep(actor,pos,shop.trading?shop.site:-1),'That way is closed. Take the public footbridge.')
  life.pulse=t
  life.distance=Math.max(-27,budget-dist)
  c.db.journey.guest.update(life)
  c.db.figure.id.update({...actor,...pos,at:t,col:district(pos.x),motion:dist>4?1:0})
})

// The private view projects only the requesting traveller's receipts.
// A grant is a separate, revocable right. Even a paid survey never implies it.
const notes=t.row('PersonalPage',{id:t.u32().primaryKey(),work:t.u32(),money:t.u32(),visit:t.u32(),
  marks:t.u8(),ending:t.u8(),sequence:t.u32(),latest:t.string(),way:t.u8(),showed:t.u32(),
  survey:t.u8(),stamp:t.u32(),name:t.string(),right:t.bool(),role:t.u8(),invited:t.u32()})
export const notebook=db.view({name:'notebook',public:true},t.array(notes),ctx=>{
  const row=ctx.db.diary.guest.find(ctx.sender)
  if(!row)return []
  const grant=ctx.db.duty.id.find(1)
  const {id,work,money,visit,marks,ending,sequence,latest,way,showed,survey,stamp,role,guestOf}=row
  return [{id,work,money,visit,marks,ending,sequence,latest,way,showed,survey,stamp,
    name:row.account,right:grant?.permit===id,role,invited:guestOf}]
})
const dist=(p:Point,x:number,y:number)=>Math.hypot(p.x-x,p.y-y)
const near=(p:Point,x:number,y:number,r:number)=>dist(p,x,y)<r&&p.z<145
export const act=db.reducer({kind:t.string(),value:t.u32(),seen:t.u32(),serial:t.u32()},(c,{kind,value,seen,serial})=>{
  const {actor,me}=sight(c)
  // A client reconnects to a receipt and sequence, never a second payout.
  if(serial===me.sequence&&serial!==0)return
  insist(serial===me.sequence+1,'Reopen the book before continuing.')
  const at=seconds(c), h=business(c), d=policy(c), clock=c.db.journey.guest.find(c.sender)!
  const [x,y]=pads[h.site], id=me.id
  const service=h.trading&&inHouse(actor,h.site)
  const bench=service&&Math.hypot(actor.x-x+56,actor.y-y-246,actor.z-365)<186
  const counter=service&&actor.z<172&&dist(actor,x-154,y+187)<158
  const threshold=actor.y<y-48&&actor.y>y-538&&Math.abs(actor.x-x)<274&&actor.z<149
  const landing=near(actor,1086,117,243)
  const surveyDesk=near(actor,2221,248,197)
  const stamp=()=>insist(seen===h.revision,'The public address changed. Check the new mark.')
  let line='',dirty=false,rights=false
  function tip(note:string){line=note}
  switch(kind){
    case 'look':
      insist(bench||counter||(h.trading&&threshold),'Visit the occupied shop.')
      me.work|=1
      tip('Find the moth plate upstairs. The door opens as you approach.')
      break
    case 'examine':
      stamp()
      insist(bench,'Come upstairs to the brass lamp.')
      me.work|=3
      me.stamp=h.trips
      if(h.trips)me.work|=8
      tip(h.trips?'Same crack. No curl in the glaze. Take it downstairs.':
        'Yssavet asks you to move her bench before the damp curls the glaze.')
      break
    case 'grant':
      stamp()
      insist(bench&&(me.work&2),'Look at the plate before promising to move a whole shop.')
      insist(!d.permit||d.by<=at||d.permit===id,'Yssavet has already named a carrier. Try the approach survey.')
      d.permit=id;d.by=at+600;me.work|=4;rights=true
      tip('Yssavet keeps the title. Step outside and face the front sign to lift.')
      break
    case 'lift':
      stamp()
      insist(threshold&&h.trading,'Lift from outside the front door.')
      insist(d.permit===id&&d.by>at,'Only Yssavet’s current carrier can lift the house.')
      insist(!visitor(c,h.site,id),'Wait for the last visitor to step outside.')
      h.carrier=id;h.trading=false;d.lastCarrier=id
      c.db.figure.id.update({...actor,carrying:true})
      dirty=rights=true
      tip('The lamp is still lit. Walk across to a marked garden.')
      break
    case 'place':
      stamp()
      insist(h.carrier===id&&actor.carrying,'The shop is not in your hands.')
      insist(value<=2&&onMat(actor,value),'Leave the public path clear. The shop is still in your hands.')
      insist(!(d.closed&(1<<value)),'That reservation expired. Return to the origin or the other approved site.')
      insist(!visitor(c,value,id),'Wait. Someone is standing in the footprint.')
      if(h.site!==value){
        h.trips++
        me.work&=~8
        if(h.trips===1){h.aftercare=1;h.serviceDue++;h.allocated++}
      }
      h.site=value;h.carrier=0;h.trading=true;d.by=at+600
      c.db.figure.id.update({...actor,carrying:false})
      d.inTrust=false;dirty=rights=true
      tip('Qassurek is open. Check the faceplate upstairs.')
      break
    case 'finish':
      stamp()
      insist(h.trips&&h.trading&&threshold&&d.permit===id&&d.by>at,'Change the finish at the settled sign with a current grant.')
      insist(value<=1&&h.finish!==value,'That is the current finish.')
      h.finish=value;dirty=true
      tip(value?'Watercolor on the eaves. Same rooms inside.':'Snow gathers on the timber again.')
      break
    case 'accept':
      stamp()
      insist(counter&&!!h.trips&&(me.work&8)&&me.stamp===h.trips,'Inspect the work at its present address first.')
      insist(!h.order&&h.escrow===9,'The customer already settled this fitting.')
      h.order=1;h.escrow=0;h.revenue+=9;dirty=true
      tip('Nine coin to Yssavet. She folds the receipt into a moth.')
      break
    case 'survey':
      insist(landing||surveyDesk,'Visit the west landing post or the surveyor.')
      insist(!h.survey&&(!d.surveyor||d.surveyor===id||d.hold<at),'This survey has a checker. Try a different job.')
      d.surveyor=id;d.hold=at+720;rights=true;me.work|=16
      tip('Borrow the turning gauge. Check each gold plot before returning to Silevra.')
      break
    case 'measure':
      insist(!h.survey&&d.surveyor===id&&d.hold>at,'Borrow the approach gauge first.')
      insist((value===1||value===2)&&onMat(actor,value),'Stand at the front of the marked garden.')
      me.survey|=1<<(value-1)
      tip(value===1?'The lower turn fits a person, not a loaded cart.':'The upper turn needs a tread under the outer wheel.')
      break
    case 'submit':
      insist(surveyDesk&&me.survey===3&&d.surveyor===id&&d.hold>at,'Silevra needs both readings at the landing.')
      insist(!h.survey&&h.serviceDue>=3,'That survey was already paid.')
      h.survey=1;h.serviceDue-=3;me.work|=32;me.money+=3;dirty=true
      tip('Silevra checked both turns. Three coin for your survey.')
      break
    case 'promise':
      insist(bench&&d.fitter!==id&&!h.fitting&&(!d.fitter||d.fitterUntil<at),'Yssavet offers one tread contract at the bench.')
      d.fitter=id;d.fitterUntil=at+720;me.work|=64;rights=true
      tip('Two coins after the steward sees a cart clear the upper turn.')
      break
    case 'tread':
      stamp()
      insist(d.fitter===id&&d.fitterUntil>at&&h.survey===1&&!h.fitting&&h.site===2&&h.trading&&onMat(actor,2),
        'The tread needs a clear upper plot, a checked survey and a fitting reservation.')
      h.fitting=1;dirty=true
      tip('Set the gauge at the far wheel and bring the load up to the door.')
      break
    case 'load':
      stamp()
      insist(h.trading&&h.trips&&onMat(actor,h.site),'Bring the cart to the new door.')
      if(value===2){
        insist(h.fitting===1&&h.site===2&&d.fitter===id&&h.serviceDue>=2,'The tread has to meet the upper door.')
        h.fitting=2;h.serviceDue-=2;me.money+=2;me.work|=128
        tip('The steward clears the tread. Two coins paid.')
      }else{
        insist(h.aftercare===1&&h.serviceDue>=1&&d.check===id&&d.due>=at,'No outstanding entrance inspection for you.')
        h.aftercare=2;h.serviceDue--;me.money++;me.work|=512
        tip('The marker now shows the working entrance. One coin paid.')
      }
      dirty=true
      break
    case 'aftercare':
      insist(h.trading&&h.aftercare===1&&(landing||surveyDesk)&&(!d.check||d.due<at),
        'That inspection is taken. See what else the public landing offers.')
      d.check=id;d.due=at+480;me.work|=256;rights=true
      tip('Walk the handcart from the landing to the newly settled door.')
      break
    case 'invite':{
      const visitor=c.db.diary.id.find(value)
      insist(landing&&visitor&&visitor.id!==id&&visitor.session,'Invite a present guest from the public bridgehead.')
      const prior=c.db.appointment.host.find(id)
      const invite={host:id,visitor:value,made:at}
      if(prior)c.db.appointment.host.update(invite)
      else c.db.appointment.insert(invite)
      c.db.diary.guest.update({...visitor,guestOf:id})
      tip('Invitation sent for the west landing. Work stays optional.')
      break
    }
    case 'meet':{
      const card=c.db.appointment.host.find(me.guestOf)
      if(card&&card.visitor===id&&at-card.made<300){
        me.way=1
        tip('Meet at the public west landing. It is open.')
        c.db.appointment.host.delete(card.host)
      }else{me.way=0;tip('Your host has left. The public bridge is still open.')}
      me.guestOf=0
      break
    }
    case 'fare':
      insist(near(actor,255,-151,264)&&!(me.marks&1),'Use the red press on the winter bank.')
      me.marks|=1
      tip('Two fares. The second bears your name and yesterday’s date.')
      break
    case 'listen':
      insist(near(actor,1656,0,465)&&actor.x>1250&&actor.x<2070&&(me.marks&1),'Bring both tickets to the bridge.')
      me.marks|=2
      tip('Your footsteps are following. Call your shadow with R.')
      break
    case 'split':
      insist((me.marks&2)&&!(me.marks&4),'Hear the second set of footsteps first.')
      clock.side=near(actor,3235,205,97)?1:near(actor,3235,-205,97)?-1:0
      clock.split=at
      tip(clock.side?'Run to the opposite ring.':'Your shadow retraces the last five seconds.')
      break
    case 'pair':
      insist(clock.side!==0&&at-clock.split<3.21&&at-clock.split>.43&&near(actor,3235,-205*clock.side,104),
        'Leave your shadow on one brass ring and run to the other.')
      me.marks|=4
      tip('The conductor counts two passengers.')
      break
    case 'ride':
      insist(me.marks===7&&!me.ending&&(value===1||value===2)&&near(actor,3235,0,473),
        'Only one passenger can take this train.')
      me.ending=value
      tip(value===1?'Your shadow boards.':'A thousand windows open beneath the rails.')
      break
    default:throw new SenderError('No such work at this address.')
  }
  if(dirty)announce(c,h)
  if(rights)c.db.duty.id.update(d)
  me.sequence=serial
  me.latest=line
  c.db.diary.guest.update(me)
  c.db.journey.guest.update(clock)
})
