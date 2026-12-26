#ifndef GAME_PARAZIT_ANTIWARP_RULES_H
#define GAME_PARAZIT_ANTIWARP_RULES_H

#include <cstddef>

namespace parazit {
namespace antiwarp {

// Keep the newest commands when congestion fills the existing queue limit.
// This prevents an indefinitely growing per-client backlog.
template <class Queue, class Command>
void PushBounded(Queue& queue, const Command& command, std::size_t capacity) {
    if (!capacity) return;
    while (queue.size() >= capacity) queue.pop_front();
    queue.push_back(command);
}

// A player can still move under inertia/knockback after releasing all input.
inline float AccountForVelocity(float input, float velocitySquared) {
    constexpr float threshold = 80.0f;
    return input == 0.0f && velocitySquared > threshold * threshold ? 1.0f : input;
}

inline bool CanSplit(float speed, float remainingBudget) {
    return speed > 0.0f && remainingBudget > 0.0f;
}

} // namespace antiwarp
} // namespace parazit
#endif
