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
inline bool MultiViewCapacity(int viewerCount, int globalCount, bool spareEntities) {
    return viewerCount >= 0 && viewerCount < MultiViewWindowLimit &&
        globalCount >= 0 && globalCount < MultiViewGlobalLimit && spareEntities;
}
} // namespace parazit
#endif
