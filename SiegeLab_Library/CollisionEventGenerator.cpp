#include "CollisionEventGenerator.h"

#include <algorithm>

namespace
{
    constexpr int kRemoved = -1; 

    CollisionEvent makeEvent(CollisionEventType type, const ContactSnapshot& s)
    {
        CollisionEvent e;
        e.type = type;
        e.a = s.a;
        e.b = s.b;
        e.point = s.point;
        e.normal = s.normal;
        e.closingSpeed = s.closingSpeed;
        return e;
    }

    std::vector<ContactSnapshot> mergePairs(
        const std::vector<ContactSnapshot>& contacts)
    {
        std::vector<ContactSnapshot> pairs;
        for (const ContactSnapshot& c : contacts)
        {
            auto it = std::find_if(pairs.begin(), pairs.end(),
                [&c](const ContactSnapshot& p) { return p.a == c.a && p.b == c.b; });
            if (it == pairs.end()) pairs.push_back(c);
            else if (c.closingSpeed > it->closingSpeed) *it = c;
        }
        return pairs;
    }
}

CollisionPairState* CollisionEventGenerator::find(EntityId a, EntityId b)
{
    for (CollisionPairState& s : states_)
    {
        if (s.a == a && s.b == b) return &s;
    }
    return nullptr;
}

void CollisionEventGenerator::handlePresent(const ContactSnapshot& pair,
    std::vector<CollisionEvent>& out)
{
    CollisionPairState* state = find(pair.a, pair.b);
    if (state == nullptr)
    {
        if (pair.closingSpeed < kEnterSpeed) return;
        CollisionPairState opened;
        opened.a = pair.a;
        opened.b = pair.b;
        opened.seen = true;
        states_.push_back(opened);
        out.push_back(makeEvent(CollisionEventType::Enter, pair));
        return;
    }
    state->seen = true;
    state->missingSteps = 0;
    state->quietSteps = (pair.closingSpeed <= kQuietSpeed)
        ? state->quietSteps + 1 : 0;
    if (state->quietSteps >= kQuietStepsToExit)
    {
        out.push_back(makeEvent(CollisionEventType::Exit, pair));
        state->quietSteps = kRemoved;
    }
}

void CollisionEventGenerator::handleAbsent(std::vector<CollisionEvent>& out)
{
    for (CollisionPairState& s : states_)
    {
        if (s.seen || s.quietSteps == kRemoved) continue;
        ++s.missingSteps;
        if (s.missingSteps < kMissingStepsToExit) continue;
        ContactSnapshot ghost;
        ghost.a = s.a;
        ghost.b = s.b;
        out.push_back(makeEvent(CollisionEventType::Exit, ghost));
        s.quietSteps = kRemoved;
    }
}

void CollisionEventGenerator::generate(
    const std::vector<ContactSnapshot>& contacts, bool coverageComplete,
    std::vector<CollisionEvent>& out)
{
    for (CollisionPairState& s : states_) s.seen = false;

    for (const ContactSnapshot& pair : mergePairs(contacts))
    {
        handlePresent(pair, out);
    }
    if (coverageComplete) handleAbsent(out);

    std::erase_if(states_,
        [](const CollisionPairState& s) { return s.quietSteps == kRemoved; });
}

void CollisionEventGenerator::removeObject(EntityId id)
{
    std::erase_if(states_, [id](const CollisionPairState& s)
        { return s.a == id || s.b == id; });
}

void CollisionEventGenerator::clear()
{
    states_.clear();
}
