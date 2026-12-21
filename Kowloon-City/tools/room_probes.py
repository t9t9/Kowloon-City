"""Bake the Kowloon room cubemaps and two transparent foreground planes.
Blender 5.2 -b --factory-startup -P tools/room_probes.py [-- 0 1 ...]
Use tools/shop_probes.py as the entry point for the shop set.
Run tools/pack_rooms.py after baking. No Blender dependency at runtime.
"""
from pathlib import Path
from math import pi, sin, cos
import random
import sys
import bpy
from mathutils import Matrix, Vector

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'build'/'rooms'/'faces'
OUT.mkdir(parents=True, exist_ok=True)
S = bpy.context.scene
D = bpy.data
R = random.Random()
V = Vector
T = 2*pi
clay, ochre, tea, dark = '994334', 'df9f52', '734333', '381f1a'
jade, mint, zinc, tarnish = '216565', '93c4b2', 'a4a292', '5b5550'
gold, paper, enamel, navy = 'bf8445', 'ffebbc', 'f1e7d3', '2e4351'
red, rose, coal, leaf = 'af221a', 'ca725e', '171417', '277340'
palette = [red, clay, ochre, jade, tea, mint, navy, tarnish, enamel, '395868']
mats = {}
layer = 0
parts = [[], [], []]


def rgb(s):
    return [float(int(s[i:i+2],16)/255)**2.2 for i in (0,2,4)]


def material(code):
    if code in mats:
        return mats[code]
    if isinstance(code, tuple):
        color, energy = code
    else:
        color, energy = code, 0
    m = D.materials.new(color)
    m.use_nodes = True
    nt = m.node_tree
    bs = nt.nodes['Principled BSDF'].inputs
    base = rgb(color)
    bs['Base Color'].default_value = base + [1]
    metal = color in (gold, zinc, tarnish)
    bs['Metallic'].default_value = .62 if metal else 0
    bs['Roughness'].default_value = .34 if metal or color in (jade,enamel) else .61
    if energy:
        bs['Emission Color'].default_value = base + [1]
        bs['Emission Strength'].default_value = energy
    else:
        # World-scale grunge over paint, stretched wood grain and tarnished metal.
        wood = color in (dark,tea,'85533a')
        def node(kind):
            return nt.nodes.new('ShaderNode'+kind)
        coord = node('NewGeometry')
        stretch = node('VectorMath')
        stretch.operation = 'MULTIPLY'
        stretch.inputs[1].default_value = (2,4,47) if wood else (1,1,1)
        nt.links.new(coord.outputs[0], stretch.inputs[0])
        noise = node('TexNoise')
        noise.inputs['Scale'].default_value = 3.8
        noise.inputs['Detail'].default_value = 5
        noise.inputs['Roughness'].default_value = .72
        nt.links.new(stretch.outputs[0], noise.inputs[0])
        ramp = node('ValToRGB')
        for elem, pos, gain in zip(ramp.color_ramp.elements,[.29,.68],[.38,1.28]):
            elem.position = pos
            elem.color = [a*gain for a in base]+[1]
        nt.links.new(noise.outputs[0], ramp.inputs[0])
        nt.links.new(ramp.outputs[0], bs['Base Color'])
        bump = node('Bump')
        bump.inputs['Strength'].default_value = .28
        bump.inputs['Distance'].default_value = .007 if not wood else .002
        nt.links.new(noise.outputs[0], bump.inputs['Height'])
        nt.links.new(bump.outputs[0], bs['Normal'])
    mats[code] = m
    return m


def obj(data, xyz):
    o = D.objects.new('Room',data)
    S.collection.objects.link(o)
    o.location = xyz
    return o


def mesh(xyz, vertices, faces, color, bevel=0):
    geo = D.meshes.new('Fittings')
    geo.from_pydata(vertices, [], faces)
    o = obj(geo,xyz)
    geo.materials.append(material(color))
    if bevel:
        mod = o.modifiers.new('Round edges','BEVEL')
        mod.width,mod.segments = bevel, 3
        mod.harden_normals = True
    parts[layer].append(o)
    return o


def box(x,y,z,w,d,h,col,b=.0,ry=0):
    v = [(i*w*.5, j*d*.5, k*h*.5) for k in (-1,1) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]
    faces = [(3,2,1,0),(4,5,6,7)]+[(i,(i+1)%4,(i+1)%4+4,i+4) for i in range(4)]
    o = mesh((x,y,z),v,faces,col,b)
    o.rotation_euler.y = ry
    return o


