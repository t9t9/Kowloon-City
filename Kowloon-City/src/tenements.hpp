#pragma once
#include "market.hpp"

namespace kc {
struct Tenements : Market {
    #include "frontage.inl"
    void aircon(V p) {
        box(p,{.815,.52,.55},choose({0xbdbcb2,0x978a77,0xd2c9af}),Metal);
        box(p+V(-.09,0,.283),{.55,.414,.027},0x272d2d,Enamel);
        tier=2;
        for(int k=-5;k<=5;k++)box(p+V(-.09,.036f*k,.302),{.557,.01,.016},0x929589,Metal);
        for(float s:{-.29f,.29f}) {
            rod(p+V(s,-.253,.26),p+V(s,-.59,-.29),.025,rust);
            box(p+V(s,-.272,0),{.052,.045,.61},iron,Metal);
        }
        cable(p+V(.28,0,-.15),p+V(.84,-.15,-.33),.4,.014);
        tier=1;
    }
    void drain(float x,float low,float high,float scale) {
        tier=1;
        rod({x,low,.187},{x,high,.187},scale,choose({0x744d32,0x8b8a77,0x524339}),Metal,8);
        for(float y=low+.32f;y<high;y+=2.54f){
            rod({x,y,.187},{x,y+.104f,.187},scale*1.28f,iron,Metal,8);
            if(pick(3)==0) {
                rod({x,y,.187},{x+.24f,y+.33f,.187},scale*.67f,rust);
                rod({x+.24f,y+.33f,.187},{x+.24f,y+.33f,-.066f},scale*.7f,rust);
            }
        }
        tier=0;
    }
    void facade(float width,int floors,int bays,int from=1,bool deep=true) {
        // Keep the older timber bays in the narrow market. On open streets the
        // stacked balconies can extend further than the alleys permit.
        bool endwall=std::abs(origin.z)>25.9f && std::abs(F.z)>.9f;
        bool court=(std::abs(origin.x)<6.1f || (std::abs(origin.z)<6.01f && std::abs(F.z)>.9f));
        if(endwall || (!deep && (court||std::abs(origin.x)>26.f))) {
            int type=endwall?(origin.x*origin.z>0?4:1):(court?0:5);
            int pier=endwall && std::abs(origin.x)>15.f ? (origin.x*origin.z>0?0:bays-1):-1;
            residential(width,floors-from,bays,from*3.5f,3.5f,type,pier,!endwall);
            return;
        }
        float cell=width/bays;
        for(int j=0;j<bays;j++) {
            float x=-width*.5f+cell*(j+.5f);
            RGB wall=choose({0xbcb299,0xc6c4b9,0x92948e,0xa69d8e,0xd1c4a7,0xb69582,0x999489,0xafb6b0});
            float out=r(.015,.207);
            for(int k=from;k<floors;k++) {
                float y=k*3.5f;
                RGB trim=choose({0x5d776c,0x7e8982,0x375253,0x51392d,0x817364,0x793f30});
                RGB wash=pick(5)?wall:choose({0xa28b79,0x788e82,0xaf8074,0x8d8b84});
                float w=cell*r(.61,.89),h=r(1.70,2.27);
                float z=out+(pick(5)<2?r(.23,.50):0);
                V p={x+r(-.055,.055),y+r(1.76,1.97),z};
                box({x,y+1.75f,out*.5f-.01f},{cell-.017f,3.487f,out+.02f},wash);
                if (z>out+.05f) box(p-Z*((z-out)*.5f),{w+.23f,h+.37f,z-out+.008f},trim,Metal);
                int chooseWindow=pick(100), n=chooseWindow<40?pick(8):(chooseWindow<50?8+pick(4):12+pick(4));
                float watts=n<8?r(.88f,3.35f):n<12?r(.56f,1.23f):.018f;
                float background=(std::abs(origin.x)>12.8f||std::abs(origin.z)>25.9f)? .77f:1.f;
                if((j*7+k*11+bays)%4==1)watts*=.34f;
                panel(p+Z*.017f,w,h,Glass,n,watts*background);
                box(p-Y*(h*.5f+.072f),{w+.27f,.125f,.424f},trim,Metal);
                tier=1;
                box({x,y+.018f,out},{cell,.14,.253},wash);
                box(p+Y*(h*.5f+.067f),{w+.16f,.104,.26},iron,Metal);
                for(float s:{-.5f,0.f,.5f})box(p+V(w*s,0,.041),{.052f,h+.111f,.061f},trim,Metal);
                if(deep && pick(4)!=0){
                    float lip=r(.21,.48);
                    V edge=p+Z*lip;
                    box(edge-Y*(h*.5f+.064f)-Z*(lip*.5f),{w+.2f,.079f,lip+.23f},iron,Metal);
                    for(int j=0;j<3;j++) {
                        V a=edge+Y*((j-1)*h*.49f);
                        rod(a-X*w*.52f,a+X*w*.52f,.019f,rust,Metal,4);
                    }
                    tier=2;
                    for(int i=0;i<=11;i++){
                        V pos=edge+X*w*(i/11.f-.50f);
                        rod(pos-Y*h*.5f,pos+Y*h*.5f,.0125,iron,Metal,4);
                    }
                    for(float s:{-.5f,.5f})for(float b:{-.5f,.5f})
                        rod(edge+V(s*w,b*h,0),edge+V(s*w,b*h,-lip),.023,iron,Metal,4);
                    tier=1;
                    if(!pick(6)) laundry(edge+V(-w*.49f,-h*.25,.082),edge+V(w*.49f,-h*.25,.082),.08,3);
                    if(!pick(6))plant(edge+V(-w*.36,-h*.5,-.16),.84f);
                }
                // Arcades visible from the street and aerial camera.
                if (!deep && (j*13+k*7)%5!=2) {
                    float lip=.59f+.12f*((k+j)%3);
                    V corner=p+Z*lip;
                    RGB frame_color= (j+k)%3?0x654635:0x57726d;
                    box(corner-Y*(h*.5f+.058f)-Z*(lip*.5f),{w+.23f,.15f,lip+.22f},wash,Plaster);
                    for(float t:{-.5f,.5f}) {
                        box(corner+X*t*w-Z*(lip*.5f),{.069f,h+.2f,lip+.18f},frame_color,Metal);
                        box(corner+X*t*w-Y*h*.5f-Z*.36f,{.115,.44,.107},iron,Metal);
                    }
                    for(int i=0;i<=8;i++){
                        V pos=corner+X*w*(i/8.f-.5f);
                        rod(pos-Y*h*.5f,pos+Y*h*.5f,.018f,frame_color,Metal,4);
                    }
                    for(float t:{-.44f,-.08f,.34f,.51f})
                        rod(corner+Y*t*h-X*w*.53f,corner+Y*t*h+X*w*.53f,.025f,frame_color,Metal,4);
                    if((k+j*3)%4==0){
                        V pt=corner+V(-w*.414f,.09f,.189f);
                        rod(pt,pt+X*w*.832f,.023f,steel);
                        garment(pt+X*.34f,.43,.82,0xbc8473,true);
                        garment(pt+X*.91f,.55,.93,0x9eafc2,false);
                        garment(pt+X*1.54f,.44,.71,0xdbd2ba,true);
                    }
                }
                if(pick(4)==0) aircon({x+.46f,y+.53f,z+.315f});
                if(pick(3)==0) {
                    V slope=V(0,-.255,.86),a=p+Y*(h*.51f+.17f);
                    face(a+slope*.5f,X*(w+.38f),-slope,trim,Corrugated);
                    face(a+slope*.5f-Y*.018f,-X*(w+.38f),-slope,iron,Corrugated);
                    for(float s:{-.5f,.5f})rod(a+X*(s*w)+slope,a+X*(s*w)-Y*.6f,.018f,iron);
                }
                tier=0;
            }
            if(pick(5))drain(x-cell*.496f,from==1?.01f:from*3.5f,floors*3.5f,r(.048,.089));
        }
    }
    void antenna(V p,float h) {
        rod(p,p+Y*h,.026f,iron,Metal,5);
        for(float d:{0.f,.69f}){
            V q=p+Y*(h-d);
            rod(q-X*.87f,q+X*.87f,.019,steel,Metal,4);
            for(int j=0;j<6;j++)rod(q+X*(j*.29f-.73f)-Z*.24f,q+X*(j*.29f-.73f)+Z*.24f,.012f,iron,Metal,4);
        }
    }
    void tank(V p,float s=1,bool solid=true){
        if(solid) hit(p+Y*1.48f*s,V(1.74,2.96,1.74)*s);
        for(float a:{-.59f,.59f})for(float b:{-.59f,.59f})
            rod(p+V(a,0,b)*s,p+V(a,1.1f,b)*s,.052f*s,rust);
        for(float a:{-.59f,.59f}){
            rod(p+V(a,0,-.59f)*s,p+V(a,1.1f,.59f)*s,.043f*s,iron);
            rod(p+V(-.59f,0,a)*s,p+V(.59f,1.1f,a)*s,.043f*s,iron);
        }
        drum(p+Y*.97f*s,.872f*s,1.93f*s,0x939992,Tank,1,28);
        for(int j=0;j<7;j++)drum(p+Y*(.97f+j*.318f)*s,.896f*s,.048f*s,0xc3c4bd,Gilt,1,20);
        drum(p+Y*2.9f*s,.886f*s,.18f*s,steel,Gilt,.23,28);
        drum(p+Y*3.061f*s,.198f*s,.064f*s,iron,Metal,1,20);
        for(float side:{-1.f,1.f}) {
            V q=p+V(.88f*side,1.013f,.005f)*s;
            rod(q,q+Y*1.848f*s,.021f*s,steel,Gilt,6);
        }
        for(int k=0;k<7;k++){
            V a=p+V(-.219f,1.276f+.243f*k,.925f)*s;
            rod(a,a+X*.438f*s,.018f*s,iron,Metal,6);
            if(k%3==0)for(float x:{0.f,.438f}){
                V b=a+X*x*s;
                rod(b,b-Z*.112f*s,.019f*s,rust);
            }
        }
        for(float x:{-.219f,.219f}){
            V q=p+V(x,1.09f,.925f)*s;
            rod(q,q+Y*1.966f*s,.021f*s,rust,Metal,7);
        }
        rod(p+V(.78,1.31,0)*s,p+V(1.13,1.31,0)*s,.067f,rust);
        rod(p+V(1.13,1.31,0)*s,p+V(1.13,0,0)*s,.067f,rust);
    }
    void parapet(V p,float w,bool solid=true){
        box(p+Y*.426f,{w,.85,.18},0x928979,Plaster,solid);
        box(p+Y*.86f,{w,.075,.22},0xb9b29f,Cement);
        if(solid)hit(p+Y*1.08f,{w,1.8f,.16});
    }
};
}
