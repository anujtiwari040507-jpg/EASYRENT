import {createServer} from 'node:http';
import {randomBytes,timingSafeEqual} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import {localDB} from './local-db.mjs';
import {nativeEngine} from './native-engine.mjs';
import worker from '../dist/server/index.js';

const supplied=process.env.EASYRENT_ADMIN_PASSWORD;
const host=process.env.EASYRENT_BIND_HOST||'127.0.0.1';
const port=Number(process.env.PORT||3000);
const gatewayToken=process.env.EASYRENT_API_TOKEN;
const publicMode=process.env.EASYRENT_PUBLIC_MODE==='1';
const loopback=['127.0.0.1','localhost','::1'].includes(host);
const configuredOrigin=process.env.EASYRENT_PUBLIC_ORIGIN||process.env.RENDER_EXTERNAL_URL;
let publicOrigin;
if(configuredOrigin){
  const parsed=new URL(configuredOrigin);
  if(parsed.protocol!=='https:'||parsed.username||parsed.password||parsed.pathname!=='/'||parsed.search||parsed.hash)
    throw new Error('The configured public origin must be an HTTPS origin (no path or credentials).');
  publicOrigin=parsed.origin;
}
if(supplied&&(supplied.length<12||supplied.length>256||supplied.trim()!==supplied))
  throw new Error('Admin password must be 12–256 characters with no leading or trailing whitespace.');
if(gatewayToken&&(!publicOrigin||gatewayToken.length<32))throw new Error('Gateway mode requires a 32+ character token and a configured HTTPS origin.');
if(publicMode){
  if(!publicOrigin||!supplied||supplied.length<20||gatewayToken)
    throw new Error('Public mode requires a trusted HTTPS origin, private admin password (20+ characters) and no gateway token.');
}else if(!loopback&&(!gatewayToken||gatewayToken.length<32||!supplied||!publicOrigin))
  throw new Error('Non-loopback binding requires a protected HTTPS gateway or explicit public mode.');
if(!Number.isInteger(port)||port<1||port>65535)throw new Error('Invalid PORT.');

const env={
  DB:localDB(process.env.EASYRENT_DB_PATH||fileURLToPath(new URL('../data/easyrent.sqlite',import.meta.url))),
  NATIVE_ENGINE:nativeEngine,
  LOCAL_MODE:true,
  PUBLIC_MODE:publicMode,
  DEMO_ACCOUNTS:publicMode?process.env.EASYRENT_DEMO_ACCOUNTS==='1':process.env.EASYRENT_DEMO_ACCOUNTS!=='0',
  ADMIN_PASSWORD:supplied||randomBytes(15).toString('base64url')
};
const health=await nativeEngine('ping');
if(health.engine!=='cpp17')throw new Error('Native C++ engine unavailable.');
// Administrator sessions never survive a public-server restart (including password rotation).
if(publicMode||!supplied)await env.DB.prepare('DELETE FROM admin_sessions').bind().run();
if(!supplied)console.log('Temporary local admin passcode (valid for this process): '+env.ADMIN_PASSWORD);

