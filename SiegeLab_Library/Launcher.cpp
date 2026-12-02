#include "Launcher.h"

void Launcher::setRates(float angularDegPerSec, float speedPerSec)
{
    angularRate_ = angularDegPerSec;
    speedRate_ = speedPerSec;
}

void Launcher::aim(const LauncherInput& in, float dt)
{
    if (in.keys[10]) setAzimuthDeg(azimuthDeg_ + angularRate_ * dt);
    if (in.keys[9]) setAzimuthDeg(azimuthDeg_ - angularRate_ * dt);
    if (in.keys[11])     setElevationDeg(elevationDeg_ + angularRate_ * dt);
    if (in.keys[12])   setElevationDeg(elevationDeg_ - angularRate_ * dt);
    if (in.keys[13])         setSpeed(speed_ + speedRate_ * dt);
    if (in.keys[14])       setSpeed(speed_ - speedRate_ * dt);

    if (in.keys[16])  kind_ = ProjectileKind::Standard;
    if (in.keys[17])     kind_ = ProjectileKind::Heavy;
}

cyclone::Vector3 Launcher::direction() const
{
    const float a = azimuthDeg_ * kDegToRad;
    const float e = elevationDeg_ * kDegToRad;
    const float ce = std::cos(e);
    return { ce * std::cos(a), std::sin(e), ce * std::sin(a) };
}
