#pragma once

#include "core/vec3.h"
#include <array>
#include <algorithm>
#include <numeric>
#include <random>

namespace rt {

class Perlin {
public:
    Perlin();

    [[nodiscard]] double noise(const Point3& p) const noexcept;
    [[nodiscard]] double turbulence(const Point3& p, int depth = 7) const noexcept;

private:
    static constexpr int point_count = 256;
    std::array<Vec3, point_count> ranvec_;
    std::array<int, point_count> perm_x_;
    std::array<int, point_count> perm_y_;
    std::array<int, point_count> perm_z_;

    static std::array<int, point_count> generate_perm();
    static double trilinear_interp(const Vec3 c[2][2][2], double u, double v, double w) noexcept;
};

} // namespace rt
