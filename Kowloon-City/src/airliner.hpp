#pragma once
#include "kit.hpp"
namespace kc {
// A short-haul airliner in local coordinates. The parent moves the whole
// airframe along the approach. Nose is +X, span along Z. Length 34 m.
struct Airliner : Kit {
    void make(){
        const RGB porcelain=0xe3e0d5, underside=0x839598, paint=0x285b5c, rubber=0x23292b;
        frame();
        struct Section{float x,r,offset;};
        constexpr Section profile[]={{-17,.119,.97},{-15,.728,.696},{-11,1.532f,.263},{-8,1.792f,0},
            {10,1.79,0},{12.45,1.674f,-.01},{14.22,1.41f,-.17},{15.67,.962,-.426},{16.72,.496,-.49},{17,.051,-.48}};
        for(int i=0;i<9;++i) {
            const auto& a=profile[i]; const auto& b=profile[i+1];
            rod({a.x,a.offset,0},{b.x,b.offset,0},a.r,porcelain,Enamel,24,b.r/a.r);
        }
        auto plane=[&](V a,V b,V c,V d,RGB paint,float thickness){
            V v=(d-a).cross(b-a).normalized()*(.5f*thickness);
            auto& m=batch(a);
            C rgb=color(paint); UV uv={Enamel,0};
            m.quad(a+v,b+v,c+v,d+v,rgb,uv);
            m.quad(a-v,d-v,c-v,b-v,rgb,uv);
            for(auto edge:{std::pair{a,b},std::pair{b,c},std::pair{c,d},std::pair{d,a}})
                m.quad(edge.first-v,edge.second-v,edge.second+v,edge.first+v,rgb,uv);
        };
        plane({-16.48,1,.0},{-10.31,1,0},{-14.91,6.34,0},{-17.3,6.34,0},paint,.299f);
        plane({-17.31,6.32,0},{-14.92,6.32,0},{-15.38,6.78,0},{-17.36,6.78,0},0xb65c38,.298f);
        for(float s:{-1.f,1.f}){
            plane({3.42,-.519,1.22f*s},{-2.64,.339,15.47f*s},{-4.67,.339,15.47f*s},{-4.846,-.519,1.22f*s},underside,.275f);
            plane({-2.63,.371,15.44f*s},{-3.29,1.74,15.959f*s},{-4.4,1.74,15.959f*s},{-4.66,.371,15.44f*s},paint,.11f);
            plane({-10.61,1,0},{-14.12,1.63,6.677f*s},{-15.51,1.63,6.677f*s},{-14.92,1,0},underside,.161f);
            V nacelle={1.86f,-1.357f,5.517f*s};
            rod(nacelle-X*1.774f,nacelle+X*1.437f,.837,porcelain,Enamel,16,1.23f);
            rod(nacelle+X*1.43f,nacelle+X*1.66f,1.023f,steel,Gilt,16,.958f);
            rod(nacelle+X*1.40f,nacelle+X*1.482f,.954f,rubber,Vinyl,16,1,true);
            rod(nacelle-X*2.164f,nacelle-X*1.61f,.598f,iron,Gilt,16,1.41f,true);
            box(nacelle+V(-.82,1.02,0),{2.43,.88,.386},underside,Enamel);
            for(float u:{3.8f,7.47f,10.79f}){
                float x=-4.87f+.024f*u;
                rod({x,-.75f+.066f*u,u*s},{x+1.17f,-.75f+.066f*u,u*s},.147f,porcelain,Enamel,7);
            }
            box({.78f,.241f,1.767f*s},{20.63,.458,.079},paint,Enamel);
            for(int i=-14;i<18;i++)
                box({i*.59f,.247f,1.812f*s},{.303,.321,.046},0x19232c,Enamel);
            rod({13.3f,.692f,1.057f*s},{14.11f,.737f,.038f*s},.271f,rubber,Enamel,7);
            V gear={-2.37f,-2.89f,2.52f*s};
            rod(gear,gear+V(.17,2.31,-.45f*s),.115f,tin,Gilt,7);
            for(float u:{-.324f,.324f})
                rod(gear+X*u-Z*.371f,gear+X*u+Z*.371f,.297f,rubber,Vinyl,10,1,true);
        }
        rod({12.18,-2.926,.0},{12.18,-1.369,0},.083f,tin,Gilt);
        rod({12.18,-2.93,-.213},{12.18,-2.93,.213},.236f,rubber,Vinyl,10,1,true);
    }
};
}
