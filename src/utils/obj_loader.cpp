#include "utils/obj_loader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

namespace rt {

OBJLoader::Mesh OBJLoader::load(const std::string& filename,
                                  std::shared_ptr<Material> material,
                                  double scale, const Vec3& offset) {
    Mesh mesh;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "OBJLoader: Could not open file: " << filename << std::endl;
        return mesh;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") {
            double x, y, z;
            iss >> x >> y >> z;
            mesh.vertices.emplace_back(x * scale + offset.x,
                                        y * scale + offset.y,
                                        z * scale + offset.z);
        } else if (prefix == "vn") {
            double nx, ny, nz;
            iss >> nx >> ny >> nz;
            mesh.normals.emplace_back(nx, ny, nz);
        } else if (prefix == "vt") {
            double u, v;
            iss >> u >> v;
            mesh.texcoords.push_back({u, v});
        } else if (prefix == "f") {
            // Parse face - supports v, v/vt, v/vt/vn, v//vn
            struct FaceVertex {
                int v = -1, vt = -1, vn = -1;
            };
            std::vector<FaceVertex> face_verts;

            std::string token;
            while (iss >> token) {
                FaceVertex fv;
                // Replace '/' with spaces for parsing
                std::replace(token.begin(), token.end(), '/', ' ');
                std::istringstream tss(token);

                tss >> fv.v;
                fv.v--; // OBJ is 1-indexed

                if (tss.peek() != EOF) {
                    if (tss >> fv.vt) fv.vt--;
                }
                if (tss.peek() != EOF) {
                    if (tss >> fv.vn) fv.vn--;
                }
                face_verts.push_back(fv);
            }

            // Triangulate (fan triangulation for convex polygons)
            for (size_t i = 1; i + 1 < face_verts.size(); ++i) {
                const auto& fv0 = face_verts[0];
                const auto& fv1 = face_verts[i];
                const auto& fv2 = face_verts[i + 1];

                bool has_normals = fv0.vn >= 0 && fv1.vn >= 0 && fv2.vn >= 0 &&
                                   fv0.vn < static_cast<int>(mesh.normals.size()) &&
                                   fv1.vn < static_cast<int>(mesh.normals.size()) &&
                                   fv2.vn < static_cast<int>(mesh.normals.size());

                std::shared_ptr<Triangle> tri;
                if (has_normals) {
                    tri = std::make_shared<Triangle>(
                        mesh.vertices[fv0.v], mesh.vertices[fv1.v], mesh.vertices[fv2.v],
                        mesh.normals[fv0.vn], mesh.normals[fv1.vn], mesh.normals[fv2.vn],
                        material);
                } else {
                    tri = std::make_shared<Triangle>(
                        mesh.vertices[fv0.v], mesh.vertices[fv1.v], mesh.vertices[fv2.v],
                        material);
                }

                // Set UVs if available
                bool has_uvs = fv0.vt >= 0 && fv1.vt >= 0 && fv2.vt >= 0 &&
                               fv0.vt < static_cast<int>(mesh.texcoords.size()) &&
                               fv1.vt < static_cast<int>(mesh.texcoords.size()) &&
                               fv2.vt < static_cast<int>(mesh.texcoords.size());
                if (has_uvs) {
                    tri->set_uvs(
                        mesh.texcoords[fv0.vt][0], mesh.texcoords[fv0.vt][1],
                        mesh.texcoords[fv1.vt][0], mesh.texcoords[fv1.vt][1],
                        mesh.texcoords[fv2.vt][0], mesh.texcoords[fv2.vt][1]);
                }

                mesh.triangles.push_back(tri);
            }
        }
    }

    std::cout << "OBJLoader: Loaded " << mesh.vertices.size() << " vertices, "
              << mesh.triangles.size() << " triangles from " << filename << std::endl;
    return mesh;
}

std::shared_ptr<HittableList> OBJLoader::load_as_hittable(
    const std::string& filename, std::shared_ptr<Material> material,
    double scale, const Vec3& offset) {

    auto mesh = load(filename, material, scale, offset);
    auto list = std::make_shared<HittableList>();
    for (auto& tri : mesh.triangles) {
        list->add(tri);
    }
    return list;
}

} // namespace rt
