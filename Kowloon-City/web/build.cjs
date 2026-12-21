const fs=require('node:fs'),path=require('node:path')
process.chdir(__dirname)
const packed='../../docs'
fs.mkdirSync('dist',{recursive:true})
if(!fs.existsSync('dist/data/world.json')&&fs.existsSync(packed+'/data/world.json'))fs.cpSync(packed,'dist',{recursive:true,filter:src=>!['app.js','index.html','decode.js'].includes(path.basename(src))})
for(const asset of ['data/base.bin','walk.wasm','market.webp'])
 if(!fs.existsSync('dist/'+asset))throw Error('Missing exported game data '+asset)
require('esbuild').buildSync({entryPoints:['app.js','decode.js'],bundle:true,loader:{'.vert':'text','.frag':'text'},target:'es2022',outdir:'dist',minify:true,legalComments:'eof'})
fs.copyFileSync('index.html','dist/index.html')
fs.writeFileSync('dist/.nojekyll','')
fs.copyFileSync('node_modules/three/LICENSE','dist/Three-LICENSE.txt')


