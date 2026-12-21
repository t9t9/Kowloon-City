#pragma once
#include "stairs.hpp"
namespace kc {
struct District : Stairs {
    float outside_level[2][2]{};
    #include "details.inl"
    void wing(float s,float side) {
        // The central four wings share a roof level so the user can follow the parapet.
        frame();
        float inner=side>0?2.925f:2.23f;
        float center=(inner+13)*.5f;
        slab({(inner+3.81f)*s,0,6*side},{13*s,3.41,26*side},0xab9275);
        slab({inner*s,3.418,6*side},{13*s,top,26*side},0x928874);
        frame({inner*s,0,16*side},-X*s);
        for(int j=0;j<4;j++){
            int index= (side<0?8:0)+(s>0?4:0)+j;
            const int types[]={0,2,3,1,2,0,1,3, 2,1,0,2,1,3,0,2};
            const int boards[]={0,2,3,1,4,5,1,3, 7,8,6,2,1,3,9,4};
            origin=V(inner*s,0,16*side)+R*(-7.5f+j*5);
            shop(types[index],boards[index],j%2==(s>0?0:1)||j==2,index);
        }
        origin={inner*s,0,16*side};
        facade(20,9,6);
        for(int j=0;j<10;j++){
            float x=r(-.13,.12),y=r(3.26,4.67),z=r(.48,.935);
            cable({-10,y,z},{10,y+r(.1,.7),z+.19f},r(.14,.73),r(.012,.035),choose({wire,iron,0x5a351f}),15);
        }
        for(float pos:{-9.8f,-5.11f,.18f,5.06f,9.74f}){
            drain(pos,0,r(6.7,12),.087);
            for(float y:{.34f,1.88f,2.43f}) {
                box({pos,y,.379},{.224,.34,.22},iron,Metal);
                rod({pos,y,.427},{pos+.36f,y+.42f,.444},.029f,rust);
            }
        }
        frame({s*center,0,26*side},Z*side);
        float width=13-inner;
        facade(width,9,3);
        for(int j=0;j<3;j++) {
            V p=X*((j-1)*width/3);
            shutter(p,width/3-.03f,4+j);
            tube(p+V(0,2.71,.48),1.47,0xffbd76,2.7,4.73);
            if(j==1)projecting(p+V(0,5.7,.41),9,0xff4929,2.43);
        }
        frame({s*(6.f+inner)*.5f,0,6*side},-Z*side);
        residential(6.f-inner,8,1,3.5f,3.5f,side*s>0?3:0);
        frame({s*center,0,6*side},-Z*side);
        slab({-width*.5f,0,-.16},{width*.5f,3.5,.034f},0x927b61);
        int n=side>0?(s>0?10:5):(s>0?2:12);
        V front=X*(s*side*3.04f);
        box(front+V(0,2.66,.17),{3.44,.85,.21},iron,Metal);
        panel(front+V(0,2.66,.285),3.34,.77,Board,n,.67);
        tube(front+V(0,2.1,.56),1.57,0xffc786,1.18,4.53);
        plant(front+V(1.29,0,.47),1.48);
        panel(front+V(-1.2,1.28,.044),.81,1.1,Paper,pick(4));
        frame({13*s,0,16*side},X*s);
        facade(20,9,6,1,false);
        for(int i=0;i<5;i++)shutter({-8.f+i*4.f,0,.084f},3.945f,pick(11));
        // The upper lanes are bordered on both sides. Leave the stairs unobstructed.
        for(float x:{inner+.11f,12.88f}){
            frame({x*s,top,16*side},X);
            parapet({},20);
        }
        frame({center*s,top,25.89f*side});
        parapet({},width);
        frame({(6+inner)*.5f*s,top,6.085f*side});
        parapet({},6-inner);
        frame({s*center,top,16*side},Z*side);
        for(int i=0;i<3;i++){
            V p=V((i==1?1:-1)*s*side*2.67f,0,-6.f+i*6.3f);
            if(i!=1) tank(p,r(.91,1.18));
            else {
                box(p+Y*1.26,{3.11,2.52,4.66},0x7d9086,Corrugated,true);
                box(p+Y*2.60,{3.42,.122,4.98},0x934b32,Corrugated);
                panel(p+V(0,1.55,2.345),1.95,1.15,Glass,pick(8),1.95f);
                tube(p+V(0,2.29,2.5),1.55,0xffaa54,2.32,4.15);
            }
            antenna(p+V(.79,0,-1.33),r(3.55,6.89));
        }
        frame();
    }
    void outer(float s,float d) {
        // Stagger upper masses and tower heights while preserving an arcaded side passage.
        frame();
        slab({15.96f*s,0,1.83f*d},{27*s,3.46f,26*d},0x867d70);
        int h=s>0?(d>0?10:9):(d>0?8:11);
        outside_level[s>0][d>0]=h*3.5f;
        slab({15.96f*s,3.4f,1.83f*d},{27*s,h*3.5f,26*d},0x959383);
        frame({15.96f*s,0,13.915f*d},-X*s);
        facade(24.17f,h,7,1,false);
        for(int i=0;i<6;i++) {
            V p=X*(i*4.f-10.f);
            shutter(p+Z*.083f,3.976f,pick(10));
            if(i%2==0){
                tube(p+V(0,2.58,.48),1.16,0xb7f4d3,2.6,4.44);
                crate(p+V(1.66,0,.52),0xaf7955);
            }else panel(p+V(1.3,1.59,.195),.76,.98,Paper,pick(4));
        }
        frame({27*s,0,d*13.915f},X*s);
        facade(24.17f,h,7,1,false);
        for(int i=0;i<6;i++){
            V p=X*(i*4.f-10.f);
            shutter(p+Z*.083f,3.994,pick(12));
            if(i%2)bulb(p+V(.35,2.49,.46),0xffba6c,2.69,5.56);
        }
        for(int b=0;b<=1;b++){
            frame({21.48f*s,0,d*(b?26.f:1.83f)},Z*(b?d:-d));
            facade(11.04,h,3,1,false);
            for(int i=0;i<3;i++)shutter(V((i-1)*3.64,0,.082),3.625,pick(12));
            tube({0,2.67,.429},1.6,b?0xffbc79:0xc4f9e6,3.18,5.6);
        }
        // Roof extensions are laid out after the accessible wings so their
        // details cannot change room contents or exterior window placement.
        rng.discard(25);
        frame();
    }
    #include "minibus.inl"
    #include "neighborhood.inl"
    #include "household.inl"
    #include "arcade.inl"
    #include "estate.inl"
    #include "landscape.inl"
    #include "ambient.inl"
    void street() {
        frame();
        box({5,-.14,0},{122,.28,76},0x958d81,Street,true);
        box({0,.016,0},{112.51,.034,56.25},0x988f85,Pavement);
        for(float s:{1.f,-1.f}){

            for(int j=-11;j<=11;j++) {
                float x=5.83f*j;
                if(x>=-55 && x<66 && (s<0 || x>-26))box({x,.006,33*s},{2.82,.01,.132},0xd2c7ac,Enamel);
                if(s>0 && abs(j)<7)box({61*s,.006,x},{.132,.01,2.82},0xd2c7ac,Enamel);
                if(abs(j)<2||abs(j)==5||abs(j)>9||(j<0&&s>0))continue;
                rail({x-2.82f,0,28.41f*s},{x+2.82f,0,28.41f*s},.93f,12);
                hit({x,.51,28.41f*s},{5.68,1.02,.1});
            }
            for(float x:{-50.f,-38.f,-27.f,-14.f,8.f,24.f,38.f,51.f}){
                if(x<-28 && s>0)continue;
                V p={x,0,28.58f*s};
                rod(p,p+Y*7.26f,.107,iron,Metal,8,.62);
                rod(p+Y*7.17f,p+V(0,7.54,1.87f*s),.066f,iron);
                tube(p+V(0,7.42f,1.87f*s),1.18,0xffb563,9.7,11,true);
            }
        }
        minibus({7.76f,0,30.92f},-.154f); minibus({-18.66f,0,-35.76f},3.17f);
        // Preserve existing tenant/window layouts when replacing the backdrop.
        rng.discard(1032);
    }
    void atmosphere() {
        frame();
        for (int j=0;j<47;j++) {
            float z=r(-25,25), a=r(5.15,26),span=std::abs(z)<6?6.f:(z>0?2.925f:2.23f);
            if (std::abs(z-3.12)<1.45)continue;
            V p={-span,a,z}, q={span,a+r(-.33,2.16),z+r(-.76,.76)};
            if(j%4==0) laundry(p,q,r(.29,1.20),int(span*2.15f));
            else cable(p,q,r(.3,1.61),r(.011,.036));
        }
        for(float z:{24.72f,20.8f,15.81f,10.78f,6.4f,-7.4f,-15.1f,-23.96f}){
            float y=r(4.51,6.36);
            for(int j=0;j<5;j++)cable({-2.88f,y+j*.12f,z},{2.89f,y+r(-.08,.34),z+r(-.35,.35)},r(.28,1.06),r(.011,.024));
        }
        for(float s:{-1.f,1.f}){
            // Litter follows the edges, preserving the walking line.
            tier=2;
            for(int j=0;j<302;j++){
                V p={s*r(.81,2.4),.039f,r(-25.89,25.79)};
                float a=r(0,tau);
                V u=V(cosf(a),0,sinf(a));
                face(p,u*r(.025,.145),Y.cross(u)*r(.042,.113),choose({0xb1874a,0x877255,0xccc5b2,0x62614b}),Cotton);
            }
            tier=0;
            for(float z:{-22.f,-13.f,-4.f,5.f,14.f,23.f}){
                V p={s*1.34f,.042f,z};
                box(p,{.32,.015,.76},0x292622,Metal);
                for(int i=0;i<15;i++)box(p+V(0,.013,-.35f+i*.05f),{.325,.02,.019},0x766c5a,Gilt);
            }
            // Covered service lane and connecting struts.
            box({14.49f*s,3.42,0},{2.98,.15,51.5},0x645b4e,Corrugated,true);
            for(int j=0;j<7;j++){
                float z=7.7f*j-23.1f;
                tube({14.41f*s,2.97,z},1.17,0xa8dada,1.7,4.38,true);
                box({14.47f*s,3.17,z+.94f},{3.19,.255,.16},rust,Metal);
            }
            for(int j=0;j<5;j++)rod({(13.29f+.15f*j)*s,2.86,-25.75},{(13.29f+.15f*j)*s,2.86,25.75},.067,iron);
        }
        laundry({-6,5.51,-2.66},{6,6.71,-2.66},1.07f,13);
        projecting({-5.21f,5.0f,-5.87f},5,0xff4125,3.34f);
        // District name over the south entrance.
        box({0,4.68,26.44},{5.74,1.45,.272},iron,Metal);
        for(float s:{-1.f,1.f}) {
            panel({0,4.68,26.44f+s*.142f},5.56,1.29,Board,12,.64,white,s*X);
            rod({s*2.5f,4.13,26.42},{s*3.24f,6.16,25.91},.054f,rust);
        }
    }
    void build(godot::Node3D *root) {
        physics=root;
        street();
        for(float s:{-1.f,1.f}){
            wing(s,1); wing(s,-1); stairwell(s); outer(s,1); outer(s,-1);
        }
        bridge(7,true);bridge(17.5f,true);bridge(top,false);
        atmosphere();tenement_details();
        neighborhood();
        passage_utilities();
        arcade();
        extension();
        landscape();
    }
};
} // kc
