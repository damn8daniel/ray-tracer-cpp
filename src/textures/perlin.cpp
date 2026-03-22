#include "textures/perlin.h"

namespace rt {

Perlin::Perlin() {
    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    for (int i = 0; i < point_count; ++i) {
        ranvec_[i] = normalize(Vec3(dist(gen), dist(gen), dist(gen)));
    }
    perm_x_ = generate_perm();
    perm_y_ = generate_perm();
    perm_z_ = generate_perm();
}

double Perlin::noise(const Point3& p) const noexcept {
    double u = p.x - std::floor(p.x);
    double v = p.y - std::floor(p.y);
    double w = p.z - std::floor(p.z);

    int i = static_cast<int>(std::floor(p.x));
    int j = static_cast<int>(std::floor(p.y));
    int k = static_cast<int>(std::floor(p.z));

    Vec3 c[2][2][2];
    for (int di = 0; di < 2; ++di)
        for (int dj = 0; dj < 2; ++dj)
            for (int dk = 0; dk < 2; ++dk)
                c[di][dj][dk] = ranvec_[
                    perm_x_[(i + di) & 255] ^
                    perm_y_[(j + dj) & 255] ^
                    perm_z_[(k + dk) & 255]
                ];

    return trilinear_interp(c, u, v, w);
}

double Perlin::turbulence(const Point3& p, int depth) const noexcept {
    double accum = 0.0;
    Point3 temp_p = p;
    double weight = 1.0;

    for (int i = 0; i < depth; ++i) {
        accum += weight * noise(temp_p);
        weight *= 0.5;
        temp_p = temp_p * 2.0;
    }

    return std::fabs(accum);
}

std::array<int, Perlin::point_count> Perlin::generate_perm() {
    std::array<int, point_count> p;
    std::iota(p.begin(), p.end(), 0);
    std::mt19937 gen(std::random_device{}());
    std::shuffle(p.begin(), p.end(), gen);
    return p;
}

double Perlin::trilinear_interp(const Vec3 c[2][2][2], double u, double v, double w) noexcept {
    // Hermite cubic smoothing
    double uu = u * u * (3.0 - 2.0 * u);
    double vv = v * v * (3.0 - 2.0 * v);
    double ww = w * w * (3.0 - 2.0 * w);
    double accum = 0.0;

    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            for (int k = 0; k < 2; ++k) {
                Vec3 weight_v(u - i, v - j, w - k);
                accum += (i * uu + (1 - i) * (1 - uu)) *
                         (j * vv + (1 - j) * (1 - vv)) *
                         (k * ww + (1 - k) * (1 - ww)) *
                         dot(c[i][j][k], weight_v);
            }
    return accum;
}

} // namespace rt
