// vr_flatreload.cpp -- flatscreen play's reload as drawn (his words 2026-11-08: "procedurally animate the hand holding it to
// bring it to the closest hip holster, both via translation and rotation (~90 degrees downwards), and then bringing it back
// into its normal pose"; docs/vr-port/FLATPLAY.md, "Reloading").
//
// The game decides (QC vr_flatreload.qc): R (vr_flat_key_reload, sent here as impulse 55) or an empty clip
// (vr_flat_autoreload) starts a hand's trip, the rounds go in at the hip, and the trip's bit (STAT_QVR_FLATRELOAD) stays up
// for vr_flat_reload_down + _hold + _up seconds. This file draws it: each hand's share of the way to the hip rises over
// vr_flat_reload_down from the frame the bit comes up, holds through vr_flat_reload_hold, and falls over vr_flat_reload_up
// (at once when the bit drops early: the weapon changed). The hip is the nearer of the two hip holsters to the hand when
// the trip starts (its own side, as the hands rest). The pose made is the game's too: the server sees the hand at the
// holster, and the flat-screen gate there (vr_wpnholster.qc vr_flatreload_go) keeps that from reloading anything itself.
//
// vr_flat_reload_debug 1 prints the trip's steps (flatreload: ...); vr_flatreload_report each hand's state;
// vr_flat_reload_pose 0..1 holds the main hand that far along the way without a reload (the tests: a hand at the holster
// that must not reload).

#include "vr_flatreload.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"

#include "vr_api_host.h"
#include "vr_body.hpp"
#include "vr_client.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_twohand.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_reload.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "vr_hands.hpp"
#include "vr_seat.hpp"
#include "vr_geom.hpp"
#include "vr_protocol.hpp"
#include "vr_toolgun.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
extern "C" int Key_StringToKeynum(const char* str); // keys.c

