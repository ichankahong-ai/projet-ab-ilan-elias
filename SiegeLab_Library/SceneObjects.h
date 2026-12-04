#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "GameEntity.h"
#include "ObjectPool.h"

template <typename T>
concept ConcreteEntity = std::derived_from<T, GameEntity> && !std::is_abstract_v<T>;

template <std::size_t Capacity = 2>
class BasicSceneObjects
{
public:
    using BeforeDestroy = std::function<void(GameEntity&)>;

    BasicSceneObjects() = default;
    ~BasicSceneObjects() { clear(); }   

    BasicSceneObjects(const BasicSceneObjects&) = delete;
    BasicSceneObjects& operator=(const BasicSceneObjects&) = delete;

    template <ConcreteEntity T, typename... Args>
        requires std::constructible_from<T, Args...>
    EntityId createEntity(Args&&... args)
    {
        if (pool_.full())
            return EntityId{};      // rien n'est alloué ni construit
        return pool_.create(std::make_unique<T>(std::forward<Args>(args)...));
    }

    GameEntity* get(EntityId id)
    {
        auto* p = pool_.get(id);
        return p ? p->get() : nullptr;
    }

    const GameEntity* get(EntityId id) const
    {
        const auto* p = pool_.get(id);
        return p ? p->get() : nullptr;
    }

    void setBeforeDestroy(BeforeDestroy callback) { beforeDestroy_ = std::move(callback); }

    void requestRemove(EntityId id)
    {
        if (pool_.isValid(id))
            pending_.push_back(id);
    }

    void flushRemovals()
    {
        std::vector<EntityId> toRemove;
        toRemove.swap(pending_);

        for (EntityId id : toRemove)
        {
            GameEntity* e = get(id);
            if (e == nullptr)      
                continue;
            if (beforeDestroy_)
                beforeDestroy_(*e);
            pool_.destroy(id);
        }
    }

    void clear()
    {
        pending_.clear();
        if (beforeDestroy_)
        {
            pool_.forEach([this](EntityId, std::unique_ptr<GameEntity>& e)
                {
                    beforeDestroy_(*e);
                });
        }
        pool_.clear();
    }

    template <typename F>
    void forEach(F&& f)
    {
        pool_.forEach([&f](EntityId id, std::unique_ptr<GameEntity>& e) { f(id, *e); });
    }

    bool full() const { return pool_.full(); }
    std::size_t size() const { return pool_.size(); }
    static constexpr std::size_t capacity() { return Capacity; }

private:
    ObjectPool<std::unique_ptr<GameEntity>, Capacity> pool_;
    std::vector<EntityId> pending_;
    BeforeDestroy beforeDestroy_;
};