def lathe(x,y,z,profile,c,n=32):
    v = [(r*cos(T*i/n),r*sin(T*i/n),h) for r,h in profile for i in range(n)]
    f = [(j*n+i,j*n+(i+1)%n,(j+1)*n+(i+1)%n,(j+1)*n+i)
         for j in range(len(profile)-1) for i in range(n)]
    f += [list(reversed(range(n))), list(range(len(v)-n,len(v)))]
    return mesh((x,y,z),v,f,c)


def rod(a,b,r,c,r2=None,n=16):
    diff = V(b)-V(a)
    o = lathe(*a,[(r,0),(r if r2 is None else r2,diff.length)],c,n)
    o.rotation_euler = diff.to_track_quat('Z','Y').to_euler()
    return o


def ring(x,y,z,r,t,col):
    o=lathe(x,y,z,[(r+t,0),(r,t),(r-t,0),(r,-t),(r+t,0)],col,56)
    o.rotation_euler.x=pi/2


def light(x,y,z,p,c,size):
    l=D.lights.new('Practical','POINT')
    l.energy, l.color, l.shadow_soft_size = p,rgb(c),size
    return obj(l,(x,y,z))


def clock(x,z,y=3.47):
    rod((x,y+.05,z),(x,y,z),.211,dark,n=48)
    rod((x,y,z),(x,y-.01,z),.192,paper,n=48)
    ring(x,y-.015,z,.197,.012,gold)
    for i in range(12):
        a=i*T/12
        box(x+.159*sin(a),y-.023,z+.159*cos(a),.012,.01,.028,coal,0,a)
    for a,l in [(-1.19,.101),(.82,.146)]:
        rod((x,y-.035,z),(x+l*sin(a),y-.035,z+l*cos(a)),.009,coal)


def books(x,y,z,n):
    for i in range(n):
        h, w = R.uniform(.16,.29), R.uniform(.025,.071)
        box(x+w/2,y,z+h/2,w,.184,h,R.choice(palette),.003)
        for pos in (.19,.78):
            box(x+w/2,y-.093,z+h*pos,w*.78,.002,.013,R.choice([paper,gold,dark]))
        x+=w+.002


def jars(x,y,z,n):
    for i in range(n):
        r=R.uniform(.029,.065)
        h=r*R.uniform(2.2,4.2)
        x+=r
        lathe(x,y,z,[(.9*r,0),(r,.015),(r,h*.74),(.56*r,h*.84),(.56*r,h)],R.choice(palette))
        rod((x,y,z+h*.18),(x,y,z+h*.62),r+.001,R.choice([enamel,red,paper]))
        rod((x,y,z+h),(x,y,z+h+.027),r*.65,R.choice([gold,red,coal]))
        x+=r+.023


def plant(x,y,z,s,flowers=False):
    lathe(x,y,z,[(.092*s,0),(.141*s,.213*s),(.156*s,.213*s),(.156*s,.243*s)],R.choice([clay,enamel,jade]))
    for j in range(19):
        a=2.4*j
        tip=V((cos(a)*R.uniform(.10,.36),sin(a)*.116,R.uniform(.29,.73)))
        begin=V((x,y,z+.236*s))
        base=begin+(tip-V((0,0,.236)))*s*.44
        rod(begin,base,.004*s,leaf,n=6)
        end=begin+(tip-V((0,0,.236)))*s
        v=[]
        for k in range(9):
            t=k/8
            p=base.lerp(end,t)+V((0,0,s*.091*sin(t*pi)))
            side=V((.94,.18,-tip.x*1.65))*(.052*s*sin(t*pi))
            v.extend([p-side,p+V((0,-.012*s,0)),p+side])
        mesh((0,0,0),v,[(i,i+1,i+4,i+3) for i in range(24) if i%3<2],R.choice([leaf,'698649','364d25']))
        if flowers and j%3==1:
            for k in range(5):
                offset=V((cos(k*T/5),-.25,sin(k*T/5)))*s*.031
                rod(end,end+offset,.012*s,rose if j%2 else red,.023*s,8)


