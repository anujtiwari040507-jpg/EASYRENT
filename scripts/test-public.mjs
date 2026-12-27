import assert from 'node:assert/strict';
import {spawn} from 'node:child_process';
import {mkdtempSync,rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {createServer} from 'node:net';

const dir=mkdtempSync(join(tmpdir(),'easyrent-public-'));
const socket=createServer();
await new Promise(resolve=>socket.listen(0,'127.0.0.1',resolve));
const port=socket.address().port;
await new Promise(resolve=>socket.close(resolve));
const origin='https://easyrent-demo.example.test';
const password='test-only-public-passcode-123456789';
const transport='http://127.0.0.1:'+port;
const cookies={};
let child;
const baseEnv={...process.env,PORT:String(port),EASYRENT_PUBLIC_MODE:'1',EASYRENT_BIND_HOST:'0.0.0.0',EASYRENT_API_TOKEN:'',EASYRENT_PUBLIC_ORIGIN:'',RENDER_EXTERNAL_URL:origin,EASYRENT_DB_PATH:join(dir,'test.sqlite'),EASYRENT_ADMIN_PASSWORD:password};
async function start(demos='0'){
  child=spawn(process.execPath,['scripts/start-cpp.mjs'],{env:{...baseEnv,EASYRENT_DEMO_ACCOUNTS:demos},stdio:['ignore','pipe','pipe']});
  let output='';
  await new Promise((resolve,reject)=>{
    const timer=setTimeout(()=>reject(new Error('Startup timed out: '+output)),10000);
    child.stdout.on('data',d=>{output+=d;if(output.includes('REST API and website ready')){clearTimeout(timer);resolve();}});
    child.stderr.on('data',d=>output+=d);
    child.once('exit',code=>{clearTimeout(timer);reject(new Error('Unexpected exit '+code+': '+output));});
  });
}
async function stop(){if(child&&child.exitCode===null&&child.signalCode===null){await new Promise(resolve=>{child.once('exit',resolve);child.kill();});}}
async function request(path,method='GET',body,who,expected=200,extra={}){
  const headers={...(cookies[who]?{cookie:cookies[who]}:{}),...(method!=='GET'?{origin,'content-type':'application/json'}:{}),...extra};
  const response=await fetch(transport+path,{method,headers,body:body===undefined?undefined:JSON.stringify(body)});
  const data=await response.json();
  assert.equal(response.status,expected,method+' '+path+': '+JSON.stringify(data));
  const cookie=response.headers.get('set-cookie');
  if(cookie){assert.match(cookie,/; Secure;/);assert.match(cookie,/; HttpOnly;/);assert.match(cookie,/; SameSite=Lax/);cookies[who]=cookie.split(';')[0];}
  return {data,response};
}
const req=(...args)=>request(...args).then(r=>r.data);
const date=offset=>new Date(Date.now()+offset*864e5).toISOString().slice(0,10);
try{
  // Browser requests use HTTPS at the proxy, HTTP only on the internal connection.
  await start();
  const home=await fetch(transport+'/');assert.equal(home.status,200);assert.match(await home.text(),/EasyRent/);assert.match(home.headers.get('strict-transport-security'),/max-age/);
  assert.equal((await req('/healthz')).engine,'cpp17');
  const sys=await req('/api/system');assert.equal(sys.engine,'native-cpp');assert.equal(sys.publicMode,true);assert.equal(sys.demoAccounts,false);
  assert.deepEqual((await req('/api/listings')).listings,[]);
  await req('/api/demo','POST',{role:'owner'},'demo',403);
  await req('/api/admin/overview','GET',undefined,'anon',401);
  await req('/api/admin/login','POST',{password},'admin',403,{origin:'https://untrusted.example.test'});
  await req('/api/admin/login','POST',{password},'admin',403,{origin:''});
  await req('/api/admin/login','POST',{password},'admin',415,{'content-type':'text/plain'});
  await req('/api/admin/login','POST',{password:'incorrect-public-passcode'},'admin',401);
  await req('/api/admin/login','POST',{password},'admin');
  await req('/api/register','POST',{name:'Public QA Owner',email:'owner@example.test',password:'qa-owner-secret',role:'owner'},'owner');
  await req('/api/register','POST',{name:'Public QA Renter',email:'renter@example.test',password:'qa-renter-secret',role:'renter'},'renter');
  await req('/api/admin/overview','GET',undefined,'renter',403);
  const item=await req('/api/listings','POST',{name:'Public QA Projector',category:'Electronics',description:'Fictional equipment for test',location:'Campus',rate:100,quantity:2},'owner',201);
  const booking=await req('/api/bookings','POST',{listingId:item.id,start:date(1),end:date(2)},'renter',201);
  await req('/api/bookings/'+booking.id,'PATCH',{status:'Approved'},'owner');
  await req('/api/bookings/'+booking.id,'PATCH',{status:'Paid',method:'Mock gateway'},'renter');
  assert.match((await req('/api/mine','GET',undefined,'renter')).bookings[0].receipt_id,/^RCT-TXN-/);
  assert.equal((await req('/api/admin/overview','GET',undefined,'admin')).counts.paid,1);
  // Restart with public shared sample accounts enabled; real and demo customers cannot mix.
  await stop();await start('1');
  assert.equal((await req('/api/system')).demoAccounts,true);
  assert.equal((await req('/api/listings')).listings.length,4);
  await req('/api/admin/overview','GET',undefined,'admin',401);
  assert.equal((await req('/api/mine','GET',undefined,'renter')).bookings[0].status,'Paid');
  await req('/api/bookings','POST',{listingId:'LST-001',start:date(1),end:date(2)},'renter',403);
  await req('/api/demo','POST',{role:'renter'},'demo');
  await req('/api/bookings','POST',{listingId:item.id,start:date(1),end:date(2)},'demo',403);
  await req('/api/bookings','POST',{listingId:'LST-001',start:date(1),end:date(2)},'demo',201);
  for(let i=0;i<12;i++)await req('/api/admin/login','POST',{password:'incorrect-public-passcode'},'anon',401);
  const tooMany=await request('/api/admin/login','POST',{password},'anon',429);assert.ok(tooMany.response.headers.get('retry-after'));
  await stop();await start('0');
  assert.equal((await req('/api/session','GET',undefined,'demo')).user,null);
  assert.equal((await req('/api/listings')).listings.length,1);
  await stop();
  const invalid=spawn(process.execPath,['scripts/start-cpp.mjs'],{env:{...baseEnv,EASYRENT_ADMIN_PASSWORD:'short'},stdio:'ignore'});
  const exitCode=await new Promise(resolve=>invalid.once('exit',resolve));assert.notEqual(exitCode,0);
  console.log('PASS: public HTTPS origin checks and Secure cookies; native C++ HTTP/SQLite flow; admin authorization, session reset and attempt limit; shared demo accounts disabled by default and isolated from registered accounts.');
}finally{await stop();rmSync(dir,{recursive:true,force:true});}
