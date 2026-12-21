#include "roofscape.inl"
#include "terrace.inl"
#include "groundworks.inl"
#include "services.inl"
void extension(){
    rng.seed(19790528);
    for(float s:{-1.f,1.f}){
        for(float end:{-1.f,1.f}) build_court_end(s,end);
        court_gate(s,false);
        court_gate(s,true);
        frame();
        box({s*court_center,.038f,0},{court_end-court_begin,.009f,court_half*2},0xaaa093,Pavement);
        for(float t:{-1.f,1.f}) {
            for(float dx:{.0f,.29f,.471f}){
                V a={s*31.28f,4.83f+dx,t*7.33f};
                cable(a,a+V(s*14.27f,.86,t*.461f),1.03f+dx,.017f,wire,14);
            }
            V a={s*31.32f,8.66f,t*6.46f};
            laundry(a,a+V(s*13.98f,1.33f,.487f),1.245f,17);
            cable(a+Y*2.72f,a+V(s*13.98f,1.98f,-.3f),1.06,.022,wire,16);
        }
        light({s*court_center,5.54f,-.34f},0x9bc5e6,3.35f,13.14f);
        // Sky-facing plaster catches cool fill down the shaft. Two small warm
        // spill lights pick out the occupied landings behind the grilles.
        for(float y:{12.1f,20.4f,29.3f}) {
            light({s*court_center,y,-1.27f},0xa9c6e8,6.31f,13.5f);
            light({s*32.73f,y-.28f,2.61f},0xffaa72,1.79f,5.6f);
            light({s*42.89f,y+.491f,-6.93f},0xffc880,2.31f,5.2f);
        }
    }
    // Dress the courts only after all of the properties have been laid out.
    for(float s:{-1.f,1.f}){
        market_court(s);
        for(float d:{-1.f,1.f})lived_in_roof(s,d);
    }
    frame();
    kerb_and_stops();
    street_services();
}
static constexpr float court_begin=31.16f,court_end=45.65f,court_half=8.55f;
static constexpr float court_center=(court_begin+court_end)*.5f;
static constexpr float plinth=3.61f;

// Street-front folding gates, transom windows and shallow service counters.
// The two through passages are built separately from the closed units.
void shop_row(float span,int count,int seed,bool side_lane=false){
    float dx=span/count;
    for(int j=0;j<count;++j){
        int k=(seed+3*j)%17;
        float x=dx*(j+.5f)-span*.5f;
        V p=X*x;
        RGB paint=choose({0x65796c,0x436261,0x868275,0x944d3d,0x546b76});
        if(k%3==0 || (!side_lane && k%4==1)){
            display_case(x,dx-.052f,k,.095f);
            hit(p+V(0,1.03,.164),{dx-.086f,2.06,.334});
        }else{
            box(p+V(0,1.797,.017),{dx-.017f,3.59,.122},0xbdb69c,Pilotis);
            float w=dx-.394f;
            box(p+V(0,1.21,.141),{w,2.406,.098},paint,Sheet);
            reveal(p+V(0,1.21,.252),w,2.421f,.159f,paint,Band);
            int tenant=k%4==2?shop_for_sign[(k*7)%12]:k%8;
            panel(p+V(0,2.733,.092),w,.479,Transom,tenant,.41f);
            for(int i=-3;i<=3;++i)box(p+V(w*i*.164f,2.736,.171),{.036,.536,.065},paint,Band);
            box(p+V(0,2.47,.213),{w+.046f,.085,.206},paint,Band);
            box(p+V(0,.11,.22),{w+.06f,.2,.3},0x888375,Cement);
            tier=1;
            if(k%2){
                for(int i=0;i<11;++i){
                    float a=-.5f*w+i*w/11,b=a+w/11;
                    box(p+V(a,1.292,.228),{.042f,2.265,.071},paint,Band);
                    for(int n=0;n<3;n++){
                        V q=p+V(a,.247f+n*.66f,.277f),end=q+X*(b-a);
                        rod(q,end+Y*.63f,.016f,iron,Band,4);
                        rod(end,q+Y*.63f,.016f,iron,Band,4);
                    }
                }
            } else {
                for(int n=0;n<27;n++)box(p+V(0,.201f+n*.081f,.197),{w,.018,.023},iron,Band);
            }
            tier=0;
            if(k%3==2)panel(p+V(.64,1.47,.302),.391,.52,Paper,k%4);
            if(k%4==2){
                panel(p+V(0,3.173,.093),w*.816f,.49f,Board,(k*7)%12,.18f);
                tube(p+V(0,3.47,.472),1.31,0xffe3ac,2.38f,5.27f);
            }else if(k%3==1)bulb(p+V(.74,2.96,.486),0xffc98e,1.56,4.71);
        }
        V column=p+V(dx*.5f-.082f,1.8,.1);
        box(column,{.177,3.6,.383},0xb4b6a1,Pilotis);
        box(column-Y*1.701f,{.251,.22,.439},0x737771,Cement);
    }
}

