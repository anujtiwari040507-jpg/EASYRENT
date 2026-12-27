import fs from 'node:fs';
const assets={};
for (const [path,file,type] of [['/','index.html','text/html; charset=utf-8'],['/style.css','style.css','text/css; charset=utf-8'],['/app.js','app.js','text/javascript; charset=utf-8'],['/catalog.webp','catalog.webp','image/webp']]){
 if (fs.existsSync('web/'+file)) { const b=fs.readFileSync('web/'+file); assets[path]={type,body:b.toString(type.startsWith('image')?'base64':'utf8'),base64:type.startsWith('image')}; }
}
fs.writeFileSync('dist/server/index.js','const assets = '+JSON.stringify(assets)+';\n'+fs.readFileSync('worker/index.js','utf8'));
