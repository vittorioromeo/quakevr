// vr_slide.cpp -- the slide, flatscreen and headset play's one (vr_slide.hpp; docs/vr-port/FLATPLAY.md, "Sliding";
// archive/ROUND25.md, "Sliding in VR").

#include "vr_connection.hpp"
#include "vr_slide_hosted.hpp"
#include "vr_slide.hpp"
#include "vr_clientprefs.hpp"
#include "q_types.h"

#include "vr_api_host.h"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "host.h"
#include "Zancle/Math/Fabs.hpp"
#include "vr_geom.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_slidesound.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


namespace qvr::slide
{

namespace
{

// ------------------------------------------------------------------------------------------------------------- server

struct PlayerState
{
    Slide slide;
    bool  held{};
};
static_assert(slots == MAX_SCOREBOARD + 1);
seat::PerConnection<PlayerState, seat::Replication::Authoritative> players{"slide"};
Slide spare; // seat-shared: sentinel for queries without a valid player
// Seconds after a headset player's slide ends that his eyes, let down by the view drop and coming back up, do not lay him
// down (vr_hull.cpp): the slide's eyes are 22 at the defaults (vr_prone_eye's own height until crouchpose; now 4 over its 18).
constexpr double riseGrace = 0.5;

// The input `ent` slides by: a flatscreen player's crouch key, a headset player's stick gesture.
[[nodiscard]] bool inputHeld(const edict_t* ent, int num)
{
    return hull::isFlat(ent) ? hull::flatCrouchHeld(ent) : num > 0 && num <= MAX_SCOREBOARD && players.get(num - 1).held;
}

// Whether `ent`'s way of playing slides at all: flatscreen, vr_flat_slide; a headset, its move's bit (sent only with
// vr_slide on: the server never reads the client's own setting).
[[nodiscard]] bool enabledFor(const edict_t* ent)
{
    return hull::isFlat(ent) ? clientprefs::of(vr_flat_slide, ent) != 0.f : true; // (his own: sysprefs)
}

} // namespace


namespace
{

// SV_AirMove's slide (VR_SlideMove): `ent`'s move as the shared one sees it.
int slideMove(edict_t* ent, Slide& s, const Tuning& t, double now, int onground, const float* wishdir, float wishspeed, float* velocity)
{
    const int num = playerEdictNumber(ent);
    MoveIn    in;
    in.held       = inputHeld(ent, num);
    in.enabled    = enabledFor(ent) && !hull::isProne(ent);
    in.waterLevel = static_cast<int>(ent->v.waterlevel);
    in.walking    = static_cast<int>(ent->v.movetype) == MOVETYPE_WALK;
    in.onground   = onground != 0;
    in.jumpHeld   = ent->v.button2 != 0.f || !(static_cast<int>(ent->v.flags) & FL_JUMPRELEASED);
    if (floorNeeded(s, in.enabled, in.held))
    {
        in.normal = floorNormal(ent, in.floorFound);
    }
    in.originZ     = ent->v.origin[2];
    in.dt          = static_cast<float>(host_frametime);
    in.now         = now;
    in.staminaLeft = t.staminaPart > 0.f ? progs::staminaLeft(ent) : 0.f;
    return move(s, in, t, wishdir, wishspeed, velocity) ? 1 : 0;
}


} // namespace
Slide& state(int num)
{
    return num > 0 && num < slots ? players.get(num - 1).slide : spare;
}

void resetServer()
{
    spare = Slide{};
    for (int i = 0; i < MAX_SCOREBOARD; ++i)
        players.get(i) = PlayerState{};
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): by client number, a slide held through a load or a restart
// doesn't carry on.
mem::Reset serverWorldReset{"slide",
                            mem::ResetEvent::ServerWorld,
                            mem::ResetPhase::State,
                            &resetServer}; // seat-shared: the server's reset hook
} // namespace

int playerEdictNumber(const edict_t* ent)
{
    if (!sv.active || !ent || ent->free)
    {
        return -1;
    }
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(ent));
    return num >= 1 && num <= svs.maxclients && num < slots ? num : -1;
}


glm::vec3 floorNormal(edict_t* ent, bool& found)
{
    found = false;
    vec3_t start, end;
    VectorCopy(ent->v.origin, start);
    VectorCopy(ent->v.origin, end);
    end[2] -= 4.f;
    const trace_t tr = SV_Move(start, ent->v.mins, ent->v.maxs, end, MOVE_NOMONSTERS, ent);
    if (tr.fraction < 1.f && !tr.startsolid && tr.plane.normal[2] > 0.5f)
    {
        found = true;
        return glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    }
    return glm::vec3{0.f, 0.f, 1.f};
}

