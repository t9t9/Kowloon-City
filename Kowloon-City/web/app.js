import * as T from 'three'
import {openBackend} from '../../Engine/Render/web/backend.mjs'
import {platform,AdaptiveQuality,modes} from '../../Engine/Render/web/quality.mjs'
import {district} from './district.js'
import {pipeline} from './renderer.js'
import {player} from './physics.js'
import {audio,droplets,steam} from './weather.js'

const $=id=>document.getElementById(id),canvas=$('game'),V=T.Vector3,up=new V(0,1,0)
const {clamp,degToRad,smoothstep}=T.MathUtils
const sound=audio()
let start=null,queued=null
function launch(which){
 sound.start()
 if(start)start(which)
 else {queued=which;$('load').textContent='도시를 불러오는 중입니다…'}
}
$('play').onclick=()=>launch('walk')
$('tour').onclick=()=>launch('tour')
$('settings').onclick=()=>launch('pause')
$('full').onclick=()=>document.fullscreenElement?document.exitFullscreen():document.documentElement.requestFullscreen?.()
if(!document.fullscreenEnabled)$('full').hidden=true
const music=()=>{
 sound.start()
 const on=sound.mute()
 $('mute').classList.toggle('on',on)
 $('music').style.opacity=on?'1':'.45'
}
$('music').onclick=$('mute').onclick=music
const menuItems=[...document.querySelectorAll('nav button')]
function highlight(i){menuItems.forEach((el,k)=>el.classList.toggle('on',k===i))}
menuItems.forEach((el,k)=>el.onmouseenter=()=>highlight(k))
async function init(){
 const backend=await openBackend(canvas,platform(navigator),{preferGPU:!new URLSearchParams(location.search).has('cpu')})
 const renderer=new T.WebGLRenderer({canvas,context:backend.gl,alpha:false})
 renderer.info.autoReset=false
 const quality=new AdaptiveQuality(backend.info,'ULTRA'),scene=new T.Scene(),cam=new T.PerspectiveCamera(57,1,.05,586)
 scene.background=new T.Color()
 const world=await fetch('data/world.json').then(r=>r.json())
 const [actor,city]=await Promise.all([player(world,sound.step),district(scene,world,backend,quality.current,n=>$('load').style.setProperty('--pct',10+n*14+'%'))])
 canvas.dataset.lighting=backend.info.lighting
 canvas.dataset.bakeMs=String(backend.info.bakeMs)
 const {u,plane}=city,pipe=pipeline(renderer,backend,scene,cam,u),drizzle=droplets(scene,u)
 cam.layers.enable(1);steam(scene,world.steam,u)
 const state={dirty:true,fade:1,blur:false,dof:false},keys=new Set(),stick=new T.Vector2(),pivot=new V()
 const touch=matchMedia('(pointer:coarse)').matches
 const hotkeys='1234567890-GP'
 let day=0,rain=1,paused=false,mode='title',view=-1,shot=0,time=0,clock=0,fly=-10,prevFly=-10,zoom=1
 let jump=false,acc=0,elapsed=1,drag,held,timeout,frames=0,rafElapsed=0,dpr=devicePixelRatio
 function note(str){
   $('note').hidden=false;$('note').textContent=str
   clearTimeout(timeout);timeout=setTimeout(()=>$('note').hidden=true,2250)
 }
 const resize=()=>{pipe.resize(quality.current);dpr=devicePixelRatio;state.dirty=true}
 quality.onChange=resize;resize()
 addEventListener('resize',resize)
 backend.watch(()=>location.reload(),()=>{sound.suspend();note('그래픽 장치 연결을 복구하고 있습니다')})
 for(const m of modes)$('quality').add(new Option(m,m))
 $('quality').value=quality.mode
 $('quality').onchange=()=>quality.set($('quality').value)
 function release(){
   held=drag=null;keys.clear();stick.set(0,0);$('dot').style.transform='';jump=false
 }
 function lock(){
   if(!touch&&!document.pointerLockElement&&canvas.requestPointerLock){
     try{canvas.requestPointerLock()?.catch(()=>note('마우스를 드래그해 둘러보세요'))}catch{}
   }
 }
 function refresh(){
   release();state.dirty=true
   $('weather').classList.toggle('on',!!rain);$('time').classList.toggle('on',!!day)
   $('pause').hidden=!paused
   $('title').hidden=paused||mode!=='title'
   $('menu').hidden=paused||mode==='title'
   $('touch').hidden=!touch||paused||mode!=='walk'
   $('note').hidden=true
   canvas.dataset.mode=paused?'pause':mode
   if(!paused&&mode==='walk')lock()
   else if(document.pointerLockElement)document.exitPointerLock()
 }
 function enter(next){
  paused=next==='pause'
  if(!paused){
    if(mode==='tour'&&next!=='tour')state.fade=1
    mode=next;time=0;zoom=1
    if(next!=='walk')u.torch.value=0

    if(next==='tour')shot=0
    if(next==='aerial'){
      cam.position.set(57,112,88);pivot.set(0,13,0);cam.fov=53;cam.lookAt(pivot);day=1;rain=0
    }
    if(next==='title'){day=0;rain=1;actor.spawn(0);u.torch.value=0}
  }
  refresh()
 }
 function toggle(){paused=!paused;refresh()}
 function jumpTo(i){
   actor.spawn(i);enter('walk');note(world.route[i][6])
 }
 function saved(outer,back){
   const first=outer?11:0,n=outer?world.views.length-11:11
   view=mode!=='view'||view<first||view>=first+n?(back?first+n-1:first):first+(view-first+(back?-1:1)+n)%n
   const [x,y,z,a,b,c,f,sky,label]=world.views[view]
   cam.position.set(x,y,z);pivot.set(a,b,c);cam.lookAt(pivot);cam.fov=f;day=sky?1:0;rain=1-day
   enter('view');note(label)
 }
 world.route.forEach((row,i)=>{
   const b=document.createElement('button'),key=document.createElement('kbd')
   key.textContent=hotkeys[i];b.append(key,row[6]);b.onclick=()=>jumpTo(i);$('places').appendChild(b)
 })
 $('menu').onclick=$('close').onclick=$('resume').onclick=toggle
 $('homeBtn').onclick=()=>enter('title')
 $('aerial').onclick=()=>enter('aerial')
 $('demo').onclick=()=>enter('tour')
 $('weather').onclick=()=>{rain=1-rain;state.dirty=true;$('weather').classList.toggle('on',!!rain)}
 $('time').onclick=()=>{day=1-day;state.dirty=true;$('time').classList.toggle('on',!!day)}
 for(const k of ['blur','dof'])$(k).onclick=()=>$(k).classList.toggle('on',state[k]=!state[k])
 for(const k of ['mute','weather'])$(k).classList.add('on')
 document.addEventListener('pointerlockchange',()=>{
   if(!document.pointerLockElement&&!paused&&mode==='walk'&&document.hasFocus())toggle()
 })
 document.addEventListener('visibilitychange',()=>{
   release()
   if(document.hidden)sound.suspend()
   else {sound.resume();last=performance.now();state.dirty=true}
 })
 addEventListener('blur',release)
 addEventListener('keyup',e=>keys.delete(e.code))
 addEventListener('keydown',e=>{
   if(e.altKey||e.metaKey||e.ctrlKey&&e.code!=='ControlLeft'&&!['KeyW','KeyA','KeyD','KeyS'].includes(e.code))return
   const k=e.code
   if(['Space','F4','F10','Home','ArrowUp','ArrowDown'].includes(k))e.preventDefault()
   keys.add(k)
   if(e.repeat)return
   if(k==='Escape'||k==='Tab'&&mode!=='title'&&!paused){e.preventDefault();toggle();return}
   if(paused)return
   if(k==='KeyM')return music()
   if(k==='F4'){$('fps').hidden=!$('fps').hidden;return}
   if(k==='F10'){launch(mode==='tour'?'walk':'tour');return}
   if(k==='Home')return enter('title')
   if(mode==='title'){
     const i=menuItems.findIndex(el=>el.classList.contains('on'))
     if(k==='ArrowUp'||k==='ArrowDown')highlight((i+(k==='ArrowUp'?2:1))%3)
     if(k==='Enter'){e.preventDefault();menuItems[i].click()}
     return
   }
   if(k==='KeyV')enter(mode==='aerial'?'walk':'aerial')
   if(k==='KeyB'||k==='KeyC')saved(k==='KeyB',e.shiftKey)
   if(k==='KeyT')$('time').click()
   if(k==='KeyR')$('weather').click()
   if(k==='KeyF'&&mode==='walk')u.torch.value=1-u.torch.value
   if(k==='Space')jump=true
   if(k==='Enter'&&mode!=='walk')enter('walk')
   const i=hotkeys.indexOf(e.key.toUpperCase())
   if(i>=0)jumpTo(i)
 })
 canvas.oncontextmenu=e=>e.preventDefault()
 canvas.onpointerdown=e=>{
  if(paused)return
  sound.start()
  if(mode==='tour'){pivot.copy(cam.position).addScaledVector(cam.getWorldDirection(new V()),12);enter('view')}
  if(mode==='walk'&&e.pointerType==='mouse')lock()
  drag={id:e.pointerId,x:e.clientX,y:e.clientY,orbit:e.button===2||e.pointerType==='touch'}
  if(!document.pointerLockElement)canvas.setPointerCapture(e.pointerId)
 }
 canvas.onpointercancel=canvas.onpointerup=()=>drag=null
 function move(dx,dy,orbit){
   if(mode==='walk'){
     actor.yaw-=dx*.0022;actor.pitch=clamp(actor.pitch-dy*.0022,-1.535,1.535)
   }else if(mode==='aerial'||mode==='view'){
     if(orbit){
       const sp=new T.Spherical().setFromVector3(cam.position.clone().sub(pivot))
       sp.theta-=dx*.004;sp.phi=clamp(sp.phi-dy*.004,.025,3.115)
       cam.position.setFromSpherical(sp).add(pivot);cam.lookAt(pivot)
     }else{
       const m=cam.position.distanceTo(pivot)*Math.tan(degToRad(cam.fov*.5))*2/innerHeight
       const d=new V(-dx*m,dy*m,0).applyQuaternion(cam.quaternion)
       cam.position.add(d);pivot.add(d)
     }
   }
 }
 document.addEventListener('mousemove',e=>{if(document.pointerLockElement&&!paused)move(e.movementX,e.movementY)})
 canvas.onpointermove=e=>{
   if(!drag||drag.id!==e.pointerId||paused||document.pointerLockElement)return
   move(e.clientX-drag.x,e.clientY-drag.y,drag.orbit);drag.x=e.clientX;drag.y=e.clientY
 }
 canvas.onwheel=e=>{
   e.preventDefault()
   const m=Math.exp(clamp(e.deltaY*(e.deltaMode?16:1)*.001,-.55,.55))
   if(mode==='view'||mode==='aerial')cam.fov=clamp(cam.fov*m,2,104)
   if(mode==='tour')zoom=clamp(zoom*m,.04,1.5)
 }
 const pad=$('stick')
 pad.onpointerdown=e=>{held=e.pointerId;pad.setPointerCapture(held);pad.onpointermove(e)}
 pad.onpointermove=e=>{
   if(e.pointerId!==held)return
   const r=pad.getBoundingClientRect()
   stick.set(e.clientX-r.x-r.width*.5,e.clientY-r.y-r.height*.5).multiplyScalar(3/r.width).clampLength(0,1)
   $('dot').style.transform='translate('+stick.x*30+'px,'+stick.y*30+'px)'
 }
 pad.onpointerup=pad.onpointercancel=()=>{held=null;stick.set(0,0);$('dot').style.transform=''}
 $('jump').onpointerdown=()=>jump=true

 function pose(dt){
   u.day.value=day;u.rain.value=rain;state.fade=1
   fly+=dt;if(fly>8)fly=-33
   let flight=fly
   if(mode==='title'){
     cam.position.set(-.43+.12*Math.sin(time*.13),1.72,23.98+.23*Math.cos(time*.12))
     cam.lookAt(-2.91,2.88,14.9);cam.fov=57
   }else if(mode==='walk'){
     const input={right:Number(keys.has('KeyD'))-keys.has('KeyA')+stick.x,forward:Number(keys.has('KeyW'))-keys.has('KeyS')-stick.y,
      run:keys.has('ShiftLeft')||keys.has('ShiftRight'),slow:keys.has('ControlLeft'),jump}
     acc+=dt
     while(acc>=1/120){actor.step(1/120,input);acc-=1/120}
     jump=input.jump
     cam.position.set(actor.x,actor.y+1.61+.017*Math.sin(actor.phase*6.283)*Math.min(1,actor.speed),actor.z)
     cam.rotation.set(actor.pitch,actor.yaw,0,'YXZ');cam.fov=66
   }else if(mode==='tour'){
     if(time>=world.tour[shot][0]){shot=(shot+1)%world.tour.length;time=0;state.dirty=true}
     const [duration,type,x,y,z,a,b,c,travel,f,sky,dx,dy,dz]=world.tour[shot]
     const t=.15+.7*smoothstep(time,0,duration)
     const target=new V(a,b,c),eye=cam.position.set(x,y,z),heading=target.clone().sub(eye).normalize()
     if(type==='ORBIT')eye.sub(target).applyAxisAngle(up,degToRad(travel*t)).add(target)
     if(type==='JIB')eye.y+=travel*t
     if(type==='DOLLY')eye.addScaledVector(heading,travel*t)
     if(type==='TRUCK')eye.addScaledVector(heading.cross(up).normalize(),travel*t)
     cam.lookAt(target.addScaledVector(new V(dx,dy,dz),t))
     cam.fov=clamp(f*zoom,2,104);u.day.value=sky===2?.6:sky;u.rain.value=sky===0?1:0
     state.fade=smoothstep(Math.min(time,duration-time),0,.35)
     flight=shot===3?time-3.91:-10
   }
   if(flight>=-3.8&&prevFly< -3.8)sound.jet()
   prevFly=flight
   const d=flight*64
   plane.visible=flight> -7
   plane.position.set(38.4+d,167-d*.052,-d*.325);plane.rotation.set(0,.314,-.033)
   cam.updateProjectionMatrix();cam.updateMatrixWorld()
 }
 let last=performance.now(),first=true
 function draw(now){
   requestAnimationFrame(draw)
   if(document.hidden||backend.lost)return
   const ms=now-last;last=now
   if(paused&&!state.dirty&&dpr===devicePixelRatio)return
   if(dpr!==devicePixelRatio)resize()
   const dt=paused?0:clamp(ms*.001,0,.075)
   if(!paused&&quality.mode==='AUTO'&&clock>4)quality.sample(ms,backend.timer.ms)
   time+=dt;clock+=dt;elapsed+=dt
   pose(dt)
   const q=quality.current
   u.clock.value=clock
   const {y,z}=cam.position,x=Math.abs(cam.position.x),az=Math.abs(z)
   const under=y<31.5&&((az<1.96&&y<3.61&&((x>28.84&&x<31.16)||(x>45.65&&x<54.11)))||
      (x>(z>0?2.82:2.15)&&x<16&&az>6&&az<26)||(az<6&&x>5.83&&x<15.98)||(Math.abs(z-3.12)<1.15&&y<20.3))
   if(elapsed>.18||state.dirty){
     city.update(cam,q);elapsed=0;sound.mix(u.rain.value,under)
   }
   drizzle(!!u.rain.value&&!under&&cam.position.y<50,q.rain)
   renderer.info.reset();backend.timer.begin()
   pipe.render(state);backend.timer.end()
   state.dirty=false
   frames++;rafElapsed+=ms
   if(rafElapsed>500){
     const s=(quality.mode==='AUTO'?'AUTO / ':'')+q.tier+' · '+canvas.width+'×'+canvas.height+' · '+Math.round(1000*frames/rafElapsed)+' FPS'
     $('stats').textContent=s
     $('fps').textContent=s+' · GPU '+(backend.timer.ms?.toFixed(1)??'—')+' ms · LOD '+(city.stream.bytes/1048576).toFixed()+' MiB · '+backend.info.lighting
     canvas.dataset.position=cam.position.toArray().map(x=>x.toFixed(2)).join(',')
     canvas.dataset.fov=cam.fov.toFixed(1)
     canvas.dataset.scans=String(u.highRes.value?2048:u.maps.value.image.width)
     frames=rafElapsed=0
   }
   if(first){
     first=false;$('load').hidden=true;$('cover').style.opacity=0
     start=enter;enter(queued||'title')
   }
 }
 draw(last)
}
init().catch(e=>{
 console.error(e)
 $('load').textContent=(e.message||'도시를 불러오지 못했습니다')+' · 새로고침 후 다시 시도해 주세요.'
})
