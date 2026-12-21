#pragma once
#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/variant/packed_vector3_array.hpp>
#include <godot_cpp/variant/packed_vector2_array.hpp>
#include <godot_cpp/variant/packed_color_array.hpp>
#include <godot_cpp/variant/packed_float32_array.hpp>
#include <vector>
#include <algorithm>

namespace gamegpt {
// Coordinates are in Godot space. UV2 carries a material index and an
// application-defined scalar. Faces are indexed, clockwise when seen from outside.
struct SurfaceBatch {
    using V = godot::Vector3;
    using UV = godot::Vector2;
    struct Vertex { V p,n,t; UV uv; };
    struct Face { godot::Color tint; UV parameters; float handedness; };
    std::vector<Vertex> verts;
    std::vector<Face> faces;
    // Optional per-vertex accessibility. Shaders using this channel stay opaque.
    std::vector<uint8_t> accessibility;

    void quad(V a,V b,V c,V d, godot::Color tint, UV params,
              UV start={0,0}, UV end={1,1}, V left={}, V right={}) {
        V t=(b-a).normalized(), down=(d-a).normalized(), normal=down.cross(t).normalized();
        if (normal.length_squared()<.5f) return;
        if (left.is_zero_approx()) left=right=normal;
        V ta=(t-left*t.dot(left)).normalized(), tb=(t-right*t.dot(right)).normalized();
        faces.push_back({tint,params,normal.cross(t).dot(down)>0?1.f:-1.f});
        verts.push_back({a,left,ta,start});
        verts.push_back({b,right,tb,{end.x,start.y}});
        verts.push_back({c,right,tb,end});
        verts.push_back({d,left,ta,{start.x,end.y}});
    }

    godot::Ref<godot::ArrayMesh> finish(){
        godot::PackedVector3Array pos,nrm;
        godot::PackedVector2Array tex,params;
        godot::PackedFloat32Array tangent;
        godot::PackedInt32Array indices;
        godot::PackedColorArray rgb;
        const int count=int(verts.size());
        pos.resize(count); nrm.resize(count); tex.resize(count); params.resize(count);
        tangent.resize(4*count); indices.resize(6*faces.size()); rgb.resize(count);
        auto p=pos.ptrw(),n=nrm.ptrw(); auto t=tangent.ptrw();
        auto uv=tex.ptrw(),uv2=params.ptrw(); auto co=rgb.ptrw(); auto ix=indices.ptrw();
        for (int i=0;i<count;++i) {
            const auto& v=verts[i]; const auto& f=faces[i/4];
            p[i]=v.p; n[i]=v.n; co[i]=f.tint; uv[i]=v.uv; uv2[i]=f.parameters;
            if(accessibility.size()==verts.size())co[i].a*=accessibility[i]*(1.f/255.f);
            *t++=v.t.x; *t++=v.t.y; *t++=v.t.z; *t++=f.handedness;
            if (i%4==0) { *ix++=i; *ix++=i+1; *ix++=i+2; *ix++=i; *ix++=i+2; *ix++=i+3; }
        }
        godot::Array a; a.resize(godot::Mesh::ARRAY_MAX);
        a[godot::Mesh::ARRAY_VERTEX]=pos; a[godot::Mesh::ARRAY_NORMAL]=nrm;
        a[godot::Mesh::ARRAY_COLOR]=rgb; a[godot::Mesh::ARRAY_TANGENT]=tangent;
        a[godot::Mesh::ARRAY_TEX_UV]=tex; a[godot::Mesh::ARRAY_TEX_UV2]=params;
        a[godot::Mesh::ARRAY_INDEX]=indices;
        godot::Ref<godot::ArrayMesh> m; m.instantiate();
        m->add_surface_from_arrays(godot::Mesh::PRIMITIVE_TRIANGLES,a);
        return m;
    }
};
}
