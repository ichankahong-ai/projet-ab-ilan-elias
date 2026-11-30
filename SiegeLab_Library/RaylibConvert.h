#pragma once

#include "cyclone/core.h"
#include "raylib.h"

inline ::Vector3 toRaylib(const cyclone::Vector3& v)
{
    return ::Vector3{ static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z) };
}