// The slide's stamina (his note 2026-11-10: "1/3 as soon as the slide starts, 1/3 0.2s later, 1/3 0.4s later. This is
// to prevent slides that get accidentally interrupted by small geometry from costing too much"): the same pool as
// parries, shoves and the shoulder charge (the visor's STAM: QC VR_Stamina_Effort), only while that pool is used
// (VR_Stamina_On). A part's cost, 0 when the slide is free.

float slideStaminaPart()
{
    const float cost = za::clamp(vr_flat_slide_stamina.value, 0.f, 100.f);
    return cost > 0.f && progs::staminaOn() ? cost / static_cast<float>(slideStaminaParts()) : 0.f;
}

void paySlideStamina(edict_t* ent, Slide& s, double now)
{
    payParts(s,
             now,
             tuning(),
             [&](float part)
    {
        const float share = progs::staminaEffort(ent, part, "a slide");
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatmove: slide stamina part %d of %d: %.1f (%.1f in all, %.1f left)\n",
                       s.partsPaid + 1,
                       slideStaminaParts(),
                       part * share,
                       s.staminaPaid + part * share,
                       progs::staminaLeft(ent));
        }
        return share;
    });
}


Tuning tuning()
{
    Tuning t      = cvarTuning();
    t.staminaPart = slideStaminaPart();
    return t;
}


void endSlide(Slide& s, double now)
{
    endSlide(s, now, tuning().cooldown);
}

void setHeadsetInput(const edict_t* ent, bool held)
{
    const int num = playerEdictNumber(ent);
    if (num >= 0)
    {
        // (Only the frame's input: the slide's own `held`, a press's edge, is each move's, slide::move's. Cleared here
        // on a move not held, a remote client's resent older move -- read before his frame's moves ran -- made the next
        // held move a press his own replay never saw: a slide on the server alone, B14.)
        players.get(num - 1).held = held;
    }
}

bool onServer(const edict_t* ent)
{
    const int num = playerEdictNumber(ent);
    return num >= 0 && enabledFor(ent) && state(num).on;
}

bool headsetOnServer(const edict_t* ent)
{
    return !hull::isFlat(ent) && onServer(ent);
}


bool headsetRising(const edict_t* ent)
{
    const int num = playerEdictNumber(ent);
    if (num < 0 || hull::isFlat(ent))
    {
        return false;
    }
    const Slide& s = state(num);
    if (s.on || s.endedAt < 0.0)
    {
        return false;
    }
    progs::ServerVm vm;
    const double    now = qcvm->time;
    return now >= s.endedAt && now - s.endedAt < riseGrace;
}


bool hostedFlags(int seatIndex, bool& on, bool& airborne)
{
    const int slot = seat::serverSlot(seatIndex);
    if (slot < 0 || !svs.clients[slot].active)
        return false;
    const auto& s = players.get(slot).slide;
    on            = s.on;
    airborne      = s.airborne;
    return true;
}
Sample hosted(int seatIndex)
{
    const auto* pl = progs::loopbackPlayer(seatIndex);
    if (!pl || pl->free)
        return {};
    const progs::ServerVm vm;
    const int             num = playerEdictNumber(pl);
    if (num < 0)
        return {};
    return {state(num),
            geom::vec(pl->v.origin),
            geom::vec(pl->v.velocity),
            geom::vec(pl->v.mins),
            (static_cast<int>(pl->v.flags) & FL_ONGROUND) != 0,
            hull::isCrouched(pl),
            true};
}
} // namespace qvr::slide

using namespace qvr;

extern "C" int VR_SlideMove(edict_t* ent, int onground, const float* wishdir, float wishspeed, float* velocity)
{
    const int num = slide::playerEdictNumber(ent);
    if (num < 0)
    {
        return 0;
    }
    slide::Slide& s   = slide::state(num);
    const double  now = qcvm->time;
    if (now < s.lastTime)
    {
        s = slide::Slide{}; // a new map (the clock starts again)
    }
    s.lastTime              = now;
    const slide::Tuning t   = slide::tuning();
    const int           out = slide::slideMove(ent, s, t, now, onground, wishdir, wishspeed, velocity);
    // The stamina's later parts as they fall due (in the air too: the same slide), and QC's word of the slide on the
    // ground (.vr_sliding: its charge into a monster, vr_kdtrig.qc VR_KdTrig_SlideCharge).
    slide::paySlideStamina(ent, s, now);
    progs::setFieldFloat(ent, progs::fields().vr_sliding, s.on && !s.airborne ? 1.f : 0.f);
    return out;
}

extern "C" int VR_SlideStepUp(edict_t* ent)
{
    const int num = slide::playerEdictNumber(ent);
    if (num < 0)
    {
        return 0;
    }
    const slide::Slide& s = slide::state(num);
    return slide::stepsUp(s) ? 1 : 0;
}
