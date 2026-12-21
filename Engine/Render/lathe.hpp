#pragma once
#include "surface_batch.hpp"
#include <cmath>
#include <initializer_list>

namespace gamegpt {
// Sweep a (radius, height) section around +Y. UVs follow the surface in metres.
// Adjacent segments share normals through bends but keep a sharp rim at creases.
inline void lathe(SurfaceBatch& batch, godot::Vector3 origin,
                  std::initializer_list<godot::Vector2> profile, int sides,
                  godot::Color color, godot::Vector2 material) {
    using V = godot::Vector3;
    using P = godot::Vector2;
    if (profile.size() < 2 || sides < 3) return;
    constexpr float tau = 6.28318530718f;
    const auto* p = profile.begin();
    int n = static_cast<int>(profile.size());
    float radius = 0.f;
    for (P s : profile) radius = std::max(radius, s.x);
    if (radius == 0.f) return;
    auto edge = [p](int i) {
        P d = p[i + 1] - p[i];
        return P(d.y, -d.x).normalized();
    };
    const float circumference = tau * radius;
    float v = 0.f;
    for (int k = 0; k + 1 < n; ++k) {
        float length = (p[k + 1] - p[k]).length();
        if (length < 1e-6f) continue;
        P normal = edge(k), lower = normal, upper = normal;
        if (k && normal.dot(edge(k-1)) > .49f) lower = (normal + edge(k-1)).normalized();
        if (k + 2 < n && normal.dot(edge(k+1)) > .49f) upper = (normal + edge(k+1)).normalized();
        auto pos = [&](int j, V radial) {
            return origin + radial * std::max(.0001f,p[j].x) + V(0,p[j].y,0);
        };
        V a(1,0,0);
        for (int i=0; i<sides; ++i) {
            float theta = tau * (i+1) / sides;
            V b = i+1 == sides ? V(1,0,0) : V(std::cos(theta),0,-std::sin(theta));
            auto first = batch.verts.size();
            batch.quad(pos(k+1,a),pos(k+1,b),pos(k,b),pos(k,a),color,material,
                       {circumference * i / sides, -v-length},
                       {circumference * (i+1) / sides, -v});
            if (batch.verts.size() != first) {
                for (int j=0; j<4; ++j) {
                    auto& vert = batch.verts[first+j];
                    V r = j==1 || j==2 ? b : a;
                    P d = j<2 ? upper : lower;
                    vert.n = r*d.x + V(0,d.y,0);
                    vert.t = V(r.z,0,-r.x);
                }
            }
            a = b;
        }
        v += length;
    }
}
} // namespace gamegpt
