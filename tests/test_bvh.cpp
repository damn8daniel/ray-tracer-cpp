#include <gtest/gtest.h>
#include "acceleration/bvh.h"
#include "geometry/sphere.h"
#include "materials/material.h"
#include <random>

using namespace rt;

TEST(BVHTest, BuildAndHit) {
    auto mat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
    HittableList list;
    list.add(std::make_shared<Sphere>(Point3(0, 0, -2), 1.0, mat));
    list.add(std::make_shared<Sphere>(Point3(3, 0, -2), 1.0, mat));
    list.add(std::make_shared<Sphere>(Point3(-3, 0, -2), 1.0, mat));

    BVHNode bvh(list);

    // Hit center sphere
    Ray ray(Point3(0, 0, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_TRUE(bvh.hit(ray, 0.001, 1000, rec));
    EXPECT_NEAR(rec.t, 1.0, 1e-6);
}

TEST(BVHTest, MissAll) {
    auto mat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
    HittableList list;
    list.add(std::make_shared<Sphere>(Point3(0, 0, -5), 1.0, mat));
    list.add(std::make_shared<Sphere>(Point3(3, 0, -5), 1.0, mat));

    BVHNode bvh(list);

    Ray ray(Point3(0, 100, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_FALSE(bvh.hit(ray, 0.001, 1000, rec));
}

TEST(BVHTest, ManyObjects) {
    auto mat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
    HittableList list;
    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(-10.0, 10.0);

    for (int i = 0; i < 100; ++i) {
        Point3 center(dist(gen), dist(gen), dist(gen));
        list.add(std::make_shared<Sphere>(center, 0.3, mat));
    }

    // Should build without crashing
    BVHNode bvh(list);
    AABB box = bvh.bounding_box();
    EXPECT_GT(box.surface_area(), 0.0);
}

TEST(BVHTest, SingleObject) {
    auto mat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
    HittableList list;
    list.add(std::make_shared<Sphere>(Point3(0, 0, -3), 1.0, mat));

    BVHNode bvh(list);
    Ray ray(Point3(0, 0, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_TRUE(bvh.hit(ray, 0.001, 1000, rec));
}

TEST(BVHTest, TwoObjects) {
    auto mat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
    HittableList list;
    list.add(std::make_shared<Sphere>(Point3(-2, 0, -3), 1.0, mat));
    list.add(std::make_shared<Sphere>(Point3(2, 0, -3), 1.0, mat));

    BVHNode bvh(list);

    // Hit left sphere
    Ray ray(Point3(-2, 0, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_TRUE(bvh.hit(ray, 0.001, 1000, rec));
    EXPECT_NEAR(rec.point.x, -2.0, 0.1);
}
