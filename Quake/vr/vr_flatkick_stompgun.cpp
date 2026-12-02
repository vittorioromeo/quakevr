// vr_flatkick_stompgun.cpp -- the held weapons through a flat stomp (stomphold; his words 2026-12-03, words_1203flat2
// item 6: "Stomping should raise the held weapon up a bit (smoothly and quickly), otherwise the knee can intersect with
// the gun. Please add cvars to tweak weapon position offset/rotations during both phases of the stomp animations, and
// blend everything nicely."; the offsets in vr_flatkick.cpp handsShift/handsTurn, Front Kick: Stomp: Weapon rows).
//
// vr_flat_kick_stomp_gun_test: vrtesthall, god, notarget, flat-screen. For each case (a nail pistol, a shotgun, two
// shotguns, the super shotgun's two-handed stance) the hands are given their weapons and wait until they hold still
// (the weapons there, the stance in or out, no hand moving); then, looking stompLook degrees down, the kick key stomps
// at nothing. Each frame of the stomp: the drawn knee's distance to every held gun (the line from its hand to its
// muzzle) and to each hand; the hands' shift and turn (handsShift, handsTurn) frame to frame. Checks: the knee never
// nearer a gun or a hand than kneeClear; through the hold the shift and the turn are the Raise rows' exactly; the
// offsets come in and go out with no jump (the first frame and the frame after the end each under a quarter of the
// peak, no frame's step over half of it). Each wait is a condition; one past giveUp frames is a FAIL "timed out". Ends
// "flat_kick_stomp_gun_test: N passed, M failed".

#include "vr_flatkick.hpp"
#include "q_limits.h"
#include "cvar_type.h"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "server.h"
#include "progs.h"
#include "vr_flatplay.hpp"
#include "vr_geom_closest.hpp"
#include "vr_flatsight.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_weapon_ids.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include <glm/vec2.hpp>

