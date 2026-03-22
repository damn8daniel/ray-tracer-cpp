#pragma once

#include "core/vec3.h"

namespace rt {

class Ray {
public:
    Point3 origin;
    Vec3 direction;
    double time;  // for motion blur

    Ray() noexcept : time(0) {}
    Ray(const Point3& origin, const Vec3& direction, double time = 0.0) noexcept
        : origin(origin), direction(direction), time(time) {}

    [[nodiscard]] Point3 at(double t) const noexcept {
        return origin + t * direction;
    }
};

} // namespace rt