def cabinet(x,y,z,w,h,col,doors=3,d=.48):
    box(x,y,z+h/2,w,d,h,col,.016)
    box(x,y,z+h,w+.057,d+.064,.052,dark,.009)
    for i in range(doors):
        u=x+w*((i+.5)/doors-.5)
        box(u,y-d/2,z+h/2,w/doors-.022,.04,h-.049,col,.01)
        box(u,y-d/2-.023,z+h/2,w/doors-.085,.015,h-.114,col,.012)
        box(u,y-d/2-.044,z+h*.73,.122,.03,.028,gold,.008)


def fan(x,y,z,s):
    rod((x,y,z),(x,y,z+.054*s),.208*s,jade,.157*s,32)
    rod((x,y,z+.04*s),(x,y,z+.448*s),.061*s,jade,.032*s)
    z+=.46*s
    rod((x,y+.137*s,z),(x,y-.11*s,z),.08*s,jade)
    for i in range(3):
        a=i*T/3+.39
        box(x+.128*s*sin(a),y-.03*s,z+.128*s*cos(a),.119*s,.027*s,.219*s,mint,.013*s,a)
    for i in range(5):
        ring(x,y-.106*s,z,s*(.056+i*.053),s*.006,zinc)
    for i in range(28):
        a=i*T/28
        rod((x,y-.124*s,z),(x+.268*s*sin(a),y-.106*s,z+.268*s*cos(a)),.0038*s,tarnish,n=6)
    rod((x,y-.117*s,z),(x,y-.142*s,z),.059*s,gold,n=24)


def tv(x,y,z):
    box(x,y,z+.324,.864,.461,.622,tea,.033)
    box(x,y-.235,z+.324,.814,.047,.58,coal,.015)
    box(x-.068,y-.251,z+.324,.628,.093,.502,('7196a1',.67),.046)
    for i in range(2):
        rod((x+.318,y-.25,z+.483-i*.12),(x+.318,y-.288,z+.483-i*.12),.045,zinc)
    for i in range(7):
        box(x+.319,y-.26,z+.104+.023*i,.114,.016,.008,tarnish)
    for d in [-1,1]:
        rod((x,y,z+.618),(x+d*.329,y,z+1.03),.006,zinc)


def lamp(x,y,z):
    rod((x,y,z),(x,y,z+.054),.135,tea,.083)
    rod((x,y,z),(x,y,z+.44),.023,gold)
    lathe(x,y,z,[(.214,.296),(.152,.536)],('ffc278',2.3))
    rod((x,y,z+.289),(x,y,z+.307),.217,tea)
    light(x,y,z+.247,12,'ffb459',.14)


def fittings(k):
    # Surface-mounted wiring, an old fuse box and a tear-off calendar.
    for i in range(2):
        x=-.724+.038*i
        rod((x,3.367,2.82),(x,3.367,1.618),.009,tarnish,n=8)
        rod((x,3.367,2.55+i*.065),(1.775,3.367,2.55+i*.065),.012,tea,n=8)
    box(-.676,3.385,1.558,.151,.077,.184,'9f9985',.015)
    for i in range(2):
        box(-.706+i*.056,3.34,1.542,.03,.036,.055,coal,.004)
    if k in (0,2,4,6):
        x=-.401
        box(x,3.45,1.655,.302,.032,.428,red,.007)
        box(x,3.419,1.619,.275,.043,.326,paper,.003)
        for i in range(7):
            for j in range(5):
                box(x-.112+.037*i,3.393,1.743-.052*j,.02,.012,.026,red if i==0 or i==6 else dark)
        for i in range(4):
            box(x-.091+.061*i,3.425,1.817,.035,.013,.039,gold)
    # A high shelf crowded with tea tins, storage boxes and rolled mats.
    box(-1.673,2.052,2.196,.443,1.832,.034,tea)
    for i in range(5):
        y=1.37+i*.337
        h=R.uniform(.17,.326)
        box(-1.688,y,2.213+h*.5,.334,.285,h,R.choice(palette),.013)
        box(-1.508,y,2.212+h*.67,.016,.154,.066,paper)
        box(-1.688,y,2.21+h,.358,.297,.025,tea)
    for y in (.746,2.963):
        for j in range(2):
            x=-1.567+j*.082
            rod((x,y,2.788),(x,y,2.581),.008,tarnish)
    if k%2==0:
        # Bamboo pole and triangular wire hangers above the doorway.
        rod((-1.582,1.104,2.534),(-.139,1.104,2.534),.018,ochre)
        for x in [-1.33,-1.134,-.861]:
            rod((x,1.11,2.802),(x,1.11,2.415),.009,tarnish)
            for d in (-1,1):
                rod((x,1.11,2.415),(x+.208*d,1.11,2.284),.008,tarnish)
            rod((x-.208,1.11,2.284),(x+.208,1.11,2.284),.008,tarnish)
    else:
        # Brackets bolted to the ceiling above the fluorescent fitting.
        for x in (-.423,.544):
            box(x,2.12,2.768,.036,.29,.072,dark,.006)
    for i in range(3):
        a=R.uniform(-.74,.93)
        x=.131+i*.09
        for y in (1.397,2.376):
            rod((x,y,2.847),(a,y-.104,2.789),.011,tarnish)


