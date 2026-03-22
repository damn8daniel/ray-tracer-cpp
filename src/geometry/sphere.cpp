#include "geometry/sphere.h"
#include "core/onb.h"
#include <numbers>
#include <random>

namespace rt {

bool Sphere::hit(const Ray& ray, double t_min, double t_max, HitRecord& rec) const {
    Point3 c = center_at(ray.time);
    Vec3 oc = ray.origin - c;
    double a = ray.direction.length_squared();
    double half_b = dot(oc, ray.direction);
    double c_val = oc.length_squared() - radius * radius;
    double discriminant = half_b * half_b - a * c_val;

    if (discriminant < 0) return false;
    double sqrtd = std::sqrt(discriminant);

    double root = (-half_b - sqrtd) / a;
    if (root < t_min || t_max < root) {
        root = (-half_b + sqrtd) / a;
        if (root < t_min || t_max < root) return false;
    }

    rec.t = root;
    rec.point = ray.at(rec.t);
    Vec3 outward_normal = (rec.point - c) / radius;
    rec.set_face_normal(ray, outward_normal);
    get_sphere_uv(outward_normal, rec.u, rec.v);
    rec.material = material;
    return true;
}

AABB Sphere::bounding_box() const {
    Vec3 r(radius, radius, radius);
    AABB box0(center - r, center + r);
    AABB box1(center + velocity - r, center + velocity + r);
    return AABB::surrounding_box(box0, box1);
}

void Sphere::get_sphere_uv(const Point3& p, double& u, double& v) {
    double theta = std::acos(-p.y);
    double phi = std::atan2(-p.z, p.x) + std::numbers::pi;
    u = phi / (2.0 * std::numbers::pi);
    v = theta / std::numbers::pi;
}

double Sphere::pdf_value(const Point3& origin, const Vec3& direction) const {
    HitRecord rec;
    if (!hit(Ray(origin, direction), 0.001, std::numeric_limits<double>::infinity(), rec))
        return 0.0;

    double cos_theta_max = std::sqrt(
        1.0 - radius * radius / (center - origin).length_squared());
    double solid_angle = 2.0 * std::numbers::pi * (1.0 - cos_theta_max);
    return 1.0 / solid_angle;
}

Vec3 Sphere::random_direction(const Point3& origin) const {
    Vec3 direction = center - origin;
    double distance_squared = direction.length_squared();
    ONB uvw;
    uvw.build_from_w(direction);

    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    double r1 = dist(gen);
    double r2 = dist(gen);

    double cos_theta_max = std::sqrt(1.0 - radius * radius / distance_squared);
    double z = 1.0 + r2 * (cos_theta_max - 1.0);
    double phi = 2.0 * std::numbers::pi * r1;
    double x = std::cos(phi) * std::sqrt(1.0 - z * z);
    double y = std::sin(phi) * std::sqrt(1.0 - z * z);

    return uvw.local(Vec3(x, y, z));
}

} // namespace rt
