#pragma once

#ifdef QVR_CLIENT_TU
    #error "Server-only header included by client code"
#endif
#include "vr_server_ctx.hpp"
#include <glm/vec3.hpp>

struct edict_s;
namespace qvr::lighter
{
void sampleWicks(const ServerCtx& ctx); // server fire on decorative growth

// The player whose lighter reaches this fuse, or null.
[[nodiscard]] edict_s* touchesFuse(const ServerCtx& ctx, const glm::vec3& a, const glm::vec3& b);

} // namespace qvr::lighter