namespace qvr::flatreload
{

namespace
{

// Each hand's trip as drawn (no function-local statics: a named file-scope struct, CODE_STYLE.md).
struct Trip
{
    bool   bit{false};          // the server's bit, last frame
    double startAt{-1e9};       // when it came up (vr_gametime)
    float  amount{0.f};         // the share of the way to the hip, before its ease (0 at the pose, 1 at the hip)
    int    hip{body::RightHip}; // the hip holster it goes to (chosen at the start)
    bool   chooseHip{false};    // choose it at the next pose (the hand's place as the trip starts)
    bool   arrived{false};      // printed its arrival (vr_flat_reload_debug)
    bool   dual{false};         // a dual reload's trip (to the server's holster, its own times) until back in its pose
    float  hipGap{0.f};         // the game hand's distance from its holster at its last pose, and its pitch
    float  pitch{0.f};
};

// Each hand's gun drawn open (his words 2026-11-10: "When the super shotgun is broken open in flatscreen automatically,
// can you also smoothly adjust the pitch/yaw/roll of the gun at the same time to give it a more natural pose?"): the
// super shotgun broken open (its weapon flag) or the revolver's cylinder out (its stat), as the server says.
struct OpenPose
{
    float     amount{0.f}; // the share of the open pose, before its ease
    int       kind{0};     // 0 none yet, 1 the super shotgun's tunables, 2 the revolver's (kept while it eases out)
    bool      open{false}; // last frame
    double    since{-1e9}; // when it opened or shut (vr_gametime)
    glm::vec3 rot{0.f};    // what it added last frame (the report: pitch, yaw, roll)
    glm::vec3 move{0.f};   // and its move (forward, up, outward)
};

struct ReloadState
{
    Trip     trip[2];
    OpenPose openPose[2];
    bool     keyDown{false};      // R, last frame
    bool     ammoDown{false};     // N (vr_flat_key_ammo), last frame
    int      lastHand{HAND_MAIN}; // the hand that attacked last (N's hand when both hold a weapon)
    int      presses{0};
    double   lastTime{-1e9};
    // rsdual's check (vr_flat_reload_debug): the dual reload's plan as last seen, its frames with a hand on a two-handed grip.
    bool  plan{false};
    int   planGrip{0};
    float planMost[4]{}; // the most of the look, the pin, the stance and the hold
};

// splitscreen (SPLITSCREEN.md, phase 4a): the current seat's (seat::Part::FlatReload)
[[nodiscard]] ReloadState& rs()
{
    return seat::part<ReloadState>(seat::current(), seat::Part::FlatReload);
}

[[nodiscard]] float downTime()
{
    return za::max(0.05f, vr_flat_reload_down.value);
}

[[nodiscard]] float holdTime()
{
    return za::max(0.f, vr_flat_reload_hold.value);
}

[[nodiscard]] float upTime()
{
    return za::max(0.05f, vr_flat_reload_up.value);
}

// The dual reload's trips (dualreload; QC vr_flatdualreload.qc): the server's times, / the reload speed.
[[nodiscard]] float dualSpeed()
{
    return za::clamp(vr_reload_speed.value, 0.5f, 3.f);
}

[[nodiscard]] float dualDownTime()
{
    return za::max(0.05f, vr_flat_dual_reload_down.value) / dualSpeed();
}

[[nodiscard]] float dualUpTime()
{
    return za::max(0.05f, vr_flat_dual_reload_up.value) / dualSpeed();
}

// STAT_QVR_FLATRELOAD's dual reload bits: 128 the off hand on a trip, 256 the main; the holster * 512 the off hand's, *
// 4096 the main hand's (0 .. 5: body::Holster).
constexpr int dualTripBit          = 128;
constexpr int dualHolsterShiftOff  = 9;
constexpr int dualHolsterShiftMain = 12;

[[nodiscard]] float share(int h)
{
    float a = rs().trip[h].amount;
    if (h == HAND_MAIN && vr_flat_reload_pose.value >= 0.f)
    {
        a = za::max(a, za::clamp(vr_flat_reload_pose.value, 0.f, 1.f)); // (the tests' hand held at the holster)
    }
    return geom::smooth01(a);
}

[[nodiscard]] const char* handName(int h)
{
    return h == HAND_MAIN ? "main" : "off";
}

constexpr int weaponFlagSsgOpen = 32;     // QC's QVR_WPNFLAG_SSG_OPEN (vr_defs.qc)
constexpr int rvOpenBit         = 4096;   // STAT_QVR_REVOLVER's cylinder swung out (QC vr_revolver.qc .vr_rv_hud)
constexpr int rvHeldBit         = 131072; // and a revolver in that hand

// What hand `h`'s gun is drawn open as now (0 shut, 1 the super shotgun broken open, 2 the revolver's cylinder out).
[[nodiscard]] int openKind(int h)
{
    const bool main = h == HAND_MAIN;
    const int  rv   = cl.stats[main ? protocol::STAT_QVR_REVOLVER : protocol::STAT_QVR_REVOLVER2];
    if ((rv & rvHeldBit) && (rv & rvOpenBit))
    {
        return 2;
    }
    const int flags = cl.stats[main ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return (flags & weaponFlagSsgOpen) ? 1 : 0;
}

struct OpenTune
{
    float pitch, yaw, roll, fwd, up, out, in, back;
};

[[nodiscard]] OpenTune openTune(int kind)
{
    if (kind == 2)
    {
        return {vr_flat_rv_open_pitch.value,
                vr_flat_rv_open_yaw.value,
                vr_flat_rv_open_roll.value,
                vr_flat_rv_open_fwd.value,
                vr_flat_rv_open_up.value,
                vr_flat_rv_open_out.value,
                vr_flat_rv_open_in_time.value,
                vr_flat_rv_open_out_time.value};
    }
    return {vr_flat_ssg_open_pitch.value,
            vr_flat_ssg_open_yaw.value,
            vr_flat_ssg_open_roll.value,
            vr_flat_ssg_open_fwd.value,
            vr_flat_ssg_open_up.value,
            vr_flat_ssg_open_out.value,
            vr_flat_ssg_open_in_time.value,
            vr_flat_ssg_open_out_time.value};
}

void flatreloadReport_f()
{
    const int bits = cl.stats[protocol::STAT_QVR_FLATRELOAD];
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        const Trip& t = rs().trip[h];
        Con_Printf("flatreload: %s hand: server %d, share %.2f, hip %s, %.1f units from it, pitch %.1f, hotspot %d; R presses %d\n",
                   handName(h),
                   (bits >> h) & 1,
                   share(h),
                   t.hip == body::LeftHip ? "left" : "right",
                   t.hipGap,
                   t.pitch,
                   hands::current().hotspot[h],
                   rs().presses);
        const OpenPose& o = rs().openPose[h];
        Con_Printf("flatreload: %s hand: open %d kind %d share %.2f, turned %.1f %.1f %.1f, moved %.1f %.1f %.1f\n",
                   handName(h),
                   o.open ? 1 : 0,
                   o.kind,
                   geom::smooth01(o.amount),
                   o.rot.x,
                   o.rot.y,
                   o.rot.z,
                   o.move.x,
                   o.move.y,
                   o.move.z);
    }
}

// rsdual's check (vr_flat_reload_debug; dualreload_test.sh, dualreload_check.py): while the dual reload's plan is on,
// any frame with a hand on a two-handed grip -- the stance's look or turn, the grip's pin, vr_twohand's hold -- said at
// once (its first), and the count when the plan ends. Last frame's pose (flatsight and twohand run after this).
void planCheck(int bits)
{
    const bool plan = (bits & protocol::FLATRELOAD_DUALPLAN) != 0;
    if (!vr_flat_reload_debug.value)
    {
        rs().plan = plan;
        return;
    }
    if (plan && !rs().plan)
    {
        rs().planGrip    = 0;
        rs().planMost[0] = rs().planMost[1] = rs().planMost[2] = rs().planMost[3] = 0.f;
        Con_Printf("flat dual reload: client: plan on (one-handed till it ends)\n");
    }
    if (!plan && rs().plan)
    {
        Con_Printf("flat dual reload: client: plan off, %d frames on a two-handed grip (most: look %.2f pin %.2f stance %.2f hold %.0f)\n",
                   rs().planGrip,
                   rs().planMost[0],
                   rs().planMost[1],
                   rs().planMost[2],
                   rs().planMost[3]);
    }
    rs().plan = plan;
    if (!plan)
    {
        return;
    }
    bool any = false;
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        const float share[4] = {flatsight::lookShare(h),
                                flatsight::pinShare(h),
                                flatsight::stanceShare(h),
                                twohand::helping(h) ? 1.f : 0.f};
        const float most     = za::max(za::max(share[0], share[1]), za::max(share[2], share[3]));
        if (most <= 0.f)
        {
            continue;
        }
        if (rs().planGrip == 0 && !any)
        {
            Con_Printf("flat dual reload: client: 2H grip in the plan: %s hand look %.3f pin %.3f stance %.3f hold %.0f (trips %d)\n",
                       handName(h),
                       share[0],
                       share[1],
                       share[2],
                       share[3],
                       (bits >> 7) & 3);
        }
        any = true;
        for (int i = 0; i < 4; i++)
        {
            rs().planMost[i] = za::max(rs().planMost[i], share[i]);
        }
    }
    rs().planGrip += any ? 1 : 0;
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flatreload_report", flatreloadReport_f);
}

void openFrame(float dt); // (below)

void frame(bool on)
{
    double dt     = rs().lastTime > -1e8 ? vr_gametime - rs().lastTime : 0.0;
    rs().lastTime = vr_gametime;
    dt            = za::clamp(dt, 0.0, 0.1);
    if (!on)
    {
        rs() = ReloadState{};
        return;
    }
    openFrame(static_cast<float>(dt));

    // R: the game reloads every hand whose gun can take rounds (QC VR_FlatReload_Key).
    const bool down = key_dest == key_game && flatplay::keyHeld(vr_flat_key_reload);
    if (down && !rs().keyDown)
    {
        rs().presses++;
        Cbuf_InsertText("impulse 55\n");
        if (vr_flat_reload_debug.value)
        {
            Con_Printf("flatreload: %s: reload\n", vr_flat_key_reload.string);
        }
    }
    rs().keyDown = down;

    // N: a hand's weapon to its other ammo, or its grip flipped when it has none (impulse 43 main / 42 off: the
    // headset's weapon buttons, QC VR_Impulse_WeaponButton). The hand: the only one holding a weapon (the left alone
    // works too); with a weapon in both, the one that attacked last (the main hand at first). Not with the toolgun in
    // hand: N is its adjust key there (vr_flat_key_toolgun_adjust).
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        if (client::attacking(h))
        {
            rs().lastHand = h;
        }
    }
    const bool ammoDown = key_dest == key_game && flatplay::keyHeld(vr_flat_key_ammo);
    if (ammoDown && !rs().ammoDown && toolgun::heldHand() != HAND_MAIN)
    {
        const bool mainHolds = flatplay::heldIn(HAND_MAIN) >= 0;
        const bool offHolds  = flatplay::heldIn(HAND_OFF) >= 0;
        const int  hand      = mainHolds && offHolds ? rs().lastHand : (offHolds ? HAND_OFF : HAND_MAIN);
        Cbuf_InsertText(hand == HAND_OFF ? "impulse 42\n" : "impulse 43\n");
        if (vr_flat_reload_debug.value)
        {
            Con_Printf("flatreload: %s: next ammo type / flip grip, %s hand\n", vr_flat_key_ammo.string, handName(hand));
        }
    }
    rs().ammoDown = ammoDown;

