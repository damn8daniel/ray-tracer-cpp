#pragma once

#include "core/vec3.h"
#include <algorithm>

namespace rt {

namespace tone_map {

// Gamma correction (standard sRGB)
inline Color gamma_correct(const Color& c, double gamma = 2.2) {
    double inv_gamma = 1.0 / gamma;
    return {
        std::pow(std::clamp(c.x, 0.0, 1.0), inv_gamma),
        std::pow(std::clamp(c.y, 0.0, 1.0), inv_gamma),
        std::pow(std::clamp(c.z, 0.0, 1.0), inv_gamma)
    };
}

// Reinhard tone mapping (simple global operator)
inline Color reinhard(const Color& c) {
    return {
        c.x / (1.0 + c.x),
        c.y / (1.0 + c.y),
        c.z / (1.0 + c.z)
    };
}

// Reinhard extended with white point
inline Color reinhard_extended(const Color& c, double white_point = 4.0) {
    double wp2 = white_point * white_point;
    return {
        c.x * (1.0 + c.x / wp2) / (1.0 + c.x),
        c.y * (1.0 + c.y / wp2) / (1.0 + c.y),
        c.z * (1.0 + c.z / wp2) / (1.0 + c.z)
    };
}

// ACES filmic tone mapping
inline Color aces_filmic(const Color& c) {
    auto aces = [](double x) {
        double a = 2.51, b = 0.03, cc = 2.43, d = 0.59, e = 0.14;
        return std::clamp((x * (a * x + b)) / (x * (cc * x + d) + e), 0.0, 1.0);
    };
    return {aces(c.x), aces(c.y), aces(c.z)};
}

// Full pipeline: tone map + gamma correct
inline Color apply(const Color& hdr, double gamma = 2.2) {
    Color mapped = reinhard(hdr);
    return gamma_correct(mapped, gamma);
}

} // namespace tone_map
} // namespace rt
