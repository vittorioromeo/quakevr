// vr_vrkick.cpp -- the kick with a headset (vrkick; his words 2026-12-02, vrtesthall_2026-12-02_17-33-33: "Could you
// also make the kick available in VR as well? I don't know what the default binding should be. Maybe pressing the right
// thumbstick would be a good one. ... It should behave pretty much the same as it does in flat screen. If I'm looking
// almost straight up, it should be a front kick. If I'm jumping, it should be a jump kick. If I'm looking mostly down,
// then it should be a stomp.").
//
// The input only: flatkick::press's kick runs as flat play's does (its leg, trunk and blow on the server: impulse 19 or
// 114), its kind by the head (vr_flat_kick_stomp_pitch looking down: a stomp) and the ground (in the air: a jumping
// kick). vrkick2 (his answer 2026-12-03 to "which button should kick in VR by default": "Right stick click"): vr_kick
// is bound to the right stick's click (RTHUMB, quakevr/vr_bindings.cfg; bindings version 4 moves an old config's
// +reloadmain there, vr_input.cpp migrateRThumb). The main hand's reload that click held before (+reloadmain: a gun
// reloaded by the button, one whose reload is not by hand) is the turning stick held straight up on foot (vr_stick_up
// 2, where its +moveup does nothing); vr_stick_up 1 makes that flick a kick instead.
//
// vr_kick_test (Debug > Tests; headset only): the shipped binding (RTHUMB vr_kick), vr_stick_up's default, an old
// config's migration (+reloadmain on RTHUMB at bindings version 3 becomes vr_kick; his own bind there stays); then from
// the right stick's click (vr_mock_button) a front kick with the head level and looking up, a stomp looking down, a
// jumping kick in a jump (A), and with vr_stick_up 1 one from the stick's flick: each its kind, its leg posed on the
// drawn body, the game's blow once. The stick held up (vr_stick_up 2) holds the main hand's reload and never kicks;
// both sticks clicked (the menu) stop the right click's kick before its blow. Ends "vr_kick_test: N passed, M failed".
#include "vr_flatkick.hpp"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "server.h"
#include "vr_bindsetup.hpp"
#include "vr_client.hpp"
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

static constexpr float upCone      = 25.f; // degrees off straight up the push may be
static constexpr float upThreshold = 0.8f; // of the stick's reach, up, to start it
static constexpr float upHeld      = 0.5f; // ... held over this (+moveup kept off, the reload held, until it is let go)
static constexpr float armedUnder  = 0.3f; // back in the middle: the next push may start it
static constexpr float radToDeg    = 57.2957795f;

// The push's state: armed back in the middle, held while up; the reload it holds (vr_stick_up 2).
struct StickUp
{
    bool armed{true};
    bool held{false};
    bool reloading{false};
};
StickUp stickUp; // seat-shared: the headset's turning stick (one headset)

void reloadHold(bool on)
{
    StickUp& g = stickUp;
    if (g.reloading != on)
    {
        g.reloading = on;
        Cbuf_AddText(on ? "+reloadmain\n" : "-reloadmain\n");
    }
}

// vr_kick: the kick, from any key's bind (the right stick's click by default) and the console.
void kick_f()
{
    press("vr_kick");
}

// vr_kick_test's cases.
enum class Act
{
    Click,  // the right stick's click (RTHUMB vr_kick)
    Flick,  // the turning stick flicked up (vr_stick_up 1)
    Reload, // the turning stick held up (vr_stick_up 2): the main hand's reload, no kick
    Chord   // both sticks clicked, the right first: the menu, the kick stopped
};
enum class Kind
{
    Front,
    Stomp,
    Jump
};
struct Case
{
    const char* name;
    float       pitch; // the head's (down +); -1 with a stomp: vr_flat_kick_stomp_pitch + 10
    Kind        kind;
    Act         act;
};
const Case           cases[]      = {{"level", 0.f, Kind::Front, Act::Click},
                                     {"looking up", -60.f, Kind::Front, Act::Click},
                                     {"looking down", -1.f, Kind::Stomp, Act::Click},
                                     {"in a jump", 0.f, Kind::Jump, Act::Click},
                                     {"the stick flicked up (vr_stick_up 1)", 0.f, Kind::Front, Act::Flick},
                                     {"the stick held up (vr_stick_up 2)", 0.f, Kind::Front, Act::Reload},
                                     {"both sticks clicked (the menu)", 0.f, Kind::Front, Act::Chord}};
static constexpr int caseCount    = static_cast<int>(sizeof(cases) / sizeof(cases[0]));
static constexpr int settleFrames = 8;   // frames on the ground, the kick ready, the head turned, before an input
static constexpr int giveUp       = 720; // frames any one case may take (10 s of game time)
static constexpr int holdFrames   = 36;  // frames the reload's hold and the menu are given to show

