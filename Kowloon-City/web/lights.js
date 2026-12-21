import * as T from 'three'
import {bakeVolume} from '../../Engine/Render/web/volume.mjs'
import {cpuIrradiance} from '../../Engine/Render/web/irradiance.mjs'
export async function lighting(world,backend){
 const data=new Float32Array(1024*8),grid=new Uint16Array(128*40*96*4),weight=new Float32Array(grid.length)
 const lights=[]
 for(let i=0;i<world.lamps.length;i++){
   const [x,y,z,r,g,b,p,rad]=world.lamps[i]
   const c=[r*r,g*g,b*b]
   data.set([x,y,z,rad,...c.map(v=>v*p),1],8*(i+1))
   lights.push(x+96,y+4,z+64,rad*1.18,...c.map(v=>v*p*32),0)
   const X=x/2+64,Y=y+3,Z=z/2+40
   for(let k=Math.max(0,Math.floor(Z-rad/2));k<=Math.min(95,Z+rad/2);k++)
   for(let j=Math.max(0,Math.floor(Y-rad));j<=Math.min(39,Y+rad);j++)
   for(let a=Math.max(0,Math.floor(X-rad/2));a<=Math.min(127,X+rad/2);a++){
    const d=4*((a+.5-X)**2+(k+.5-Z)**2)+(j+.5-Y)**2
    const w=p*Math.max(0,1-d/(rad*rad))/(1+d)
    const id=4*(a+128*(j+40*k))
    for(let s=id;s<id+4;s++)if(weight[s]<w){
      for(let t=id+3;t>s;t--){weight[t]=weight[t-1];grid[t]=grid[t-1]}
      grid[s]=i+1;weight[s]=w;break
    }
   }
 }
 const dims=[192,48,160],src=new Float32Array(lights)
 const image=await backend.execute({webgpu:gpu=>bakeVolume(gpu,src,...dims),webgl2:()=>cpuIrradiance(src,...dims)})
 const volume=new T.Data3DTexture(image,...dims)
 volume.minFilter=volume.magFilter=T.LinearFilter
 const bins=new T.Data3DTexture(grid,128,40,96)
 bins.type=T.UnsignedShortType;bins.format=T.RGBAIntegerFormat
 const emitters=new T.DataTexture(data,2,1024,T.RGBAFormat,T.FloatType)
 for(const t of [bins,volume,emitters])t.needsUpdate=true
 return {volume,bins,emitters}
}
