"""Cycles shop interiors. Run in Blender with -b --factory-startup -P tools/shop_probes.py
then run python tools/pack_rooms.py --shops. Coordinates match the apartment probes.
"""
from pathlib import Path
from math import cos, sin, pi
import sys
import bpy

sys.path.insert(0, str(Path(__file__).resolve().parent))
import room_probes as rp
from room_probes import (D, R, ROOT, box, rod, ring, lathe, obj, material,
                         jars, cabinet, fan, tv, plant, light, palette,
                         red, coal, clay, ochre, tea, dark, jade, mint, zinc,
                         tarnish, gold, paper, enamel, navy)

# Matches the shop_sign mapping in kit.hpp. Lettering is never mirrored.
signs = ['永安大藥房','永利士多','萬興茶餐廳','九龍電器','祥記雲吞麵','成興五金','新光理髮','聯發珠寶']
colors = [tea,jade,'396a61',navy,clay,'354343',jade,'772126']
font_path=Path('C:/Windows/Fonts/msjhbd.ttc')
font = D.fonts.load(str(font_path))


def lettering(x,y,z,words,size,c):
    data=D.curves.new('Shop lettering','FONT')
    data.body=words
    data.font=font
    data.align_x='CENTER'
    data.align_y='CENTER'
    data.size=size
    data.extrude=.001
    data.materials.append(material(c))
    text=obj(data,(x,y,z))
    text.rotation_euler.x=pi/2
    rp.parts[rp.layer].append(text)


def pendant(x,y,z,tone):
    rod((x,y,2.861),(x,y,z),.009,coal)
    lathe(x,y,z,[(.037,.06),(.06,.025),(.139,-.009),(.205,-.084),(.221,-.11)],tone)
    rod((x,y,z-.102),(x,y,z-.119),.217,('ffd18b',2.05))
    lathe(x,y,z,[(.031,-.107),(.066,-.156),(.059,-.21),(.021,-.23)],('ffe1a1',8))
    light(x,y,z-.26,12,'ffc785',.21)


def package(x,y,z,w,h,c,i):
    box(x,y,z+h*.5,w,.143,h,c,.006)
    box(x,y-.072,z+h*.58,w*.83,.004,h*.455,paper)
    box(x,y-.075,z+h*.71,w*.53,.004,h*.072,red)
    for a in range(i%3+1):
        box(x,y-.075,z+h*(.55-.068*a),w*(.35+.17*(a%2)),.002,h*.029,tea)
    for a in (.096,.94):
        box(x,y-.074,z+h*a,w*.98,.003,h*.035,gold)
    lettering(x,y-.079,z+h*.523,['紅茶','茉莉','香片','烏龍'][i%4],min(.043,w*.28),clay)


def bottle(x,y,z,h,c):
    r=h*.159
    lathe(x,y,z,[(r*.9,0),(r,.018),(r,h*.648),(.502*r,h*.794),(.452*r,h)],c,16)
    rod((x,y,z+h*.194),(x,y,z+h*.598),r+.002,paper)
    rod((x,y,z+h*.469),(x,y,z+h*.521),r+.004,red)
    rod((x,y,z+h),(x,y,z+h+.019),.54*r,gold)
    lettering(x,y-r-.008,z+h*.34,'香',.055,clay)


def crockery(x,y,z,n):
    for j in range(n):
        h=z+.045*j
        lathe(x,y,h,[(.061,0),(.061,.021),(.108,.058),(.149,.115),(.153,.135),(.143,.136),(.098,.068),(.051,.018)],enamel)
        rod((x,y,h+.112),(x,y,h+.122),.149,navy,.152,24)


def pot(x,y,z,r,h):
    lathe(x,y,z,[(.86*r,0),(r,.024),(r,h),(.94*r,h+.028),(.34*r,h+.081)],zinc)
    for side in (-1,1):
        box(x+side*(r+.028),y,z+h*.79,.128,.059,.052,coal,.019)
    rod((x,y,z+h+.067),(x,y,z+h+.123),r*.227,coal)


