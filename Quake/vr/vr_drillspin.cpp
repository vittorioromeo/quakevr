// vr_drillspin.cpp -- the drill's spiral bit turning (vr_drillspin.hpp).

#include "vr_drillspin.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "bspfile.h"
#include "q_sound.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "quakedef.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_drillsound.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_view.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "tunables/vr_tunables_misc_d.hpp"

namespace qvr::drillspin
{

namespace
{

constexpr int flagDrill = 1; // QVR_WPNFLAG_USE_SECONDARY_AMMO on the chainsaw's id: the drill
constexpr int flagChain = 8; // QVR_WPNFLAG_SAW_CHAIN: the trigger spins the bit

// progs/v_drill.mdl's frames (models_src/drill/README.md).
constexpr int   pulledFrame = 9;  // the T-handle out of its seat, the bit still
constexpr int   spinFirst   = 11; // spin0..spin23: the bit turned 15 degrees a frame, a whole turn
constexpr int   spinFrames  = 24;
constexpr float spinStep    = 360.f / static_cast<float>(spinFrames);

constexpr float restStep   = 180.f; // it rests here (its two lands: it looks the same)
constexpr float creep      = 0.25f; // the share of its speed it runs on at, let go, till its rest is near
constexpr float settle     = 5.f;   // 1/s: ... then slowing as it nears it
constexpr float settleMin  = 12.f;  // degrees a second: ... no slower than this
constexpr float mostStep   = 60.f;  // degrees a frame at most: its lands (180 apart) never seem to stand or turn back
constexpr int   staleAfter = 8;     // client frames not drawn (put away, out of sight): at rest when next drawn

struct Spin
{
    float turn{0.f};  // degrees, 0..360
    float share{0.f}; // of full speed (the motor's spin-up and run-down)
    int   frame{-1000};
    Probe seen;
};

Spin spins[MAX_SCOREBOARD + 1][2]; // seat-shared: every player's drills' bits, turned once a client frame

void advance(Spin& s, bool driven, float load, float dt)
{
    const float seconds = za::max(0.01f, driven ? vr_drillsnd_spinup.value : vr_drillsnd_spindown.value);
    s.share             = za::clamp(s.share + (driven ? dt : -dt) / seconds, 0.f, 1.f);
    const float top     = za::max(0.f, vr_drill_spin_rate.value);
    float       speed   = s.share * top * (1.f - za::clamp(vr_drill_spin_load.value, 0.f, 0.95f) * load);
    float       most    = mostStep;
    if (!driven)
    {
        // Let go: run down, then on to its next rest, easing into it.
        const float past = s.turn - restStep * static_cast<float>(static_cast<int>(s.turn / restStep));
        const float left = past > 0.f ? restStep - past : 0.f;
        if (speed <= creep * top)
        {
            speed = left > 0.f ? za::max(settleMin, za::min(creep * top, left * settle)) : 0.f;
            most  = za::min(most, left);
        }
    }
    const float step = za::min(speed * dt, most);
    s.turn += step;
    s.turn -= s.turn >= 360.f ? 360.f : 0.f;
    s.seen.turn     = s.turn;
    s.seen.speed    = dt > 0.f ? step / dt : 0.f;
    s.seen.mostStep = za::max(s.seen.mostStep, step);
    s.seen.turned += step;
    s.seen.frames += step > 0.f;
    s.seen.slowest = driven && s.share >= 1.f && dt > 0.f ? za::min(s.seen.slowest, s.seen.speed) : s.seen.slowest;
}

} // namespace

void pose(int ent, int hand, int flags, view::ViewEntity& ve)
{
    if (ent <= 0 || ent > MAX_SCOREBOARD || hand < 0 || hand > 1 || !ve.visible || !ve.ent.model ||
        !modelmeta::is(ve.ent.model, modelmeta::Id::VDrill))
    {
        return;
    }
    Spin& s = spins[ent][hand];
    if (s.frame != host_framecount)
    {
        if (host_framecount - s.frame > staleAfter || host_framecount < s.frame)
        {
            s.turn = s.share = 0.f;
        }
        s.frame        = host_framecount;
        const float dt = za::clamp(static_cast<float>(cl.time - cl.oldtime), 0.f, 0.1f);
        advance(s, (flags & flagDrill) && (flags & flagChain), drillsound::loadOf(ent, hand), dt);
    }
    if (s.turn <= 0.f || ve.ent.frame == pulledFrame)
    {
        return; // (at rest: its still frame)
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(ve.ent.model));
    if (!hdr || hdr->numframes < spinFirst + spinFrames)
    {
        return;
    }
    const float k   = s.turn / spinStep;
    const int   i   = static_cast<int>(k);
    ve.poseFrame[0] = spinFirst + i % spinFrames;
    ve.poseFrame[1] = spinFirst + (i + 1) % spinFrames;
    ve.poseBlend    = k - static_cast<float>(i);
    ve.zeroBlend    = 0.f;
    ve.ent.frame    = ve.poseBlend < 0.5f ? ve.poseFrame[0] : ve.poseFrame[1];
    ve.ent.lerpflags |= LERP_RESETANIM;
}

Probe probe(int ent, int hand)
{
    return ent > 0 && ent <= MAX_SCOREBOARD ? spins[ent][hand & 1].seen : Probe{};
}

void resetProbe(int ent, int hand)
{
    if (ent > 0 && ent <= MAX_SCOREBOARD)
    {
        spins[ent][hand & 1].seen = Probe{};
    }
}

} // namespace qvr::drillspin
