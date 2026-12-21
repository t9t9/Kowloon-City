"""Create and integrity-check the Windows runtime archive."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
folder = root / 'Windows'
dest = root / 'Kowloon-City-Win64.zip'
members = sorted(p for p in folder.iterdir() if p.is_file()
                 and p.suffix.lower() in {'.exe', '.dll', '.pck', '.txt', '.md'})
required = {'Kowloon-City.exe', 'Kowloon-City.pck', 'kowloon.dll',
            'THIRD_PARTY.txt', 'Play.txt', 'Materials.txt', 'props.md'}
if (folder / 'Kowloon-RTX.exe').is_file():
    required.update({'Kowloon-RTX.exe', 'Kowloon-RTX.pck', 'sl.interposer.dll',
                     'nvngx_dlss.dll', 'nvngx_dlssd.dll', 'NVIDIA-Godot-LICENSE.txt',
                     'Streamline-license.txt', 'nvngx_dlss.license.txt'})
missing = required - {p.name for p in members if p.stat().st_size}
if missing:
    raise RuntimeError(f'Missing {missing}')
tmp = dest.with_suffix('.zip.part')
with ZipFile(tmp, 'w', ZIP_DEFLATED, compresslevel=4) as package:
    for path in members:
        package.write(path, 'Kowloon-City/' + path.name)
with ZipFile(tmp) as package:
    bad = package.testzip()
    if bad:
        raise RuntimeError(f'CRC failed for {bad}')
tmp.replace(dest)
print(dest.name, len(members), 'files', dest.stat().st_size, 'bytes, CRC OK')
