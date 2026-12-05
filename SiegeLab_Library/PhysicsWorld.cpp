#include "PhysicsWorld.h"

#include <cstddef>

namespace siege::physics
{
    bool isDynamic(const PhysicsRegistration& entry)
    {
        return entry.bodyPtr->getInverseMass() > 0;
    }

    const cyclone::CollisionSphere& asSphere(const PhysicsRegistration& e)
    {
        return *static_cast<const cyclone::CollisionSphere*>(e.colliderPtr);
    }

    const cyclone::CollisionBox& asBox(const PhysicsRegistration& e)
    {
        return *static_cast<const cyclone::CollisionBox*>(e.colliderPtr);
    }
}

PhysicsWorld::PhysicsWorld() : PhysicsWorld(PhysicsSettings{})
{
}

PhysicsWorld::PhysicsWorld(const PhysicsSettings& settings)
    : contacts_(static_cast<std::size_t>(settings.maxContacts)),
    resolver_(1u)
{
    resolver_.setIterations(
        static_cast<unsigned>(settings.velocityIterations),
        static_cast<unsigned>(settings.positionIterations));
    data_.contactArray = contacts_.data();
    data_.friction = settings.friction;
    data_.restitution = settings.restitution;
    data_.tolerance = static_cast<cyclone::real>(0.1);
}

bool PhysicsWorld::registerSphere(EntityId id, cyclone::RigidBody* body,
    cyclone::CollisionSphere* sphere)
{
    return add({ id, body, sphere, ShapeKind::Sphere });
}

bool PhysicsWorld::registerBox(EntityId id, cyclone::RigidBody* body,
    cyclone::CollisionBox* box)
{
    return add({ id, body, box, ShapeKind::Box });
}

bool PhysicsWorld::add(const PhysicsRegistration& entry)
{
    if (entry.id.generation == 0) return false;
    if (entry.bodyPtr == nullptr || entry.colliderPtr == nullptr)
        return false;
    for (const PhysicsRegistration& other : registrations_)
    {
        if (other.id == entry.id || other.bodyPtr == entry.bodyPtr)
            return false;
    }
    entry.colliderPtr->body = entry.bodyPtr;
    entry.bodyPtr->calculateDerivedData();
    entry.colliderPtr->calculateInternals();
    registrations_.push_back(entry);
    return true;
}

void PhysicsWorld::registerPlane(const cyclone::CollisionPlane& plane)
{
    planes_.push_back(plane);
}

bool PhysicsWorld::unregisterObject(EntityId id)
{
    const std::size_t removed = std::erase_if(registrations_,
        [id](const PhysicsRegistration& e) { return e.id == id; });
    return removed > 0;
}

void PhysicsWorld::reset()
{
    registrations_.clear();
    planes_.clear();
}

StepReport PhysicsWorld::step(cyclone::real dt)
{
    StepReport report;
    if (dt <= 0) return report;

    integrateBodies(dt);
    refreshColliders();
    data_.reset(static_cast<unsigned>(contacts_.size()));
    detect(report);
    report.contactCount = static_cast<int>(data_.contactCount);

    resolver_.resolveContacts(contacts_.data(), data_.contactCount, dt);

    refreshBodies();
    refreshColliders();
    return report;
}

void PhysicsWorld::integrateBodies(cyclone::real dt)
{
    for (const PhysicsRegistration& entry : registrations_)
    {
        if (siege::physics::isDynamic(entry)) entry.bodyPtr->integrate(dt);
    }
}

void PhysicsWorld::refreshBodies()
{
    for (const PhysicsRegistration& entry : registrations_)
    {
        if (siege::physics::isDynamic(entry))
            entry.bodyPtr->calculateDerivedData();
    }
}

void PhysicsWorld::refreshColliders()
{
    for (const PhysicsRegistration& entry : registrations_)
        entry.colliderPtr->calculateInternals();
}

void PhysicsWorld::detect(StepReport& report)
{
    const std::size_t count = registrations_.size();
    for (std::size_t i = 0; i < count; ++i)
    {
        const PhysicsRegistration& a = registrations_[i];
        const bool aMoves = siege::physics::isDynamic(a);
        for (std::size_t j = i + 1; j < count; ++j)
        {
            const PhysicsRegistration& b = registrations_[j];
            if (aMoves || siege::physics::isDynamic(b))
                detectPair(a, b, report);
        }
        if (!aMoves) continue;
        for (const cyclone::CollisionPlane& plane : planes_)
            detectPlane(a, plane, report);
    }
}

void PhysicsWorld::detectPair(const PhysicsRegistration& a,
    const PhysicsRegistration& b,
    StepReport& report)
{
    if (data_.contactsLeft <= 0)
    {
        report.coverageComplete = false;
        return;
    }
    using Detector = cyclone::CollisionDetector;
    namespace sp = siege::physics;
    if (a.kind == ShapeKind::Sphere && b.kind == ShapeKind::Sphere)
        Detector::sphereAndSphere(sp::asSphere(a), sp::asSphere(b), &data_);
    else if (a.kind == ShapeKind::Box && b.kind == ShapeKind::Box)
        Detector::boxAndBox(sp::asBox(a), sp::asBox(b), &data_);
    else if (a.kind == ShapeKind::Box) 
        Detector::boxAndSphere(sp::asBox(a), sp::asSphere(b), &data_);
    else
        Detector::boxAndSphere(sp::asBox(b), sp::asSphere(a), &data_);
}

void PhysicsWorld::detectPlane(const PhysicsRegistration& entry,
    const cyclone::CollisionPlane& plane,
    StepReport& report)
{
    const int left = data_.contactsLeft;
    if (left <= 0)
    {
        report.coverageComplete = false;
        return;
    }
    if (entry.kind == ShapeKind::Sphere)
    {
        cyclone::CollisionDetector::sphereAndHalfSpace(
            siege::physics::asSphere(entry), plane, &data_);
        return;
    }
    const unsigned used = cyclone::CollisionDetector::boxAndHalfSpace(
        siege::physics::asBox(entry), plane, &data_);
    if (used > 0 && data_.contactsLeft == left) data_.addContacts(used);
    if (left < 8 && static_cast<int>(used) == left)
        report.coverageComplete = false;
}