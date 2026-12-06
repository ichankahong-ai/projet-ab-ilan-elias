#pragma once

#include "../Cyclone/include/cyclone/body.h"
#include "../Cyclone/include/cyclone/collide_fine.h"
#include "../Cyclone/include/cyclone/contacts.h"
#include "../Cyclone/include/cyclone/core.h"
#include "ObjectPool.h"
#include "raylib.h"

class PhysicsWorld;


class GameEntity
{
public:
    GameEntity()
    {
        body_.setMass(1);
        body_.setDamping(1, 1);
        body_.setAwake(true);
        body_.setCanSleep(false);
        body_.calculateDerivedData();
    }

    GameEntity(const GameEntity&) = delete;
    GameEntity& operator=(const GameEntity&) = delete;
    virtual ~GameEntity() = default;

    virtual void draw() const = 0;
    virtual bool registerPhysics(PhysicsWorld& world, EntityId id) = 0;

    cyclone::RigidBody& body() { return body_; }
    const cyclone::RigidBody& body() const { return body_; }

    void setLifeTime(float lt) { lifetime_ = lt; }
    void age(float dt) { age_ += dt; }
    bool expired() const { return lifetime_ > 0.0f && age_ >= lifetime_; }

private:
    cyclone::RigidBody body_{};
    float age_ = 0.0f;
    float lifetime_ = 0.0f;
};