#pragma once
#include "surface_batch.hpp"
#include <array>

namespace gamegpt {
// A tile in Godot's XZ plane. Give every corner a sampled normal so that a
// change in cell width doesn't introduce a hard edge. Accumulate the same
// triangle winding for a ConcavePolygonShape3D when this tile is reachable.
inline void height_patch(SurfaceBatch& mesh,
        const std::array<godot::Vector3,4>& p, const std::array<godot::Vector3,4>& n,
        godot::Color tint, godot::Vector2 params, godot::PackedVector3Array* collision=nullptr) {
    using V=godot::Vector3;
    // Order: NW, NE, SE, SW. UVs are measured in metres.
    mesh.faces.push_back({tint,params,-1.f});
    for(int i=0; i<4; ++i){
        V tangent=V(n[i].y,-n[i].x,0.f).normalized();
        mesh.verts.push_back({p[i],n[i],tangent,{p[i].x,p[i].z}});
    }
    if(collision) for(int i:{0,1,2,0,2,3})collision->push_back(p[i]);
}
} // namespace gamegpt
