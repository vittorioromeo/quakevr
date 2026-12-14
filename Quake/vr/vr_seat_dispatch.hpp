// Client frame/seat entrypoints only. Pass the resulting view down to feature code.
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "A server cannot dispatch a client view"
#endif
#pragma once
#include "vr_seat_ctx.hpp"

namespace qvr::seat
{
struct Dispatch
{
    [[nodiscard]] static SeatCtx view(const glm::vec3& eye)
    {
        return SeatCtx{current(), *cl_seat, eye};
    }
};
[[nodiscard]] inline SeatCtx currentCtx(const glm::vec3& eye)
{
    return Dispatch::view(eye);
}
[[nodiscard]] inline SeatCtx currentCtx()
{
    const auto& v = r_refdef.vieworg;
    return currentCtx({v[0], v[1], v[2]});
}
} // namespace qvr::seat
