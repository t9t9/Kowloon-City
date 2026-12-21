#pragma once
#include "tenements.hpp"

namespace kc {
struct Stairs : Tenements {
    static constexpr int storeys=9;
    static constexpr float top=3.5f*storeys;
    static constexpr float south=1.94f,north=-1.45f;
    void flight(float x,float y,bool outward) {
        float start=outward?south:north,end=outward?north:south;
        float tread=(end-start)/10.f;
        // Put an inclined Jolt surface immediately under the step nosings.
        float theta=atanf(-1.75f/(end-start));
        hit({x,y+.875f-.068f/cosf(theta),(start+end)*.5f},{1.86f,.136f,std::hypot(end-start,1.75f)},theta);
        for(int i=0;i<10;i++) {
            float z=start+tread*(i+.5f);
            box({x,y+i*.175f+.021f,z},{1.86f,.305f,std::abs(tread)+.001f},0x968c77,Cement);
            box({x,y+i*.175f+.174f,z-tread*.444f},{1.85f,.015f,.032f},0xbcb18d,Metal);
        }
        for(float s:{-.5f,.5f}) {
            V a={x+1.78f*s,y,start},b={x+1.78f*s,y+1.75f,end};
            rail(a,b,.94f,12);
            rod(a+.96f*Y,b+.96f*Y,.046f,0x9b3920,Enamel,10);
        }
    }
    void apartment(float side,float y,int k){
        const float x=11.51f*side;
        RGB tile=(k%3?0xafb8a0:0xb99268);
        box({x,y-.095f,1.37f},{3.03,.19,9.22f},tile,Tile,true);
        box({x,y+1.75f,-3.15f},{3.04,3.52,.18},0xdfc791,Plaster,true);
        panel({x,y+1.51f,-3.043f},2.64f,2.85f,Shop,(k+1)%3,.17f);
        box({x,y+.446f,-2.73f},{2.89,.89,.56},jade,Timber,true);
        for(int j=0;j<7;j++)jar({x+r(-1.22,1.22),y+.907f,-2.62f},r(.86,1.52),choose({cream,jade,0xab5026}));
        V t={x,y,.142f};
        drum(t,.25,.69,iron,Metal);drum(t+Y*.688f,.67,.085,0xac5d2c,Timber,1,20);
        hit(t+Y*.39f,{1.13,.79,1.13});
        bowl(t+V(.26,.776,.23));bowl(t+V(-.16,.776,-.32));
        stool(t+V(-.33,0,-.87),vermilion);stool(t+V(.31,0,.94),jade);
        box({x,y+.268f,5.14f},{2.42,.54,1.46},0x7e4b2a,Timber,true);
        box({x,y+.636f,5.14f},{2.37,.23,1.415},cream,Cotton);
        box({x-.75f,y+.795f,5.14f},{.42,.13,.92},white,Cotton);
        box({x+.55f,y+.815f,5.14f},{1.24,.18,1.42},0x656f82,Cotton);
        plant({x+.95f*side,y,3.43f},1.39);
        bulb({x,y+2.88f,.18f},0xffba69,2.11,5.27,k==0||k==2);
        panel({x,y+1.99f,5.934f},2.3f,1.66f,Glass,12+pick(4),.31f,white,-X);
    }
    void stairwell(float s) {
        frame();
        const RGB paint=0xb1c1b0;
        slab({6*s,0,-3.32},{13*s,top,-3.16},paint);
        slab({6*s,0,5.95},{13*s,top,6},0x988875);
        slab({12.89f*s,0,-3.16},{13*s,top,5.95},paint);
        slab({6*s,0,-3.16},{6.12f*s,top,1.97},0x90897a);
        slab({6*s,0,4.26},{6.12f*s,top,5.95},0xb2a48f);
        slab({9.89f*s,0,-3.16},{10.05f*s,top,2.23},paint,Tile);
        slab({9.89f*s,0,3.96},{10.05f*s,top,5.95},paint,Tile);
        // The north passage underneath the upper floors opens to the perimeter lane.
        slab({6*s,3.33,-6},{13*s,top,-3.29},0x9f947b);
        tube({9.4f*s,2.85,-4.65},1.57,0xc1ffe7,3.4,4.35);
        for(int j=0;j<4;j++)rod({6*s,2.89,-5.7f+j*.18f},{13*s,2.89,-5.7f+j*.18f},.07f,iron);
        for(int k=0;k<=storeys;k++) {
            float y=k*3.5f;
            slab({6*s,y-.20f,south},{10.05f*s,y,6},0xbca98c,Cement);
            if (k==storeys)break;
            slab({6*s,y+1.55f,-3.19},{10*s,y+1.75f,north},0x978f7c,Cement);
            flight(7.06f*s,y,true); flight(8.95f*s,y+1.75f,false);
            hit({8.005f*s,y+1.75f,.245f},{.085f,3.5f,3.37f});
            for(float x:{6.21f,9.82f})rod({x*s,y,-2.8},{x*s,y+3.5f,-2.8},.069f,iron);
            for(float z:{2.1f,4.14f})box({6.031f*s,y+1.26f,z},{.245,2.52,.25},jade,Metal,true);
            if(k!=0 && k!=2 && k!=5){
                rail({6*s,y,2},{6*s,y,4.26},1.11,11);
                hit({6*s,y+.84f,3.12},{.17,1.68,2.24});
            }
            box({6.04f*s,y+3.0f,3.12},{.26,1.0,2.3},jade,Metal,true);
            panel({5.898f*s,y+2.98f,3.12f},2.13,.63,Board,14,.35,white,Z*s);
            box({9.96f*s,y+3.07f,3.11f},{.23,.91,1.78},jade,Metal,true);
            tube({7.6f*s,y+2.966f,3.2},1.145f,0xbefbe8,2.58,4.61);
            panel({7.6f*s,y+1.49f,5.937f},1.14,1.46,Paper,k%4,.1f,white,-X);
            tube({8*s,y+4.61f,-2.34},1.34,0xffd49e,3.5,4.77);
            apartment(s,y,k);
        }
        slab({10*s,top-.199f,-3.32},{13*s,top,6},0x999e91,Cement);
        hit({6.02f*s,top+.9f,-1.99f},{.15,1.8,7.96f});
        hit({6.02f*s,top+.9f,5.045f},{.15,1.8,1.89f});
        hit({12.99f*s,top+.9f,0},{.15,1.8,12});
        for(float x:{6.07f,12.94f}) {
            if(x>12) { rail({s*x,top,-6},{s*x,top,6},1.07f,25);continue; }
            for(float z:{-1.982f,4.98f}){
                float len=z>0?1.98f:7.92f;
                rail({s*x,top,z-len*.5f},{s*x,top,z+len*.5f},1.07f,12);
            }
        }
        // Leave a clear doorway between landing and bridge.
        {
            box({s*6.11f,top+1.72f,.031f},{.19,3.44,3.91},0x799288,Corrugated,true);
            box({s*9.965f,top+1.72f,-.62f},{.148,3.44,5.26},0x6e746c,Corrugated,true);
            box({s*8.03f,top+1.72f,-3.23f},{3.96,3.44,.22},0x777266,Corrugated,true);
            box({s*8.03f,top+3.39f,-.61f},{4.33,.138,5.89},rust,Corrugated,true);
            rail({6.2f*s,top,1.94f},{7.999f*s,top,1.94f},1.015f,10);
            hit({7.055f*s,top+.71f,1.94f},{1.88,1.42,.13});
            tube({8.12f*s,top+2.83f,1.69f},1.67,0xffdb93,3.05,4.57);
        }
        frame({6*s,0,-2.021f},-X*s);
        facade(7.944f,9,2,1,false);
        frame({13*s,0,1.37},X*s);
        facade(9.24f,9,3);
        frame();
    }
    void bridge(float y,bool covered) {
        frame();
        box({0,y-.123f,3.12},{12.13,.246,2.10},0x77685a,Cement,true);
        for(float z:{2.132f,4.108f}){
            box({0,y-.22f,z},{12.08,.415,.14},0x7a3e27,Metal);
            rail({-6,y,z},{6,y,z},1.07f,44,true);
            hit({0,y+.883f,z},{12.05,1.76,.105});
            if(!covered)continue;
            for(float x:{-5.94f,-3.f,0.f,3.f,5.94f}) {
                box({x,y+1.54f,z},{.109,3.11,.116},rust,Metal);
                box({x,y+2.87f,3.12},{.118,.12,2.24},iron,Metal);
                rod({x,y+2.31f,z},{x+.6f,y+2.88f,z},.033f,rust);
            }
            rod({-6,y+2.91f,z},{6,y+2.91f,z},.084f,rust);
        }
        if (covered){
            box({0,y+3.12f,3.12},{12.1,.166,2.55},0x686d6c,Corrugated,true);
            for(float x:{-3.37f,3.37f})tube({x,y+2.749f,3.12},1.53,0xffce87,2.6f,4.7f,true);
        }
    }
};
}
