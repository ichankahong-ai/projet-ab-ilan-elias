#pragma once

#include "BlockType.h"
#include "PhysicsWorld.h"
#include "SceneObjects.h"

struct LevelIds
{
    EntityId pillar;
    EntityId cube;
};

class LevelBuilder
{
public:
    template <int kCapacity>
    LevelIds buildPillarCube( SceneObjects<kCapacity>& scene,
        PhysicsWorld& world ) const
    {
        LevelIds ids;
        ids.pillar = scene.template CreateEntity<PillarBlock>( cyclone::Vector3(0, 1.5, 0));
        ids.cube = scene.template CreateEntity<CubeBlock>( cyclone::Vector3(0, 3.5, 0));

        const bool pillarOk = registerBlock(scene, world, ids.pillar);
        const bool cubeOk = registerBlock(scene, world, ids.cube);
        if (pillarOk && cubeOk)
        {
            return ids;
        }
        rollBack(scene, ids);
        return LevelIds{};
    }

    template <int kCapacity>
    EntityId buildCage(SceneObjects<kCapacity>& scene,
        PhysicsWorld& world) const
    {
        const EntityId id = scene.template CreateEntity<CageBlock>(
            cyclone::Vector3(3.6, 0.65, 0));
        if (!id.IsNull() && registerBlock(scene, world, id))
        {
            return id;
        }
        scene.RequestRemove(id);
        scene.FlushRemovals();
        return EntityId{};
    }

private:
    template <int kCapacity>
    static bool registerBlock(SceneObjects<kCapacity>& scene, PhysicsWorld& world, EntityId id)
    {
        GameEntity* entity = scene.Get(id);
        return entity != nullptr && entity->registerPhysics(world, id);
    }

    template <int kCapacity>
    static void rollBack(SceneObjects<kCapacity>& scene, const LevelIds& ids)
    {
        scene.RequestRemove(ids.pillar);
        scene.RequestRemove(ids.cube);
        scene.FlushRemovals();
    }
};