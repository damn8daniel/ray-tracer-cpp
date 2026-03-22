#include <gtest/gtest.h>
#include "core/aabb.h"

using namespace rt;

TEST(AABBTest, HitBasic) {
    AABB box(Point3(-1, -1, -1), Point3(1, 1, 1));
    Ray ray(Point3(0, 0, -5), Vec3(0, 0, 1));
    EXPECT_TRUE(box.hit(ray, 0.001, 1000));
}

TEST(AABBTest, Miss) {
    AABB box(Point3(-1, -1, -1), Point3(1, 1, 1));
    Ray ray(Point3(5, 5, -5), Vec3(0, 0, 1));
    EXPECT_FALSE(box.hit(ray, 0.001, 1000));
}

TEST(AABBTest, SurroundingBox) {
    AABB a(Point3(0, 0, 0), Point3(1, 1, 1));
    AABB b(Point3(-1, -1, -1), Point3(0.5, 0.5, 0.5));
    AABB c = AABB::surrounding_box(a, b);
    EXPECT_DOUBLE_EQ(c.min_point.x, -1.0);
    EXPECT_DOUBLE_EQ(c.max_point.x, 1.0);
}

TEST(AABBTest, SurfaceArea) {
    AABB box(Point3(0, 0, 0), Point3(2, 3, 4));
    // SA = 2*(2*3 + 3*4 + 4*2) = 2*(6 + 12 + 8) = 52
    EXPECT_DOUBLE_EQ(box.surface_area(), 52.0);
}

TEST(AABBTest, LongestAxis) {
    AABB box(Point3(0, 0, 0), Point3(1, 5, 3));
    EXPECT_EQ(box.longest_axis(), 1); // y-axis
}

TEST(AABBTest, Expand) {
    AABB box(Point3(0, 0, 0), Point3(1, 1, 1));
    box.expand(Point3(5, -2, 3));
    EXPECT_DOUBLE_EQ(box.max_point.x, 5.0);
    EXPECT_DOUBLE_EQ(box.min_point.y, -2.0);
}

TEST(AABBTest, Padded) {
    AABB box(Point3(0, 0, 0), Point3(0, 5, 5)); // degenerate in x
    AABB padded = box.padded();
    EXPECT_GT(padded.max_point.x - padded.min_point.x, 0.0);
}

TEST(AABBTest, Centroid) {
    AABB box(Point3(-2, -4, -6), Point3(2, 4, 6));
    Point3 c = box.centroid();
    EXPECT_DOUBLE_EQ(c.x, 0.0);
    EXPECT_DOUBLE_EQ(c.y, 0.0);
    EXPECT_DOUBLE_EQ(c.z, 0.0);
}
