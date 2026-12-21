// Real inputs, measured RAF intervals, and identical fixed-camera shots on both builds.
const {chromium}=require('playwright-core')
const fs=require('node:fs'),assert=require('node:assert/strict')
;(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--enable-gpu','--ignore-gpu-blocklist']})
 try{
 const label=process.argv[2]||'ultra',out='build/ultra/'+label
 const url=process.argv[3]||'http://127.0.0.1:8756/'
 const quick=process.argv.includes('--quick')
 fs.mkdirSync(out,{recursive:true})
 const page=await browser.newPage({viewport:{width:1920,height:1080}})
 const errors=[],log=[],stage=performance.now()
 let warnings=0
 page.on('pageerror',e=>{if(errors.length<5)console.error(e);errors.push(e.message)})
 page.on('response',r=>{if(r.status()>=400){console.error('HTTP',r.status(),r.url());errors.push(r.url())}})
 page.on('console',m=>{
   if(m.type()==='error')errors.push(m.text())
   if(['error','warning'].includes(m.type())&&warnings++<4)console.log(m.type(),m.text().slice(0,1100))
 })
 const wait=ms=>page.waitForTimeout(ms),key=k=>page.keyboard.press(k)
 const shot=async(name,ms=2550)=>{
   await wait(ms)
   const info=await page.evaluate(()=>({stats:document.querySelector('#fps').textContent,...document.querySelector('canvas').dataset}))
   console.log(name,info.stats,info.position)
   log.push({name,...info})
   await page.screenshot({path:out+'/'+name+'.jpg',quality:96})
   if(errors.length)throw Error(errors[0])
 }
 const benchmark=async(name)=>{
   const stats=await page.evaluate(()=>new Promise(resolve=>{
     const times=[]
     function sample(t){
       times.push(t)
       if(t-times[0]<2050)requestAnimationFrame(sample)
       else {
         const intervals=times.slice(1).map((e,i)=>e-times[i]).sort((a,b)=>a-b)
         resolve({n:intervals.length,average:(t-times[0])/intervals.length,p95:intervals[Math.floor(intervals.length*.95)],hud:document.querySelector('#fps').textContent})
       }
     }
     requestAnimationFrame(sample)
   }))
   log.push({name,...stats});console.log(name,JSON.stringify(stats))
 }
 await page.goto(url,{waitUntil:'domcontentloaded'})
 await page.waitForSelector('#load',{state:'hidden',timeout:60000})
 const initial=await page.locator('#quality').inputValue()
 const ready=Math.round(performance.now()-stage)
 console.log('Ready',ready,'ms | default',initial,await page.locator('#game').getAttribute('data-lighting'),await page.locator('#game').getAttribute('data-bake-ms'))
 log.push({initial,ready})
 if(label!=='baseline')assert.equal(initial,'ULTRA')
 if(!quick)await shot('title',2250)
 await page.click('#play')
 await shot('market',quick?2000:3000)
 if(!quick){
   await benchmark('market-fixed')
   await page.keyboard.down('w');await benchmark('market-walk');await page.keyboard.up('w')
   await shot('alley',550)
   await key('5');await shot('bridge')
   await key('6');await shot('home')
   await key('0');await shot('lane')
 }
 await key('3');await shot('court',quick?1200:2600)
 await key('c');await shot('facade',quick?1500:2700)
 if(!quick){
   await key('c');await shot('balcony')
   await key('v');await shot('aerial')
   await key('Shift+c');await shot('pharmacy')
   await key('F10');await shot('bus',2600)
   await benchmark('orbit')
   await key('Escape');await page.selectOption('#quality','AUTO');await page.click('#resume')
   await shot('auto',1200)
   await key('Escape');await page.selectOption('#quality','PERF');await page.click('#resume')
   await key('1');await shot('perf',2400)
   await key('Escape');await page.selectOption('#quality','ULTRA');await page.click('#resume')
   await shot('restored',1400)
 }
 fs.writeFileSync(out+'/metrics.json',JSON.stringify(log,null,2))
 assert.equal(errors.length,0)
 } finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1})
