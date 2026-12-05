#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>

constexpr int kNoSlot = -1;

struct EntityId
{
    int slot = 0;
    std::uint32_t generation = 0;

    bool operator==(const EntityId&) const = default;
    bool IsNull() const { return generation == 0; }
};

template <typename ValueType, int kCapacity>
class ObjectPool
{
public:
    ObjectPool()
    {
        RebuildFreeList();
    }

    ObjectPool(const ObjectPool&) = delete;
    ObjectPool(ObjectPool&&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;
    ObjectPool& operator=(ObjectPool&&) = delete;

    template <typename... Args>
    EntityId Create(Args&&... _args)
    {
        if (m_free_head == kNoSlot)
        {
            return EntityId{};
        }
        const int index = m_free_head;
        Slot& slot = m_slots[index];
        slot.object.emplace(std::forward<Args>(_args)...);
        m_free_head = slot.next_free;
        ++m_count;
        return EntityId{ index, slot.generation };
    }

    ValueType* Get(EntityId _id)
    {
        return IsValid(_id) ? &*m_slots[_id.slot].object : nullptr;
    }

    const ValueType* Get(EntityId _id) const
    {
        return IsValid(_id) ? &*m_slots[_id.slot].object : nullptr;
    }

    bool Destroy(EntityId _id)
    {
        if (!IsValid(_id))
        {
            return false;
        }
        Slot& slot = m_slots[_id.slot];
        slot.object.reset();
        BumpGeneration(slot);
        slot.next_free = m_free_head;
        m_free_head = _id.slot;
        --m_count;
        return true;
    }

    template <typename FunctionType>
    void ForEach(FunctionType&& _function)
    {
        for (int i = 0; i < kCapacity; ++i)
        {
            if (m_slots[i].object.has_value())
            {
                _function(EntityId{ i, m_slots[i].generation },
                    *m_slots[i].object);
            }
        }
    }

    template <typename FunctionType>
    void ForEach(FunctionType&& _function) const
    {
        for (int i = 0; i < kCapacity; ++i)
        {
            if (m_slots[i].object.has_value())
            {
                _function(EntityId{ i, m_slots[i].generation },
                    *m_slots[i].object);
            }
        }
    }

    void Clear()
    {
        for (Slot& slot : m_slots)
        {
            if (slot.object.has_value())
            {
                slot.object.reset();
                BumpGeneration(slot);
            }
        }
        m_count = 0;
        RebuildFreeList();
    }

    bool IsValid(EntityId _id) const
    {
        if (_id.slot < 0 || _id.slot >= kCapacity)
        {
            return false;
        }
        const Slot& slot = m_slots[_id.slot];
        return slot.object.has_value() && slot.generation == _id.generation;
    }

    bool IsFull() const
    {
        return m_free_head == kNoSlot;
    }

    int Size() const
    {
        return m_count;
    }

    static int Capacity()
    {
        return kCapacity;
    }

private:
    struct Slot
    {
        std::optional<ValueType> object;
        std::uint32_t generation = 1;
        int next_free = kNoSlot;
    };

    using SlotArray = std::array<Slot, kCapacity>;

    static void BumpGeneration(Slot& _slot)
    {
        ++_slot.generation;
        if (_slot.generation == 0)
        {
            _slot.generation = 1;
        }
    }

    void RebuildFreeList()
    {
        for (int i = 0; i < kCapacity; ++i)
        {
            m_slots[i].next_free = (i + 1 < kCapacity) ? i + 1 : kNoSlot;
        }
        m_free_head = 0;
    }

    SlotArray m_slots;
    int m_free_head = kNoSlot;
    int m_count = 0;
};