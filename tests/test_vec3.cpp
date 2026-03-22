#include <gtest/gtest.h>
#include "core/vec3.h"
#include <cmath>

using namespace rt;

TEST(Vec3Test, DefaultConstructor) {
    Vec3 v;
    EXPECT_DOUBLE_EQ(v.x, 0.0);
    EXPECT_DOUBLE_EQ(v.y, 0.0);
    EXPECT_DOUBLE_EQ(v.z, 0.0);
}

TEST(Vec3Test, ParameterizedConstructor) {
    Vec3 v(1.0, 2.0, 3.0);
    EXPECT_DOUBLE_EQ(v.x, 1.0);
    EXPECT_DOUBLE_EQ(v.y, 2.0);
    EXPECT_DOUBLE_EQ(v.z, 3.0);
}

TEST(Vec3Test, Addition) {
    Vec3 a(1, 2, 3);
    Vec3 b(4, 5, 6);
    Vec3 c = a + b;
    EXPECT_DOUBLE_EQ(c.x, 5.0);
    EXPECT_DOUBLE_EQ(c.y, 7.0);
    EXPECT_DOUBLE_EQ(c.z, 9.0);
}

TEST(Vec3Test, Subtraction) {
    Vec3 a(5, 7, 9);
    Vec3 b(1, 2, 3);
    Vec3 c = a - b;
    EXPECT_DOUBLE_EQ(c.x, 4.0);
    EXPECT_DOUBLE_EQ(c.y, 5.0);
    EXPECT_DOUBLE_EQ(c.z, 6.0);
}

TEST(Vec3Test, ScalarMultiplication) {
    Vec3 v(1, 2, 3);
    Vec3 r = 2.0 * v;
    EXPECT_DOUBLE_EQ(r.x, 2.0);
    EXPECT_DOUBLE_EQ(r.y, 4.0);
    EXPECT_DOUBLE_EQ(r.z, 6.0);
}

TEST(Vec3Test, DotProduct) {
    Vec3 a(1, 2, 3);
    Vec3 b(4, 5, 6);
    EXPECT_DOUBLE_EQ(dot(a, b), 32.0);
}

TEST(Vec3Test, CrossProduct) {
    Vec3 a(1, 0, 0);
    Vec3 b(0, 1, 0);
    Vec3 c = cross(a, b);
    EXPECT_DOUBLE_EQ(c.x, 0.0);
    EXPECT_DOUBLE_EQ(c.y, 0.0);
    EXPECT_DOUBLE_EQ(c.z, 1.0);
}

TEST(Vec3Test, Length) {
    Vec3 v(3, 4, 0);
    EXPECT_DOUBLE_EQ(v.length(), 5.0);
    EXPECT_DOUBLE_EQ(v.length_squared(), 25.0);
}

TEST(Vec3Test, Normalize) {
    Vec3 v(3, 0, 0);
    Vec3 n = normalize(v);
    EXPECT_NEAR(n.length(), 1.0, 1e-10);
    EXPECT_DOUBLE_EQ(n.x, 1.0);
}

TEST(Vec3Test, Reflect) {
    Vec3 v(1, -1, 0);
    Vec3 n(0, 1, 0);
    Vec3 r = reflect(v, n);
    EXPECT_NEAR(r.x, 1.0, 1e-10);
    EXPECT_NEAR(r.y, 1.0, 1e-10);
}

TEST(Vec3Test, Negation) {
    Vec3 v(1, -2, 3);
    Vec3 neg = -v;
    EXPECT_DOUBLE_EQ(neg.x, -1.0);
    EXPECT_DOUBLE_EQ(neg.y, 2.0);
    EXPECT_DOUBLE_EQ(neg.z, -3.0);
}

TEST(Vec3Test, NearZero) {
    Vec3 v(1e-9, 1e-9, 1e-9);
    EXPECT_TRUE(v.near_zero());
    Vec3 v2(0.1, 0, 0);
    EXPECT_FALSE(v2.near_zero());
}

TEST(Vec3Test, RandomInUnitSphere) {
    for (int i = 0; i < 100; ++i) {
        Vec3 v = Vec3::random_in_unit_sphere();
        EXPECT_LT(v.length_squared(), 1.0);
    }
}

TEST(Vec3Test, RandomUnitVector) {
    for (int i = 0; i < 100; ++i) {
        Vec3 v = Vec3::random_unit_vector();
        EXPECT_NEAR(v.length(), 1.0, 1e-10);
    }
}

TEST(Vec3Test, Indexing) {
    Vec3 v(1, 2, 3);
    EXPECT_DOUBLE_EQ(v[0], 1.0);
    EXPECT_DOUBLE_EQ(v[1], 2.0);
    EXPECT_DOUBLE_EQ(v[2], 3.0);
}
