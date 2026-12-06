#pragma once

#include "Projectile.h"

class StandardProjectile final : public Projectile
{
public:
    StandardProjectile() { configurePhysics(); }

    explicit StandardProjectile(const ShotSettings& settings)
    {
        configurePhysics();
        fire(settings);
    }

    void configurePhysics() override { 
        applyProfile(1.0f, 0.28f, BLUE);
        setLifeTime(2.0f);
    }
};

class HeavyProjectile final : public Projectile
{
public:
    HeavyProjectile() { configurePhysics(); }

    explicit HeavyProjectile(const ShotSettings& settings)
    {
        configurePhysics();
        fire(settings);
    }

    void configurePhysics() override { 
        applyProfile(2.0f, 0.36f, DARKPURPLE);
        setLifeTime(2.0f);
    }
};