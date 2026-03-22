#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include <random>

namespace rt {

class Camera {
public:
    struct Config {
        Point3 look_from{0, 2, 5};
        Point3 look_at{0, 0, 0};
        Vec3 vup{0, 1, 0};
        double vfov = 60.0;         // vertical FOV in degrees
        double aspect_ratio = 16.0 / 9.0;
        double aperture = 0.0;      // 0 = pinhole (no DOF)
        double focus_dist = 1.0;
        double shutter_open = 0.0;  // motion blur time range
        double shutter_close = 0.0;
    };

    explicit Camera(const Config& config);

    [[nodiscard]] Ray get_ray(double s, double t) const;

private:
    Point3 origin_;
    Point3 lower_left_corner_;
    Vec3 horizontal_;
    Vec3 vertical_;
    Vec3 u_, v_, w_;
    double lens_radius_;
    double time0_, time1_;
};

} // namespace rt
