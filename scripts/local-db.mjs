import {DatabaseSync} from 'node:sqlite';
import {readFileSync,readdirSync,mkdirSync} from 'node:fs';
import {dirname} from 'node:path';
export function localDB(path=':memory:'){
 if(path!==':memory:')mkdirSync(dirname(path),{recursive:true});const db=new DatabaseSync(path);db.exec('PRAGMA foreign_keys=ON; PRAGMA busy_timeout=5000');if(path!==':memory:')db.exec('PRAGMA journal_mode=WAL');
 db.exec('CREATE TABLE IF NOT EXISTS _local_migrations (filename TEXT PRIMARY KEY)');for(const f of readdirSync(new URL('../drizzle/',import.meta.url)).sort()){if(db.prepare('SELECT 1 FROM _local_migrations WHERE filename=?').get(f))continue;db.exec('BEGIN');try{db.exec(readFileSync(new URL('../drizzle/'+f,import.meta.url),'utf8'));db.prepare('INSERT INTO _local_migrations(filename) VALUES(?)').run(f);db.exec('COMMIT');}catch(e){db.exec('ROLLBACK');throw e;}}
 const wrap=(sql,args)=>{const stmt=db.prepare(sql);return {async first(){return stmt.get(...args)||null},async all(){return {results:stmt.all(...args)}},async run(){return {meta:{changes:stmt.run(...args).changes}}},_run(){return {meta:{changes:stmt.run(...args).changes}}}};};
 return {prepare(sql){return {bind(...args){return wrap(sql,args);}}},async batch(statements){db.exec('BEGIN IMMEDIATE');try{const result=statements.map(s=>s._run());db.exec('COMMIT');return result;}catch(e){db.exec('ROLLBACK');throw e;}}};
}
