"""Pack eight 1024px cubemaps with two foreground layers. Requires Pillow."""
import sys
from pathlib import Path
from PIL import Image

root = Path(__file__).resolve().parents[1]
shops = '--shops' in sys.argv
source = root/'build'/'rooms'/('retail' if shops else 'faces')
dest = root/'Godot'/'assets'/('shop_probes.png' if shops else 'room_probes.png')
size = 1024
atlas = Image.new('RGBA', (8*size,8*size))
for room in range(8):
    for face in range(8):
        with Image.open(source/f'{room}_{face}.png') as texture:
            assert texture.size==(size,size),(room,face,texture.size)
            alpha = texture.convert('RGBA').getchannel('A').getextrema()
            if face<6:
                assert alpha==(255,255),(room,face,alpha)
            else:
                assert alpha==(0,255),(room,face,alpha)
            atlas.paste(texture,(size*face,size*room))
# Godot may be watching the assets directory while a large atlas is encoded.
temporary = dest.with_suffix('.png.part')
atlas.save(temporary,format='PNG')
temporary.replace(dest)
print(dest, dest.stat().st_size, 'bytes')

