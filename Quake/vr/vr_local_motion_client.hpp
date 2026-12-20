#pragma once
#include "vr_local_motion.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_svstatus.hpp"
namespace qvr::localmotion
{
// SU_INWATER tells a remote client the water is waist high or deeper.
// It cannot distinguish full immersion. Demos keep their recorded client data.
[[nodiscard]] inline Sample sample(const SeatCtx& ctx)
{
    if (svstatus::local().active)
        return host().sample(ctx.index());
    if (!ctx.hasWorld())
        return {};
    const auto& c = ctx.client();
    Sample      out;
    out.onGround   = c.onground != 0;
    out.waterLevel = c.inwater ? 2 : 0;
    out.alive      = c.stats[STAT_HEALTH] > 0;
    out.valid      = true;
    return out;
}
} // namespace qvr::localmotion
