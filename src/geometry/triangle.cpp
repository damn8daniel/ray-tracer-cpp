#include "geometry/triangle.h"

namespace rt {

bool Triangle::hit(const Ray& ray, double t_min, double t_max, HitRecord& rec) const {
    // Moller-Trumbore intersection algorithm
    Vec3 edge1 = v1 - v0;
    Vec3 edge2 = v2 - v0;
    Vec3 h = cross(ray.direction, edge2);
    double a = dot(edge1, h);

    if (std::fabs(a) < 1e-8) return false;

    double f = 1.0 / a;
    Vec3 s = ray.origin - v0;
    double u = f * dot(s, h);
    if (u < 0.0 || u > 1.0) return false;

    Vec3 q = cross(s, edge1);
    double v = f * dot(ray.direction, q);
    if (v < 0.0 || u + v > 1.0) return false;

    double t = f * dot(edge2, q);
    if (t < t_min || t > t_max) return false;

    double w = 1.0 - u - v;

    rec.t = t;
    rec.point = ray.at(t);

    // Interpolate normal
    Vec3 outward_normal;
    if (smooth_shading) {
        outward_normal = normalize(w * n0 + u * n1 + v * n2);
    } else {
        outward_normal = normalize(cross(edge1, edge2));
    }
    rec.set_face_normal(ray, outward_normal);

    // Interpolate texture coordinates
    rec.u = w * uv0[0] + u * uv1[0] + v * uv2[0];
    rec.v = w * uv0[1] + u * uv1[1] + v * uv2[1];
    rec.material = material;

    return true;
}

AABB Triangle::bounding_box() const {
    AABB box;
    box.expand(v0);
    box.expand(v1);
    box.expand(v2);
    return box.padded();
}

} // namespace rt
