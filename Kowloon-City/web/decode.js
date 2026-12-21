// Deinterleave and expand just one sector at a time. UVs and parameters remain half floats.
export async function unpack(url,cells,signal){
  const resp=await fetch(url,{signal})
  if(!resp.ok)throw Error(url+' '+resp.status)
  const data=new Uint8Array(await new Response(resp.body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer())
  if(!cells)return data
  let start=0
  const result=cells.map(([id,n,x,y,z,w,h,d])=>{
    const p=new Float32Array(n*3),normal=new Int8Array(n*3),col=new Uint8Array(n*4),uv=new Uint16Array(n*2),mat=new Uint8Array(n),arg=new Uint16Array(n)
    const ix=n>65535?new Uint32Array(n*1.5):new Uint16Array(n*1.5)
    for(let i=0;i<n;i++){
      const a=start+i
      p[3*i]=x+w*(data[a]+256*data[a+n])/65535
      p[3*i+1]=y+h*(data[a+2*n]+256*data[a+3*n])/65535
      p[3*i+2]=z+d*(data[a+4*n]+256*data[a+5*n])/65535
      for(let j=0;j<3;j++)normal[i*3+j]=data[a+(6+j)*n]
      for(let j=0;j<4;j++)col[i*4+j]=data[a+(9+j)*n]
      mat[i]=data[a+13*n]
      uv[i*2]=data[a+14*n]+256*data[a+15*n]
      uv[i*2+1]=data[a+16*n]+256*data[a+17*n]
      arg[i]=data[a+18*n]+256*data[a+19*n]
      if(!(i%4)){
        const o=i*1.5
        ix[o]=i;ix[o+1]=i+2;ix[o+2]=i+1;ix[o+3]=i;ix[o+4]=i+3;ix[o+5]=i+2
      }
    }
    start+=20*n
    return {id,p,normal,col,uv,mat,arg,ix}
  })
  if(start!==data.length)throw Error('Damaged sector '+url)
  return result
}
if(typeof document==='undefined'){
 const jobs=new Map()
 self.onmessage=async({data:{id,url,cells}})=>{
   if(!url)return jobs.get(id)?.abort()
   const ctl=new AbortController();jobs.set(id,ctl)
   try{
     const result=await unpack(url,cells,ctl.signal)
     postMessage({id,result},result.flatMap(x=>Object.values(x).filter(ArrayBuffer.isView).map(a=>a.buffer)))
   }catch(e){postMessage({id,error:String(e)})}finally{jobs.delete(id)}
 }
}
