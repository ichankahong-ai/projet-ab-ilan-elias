#pragma once

#include <vector>

#include "CollisionEvents.h"

// Diffuse des événements COPIÉS, après la résolution.
// Se désabonner pendant la diffusion est sûr.
class CollisionEventDispatcher
{
public:
    bool subscribe(ICollisionListener& listener);
    bool unsubscribe(ICollisionListener& listener);
    void clear();
    int listenerCount() const { return static_cast<int>(listeners_.size()); }

    // Prend les événements par valeur : copie indépendante du monde.
    void publish(std::vector<CollisionEvent> events);

private:
    bool isSubscribed(const ICollisionListener* listener) const;

    std::vector<ICollisionListener*> listeners_;
};
