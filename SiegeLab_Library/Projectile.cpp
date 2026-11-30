#include "Projectile.h"


Projectile::Projectile()
{
    sphere_.body = &body();
    sphere_.radius = 0;
}

void Projectile::applyProfile(cyclone::real mass, cyclone::real radius, ::Color color)
{
    body().setMass(mass);

    const cyclone::real i = static_cast<cyclone::real>(0.4) * mass * radius * radius;
    cyclone::Matrix3 inertia;
    inertia.setDiagonal(i, i, i);
    body().setInertiaTensor(inertia);

    body().setDamping(static_cast<cyclone::real>(0.995), static_cast<cyclone::real>(0.8));
    body().setAcceleration(cyclone::Vector3::GRAVITY);
    body().setCanSleep(false);
    body().calculateDerivedData();

    sphere_.radius = radius;
    color_ = color;
    sphere_.calculateInternals();
}

void Projectile::draw() const
{
}