#include "core/hittable.h"
#include "acceleration/bvh.h"
#include "camera/camera.h"
#include "rendering/renderer.h"
#include "scene/scene_loader.h"

#include <iostream>
#include <string>
#include <chrono>

using namespace rt;

void print_usage(const char* prog) {
    std::cout << "Usage: " << prog << " [options]\n"
              << "Options:\n"
              << "  --scene <file.json>   Load scene from JSON file\n"
              << "  --demo <name>         Use built-in scene: cornell, spheres, random\n"
              << "  --output <file.png>   Output image path (default: output.png)\n"
              << "  --width <n>           Image width\n"
              << "  --height <n>          Image height\n"
              << "  --samples <n>         Samples per pixel\n"
              << "  --depth <n>           Max ray bounces\n"
              << "  --help                Show this help\n";
}

int main(int argc, char* argv[]) {
    std::string scene_file;
    std::string demo_name = "cornell";
    std::string output_file = "output.png";
    int width = -1, height = -1, samples = -1, depth = -1;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--scene" && i + 1 < argc) scene_file = argv[++i];
        else if (arg == "--demo" && i + 1 < argc) demo_name = argv[++i];
        else if (arg == "--output" && i + 1 < argc) output_file = argv[++i];
        else if (arg == "--width" && i + 1 < argc) width = std::stoi(argv[++i]);
        else if (arg == "--height" && i + 1 < argc) height = std::stoi(argv[++i]);
        else if (arg == "--samples" && i + 1 < argc) samples = std::stoi(argv[++i]);
        else if (arg == "--depth" && i + 1 < argc) depth = std::stoi(argv[++i]);
        else if (arg == "--help") { print_usage(argv[0]); return 0; }
    }

    // Load scene
    Scene scene;
    if (!scene_file.empty()) {
        std::cout << "Loading scene: " << scene_file << std::endl;
        scene = SceneLoader::load(scene_file);
    } else {
        std::cout << "Loading demo scene: " << demo_name << std::endl;
        if (demo_name == "cornell") scene = SceneLoader::cornell_box();
        else if (demo_name == "spheres") scene = SceneLoader::spheres_showcase();
        else if (demo_name == "random") scene = SceneLoader::random_scene();
        else {
            std::cerr << "Unknown demo: " << demo_name << std::endl;
            return 1;
        }
    }

    // Override settings from command line
    if (width > 0) scene.render_config.width = width;
    if (height > 0) scene.render_config.height = height;
    if (samples > 0) scene.render_config.samples_per_pixel = samples;
    if (depth > 0) scene.render_config.max_depth = depth;
    scene.camera_config.aspect_ratio =
        static_cast<double>(scene.render_config.width) / scene.render_config.height;

    std::cout << "Resolution: " << scene.render_config.width << "x"
              << scene.render_config.height << std::endl;
    std::cout << "Samples per pixel: " << scene.render_config.samples_per_pixel << std::endl;
    std::cout << "Max depth: " << scene.render_config.max_depth << std::endl;
    std::cout << "Objects in scene: " << scene.world->objects.size() << std::endl;

    // Build BVH
    std::cout << "Building BVH..." << std::flush;
    auto bvh_start = std::chrono::high_resolution_clock::now();
    auto bvh = std::make_shared<BVHNode>(*scene.world);
    auto bvh_end = std::chrono::high_resolution_clock::now();
    double bvh_ms = std::chrono::duration<double, std::milli>(bvh_end - bvh_start).count();
    std::cout << " done (" << bvh_ms << " ms)" << std::endl;

    // Render
    Camera camera(scene.camera_config);
    Renderer renderer(scene.render_config, camera);
    renderer.set_progress_callback([](double progress) {
        std::cout << "\rRendering: " << static_cast<int>(progress * 100) << "%" << std::flush;
    });

    std::cout << "Rendering..." << std::endl;
    auto render_start = std::chrono::high_resolution_clock::now();
    auto image = renderer.render(*bvh, scene.lights);
    auto render_end = std::chrono::high_resolution_clock::now();
    double render_s = std::chrono::duration<double>(render_end - render_start).count();

    std::cout << "\rRendering complete in " << render_s << " seconds" << std::endl;

    // Save
    if (output_file.ends_with(".hdr")) {
        image.write_hdr(output_file);
    } else if (output_file.ends_with(".bmp")) {
        image.write_bmp(output_file);
    } else {
        image.write_png(output_file);
    }
    std::cout << "Saved to: " << output_file << std::endl;

    return 0;
}