enum class Stage
{
    Wait,    // the map, him there
    Settle,  // the head turned, on the ground, the last kick over
    Rise,    // jumped (the jump case): until off the ground
    Press,   // the input sent until the kick runs
    Run,     // the kick running: its kind, its leg
    Hold,    // the reload case: the stick up, until the reload is held
    Release, // ... let go, until it is not
    Chord,   // the menu case: the second click sent, until the menu is up
    Close,   // ... the menu closed again
    Done
};

struct VrTest
{
    bool           on{false};
    Stage          stage{Stage::Wait};
    int            c{0};      // the case
    int            frames{0}; // in this stage
    int            total{0};  // in this case
    float          stickUpWas{2.f};
    char           rthumbWas[128]{};
    bool           seenJump{false}, seenStomp{false}, legSeen{false}, kicked{false};
    float          chamberMax{0.f};
    int            kicksWas{0}, stompsWas{0}, cancelsWas{0};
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

[[nodiscard]] const char* bindingOf(int key)
{
    const char* b = Key_Seat()->bindings[key];
    return b ? b : "";
}

void vrTestEnd()
{
    Cbuf_AddText(
        "vr_mock_stick main 0 0\nvr_mock_button main primary 0\nvr_mock_button main stickclick 0\n"
        "vr_mock_button off stickclick 0\nvr_mock_look 0 0\n");
    Cvar_SetValueQuick(&vr_stick_up, vt.stickUpWas);
    Key_SetBinding(K_RTHUMB, vt.rthumbWas);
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
    const Case& k = cases[vt.c];
    Cvar_SetValueQuick(&vr_stick_up, k.act == Act::Flick ? 1.f : 2.f);
    Cbuf_AddText(va("vr_mock_look %g 0\n", casePitch(k)));
}

// An old config (bindings version 3) picks up the kick on the right stick's click; his own bind there stays.
void migrationChecks()
{
    const float version = vr_bindings_version.value;
    Key_SetBinding(K_RTHUMB, "+reloadmain");
    Cvar_SetValueQuick(&vr_bindings_version, 3.f);
    Cmd_ExecuteString("vr_checkbindings", src_command);
    vrCheck(!q_strcasecmp(bindingOf(K_RTHUMB), "vr_kick") && vr_bindings_version.value == 4.f,
            va("a version 3 config's RTHUMB +reloadmain becomes vr_kick (now \"%s\", version %g)",
               bindingOf(K_RTHUMB),
               vr_bindings_version.value));
    Key_SetBinding(K_RTHUMB, "impulse 10");
    Cvar_SetValueQuick(&vr_bindings_version, 3.f);
    Cmd_ExecuteString("vr_checkbindings", src_command);
    vrCheck(!q_strcasecmp(bindingOf(K_RTHUMB), "impulse 10"), "his own RTHUMB bind stays through the migration");
    Cvar_SetValueQuick(&vr_bindings_version, version);
}

void vrTest_f()
{
    vt            = VrTest{};
    vt.on         = true;
    vt.stickUpWas = vr_stick_up.value;
    q_strlcpy(vt.rthumbWas, bindingOf(K_RTHUMB), sizeof(vt.rthumbWas));
    // (The defaults: the right stick's click is the kick, the stick held up the main hand's reload.)
    vrCheck(bindsetup::shippedBindingIs(K_RTHUMB, "vr_kick"), "vr_bindings.cfg binds RTHUMB to vr_kick");
    vrCheck(Cmd_Exists("vr_kick"), "the vr_kick command exists");
    vrCheck(vr_stick_up.default_string && Q_atof(vr_stick_up.default_string) == 2.f,
            "vr_stick_up ships as 2 (the main hand's reload)");
    migrationChecks();
    Key_SetBinding(K_RTHUMB, "vr_kick"); // (the shipped one, whatever this run's config has)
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

void runEnd(VrTest& t, const Case& k)
{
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
        vrCheck(gameReport().jump == jump, va("%s: the game's kick %s", k.name, jump ? "a jumping one" : "on the ground"));
    }
    Con_Printf("vr_kick_test: %s (pitch %.0f): stomp %d, jump %d, chamber %.2f, kicks %d, stomps %d\n",
               k.name,
               casePitch(k),
               t.seenStomp ? 1 : 0,
               t.seenJump ? 1 : 0,
               t.chamberMax,
               gameReport().kicks,
               stompReport().stomps);
}

void sendInput(const Case& k)
{
    Cbuf_AddText(
        k.act == Act::Click || k.act == Act::Chord ? "vr_mock_button main stickclick 1\n" : "vr_mock_stick main 0 1\n");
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
            if (busy() || !cl.onground || key_dest != key_game)
            {
                t.frames = 0; // (counted from the last kick's end: its cooldown, vr_flat_kick_cooldown, from there)
            }
            else if (t.frames >= za::max(settleFrames, static_cast<int>(vr_flat_kick_cooldown.value * 72.f) + 2))
            {
                t.kicksWas   = gameReport().kicks;
                t.stompsWas  = stompReport().stomps;
                t.cancelsWas = cancels();
                t.kicked     = false;
                t.frames     = 0;
                if (k.kind == Kind::Jump)
                {
                    Cbuf_AddText("vr_mock_button main primary 1\n");
                    t.stage = Stage::Rise;
                    break;
                }
                sendInput(k);
                t.stage = k.act == Act::Reload ? Stage::Hold : k.act == Act::Chord ? Stage::Chord : Stage::Press;
            }
            break;
        case Stage::Rise:
            if (!cl.onground && t.frames >= 3)
            {
                Cbuf_AddText("vr_mock_button main primary 0\n");
                sendInput(k);
                t.frames = 0;
                t.stage  = Stage::Press;
            }
            break;
        case Stage::Press:
            if (busy())
            {
                Cbuf_AddText(k.act == Act::Flick ? "vr_mock_stick main 0 0\n" : "vr_mock_button main stickclick 0\n");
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
            if (!busy())
            {
                runEnd(t, k);
                nextCase();
            }
            break;
        }
        case Stage::Hold:
            t.kicked = t.kicked || busy();
            if (client::reloadHeld(HAND_MAIN) || t.frames >= holdFrames)
            {
                vrCheck(client::reloadHeld(HAND_MAIN), va("%s: the main hand's reload held", k.name));
                Cbuf_AddText("vr_mock_stick main 0 0\n");
                t.frames = 0;
                t.stage  = Stage::Release;
            }
            break;
        case Stage::Release:
            t.kicked = t.kicked || busy();
            if (!client::reloadHeld(HAND_MAIN) || t.frames >= holdFrames)
            {
                vrCheck(!client::reloadHeld(HAND_MAIN), va("%s: let go, the reload let go", k.name));
                vrCheck(!t.kicked && gameReport().kicks == t.kicksWas, va("%s: no kick", k.name));
                Con_Printf("vr_kick_test: %s: reload held then let go, kicked %d\n", k.name, t.kicked ? 1 : 0);
                nextCase();
            }
            break;
        case Stage::Chord:
            if (t.frames == 3)
            {
                t.kicked = busy(); // (the right click alone kicked: the menu's chord not yet made)
                Cbuf_AddText("vr_mock_button off stickclick 1\n");
            }
            if (t.frames > 3 && (key_dest != key_game || t.frames >= holdFrames))
            {
                vrCheck(key_dest != key_game, va("%s: the menu opens", k.name));
                vrCheck(t.kicked && cancels() == t.cancelsWas + 1 && !busy(),
                        va("%s: the right click's kick started, then stopped (kicked %d, cancels %d)",
                           k.name,
                           t.kicked ? 1 : 0,
                           cancels() - t.cancelsWas));
                Cbuf_AddText("vr_mock_button main stickclick 0\nvr_mock_button off stickclick 0\ntogglemenu\n");
                t.frames = 0;
                t.stage  = Stage::Close;
            }
            break;
        case Stage::Close:
            if (key_dest == key_game && t.frames >= holdFrames)
            {
                vrCheck(gameReport().kicks == t.kicksWas, va("%s: no blow from the stopped kick", k.name));
                Con_Printf("vr_kick_test: %s: kicked then cancelled, blows %d\n", k.name, gameReport().kicks - t.kicksWas);
                nextCase();
            }
            break;
    }
}

} // namespace

