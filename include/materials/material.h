#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include "core/hit_record.h"
#include "core/onb.h"
#include "textures/texture.h"
#include <memory>

namespace rt {

struct ScatterRecord {
    Ray specular_ray;
    bool is_specular = false;
    Color attenuation;
};

class Material {
public:
    virtual ~Material() = default;

    [[nodiscard]] virtual bool scatter(const Ray& ray_in, const HitRecord& rec,
                                        ScatterRecord& srec) const = 0;

    [[nodiscard]] virtual Color emitted(double /*u*/, double /*v*/,
                                         const Point3& /*p*/) const {
        return {0, 0, 0};
    }

    [[nodiscard]] virtual double scattering_pdf(const Ray& /*ray_in*/,
                                                 const HitRecord& /*rec*/,
                                                 const Ray& /*scattered*/) const {
        return 0.0;
    }
};

// ── Lambertian (diffuse) ────────────────────────────────────────────
class Lambertian : public Material {
public:
    std::shared_ptr<Texture> albedo;

    explicit Lambertian(const Color& a)
        : albedo(std::make_shared<SolidColor>(a)) {}
    explicit Lambertian(std::shared_ptr<Texture> a) : albedo(std::move(a)) {}

    [[nodiscard]] bool scatter(const Ray& ray_in, const HitRecord& rec,
                                ScatterRecord& srec) const override;

    [[nodiscard]] double scattering_pdf(const Ray& ray_in, const HitRecord& rec,
                                         const Ray& scattered) const override;
};

// ── Metal ───────────────────────────────────────────────────────────
class Metal : public Material {
public:
    Color albedo;
    double fuzz;

    Metal(const Color& a, double f) : albedo(a), fuzz(std::fmin(f, 1.0)) {}

    [[nodiscard]] bool scatter(const Ray& ray_in, const HitRecord& rec,
                                ScatterRecord& srec) const override;
};

// ── Dielectric (glass) ─────────────────────────────────────────────
class Dielectric : public Material {
public:
    double ior; // index of refraction

    explicit Dielectric(double index_of_refraction) : ior(index_of_refraction) {}

    [[nodiscard]] bool scatter(const Ray& ray_in, const HitRecord& rec,
                                ScatterRecord& srec) const override;

private:
    static double reflectance(double cosine, double ref_idx);
};

// ── Emissive (for lights) ──────────────────────────────────────────
class DiffuseLight : public Material {
public:
    std::shared_ptr<Texture> emit_tex;
    double intensity;

    DiffuseLight(std::shared_ptr<Texture> tex, double intensity = 1.0)
        : emit_tex(std::move(tex)), intensity(intensity) {}

    explicit DiffuseLight(const Color& c, double intensity = 1.0)
        : emit_tex(std::make_shared<SolidColor>(c)), intensity(intensity) {}

    [[nodiscard]] bool scatter(const Ray&, const HitRecord&,
                                ScatterRecord&) const override {
        return false;
    }

    [[nodiscard]] Color emitted(double u, double v, const Point3& p) const override {
        return intensity * emit_tex->value(u, v, p);
    }
};

} // namespace rt
