import {rmSync,mkdirSync,cpSync,existsSync,writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
process.chdir(fileURLToPath(new URL('..',import.meta.url)));rmSync('dist',{recursive:true,force:true});mkdirSync('dist/server',{recursive:true});mkdirSync('dist/.openai',{recursive:true});if(existsSync('.openai/hosting.json'))cpSync('.openai/hosting.json','dist/.openai/hosting.json');else writeFileSync('dist/.openai/hosting.json','{}');cpSync('drizzle','dist/drizzle',{recursive:true});await import('./pack.mjs');
