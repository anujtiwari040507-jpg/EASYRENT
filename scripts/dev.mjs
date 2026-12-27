import {createServer} from 'node:http';
import {randomBytes} from 'node:crypto';
import {localDB} from './local-db.mjs';
import {nativeEngine} from './native-engine.mjs';
import worker from '../dist/server/index.js';
const adminPassword=process.env.EASYRENT_PREVIEW_ADMIN_PASSWORD||randomBytes(15).toString('base64url');const env={DB:localDB(),NATIVE_ENGINE:nativeEngine,LOCAL_MODE:true,ADMIN_PASSWORD:adminPassword};await nativeEngine('ping');
console.log('Isolated preview administrator passcode: '+adminPassword);const args=process.argv.slice(2);const idx=args.indexOf('--port');const port=Number(process.env.PORT|| (idx>=0?args[idx+1]:3000));
createServer(async(req,res)=>{try{let chunks=[];let size=0;for await(const chunk of req){size+=chunk.length;if(size>20000){res.writeHead(413);return res.end('Request too large');}chunks.push(chunk);}let body=chunks.length?Buffer.concat(chunks):undefined;const host=req.headers['x-forwarded-host']||req.headers.host;const proto=req.headers['x-forwarded-proto']||'http';const origin=req.headers.origin||`${proto}://${host}`;const url=new URL(req.url,origin);const response=await worker.fetch(new Request(url,{method:req.method,headers:req.headers,body}),env);res.writeHead(response.status,Object.fromEntries(response.headers.entries()));res.end(Buffer.from(await response.arrayBuffer()));}catch(e){res.writeHead(500);res.end(e.message);}}).listen(port,'0.0.0.0',()=>console.log('EasyRent preview listening on '+port));
