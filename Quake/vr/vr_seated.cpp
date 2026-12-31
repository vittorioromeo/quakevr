// vr_seated.cpp -- seated play (vr_seated.hpp; docs/vr-port/SEATED.md).

#include "client.h"
#include "vr_local_motion.hpp"
#include "vr_seated.hpp"
#include "vr_player_controls.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_avatar.hpp"
#include "vr_backend.hpp"
#include "vr_body.hpp"
#include "vr_bodycal.hpp"
#include "vr_bodytrack.hpp"
#include "cvars/vr_cvars_bullettime.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_slide.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_flatkick.hpp"
#include "vr_api_client.h"
#include "vr_magholster.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_svstatus.hpp"
#include "vr_testkit.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "common.h"
#include "Zancle/Math/Abs.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "cvar.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "keys.h"
#include "host.h"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_hull.hpp"
#include "vr_main.hpp"
#include "vr_setup.hpp"
#include "vr_units.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::seated
{

namespace
{

// vr_crouch_toggle_test's state (the test below): a member of the toggle's, no state of its own.
enum class TestMode
{
    Crouch,
    Holster,
    Swim,
    Life
};

struct CrouchTest
{
    bool           on{false};
    TestMode       mode{TestMode::Crouch};
    int            step{0};
    int            frames{0}; // in this step
    int            was{0};    // toggles or bind presses at the step's start
    float          h0{0.f};   // head height (or lift) at the step's start
    float          z0{0.f}, minVz{0.f};
    bool           seen{false};
    float          buttonWas{1.f}, seatedWas{0.f}, deathMenuWas{2.f};
    char           rthumbWas[128]{};
    bool           rthumbSaved{false};
    testkit::Tally tally;
};

// The crouch toggle (vr_crouch_toggle): on or not, and how far it has eased in (0 .. 1).
struct Crouch
{
    bool   on{false};
    float  eased{0.f};
    double last{-1.0};
    bool   stickTaken[HAND_COUNT] = {}; // the stick press taken at its press (vr_crouch_button): its release is too
    slide::StickGesture down;           // the turning stick pulled down (vr_crouch_button 1)
    int                 toggles{0};     // vr_crouch_toggle's runs (the test)
    bool                alive{false};   // seen alive in this world (its first health arrived)
    bool                died{false};    // died since: standing once alive again
    bool                loading{false}; // a save is being loaded: its disconnect keeps the toggle
    int                 worlds{0};      // the worlds entered (the test)
    CrouchTest          test;
};
Crouch crouch;

// vr_crouch_button's choices.
enum CrouchButton
{
    CrouchOff        = 0,
    CrouchStickDown  = 1,
    CrouchLeftClick  = 2,
    CrouchRightClick = 3
};

[[nodiscard]] int crouchButton()
{
    return static_cast<int>(vr_crouch_button.value);
}

// The share of the seated eye height the standing one is taken for while it isn't measured (a seated adult's eyes are
// about 0.74 of the standing height over the floor, on a chair at knee height).
constexpr float ESTIMATED_SHARE = 0.74f;

void easeCrouch()
{
    const double now   = realtime;
    const float  dt    = crouch.last >= 0.0 ? static_cast<float>(za::clamp(now - crouch.last, 0.0, 0.1)) : 0.f;
    crouch.last        = now;
    const float target = crouch.on && !flatplay::active() ? 1.f : 0.f;
    const float tau    = za::max(0.f, vr_seated_crouch_ease.value);
    crouch.eased       = tau > 0.f ? crouch.eased + (target - crouch.eased) * (1.f - za::exp(-dt / tau)) : target;
}

// A calibration is measuring the body (its poses' hands where they really are).
[[nodiscard]] bool measuring()
{
    return bodycal::phase() == bodycal::Phase::Capturing || setup::running();
}

// Seated or standing (crouchtut: standing too, his 2026-12-17 words "I will make sure it also works for standing
// mode"); flat play crouches with its own key.
void crouchToggle_f()
{
    if (flatplay::active())
    {
        Con_Printf("vr_crouch_toggle: headset play only (flat play: the crouch key)\n");
        return;
    }
    crouch.on = !crouch.on;
    crouch.toggles++;
    Con_Printf("vr_crouch_toggle: %s\n", crouch.on ? "crouched" : "standing");
}

// Standing, the toggle lets go when you crouch for real (your eyes vr_crouch_toggle_cancel under your standing height):
// a real crouch is never doubled.
void cancelByRealCrouch(const TrackingState& in)
{
    if (!crouch.on || active() || !in.head.valid || measuring())
    {
        return;
    }
    if (realCrouch(in.head.position.y))
    {
        crouch.on = false;
        Con_Printf("vr_crouch_toggle: standing (you crouched for real)\n");
    }
}

// Dying lets the toggle go, once you are alive again (a respawn, a restart, a save loaded): not in the death view,
// which would rise. At once, not eased: the view is a new one there.
void standAfterDeath(const SeatCtx& ctx)
{
    if (!ctx.signedOn())
    {
        return;
    }
    if (ctx.client().stats[STAT_HEALTH] <= 0)
    {
        crouch.died |= crouch.alive; // (before the new world's first health arrives it reads 0 too)
        return;
    }
    crouch.alive = true;
    if (crouch.died)
    {
        crouch.died  = false;
        crouch.on    = false;
        crouch.eased = 0.f;
    }
}

void heightNow_f()
{
    const TrackingState& t = tracking();
    if (!vrActive() || !t.head.valid)
    {
        Con_Printf("vr_seated_height_now: no headset\n");
        return;
    }
    if (t.head.position.y >= MAX_SHARE_OF_STANDING * vr_height_calibration.value)
    {
        Con_Printf("vr_seated_height_now: your eyes at %.2f m are not sitting (standing %.2f m): sit down first\n",
                   t.head.position.y,
                   vr_height_calibration.value);
        return;
    }
    Cvar_SetValueQuick(&vr_seated_height, t.head.position.y);
    Con_Printf("vr_seated_height_now: your eyes at %.2f m sitting\n", t.head.position.y);
}

// vr_seated_status: the lift, the head and the drawn legs over the floor, the leg tracking's weights and where the
// holsters and pouches are on the body (units forward, right, up over the floor; the body's facing).
void seatedStatus_f()
{
    Con_Printf("seated: %s, standing eyes %.3f m, seated eyes %.3f m%s, lift %.3f m, crouch toggle %s (%.2f)\n",
               active() ? "on" : "off",
               units::eyeHeight(),
               eyeHeight(),
               vr_seated_height.value > 0.3f ? "" : " (estimated)",
               lift(),
               crouch.on ? "on" : "off",
               crouch.eased);
    localmotion::host().printStance(CL_SeatIndex());
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        Con_Printf("seated: no hands state\n");
        return;
    }
    const float m2u    = units::metresToUnits();
    const float floorZ = s.head.z - s.headHeight * m2u;
    Con_Printf("seated: head %.3f m over the floor (%.1f units), crouch ratio %.2f, leg tracking %.2f %.2f, torso %.2f\n",
               s.headHeight,
               s.headHeight * m2u,
               s.crouchRatio,
               bodytrack::legWeight(0),
               bodytrack::legWeight(1),
               bodytrack::torsoWeight());
    avatar::Skeleton sk;
    if (avatar::skeleton(sk) && sk.legs)
    {
        Con_Printf("seated: legs: hips %.1f %.1f, knees %.1f %.1f, ankles %.1f %.1f units over the floor\n",
                   sk.hip[0].z - floorZ,
                   sk.hip[1].z - floorZ,
                   sk.knee[0].z - floorZ,
                   sk.knee[1].z - floorZ,
                   sk.ankle[0].z - floorZ,
                   sk.ankle[1].z - floorZ);
    }
    else
    {
        Con_Printf("seated: legs: not posed\n");
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    const glm::vec3 centre{s.head.x, s.head.y, floorZ};
    const auto      rel = [&](const char* name, const glm::vec3& p)
    {
        const glm::vec3 d = p - centre;
        Con_Printf("seated: %-14s fwd %6.1f right %6.1f up %6.1f\n", name, glm::dot(d, fwd), glm::dot(d, right), d.z);
    };
    static constexpr const char* names[body::HolsterCount] =
        {"left shoulder", "right shoulder", "left hip", "right hip", "left upper", "right upper"};
    const body::HolsterPositions hp = body::holsterPositions(s);
    for (int h = 0; h < body::HolsterCount; h++)
    {
        rel(names[h], hp[h]);
    }
    rel("ammo pouch", body::ammoPouchPosition(s));
    rel("grenade pouch", body::pouchPosition(s));
    rel("main hand", s.pos[HAND_MAIN]);
    rel("off hand", s.pos[HAND_OFF]);
}

} // namespace

bool active()
{
    // Flatscreen play is always standing (his 2026-11-10 feedback: "Flatscreen should ignore the 'seated position'
    // value for VR settings and always assume we are in standing position"): the setting stays his headset play's.
    return vr_bodycal_seated.value != 0.f && !flatplay::active();
}

float eyeHeight()
{
    return vr_seated_height.value > 0.3f ? vr_seated_height.value : ESTIMATED_SHARE * units::eyeHeight();
}

float lift()
{
    const float down = za::max(0.f, vr_seated_crouch_depth.value) * crouch.eased;
    if (!active())
    {
        // Standing: only the crouch toggle (never in flat play, nor while a calibration measures you).
        return flatplay::active() || measuring() ? 0.f : -down;
    }
    const float stand = vr_seated_stand.value != 0.f ? za::max(0.f, units::eyeHeight() - eyeHeight()) : 0.f;
    return stand - down;
}

bool toggled()
{
    return crouch.on && !flatplay::active();
}

bool realCrouch(float height)
{
    return height < units::eyeHeight() - za::max(0.05f, vr_crouch_toggle_cancel.value);
}

float handDrop(float realY)
{
    const float up = lift();
    if (up <= 0.f || vr_seated_reach.value == 0.f || measuring())
    {
        return 0.f;
    }
    const float start = vr_seated_reach_start.value;
    const float floor = za::min(vr_seated_reach_floor.value, start - 0.05f);
    return up * za::clamp((start - realY) / (start - floor), 0.f, 1.f);
}

bool raise(const TrackingState& in, TrackingState& out)
{
    seat::withLocalSeat(CL_SeatIndex(), [](const SeatCtx& ctx) { standAfterDeath(ctx); });
    cancelByRealCrouch(in);
    easeCrouch();
    const float up = lift();
    if (up == 0.f)
    {
        return false;
    }
    out = in;
    out.head.position.y += up;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        out.hands[h].position.y += up - handDrop(in.hands[h].position.y);
    }
    return true;
}

