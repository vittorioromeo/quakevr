#include "vr_svstatus.hpp"
// vr_poserec.cpp -- see vr_poserec.hpp.

#include "vr_poserec.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include <cstdio>
#include <ctime>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "sys.h"
#include "vr_backend.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_menuui.hpp"
#include "vr_setup.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::poserec
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The poses and the flow that asks for them: apart from the room and the file, so that VR Calibration can run a list of
// them later (a further calibration at its end: the squats for the crouch's height...).

struct Pose
{
    const char* key;  // the file's name for it
    const char* name; // the panel's
    const char* how;
};

constexpr Pose poses[] = {
    {"standing", "Standing tall", "Stand up straight, arms relaxed."},
    {"half_squat", "Half squat", "Bend your knees halfway,\nback straight."},
    {"deep_squat", "Deep squat", "Squat as low as you can."},
    {"kneeling", "Kneeling", "Kneel on both knees, upright."},
    {"one_knee", "On one knee", "One knee on the floor,\nthe other foot ahead."},
    {"sitting", "Sitting on the floor", "Sit on the floor, legs ahead,\nupright."},
    {"all_fours", "On all fours", "Hands and knees on the floor,\nas to crawl."},
    {"belly_down", "Belly down", "Lie on your front, head up,\nlooking ahead."},
    {"belly_down_low", "Belly down, head low", "Lie on your front,\nyour head resting low."},
    {"belly_up", "Belly up", "Lie on your back, looking up."},
    {"belly_up_raised", "Belly up, torso raised", "On your back, your torso\nslightly raised (on your elbows)."},
    {"side_left", "On your left side", "Lie on your left side."},
    {"side_right", "On your right side", "Lie on your right side."},
    {"bent_over", "Bent over", "Stand and bend forward,\nhands at your knees."},
    // liedown2: `vr_poserec back`, lying on the back and a sit-up (archive/ROUND26.md, "liedown2").
    {"back_hands_chest", "Back, hands on chest", "Lie on your back, face up,\nhands resting on your chest."},
    {"situp_look", "Sit-up: head up", "On your back, lift your head\nand shoulders, chin to chest,\nlooking at your belt."},
    {"situp_half", "Sit-up: halfway", "Curl up halfway as in a sit-up,\nhands reaching to your knees."},
    {"situp_high", "Sit-up: nearly up", "Curl up as far as you can\nwithout sitting up straight."},
};
constexpr int poseCount = static_cast<int>(sizeof(poses) / sizeof(poses[0]));
constexpr int fullCount = 14; // the full list (vr_poserec); the rest is vr_poserec back's
// The list asked: its first pose and how many (vr_poserec: the full list; vr_poserec back: the back's).
struct Order
{
    int first{0};
    int count{fullCount};
};
Order            order; // seat-shared: one headset's
constexpr double captureSeconds = 3.0;

// The flow: each pose asked in turn; a press starts its capture (captureSeconds of game time); B/Y skips it.
struct Flow
{
    int    at{-1}; // the pose asked, in the list (order; -1: none; order.count: all done)
    bool   capturing{false};
    double since{0.0};
    int    captured{0};
    int    skipped{0};
};

[[nodiscard]] bool flowDone(const Flow& f)
{
    return f.at >= order.count;
}

// The panel's text for the flow now.
void flowText(const Flow& f, double now, za::String& text)
{
    for (const char* c = "POSE DATA"; *c; c++)
    {
        text += static_cast<char>(*c | 0x80);
    }
    if (flowDone(f))
    {
        text += "\n\nDone. Thank you!";
        return;
    }
    const Pose& p = poses[order.first + f.at];
    text += va("  %d/%d\n%s\n%s\n\n", f.at + 1, order.count, p.name, p.how);
    if (f.capturing)
    {
        text += va("RECORDING: hold the pose  %.1f s", captureSeconds - (now - f.since));
    }
    else
    {
        text += "In position: press a {btn:trigger}TRIGGER (either hand).\n{btn:b}B/{btn:y}Y: skip this pose.  {btn:menu}Menu: stop.";
    }
}

// The recorder: the room, the file.
struct Session
{
    bool       pending{false}; // the room loading
    bool       active{false};
    int        world{0};
    Flow       flow;
    za::String data; // the file's text so far
    za::String path; // where the last session went
    bool       eaten[HAND_COUNT][6]{};
};
Session ses; // seat-shared: one headset's

constexpr const char* roomMap = "vrcalibration";

