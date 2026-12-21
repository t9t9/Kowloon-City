"""Pack selected native PBR layers at 2048 px for desktop ULTRA.
Run from Kowloon-City after assets.py. No added third-party materials.
"""
from pathlib import Path
from PIL import Image
from concurrent.futures import ThreadPoolExecutor
import numpy as np

here = Path(__file__).resolve().parent
dst = here / 'dist' / 'surfaces'
src = here.parent / 'Godot' / 'assets'
dst.mkdir(parents=True,exist_ok=True)
size = (2048,2048)

def pack(entry):
    index, name = entry
    suffixes = ('-Diffuse','-nor_gl','-arm') if index == 6 else ('_color','_normal','_arm')
    def read(suffix):
        with Image.open(src / (name+suffix+'.jpg')) as img:
            return img.convert('RGB').resize(size,Image.Resampling.LANCZOS)
    color, normal, arm = map(read,suffixes)
    # Bake only fine crevice occlusion. Coarse access and directional shadows
    # are evaluated in the runtime shaders. Color samples decode approximately
    # by squaring, so the stored multiplier is the square root.
    ao = np.asarray(arm.getchannel('R'),np.float32)/255.
    shaded = np.rint(np.asarray(color)*np.sqrt(.4+.6*ao[:,:,None])).astype(np.uint8)
    data = Image.merge('RGB',(normal.getchannel('R'),normal.getchannel('G'),arm.getchannel('G')))
    for prefix, image, quality in [('c',Image.fromarray(shaded),92),('n',data,94)]:
        image.save(dst / f'{prefix}{index}.webp',format='WEBP',quality=quality,method=5)

if __name__ == '__main__':
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(pack,[(0,'pbr/damp'),(1,'pbr/render'),(2,'pbr/oxide'),(6,'worn_asphalt')]))
    print('2K material bytes',sum(f.stat().st_size for f in dst.glob('*.webp')))
