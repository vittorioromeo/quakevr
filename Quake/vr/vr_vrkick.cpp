// vr_vrkick.cpp -- the kick with a headset (vrkick; his words 2026-12-02, vrtesthall_2026-12-02_17-33-33: "Could you
// also make the kick available in VR as well? I don't know what the default binding should be. Maybe pressing the right
// thumbstick would be a good one. ... It should behave pretty much the same as it does in flat screen. If I'm looking
// almost straight up, it should be a front kick. If I'm jumping, it should be a jump kick. If I'm looking mostly down,
// then it should be a stomp.").
//
// The input only: flatkick::press's kick runs as flat play's does (its leg, trunk and blow on the server: impulse 19 or
// 114), its kind by the head (vr_flat_kick_stomp_pitch looking down: a stomp) and the ground (in the air: a jumping
// kick). The right stick's press is the main hand's reload (+reloadmain) in the shipped VR bindings, so the default is
// the turning stick flicked straight up on foot (vr_kick_button 1: +moveup does nothing there); vr_kick_button 2 makes
// the right stick's press the kick instead of its key, and vr_kick binds it to any key.
//
// vr_kick_test (Debug > Tests; headset only): vr_kick_button's default and vr_kick there; then, from the turning stick
// flicked up (vr_mock_stick), a front kick with the head level and looking up, a stomp looking down and a jumping kick
// in a jump (vr_mock_button's A): each its kind, its leg posed on the drawn body (chambered), the game's blow sent (the
// kick's or the stomp's count up). Ends "vr_kick_test: N passed, M failed".
#include "vr_flatkick.hpp"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_k.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "server.h"
#include "vr_hand.hpp"
#include "vr_main.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::flatkick
{
namespace
{

static constexpr float upCone      = 25.f; // degrees off straight up the flick may be
static constexpr float upThreshold = 0.8f; // of the stick's reach, up, to kick
static constexpr float upHeld      = 0.5f; // ... held over this (the flick's +moveup kept off until it is let go)
static constexpr float armedUnder  = 0.3f; // back in the middle: the next flick may kick
static constexpr float radToDeg    = 57.2957795f;

// The flick's state: armed back in the middle, held while up.
struct StickUp
{
    bool armed{true};
    bool held{false};
};
StickUp stickUp;                  // seat-shared: the headset's turning stick (one headset)
bool    pressTaken[HAND_COUNT]{}; // seat-shared: the stick press taken by vr_kick_button 2 (its letting go too)

// vr_kick: the kick, from any key's bind (and the console).
void kick_f()
{
    press("vr_kick");
}

// vr_kick_test's cases: the head's pitch (down +; the stomp's: past vr_flat_kick_stomp_pitch), in a jump.
enum class Kind
{
    Front,
    Stomp,
    Jump
};
struct Case
{
    const char* name;
    float       pitch;
    Kind        kind;
};
const Case           cases[]      = {{"level", 0.f, Kind::Front},
                                     {"looking up", -60.f, Kind::Front},
                                     {"looking down", -1.f, Kind::Stomp}, // (-1: vr_flat_kick_stomp_pitch + 10)
                                     {"in a jump", 0.f, Kind::Jump}};
static constexpr int caseCount    = static_cast<int>(sizeof(cases) / sizeof(cases[0]));
static constexpr int settleFrames = 8;   // frames on the ground, the kick ready, the head turned, before a press
static constexpr int giveUp       = 720; // frames any one case may take (10 s of game time)

enum class Stage
{
    Wait,   // the map, him there
    Settle, // the head turned, on the ground, the last kick over
    Rise,   // jumped (the jump case): until off the ground
    Press,  // the stick flicked up until the kick runs
    Run,    // the kick running: its kind, its leg
    Done
};

struct VrTest
{
    bool           on{false};
    Stage          stage{Stage::Wait};
    int            c{0};      // the case
    int            frames{0}; // in this stage
    int            total{0};  // in this case
    float          button{1.f};
    bool           seenJump{false}, seenStomp{false}, legSeen{false};
    float          chamberMax{0.f};
    int            kicksWas{0}, stompsWas{0};
    testkit::Tally tally;
};
VrTest vt; // seat-shared: the one test

void vrCheck(bool ok, const char* what)
{
    vt.tally.check(ok, "vr_kick_test", what);
}

[[nodiscard]] float casePitch(const Case& k)
{
    return k.pitch >= 0.f || k.kind != Kind::Stomp ? k.pitch : za::min(vr_flat_kick_stomp_pitch.value + 10.f, 88.f);
}

void vrTestEnd()
{
    Cbuf_AddText("vr_mock_stick main 0 0\nvr_mock_button main primary 0\nvr_mock_look 0 0\n");
    Cvar_SetValueQuick(&vr_kick_button, vt.button);
    vt.on    = false;
    vt.stage = Stage::Done;
    vt.tally.verdict("vr_kick_test");
}

void nextCase()
{
    vt.c++;
    vt.frames = vt.total = 0;
    vt.stage             = vt.c < caseCount ? Stage::Settle : Stage::Done;
    if (vt.stage == Stage::Done)
    {
        vrTestEnd();
        return;
    }
    Cbuf_AddText(va("vr_mock_look %g 0\n", casePitch(cases[vt.c])));
}

void vrTest_f()
{
    vt        = VrTest{};
    vt.on     = true;
    vt.button = vr_kick_button.value;
    // (The default binding: the shipped value of vr_kick_button is the stick's flick, and vr_kick exists to bind.)
    vrCheck(vr_kick_button.default_string && Q_atof(vr_kick_button.default_string) == 1.f,
            "vr_kick_button ships as 1 (the turning stick flicked up)");
    vrCheck(Cmd_Exists("vr_kick"), "the vr_kick command exists (any key's bind)");
    Cvar_SetValueQuick(&vr_kick_button, 1.f);
}

// The map loaded, the headset on (the mock's): the first case.
void vrWait()
{
    if (!vrActive())
    {
        vrCheck(false, "a headset (the mock's) in a game you host");
        vrTestEnd();
        return;
    }
    vt.c = -1;
    nextCase();
}

void vrStep()
{
    VrTest&     t = vt;
    const Case& k = cases[t.c];
    t.frames++;
    t.total++;
    if (t.total > giveUp)
    {
        vrCheck(false, va("%s: timed out (stage %d)", k.name, static_cast<int>(t.stage)));
        nextCase();
        return;
    }
    switch (t.stage)
    {
        case Stage::Wait:
            vrWait();
            break;
        case Stage::Done:
            break;
        case Stage::Settle:
            if (busy() || !cl.onground)
            {
                t.frames = 0; // (counted from the last kick's end: its cooldown, vr_flat_kick_cooldown, from there)
            }
            else if (t.frames >= za::max(settleFrames, static_cast<int>(vr_flat_kick_cooldown.value * 72.f) + 2))
            {
                t.kicksWas  = gameReport().kicks;
                t.stompsWas = stompReport().stomps;
                t.frames    = 0;
                if (k.kind == Kind::Jump)
                {
                    Cbuf_AddText("vr_mock_button main primary 1\n");
                    t.stage = Stage::Rise;
                }
                else
                {
                    Cbuf_AddText("vr_mock_stick main 0 1\n");
                    t.stage = Stage::Press;
                }
            }
            break;
        case Stage::Rise:
            if (!cl.onground && t.frames >= 3)
            {
                Cbuf_AddText("vr_mock_button main primary 0\nvr_mock_stick main 0 1\n");
                t.frames = 0;
                t.stage  = Stage::Press;
            }
            break;
        case Stage::Press:
            if (busy())
            {
                Cbuf_AddText("vr_mock_stick main 0 0\n");
                t.seenJump   = jumping();
                t.seenStomp  = stomping();
                t.legSeen    = false;
                t.chamberMax = 0.f;
                t.frames     = 0;
                t.stage      = Stage::Run;
            }
            break;
        case Stage::Run:
        {
            Posed p;
            if (posed(p))
            {
                t.legSeen    = true;
                t.chamberMax = za::max(t.chamberMax, p.c);
            }
            if (busy())
            {
                break;
            }
            const bool stomp = k.kind == Kind::Stomp, jump = k.kind == Kind::Jump;
            vrCheck(t.seenStomp == stomp, va("%s: %s", k.name, stomp ? "a stomp" : "no stomp"));
            vrCheck(t.seenJump == jump, va("%s: %s", k.name, jump ? "a jumping kick" : "not a jumping kick"));
            vrCheck(t.legSeen && t.chamberMax > 0.9f,
                    va("%s: the drawn body's leg kicks (chambered %.2f%s)", k.name, t.chamberMax, t.legSeen ? "" : ", never posed"));
            if (stomp)
            {
                vrCheck(stompReport().stomps == t.stompsWas + 1, va("%s: the game's stomp landed once", k.name));
            }
            else
            {
                vrCheck(gameReport().kicks == t.kicksWas + 1, va("%s: the game's kick landed once", k.name));
                vrCheck(gameReport().jump == jump,
                        va("%s: the game's kick %s", k.name, jump ? "a jumping one" : "on the ground"));
            }
            Con_Printf("vr_kick_test: %s (pitch %.0f): stomp %d, jump %d, chamber %.2f, kicks %d, stomps %d\n",
                       k.name,
                       casePitch(k),
                       t.seenStomp ? 1 : 0,
                       t.seenJump ? 1 : 0,
                       t.chamberMax,
                       gameReport().kicks,
                       stompReport().stomps);
            nextCase();
            break;
        }
    }
}

} // namespace

void vrInit()
{
    Cmd_AddCommand("vr_kick", kick_f);        // the kick, any key's bind (vr_kick_button: the stick's)
    Cmd_AddCommand("vr_kick_test", vrTest_f); // Debug > Tests
}

bool vrStickUp(float x, float y, bool allowed)
{
    StickUp&    g   = stickUp;
    const float len = za::sqrt(x * x + y * y);
    if (len < armedUnder)
    {
        g.armed = true;
    }
    const float off    = za::atan2(za::abs(x), y) * radToDeg; // degrees off straight up
    const bool  inCone = y > 0.f && off <= upCone;
    if (!allowed || static_cast<int>(vr_kick_button.value) != 1)
    {
        g.held  = false;
        g.armed = g.armed && (len < upHeld || inCone);
        return false;
    }
    if (g.held)
    {
        g.held = y > upHeld && off <= upCone + 15.f;
        return g.held;
    }
    if (len > upHeld && !inCone)
    {
        g.armed = false; // a turn (or a push off up): nothing until back in the middle
    }
    if (g.armed && inCone && y >= upThreshold)
    {
        g.held  = true;
        g.armed = false;
        press("the turning stick");
    }
    return g.held;
}

bool vrStickPress(int hand, bool now)
{
    if (hand < 0 || hand >= HAND_COUNT)
    {
        return false;
    }
    if (!now)
    {
        const bool taken = pressTaken[hand];
        pressTaken[hand] = false;
        return taken;
    }
    if (static_cast<int>(vr_kick_button.value) != 2 || hand != HAND_MAIN || key_dest != key_game)
    {
        return false;
    }
    press("the right stick");
    pressTaken[hand] = true;
    return true;
}

void vrTestFrame()
{
    if (vt.on && sv.active && cls.signon == SIGNONS)
    {
        vrStep();
    }
}

} // namespace qvr::flatkick
