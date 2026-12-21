import * as T from 'three'
import {RenderGraph} from '../../Engine/Render/web/graph.mjs'
import {dimensions} from '../../Engine/Render/web/quality.mjs'
import {uniforms} from './district.js'
import cityVert from './city.vert'
import reflections from './reflections.frag'
import mist from './mist.frag'
const V=T.Vector3
const screenVert='varying vec2 p;void main(){p=uv;gl_Position=vec4(position.xy,0.,1.);}'
const finish=`
varying vec2 p;
uniform sampler2D src,zbuf,bloom,prevGlow,glowCore,detail,atmosphere;
uniform float useDetail,mistOn;
uniform vec2 px;
uniform float day,taps,exposure,fade,motion,focus,grain;
uniform mat4 prev,inv;
float linearZ(float z){return .05/(1.-z*.99991468);}
float hash(vec2 v){return fract(52.982*fract(dot(v,vec2(.06711,.005837))));}
float luma(vec3 c){return dot(c,vec3(.299,.587,.114));}
vec3 film(vec3 c){return clamp(c*(2.51*c+.03)/(c*(2.43*c+.59)+.14),0.,1.);}
void main(){
 float depth=texture2D(zbuf,p).r,z=linearZ(depth);
 vec3 c=texture2D(src,p).rgb;
 vec3 N=texture2D(src,p+vec2(0,px.y)).rgb,S=texture2D(src,p-vec2(0,px.y)).rgb;
 vec3 E=texture2D(src,p+vec2(px.x,0)).rgb,W=texture2D(src,p-vec2(px.x,0)).rgb;
 vec2 dir=vec2(luma(N-S),luma(W-E));
 vec2 offset=.57*px*dir/(length(dir)+.06);
 vec3 filt=(texture2D(src,p+offset).rgb+texture2D(src,p-offset).rgb)*.5;
 c=mix(c,filt,smoothstep(.03,.2,length(dir))*.76);
 if(useDetail>.5){
   vec4 layer=texture2D(detail,p);
   // Preserve fine mortar, wires and textile edges after the AA resolve.
   vec3 sharpen=c-(N+S+E+W)*.25;
   c+=clamp(sharpen,-.17*c,.17*c)*.39;
   c=c*(1.-layer.a)+layer.rgb;
 }else if(z<42.&&taps>0.){
   float occ=0.,a=hash(gl_FragCoord.xy)*6.28;
   vec2 q=vec2(cos(a),sin(a));
   float radius=clamp(.16/z,4.*px.y,39.*px.y);
   for(int i=0;i<22;i++){
     if(float(i)>=taps)break;
     q=mat2(-.737,.676,-.676,-.737)*q;
     float t=(float(i)+.6)/taps;
     float diff=z-linearZ(textureLod(zbuf,p+q*t*radius*vec2(px.x/px.y,1.),0.).r);
     occ+=smoothstep(.012+.002*z,.07+.002*z,diff)*(1.-smoothstep(.085,.52,diff));
   }
   c*=1.-.64*occ/taps;
 }
 if(motion+focus>0.){
   vec4 pc=prev*inv*vec4(p*2.-1.,depth*2.-1.,1.);
   vec2 v=clamp(pc.xy/pc.w*.5+.5-p,vec2(-.021),vec2(.021))*motion;
   float blur=focus*clamp(abs(1./z-1./linearZ(texture2D(zbuf,vec2(.5)).r))*5.,0.,5.);
   for(int i=1;i<=6;i++){
     float a=float(i)*2.4;
     c+=texture2D(src,p+v*float(i)*.085+blur*px*vec2(cos(a),sin(a))).rgb;
   }
   c/=7.;
 }
 if(mistOn>.5){
   vec4 air=texture2D(atmosphere,p);
   c=c*air.a+air.rgb;
 }
 vec3 glow=texture2D(bloom,p).rgb*.46+texture2D(prevGlow,p).rgb*.33+texture2D(glowCore,p).rgb*.21;
 c+=glow*mix(.53,.091,day);
 vec2 pt=p-.5;
 c*=1.-.6*dot(pt,pt);
 c=film(max(c*exposure*mix(.9,.68,day)-.0055,vec3(0.)));
 c=pow(c,vec3(.46));
 c=mix(vec3(luma(c)),c,.926);
 c+=vec3(-.007,.003,.009)*(1.-smoothstep(.01,.34,luma(c)));
 c+=.012*(hash(gl_FragCoord.xy+grain)-.5);
 gl_FragColor=vec4(c*fade,1.);
}`
export function pipeline(renderer,backend,scene,cam,u){
 const gl=backend.gl, type=gl.getExtension('EXT_color_buffer_float')?T.HalfFloatType:T.UnsignedByteType
 const target=({w,h,depth=false,samples=0,mrt=false})=>{
   const t=new T.WebGLRenderTarget(w,h,{type,depthBuffer:depth,samples,count:mrt?2:1})
   if(mrt){
     const surface=t.textures[1]
     surface.type=T.UnsignedByteType
     surface.minFilter=surface.magFilter=T.NearestFilter
   }
   if(depth)t.depthTexture=new T.DepthTexture(w,h)
   return t
 }
 const graph=new RenderGraph(target),quad=new T.Mesh(new T.PlaneGeometry(2,2)),screenCam=new T.Camera()
 quad.frustumCulled=false
 const post=new T.ShaderMaterial({vertexShader:screenVert,fragmentShader:finish,uniforms:uniforms({
    src:null,zbuf:null,bloom:null,prevGlow:null,glowCore:null,detail:null,atmosphere:null,useDetail:0,mistOn:0,px:new T.Vector2(),taps:0,day:0,exposure:1,fade:1,grain:0,motion:0,focus:0,prev:new T.Matrix4(),inv:new T.Matrix4()
 })})
 const contact=new T.ShaderMaterial({vertexShader:screenVert,fragmentShader:reflections,uniforms:uniforms({
    src:null,zbuf:null,materials:null,lens:new T.Vector2(),px:new T.Vector2(),taps:0
 })})
 Object.assign(contact.uniforms,{
   bins:u.bins,emitters:u.emitters,sun:u.sun,day:u.day,
   cameraWorld:{value:cam.matrixWorld},worldView:{value:cam.matrixWorldInverse}
 })
 const air=new T.ShaderMaterial({vertexShader:screenVert,fragmentShader:mist,uniforms:{
   ...uniforms({zbuf:null,steps:0}),inv:post.uniforms.inv,
   ...Object.fromEntries(['volume','probes','farDepth','farMat','eye','sun','day','rain','clock'].map(k=>[k,u[k]]))
 }})
 const down=new T.ShaderMaterial({vertexShader:screenVert,uniforms:uniforms({src:null,px:new T.Vector2(),first:0}),fragmentShader:`
 varying vec2 p;uniform vec2 px;uniform float first;uniform sampler2D src;
 void main(){
   vec3 sum=vec3(0);
   for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++){
     vec3 c=texture2D(src,p+vec2(float(x),float(y))*px).rgb;
     sum+=first>.5?c*smoothstep(.5,2.,max(max(c.r,c.g),c.b)):c;
   }
   gl_FragColor=vec4(sum/9.,1.);
 }`})
 // Use the same deformed cloth and alpha-cut foliage as the visible pass.
 const depthMat=new T.ShaderMaterial({
   side:T.DoubleSide,colorWrite:false,glslVersion:T.GLSL3,vertexShader:cityVert,
   uniforms:{clock:u.clock,prints:u.prints,item:{value:0}},
   fragmentShader:`precision highp sampler2DArray;
   uniform sampler2DArray prints;
   in vec2 U;
   flat in int M;
   out vec4 mask;
   void main(){
     if(M==51&&texture(prints,vec3(U,6.)).a<.42)discard;
     mask=vec4(1.);
   }`
 })
 depthMat.defaultAttributeValues={...depthMat.defaultAttributeValues,strength:[0],materialId:[52]}
 cam.layers.enable(2)
 const shadows=[new T.OrthographicCamera(-17,17,17,-17,.1,380),new T.OrthographicCamera(-118,118,118,-118,.1,380)]
 const reflected=cam.clone(),dummy=new T.Texture(),vp=new T.Matrix4()
 let mirror,depths=[],tick=0,q
 function resize(profile){
   q=profile
   const dim=dimensions(q,innerWidth,innerHeight,devicePixelRatio,gl.getParameter(gl.MAX_TEXTURE_SIZE))
   let w=dim.width,h=dim.height
   renderer.setSize(w,h,false);cam.aspect=innerWidth/innerHeight;cam.updateProjectionMatrix()
   mirror?.dispose();depths.forEach(t=>t.dispose())
   const mw=Math.min(w,q.mirror||2)
   mirror=target({w:mw,h:Math.max(2,Math.round(mw/cam.aspect)),depth:true})
   mirror.texture.generateMipmaps=true
   mirror.texture.minFilter=T.LinearMipmapLinearFilter
   depths=shadows.map(()=>new T.WebGLRenderTarget(q.shadow,q.shadow,{depthTexture:new T.DepthTexture(q.shadow,q.shadow)}))
   u.nearDepth.value=depths[0].depthTexture;u.farDepth.value=depths[1].depthTexture
   u.shadowOn.value=q.taps?1:0
   u.quality.value=q.taps
   tick=0;post.uniforms.px.value.set(1/w,1/h)
   graph.nodes.clear()
   const withMist=q.steps>=14&&q.bloom>0
   graph.pass('city',[],{w,h,depth:true,mrt:q.ssr,samples:type===T.HalfFloatType&&q.samples&&gl.getInternalformatParameter(gl.RENDERBUFFER,gl.RGBA16F,gl.SAMPLES)?.includes(4)?4:0},rt=>{
     renderer.setRenderTarget(rt);renderer.render(scene,cam)
   })
   if(q.ssr)graph.pass('reflections',['city'],{w,h},(rt,[input])=>{
     const v=contact.uniforms,m=cam.projectionMatrix.elements
     v.src.value=input.texture;v.zbuf.value=input.depthTexture;v.materials.value=input.textures[1]
     v.lens.value.set(1/m[0],1/m[5]);v.px.value.set(1/input.width,1/input.height)
     v.taps.value=q.taps
     quad.material=contact;renderer.setRenderTarget(rt);renderer.render(quad,screenCam)
   })
   if(withMist)graph.pass('mist',['city'],{w:Math.max(1,Math.ceil(w*q.fog)),h:Math.max(1,Math.ceil(h*q.fog))},(rt,[input])=>{
     air.uniforms.zbuf.value=input.depthTexture;air.uniforms.steps.value=q.steps
     quad.material=air;renderer.setRenderTarget(rt);renderer.render(quad,screenCam)
   })
   let last='city',middle='city'
   for(let i=0;i<q.bloom;i++){
     const id='b'+i
     w=Math.max(2,w>>1);h=Math.max(2,h>>1)
     graph.pass(id,[last],{w,h},(rt,[input])=>{
       down.uniforms.src.value=input.texture
       down.uniforms.px.value.set(1.25/input.width,1.25/input.height)
       down.uniforms.first.value=Number(i===0)
       quad.material=down;renderer.setRenderTarget(rt);renderer.render(quad,screenCam)
     })
     last=id;if(i===Math.floor(q.bloom/2))middle=id
   }
   graph.pass('film',['city',last,middle,q.ssr?'reflections':'city',withMist?'mist':'city',q.bloom?'b0':'city'],
   null,(_,[src,b,mid,surface,volume,core],state)=>{
     const v=post.uniforms
     v.src.value=src.texture;v.zbuf.value=src.depthTexture
     v.bloom.value=q.bloom?b.texture:dummy;v.prevGlow.value=q.bloom?mid.texture:dummy
     v.glowCore.value=q.bloom?core.texture:dummy
     v.useDetail.value=Number(q.ssr);v.detail.value=q.ssr?surface.texture:dummy
     v.mistOn.value=Number(withMist);v.atmosphere.value=withMist?volume.texture:dummy
     v.taps.value=q.taps;v.day.value=u.day.value;v.fade.value=state.fade;v.grain.value=tick%73
     v.focus.value=state.dof?1:0;v.motion.value=state.blur&&tick>0?1:0
     quad.material=post;renderer.setRenderTarget(null);renderer.render(quad,screenCam)
     v.prev.value.copy(vp)
   }).compile('film')
 }
 function render(state){
   const eye=cam.position
   vp.multiplyMatrices(cam.projectionMatrix,cam.matrixWorldInverse)
   post.uniforms.inv.value.copy(vp).invert()
   const day=u.day.value
   scene.background.setRGB(.071+.54*day,.121+.61*day,.185+.69*day)
   if(q.taps){
    scene.overrideMaterial=depthMat
    for(let i=0;i<2;i++){
      const c=shadows[i],center=i?new V(0,9,0):eye
      if(tick>0&&tick%(i?120:18)!==0&&!state.dirty)continue
      c.position.copy(center).addScaledVector(u.sun.value,170);c.lookAt(center);c.updateMatrixWorld()
      ;(i?u.farMat:u.nearMat).value.multiplyMatrices(c.projectionMatrix,c.matrixWorldInverse)
      renderer.setRenderTarget(depths[i]);renderer.render(scene,c)
    }
    scene.overrideMaterial=null
   }
   const wet=q.mirror&&u.rain.value>.1&&eye.y<10&&eye.y>.09
   if(wet&&(state.dirty||tick%q.mirrorRate===0)){
    reflected.copy(cam);reflected.layers.set(0);reflected.layers.enable(2)
    reflected.position.y=.08-eye.y
    const f=cam.getWorldDirection(new V());f.y*=-1
    reflected.up.set(0,-1,0);reflected.lookAt(f.add(reflected.position))
    reflected.updateMatrixWorld()
    u.eye.value.copy(reflected.position)
    u.mirrorMat.value.multiplyMatrices(reflected.projectionMatrix,reflected.matrixWorldInverse)
    u.mirrorTex.value=dummy;u.mirroring.value=1
    renderer.setRenderTarget(mirror);renderer.render(scene,reflected)
    u.mirroring.value=0
   }
   u.mirrorTex.value=wet?mirror.texture:dummy;u.reflection.value=wet?1:0
   u.eye.value.copy(eye);cam.getWorldDirection(u.forward.value)
   graph.render(state);tick++
 }
 return {resize,render}
}
