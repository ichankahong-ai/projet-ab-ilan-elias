#pragma once

#include "ObjectPool.h"
#include "cyclone/core.h"

enum class CollisionEventType { Enter, Exit };

struct ContactSnapshot
{
    EntityId a;
    EntityId b;
    cyclone::Vector3 point;
    cyclone::Vector3 normal;
    cyclone::real closingSpeed = 0;
};

struct CollisionEvent
{
    CollisionEventType type = CollisionEventType::Enter;
    EntityId a;
    EntityId b;    
    cyclone::Vector3 point;
    cyclone::Vector3 normal;
    cyclone::real closingSpeed = 0;  

    bool involves(EntityId id) const
    {
        return !id.IsNull() && (a == id || b == id);
    }
    bool involvesGround() const { return b.IsNull(); }
};

class ICollisionListener
{
public:
    virtual ~ICollisionListener() = default;
    virtual void onCollision(const CollisionEvent& event) = 0;
};
