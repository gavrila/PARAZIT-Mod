#ifndef PARAZIT_MULTIVIEW_RULES_H
#define PARAZIT_MULTIVIEW_RULES_H

namespace parazit {

// Existing PW_MVCLIENTLIST carries 32 slot bits. Do not change the ABI.
constexpr int MultiViewSlotLimit = 32;
constexpr int MultiViewWindowLimit = 4;
constexpr int MultiViewGlobalLimit = 32;
inline bool MultiViewSlotAllowed(int id, int maxClients) {
    return id >= 0 && id < maxClients && id < MultiViewSlotLimit;
}
inline unsigned int MultiViewBit(int id) {
    return MultiViewSlotAllowed(id, MultiViewSlotLimit) ? 1u << id : 0u;
}
inline bool MultiViewAccess(bool enabled, bool connected, bool freeSpectator,
                            bool axisAllowed, bool alliesAllowed) {
    return enabled && connected && freeSpectator && axisAllowed && alliesAllowed;
}
// Only deliberate activation may request a team change; auto refill cannot.
inline bool MultiViewExplicitSpectatorSwitch(bool explicitActivation,
        bool freeSpectator, bool intermission, bool bot) {
    return explicitActivation && !freeSpectator && !intermission && !bot;
}
inline bool MultiViewCapacity(int viewerCount, int globalCount, bool spareEntities) {
    return viewerCount >= 0 && viewerCount < MultiViewWindowLimit &&
        globalCount >= 0 && globalCount < MultiViewGlobalLimit && spareEntities;
}
// Prefer the less represented team, then use any remaining eligible slot.
inline int MultiViewCountMask(unsigned int mask) {
    int count = 0;
    while (mask) { mask &= mask - 1u; ++count; }
    return count;
}
inline int MultiViewAutoNextSlot(unsigned int current, unsigned int axis,
                                 unsigned int allies) {
    const unsigned int availableAxis = axis & ~current;
    const unsigned int availableAllies = allies & ~current;
    const bool preferAxis = MultiViewCountMask(current & axis) <=
                            MultiViewCountMask(current & allies);
    unsigned int available = preferAxis ? availableAxis : availableAllies;
    if (!available) available = availableAxis | availableAllies;
    for (int id = 0; id < MultiViewSlotLimit; ++id)
        if (available & MultiViewBit(id)) return id;
    return -1;
}
// If a team joined after all four feeds were allocated to the other team,
// replace one surplus feed. Preserve all stable cameras in balanced lineups.
inline int MultiViewAutoDropSlot(unsigned int current, unsigned int axis,
                                 unsigned int allies) {
    if (MultiViewCountMask(current) != MultiViewWindowLimit) return -1;
    const unsigned int a = current & axis, b = current & allies;
    unsigned int surplus = 0;
    if (MultiViewCountMask(a) > 2 && (allies & ~current)) surplus = a;
    else if (MultiViewCountMask(b) > 2 && (axis & ~current)) surplus = b;
    for (int id = MultiViewSlotLimit - 1; id >= 0; --id)
        if (surplus & MultiViewBit(id)) return id;
    return -1;
}
} // namespace parazit
#endif
