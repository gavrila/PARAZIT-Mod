#ifndef BGAME_PRZAC_HEARTBEAT_H
#define BGAME_PRZAC_HEARTBEAT_H

#include <stdint.h>

namespace przac {
namespace heartbeat {

inline bool due(uint32_t now, uint32_t lastSent, bool pending, uint32_t interval) {
    return pending || now - lastSent >= interval;
}

} // namespace heartbeat
} // namespace przac

#endif
