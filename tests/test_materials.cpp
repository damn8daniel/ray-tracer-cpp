#include <gtest/gtest.h>
#include "materials/material.h"
#include "core/ray.h"

using namespace rt;

TEST(MaterialTest, LambertianScatter) {
    Lambertian mat(Color(0.8, 0.2, 0.1));
    Ray ray(Point3(0, 0, 0), Vec3(0, 0, -1));

    HitRecord rec;
    rec.point = Point3(0, 0, -1);
    rec.normal = Vec3(0, 0, 1);
    rec.front_face = true;
    rec.t = 1.0;
    rec.material = std::make_shared<Lambertian>(Color(0.8, 0.2, 0.1));

    ScatterRecord srec;
    EXPECT_TRUE(mat.scatter(ray, rec, srec));
    EXPECT_FALSE(srec.is_specular);
    EXPECT_NEAR(srec.attenuation.x, 0.8, 1e-6);
}

TEST(MaterialTest, MetalScatter) {
    Metal mat(Color(0.9, 0.9, 0.9), 0.0);
    Ray ray(Point3(0, 1, 0), Vec3(1, -1, 0));

    HitRecord rec;
    rec.point = Point3(1, 0, 0);
    rec.normal = Vec3(0, 1, 0);
    rec.front_face = true;
    rec.t = 1.0;

    ScatterRecord srec;
    EXPECT_TRUE(mat.scatter(ray, rec, srec));
    EXPECT_TRUE(srec.is_specular);
    // Reflected ray should go upward
    EXPECT_GT(srec.specular_ray.direction.y, 0.0);
}

TEST(MaterialTest, DielectricScatter) {
    Dielectric mat(1.5);
    Ray ray(Point3(0, 0, 0), Vec3(0, 0, -1));

    HitRecord rec;
    rec.point = Point3(0, 0, -1);
    rec.normal = Vec3(0, 0, 1);
    rec.front_face = true;
    rec.t = 1.0;

    ScatterRecord srec;
    EXPECT_TRUE(mat.scatter(ray, rec, srec));
    EXPECT_TRUE(srec.is_specular);
    EXPECT_NEAR(srec.attenuation.x, 1.0, 1e-6);
}

TEST(MaterialTest, DiffuseLightEmission) {
    DiffuseLight mat(Color(1, 1, 1), 5.0);
    Color emitted = mat.emitted(0, 0, Point3(0, 0, 0));
    EXPECT_NEAR(emitted.x, 5.0, 1e-6);
    EXPECT_NEAR(emitted.y, 5.0, 1e-6);

    ScatterRecord srec;
    EXPECT_FALSE(mat.scatter(Ray(), HitRecord(), srec));
}

TEST(MaterialTest, MetalFuzziness) {
    Metal mat(Color(0.9, 0.9, 0.9), 1.0);
    Ray ray(Point3(0, 1, 0), Vec3(1, -1, 0));

    HitRecord rec;
    rec.point = Point3(1, 0, 0);
    rec.normal = Vec3(0, 1, 0);
    rec.front_face = true;

    // With max fuzz, direction should vary but scatter should still work
    ScatterRecord srec;
    int scattered_count = 0;
    for (int i = 0; i < 100; ++i) {
        if (mat.scatter(ray, rec, srec)) scattered_count++;
    }
    // Most should scatter, but some might be absorbed (below surface)
    EXPECT_GT(scattered_count, 0);
}