def shell(k):
    wall=['c9ae80','b2bc9b','c2c4a3','98a799','ddbd8b','b4a789','aed3be','bf9962'][k]
    trim=colors[k]
    box(0,1.77,-.064,3.9,3.73,.127,coal)
    box(0,1.77,2.916,3.98,3.73,.132,wall)
    box(0,3.615,1.42,3.96,.13,2.86,wall)
    box(0,-.065,1.42,3.96,.13,2.86,trim)
    for i in range(10):
        for j in range(10):
            box((i-4.5)*.38,(j+.5)*.355,0,.376,.351,.01,wall if (i+j)%2 else trim)
    for side in (-1,1):
        box(1.954*side,1.77,1.427,.109,3.66,2.862,wall)
        box(1.871*side,1.77,.349,.082,3.669,.697,trim)
        box(1.806*side,1.77,2.73,.216,3.66,.237,tea)
        for x in (.763,1.29,1.48):
            rod((side*x,0,2.819),(side*x,3.55,2.819),.019,tarnish)
        for y in (.171,1.292,2.89):
            box(side*1.699,y,1.352,.091,.069,2.711,dark,.008)
        # Wrap the display around both returns. Viewed obliquely, labels
        # and shelving continue behind the jamb instead of ending at the glass.
        for j in range(5):
            h=.431+.413*j
            box(1.68*side,1.528,h,.426,2.663,.039,tea,.008)
            box(1.458*side,1.528,h,.022,2.665,.007,gold)
            for i in range(12):
                y=.356+.219*i
                x=side*1.682
                c=R.choice(palette)
                ht=R.uniform(.177,.333)
                if k in (2,4) and j%2==1:
                    if i%2:
                        crockery(x,y,h+.021,4)
                elif k==0 or i%4==2:
                    rod((x,y,h+.018),(x,y,h+.02+ht),.086,c)
                    rod((x,y,h+.07),(x,y,h+.045+ht*.67),.088,paper if j%2 else mint)
                    for z in (.075,.039+ht*.67):
                        rod((x,y,h+z),(x,y,h+z+.006),.089,clay)
                    mark=box(x-side*.091,y,h+.058+ht*.317,.004,.036,.051,clay)
                    mark.rotation_euler.x=pi*.25
                    rod((x,y,h+.02+ht),(x,y,h+.05+ht),.093,gold)
                else:
                    box(x,y,h+.021+ht/2,.239,.174,ht,c,.006)
                    box(side*1.559,y,h+.021+ht*.67,.012,.113,.068,enamel)
                    box(side*1.548,y,h+.021+ht*.723,.004,.085,.012,red)
    for x in (-1.367,-.454,.454,1.367):
        box(x,3.314,.389,.894,.393,.744,trim,.016)
        box(x,3.102,.377,.81,.048,.689,trim,.018)
        box(x,3.06,.593,.14,.05,.024,gold,.009)
    box(0,3.233,.776,3.774,.651,.065,tea,.013)
    box(0,3.497,1.572,3.787,.08,1.526,dark)
    box(0,3.479,2.572,3.461,.122,.401,trim,.021)
    box(0,3.413,2.572,3.385,.024,.353,dark)
    for z in (2.417,2.729):
        box(0,3.397,z,3.35,.01,.009,gold)
    lettering(0,3.382,2.574,'  '.join(signs[k]),.265,('ffd990',.38))
    for j in range(3):
        y=1.64+.058*j
        rod((-1.89,y,2.724),(1.89,y,2.724),.021,tea)
    box(0,2.084,2.746,1.721,.21,.094,zinc,.012)
    for j in (-1,1):
        rod((-.81,2.08+.063*j,2.674),(.81,2.08+.063*j,2.674),.027,('fff4cc',5))
    light(.078,2.139,2.558,34,'ffe7c8' if k%2==0 else 'd4efef',.349)
    light(-.692,.132,1.929,21,'c5e8ff',.79)
    light(1.17,.076,1.37,17,'ffdbbc',.42)
    for x in (-1.14,1.14):
        light(x,2.834,2.29,8,'ffdda4',.223)


