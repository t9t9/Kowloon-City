"""Bake the native C++ district into additive, independently decompressible web cells."""
from pathlib import Path
import numpy as np, json,gzip,struct,collections,re
from concurrent.futures import ThreadPoolExecutor
root=Path(__file__).resolve().parent
raw=root.parent/'build/webraw'
dst=root/'dist/data'
dst.mkdir(exist_ok=True,parents=True)
meta=json.loads((raw/'scene.json').read_text())
parts=meta.pop('parts')
meta['people']=json.loads((raw/'people.json').read_text())
def cameras(n,start):
 s=(root.parent/'Godot'/n).read_text('utf8').split(start)[1].split('\n]')[0]
 return [(re.findall(r'-?(?:\d+\.?\d*|\.\d+)|true|false|ORBIT|DOLLY|JIB|TRUCK',l.split('"')[0].replace('Vector3','')) + re.findall('"([^"]+)"',l)) for l in s.splitlines() if l.strip().startswith('[')]
for k,file,start in [('route','city.gd','const ROUTE = ['),('views','architecture.gd','const VIEWS=['),('tour','cinema.gd','const SHOTS=[')]:
 meta[k]=[]
 for r in cameras(file,start):
  vals=[float(n) if re.fullmatch(r'[-.0-9]+',n) else n for n in r]
  if k!='tour':vals=vals[:(6 if k=='route' else 7)]+([int(vals[7]=='true')] if k=='views' else [])+[r[-1]]
  meta[k].append(vals)
# Regular half-metre surface grid for pedestrian terrain. Preserve the native diagonal.
t=np.fromfile(raw/'terrain','<f4').reshape(-1,3)
from scipy.interpolate import RegularGridInterpolator
x,z=np.unique(t[:,0]),np.unique(t[:,2])
a=np.zeros((len(z),len(x)))
a[np.searchsorted(z,t[:,2]),np.searchsorted(x,t[:,0])]=t[:,1]
zq,xq=np.mgrid[-73:110.1:.5,-117:105.1:.5]
a=RegularGridInterpolator((z,x),a,bounds_error=False,fill_value=0)((zq,xq))
(dst/'grade.bin').write_bytes(gzip.compress(np.round(a.clip(-30,32)*1000).astype('<i2').tobytes(),mtime=0))
cells=collections.defaultdict(list)
with (raw/'mesh').open('rb') as f:
 for nv,ni,kind,detail in parts:
  def read(n):return np.fromfile(f,'<f4',nv*n).reshape(-1,n)
  p,n,c,uv,m=read(3),read(3),read(4),read(2),read(2)
  ix=np.fromfile(f,'<i4',ni)
  if kind==2:
   q=ix.reshape(-1,12)[:,[0,1,2,5]]
   p,n,c,uv,m=[v[q.ravel()] for v in (p,n,c,uv,m)]
  if kind==2:m[:,1]=m[:,0]
  if kind in (2,3):m[:,0]=48+kind
  if kind==1:m[:,0]+=64
  v=p.reshape(-1,4,3)
  center=v.mean(1)
  area=np.linalg.norm(np.cross(v[:,1]-v[:,0],v[:,3]-v[:,0]),axis=1)
  # Shell, neighbourhood, local detail. Keep all faces of the same material together.
  level=np.where(area>.42,0,np.where(area>.024,1,2))
  if kind==1:level[:]=0
  if kind==2:level[:]=1 if not detail else 2
  if kind==3:level[:]=1 if detail else 0
  if kind==0:
   material=m[::4,0]
   level[np.isin(material,[36,37,38,40,42,43])]=0
   level[((material==44)|(material==41))&(area>.044)]=0
   level[((material==1)|(material==2)|(material==26)|(material==31)|(material==25))&(area>.165)]=0
  if kind==4:level[:]=3
  level[(m[::4,0]==4)|(m[::4,0]==7)]=0 if kind!=4 else 3
  step=np.take([36,26,16,1000],level)
  u=np.floor((center[:,0]+step*.5)/step).astype(int)
  w=np.floor((center[:,2]+step*.5-18)/step).astype(int)
  y=np.where(level>0,np.clip(np.floor(center[:,1]/18),0,2),0).astype(int)
  key=level*1000000+(u+50)*10000+(w+50)*10+y
  outer=(np.abs(center[:,0])>70)|(np.abs(center[:,2])>75)
  key[outer]=level[outer]*1000000+500000+((center[outer,0]//76)*1000+(center[outer,2]//76)+400).astype(int)
  if kind==4:key[:]=3500000
  order=key.argsort(kind='stable')
  for ids in np.split(order,np.flatnonzero(np.diff(key[order]))+1):
   idx=(ids[:,None]*4+np.arange(4)).ravel()
   cells[int(key[ids[0]])].append(tuple(v[idx] for v in (p,n,c,uv,m)))
 assert f.read()==b''
base={}
def encode(key):
 p,n,c,uv,m=[np.concatenate(row) for row in zip(*cells[key])]
 lo=p.min(0); size=np.maximum(p.max(0)-lo,.001)
 b=np.empty((len(p),20),dtype='u1')
 b[:,:6]=np.round((p-lo)/size*65535).astype('<u2').view('u1')
 b[:,6:9]=np.round(n*127).astype('i1')
 b[:,9:13]=np.round(c.clip(0,1)*255)
 b[:,13]=np.round(m[:,0])
 b[:,14:18]=uv.astype('<f2').view('u1')
 b[:,18:]=m[:,1:].astype('<f2').view('u1')
 payload=gzip.compress(b.T.tobytes(),compresslevel=5,mtime=0)
 if key//1000000 in (0,3): base[key]=b.T.tobytes()
 else:(dst/f'{key}.bin').write_bytes(payload)
 return [key,len(p),*map(float,lo),*map(float,size),len(payload)]
with ThreadPoolExecutor(8) as pool:meta['cells']=list(pool.map(encode,sorted(cells)))
for i in range(4):
 rows=[r for r in meta['cells'] if r[0]//1000000==i]
 print(i,len(rows),sum(r[1] for r in rows),sum(r[-1] for r in rows))
def rounded(obj):
 if isinstance(obj,float):return round(obj,6)
 if isinstance(obj,list):return list(map(rounded,obj))
 return obj
(dst/'world.json').write_text(json.dumps({k:rounded(v) for k,v in meta.items()},ensure_ascii=False,separators=(',',':')),encoding='utf8')

(dst/'base.bin').write_bytes(gzip.compress(b''.join(base[k] for k in sorted(base)),compresslevel=6,mtime=0))


