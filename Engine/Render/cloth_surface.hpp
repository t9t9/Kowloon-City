#pragma once
#include "surface_batch.hpp"
#include <array>

namespace gamegpt {
// Indexed, two-sided fabric. The caller shares indices across a continuous
// piece and splits them at cuts. Unrelated layers may occupy the same point.
struct ClothSurface {
    using V=godot::Vector3;
    using UV=godot::Vector2;
    struct Point {
        V p, normal, tangent;
        UV uv, params;
        godot::Color dye;
        float front=1, back=1, bend=0;
    };
    std::vector<Point> verts;
    std::vector<std::array<int,4>> faces;

    int point(V position, UV uv, UV params, godot::Color tint) {
        verts.push_back({position,{},{},uv,params,tint});
        return int(verts.size())-1;
    }

    // Corners are top left, top right, bottom right, bottom left. Use both
    // row and column slopes at each corner, independent of the diagonal.
    void quad(int a,int b,int c,int d) {
        faces.push_back({a,b,c,d});
        auto add=[&](int id,V right,V down){
            auto& v=verts[id];
            v.normal+=down.cross(right).normalized();
            v.tangent+=right.normalized();
        };
        V top=verts[b].p-verts[a].p, bottom=verts[c].p-verts[d].p;
        V left=verts[d].p-verts[a].p, right=verts[c].p-verts[b].p;
        add(a,top,left);add(b,top,right);add(c,bottom,right);add(d,bottom,left);
    }

    template<class Visibility> void shade(Visibility visibility) {
        for(auto& v:verts){
            v.normal.normalize();
            v.tangent=(v.tangent-v.normal*v.tangent.dot(v.normal)).normalized();
            v.front=visibility(v.p,v.normal);
            v.back=visibility(v.p,-v.normal);
        }
        // Smooth voxel quantization over adjacent panels on the same side.
        struct Sum { float f=0,b=0,curve=0; int n=0; };
        std::vector<Sum> sums(verts.size());
        for(auto& face:faces){
            float f=0,b=0;
            for(int j:face){f+=verts[j].front;b+=verts[j].back;}
            for(int i=0;i<4;i++){
                int j=face[i];
                auto& s=sums[j];
                s.f+=f;s.b+=b;s.n+=4;
                // The signed opening angle gives soft, local shadowing in
                // valleys smaller than a voxel. Its sign flips on the back.
                V a=(verts[face[(i+1)%4]].p-verts[j].p).normalized();
                V b=(verts[face[(i+3)%4]].p-verts[j].p).normalized();
                s.curve+=verts[j].normal.dot(a+b);
            }
        }
        for(size_t i=0;i<verts.size();++i){
            const auto& s=sums[i];
            if(!s.n)continue;
            auto& v=verts[i];
            v.front=.35f*v.front+.65f*s.f/s.n;
            v.back=.35f*v.back+.65f*s.b/s.n;
            v.bend=std::clamp(s.curve*4.f/s.n,-.28f,.28f);
        }
    }

    godot::Ref<godot::ArrayMesh> finish() const {
        const int n=int(verts.size());
        godot::PackedVector3Array pos,nrm;
        godot::PackedVector2Array uv,params;
        godot::PackedColorArray dye;
        godot::PackedFloat32Array tangent;
        godot::PackedInt32Array indices;
        pos.resize(2*n);nrm.resize(2*n);uv.resize(2*n);params.resize(2*n);
        dye.resize(2*n);tangent.resize(8*n);indices.resize(12*faces.size());
        auto p=pos.ptrw(), normal=nrm.ptrw();
        auto t=tangent.ptrw();auto tex=uv.ptrw(), info=params.ptrw();
        auto color=dye.ptrw();auto ix=indices.ptrw();
        for(int i=0;i<n;++i){
            const auto& v=verts[i];
            for(int j:{i,i+n}){
                const bool front=j==i;
                p[j]=front?v.p:v.p-v.normal*.0018f;
                normal[j]=front?v.normal:-v.normal;
                tex[j]=v.uv;info[j]=v.params;
                float fold=std::max(0.f,front?v.bend:-v.bend);
                color[j]=v.dye*(1.f-.51f*fold);
                color[j].a=v.dye.a*(front?v.front:v.back);
                t[4*j]=v.tangent.x;t[4*j+1]=v.tangent.y;t[4*j+2]=v.tangent.z;
                t[4*j+3]=front?-1.f:1.f;
            }
        }
        // Reverse winding about the same diagonal on the back.
        for(auto [a,b,c,d]:faces)
            for(int j:{a,b,c,a,c,d,a+n,c+n,b+n,a+n,d+n,c+n})*ix++=j;
        godot::Array data;data.resize(godot::Mesh::ARRAY_MAX);
        data[godot::Mesh::ARRAY_VERTEX]=pos;data[godot::Mesh::ARRAY_NORMAL]=nrm;
        data[godot::Mesh::ARRAY_TANGENT]=tangent;data[godot::Mesh::ARRAY_COLOR]=dye;
        data[godot::Mesh::ARRAY_TEX_UV]=uv;data[godot::Mesh::ARRAY_TEX_UV2]=params;
        data[godot::Mesh::ARRAY_INDEX]=indices;
        godot::Ref<godot::ArrayMesh> mesh;mesh.instantiate();
        mesh->add_surface_from_arrays(godot::Mesh::PRIMITIVE_TRIANGLES,data);
        return mesh;
    }
};
}