def apothecary():
    # Brass cup pulls, dark hardwood drawers and labelled herb jars.
    for i in range(11):
        x=.318*(i-5)
        for j in range(5):
            h=.925+.219*j
            box(x,3.347,h,.305,.276,.203,R.choice(['874631',tea,'835032']),.009)
            box(x,3.213,h+.029,.212,.027,.094,gold,.006)
            box(x,3.199,h+.029,.189,.016,.078,paper if (i+j)%3 else 'ecd5a2',.006)
            lettering(x,3.183,h+.031,['人參','當歸','甘草','川芎','黃芪','白芍','茯苓','山楂','陳皮','桔梗','靈芝'][(i+4*j)%11],.064,coal)
            box(x,3.154,h-.053,.079,.069,.035,gold,.011)
    box(0,3.22,1.937,3.579,.539,.035,dark)
    for i in range(14):
        x=(i-6.5)*.243
        lathe(x,3.201,1.96,[(.101,0),(.109,.025),(.109,.267),(.075,.299),(.075,.316)],R.choice([tea,clay,'573522','b27c42',ochre]),24)
        rod((x,3.201,2.28),(x,3.201,2.322),.085,gold)
        box(x,3.091,2.108,.093,.014,.147,paper)
        lettering(x,3.079,2.108,['北\n芪','桂\n圓','枸\n杞','紅\n棗','陳\n皮','花\n旗','菊\n花'][i%7],.055,clay)


