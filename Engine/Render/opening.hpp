#pragma once
#include "surface_batch.hpp"
#include <cmath>

namespace gamegpt {
// Line an opening with a sill, head and two jambs. The outer/inner rectangles
// can differ in size, so the four surfaces can splay towards the street.
// right x up must point towards the street. Centre positions use world units.
inline void line_opening(SurfaceBatch& mesh, godot::Vector3 face, godot::Vector3 back,
        godot::Vector3 right, godot::Vector3 up, godot::Vector2 outside, godot::Vector2 inside,
        godot::Color tint, godot::Vector2 info) {
    using P=godot::Vector3;
    if (outside.x<=0 || outside.y<=0 || inside.x<=0 || inside.y<=0 ||
        (face-back).dot(right.cross(up))<.0001f) return;
    P outer[4],inner[4];
    for(int i=0;i<4;++i) {
        const float u=(i==1||i==2)?.5f:-.5f, v=i<2?.5f:-.5f;
        outer[i]=face+right*(u*outside.x)+up*(v*outside.y);
        inner[i]=back+right*(u*inside.x)+up*(v*inside.y);
    }
    for(int i=0;i<4;++i){
        int j=(i+1)&3;
        mesh.quad(outer[i],outer[j],inner[j],inner[i],tint,info,{0,0},
                {outer[i].distance_to(outer[j]),outer[i].distance_to(inner[i])});
    }
}
} // namespace gamegpt
