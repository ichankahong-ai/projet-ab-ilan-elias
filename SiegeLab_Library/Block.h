#pragma once

#include "GameEntity.h"
#include "raylib.h"

class Block : public GameEntity
{
public:
    virtual void configurePhysics() = 0;

    void place(const cyclone::Vector3& center);

    void draw() const override;
    bool registerPhysics(PhysicsWorld& world, EntityId id) override;

    cyclone::CollisionBox& collider() { return box_; }
    const cyclone::CollisionBox& collider() const { return box_; }

protected:
    Block();

    void applyProfile(const cyclone::Vector3& halfSize, cyclone::real mass,
        ::Color color);

private:
    cyclone::CollisionBox box_;
    ::Color color_{};
};