def room(k):
    wall=['c5ab7f','b3c3a5','d8b895','bdbba7','e1c8ab','b9c9ba','9fac9c','c5c4aa'][k]
    waist=[jade,'96c9bf','874f3f','497877','567a6a','718880','476358',mint][k]
    box(0,1.78,-.055,3.91,3.78,.101,tea)
    for i in range(10):
        for j in range(10):
            box((i-4.5)*.38,(j+.5)*.355,0,.376,.35,.014,[waist,wall][(i+j)%2],.003)
    box(0,1.78,2.907,4,3.75,.115,wall)
    for side in (-1,1):
        box(side*1.95,1.77,1.43,.101,3.68,2.89,wall)
        box(side*1.891,1.77,.563,.025,3.68,1.126,waist)
        box(side*1.875,1.77,1.13,.044,3.68,.038,dark)
        box(side*1.87,1.77,2.754,.12,3.68,.194,tea)
        box(side*1.878,1.77,.062,.051,3.68,.117,dark)
        for h in (2.45,2.51):
            rod((side*1.843,0,h),(side*1.843,3.55,h),.017,tarnish)
        # Cabinets and framed wall hangings on both returns for raking views.
        for i in range(3):
            y=.58+i*.55
            box(side*1.866,y,1.783,.06,.448,.587,dark,.016)
            box(side*1.83,y,1.783,.018,.395,.545,paper)
            box(side*1.816,y,1.804,.016,.325,.407,R.choice(palette))
            for j in range(6):
                box(side*1.805,y-.119+j*.046,1.761,.014,.029,R.uniform(.063,.291),R.choice([paper,gold,clay]))
        for h in (.73,1.21,1.66,2.08):
            box(1.71,2.39,h,.396,.946,.041,tea)
            for i in range(6):
                ht=R.uniform(.14,.365)
                box(1.718,2.045+i*.142,h+.021+ht/2,.198,.113,ht,R.choice(palette),.006)
    for y in (.33,3.47):
        box(0,y,2.791,3.8,.15,.127,tea)
        for i in range(2):
            rod((-1.87,y+i*.054,2.676),(1.87,y+i*.054,2.676),.017,tarnish)
    for i in range(4):
        u=(i-1.5)*.75
        rod((u,.32,2.824),(u,3.5,2.824),.0175,zinc)
    box(0,-.053,1.43,3.91,.103,2.89,waist)
    box(0,3.602,1.43,3.91,.106,2.89,wall)
    box(0,3.54,.551,3.87,.038,1.124,waist)
    box(0,3.532,1.13,3.87,.052,.052,dark)
    box(0,3.533,.062,3.87,.052,.117,dark)
    # Ribbed glass door and transom.
    box(-1.282,3.496,1.243,1.011,.108,2.495,dark,.01)
    box(-1.282,3.429,1.115,.899,.058,2.189,waist,.01)
    for i in range(4):
        box(-1.282+(i-1.5)*.197,3.386,1.572,.166,.039,.873,('bdd2ae',.38),.005)
        box(-1.282+(i-1.5)*.197,3.422,2.346,.166,.029,.165,('d7d4a7',.69))
    rod((-1.02,3.4,1.03),(-1.02,3.321,1.03),.04,gold)
    # A ceiling fitting, brightest when seen from the street below.
    box(.05,2.128,2.779,1.309,.196,.085,tarnish,.01)
    for y in (2.071,2.18):
        rod((-.543,y,2.706),(.643,y,2.706),.024,('ffebcb',6.0))
    light(.08,2.106,2.58,23 if k%2 else 12,'ffedcf',.33)
    light(.73,1.09,2.053,16,'ffcc96',.21)
    light(-.76,-.006,1.61,11,'c6d4e0',.89)
    light(.97,.062,1.27,6,'ffdfad',.72)
    light(-1.26,3.054,2.24,4,'ffe2a2',.22)
    clock(-.453 if k not in [1,5] else 1.395,2.237)
    # Framed print of a harbour with a red sun, hills and junk boats.
    if k in (0,2,4):
        box(.511,3.485,1.99,1.09,.087,.663,tea,.023)
        box(.511,3.431,1.99,1.028,.027,.606,paper)
        box(.511,3.414,1.985,.949,.01,.486,'acbdb2')
        rod((.768,3.4,2.094),(.768,3.393,2.094),.073,red,n=24)
        for i in range(3):
            mesh((0,0,0),[(.044+.937*j/32,3.391-i*.006,1.747+(.336-.074*i)*(.75+.18*sin(j*.42+i*1.93)+R.uniform(-.07,.07))) for j in range(33)]+[(.981,3.391-i*.006,1.745),(.044,3.391-i*.006,1.745)],[list(range(35))],[mint,jade,navy][i])
        mesh((0,0,0),[(.492,3.35,2.014),(.41,3.35,1.847),(.49,3.35,1.847),(.51,3.35,1.997),(.513,3.35,1.847),(.597,3.35,1.847)],[(0,1,2),(3,4,5)],clay)
        box(.5,3.337,1.815,.235,.024,.028,tea)
    if k in (0,4,6):
        cabinet(.202,3.181,0,1.84,.688,tea if k!=6 else jade)
        if k!=4:
            tv(.344,3.196,.718)
            plant(-.42,3.13,.718,.78)
            light(.312,2.842,1.052,6,'a9d5ff',.187)
        else:
            plant(-.166,3.147,.718,.96,True)
            jars(.296,3.114,.718,5)
            lathe(.024,2.473,.053,[(.33,0),(.084,.098),(.078,.703),(.59,.714),(.59,.748)],tea,48)
            for x in (-.242,.261):
                lathe(x,2.342,.801,[(.049,0),(.116,.095),(.122,.112)],enamel)
                rod((x-.114,2.33,.921),(x+.125,2.365,.921),.008,clay)
        for i in range(6):
            z=.439+i*.353
            box(1.351,3.238,z,.79,.462,.037,tea)
            if i%2:jars(.997,3.17,z+.021,5)
            else:books(1.022,3.096,z+.02,12)
        for x in (.972,1.732):
            box(x,3.212,1.205,.042,.529,2.375,dark)
        if k==6:
            box(.239,3.504,1.96,.854,.04,.652,navy)
            for i in range(6):
                x=-.11+.132*i
                rod((x,3.413,2.18),(x,3.413,1.83),.016,zinc)
                rod((x,3.413,1.86),(x,3.413,1.736),.032,R.choice(palette))
    elif k in (1,7):
        for i in range(14):
            for j in range(6):
                box(-.679+i*.175,3.491,.946+j*.175,.171,.036,.171,R.choice([enamel,wall,waist]),.003)
        cabinet(.503,3.087,.003,2.449,.838,waist,4,.667)
        cabinet(.118,3.306,1.981,1.646,.62,tea if k==1 else enamel,d=.32)
        box(.274,3.167,1.969,1.48,.118,.037,('dbffda',2.))
        light(.24,3.13,1.832,4.2,'d7ffdb',.248)
        rod((-.55,3.21,1.762),(.682,3.21,1.762),.018,zinc)
        for x,r in [(-.39,.139),(-.064,.103),(.234,.125),(.517,.089)]:
            rod((x,3.21,1.76),(x,3.21,1.391),.021,dark)
            rod((x,3.22,1.41),(x,3.14,1.41),r,tarnish if x<0 else zinc)
        jars(.666,3.217,.871,6)
        if k==1:
            lathe(-.18,2.985,.876,[(.203,0),(.214,.202),(.233,.212),(.171,.252),(.041,.272),(.041,.312)],zinc)
            for i in (-1,1): box(-.18+i*.252,2.98,1.047,.128,.042,.041,coal)
        else:
            lathe(-.12,3.048,.859,[(.192,0),(.284,.152),(.284,.168),(.241,.14)],enamel)
            for i in range(3):
                box(.926,3.038,.955+i*.112,.58,.361,.109,[rose,mint,paper][i],.052)
    elif k==2:
        box(.119,2.422,.32,1.61,2.111,.46,tea,.05)
        box(.119,2.422,.572,1.599,2.133,.247,enamel,.087)
        for x in (-.683,.917):
            rod((x,3.442,.04),(x,3.442,1.428),.046,gold)
        for i in range(13):
            rod((-.64+.127*i,3.433,.61),(-.64+.127*i,3.433,1.288),.018,gold)
        box(.119,3.431,1.281,1.689,.068,.071,tea,.029)
        for x in (-.255,.489):
            box(x,3.068,.792,.71,.482,.229,paper,.109)
        box(.119,2.037,.734,1.639,1.449,.197,clay,.086)
        for i in range(8):
            box(.119,1.496+i*.156,.837,1.495,.029,.012,rose)
        cabinet(1.309,3.038,0,.699,.662,dark,1)
        lamp(1.309,3.15,.691)
    else:
        cabinet(.43,3.083,0,2.19,.779,tea,3,.662)
        for j in range(3):
            z=1.536+j*.36
            box(.52,3.334,z,2.04,.314,.042,tea)
            if k==3:
                books(-.431,3.319,z+.023,30)
                jars(1.153,3.337,z+.018,2)
            else:
                for i in range(5):
                    for a in range(3):
                        box(-.222+i*.376,3.299,z+.082+a*.101,.321,.294,.104,R.choice(palette),.041)
        if k==3:
            lamp(-.348,3.048,.804)
            for i in range(6):
                box(.778,3.028,.84+i*.046,.317,.22,.048,R.choice(palette),.005).rotation_euler.z=R.uniform(-.16,.16)
        else:
            box(.12,2.913,.844,.678,.241,.069,coal,.033)
            box(.346,2.93,.974,.146,.169,.326,coal,.04)
            box(.089,2.93,1.113,.628,.156,.133,coal,.036)
            box(-.168,2.93,1.069,.116,.142,.206,coal,.033)
            rod((-.171,2.912,.876),(-.171,2.912,1.056),.006,zinc)
            jars(.637,3.09,.81,4)
    plant(-1.488,2.725,.019,1.33)
    fittings(k)


