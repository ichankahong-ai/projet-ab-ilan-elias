#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>

struct EntityId
{
    std::uint32_t slot = 0;
    std::uint32_t generation = 0;

    constexpr bool isNull() const { return generation == 0; }
    constexpr bool operator==(const EntityId&) const = default;
};

template <typename T, std::size_t Capacity>
class ObjectPool
{
public:
    ObjectPool() { rebuildFreeList(); }

    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;
    ObjectPool(ObjectPool&&) = delete;
    ObjectPool& operator=(ObjectPool&&) = delete;

    template <typename... Args>
    EntityId create(Args&&... args)
    {
        if (freeHead_ == kNone)
            return EntityId{};

        const std::uint32_t index = freeHead_;
        Slot& s = slots_[index];

        s.object.emplace(std::forward<Args>(args)...);  // si ça lève, rien n'a changé
        freeHead_ = s.nextFree;
        ++count_;
        return EntityId{ index, s.generation }; 
    }

    T* get(EntityId id)
    {
        if (!isValid(id))
            return nullptr;
        return &*slots_[id.slot].object;
    }

    const T* get(EntityId id) const
    {
        if (!isValid(id))
            return nullptr;
        return &*slots_[id.slot].object;
    }

    bool destroy(EntityId id)
    {
        if (!isValid(id))
            return false;

        Slot& s = slots_[id.slot];
        s.object.reset();
        bumpGeneration(s);
        s.nextFree = freeHead_;
        freeHead_ = id.slot;
        --count_;
        return true;
    }

    template <typename F>
    void forEach(F&& f)
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
        {
            if (slots_[i].object.has_value())
                f(EntityId{ i, slots_[i].generation }, *slots_[i].object);
        }
    }

    template <typename F>
    void forEach(F&& f) const
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
        {
            if (slots_[i].object.has_value())
                f(EntityId{ i, slots_[i].generation }, *slots_[i].object);
        }
    }

    void clear()
    {
        for (Slot& s : slots_)
        {
            if (s.object.has_value())
            {
                s.object.reset();
                bumpGeneration(s);
            }
        }
        count_ = 0;
        rebuildFreeList();
    }

    bool isValid(EntityId id) const
    {
        if (id.slot >= Capacity)
            return false;

        const Slot& s = slots_[id.slot];
        return s.object.has_value() && s.generation == id.generation;
    }

    bool full() const { return freeHead_ == kNone; }
    std::size_t size() const { return count_; }
    static constexpr std::size_t capacity() { return Capacity; }

private:
    static constexpr std::uint32_t kNone = 0xFFFFFFFFu;

    struct Slot
    {
        std::optional<T> object;
        std::uint32_t generation = 1;
        std::uint32_t nextFree = kNone;
    };

    static void bumpGeneration(Slot& s)
    {
        if (++s.generation == 0)
            s.generation = 1;
    }

    void rebuildFreeList()
    {
        for (std::uint32_t i = 0; i < Capacity; ++i)
            slots_[i].nextFree = (i + 1 < Capacity) ? i + 1 : kNone;
        freeHead_ = 0;
    }

    std::array<Slot, Capacity> slots_;
    std::uint32_t freeHead_ = kNone;
    std::size_t count_ = 0;
};


