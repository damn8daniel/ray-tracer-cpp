#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include "core/hittable.h"
#include <memory>

namespace rt {

// Light types for direct lighting estimation
enum class LightType { Point, Area };

struct Light {
    LightType type;
    Point3 position;
    Color color;
    double intensity;

    // Area light specifics (rectangle)
    Vec3 u_vec{1, 0, 0};   // edge vectors
    Vec3 v_vec{0, 0, 1};
    double width = 1.0;
    double height = 1.0;

    static Light point_light(const Point3& pos, const Color& col, double intensity) {
        Light l;
        l.type = LightType::Point;
        l.position = pos;
        l.color = col;
        l.intensity = intensity;
        return l;
    }

    static Light area_light(const Point3& pos, const Vec3& u, const Vec3& v,
                             const Color& col, double intensity) {
        Light l;
        l.type = LightType::Area;
        l.position = pos;
        l.u_vec = u;
        l.v_vec = v;
        l.width = u.length();
        l.height = v.length();
        l.color = col;
        l.intensity = intensity;
        return l;
    }

    // Sample a point on the light
    [[nodiscard]] Point3 sample_point() const;

    // PDF for sampling
    [[nodiscard]] double pdf(const Point3& hit_point, const Vec3& wi) const;
};

// Direct lighting helper
Color estimate_direct_lighting(const HitRecord& rec, const std::vector<Light>& lights,
                                const Hittable& world);

} // namespace rt