def foreground(k):
    global layer
    layer=1
    x=[-.48,.58,-.591,.513,-.48,.337,-.61,.51][k]
    # Table just inside the sill, plus a hanging fixture at the same depth.
    box(x,.78,.748,1.06,.351,.057,tea,.014)
    for d in (-1,1):
        box(x+d*.411,.78,.372,.068,.188,.744,tea,.01)
    if k%4==0:
        fan(x,.778,.777,.958)
        jars(x+.291,.78,.781,1)
    elif k%4==1:
        plant(x,.78,.781,1.214,True)
        jars(x-.459,.79,.781,2)
    elif k%4==2:
        books(x-.416,.78,.78,6)
        lamp(x+.175,.781,.779)
    else:
        lathe(x,.783,.776,[(.122,0),(.122,.387),(.074,.483),(.071,.521)],red)
        rod((x,.78,1.297),(x,.78,1.342),.077,zinc)
        for y in (.881,.943,1.181):
            rod((x,.78,y),(x,.78,y+.021),.124,gold)
        jars(x+.164,.78,.785,2)
    if k not in [1,6,7]:
        u=-x*.551
        z=2.078+.09*cos(k*5)
        rod((u,.768,2.896),(u,.768,z),.011,coal)
        rod((u,.768,z),(u,.768,z+.094),.043,gold)
        if k in (2,4):
            lathe(u,.768,z,[(.043,-.227),(.132,-.197),(.167,-.092),(.137,.049),(.041,.081)],('fa6426',1.96))
            for j in range(9):
                r=.171*max(.12,1-((j-4)/5)**2)**.5
                rod((u,.768,z-.214+j*.032),(u,.768,z-.207+j*.032),r,clay)
            rod((u,.768,z-.22),(u,.768,z-.334),.017,red)
        else:
            lathe(u,.768,z,[(.048,.036),(.101,.011),(.202,-.067),(.212,-.083)],jade if k in (0,5) else clay)
            lathe(u,.768,z,[(.017,-.185),(.052,-.166),(.06,-.12),(.031,-.051)],('ffe1ac',9))
            rod((u,.768,z-.079),(u,.768,z-.091),.209,('ffc789',1.6))
    layer=2
    for sign in [-1,1]:
        # Wide gathered drapes. The shader selects how far each is drawn.
        v=[]; faces=[]
        cols=84
        for row in range(53):
            t=row/52
            for col in range(cols+1):
                s=col/cols
                fold=56*s+1.63*t+.6*sin(15*s-4*t)
                pull=([.42,.08,.01,.19,.32,.11,.04,.37][k])
                tie=.38 if k%2 else .61
                width=1.55-pull*(1-abs(t-tie))**4+.086*cos(t*4+k)
                if k in (1,3,4,6):
                    width+=sign*(.39 if k%2 else -.28)
                v.append((sign*(2.18-width*s),.193+.043*sin(fold)+.022*sin(fold*2.02),
                          2.904-t*(2.792+.037*cos(16*s))-.037*sin(28*s)))
                if col<cols and row<52:
                    a=row*(cols+1)+col
                    faces.append((a,a+1,a+cols+2,a+cols+1))
        drape=mesh((0,0,0),v,faces,[paper,'a9cbbb','c88375','d5b692','997150','98b9a5','b3ac83','63758a'][k])
        drape.data.materials.append(material([tea,jade,red,gold,paper,clay,jade,mint][k]))
        for f in drape.data.polygons:
            row,col=divmod(f.index,cols)
            f.use_smooth=True
            if (col in (80,82) or row in (3,49) or
                (k%3==2 and abs(col%9-4)+abs(row%5-2)<2) or
                (k%3==1 and col%7==0)):
                f.material_index=1
    layer=0


