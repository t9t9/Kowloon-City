#pragma once
#include <array>
#include <cstdint>

namespace gamegpt {
// Ranges are measured in world units at the reference field of view.
// The inner and outer limits prevent a switch on every step near a boundary.
template <uint8_t Boundaries>
struct DistanceBands {
    static_assert(Boundaries > 0 && Boundaries < 255);
    std::array<float, Boundaries> limits;
    float hysteresis = .09f;
    static constexpr uint8_t unset = 255;
    uint8_t select(float distance_squared, float scale, uint8_t previous = unset) const {
        for (uint8_t i = 0; i < limits.size(); ++i) {
            float radius = limits[i] * scale;
            if (previous != unset)
                radius *= previous <= i ? 1.f + hysteresis : 1.f - hysteresis;
            if (distance_squared < radius * radius) return i;
        }
        return Boundaries;
    }
};
using DistanceLOD = DistanceBands<3>;
using ThreeLevelLOD = DistanceBands<2>;
} // namespace gamegpt
