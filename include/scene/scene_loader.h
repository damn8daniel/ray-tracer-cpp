#pragma once

#include "core/hittable.h"
#include "camera/camera.h"
#include "lighting/light.h"
#include "rendering/renderer.h"
#include <string>
#include <vector>
#include <memory>

namespace rt {

struct Scene {
    std::shared_ptr<HittableList> world;
    std::vector<Light> lights;
    Camera::Config camera_config;
    RenderConfig render_config;
};

class SceneLoader {
public:
    // Load scene from JSON file
    static Scene load(const std::string& filename);

    // Built-in demo scenes
    static Scene cornell_box();
    static Scene spheres_showcase();
    static Scene random_scene();
};

} // namespace rt