void vrInit()
{
    Cmd_AddCommand("vr_kick", kick_f);        // the kick, any key's bind (the right stick's click by default)
    Cmd_AddCommand("vr_kick_test", vrTest_f); // Debug > Tests
}

bool vrStickUp(float x, float y, bool allowed)
{
    StickUp&    g      = stickUp;
    const float len    = za::sqrt(x * x + y * y);
    const int   action = static_cast<int>(vr_stick_up.value);
    if (len < armedUnder)
    {
        g.armed = true;
    }
    const float off    = za::atan2(za::abs(x), y) * radToDeg; // degrees off straight up
    const bool  inCone = y > 0.f && off <= upCone;
    if (!allowed || (action != 1 && action != 2))
    {
        g.held  = false;
        g.armed = g.armed && (len < upHeld || inCone);
        reloadHold(false);
        return false;
    }
    if (g.held)
    {
        g.held = y > upHeld && off <= upCone + 15.f;
        reloadHold(g.held && action == 2);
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
        if (action == 1)
        {
            press("the turning stick");
        }
        reloadHold(action == 2);
    }
    return g.held;
}

void vrTestFrame()
{
    if (vt.on && sv.active && cls.signon == SIGNONS)
    {
        vrStep();
    }
}

} // namespace qvr::flatkick
