#include "Block.h"
#include "PhysicsWorld.h"
#include "rlgl.h"

Block::Block()
{
    box_.body = &body();
    box_.halfSize = cyclone::Vector3(0, 0, 0);
}

void Block::applyProfile(const cyclone::Vector3& halfSize, cyclone::real mass,
    ::Color color)
{
    body().setMass(mass);

    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(halfSize, mass); 
    body().setInertiaTensor(inertia);

    body().setDamping(static_cast<cyclone::real>(0.98),
        static_cast<cyclone::real>(0.85));
    body().setAcceleration(cyclone::Vector3::GRAVITY);
    body().setAwake(true);
    body().setCanSleep(true);  
    body().calculateDerivedData();

    box_.halfSize = halfSize;
    color_ = color;
    box_.calculateInternals();
}

void Block::place(const cyclone::Vector3& center)
{
    body().setPosition(center);
    body().setOrientation(1, 0, 0, 0);
    body().setVelocity(0, 0, 0);
    body().setRotation(0, 0, 0);
    body().clearAccumulators();
    body().setAwake(true);
    body().calculateDerivedData();
    box_.calculateInternals();
}

void Block::draw() const
{
    float matrix[16];
    body().getGLTransform(matrix);

    const float width = static_cast<float>(box_.halfSize.x) * 2.0f;
    const float height = static_cast<float>(box_.halfSize.y) * 2.0f;
    const float depth = static_cast<float>(box_.halfSize.z) * 2.0f;

    rlPushMatrix();
    rlMultMatrixf(matrix);
    DrawCube(::Vector3{ 0.0f, 0.0f, 0.0f }, width, height, depth, color_);
    DrawCubeWires(::Vector3{ 0.0f, 0.0f, 0.0f }, width, height, depth, BLACK);
    rlPopMatrix();
}

bool Block::registerPhysics(PhysicsWorld& world, EntityId id)
{
    return world.registerBox(id, &body(), &box_);
}