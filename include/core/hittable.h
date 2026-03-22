#pragma once

#include "core/ray.h"
#include "core/hit_record.h"
#include "core/aabb.h"
#include <memory>
#include <vector>

namespace rt {

class Hittable {
public:
    virtual ~Hittable() = default;

    [[nodiscard]] virtual bool hit(const Ray& ray, double t_min, double t_max,
                                    HitRecord& rec) const = 0;

    [[nodiscard]] virtual AABB bounding_box() const = 0;

    [[nodiscard]] virtual double pdf_value(const Point3& /*origin*/,
                                            const Vec3& /*direction*/) const {
        return 0.0;
    }

    [[nodiscard]] virtual Vec3 random_direction(const Point3& /*origin*/) const {
        return {1, 0, 0};
    }
};

class HittableList : public Hittable {
public:
    std::vector<std::shared_ptr<Hittable>> objects;

    HittableList() = default;
    explicit HittableList(std::shared_ptr<Hittable> object) {
        add(std::move(object));
    }

    void add(std::shared_ptr<Hittable> object) {
        objects.push_back(std::move(object));
    }

    void clear() { objects.clear(); }

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max,
                            HitRecord& rec) const override {
        HitRecord temp_rec;
        bool hit_anything = false;
        double closest = t_max;

        for (const auto& object : objects) {
            if (object->hit(ray, t_min, closest, temp_rec)) {
                hit_anything = true;
                closest = temp_rec.t;
                rec = temp_rec;
            }
        }
        return hit_anything;
    }

    [[nodiscard]] AABB bounding_box() const override {
        if (objects.empty()) return {};

        AABB output_box;
        for (const auto& object : objects) {
            output_box = AABB::surrounding_box(output_box, object->bounding_box());
        }
        return output_box;
    }
};

} // namespace rt
