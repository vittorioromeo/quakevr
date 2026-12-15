// vr_timescale_client.cpp -- see vr_timescale.hpp.

#include "vr_svstatus.hpp"
#include "vr_timescale_hosted.hpp"
#include "vr_timescale.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_flatholster.hpp"
#include "vr_weaponwheel.hpp"
#include "vr_backend.hpp"
#include "vr_bullettime.hpp"
#include "vr_bttrails.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "vr_api_client.h" // (VR_RuntimeMenuPause, VR_MenuRunsGame: it had them from its unity batch's neighbours)
#include "Zancle/Base/SizeT.hpp"
#include "vr_hands.hpp"
#include "vr_seat.hpp"
#include "vr_timescale_tracking.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_host.h"

namespace qvr::timescale
{
namespace
{
constexpr float minScale = 0.05f;

// The scale asked for: vr_timescale's, or bullet time's if slower; only for a local single-player game (a remote
// server keeps its own time).
[[nodiscard]] float wanted(const svstatus::Status& host)
{
    if (!host.singlePlayer())
    {
        return 1.f;
    }
    float s = 1.f;
    if (vr_timescale.value > 0.f && vr_timescale.value != 1.f)
    {
        s = za::clamp(vr_timescale.value, minScale, 4.f);
    }
    // Bullet time's, or flatscreen play's holster menu's (vr_flatholster.cpp: vr_flat_holster_menu_timescale while
    // open), or the headset's weapon wheel's (vr_weaponwheel.cpp: vr_weaponwheel_timescale while open).
    const float bullet = za::min(za::min(bullettime::scale(), flatholster::timeScale()), weaponwheel::timeScale());
    return bullet < s ? za::max(bullet, minScale) : s;
}

// vr_slowmo [scale]: toggles slow motion (vr_timescale between 1 and vr_slowmo_scale); with a scale, sets that.
void slowmo_f()
{
    if (Cmd_Argc() >= 2)
    {
        Cvar_SetValueQuick(&vr_timescale, static_cast<float>(Q_atof(Cmd_Argv(1))));
    }
    else
    {
        Cvar_SetValueQuick(&vr_timescale, vr_timescale.value != 1.f ? 1.f : vr_slowmo_scale.value);
    }
    Con_Printf("time scale %g%s\n",
               vr_timescale.value,
               wanted(svstatus::local()) == 1.f && vr_timescale.value != 1.f ? " (single player only)" : "");
}
// vr_slowmo_probe [classname | number]: one line of the clocks (the server's, realtime, vr_gametime, the client's,
// the player's own) and the player's origin and velocity, the main hand's speed and lag, bullet time's meter; with a
// classname, the newest such entity's origin, velocity and nextthink (or that entity's). Slow motion's tests compare
// these at the same game time at different scales (archive/ROUND21.md, "Slow motion").
void probe_f()
{
    if (!svstatus::local().active)
    {
        Con_Printf("vr_slowmo_probe: no local game\n");
        return;
    }
    const int   seatIndex = CL_SeatIndex();
    const auto* net       = seat::netIfMade(seatIndex);
    if (!net)
        return;
    probeServer(seatIndex, net->cstate.time);
    {
        const hands::State&     hs = hands::current();
        const bullettime::Meter m  = bullettime::meter();
        Con_Printf(" | main hand %.2f m/s, %.3f m behind | bullet time %s %.2f | ammo %d %d %d %d clip %d",
                   glm::length(hs.vel[HAND_MAIN]),
                   handLag(seatIndex, HAND_MAIN),
                   m.active    ? "on"
                   : m.cooling ? "cooling"
                               : "off",
                   m.level,
                   net->cstate.stats[STAT_SHELLS],
                   net->cstate.stats[STAT_NAILS],
                   net->cstate.stats[STAT_ROCKETS],
                   net->cstate.stats[STAT_CELLS],
                   net->cstate.stats[protocol::STAT_QVR_WEAPONCLIP]);
    }
    probeEntity();
    Con_Printf("\n");
}
// What is left of the turn from `from` to `to`: its angle (radians, 0 .. pi) and axis.
[[nodiscard]] float turnBetween(const glm::quat& from, const glm::quat& to, glm::vec3& axis)
{
    glm::quat d = to * glm::inverse(from);
    if (d.w < 0.f)
    {
        d = -d;
    }
    const glm::vec3 v{d.x, d.y, d.z};
    const float     s = glm::length(v);
    if (s < 1e-7f)
    {
        axis = glm::vec3{0.f, 0.f, 1.f};
        return 0.f;
    }
    axis = v / s;
    return 2.f * za::atan2(s, d.w);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_slowmo", slowmo_f);
    Cmd_AddCommand("vr_slowmo_probe", probe_f);
    bullettime::init();
}

float turnSpeedup()
{
    const float s = current();
    return s != 1.f && (sandevistan() || vr_timescale_turn_realtime.value != 0.f) ? 1.f / s : 1.f;
}

void filterHands(TrackingState& t, HandFilter& slowHands, int owner)
{
    if (slowHands.owner != owner)
    {
        slowHands       = HandFilter{};
        slowHands.owner = owner;
    }
    const float s      = current();
    const bool  slowed = s != 1.f && !sandevistan(); // the hands slowed with the world

    // The runtime clock, slowed with the world: what the throws' and spins' velocities are measured on.
    if (t.time >= 0.0)
    {
        if (slowHands.lastRuntime >= 0.0 && t.time > slowHands.lastRuntime && slowed)
        {
            slowHands.behind += (t.time - slowHands.lastRuntime) * (1.0 - static_cast<double>(s));
        }
        slowHands.lastRuntime = t.time;
        if (slowHands.behind != 0.0)
        {
            t.time -= slowHands.behind;
        }
    }

    // (The weapon wheel open: the hands are the controllers', as in a menu: the hand is its cursor, in real time.)
    const auto* net = seat::netIfMade(owner);
    const bool inGame = key_dest == key_game && net && net->cstatic.state == ca_connected && !weaponwheel::openInHeadset();
    bool following = false;
    for (const Follow& f : slowHands.hand)
    {
        following = following || f.on;
    }
    if (!inGame || sandevistan() || (s == 1.f && !following))
    {
        for (int h = 0; h < HAND_COUNT; h++)
        {
            slowHands.hand[h].on      = false;
            slowHands.lag[h]          = 0.f;
            slowHands.controllerOn[h] = false;
        }
        return;
    }

    // Each hand follows from the head (never slowed): walking in the room, ducking, a dodge carry the hands along as
    // they are; only their own moves from the head are slowed (and QC's melee measures them from the head).
    const glm::vec3 head    = t.head.valid ? t.head.position : glm::vec3{0.f};
    const glm::vec3 headVel = t.head.valid && t.head.velocityValid ? t.head.linearVelocity : glm::vec3{0.f};
    const float     dt      = static_cast<float>(host_frametime); // the game's time this frame (slowed)
    const float     maxStep = vr_timescale_hand_speed.value > 0.f ? vr_timescale_hand_speed.value * dt : 1e9f;
    const float     maxTurn = vr_timescale_hand_spin.value > 0.f ? vr_timescale_hand_spin.value * dt : 1e9f;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        Pose&   p = t.hands[h];
        Follow& f = slowHands.hand[h];
        if (!p.valid)
        {
            f.on                      = false;
            slowHands.controllerOn[h] = false;
            continue;
        }
        const glm::vec3 fromHead = p.position - head;
        if (!f.on)
        {
            f.pos = fromHead;
            f.rot = p.orientation;
            f.on  = true;
        }

        // Towards the controller, as fast as the slowed world lets it.
        const glm::vec3 d       = fromHead - f.pos;
        const float     len     = glm::length(d);
        const bool      limited = len > maxStep;
        const glm::vec3 step    = limited ? d * (maxStep / len) : d;
        f.pos += step;

        glm::vec3   axis;
        const float angle       = turnBetween(f.rot, p.orientation, axis);
        const bool  turnLimited = angle > maxTurn;
        f.rot = turnLimited ? glm::normalize(glm::slerp(f.rot, p.orientation, maxTurn / angle)) : p.orientation;

        // Its velocities in the game's time: the controller's, sped up as the world is slowed (a hand moved slowly
        // is a normal blow in the slowed world), or the head's and the most the follower moves.
        // The controller's own, before the hand is moved off it.
        Pose& own                 = slowHands.controller[h];
        own                       = p;
        slowHands.controllerOn[h] = true;
        if (p.velocityValid)
        {
            const float toGame    = 1.f / s;
            own.linearVelocity    = p.linearVelocity * toGame;
            own.gripVelocity      = p.gripVelocity * toGame;
            own.angularVelocity   = p.angularVelocity * toGame;
            const glm::vec3 moved = headVel * toGame + (dt > 0.f ? step / dt : glm::vec3{0.f});
            p.linearVelocity      = limited ? moved : p.linearVelocity * toGame;
            p.gripVelocity        = limited ? moved : p.gripVelocity * toGame;
            p.angularVelocity     = turnLimited ? axis * (dt > 0.f ? maxTurn / dt : 0.f) : p.angularVelocity * toGame;
        }
        const glm::vec3 drawn = head + f.pos;
        slowHands.lag[h]      = glm::length(p.position - drawn);
        p.position            = drawn;
        p.orientation         = f.rot;

        // Back at a time scale of 1 and caught up: the controller's own pose from the next frame on.
        if (s == 1.f && !limited && !turnLimited)
        {
            f.on = false;
        }
    }
}

// (menupause, his notes 2026-12-03) Whether the local game stands this frame: Host_ServerFrame's own rule for SV_Physics
// (`pause`, the runtime's menu, splitscreen's menus, a single player game's menu, console or chat unless the menu runs
// the game on), less the tools' holds (the ragdoll tool, Rig Studio, the harness's lockstep: their hands stay live).
// While it stands vr_gametime stands too, so every player-driven animation timed on it (swim strokes, melee swings and
// punches, kicks, reloads, the body's and hands' eases and IK goals) and the sounds they start hold, and go on from
// where they were when it runs again. Multiplayer's menu does not pause: unchanged.
static bool gamePaused(const svstatus::Status& host, int owner)
{
    const auto* net = seat::netIfMade(owner);
    if (!host.active || !net || net->cstatic.state != ca_connected)
    {
        return false;
    }
    return host.paused || VR_RuntimeMenuPause() || VR_SeatMenusPause() ||
           (host.capacity == 1 && key_dest != key_game && !VR_MenuRunsGame());
}

} // namespace qvr::timescale

// Host_AdvanceTime, after realtime advanced by dt: the time scale eased towards the one asked for (over
// vr_timescale_ramp seconds for the whole way from 1), bullet time's meter, and vr_gametime (the player's body's
// clock: slowed with the world, but not in Sandevistan).
extern "C" void VR_AdvanceTime(double dt)
{
    qvr::bullettime::advance(dt);
    qvr::bttrails::advance(dt); // bullet time's distortion trails (vr_bttrails.cpp)
    const auto  host      = qvr::svstatus::local();
    const float target    = qvr::timescale::wanted(host);
    const bool  fullSpeed = host.capacity == 1 && (qvr::vr_sandevistan.value != 0.f || qvr::bullettime::sandevistan());
    qvr::timescale::advance(dt, target, qvr::vr_timescale_ramp.value, fullSpeed, qvr::timescale::gamePaused(host, CL_SeatIndex()));
    if (!host.active)
    {
        qvr::timescale::resetOffset();
    }
}

extern "C" float VR_SndRate(void)
{
    return qvr::vr_timescale_sound.value != 0.f ? qvr::timescale::current() : 1.f;
}
