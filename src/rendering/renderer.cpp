#include "rendering/renderer.h"
#include "materials/material.h"
#include "utils/tone_mapping.h"
#ifndef NO_OPENMP
#include <omp.h>
#endif
#include <random>
#include <iostream>
#include <numbers>
#include <atomic>
#include <cmath>

namespace rt {

Renderer::Renderer(const RenderConfig& config, const Camera& camera)
    : config_(config), camera_(camera) {}

Image Renderer::render(const Hittable& world, const std::vector<Light>& lights,
                        const std::shared_ptr<Hittable>& light_objects) {
    Image image(config_.width, config_.height);
    std::atomic<int> lines_done{0};
    int total_lines = config_.height;

    auto samples = generate_stratified_samples(config_.samples_per_pixel);

    #ifndef NO_OPENMP
    #pragma omp parallel for schedule(dynamic, config_.tile_size) shared(image)
    #endif
    for (int j = 0; j < config_.height; ++j) {
        int thread_id = 0;
        #ifndef NO_OPENMP
        thread_id = omp_get_thread_num();
        #endif
        thread_local std::mt19937 gen(std::random_device{}() ^ (thread_id * 1000));
        std::uniform_real_distribution<double> jitter(-0.5, 0.5);

        for (int i = 0; i < config_.width; ++i) {
            Color pixel_color(0, 0, 0);

            for (int s = 0; s < config_.samples_per_pixel; ++s) {
                double u_offset, v_offset;
                if (config_.use_stratified_sampling && s < static_cast<int>(samples.size())) {
                    u_offset = samples[s].dx;
                    v_offset = samples[s].dy;
                } else {
                    u_offset = jitter(gen);
                    v_offset = jitter(gen);
                }

                double u = (i + 0.5 + u_offset) / config_.width;
                double v = (j + 0.5 + v_offset) / config_.height;
                // Flip v: image row 0 = top of image = v=1 in camera space
                v = 1.0 - v;

                Ray ray = camera_.get_ray(u, v);
                pixel_color += ray_color(ray, world, lights, light_objects, config_.max_depth);
            }

            pixel_color /= static_cast<double>(config_.samples_per_pixel);

            // Tone mapping + gamma correction
            pixel_color = tone_map::apply(pixel_color, config_.gamma);

            image.set_pixel(i, j, pixel_color);
        }

        int done = ++lines_done;
        if (progress_cb_ && done % 10 == 0) {
            progress_cb_(static_cast<double>(done) / total_lines);
        }
    }

    if (progress_cb_) progress_cb_(1.0);
    return image;
}

Color Renderer::ray_color(const Ray& ray, const Hittable& world,
                            const std::vector<Light>& lights,
                            const std::shared_ptr<Hittable>& /*light_objects*/,
                            int depth) const {
    if (depth <= 0) return {0, 0, 0};

    HitRecord rec;
    if (!world.hit(ray, 0.001, std::numeric_limits<double>::infinity(), rec)) {
        // Background / environment
        return config_.background;
    }

    // Emission from hit surface
    Color emitted = rec.material->emitted(rec.u, rec.v, rec.point);

    ScatterRecord srec;
    if (!rec.material->scatter(ray, rec, srec)) {
        return emitted;
    }

    // Direct lighting (for non-specular surfaces)
    Color direct(0, 0, 0);
    if (!srec.is_specular && !lights.empty()) {
        direct = srec.attenuation * estimate_direct_lighting(rec, lights, world);
    }

    // Indirect illumination via path tracing
    Color indirect;
    if (srec.is_specular) {
        indirect = srec.attenuation *
                   ray_color(srec.specular_ray, world, lights, nullptr, depth - 1);
    } else {
        // Cosine-weighted importance sampling
        double pdf_val = rec.material->scattering_pdf(ray, rec, srec.specular_ray);
        if (pdf_val > 1e-8) {
            indirect = srec.attenuation * pdf_val *
                       ray_color(srec.specular_ray, world, lights, nullptr, depth - 1)
                       / pdf_val;
        }
    }

    return emitted + direct + indirect;
}

std::vector<Renderer::SampleOffset>
Renderer::generate_stratified_samples(int n) const {
    std::vector<SampleOffset> samples;
    int grid = static_cast<int>(std::sqrt(n));
    if (grid < 1) grid = 1;

    thread_local std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    double inv_grid = 1.0 / grid;
    for (int sy = 0; sy < grid; ++sy) {
        for (int sx = 0; sx < grid; ++sx) {
            double dx = (sx + dist(gen)) * inv_grid - 0.5;
            double dy = (sy + dist(gen)) * inv_grid - 0.5;
            samples.push_back({dx, dy});
        }
    }

    // Fill remaining samples with random
    while (static_cast<int>(samples.size()) < n) {
        samples.push_back({dist(gen) - 0.5, dist(gen) - 0.5});
    }

    return samples;
}

} // namespace rt
