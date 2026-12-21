import {unpack} from './decode.js'
export async function player(world,footstep){
 const [height,wasm]=await Promise.all([unpack('data/grade.bin'),fetch('walk.wasm').then(r=>r.arrayBuffer()).then(b=>WebAssembly.instantiate(b,{}))])
 const field=new Int16Array(height.buffer),{advance,memory}=wasm.instance.exports
 function terrain(x,z){
   const X=(x+117)*2,Z=(z+73)*2,i=Math.floor(X),k=Math.floor(Z),u=X-i,v=Z-k,at=k*445+i
   if(i<0||i>=444||k<0||k>=366)return -4
   return (field[at]*(1-Math.max(u,v))+field[at+446]*Math.min(u,v)+field[at+(u>v?1:445)]*Math.abs(u-v))*.001
 }
 const grid=new Map()
 function box(b){
  const [x,y,z,w,h,d,c,,s,,ny,,fx,fy,fz]=b
  const ramp=Math.abs(fy)>.01,halfD=d*.5*Math.abs(ny)
  const R=Math.hypot(w/2,halfD)+.6
  const rec={x,y,z,ramp,c,s,a:w*.5,b:halfD,top:y+h*.5/ny,bottom:y-h*.5/ny,slope:fy/ny}
  for(let i=Math.floor((x-R)/4);i<=Math.floor((x+R)/4);i++)
  for(let k=Math.floor((z-R)/4);k<=Math.floor((z+R)/4);k++){
    const key=i+4096*k
    if(!grid.has(key))grid.set(key,[])
    grid.get(key).push(rec)
  }
 }
 world.boxes.forEach(box)
 for(const [name,x,y,z,h,r,solid] of world.people)if(solid)box([x,y+h*.5,z,.44,h,.44,1,0,0,0,1,0,0,0,1])
 const actor={x:0,y:0,z:0,yaw:0,pitch:0,speed:0,vx:0,vy:0,vz:0,onFloor:true,phase:0}
 actor.spawn=i=>{
  const [x,y,z,a,b,c]=world.route[i]
  Object.assign(actor,{x,y,z,yaw:Math.atan2(x-a,z-c),pitch:Math.atan2(b-y-1.61,Math.hypot(x-a,z-c)),vx:0,vy:0,vz:0,phase:0,speed:0,onFloor:true})
 }
 actor.step=(dt,input)=>{
  const s=Math.sin(actor.yaw),c=Math.cos(actor.yaw)
  let {x,y,z,vx,vy,vz,onFloor}=actor
  const flags=Number(onFloor)+(input.jump?2:0)+(input.run?4:0)+(input.slow?8:0)
  const ptr=advance(vx,vy,vz,input.right*c-input.forward*s,-input.right*s-input.forward*c,flags,dt)
  ;[vx,vy,vz]=new Float32Array(memory.buffer,ptr,3)
  input.jump=false
  x+=vx*dt;z+=vz*dt
  const list=grid.get(Math.floor(x/4)+4096*Math.floor(z/4))||[]
  let floor=terrain(x,z),ceiling=1e4
  for(let pass=0;pass<2;pass++)for(const o of list){
   let u=(x-o.x)*o.c+(z-o.z)*o.s,v=(z-o.z)*o.c-(x-o.x)*o.s
   const du=u-Math.max(-o.a,Math.min(o.a,u)),dv=v-Math.max(-o.b,Math.min(o.b,v))
   const dist=Math.hypot(du,dv)
   if(dist>.277)continue
   const rise=o.slope*(v-dv),top=o.top+rise,low=o.bottom+rise
   if(top<=y+.29){
     if(dist<.175||o.ramp)floor=Math.max(floor,top)
   }else if(low>y+1.72)ceiling=Math.min(ceiling,low)
   else if(!o.ramp&&dist>.00001){
     const f=(.278-dist)/dist
     x+=f*(o.c*du-o.s*dv);z+=f*(o.s*du+o.c*dv)
   }
  }
  y+=vy*dt
  if(y+1.72>ceiling){y=ceiling-1.72;vy=Math.min(0,vy)}
  onFloor=vy<=0&&y<=floor+(onFloor?.23:.01)
  if(onFloor){y=floor;vy=0}
  const speed=Math.hypot(x-actor.x,z-actor.z)/dt
  const phase=actor.phase+(onFloor?speed*dt/(input.run?1.45:input.slow?.78:.98):0)
  if(Math.floor(phase)>Math.floor(actor.phase))footstep(input.run,speed)
  Object.assign(actor,{x,y,z,vx,vy,vz,speed,phase,onFloor})
  if(y< -6||Math.abs(x)>120||z>112||z< -78)actor.spawn(0)
 }
 actor.spawn(0)
 return actor
}