def apartment(k):
    room(k)
    foreground(k)


def bake(k,cam,build,folder):
    R.seed(1986+k)
    build(k)
    # Right, left, ceiling, floor, rear, front, props, curtains. The 32 px
    # overscan follows the actual lenses, so filtered cube edges stay continuous.
    for j,(direction,top) in enumerate([
        ((1,0,0),(0,0,1)),((-1,0,0),(0,0,1)),
        ((0,0,1),(0,-1,0)),((0,0,-1),(0,1,0)),
        ((0,1,0),(0,0,1)),((0,-1,0),(0,0,1)),
        ((0,1,0),(0,0,1)),((0,1,0),(0,0,1))]):
        for i,bucket in enumerate(parts):
            for part in bucket:
                part.visible_camera = i == max(0,j-5)
        cam.data.type='PERSP' if j<6 else 'ORTHO'
        cam.data.sensor_fit='HORIZONTAL'
        cam.data.lens=18*960/1024
        cam.data.ortho_scale=3.8*1024/960
        cam.location=(0,1.48 if j<6 else -.35,1.425)
        d=V(direction)
        cam.rotation_euler=Matrix((d.cross(V(top)),top,-d)).transposed().to_euler()
        S.render.pixel_aspect_y=1
        S.render.pixel_aspect_x=1 if j<6 else 4/3
        S.render.film_transparent=j>=6
        S.render.filepath=str(folder/f'{k}_{j}.png')
        bpy.ops.render.render(write_still=True)
        print('BAKED',k,j,flush=True)
    for bucket in parts:
        bucket.clear()
    for o in list(S.objects):
        if o!=cam:
            D.objects.remove(o,do_unlink=True)


