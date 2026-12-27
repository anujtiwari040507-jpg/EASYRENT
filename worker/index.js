const enc=new TextEncoder();
const json=(data,status=200,extra={})=>new Response(JSON.stringify(data),{status,headers:{'content-type':'application/json; charset=utf-8','cache-control':'no-store','x-content-type-options':'nosniff',...extra}});
const fail=(msg,status=400)=>{throw Object.assign(new Error(msg),{status});};
const uid=(prefix)=>prefix+'-'+crypto.randomUUID().slice(0,12).toUpperCase();
const bytes=(n)=>Array.from(crypto.getRandomValues(new Uint8Array(n)),b=>b.toString(16).padStart(2,'0')).join('');
const validText=(v,min,max)=>typeof v==='string'&&v.trim().length>=min&&v.trim().length<=max;
async function hash(password,salt){const key=await crypto.subtle.importKey('raw',enc.encode(password),'PBKDF2',false,['deriveBits']);return Array.from(new Uint8Array(await crypto.subtle.deriveBits({name:'PBKDF2',hash:'SHA-256',iterations:100000,salt:enc.encode(salt)},key,256)),b=>b.toString(16).padStart(2,'0')).join('');}
function equal(a,b){if(typeof a!=='string'||typeof b!=='string'||a.length!==b.length)return false;let d=0;for(let i=0;i<a.length;i++)d|=a.charCodeAt(i)^b.charCodeAt(i);return d===0;}
const dateString=d=>typeof d==='string'&&/^\d{4}-\d{2}-\d{2}$/.test(d)&&!isNaN(Date.parse(d))&&new Date(d).toISOString().slice(0,10)===d;
const publicUser=u=>u?{id:u.id,name:u.name,role:u.role,demo:!!u.demo}:null;
const categories=['Electronics','Vehicles','Computing','Tools','Sports','General'];
async function api(request,env,url){
 const db=env.DB;if(!db)fail('Database connection is unavailable.',503);
 const path=url.pathname.slice(4),method=request.method;
 const native=typeof env.NATIVE_ENGINE==='function';
 const demoEnabled=env.DEMO_ACCOUNTS!==false;
 const domain=async(op,args,fallback)=>{if(!native)return fallback;return await env.NATIVE_ENGINE(op,args);};
 const reqArgs=b=>[b.id,b.renter_id,b.listing_id,b.start_date,b.end_date,b.days,b.rate];
 const platformAdmin=()=>!env.LOCAL_MODE&&!!env.EASYRENT_ADMIN_EMAIL&&!!request.headers.get('oai-authenticated-user-id')&&(request.headers.get('oai-authenticated-user-email')||'').toLowerCase()===String(env.EASYRENT_ADMIN_EMAIL).toLowerCase();
 const localAdmin=()=>!!env.LOCAL_MODE&&!!env.ADMIN_PASSWORD;
 const allowedAdmin=()=>platformAdmin()||localAdmin();
 const cookieSecurity=url.protocol==='https:'?' Secure;':'';
 if(method!=='GET'&&request.headers.get('origin')&&request.headers.get('origin')!==url.origin)fail('Invalid origin.',403);
 const token=(request.headers.get('cookie')||'').match(/(?:^|;\s*)er_session=([a-f0-9]{64})(?:;|$)/)?.[1];
 const one=(sql,...args)=>db.prepare(sql).bind(...args).first();
 const all=async(sql,...args)=>(await db.prepare(sql).bind(...args).all()).results;
 const run=(sql,...args)=>db.prepare(sql).bind(...args).run();
 const now=Date.now();
 let user=token?await one('SELECT u.* FROM users u JOIN sessions s ON u.id=s.user_id WHERE s.token=? AND s.expires>?',token,now):null;
 if(user?.demo&&!demoEnabled)user=null;
 if(!user&&token&&allowedAdmin()){const a=await one('SELECT name FROM admin_sessions WHERE token=? AND expires>?',token,now);if(a)user={id:'ER-ADMIN',name:a.name,role:'admin',demo:false};}
 const auth=(role)=>{if(!user)fail('Please sign in first.',401);if(role&&user.role!==role)fail('This action requires an '+role+' account.',403);return user;};
 const forget=async()=>{if(token){await run('DELETE FROM sessions WHERE token=?',token);await run('DELETE FROM admin_sessions WHERE token=?',token);}};
 const setCookie=t=>`er_session=${t}; Path=/; HttpOnly;${cookieSecurity} SameSite=Lax; Max-Age=604800`;
 const auditStmt=(actor,action,target,detail)=>db.prepare('INSERT INTO admin_audit(id,actor,action,target,detail) VALUES(?,?,?,?,?)').bind(uid('AUD'),actor,action,target,detail);
 const body=async()=>{if(Number(request.headers.get('content-length'))>20000)fail('Request too large.',413);try{return await request.json();}catch{fail('Invalid request.');}};
 async function session(u){const t=bytes(32);await run('DELETE FROM sessions WHERE expires<=?',now);await forget();await run('INSERT INTO sessions(token,user_id,expires) VALUES(?,?,?)',t,u.id,now+7*864e5);return json({user:publicUser(u)},200,{'set-cookie':setCookie(t)});}
 if(path==='/system'&&method==='GET')return json({engine:native?'native-cpp':'hosted-demo',cppConnected:native,demoAccounts:demoEnabled,publicMode:!!env.PUBLIC_MODE,adminMode:localAdmin()?'password':platformAdmin()?'platform':'unavailable'});
 if(path==='/session'&&method==='GET')return json({user:publicUser(user)});
 if(path==='/admin/login'&&method==='POST'){
   const b=await body();if(!allowedAdmin())fail('Administrator access is restricted to the site owner or configured local administrator.',403);
   if(localAdmin()&&(!validText(b.password,12,256)||!equal(b.password,String(env.ADMIN_PASSWORD))))fail('Incorrect administrator passcode.',401);
   const name='EasyRent Admin';const profile=await domain('user',['admin','ER-ADMIN',name],{name});await forget();await run('DELETE FROM admin_sessions WHERE expires<=?',now);const t=bytes(32);await run('INSERT INTO admin_sessions(token,expires,name) VALUES(?,?,?)',t,now+7*864e5,profile.name);return json({user:{id:'ER-ADMIN',name:profile.name,role:'admin',demo:false}},200,{'set-cookie':setCookie(t)});
 }
 if(path==='/admin/overview'&&method==='GET'){
   auth('admin');const users=await all('SELECT id,name,role,demo,created_at FROM users ORDER BY created_at DESC LIMIT 200');const listings=await all('SELECT l.*,u.name AS owner_name FROM listings l JOIN users u ON u.id=l.owner_id ORDER BY l.created_at DESC LIMIT 200');const bookings=await all('SELECT b.*,l.name AS item_name,l.location,u.name AS renter_name,o.name AS owner_name FROM bookings b JOIN listings l ON l.id=b.listing_id JOIN users u ON u.id=b.renter_id JOIN users o ON o.id=l.owner_id ORDER BY b.created_at DESC LIMIT 200');const disputes=await all('SELECT d.*,b.listing_id,l.name AS item_name,u.name AS reporter_name FROM disputes d JOIN bookings b ON b.id=d.booking_id JOIN listings l ON l.id=b.listing_id JOIN users u ON u.id=d.reporter_id ORDER BY d.created_at DESC LIMIT 200');const audit=await all('SELECT * FROM admin_audit ORDER BY created_at DESC,id DESC LIMIT 200');
   const counts=await one(`SELECT (SELECT COUNT(*) FROM users) AS users,(SELECT COUNT(*) FROM listings WHERE active=1) AS activeListings,(SELECT COUNT(*) FROM listings) AS listings,(SELECT COUNT(*) FROM bookings) AS bookings,(SELECT COUNT(*) FROM bookings WHERE status='Paid') AS paid,(SELECT COALESCE(SUM(total),0) FROM bookings WHERE status='Paid') AS simulatedRevenue,(SELECT COUNT(*) FROM disputes WHERE status='Open') AS openDisputes,(SELECT COUNT(*) FROM disputes WHERE status='Resolved') AS resolvedDisputes`);return json({counts,users,listings,bookings,disputes,audit,engine:native?'native-cpp':'hosted-demo'});
 }
 if(/^\/admin\/listings\/[^/]+$/.test(path)&&method==='PATCH'){
   const admin=auth('admin'),id=path.split('/')[3],b=await body();if(typeof b.active!=='boolean'||!validText(b.reason,3,500))fail('Select visibility and enter a moderation reason.');const l=await one('SELECT * FROM listings WHERE id=?',id);if(!l)fail('Listing not found.',404);const result=await domain('moderate',[admin.id,id,l.owner_id,l.rate,b.active?1:0],{active:b.active,audit:(b.active?'Reactivated listing ':'Deactivated listing ')+id});await db.batch([db.prepare('UPDATE listings SET active=?,moderated=? WHERE id=?').bind(result.active?1:0,result.active?0:1,id),auditStmt(admin.name,result.active?'Listing reactivated':'Listing deactivated',id,b.reason.trim()+' | '+result.audit)]);return json({ok:true});
 }
 if(path==='/disputes'&&method==='POST'){
   const u=auth(),b=await body();if(!validText(b.reason,5,500))fail('Describe the issue (5–500 characters).');const booking=await one('SELECT b.*,l.owner_id,l.demo FROM bookings b JOIN listings l ON l.id=b.listing_id WHERE b.id=?',String(b.bookingId));if(!booking||!((u.role==='renter'&&booking.renter_id===u.id)||(u.role==='owner'&&booking.owner_id===u.id)))fail('Booking not found or not yours.',404);const id=uid('DSP');try{await run('INSERT INTO disputes(id,booking_id,reporter_id,reason) VALUES(?,?,?,?)',id,booking.id,u.id,b.reason.trim());}catch{fail('An open dispute already exists for this booking.',409);}return json({id},201);
 }
 if(path==='/disputes'&&method==='GET'){
   const u=auth();if(u.role==='admin')fail('Use the administrator dashboard.',403);return json({disputes:await all('SELECT d.*,l.name AS item_name FROM disputes d JOIN bookings b ON b.id=d.booking_id JOIN listings l ON l.id=b.listing_id WHERE d.reporter_id=? ORDER BY d.created_at DESC',u.id)});
 }
 if(/^\/admin\/disputes\/[^/]+$/.test(path)&&method==='PATCH'){
   const admin=auth('admin'),id=path.split('/')[3],b=await body();if(!validText(b.resolution,5,500))fail('Provide a written resolution (5–500 characters).');const d=await one('SELECT * FROM disputes WHERE id=?',id);if(!d)fail('Dispute not found.',404);if(d.status!=='Open')fail('This dispute has already been resolved.',409);const result=await domain('dispute',[admin.id,id,d.booking_id,b.resolution.trim()],{status:'Resolved',audit:'Resolved dispute '+id});const nowIso=new Date().toISOString(),auditId=uid('AUD');const updates=await db.batch([db.prepare("UPDATE disputes SET status=?,resolution=?,resolved_at=?,resolved_by=? WHERE id=? AND status='Open'").bind(result.status,b.resolution.trim(),nowIso,admin.id,id),db.prepare('INSERT INTO admin_audit(id,actor,action,target,detail) SELECT ?,?,?,?,? WHERE changes()>0').bind(auditId,admin.name,'Dispute resolved',id,result.audit)]);if(!updates[0]?.meta?.changes)fail('This dispute has already been resolved.',409);return json({ok:true});
 }

 if(path==='/register'&&method==='POST'){
  const b=await body();if(!validText(b.name,2,70)||!validText(b.email,5,150)||!/^\S+@\S+\.\S+$/.test(b.email.trim())||typeof b.password!=='string'||b.password.length<8||b.password.length>128||!['renter','owner'].includes(b.role))fail('Enter a valid name, email, role and password of 8–128 characters.');
  const email=b.email.trim().toLowerCase();if(await one('SELECT id FROM users WHERE email=?',email))fail('This email is already registered.',409);
  const salt=bytes(16),password_hash=await hash(b.password,salt),u={id:uid('USR'),name:b.name.trim(),role:b.role,demo:0};const profile=await domain('user',[u.role,u.id,u.name],u);u.name=profile.name;
  try{await run('INSERT INTO users(id,name,email,password_hash,salt,role) VALUES(?,?,?,?,?,?)',u.id,u.name,email,password_hash,salt,u.role);}catch{fail('Unable to register this email.',409);}return session(u);
 }
 if(path==='/login'&&method==='POST'){
  const b=await body();if(!validText(b.email,5,150)||typeof b.password!=='string'||b.password.length>128)fail('Invalid email or password.',401);
  const u=await one('SELECT * FROM users WHERE email=?',b.email.trim().toLowerCase());const actual=await hash(b.password,u?.salt||'invalid-account-salt');if(!u||!equal(actual,u.password_hash))fail('Invalid email or password.',401);return session(u);
 }
 if(path==='/demo'&&method==='POST'){if(!demoEnabled)fail('Shared sample accounts are disabled.',403);const b=await body();const ids={renter:'USR-201',owner:'USR-101',bike:'USR-102'};if(!Object.hasOwn(ids,b.role))fail('Choose a demo account.');const u=await one('SELECT * FROM users WHERE id=? AND demo=1',ids[b.role]);if(!u)fail('Demo account is unavailable.',503);return session(u);}
 if(path==='/logout'&&method==='POST'){await forget();return json({ok:true},200,{'set-cookie':`er_session=; Path=/; HttpOnly;${cookieSecurity} SameSite=Lax; Max-Age=0`});}
 if(path==='/listings'&&method==='GET')return json({listings:await all('SELECT l.*,u.name AS owner_name FROM listings l JOIN users u ON u.id=l.owner_id WHERE l.active=1 AND (l.demo=0 OR ?=1) ORDER BY l.demo DESC,l.created_at,l.id',demoEnabled?1:0)});
 if(path==='/mine'&&method==='GET'){
  const u=auth();if(u.role==='admin')fail('Use the administrator dashboard.',403);if(u.role==='owner')return json({listings:await all('SELECT l.*,u.name AS owner_name FROM listings l JOIN users u ON u.id=l.owner_id WHERE l.owner_id=? ORDER BY l.created_at DESC',u.id),bookings:await all('SELECT b.*,l.name AS item_name,u.name AS renter_name,l.location FROM bookings b JOIN listings l ON l.id=b.listing_id JOIN users u ON u.id=b.renter_id WHERE l.owner_id=? ORDER BY b.created_at DESC',u.id)});
  return json({listings:[],bookings:await all('SELECT b.*,l.name AS item_name,l.location,u.name AS owner_name FROM bookings b JOIN listings l ON l.id=b.listing_id JOIN users u ON u.id=l.owner_id WHERE b.renter_id=? ORDER BY b.created_at DESC',u.id)});
 }
 if(path==='/listings'&&method==='POST'){
  const u=auth('owner'),b=await body();if(!validText(b.name,2,100)||!categories.includes(b.category)||!validText(b.description,3,500)||!validText(b.location,2,100)||!Number.isInteger(b.rate)||b.rate<1||b.rate>100000||!Number.isInteger(b.quantity)||b.quantity<1||b.quantity>100)fail('Please check the listing details, price and stock.');
  const id=uid('LST');const l=await domain('listing',[id,u.id,b.name.trim(),b.category,b.description.trim(),b.location.trim(),b.rate,b.quantity],{...b,name:b.name.trim(),description:b.description.trim(),location:b.location.trim()});await run('INSERT INTO listings(id,owner_id,name,category,description,location,rate,quantity,demo) VALUES(?,?,?,?,?,?,?,?,?)',id,u.id,l.name,l.category,l.description,l.location,l.rate,l.quantity,u.demo);return json({id},201);
 }
 if(/^\/listings\/[^/]+$/.test(path)&&method==='PATCH'){
  const u=auth('owner'),id=path.split('/')[2],b=await body();const l=await one('SELECT * FROM listings WHERE id=? AND owner_id=?',id,u.id);if(!l)fail('Listing not found.',404);if(!Number.isInteger(b.rate)||b.rate<1||b.rate>100000)fail('Daily rate must be between ₹1 and ₹100,000.');if(typeof b.active!=='boolean')fail('Invalid visibility.');if(l.moderated&&b.active)fail('This listing was deactivated by an administrator.',403);const updated=await domain('edit',[id,u.id,b.rate,b.active?1:0],b);await run('UPDATE listings SET rate=?,active=? WHERE id=? AND owner_id=? AND (moderated=0 OR ?=0)',updated.rate,updated.active?1:0,id,u.id,updated.active?1:0);return json({ok:true});
 }
 if(path==='/bookings'&&method==='POST'){
  const u=auth('renter'),b=await body();const l=await one('SELECT * FROM listings WHERE id=?',String(b.listingId));if(!l||!l.active||l.quantity<1)fail('This item is currently unavailable.',409);if(u.demo&&!l.demo)fail('Demo accounts can only rent demo listings.',403);if(l.demo&&(!demoEnabled||(env.PUBLIC_MODE&&!u.demo)))fail('Sample listings can only be rented using a shared demo account.',403);
  if(!dateString(b.start)||!dateString(b.end)||b.start<new Date().toISOString().slice(0,10))fail('Choose valid rental dates beginning today or later.');const days=(Date.parse(b.end)-Date.parse(b.start))/864e5;if(days<1||days>365)fail('Select a duration of 1–365 days.');const id=uid('REQ');const r=await domain('request',[id,u.id,l.id,b.start,b.end,days,l.rate],{days,rate:l.rate,total:days*l.rate,status:'Pending'});await run('INSERT INTO bookings(id,listing_id,renter_id,start_date,end_date,days,rate,total,status) VALUES(?,?,?,?,?,?,?,?,?)',id,l.id,u.id,b.start,b.end,r.days,r.rate,r.total,r.status);return json({id},201);
 }
 if(/^\/bookings\/[^/]+$/.test(path)&&method==='PATCH'){
  const u=auth(),id=path.split('/')[2],b=await body(),booking=await one('SELECT b.*,l.owner_id,l.quantity,l.active FROM bookings b JOIN listings l ON l.id=b.listing_id WHERE b.id=?',id);if(!booking)fail('Booking not found.',404);
  let result;if(u.role==='owner'&&booking.owner_id===u.id&&['Approved','Rejected'].includes(b.status)){
   if(b.status==='Approved'&&(!booking.active||booking.quantity<1))fail('The item is unavailable.',409);if(booking.status!=='Pending')fail('The booking status has changed.',409);const updated=await domain('transition',[...reqArgs(booking),booking.status,b.status],{status:b.status});result=await run('UPDATE bookings SET status=? WHERE id=? AND status=?',updated.status,id,'Pending');
  }else if(u.role==='renter'&&booking.renter_id===u.id&&b.status==='Cancelled'){if(!['Pending','Approved'].includes(booking.status))fail('Booking state has changed.',409);const updated=await domain('transition',[...reqArgs(booking),booking.status,b.status],{status:b.status});result=await run("UPDATE bookings SET status=? WHERE id=? AND status IN ('Pending','Approved')",updated.status,id);}
  else if(u.role==='renter'&&booking.renter_id===u.id&&b.status==='Paid'){
   if(!['UPI (simulated)','Card (simulated)','Mock gateway'].includes(b.method))fail('Select a simulated payment method.');if(booking.start_date<new Date().toISOString().slice(0,10))fail('This booking begins in the past. Cancel it and request new dates.');if(booking.status!=='Approved')fail('The booking status has changed.',409);if(!booking.active||booking.quantity<1)fail('Item is no longer available.',409);const txn=uid('TXN');const paid=await domain('pay',[...reqArgs(booking),booking.status,booking.quantity,booking.active,txn,b.method,booking.owner_id],{status:'Paid',method:b.method,receiptId:txn});try{result=await run("UPDATE bookings SET status=?,method=?,receipt_id=?,paid_at=? WHERE id=? AND status='Approved'",paid.status,paid.method,paid.receiptId,new Date().toISOString(),id);}catch{fail('This item is no longer available. No payment was recorded.',409);}
  }else fail('You cannot update this booking.',403);
  if(!result?.meta?.changes)fail('The booking status has changed. Refresh and try again.',409);return json({ok:true});
 }
 fail('Not found.',404);
}
export default {async fetch(request,env){const url=new URL(request.url);try{if(url.pathname.startsWith('/api/')){if(env.EASYRENT_CPP_API_URL&&!env.LOCAL_MODE){const base=new URL(env.EASYRENT_CPP_API_URL);if(base.protocol!=='https:'||base.username||base.password||!env.EASYRENT_API_TOKEN)return json({error:'Native API configuration is incomplete.'},503);if(request.method!=='GET'&&request.headers.get('origin')&&request.headers.get('origin')!==url.origin)return json({error:'Invalid origin.'},403);const target=new URL(url.pathname+url.search,base.origin);const h=new Headers({'Authorization':'Bearer '+env.EASYRENT_API_TOKEN,'Accept':'application/json'});for(const name of ['cookie','content-type','origin'])if(request.headers.has(name))h.set(name,request.headers.get(name));try{const r=await fetch(target,{method:request.method,headers:h,body:['GET','HEAD'].includes(request.method)?undefined:request.body,redirect:'error'});const out=new Headers({'content-type':'application/json','cache-control':'no-store'});if(r.headers.has('set-cookie'))out.set('set-cookie',r.headers.get('set-cookie'));return new Response(r.body,{status:r.status,headers:out});}catch{return json({error:'The connected C++ REST API is unavailable. Please try again later.'},503);}}return await api(request,env,url);}const a=assets[url.pathname];if(!a)return new Response('Not found',{status:404});return new Response(a.base64?Uint8Array.from(atob(a.body),c=>c.charCodeAt(0)):a.body,{headers:{'content-type':a.type,'x-content-type-options':'nosniff','cache-control':a.type.startsWith('image')?'public,max-age=3600':'no-cache','referrer-policy':'same-origin','content-security-policy':"default-src 'self'; script-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; object-src 'none'; base-uri 'none'; frame-ancestors 'self'; form-action 'self'"}});}catch(e){if(e.status)return json({error:e.message},e.status);console.error('EasyRent request failed',e.message);return json({error:'Something went wrong. Please try again.'},500);}}};
