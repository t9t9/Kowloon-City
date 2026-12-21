#pragma once
#include "Render/surface_batch.hpp"
#include "Render/cloth_surface.hpp"
#include "Render/lathe.hpp"
#include "Render/leaf_surface.hpp"
#include "Render/voxel_ao.hpp"
#include "Render/height_field.hpp"
#include "Render/opening.hpp"
#include "Render/distance_lod.hpp"
#include <godot_cpp/classes/static_body3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/character_body3d.hpp>
#include <map>
#include <array>
#include <cmath>
#include <random>
#include <cstdint>

namespace kc {
using V=godot::Vector3;
using UV=godot::Vector2;
using C=godot::Color;
using RGB=uint32_t;
const V X{1,0,0}, Y{0,1,0}, Z{0,0,1};
constexpr float tau=6.28318530718f;
constexpr RGB rust=0x90583b, iron=0x534844, wire=0x292526, tin=0xadb4af,
    jade=0x477671,cream=0xe9d7b2, vermilion=0xc83c23, steel=0xadb6ae, white=0xffffff;
enum Mat { Plaster, Metal, Corrugated, Glass, Glow, Street, Tile, Sign, Shop, Paper,
           Timber, Cotton, Enamel, Pavement, Gilt, Cement, Vinyl, Board, Door,
           Silk, Canopy, Display, Label, Faience, Foliage, Redpaint, Sheet, Tank, Stucco, Rag,
           Limewash, Band, Sash, RoofFelt, Dust, Pilotis, Loam, Turf, Granite, EstateCast, PathStone, CanopyLeaf, Ridgetop, Yard, Bark,
           Transom, Stockroom };
constexpr bool shop_glass(Mat m){return m==Display || m==Transom || m==Stockroom;}
// Retail probe rows: apothecary, grocery, tea room, electrical, noodles,
// hardware, barber, jewellery. Indices into boards.png and back.
constexpr int shop_sign[]={1,2,5,7,0,4,3,8};
constexpr int shop_for_sign[]={4,0,1,6,5,2,2,3,7,2,4,2};
inline C color(RGB c){return C::hex((c<<8)|255u);}
struct Lamp { V pos; RGB hue; float power,radius; bool cast; };
struct Kit {
    std::mt19937 rng{19871107};
    float r(float a=0,float b=1) { return a+(b-a)*float(rng()>>8)*(1.f/16777216.f); }
    int pick(int count){return int(rng()%count);}
    RGB choose(std::initializer_list<RGB> set){return set.begin()[pick((int)set.size())];}
    V origin, R=X, F=Z;
    // Local +Z points out from a shop front. Rotate details together with its facade.
    void frame(V p={},V n=Z) { origin=p; F=n; R=Y.cross(n); }
    V dir(V v) const {return v.x*R+v.y*Y+v.z*F;}
    V at(V v) const {return origin+dir(v);}
    godot::Node3D *physics=nullptr;
    int blocks=0,bays_total=0,verandas=0,compressors=0,washloads=0,headhouses=0;
    int shop_panes=0;
    std::vector<Lamp> lamps;
    std::vector<V> steam;
    int tier=0,colliders=0;
    bool surroundings=false;
    godot::PackedVector3Array ground_faces;
    std::map<std::array<int,4>,gamegpt::SurfaceBatch> sections;
    std::map<std::array<int,4>,gamegpt::SurfaceBatch> windows;
    std::map<std::array<int,4>,gamegpt::SurfaceBatch> sprays;
    gamegpt::SurfaceBatch& batch(V p) {
        const float step=surroundings?(tier==0?57.f:22.f):(tier==0?24.f:13.f);
        return sections[{tier,int(floorf(p.x/step)),int(floorf(p.y/step)),int(floorf(p.z/step))}];
    }
    void light(V p,RGB c,float power,float radius,bool shadows=false){ lamps.push_back({at(p),c,power,radius,shadows}); }
    void hit(V p,V dim,float tilt=0) {
        auto body=memnew(godot::StaticBody3D);
        auto node=memnew(godot::CollisionShape3D);
        godot::Ref<godot::BoxShape3D> shape; shape.instantiate();
        shape->set_size(dim); node->set_shape(shape);
        body->add_child(node);
        body->set_transform(godot::Transform3D(godot::Basis(R,Y,F)*godot::Basis(X,tilt),at(p)));
        physics->add_child(body); colliders++;
    }
    // Planar projection with world-scale UVs for repeatable surfaces.
    void face(V p,V across,V up,RGB c,Mat m,float param=0, UV uv={},UV size={}) {
        V u=dir(across)*.5f,v=dir(up)*.5f,q=at(p);
        if (size.is_zero_approx()) {
            size={across.length(),up.length()};
            uv={q.dot(u.normalized())-size.x*.5f,-q.dot(v.normalized())-size.y*.5f};
        }
        batch(q).quad(q-u+v,q+u+v,q+u-v,q-u-v,color(c),{float(m),param},uv,uv+size);
    }
    void panel(V p,float w,float h,Mat m,int number,float param=1,RGB c=white,V axis=X) {
        const bool window=m==Glass||m==Sash||shop_glass(m);
        const int cols=window?4:m==Sign?8:(m==Board || m==Label)?4:2;
        const int rows=(m==Sign?2:cols);
        UV uv{(number%cols+.008f)/cols,(number/cols+.008f)/rows};
        if(window){
            if(shop_glass(m))++shop_panes;
            // One aperture across all mullions. Keep the atlas coordinates
            // and energy, and store metric size and a stable seed in RGB.
            V q=at(p), u=dir(axis)*(.5f*w), v=Y*(.5f*h);
            uint32_t seed=uint32_t(lroundf(q.x*100))*73856093u ^
                          uint32_t(lroundf(q.y*100))*19349663u ^
                          uint32_t(lroundf(q.z*100))*83492791u;
            seed=(seed^(seed>>16))*0x7feb352du;
            auto& panes=windows[{tier,int(floorf(q.x/32)),int(floorf(q.y/24)),int(floorf(q.z/32))}];
            panes.quad(q-u+v,q+u+v,q+u-v,q-u-v,C(w/8,h/4,float(seed>>24)/255),
                       {float(m),param},uv,uv+UV(.246f,.246f));
            return;
        }
        face(p,axis*w,Y*h,c,m,param,uv,{.984f/cols,.984f/rows});
    }
    void box(V p,V s,RGB c,Mat m=Plaster,bool solid=false,float param=0){
        if(solid) hit(p,s);
        face(p+Z*s.z*.5f,X*s.x,Y*s.y,c,m,param);
        face(p-Z*s.z*.5f,-X*s.x,Y*s.y,c,m,param);
        face(p+X*s.x*.5f,-Z*s.z,Y*s.y,c,m,param);
        face(p-X*s.x*.5f,Z*s.z,Y*s.y,c,m,param);
        face(p+Y*s.y*.5f,X*s.x,-Z*s.z,c,m,param);
        face(p-Y*s.y*.5f,X*s.x,Z*s.z,c,m,param);
    }
    void reveal(V p, float width,float height,float depth,RGB c, Mat m=Metal,float splay=.015f){
        const V front=at(p);
        gamegpt::line_opening(batch(front),front,front-F*depth,R,Y,{width,height},
              {width-splay*2,height-splay*2},color(c),{float(m),0.f});
    }
    void slab(V low,V high,RGB c, Mat m=Plaster,bool solid=true){
        box((low+high)*.5f,(high-low).abs(),c,m,solid);
    }
    void rod(V a,V b,float rad,RGB c,Mat m=Metal,int n=6,float taper=1,bool close=false,float param=0) {
        a=at(a);b=at(b);
        V line=b-a;
        float len=line.length();
        if(len<.0001f)return;
        auto& mesh=batch((a+b)*.5f);
        V k=line/len, u=k.cross(std::abs(k.y)>.85f?X:Y).normalized(),v=k.cross(u);
        V prev=u,base=a+rad*u,top=b+rad*taper*u;
        const UV info{float(m),param};
        for(int i=1;i<=n;i++){
            float theta=i*tau/n;
            V next=cosf(theta)*u+sinf(theta)*v;
            V nbase=a+rad*next,ntop=b+rad*taper*next;
            mesh.quad(top,ntop,nbase,base,color(c),info,{(i-1)*tau*rad/n,0},{i*tau*rad/n,len},prev,next);
            if(close) {
                mesh.quad(top,b,ntop,ntop,color(c),info,{0,0},{rad,rad});
                mesh.quad(base,nbase,a,a,color(c),info,{0,0},{rad,rad});
            }
            prev=next;base=nbase;top=ntop;
        }
    }
    void turn(V p,RGB dye, Mat mat, std::initializer_list<UV> profile, int slices=16, float param=0){
        const V center=at(p);
        gamegpt::lathe(batch(center),center,profile,slices,color(dye),{float(mat),param});
    }
    void drum(V p,float width,float height,RGB c,Mat m=Metal,float taper=1,int sides=12){
        rod(p,p+Y*height,width,c,m,sides,taper,true);
    }
    V sag(V a,V b,float drop,float t){return a.lerp(b,t)-Y*(4*t*(1-t)*drop);}
    void cable(V a,V b,float drop,float radius,RGB c=wire,int segments=9){
        V prev=a;
        for(int i=1;i<=segments;i++) {
            V next=sag(a,b,drop,float(i)/segments);
            rod(prev,next,radius,c,Metal,4);
            prev=next;
        }
    }
    void rail(V a,V b,float height=1.04f,int bars=9,bool dense=false){
        V up=Y*height;
        rod(a+up,b+up,.034f,rust,Metal,8);
        rod(a+.15f*up,b+.15f*up,.016f,iron,Metal,5);
        for(int i=0;i<=bars;i++) {
            V pos=a.lerp(b,float(i)/bars);
            rod(pos,pos+up,(i==0||i==bars||i%5==0)?.024f:.011f,iron,Metal,5);
            if(dense&&i){
                V start=a.lerp(b,float(i-1)/bars);
                rod(start+.15f*up,pos+up,.013f,rust,Metal,4);
                rod(start+up,pos+.15f*up,.013f,rust,Metal,4);
            }
        }
    }
    void sign(V p,int num,float h,RGB neon) {
        float w=h*.259f;
        box(p,{w+.065f,h+.08f,.15f},iron,Metal);
        panel(p+.079f*Z,w,h,Sign,num,1,neon);
        panel(p-.079f*Z,w,h,Sign,num,1,neon,-X);
    }
    void bulb(V p,RGB hue,float watt,float reach,bool shadows=false){
        rod(p+Y*.2f,p+Y*.46f,.014f,wire);
        turn(p,0x38534e,Enamel,{{.156,.048},{.171,.059},{.155,.083},{.109,.109},{.069,.16},{.058,.204},{.016,.213}},20);
        turn(p,hue,Glow,{{.001,-.062},{.043,-.048},{.061,-.019},{.059,.023},{.032,.061},{.027,.087}},18,7.6f);
        light(p-Y*.12f,hue,watt,reach,shadows);
    }
    void tube(V p,float w,RGB hue,float watt,float reach,bool along=false){
        V ax=along?Z:X;
        box(p+Y*.068f,along?V(.14,.07,w+.08f):V(w+.08f,.07,.14),tin,Metal);
        rod(p-ax*w*.5f,p+ax*w*.5f,.031f,hue,Glow,8,1,true,4.5f);
        light(p-Y*.12f,hue,watt,reach);
    }
    void blade(V root,V tip,V side,V arch,float width,RGB dye,int steps=4,float shape=.78f) {
        const V start=at(root),end=at(tip);
        gamegpt::leaf_surface(batch((start+end)*.5f),start,end,dir(side),dir(arch),width,
                               color(dye),{Foliage,shape},steps,shape);
    }
    #include "cloth.inl"
    void laundry(V a,V b,float drop,int pieces) {
        cable(a,b,drop,.012f,wire);
        for(int i=0;i<pieces;i++){
            if(pick(6)==0)continue;
            const float t=(i+.55f)/pieces;
            // Match the actual nine straight spans used to draw the line.
            float k=floorf(t*9.f);
            V left=sag(a,b,drop,k/9.f),right=sag(a,b,drop,(k+1.f)/9.f);
            V p=left.lerp(right,t*9.f-k);
            V slope=fabsf(right.x-left.x)>.001f?(right-left)/(right.x-left.x)-X:V{};
            RGB c=choose({0xbbbab2,0x7b8a96,0x543a40,0xc3877b,0xb4aca4,0x424c55,0x815547,0xd5cbbb});
            garment(p,r(.36,.53),r(.57,1.06),c,pick(2),slope);
        }
    }
};
} // kc
