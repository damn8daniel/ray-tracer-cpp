#include "scene/scene_loader.h"
#include "geometry/sphere.h"
#include "geometry/plane.h"
#include "geometry/triangle.h"
#include "materials/material.h"
#include "textures/texture.h"
#include "acceleration/bvh.h"
#include "utils/obj_loader.h"

#include <nlohmann/json.hpp>
using json = nlohmann::json;

#include <fstream>
#include <iostream>
#include <random>

namespace rt {

static Color parse_color(const json& j) {
    return {j[0].get<double>(), j[1].get<double>(), j[2].get<double>()};
}

static Vec3 parse_vec3(const json& j) {
    return {j[0].get<double>(), j[1].get<double>(), j[2].get<double>()};
}

static std::shared_ptr<Texture> parse_texture(const json& j) {
    std::string type = j.value("type", "solid");
    if (type == "solid") {
        return std::make_shared<SolidColor>(parse_color(j["color"]));
    } else if (type == "checker") {
        auto c1 = parse_color(j["color1"]);
        auto c2 = parse_color(j["color2"]);
        double scale = j.value("scale", 10.0);
        return std::make_shared<CheckerTexture>(c1, c2, scale);
    } else if (type == "image") {
        return std::make_shared<ImageTexture>(j["file"].get<std::string>());
    } else if (type == "noise") {
        double scale = j.value("scale", 4.0);
        return std::make_shared<NoiseTexture>(scale);
    }
    return std::make_shared<SolidColor>(Color(1, 0, 1));
}

static std::shared_ptr<Material> parse_material(const json& j) {
    std::string type = j.value("type", "lambertian");
    if (type == "lambertian") {
        if (j.contains("texture")) {
            return std::make_shared<Lambertian>(parse_texture(j["texture"]));
        }
        return std::make_shared<Lambertian>(parse_color(j.value("color", json({0.5, 0.5, 0.5}))));
    } else if (type == "metal") {
        Color albedo = parse_color(j.value("color", json({0.8, 0.8, 0.8})));
        double fuzz = j.value("fuzz", 0.0);
        return std::make_shared<Metal>(albedo, fuzz);
    } else if (type == "dielectric") {
        double ior = j.value("ior", 1.5);
        return std::make_shared<Dielectric>(ior);
    } else if (type == "light") {
        Color color = parse_color(j.value("color", json({1, 1, 1})));
        double intensity = j.value("intensity", 1.0);
        return std::make_shared<DiffuseLight>(color, intensity);
    }
    return std::make_shared<Lambertian>(Color(1, 0, 1));
}

Scene SceneLoader::load(const std::string& filename) {
    Scene scene;
    scene.world = std::make_shared<HittableList>();

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "SceneLoader: Could not open " << filename << std::endl;
        return cornell_box();
    }

    json j;
    file >> j;

    // Parse render config
    if (j.contains("render")) {
        auto& r = j["render"];
        scene.render_config.width = r.value("width", 800);
        scene.render_config.height = r.value("height", 450);
        scene.render_config.samples_per_pixel = r.value("samples", 64);
        scene.render_config.max_depth = r.value("max_depth", 50);
        scene.render_config.gamma = r.value("gamma", 2.2);
        if (r.contains("background")) {
            scene.render_config.background = parse_color(r["background"]);
        }
    }

    // Parse camera
    if (j.contains("camera")) {
        auto& c = j["camera"];
        if (c.contains("look_from")) scene.camera_config.look_from = parse_vec3(c["look_from"]);
        if (c.contains("look_at")) scene.camera_config.look_at = parse_vec3(c["look_at"]);
        if (c.contains("vup")) scene.camera_config.vup = parse_vec3(c["vup"]);
        scene.camera_config.vfov = c.value("fov", 60.0);
        scene.camera_config.aperture = c.value("aperture", 0.0);
        scene.camera_config.focus_dist = c.value("focus_dist", 1.0);
        scene.camera_config.shutter_open = c.value("shutter_open", 0.0);
        scene.camera_config.shutter_close = c.value("shutter_close", 0.0);
    }
    scene.camera_config.aspect_ratio =
        static_cast<double>(scene.render_config.width) / scene.render_config.height;

