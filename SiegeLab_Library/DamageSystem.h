#pragma once

#include "CollisionEvents.h"
#include "SceneObjects.h"

template <int kCapacity>
class DamageSystem final : public ICollisionListener
{
public:
    DamageSystem(SceneObjects<kCapacity>& scene, float threshold)
        : scene_(scene), threshold_(threshold)
    {
    }

    void setTarget(EntityId cageId)
    {
        cageId_ = cageId;
        broken_ = false;
    }

    void onCollision(const CollisionEvent& event) override
    {
        if (broken_ || cageId_.IsNull()) return;
        if (event.type != CollisionEventType::Enter) return;
        if (!event.involves(cageId_)) return;
        if (event.closingSpeed < threshold_) return;

        broken_ = true;
        scene_.RequestRemove(cageId_);
    }

    bool isBroken() const { return broken_; }

private:
    SceneObjects<kCapacity>& scene_;
    float threshold_;
    EntityId cageId_;
    bool broken_ = false;
};