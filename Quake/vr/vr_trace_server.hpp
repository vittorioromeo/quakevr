// Server VM required. Client views use vr_trace_client.hpp.
#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif
#include "vr_trace_common.hpp"
#include "server.h"

namespace qvr::worldtrace
{
// A line through the local server's world (SV_Move with a point box, MOVE_NOMONSTERS by default) passing the current
// VM's world entity, or `pass` exactly (null passes nothing). The caller has the server's VM current and is hosting.
[[nodiscard]] inline trace_t serverLine(const glm::vec3& a, const glm::vec3& b, edict_t* pass, int type = MOVE_NOMONSTERS)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(s, zero, zero, e, type, pass);
}

[[nodiscard]] inline trace_t serverLine(const glm::vec3& a, const glm::vec3& b)
{
    return serverLine(a, b, qcvm->edicts);
}

// The local server's contents with currents mapped to water.
[[nodiscard]] inline int contents(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return SV_PointContents(v);
}

[[nodiscard]] inline int serverLiquidContents(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return VR_LiquidContents(sv.worldmodel, v, SV_PointContents(v));
}
} // namespace qvr::worldtrace
