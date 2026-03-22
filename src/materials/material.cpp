#include "materials/material.h"
#include <random>
#include <numbers>

namespace rt {

// ── Lambertian ──────────────────────────────────────────────────────
bool Lambertian::scatter(const Ray&, const HitRecord& rec,
                          ScatterRecord& srec) const {
    srec.is_specular = false;
    srec.attenuation = albedo->value(rec.u, rec.v, rec.point);

    // Generate cosine-weighted direction for path tracing
    ONB uvw;
    uvw.build_from_w(rec.normal);
    Vec3 scatter_direction = uvw.local(Vec3::random_cosine_direction());

    if (scatter_direction.near_zero())
        scatter_direction = rec.normal;

    srec.specular_ray = Ray(rec.point, normalize(scatter_direction), 0);
    return true;
}

double Lambertian::scattering_pdf(const Ray&, const HitRecord& rec,
                                    const Ray& scattered) const {
    double cosine = dot(rec.normal, normalize(scattered.direction));
    return cosine < 0 ? 0 : cosine / std::numbers::pi;
}

// ── Metal ───────────────────────────────────────────────────────────
bool Metal::scatter(const Ray& ray_in, const HitRecord& rec,
                     ScatterRecord& srec) const {
    Vec3 reflected = reflect(normalize(ray_in.direction), rec.normal);
    srec.specular_ray = Ray(rec.point, reflected + fuzz * Vec3::random_in_unit_sphere(),
                            ray_in.time);
    srec.attenuation = albedo;
    srec.is_specular = true;
    return dot(srec.specular_ray.direction, rec.normal) > 0;
}

// ── Dielectric ──────────────────────────────────────────────────────
bool Dielectric::scatter(const Ray& ray_in, const HitRecord& rec,
                          ScatterRecord& srec) const {
    srec.is_specular = true;
    srec.attenuation = Color(1.0, 1.0, 1.0);

    double refraction_ratio = rec.front_face ? (1.0 / ior) : ior;
    Vec3 unit_direction = normalize(ray_in.direction);

    double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
    double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

    bool cannot_refract = refraction_ratio * sin_theta > 1.0;

    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    Vec3 direction;
    if (cannot_refract || reflectance(cos_theta, refraction_ratio) > dist(gen)) {
        direction = reflect(unit_direction, rec.normal);
    } else {
        direction = refract(unit_direction, rec.normal, refraction_ratio);
    }

    srec.specular_ray = Ray(rec.point, direction, ray_in.time);
    return true;
}

double Dielectric::reflectance(double cosine, double ref_idx) {
    // Schlick's approximation
    double r0 = (1.0 - ref_idx) / (1.0 + ref_idx);
    r0 = r0 * r0;
    return r0 + (1.0 - r0) * std::pow(1.0 - cosine, 5);
}

} // namespace rt