void appendPose(za::String& out, const qvr::Pose& p)
{
    out += va(" %d %.4f %.4f %.4f %.5f %.5f %.5f %.5f",
              p.valid ? 1 : 0,
              static_cast<double>(p.position.x),
              static_cast<double>(p.position.y),
              static_cast<double>(p.position.z),
              static_cast<double>(p.orientation.w),
              static_cast<double>(p.orientation.x),
              static_cast<double>(p.orientation.y),
              static_cast<double>(p.orientation.z));
}

void header()
{
    za::String&  d = ses.data;
    char         stamp[32];
    const time_t t = time(nullptr);
    strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", localtime(&t));
    d = va("# Quake VR pose data (vr_poserec, %s): docs/vr-port/archive/ROUND26.md, \"floorcal\"\n", stamp);
    d += "# Tracking space: metres, x right, y up (0: the runtime's floor), -z ahead; turns as quaternions w x y z.\n";
    d += "# 'pose <n> <key> <name>' starts a pose; 'skipped <key>' a pose skipped; each sample:\n";
    d += "# s <seconds into the pose> head(valid x y z qw qx qy qz) off(...) main(...) <head height over the game's floor, "
         "m> <crouch 0..1> <learnt standing height, m>\n";
    const Backend* b = backend();
    d += va("profile %s %s\n",
            b && b->controllerProfile(0)[0] ? b->controllerProfile(0) : "-",
            b && b->controllerProfile(1)[0] ? b->controllerProfile(1) : "-");
    // The floor and the heights; the body calibration's measurements.
    for (const char* name :
         {"vr_floor_offset",
          "vr_height_calibration",
          "vr_seated_height",
          "vr_bodycal_seated",
          "vr_world_scale",
          "vr_bodycal_upper_arm",
          "vr_bodycal_forearm",
          "vr_bodycal_shoulders_back",
          "vr_bodycal_shoulders_up",
          "vr_bodycal_shoulders_out",
          "vr_bodycal_shoulder_rise",
          "vr_bodycal_shoulder_swing",
          "vr_body_tweak_upper_arm",
          "vr_body_tweak_forearm",
          "vr_body_eye_forward",
          "vr_body_eye_up",
          "vr_lean_detect"})
    {
        if (const cvar_t* c = Cvar_FindVar(name))
        {
            d += va("setting %s %s\n", name, c->string);
        }
    }
}

void save()
{
    if (ses.data.empty())
    {
        return;
    }
    const za::String dir = za::String(com_gamedir) + "/poserec";
    Sys_mkdir(dir.cStr());
    char         stamp[32];
    const time_t t = time(nullptr);
    strftime(stamp, sizeof(stamp), "%Y-%m-%d_%H-%M-%S", localtime(&t));
    ses.path = dir + "/" + stamp + ".txt";
    FILE* f  = fopen(ses.path.cStr(), "w");
    if (!f)
    {
        Con_Printf("vr_poserec: can't write %s\n", ses.path.cStr());
        return;
    }
    fputs(ses.data.cStr(), f);
    fclose(f);
    Con_Printf("vr_poserec: %d poses recorded, %d skipped: saved to %s\n",
               ses.flow.captured,
               ses.flow.skipped,
               ses.path.cStr());
    ses.data.clear();
}

void stop(const char* why)
{
    if (!ses.active && !ses.pending)
    {
        return;
    }
    if (why)
    {
        Con_Printf("vr_poserec: stopped (%s)\n", why);
    }
    ses.active  = false;
    ses.pending = false;
    setup::holdRoom(false);
    save();
}

void begin()
{
    ses.pending = false;
    ses.active  = true;
    ses.world   = worldGeneration();
    ses.flow    = Flow{};
    ses.flow.at = 0;
    header();
    Cbuf_AddText("-attack\n-offhandattack\n");
    Con_Printf("vr_poserec: %d poses; press a trigger in each\n", order.count);
}

// A press: the pose's capture starts (or, B/Y, it is skipped).
void press(bool skip)
{
    Flow& f = ses.flow;
    if (f.capturing || flowDone(f))
    {
        return;
    }
    if (skip)
    {
        ses.data += va("skipped %s\n", poses[order.first + f.at].key);
        f.skipped++;
        f.at++;
        menuui::uiSound(menuui::UiSound::Adjust);
        return;
    }
    f.capturing   = true;
    f.since       = cl.time;
    const Pose& p = poses[order.first + f.at];
    ses.data += va("pose %d %s %s\n", f.at + 1, p.key, p.name);
    menuui::uiSound(menuui::UiSound::Select);
}

