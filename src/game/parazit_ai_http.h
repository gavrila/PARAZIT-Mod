#ifndef PARAZIT_AI_HTTP_H
#define PARAZIT_AI_HTTP_H

#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include "parazit_ai_queue.h"

namespace parazit {
namespace ai {

// Native loopback transport; no caller-supplied host, URL, credentials,
// proxy or arbitrary API path. Port is configurable only within loopback.
bool LocalCompletion(int port, const Request& request, Clock::time_point deadline,
                     const std::atomic<bool>& cancelled, std::string& content);

} // namespace ai
} // namespace parazit
#endif
#endif
