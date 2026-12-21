"""Fetch individually credited CC0 models used as props and residents."""
import re, json, subprocess, hashlib, concurrent.futures
from pathlib import Path
root=Path(__file__).resolve().parents[1]
dest=root/'Godot'/'props'
dest.mkdir(exist_ok=True)
SLUGS="""chinese-man-in-casual-clothes chinese-woman-in-casual-clothes man-holding-umbrella realistic-old-man street-vendor-with-fruit-cart old-man-sitting-on-bench chinese-man-in-tang-suit man-in-raincoat young-man-in-white-t-shirt woman-with-shopping-bags 
bamboo-steamer electric-table-fan hand-truck plain-cardboard-box red-plastic-crate rice-cooker classic-roadster-bicycle mint-green-retro-scooter potted-ficus-tree banyan-tree""".split()
def geturl(url):
    return subprocess.check_output(['curl.exe','--fail','--location','--silent','--show-error','--retry','2','--max-time','60',url])
def prop(key):
    page='https://mint.gg/free-3d-models/'+key
    html=geturl(page).decode('utf8')
    if 'CC0' not in html:raise ValueError(key)
    link=re.search(r'"contentUrl":"(https://(?:cdn\.mint\.gg/owned-artifacts/[a-f0-9]{64}|mint\.gg/examples/library-imports/[a-z0-9\-]+\.glb))"',html)[1]
    p=dest/(key+'.glb')
    if not p.exists():p.write_bytes(geturl(link))
    b=p.read_bytes()
    if b[:4]!=b'glTF' or int.from_bytes(b[8:12],'little')!=len(b): raise ValueError(key)
    checks=root/'tools'/'props.sha256.json'
    if checks.exists() and json.loads(checks.read_text())[key]!=hashlib.sha256(b).hexdigest():raise ValueError('unexpected hash for '+key)
    data=json.loads(b[20:20+int.from_bytes(b[12:16],'little')])
    print(key,[(i.get('min'),i.get('max')) for i in data['accessors'] if 'min' in i and i['type']=='VEC3'][:1],len(data.get('skins',[])), flush=True)
    return (key,page,link)
with concurrent.futures.ThreadPoolExecutor(5) as pool:
    props=list(pool.map(prop,SLUGS))
(root/'props.md').write_text('# Mint · CC0 1.0\n\n'+'\n'.join(f'- [{k}]({s}) · [GLB]({d})' for k,s,d in props)+'\n','utf8')
