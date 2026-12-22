#pragma once
#include "vr_geom.hpp"
#include "vr_local_motion.hpp"
#include "vr_predict_client.hpp"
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
    // (The slide's least speed is asked of it, vr_input.cpp: 0 here had every slide on another's server toggle the crouch.)
    if (!predict::ownVelocity(ctx, out.velocity))
    {
        out.velocity = geom::vec(c.velocity);
    }
    return out;
}
} // namespace qvr::localmotion