bool crouchButtonConflict()
{
    // (vr_bullettime_trigger: 1 the left stick's press, 2 the right's.)
    const int b = crouchButton();
    return (b == CrouchLeftClick || b == CrouchRightClick) && vr_bullettime_enabled.value != 0.f &&
           static_cast<int>(vr_bullettime_trigger.value) == b - 1;
}

bool stickPress(int hand, bool now)
{
    if (!now)
    {
        const bool taken        = crouch.stickTaken[hand];
        crouch.stickTaken[hand] = false;
        return taken;
    }
    const int b = crouchButton();
    if (flatplay::active() || key_dest != key_game || (b != CrouchLeftClick && b != CrouchRightClick) ||
        hand != (b == CrouchLeftClick ? HAND_OFF : HAND_MAIN))
    {
        return false;
    }
    crouchToggle_f();
    if (crouchButtonConflict())
    {
        return false; // bullet time takes the press as well
    }
    crouch.stickTaken[hand] = true;
    return true;
}

bool stickDown(float x, float y, bool allowed, bool slides)
{
    bool       started = false;
    const bool held    = slide::stickDown(crouch.down,
                                          {x, y},
                                          allowed && crouchButton() == CrouchStickDown && key_dest == key_game,
                                          started);
    if (started && !slides)
    {
        crouchToggle_f();
    }
    return held;
}