    const int bits = cl.stats[protocol::STAT_QVR_FLATRELOAD];
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        Trip&      t     = rs().trip[h];
        const bool timed = ((bits >> h) & 1) != 0 && ((bits >> (h + 2)) & 1) == 0; // (bits 2, 3: in place, no trip)
        const bool dual = (bits & (dualTripBit << h)) != 0; // (dualreload: to a holster, the gun put in or drawn there)
        const bool bit  = timed || dual;
        if (bit && !t.bit)
        {
            t.startAt = vr_gametime;
            t.arrived = false;
            if (t.amount <= 0.f)
            {
                t.chooseHip = true;
            }
            if (vr_flat_reload_debug.value)
            {
                Con_Printf("flatreload: %s hand: the trip starts\n", handName(h));
            }
        }
        if (!bit && t.bit && vr_flat_reload_debug.value)
        {
            Con_Printf("flatreload: %s hand: the server's trip ends (%.2f s)\n", handName(h), vr_gametime - t.startAt);
        }
        t.bit = bit;
        if (dual)
        {
            t.dual      = true;
            t.chooseHip = false;
            t.hip       = za::clamp((bits >> (h == HAND_MAIN ? dualHolsterShiftMain : dualHolsterShiftOff)) & 7,
                                    0,
                                    static_cast<int>(body::HolsterCount) - 1);
        }
        if (h == HAND_MAIN && vr_flat_reload_pose.value > 0.f && t.amount <= 0.f)
        {
            t.chooseHip = true; // (the tests' hand held at the holster: its hip chosen as a trip's would be)
        }
        const double since  = vr_gametime - t.startAt;
        const bool   toHip  = dual || (bit && since < static_cast<double>(downTime() + holdTime()) - 1e-4);
        const float  before = t.amount;
        if (dt > 0.0)
        {
            const float step = static_cast<float>(dt);
            t.amount         = toHip ? za::min(1.f, t.amount + step / (t.dual ? dualDownTime() : downTime()))
                                     : za::max(0.f, t.amount - step / (t.dual ? dualUpTime() : upTime()));
        }
        if (!bit && t.amount <= 0.f)
        {
            t.dual = false;
        }
        if (vr_flat_reload_debug.value)
        {
            if (t.amount >= 1.f && before < 1.f)
            {
                Con_Printf("flatreload: %s hand at the hip (%.2f s): %.1f units from the %s hip holster, pitch %.1f\n",
                           handName(h),
                           since,
                           t.hipGap,
                           t.hip == body::LeftHip ? "left" : "right",
                           t.pitch);
            }
            if (t.amount <= 0.f && before > 0.f)
            {
                Con_Printf("flatreload: %s hand back in its pose (%.2f s)\n", handName(h), since);
            }
        }
    }
    planCheck(bits);
}