// Equipment is fixed to the wall. Corner risers and stair landing windows
// break up the long, unbroken walls between adjacent properties.
void party_wall(V pos,V normal,float w,float base,float rise,int seed){
    if(rise<.69f || w<.65f)return;
    frame(pos+Y*base,normal);
    RGB dye=seed%2?0xd9cbb0:0xb3b5a4;
    face({0,rise*.5f,.018},X*(w-.021f),Y*(rise-.028f),dye,Limewash);
    float x=std::min(w*.31f,1.87f);
    for(float y=1.52f;y<rise-.78f;y+=2.98f) {
        for(float s:{-1.f,1.f}){
            casement({x*s,y,.026},std::min(w*.32f,1.39f),1.177f,0x596259,
                        pick(4)?12+pick(4):pick(11),1.14f,false);
        }
    }
    tier=1;
    V q={.427f*w,0,.104f};
    rod(q,q+Y*rise,.065f,0x5b6257,Band,7);
    for(float y=.17f;y<rise;y+=1.96f)rod(q+Y*y,q+Y*(y+.093f),.087f,iron,Metal,7);
    tier=0;
}

void build_court_end(float sign,float end){
    // The plan uses unequal building plots. Two rows of three stair buildings
    // step back independently where each long elevation meets the side road.
    struct Plot { float x0,x1,z0,z1,height,pitch; int floors,id; };
    Plot row[2][3];
    static constexpr int levels[4][6]={
        {11,10,10, 9,10,8}, {10,12,11, 10,9,11},
        {11,10,12, 8,11,10}, {12,11,10, 9,10,10}
    };
    static constexpr float front[4][3]={
        {24.93f,26.19f,24.57f},{26.12f,25.17f,25.14f},
        {24.81f,25.63f,26.21f},{25.96f,24.59f,25.84f}
    };
    const int n=(sign>0?2:0)+(end>0?1:0);
    const float depth_break=16.45f+(n%3)*.523f;
    const float split=court_begin+(n%2?7.687f:6.93f);
    const float x[]={court_begin,split,court_end,53.92f};
    for(int i=0;i<2;i++) for(int j=0;j<3;j++) {
        int which=3*i+j, key=n*6+which;
        float pitch=2.936f+((key*7)%5)*.059f;
        int count=levels[n][which];
        float z0=i?depth_break:court_half;
        float z1=i?front[n][j]:depth_break;
        float edge=j==2 && i? x[3]-(n%3)*.624f : x[j+1];
        if(j==2 && !i && n==0)edge-=.401f;
        row[i][j]={x[j],edge,z0,z1,plinth+pitch*count,pitch,count,key};
    }
    for(int i=0;i<2;i++)for(int j=0;j<3;j++){
        const Plot& b=row[i][j];
        ++blocks;
        float w=b.x1-b.x0,d=b.z1-b.z0;
        V pos={sign*(b.x0+w*.5f),0,end*(b.z0+d*.5f)};
        frame();
        box(pos+Y*b.height*.5f,{w-.006f,b.height,d-.006f},0xaea491,Limewash,true);
        if(i || j!=2){
            float dir_z=i?end:-end;
            frame(pos+Z*(dir_z*d*.5f),Z*dir_z);
            int count=j==2?3:2;
            int pier=j==2 && i && n!=1?(end*sign>0?2:0):-1;
            const int patterns[]={0,2,3,1,5,4};
            int type=patterns[(b.id*5+n*3+(i?0:4))%6];
            residential(w,b.floors,count,plinth,b.pitch,type,pier);
            shop_row(w,2,b.id+3);
        }
        if(j==0 || j==2){
            float dir_x=j?sign:-sign;
            frame(pos+X*(dir_x*w*.5f),X*dir_x);
            int count=d>8.7f?3:2;
            int style=j==0?(i?0:5):((n+1)%3==0?4:1);
            residential(d,b.floors,count,plinth,b.pitch,style,-1,j==0);
            shop_row(d,2,b.id+12,j==0);
        }
        for(int neighbor:{-1,1}){
            if(j+neighbor>=0 && j+neighbor<3){
                const Plot& next=row[i][j+neighbor];
                V delta=X*(sign*neighbor);
                V face_pos=pos+delta*w*.5f;
                party_wall(face_pos,delta,d,next.height,b.height-next.height,b.id);
                if(b.z1>next.z1+.09f) {
                    float strip=b.z1-next.z1;
                    frame(face_pos+Z*end*((d-strip)*.5f),delta);
                    face({0,b.height*.5f,.023},X*strip,Y*b.height,0xc4bcac,Limewash);
                }
            }
        }
        const Plot& adjacent=row[1-i][j];
        V delta=Z*(i?-end:end);
        party_wall(pos+delta*d*.5f,delta,w,adjacent.height,b.height-adjacent.height,b.id);
        if(j==2 && b.x1>adjacent.x1+.07f){
            float strip=b.x1-adjacent.x1;
            frame(pos+delta*d*.5f+X*sign*((w-strip)*.5f),delta);
            face({0,b.height*.5f,.016f},X*strip,Y*b.height,0xd0c8b9,Limewash);
        }
        crown(pos+Y*b.height,w,d,b.id);
    }
    frame();
}

