#pragma once

#include <vector>

#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "cyclone/contacts.h"
#include "ObjectPool.h"

enum class ShapeKind { Sphere, Box };

struct PhysicsRegistration
{
    EntityId id;
    cyclone::RigidBody* bodyPtr = nullptr;
    cyclone::CollisionPrimitive* colliderPtr = nullptr;
    ShapeKind kind = ShapeKind::Sphere;
};

struct PhysicsSettings
{
    int maxContacts = 256;
    int velocityIterations = 100;
    int positionIterations = 100;
    cyclone::real friction = static_cast<cyclone::real>(0.5);
    cyclone::real restitution = 0;
};

struct StepReport
{
    int contactCount = 0;
    bool coverageComplete = true;
};

class PhysicsWorld
{
public:
    PhysicsWorld();
    explicit PhysicsWorld(const PhysicsSettings& settings);
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    bool registerSphere(EntityId id, cyclone::RigidBody* body,
        cyclone::CollisionSphere* sphere);
    bool registerBox(EntityId id, cyclone::RigidBody* body,
        cyclone::CollisionBox* box);
    void registerPlane(const cyclone::CollisionPlane& plane);  
    bool unregisterObject(EntityId id);

    StepReport step(cyclone::real dt);
    void reset();  

private:
    bool add(const PhysicsRegistration& entry);
    void integrateBodies(cyclone::real dt);
    void refreshBodies();
    void refreshColliders();
    void detect(StepReport& report);
    void detectPair(const PhysicsRegistration& a,
        const PhysicsRegistration& b, StepReport& report);
    void detectPlane(const PhysicsRegistration& entry,
        const cyclone::CollisionPlane& plane,
        StepReport& report);

    std::vector<PhysicsRegistration> registrations_;
    std::vector<cyclone::CollisionPlane> planes_;
    std::vector<cyclone::Contact> contacts_;
    cyclone::CollisionData data_{};
    cyclone::ContactResolver resolver_;
};