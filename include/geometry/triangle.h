#pragma once

#include "core/hittable.h"

namespace rt {

class Triangle : public Hittable {
public:
    Point3 v0, v1, v2;
    Vec3 n0, n1, n2;   // per-vertex normals (for smooth shading)
    double uv0[2]{0,0}, uv1[2]{1,0}, uv2[2]{0,1}; // texture coords
    bool smooth_shading;
    std::shared_ptr<Material> material;

    // Flat shading constructor
    Triangle(const Point3& v0, const Point3& v1, const Point3& v2,
             std::shared_ptr<Material> mat)
        : v0(v0), v1(v1), v2(v2), smooth_shading(false), material(std::move(mat)) {
        Vec3 face_normal = normalize(cross(v1 - v0, v2 - v0));
        n0 = n1 = n2 = face_normal;
    }

    // Smooth shading constructor
    Triangle(const Point3& v0, const Point3& v1, const Point3& v2,
             const Vec3& n0, const Vec3& n1, const Vec3& n2,
             std::shared_ptr<Material> mat)
        : v0(v0), v1(v1), v2(v2), n0(n0), n1(n1), n2(n2),
          smooth_shading(true), material(std::move(mat)) {}

    void set_uvs(double u0, double v0t, double u1, double v1t, double u2, double v2t) {
        uv0[0] = u0; uv0[1] = v0t;
        uv1[0] = u1; uv1[1] = v1t;
        uv2[0] = u2; uv2[1] = v2t;
    }

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max,
                            HitRecord& rec) const override;

    [[nodiscard]] AABB bounding_box() const override;
};

} // namespace rt
