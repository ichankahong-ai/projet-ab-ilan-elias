#pragma once

#include <vector>

#include "CollisionEvents.h"

// Historique d'une paire non ordonnée dont l'épisode d'impact est OUVERT.
struct CollisionPairState
{
    EntityId a;
    EntityId b;
    int quietSteps = 0;     // contacts calmes consécutifs (<= kQuietSpeed)
    int missingSteps = 0;   // steps complets consécutifs sans contact
    bool seen = false;      // vu pendant le step courant
};

class CollisionEventGenerator
{
public:
    static constexpr cyclone::real kEnterSpeed = 1.0f;   // m/s
    static constexpr cyclone::real kQuietSpeed = 0.2f;   // m/s
    static constexpr int kQuietStepsToExit = 3;
    static constexpr int kMissingStepsToExit = 2;

    // Appelé UNE fois par step, APRÈS la résolution.
    // coverageComplete=false : l'absence d'une paire ne prouve rien.
    void generate(const std::vector<ContactSnapshot>& contacts,
        bool coverageComplete, std::vector<CollisionEvent>& out);

    void removeObject(EntityId id);   // unregister : oublie ses paires
    void clear();                     // reset du monde

    int openEpisodeCount() const { return static_cast<int>(states_.size()); }

private:
    CollisionPairState* find(EntityId a, EntityId b);
    void handlePresent(const ContactSnapshot& pair,
        std::vector<CollisionEvent>& out);
    void handleAbsent(std::vector<CollisionEvent>& out);

    std::vector<CollisionPairState> states_;
};
