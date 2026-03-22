#pragma once

#include "core/hittable.h"
#include "camera/camera.h"
#include "lighting/light.h"
#include "utils/image.h"
#include <vector>
#include <functional>
#include <atomic>

namespace rt {

struct RenderConfig {
    int width = 800;
    int height = 450;
    int samples_per_pixel = 64;
    int max_depth = 50;
    Color background{0.0, 0.0, 0.0};
    bool use_stratified_sampling = true;
    double gamma = 2.2;
    int tile_size = 32;  // for parallel rendering
};

class Renderer {
public:
    using ProgressCallback = std::function<void(double)>;

    Renderer(const RenderConfig& config, const Camera& camera);

    // Render the scene
    Image render(const Hittable& world, const std::vector<Light>& lights = {},
                 const std::shared_ptr<Hittable>& light_objects = nullptr);

    void set_progress_callback(ProgressCallback cb) { progress_cb_ = std::move(cb); }

private:
    RenderConfig config_;
    Camera camera_;
    ProgressCallback progress_cb_;

    // Path tracing with importance sampling
    Color ray_color(const Ray& ray, const Hittable& world,
                    const std::vector<Light>& lights,
                    const std::shared_ptr<Hittable>& light_objects,
                    int depth) const;

    // Stratified sampling offsets
    struct SampleOffset {
        double dx, dy;
    };
    std::vector<SampleOffset> generate_stratified_samples(int n) const;
};

} // namespace rt
