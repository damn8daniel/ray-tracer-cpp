#pragma once

#include "core/hittable.h"
#include <numbers>

namespace rt {

class Sphere : public Hittable {
public:
    Point3 center;
    double radius;
    std::shared_ptr<Material> material;
    // Motion blur support
    Vec3 velocity;  // center moves: center + time * velocity

    Sphere(const Point3& center, double radius, std::shared_ptr<Material> mat)
        : center(center), radius(radius), material(std::move(mat)), velocity(0, 0, 0) {}

    Sphere(const Point3& center, double radius, std::shared_ptr<Material> mat,
           const Vec3& velocity)
        : center(center), radius(radius), material(std::move(mat)), velocity(velocity) {}

    [[nodiscard]] Point3 center_at(double time) const noexcept {
        return center + time * velocity;
    }

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max,
                            HitRecord& rec) const override;

    [[nodiscard]] AABB bounding_box() const override;

    [[nodiscard]] double pdf_value(const Point3& origin, const Vec3& direction) const override;
    [[nodiscard]] Vec3 random_direction(const Point3& origin) const override;

private:
    static void get_sphere_uv(const Point3& p, double& u, double& v);
};

} // namespace rt