    // Parse objects
    if (j.contains("objects")) {
        for (auto& obj : j["objects"]) {
            std::string type = obj.value("type", "");
            auto mat = parse_material(obj["material"]);

            if (type == "sphere") {
                auto center = parse_vec3(obj["center"]);
                double radius = obj.value("radius", 1.0);
                Vec3 velocity(0, 0, 0);
                if (obj.contains("velocity")) velocity = parse_vec3(obj["velocity"]);
                scene.world->add(std::make_shared<Sphere>(center, radius, mat, velocity));
            } else if (type == "plane") {
                auto point = parse_vec3(obj["point"]);
                auto normal = parse_vec3(obj["normal"]);
                scene.world->add(std::make_shared<Plane>(point, normal, mat));
            } else if (type == "triangle") {
                auto v0 = parse_vec3(obj["v0"]);
                auto v1 = parse_vec3(obj["v1"]);
                auto v2 = parse_vec3(obj["v2"]);
                scene.world->add(std::make_shared<Triangle>(v0, v1, v2, mat));
            } else if (type == "rect") {
                std::string axis = obj.value("axis", "xz");
                double a0 = obj["a0"], a1 = obj["a1"];
                double b0 = obj["b0"], b1 = obj["b1"];
                double k = obj["k"];
                AARect::Axis ax = AARect::Axis::XZ;
                if (axis == "xy") ax = AARect::Axis::XY;
                else if (axis == "yz") ax = AARect::Axis::YZ;
                scene.world->add(std::make_shared<AARect>(a0, a1, b0, b1, k, ax, mat));
            } else if (type == "obj") {
                std::string file_path = obj["file"];
                double scale = obj.value("scale", 1.0);
                Vec3 offset(0, 0, 0);
                if (obj.contains("offset")) offset = parse_vec3(obj["offset"]);
                auto mesh = OBJLoader::load_as_hittable(file_path, mat, scale, offset);
                for (auto& tri : mesh->objects) {
                    scene.world->add(tri);
                }
            }
        }
    }

    // Parse lights
    if (j.contains("lights")) {
        for (auto& l : j["lights"]) {
            std::string type = l.value("type", "point");
            auto color = parse_color(l.value("color", json({1, 1, 1})));
            double intensity = l.value("intensity", 1.0);

            if (type == "point") {
                auto pos = parse_vec3(l["position"]);
                scene.lights.push_back(Light::point_light(pos, color, intensity));
            } else if (type == "area") {
                auto pos = parse_vec3(l["position"]);
                auto u = parse_vec3(l["u"]);
                auto v = parse_vec3(l["v"]);
                scene.lights.push_back(Light::area_light(pos, u, v, color, intensity));
            }
        }
    }

    return scene;
}

// ── Built-in scenes ─────────────────────────────────────────────────

Scene SceneLoader::cornell_box() {
    Scene scene;
    scene.world = std::make_shared<HittableList>();

    auto red   = std::make_shared<Lambertian>(Color(0.65, 0.05, 0.05));
    auto white = std::make_shared<Lambertian>(Color(0.73, 0.73, 0.73));
    auto green = std::make_shared<Lambertian>(Color(0.12, 0.45, 0.15));
    auto light_mat = std::make_shared<DiffuseLight>(Color(1, 1, 1), 15.0);
    auto glass = std::make_shared<Dielectric>(1.5);
    auto metal_mat = std::make_shared<Metal>(Color(0.8, 0.85, 0.88), 0.0);

    // Walls (as axis-aligned rects)
    // Left wall (green) - YZ plane at x=0
    scene.world->add(std::make_shared<AARect>(0, 555, 0, 555, 555, AARect::Axis::YZ, green));
    // Right wall (red) - YZ plane at x=555
    scene.world->add(std::make_shared<AARect>(0, 555, 0, 555, 0, AARect::Axis::YZ, red));
    // Floor - XZ plane at y=0
    scene.world->add(std::make_shared<AARect>(0, 555, 0, 555, 0, AARect::Axis::XZ, white));
    // Ceiling - XZ plane at y=555
    scene.world->add(std::make_shared<AARect>(0, 555, 0, 555, 555, AARect::Axis::XZ, white));
    // Back wall - XY plane at z=0 (far wall, we look from z=800 towards z=0)
    scene.world->add(std::make_shared<AARect>(0, 555, 0, 555, 555, AARect::Axis::XY, white));
    // Light on ceiling
    scene.world->add(std::make_shared<AARect>(213, 343, 227, 332, 554, AARect::Axis::XZ, light_mat));

    // Glass sphere
    scene.world->add(std::make_shared<Sphere>(Point3(190, 90, 190), 90, glass));
    // Metal sphere
    scene.world->add(std::make_shared<Sphere>(Point3(368, 90, 350), 90, metal_mat));

    scene.camera_config.look_from = Point3(278, 278, -800);
    scene.camera_config.look_at = Point3(278, 278, 0);
    scene.camera_config.vfov = 40.0;
    scene.camera_config.aspect_ratio = 1.0;

    scene.render_config.width = 600;
    scene.render_config.height = 600;
    scene.render_config.samples_per_pixel = 100;
    scene.render_config.background = Color(0, 0, 0);

    scene.lights.push_back(Light::area_light(
        Point3(213, 554, 227), Vec3(130, 0, 0), Vec3(0, 0, 105),
        Color(1, 1, 1), 15.0));

    return scene;
}

