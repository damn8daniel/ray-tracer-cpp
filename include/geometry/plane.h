#pragma once

#include "core/hittable.h"

namespace rt {

class Plane : public Hittable {
public:
    Point3 point;
    Vec3 normal;
    std::shared_ptr<Material> material;

    Plane(const Point3& point, const Vec3& normal, std::shared_ptr<Material> mat)
        : point(point), normal(normalize(normal)), material(std::move(mat)) {}

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max,
                            HitRecord& rec) const override;

    [[nodiscard]] AABB bounding_box() const override;
};

// Axis-aligned rectangle (for area lights)
class AARect : public Hittable {
public:
    enum class Axis { XY, XZ, YZ };

    double a0, a1, b0, b1, k;
    Axis axis;
    std::shared_ptr<Material> material;

    AARect(double a0, double a1, double b0, double b1, double k,
           Axis axis, std::shared_ptr<Material> mat)
        : a0(a0), a1(a1), b0(b0), b1(b1), k(k), axis(axis), material(std::move(mat)) {}

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max,
                            HitRecord& rec) const override;

    [[nodiscard]] AABB bounding_box() const override;

    [[nodiscard]] double pdf_value(const Point3& origin, const Vec3& direction) const override;
    [[nodiscard]] Vec3 random_direction(const Point3& origin) const override;
};

} // namespace rt
