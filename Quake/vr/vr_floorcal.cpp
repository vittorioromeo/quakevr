#include "host.h"
#include "vr_svstatus.hpp"
// vr_floorcal.cpp -- see vr_floorcal.hpp.

#include "vr_floorcal.hpp"
#include "vr_caldemo.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "vr_backend.hpp"
#include "vr_config.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_setup.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Base/Strstr.hpp"

namespace qvr::floorcal
{
namespace
{

constexpr float boxFloor      = -24.f;  // Quake's floor under the standing box's origin (units)
constexpr float dropShare     = 0.05f;  // the lowest samples of a take dropped as tracking spikes
constexpr float bottomBand    = 0.01f;  // metres over the lowest kept sample that count as touching
constexpr float stillSpeed    = 0.10f;  // metres a second up or down: a touching sample's at most
constexpr float stillSeconds  = 0.2f;   // ... at least this long of them
constexpr float agreeMetres   = 0.005f; // one take is enough when its touching samples agree within this
constexpr int   maxTakes      = 3;
constexpr float fineStep      = 0.005f; // A/X, B/Y: metres
constexpr float unknownRadius = 0.03f;  // an unknown controller: a ball this big...
constexpr float unknownAhead  = 4.f;    // ... centimetres ahead of the grip, towards its tip

enum class Shape
{
    Unknown,
    TouchPlus, // Quest 3 (Touch Plus), Vive Focus 3, the Steam Frame: no ring
    Touch,     // Quest 2, Rift S, Pico 4 / Neo 3, Vive Cosmos: a tracking ring over the head
    TouchPro,  // Quest Pro: Touch Plus' shape, a little bigger
    Index,     // Valve Index: a longer handle
    Wand,      // the Vive wand: a long handle, a ring at its end
    Wmr,       // Windows Mixed Reality (HP Reverb, Samsung Odyssey): a big ring around the head
};

[[nodiscard]] const char* shapeName(Shape s)
{
    switch (s)
    {
        case Shape::TouchPlus:
            return "Touch Plus";
        case Shape::Touch:
            return "Touch (ring)";
        case Shape::TouchPro:
            return "Touch Pro";
        case Shape::Index:
            return "Index";
        case Shape::Wand:
            return "Vive wand";
        case Shape::Wmr:
            return "Mixed Reality";
        default:
            return "unknown controller";
    }
}

// The shape for an interaction profile (OpenXR's path, vr_backend.hpp controllerProfile; a test's name too).
[[nodiscard]] Shape shapeFor(const char* p)
{
    const auto has = [p](const char* s) { return p && ZA_STRSTR(p, s) != nullptr; };
    if (has("touch_plus") || has("touchplus") || has("focus3") || has("frame_controller"))
    {
        return Shape::TouchPlus;
    }
    if (has("touch_pro") || has("touchpro"))
    {
        return Shape::TouchPro;
    }
    if (has("touch_controller") || has("pico") || has("cosmos") || has("touch"))
    {
        return Shape::Touch;
    }
    if (has("index"))
    {
        return Shape::Index;
    }
    if (has("vive_controller") || has("wand"))
    {
        return Shape::Wand;
    }
    if (has("microsoft/motion") || has("mixed_reality") || has("odyssey") || has("wmr"))
    {
        return Shape::Wmr;
    }
    return Shape::Unknown;
}

struct Sample
{
    float y{0.f};     // the lowest point's height in the play space (tracking metres)
    float speed{0.f}; // metres a second up or down
    float dt{0.f};
};

struct Session
{
    bool               active{false};
    bool               inSetup{false};
    int                returnPage{-1};
    int                world{0};
    float              oldOffset{0.f};
    bool               confirming{false};
    int                hand{-1}; // the hand whose trigger is held (sampling), else -1
    za::Vector<Sample> samples;
    float              lastY{0.f};
    double             lastAt{0.0};
    za::Vector<float>  takes;
    float              floorY{0.f}; // the floor found (tracking metres)
    float              fine{0.f};   // A/X, B/Y on top (metres)
    za::String         message;
    bool               eaten[HAND_COUNT][6]{};
    // The demonstration (vr_caldemo.cpp: the figure squeezes the trigger, crouches, touches the floor with that
    // controller): facing you from where you looked as it began, from its start.
    float  demoYaw{0.f};
    double demoStart{0.0};
};
Session     ses;                    // seat-shared: one headset's calibration
Outcome     outcome{Outcome::None}; // seat-shared
const char* testProfile = nullptr;  // vr_floorcal_test: the profile played (else the runtime's)

[[nodiscard]] Shape currentShape()
{
    if (testProfile)
    {
        return shapeFor(testProfile);
    }
    const Backend* b = backend();
    if (!b)
    {
        return Shape::Unknown;
    }
    const char* p = b->controllerProfile(1);
    return shapeFor(p[0] ? p : b->controllerProfile(0));
}

// The controller's outline (centimetres, in the grip's frame as Show Controller draws it, vr_view.cpp
// drawControllerPreview: x along the handle towards the thumb, y left, z towards the back of the hand), handed to `use`.
template <typename F>
void shapePoints(Shape shape, F&& use)
{
    const float k  = shape == Shape::TouchPro ? 1.08f : 1.f;
    const auto  pt = [&](const glm::vec3& p) { use(p * k); };
    // The handle: a box along x.
    float x0 = -4.8f, x1 = 3.2f, hy = 1.6f, z0 = -1.9f, z1 = 1.7f;
    if (shape == Shape::Index)
    {
        x0 = -6.f, x1 = 3.4f, hy = 1.8f, z0 = -2.3f, z1 = 1.9f;
    }
    else if (shape == Shape::Wand)
    {
        x0 = -9.f, x1 = 3.f, hy = 2.f, z0 = -2.4f, z1 = 2.f;
    }
    for (int i = 0; i < 8; i++)
    {
        pt({(i & 1) ? x1 : x0, (i & 2) ? hy : -hy, (i & 4) ? z1 : z0});
    }
    constexpr int   sides = 24;
    const glm::vec3 left{0.f, 1.f, 0.f};
    const auto      circle = [&](const glm::vec3& centre, const glm::vec3& u, const glm::vec3& v, float ru, float rv)
    {
        for (int i = 0; i < sides; i++)
        {
            const float a = 6.2831853f * static_cast<float>(i) / sides;
            pt(centre + u * (ru * za::cos(a)) + v * (rv * za::sin(a)));
        }
    };
    if (shape == Shape::Wand)
    {
        // The ring at the handle's end, across it: a band 2 cm deep.
        circle({7.5f, 0.f, 0.f}, left, {0.f, 0.f, 1.f}, 5.2f, 5.2f);
        circle({9.5f, 0.f, 0.f}, left, {0.f, 0.f, 1.f}, 5.2f, 5.2f);
        return;
    }
    // The head: its face level when the controller points ahead (Show Controller's), 1.4 thick.
    const glm::vec3 n = glm::normalize(glm::vec3{0.87f, 0.f, 0.5f}), a = glm::normalize(glm::vec3{0.5f, 0.f, -0.87f});
    const glm::vec3 face = glm::vec3{x1, 0.f, 0.f} + n * 1.0f + a * 1.2f;
    const float     ra = shape == Shape::Index ? 3.f : 3.3f, rl = shape == Shape::Index ? 2.4f : 2.6f;
    circle(face, a, left, ra, rl);
    circle(face - n * 1.4f, a, left, ra, rl);
    if (shape == Shape::Touch || shape == Shape::Wmr)
    {
        // The tracking ring about the head, in its plane, a band 1.5 cm deep.
        const float r = shape == Shape::Wmr ? 5.8f : 4.6f;
        circle(face + n * 0.3f, a, left, r, r);
        circle(face - n * 1.2f, a, left, r, r);
    }
}

// The lowest point of hand `h`'s controller in the play space (tracking metres, y up) with shape `shape`.
[[nodiscard]] float lowestY(const TrackingState& t, int h, Shape shape)
{
    const GripInRaw& grip    = t.gripInHand[h];
    const glm::vec3  gripPos = t.hands[h].position + t.hands[h].orientation * grip.offset;
    const glm::quat  gripOri = t.hands[h].orientation * grip.turn;
    // The grip's frame (x forward, y left, z up) in tracking axes (x right, y up, -z forward).
    const auto at = [&](const glm::vec3& cm) { return gripPos + gripOri * glm::vec3{-cm.y, cm.z, -cm.x} * 0.01f; };
    if (shape == Shape::Unknown)
    {
        return at({unknownAhead, 0.f, 0.f}).y - unknownRadius;
    }
    float low = 1e9f;
    shapePoints(shape, [&](const glm::vec3& p) { low = za::min(low, at(p).y); });
    return low;
}

// The play space's floor height that vr_floor_offset puts on Quake's floor (tracking metres), and back.
[[nodiscard]] float floorOfOffset(float offset)
{
    return (boxFloor - offset) / units::metresToUnits();
}
[[nodiscard]] float offsetOfFloor(float y)
{
    return boxFloor - y * units::metresToUnits();
}

[[nodiscard]] float median(za::Vector<float>& v)
{
    za::quickSort(v.begin(), v.end());
    const za::SizeT n = v.size();
    return n % 2 ? v[n / 2] : 0.5f * (v[n / 2 - 1] + v[n / 2]);
}

// A take's floor (the samples while a trigger was held): false (and why in ses.message) if it isn't one. `spread`: how
// far apart its touching samples are.
[[nodiscard]] bool takeFloor(const za::Vector<Sample>& samples, float& floorY, float& spread)
{
    if (samples.size() < 4)
    {
        ses.message = "Too short: hold the {btn:trigger}trigger while you touch the floor.";
        return false;
    }
    za::Vector<float> ys;
    for (const Sample& s : samples)
    {
        ys.pushBack(s.y);
    }
    za::quickSort(ys.begin(), ys.end());
    const za::SizeT   drop   = static_cast<za::SizeT>(static_cast<float>(ys.size()) * dropShare);
    const float       lowest = ys[drop];
    za::Vector<float> touching;
    float             still = 0.f;
    for (const Sample& s : samples)
    {
        if (s.y >= lowest && s.y <= lowest + bottomBand && s.speed < stillSpeed)
        {
            touching.pushBack(s.y);
            still += s.dt;
        }
    }
    if (still < stillSeconds || touching.empty())
    {
        ses.message = "Hold the controller still on the floor a moment\n(it moved too fast at the bottom).";
        return false;
    }
    float lo = touching[0], hi = touching[0];
    for (const float y : touching)
    {
        lo = za::min(lo, y);
        hi = za::max(hi, y);
    }
    spread = hi - lo;
    floorY = median(touching);
    return true;
}

void applyFloor()
{
    Cvar_SetValueQuick(&vr_floor_offset, offsetOfFloor(ses.floorY + ses.fine));
}

void end(Outcome how, const char* why)
{
    if (!ses.active)
    {
        return;
    }
    ses.active = false;
    ses.hand   = -1;
    outcome    = how;
    if (how == Outcome::Measured)
    {
        applyFloor();
        Con_Printf("Floor Calibration: Floor Offset %.1f (was %.1f): the real floor %.1f cm %s the headset's\n",
                   static_cast<double>(vr_floor_offset.value),
                   static_cast<double>(ses.oldOffset),
                   static_cast<double>(za::fabs(ses.floorY + ses.fine) * 100.f),
                   ses.floorY + ses.fine < 0.f ? "under" : "over");
        saveConfigNow();
        menuui::uiSound(menuui::UiSound::Select);
    }
    else
    {
        Cvar_SetValueQuick(&vr_floor_offset, ses.oldOffset);
        Con_Printf("Floor Calibration: %s, Floor Offset left at %.1f\n", why, static_cast<double>(ses.oldOffset));
    }
    if (ses.returnPage >= 0 && key_dest != key_menu)
    {
        menu::reopen(ses.returnPage);
    }
}

// The trigger let go: the take's floor, and whether it is enough.
void finishTake()
{
    float y = 0.f, spread = 0.f;
    if (!takeFloor(ses.samples, y, spread))
    {
        menuui::uiSound(menuui::UiSound::Adjust);
        Con_Printf("Floor Calibration: take refused: %s\n", ses.message.cStr());
        return;
    }
    ses.takes.pushBack(y);
    Con_Printf("Floor Calibration: take %d: the floor at %.1f mm (touching samples %.1f mm apart)\n",
               static_cast<int>(ses.takes.size()),
               static_cast<double>(y * 1000.f),
               static_cast<double>(spread * 1000.f));
    bool done = ses.takes.size() == 1 && spread <= agreeMetres;
    if (ses.takes.size() >= 2)
    {
        za::Vector<float> sorted = ses.takes;
        const float       mid    = median(sorted);
        done = sorted.back() - sorted.front() <= agreeMetres || static_cast<int>(ses.takes.size()) >= maxTakes;
        y    = mid;
        if (!done)
        {
            ses.message = "The touches disagree: once more, please.";
        }
    }
    else if (!done)
    {
        ses.message = "Got it. Once more, to be sure.";
    }
    if (!done)
    {
        menuui::uiSound(menuui::UiSound::Adjust);
        return;
    }
    ses.floorY     = y;
    ses.fine       = 0.f;
    ses.confirming = true;
    ses.message.clear();
    applyFloor(); // shown live: the grid, the hands
    menuui::uiSound(menuui::UiSound::Select);
    Con_Printf("Floor Calibration: the floor found at %.1f mm: confirm it\n", static_cast<double>(y * 1000.f));
}

// The grid on Quake's floor around the player (where the real floor is now).
void drawGrid(const hands::State& s)
{
    const float     u = units::metresToUnits();
    const glm::vec3 c{s.head.x, s.head.y, s.playerOrigin.z + boxFloor + 0.15f};
    constexpr int   cells = 8;
    const float     cell = 0.25f * u, half = cell * cells * 0.5f;
    const glm::vec4 col{0.4f, 1.f, 0.6f, 0.55f};
    for (int i = 0; i <= cells; i++)
    {
        const float o = -half + cell * static_cast<float>(i);
        lines::line(c + glm::vec3{o, -half, 0.f}, c + glm::vec3{o, half, 0.f}, 0.12f, col, col);
        lines::line(c + glm::vec3{-half, o, 0.f}, c + glm::vec3{half, o, 0.f}, 0.12f, col, col);
    }
}

void drawPanel(const TrackingState& t, Shape shape)
{
    za::String text;
    for (const char* c = "FLOOR CALIBRATION"; *c; c++)
    {
        text += static_cast<char>(*c | 0x80);
    }
    text += "\n";
    const char* leave = ses.inSetup ? "pause" : "cancel";
    if (!ses.confirming)
    {
        // (the author, 2026-12-04: "You have to hold the trigger before getting to the floor. So that should be
        // explicitly mentioned"; the figure in front shows it: caldemo::Demo::Floor)
        text +=
            "1. Squeeze a {btn:trigger}trigger and keep holding it.\n"
            "2. Still holding it, touch the floor with\n   that controller (tip, ring or side).\n"
            "3. Rub or tap the floor a moment,\n   then let go of the {btn:trigger}trigger.\n\n";
        if (ses.hand >= 0)
        {
            text += va("touching... %.1f cm over the floor now\n",
                       static_cast<double>((lowestY(t, ses.hand, shape) - floorOfOffset(vr_floor_offset.value)) * 100.f));
        }
        else if (!ses.message.empty())
        {
            text += ses.message;
            text += "\n";
        }
        if (shape == Shape::Unknown)
        {
            text += "(Unknown controller: approximate.)\n";
        }
        if (!ses.inSetup)
        {
            text += "\nB/Y: cancel (the floor stays as it is)";
        }
    }
    else
    {
        text += "The grid is the floor now. Touch the floor\nwith a hand to check:\n";
        for (int h = 0; h < HAND_COUNT; h++)
        {
            if (t.hands[h].valid)
            {
                text += va("%s controller: %.1f cm over it\n",
                           h == HAND_MAIN ? "main" : "off",
                           static_cast<double>((lowestY(t, h, shape) - ses.floorY - ses.fine) * 100.f));
            }
        }
        if (shape == Shape::Unknown)
        {
            text += "(Unknown controller: approximate.)\n";
        }
        text +=
            va("\n{btn:a}A/{btn:x}X: hands 0.5 cm lower\n{btn:b}B/{btn:y}Y: higher (%+.1f cm)\n"
               "{btn:trigger}Trigger: keep   {btn:grip}Grip: measure again\n"
               "{btn:menu}Menu: %s (the floor as it was)",
               static_cast<double>(-ses.fine * 100.f),
               leave);
    }
    setup::drawViewText(text, 0.12f);
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_floorcal_test: the mock's main controller, played as each interaction profile (an unknown one too), held in four
// ways (level, tip down, on its side, upside down tilted) and lowered onto a floor 3.1 cm over the headset's, rubbed about
// on it with a millimetre's jitter and two tracking spikes 3 cm under it: the floor found within 3 mm, kept (Floor
// Offset as that floor makes it). Then a fast swing through the floor is refused; two jittery takes agreeing within 5 mm
// make the floor; A/X moves the hands 0.5 cm lower; the menu opened cancels it (the old Floor Offset back); B/Y skips
// it. In VR Calibration (the calibration room): its first step, measured, then the intro. Ends "floorcal_test: N
// passed, M failed". (Fast frames: the mock's poses set each frame; every wait a counted number of frames.)

struct TestCase
{
    const char* profile;
    float       pitch, yaw, roll;
};
constexpr const char* testProfiles[] =
    {"/interaction_profiles/meta/touch_plus_controller",
     "/interaction_profiles/oculus/touch_controller",
     "/interaction_profiles/facebook/touch_controller_pro",
     "/interaction_profiles/valve/index_controller",
     "/interaction_profiles/htc/vive_controller",
     "/interaction_profiles/microsoft/motion_controller",
     "/interaction_profiles/example/unknown"};
constexpr float testTurns[][3] = {{0.f, 0.f, 0.f}, {-60.f, 0.f, 0.f}, {0.f, 0.f, 90.f}, {30.f, 20.f, 180.f}};
constexpr int   testCases      = 7 * 4;
constexpr float testFloor      = 0.031f;
constexpr int   testGiveUp     = 72 * 40;

enum class TestTake
{
    Clean,  // lowered, rubbed still with jitter and two spikes
    Swing,  // a fast swing through the floor: refused
    Jitter, // ±4 mm jitter: one take isn't enough
};

struct Test
{
    int            phase{-1};
    int            frames{0};
    int            total{0};
    int            index{0};
    float          rel{0.f}; // the lowest point under the grip in this case's turn (metres)
    float          wasOffset{0.f};
    float          kept{0.f};
    testkit::Tally tally;
};
Test test; // seat-shared

constexpr const char* testName = "floorcal_test";

void mockMain(float y, const float* turn, float x = 0.2f)
{
    Cmd_ExecuteString(va("vr_mock_hand main %.4f %.5f -0.3 %.1f %.1f %.1f",
                         static_cast<double>(x),
                         static_cast<double>(y),
                         static_cast<double>(turn[0]),
                         static_cast<double>(turn[1]),
                         static_cast<double>(turn[2])),
                      src_command);
}
void mockTrigger(bool down)
{
    Cmd_ExecuteString(down ? "vr_mock_button main trigger 1" : "vr_mock_button main trigger 0", src_command);
}
void mockButton(const char* b)
{
    Cmd_ExecuteString(va("vr_mock_button main %s 1", b), src_command);
}
void mockRelease(const char* b)
{
    Cmd_ExecuteString(va("vr_mock_button main %s 0", b), src_command);
}

void testEnd()
{
    testProfile = nullptr;
    Cmd_ExecuteString("vr_mock_hand main", src_command);
    mockTrigger(false);
    if (ses.active)
    {
        end(Outcome::Cancelled, "the test ended");
    }
    Cvar_SetValueQuick(&vr_floor_offset, test.wasOffset);
    test.phase = -1;
    test.tally.verdict(testName);
}

// A take's hand height at frame `f` (0..59) of kind `k`: lowered over 10 frames, then on the floor 46 frames; the
// trigger held from frame 0 to 56.
[[nodiscard]] float takeY(TestTake k, int f, float rel)
{
    const float onFloor = testFloor - rel;
    if (k == TestTake::Swing)
    {
        // Down 20 cm and up again in 16 frames, 2 cm through the floor at the bottom: 0.6 m/s and more.
        const float s = static_cast<float>(f % 16) / 16.f;
        return onFloor - 0.02f + 0.2f * za::fabs(2.f * s - 1.f);
    }
    if (f < 10)
    {
        return onFloor + 0.3f * static_cast<float>(10 - f) / 10.f;
    }
    // Clean: a millimetre's jitter frame to frame; Jitter: a slow wobble of 4 mm either way (a hand pressing unevenly,
    // under 6 cm/s: still touching).
    const float jitter = k == TestTake::Jitter ? 0.004f : 0.001f;
    const float rate   = k == TestTake::Jitter ? 0.2f : 2.3f;
    float       y      = onFloor + jitter * za::sin(static_cast<float>(f) * rate);
    if (k == TestTake::Clean && (f == 25 || f == 40))
    {
        y -= 0.03f; // tracking spikes
    }
    return y;
}

// One take of kind `k` played (call each frame with the take's frame; true when over).
bool playTake(TestTake k, int f, const float* turn, float rel)
{
    if (f < 57)
    {
        mockMain(takeY(k, f, rel), turn, 0.2f + 0.02f * za::sin(static_cast<float>(f) * 0.4f)); // rubbed about
    }
    if (f == 0)
    {
        mockTrigger(true);
    }
    if (f == 57)
    {
        mockTrigger(false);
    }
    return f >= 60;
}

void testFrame()
{
    Test& T = test;
    if (T.phase < 0)
    {
        return;
    }
    if (++T.total > testGiveUp)
    {
        T.tally.check(false, testName, va("timed out (phase %d)", T.phase));
        testEnd();
        return;
    }
    const int   f    = T.frames++;
    const float u    = units::metresToUnits();
    const auto  next = [&](int phase)
    {
        T.phase  = phase;
        T.frames = 0;
    };
    static constexpr float level[3] = {0.f, 0.f, 0.f};
    switch (T.phase)
    {
        case 0: // each case: its profile, the hand turned, held high to read its lowest point
        {
            const TestCase c{testProfiles[T.index / 4],
                             testTurns[T.index % 4][0],
                             testTurns[T.index % 4][1],
                             testTurns[T.index % 4][2]};
            testProfile         = c.profile;
            const float turn[3] = {c.pitch, c.yaw, c.roll};
            if (f == 0)
            {
                mockMain(1.f, turn);
                return;
            }
            if (f < 3)
            {
                return;
            }
            T.rel = lowestY(tracking(), HAND_MAIN, currentShape()) - tracking().hands[HAND_MAIN].position.y;
            if (!start(-1, false))
            {
                T.tally.check(false, testName, "couldn't start");
                testEnd();
                return;
            }
            next(1);
            return;
        }
        case 1:
        {
            const float* turn = testTurns[T.index % 4];
            if (!playTake(TestTake::Clean, f, turn, T.rel))
            {
                return;
            }
            const bool ok = ses.active && ses.confirming && za::fabs(ses.floorY - testFloor) <= 0.003f;
            T.tally.check(ok,
                          testName,
                          va("%s turned %.0f %.0f %.0f: the floor at %.1f mm, not %.1f (%s)",
                             shapeName(currentShape()),
                             static_cast<double>(turn[0]),
                             static_cast<double>(turn[1]),
                             static_cast<double>(turn[2]),
                             static_cast<double>(ses.floorY * 1000.f),
                             static_cast<double>(testFloor * 1000.f),
                             ses.confirming ? "confirming" : ses.message.cStr()));
            mockTrigger(true); // keep
            next(2);
            return;
        }
        case 2:
            if (f == 2)
            {
                mockTrigger(false);
            }
            if (f < 4)
            {
                return;
            }
            T.tally.check(!ses.active && lastOutcome() == Outcome::Measured &&
                              za::fabs(vr_floor_offset.value - (boxFloor - testFloor * u)) <= 0.003f * u,
                          testName,
                          va("kept: Floor Offset %.2f, not %.2f",
                             static_cast<double>(vr_floor_offset.value),
                             static_cast<double>(boxFloor - testFloor * u)));
            if (++T.index < testCases)
            {
                next(0);
                return;
            }
            testProfile = testProfiles[0];
            Cvar_SetValueQuick(&vr_floor_offset, T.wasOffset);
            (void)start(-1, false);
            T.rel = 0.f;
            next(3);
            return;
        case 3: // a fast swing through the floor: refused
            if (f == 0)
            {
                mockMain(1.f, level);
                return;
            }
            if (f < 3)
            {
                return;
            }
            if (f == 3)
            {
                T.rel = lowestY(tracking(), HAND_MAIN, currentShape()) - tracking().hands[HAND_MAIN].position.y;
            }
            if (!playTake(TestTake::Swing, f - 3, level, T.rel))
            {
                return;
            }
            T.tally.check(ses.active && !ses.confirming && ses.takes.empty(),
                          testName,
                          "a fast swing through the floor was taken");
            next(4);
            return;
        case 4: // two jittery takes
            if (f < 61)
            {
                (void)playTake(TestTake::Jitter, f, level, T.rel);
                if (f == 60)
                {
                    T.tally.check(ses.active && !ses.confirming && ses.takes.size() == 1,
                                  testName,
                                  "one jittery take (8 mm apart) was enough");
                }
                return;
            }
            if (!playTake(TestTake::Jitter, f - 61, level, T.rel))
            {
                return;
            }
            T.tally.check(ses.confirming && za::fabs(ses.floorY - testFloor) <= 0.003f,
                          testName,
                          va("two jittery takes: the floor at %.1f mm", static_cast<double>(ses.floorY * 1000.f)));
            T.kept = vr_floor_offset.value;
            mockButton("primary");
            next(5);
            return;
        case 5: // A/X: hands 0.5 cm lower; then the menu: cancelled
            if (f == 2)
            {
                mockRelease("primary");
            }
            if (f < 4)
            {
                return;
            }
            if (f == 4)
            {
                T.tally.check(za::fabs(vr_floor_offset.value - (T.kept - fineStep * u)) <= 0.01f,
                              testName,
                              va("A/X: Floor Offset %.2f, not %.2f",
                                 static_cast<double>(vr_floor_offset.value),
                                 static_cast<double>(T.kept - fineStep * u)));
                Cmd_ExecuteString("togglemenu", src_command);
                return;
            }
            if (f < 8)
            {
                return;
            }
            T.tally.check(!ses.active && lastOutcome() == Outcome::Cancelled &&
                              za::fabs(vr_floor_offset.value - T.wasOffset) <= 0.001f,
                          testName,
                          va("the menu: cancelled, Floor Offset %.2f (was %.2f)",
                             static_cast<double>(vr_floor_offset.value),
                             static_cast<double>(T.wasOffset)));
            if (key_dest == key_menu)
            {
                Cmd_ExecuteString("togglemenu", src_command);
            }
            next(6);
            return;
        case 6: // B/Y: skipped
            if (f == 2)
            {
                (void)start(-1, false);
            }
            if (f == 4)
            {
                mockButton("secondary");
            }
            if (f == 6)
            {
                mockRelease("secondary");
            }
            if (f < 8)
            {
                return;
            }
            T.tally.check(!ses.active && lastOutcome() == Outcome::Skipped &&
                              za::fabs(vr_floor_offset.value - T.wasOffset) <= 0.001f,
                          testName,
                          "B/Y: not skipped, or the Floor Offset changed");
            next(qvr::svstatus::local().onMap("vrcalibration") ? 7 : 99);
            return;
        case 7: // VR Calibration: its first step
            if (f == 0)
            {
                Cmd_ExecuteString("vr_setup here", src_command);
                return;
            }
            if (!q_strcasecmp(setup::stepName(), "welcome"))
            {
                Cmd_ExecuteString("vr_setup_skip", src_command);
                return;
            }
            if (q_strcasecmp(setup::stepName(), "floor") || !ses.active)
            {
                if (f > 30)
                {
                    T.tally.check(false, testName, va("VR Calibration's step: %s, not floor", setup::stepName()));
                    next(99);
                }
                return;
            }
            T.tally.check(ses.inSetup, testName, "VR Calibration's floor step isn't marked as such");
            mockButton("secondary"); // can't be skipped there
            next(8);
            return;
        case 8:
            if (f == 3)
            {
                mockRelease("secondary");
            }
            if (f == 5)
            {
                T.tally.check(ses.active && !q_strcasecmp(setup::stepName(), "floor"),
                              testName,
                              "B/Y skipped VR Calibration's floor step");
            }
            if (f < 6)
            {
                return;
            }
            if (!playTake(TestTake::Clean, f - 6, level, T.rel))
            {
                return;
            }
            mockTrigger(true);
            next(9);
            return;
        case 9:
            if (f == 2)
            {
                mockTrigger(false);
            }
            if (f < 6)
            {
                return;
            }
            T.tally.check(lastOutcome() == Outcome::Measured && !q_strcasecmp(setup::stepName(), "intro"),
                          testName,
                          va("VR Calibration after the floor: %s", setup::stepName()));
            Cmd_ExecuteString("vr_setup_stop", src_command);
            next(99);
            return;
        default:
            testEnd();
            return;
    }
}

void test_f()
{
    if (!vrActive() || cls.state != ca_connected || !qvr::svstatus::local().active)
    {
        Con_Printf("vr_floorcal_test: in a game with the mock headset (vr_backend mock)\n");
        return;
    }
    test           = Test{};
    test.wasOffset = vr_floor_offset.value;
    test.phase     = 0;
    if (setup::running())
    {
        Cmd_ExecuteString("vr_setup_stop", src_command); // the room's own start: its floor step comes last (vr_setup here)
    }
    Con_Printf("%s: %d cases\n", testName, testCases);
}

void floorcal_f()
{
    (void)start(key_dest == key_menu ? menu::currentPage() : -1, false);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_floorcal", floorcal_f);
    Cmd_AddCommand("vr_floorcal_test", test_f);
}

bool start(int returnPage, bool inSetup)
{
    if (ses.active)
    {
        return false;
    }
    if (!vrActive() || flatplay::active())
    {
        Con_Printf("Floor Calibration: it needs the headset\n");
        return false;
    }
    if (cls.state != ca_connected || !cl.worldmodel || !hands::current().valid)
    {
        Con_Printf("Floor Calibration: start a map first\n");
        return false;
    }
    if (key_dest == key_menu)
    {
        menuui::backToGame(HAND_MAIN);
    }
    Cbuf_AddText("-attack\n-offhandattack\n");
    ses            = Session{};
    ses.active     = true;
    ses.inSetup    = inSetup;
    ses.returnPage = returnPage;
    ses.world      = worldGeneration();
    ses.oldOffset  = vr_floor_offset.value;
    ses.demoYaw    = hands::current().headAngles.y;
    ses.demoStart  = realtime;
    outcome        = Outcome::None;
    Con_Printf("Floor Calibration: hold a trigger and touch the floor with that controller (%s)\n",
               shapeName(currentShape()));
    return true;
}

void skip()
{
    end(Outcome::Skipped, "skipped");
}

bool active()
{
    return ses.active;
}

Outcome lastOutcome()
{
    return outcome;
}

bool button(int hand, posing::Button b, bool down)
{
    const int i = static_cast<int>(b);
    if (hand < 0 || hand >= HAND_COUNT || i < 0 || i >= 6)
    {
        return false;
    }
    if (!down)
    {
        const bool mine    = ses.eaten[hand][i];
        ses.eaten[hand][i] = false;
        if (mine && b == posing::Button::Trigger && ses.active && ses.hand == hand)
        {
            ses.hand = -1;
            finishTake();
        }
        return mine;
    }
    if (!ses.active || key_dest != key_game || b == posing::Button::Menu)
    {
        return false;
    }
    ses.eaten[hand][i] = true;
    if (!ses.confirming)
    {
        if (b == posing::Button::Trigger && ses.hand < 0)
        {
            ses.hand = hand;
            ses.samples.clear();
            ses.lastAt = -1.0;
            ses.message.clear();
        }
        else if (b == posing::Button::Secondary && ses.hand < 0 && !ses.inSetup)
        {
            // (VR Calibration's floor step can't be skipped: his words 2026-12-03, "there's no point in making it
            // skippable")
            skip();
        }
        return true;
    }
    switch (b)
    {
        case posing::Button::Trigger:
            end(Outcome::Measured, nullptr);
            break;
        case posing::Button::Primary:
        case posing::Button::Secondary:
            ses.fine += b == posing::Button::Primary ? fineStep : -fineStep;
            applyFloor();
            menuui::uiSound(menuui::UiSound::Adjust);
            break;
        case posing::Button::Grip:
            ses.confirming = false;
            ses.takes.clear();
            ses.fine = 0.f;
            Cvar_SetValueQuick(&vr_floor_offset, ses.oldOffset);
            ses.message = "Measuring again.";
            break;
        default:
            break;
    }
    return true;
}

void frame()
{
    testFrame();
    if (!ses.active)
    {
        return;
    }
    if (key_dest == key_menu)
    {
        end(Outcome::Cancelled, "the menu opened");
        return;
    }
    if (ses.world != worldGeneration() || cls.state != ca_connected || !vrActive() || cl.intermission)
    {
        end(Outcome::Cancelled, "left the game");
        return;
    }
    const TrackingState& t     = tracking();
    const Shape          shape = currentShape();
    if (ses.hand >= 0 && t.hands[ses.hand].valid)
    {
        const float  y  = lowestY(t, ses.hand, shape);
        const double at = cl.time;
        Sample       s;
        s.y = y;
        if (ses.lastAt >= 0.0 && at > ses.lastAt)
        {
            s.dt    = static_cast<float>(at - ses.lastAt);
            s.speed = za::fabs(y - ses.lastY) / s.dt;
            ses.samples.pushBack(s);
        }
        ses.lastY  = y;
        ses.lastAt = at;
    }
    const hands::State& hs = hands::current();
    if (ses.confirming && hs.valid)
    {
        drawGrid(hs);
    }
    else if (hs.valid)
    {
        (void)caldemo::show(hs, ses.demoYaw, caldemo::floorDemo(static_cast<float>(realtime - ses.demoStart)));
    }
    drawPanel(t, shape);
}

} // namespace qvr::floorcal
