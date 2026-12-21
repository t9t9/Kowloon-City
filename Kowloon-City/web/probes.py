"""Bake static Occlusion & Emissive voxels at 0.5 m for the WebGPU light transport pass.
Run this after pack.py. Keep a repeatable format independent of runtime LOD residency.
"""
import gzip
from pathlib import Path
import numpy as np, json

root=Path(__file__).resolve().parent/'dist/data'
world=json.loads((root/'world.json').read_text('utf8'))
raw=gzip.decompress((root/'base.bin').read_bytes())
dims=np.array([256,80,144])
origin=np.array([128,4,72],dtype=np.float32)
cells=np.zeros((int(dims.prod()),4),dtype=np.uint8)
offset=0
# Sort by opacity/emission so luminous panes are not overwritten by coincident walls.
surfaces=[]
for key,n,x,y,z,w,h,d,size in world['cells']:
    if 1000000<=key<3000000:continue
    data=np.frombuffer(raw,'u1',n*20,offset=offset).reshape(20,n).T.copy()
    offset+=20*n
    if key>=3000000:continue
    low=np.array([x,y,z],dtype=np.float32)
    scale=np.array([w,h,d],dtype=np.float32)/65535
    p=(data[:,:6].view('<u2')*scale+low).reshape(-1,4,3)*2+origin
    m=data[::4,13]
    eligible=np.isin(m,[0,1,2,4,5,6,7,8,10,12,13,15,17,18,19,20,26,28,30,31,33,35,39])|(m>=64)
    keep=eligible & np.all(p.max(1)>=0,1) & np.all(p.min(1)<dims,1)
    if not keep.any():continue
    c=data[::4,9:12].astype(np.float32)/255
    energy=data[::4,18:20].view('<f2').ravel().astype(np.float32)
    uv=data[::4,14:18].view('<f2').astype(np.float32)
    order=np.floor(uv[:,0]*4)+4*np.floor(uv[:,1]*4)
    lit=(m==7)|(m==4)|(m==19)|(m>=64)
    L=c**2.2
    L[m==7]*=1.25
    L[m==4]*=np.clip(energy[m==4,None]*.46,.25,4.)
    L[m==19]*=.72
    room=np.where(order[:,None]<8,[1.,.53,.23],[.43,.78,1.])
    room*=np.where(order[:,None]>=12,.009,energy[:,None]*.118)
    room[(m==85)|(m>=109)]=[.31,.192,.082]
    L[m>=64]=room[m>=64]
    # 0 empty, 1 opaque, 255 emissive. Encode HDR emitters up to 4.0.
    color=np.empty((len(p),4),dtype='u1')
    color[:,:3]=np.round(255*np.sqrt(np.clip(L/np.where(lit[:,None],4.,1.),0,1)))
    color[:,3]=np.where(lit,255,1)
    surfaces.append((p[keep],color[keep]))
assert offset==len(raw)
p,c=[np.concatenate(col) for col in zip(*surfaces)]
# Sample along each axis with a subvoxel pitch. Limit memory for large floor plates.
for luminous in [False,True]:
    mask=(c[:,3]>1)==luminous
    a,b,d=p[mask,0],p[mask,1]-p[mask,0],p[mask,3]-p[mask,0]
    rgb=c[mask]
    steps=np.ceil(np.stack([np.linalg.norm(b,axis=1),np.linalg.norm(d,axis=1)],1)*1.8).astype(int).clip(1,750)
    count=steps.prod(1)
    for lo,hi in zip([0,64,512,4096],[64,512,4096,1000000]):
        ids=np.flatnonzero((count>lo)&(count<=hi))
        chunk=max(1,1500000//hi)
        for start in range(0,len(ids),chunk):
            k=ids[start:start+chunk]
            j=np.repeat(k,count[k])
            index=np.arange(len(j))-np.repeat(count[k].cumsum()-count[k],count[k])
            u=((index%steps[j,0]+.5)/steps[j,0]).astype('f4')
            v=((index//steps[j,0]+.5)/steps[j,1]).astype('f4')
            xyz=np.floor(a[j]+u[:,None]*b[j]+v[:,None]*d[j]).astype('i4')
            valid=((xyz>=0)&(xyz<dims)).all(1)
            x,y,z=xyz[valid].T
            cells[x+256*(y+80*z)]=rgb[j[valid]]
payload=gzip.compress(cells.tobytes(),compresslevel=7,mtime=0)
(root/'lighting.bin').write_bytes(payload)
print('Voxel count, lit, compressed bytes:',(cells[:,3]>0).sum(),(cells[:,3]>1).sum(),len(payload))
