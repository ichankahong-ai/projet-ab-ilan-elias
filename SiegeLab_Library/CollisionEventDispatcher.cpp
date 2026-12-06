#include "CollisionEventDispatcher.h"

#include <algorithm>

bool CollisionEventDispatcher::isSubscribed(
    const ICollisionListener* listener) const
{
    return std::find(listeners_.begin(), listeners_.end(), listener)
        != listeners_.end();
}

bool CollisionEventDispatcher::subscribe(ICollisionListener& listener)
{
    if (isSubscribed(&listener)) return false;
    listeners_.push_back(&listener);
    return true;
}

bool CollisionEventDispatcher::unsubscribe(ICollisionListener& listener)
{
    const std::size_t removed = std::erase(listeners_, &listener);
    return removed > 0;
}

void CollisionEventDispatcher::clear()
{
    listeners_.clear();
}

void CollisionEventDispatcher::publish(std::vector<CollisionEvent> events)
{
    if (events.empty()) return;
    const std::vector<ICollisionListener*> snapshot = listeners_;
    for (const CollisionEvent& event : events)
    {
        for (ICollisionListener* listener : snapshot)
        {
            // un listener retiré pendant la diffusion n'est plus appelé
            if (isSubscribed(listener)) listener->onCollision(event);
        }
    }
}
