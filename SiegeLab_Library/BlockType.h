#pragma once

#include "Block.h"

class PillarBlock final : public Block
{
public:
    PillarBlock()
    {
        configurePhysics();
        place(cyclone::Vector3(0, 1.5, 0));
    }

    explicit PillarBlock(const cyclone::Vector3& center)
    {
        configurePhysics();
        place(center);
    }

    void configurePhysics() override
    {
        applyProfile(cyclone::Vector3(0.5, 1.5, 0.5), 3, BROWN);
    }
};

class CubeBlock final : public Block
{
public:
    CubeBlock()
    {
        configurePhysics();
        place(cyclone::Vector3(0, 3.5, 0));
    }

    explicit CubeBlock(const cyclone::Vector3& center)
    {
        configurePhysics();
        place(center);
    }

    void configurePhysics() override
    {
        applyProfile(cyclone::Vector3(0.5, 0.5, 0.5), 1.5, ORANGE);
    }
};

class CageBlock final : public Block
{
public:
    static constexpr float kBreakSpeed = 3.0f;  

    CageBlock()
    {
        configurePhysics();
        place(cyclone::Vector3(3.6, 0.65, 0));
    }

    explicit CageBlock(const cyclone::Vector3& center)
    {
        configurePhysics();
        place(center);
    }

    void configurePhysics() override
    {
        applyProfile(cyclone::Vector3(0.35, 0.65, 0.5), 1, GRAY);
        body().setInverseMass(0);
        body().setInverseInertiaTensor(cyclone::Matrix3());  
        body().setCanSleep(false);
        body().calculateDerivedData();
    }

    float breakSpeed() const { return kBreakSpeed; }
};