namespace qvr::flatkick
{
namespace
{

constexpr float stompGunLook   = 75.f;  // degrees down he looks for the stomps (the stomp test's)
constexpr float kneeClear      = 4.f;   // units: the knee's least way off a held gun's line or a hand
constexpr float stillStep      = 0.05f; // units a frame each hand moves at most to count as still
constexpr int   stillFrames    = 6;     // ... for this many frames in a row
constexpr int   stompGunGiveUp = 900;   // frames a wait may take before a FAIL "timed out"

struct GunCase
{
    const char* name;
    const char* setup;
    int         main;   // the main hand's weapon (STAT_QVR_WEAPON)
    int         off;    // the off hand's (STAT_QVR_WEAPON2); -1: empty
    bool        stance; // the two-handed stance fully in (else settled either way)
};

constexpr GunCase gunCases[] = {
    {"nail pistol", "impulse 81; wait; wait; vr_test_give_wid 29; impulse 149\n", WID_NAILPISTOL, -1, false},
    {"shotgun", "impulse 154\n", WID_SHOTGUN, -1, false},
    {"two shotguns", "impulse 81; wait; wait; impulse 174; wait; wait; impulse 154\n", WID_SHOTGUN, WID_SHOTGUN, false},
    {"super shotgun (two-handed stance)", "impulse 81; wait; wait; impulse 155\n", WID_SUPER_SHOTGUN, -1, true},
};
constexpr int gunCaseCount = static_cast<int>(sizeof(gunCases) / sizeof(gunCases[0]));

enum class GunStage
{
    Wait,  // the map
    Setup, // the case's weapons asked for
    Ready, // ... until they are held and the hands still
    Kick,  // the stomp asked until it starts
    Run,   // ... sampled until it is over (and one frame after)
    Done
};

struct GunTest
{
    bool      on{false};
    GunStage  stage{GunStage::Wait};
    int       which{0};
    int       frames{0};
    int       total{0};
    int       still{0};
    glm::vec3 lastHand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      wasStomp{false};
    bool      stomped{false}; // the case's kick was a stomp
    // The case's stomp: the knee's least distance (and the stage then), the shift's and the turn's peak, first frame,
    // largest step and the value on the frame after the end; through the hold the largest miss off the Raise rows.
    float          kneeMin{1e9f};
    int            kneeStage{0};
    glm::vec3      kneeRel{0.f}, muzzleRel{0.f}; // ... the knee and the muzzle off that hand then
    int            samples{0};
    bool           seen{false};
    glm::vec3      shift{0.f}, turn{0.f};
    float          shiftPeak{0.f}, turnPeak{0.f};
    float          shiftFirst{-1.f}, turnFirst{-1.f};
    float          shiftStep{0.f}, turnStep{0.f};
    float          shiftAfter{0.f}, turnAfter{0.f};
    float          holdMiss{0.f};
    int            holdFrames{0};
    float          rot0{0.f}, muz0{0.f}, rotHold{0.f}, muzHold{0.f}; // the main gun's pitches (gunPitches)
    testkit::Tally tally;
};

GunTest gunTst; // seat-shared: a test's own (one at a time)

void gunCheck(GunTest& t, bool ok, const char* what)
{
    if (t.tally.check(ok, "flat_kick_stomp_gun_test", what))
    {
        Con_Printf("flat_kick_stomp_gun_test: PASS %s\n", what);
    }
}

[[nodiscard]] bool gunHandsReady(const GunCase& c)
{
    const bool mainOk = cl.stats[protocol::STAT_QVR_WEAPON] == c.main && !flatsight::handEmpty(HAND_MAIN);
    const bool offOk  = c.off < 0 ? flatsight::handEmpty(HAND_OFF)
                                  : cl.stats[protocol::STAT_QVR_WEAPON2] == c.off && !flatsight::handEmpty(HAND_OFF);
    // (The stance's case in it fully; the others with it settled either way: a gun held looking down may raise it.)
    const float raw    = flatsight::stanceRaw();
    const bool  stance = c.stance ? raw >= 1.f : raw <= 0.f || raw >= 1.f;
    return mainOk && offOk && stance && !busy() && !flatplay::shoving(HAND_OFF) && !flatplay::shoving(HAND_MAIN);
}

// Hand `h`'s gun's muzzle as the pose holds it: the muzzle as the view last placed it in the hand's frame
// (flatsight::muzzleInHand), on the hand's pose now (s.muzzle is the shot's, on the crosshair's line). False: none known.
[[nodiscard]] bool drawnMuzzle(const hands::State& s, int h, glm::vec3& out)
{
    glm::vec3 tip{0.f}, f, r, u;
    if (flatsight::handEmpty(h) || !flatsight::muzzleInHand(h, tip))
    {
        return false;
    }
    hands::angleVectors(s.rot[h], f, r, u);
    out = s.pos[h] + f * tip.x + r * tip.y + u * tip.z;
    return true;
}

// The main hand's pitch (up +, degrees) and its muzzle line's (`muzzle`), as the pose left them.
[[nodiscard]] float gunPitches(float& muzzle)
{
    const hands::State& s = hands::current();
    glm::vec3           at{0.f};
    const glm::vec3     d = drawnMuzzle(s, HAND_MAIN, at) ? at - s.pos[HAND_MAIN] : glm::vec3{1.f, 0.f, 0.f};
    muzzle                = glm::degrees(za::atan2(d.z, glm::length(glm::vec2{d.x, d.y})));
    return -s.rot[HAND_MAIN].x;
}

// The raised knee against the held guns and the hands; the offsets' run (the hold against the Raise rows).
void sampleGun(GunTest& t, int stage)
{
    const hands::State& s = hands::current();
    Posed               ps;
    if (stage > 0 && posed(ps))
    {
        for (int h = 0; h < HAND_COUNT; h++)
        {
            float      d = glm::distance(ps.kneeAt, s.pos[h]);
            glm::vec3  muzzle{0.f};
            const bool gun = drawnMuzzle(s, h, muzzle);
            if (gun)
            {
                d = za::min(d, geom::segmentDistance(ps.kneeAt, s.pos[h], muzzle));
            }
            if (d < t.kneeMin)
            {
                t.kneeMin   = d;
                t.kneeStage = stage;
                t.kneeRel   = ps.kneeAt - s.pos[h];
                t.muzzleRel = gun ? muzzle - s.pos[h] : glm::vec3{0.f};
            }
        }
        t.samples++;
    }
    const glm::vec3 shift     = handsShift(HAND_MAIN);
    const glm::vec3 turn      = handsTurn();
    const float     shiftStep = t.seen ? glm::distance(shift, t.shift) : 0.f;
    const float     turnStep  = t.seen ? glm::distance(turn, t.turn) : 0.f;
    if (stage > 0)
    {
        if (!t.seen)
        {
            t.shiftFirst = glm::length(shift);
            t.turnFirst  = glm::length(turn);
        }
        t.shiftPeak = za::max(t.shiftPeak, glm::length(shift));
        t.turnPeak  = za::max(t.turnPeak, glm::length(turn));
        t.shiftStep = za::max(t.shiftStep, shiftStep);
        t.turnStep  = za::max(t.turnStep, turnStep);
        if (stage == 2)
        {
            t.rotHold = gunPitches(t.muzHold);
            // (Through the hold the body's chamber share is 1 and its stamp share 0: the Raise rows as they are.)
            const glm::vec3 fwd{za::cos(glm::radians(cl.viewangles[YAW])), za::sin(glm::radians(cl.viewangles[YAW])), 0.f};
            const glm::vec3 right{fwd.y, -fwd.x, 0.f};
            const glm::vec3 wantShift = fwd * vr_flat_kick_stomp_gun_fwd_raise.value +
                                        right * vr_flat_kick_stomp_gun_side_raise.value +
                                        glm::vec3{0.f, 0.f, vr_flat_kick_stomp_gun_up_raise.value};
            const glm::vec3 wantTurn{vr_flat_kick_stomp_gun_pitch_raise.value,
                                     vr_flat_kick_stomp_gun_yaw_raise.value,
                                     vr_flat_kick_stomp_gun_roll_raise.value};
            t.holdMiss = za::max(t.holdMiss, za::max(glm::distance(shift, wantShift), glm::distance(turn, wantTurn)));
            t.holdFrames++;
        }
        t.seen = true;
    }
    else if (t.seen)
    {
        // (The frame after the end: back to none, its last step counted.)
        t.shiftAfter = glm::length(shift);
        t.turnAfter  = glm::length(turn);
        t.shiftStep  = za::max(t.shiftStep, shiftStep);
        t.turnStep   = za::max(t.turnStep, turnStep);
    }
    t.shift = shift;
    t.turn  = turn;
}

void caseChecks(GunTest& t, const GunCase& c)
{
    Con_Printf(
        "flat_kick_stomp_gun_test: %s: stomp %d, %d frames; the knee at least %.2f u off a gun or a hand (stage %d; the knee "
        "%.1f %.1f %.1f, the muzzle %.1f %.1f %.1f off the hand); the "
        "shift's peak %.2f u, first %.2f, largest step %.2f, after %.2f; the turn's peak %.2f deg, first %.2f, largest "
        "step %.2f, after %.2f; the hold %d frames, %.3f off the Raise rows; the main gun's pitch "
        "(hand, muzzle line; up +) %.1f %.1f before, %.1f %.1f at the hold\n",
        c.name,
        t.stomped ? 1 : 0,
        t.samples,
        t.kneeMin,
        t.kneeStage,
        t.kneeRel.x,
        t.kneeRel.y,
        t.kneeRel.z,
        t.muzzleRel.x,
        t.muzzleRel.y,
        t.muzzleRel.z,
        t.shiftPeak,
        t.shiftFirst,
        t.shiftStep,
        t.shiftAfter,
        t.turnPeak,
        t.turnFirst,
        t.turnStep,
        t.turnAfter,
        t.holdFrames,
        t.holdMiss,
        t.rot0,
        t.muz0,
        t.rotHold,
        t.muzHold);
    gunCheck(t, t.stomped && t.samples > 0, va("%s: looking down the kick key stomps (the knee drawn)", c.name));
    gunCheck(t,
             t.samples > 0 && t.kneeMin >= kneeClear,
             va("%s: the knee stays at least %g u off every held gun and hand", c.name, kneeClear));
    gunCheck(t, t.holdFrames > 0 && t.holdMiss < 0.05f, va("%s: through the hold the weapons sit at the Raise rows", c.name));
    // (The drawn gun turns with the pose's hand: its muzzle line tilts up by at least half of Weapon Pitch Up (Raise);
    // the hand's turn is about its own left, the line's pitch about the world's level.)
    const float pitchRaise = vr_flat_kick_stomp_gun_pitch_raise.value;
    gunCheck(t,
             za::abs(pitchRaise) < 1.f ||
                 (t.muzHold - t.muz0) * (pitchRaise > 0.f ? 1.f : -1.f) >= 0.5f * za::abs(pitchRaise),
             va("%s: through the hold the gun's muzzle tilts with Weapon Pitch Up (Raise)", c.name));
    const auto smooth = [](float peak, float first, float step, float after)
    { return peak < 1e-3f || (first <= 0.25f * peak && after <= 0.25f * peak && step <= 0.5f * peak); };
    gunCheck(t,
             smooth(t.shiftPeak, t.shiftFirst, t.shiftStep, t.shiftAfter) &&
                 smooth(t.turnPeak, t.turnFirst, t.turnStep, t.turnAfter),
             va("%s: the weapons' lift and turn blend in and out (no frame jumps)", c.name));
}

void resetCase(GunTest& t)
{
    const testkit::Tally tally = t.tally;
    const int            which = t.which;
    const int            total = t.total;
    t                          = GunTest{};
    t.on                       = true;
    t.tally                    = tally;
    t.which                    = which;
    t.total                    = total;
    t.stage                    = GunStage::Setup;
}

void gunStep(GunTest& t)
{
    const GunCase& c = gunCases[t.which];
    t.frames++;
    if (t.stage == GunStage::Ready || t.stage == GunStage::Kick || t.stage == GunStage::Run)
    {
        cl.viewangles[PITCH] = stompGunLook;
    }
    switch (t.stage)
    {
        case GunStage::Wait:
            if (progs::localPlayer() && cl.onground && t.frames > 2)
            {
                t.stage  = GunStage::Setup;
                t.frames = 0;
            }
            return;
        case GunStage::Setup:
            Cbuf_AddText(c.setup);
            t.stage  = GunStage::Ready;
            t.frames = 0;
            t.still  = 0;
            return;
        case GunStage::Ready:
        {
            const hands::State& s     = hands::current();
            const bool          moved = glm::distance(s.pos[0], t.lastHand[0]) > stillStep ||
                                        glm::distance(s.pos[1], t.lastHand[1]) > stillStep;
            glm::vec3           muzzle{0.f};
            t.lastHand[0] = s.pos[0];
            t.lastHand[1] = s.pos[1];
            t.still       = gunHandsReady(c) && !moved && drawnMuzzle(s, HAND_MAIN, muzzle) ? t.still + 1 : 0;
            if (t.still >= stillFrames)
            {
                t.stage  = GunStage::Kick;
                t.frames = 0;
                return;
            }
            break;
        }
        case GunStage::Kick:
            if (busy())
            {
                t.stomped = stomping();
                t.rot0    = gunPitches(t.muz0);
                t.stage   = GunStage::Run;
                t.frames  = 0;
                sampleGun(t, stompStage());
                return;
            }
            Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            break;
        case GunStage::Run:
        {
            const int stage = stompStage();
            sampleGun(t, stage);
            if (stage == 0 && !busy())
            {
                caseChecks(t, c);
                t.which++;
                if (t.which >= gunCaseCount)
                {
                    t.stage = GunStage::Done;
                    return;
                }
                resetCase(t);
                return;
            }
            break;
        }
        case GunStage::Done:
            return;
    }
    if (t.frames > stompGunGiveUp)
    {
        const hands::State& s = hands::current();
        gunCheck(t,
                 false,
                 va("%s: timed out (stage %d; weapons %d %d, empty %d %d, stance %.2f, busy %d, muzzle %d, moved %.3f %.3f)",
                    c.name,
                    static_cast<int>(t.stage),
                    cl.stats[protocol::STAT_QVR_WEAPON],
                    cl.stats[protocol::STAT_QVR_WEAPON2],
                    flatsight::handEmpty(HAND_MAIN) ? 1 : 0,
                    flatsight::handEmpty(HAND_OFF) ? 1 : 0,
                    flatsight::stanceRaw(),
                    busy() ? 1 : 0,
                    s.muzzleValid[HAND_MAIN] ? 1 : 0,
                    glm::distance(s.pos[0], t.lastHand[0]),
                    glm::distance(s.pos[1], t.lastHand[1])));
        t.stage = GunStage::Done;
    }
}

void stompGunTest_f()
{
    gunTst    = GunTest{};
    gunTst.on = true;
    Con_Printf("flat_kick_stomp_gun_test: started\n");
}

} // namespace

void stompGunTestInit()
{
    Cmd_AddCommand("vr_flat_kick_stomp_gun_test", stompGunTest_f); // Debug > Tests (stomphold)
}

void stompGunTestFrame()
{
    GunTest& t = gunTst;
    if (!t.on || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    if (++t.total > stompGunGiveUp * 8)
    {
        gunCheck(t, false, "timed out (the whole test)");
        t.stage = GunStage::Done;
    }
    else
    {
        gunStep(t);
    }
    if (t.stage == GunStage::Done)
    {
        cl.viewangles[PITCH] = 0.f;
        t.tally.verdict("flat_kick_stomp_gun_test");
        t.on = false;
    }
}

} // namespace qvr::flatkick
