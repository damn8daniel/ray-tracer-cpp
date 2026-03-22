#pragma once

#include <cmath>
#include <iostream>
#include <random>
#include <algorithm>

namespace rt {

class Vec3 {
public:
    double x, y, z;

    constexpr Vec3() noexcept : x(0), y(0), z(0) {}
    constexpr Vec3(double x, double y, double z) noexcept : x(x), y(y), z(z) {}
    explicit constexpr Vec3(double v) noexcept : x(v), y(v), z(v) {}

    constexpr Vec3 operator-() const noexcept { return {-x, -y, -z}; }

    constexpr Vec3& operator+=(const Vec3& v) noexcept {
        x += v.x; y += v.y; z += v.z;
        return *this;
    }
    constexpr Vec3& operator-=(const Vec3& v) noexcept {
        x -= v.x; y -= v.y; z -= v.z;
        return *this;
    }
    constexpr Vec3& operator*=(double t) noexcept {
        x *= t; y *= t; z *= t;
        return *this;
    }
    constexpr Vec3& operator*=(const Vec3& v) noexcept {
        x *= v.x; y *= v.y; z *= v.z;
        return *this;
    }
    constexpr Vec3& operator/=(double t) noexcept {
        return *this *= (1.0 / t);
    }

    [[nodiscard]] double length() const noexcept {
        return std::sqrt(length_squared());
    }
    [[nodiscard]] constexpr double length_squared() const noexcept {
        return x * x + y * y + z * z;
    }

    [[nodiscard]] bool near_zero() const noexcept {
        constexpr double s = 1e-8;
        return (std::fabs(x) < s) && (std::fabs(y) < s) && (std::fabs(z) < s);
    }

    [[nodiscard]] double operator[](int i) const noexcept {
        if (i == 0) return x;
        if (i == 1) return y;
        return z;
    }
    [[nodiscard]] double& operator[](int i) noexcept {
        if (i == 0) return x;
        if (i == 1) return y;
        return z;
    }

    // Random vector utilities
    [[nodiscard]] static Vec3 random(double min = 0.0, double max = 1.0);
    [[nodiscard]] static Vec3 random_in_unit_sphere();
    [[nodiscard]] static Vec3 random_unit_vector();
    [[nodiscard]] static Vec3 random_in_unit_disk();
    [[nodiscard]] static Vec3 random_in_hemisphere(const Vec3& normal);
    [[nodiscard]] static Vec3 random_cosine_direction();
};

// Type aliases
using Point3 = Vec3;
using Color = Vec3;

// Operators
inline constexpr Vec3 operator+(const Vec3& a, const Vec3& b) noexcept {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}
inline constexpr Vec3 operator-(const Vec3& a, const Vec3& b) noexcept {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
inline constexpr Vec3 operator*(const Vec3& a, const Vec3& b) noexcept {
    return {a.x * b.x, a.y * b.y, a.z * b.z};
}
inline constexpr Vec3 operator*(double t, const Vec3& v) noexcept {
    return {t * v.x, t * v.y, t * v.z};
}
inline constexpr Vec3 operator*(const Vec3& v, double t) noexcept {
    return t * v;
}
inline constexpr Vec3 operator/(const Vec3& v, double t) noexcept {
    return (1.0 / t) * v;
}

inline constexpr double dot(const Vec3& a, const Vec3& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vec3 cross(const Vec3& a, const Vec3& b) noexcept {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

inline Vec3 normalize(const Vec3& v) noexcept {
    return v / v.length();
}

inline Vec3 reflect(const Vec3& v, const Vec3& n) noexcept {
    return v - 2.0 * dot(v, n) * n;
}

inline Vec3 refract(const Vec3& uv, const Vec3& n, double etai_over_etat) noexcept {
    double cos_theta = std::fmin(dot(-uv, n), 1.0);
    Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
    Vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
    return r_out_perp + r_out_parallel;
}

inline Vec3 lerp(const Vec3& a, const Vec3& b, double t) noexcept {
    return (1.0 - t) * a + t * b;
}

inline Vec3 min_vec(const Vec3& a, const Vec3& b) noexcept {
    return {std::fmin(a.x, b.x), std::fmin(a.y, b.y), std::fmin(a.z, b.z)};
}

inline Vec3 max_vec(const Vec3& a, const Vec3& b) noexcept {
    return {std::fmax(a.x, b.x), std::fmax(a.y, b.y), std::fmax(a.z, b.z)};
}

inline std::ostream& operator<<(std::ostream& os, const Vec3& v) {
    return os << "Vec3(" << v.x << ", " << v.y << ", " << v.z << ")";
}

} // namespace rt
