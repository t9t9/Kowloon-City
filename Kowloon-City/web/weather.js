import * as T from 'three'
export function audio(){
 const beds={},buffers={}
 let ctx,music=true,enabled=false,prev=0
 function start(){
   if(ctx){ctx.resume();return}
   ctx=new AudioContext()
   for(const name of ['rain','awning','hum','nocturne','airliner',...Array.from({length:6},(_,i)=>'step'+i)]){
     fetch(name+'.mp3').then(r=>r.arrayBuffer()).then(b=>ctx.decodeAudioData(b)).then(b=>{
       buffers[name]=b
       if(!name.startsWith('step')&&name!=='airliner')beds[name]=play(name,0,true)
     }).catch(console.warn)
   }
 }
 function play(key,level,loop=false,pitch=1){
   if(!ctx||!buffers[key])return
   const src=ctx.createBufferSource(),gain=ctx.createGain()
   src.buffer=buffers[key];src.loop=loop;src.playbackRate.value=pitch
   src.connect(gain).connect(ctx.destination);gain.gain.value=level;src.start()
   return gain.gain
 }
 function step(run,speed){
   prev=(prev+1+Math.floor(Math.random()*5))%6
   play('step'+prev,Math.pow(10,(-16+5.25*T.MathUtils.smoothstep(speed,.7,4.6))/20)*.7*(run?1:.8),false,.895+.073*Math.random())
 }
 function mix(rain,shelter){
   if(!ctx)return
   const gains={rain:rain*(shelter?.016:.141),awning:rain*(shelter?.079:.015),hum:.021,nocturne:music?.316:0}
   for(const [n,g] of Object.entries(beds))g.setTargetAtTime(gains[n],ctx.currentTime,.35)
 }
 return {start,mix,step,jet:()=>play('airliner',.34),mute:()=>music=!music,suspend:()=>ctx?.suspend(),resume:()=>ctx?.resume()}
}
export function droplets(scene,u){
 const count=4400
 const data=new Float32Array(count*6)
 for(let i=0;i<count;i++){
   data[6*i+3]=data[6*i]=Math.random()-.5
   data[6*i+4]=data[6*i+1]=Math.random()
   data[6*i+5]=data[6*i+2]=Math.random()-.5
 }
 const geo=new T.BufferGeometry()
 geo.setAttribute('position',new T.BufferAttribute(data,3))
 const mat=new T.ShaderMaterial({uniforms:u,transparent:true,depthWrite:false,blending:T.AdditiveBlending,
 vertexShader:`uniform float clock;varying float a;void main(){
 vec3 p=position*vec3(19,11,19);
 p.y=mod(p.y-clock*(9.+position.y*3.),11.)-4.;
 float t=float(gl_VertexID%2);p.y+=t*.142;p.x+=t*.014;
 a=(.021+.075*t)*smoothstep(.53,2.,length(p));
 gl_Position=projectionMatrix*viewMatrix*vec4(cameraPosition+p,1.);}`,
 fragmentShader:`varying float a;void main(){gl_FragColor=vec4(.48,.71,1.,a);}`})
 const rain=new T.LineSegments(geo,mat);rain.layers.set(1);rain.frustumCulled=false;scene.add(rain)
 return (visible,density)=>{rain.visible=visible;geo.setDrawRange(0,2*Math.floor(count*density))}
}

export function steam(scene,anchors,u){
 const geometry=new T.PlaneGeometry(1,1)
 const material=new T.ShaderMaterial({
   uniforms:{clock:u.clock},transparent:true,depthWrite:false,blending:T.AdditiveBlending,
   vertexShader:`uniform float clock;varying vec2 p;varying float seed;
   void main(){
    p=uv;seed=modelMatrix[3].x;
    vec4 pos=modelViewMatrix*vec4(0.,0.,0.,1.);
    pos.xy+=vec2(position.x*(.51+uv.y*.69)+.1*uv.y*sin(2.1*clock+seed+uv.y*3.),uv.y*1.37);
    gl_Position=projectionMatrix*pos;
   }`,
   fragmentShader:`uniform float clock;varying vec2 p;varying float seed;
   float rng(vec2 v){return fract(sin(dot(v,vec2(9.169,57.398)))*29415.413);}
   float noise(vec2 p){
    vec2 i=floor(p),q=fract(p);q=q*q*(3.-2.*q);
    return mix(mix(rng(i),rng(i+vec2(1.,0.)),q.x),mix(rng(i+vec2(0.,1.)),rng(i+1.),q.x),q.y);
   }
   void main(){
    vec2 v=p*vec2(3.,5.)+vec2(seed,-clock*1.15);
    float f=noise(v+.84*noise(v*2.3+clock*.5))*.68+.32*noise(v*3.1);
    float a=exp(-22.*pow(abs(p.x-.5+.09*sin(v.y+f)),2.))*smoothstep(.0,.11,p.y)*(1.-smoothstep(.13,1.,p.y));
    gl_FragColor=vec4(1.,.82,.65,.32*f*f*a);
   }`
 })
 for(const at of anchors){
   const mesh=new T.Mesh(geometry,material);mesh.position.fromArray(at)
   mesh.layers.set(1);scene.add(mesh)
 }
}