// Each frame (from frame): each hand's open pose eased in over its In Time while the server says the gun is open, out
// over its Out Time once it is shut.
void openFrame(float dt)
{
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        OpenPose& o    = rs().openPose[h];
        const int kind = openKind(h);
        // (reloadstudio2: not while a procedural reload poses that gun, its keys' tilt alone, as the Reload Studio's lock shows it:
        // the revolver's open pose on top of it put the free hand 19 units and 45 degrees off the studio's at the take.)
        const bool open = kind != 0 && !flatprocreload::posesGun(h);
        if (open)
        {
            o.kind = kind;
        }
        if (open != o.open)
        {
            o.open  = open;
            o.since = vr_gametime;
            if (vr_flat_reload_debug.value)
            {
                Con_Printf("flatreload: %s hand: the gun %s\n", handName(h), open ? "opens" : "shuts");
            }
        }
        if (o.kind == 0)
        {
            continue;
        }
        const OpenTune t      = openTune(o.kind);
        const float    before = o.amount;
        o.amount              = open ? za::min(1.f, o.amount + dt / za::max(0.02f, t.in))
                                     : za::max(0.f, o.amount - dt / za::max(0.02f, t.back));
        // (reloadstudio5: a procedural reload posing the gun took the open pose over as its first key's start, eased
        // out by that key as the Reload Studio shows it: not eased out here as well, on its own clock.)
        o.amount = flatprocreload::posesGun(h) ? 0.f : o.amount;
        if (vr_flat_reload_debug.value)
        {
            if (o.amount >= 1.f && before < 1.f)
            {
                Con_Printf("flatreload: %s hand in its open pose (%.2f s)\n", handName(h), vr_gametime - o.since);
            }
            if (o.amount <= 0.f && before > 0.f)
            {
                Con_Printf("flatreload: %s hand out of its open pose (%.2f s)\n", handName(h), vr_gametime - o.since);
            }
        }
    }
}