const safeEq=(a,b)=>{const x=Buffer.from(a),y=Buffer.from(b);return x.length===y.length&&timingSafeEqual(x,y);};
const safeHeaders={'X-Content-Type-Options':'nosniff','Referrer-Policy':'same-origin','X-Frame-Options':'DENY','Permissions-Policy':'camera=(), microphone=(), geolocation=()'};
const send=(res,status,data,extra={})=>{
  res.writeHead(status,{...safeHeaders,'Content-Type':'application/json; charset=utf-8','Cache-Control':'no-store',...extra});
  res.end(JSON.stringify(data));
};
// Small, process-wide limits are intentionally independent of forwarded client-IP headers.
// These protect a demonstration instance from unbounded work; production needs edge rate limiting.
const limits=new Map();
function limited(key,max,windowMs){
  const at=Date.now(),bucket=limits.get(key);
  if(!bucket||at>=bucket.until){limits.set(key,{count:1,until:at+windowMs});return false;}
  bucket.count++;
  return bucket.count>max?Math.max(1,Math.ceil((bucket.until-at)/1000)):false;
}
let active=0;
const server=createServer(async(req,res)=>{
  let admitted=false;
  try{
    // Reject absolute-form and protocol-relative request targets.
    if(!req.url?.startsWith('/')||req.url.startsWith('//')||req.url.includes('\\'))
      return send(res,400,{error:'Invalid request target.'});
    const origin=publicMode||gatewayToken?publicOrigin:`http://${req.headers.host}`;
    const url=new URL(req.url,origin);
    if(url.pathname==='/healthz'&&req.method==='GET'){
      await env.DB.prepare('SELECT 1 AS ok').bind().first();
      return send(res,200,{ok:true,engine:health.engine});
    }
    if(gatewayToken&&!safeEq(req.headers.authorization||'',`Bearer ${gatewayToken}`))
      return send(res,401,{error:'This API requires the configured gateway authorization.'});
    if(publicMode&&url.pathname.startsWith('/api/')){
      if(!['GET','HEAD'].includes(req.method)){
        // A web browser sends Origin for these requests. Require the configured HTTPS origin.
        if(req.headers.origin!==publicOrigin)return send(res,403,{error:'Invalid origin.'});
        if(!/^application\/json(?:\s*;|$)/i.test(req.headers['content-type']||''))
          return send(res,415,{error:'Use application/json.'});
      }
      let retry=limited('api',400,60_000);
      if(!retry&&req.method==='POST'&&['/api/register','/api/login','/api/demo'].includes(url.pathname))
        retry=limited('auth',60,60_000);
      if(!retry&&req.method==='POST'&&url.pathname==='/api/admin/login')
        retry=limited('admin',12,300_000);
      if(retry)return send(res,429,{error:'Too many requests. Please try again shortly.'},{'Retry-After':String(retry)});
      if(active>=12)return send(res,503,{error:'The service is busy. Retry shortly.'},{'Retry-After':'5'});
      active++;admitted=true;
    }
    if(Number(req.headers['content-length'])>20000)return send(res,413,{error:'Request too large.'},{Connection:'close'});
    const chunks=[];let size=0;
    for await(const chunk of req){
      size+=chunk.length;
      if(size>20000)return send(res,413,{error:'Request too large.'},{Connection:'close'});
      chunks.push(chunk);
    }
    const body=chunks.length?Buffer.concat(chunks):undefined;
    if(body&&['GET','HEAD'].includes(req.method))return send(res,400,{error:'Unexpected request body.'});
    const headers={...req.headers};
    delete headers['oai-authenticated-user-id'];
    delete headers['oai-authenticated-user-email'];
    delete headers['oai-authenticated-user-full-name'];
    delete headers.authorization;
    const response=await worker.fetch(new Request(url,{method:req.method,headers,body}),env);
    res.writeHead(response.status,{...safeHeaders,...(publicMode?{'Strict-Transport-Security':'max-age=31536000'}:{}),...Object.fromEntries(response.headers.entries())});
    res.end(req.method==='HEAD'?undefined:Buffer.from(await response.arrayBuffer()));
  }catch(e){
    console.error('Request failed:',e.message);
    if(!res.headersSent)send(res,500,{error:'Native API request failed.'});
    else res.end();
  }finally{if(admitted)active--;}
});
server.requestTimeout=20_000;
server.headersTimeout=10_000;
server.listen(port,host,()=>console.log(`EasyRent native C++ REST API and website ready at ${publicMode?publicOrigin:`http://${host}:${port}/`}`));
function shutdown(){server.close(()=>process.exit(0));setTimeout(()=>process.exit(0),5000).unref();}
process.on('SIGTERM',shutdown);process.on('SIGINT',shutdown);
