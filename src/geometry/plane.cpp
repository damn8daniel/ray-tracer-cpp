#include "geometry/plane.h"
#include <random>

namespace rt {

bool Plane::hit(const Ray& ray, double t_min, double t_max, HitRecord& rec) const {
    double denom = dot(normal, ray.direction);
    if (std::fabs(denom) < 1e-8) return false;

    double t = dot(point - ray.origin, normal) / denom;
    if (t < t_min || t > t_max) return false;

    rec.t = t;
    rec.point = ray.at(t);
    rec.set_face_normal(ray, normal);

    // Planar UV mapping
    Vec3 d = rec.point - point;
    Vec3 tangent = (std::fabs(normal.y) > 0.9)
        ? normalize(cross(normal, Vec3(1, 0, 0)))
        : normalize(cross(normal, Vec3(0, 1, 0)));
    Vec3 bitangent = cross(normal, tangent);
    rec.u = dot(d, tangent) * 0.5;
    rec.v = dot(d, bitangent) * 0.5;
    rec.material = material;
    return true;
}

AABB Plane::bounding_box() const {
    // Infinite plane gets a large bounding box
    constexpr double big = 1e4;
    Point3 offset(big, big, big);
    // Flatten along the normal direction
    Vec3 abs_n(std::fabs(normal.x), std::fabs(normal.y), std::fabs(normal.z));
    Point3 min_p = point - offset;
    Point3 max_p = point + offset;
    for (int i = 0; i < 3; ++i) {
        if (abs_n[i] > 0.99) {
            min_p[i] = point[i] - 0.0001;
            max_p[i] = point[i] + 0.0001;
        }
    }
    return AABB(min_p, max_p);
}

// ── AARect ──────────────────────────────────────────────────────────

bool AARect::hit(const Ray& ray, double t_min, double t_max, HitRecord& rec) const {
    int ax_k, ax_a, ax_b;
    switch (axis) {
        case Axis::XY: ax_k = 2; ax_a = 0; ax_b = 1; break;
        case Axis::XZ: ax_k = 1; ax_a = 0; ax_b = 2; break;
        case Axis::YZ: ax_k = 0; ax_a = 1; ax_b = 2; break;
    }

    double t = (k - ray.origin[ax_k]) / ray.direction[ax_k];
    if (t < t_min || t > t_max) return false;

    double a = ray.origin[ax_a] + t * ray.direction[ax_a];
    double b = ray.origin[ax_b] + t * ray.direction[ax_b];
    if (a < a0 || a > a1 || b < b0 || b > b1) return false;

    rec.u = (a - a0) / (a1 - a0);
    rec.v = (b - b0) / (b1 - b0);
    rec.t = t;

    Vec3 outward_normal(0, 0, 0);
    outward_normal[ax_k] = 1.0;
    rec.set_face_normal(ray, outward_normal);
    rec.material = material;
    rec.point = ray.at(t);
    return true;
}

AABB AARect::bounding_box() const {
    constexpr double pad = 0.0001;
    switch (axis) {
        case Axis::XY:
            return AABB(Point3(a0, b0, k - pad), Point3(a1, b1, k + pad));
        case Axis::XZ:
            return AABB(Point3(a0, k - pad, b0), Point3(a1, k + pad, b1));
        case Axis::YZ:
            return AABB(Point3(k - pad, a0, b0), Point3(k + pad, a1, b1));
    }
    return {};
}

double AARect::pdf_value(const Point3& origin, const Vec3& direction) const {
    HitRecord rec;
    if (!hit(Ray(origin, direction), 0.001, std::numeric_limits<double>::infinity(), rec))
        return 0.0;

    double area = (a1 - a0) * (b1 - b0);
    double distance_squared = rec.t * rec.t * direction.length_squared();
    double cosine = std::fabs(dot(direction, rec.normal) / direction.length());
    return distance_squared / (cosine * area);
}

Vec3 AARect::random_direction(const Point3& origin) const {
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist_a(a0, a1);
    std::uniform_real_distribution<double> dist_b(b0, b1);

    Point3 random_point;
    switch (axis) {
        case Axis::XY:
            random_point = Point3(dist_a(gen), dist_b(gen), k);
            break;
        case Axis::XZ:
            random_point = Point3(dist_a(gen), k, dist_b(gen));
            break;
        case Axis::YZ:
            random_point = Point3(k, dist_a(gen), dist_b(gen));
            break;
    }
    return random_point - origin;
}

} // namespace rt
