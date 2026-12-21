#include "domestic.inl"

struct Elevation {
    RGB plaster, rail_color, paint;
    int pattern;
    float out;
};
Elevation scheme(int style=-1) {
    return {choose({0xe0d7be,0xe6ddc9,0xb7b8a4,0xd3bda7,0xcccabc,0xd2c8be,0xcab8a4,0xa9b5a7,0xe9dfcf}),
            choose({0x466d62,0x36675d,0x825243,0x4a4744,0x58635d,0x367273,0x734938}),
            choose({0x6f9d92,0xd4cca7,0x548d88,0x86aaa4,0xb0876d,0x9aafac,0x657e72,0x5b8278}),
            style<0?pick(6):style,r(.114f,.367f)};
}

// The long floor band ties neighbouring homes together. Some tenants enclose
// it in zinc or masonry, some only install bars and hang their washing there.
void gallery(V q, float w,float h,float apron,const Elevation &e, bool slim){
    ++verandas;
    V front=q+Z*apron;
    int style=(pick(6)==0)?pick(6):e.pattern;
    bool grille=style==0||style==4||style==5;
    bool infill=style==2||style==3||style==4;
    bool closed=style==3;
    RGB metal=pick(4)?e.rail_color:choose({0x8f7561,0xbfc4bb,0x396252,0x4c433c});
    RGB color_band=pick(5)?e.paint:choose({0xc69272,0xe1c98f,0xcdcbb1,0x98a9ad,0x46726d});
    float half=.5f*w-.057f, cage=grille?h-.189f:1.073f;
    // Drip edge, soffit and dividing cheek walls are visible from below.
    box(q+V(0,.053f,.5f*apron),{w-.012f,.154f,apron+.15f},e.plaster,Limewash);
    box(front+V(0,.056f,.079f),{w-.022f,.18,.105},metal,Band);
    for(float side:{-1.f,1.f}){
        V corner=front+X*(side*half);
        if(infill){
            box(corner+V(0,.526f,-apron*.5f),{.093,.912f,apron},color_band,style==2?Limewash:Band);
        }
        box(corner+V(0,(h+.04f)*.5f,.017),{.087,h-.042f,.117},metal,Band);
    }
    if(infill)box(front+Y*.544f,{w-.096f,.845,.093},color_band,style==2?Limewash:Band);
    if(closed){
        float height=h-1.248f;
        panel(front+V(0,.97f+height*.5f,.012),w-.13f,height,Sash,pick(3)?12+pick(4):pick(12),r(.26f,.82f));
        box(front+V(0,h-.129f,-apron*.48f),{w,.18f,apron+.15f},color_band,Band);
    }
    tier=1;
    float sill=infill?.958f:.19f;
    float top_bar=closed?h-.267f:cage;
    box(front+Y*1.019f+Z*.035f,{w-.033f,.051,.062},metal,Band);
    box(front+Y*top_bar+Z*.037f,{w-.05f,.046,.065},metal,Band);
    if(grille||closed)box(front+Y*(h*.707f)+Z*.038f,{w-.048f,.04,.049},metal,Band);
    if(!infill)box(front+Y*sill+Z*.041f,{w-.059f,.045,.058},metal,Band);
    for(float side:{-1.f,1.f}){
        V end=front+V(side*half,1.015f,-apron*.5f);
        box(end,{.047,.059,apron},metal,Band);
        if(!slim)rod(front+V(side*half,-.019f,.009f),q+V(side*half,-.46f,-.025f),.037f,metal,Metal,4);
        if(grille)box(end+Y*(cage-1.018f),{.05,.06,apron},metal,Band);
    }
    int bars=closed?5:std::max(6,int(w/(grille?.178f:.153f)));
    for(int i=1;i<bars;i++){
        tier=i%3==0||closed?1:2;
        V a=front+V(w*(i/float(bars)-.5f),sill,.031);
        rod(a,a+Y*(top_bar-sill),closed?.026f:(i%3?.0135f:.022f),metal,Band,4);
    }
    tier=2;
    if(grille) for(float side:{-1.f,1.f})for(float d:{.33f,.67f}){
        V a=front+V(side*half,sill,-d*apron);
        rod(a,a+Y*(cage-sill),.013,metal,Band,4);
    }
    tier=1;
    if(!closed && pick(10)<4 && !slim){
        float rack=std::min(w-.32f,r(1.54f,3.73f));
        drying_rack(front+V((pick(3)-1)*(w-rack)*.36f,r(1.27,1.94),.314),rack,metal);
    } else if(!closed && pick(4)==0){
        V pot=front+V(w*.21f,1.077,.112);
        box(pot-Y*.029f,{.924,.058,.342},metal,Metal);
        planter(pot,.781f);
    }
    if(pick(4)==1 || closed) {
        V hood=front+Y*(h-.154f);
        V slope=V(0,-r(.108,.207),r(.227,.471));
        face(hood+slope*.5f,X*(w+.018f),-slope,color_band,Sheet);
        face(hood+slope*.5f-Y*.027f,-X*w,-slope,metal,Sheet);
        box(hood+slope,{w,.094,.043},metal,Band);
    }
    tier=0;
}

