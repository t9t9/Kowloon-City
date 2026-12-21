#pragma once
#include "kit.hpp"

namespace kc {
struct Market: Kit {
    void stool(V p,RGB dye) {
        box(p+Y*.423f,{.34f,.064f,.34f},dye,Enamel);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
            V foot=p+V(.165f*s,.014f,.165f*t),joint=p+V(.12f*s,.404f,.12f*t);
            rod(foot,joint,.032f,dye,Enamel,5,1.25f);
            rod(foot+Y*.13f,foot+Y*.13f-X*.32f*s,.014f,dye,Enamel,4);
        }
    }
    void bowl(V p) {
        drum(p,.054f,.028f,cream,Enamel);
        turn(p,0xf4eed5,Faience,{{.047,.018},{.063,.025},{.089,.051},{.108,.09},{.107,.097},{.101,.098},{.091,.077}},18);
        drum(p+Y*.077f,.103f,.008f,0x29517e,Enamel,1.03f);
        drum(p+Y*.088f,.096f,.003f,0x965222,Enamel);
        for(int i=0;i<7;i++){
            float a=i*2.4f;
            V leaf=p+V(.04f*cosf(a),.094f,.043f*sinf(a));
            rod(leaf,leaf+V(.019,.001,-.008),.0065,i%2?0x82a144:0xecc673,Enamel,4);
        }
        for(float d:{-.04f,-.02f}) rod(p+V(-.10f,.11f,d),p+V(.15f,.11f,d+.045f),.006f,0x6b341e,Timber,5);
    }
    void cooking(V p) {
        turn(p,0xbebbad,Gilt,{{.19,.003},{.207,.024},{.207,.211},{.209,.219},{.208,.34},{.218,.36}},32);
        for(float t:{.041f,.087f,.315f})drum(p+Y*t,.21,.008f,steel,Gilt,1,24);
        drum(p+Y*.36f,.221f,.021f,0xc7c2b2,Gilt,1,20);
        drum(p+Y*.381f,.195f,.004f,0x69411a,Enamel,1,20);
        for(float s:{1.f,-1.f}) rod(p+V(.194f*s,.30,0),p+V(.30f*s,.30,0),.022f,iron);
        steam.push_back(at(p+Y*.4f));
    }
    void jar(V p,float size,RGB glaze){
        drum(p,.054f*size,.173f*size,glaze,Enamel,1,8);
        drum(p+.064f*size*Y,.055f*size,.074f*size,cream,Enamel,1,8);
        if(p.z>-.57f) {
            int brand=4+int(std::abs(p.x*71))%4;
            panel(p+V(0,.101,.057)*size,.084f*size,.064f*size,Label,brand,.01);
        }
        drum(p+.17f*size*Y,.056f*size,.043f*size,glaze,Enamel,.42f,8);
        drum(p+.21f*size*Y,.022f*size,.053f*size,vermilion,Enamel,1,8);
    }
    void plant(V p,float scale=1) {
        turn(p,0x995031,Redpaint,{{.109f*scale,0},{.116f*scale,.015f*scale},{.155f*scale,.244f*scale},
             {.168f*scale,.261f*scale},{.139f*scale,.26f*scale},{.133f*scale,.220f*scale}},16);
        drum(p+Y*.226f*scale,.146f*scale,.022f*scale,0x3d291d,Timber);
        for(int j=0;j<11;j++) {
            V start=p+Y*.26f*scale;
            V mid=start+scale*V(r(-.19,.19),r(.18,.49),r(-.19,.19));
            V tip=mid+V((mid.x-p.x)*.73f,-r(.03,.21)*scale,(mid.z-p.z)*.73f);
            RGB c=choose({0x587b42,0x406137,0x8b9d4a,0x335345});
            rod(start,mid,.009f*scale,c,Enamel,4);
            V along=V(mid.x-p.x,0,mid.z-p.z).normalized(),across=Y.cross(along);
            V end=tip+along*.118f*scale;
            blade(mid,end,across,Y*(.065f*scale),.067f*scale,c,5);
        }
    }
    void crate(V p,RGB dye) {
        box(p+Y*.166f,{.61,.33,.435},dye,Timber);
        for(float s:{-.10f,.11f})box(p+V(0,.19f+s,.225),{.63,.052,.034},0xab8255,Timber);
        for(float s:{-1.f,1.f})box(p+V(s*.24f,.167,.239),{.056,.35,.024},0xcba375,Timber);
    }
    #include "shopfront.inl"
    void shutter(V p,float w,int variant) {
        box(p+Y*1.72f,{w,3.44,.16},0x928a77,Plaster,true);
        face(p+V(0,1.35,.092),X*(w-.29f),Y*2.67f,choose({jade,iron,0x808789,0x7a5440}),Corrugated);
        box(p+V(0,2.85,.18),{w-.1f,.25,.37},iron,Metal);
        if (variant%3) panel(p+V(0,1.48,.108),.45,.61,Paper,variant%4);
        if (variant%2) {
            box(p+V(0,3.13,.24),{w*.74f,.53,.18},jade,Metal);
            panel(p+V(0,3.13,.338),w*.72f,.49,Board,variant%12,.05);
        }
    }
    void projecting(V p,int index,RGB shade,float h) {
        // Blade perpendicular to the shopfront, readable from both ends of the alley.
        for(float s:{-.43f,.43f})rod(p+Y*s*h,p+Y*s*h+Z*(h*.36f),.052f,rust);
        V save=origin,front=F;
        frame(at(p+Z*(h*.246f)),R);
        sign({},index,h,shade);
        light(V(0,-h*.33f,.42f),shade,1.11f,4.1f);
        light(V(0,-h*.33f,-.42f),shade,.89f,3.55f);
        frame(save,front);
    }
    void shop(int type,int name, bool blade, int index) {
        // A 5 m bay with a real 3.85 m deep room and two clear paths around its counter.
        RGB trim=choose({0x416557,0x64322a,0x31504d,0x96744c}),tile=choose({0xcccfac,0x7eaba1,0xccc3ad});
        const float depth=3.8f;
        box({0,1.72f,-depth},{5,3.44f,.2},cream,Plaster,true);
        box({0,.017f,-1.87f},{5,.034f,3.74},tile,Tile);
        box({0,3.39f,-1.8f},{5,.20,3.9},0xb8af9f,Plaster,true);
        for(float s:{-1.f,1.f}) {
            box({s*2.45f,1.68f,-1.8f},{.094,3.36,4.0},tile,Tile,true);
            box({s*2.23f,1.56,0},{.41,3.12,.53},0xbead8d,Plaster,true);
            box({s*2.0f,1.45,.054},{.135,2.9,.34},trim,Metal);
            box({s*2.22f,1.42,.28},{.39,.57,.025},iron,Metal);
            panel({s*2.22f,1.42,.299},.378,.55,Paper,pick(4));
            for(int j=0;j<4;j++){
                float x=s*(1.89f-j*.066f);
                rod({x,.04f,.08},{x,2.76,.08},.024f,iron);
                for(int k=0;k<4;k++)rod({x,k*.64f,.1},{x-s*.11f,k*.64f+.42f,.1},.016f,steel,Metal,4);
            }
        }
        for(float sign:{-1.f,1.f}){
            float x=sign*2.39f;
            panel({x,1.72f,-1.06f},.81f,1.12f,Paper,(type==0?3:(name+2)%4),.0f,white,sign*Z);
            panel({x,1.63f,-2.64f},1.98f,2.85f,Shop,type,.075f,white,sign*Z);
            for(float h:{.46f,.936f,1.64f,2.27f}){
                box({x-sign*.145f,h,-2.65f},{.284,.052,1.95},trim,Timber);
                for(int k=0;k<5;k++) {
                    V base={x-sign*.194f,h+.032f,-3.44f+.34f*k};
                    if (type==0 && k%2) {
                        for(int t=0;t<3;t++)drum(base+Y*t*.054f,.062,.079,cream,Enamel,1.66f);
                    } else jar(base,.83f+.175f*(k%3),(k%2?0x713719:0x385d45));
                }
            }
            hit({x-sign*.138f,1.18f,-2.65f},{.288,2.37,1.95});
            rod({x-sign*.138f,2.96f,-3.56f},{x-sign*.138f,2.96f,-.13f},.047,rust);
        }
        // The entrance, counter and side shelves are real, walkable geometry.
        // Only the glazed stock area beyond the back shelves has virtual depth.
        if(type==3)panel({0,1.695,-3.69},3.94,3.18,Shop,type,.21);
        else panel({0,1.695,-3.69},3.94,3.18,Stockroom,shop_for_sign[name],.55);
        box({0,2.994,.071},{4.56,.82,.31},trim,Metal,true);
        panel({0,2.99,.236},4.33,.738,Board,name,.36);
        RGB warm=choose({0xffbe75,0xffd49a,0xffaa57});
        bulb({-.77,2.73,-1.73},warm,3.76,5.1,true);
        tube({.29,2.47,.237},1.47,type==3?0xafffec:0xffdb94,1.12f,3.84f);
        if(blade) projecting({1.52f,r(5.05,6.35),.47f},name,
                                index%3==0?0x63f8b3:(index%3==1?0xff3723:0xff415c),r(2.5,3.66));
        // Sheet awning, seams and diagonal steel stays.
        RGB dye=choose({0x744332,0x567065,0xb1684e,0x344546,0xa37552});
        float extent=r(1.06,1.52);
        V slope={0,-.40f,extent};
        V top={0,3.57f,.14};
        face(top+slope*.5f,X*4.83f,-slope,dye,Sheet);
        face(top+slope*.5f-Y*.03f,-X*4.83f,-slope,0x877963,Canopy,float(index%3));
        box(top+slope-Y*.061f,{4.84,.16,.06},dye,Metal);
        for(int j=-8;j<=8;j++) rod(top+X*j*.293f,top+X*j*.293f+slope,.011f,tin,Metal,4);
        for(float s:{-2.13f,2.13f}){
            rod(top+s*X+slope,top+s*X-Y*.79f,.027f,iron);
            rod(top+s*X+slope,top+s*X+Y*.95f,.015f,iron);
        }
        if(type==3){
            // Chrome barber chairs.
            for(float s:{-1.06f,.69f}){
                V p={s,.034,-1.86};
                drum(p,.343,.08,iron,Gilt); drum(p,.132,.48,steel,Gilt);
                box(p+Y*.51,{.74,.18,.67},0x783023,Enamel,true);
                box(p+V(0,.91,.31),{.71,.76,.17},0x603328,Enamel);
                box(p+V(0,1.37,.34),{.37,.19,.15},cream,Enamel);
                for(float q:{-.4f,.4f})box(p+V(q,.72,0),{.09,.124,.57},steel,Gilt);
            }
            box({0,.54,-3.34},{4.47,1.06,.61},trim,Timber,true);
            for(int j=0;j<13;j++)jar({r(-2,2),1.08,-3.26},r(.55,1.3),choose({jade,cream,0x613923}));
            for(int k=0;k<20;k++) {
                rod({1.88f,1.38f+k*.056f,.38},{1.88f,1.38f+(k+1)*.056f,.38},.112f,
                    k%2?white:(k%4?vermilion:0x143d95),Enamel,12);
            }
        } else {
            box({-.615,.487,-.17},{2.41,.954,.77},tile,Tile,true);
            box({-.615,.988,-.17},{2.5,.08,.833},0xccc6af,Gilt);
            if(type==0){
                cooking({-1.41,1.034,-.18}); bowl({-.24,1.034,.02});bowl({.283,1.034,-.08});
                for(float x:{-1.41f,-.67f,.04f})stool({x,0,.67},0xbc3525);
                drum({-.78,1.03,-.15},.068,.15,steel,Gilt);
                for(int j=0;j<16;j++) rod({-.78,1.05,-.15},{r(-.85,-.71),r(1.28,1.38),r(-.2,-.09)},.006f,cream,Timber,4);
                bulb({-1.43,2.21,.65},0xffad52,.74,3.25);
            } else {
                for(int j=0;j<10;j++)jar({r(-1.6,.46),1.03,r(-.38,.076)},r(.76,1.45),choose({0x733514,0x638059,0x8b2723}));
                crate({-1.61,0,.601},0x8b572e);crate({-1.58,.335,.59},0xac7c52);
            }
            for(float h:{.48f,1.f,1.54f,2.16f}){
                box({0,h,-3.43},{4.3,.052,.52},0x6b3e23,Timber);
                for(int k=0;k<8;k++)jar({r(-2,2),h+.029f,-3.36},r(.64,1.46),choose({0xd5bea1,0x5d6e45,0x8f3117,0x713e18}));
            }
            hit({0,1.17,-3.45},{4.3,2.34,.55});
        }
        if(type==0){
            panel({.102,.518,.225},.65,.684,Paper,3);
            box({-.615,.912,.225},{2.41,.067,.034},0x25493d,Metal);
            for(float x:{-.98f,-.42f,.22f}) {
                V p={x,2.34f,.51f};
                rod(p+Y*.55f,p,.008,iron);
                rod(p-Y*.27f,p,.026f,tin,Gilt,9,.39f);
            }
        }
        if(index%2)plant({2.11,0,.613},1.25);
        if(index%3==0){
            float attach=index==6?2.45f:2.29f;
            box({1.99,2.78,.572},{.093,.09,.88},iron,Metal);
            rod({1.99,2.47,.205},{1.99,2.78,.945},.021f,iron);
            lantern({1.99,attach-.14f,.868},false,2.928f-attach);
        }
        shop_life(type,name,index,trim,top+slope);
    }
};
}