// The panel locked to the head, low in the middle of the view (his note, 2026-12-03: at eye level, as VR Calibration's
// text, it was out of sight lying on the back or the side, the poses the recorder is for): 0.9 m ahead along the
// head's look, 0.15 m under it in the head's own up, turned with the head (its roll too).
void drawHeadText(const za::String& text)
{
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    const float m2u = units::metresToUnits();
    glm::vec3   fwd, right, up;
    hands::angleVectors(s.headAngles, fwd, right, up);
    text3d::queueOverlay(text, s.head + fwd * (0.9f * m2u) - up * (0.15f * m2u), s.headAngles, 0.053f);
}

void capture(double now)
{
    Flow& f = ses.flow;
    if (!f.capturing)
    {
        return;
    }
    const TrackingState& t = tracking();
    const hands::State&  s = hands::current();
    ses.data += va("s %.4f", now - f.since);
    appendPose(ses.data, t.head);
    appendPose(ses.data, t.hands[HAND_OFF]);
    appendPose(ses.data, t.hands[HAND_MAIN]);
    ses.data += va(" %.4f %.4f %.4f\n",
                   static_cast<double>(s.headHeight),
                   static_cast<double>(s.crouchRatio),
                   static_cast<double>(s.standingHeight));
    if (now - f.since >= captureSeconds)
    {
        f.capturing = false;
        f.captured++;
        f.at++;
        menuui::uiSound(menuui::UiSound::Talk);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_poserec_test: the recorder started (the calibration room loaded, VR Calibration kept from starting there), each
// pose taken with the mock's head at a height of its own (the third skipped with B/Y), the session saved: the file has
// a line per pose, the skipped one marked, each pose's samples 3 seconds' worth (at least 200 at 72 a second) with the
// head at that pose's height; VR Calibration didn't start. Ends "poserec_test: N passed, M failed".

struct Test
{
    int            phase{-1};
    int            frames{0};
    int            total{0};
    int            pose{0};
    bool           setupSeen{false};
    testkit::Tally tally;
};
Test test; // seat-shared

constexpr const char* testName   = "poserec_test";
constexpr int         testGiveUp = 72 * 120;
constexpr int         testSkip   = 2;

[[nodiscard]] float testHeadY(int pose)
{
    return 1.7f - 0.1f * static_cast<float>(pose);
}

void testEnd()
{
    Cmd_ExecuteString("vr_mock_hand head", src_command);
    Cmd_ExecuteString("vr_mock_button main trigger 0", src_command);
    Cmd_ExecuteString("vr_mock_button main secondary 0", src_command);
    stop(nullptr);
    test.phase = -1;
    test.tally.verdict(testName);
}

// The saved file read back.
void testCheckFile()
{
    Test& T = test;
    FILE* f = ses.path.empty() ? nullptr : fopen(ses.path.cStr(), "r");
    if (!T.tally.check(f != nullptr, testName, "no file saved"))
    {
        return;
    }
    char line[1024];
    int  pose = -1, samples[poseCount]{}, bad[poseCount]{}, posesSeen = 0, skips = 0;
    while (fgets(line, sizeof(line), f))
    {
        int n = 0;
        if (sscanf(line, "pose %d", &n) == 1 && n >= 1 && n <= poseCount)
        {
            pose = n - 1;
            posesSeen++;
        }
        else if (!q_strncasecmp(line, "skipped ", 8))
        {
            skips++;
            pose = -1;
        }
        else if (line[0] == 's' && line[1] == ' ' && pose >= 0)
        {
            float tt = 0.f, hv = 0.f, hx = 0.f, hy = 0.f;
            if (sscanf(line, "s %f %f %f %f", &tt, &hv, &hx, &hy) == 4)
            {
                samples[pose]++;
                bad[pose] += za::fabs(hy - testHeadY(pose)) > 0.002f ? 1 : 0;
            }
        }
    }
    fclose(f);
    T.tally.check(posesSeen == fullCount - 1 && skips == 1,
                  testName,
                  va("%d poses and %d skipped in the file, not %d and 1", posesSeen, skips, fullCount - 1));
    for (int i = 0; i < fullCount; i++)
    {
        if (i == testSkip)
        {
            T.tally.check(samples[i] == 0, testName, "the skipped pose has samples");
            continue;
        }
        T.tally.check(samples[i] >= 200 && bad[i] == 0,
                      testName,
                      va("pose %s: %d samples, %d with the head off its height", poses[i].key, samples[i], bad[i]));
    }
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
        T.tally.check(false, testName, va("timed out (phase %d, pose %d)", T.phase, T.pose));
        testEnd();
        return;
    }
    T.setupSeen = T.setupSeen || setup::running();
    const int f = T.frames++;
    switch (T.phase)
    {
        case 0: // the room loaded, the first pose asked
            if (!ses.active)
            {
                return;
            }
            T.tally.check(qvr::svstatus::local().onMap(roomMap),
                          testName,
                          va("in %s, not the calibration room", qvr::svstatus::local().mapName));
            T.phase  = 1;
            T.frames = 0;
            return;
        case 1: // a pose: the head put at its height, a press, its capture
        {
            const bool skip = T.pose == testSkip;
            if (f == 0)
            {
                Cmd_ExecuteString(va("vr_mock_hand head 0 %.3f 0", static_cast<double>(testHeadY(T.pose))), src_command);
            }
            if (f == 3)
            {
                Cmd_ExecuteString(skip ? "vr_mock_button main secondary 1" : "vr_mock_button main trigger 1", src_command);
            }
            if (f == 5)
            {
                Cmd_ExecuteString(skip ? "vr_mock_button main secondary 0" : "vr_mock_button main trigger 0", src_command);
            }
            if (f < 6 || (ses.active && ses.flow.at == T.pose))
            {
                return;
            }
            T.pose++;
            T.frames = 0;
            if (!ses.active || flowDone(ses.flow))
            {
                T.phase = 2;
            }
            return;
        }
        case 2: // all taken: saved
            if (f < 3)
            {
                return;
            }
            T.tally.check(!ses.active, testName, "still running after the last pose");
            T.tally.check(!T.setupSeen, testName, "VR Calibration started in the recorder's room");
            testCheckFile();
            testEnd();
            return;
        default:
            testEnd();
            return;
    }
}

void poserec_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "stop"))
    {
        stop("vr_poserec stop");
        return;
    }
    if (!vrActive())
    {
        Con_Printf("vr_poserec: it needs the headset (or vr_backend mock)\n");
        return;
    }
    stop(nullptr);
    // (vr_poserec [here] [back]: back, the short list for lying on the back and a sit-up; liedown2)
    const bool back = (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "back")) ||
                      (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "back"));
    order           = back ? Order{fullCount, poseCount - fullCount} : Order{};
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "here"))
    {
        if (cls.state != ca_connected || !qvr::svstatus::local().active)
        {
            Con_Printf("vr_poserec here: in a game\n");
            return;
        }
        begin();
        return;
    }
    if (key_dest == key_menu)
    {
        menuui::backToGame(HAND_MAIN);
    }
    Cmd_ExecuteString("vr_setup_stop", src_command);
    setup::holdRoom(true);
    ses.pending = true;
    Cbuf_InsertText(va("disconnect\nmaxplayers 1\ndeathmatch 0\ncoop 0\nmap %s\n", roomMap));
}

