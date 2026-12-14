#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif

#include "vr_server_ctx.hpp"
#include <glm/vec3.hpp>

namespace qvr::burnfx
{
// Server only. No sample is taken from client effects or the listener's sound state.
enum class Source
{
    Blast,
    Flame,
    Lighter
};
[[nodiscard]] bool serverTick(const ServerCtx& ctx, bool present);
void               serverSource(const ServerCtx& ctx, const glm::vec3& at, Source source);
[[nodiscard]] bool touches(const ServerCtx& ctx, const glm::vec3& at);

} // namespace qvr::burnfx
