#include "lighting/light.h"
#include "core/hit_record.h"
#include <random>
#include <numbers>

namespace rt {

Point3 Light::sample_point() const {
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    if (type == LightType::Point) return position;

    // Area light: random point on rectangle
    double u = dist(gen);
    double v = dist(gen);
    return position + u * u_vec + v * v_vec;
}

double Light::pdf(const Point3& hit_point, const Vec3& /*wi*/) const {
    if (type == LightType::Point) return 1.0;

    Vec3 to_light = position + 0.5 * u_vec + 0.5 * v_vec - hit_point;
    double dist_sq = to_light.length_squared();
    double area = width * height;
    Vec3 light_normal = normalize(cross(u_vec, v_vec));
    double cosine = std::fabs(dot(normalize(to_light), light_normal));
    if (cosine < 1e-8) return 0.0;
    return dist_sq / (cosine * area);
}

Color estimate_direct_lighting(const HitRecord& rec, const std::vector<Light>& lights,
                                const Hittable& world) {
    Color direct(0, 0, 0);

    for (const auto& light : lights) {
        // Sample point on light
        Point3 light_point = light.sample_point();
        Vec3 to_light = light_point - rec.point;
        double distance = to_light.length();
        Vec3 wi = to_light / distance;

        // Shadow ray
        HitRecord shadow_rec;
        Ray shadow_ray(rec.point + 0.001 * rec.normal, wi);
        if (world.hit(shadow_ray, 0.001, distance - 0.001, shadow_rec))
            continue;

        double cos_theta = std::fmax(0.0, dot(rec.normal, wi));
        double attenuation = light.intensity / (distance * distance);

        direct += light.color * cos_theta * attenuation;
    }

    return direct;
}

} // namespace rt
