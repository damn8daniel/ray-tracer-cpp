#include "textures/texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <cmath>
#include <algorithm>

namespace rt {

// ── CheckerTexture ──────────────────────────────────────────────────
Color CheckerTexture::value(double u, double v, const Point3& p) const {
    double sines = std::sin(scale * p.x) *
                   std::sin(scale * p.y) *
                   std::sin(scale * p.z);
    return (sines < 0) ? odd->value(u, v, p) : even->value(u, v, p);
}

// ── ImageTexture ────────────────────────────────────────────────────
ImageTexture::ImageTexture(const std::string& filename) {
    unsigned char* raw = stbi_load(filename.c_str(), &width_, &height_, &channels_, 3);
    if (raw) {
        channels_ = 3;
        data_.assign(raw, raw + width_ * height_ * channels_);
        stbi_image_free(raw);
    }
}

Color ImageTexture::value(double u, double v, const Point3&) const {
    if (data_.empty()) return {0, 1, 1}; // debug magenta

    u = std::clamp(u, 0.0, 1.0);
    v = 1.0 - std::clamp(v, 0.0, 1.0); // flip V

    int i = static_cast<int>(u * width_);
    int j = static_cast<int>(v * height_);
    i = std::min(i, width_ - 1);
    j = std::min(j, height_ - 1);

    constexpr double color_scale = 1.0 / 255.0;
    int pixel = j * width_ * 3 + i * 3;
    return {
        color_scale * data_[pixel],
        color_scale * data_[pixel + 1],
        color_scale * data_[pixel + 2]
    };
}

// ── NoiseTexture ────────────────────────────────────────────────────
Color NoiseTexture::value(double, double, const Point3& p) const {
    switch (type) {
        case NoiseType::Turbulence:
            return Color(1, 1, 1) * noise.turbulence(scale * p);
        case NoiseType::Marble:
            return Color(0.5, 0.5, 0.5) *
                   (1.0 + std::sin(scale * p.z + 10.0 * noise.turbulence(p)));
        case NoiseType::Wood: {
            double t = scale * std::sqrt(p.x * p.x + p.z * p.z) +
                       5.0 * noise.turbulence(p * 0.1);
            t = t - std::floor(t);
            return lerp(Color(0.6, 0.3, 0.1), Color(0.8, 0.6, 0.3), t);
        }
    }
    return {0, 0, 0};
}

} // namespace rt
