#include "acceleration/bvh.h"
#include <numeric>

namespace rt {

BVHNode::BVHNode(std::vector<std::shared_ptr<Hittable>>& objects,
                  size_t start, size_t end) {
    size_t object_span = end - start;

    if (object_span == 1) {
        left_ = right_ = objects[start];
        box_ = objects[start]->bounding_box();
        return;
    }

    if (object_span == 2) {
        left_ = objects[start];
        right_ = objects[start + 1];
        box_ = AABB::surrounding_box(left_->bounding_box(), right_->bounding_box());
        return;
    }

    // Compute overall bounds and centroid bounds
    AABB bounds;
    AABB centroid_bounds;
    for (size_t i = start; i < end; ++i) {
        AABB obj_box = objects[i]->bounding_box();
        bounds.expand(obj_box);
        centroid_bounds.expand(obj_box.centroid());
    }

    // Find best split axis and position using SAH
    int best_axis = -1;
    double best_cost = std::numeric_limits<double>::infinity();
    [[maybe_unused]] size_t best_split = start;

    for (int axis = 0; axis < 3; ++axis) {
        // Skip if centroid bounds are degenerate along this axis
        if (centroid_bounds.max_point[axis] - centroid_bounds.min_point[axis] < 1e-8)
            continue;

        // Bucket sort
        Bucket buckets[num_buckets];
        double centroid_min = centroid_bounds.min_point[axis];
        double centroid_max = centroid_bounds.max_point[axis];
        double inv_range = num_buckets / (centroid_max - centroid_min);

        for (size_t i = start; i < end; ++i) {
            AABB obj_box = objects[i]->bounding_box();
            int b = static_cast<int>((obj_box.centroid()[axis] - centroid_min) * inv_range);
            b = std::clamp(b, 0, num_buckets - 1);
            buckets[b].count++;
            buckets[b].bounds.expand(obj_box);
        }

        // Evaluate SAH for each split
        // Sweep from left
        std::array<double, num_buckets - 1> cost;
        AABB left_box;
        int left_count = 0;
        for (int i = 0; i < num_buckets - 1; ++i) {
            left_box.expand(buckets[i].bounds);
            left_count += buckets[i].count;
            double left_sa = left_box.surface_area();

            AABB right_box;
            int right_count = 0;
            for (int j = i + 1; j < num_buckets; ++j) {
                right_box.expand(buckets[j].bounds);
                right_count += buckets[j].count;
            }
            double right_sa = right_box.surface_area();

            double total_sa = bounds.surface_area();
            if (total_sa < 1e-8) continue;

            cost[i] = traversal_cost +
                       intersect_cost * (left_count * left_sa + right_count * right_sa) / total_sa;

            if (cost[i] < best_cost) {
                best_cost = cost[i];
                best_axis = axis;
                best_split = start; // will recompute
            }
        }
    }

    // Fallback: split along longest axis at midpoint
    if (best_axis == -1) {
        best_axis = bounds.longest_axis();
    }

    // Partition objects based on best axis using SAH bucket
    double centroid_min = centroid_bounds.min_point[best_axis];
    double centroid_max = centroid_bounds.max_point[best_axis];

    if (centroid_max - centroid_min < 1e-8) {
        // All centroids same, split in half
        size_t mid = start + object_span / 2;
        left_ = std::make_shared<BVHNode>(objects, start, mid);
        right_ = std::make_shared<BVHNode>(objects, mid, end);
        box_ = bounds;
        return;
    }

    // Re-evaluate to find best bucket split
    Bucket buckets[num_buckets];
    double inv_range = num_buckets / (centroid_max - centroid_min);

    for (size_t i = start; i < end; ++i) {
        AABB obj_box = objects[i]->bounding_box();
        int b = static_cast<int>((obj_box.centroid()[best_axis] - centroid_min) * inv_range);
        b = std::clamp(b, 0, num_buckets - 1);
        buckets[b].count++;
        buckets[b].bounds.expand(obj_box);
    }

    double min_cost = std::numeric_limits<double>::infinity();
    int min_cost_split_bucket = 0;
    for (int i = 0; i < num_buckets - 1; ++i) {
        AABB lb;
        int lc = 0;
        for (int j = 0; j <= i; ++j) { lb.expand(buckets[j].bounds); lc += buckets[j].count; }
        AABB rb;
        int rc = 0;
        for (int j = i + 1; j < num_buckets; ++j) { rb.expand(buckets[j].bounds); rc += buckets[j].count; }

        double sa = bounds.surface_area();
        if (sa < 1e-8) continue;
        double c = traversal_cost + intersect_cost * (lc * lb.surface_area() + rc * rb.surface_area()) / sa;
        if (c < min_cost) { min_cost = c; min_cost_split_bucket = i; }
    }

    // Partition
    auto mid_iter = std::partition(
        objects.begin() + static_cast<long>(start),
        objects.begin() + static_cast<long>(end),
        [&](const std::shared_ptr<Hittable>& obj) {
            AABB obj_box = obj->bounding_box();
            int b = static_cast<int>((obj_box.centroid()[best_axis] - centroid_min) * inv_range);
            b = std::clamp(b, 0, num_buckets - 1);
            return b <= min_cost_split_bucket;
        });

    size_t mid = static_cast<size_t>(mid_iter - objects.begin());
    if (mid == start || mid == end) {
        mid = start + object_span / 2;
    }

    left_ = std::make_shared<BVHNode>(objects, start, mid);
    right_ = std::make_shared<BVHNode>(objects, mid, end);
    box_ = AABB::surrounding_box(left_->bounding_box(), right_->bounding_box());
}

bool BVHNode::hit(const Ray& ray, double t_min, double t_max, HitRecord& rec) const {
    if (!box_.hit(ray, t_min, t_max)) return false;

    bool hit_left = left_->hit(ray, t_min, t_max, rec);
    bool hit_right = right_->hit(ray, t_min, hit_left ? rec.t : t_max, rec);

    return hit_left || hit_right;
}

} // namespace rt
