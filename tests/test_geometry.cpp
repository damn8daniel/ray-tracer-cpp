#include <gtest/gtest.h>
#include "core/ray.h"
#include "geometry/sphere.h"
#include "geometry/plane.h"
#include "geometry/triangle.h"
#include "materials/material.h"

using namespace rt;

class GeometryTest : public ::testing::Test {
protected:
    std::shared_ptr<Material> mat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
};

// ── Sphere Tests ────────────────────────────────────────────────────

TEST_F(GeometryTest, SphereHitFront) {
    Sphere sphere(Point3(0, 0, -2), 1.0, mat);
    Ray ray(Point3(0, 0, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_TRUE(sphere.hit(ray, 0.001, 1000, rec));
    EXPECT_NEAR(rec.t, 1.0, 1e-6);
    EXPECT_TRUE(rec.front_face);
}

TEST_F(GeometryTest, SphereMiss) {
    Sphere sphere(Point3(0, 0, -2), 1.0, mat);
    Ray ray(Point3(0, 10, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_FALSE(sphere.hit(ray, 0.001, 1000, rec));
}

TEST_F(GeometryTest, SphereInside) {
    Sphere sphere(Point3(0, 0, 0), 10.0, mat);
    Ray ray(Point3(0, 0, 0), Vec3(0, 0, -1));
    HitRecord rec;
    EXPECT_TRUE(sphere.hit(ray, 0.001, 1000, rec));
    EXPECT_FALSE(rec.front_face); // inside the sphere
}

TEST_F(GeometryTest, SphereBoundingBox) {
    Sphere sphere(Point3(1, 2, 3), 0.5, mat);
    AABB box = sphere.bounding_box();
    EXPECT_NEAR(box.min_point.x, 0.5, 1e-6);
    EXPECT_NEAR(box.max_point.x, 1.5, 1e-6);
}

// ── Plane Tests ─────────────────────────────────────────────────────

TEST_F(GeometryTest, PlaneHit) {
    Plane plane(Point3(0, 0, 0), Vec3(0, 1, 0), mat);
    Ray ray(Point3(0, 5, 0), Vec3(0, -1, 0));
    HitRecord rec;
    EXPECT_TRUE(plane.hit(ray, 0.001, 1000, rec));
    EXPECT_NEAR(rec.t, 5.0, 1e-6);
}

TEST_F(GeometryTest, PlaneParallelMiss) {
    Plane plane(Point3(0, 0, 0), Vec3(0, 1, 0), mat);
    Ray ray(Point3(0, 5, 0), Vec3(1, 0, 0)); // parallel to plane
    HitRecord rec;
    EXPECT_FALSE(plane.hit(ray, 0.001, 1000, rec));
}

// ── Triangle Tests ──────────────────────────────────────────────────

TEST_F(GeometryTest, TriangleHit) {
    Triangle tri(
        Point3(-1, 0, 0), Point3(1, 0, 0), Point3(0, 2, 0), mat);
    Ray ray(Point3(0, 0.5, -1), Vec3(0, 0, 1));
    HitRecord rec;
    EXPECT_TRUE(tri.hit(ray, 0.001, 1000, rec));
    EXPECT_NEAR(rec.t, 1.0, 1e-6);
}

TEST_F(GeometryTest, TriangleMiss) {
    Triangle tri(
        Point3(-1, 0, 0), Point3(1, 0, 0), Point3(0, 2, 0), mat);
    Ray ray(Point3(5, 5, -1), Vec3(0, 0, 1)); // outside triangle
    HitRecord rec;
    EXPECT_FALSE(tri.hit(ray, 0.001, 1000, rec));
}

TEST_F(GeometryTest, TriangleBoundingBox) {
    Triangle tri(
        Point3(-1, 0, -1), Point3(1, 0, 1), Point3(0, 2, 0), mat);
    AABB box = tri.bounding_box();
    EXPECT_LE(box.min_point.x, -1.0);
    EXPECT_GE(box.max_point.x, 1.0);
    EXPECT_GE(box.max_point.y, 2.0);
}
