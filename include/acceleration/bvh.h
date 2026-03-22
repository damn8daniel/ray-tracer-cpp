#pragma once

#include "core/hittable.h"
#include <vector>
#include <algorithm>

namespace rt {

class BVHNode : public Hittable {
public:
    // Build BVH from a list of objects using SAH
    BVHNode(std::vector<std::shared_ptr<Hittable>>& objects,
            size_t start, size_t end);

    explicit BVHNode(HittableList& list)
        : BVHNode(list.objects, 0, list.objects.size()) {}

    [[nodiscard]] bool hit(const Ray& ray, double t_min, double t_max,
                            HitRecord& rec) const override;

    [[nodiscard]] AABB bounding_box() const override { return box_; }

private:
    std::shared_ptr<Hittable> left_;
    std::shared_ptr<Hittable> right_;
    AABB box_;

    // SAH cost constants
    static constexpr double traversal_cost = 1.0;
    static constexpr double intersect_cost = 1.0;
    static constexpr int num_buckets = 12;

    struct Bucket {
        int count = 0;
        AABB bounds;
    };

    static double evaluate_sah(const std::vector<std::shared_ptr<Hittable>>& objects,
                                size_t start, size_t end, int axis,
                                const AABB& centroid_bounds, const AABB& bounds);
};

} // namespace rt
