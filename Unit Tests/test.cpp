#include <gtest/gtest.h>
#include "../Cyclone/include/cyclone/core.h"


#include "raylib.h"
#include "Launcher.h"

float length(const Vector3& v)
{
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
// L01
TEST(Launcher, ZeroAzimuthHasNoZComponent)
{
    Launcher l;
    l.setAzimuthDeg(0.0f);
    l.setElevationDeg(30.0f);

    const Vector3 d = l.direction();

    EXPECT_NEAR(d.x, 0.8660f, 0.0001);
    EXPECT_NEAR(d.y, 0.5000f, 0.0001);
    EXPECT_NEAR(d.z, 0.0000f, 0.0001);
}

// L02
TEST(Launcher, DirectionIsNormalized)
{
    Launcher l;
    
    l.setAzimuthDeg(30.0f);
    l.setElevationDeg(30.0f);
    const Vector3 d1 = l.direction();
    EXPECT_NEAR(d1.x, 0.7500f, 0.0001);
    EXPECT_NEAR(d1.y, 0.5000f, 0.0001);
    EXPECT_NEAR(d1.z, 0.4330f, 0.0001);
    EXPECT_NEAR(length(d1), 1.0f, 0.0001);

    l.setAzimuthDeg(-30.0f);
    l.setElevationDeg(45.0f);
    const Vector3 d2 = l.direction();
    EXPECT_NEAR(d2.x, 0.6124f, 0.0001 );
    EXPECT_NEAR(d2.y, 0.7071f, 0.0001 );
    EXPECT_NEAR(d2.z, -0.3536f, 0.0001 );
    EXPECT_NEAR(length(d2), 1.0f, 0.0001);
}

// L03
TEST(Launcher, ParametersAreClamped)
{
    Launcher l;

    l.setAzimuthDeg(45.0f);
    l.setElevationDeg(-10.0f);
    l.setSpeed(30.0f);
    EXPECT_FLOAT_EQ(l.azimuthDeg(), 30.0f);
    EXPECT_FLOAT_EQ(l.elevationDeg(), 5.0f);
    EXPECT_FLOAT_EQ(l.speed(), 22.0f);

    l.setAzimuthDeg(-45.0f);
    l.setElevationDeg(90.0f);
    l.setSpeed(1.0f);
    EXPECT_FLOAT_EQ(l.azimuthDeg(), -30.0f);
    EXPECT_FLOAT_EQ(l.elevationDeg(), 55.0f);
    EXPECT_FLOAT_EQ(l.speed(), 8.0f);
}

// L04
TEST(Launcher, AimIndependentFromCamera)
{
    Launcher l;
    l.setAzimuthDeg(20.0f);
    l.setElevationDeg(30.0f);

    const Vector3 before = l.direction();
    const Vector3 after = l.direction();

    EXPECT_NEAR(before.x, 0.8138f, 0.0001);
    EXPECT_NEAR(before.y, 0.5000f, 0.0001);
    EXPECT_NEAR(before.z, 0.2962f, 0.0001);
    EXPECT_NEAR(after.x, before.x, 0.0001);
    EXPECT_NEAR(after.y, before.y, 0.0001);
    EXPECT_NEAR(after.z, before.z, 0.0001);
}