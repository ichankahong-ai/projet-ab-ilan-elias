#pragma once

#include "RaylibConvert.h"

#include "GameEntity.h"
#include "Launcher.h"
class Projectile : public GameEntity
{
public:
    virtual void configurePhysics() = 0;

    void fire(const ShotSettings& settings);

    void draw() const override;
    bool registerPhysics(PhysicsWorld& world, EntityId id) override;

    cyclone::CollisionSphere& collider() { return sphere_; }
    const cyclone::CollisionSphere& collider() const { return sphere_; }

    ProjectileKind kind() const { return kind_; }
    void setKind(ProjectileKind kind) { kind_ = kind; }

protected:
    Projectile();

    void applyProfile(cyclone::real mass, cyclone::real radius, ::Color color);

private:
    cyclone::CollisionSphere sphere_;
    ::Color color_{};
    ProjectileKind kind_{ ProjectileKind::None };
};