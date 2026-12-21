#pragma once
#include "surface_batch.hpp"
#include <cmath>

namespace gamegpt {
// A curved, folded blade with two opaque sides. UV (0.5, 0) is the petiole
// and (0.5, 1) the tip, regardless of the source frame or the blade length.
inline void leaf_surface(SurfaceBatch& mesh, godot::Vector3 root, godot::Vector3 tip,
        godot::Vector3 side, godot::Vector3 arch, float half_width,
        godot::Color dye, godot::Vector2 material, int segments=4, float shape=.78f) {
    using V=godot::Vector3;
    const V axis=tip-root;
    if(axis.length_squared()<1e-8f || half_width<=0.f || segments<2) return;
    V normal=axis.cross(side).normalized();
    if(normal.is_zero_approx())return;
    side=normal.cross(axis).normalized();
    auto row=[&](float t, V* line){
        float lobe=std::max(0.f,sinf(3.14159265f*t));
        float w=half_width*(.014f+.986f*powf(lobe,shape))*(1.164f-.36f*t);
        const V center=root+axis*t+arch*lobe;
        line[0]=center-w*side-normal*(w*(.34f-.21f*t));
        line[1]=center;
        line[2]=center+w*side-normal*(w*(.16f+.31f*t));
    };
    V a[3],b[3];
    row(0,a);
    for(int i=0;i<segments;i++){
        float v=float(i)/segments,end=float(i+1)/segments;
        row(end,b);
        for(int s=0;s<2;s++){
            float left=s*.5f;
            auto start=mesh.verts.size();
            mesh.quad(a[s],a[s+1],b[s+1],b[s],dye,material,{left,v},{left+.5f,end});
            if(mesh.verts.size()==start) continue;
            // A twisted quad has two possible diagonals. Reverse each triangle
            // about the SAME diagonal to keep the underside coincident.
            auto back=mesh.faces.back();
            back.handedness*=-1.f;
            mesh.faces.push_back(back);
            for(int id:{0,3,2,1}){
                auto vert=mesh.verts[start+id];
                vert.n=-vert.n;
                mesh.verts.push_back(vert);
            }
        }
        std::copy(b,b+3,a);
    }
}
}

