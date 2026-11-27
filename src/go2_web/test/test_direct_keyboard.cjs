// Actual browser event handlers: held first key, task takeover, keyup and blur.
const fs=require('fs'),vm=require('vm'),assert=require('assert');
const html=fs.readFileSync(process.argv[2],'utf8');
const code=html.slice(html.indexOf('/* ---------- 遥控 ---------- */'),html.indexOf('/* ---------- 急停（软） ---------- */'));
const nodes=new Map(),events={},timers=[],calls=[],keys=['q','w','e','a','s','d'].map(k=>({dataset:{k},classList:{toggle(){},remove(){}}}));
const tabs=[{dataset:{c:'kb'},classList:{toggle(){}}},{dataset:{c:'gp'},classList:{toggle(){}}}];
const element=s=>{if(!nodes.has(s))nodes.set(s,{hidden:false,value:s==='#spd'?'.1':'.2',appendChild(){},classList:{toggle(){},remove(){}}});return nodes.get(s)};
const S={mode:'realtime',stage:'realtime',sub:{realtime:'control'},ctl:'kb',rtControl:'point',keys:{},estopAt:0,st:{enable_motion:true,realtime:{mode:'point'},task:{mode:'once'},speeds:{back:.1,side:.1}}};
const context={console,Math,Date,S,$:element,$$:s=>s==='#ctlSrc button'?tabs:s==='.k'?keys:[],
 api:async(path,body)=>{calls.push({path,body});return{}},fail:e=>{throw e},toast(){},doEstop(){},
 running:()=>true,setInterval:fn=>timers.push(fn),setTimeout:()=>{},
 addEventListener:(name,fn)=>events[name]=fn,document:{hidden:false,addEventListener:(name,fn)=>events[name]=fn},navigator:{getGamepads:()=>[]}};
vm.createContext(context);vm.runInContext(code,context);
(async()=>{
 // Keyboard is confined to the third peer tab; opening it needs no extra
 // manual-state permission and remains usable while cancellation is pending.
 vm.runInContext('placeTele()',context);assert(element('#teleCard').hidden);
 S.rtControl='explore';vm.runInContext('placeTele()',context);assert(element('#teleCard').hidden);
 S.rtControl='manual';vm.runInContext('placeTele()',context);assert(!element('#teleCard').hidden);
 assert(vm.runInContext('teleOn()',context));
 tabs[0].onclick();await Promise.resolve();assert.equal(calls.length,0);
 events.keydown({key:'w',target:{tagName:'BODY'}});
 assert(S.keys.w);await timers[0]();assert.equal(calls.at(-1).body.vx,.1);
 // First key survives the asynchronous server handshake; it keeps requesting
 // the held velocity until server cancellation feedback unlocks actual motion.
 await timers[0]();assert.equal(calls.at(-1).body.vx,.1);
 events.keyup({key:'w'});await timers[0]();assert.equal(calls.at(-1).body.vx,0);
 events.keydown({key:'w',target:{tagName:'BODY'}});await timers[0]();
 events.blur();await timers[0]();assert.equal(calls.at(-1).body.vx,0);
 console.log('PASS: three peer tabs, manual tab keyboard, no duplicate cancel, held key, keyup/blur stop');
})().catch(e=>{console.error(e);process.exitCode=1});
