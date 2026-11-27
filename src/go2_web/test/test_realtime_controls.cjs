// Execute the actual realtime UI handlers with an offline DOM/API fixture.
const fs=require('fs'),vm=require('vm'),assert=require('assert');
const html=fs.readFileSync(process.argv[2],'utf8');
const code=html.slice(html.indexOf('const RT_REASON='),html.indexOf('/* ---------- 建图页 ---------- */'));
const nodes=new Map(),buttons=['point','explore','manual'].map(rt=>({dataset:{rt},classList:{toggle(){}}}));
const element=s=>{if(!nodes.has(s))nodes.set(s,{hidden:false,disabled:false,classList:{toggle(){}}});return nodes.get(s)};
const calls=[],errors=[],timers=[],images=[];
const S={mode:'realtime',stage:'realtime',session:'s',rtClient:'browser',rtControl:'point',rtTarget:{x:1,y:2},st:null};
const context={console,Math,JSON,Error,S,$:element,$$:()=>buttons,
 api:async(path,body)=>{calls.push({path,body});return{}},fail:e=>errors.push(e),
 clearKeys(){},endTool(){},placeTele(){},startTool(){},fitView(){},fx:()=>'',deg:()=>'',num:()=>'',
 setInterval:fn=>timers.push(fn),addEventListener(){},document:{hidden:false,addEventListener(){}},
 Image:class{constructor(){images.push(this)}}};
vm.createContext(context);vm.runInContext(code,context);
(async()=>{
 const epoch='1794560000000000001';
 S.st={mode:'realtime',enable_motion:false,realtime:{epoch,healthy:true,mode:'manual',frontiers:[]}};
 vm.runInContext('renderRealtime(S.st)',context);
 assert(element('#rtGo').disabled);assert(element('#rtExplore').disabled);
 await vm.runInContext("rtCommand('point',{x:1,y:2})",context);
 assert.equal(calls.length,0);assert.equal(errors.length,1);
 S.st.enable_motion=true;errors.length=0;
 await vm.runInContext("rtCommand('point',{x:1,y:2})",context);
 assert.equal(calls.length,2);assert.equal(calls[0].body.epoch,epoch);assert.equal(calls[1].body.epoch,epoch);
 assert.equal(typeof calls[1].body.epoch,'string');
 timers[0]();assert.equal(calls.at(-1).body.epoch,epoch);
 const beforeManual=calls.length;buttons[2].onclick();await Promise.resolve();
 assert.equal(S.rtControl,'manual');assert.equal(calls.length,beforeManual+1);
 assert.equal(calls.at(-1).path,'/api/teleop');assert.equal(calls.at(-1).body.take_manual,true);
 assert.equal(calls.at(-1).body.vx,0);assert(element('#rtExecute').hidden);
 buttons[0].onclick();assert.equal(S.rtControl,'point');assert(!element('#rtExecute').hidden);
 // A completion from an old session must not bring its map image back.
 vm.runInContext("pullOnlineMap({mode:'realtime',session_id:'s',live_map:{rev:1},realtime:{known_cells:0}})",context);
 const old=images.at(-1);vm.runInContext("resetSessionView('new')",context);old.onload();assert.equal(S.online,null);
 assert.equal(S.rtTarget,null);assert.equal(S.live,null);assert.equal(S.track,null);
 console.log('PASS: readonly UI, motion gate, exact epoch command/heartbeat, stale-image isolation');
})().catch(e=>{console.error(e);process.exitCode=1});
