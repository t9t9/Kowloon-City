import * as T from 'three'
import {unpack} from './decode.js'
import {ChunkManager,occluded} from '../../Engine/Render/web/stream.mjs'
import {lighting} from './lights.js'
import vert from './city.vert'
import frag from './city.frag'
const V=T.Vector3
const loader=new T.TextureLoader()
async function picture(name,max=4096){
 const tex=await loader.loadAsync(name+'.webp')
 if(tex.image.width>max){
  const c=document.createElement('canvas');c.width=max;c.height=max*tex.image.height/tex.image.width
  c.getContext('2d').drawImage(tex.image,0,0,c.width,c.height);tex.image=c
 }
 tex.flipY=false;tex.anisotropy=4
 return tex
}
async function layers(names,size,repeat){
 const data=new Uint8Array(size*size*names.length*4)
 const canvas=document.createElement('canvas');canvas.width=canvas.height=size
 const ctx=canvas.getContext('2d',{willReadFrequently:true})
 await Promise.all(names.map(async(name,i)=>{
  const img=(await picture(name)).image
  ctx.clearRect(0,0,size,size);ctx.drawImage(img,0,0,size,size)
  data.set(ctx.getImageData(0,0,size,size).data,i*size*size*4)
 }))
 return arrayTexture(data,size,names.length,repeat)
}
function arrayTexture(data,size,depth,repeat){
 const tex=new T.DataArrayTexture(data,size,size,depth)
 if(repeat)tex.wrapS=tex.wrapT=T.RepeatWrapping
 tex.minFilter=T.LinearMipmapLinearFilter;tex.magFilter=T.LinearFilter
 tex.anisotropy=repeat?4:2;tex.generateMipmaps=true;tex.needsUpdate=true
 return tex
}
// Stream higher resolution close-up scans once the core scene is playable.
// Falling back here keeps the original fully mipmapped PBR maps bound.
function surfaceStream(u,backend){
 const names=['c0','c1','c2','c6','n0','n1','n2','n6'].map(n=>'surfaces/'+n)
 let worker=null,scans=null,failed=false
 const info=backend.info
 const supported=info.platform==='desktop'&&(!info.memory||info.memory>=8)&&
   !/SwiftShader|llvmpipe|Software Rasterizer|WARP/i.test(info.renderer)&&
   typeof OffscreenCanvas!=='undefined'&&typeof Worker!=='undefined'
 function stop(){
   worker?.terminate();worker=null
   u.scans.value=u.maps.value;u.highRes.value=0
   scans?.dispose();scans=null
 }
 function fallback(error){
   failed=true;stop()
   console.warn('Retained base PBR maps',error)
 }
 return q=>{
   if(!supported||failed)return
   if(q.tier!=='ULTRA'||q.stage>=3){if(worker||scans)stop();return}
   if(worker||scans)return
   try{
     worker=new Worker('surfaces.js')
     worker.onerror=e=>fallback(e.message)
     worker.onmessage=({data})=>{
       if(data.error)return fallback(data.error)
       worker.terminate();worker=null
       scans=arrayTexture(data.out,2048,names.length,true)
       scans.anisotropy=8
       u.scans.value=scans;u.highRes.value=1
     }
     worker.postMessage({names,size:2048})
   }catch(error){fallback(error)}
 }
}
function geometry({p,normal,col,uv,mat,arg,ix}){
 const g=new T.BufferGeometry()
 g.setAttribute('position',new T.BufferAttribute(p,3))
 g.setAttribute('normal',new T.BufferAttribute(normal,3,true))
 g.setAttribute('tint',new T.BufferAttribute(col,4,true))
 g.setAttribute('uv',new T.Float16BufferAttribute(uv,2))
 g.setAttribute('materialId',new T.BufferAttribute(mat,1))
 g.setAttribute('strength',new T.Float16BufferAttribute(arg,1))
 g.setIndex(new T.BufferAttribute(ix,1))
 g.computeBoundingBox();g.computeBoundingSphere()
 return g
}
function decoder(){
 let worker,seq=0
 const callbacks=new Map()
 try{
   worker=new Worker('decode.js')
   worker.onmessage=({data:{id,result,error}})=>{
    const cb=callbacks.get(id);callbacks.delete(id)
    if(cb)error?cb.reject(Error(error)):cb.resolve(result)
   }
   worker.onerror=()=>{worker.terminate();worker=null;for(const cb of callbacks.values())cb.retry();callbacks.clear()}
 }catch{}
 return (url,cells,signal)=>!worker?unpack(url,cells,signal):new Promise((resolve,reject)=>{
   const id=seq++
   callbacks.set(id,{resolve,reject,retry:()=>unpack(url,cells,signal).then(resolve,reject)})
   signal?.addEventListener('abort',()=>worker?.postMessage({id}),{once:true})
   worker.postMessage({id,url,cells})
 })
}
const bytes=g=>Object.values(g.attributes).reduce((n,a)=>n+a.array.byteLength,g.index.array.byteLength)
function skyProbe(){
 const w=256,h=128,values=new Uint16Array(w*h*4)
 for(let i=0;i<w*h;i++){
   const t=Math.sin((.5-Math.floor(i/w)/h)*Math.PI)
   const v=t<0?.2+.16*(t+1):.74+.61*(1-t)
   for(let k=0;k<4;k++)values[4*i+k]=T.DataUtils.toHalfFloat(k===3?1:v*(.86+.07*k))
 }
 const tex=new T.DataTexture(values,w,h,T.RGBAFormat,T.HalfFloatType)
 tex.minFilter=T.LinearMipmapLinearFilter;tex.magFilter=T.LinearFilter;tex.generateMipmaps=true;tex.needsUpdate=true
 return tex
}
export const uniforms=obj=>Object.fromEntries(Object.entries(obj).map(([k,value])=>[k,{value}]))
export async function district(scene,world,backend,profile,notify){
 const small=profile.os!=='desktop'||profile.tier==='PERF',decode=decoder()
 const shell=world.cells.filter(c=>c[0]<1e6||c[0]>=3e6)
 let done=0
 const [base,light,maps,prints,home,shop]=await Promise.all([
  decode('data/base.bin',shell),
  lighting(world,backend),
  layers(Array.from({length:20},(_,i)=>(i<10?'c':'n')+i%10),small?512:1024,true),
  layers(['neon','boards','shops','posters','inscriptions','tonglau','sprays'],small?1024:2048,false),
  picture('room_probes',small?1024:profile.tier==='ULTRA'?4096:2048),
  picture('shop_probes',small?2048:profile.tier==='ULTRA'?4096:2048)
 ].map(job=>job.then(v=>{notify(++done);return v})))
 const u=uniforms({...light,maps,scans:maps,highRes:0,prints,home,shop,skyMap:skyProbe(),prop:null,item:0,day:0,rain:1,torch:0,clock:0,quality:2,shadowOn:0,
    sun:new V(.45,.89,.27).normalize(),eye:new V(),forward:new V(),nearDepth:null,farDepth:null,nearMat:new T.Matrix4(),farMat:new T.Matrix4(),
    mirrorMat:new T.Matrix4(),mirrorTex:null,reflection:0,mirroring:0})
 function material(uniforms){
    const m=new T.ShaderMaterial({uniforms,vertexShader:vert,fragmentShader:frag,glslVersion:T.GLSL3,side:T.DoubleSide})
    m.defaultAttributeValues={...m.defaultAttributeValues,tint:[1,1,1,1],strength:[0],materialId:[52]}
    return m
 }
 const surface=material(u),plane=new T.Group(),fixed=[]
 scene.add(plane)
 for(const cell of base){
   const mesh=new T.Mesh(geometry(cell),surface)
   if(cell.id>=3e6)plane.add(mesh)
   else {scene.add(mesh);fixed.push(mesh)}
 }
 const sky=new T.Mesh(new T.SphereGeometry(500,40,20),new T.ShaderMaterial({
   side:T.BackSide,depthWrite:false,uniforms:u,
   vertexShader:"varying vec3 ray;void main(){ray=position;gl_Position=projectionMatrix*vec4(mat3(viewMatrix)*position,1.);gl_Position.z=gl_Position.w;}",
   fragmentShader:`varying vec3 ray;uniform vec3 sun;uniform float day;layout(location=1) out vec4 aux;
    void main(){
     vec3 r=normalize(ray);
     float h=pow(max(0.,r.y),.57);
     vec3 sky=mix(mix(vec3(.052,.093,.16),vec3(.008,.025,.077),h),mix(vec3(1.12,1.3,1.52),vec3(.095,.305,.62),h),day);
     float a=max(dot(r,sun),0.);
     sky+=day*vec3(1.,.85,.64)*(.46*pow(a,9.)+.79*pow(a,118.)+9.*smoothstep(.9999,.99996,a));
     gl_FragColor=vec4(sky,1.);aux=vec4(.5,.5,1.,0.);
    }`
 }))
 sky.layers.set(2);sky.frustumCulled=false;sky.renderOrder=100;scene.add(sky)
 const entries=world.cells.filter(c=>c[0]>=1e6&&c[0]<3e6).map(row=>{
   const [id,n,x,y,z,w,h,d]=row
   return {id,estimate:34*n,lod:1,level:Math.floor(id/1e6),row,box:new T.Box3(new V(x,y,z),new V(x+w,y+h,z+d))}
 })
 const blocks=world.boxes.filter(b=>b[3]>3&&b[4]>5&&b[5]>3&&Math.abs(b[6])>.99).map(b=>new T.Box3().setFromCenterAndSize(new V(...b),new V(...b.slice(3,6))))
 const stream=new ChunkManager(async(req,signal)=>{
   const [cell]=await decode('data/'+req.id+'.bin',[req.row],signal)
   const mesh=new T.Mesh(geometry(cell),surface)
   scene.add(mesh)
   return {bytes:bytes(mesh.geometry),show:v=>mesh.visible=v,dispose(){scene.remove(mesh);mesh.geometry.dispose()}}
 },{budget:profile.streamMiB*1048576,concurrency:profile.jobs+2})
 const props=new Map(),objects=[]
 async function loadProp(name){
   const [buf,tex]=await Promise.all([unpack(name+'.bin'),picture(name,small?384:768)])
   const n=new Uint32Array(buf.buffer,0,1)[0]
   const data=new T.InterleavedBuffer(new Float32Array(buf.buffer,4,n*8),8)
   const geo=new T.BufferGeometry()
   geo.setAttribute('position',new T.InterleavedBufferAttribute(data,3,0))
   geo.setAttribute('normal',new T.InterleavedBufferAttribute(data,3,3))
   geo.setAttribute('uv',new T.InterleavedBufferAttribute(data,2,6))
   geo.setIndex(new T.BufferAttribute(new Uint32Array(buf.buffer,4+n*32),1))
   geo.computeBoundingBox()
   const mid=geo.boundingBox.getCenter(new V())
   geo.translate(-mid.x,-geo.boundingBox.min.y,-mid.z)
   const h=geo.boundingBox.getSize(new V()).y
   const person=/man|shirt/.test(name)
   const m=material({...u,prop:{value:tex},item:{value:person?2:1}})
   for(const [key,x,y,z,height,rot] of world.people)if(name===key){
     const mesh=new T.Mesh(geo,m)
     mesh.position.set(x,y,z);mesh.rotation.y=rot;mesh.scale.setScalar(height/h)
     scene.add(mesh);objects.push(mesh)
   }
 }
 const frustum=new T.Frustum(),mat=new T.Matrix4()
 const detail=surfaceStream(u,backend)
 function update(cam,q){
  detail(q)
  stream.budget=q.streamMiB*1048576;stream.concurrency=q.jobs+2
  const eye=cam.position,requests=[],f=Math.min(2.4,65/cam.fov)
  const ultra=q.tier==='ULTRA'&&q.os==='desktop'
  const farLOD=Math.max((ultra?68:48)*q.lod*f,ultra&&eye.y>40?232:0)
  const nearLOD=(ultra?21:16)*q.lod*f
  frustum.setFromProjectionMatrix(mat.multiplyMatrices(cam.projectionMatrix,cam.matrixWorldInverse))
  const hidden=box=>blocks.some(b=>occluded(eye,box,b))
  for(const row of entries){
    let dist=row.box.distanceToPoint(eye)
    if(dist>(row.level===1?farLOD:nearLOD))continue
    if(dist>18&&!frustum.intersectsBox(row.box))continue
    if(dist>16&&hidden(row.box))continue
    requests.push({...row,distance:dist+(row.level-1)*4})
  }
  stream.update(requests)
  for(const mesh of fixed)mesh.visible=mesh.geometry.boundingBox.distanceToPoint(eye)<25||!hidden(mesh.geometry.boundingBox)
  for(const [name,x,y,z] of world.people)if(!props.has(name)&&eye.distanceToSquared(new V(x,y,z))<625){
    props.set(name,loadProp(name).catch(e=>{console.warn(name,e);props.delete(name)}))
  }
  for(const mesh of objects)mesh.visible=eye.distanceToSquared(mesh.position)<(q.os==='desktop'?1225:441)
 }
 return {u,update,stream,plane}
}