def render_set(build,folder):
    folder.mkdir(parents=True,exist_ok=True)
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete()
    S.render.engine='CYCLES'
    prefs=bpy.context.preferences.addons['cycles'].preferences
    try:
        prefs.compute_device_type='OPTIX'
        prefs.get_devices()
        for dev in prefs.devices:
            dev.use=dev.type=='OPTIX'
        if any(dev.use for dev in prefs.devices):
            S.cycles.device='GPU'
    except TypeError:
        pass
    S.cycles.samples=48
    S.cycles.use_denoising=True
    S.cycles.max_bounces=5
    S.cycles.sample_clamp_indirect=3.5
    S.render.use_persistent_data=True
    S.world.use_nodes=True
    S.world.node_tree.nodes['Background'].inputs[1].default_value=.0
    S.render.resolution_x=S.render.resolution_y=1024
    S.render.resolution_percentage=100
    S.render.image_settings.file_format='PNG'
    S.render.image_settings.color_mode='RGBA'
    S.view_settings.view_transform='AgX'
    S.view_settings.look='AgX - Medium High Contrast'
    S.view_settings.exposure=.65
    camera=obj(D.cameras.new('Probe'),(0,0,0))
    S.camera=camera
    selection=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []
    for k in map(int,selection or range(8)):
        bake(k,camera,build,folder)


if __name__=='__main__':
    render_set(apartment,OUT)

