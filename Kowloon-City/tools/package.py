"""Stage the same PCK for the stock and the NVIDIA-RTX build."""
from pathlib import Path
from zipfile import ZipFile
import hashlib,shutil,sys
root=Path(__file__).resolve().parents[1]
build=root/'build'
out=root/'Windows'
def check(path,digest):
    with path.open('rb') as f:
        if hashlib.file_digest(f,'sha256').hexdigest()!=digest: raise RuntimeError('Bad download '+path.name)
shutil.copy2(root/'Godot/bin/kowloon.dll',out/'kowloon.dll')
if '--standard' in sys.argv:
    if (out/'Kowloon-RTX.exe').is_file():
        shutil.copyfile(out/'Kowloon-City.pck',out/'Kowloon-RTX.pck')
    sys.exit(0)
src=build/'godot-49a825dc52c0f1892ff5ce5cdbbe7572c638d41a'
check(build/'sl.zip','b0cc810c86b0335d4fd76a02d35fff53e528d2fb66c29860565130f76c9383b0')
with ZipFile(build/'sl.zip') as z:
    for f in z.namelist():
        name=Path(f).name
        if f in ['license.txt','3rd-party-licenses.md'] or (f.startswith('bin/x64/') and f.count('/')==2 and
           (name.endswith('.txt') or name in ['nvngx_dlss.dll','nvngx_dlssd.dll','nvngx_dlssg.dll','sl.common.dll','sl.dlss_d.dll','sl.dlss.dll','sl.dlss_g.dll','sl.interposer.dll','sl.nis.dll','sl.pcl.dll','sl.reflex.dll','NvLowLatencyVk.dll'])):
            (out/('Streamline-'+name if f.count('/')==0 else name)).write_bytes(z.read(f))
shutil.copy2(src/'bin/godot.windows.template_release.x86_64.exe',out/'Kowloon-RTX.exe')
shutil.copy2(src/'LICENSE.txt',out/'NVIDIA-Godot-LICENSE.txt')
shutil.copy2(src/'COPYRIGHT.txt',out/'NVIDIA-Godot-COPYRIGHT.txt')
# Each player finds the companion pack bearing its own executable name.
shutil.copyfile(out/'Kowloon-City.pck',out/'Kowloon-RTX.pck')
