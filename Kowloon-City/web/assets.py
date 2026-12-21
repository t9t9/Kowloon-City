from pathlib import Path
import numpy as np, json, gzip,io,struct,shutil,subprocess
from PIL import Image
root=Path(__file__).resolve().parent
a=root.parent/'Godot/assets'
d=root/'dist'
def save(img,path,size,q=88):
 img.thumbnail((size,size),Image.Resampling.LANCZOS)
 img.save(d/(path+'.webp'),quality=q,method=4)
for i,stem in enumerate(['pbr/damp','pbr/render','pbr/oxide','pbr/iron','pbr/ceramic','pbr/wood','worn_asphalt','aerial_grass_rock','rock_face_03','concrete']):
 names=['_color','_normal','_arm'] if i<6 else (['-Diffuse','-nor_gl','-arm'] if i==6 else (['_Diffuse','_nor_gl','_arm'] if i==9 else ['_diff_2k','_nor_gl_2k','_arm_2k']))
 for k,suffix in enumerate(names):
  img=Image.open(a/(stem+suffix+'.jpg')).convert('RGB')
  if k==0:save(img,f'c{i}',1024,85)
  if k==1:norm=img
  if k==2:
   r,g,_=norm.split()
   save(Image.merge('RGB',(r,g,img.getchannel('G').resize(r.size))),f'n{i}',1024,90)
for name in ['tonglau','boards','neon','inscriptions','posters','shops','sprays','room_probes','shop_probes']:
 save(Image.open(a/(name+'.png')),name,4096 if 'probes' in name or name=='boards' else 2048,92)
for f in (a/'../props').glob('*.glb'):
 b=f.read_bytes()
 h=struct.unpack_from('I',b,12)[0]
 j=json.loads(b[20:20+h])
 def view(id):
  v=j['bufferViews'][id];start=28+h+v.get('byteOffset',0)
  return b[start:start+v['byteLength']]
 def get(id):
  spec=j['accessors'][id]
  dt={5123:'<u2',5125:'<u4',5126:'<f4',5121:'u1'}[spec['componentType']]
  width={'VEC3':3,'VEC2':2,'SCALAR':1}[spec['type']]
  step=np.dtype(dt).itemsize
  return np.ndarray((spec['count'],width),dt,view(spec['bufferView']),offset=spec.get('byteOffset',0),strides=(j['bufferViews'][spec['bufferView']].get('byteStride',width*step),step))
 data=[];idx=[];base=0
 for mesh in j['meshes']:
  for part in mesh['primitives']:
   t=part['attributes'];p,n,uv=[get(t[key]) for key in ('POSITION','NORMAL','TEXCOORD_0')]
   data.append(np.hstack([p,n,uv]))
   idx.append(base+get(part['indices']).astype('u4').ravel())
   base+=len(p)
 data=np.vstack(data);idx=np.concatenate(idx)
 t=j['textures'][j['materials'][0]['pbrMetallicRoughness']['baseColorTexture']['index']]
 ix=t.get('source',t.get('extensions',{}).get('EXT_texture_webp',{}).get('source'))
 img=Image.open(io.BytesIO(view(j['images'][ix]['bufferView'])))
 save(img,f.stem,768)
 (d/(f.stem+'.bin')).write_bytes(gzip.compress(struct.pack('<I',len(data))+data.astype('<f4').tobytes()+idx.astype('<u4').tobytes(),mtime=0))
for f in a.glob('*.wav'):
 subprocess.run(['ffmpeg','-v','error','-y','-i',f,'-c:a','libmp3lame','-q:a','3',d/(f.stem+'.mp3')],check=True)
subprocess.run(['ffmpeg','-v','error','-y','-i',a/'nocturne.ogg','-q:a','3',d/'nocturne.mp3'],check=True)
shutil.copy(a/'KaiTakBrush.ttf',d)
shutil.copy(root/'node_modules/three/LICENSE',d/'Three-LICENSE.txt')
for name in ['Materials.txt','props.md']:shutil.copy(root.parent/name,d)
cover=root.parent/'build/publishKowloon/shots/06.png'
if cover.exists():save(Image.open(cover),'market',1920,90)
else:shutil.copy(root.parent.parent/'docs/market.webp',d)