Scene SceneLoader::spheres_showcase() {
    Scene scene;
    scene.world = std::make_shared<HittableList>();

    // Ground with checkerboard
    auto checker = std::make_shared<CheckerTexture>(
        Color(0.2, 0.3, 0.1), Color(0.9, 0.9, 0.9), 10.0);
    scene.world->add(std::make_shared<Sphere>(
        Point3(0, -1000, 0), 1000, std::make_shared<Lambertian>(checker)));

    // Center: glass sphere
    scene.world->add(std::make_shared<Sphere>(
        Point3(0, 1, 0), 1.0, std::make_shared<Dielectric>(1.5)));

    // Left: Lambertian with noise texture
    auto noise_tex = std::make_shared<NoiseTexture>(4.0, NoiseTexture::NoiseType::Marble);
    scene.world->add(std::make_shared<Sphere>(
        Point3(-4, 1, 0), 1.0, std::make_shared<Lambertian>(noise_tex)));

    // Right: metal
    scene.world->add(std::make_shared<Sphere>(
        Point3(4, 1, 0), 1.0, std::make_shared<Metal>(Color(0.7, 0.6, 0.5), 0.0)));

    scene.camera_config.look_from = Point3(13, 2, 3);
    scene.camera_config.look_at = Point3(0, 0, 0);
    scene.camera_config.vfov = 20.0;
    scene.camera_config.aperture = 0.1;
    scene.camera_config.focus_dist = 10.0;

    scene.render_config.width = 800;
    scene.render_config.height = 450;
    scene.render_config.samples_per_pixel = 64;
    scene.render_config.background = Color(0.7, 0.8, 1.0);

    scene.lights.push_back(Light::point_light(Point3(10, 10, 10), Color(1, 1, 1), 100.0));

    return scene;
}

Scene SceneLoader::random_scene() {
    Scene scene;
    scene.world = std::make_shared<HittableList>();

    auto checker = std::make_shared<CheckerTexture>(
        Color(0.2, 0.3, 0.1), Color(0.9, 0.9, 0.9));
    scene.world->add(std::make_shared<Sphere>(
        Point3(0, -1000, 0), 1000, std::make_shared<Lambertian>(checker)));

    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (int a = -11; a < 11; ++a) {
        for (int b = -11; b < 11; ++b) {
            double choose_mat = dist(gen);
            Point3 center(a + 0.9 * dist(gen), 0.2, b + 0.9 * dist(gen));

            if ((center - Point3(4, 0.2, 0)).length() > 0.9) {
                std::shared_ptr<Material> mat;
                if (choose_mat < 0.8) {
                    Color albedo = Color::random() * Color::random();
                    mat = std::make_shared<Lambertian>(albedo);
                    Vec3 vel(0, dist(gen) * 0.5, 0);
                    scene.world->add(std::make_shared<Sphere>(center, 0.2, mat, vel));
                    continue;
                } else if (choose_mat < 0.95) {
                    Color albedo = Color::random(0.5, 1.0);
                    double fuzz = dist(gen) * 0.5;
                    mat = std::make_shared<Metal>(albedo, fuzz);
                } else {
                    mat = std::make_shared<Dielectric>(1.5);
                }
                scene.world->add(std::make_shared<Sphere>(center, 0.2, mat));
            }
        }
    }

    scene.world->add(std::make_shared<Sphere>(
        Point3(0, 1, 0), 1.0, std::make_shared<Dielectric>(1.5)));
    scene.world->add(std::make_shared<Sphere>(
        Point3(-4, 1, 0), 1.0, std::make_shared<Lambertian>(Color(0.4, 0.2, 0.1))));
    scene.world->add(std::make_shared<Sphere>(
        Point3(4, 1, 0), 1.0, std::make_shared<Metal>(Color(0.7, 0.6, 0.5), 0.0)));

    scene.camera_config.look_from = Point3(13, 2, 3);
    scene.camera_config.look_at = Point3(0, 0, 0);
    scene.camera_config.vfov = 20.0;
    scene.camera_config.aperture = 0.1;
    scene.camera_config.focus_dist = 10.0;
    scene.camera_config.shutter_open = 0.0;
    scene.camera_config.shutter_close = 1.0;

    scene.render_config.width = 800;
    scene.render_config.height = 450;
    scene.render_config.samples_per_pixel = 64;
    scene.render_config.background = Color(0.7, 0.8, 1.0);

    scene.lights.push_back(Light::point_light(Point3(10, 10, 10), Color(1, 1, 1), 100.0));

    return scene;
}

} // namespace rt
