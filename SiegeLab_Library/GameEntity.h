#pragma once

#include "../Cyclone/include/cyclone/body.h"
#include "../Cyclone/include/cyclone/collide_fine.h"
#include "../Cyclone/include/cyclone/contacts.h"
#include "../Cyclone/include/cyclone/core.h"
#include "raylib.h"

class Physics;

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

    cyclone::RigidBody& body() { return body_; }
    const cyclone::RigidBody& body() const { return body_; }

private:
    cyclone::RigidBody body_{};        
};