def provisions():
    for j in range(4):
        z=.842+.371*j
        box(0,3.21,z,3.65,.447,.041,jade)
        for i in range(19):
            u=(i-9)*.184
            if j%2:
                package(u,3.175,z+.021,.171,.215+.054*((i//4+j)%3),palette[((i+j*2)//3)%len(palette)],i//2)
            else:
                bottle(u,3.209,z+.021,.294+.027*(i%2),[jade,red,tea,ochre][(i//5+j)%4])
        for x in (-1.116,-.59,.39,1.44):
            box(x,2.982,z,.112,.008,.061,paper)
            lettering(x,2.973,z,['$ 2','$ 1.5','$ 5','$ 4'][j],.038,clay)


def tea_room(noodles):
    for i in range(20):
        for j in range(9):
            box((i-9.5)*.18,3.4,.884+j*.179,.175,.044,.175,R.choice([mint,'a5b8a3',enamel]),.003)
    for i,word in enumerate(['鮮蝦雲吞','魚蛋粉','牛腩麵','叉燒飯','油菜'] if noodles else ['絲襪奶茶','菠蘿油','咖啡','蛋撻','西多士']):
        x=-1.47+i*.318
        box(x,3.275,1.887,.293,.078,.922,paper,.006)
        lettering(x,3.221,1.902,'\n'.join(word),.164,clay)
    for z in (1.238,1.852,2.324):
        box(.887,3.204,z,1.699,.447,.044,zinc)
    for i in range(4):
        crockery(.269+.398*i,3.192,1.269,7)
        bottle(.291+.386*i,3.208,1.876,.354,tea if i%2 else jade)
    if noodles:
        for x,r,h in ((-1.109,.25,.411),(-.38,.229,.288),(.354,.201,.238)):
            pot(x,3.07,.808,r,h)
    else:
        for j in range(3):
            box(-.938,3.084,.869+.185*j,1.245,.311,.032,zinc)
            for i in range(5):
                bun(-1.426+.245*i,3.09,.893+.185*j)
    jars(.716,3.122,.808,7)


def bun(x,y,z):
    lathe(x,y,z,[(.067,0),(.097,.023),(.102,.055),(.082,.104),(.042,.129),(.006,.133)],'db8835')
    for i in range(9):
        a=i*2.404
        rod((x+.053*sin(a),y+.046*cos(a),z+.115),(x+.058*sin(a),y+.051*cos(a),z+.125),.004,paper,n=6)



def workbench(hardware):
    for x in [-1.64,-.81,.04,.89,1.68]:
        box(x,3.27,1.582,.046,.369,1.575,tarnish)
    for z in (.836,1.63,2.375):
        box(0,3.211,z,3.58,.559,.043,tea)
    if hardware:
        box(0,3.383,1.958,3.21,.055,.61,'9a693e')
        for i in range(14):
            x=(i-6.5)*.221
            rod((x,3.21,2.174),(x,3.21,1.739),.021,zinc)
            rod((x,3.21,1.933),(x,3.21,1.731),.036,palette[i%4])
            if i%2:
                box(x,3.21,2.161,.208,.079,.061,tarnish,.018)
            else:
                ring(x,3.21,2.15,.049,.018,zinc)
        for i in range(12):
            x=(i-5.5)*.273
            for j in range(4):
                box(x,3.228,.946+.182*j,.253,.378,.168,R.choice([navy,jade,tarnish]),.009)
                box(x,3.024,.959+.182*j,.162,.019,.061,paper)
    else:
        for i in [-1,0,1]:
            tv(i*1.077,3.176,.864)
            if i!=0:
                fan(i*1.077,3.153,1.655,.915)
            else:
                for j in range(2):
                    radio(.023,3.166,1.687+j*.316)
        light(-.08,2.634,1.243,10,'80ccff',.341)


def radio(x,y,z):
    box(x,y,z+.136,.569,.222,.271,tea,.019)
    box(x,y-.111,z+.136,.537,.011,.239,coal)
    for i in range(14):
        box(x-.139,y-.126,z+.04+.014*i,.207,.015,.005,gold)
    box(x+.108,y-.123,z+.188,.251,.01,.071,('d9e595',1))
    for i in range(2):
        u=x+.047+.122*i
        rod((u,y-.117,z+.077),(u,y-.175,z+.077),.04,zinc)


def salon():
    for i in range(2):
        u=.854 if i else -.854
        box(u,3.318,1.587,1.46,.131,1.437,jade,.065)
        box(u,3.245,1.587,1.326,.047,1.338,'637a70',.023)
        for j in range(6):
            z=1.067+j*.206
            for dx in (-.689,.689):
                rod((u+dx,3.207,z),(u+dx,3.15,z),.037,('fff2d3',4.))
        jars(u-.592,3.083,.809,8)
        rod((u,2.531,.019),(u,2.531,.611),.078,zinc)
        box(u,2.531,.623,.64,.65,.21,clay,.088)
        box(u,2.804,1.02,.676,.151,.671,clay,.073)
        box(u,2.808,1.366,.377,.152,.203,paper,.045)
        for x in (u-.338,u+.338):
            box(x,2.538,.844,.078,.621,.053,zinc,.023)
    lettering(0,3.315,1.692,'理\n髮',.153,paper)


def jewellery():
    for j in range(2):
        z=.855+.762*j
        box(0,3.18,z,3.606,.54,.045,gold)
        for i in range(6):
            x=(i-2.5)*.567
            bust(x,3.202,z+.025,.96)
        rod((-1.72,3.028,z+.687),(1.72,3.028,z+.687),.018,('ffdfb2',3.))
        light(.2,2.979,z+.57,6,'ffe3ae',.263)


def bust(x,y,z,s):
    o=lathe(x,y,z,[(.153*s,0),(.139*s,.049*s),(.115*s,.133*s),(.222*s,.279*s),(.182*s,.338*s),(.081*s,.417*s),(.079*s,.498*s)],'421620')
    o.scale.y=.634
    for i in range(23):
        u=(i/11.-1)
        p=(x+s*u*.132,y-s*(.136-.043*u*u),z+s*(.201+.18*u*u))
        rod(p,(p[0],p[1]-.017,p[2]),s*(.034 if i==11 else .012),gold,n=10)


def goods(k):
    # Separate counter and display objects, about one metre behind the glass.
    for x in (-.732,.732):
        cabinet(x,1.037,.025,1.436,.682,colors[k],2,.348)
    if k==0:
        for j in range(4):
            x=-1.174+.276*j
            lathe(x,1.023,.742,[(.099,0),(.132,.081),(.132,.36),(.096,.428),(.092,.456)],R.choice([tea,'5b2b21',jade]))
            rod((x,1.023,1.184),(x,1.023,1.219),.114,gold)
            box(x,.887,.974,.127,.018,.211,paper)
            lettering(x,.875,.974,['川\n貝','雪\n耳','陳\n皮','甘\n草'][j],.082,clay)
            for z in (.828,1.115):
                rod((x,1.023,z),(x,1.023,z+.008),.134,gold)
        # Apothecary balance.
        x=.56
        rod((x,1,.74),(x,1,1.499),.027,gold)
        box(x,1,.771,.461,.202,.074,dark,.018)
        box(x,1,1.426,.817,.027,.031,gold)
        rod((x,.99,1.471),(x,.99,1.527),.046,gold,.013)
        for d in (-.367,.367):
            for e in (-.144,.144):
                rod((x+d,1,1.43),(x+d+e,1,1.094),.005,gold)
            lathe(x+d,1,1.024,[(.061,0),(.156,.072),(.139,.081)],gold)
        for i in range(4):
            rod((.067+.098*i,.912,.741),(.067+.098*i,.912,.799+.024*i),.044,gold)
    elif k in (1,2):
        for h in (.747,1.126):
            box(0,1.044,h,2.764,.414,.033,zinc,.006)
            for i in range(12):
                x=(i-5.5)*.221
                if k==1:
                    if h<1:
                        package(x,1.022,h+.021,.194,.253,palette[i//2],i)
                    else:
                        bottle(x,1.016,h+.022,.316,[jade,red,clay][i//4])
                else:
                    bun(x,1.008,h+.198 if h>1 else h+.022)
                    bun(x,1.008,h+.038 if h>1 else h+.158)
        for x in (-1.361,1.361):
            box(x,1.03,1.101,.038,.424,.729,zinc)
        box(0,1.04,1.481,2.75,.428,.037,zinc,.008)
        rod((-1.32,.85,1.451),(1.32,.85,1.451),.012,('fff1c4',3.1))
    elif k==3:
        tv(-.644,1.113,.744)
        radio(.264,1.026,.743)
        fan(.904,1.019,.742,1.179)
        for i in range(7):
            rod((.23+.017*i,.926,.749),(.255+.017*i,.926,.79+.036*i),.011,palette[i])
    elif k==4:
        pot(-.534,1.068,.746,.356,.524)
        crockery(.169,1.062,.74,8)
        crockery(.523,1.077,.74,5)
        for i in range(3):
            h=.747+i*.154
            rod((1.02,1.037,h),(1.02,1.037,h+.147),.216,ochre,n=32)
            rod((1.02,1.037,h+.111),(1.02,1.037,h+.124),.218,tea,n=32)
    elif k==5:
        for i in range(6):
            x=(i-2.5)*.447
            ring(x,1.032,.936,.171,.035,tarnish)
            for j in range(8):
                ring(x,.984-j*.005,.936,.086+j*.009,.007,[clay,gold,navy][i%3])
    elif k==6:
        for i in range(4):
            c=paper if i%2 else mint
            box(-.81,1.021,.802+i*.104,.576,.363,.118,c,.056)
        for i in range(7):
            bottle(-.26+i*.231,1,.739,.27+.04*(i%4),palette[i])
    else:
        for i in range(5):
            bust((i-2)*.533,1.032,.742,1.08)
    pendant(-.711 if k%2==0 else .382,1.043,2.407,colors[k])
    light(.109,.657,1.807,12,'ffdaaa',.357)


def front(k):
    # Price cards, pendant fixtures and stock at the second, near plane.
    x=.424 if k%2==0 else -.424
    z=1.796
    for u in (x-.164,x+.164):
        rod((u,.302,2.894),(u,.302,z+.066),.006,tea)
        rod((u,.288,z+.081),(u,.271,z+.081),.011,gold)
    box(x,.302,z,.512,.022,.224,red,.005)
    box(x,.288,z,.483,.005,.195,('f1cc86',.39))
    lettering(x,.273,z-.011,['正宗藥材','歡迎光臨','港式奶茶','收音機','雲吞麵','五金工具','洗剪吹','足金'][k],.106,'621815')
    if k==6:
        for i in range(19):
            z=1.12+i*.046
            rod((-1.16,.306,z),(-1.16,.306,z+.046),.078,[red,enamel,navy,enamel][i%4])
    for d in (-1,1):
        box(d*1.614,.281,1.524,.231,.066,2.594,dark,.009)
    box(0,.27,.401,3.774,.207,.073,tea)
    if k in (0,2,4,6):
        plant(-1.179,.298,.446,.907,True)
        if k in (2,4):
            crockery(1.134,.301,.448,4)
        else:
            jars(.894,.301,.449,3)
    elif k in (1,3,5):
        for i in range(4):
            package(.735+.159*i,.293,.441,.144,.207+.046*i,palette[i],i)
    else:
        for i in range(6):
            ring(-.831+i*.347,.275,.559,.085,.009,gold)
    light(.17,.115,2.198,8,'fff1ce',.478)
    for x in (-.98,.98):
        light(x,.085,.908,6,'ffdfae',.33)


def shop(k):
    rp.layer=0
    shell(k)
    [apothecary,provisions,lambda:tea_room(False),lambda:workbench(False),
     lambda:tea_room(True),lambda:workbench(True),salon,jewellery][k]()
    rp.layer=1
    goods(k)
    rp.layer=2
    front(k)
    rp.layer=0


if __name__=='__main__':
    rp.render_set(shop,ROOT/'build'/'rooms'/'retail')

