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
 const count=6000
 const seed=new Float32Array(count*4)
 for(let i=0;i<seed.length;i++)seed[i]=Math.random()
 const geo=new T.InstancedBufferGeometry()
 const quad=new T.PlaneGeometry(1,1)
 geo.setIndex(quad.index);geo.setAttribute('position',quad.attributes.position)
 geo.setAttribute('seed',new T.InstancedBufferAttribute(seed,4))
 // World-space streaks cross the camera at walking speed. Keep the edge
 // translucent rather than snapping thin raindrops to a one-pixel line.
 const mat=new T.ShaderMaterial({uniforms:{clock:u.clock,volume:u.volume,occupancy:u.occupancy},
   transparent:true,depthWrite:false,side:T.DoubleSide,forceSinglePass:true,blending:T.AdditiveBlending,
   vertexShader:`precision highp sampler3D;
   uniform sampler3D volume,occupancy;
   uniform float clock;
   attribute vec4 seed;
   varying vec3 glint;varying vec2 t;varying float opacity;
   void main(){
     vec3 box=vec3(20.,11.,20.);
     vec3 drift=vec3(.43+seed.w*.28,-9.-seed.w*3.,-.16);
     vec3 local=mod(seed.xyz*box+clock*drift-cameraPosition+.5*box,box)-.5*box;
     vec3 center=cameraPosition+local;
     float d=length(local);
     vec3 tile=(center+vec3(64.,2.,36.))/vec3(128.,40.,72.);
     float overhang=0.;
     if(all(greaterThan(tile,vec3(.0)))&&all(lessThan(tile,vec3(1.)))){
       for(int i=1;i<=4;i++)overhang+=textureLod(occupancy,tile+vec3(0.,float(i)*.017,0.),0.).a;
     }
     vec3 light=textureLod(volume,(center+vec3(96.5,4.5,64.5))/vec3(192.,48.,160.),0.).rgb;
     glint=vec3(.39,.61,.89)+light*vec3(2.33,1.72,1.35);
     t=position.xy*2.;
     opacity=(.061+.19*seed.w*seed.w)*smoothstep(.46,1.51,d)*(1.-smoothstep(7.,10.,d));
     if(overhang>0.)opacity*=.07;
     vec3 pos=(viewMatrix*vec4(center,1.)).xyz;
     vec3 line=mat3(viewMatrix)*drift;
     vec2 width=normalize(vec2(line.y,-line.x)+vec2(.0001))*(.0051+.0018*d);
     pos.xy+=width*position.x;
     pos+=line*position.y*(.009+.012*seed.w);
     gl_Position=projectionMatrix*vec4(pos,1.);
   }`,
   fragmentShader:`varying vec3 glint;varying vec2 t;varying float opacity;
   layout(location=1) out vec4 aux;
   void main(){
     float falloff=(1.-abs(t.x))*(1.-t.y*t.y);
     gl_FragColor=vec4(glint,opacity*falloff);aux=vec4(0.);
   }`
 })
 const rain=new T.Mesh(geo,mat);rain.layers.set(1);rain.frustumCulled=false;scene.add(rain)
 return (visible,density)=>{rain.visible=visible;geo.instanceCount=Math.floor(count*density)}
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
   fragmentShader:`uniform float clock;varying vec2 p;varying float seed;layout(location=1) out vec4 aux;
   float rng(vec2 v){return fract(sin(dot(v,vec2(9.169,57.398)))*29415.413);}
   float noise(vec2 p){
    vec2 i=floor(p),q=fract(p);q=q*q*(3.-2.*q);
    return mix(mix(rng(i),rng(i+vec2(1.,0.)),q.x),mix(rng(i+vec2(0.,1.)),rng(i+1.),q.x),q.y);
   }
   void main(){
    vec2 v=p*vec2(3.,5.)+vec2(seed,-clock*1.15);
    float f=noise(v+.84*noise(v*2.3+clock*.5))*.68+.32*noise(v*3.1);
    float a=exp(-22.*pow(abs(p.x-.5+.09*sin(v.y+f)),2.))*smoothstep(.0,.11,p.y)*(1.-smoothstep(.13,1.,p.y));
    gl_FragColor=vec4(1.,.82,.65,.32*f*f*a);aux=vec4(0.);
   }`
 })
 for(const at of anchors){
   const mesh=new T.Mesh(geometry,material);mesh.position.fromArray(at)
   mesh.layers.set(1);scene.add(mesh)
 }
}
