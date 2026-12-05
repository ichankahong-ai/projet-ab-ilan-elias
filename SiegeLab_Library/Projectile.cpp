#include "Projectile.h"
#include "PhysicsWorld.h"

Projectile::Projectile()
{
    sphere_.body = &body();
    sphere_.radius = 0;
}

void Projectile::applyProfile(cyclone::real mass, cyclone::real radius,
    ::Color color)
{
    body().setMass(mass);

    const cyclone::real i =
        static_cast<cyclone::real>(0.4) * mass * radius * radius;
    cyclone::Matrix3 inertia;
    inertia.setDiagonal(i, i, i);
    body().setInertiaTensor(inertia);

    body().setDamping(static_cast<cyclone::real>(0.995),
        static_cast<cyclone::real>(0.8));
    body().setAcceleration(cyclone::Vector3::GRAVITY);
    body().setCanSleep(false);
    body().calculateDerivedData();

    sphere_.radius = radius;
    color_ = color;
    sphere_.calculateInternals();
}

void Projectile::fire(const ShotSettings& settings)
{
    body().setPosition(settings.origin);
    body().setOrientation(1, 0, 0, 0);
    const cyclone::real speed = static_cast<cyclone::real>(settings.speed);
    body().setVelocity(settings.direction * speed);
    body().setRotation(0, 0, 0);
    body().clearAccumulators();
    body().setAwake(true);
    body().calculateDerivedData();
    setKind(settings.projectileKind);
    sphere_.calculateInternals();
}

void Projectile::draw() const
{
    DrawSphere(toRaylib(body().getPosition()),
        static_cast<float>(sphere_.radius), color_);
}

bool Projectile::registerPhysics(PhysicsWorld& world, EntityId id)
{
    return world.registerSphere(id, &body(), &sphere_);
}