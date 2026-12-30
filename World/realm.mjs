// Local operator for a single native realm. Uses the installed, pinned
// SpacetimeDB release. Private keys and CLI state are outside the repository.
import { createHash, generateKeyPairSync } from 'node:crypto'
import { spawn, execFileSync } from 'node:child_process'
import { createReadStream, existsSync, mkdirSync, writeFileSync, readFileSync, openSync, closeSync, unlinkSync } from 'node:fs'
import { join, resolve } from 'node:path'
import { setTimeout as delay } from 'node:timers/promises'
import { once } from 'node:events'
import { createServer } from 'node:net'
import assert from 'node:assert/strict'
process.chdir(import.meta.dirname)
const mode=process.argv[2]||'serve'
const lab=process.argv.find(x=>x.startsWith('--lab='))?.split('=')[1]
assert(!lab||/^[a-z0-9-]{1,28}$/.test(lab))
const state=resolve('../Saved',lab?'RealmLab':'NativeWorld')
const bin=resolve(process.env.VEYRSOLL_DB_BIN||join(state,'bin'))
const dbPort=lab?3755:3752,port=lab?3757:3754
const host='127.0.0.1'
const url='http://'+host+':'+dbPort
const world=lab?'veyrsoll-test-'+lab:'veyrsoll-irvaskel'
const file=(name)=>join(state,name)
mkdirSync(state,{recursive:true})
const cli=join(bin,'spacetimedb-cli.exe'),server=join(bin,'spacetimedb-standalone.exe')
async function verify(path,digest){
  assert(existsSync(path),'Set VEYRSOLL_DB_BIN to the folder containing both SpacetimeDB 2.18.0 executables.')
  const hash=createHash('sha256')
  for await(const chunk of createReadStream(path))hash.update(chunk)
  assert.equal(hash.digest('hex'),digest,'Use the official Windows x64 SpacetimeDB v2.18.0 release.')
}
await verify(cli,'95810f487a53189492d5fe54c2392f354566f8f584da8a9e52a501c142741682')
await verify(server,'4fccc44ac3a1f0d31dfb86fc7c9fcb14033e4986cafa305547312ffee3fc80f0')
function run(...args){
  execFileSync(cli,['--root-dir',state,...args,'-y','--no-config'],{windowsHide:true,stdio:'inherit'})
}
function bindings(){
  run('generate','--lang','typescript','--import-extension','ts','--module-path','spacetimedb','--out-dir','generated')
}
if(mode==='prepare'){bindings();process.exit(0)}
assert.equal(mode,'serve')
for(const p of [port,dbPort]){
  const socket=createServer()
  socket.listen(p,host)
  await once(socket,'listening')
  await new Promise(resolve=>socket.close(resolve))
}
if(!existsSync(file('private.pem'))&&!existsSync(file('public.pem'))){
  const pair=generateKeyPairSync('ec',{namedCurve:'prime256v1'})
  writeFileSync(file('private.pem'),pair.privateKey.export({format:'pem',type:'pkcs8'}),{flag:'wx',mode:0o600})
  writeFileSync(file('public.pem'),pair.publicKey.export({format:'pem',type:'spki'}),{flag:'wx',mode:0o600})
}
assert(existsSync(file('private.pem'))&&existsSync(file('public.pem')),'The local identity pair is incomplete.')
const log=openSync(file('operator.log'),'w')
const db=spawn(server,['start','--non-interactive','-l',host+':'+dbPort,'--data-dir',file('store'),
  '--page_pool_max_size','201326592','--jwt-priv-key-path',file('private.pem'),'--jwt-pub-key-path',file('public.pem')],
  {windowsHide:true,stdio:['ignore',log,log]})
closeSync(log)
let stopping=false,stopRelay
async function end(){
  if(stopping)return
  stopping=true
  if(stopRelay)await stopRelay()
  if(db.exitCode===null&&!db.signalCode)db.kill()
}
process.on('exit',()=>{if(db.exitCode===null&&!db.signalCode)db.kill()})
process.on('SIGINT',end)
process.on('SIGTERM',end)
try{
  let ready=false
  for(let i=0;i<90&&db.exitCode===null;i++){
    try{ready=(await fetch(url+'/v1/ping',{signal:AbortSignal.timeout(950)})).ok}catch{}
    if(ready)break
    await delay(231)
  }
  assert(ready&&db.exitCode===null,'SpacetimeDB could not start. Check operator.log.')
  const stamp=createHash('sha256')
  for(const path of ['spacetimedb/src/index.ts','spacetimedb/src/street.ts','package-lock.json'])
    stamp.update(readFileSync(path))
  const mark=file(world+'.digest'),digest=stamp.digest('hex')
  if(!existsSync(mark)||readFileSync(mark,'utf8')!==digest){
    bindings()
    run('publish',world,'--module-path','spacetimedb','-s',url,'--delete-data=never')
    writeFileSync(mark,digest)
  }else if(!existsSync('generated/index.ts'))bindings()
  if(!process.argv.includes('--db-only')){
    const gate=await import('./bridge.mjs')
    stopRelay=await gate.listen({host,port,world,url,lab:!!lab})
  }
  console.log('VEYS_REALM_READY',world,dbPort,port,'pid',process.pid)
  const stop=file('stop-'+process.pid)
  while(!stopping&&db.exitCode===null&&!db.signalCode){
    if(existsSync(stop)){unlinkSync(stop);break}
    await delay(700)
  }
  if(!stopping&&db.exitCode!==null)throw Error('Local database stopped.')
}finally{await end()}
