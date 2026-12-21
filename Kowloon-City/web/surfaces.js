// Decode the optional full-resolution material set off the render thread.
// One transferable array, at most two live decoders, no retained bitmaps.
self.onmessage=async({data:{names,size}})=>{
  try{
    const bytes=size*size*4,out=new Uint8Array(bytes*names.length)
    let next=0
    async function processImages(){
      const ctx=new OffscreenCanvas(size,size).getContext('2d',{willReadFrequently:true})
      while(next<names.length){
        const index=next++,url=names[index]+'.webp'
        const response=await fetch(url,{priority:'low'})
        if(!response.ok)throw Error(url+' '+response.status)
        const image=await createImageBitmap(await response.blob(),{colorSpaceConversion:'none'})
        ctx.drawImage(image,0,0,size,size)
        image.close()
        out.set(ctx.getImageData(0,0,size,size).data,bytes*index)
      }
    }
    await Promise.all([processImages(),processImages()])
    postMessage({out},[out.buffer])
  }catch(e){postMessage({error:e.message})}
}