// ---------------------------------------------------------------------------------------------------------------- test
// vr_crouch_toggle_test <crouch|holster|swim|life> (Debug > Tests; the mock headset; Misc/quakevr/crouch_test.sh runs the
// four): crouch (vrtesthall): vr_crouch_toggle standing lowers the head by the depth and back, a real crouch lets it
// go, seated it lowers the lift by the depth; the turning stick pulled down toggles it (on, off), not with
// vr_crouch_button 0, not while running fast (the slide wins); an old config's vr_seated_crouch_button 1 and 2 become 2
// and 3. holster (vrfiringrange, the shotgun in the right hip holster): the right stick's click (vr_kick) with the
// empty hand at that holster kicks, binds nothing; the left stick's binds there as before; the main hand holding the
// gun still at an empty holster binds with the kick's click, no kick. swim (vrtutorial's lesson 4 pool): under water
// the stick pulled down swims down (+movedown) and toggles nothing. life (vrtesthall, no god): crouched, a death keeps
// the view's height until you are alive again, standing; the next level and a save loaded alive keep the crouch; a
// disconnect and a map started anew stand you up.
namespace
{


constexpr const char* testName  = "vr_crouch_toggle_test";
constexpr int         giveUp    = 240; // frames a step may wait for its condition
constexpr float       heightTol = 0.04f;

void ctCheck(bool ok, const char* what)
{
    crouch.test.tally.check(ok, testName, what);
}

void ctNext()
{
    crouch.test.step++;
    crouch.test.frames = 0;
}

void ctEnd()
{
    Cbuf_AddText(
        "vr_mock_stick main 0 0\nvr_mock_stick off 0 0\nvr_mock_button main stickclick 0\n"
        "vr_mock_button off stickclick 0\nvr_mock_button main grip 0\n-grabright\nvr_mock_hand main\n"
        "vr_mock_hand off\nvr_mock_hand head\n-speed\nvr_mock_button main trigger 0\n");
    Cvar_SetValueQuick(&vr_crouch_button, crouch.test.buttonWas);
    Cvar_SetValueQuick(&vr_bodycal_seated, crouch.test.seatedWas);
    Cvar_SetValueQuick(&vr_death_menu, crouch.test.deathMenuWas);
    if (crouch.test.mode == TestMode::Holster && crouch.test.rthumbSaved)
    {
        Key_SetBinding(K_RTHUMB, crouch.test.rthumbWas);
    }
    crouch.on      = false;
    crouch.test.on = false;
    crouch.test.tally.verdict(testName);
}

// The test cut short (the game left, the map changed, another started): ended there, its settings and binding put back.
void ctCut(const char* why)
{
    if (crouch.test.on && (crouch.test.step > 0 || crouch.test.frames > 0))
    {
        ctCheck(false, va("cut short at step %d: %s", crouch.test.step, why));
        ctEnd();
    }
}

void worldLeft()
{
    crouch.alive = false;
    crouch.worlds++;
    if (crouch.test.mode != TestMode::Life) // (it goes through several)
    {
        ctCut("the map changed");
    }
}

mem::Reset crouchWorldReset{"crouch", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &worldLeft}; // seat-shared: a registration

// Waits for `cond`; true once it holds. Past giveUp frames: a failure, the test ended.
[[nodiscard]] bool ctWait(bool cond, const char* what)
{
    if (cond)
    {
        return true;
    }
    if (crouch.test.frames > giveUp)
    {
        ctCheck(false, va("timed out waiting: %s (step %d)", what, crouch.test.step));
        ctEnd();
    }
    return false;
}

[[nodiscard]] float headHeightNow()
{
    return hands::current().headHeight;
}

[[nodiscard]] float depth()
{
    return za::max(0.f, vr_seated_crouch_depth.value);
}

[[nodiscard]] int stat(const SeatCtx& ctx, int i)
{
    return ctx.client().stats[i];
}

[[nodiscard]] bool onGround()
{
    const localmotion::Sample m = localmotion::host().sample(CL_SeatIndex());
    return m.valid && m.onGround;
}

void migrationChecks()
{
    const float was = vr_crouch_button.value;
    for (int old = 1; old <= 2; old++)
    {
        Cvar_SetValueQuick(&vr_crouch_button, 1.f);
        Cmd_ExecuteString(va("vr_seated_crouch_button %d", old), src_command);
        ctCheck(vr_crouch_button.value == static_cast<float>(old + 1),
                va("an old config's vr_seated_crouch_button %d is vr_crouch_button %d (now %g)",
                   old,
                   old + 1,
                   vr_crouch_button.value));
    }
    ctCheck(vr_crouch_button.default_string && Q_atof(vr_crouch_button.default_string) == 1.f,
            "vr_crouch_button ships as 1 (Stick Down)");
    Cvar_SetValueQuick(&vr_crouch_button, was);
}

void crouchStep(const SeatCtx& ctx)
{
    CrouchTest& t = crouch.test;
    switch (t.step)
    {
        case 0: // standing, the stick's crouch on
            Cvar_SetValueQuick(&vr_bodycal_seated, 0.f);
            Cvar_SetValueQuick(&vr_crouch_button, 1.f);
            crouch.on = false;
            Cbuf_AddText("setpos 0 -380 25 0 90 0\nnoclip 0\n"); // (setpos turns noclip on)
            ctNext();
            break;
        case 1:
            if (ctWait(onGround() && crouch.eased < 0.01f && t.frames > 10, "on the ground, standing"))
            {
                t.h0 = headHeightNow();
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                ctNext();
            }
            break;
        case 2:
            if (ctWait(crouch.eased > 0.99f && t.frames > 3, "the toggle eased in"))
            {
                const float h = headHeightNow();
                ctCheck(toggled() && za::abs(lift() + depth()) < 0.01f,
                        va("standing: the toggle lowers the lift by the depth (%.3f, depth %.2f)", lift(), depth()));
                ctCheck(za::abs(t.h0 - depth() - h) < heightTol,
                        va("standing: the head %.3f m over the floor, was %.3f (depth %.2f)", h, t.h0, depth()));
                Con_Printf("%s: standing toggled: head %.3f -> %.3f m, lift %.3f\n", testName, t.h0, h, lift());
                Cbuf_AddText("vr_gadget_screen_dump\n"); // (the wrist's CROUCH mark: review)
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                ctNext();
            }
            break;
        case 3:
            if (ctWait(crouch.eased < 0.01f && t.frames > 3, "the toggle eased out"))
            {
                ctCheck(!toggled() && za::abs(headHeightNow() - t.h0) < heightTol,
                        va("standing: toggled back, the head at %.3f m again (%.3f)", t.h0, headHeightNow()));
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                ctNext();
            }
            break;
        case 4: // a real crouch lets it go
            if (ctWait(crouch.eased > 0.99f, "the toggle eased in again"))
            {
                const glm::vec3 p = tracking().head.position;
                Cbuf_AddText(va("vr_mock_hand head %g %g %g\n", p.x, p.y - depth() - 0.1f, p.z));
                ctNext();
            }
            break;
        case 5:
            if (ctWait(!crouch.on, "a real crouch lets the toggle go"))
            {
                ctCheck(true, "standing: crouching for real lets the toggle go");
                Cbuf_AddText("vr_mock_hand head\n-speed\n");
                ctNext();
            }
            break;
        case 6: // seated
            if (ctWait(crouch.eased < 0.01f && t.frames > 10, "standing again"))
            {
                Cvar_SetValueQuick(&vr_bodycal_seated, 1.f);
                ctNext();
            }
            break;
        case 7:
            if (t.frames > 3)
            {
                t.h0 = lift();
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                ctNext();
            }
            break;
        case 8:
            if (ctWait(crouch.eased > 0.99f, "seated: the toggle eased in"))
            {
                ctCheck(za::abs(lift() - (t.h0 - depth())) < 0.01f,
                        va("seated: the toggle lowers the lift by the depth (%.3f -> %.3f)", t.h0, lift()));
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                Cvar_SetValueQuick(&vr_bodycal_seated, 0.f);
                ctNext();
            }
            break;
        case 9: // the stick pulled down, standing still
            if (ctWait(crouch.eased < 0.01f && t.frames > 10, "seated: eased out"))
            {
                t.was = crouch.toggles;
                Cbuf_AddText("vr_mock_stick main 0 -1\n");
                ctNext();
            }
            break;
        case 10:
            if (ctWait(crouch.toggles == t.was + 1, "the stick down toggles"))
            {
                ctCheck(crouch.on, "standing still: the turning stick pulled down crouches");
                Cbuf_AddText("vr_mock_stick main 0 0\n");
                ctNext();
            }
            break;
        case 11:
            if (t.frames == 6)
            {
                Cbuf_AddText("vr_mock_stick main 0 -1\n");
            }
            if (t.frames > 6 && ctWait(crouch.toggles == t.was + 2, "the stick down again"))
            {
                ctCheck(!crouch.on, "pulled down again: stands up");
                Cbuf_AddText("vr_mock_stick main 0 0\n");
                Cvar_SetValueQuick(&vr_crouch_button, 0.f);
                ctNext();
            }
            break;
        case 12: // Off: nothing
            if (t.frames == 6)
            {
                Cbuf_AddText("vr_mock_stick main 0 -1\n");
            }
            if (t.frames == 42)
            {
                ctCheck(crouch.toggles == t.was + 2 && !crouch.on, "Crouch Button Off: the stick down toggles nothing");
                Cbuf_AddText("vr_mock_stick main 0 0\n");
                Cvar_SetValueQuick(&vr_crouch_button, 1.f);
                Cbuf_AddText("setpos 0 -380 25 0 90 0\nnoclip 0\n"); // (setpos turns noclip on)
                ctNext();
            }
            break;
        case 13: // running fast: the slide wins
            if (t.frames == 10)
            {
                Cbuf_AddText("+speed\nvr_mock_stick off 0 1\n"); // (sprinting: past the slide's speed)
            }
            if (t.frames > 10)
            {
                const localmotion::Sample m     = localmotion::host().sample(CL_SeatIndex());
                const float               speed = m.valid ? glm::length(glm::vec2{m.velocity.x, m.velocity.y}) : 0.f;
                if (ctWait(speed >= vr_flat_slide_min.value + 10.f,
                           va("a run's speed (%.0f, walking %d, ground %d)", speed, m.walking ? 1 : 0, m.onGround ? 1 : 0)))
                {
                    t.was = crouch.toggles;
                    Cbuf_AddText("vr_mock_stick main 0 -1\n");
                    ctNext();
                }
            }
            break;
        case 14:
            if (t.frames == 30)
            {
                ctCheck(crouch.toggles == t.was && !crouch.on, "running fast: the stick down slides, no crouch toggle");
                Cbuf_AddText("vr_mock_stick main 0 0\nvr_mock_stick off 0 0\n-speed\n");
                migrationChecks();
                ctEnd();
            }
            break;
        default:
            break;
    }
}

void holsterStep(const SeatCtx& ctx)
{
    CrouchTest&         t = crouch.test;
    const hands::State& s = hands::current();
    switch (t.step)
    {
        case 0:
            q_strlcpy(t.rthumbWas, Key_Seat()->bindings[K_RTHUMB] ? Key_Seat()->bindings[K_RTHUMB] : "", sizeof(t.rthumbWas));
            t.rthumbSaved = true;
            Key_SetBinding(K_RTHUMB, "vr_kick");
            Cbuf_AddText("vr_mock_hand_to main holster 3\n");
            ctNext();
            break;
        case 1:
            if (ctWait(onGround() && s.valid && s.hotspot[HAND_MAIN] == body::HS_RIGHT_HIP_HOLSTER && t.frames > 10,
                       "the empty main hand at the right hip holster"))
            {
                ctCheck(stat(ctx, protocol::STAT_QVR_HOLSTERWEAPONUID0 + 3) != 0, "a weapon in the right hip holster");
                t.was = magholster::bindPresses();
                Cbuf_AddText("vr_mock_button main stickclick 1\n");
                ctNext();
            }
            break;
        case 2:
            if (ctWait(flatkick::busy(), "the kick"))
            {
                ctCheck(magholster::bindPresses() == t.was,
                        "the empty hand resting at a holster: the right stick's click kicks, binds nothing");
                Cbuf_AddText("vr_mock_button main stickclick 0\nvr_mock_hand_to off holster 3\n");
                ctNext();
            }
            break;
        case 3:
            if (ctWait(!flatkick::busy() && s.hotspot[HAND_OFF] == body::HS_RIGHT_HIP_HOLSTER && t.frames > 10,
                       "the off hand at the right hip holster"))
            {
                t.was = magholster::bindPresses();
                Cbuf_AddText("vr_mock_button off stickclick 1\n");
                ctNext();
            }
            break;
        case 4:
            if (t.frames == 3)
            {
                Cbuf_AddText("vr_mock_button off stickclick 0\n");
            }
            if (t.frames > 3 && ctWait(stat(ctx, protocol::STAT_QVR_MAGBIND0 + 3) != 0, "bound by the left click"))
            {
                ctCheck(magholster::bindPresses() == t.was + 1, "the left stick's click binds at the holster as before");
                ctNext();
            }
            break;
        case 5: // (pressed again: unbound; past the click's debounce)
            if (t.frames == 12)
            {
                Cbuf_AddText("vr_mock_button off stickclick 1\n");
            }
            if (t.frames == 16)
            {
                Cbuf_AddText("vr_mock_button off stickclick 0\n");
            }
            if (t.frames > 16 && ctWait(stat(ctx, protocol::STAT_QVR_MAGBIND0 + 3) == 0, "unbound"))
            {
                Cbuf_AddText("vr_mock_hand off\n+grabright\nvr_mock_button main grip 1\n");
                ctNext();
            }
            break;
        case 6:
            if (ctWait(stat(ctx, protocol::STAT_QVR_WEAPONUID) != 0, "the gun drawn"))
            {
                Cbuf_AddText("vr_mock_hand_to main holster 1\n");
                ctNext();
            }
            break;
        case 7:
            if (ctWait(s.hotspot[HAND_MAIN] == body::HS_RIGHT_SHOULDER_HOLSTER && t.frames > 15,
                       "the gun held still at the right shoulder holster"))
            {
                t.was = magholster::bindPresses();
                Cbuf_AddText("vr_mock_button main stickclick 1\n");
                ctNext();
            }
            break;
        case 8:
            t.seen = t.seen || flatkick::busy();
            if (t.frames == 3)
            {
                Cbuf_AddText("vr_mock_button main stickclick 0\n");
            }
            if (t.frames > 3 && ctWait(stat(ctx, protocol::STAT_QVR_MAGBIND0 + 1) != 0, "bound by the kick's click"))
            {
                ctCheck(magholster::bindPresses() == t.was + 1 && !t.seen,
                        "holding a gun still at a holster: the right stick's click binds it, no kick");
                ctNext();
            }
            break;
        case 9:
            if (t.frames == 12)
            {
                Cbuf_AddText("vr_mock_button main stickclick 1\n");
            }
            if (t.frames == 16)
            {
                Cbuf_AddText("vr_mock_button main stickclick 0\n");
            }
            if (t.frames > 16 && ctWait(stat(ctx, protocol::STAT_QVR_MAGBIND0 + 1) == 0, "unbound again"))
            {
                Cbuf_AddText("vr_mock_hand_to main holster 3\n");
                ctNext();
            }
            break;
        case 10:
            if (t.frames == 15)
            {
                Cbuf_AddText("-grabright\nvr_mock_button main grip 0\n");
            }
            if (t.frames == 40)
            {
                ctEnd();
            }
            break;
        default:
            break;
    }
}

void swimStep(const SeatCtx& ctx)
{
    // Twice from the same spot: Crouch Button Off (as before crouchtut), then Stick Down; each 36 frames of the stick
    // pulled down. The same dive both times (+movedown under water), no toggle.
    CrouchTest&               t   = crouch.test;
    const localmotion::Sample m   = localmotion::host().sample(CL_SeatIndex());
    const int                 run = t.step / 3; // 0 Off, 1 Stick Down
    switch (t.step % 3)
    {
        case 0:
            if (run == 2)
            {
                ctCheck(crouch.toggles == t.was && !crouch.on, "swimming: the stick down toggles no crouch");
                ctCheck(t.h0 > 8.f && za::abs(t.z0 - t.h0) <= 0.25f * za::abs(t.h0) + 4.f,
                        va("swimming: the stick down dives as before (%.0f units down, Off %.0f)", t.z0, t.h0));
                ctEnd();
                return;
            }
            Cvar_SetValueQuick(&vr_crouch_button, run == 0 ? 0.f : 1.f);
            Cbuf_AddText("vr_mock_stick main 0 0\nsetpos 3920 800 200 0 0 0\nnoclip 0\n");
            ctNext();
            break;
        case 1:
            if (ctWait(m.valid && m.waterLevel >= 3 && za::abs(m.velocity.z) < 80.f && t.frames > 30, "under water"))
            {
                t.was   = crouch.toggles;
                t.seen  = false;
                t.minVz = m.origin.z; // (where the dive starts)
                Cbuf_AddText("vr_mock_stick main 0 -1\n");
                ctNext();
            }
            break;
        case 2:
            if (t.frames == 36)
            {
                const float down         = t.minVz - m.origin.z;
                (run == 0 ? t.h0 : t.z0) = down;
                Con_Printf("%s: swimming, Crouch Button %s: %.0f units down in 36 frames\n",
                           testName,
                           run == 0 ? "Off" : "Stick Down",
                           down);
                ctNext();
            }
            break;
        default:
            break;
    }
}

// The toggle over a death, the next level, a save loaded, a disconnect and a new map (one run, vrtesthall).
void lifeStep(const SeatCtx& ctx)
{
    CrouchTest& t     = crouch.test;
    const bool  alive = crouch.alive && stat(ctx, STAT_HEALTH) > 0;
    const bool  moved = crouch.worlds != t.was && alive && t.frames > 3;
    switch (t.step)
    {
        case 0:
            Cvar_SetValueQuick(&vr_bodycal_seated, 0.f);
            Cvar_SetValueQuick(&vr_crouch_button, 1.f);
            Cvar_SetValueQuick(&vr_death_menu, 0.f); // (a press respawns, no menu first)
            crouch.on = false;
            ctNext();
            break;
        case 1: // crouched by the stick, held down through the death and the respawn
            if (ctWait(alive && onGround() && crouch.eased < 0.01f && t.frames > 10, "on the ground, standing"))
            {
                t.was = crouch.toggles;
                Cbuf_AddText("vr_mock_stick main 0 -1\n");
                ctNext();
            }
            break;
        case 2:
            if (ctWait(crouch.on && crouch.eased > 0.99f, "the stick's crouch eased in"))
            {
                Cbuf_AddText("vr_hurt 1000\n");
                ctNext();
            }
            break;
        case 3:
            if (ctWait(crouch.died, "dead"))
            {
                t.seen = false;
                ctNext();
            }
            break;
        case 4:
            t.seen |= !crouch.on || crouch.eased < 0.99f;
            if (t.frames == 72)
            {
                ctCheck(!t.seen && stat(ctx, STAT_HEALTH) <= 0, "dead for a second: the view keeps its height");
                ctNext();
            }
            break;
        case 5: // (the trigger again and again: a press counts once the fall is over and it was let go since)
            if (!alive && t.frames % 10 == 1)
            {
                Cbuf_AddText(va("vr_mock_button main trigger %d\n", t.frames % 20 == 1 ? 1 : 0));
            }
            if (ctWait(alive && !crouch.died, "alive again"))
            {
                ctCheck(!toggled() && crouch.eased == 0.f, va("alive again: standing at once (eased %.2f)", crouch.eased));
                Cbuf_AddText("vr_mock_button main trigger 0\n");
                ctNext();
            }
            break;
        case 6:
            if (t.frames == 20)
            {
                Cbuf_AddText("vr_mock_stick main 0 0\n");
            }
            if (t.frames == 40)
            {
                ctCheck(crouch.toggles == t.was + 1 && !crouch.on,
                        "the stick held since before, then let go: no new toggle");
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                ctNext();
            }
            break;
        case 7:
            if (ctWait(crouch.eased > 0.99f, "crouched again"))
            {
                t.was = crouch.worlds;
                Cbuf_AddText("changelevel vrtesthall\n");
                ctNext();
            }
            break;
        case 8:
            if (ctWait(moved, "the next level"))
            {
                ctCheck(toggled() && crouch.eased > 0.99f, va("the next level: still crouched (eased %.2f)", crouch.eased));
                t.was = crouch.worlds;
                Cbuf_AddText("save crouch_life;load crouch_life\n");
                ctNext();
            }
            break;
        case 9:
            if (ctWait(moved, "the save loaded"))
            {
                ctCheck(toggled() && crouch.eased > 0.99f,
                        va("a save loaded alive: as it was, crouched (eased %.2f)", crouch.eased));
                t.was = crouch.worlds;
                Cbuf_AddText("disconnect;map vrtesthall\n");
                ctNext();
            }
            break;
        case 10:
        case 12:
            if (ctWait(moved, "the next game"))
            {
                ctCheck(!toggled() && crouch.eased == 0.f,
                        va("%s: standing (eased %.2f)",
                           t.step == 10 ? "disconnected, a new game" : "a map from the console",
                           crouch.eased));
                if (t.step == 12)
                {
                    ctEnd();
                    return;
                }
                Cmd_ExecuteString("vr_crouch_toggle", src_command);
                ctNext();
            }
            break;
        case 11:
            if (ctWait(crouch.eased > 0.99f, "crouched for the new map"))
            {
                t.was = crouch.worlds;
                Cbuf_AddText("map vrtesthall\n");
                ctNext();
            }
            break;
        default:
            break;
    }
}

void crouchTest_f()
{
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "crouch";
    ctCut("another test started");
    crouch.test              = CrouchTest{};
    crouch.test.mode         = !q_strcasecmp(arg, "holster") ? TestMode::Holster
                               : !q_strcasecmp(arg, "swim")  ? TestMode::Swim
                               : !q_strcasecmp(arg, "life")  ? TestMode::Life
                                                             : TestMode::Crouch;
    crouch.test.buttonWas    = vr_crouch_button.value;
    crouch.test.seatedWas    = vr_bodycal_seated.value;
    crouch.test.deathMenuWas = vr_death_menu.value;
    crouch.test.on           = true;
}

} // namespace