void service_core(float x,float span,float base,float dy,int floors,const Elevation &e,float depth) {
    float rise=dy*floors;
    box({x,base+rise*.5f,depth*.5f-.047f},{span-.018f,rise,depth+.094f},e.plaster,Limewash);
    for(int j=0;j<floors;++j){
        V p={x,base+(j+.62f)*dy,depth};
        bool pair=span>2.3f;
        for(int i=0;i<(pair?2:1);i++) {
            V win=p+X*(pair?(.465f*(i*2-1)):0.f);
            casement(win,pair?.669f:.731f,1.022f,e.rail_color,pick(5)==0?9:12+pick(4),.66f,false);
        }
        if(j%3==0)box(p-Y*dy*.59f,{span+.008f,.102,.161},e.plaster,Limewash);
    }
    tier=1;
    for(float side:{-.434f,.435f}){
        V p={x+span*side,base,depth+.091f};
        rod(p,p+Y*rise,.059,0x74695a,Metal,7);
        for(int n=0;n<floors;n++){
            V q=p+Y*(.26f+dy*n);
            rod(q,q+Y*.1f,.091,e.rail_color,Band,7);
            rod(q,q-Z*.12f,.028,iron,Metal,5);
        }
    }
    tier=0;
}

// The layout is per property, the enclosure is per dwelling. Storey pitch,
// plaster colour, bay depth and the stair pier are shared along one property.
void residential(float width,int floors,int bays,float base,float dy,int style=-1,
                  int pier=-1,bool slim=false){
    auto e=scheme(style);
    const float w=width/bays;
    const float rise=floors*dy;
    float floor_edge=(e.pattern%2?.809f:.947f)* (slim?.56f:1.f);
    float spine=slim?.246f:e.out;
    for(int col=0;col<bays;col++) {
        float x=w*(col+.5f)-width*.5f;
        if(col==pier) {
            service_core(x,w,base,dy,floors,e,spine+.438f);
            continue;
        }
        float depth=spine+(col%3==2?.121f:0.f);
        RGB wall=pick(6)?e.plaster:choose({0xe1cbab,0xd2b2a4,0xd7d6cc,0xb5c1b6});
        bool row=(e.pattern==1||e.pattern==4||e.pattern==2||e.pattern==0);
        // Projection of a complete party wall. Subtle tenement joints remain
        // in the skyline instead of a continuous, perfectly straight slab.
        box({x,base+rise*.5f,depth*.5f-.053f},{w-.008f,rise-.006f,depth+.106f},wall,Limewash);
        if(pick(3)==0)box({x-w*.489f,base+rise*.5f,depth+.027f},{.124f,rise,.139f},wall,Limewash);
        for(int k=0;k<floors;++k) {
            ++bays_total;
            V ref={x,base+dy*k,depth};
            bool deck=pick(10)<(row?9:4);
            float lip=floor_edge+(slim?0.f:r(-.096f,.104f));
            if(!slim && k>0 && ((k*5+col*3+int(width))%8<2))lip+=.244f;
            if(slim && k==0)lip*=.72f;
            bool bump=!deck && pick(4)!=0;
            float push=bump?r(.159f,.48f):0.f;
            float width_win=w*(deck?r(.66f,.89f):r(.54f,.797f));
            float height=dy*(deck?r(.579f,.697f):r(.416f,.558f));
            RGB trim=pick(4)?e.rail_color:choose({0x989882,0x758e8b,0x634d45,0xabb3a8});
            if(pick(7)==1) {
                RGB repaint=choose({0xdcbd9f,0xa3b9b5,0xe0dbbf,0xb5c5ad});
                face(ref+V(0,dy*.5f,.004),X*(w-.031f),Y*(dy-.045f),repaint,Limewash);
            }
            V pane=ref+V(r(-.049,.049),dy*(deck?.498f:.561f),push+.012f);
            if(bump) {
                box(pane-Z*(push*.5f),{width_win+.193f,height+.268f,push+.001f},pick(2)?wall:e.paint,Limewash);
                box(pane+V(0,height*.5f+.144f,-push*.46f),{width_win+.231f,.089f,push+.438f},trim,Band);
            }
            int mix=pick(100);
            int atlas=mix<30?pick(8):(mix<51?8+pick(4):12+pick(4));
            float energy=atlas>=12?.059f:(atlas<8?r(1.06f,3.38f):r(.84f,2.31f));
            if(pick(4)==0)energy*=.45f;
            casement(pane,width_win,height,trim,atlas,energy,pick(5)==0);
            if(deck) {
                gallery(ref,w,dy,lip,e,slim);
            } else {
                box(ref+V(0,.032f,.067f),{w-.018f,.131f,.244f},wall,Limewash);
                if(!slim && pick(3)==0) drying_rack(pane+V(.081,-height*.42f,.489),width_win*.91f,trim);
                else if(pick(5)==1)planter(pane+V(-width_win*.246f,-height*.5f,.207),.56f);
                if(pick(3)==0) {
                    tier=1;
                    for(int n=-4;n<=4;n++) {
                        V p=pane+V(width_win*n*.109f,-height*.5f,.233);
                        rod(p,p+Y*height,.011f,iron,Metal,4);
                    }
                    tier=0;
                }
            }
            if(pick(100)<(deck?24:47)){
                float s=pick(2)?-1.f:1.f;
                window_unit(ref+V(s*(.5f*w-.554f),deck?.529f:.565f,(deck?lip+.325f:push+.332f)),
                     choose({0xd7d4c5,0xabb0a3,0xb9ae98,0x838a7c}),pick(4)==1);
            }
        }
        tier=1;
        if(col==0 || pick(3)==0) {
            V a={x-.467f*w,base,depth+.189f};
            float h=rise+.176f;
            rod(a,a+Y*h,.066f,choose({0x938877,0x86715e,0x556659}),Band,8);
            for(int k=0;k<floors;k++){
                V u=a+Y*(k*dy+.264f);
                rod(u,u+Y*.117f,.086,iron,Metal,6);
                if(k%3==1) rod(u,u+V(.302,.283,-.183),.049,iron,Metal,6);
            }
        }
        tier=0;
    }
    box({0,base+rise+.058f,spine*.5f},{width+.028f,.129f,spine+.452f},e.plaster,Limewash);
}