void apply(hands::State& s)
{
    // The open gun's pose first (the trip to the hip, below, goes on from it): turned and moved in the body's frame,
    // the yaw, roll and outward move mirrored for the left hand (the off hand).
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        OpenPose& o = rs().openPose[h];
        o.rot = o.move = glm::vec3{0.f};
        // (reloadstudio5: not under a procedural reload's pose, which took it over: the frame it starts, too.)
        if (o.amount <= 0.f || o.kind == 0 || flatprocreload::posesGun(h))
        {
            continue;
        }
        glm::vec3 move;
        openPoseOf(h, o.kind, o.amount, o.rot, move);
        const float side    = h == HAND_MAIN ? 1.f : -1.f;
        o.move              = glm::vec3{move.x, move.z, side * move.y}; // (forward, up, out: the report's)
        const float     yaw = glm::radians(s.bodyYaw);
        const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f};
        const glm::vec3 right{za::sin(yaw), -za::cos(yaw), 0.f};
        s.rot[h] += o.rot;
        s.pos[h] += fwd * move.x + right * move.y + glm::vec3{0.f, 0.f, move.z};
    }
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        Trip&       t = rs().trip[h];
        const float a = share(h);
        if (a <= 0.f)
        {
            continue;
        }
        if (t.chooseHip)
        {
            // The nearer hip holster to the hand where its trip starts (its own side, as the hands rest).
            const glm::vec3 left  = body::holsterPosition(s, body::LeftHip);
            const glm::vec3 right = body::holsterPosition(s, body::RightHip);
            t.hip = glm::distance(s.pos[h], left) < glm::distance(s.pos[h], right) ? body::LeftHip : body::RightHip;
            t.chooseHip = false;
        }
        const glm::vec3 hip = body::holsterPosition(s, static_cast<body::Holster>(t.hip));
        s.pos[h] += (hip - s.pos[h]) * a;
        // Turned muzzle-down (pitch: positive is down), its roll levelled; its yaw stays the body's way.
        const float angle = za::clamp(vr_flat_reload_angle.value, 0.f, 150.f);
        s.rot[h].x += (angle - s.rot[h].x) * a;
        s.rot[h].y += geom::yawDelta(s.bodyYaw, s.rot[h].y) * a;
        s.rot[h].z -= s.rot[h].z * a;
        t.hipGap = glm::distance(s.pos[h], hip);
        t.pitch  = s.rot[h].x;
    }
}

bool busy(int h)
{
    return h >= 0 && h < 2 && (rs().trip[h].bit || rs().trip[h].amount > 0.f);
}

bool dualPlan()
{
    return flatplay::active() && (cl.stats[protocol::STAT_QVR_FLATRELOAD] & protocol::FLATRELOAD_DUALPLAN) != 0;
}

float openShare(int h)
{
    return h >= 0 && h < 2 ? geom::smooth01(rs().openPose[h].amount) : 0.f;
}

void openPoseOf(int h, int kind, float amount, glm::vec3& rot, glm::vec3& move)
{
    rot = move    = glm::vec3{0.f};
    const float a = geom::smooth01(za::clamp(amount, 0.f, 1.f));
    if (kind == 0 || a <= 0.f)
    {
        return;
    }
    const OpenTune t    = openTune(kind);
    const float    side = h == HAND_MAIN ? 1.f : -1.f; // (yaw grows to the left: the right hand turns in by +yaw)
    rot                 = glm::vec3{t.pitch, side * t.yaw, side * t.roll} * a;
    move                = glm::vec3{t.fwd, side * t.out, t.up} * a;
}

int openPoseNow(int h, float& amount)
{
    amount = h >= 0 && h < 2 ? rs().openPose[h].amount : 0.f;
    return h >= 0 && h < 2 && amount > 0.f ? rs().openPose[h].kind : 0;
}

} // namespace qvr::flatreload
