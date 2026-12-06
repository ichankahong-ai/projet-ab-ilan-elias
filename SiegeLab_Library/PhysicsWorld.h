#pragma once

#include <vector>

#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "cyclone/contacts.h"
#include "CollisionEventDispatcher.h"
#include "CollisionEventGenerator.h"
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
    int eventCount = 0;
};

class PhysicsWorld : private cyclone::ContactObserver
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

    bool subscribe(ICollisionListener& listener);
    bool unsubscribe(ICollisionListener& listener);
    void clearSubscriptions();
    void clearPairHistory();
    int openEpisodeCount() const { return generator_.openEpisodeCount(); }

private:
    void onContactsPrepared(const cyclone::Contact* contacts,
        unsigned numContacts) override;
    EntityId idForBody(const cyclone::RigidBody* body) const;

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

    std::vector<ContactSnapshot> snapshots_;
    std::vector<CollisionEvent> events_;
    CollisionEventGenerator generator_;
    CollisionEventDispatcher dispatcher_;
};