void disconnected()
{
    if (crouch.loading)
    {
        return;
    }
    crouch.on    = false;
    crouch.eased = 0.f;
    if (crouch.test.mode != TestMode::Life)
    {
        ctCut("disconnected");
    }
}

void loadingSave(bool on)
{
    crouch.loading = on;
}

void testFrame(const SeatCtx& ctx)
{
    if (!crouch.test.on || !svstatus::local().active || !ctx.signedOn())
    {
        return;
    }
    if (!vrActive())
    {
        ctCheck(false, "a headset (the mock's) in a game you host");
        ctEnd();
        return;
    }
    crouch.test.frames++;
    switch (crouch.test.mode)
    {
        case TestMode::Crouch:
            crouchStep(ctx);
            break;
        case TestMode::Holster:
            holsterStep(ctx);
            break;
        case TestMode::Swim:
            swimStep(ctx);
            break;
        case TestMode::Life:
            lifeStep(ctx);
            break;
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_crouch_toggle_test", crouchTest_f); // Debug > Tests
    Cmd_AddCommand("vr_seated_status", seatedStatus_f);
    Cmd_AddCommand("vr_crouch_toggle", crouchToggle_f);
    Cmd_AddCommand("vr_seated_height_now", heightNow_f);
}

void saveControls(savefx::Writer& w)
{
    w.u8(crouch.on);
    w.f32(crouch.eased);
}

void restoreControls(savefx::Reader& r)
{
    const auto  on    = r.u8();
    const float eased = r.f32();
    if (!r.ok || on > 1 || !(eased >= 0 && eased <= 1))
        return;
    crouch.on    = on != 0;
    crouch.eased = eased;
    crouch.died  = false;
    crouch.last  = realtime;
}

} // namespace qvr::seated

extern "C" void VR_CrouchDisconnected(void)
{
    qvr::seated::disconnected();
}

extern "C" void VR_CrouchLoading(int on)
{
    qvr::seated::loadingSave(on != 0);
}
