export type Point={x:number;y:number;z:number}
export const pads=[[305,410],[2350,694],[2962,694],[2550,-1418]] as const
export function named(id:number){
  const first=['Nezivre','Sairvek','Olqeth','Lhuvyn','Nassari','Orisev','Eklani','Zhurett','Voqel','Thelovi','Khosra','Ulmiye']
  const last=['Vholl','Rhazil','Eshqet','Choirez','Shirr','Yzro','Irskev','Arssio','Nhozel','Kuliq','Veht','Axran','Yehrev']
  return first[id%first.length]+' '+last[(id-1)%last.length]+(id>156?' · '+id:'')
}
export function inHouse(p:Point,site:number,reach=0){
  if(site<0||site>=3)return false
  const [x,y]=pads[site]
  return Math.abs(p.x-x)<287+reach&&p.y-y> -10-reach&&p.y-y<628+reach&&p.z>-12&&p.z<827+reach
}
export function onMat(p:Point,site:number){
  if(site<0||site>=3)return false
  const [x,y]=pads[site]
  return Math.abs(p.x-x)<252&&p.y<y-44&&p.y>y-347&&p.z<124
}
function clear(p:Point,site:number){
  if(p.x< -666||p.x>3553||Math.abs(p.y)>1521||p.z<74||p.z>501)return false
  if(p.x>1298&&p.x<2017&&Math.abs(p.y)>237)return false
  if(p.x<1300&&p.y< -367)return false
  if(p.x<1300&&p.y>371&&(p.x<14||p.x>596)&&p.y<977)return false
  if(p.x>2017&&p.x<3318&&p.y< -903)return false
  if(Math.abs(p.x-3070)<238&&Math.abs(p.y+601)<238)return false
  if(Math.abs(p.x-3432)<105&&Math.abs(p.y-801)<105)return false
  if(!inHouse(p,site,27))return p.z<=190
  const [a,b]=pads[site],x=p.x-a,y=p.y-b
  if(Math.abs(x)>255&&Math.abs(x)<304&&y>=0&&y<=620)return false
  if((Math.abs(y)<24&&Math.abs(x)>59)||(Math.abs(y-620)<24&&Math.abs(x+22)>59))return false
  if(p.z>226&&(y<20||y>600))return false
  if(x<124&&p.z>189&&p.z<329)return false
  if(x>138&&y>90&&y<522){
    const floor=89+276*Math.min(1,Math.max(0,(y-107)/392))
    if(p.z<floor-65||p.z>floor+124)return false
  }
  return true
}
export function legalStep(a:Point,b:Point&{yaw:number},site:number){
  if(![b.x,b.y,b.z,b.yaw].every(Number.isFinite)||Math.abs(b.yaw)>361)return false
  const steps=Math.ceil(Math.hypot(a.x-b.x,a.y-b.y,a.z-b.z)/13)
  for(let i=1;i<steps;i++){
    const u=i/steps
    if(!clear({x:a.x+(b.x-a.x)*u,y:a.y+(b.y-a.y)*u,z:a.z+(b.z-a.z)*u},site))return false
  }
  return clear(b,site)
}
