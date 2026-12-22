// vr_comfortfade.cpp -- see vr_comfortfade.hpp.
//
// The bonus colour shift (CSHIFT_BONUS) set to black each frame of the fade, its share the time left over the whole
// (fully black at first, gone at the end), in real time; the engine's own decay of it in between is overridden the next frame.

#include "vr_comfortfade.hpp"
#include "vr_seat_ctx.hpp"
#include "client_seat.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_mem.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::comfortfade
{
namespace
{

void fade_f()
{
    const float seconds = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : vr_comfort_teleport_fade.value;
    start(seconds);
}

void info_f()
{
    const auto& fade = V_SeatView()->comfort;
    Con_Printf("comfortfade: real time %.2f fade %.2f..%.2f bonus %.0f%% (%d %d %d) blend alpha %.2f\n",
               realtime,
               fade.fadeStart,
               fade.fadeEnd,
               cl.cshifts[CSHIFT_BONUS].percent,
               cl.cshifts[CSHIFT_BONUS].destcolor[0],
               cl.cshifts[CSHIFT_BONUS].destcolor[1],
               cl.cshifts[CSHIFT_BONUS].destcolor[2],
               V_SeatView()->blend[3]);
}

} // namespace

void start(const float seconds)
{
    if (seconds <= 0.f)
    {
        return;
    }
    auto& fade     = V_SeatView()->comfort;
    fade.fadeStart = realtime;
    fade.fadeEnd   = realtime + za::min(seconds, 5.f);
    Con_DPrintf("comfortfade: from black over %.2f s\n", fade.fadeEnd - fade.fadeStart);
}

void frame(seatcomfort_t& fade, float holdShare)
{
    cshift_t& shift = cl.cshifts[CSHIFT_BONUS];
    float     k     = 0.f;
    if (fade.fadeEnd > 0.0 && (realtime >= fade.fadeEnd || realtime < fade.fadeStart)) // (over; or the clock went back)
    {
        fade.fadeStart = 0.0;
        fade.fadeEnd   = 0.0;
    }
    else if (fade.fadeEnd > 0.0)
    {
        k = static_cast<float>(
            za::clamp((fade.fadeEnd - realtime) / za::max(0.01, fade.fadeEnd - fade.fadeStart), 0.0, 1.0));
    }
    k = za::max(k, holdShare); // (the darker of the timed fade's and the held one)
    if (k <= 0.f)
    {
        if (fade.shown)
        {
            shift.percent = 0.f; // (the black's last share gone at once, not left to the bonus flash's slow decay)
            fade.shown    = false;
        }
        return;
    }
    fade.shown         = true;
    shift.destcolor[0] = 0;
    shift.destcolor[1] = 0;
    shift.destcolor[2] = 0;
    shift.percent      = 255.f * k; // (its own: a bonus flash meanwhile is lost in the black)
}

void clear(const SeatCtx& ctx)
{
    ctx.mutableSeat().view.comfort = {};
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the fade.
mem::Reset comfortfadeClientStateReset{"comfortfade", mem::ResetEvent::ClientState, mem::ResetPhase::State, &clear};
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_comfort_fade", fade_f);
    Cmd_AddCommand("vr_comfort_fade_info", info_f);
}

} // namespace qvr::comfortfade
