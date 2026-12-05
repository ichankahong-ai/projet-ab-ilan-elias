#pragma once

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>
#include <vector>

#include "GameEntity.h"
#include "ObjectPool.h"

template <int kCapacity = 256>
class SceneObjects
{
public:
    using BeforeDestroy = std::function<void(EntityId, GameEntity&)>;

    SceneObjects() = default;
    SceneObjects(const SceneObjects&) = delete;
    SceneObjects& operator=(const SceneObjects&) = delete;

    ~SceneObjects() { Clear(); }

    template <typename EntityType, typename... Args>
        requires(std::derived_from<EntityType, GameEntity>
    && !std::is_abstract_v<EntityType>
        && std::constructible_from<EntityType, Args...>)
        EntityId CreateEntity(Args&&... _args)
    {
        if (m_pool.IsFull())
        {
            return EntityId{};
        }
        GameEntity* entity = new EntityType(std::forward<Args>(_args)...);
        return m_pool.Create(entity);
    }

    GameEntity* Get(EntityId _id)
    {
        GameEntity** entity = m_pool.Get(_id);
        return entity != nullptr ? *entity : nullptr;
    }

    const GameEntity* Get(EntityId _id) const
    {
        GameEntity* const* entity = m_pool.Get(_id);
        return entity != nullptr ? *entity : nullptr;
    }

    void SetBeforeDestroy(BeforeDestroy _callback)
    {
        m_before_destroy = std::move(_callback);
    }

    void RequestRemove(EntityId _id)
    {
        if (m_pool.IsValid(_id))
        {
            m_pending.push_back(_id);
        }
    }

    void FlushRemovals()
    {
        IdList to_remove;
        to_remove.swap(m_pending);
        for (const EntityId& id : to_remove)
        {
            GameEntity* entity = Get(id);
            if (entity != nullptr)
            {
                DestroyEntity(id, entity);
                m_pool.Destroy(id);
            }
        }
    }

    void Clear()
    {
        m_pending.clear();
        m_pool.ForEach([this](EntityId _id, GameEntity*& _entity)
            { DestroyEntity(_id, _entity); });
        m_pool.Clear();
    }

    template <typename FunctionType>
    void ForEach(FunctionType&& _function)
    {
        m_pool.ForEach([&_function](EntityId _id, GameEntity*& _entity)
            { _function(_id, *_entity); });
    }

    bool IsFull() const { return m_pool.IsFull(); }

    int Size() const { return m_pool.Size(); }

    static int Capacity() { return kCapacity; }

private:
    using Pool = ObjectPool<GameEntity*, kCapacity>;
    using IdList = std::vector<EntityId>;

    void DestroyEntity(EntityId _id, GameEntity* _entity)
    {
        if (m_before_destroy)
        {
            m_before_destroy(_id, *_entity);
        }
        delete _entity;
    }

    Pool m_pool;
    IdList m_pending;
    BeforeDestroy m_before_destroy;
};