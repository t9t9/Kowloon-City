#pragma once
#include "surface_batch.hpp"
#include <thread>
#include <atomic>
#include <cmath>
#include <array>

namespace gamegpt {
// Short-range static ambient visibility. Rasterize opaque triangles at build
// time and trace a small cosine-weighted hemisphere at each receiver. The
// result survives changes of camera, screen resolution and object LOD.
class VoxelAO {
    using V = godot::Vector3;
    V origin;
    float inverse;
    int w,h,d;
    std::vector<uint8_t> density;
    size_t index(int x,int y,int z) const {return (size_t(y)*d+z)*w+x;}
    bool contains(V v,float pad) const {
        return v.x>=pad && v.x<w-pad && v.y>=pad && v.y<h-pad && v.z>=pad && v.z<d-pad;
    }
    void triangle(V a,V b,V c,uint8_t opacity) {
        V e=b-a,f=c-a;
        int rows=std::max(1,int(std::ceil(std::max(f.length(),(b-c).length())*1.4f)));
        for(int j=0;j<=rows;j++){
            float t=float(j)/rows;
            V start=a+t*f, width=e*(1.f-t);
            int steps=std::max(1,int(std::ceil(width.length()*1.4f)));
            V du=width/float(steps);
            for(int i=0;i<=steps;i++){
                V p=start+du*float(i);
                if(!contains(p,0.f))continue;
                auto& v=density[index(int(p.x),int(p.y),int(p.z))];
                v=std::max(v,opacity);
            }
        }
    }
public:
    VoxelAO(V low,V high,float pitch):origin(low),inverse(1.f/pitch),
        w(int(ceilf((high.x-low.x)*inverse))),h(int(ceilf((high.y-low.y)*inverse))),
        d(int(ceilf((high.z-low.z)*inverse))),density(size_t(w)*h*d) {}
    V to_grid(V world) const {return (world-origin)*inverse;}
    bool covers(V world) const {return contains(to_grid(world),7.f);}
    void add(const SurfaceBatch::Vertex* points, uint8_t opacity){
        V a=to_grid(points[0].p),b=to_grid(points[1].p);
        V c=to_grid(points[2].p),e=to_grid(points[3].p);
        V lo=a.min(b).min(c).min(e), hi=a.max(b).max(c).max(e);
        if(hi.x<0 || hi.y<0 || hi.z<0 || lo.x>=w || lo.y>=h || lo.z>=d)return;
        // Sub-voxel railings attenuate a ray instead of sealing a passage.
        float span=std::min((b-a).length_squared(),(e-a).length_squared());
        if(span<.0036f)return;
        if(span<1.f)opacity=uint8_t(opacity*sqrtf(span));
        triangle(a,b,c,opacity);
        triangle(a,c,e,opacity);
    }
    uint8_t visibility(V world,V n) const {
        const V p=to_grid(world);
        if(!contains(p,7.f))return 255;
        V tangent=n.cross(fabsf(n.y)<.85f?V(0,1,0):V(1,0,0)).normalized();
        V bitangent=tangent.cross(n);
        auto ray=[&](V v){
            auto tap=[&](float span)->int{
                V q=p+span*v;
                return contains(q,0.f)?density[index(int(q.x),int(q.y),int(q.z))]:0;
            };
            return std::max({tap(1.93f),tap(3.1f)*3/4,tap(4.55f)/2,tap(6.34f)/4});
        };
        int sum=2*ray(n);
        V rise=n*.58f;
        for(float sign:{-1.f,1.f}){
            sum+=ray(rise+tangent*(.815f*sign));
            sum+=ray(rise+bitangent*(.815f*sign));
            sum+=ray(rise+(tangent+bitangent)*(.576f*sign));
            sum+=ray(rise+(tangent-bitangent)*(.576f*sign));
        }
        return uint8_t(255-std::min(184,sum/10));
    }
};

// Batches must be disjoint. Workers only touch CPU vertex arrays, never the
// scene tree or the rendering server.
template<class Sample>
inline void bake_accessibility(const std::vector<SurfaceBatch*>& batches,Sample sample) {
    std::atomic<size_t> next{0};
    auto worker=[&](){
        for(;;) {
            size_t i=next.fetch_add(1);
            if(i>=batches.size())return;
            auto& mesh=*batches[i];
            mesh.accessibility.resize(mesh.verts.size());
            for(size_t j=0;j<mesh.faces.size();j++){
                auto* v=&mesh.verts[j*4];
                auto* out=&mesh.accessibility[j*4];
                sample(v,mesh.faces[j],out);
            }
        }
    };
    std::vector<std::thread> jobs;
    int count=int(std::clamp(std::thread::hardware_concurrency(),1u,12u));
    for(int i=1;i<count;i++) jobs.emplace_back(worker);
    worker();
    for(auto& t:jobs)t.join();
}
}

