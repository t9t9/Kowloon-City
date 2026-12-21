// Capture the live Chrome canvas and Web Audio output. Run from Kowloon-City.
const {chromium}=require('playwright-core'),fs=require('node:fs')
const out=process.env.KOWLOON_CAPTURE_DIR||'build/webMedia'
fs.mkdirSync(out,{recursive:true})
;(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--enable-gpu','--ignore-gpu-blocklist']})
 try{
  const p=await browser.newPage({viewport:{width:1920,height:1080},acceptDownloads:true})
  p.on('console',msg=>{if(msg.type()==='error'||msg.type()==='warning')console.log(msg.text().slice(0,540))})
  p.on('pageerror',e=>console.error(e.message))
  await p.addInitScript(()=>{
    const connect=AudioNode.prototype.connect
    AudioNode.prototype.connect=function(dest,...args){
      if(dest===this.context.destination){
        window.bus??=this.context.createMediaStreamDestination()
        connect.call(this,window.bus)
      }
      return connect.call(this,dest,...args)
    }
  })
  await p.goto(process.argv[2]||'http://127.0.0.1:8756/')
  const wait=ms=>p.waitForTimeout(ms),press=k=>p.keyboard.press(k)
  await p.waitForSelector('#load',{state:'hidden',timeout:60000})
  if(await p.locator('#quality').inputValue()!=='ULTRA')throw Error('Expected ULTRA on first load')
  await wait(2800)
  await p.screenshot({path:out+'/title.jpg',quality:95})
  await p.click('#play')
  await p.addStyleTag({content:'#menu,#note {display:none!important}'})
  const shot=async(i,ms=1800)=>{
    await wait(ms)
    console.log(i,await p.locator('#fps').textContent(),await p.locator('#game').getAttribute('data-position'))
    await p.screenshot({path:out+'/'+String(i).padStart(2,'0')+'.jpg',quality:94})
  }
  await shot(1)
  await press('F10');await wait(650)
  if(!process.argv.includes('stills')){
   await p.evaluate(()=>{
     const canvas=document.querySelector('canvas'),video=canvas.captureStream(30)
     video.addTrack(window.bus.stream.getAudioTracks()[0])
     const m=new MediaRecorder(video,{mimeType:'video/webm;codecs=vp9,opus',videoBitsPerSecond:22000000})
     const chunks=[]
     m.ondataavailable=e=>chunks.push(e.data)
     m.onstop=()=>{
       const a=document.createElement('a')
       a.href=URL.createObjectURL(new Blob(chunks,{type:'video/webm'}));a.download='web.webm';a.click()
     }
     m.start(1000);setTimeout(()=>m.stop(),20500)
   })
   const dl=p.waitForEvent('download',{timeout:32000})
   await shot(2,2100)
   await shot(3,7600)
   await shot(4,6800)
   await (await dl).saveAs(out+'/web.webm')
  }
  await press('3');await shot(5)
  await press('5');await shot(6)
  await press('6');await shot(7)
  await press('c');await shot(8)
  await press('c');await press('c');await shot(9)
  await press('c');await press('c');await shot(10)
  await press('v');await shot(11)
  await press('b');await press('b');await press('b');await shot(12)
 }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1})
