#pragma once

#include "core/vec3.h"
#include "textures/perlin.h"
#include <memory>
#include <string>
#include <vector>

namespace rt {

class Texture {
public:
    virtual ~Texture() = default;
    [[nodiscard]] virtual Color value(double u, double v, const Point3& p) const = 0;
};

// ── Solid Color ─────────────────────────────────────────────────────
class SolidColor : public Texture {
public:
    Color color_value;

    explicit SolidColor(const Color& c) : color_value(c) {}
    SolidColor(double r, double g, double b) : color_value(r, g, b) {}

    [[nodiscard]] Color value(double, double, const Point3&) const override {
        return color_value;
    }
};

// ── Checkerboard ────────────────────────────────────────────────────
class CheckerTexture : public Texture {
public:
    std::shared_ptr<Texture> even;
    std::shared_ptr<Texture> odd;
    double scale;

    CheckerTexture(std::shared_ptr<Texture> even, std::shared_ptr<Texture> odd,
                   double scale = 10.0)
        : even(std::move(even)), odd(std::move(odd)), scale(scale) {}

    CheckerTexture(const Color& c1, const Color& c2, double scale = 10.0)
        : even(std::make_shared<SolidColor>(c1)),
          odd(std::make_shared<SolidColor>(c2)),
          scale(scale) {}

    [[nodiscard]] Color value(double u, double v, const Point3& p) const override;
};

// ── Image Texture ───────────────────────────────────────────────────
class ImageTexture : public Texture {
public:
    ImageTexture() = default;
    explicit ImageTexture(const std::string& filename);

    [[nodiscard]] Color value(double u, double v, const Point3& p) const override;

    [[nodiscard]] bool is_valid() const { return !data_.empty(); }

private:
    std::vector<unsigned char> data_;
    int width_ = 0;
    int height_ = 0;
    int channels_ = 0;
};

// ── Perlin Noise ────────────────────────────────────────────────────
class NoiseTexture : public Texture {
public:
    Perlin noise;
    double scale;
    enum class NoiseType { Turbulence, Marble, Wood };
    NoiseType type;

    explicit NoiseTexture(double scale = 4.0, NoiseType type = NoiseType::Marble)
        : scale(scale), type(type) {}

    [[nodiscard]] Color value(double u, double v, const Point3& p) const override;
};

} // namespace rt
