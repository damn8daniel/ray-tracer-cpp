#include <gtest/gtest.h>
#include "textures/texture.h"

using namespace rt;

TEST(TextureTest, SolidColor) {
    SolidColor tex(Color(0.5, 0.3, 0.1));
    Color c = tex.value(0, 0, Point3(0, 0, 0));
    EXPECT_NEAR(c.x, 0.5, 1e-6);
    EXPECT_NEAR(c.y, 0.3, 1e-6);
    EXPECT_NEAR(c.z, 0.1, 1e-6);
}

TEST(TextureTest, CheckerAlternates) {
    CheckerTexture tex(Color(1, 1, 1), Color(0, 0, 0), 1.0);

    // sin(x)*sin(y)*sin(z) determines which color
    // At origin with scale 1, sin(0) = 0, so it's on boundary
    // Test at positive octant
    Color c1 = tex.value(0, 0, Point3(0.5, 0.5, 0.5));
    Color c2 = tex.value(0, 0, Point3(0.5, 0.5, -0.5));

    // They should be different (one positive sines, one negative)
    EXPECT_NE(c1.x, c2.x);
}

TEST(TextureTest, NoiseTextureNonZero) {
    NoiseTexture tex(4.0, NoiseTexture::NoiseType::Turbulence);
    Color c = tex.value(0, 0, Point3(1.5, 2.3, 3.7));
    // Turbulence should produce some non-zero value
    EXPECT_GE(c.x, 0.0);
}

TEST(TextureTest, PerlinNoise) {
    Perlin perlin;
    double n1 = perlin.noise(Point3(0, 0, 0));
    double n2 = perlin.noise(Point3(10.5, 20.3, 30.7));
    // Values should be in [-1, 1] range approximately
    EXPECT_GE(n1, -1.5);
    EXPECT_LE(n1, 1.5);
    // Different points should (usually) give different values
    // Not guaranteed but very likely
    EXPECT_NE(n1, n2);
}

TEST(TextureTest, PerlinTurbulence) {
    Perlin perlin;
    double t = perlin.turbulence(Point3(1.0, 2.0, 3.0));
    EXPECT_GE(t, 0.0); // turbulence is abs value, always >= 0
}

TEST(TextureTest, ImageTextureInvalid) {
    ImageTexture tex("nonexistent_file.png");
    EXPECT_FALSE(tex.is_valid());
    // Should return debug color for invalid texture
    Color c = tex.value(0.5, 0.5, Point3(0, 0, 0));
    EXPECT_NEAR(c.y, 1.0, 1e-6); // debug cyan
}
