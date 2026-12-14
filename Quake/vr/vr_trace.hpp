// Mixed engine bridges only. Client features include vr_trace_client.hpp, server
// features vr_trace_server.hpp. Both have the world-model helpers in vr_trace_common.hpp.
#pragma once

#include "vr_trace_client.hpp"
#include "vr_trace_server.hpp"

namespace qvr::worldtrace
{
[[nodiscard]] inline int liquidContents(const glm::vec3& p, bool client)
{
    if (client)
        return clientLiquidContents(p);
    vec3_t v{p.x, p.y, p.z};
    return VR_LiquidContents(sv.worldmodel, v, SV_PointContents(v));
}
} // namespace qvr::worldtrace