// Build over the entry passage. Only the two piers land at street level.
// The main east/west axis passes through both arches without a load screen.
void court_gate(float sign, bool outside) {
    const float inner=outside?court_end:28.84f,outer=outside?54.11f:court_begin;
    float w=outer-inner,h=outside?(sign>0?35.73f:38.71f):(sign>0?32.24f:34.17f);
    int floors=outside?11:10;
    float step=(h-plinth)/floors;
    float center=sign*(inner+outer)*.5f;
    ++blocks;
    frame();
    box({center,(plinth+h)*.5f,0},{w,h-plinth,court_half*2-.018f},0xbeb8ab,Limewash,true);
    for(float s:{-1.f,1.f}){
        // Each pier begins in world space, including after the opposite shop front.
        frame();
        float depth=court_half-1.952f;
        V p={center,0,s*(court_half+1.952f)*.5f};
        box(p+Y*plinth*.5f,{w,plinth,depth-.012f},0xd2c9ac,Pilotis,true);
        for(float normal:{1.f,-1.f}){
            frame(p+X*(normal*w*.5f),normal*X);
            if(outside||normal==sign)shop_row(depth,2,29+int(s*sign)+(normal>0?4:0));
            else {
                for(float dx:{-1.635f,1.635f}) {
                    panel({dx,1.73,.04},1.97,1.441,Paper,pick(4));
                    tube({dx,2.907,.311},1.28,0xb4dccc,.83,3.62);
                }
            }
        }
        frame({center,0,s*1.952f},-s*Z);
        for(int i=0;i<(outside?3:1);i++){
            V atwall={w*((i+.5f)/(outside?3:1)-.5f),0,.034};
            box(atwall+Y*.717f,{outside?2.792f:w-.12f,1.429f,.09f},0x5d847c,Pilotis);
            panel(atwall+Y*2.17f,.864f,1.123f,Paper,pick(4));
            for(int k=0;k<3;k++) {
                V u=atwall+V(0,2.884f+k*.119f,.123);
                float length=w/(outside?6:2);
                rod(u-X*length,u+X*length,.048f,k==2?rust:iron,Metal,7);
            }
        }
        frame({center,0,s*court_half},s*Z);
        if(!outside)residential(w,floors,1,plinth,step,5,-1,true);
    }
    for(float ns:{1.f,-1.f}) {
        V normal=X*ns;
        frame(V(center,0,0)+normal*w*.5f,normal);
        if(outside||ns==sign) {
            int pier=outside && ns==sign?(sign>0?3:1):-1;
            residential(court_half*2,floors,5,plinth,step,outside?1:4,pier);
            box({0,3.242,.184},{3.97,.713,.277},0x355347,Band);
            panel({0,3.242,.329},3.83,.624,Board,outside?12:7,.52f);
            for(float t:{-1.f,1.f})box({t*1.86f,1.779,.119},{.268,3.557,.321},0xb1b4a1,Pilotis,true);
        }else {
            for(int j=0;j<floors;j++)for(int i=-2;i<=2;++i)
                casement({i*3.37f,plinth+(j+.55f)*step,.031},1.95,1.42,0x4a675e,12+pick(4),.147f,false);
        }
    }
    frame();
    for(float f:{-.337f,.337f})tube({center+f*w,3.226,0},1.67,0xcdffe6,1.86f,4.87f,true);
    if(outside){
        for(float z:{-court_half*.5f,court_half*.5f})crown({center,h,z},w,court_half,sign>0?(z>0?25:26):(z>0?27:28));
    }else{
        box({center,h+.15f,0},{w,.301,court_half*2},0x83817a,RoofFelt);
        for(float z:{-7.f,0.f,7.f}) {
            antenna({center,h+.28f,z},3.48f);
            box({center,h+.621f,z-.37f},{1.25,.729,1.55},0x908d7b,Band);
        }
    }
    frame();
}
