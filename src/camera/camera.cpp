#include "camera/camera.h"
#include <numbers>
#include <cmath>

namespace rt {

Camera::Camera(const Config& config) {
    double theta = config.vfov * std::numbers::pi / 180.0;
    double h = std::tan(theta / 2.0);
    double viewport_height = 2.0 * h;
    double viewport_width = config.aspect_ratio * viewport_height;

    w_ = normalize(config.look_from - config.look_at);
    u_ = normalize(cross(config.vup, w_));
    v_ = cross(w_, u_);

    origin_ = config.look_from;
    horizontal_ = config.focus_dist * viewport_width * u_;
    vertical_ = config.focus_dist * viewport_height * v_;
    lower_left_corner_ = origin_ - horizontal_ / 2.0 - vertical_ / 2.0
                         - config.focus_dist * w_;

    lens_radius_ = config.aperture / 2.0;
    time0_ = config.shutter_open;
    time1_ = config.shutter_close;
}

Ray Camera::get_ray(double s, double t) const {
    Vec3 rd = lens_radius_ * Vec3::random_in_unit_disk();
    Vec3 offset = u_ * rd.x + v_ * rd.y;

    double time = time0_;
    if (time1_ > time0_) {
        thread_local std::mt19937 gen(std::random_device{}());
        std::uniform_real_distribution<double> dist(time0_, time1_);
        time = dist(gen);
    }

    return Ray(
        origin_ + offset,
        lower_left_corner_ + s * horizontal_ + t * vertical_ - origin_ - offset,
        time
    );
}

} // namespace rt