void test_f()
{
    if (!vrActive())
    {
        Con_Printf("vr_poserec_test: with the mock headset (vr_backend mock)\n");
        return;
    }
    test       = Test{};
    test.phase = 0;
    Con_Printf("%s: %d poses\n", testName, fullCount);
    Cbuf_InsertText("vr_poserec\n");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_poserec", poserec_f);
    Cmd_AddCommand("vr_poserec_test", test_f);
}

bool active()
{
    return ses.active;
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
        return mine;
    }
    if (!ses.active || key_dest != key_game || b == posing::Button::Menu)
    {
        return false;
    }
    ses.eaten[hand][i] = true;
    if (b == posing::Button::Trigger || b == posing::Button::Secondary)
    {
        press(b == posing::Button::Secondary);
    }
    return true;
}

void frame()
{
    testFrame();
    if (ses.pending && qvr::svstatus::local().active && cls.state == ca_connected && cls.signon == SIGNONS &&
        cl.worldmodel && !q_strcasecmp(qvr::svstatus::local().mapName, roomMap))
    {
        begin();
    }
    if (!ses.active)
    {
        return;
    }
    if (key_dest == key_menu)
    {
        stop("the menu");
        return;
    }
    if (ses.world != worldGeneration() || cls.state != ca_connected || !vrActive())
    {
        stop("left the game");
        return;
    }
    const double now = cl.time;
    capture(now);
    za::String text;
    flowText(ses.flow, now, text);
    drawHeadText(text);
    if (flowDone(ses.flow))
    {
        stop(nullptr);
    }
}

} // namespace qvr::poserec
