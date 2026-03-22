#include "core/vec3.h"
#include <numbers>

namespace rt {

thread_local static std::mt19937 gen(std::random_device{}());

Vec3 Vec3::random(double min, double max) {
    std::uniform_real_distribution<double> dist(min, max);
    return {dist(gen), dist(gen), dist(gen)};
}

Vec3 Vec3::random_in_unit_sphere() {
    while (true) {
        auto p = random(-1.0, 1.0);
        if (p.length_squared() < 1.0) return p;
    }
}

Vec3 Vec3::random_unit_vector() {
    return normalize(random_in_unit_sphere());
}

Vec3 Vec3::random_in_unit_disk() {
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    while (true) {
        Vec3 p(dist(gen), dist(gen), 0);
        if (p.length_squared() < 1.0) return p;
    }
}

Vec3 Vec3::random_in_hemisphere(const Vec3& normal) {
    Vec3 in_sphere = random_in_unit_sphere();
    return dot(in_sphere, normal) > 0.0 ? in_sphere : -in_sphere;
}

Vec3 Vec3::random_cosine_direction() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    double r1 = dist(gen);
    double r2 = dist(gen);
    double phi = 2.0 * std::numbers::pi * r1;
    double x = std::cos(phi) * std::sqrt(r2);
    double y = std::sin(phi) * std::sqrt(r2);
    double z = std::sqrt(1.0 - r2);
    return {x, y, z};
}

} // namespace rt
