import {spawnSync} from 'node:child_process';
import {mkdirSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {resolve} from 'node:path';
const root=fileURLToPath(new URL('..',import.meta.url));const out=resolve(root,'cpp/bin');mkdirSync(out,{recursive:true});const binary=resolve(out,process.platform==='win32'?'easyrent-domain.exe':'easyrent-domain');
const cxx=process.env.CXX||'g++';const args=['-std=c++17','-O2','-pthread','cpp/domain_bridge.cpp',...['core','users','rentals','payments'].map(x=>'cpp/original/'+x+'.cpp'),'-o',binary];const r=spawnSync(cxx,args,{cwd:root,stdio:'inherit'});if(r.error||r.status!==0){console.error('C++17 compile failed. Install g++ / MinGW-w64 and put it on PATH.',r.error?.message||'');process.exit(1);}console.log('Compiled original EasyRent C++ domain classes.');
