#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include <memory>

namespace rt {

class Material; // forward declaration

struct HitRecord {
    Point3 point;
    Vec3 normal;
    double t = 0;
    double u = 0;  // texture coordinate
    double v = 0;  // texture coordinate
    bool front_face = true;
    std::shared_ptr<Material> material;

    void set_face_normal(const Ray& ray, const Vec3& outward_normal) noexcept {
        front_face = dot(ray.direction, outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

} // namespace rt
