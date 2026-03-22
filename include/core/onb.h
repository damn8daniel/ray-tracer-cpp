#pragma once

#include "core/vec3.h"

namespace rt {

// Orthonormal basis for importance sampling
class ONB {
public:
    Vec3 u, v, w;

    ONB() = default;

    void build_from_w(const Vec3& n) {
        w = normalize(n);
        Vec3 a = (std::fabs(w.x) > 0.9) ? Vec3(0, 1, 0) : Vec3(1, 0, 0);
        v = normalize(cross(w, a));
        u = cross(w, v);
    }

    [[nodiscard]] Vec3 local(double a, double b, double c) const noexcept {
        return a * u + b * v + c * w;
    }

    [[nodiscard]] Vec3 local(const Vec3& a) const noexcept {
        return a.x * u + a.y * v + a.z * w;
    }
};

} // namespace rt
