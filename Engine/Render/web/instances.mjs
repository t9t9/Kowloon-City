// Each record is a column-major transform and a linear RGB triplet.
export function unpack(records,lod){
  if(records.length%19)throw Error('Invalid instance record');
  const matrices=new Float32Array(records.length/19*16),colors=new Float32Array(records.length/19*3);
  let n=0;
  for(let i=0;i<records.length;i+=19){
    if(lod){
      const size=Math.hypot(records[i],records[i+1],records[i+2],records[i+4],records[i+5],
        records[i+6],records[i+8],records[i+9],records[i+10]);
      if(size<(lod===1?.52:1.35))continue;
    }
    matrices.set(records.subarray(i,i+16),16*n);
    colors.set(records.subarray(i+16,i+19),3*n++);
  }
  return {matrices:matrices.slice(0,16*n),colors:colors.slice(0,3*n)};
}
export function parser(source){
  let worker,serial=0;
  const jobs=new Map();
  function fallback(){
    worker?.terminate();worker=null;
    for(const job of jobs.values())job.resolve(unpack(job.data,job.lod));
    jobs.clear();
  }
  if(source&&typeof Worker!=='undefined'){
    const url=URL.createObjectURL(new Blob([source],{type:'text/javascript'}));
    try{
      worker=new Worker(url);
      worker.onerror=e=>{e.preventDefault();fallback()};
      worker.onmessage=({data})=>{
        const job=jobs.get(data.id);
        if(job){jobs.delete(data.id);job.resolve(data.result)}
      };
    }catch{fallback()}finally{URL.revokeObjectURL(url)}
  }
  return {
    get threaded(){return !!worker},
    parse(data,lod,signal){
      signal.throwIfAborted();
      if(!worker)return Promise.resolve(unpack(data,lod));
      const id=++serial;
      return new Promise((resolve,reject)=>{
        jobs.set(id,{resolve,data,lod});
        signal.addEventListener('abort',()=>{jobs.delete(id);reject(signal.reason)},{once:true});
        const copy=data.slice();
        worker.postMessage({id,records:copy,lod},[copy.buffer]);
      });
    },
    dispose:fallback
  };
}
