#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include <algorithm>
#include <limits>

namespace rt {

class AABB {
public:
    Point3 min_point;
    Point3 max_point;

    AABB() noexcept
        : min_point(std::numeric_limits<double>::max()),
          max_point(std::numeric_limits<double>::lowest()) {}

    AABB(const Point3& a, const Point3& b) noexcept
        : min_point(min_vec(a, b)), max_point(max_vec(a, b)) {}

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max) const noexcept {
        for (int a = 0; a < 3; ++a) {
            double inv_d = 1.0 / ray.direction[a];
            double t0 = (min_point[a] - ray.origin[a]) * inv_d;
            double t1 = (max_point[a] - ray.origin[a]) * inv_d;
            if (inv_d < 0.0) std::swap(t0, t1);
            t_min = std::fmax(t0, t_min);
            t_max = std::fmin(t1, t_max);
            if (t_max <= t_min) return false;
        }
        return true;
    }

    [[nodiscard]] double surface_area() const noexcept {
        Vec3 d = max_point - min_point;
        return 2.0 * (d.x * d.y + d.y * d.z + d.z * d.x);
    }

    [[nodiscard]] int longest_axis() const noexcept {
        Vec3 d = max_point - min_point;
        if (d.x > d.y && d.x > d.z) return 0;
        if (d.y > d.z) return 1;
        return 2;
    }

    [[nodiscard]] Point3 centroid() const noexcept {
        return 0.5 * (min_point + max_point);
    }

    [[nodiscard]] static AABB surrounding_box(const AABB& a, const AABB& b) noexcept {
        return AABB(min_vec(a.min_point, b.min_point),
                    max_vec(a.max_point, b.max_point));
    }

    void expand(const Point3& p) noexcept {
        min_point = min_vec(min_point, p);
        max_point = max_vec(max_point, p);
    }

    void expand(const AABB& box) noexcept {
        min_point = min_vec(min_point, box.min_point);
        max_point = max_vec(max_point, box.max_point);
    }

    // Pad thin boxes to avoid numerical issues
    [[nodiscard]] AABB padded() const noexcept {
        constexpr double delta = 0.0001;
        Point3 new_min = min_point;
        Point3 new_max = max_point;
        for (int i = 0; i < 3; ++i) {
            if (new_max[i] - new_min[i] < delta) {
                new_min[i] -= delta;
                new_max[i] += delta;
            }
        }
        return AABB(new_min, new_max);
    }
};

} // namespace rt
