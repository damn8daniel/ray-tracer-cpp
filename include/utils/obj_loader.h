#pragma once

#include "core/hittable.h"
#include "geometry/triangle.h"
#include <string>
#include <vector>
#include <memory>

namespace rt {

class OBJLoader {
public:
    struct Mesh {
        std::vector<Point3> vertices;
        std::vector<Vec3> normals;
        std::vector<std::array<double, 2>> texcoords;
        std::vector<std::shared_ptr<Triangle>> triangles;
    };

    // Load an OBJ file and return triangle mesh
    static Mesh load(const std::string& filename, std::shared_ptr<Material> material,
                     double scale = 1.0, const Vec3& offset = Vec3(0, 0, 0));

    // Convert loaded mesh to HittableList
    static std::shared_ptr<HittableList> load_as_hittable(
        const std::string& filename, std::shared_ptr<Material> material,
        double scale = 1.0, const Vec3& offset = Vec3(0, 0, 0));
};

} // namespace rt
