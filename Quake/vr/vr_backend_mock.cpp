// vr_backend_mock.cpp -- desktop stand-in for an XR runtime.
//
// Reports a standing head and two hands held in front of the body, and renders the eyes into
// its own textures (the left eye is mirrored to the window), so the VR code paths -- including
// stereo rendering -- can run and be tested without a headset.

#include "vr_hand.hpp"
#include <stdlib.h>
#include "vr_angvel.hpp"
#include "vr_backend.hpp"
#include "vr_backend_place.hpp"
#include "vr_tracy.h"
#include "vr_xr_stall.hpp"
#include "vr_touch.hpp"
#include "vr_body.hpp"
#include "vr_bodytrack.hpp"
#include "vr_box3d.hpp"
#include "vr_bullettime.hpp"
#include "vr_gearlights.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_mock.hpp"
#include "vr_disarmhull.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_modelmetadata.hpp"
#include "vr_pouchitems.hpp"
#include "vr_foegrab.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_holsterzones.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_holstersetup.hpp"
#include "vr_bladeedit.hpp"
#include "vr_posestudio.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_geom.hpp"

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <stdio.h>

namespace qvr
{
namespace
{

// The pretend headset's recommended eye size (its images'), and its largest.
constexpr int   imageWidth   = 1024;
constexpr int   imageHeight  = 1024;
constexpr int   maxImageSize = 4096; // (a headset's: 3292 x 3524 is about 3406 square, for timings)
constexpr float halfIpd      = 0.032f;

// Controller input set from the console, for testing without a headset.
InputState mockInput;

[[nodiscard]] int mockHand(const char* name)
{
    if (!q_strcasecmp(name, "main"))
    {
        return HAND_MAIN;
    }
    if (!q_strcasecmp(name, "off"))
    {
        return HAND_OFF;
    }
    return -1;
}

bool setMockButton(int hand, const char* control, bool on);

// vr_mock_button <main|off> <trigger|grip|primary|secondary|stickclick|menu> <0|1>
void mockButton_f()
{
    const int hand = Cmd_Argc() == 4 ? mockHand(Cmd_Argv(1)) : -1;
    if (hand < 0)
    {
        Con_Printf("usage: vr_mock_button <main|off> <trigger|grip|primary|secondary|stickclick|menu> <0|1>\n");
        return;
    }
    if (!setMockButton(hand, Cmd_Argv(2), Q_atoi(Cmd_Argv(3)) != 0))
    {
        Con_Printf("vr_mock_button: unknown control \"%s\"\n", Cmd_Argv(2));
    }
}

bool setMockButton(int hand, const char* control, bool on)
{
    struct Control
    {
        const char* name;
        bool HandInput::* button;
    };
    constexpr Control controls[] = {{"trigger", &HandInput::trigger},
                                    {"grip", &HandInput::grip},
                                    {"primary", &HandInput::primary},
                                    {"secondary", &HandInput::secondary},
                                    {"stickclick", &HandInput::stickClick},
                                    {"menu", &HandInput::menu}};

    for (const Control& c : controls)
    {
        if (!q_strcasecmp(control, c.name))
        {
            HandInput& in = mockInput.hands[hand];
            in.*c.button  = on;

            // Like a real controller: the fingers follow the trigger and grip, the thumb rests
            // on the face buttons.
            in.triggerValue = in.trigger ? 1.f : 0.f;
            in.gripValue    = in.grip ? 1.f : 0.f;
            in.thumbTouch   = in.primary || in.secondary || in.stickClick;
            in.triggerTouch = in.trigger;
            return true;
        }
    }
    return false;
}

// vr_mock_fingers <main|off> <trigger> <grip> [<thumb 0|1> [<index on the trigger 0|1>]]: the finger sensors alone
// (analog trigger and grip, 0..1, the thumb resting, the index finger touching the trigger; by default when the trigger
// is pressed at all), without pressing the buttons: for the drawn fingers (round 21's curl sweeps).
void mockFingers_f()
{
    const int hand = Cmd_Argc() >= 4 ? mockHand(Cmd_Argv(1)) : -1;
    if (hand < 0)
    {
        Con_Printf(
            "usage: vr_mock_fingers <main|off> <trigger 0..1> <grip 0..1> [<thumb 0|1> [<index on the trigger 0|1>]]\n");
        return;
    }
    HandInput& in   = mockInput.hands[hand];
    in.triggerValue = CLAMP(0.f, static_cast<float>(Q_atof(Cmd_Argv(2))), 1.f);
    in.gripValue    = CLAMP(0.f, static_cast<float>(Q_atof(Cmd_Argv(3))), 1.f);
    if (Cmd_Argc() >= 5)
    {
        in.thumbTouch = Q_atoi(Cmd_Argv(4)) != 0;
    }
    in.triggerTouch = Cmd_Argc() >= 6 ? Q_atoi(Cmd_Argv(5)) != 0 : in.triggerValue > 0.f;
}

// vr_mock_hand <main|off|head> <x> <y> <z> [<pitch> <yaw> <roll>]: tracking-space position
// (metres, +x right, +y up, -z forward) and, for a hand, its orientation (degrees: pitch up,
// yaw left, roll right side up; the head's too, which vr_mock_look sets otherwise); "vr_mock_hand
// <main|off|head>" alone restores the standing pose's.
[[nodiscard]] glm::quat mockRotation(float pitch, float yaw, float roll)
{
    return glm::angleAxis(glm::radians(yaw), glm::vec3{0.f, 1.f, 0.f}) *
           glm::angleAxis(glm::radians(pitch), glm::vec3{1.f, 0.f, 0.f}) *
           glm::angleAxis(glm::radians(-roll), glm::vec3{0.f, 0.f, -1.f});
}

constexpr int mockHead = HAND_COUNT;
glm::vec3     mockHandPos[HAND_COUNT + 1];
bool          mockHandSet[HAND_COUNT + 1]{};
glm::quat     mockHandRot[HAND_COUNT];
bool          mockHandRotSet[HAND_COUNT]{};

// vr_mock_hand_glide: vr_mock_hand_to's move glided over that many seconds (realtime), the hand reporting the glide's
// own velocity (a tap or a swing at a known speed: the wrist gadget's screen tap tests).
struct HandGlide
{
    glm::vec3 from{0.f}, to{0.f};
    double    start = -1.0, length = 0.0; // start < 0: none
};
HandGlide handGlide[HAND_COUNT];
glm::quat mockHeadOrientation{1.f, 0.f, 0.f, 0.f}; // vr_mock_look, vr_mock_hand head, vr_mock_play

void mockHand_f()
{
    int hand = Cmd_Argc() >= 2 ? mockHand(Cmd_Argv(1)) : -1;
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "head"))
    {
        hand = mockHead;
    }
    if (hand < 0 || (Cmd_Argc() != 2 && Cmd_Argc() != 5 && Cmd_Argc() != 8))
    {
        Con_Printf("usage: vr_mock_hand <main|off|head> [<x> <y> <z> [<pitch> <yaw> <roll>]]\n");
        return;
    }
    mockHandSet[hand] = Cmd_Argc() >= 5;
    mockHandPos[hand] = {Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
    if (hand < HAND_COUNT)
    {
        mockHandRotSet[hand] = Cmd_Argc() == 8;
        mockHandRot[hand]    = mockRotation(Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6)), Q_atof(Cmd_Argv(7)));
    }
    else if (Cmd_Argc() == 8)
    {
        mockHeadOrientation = mockRotation(Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6)), Q_atof(Cmd_Argv(7)));
    }
}

// vr_mock_hand_turn <main|off> <pitch> <yaw> <roll>: the mock hand turned in place by that much (degrees, in its own
// frame), its place kept: a wrist snap in one frame (the magazine pull's tests: QC vr_reload.qc).
void mockHandTurn_f()
{
    const int hand = Cmd_Argc() == 5 ? mockHand(Cmd_Argv(1)) : -1;
    if (hand < 0)
    {
        Con_Printf("usage: vr_mock_hand_turn <main|off> <pitch> <yaw> <roll>\n");
        return;
    }
    if (!mockHandRotSet[hand])
    {
        mockHandRot[hand]    = mockRotation(0.f, 0.f, 0.f);
        mockHandRotSet[hand] = true;
    }
    mockHandRot[hand] = mockHandRot[hand] * mockRotation(Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4)));
}

// vr_mock_play <file>: plays a scripted motion on the clock, so that it runs the same at any frame
// rate (vr_mock_hand moves once per command: scripts paced by "wait" run at the server's rate). The
// file has one keyframe per line, times in seconds from the start:
//   <t> <main|off|head> <x> <y> <z> [<pitch> <yaw> <roll>]   (as vr_mock_hand)
//   <t> button <main|off> <control> <0|1>                     (as vr_mock_button)
//   <t> cmd <console command>                                (e.g. +grabright, -grabright)
//   <t> grip <main|off> <0..1>                               the analog grip, linear between its keys (a hand
//                                                            opening over tens of milliseconds, as a real one does;
//                                                            its button pressed from 0.5): the throws' release
//   <t> rel <main|off> <dx> <dy> <dz>                        a hand's keyframes from where it is when the play
//                                                            reaches its first (metres, tracking space: after a
//                                                            vr_mock_hand_to, a motion about a ragdoll's head);
//                                                            before it the hand is left alone (a hand's keys are
//                                                            all rel or none)
// Poses in between are interpolated (positions linearly, orientations by slerp), and the hands
// report the motion's velocities between their keyframes, as a runtime would. At the end the last
// poses stay, as vr_mock_hand leaves them. The head's keyframes with angles turn it too (a lean's tilt: pitch up,
// yaw left, roll as the hands'). "vr_mock_play" alone stops it.
struct PlayKey
{
    double    t;
    glm::vec3 pos;
    bool      hasRot;
    glm::quat rot;
    bool      rel{false}; // ("rel": pos from playAnchor)
};
glm::vec3 playAnchor[HAND_COUNT + 1];
bool      playAnchored[HAND_COUNT + 1]{};
struct PlayButton
{
    double t;
    int    hand; // -1: `control` is a console command
    char   control[64];
    bool   on;
};
za::Vector<PlayKey>    playKeys[HAND_COUNT + 1];
za::Vector<PlayButton> playButtons;
struct PlayGrip
{
    double t;
    float  value;
};
za::Vector<PlayGrip> playGrips[HAND_COUNT];
za::SizeT            playNextButton = 0;
double               playStart      = -1.0;
double               playEnd        = 0.0;

// The mock's own clock: realtime less its frames' stalls (the part of a frame over stallMost). Its scripted motions
// (vr_mock_play, the glides, the swings) and its poses' times run on it, so a game held up (a starved test under other
// games: frames of 110-160 ms in the multiplayer tests) plays its motion late, whole, instead of skipping part of it:
// what vr_fixed_frames gives the fixed-frame tests. A real headset's hand moves on through a stall; these are scripts.
constexpr double stallMost = 0.05; // seconds (20 frames a second: no test runs slower when it is not held up)
struct MockClock
{
    double lastReal{-1.0}; // realtime at the last frame begun
    double stalled{0.0};   // seconds taken out so far
};
MockClock mockClock; // seat-shared: the one mock headset's clock (as its play: playStart)

[[nodiscard]] double mockNow()
{
    return realtime - mockClock.stalled;
}

// A frame begun: its stall taken out of the mock's clock (said while a motion plays: the tests note it).
void mockClockFrame()
{
    const double step  = mockClock.lastReal >= 0.0 ? realtime - mockClock.lastReal : 0.0;
    mockClock.lastReal = realtime;
    if (step > stallMost)
    {
        mockClock.stalled += step - stallMost;
        if (playStart >= 0.0)
        {
            Con_Printf("vr_mock_play: a frame of %.0f ms: the motion played %.0f ms late\n",
                       step * 1000.0,
                       (step - stallMost) * 1000.0);
        }
    }
}

// vr_mock_stall <seconds> <ms> [<ms> ...]: a held-up game made on purpose (the multiplayer tests' starved client, at a
// known moment): once the motion being played (vr_mock_play) is `seconds` in, the game sleeps so many ms in each of
// its next frames, one a frame. No arguments: none.
struct MockStall
{
    double          at{-1.0}; // seconds into the play; < 0: none
    za::Vector<int> ms;       // each frame's sleep
    za::SizeT       next{0};
};
MockStall mockStall; // seat-shared: the one game's frames (as the mock's clock)

void mockStall_f()
{
    mockStall.at = -1.0;
    mockStall.ms.clear();
    mockStall.next = 0;
    if (Cmd_Argc() < 3)
    {
        return;
    }
    mockStall.at = static_cast<double>(Q_atof(Cmd_Argv(1)));
    for (int i = 2; i < Cmd_Argc(); i++)
    {
        mockStall.ms.pushBack(za::clamp(Q_atoi(Cmd_Argv(i)), 0, 1000));
    }
}

// A frame's poses sampled: its stall, if one is due (the next frame's clock sees it).
void mockStallFrame()
{
    if (mockStall.at < 0.0 || playStart < 0.0 || mockNow() - playStart < mockStall.at)
    {
        return;
    }
    if (mockStall.next >= mockStall.ms.size())
    {
        mockStall.at = -1.0;
        return;
    }
    Sys_Sleep(static_cast<unsigned long>(mockStall.ms[mockStall.next++]));
}

void mockPlay_f()
{
    for (auto& keys : playKeys)
    {
        keys.clear();
    }
    playButtons.clear();
    for (auto& grips : playGrips)
    {
        grips.clear();
    }
    playNextButton = 0;
    playStart      = -1.0;
    playEnd        = 0.0;
    for (bool& anchored : playAnchored)
    {
        anchored = false;
    }
    if (Cmd_Argc() != 2)
    {
        return;
    }

    FILE* file = fopen(Cmd_Argv(1), "r");
    if (!file)
    {
        Con_Printf("vr_mock_play: can't open \"%s\"\n", Cmd_Argv(1));
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), file))
    {
        double t;
        char   what[16], a[16];
        float  x, y, z, pitch, yaw, roll;
        int    on;
        char   command[64];
        if (sscanf(line, "%lf cmd %63[^\r\n]", &t, command) == 2)
        {
            PlayButton b{t, -1, {}, true};
            q_strlcpy(b.control, command, sizeof(b.control));
            playButtons.pushBack(b);
            playEnd = za::max(playEnd, t);
            continue;
        }
        if (float value; sscanf(line, "%lf grip %15s %f", &t, what, &value) == 3)
        {
            if (const int hand = mockHand(what); hand >= 0)
            {
                playGrips[hand].pushBack({t, CLAMP(0.f, value, 1.f)});
                playEnd = za::max(playEnd, t);
            }
            continue;
        }
        if (sscanf(line, "%lf rel %15s %f %f %f", &t, what, &x, &y, &z) == 5)
        {
            if (const int hand = mockHand(what); hand >= 0)
            {
                playKeys[hand].pushBack({t, {x, y, z}, false, glm::quat{1.f, 0.f, 0.f, 0.f}, true});
                playEnd = za::max(playEnd, t);
            }
            continue;
        }
        if (sscanf(line, "%lf button %15s %15s %d", &t, what, a, &on) == 4)
        {
            PlayButton b{t, mockHand(what), {}, on != 0};
            q_strlcpy(b.control, a, sizeof(b.control));
            if (b.hand >= 0)
            {
                playButtons.pushBack(b);
                playEnd = za::max(playEnd, t);
            }
            continue;
        }
        const int n = sscanf(line, "%lf %15s %f %f %f %f %f %f", &t, what, &x, &y, &z, &pitch, &yaw, &roll);
        if (n != 5 && n != 8)
        {
            continue;
        }
        const int target = !q_strcasecmp(what, "head") ? mockHead : mockHand(what);
        if (target < 0)
        {
            continue;
        }
        playKeys[target].pushBack(
            {t, {x, y, z}, n == 8, n == 8 ? mockRotation(pitch, yaw, roll) : glm::quat{1.f, 0.f, 0.f, 0.f}});
        playEnd = za::max(playEnd, t);
    }
    fclose(file);
    za::stableSort(playButtons.begin(), playButtons.end(), [](const PlayButton& l, const PlayButton& r) {
        return l.t < r.t;
    });
    for (auto& keys : playKeys)
    {
        za::stableSort(keys.begin(), keys.end(), [](const PlayKey& l, const PlayKey& r) { return l.t < r.t; });
    }
    for (auto& grips : playGrips)
    {
        za::stableSort(grips.begin(), grips.end(), [](const PlayGrip& l, const PlayGrip& r) { return l.t < r.t; });
    }
    playStart = mockNow();
}

// The played motion at realtime `now`: poses into mockHandPos/mockHandRot, and each played hand's
// velocities (tracking space) into `vel`/`angVel` with `played` set.
void playFrame(double now, glm::vec3* vel, glm::vec3* angVel, bool* played)
{
    if (playStart < 0.0)
    {
        return;
    }
    const double t = now - playStart;
    for (int target = 0; target <= HAND_COUNT; target++)
    {
        const za::Vector<PlayKey>& keys = playKeys[target];
        if (keys.empty())
        {
            continue;
        }
        za::SizeT i = 0;
        while (i + 1 < keys.size() && keys[i + 1].t <= t)
        {
            i++;
        }
        const PlayKey& k0   = keys[i];
        const PlayKey& k1   = i + 1 < keys.size() ? keys[i + 1] : keys[i];
        const double   span = k1.t - k0.t;
        const float    s    = span > 0.0 ? static_cast<float>(za::clamp((t - k0.t) / span, 0.0, 1.0)) : 1.f;
        glm::vec3      from{0.f};
        if (k0.rel)
        {
            if (t < keys[0].t)
            {
                continue; // (not reached yet: the hand left where it is)
            }
            if (!playAnchored[target])
            {
                playAnchor[target]   = mockHandPos[target] - keys[0].pos;
                playAnchored[target] = true;
            }
            from = playAnchor[target];
        }
        mockHandPos[target] = from + glm::mix(k0.pos, k1.pos, s);
        mockHandSet[target] = true;
        if (target == mockHead)
        {
            if (k0.hasRot && k1.hasRot)
            {
                mockHeadOrientation = glm::slerp(k0.rot, k1.rot, s);
            }
            continue;
        }
        if (k0.hasRot && k1.hasRot)
        {
            mockHandRot[target]    = glm::slerp(k0.rot, k1.rot, s);
            mockHandRotSet[target] = true;
        }
        played[target] = true;
        vel[target]    = glm::vec3{0.f};
        angVel[target] = glm::vec3{0.f};
        if (span > 0.0 && t >= k0.t && t <= k1.t)
        {
            vel[target] = (k1.pos - k0.pos) / static_cast<float>(span);
            if (k0.hasRot && k1.hasRot)
            {
                glm::quat d = k1.rot * glm::inverse(k0.rot);
                if (d.w < 0.f)
                {
                    d = -d;
                }
                angVel[target] = glm::axis(d) * (glm::angle(d) / static_cast<float>(span));
            }
        }
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const za::Vector<PlayGrip>& grips = playGrips[h];
        if (grips.empty())
        {
            continue;
        }
        za::SizeT i = 0;
        while (i + 1 < grips.size() && grips[i + 1].t <= t)
        {
            i++;
        }
        const PlayGrip& g0   = grips[i];
        const PlayGrip& g1   = i + 1 < grips.size() ? grips[i + 1] : grips[i];
        const double    span = g1.t - g0.t;
        const float s = t <= g0.t ? 0.f : span > 0.0 ? static_cast<float>(za::clamp((t - g0.t) / span, 0.0, 1.0)) : 1.f;
        HandInput&  in = mockInput.hands[h];
        in.gripValue   = t < g0.t ? in.gripValue : g0.value + (g1.value - g0.value) * s;
        in.grip        = in.gripValue >= 0.5f;
    }
    while (playNextButton < playButtons.size() && playButtons[playNextButton].t <= t)
    {
        const PlayButton& b = playButtons[playNextButton++];
        if (b.hand < 0)
        {
            Cbuf_InsertText(va("%s\n", b.control)); // ahead of a script waiting in the buffer
        }
        else
        {
            setMockButton(b.hand, b.control, b.on);
        }
    }
    if (t > playEnd)
    {
        playStart = -1.0;
    }
}

// An eye's field of view (vr_mock_fov: the left eye's "left right up down" in degrees, the right eye's mirrored; ""
// the mock's own, both eyes alike).
[[nodiscard]] Fov mockEyeFov(int eye)
{
    float deg[4] = {};
    if (!q_strcasecmp(vr_mock_fov.string, "quest3"))
    {
        deg[0] = 54.f, deg[1] = 43.f, deg[2] = 47.f, deg[3] = 51.f;
    }
    else
    {
        const char* s = vr_mock_fov.string;
        for (float& d : deg)
        {
            char* end = nullptr;
            d         = strtof(s, &end);
            if (end == s || d <= 0.f || d >= 89.f)
            {
                return Fov{};
            }
            s = end;
        }
    }
    const float l = glm::radians(deg[0]), r = glm::radians(deg[1]);
    return Fov{eye == 0 ? -l : -r, eye == 0 ? r : l, glm::radians(deg[2]), -glm::radians(deg[3])};
}

// vr_mock_look <pitch> <yaw>: the head's orientation in degrees (pitch down positive).

void mockLook_f()
{
    if (Cmd_Argc() != 3)
    {
        Con_Printf("usage: vr_mock_look <pitch> <yaw>\n");
        return;
    }
    const float pitch = glm::radians(Q_atof(Cmd_Argv(1)));
    const float yaw   = glm::radians(Q_atof(Cmd_Argv(2)));
    mockHeadOrientation = glm::angleAxis(yaw, glm::vec3{0.f, 1.f, 0.f}) * glm::angleAxis(-pitch, glm::vec3{1.f, 0.f, 0.f});
}

// vr_mock_hand_to <main|off> <x> <y> <z>: moves the mock hand (its tracking-space position; its orientation kept) so
// that it is at that world point. "vr_mock_hand_to <main|off> weapon <fraction> [<height cm>]": over the weapon lying
// nearest you (a thrown_weapon), `fraction` of the way along its drawn length (0 and 1: its two drawn points farthest
// apart), `height` cm over its top there (0 as shipped). For grab tests: from the hand's place last frame, so a hand
// kept out of the floor lands short of a point under it; run it again (or a few frames on) to follow a weapon.
// "weaponpalm": the same with the palm's middle there instead of the hand's point (the fist lowered onto the weapon
// meets it however it lies; the hand's point, the fist's front top, can pass beside a thin bar: weapon_catch_test.sh).
// "vr_mock_hand_to <main|off> agweapon <fraction> [<cm>]": in the nearest armed monster's held weapon, from the end
// behind its grip (0) to its muzzle's (1), at its slice's middle (the grab-anywhere tests: vr_agrunt_test 39);
// "agweaponpalm": the palm's middle there instead of the hand's point (a fist closing round it). "vr_mock_hand_to
// <main|off> spot <index> [<height cm>]": at its hotspot `index` (a grip's point, a blade's zone's middle: view::groundHotspotPoint;
// -1: its handle, its origin), `height` cm over it (vr_weapon_grab_hotspots tests). "vr_mock_hand_to <main|off>
// button": its fingertip on the wrist gadget's side button (the gear lights: vr_gearlights.cpp), or `units` off its
// face ("button <units>"). "vr_mock_hand_to <main|off> screen <cm> [<side cm>] [<part>]": its middle (palm) `cm` over
// the gadget screen's middle along its normal, `side cm` along its right ("screenbutt", or the part "butt": the butt of
// the gun it holds instead; a part of the drawn hand, its point furthest towards the screen: palmskin, back, knuckles,
// fingers, tips, thumb): steps down the normal make a tap (vr_bullettime_tap), steps along the right a swing across it.
// "vr_mock_hand_to <main|off> carried": at the handle of the weapon the other hand carries (taking it back).
// "vr_mock_hand_to <main|off> held <fraction> [<cm>]": in the weapon the other hand holds or carries, `fraction` of the
// way from its handle to its tip, `cm` over it "vr_mock_hand_to <main|off> heldspot <index>": at hotspot `index` of the
// weapon the other hand holds, as drawn (view::weaponHotspot; the flick reload test). (view::heldWeaponPoint;
// vr_weapon_grab_anywhere tests). "vr_mock_hand_to <main|off> ragdoll <part> [<units>]": at the middle of that part of
// the ragdoll nearest you (its rig's bone number: vr_ragdoll_info; "near": the part nearest the hand; "head", "neck":
// its head's joint), `units` over it (the grab tests). "vr_mock_hand_to <main|off> by <dx> <dy> <dz>": moved by that
// much (world units: lifting, swinging what it holds). "vr_mock_hand_to <main|off> nearest <classname>
// [<units>]": at the origin of the entity of that classname nearest you (vr_limb: a limb cut off), `units` over it
// (the server's: a local game); "nearestmodel <substring> [<units>]": the drawn one whose model's name holds it (a
// remote client's too). "vr_mock_hand_to <main|off> ammopouch [<left>]": at the ammo pouch (vr_reload_mode 3), `left`
// units to its left (ammomags' halves); "pouchport [<units>]": the hand's own gun's load point on the pouch's rounds'
// top, units above them (pouch reloading); "pouchmag <slot> [<up> [<left>
// [<out>]]]": on that magazine's top as drawn in the pouch, moved by those units; "holster <0..5>": at that holster's
// point (body::Holster); "grenadepouch": at the grenade pouch (vr_handgrenade); "vr_mock_hand_to <main|off> lport
// [<units> [<dx> <dy> <dz>]]": what the hand holds (a shell's middle, a magazine's top: view::heldRoundRef) at the
// loading port of the gun the other hand holds, `units` below it, moved by dx dy dz in the world; "lportmid": its
// middle there (a magazine's too: the top-of-the-magazine tests). "vr_mock_hand_to <main|off> mag <along> [<out>]": on
// the attached magazine of the other hand's gun, `along` its length (1 its feed end, 0 its middle, -1 its far end),
// `out` units off its side (vr_reload.qc: grips and hits on its box); "magpalm": the palm's middle there instead of the
// hand's point, "magheld" the middle of what it holds (the solid magazine's tests: vr_reload_mag_collide). "vr_mock_hand_to
// <main|off> touch <x> <y> [<cm>]": its fingertip `cm` in front of the touchscreen (vr_touch.hpp: the screen an app
// asks touches of, Doom's) at its pixel (x, y). "vr_mock_hand_to <main|off> wbutton <front|side|back|degrees> [<units>]
// [<azimuth>]": its fingertip `units` (2) off the other gun's ammo button, in front of its face, beside it or behind
// it, or `degrees` off its face (0 front, 180 behind) turned `azimuth` degrees round it (vr_weapon_button_cone).

// The thrown_weapon nearest the player (the server's: its qcvm pushed), or null; `armed`: an armed monster's held
// weapon (QC vr_ag_weapon) instead; `side` (armed): 0 either, 1 only one in a left hand, 2 only one in a right hand (QC
// .vr_ag_left: a dual wielder's).
edict_t* nearestThrownWeapon(bool armed = false, int side = 0)
{
    edict_t* player   = EDICT_NUM(1);
    edict_t* best     = nullptr;
    float    bestDist = 0.f;
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        if (ZA_STRCMP(PR_GetString(e->v.classname), armed ? "vr_ag_weapon" : "thrown_weapon") != 0 || !e->v.modelindex)
        {
            return;
        }
        if (side != 0 && (progs::fieldFloatOr(e, progs::fields().vr_ag_left, 0.f) != 0.f) != (side == 1))
        {
            return;
        }
        const float d = glm::distance(geom::vec(e->v.origin), geom::vec(player->v.origin));
        if (!best || d < bestDist)
        {
            best     = e;
            bestDist = d;
        }
    });
    return best;
}

// A remote client's (no server here: MP_PLAN.md B3f): the weapon model drawn nearest the player that is none of his own
// view's (as the view's ground spots look for one), its client entity number; 0 none.
int nearestClientWeapon()
{
    if (cls.state != ca_connected || cl.viewentity <= 0)
    {
        return 0;
    }
    const glm::vec3 me       = geom::vec(cl_entities[cl.viewentity].origin);
    int             best     = 0;
    float           bestDist = 0.f;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || e < cl_entities || e >= cl_entities + cl_max_edicts || !e->model || e->model->type != mod_alias ||
            view::find(e) || e == &cl_entities[cl.viewentity] || !modelmeta::has(e->model, modelmeta::Trait::ViewWeapon))
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->origin), me);
        if (!best || d < bestDist)
        {
            best     = static_cast<int>(e - cl_entities);
            bestDist = d;
        }
    }
    return best;
}

bool weaponSpot(int index, float height, glm::vec3& out)
{
    int         num  = 0;
    const char* name = "";
    glm::vec3   handle{0.f}; // (its origin: index -1)
    if (!sv.active || svs.maxclients < 1)
    {
        num  = nearestClientWeapon();
        name = "a weapon (this client's entity)";
        if (num)
        {
            handle = geom::vec(cl_entities[num].origin);
        }
    }
    else
    {
        qcvm_t* oldVm = nullptr;
        PR_PushQCVM(&sv.qcvm, &oldVm);
        edict_t* best = nearestThrownWeapon();
        num           = best ? NUM_FOR_EDICT(best) : 0;
        name          = best ? PR_GetString(best->v.netname) : "";
        if (best)
        {
            handle = geom::vec(best->v.origin);
        }
        PR_PopQCVM(oldVm);
    }
    if (!num || (index >= 0 && !view::groundHotspotPoint(num, index, out)))
    {
        return false;
    }
    if (index < 0)
    {
        out = handle;
    }
    out.z += height * 0.01f * units::metresToUnits();
    Con_Printf("vr_mock_hand_to: %s, its hotspot %d: %.1f %.1f %.1f\n", name, index, out.x, out.y, out.z);
    return true;
}

// `armed` (agweapon): an armed monster's held weapon, `fraction` from the end behind its grip (0, a gun's stock) to the
// end ahead (1, its muzzle), at the middle of its slice there (in it, not on its top); `side` as nearestThrownWeapon's.
// `ordered` (weaponpalmfwd): a lying weapon's fraction ordered so too (0 behind, 1 its model's forward end).
bool weaponPoint(float fraction, float height, glm::vec3& out, bool armed = false, int side = 0, bool ordered = false)
{
    if (!sv.active || svs.maxclients < 1)
    {
        return false;
    }
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    edict_t*              best = nearestThrownWeapon(armed, side);
    za::Vector<glm::vec3> verts;
    const bool            found = best && held::drawnVertices(best, verts) && !verts.empty();
    glm::vec3             ahead{1.f, 0.f, 0.f};
    const char*           name = found ? PR_GetString(best->v.netname) : "";
    if (found)
    {
        // (In its axes from its origin: to the world. An armed monster's: where it is drawn (disarmhull::weapon, the place
        // its disarm and grab volume is read at: the hand goes where you see the weapon), else the server's place.)
        glm::mat3          axes = held::axesFromAngles(best->v.angles, false);
        glm::vec3          origin{best->v.origin[0], best->v.origin[1], best->v.origin[2]};
        disarmhull::Placed placed;
        if (armed && disarmhull::weapon(best, placed))
        {
            axes   = placed.axes;
            origin = placed.origin;
        }
        ahead = axes[0];
        for (glm::vec3& v : verts)
        {
            v = origin + axes * v;
        }
    }
    PR_PopQCVM(oldVm);
    if (!found)
    {
        return false;
    }
    glm::vec3 centre{0.f};
    for (const glm::vec3& v : verts)
    {
        centre += v;
    }
    centre /= static_cast<float>(verts.size());
    const auto farthest = [&](const glm::vec3& from)
    {
        glm::vec3 pick = from;
        for (const glm::vec3& v : verts)
        {
            if (glm::distance(v, from) > glm::distance(pick, from))
            {
                pick = v;
            }
        }
        return pick;
    };
    glm::vec3 a = farthest(centre);
    glm::vec3 b = farthest(a);
    if ((armed || ordered) && glm::dot(b - a, ahead) < 0.f)
    {
        const glm::vec3 t = a; // (0 behind, 1 ahead)
        a                 = b;
        b                 = t;
    }
    const glm::vec3 axis = glm::normalize(b - a + glm::vec3{0.f, 0.f, 1e-6f});
    const glm::vec3 at   = glm::mix(a, b, fraction);
    // Its slice there (the drawn points within a unit and a half along its length): their middle, and its top.
    glm::vec3 mid{0.f};
    float     top = -1e9f;
    int       n   = 0;
    for (const glm::vec3& v : verts)
    {
        if (za::fabs(glm::dot(v - at, axis)) <= 1.5f)
        {
            mid += v;
            top = za::fmax(top, v.z);
            n++;
        }
    }
    out = n ? glm::vec3{mid.x / n, mid.y / n, armed ? mid.z / n : top} : at;
    out.z += height * 0.01f * units::metresToUnits();
    Con_Printf("vr_mock_hand_to: %s, %.2f of the way along (%.1f units long): %.1f %.1f %.1f\n",
               name,
               fraction,
               glm::distance(a, b),
               out.x,
               out.y,
               out.z);
    return true;
}

// The mock hand `hand` moved (its tracking-space position; its orientation kept) so that it is at world point `target`.
void moveHandTo(int hand, const glm::vec3& target, bool quiet = false)
{
    const hands::State& st = hands::current();
    if (!st.valid)
    {
        Con_Printf("vr_mock_hand_to: the hands aren't known yet\n");
        return;
    }
    // The world's offset in the tracking space's axes (the play space's yaw), in metres.
    glm::vec3 fwd, right, up;
    hands::angleVectors(glm::vec3{0.f, hands::playSpaceYaw(), 0.f}, fwd, right, up);
    const glm::vec3 d = (target - st.pos[hand]) / units::metresToUnits();
    if (!mockHandSet[hand])
    {
        mockHandPos[hand] = standingPose().hands[hand].position;
        mockHandSet[hand] = true;
    }
    glm::vec3 to = mockHandPos[hand] + glm::vec3{glm::dot(d, right), glm::dot(d, up), -glm::dot(d, fwd)};
    if (vr_mock_hand_to_absolute.value != 0.f && hand < 2)
    {
        // (From the play space's place, not the hand's last: a hand put each frame on a moving thing follows it; the
        // hand's last place lags the commands by a frame or two, and the correction from it overshot and spiralled.)
        const glm::vec3 room   = hands::rotateYaw(target - st.spaceOrigin, -st.turnYaw) / units::metresToUnits();
        const glm::vec3 lifted = hand == HAND_MAIN ? glm::vec3{0.f, vr_mock_hand_lift.value, vr_mock_hand_pull.value}
                                                   : glm::vec3{0.f, 0.f, vr_mock_hand_pull_off.value};
        to = glm::vec3{-room.y, room.z, -room.x} - hands::calibrationOffset(hand) - lifted; // (tracking from Quake's axes)
    }
    if (vr_mock_hand_glide.value > 0.f && hand < HAND_COUNT)
    {
        handGlide[hand] = {mockHandPos[hand], to, mockNow(), static_cast<double>(vr_mock_hand_glide.value)};
    }
    else
    {
        if (hand < HAND_COUNT)
        {
            handGlide[hand].start = -1.0;
        }
        mockHandPos[hand] = to;
    }
    if (!quiet)
    {
        Con_Printf("vr_mock_hand_to: %s hand at %.3f %.3f %.3f (tracking)\n",
                   hand == HAND_MAIN ? "main" : "off",
                   mockHandPos[hand].x,
                   mockHandPos[hand].y,
                   mockHandPos[hand].z);
    }
}

// vr_mock_hand_follow <main|off> <part|cycle|off> [<units over it>]: every frame the hand put at the middle of that
// part of the ragdoll nearest the player (its rig's bone number, as vr_mock_hand_to's "ragdoll"); "cycle": its parts in
// turn, followCycleFrames each (the off hand half its parts on from the main's); "off": no more. A test's hands kept in
// the bodies however the blows throw them (ragperf_scene.py's RP_INSIDE; set vr_mock_hand_to_absolute 1).
constexpr int followNone = -100, followCycle = -101;
constexpr int followCycleFrames = 8;
struct HandFollow
{
    int   part{followNone};
    float over{0.f}; // units
};
HandFollow handFollow[HAND_COUNT];

void followFrame()
{
    if (!sv.active || svs.maxclients < 1)
    {
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const HandFollow& f = handFollow[h];
        if (f.part == followNone)
        {
            continue;
        }
        constexpr int cycleParts = 10; // (a grunt's first parts: its pelvis, spine, chest, head and limbs)
        const int part = f.part == followCycle
                             ? (host_framecount / followCycleFrames + (h == HAND_MAIN ? 0 : cycleParts / 2)) % cycleParts
                             : f.part;
        glm::vec3 target{0.f};
        int       num = 0;
        {
            progs::ServerVm serverVm;
            num = box3d::ragdollPartCentre(geom::vec(progs::playerEdict()->v.origin), part, target);
        }
        if (num)
        {
            target.z += f.over;
            moveHandTo(h, target, true);
        }
    }
}

void mockHandFollow_f()
{
    const int hand = Cmd_Argc() >= 3 ? (!q_strcasecmp(Cmd_Argv(1), "main")  ? HAND_MAIN
                                        : !q_strcasecmp(Cmd_Argv(1), "off") ? HAND_OFF
                                                                            : -1)
                                     : -1;
    if (hand < 0)
    {
        Con_Printf("usage: vr_mock_hand_follow <main|off> <part|cycle|off> [<units over it>]\n");
        return;
    }
    const char* which     = Cmd_Argv(2);
    handFollow[hand].part = !q_strcasecmp(which, "off")     ? followNone
                            : !q_strcasecmp(which, "cycle") ? followCycle
                                                            : Q_atoi(which);
    handFollow[hand].over = Cmd_Argc() >= 4 ? Q_atof(Cmd_Argv(3)) : 0.f;
    Con_Printf("vr_mock_hand_follow: %s hand %s\n", hand == HAND_MAIN ? "main" : "off", which);
}

// vr_mock_hand_to's sub-commands (mockHandTo_f below): each moves the hand and prints what it found.
// On the attached magazine of the other hand's gun (its box: hands::State::magBox): `along` its length (1 its feed
// end, in the well; 0 its middle; -1 its far end), `out` units off its side (0 on it; negative: into it).
void handToMag(int hand, bool magPalm, bool magHeld)
{
    const hands::State& st  = hands::current();
    const int           gun = 1 - hand;
    if (!st.magBoxValid[gun])
    {
        Con_Printf("vr_mock_hand_to: the other hand's gun has no magazine in\n");
        return;
    }
    const glm::vec3* box    = st.magBox[gun];
    const float      side   = glm::length(box[2]);
    const float      out    = Cmd_Argc() >= 5 ? static_cast<float>(Q_atof(Cmd_Argv(4))) : 0.f;
    const glm::vec3  across = side > 1e-4f ? box[2] / side : glm::vec3{0.f, 0.f, 1.f};
    Con_Printf("vr_mock_hand_to: the magazine's box %.2f by %.2f by %.2f units (length, across, through)\n",
               2.f * glm::length(box[1]),
               2.f * side,
               2.f * glm::length(box[3]));
    // ("magpalm": the palm's middle there, not the hand's point: hands::palmPoint; "magheld": the drawn middle of what
    // it holds. The solid magazine's tests.)
    const int       heldNum = magHeld ? held::heldEntity(hand) : 0;
    const glm::vec3 palm    = magPalm   ? hands::palmPoint(st, hand) - st.pos[hand]
                              : heldNum ? held::drawnCentre(heldNum) - st.pos[hand]
                                        : glm::vec3{0.f};
    moveHandTo(hand, box[0] + box[1] * static_cast<float>(Q_atof(Cmd_Argv(3))) + across * (side + out) - palm);
}

// The fingertip off the other gun's ammo button: in front of it, beside it or behind it (vr_weapon_button_cone).
void handToWallButton(int hand)
{
    const char* how   = Cmd_Argv(3);
    const float angle = !q_strcasecmp(how, "front")  ? 0.f
                        : !q_strcasecmp(how, "side") ? 90.f
                        : !q_strcasecmp(how, "back") ? 180.f
                                                     : static_cast<float>(Q_atof(how));
    glm::vec3   target;
    if (!view::weaponButtonHandTarget(hand,
                                      angle,
                                      Cmd_Argc() >= 6 ? static_cast<float>(Q_atof(Cmd_Argv(5))) : 0.f,
                                      Cmd_Argc() >= 5 ? static_cast<float>(Q_atof(Cmd_Argv(4))) : 2.f,
                                      target))
    {
        Con_Printf("vr_mock_hand_to: the other hand's gun shows no button\n");
        return;
    }
    moveHandTo(hand, target);
}

// "bladehandle <index> [<along> <normal> <flat>]": at Edit Blade Shape's handle `index` (vr_bladeedit.cpp: 0 the
// tip, 1 the near end, 2 the width, 3..7 the curve's points, 8 and 9 the head's corners, 10 the blade's start, 11
// the line's start), plus units along the
// blade's line, its normal in the blade's plane and the model's +y; "bladebutton <index>": at its panel button (0
// Undo, 1 Reset Blade, 2 Straighten, 3 Head Box, 4 Cancel, 5 Done).
void handToBladehandle(int hand)
{
    const bool isHandle = !q_strcasecmp(Cmd_Argv(2), "bladehandle");
    glm::vec3  offset{0.f}, target;
    for (int i = 0; i < 3 && Cmd_Argc() > 4 + i; i++)
    {
        offset[i] = static_cast<float>(Q_atof(Cmd_Argv(4 + i)));
    }
    if (isHandle ? !bladeedit::handlePoint(Q_atoi(Cmd_Argv(3)), offset, target)
                 : !bladeedit::buttonPoint(Q_atoi(Cmd_Argv(3)), target))
    {
        Con_Printf("vr_mock_hand_to: no Edit Blade Shape %s %s\n", isHandle ? "handle" : "button", Cmd_Argv(3));
        return;
    }
    moveHandTo(hand, target);
}

// "posepart <index> [<dx> <dy> <dz>]": at the Pose Studio's part `index` (vr_posestudio.cpp: 0 the right weapon's
// box's middle, 1 the left weapon's, 2 the right hand's grip, 3 the left's, 4/5 the elbows, 6 the chest, 7..11 the
// Pickup's legs: pelvis, planted foot, kneeling knee, kneeling foot, planted knee; 99 where the controller was when
// the grab began), plus world units; "posebutton <index>": at its panel button (0 Scope, 1 Undo, 2 Reset Grips, 3
// Frozen, 4 Cancel, 5 Done).
void handToPosePart(int hand)
{
    const bool isPart = !q_strcasecmp(Cmd_Argv(2), "posepart");
    glm::vec3  offset{0.f}, target;
    for (int i = 0; i < 3 && Cmd_Argc() > 4 + i; i++)
    {
        offset[i] = static_cast<float>(Q_atof(Cmd_Argv(4 + i)));
    }
    if (isPart ? !posestudio::partPoint(hand, Q_atoi(Cmd_Argv(3)), offset, target)
               : !posestudio::buttonPoint(Q_atoi(Cmd_Argv(3)), target))
    {
        Con_Printf("vr_mock_hand_to: no Pose Studio %s %s\n", isPart ? "part" : "button", Cmd_Argv(3));
        return;
    }
    moveHandTo(hand, target);
}

// At zone `index`'s holster as drawn (zones::Zone: the holsters 0..5 as above, 6 the ammo pouch, 7 the grenade
// pouch; its model's origin, the loops), `out` `outwards` `up` units off it in its frame; "zonegrip": the grip of
// the gun the hand holds there instead, "zonepalm" its palm (vr_holster_zones tests); "zonebox": the hand at the
// zone's box's middle, plus `out` `side` `up` along its axes; "zonehandle": at the holstered gun's grip as drawn,
// `out` units further from the box's middle.
void handToZone(int hand)
{
    const hands::State& st = hands::current();
    const glm::vec3     off{Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 0.f,
                            Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 0.f,
                            Cmd_Argc() > 6 ? Q_atof(Cmd_Argv(6)) : 0.f};
    glm::vec3           target;
    const int           zone     = Q_atoi(Cmd_Argv(3));
    const bool          box      = !q_strcasecmp(Cmd_Argv(2), "zonebox");
    const bool          atHandle = !q_strcasecmp(Cmd_Argv(2), "zonehandle");
    glm::vec3           mid;
    if (atHandle ? !(zones::gripPoint(st, zone, target) && zones::boxMiddle(st, zone, mid))
        : box    ? !zones::boxMiddle(st, zone, target, off)
                 : !zones::drawnPoint(st, zone, off, target))
    {
        Con_Printf("vr_mock_hand_to: no zone %s%s\n", Cmd_Argv(3), atHandle ? " (or no gun holstered there)" : "");
        return;
    }
    if (atHandle && glm::distance(target, mid) > 1e-4f)
    {
        target += glm::normalize(target - mid) * off.x;
    }
    glm::vec3 handle, tip;
    if (!q_strcasecmp(Cmd_Argv(2), "zonegrip"))
    {
        if (!view::heldWeaponLine(hand, handle, tip))
        {
            Con_Printf("vr_mock_hand_to: no gun in that hand\n");
            return;
        }
        target += st.pos[hand] - handle;
    }
    glm::vec3 palm;
    if (!q_strcasecmp(Cmd_Argv(2), "zonepalm")) // (the palm of the hand holding a gun: the zones' hand point)
    {
        if (!view::heldHandPoint(hand, palm))
        {
            Con_Printf("vr_mock_hand_to: no gun in that hand\n");
            return;
        }
        target += st.pos[hand] - palm;
    }
    Con_Printf("vr_mock_hand_to: %s %s: %.1f %.1f %.1f\n", Cmd_Argv(2), Cmd_Argv(3), target.x, target.y, target.z);
    moveHandTo(hand, target);
}

// At a holster's point (body::Holster: 0 left shoulder, 1 right shoulder, 2 left hip, 3 right hip, 4 left upper,
// 5 right upper), or the grenade pouch's (vr_handgrenade): putting away what the hand holds (vr_collect_fx tests).
void handToHolster(int hand)
{
    const hands::State& st = hands::current();
    glm::vec3           target;
    if (Cmd_Argc() == 3)
    {
        if (!body::pouchEnabled())
        {
            Con_Printf("vr_mock_hand_to: no grenade pouch (vr_handgrenade)\n");
            return;
        }
        target = body::pouchPosition(st);
    }
    else
    {
        const int h = Q_atoi(Cmd_Argv(3));
        if (h < 0 || h >= body::HolsterCount)
        {
            Con_Printf("vr_mock_hand_to: holster 0..%d\n", body::HolsterCount - 1);
            return;
        }
        target = body::holsterPosition(st, static_cast<body::Holster>(h));
    }
    // With the zones (vr_holster_zones 1): their box's middle (his zones, 2026-10-17, are moved off the reach points;
    // a hand there is no longer in some of them).
    glm::vec3 mid;
    if (zones::enabled() && zones::boxMiddle(st, Cmd_Argc() == 3 ? zones::ZoneGrenadePouch : Q_atoi(Cmd_Argv(3)), mid))
    {
        target = mid;
    }
    Con_Printf("vr_mock_hand_to: %s: %.1f %.1f %.1f\n", Cmd_Argv(2), target.x, target.y, target.z);
    moveHandTo(hand, target);
}

// Pouch reloading (vr_reload.qc VR_Reload_PouchFrame): the hand's own gun's load point on the top middle of the
// rounds standing in the ammo pouch, `units` above it along them (negative: into them), the hand turned as it is;
// as drawn last frame.
void handToPouchPort(int hand)
{
    const hands::State& st = hands::current();
    glm::vec3           box[4];
    if (!st.loadPortValid[hand] || !view::ammoPouchRounds(box))
    {
        Con_Printf("vr_mock_hand_to: no gun with a load point in that hand, or no ammo pouch\n");
        return;
    }
    const float     up  = glm::length(box[3]);
    const glm::vec3 top = box[0] + box[3] +
                          (up > 1e-4f ? box[3] / up : glm::vec3{0.f, 0.f, 1.f}) *
                              (Cmd_Argc() == 4 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 0.f);
    Con_Printf("vr_mock_hand_to: the pouch's rounds' top %.1f %.1f %.1f (up %.2f %.2f %.2f), the load point %.1f off the hand\n",
               top.x,
               top.y,
               top.z,
               box[3].x / za::max(up, 1e-4f),
               box[3].y / za::max(up, 1e-4f),
               box[3].z / za::max(up, 1e-4f),
               glm::distance(st.loadPort[hand], st.pos[hand]));
    moveHandTo(hand, top - (st.loadPort[hand] - st.pos[hand]));
}

// Pouch reloading's magazine guns (vr_reload_pouch_mag_slots): the hand's own gun's load point on the top middle of
// magazine <slot> as drawn in the pouch (view::ammoPouchMags: its mesh), moved <up> units along it, <left> to
// the pouch's left and <out> out of the body; the hand turned as it is.
void handToPouchMag(int hand)
{
    const hands::State& st = hands::current();
    glm::vec3           top[pouchitems::magsMost], up, box[4];
    const int           n = view::ammoPouchMags(top, up);
    const int           j = Q_atoi(Cmd_Argv(3));
    if (!st.loadPortValid[hand] || !view::ammoPouchRounds(box) || j < 0 || j >= n)
    {
        Con_Printf("vr_mock_hand_to: no gun with a load point in that hand, or no such magazine drawn (%d)\n", n);
        return;
    }
    const auto      arg  = [](int i) { return Cmd_Argc() > i ? static_cast<float>(Q_atof(Cmd_Argv(i))) : 0.f; };
    const glm::vec3 left = glm::length(box[2]) > 1e-6f ? glm::normalize(box[2]) : glm::vec3{0.f, 1.f, 0.f};
    const glm::vec3 out  = glm::length(box[1]) > 1e-6f ? glm::normalize(box[1]) : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 at   = top[j] + up * arg(4) + left * arg(5) + out * arg(6);
    Con_Printf("vr_mock_hand_to: magazine %d's top %.2f %.2f %.2f, the load point at %.2f %.2f %.2f\n",
               j,
               top[j].x,
               top[j].y,
               top[j].z,
               at.x,
               at.y,
               at.z);
    moveHandTo(hand, at - (st.loadPort[hand] - st.pos[hand]));
}

// Immersive reloading (vr_reload.qc): at the ammo pouch's reach point; or what the hand holds (a round from it)
// brought to the loading port of the gun in the other hand, `units` short of it (along the hand's down: below
// the port, coming up to it), as drawn last frame.
void handToAmmoOrLoadPort(int hand, bool ammoPouch, bool loadPortMid)
{
    const hands::State& st = hands::current();
    glm::vec3           target{0.f};
    if (ammoPouch)
    {
        if (!body::ammoPouchEnabled())
        {
            Con_Printf("vr_mock_hand_to: no ammo pouch (vr_reload_mode 3)\n");
            return;
        }
        target = body::ammoPouchPosition(st);
        glm::vec3 mid; // (the zones': their box's middle, as the holsters')
        if (zones::enabled() && zones::boxMiddle(st, zones::ZoneAmmoPouch, mid))
        {
            target = mid;
        }
        // (ammomags: "ammopouch <left>": moved that many units to the pouch's left, negative its right: its halves.)
        if (glm::vec3 box[4]; Cmd_Argc() > 3 && view::ammoPouchRounds(box) && glm::length(box[2]) > 1e-6f)
        {
            target += glm::normalize(box[2]) * static_cast<float>(Q_atof(Cmd_Argv(3)));
        }
        Con_Printf("vr_mock_hand_to: the ammo pouch: %.1f %.1f %.1f\n", target.x, target.y, target.z);
    }
    else
    {
        if (!st.loadPortValid[1 - hand])
        {
            Con_Printf("vr_mock_hand_to: the other hand holds no gun with a loading port\n");
            return;
        }
        target = st.loadPort[1 - hand];
        Con_Printf("vr_mock_hand_to: the other hand's gun's loading port: %.1f %.1f %.1f\n", target.x, target.y, target.z);
        if (glm::vec3 ref; !loadPortMid && view::heldRoundRef(hand, ref))
        {
            target -= ref - st.pos[hand]; // (a magazine's top, a shell's middle)
            if (const int num = held::heldEntity(hand); num > 0)
            {
                const entity_t& e = cl_entities[num];
                Con_Printf("vr_mock_hand_to: held %d at %.1f %.1f %.1f angles %.1f %.1f %.1f, its reference %.1f %.1f %.1f\n",
                           num,
                           e.origin[0],
                           e.origin[1],
                           e.origin[2],
                           e.angles[0],
                           e.angles[1],
                           e.angles[2],
                           ref.x,
                           ref.y,
                           ref.z);
            }
        }
        else if (const int num = held::heldEntity(hand); loadPortMid && num > 0 && num < cl_max_edicts)
        {
            const entity_t& e = cl_entities[num]; // (lportmid: its middle, not its reference point)
            target -= geom::vec(e.origin) - st.pos[hand];
        }
        target.z -= Cmd_Argc() >= 4 ? Q_atof(Cmd_Argv(3)) : 0.f;
        if (Cmd_Argc() == 7) // (a correction in the world, units: mp_disarm's eye on the server's round and port)
        {
            target += glm::vec3{Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6))};
        }
    }
    moveHandTo(hand, target);
}

// The entity of that classname nearest you (a limb cut off: vr_limb), `units` over its origin (Limb gore's grab
// test).
void handToNearest(int hand)
{
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    const edict_t*  player = EDICT_NUM(1);
    const glm::vec3 from{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    glm::vec3       target{0.f};
    float           best  = 1e30f;
    int             found = 0;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), Cmd_Argv(3)) != 0)
        {
            continue;
        }
        // (Not one already taken: a pickup put in the pack stays, undrawn and not solid, until it is removed or comes
        // back: room 8's second box of shells found the first, collected, by the hand at the holster.)
        if (!*PR_GetString(e->v.model) && static_cast<int>(e->v.solid) == SOLID_NOT)
        {
            continue;
        }
        const glm::vec3 at{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        if (glm::distance(at, from) < best)
        {
            best   = glm::distance(at, from);
            target = at;
            found  = i;
        }
    }
    PR_PopQCVM(oldVm);
    if (!found)
    {
        Con_Printf("vr_mock_hand_to: no %s\n", Cmd_Argv(3));
        return;
    }
    // ("head": the middle of its head zone, the neck snap's: foegrab::headZoneCentre; then `units` over it.)
    const bool head = Cmd_Argc() >= 5 && !q_strcasecmp(Cmd_Argv(4), "head");
    if (head)
    {
        PR_PushQCVM(&sv.qcvm, &oldVm);
        const bool zone = foegrab::headZoneCentre(EDICT_NUM(found), target);
        PR_PopQCVM(oldVm);
        if (!zone)
        {
            Con_Printf("vr_mock_hand_to: %s %d has no head zone\n", Cmd_Argv(3), found);
            return;
        }
    }
    target.z += Cmd_Argc() >= 5 + (head ? 1 : 0) ? Q_atof(Cmd_Argv(4 + (head ? 1 : 0))) : 0.f;
    // ("nearest <class> <units> palm": the palm's middle there, not the hand's point (hands::palmPoint): a fist closing
    // on a small thing lying about, whatever way it came to rest; reload_test's lying shell.)
    const bool palm = !head && Cmd_Argc() >= 6 && !q_strcasecmp(Cmd_Argv(5), "palm");
    Con_Printf("vr_mock_hand_to: %s %d%s: %.1f %.1f %.1f%s\n",
               Cmd_Argv(3),
               found,
               head ? "'s head" : "",
               target.x,
               target.y,
               target.z,
               palm ? " (the palm)" : "");
    if (palm)
    {
        const hands::State& st = hands::current();
        target -= hands::palmPoint(st, hand) - st.pos[hand];
    }
    moveHandTo(hand, target);
}

// "nearestmodel <substring> [<units>]": at the origin of the drawn entity nearest you whose model's name holds
// `substring` (none of your own view's, not you), `units` over it. The client's entities, so a remote client's too (no
// server there: MP B10b, a round another player dropped).
void handToNearestModel(int hand)
{
    if (cls.state != ca_connected || cl.viewentity <= 0)
    {
        Con_Printf("vr_mock_hand_to: not connected\n");
        return;
    }
    const glm::vec3 me       = geom::vec(cl_entities[cl.viewentity].origin);
    const entity_t* best     = nullptr;
    float           bestDist = 0.f;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || e < cl_entities || e >= cl_entities + cl_max_edicts || !e->model || view::find(e) ||
            e == &cl_entities[cl.viewentity] || !ZA_STRSTR(e->model->name, Cmd_Argv(3)))
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->origin), me);
        if (!best || d < bestDist)
        {
            best     = e;
            bestDist = d;
        }
    }
    if (!best)
    {
        Con_Printf("vr_mock_hand_to: no drawn %s\n", Cmd_Argv(3));
        return;
    }
    glm::vec3 target = geom::vec(best->origin);
    target.z += Cmd_Argc() >= 5 ? Q_atof(Cmd_Argv(4)) : 0.f;
    Con_Printf("vr_mock_hand_to: %s (entity %d): %.1f %.1f %.1f\n",
               best->model->name,
               static_cast<int>(best - cl_entities),
               target.x,
               target.y,
               target.z);
    moveHandTo(hand, target);
}

// A ragdoll's limb (vr_ragdoll: the grab tests), `units` over its middle; or where the hand is moved by a
// world offset (units).
void handToRagdollOrBy(int hand, bool by)
{
    const hands::State& st = hands::current();
    glm::vec3           target{0.f};
    if (by)
    {
        target = st.pos[hand] + glm::vec3{Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5))};
    }
    else if (sv.active && svs.maxclients >= 1)
    {
        qcvm_t* oldVm = nullptr;
        PR_PushQCVM(&sv.qcvm, &oldVm);
        // (Part "near": the one nearest the hand; "head": its rig's head; "neck": its head's joint; a name (its
        // beginning, e.g. "shin_r"): the first part so named; else its number.)
        const edict_t* player  = progs::playerEdict();
        const char*    which   = Cmd_Argv(3);
        const bool     nearest = !q_strcasecmp(which, "near");
        const bool     named   = !nearest && q_strcasecmp(which, "head") && q_strcasecmp(which, "neck") &&
                                 ((which[0] >= 'a' && which[0] <= 'z') || (which[0] >= 'A' && which[0] <= 'Z'));
        const int num = box3d::ragdollPartCentre(nearest ? hands::current().pos[hand] : geom::vec(player->v.origin),
                                                 nearest                        ? -1
                                                 : named                        ? -4
                                                 : !q_strcasecmp(which, "head") ? -2
                                                 : !q_strcasecmp(which, "neck") ? -3
                                                                                : Q_atoi(which),
                                                 target,
                                                 named ? which : nullptr);
        PR_PopQCVM(oldVm);
        if (!num)
        {
            Con_Printf("vr_mock_hand_to: no ragdoll, or no such part\n");
            return;
        }
        target.z += Cmd_Argc() >= 5 ? Q_atof(Cmd_Argv(4)) : 0.f;
        Con_Printf("vr_mock_hand_to: ragdoll %d, its part %s: %.1f %.1f %.1f\n",
                   num,
                   Cmd_Argv(3),
                   target.x,
                   target.y,
                   target.z);
    }
    moveHandTo(hand, target);
}

void mockHandTo_f()
{
    const int  hand     = Cmd_Argc() >= 2 ? mockHand(Cmd_Argv(1)) : -1;
    const bool agPalm   = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "agweaponpalm");
    const bool agWeapon = (Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "agweapon")) || agPalm;
    // ("weaponpalmfwd": weaponpalm with its fraction from the end behind (0) to the end ahead (1, a gun's muzzle, a
    // blade's point), as agweapon's, however it lies: weaponpalm's ends are whichever its drawn points find first.)
    const bool weaponFwd  = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "weaponpalmfwd");
    const bool weaponPalm = (Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "weaponpalm")) || weaponFwd;
    const bool weapon     = (Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "weapon")) || agWeapon || weaponPalm;
    const bool spot       = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "spot");
    const bool carried    = Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(2), "carried");
    const bool inHeld     = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "held");
    const bool button     = (Cmd_Argc() == 3 || Cmd_Argc() == 4) && !q_strcasecmp(Cmd_Argv(2), "button");
    const bool screenButt = (Cmd_Argc() == 4 || Cmd_Argc() == 5) && !q_strcasecmp(Cmd_Argv(2), "screenbutt");
    const bool wrist      = screenButt || (Cmd_Argc() >= 4 && Cmd_Argc() <= 6 && !q_strcasecmp(Cmd_Argv(2), "screen"));
    // ("heldspot <index> palm": the hand's palm there, not its point: a cup is taken by the palm.)
    const bool heldSpot    = (Cmd_Argc() == 4 || (Cmd_Argc() == 5 && !q_strcasecmp(Cmd_Argv(4), "palm"))) &&
                             !q_strcasecmp(Cmd_Argv(2), "heldspot");
    const bool ragdollPart = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "ragdoll");
    const bool by          = Cmd_Argc() == 6 && !q_strcasecmp(Cmd_Argv(2), "by");
    const bool nearestOf   = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "nearest");
    const bool ammoPouch   = (Cmd_Argc() == 3 || Cmd_Argc() == 4) && !q_strcasecmp(Cmd_Argv(2), "ammopouch");
    const bool loadPortMid = Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(2), "lportmid");
    const bool loadPort = ((Cmd_Argc() == 3 || Cmd_Argc() == 4 || Cmd_Argc() == 7) && !q_strcasecmp(Cmd_Argv(2), "lport")) ||
                          loadPortMid;
    const bool magPalm = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "magpalm");
    const bool magHeld = Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "magheld");
    if (Cmd_Argc() >= 4 && (!q_strcasecmp(Cmd_Argv(2), "mag") || magPalm || magHeld) && hand >= 0)
    {
        handToMag(hand, magPalm, magHeld);
        return;
    }
    if (Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "wbutton") && hand >= 0)
    {
        handToWallButton(hand);
        return;
    }
    if (hand >= 0 && Cmd_Argc() >= 4 && !q_strcasecmp(Cmd_Argv(2), "setupbutton"))
    {
        // "setupbutton <index>": at Holster Setup's panel button `index` (vr_holstersetup.cpp: 0 Symmetry, 1 Undo, 2
        // Reset Holster, 3 Reset All, 4 Cancel, 5 Done).
        glm::vec3 target;
        if (!holstersetup::buttonPoint(Q_atoi(Cmd_Argv(3)), target))
        {
            Con_Printf("vr_mock_hand_to: no Holster Setup button %s\n", Cmd_Argv(3));
            return;
        }
        moveHandTo(hand, target);
        return;
    }
    const bool lighterSlot = Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "lighter");
    if (hand >= 0 && Cmd_Argc() >= 3 && (lighterSlot || !q_strcasecmp(Cmd_Argv(2), "torch")))
    {
        // "lighter [x y z]" in lighter model axes, or "torch [along left out]": at the belt torch's slot's middle as its
        // settings put it (flashlight::beltSlot), plus units along its beam, its left and its switch's side (round 26, flash_grab_test.py slot).
        flashlight::BeltSlot slot;
        if (!(lighterSlot ? lighterpose::beltSlot : flashlight::beltSlot)(hands::current(), slot))
        {
            Con_Printf("vr_mock_hand_to: no belt %s\n", Cmd_Argv(2));
            return;
        }
        const glm::vec3 off{Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 0.f,
                            Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 0.f,
                            Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 0.f};
        moveHandTo(hand, slot.middle + slot.rot * off);
        return;
    }
    if (hand >= 0 && Cmd_Argc() >= 4 &&
        (!q_strcasecmp(Cmd_Argv(2), "bladehandle") || !q_strcasecmp(Cmd_Argv(2), "bladebutton")))
    {
        handToBladehandle(hand);
        return;
    }
    if (hand >= 0 && Cmd_Argc() >= 4 &&
        (!q_strcasecmp(Cmd_Argv(2), "posepart") || !q_strcasecmp(Cmd_Argv(2), "posebutton")))
    {
        handToPosePart(hand);
        return;
    }
    if (hand >= 0 && Cmd_Argc() >= 4 &&
        (!q_strcasecmp(Cmd_Argv(2), "zone") || !q_strcasecmp(Cmd_Argv(2), "zonegrip") ||
         !q_strcasecmp(Cmd_Argv(2), "zonepalm") || !q_strcasecmp(Cmd_Argv(2), "zonebox") ||
         !q_strcasecmp(Cmd_Argv(2), "zonehandle")))
    {
        handToZone(hand);
        return;
    }
    if (hand >= 0 && ((Cmd_Argc() == 4 && !q_strcasecmp(Cmd_Argv(2), "holster")) ||
                      (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(2), "grenadepouch"))))
    {
        handToHolster(hand);
        return;
    }
    if ((Cmd_Argc() == 3 || Cmd_Argc() == 4) && !q_strcasecmp(Cmd_Argv(2), "pouchport") && hand >= 0)
    {
        handToPouchPort(hand);
        return;
    }
    if (Cmd_Argc() >= 4 && Cmd_Argc() <= 7 && !q_strcasecmp(Cmd_Argv(2), "pouchmag") && hand >= 0)
    {
        handToPouchMag(hand);
        return;
    }
    if ((ammoPouch || loadPort) && hand >= 0)
    {
        handToAmmoOrLoadPort(hand, ammoPouch, loadPortMid);
        return;
    }
    if (nearestOf && hand >= 0 && sv.active && svs.maxclients >= 1)
    {
        handToNearest(hand);
        return;
    }
    if (hand >= 0 && Cmd_Argc() >= 4 && Cmd_Argc() <= 5 && !q_strcasecmp(Cmd_Argv(2), "nearestmodel"))
    {
        handToNearestModel(hand);
        return;
    }
    if (hand >= 0 && Cmd_Argc() >= 5 && !q_strcasecmp(Cmd_Argv(2), "touch"))
    {
        // The touchscreen (vr_touch.hpp): the fingertip `cm` (0) in front of the screen an app asks touches of, at its
        // pixel (x, y); a step to 0 or under touches it, back out to 2 lets go.
        glm::vec3 target{0.f};
        if (!touch::handTarget(hand, Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4)), Cmd_Argc() >= 6 ? Q_atof(Cmd_Argv(5)) : 0.f, target))
        {
            Con_Printf("vr_mock_hand_to: no touchscreen asked for (Doom: vr_doom 1)\n");
            return;
        }
        moveHandTo(hand, target);
        return;
    }
    if ((ragdollPart || by) && hand >= 0)
    {
        handToRagdollOrBy(hand, by);
        return;
    }
    if (hand < 0 || (!weapon && !spot && !carried && !inHeld && !button && !wrist && !heldSpot && Cmd_Argc() != 5))
    {
        Con_Printf(
            "usage: vr_mock_hand_to <main|off> <x> <y> <z>\n"
            "       vr_mock_hand_to <main|off> touch <x> <y> [<cm in front>]\n"
            "       vr_mock_hand_to <main|off> weapon|weaponpalm|weaponpalmfwd <fraction> [<height cm>]\n"
            "       vr_mock_hand_to <main|off> spot <hotspot index> [<height cm>]\n"
            "       vr_mock_hand_to <main|off> carried\n"
            "       vr_mock_hand_to <main|off> held <fraction> [<cm>]\n"
            "       vr_mock_hand_to <main|off> button [<units off its face>]\n"
            "       vr_mock_hand_to <main|off> screen|screenbutt <cm> [<side cm>] [<part>]\n"
            "       vr_mock_hand_to <main|off> heldspot <hotspot index>\n"
            "       vr_mock_hand_to <main|off> mag <along -1..1> [<units off its side>]\n"
            "       vr_mock_hand_to <main|off> ragdoll <part|near|head> [<units over it>]\n"
            "       vr_mock_hand_to <main|off> by <dx> <dy> <dz>\n"
            "       vr_mock_hand_to <main|off> nearest <classname> [<units over it>]\n"
            "       vr_mock_hand_to <main|off> nearestmodel <model name part> [<units over it>]\n"
            "       vr_mock_hand_to <main|off> ammopouch [<left units>]\n"
            "       vr_mock_hand_to <main|off> pouchport [<units above>]\n"
            "       vr_mock_hand_to <main|off> pouchmag <slot> [<up> [<left> [<out>]]]\n"
            "       vr_mock_hand_to <main|off> holster <0..5>\n"
            "       vr_mock_hand_to <main|off> grenadepouch\n"
            "       vr_mock_hand_to <main|off> lport [<units below it> [<dx> <dy> <dz>]]\n"
            "       vr_mock_hand_to <main|off> lportmid\n");
        return;
    }
    glm::vec3 target{0.f};
    if (heldSpot)
    {
        const view::WeaponHotspot h = view::weaponHotspot(1 - hand, Q_atoi(Cmd_Argv(3)));
        if (h.type == 0)
        {
            Con_Printf("vr_mock_hand_to: the other hand holds no weapon, or it has no such hotspot\n");
            return;
        }
        target = h.pos;
        if (Cmd_Argc() == 5)
        {
            const hands::State& st = hands::current();
            target -= hands::palmPoint(st, hand) - st.pos[hand];
        }
        Con_Printf("vr_mock_hand_to: the other hand's weapon's hotspot %d (type %d): %.1f %.1f %.1f\n",
                   Q_atoi(Cmd_Argv(3)),
                   h.type,
                   target.x,
                   target.y,
                   target.z);
    }
    if (button && !gearlights::buttonHandTarget(hand, Cmd_Argc() == 4 ? Q_atof(Cmd_Argv(3)) : 0.f, target))
    {
        Con_Printf("vr_mock_hand_to: no gadget shown\n");
        return;
    }
    const char* const part = screenButt ? "butt" : Cmd_Argc() == 6 ? Cmd_Argv(5) : nullptr;
    if (wrist &&
        !bullettime::tapHandTarget(hand, Q_atof(Cmd_Argv(3)), Cmd_Argc() >= 5 ? Q_atof(Cmd_Argv(4)) : 0.f, part, target))
    {
        Con_Printf("vr_mock_hand_to: no gadget shown%s\n", part ? ", or no such part (no gun in that hand)" : "");
        return;
    }
    if (!carried && !weapon && !spot && !inHeld && !button && !wrist && !heldSpot)
    {
        target = glm::vec3{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
    }
    if (carried && !twohand::carriedHandle(1 - hand, target))
    {
        Con_Printf("vr_mock_hand_to: the other hand carries no weapon\n");
        return;
    }
    const float height = Cmd_Argc() >= 5 ? Q_atof(Cmd_Argv(4)) : 0.f;
    // (agweapon's 5th word: "left" or "right", a dual wielder's weapon in that hand; else the nearest)
    const int side = agWeapon && Cmd_Argc() >= 6
                         ? (!q_strcasecmp(Cmd_Argv(5), "left")    ? 1
                            : !q_strcasecmp(Cmd_Argv(5), "right") ? 2
                                                                  : 0)
                         : 0;
    if (weapon && !weaponPoint(Q_atof(Cmd_Argv(3)), height, target, agWeapon, side, weaponFwd))
    {
        Con_Printf("vr_mock_hand_to: no weapon lying about\n");
        return;
    }
    if (agPalm || weaponPalm)
    {
        const hands::State& st = hands::current();
        target -= hands::palmPoint(st, hand) - st.pos[hand]; // (its palm's middle there, not the hand's point)
    }
    if (inHeld)
    {
        if (!view::heldWeaponPoint(1 - hand, Q_atof(Cmd_Argv(3)), height, target))
        {
            Con_Printf("vr_mock_hand_to: the other hand holds no weapon\n");
            return;
        }
        Con_Printf("vr_mock_hand_to: the other hand's weapon, %.2f of the way to its tip: %.1f %.1f %.1f\n",
                   Q_atof(Cmd_Argv(3)),
                   target.x,
                   target.y,
                   target.z);
    }
    if (spot && !weaponSpot(Q_atoi(Cmd_Argv(3)), height, target))
    {
        Con_Printf("vr_mock_hand_to: no weapon lying about, or no such hotspot (none, or a cup)\n");
        return;
    }
    moveHandTo(hand, target);
}

// vr_mock_hand_aim <main|off> <x> <y> <z> | monster | off: keeps the hand turned (every frame, until "off") so that
// what it holds aims (hands::State::aimRot, from its muzzle) at that world point, or at the middle of the live monster
// nearest the player: scripted shooting (vrtutorial's playthrough, Misc/quakevr/maps/vrtutorial_playtest.py).
struct MockAim
{
    bool on{false};
    bool monster{false};
    int part{-4}; // "ragdoll <part>": the middle of that part of the ragdoll nearest the player (-1 nearest, -2 its head)
    glm::vec3 point{0.f};
};
MockAim mockAim[HAND_COUNT];

void mockHandAim_f()
{
    const int  hand    = Cmd_Argc() >= 3 ? mockHand(Cmd_Argv(1)) : -1;
    const bool ragdoll = Cmd_Argc() == 4 && !q_strcasecmp(Cmd_Argv(2), "ragdoll");
    if (hand < 0 || hand >= HAND_COUNT || (Cmd_Argc() != 3 && Cmd_Argc() != 5 && !ragdoll))
    {
        Con_Printf("vr_mock_hand_aim <main|off> <x> <y> <z> | monster | ragdoll <part> | off\n");
        return;
    }
    MockAim& a = mockAim[hand];
    a.on       = q_strcasecmp(Cmd_Argv(2), "off") != 0;
    a.monster  = Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(2), "monster");
    a.part     = ragdoll ? Q_atoi(Cmd_Argv(3)) : -4;
    if (Cmd_Argc() == 5)
    {
        a.point = {Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
    }
}

// The middle of the live monster nearest the player (false: none).
bool nearestMonster(glm::vec3& out)
{
    if (!sv.active)
    {
        return false;
    }
    const progs::ServerVm vm;
    const edict_t*        player = progs::playerEdict();
    const glm::vec3       from{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const auto            middle = [](const edict_t* e)
    {
        return glm::vec3{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f,
                         (e->v.absmin[1] + e->v.absmax[1]) * 0.5f,
                         (e->v.absmin[2] + e->v.absmax[2]) * 0.5f};
    };
    float          best    = 1e30f;
    const edict_t* nearest = progs::nearestBy(svs.maxclients + 1,
                                              1e30f,
                                              [&](const edict_t* e)
    {
        // (Not a training dummy, vr_dummy: it never dies; vrtutorial's in room 12b, nearer through the wall than the
        // arena's next wave, drew the playtest's walk out of the arena between waves.)
        const bool live = (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f && e->v.takedamage != 0.f &&
                          ZA_STRCMP(PR_GetString(e->v.classname), "vr_dummy") != 0;
        return live ? glm::distance(middle(e), from) : 1e30f;
    },
                                              &best);
    if (nearest)
    {
        out = middle(nearest);
    }
    return best < 1e29f;
}

// The middle of part `part` of the ragdoll nearest the player (vr_mock_hand_aim's "ragdoll"; false: none).
bool ragdollPartTarget(int part, glm::vec3& out)
{
    if (!sv.active)
    {
        return false;
    }
    progs::ServerVm serverVm;
    const edict_t*  player = progs::playerEdict();
    const bool      found  = box3d::ragdollPartCentre(geom::vec(player->v.origin), part, out) != 0;
    return found;
}

// A frame of vr_mock_hand_aim: the hand's orientation turned (most of the way) from its aim last frame to the target.
void aimFrame()
{
    const hands::State& st = hands::current();
    if (!st.valid)
    {
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        MockAim&  a      = mockAim[h];
        glm::vec3 target = a.point;
        if (!a.on || (a.monster && !nearestMonster(target)) || (a.part > -4 && !ragdollPartTarget(a.part, target)))
        {
            continue;
        }
        const glm::vec3 cur   = hands::forward(st.aimRot[h]);
        const glm::vec3 from  = glm::length(st.muzzle[h]) > 0.f ? st.muzzle[h] : st.pos[h];
        const glm::vec3 want  = glm::normalize(target - from);
        const glm::vec3 axis  = glm::cross(cur, want);
        const float     s     = glm::length(axis);
        const float     angle = glm::atan(s, glm::dot(cur, want));
        if (s < 1e-6f || angle < 1e-4f)
        {
            continue;
        }
        glm::vec3 fwd, right, up;
        hands::angleVectors(glm::vec3{0.f, hands::playSpaceYaw(), 0.f}, fwd, right, up);
        const glm::vec3 w = axis / s;
        const glm::vec3 t{glm::dot(w, right), glm::dot(w, up), -glm::dot(w, fwd)};
        if (!mockHandRotSet[h])
        {
            mockHandRot[h]    = standingPose().hands[h].orientation;
            mockHandRotSet[h] = true;
        }
        mockHandRot[h] = glm::normalize(glm::angleAxis(angle * 0.8f, t) * mockHandRot[h]);
    }
}

// vr_mock_walk_to <x> <y> [<radius>] | off: an autopilot for scripted walks (vrtutorial_playtest.py): every frame the
// head turns to face the point (vr_movement_mode 1: the stick moves you where the head looks) and the moving stick is
// pushed forward, until the player's origin is within `radius` (16) of it ("vr_mock_walk_to: arrived at x y z") or has
// come no nearer for 2 seconds ("vr_mock_walk_to: stuck at x y z"); then the stick lets go. The head keeps its pitch.
// "nearest <classname> <radius> [<within>]": towards the nearest entity of that class (only one within `within`).
struct MockWalk
{
    bool  on{false};
    bool  monster{false}; // "monster": towards the nearest live monster
    char  klass[64]{};    // "nearest <classname>": towards the nearest entity of that classname
    float within{1e30f};  // (and only one within this: "nearest <classname> <radius> <within>"; none: "no <classname>")
    glm::vec2 target{0.f};
    float     radius{16.f};
    float     best{1e30f};
    double    bestTime{0.0};
};
MockWalk mockWalk;

void mockWalkTo_f()
{
    if (Cmd_Argc() == 2 && !q_strcasecmp(Cmd_Argv(1), "off"))
    {
        mockWalk.on                     = false;
        mockInput.hands[HAND_OFF].stick = {0.f, 0.f};
        return;
    }
    const bool nearest = (Cmd_Argc() == 4 || Cmd_Argc() == 5) && !q_strcasecmp(Cmd_Argv(1), "nearest");
    if (Cmd_Argc() != 3 && Cmd_Argc() != 4 && !nearest)
    {
        Con_Printf(
            "vr_mock_walk_to <x> <y> [<radius>] | monster <radius> | nearest <classname> <radius> [<within>] | "
            "off\n");
        return;
    }
    mockWalk.on       = true;
    mockWalk.monster  = !q_strcasecmp(Cmd_Argv(1), "monster");
    mockWalk.klass[0] = 0;
    if (nearest)
    {
        q_strlcpy(mockWalk.klass, Cmd_Argv(2), sizeof(mockWalk.klass));
        mockWalk.target   = {0.f, 0.f};
        mockWalk.radius   = static_cast<float>(Q_atof(Cmd_Argv(3)));
        mockWalk.within   = Cmd_Argc() == 5 ? static_cast<float>(Q_atof(Cmd_Argv(4))) : 1e30f;
        mockWalk.best     = 1e30f;
        mockWalk.bestTime = realtime;
        return;
    }
    mockWalk.target = {Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2))};
    mockWalk.radius = Cmd_Argc() == 4 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 16.f;
    if (mockWalk.monster)
    {
        mockWalk.radius = static_cast<float>(Q_atof(Cmd_Argv(2)));
    }
    mockWalk.best     = 1e30f;
    mockWalk.bestTime = realtime;
}

// vr_mock_turn_to <yaw>: turns the player (the turning stick pushed, smooth turning) until he faces `yaw` (world
// degrees, within 2), the head straight ahead: "vr_mock_turn_to: facing <yaw>". The plays (vr_mock_play) are in the
// play space's axes: turned so, a punch or a throw goes that way.
struct MockTurn
{
    bool  on{false};
    bool  monster{false}; // "monster": facing the nearest live monster, every frame, until "off"
    float yaw{0.f};
};
MockTurn mockTurn;

void mockTurnTo_f()
{
    if (Cmd_Argc() != 2)
    {
        Con_Printf("vr_mock_turn_to <yaw> | monster | off\n");
        return;
    }
    mockTurn.on      = q_strcasecmp(Cmd_Argv(1), "off") != 0;
    mockTurn.monster = !q_strcasecmp(Cmd_Argv(1), "monster");
    mockTurn.yaw     = static_cast<float>(Q_atof(Cmd_Argv(1)));
    if (!mockTurn.on)
    {
        mockInput.hands[HAND_MAIN].stick = {0.f, 0.f};
    }
    if (glm::vec3 m; mockTurn.monster)
    {
        if (nearestMonster(m))
        {
            // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): m: filled by nearestMonster, which returned true
            Con_Printf("vr_mock_turn_to: the nearest monster at %.0f %.0f %.0f\n", m.x, m.y, m.z);
        }
        else
        {
            Con_Printf("vr_mock_turn_to: no monster\n");
        }
    }
    mockHeadOrientation = glm::quat{1.f, 0.f, 0.f, 0.f};
}

void turnFrame()
{
    if (!mockTurn.on)
    {
        return;
    }
    if (glm::vec3 m; mockTurn.monster)
    {
        if (!nearestMonster(m))
        {
            mockInput.hands[HAND_MAIN].stick = {0.f, 0.f};
            return;
        }
        qcvm_t* oldVm = nullptr; // (the server's player: where it is now)
        PR_PushQCVM(&sv.qcvm, &oldVm);
        const edict_t* player = EDICT_NUM(1);
        const float    px = player->v.origin[0], py = player->v.origin[1];
        PR_PopQCVM(oldVm);
        // NOLINTNEXTLINE(clang-analyzer-core.UndefinedBinaryOperatorResult): m: filled by nearestMonster, which returned true
        mockTurn.yaw = glm::degrees(glm::atan(m.y - py, m.x - px));
    }
    float diff = mockTurn.yaw - hands::playSpaceYaw();
    diff -= 360.f * glm::floor((diff + 180.f) / 360.f);
    if (mockTurn.monster && glm::abs(diff) < 2.f)
    {
        mockInput.hands[HAND_MAIN].stick = {0.f, 0.f};
        return;
    }
    if (glm::abs(diff) < 2.f)
    {
        mockTurn.on                      = false;
        mockInput.hands[HAND_MAIN].stick = {0.f, 0.f};
        Con_Printf("vr_mock_turn_to: facing %.0f\n", hands::playSpaceYaw());
        return;
    }
    // (at least 0.4: under the stick's dead zone it would not turn at all)
    mockInput.hands[HAND_MAIN].stick = {-glm::sign(diff) * glm::clamp(glm::abs(diff) / 25.f, 0.4f, 1.f), 0.f};
}

void walkFrame()
{
    turnFrame();
    if (!mockWalk.on || !sv.active)
    {
        return;
    }
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    const edict_t*  player = progs::playerEdict();
    const glm::vec3 at{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    PR_PopQCVM(oldVm);
    if (glm::vec3 m; mockWalk.monster)
    {
        if (!nearestMonster(m))
        {
            mockInput.hands[HAND_OFF].stick = {0.f, 0.f};
            return;
        }
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): m: filled by nearestMonster, which returned true
        mockWalk.target = {m.x, m.y};
    }
    if (mockWalk.klass[0])
    {
        // the nearest entity of that classname (its box's middle)
        float best = mockWalk.within;
        PR_PushQCVM(&sv.qcvm, &oldVm);
        progs::forEachEdict(svs.maxclients + 1,
                            [&](const edict_t* e)
        {
            if (ZA_STRCMP(PR_GetString(e->v.classname), mockWalk.klass) != 0)
            {
                return;
            }
            const glm::vec2 mid{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f, (e->v.absmin[1] + e->v.absmax[1]) * 0.5f};
            if (glm::distance(mid, glm::vec2{at.x, at.y}) < best)
            {
                best            = glm::distance(mid, glm::vec2{at.x, at.y});
                mockWalk.target = mid;
            }
        });
        PR_PopQCVM(oldVm);
        if (best >= mockWalk.within)
        {
            mockWalk.on                     = false;
            mockInput.hands[HAND_OFF].stick = {0.f, 0.f};
            Con_Printf("vr_mock_walk_to: no %s\n", mockWalk.klass);
            return;
        }
    }
    const glm::vec2 d    = mockWalk.target - glm::vec2{at.x, at.y};
    const float     dist = glm::length(d);
    const char*     done = nullptr;
    if (dist <= mockWalk.radius)
    {
        done = "arrived";
    }
    else if (dist < mockWalk.best - 1.f)
    {
        mockWalk.best     = dist;
        mockWalk.bestTime = realtime;
    }
    else if (realtime - mockWalk.bestTime > 2.0)
    {
        done = "stuck";
    }
    if (done)
    {
        mockWalk.on                     = false;
        mockInput.hands[HAND_OFF].stick = {0.f, 0.f};
        Con_Printf("vr_mock_walk_to: %s at %.0f %.0f %.0f\n", done, at.x, at.y, at.z);
        return;
    }
    const float     yaw             = glm::degrees(glm::atan(d.y, d.x)) - hands::playSpaceYaw();
    const glm::vec3 headFwd         = mockHeadOrientation * glm::vec3{0.f, 0.f, -1.f};
    const float     pitch           = glm::asin(glm::clamp(headFwd.y, -1.f, 1.f));
    mockHeadOrientation             = glm::angleAxis(glm::radians(yaw), glm::vec3{0.f, 1.f, 0.f}) *
                                      glm::angleAxis(pitch, glm::vec3{1.f, 0.f, 0.f});
    mockInput.hands[HAND_OFF].stick = {0.f, glm::clamp(dist / 64.f, 0.35f, 1.f)}; // (slowing down: little overshoot)
}

// vr_mock_camera <x> <y> <z> <pitch> <yaw>: the eyes drawn from there (tracking space, metres; pitch down positive)
// instead of from the head, which stays where it is (the body and the hands with it): a spectator's view of the
// player, for screenshots. "vr_mock_camera" alone: from the head again.
bool      mockCameraSet = false;
glm::vec3 mockCameraPos{0.f};
glm::quat mockCameraRot{1.f, 0.f, 0.f, 0.f};

// setMockEyeCameras: each eye from its own world point (the glitch finder's front and side views in one eyeshot).
struct EyeCams
{
    bool      on{false};
    glm::vec3 at[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     pitch[2]{0.f, 0.f}, yaw[2]{0.f, 0.f};
};
EyeCams eyeCams;

// resetMockState's calls so far: the backend's own scripted moves (their velocities, the shake) start again when it
// sees a new count (MockBackend::beginFrame).
za::U64 mockResetCount = 0;

void mockCamera_f()
{
    if (Cmd_Argc() == 1)
    {
        mockCameraSet = false;
        return;
    }
    if (Cmd_Argc() != 6)
    {
        Con_Printf("usage: vr_mock_camera [<x> <y> <z> <pitch> <yaw>]\n");
        return;
    }
    mockCameraSet = true;
    mockCameraPos = {Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    mockCameraRot = glm::angleAxis(glm::radians(Q_atof(Cmd_Argv(5))), glm::vec3{0.f, 1.f, 0.f}) *
                    glm::angleAxis(-glm::radians(Q_atof(Cmd_Argv(4))), glm::vec3{1.f, 0.f, 0.f});
}

// vr_mock_stick <main|off> <x> <y>
void mockStick_f()
{
    const int hand = Cmd_Argc() == 4 ? mockHand(Cmd_Argv(1)) : -1;
    if (hand < 0)
    {
        Con_Printf("usage: vr_mock_stick <main|off> <x> <y>\n");
        return;
    }
    mockInput.hands[hand].stick = {Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
}

// vr_mock_swing: the main hand swings on a 60cm arm around the shoulder, from behind the head
// to in front of the chest and back, with exact velocities (as a runtime reports them). vr_mock_swing_both: the off
// hand too, rigidly with it.
void swing(Pose& hand, double time, float period)
{
    const glm::vec3 shoulder{0.2f, 1.45f, 0.f};
    constexpr float radius    = 0.6f;
    constexpr float centre    = 0.6f; // radians forward from straight up
    constexpr float amplitude = 0.9f;

    const float w         = 2.f * 3.14159265f / period;
    const float phase     = static_cast<float>(za::fmod(time, static_cast<double>(period))) * w;
    const float theta     = centre + amplitude * za::sin(phase);
    const float thetaRate = amplitude * w * za::cos(phase);

    // theta 0 is straight up; increasing theta brings the hand forward (-z) and down.
    hand.position        = shoulder + radius * glm::vec3{0.f, za::cos(theta), -za::sin(theta)};
    hand.orientation     = glm::angleAxis(-(theta - 1.2f), glm::vec3{1.f, 0.f, 0.f});
    hand.linearVelocity  = radius * thetaRate * glm::vec3{0.f, -za::sin(theta), -za::cos(theta)};
    hand.angularVelocity = glm::vec3{-thetaRate, 0.f, 0.f};
    hand.velocityValid   = true;
}

// vr_mock_armpump: both hands pump forward and back from where they are (-z forward) as in running, `period` seconds a
// swing, `amp` metres either side, in turn (sync: together), rising a little at each end of the swing (as a forearm
// swung from the elbow), with exact velocities. `tilt` degrees turn the line up from forward-back
// (vr_mock_armpump_tilt); `one`: the main hand alone (the off hand still).
void armPump(Pose* hands, double time, float period, float amp, bool sync, float tilt, bool one)
{
    const float     w    = 2.f * 3.14159265f / period;
    const float     base = static_cast<float>(za::fmod(time, static_cast<double>(period))) * w;
    const float     t    = glm::radians(tilt);
    const glm::vec3 line{0.f, za::sin(t), -za::cos(t)};
    for (int h = 0; h < HAND_COUNT; h++)
    {
        Pose& hand = hands[h];
        if (one && h == HAND_OFF)
        {
            hand.linearVelocity  = glm::vec3{0.f};
            hand.angularVelocity = glm::vec3{0.f};
            hand.velocityValid   = true;
            continue;
        }
        const float phase = base + (h == HAND_OFF && !sync ? 3.14159265f : 0.f);
        const float s     = za::sin(phase);
        const float c     = za::cos(phase);
        hand.position += line * (amp * s) + glm::vec3{0.f, 0.25f * amp * s * s, 0.f};
        hand.linearVelocity  = line * (amp * w * c) + glm::vec3{0.f, 0.5f * amp * w * s * c, 0.f};
        hand.angularVelocity = glm::vec3{0.f};
        hand.velocityValid   = true;
    }
}

// The velocity of a pose moved from the console: a scripted move is a jump in one frame, so the
// velocity is measured between moves and held for 40 ms (the engine may run several frames per
// server frame): strokes, throws and swings can be scripted with a move every frame or few.
struct ScriptedMotion
{
    glm::vec3 lastPos{0.f};
    glm::vec3 velocity{0.f};
    double    lastMove = 0.0;

    [[nodiscard]] glm::vec3 update(const glm::vec3& pos, double now)
    {
        if (pos != lastPos)
        {
            velocity = lastMove > 0.0 ? (pos - lastPos) / static_cast<float>(za::clamp(now - lastMove, 0.004, 0.05))
                                      : glm::vec3{0.f};
            lastPos  = pos;
            lastMove = now;
        }
        else if (now - lastMove > 0.04)
        {
            velocity = glm::vec3{0.f};
        }
        return velocity;
    }
};

// A hand's turning, as its angular velocity (tracking space, radians a second), from its orientation's changes: the
// hands turned by vr_mock_hand / vr_mock_hand_turn report it with vr_mock_turn_velocity 1 (the super shotgun's flick
// tests); 0 (the default): none, as before.
struct ScriptedTurn
{
    glm::quat last{1.f, 0.f, 0.f, 0.f};
    glm::vec3 angVel{0.f};
    double    lastMove = 0.0;

    [[nodiscard]] glm::vec3 update(const glm::quat& rot, double now)
    {
        if (rot != last)
        {
            const glm::quat d     = glm::normalize(rot * glm::inverse(last));
            const float     angle = glm::angle(d);
            angVel   = lastMove > 0.0 && angle > 1e-5f
                           ? glm::axis(d) * ((angle > glm::pi<float>() ? angle - glm::two_pi<float>() : angle) /
                                             static_cast<float>(za::clamp(now - lastMove, 0.004, 0.05)))
                           : glm::vec3{0.f};
            last     = rot;
            lastMove = now;
        }
        else if (now - lastMove > 0.04)
        {
            angVel = glm::vec3{0.f};
        }
        return angVel;
    }
};

class MockBackend final : public Backend
{
public:
    [[nodiscard]] const char* name() const override
    {
        return "mock";
    }

    // vr_mock_eye_tracking: an eye tracker (its gaze vr_mock_gaze) or none offered, read live (the foveation's switch).
    [[nodiscard]] EyeTracking eyeTracking() const override
    {
        return vr_mock_eye_tracking.value != 0.f ? EyeTracking::Ready : EyeTracking::NotOffered;
    }

    // vr_mock_angvel_local stands for VirtualDesktopXR's angular velocity (vr_angvel_frame -1 starts from the name).
    [[nodiscard]] const char* runtimeName() const override
    {
        return vr_mock_angvel_local.value ? "mock (VirtualDesktopXR angular velocity)" : "mock";
    }

    [[nodiscard]] bool start() override
    {
        VR_TracyDisplay(0, -1); // mock has no runtime display-period or skipped-period feedback
        ensureTextures();
        return true;
    }

    void stop() override
    {
        for (gfx::Texture& tex : textures)
        {
            gfx::destroyTexture(tex);
            tex = 0;
        }
        width_ = height_ = 0;
    }

    [[nodiscard]] bool beginFrame(TrackingState& tracking, FrameState& frame) override
    {
        if (frameBegun)
        {
            endFrame(false); // the previous frame was not rendered (as OpenXR's backend ends it)
        }
        frameBegun = true;
        mockClockFrame();
        if (vr_mock_refresh.value > 0.f)
        {
            // vr_mock_refresh: a runtime's predicted display period (dynres's budget: the GPU benchmark at 120 Hz)
            profile::noteDisplayPeriod(1000.0 / za::clamp(static_cast<double>(vr_mock_refresh.value), 30.0, 240.0));
        }
        if (seenResets != mockResetCount)
        {
            // resetMockState (vr_test_reset): the scripted moves as a new backend's
            seenResets = mockResetCount;
            za::fill(handMotion, ScriptedMotion{});
            za::fill(handTurn, ScriptedTurn{});
            headMotion  = ScriptedMotion{};
            shake.start = -1.0;
            shake.frame = -10;
        }

        glm::vec3 playVel[HAND_COUNT + 1], playAngVel[HAND_COUNT + 1];
        bool      played[HAND_COUNT + 1]{};
        playFrame(mockNow(), playVel, playAngVel, played);
        mockStallFrame();
        aimFrame();
        walkFrame();
        followFrame();

        tracking       = standingPose();
        tracking.input = mockInput;
        tracking.time  = mockNow();
        for (int h = 0; h < HAND_COUNT; h++)
        {
            if (HandGlide& g = handGlide[h]; g.start >= 0.0)
            {
                const double t = za::clamp((mockNow() - g.start) / za::max(g.length, 1e-3), 0.0, 1.0);
                mockHandPos[h] = glm::mix(g.from, g.to, static_cast<float>(t));
                if (t >= 1.0)
                {
                    g.start = -1.0;
                }
            }
            // (vr_mock_hand_lift: the main hand raised, a test's own: QC sets it at once, no command buffer. On a hand never
            // placed too (its standing pose): test 31's pull never moved the hand before, its tug read the still hold.)
            const glm::vec3 lifted = h == HAND_MAIN ? glm::vec3{0.f, vr_mock_hand_lift.value, vr_mock_hand_pull.value}
                                                    : glm::vec3{0.f, 0.f, vr_mock_hand_pull_off.value};
            tracking.hands[h].position = (mockHandSet[h] ? mockHandPos[h] : tracking.hands[h].position) + lifted;
            if (mockHandRotSet[h])
            {
                tracking.hands[h].orientation = mockHandRot[h];
            }
        }
        if (mockHandSet[mockHead])
        {
            tracking.head.position = mockHandPos[mockHead];
        }
        tracking.head.orientation = mockHeadOrientation;
        if (vr_mock_shake.value != 0.f || vr_mock_shake_turn.value != 0.f)
        {
            // A shaky head (vr_mock_shake): quick small turns (a few incommensurate sines on each axis) and a small
            // wobble of the position (4 mm a degree), over a slow turn (vr_mock_shake_turn), from when it starts.
            // Driven by realtime, which vr_fixed_frames steps by 1/72 s a frame: the same poses every run.
            double& shakeStart = shake.start;
            int&    shakeFrame = shake.frame;
            if (host_framecount > shakeFrame + 1)
            {
                shakeStart = mockNow(); // the shake's time from when it starts
            }
            shakeFrame       = host_framecount;
            const float t    = static_cast<float>(mockNow() - shakeStart);
            const float a    = glm::radians(vr_mock_shake.value);
            const auto  wave = [t](float f1, float f2, float f3, float phase)
            {
                return 0.5f * za::sin(6.2831853f * f1 * t + phase) +
                       0.3f * za::sin(6.2831853f * f2 * t + 2.1f * phase + 1.f) +
                       0.2f * za::sin(6.2831853f * f3 * t + 3.7f * phase + 2.f);
            };
            const float yaw           = glm::radians(vr_mock_shake_turn.value) * t + a * wave(5.3f, 8.9f, 12.7f, 0.3f);
            const float pitch         = a * wave(6.1f, 9.7f, 13.1f, 1.7f);
            const float roll          = a * wave(4.9f, 7.3f, 11.3f, 2.9f);
            tracking.head.orientation = glm::angleAxis(yaw, glm::vec3{0.f, 1.f, 0.f}) * mockHeadOrientation *
                                        glm::angleAxis(-pitch, glm::vec3{1.f, 0.f, 0.f}) *
                                        glm::angleAxis(roll, glm::vec3{0.f, 0.f, -1.f});
            const float m             = 0.004f * vr_mock_shake.value;
            tracking.head.position += m * glm::vec3{wave(5.7f, 9.1f, 12.1f, 0.9f),
                                                    wave(6.7f, 8.3f, 11.9f, 2.3f),
                                                    wave(4.3f, 7.9f, 10.9f, 1.1f)};
        }
        const bool swingBoth = vr_mock_swing.value > 0.f && vr_mock_swing_both.value != 0.f;
        if (vr_mock_swing.value > 0.f)
        {
            // vr_mock_swing_both: the off hand goes with it rigidly, as it was from the main hand (both hands on one
            // weapon swinging it).
            const Pose before = tracking.hands[HAND_MAIN];
            swing(tracking.hands[HAND_MAIN], mockNow(), vr_mock_swing.value);
            if (swingBoth)
            {
                const Pose&     m    = tracking.hands[HAND_MAIN];
                Pose&           o    = tracking.hands[HAND_OFF];
                const glm::quat turn = m.orientation * glm::inverse(before.orientation);
                o.position           = m.position + turn * (o.position - before.position);
                o.orientation        = turn * o.orientation;
                o.linearVelocity     = m.linearVelocity + glm::cross(m.angularVelocity, o.position - m.position);
                o.angularVelocity    = m.angularVelocity;
                o.velocityValid      = true;
            }
        }

        const bool pumping = vr_mock_armpump.value > 0.f;
        if (pumping)
        {
            armPump(tracking.hands,
                    mockNow(),
                    vr_mock_armpump.value,
                    vr_mock_armpump_amp.value,
                    vr_mock_armpump_sync.value != 0.f,
                    vr_mock_armpump_tilt.value,
                    vr_mock_armpump_one.value != 0.f);
        }

        // Hands moved by vr_mock_hand report the velocity of the motion, as a runtime would.
        for (int h = 0; h < HAND_COUNT; h++)
        {
            Pose& hand = tracking.hands[h];
            if ((h == HAND_MAIN && vr_mock_swing.value > 0.f) || (h == HAND_OFF && swingBoth) || pumping)
            {
                continue; // exact velocities
            }
            hand.linearVelocity     = handMotion[h].update(hand.position, mockNow());
            const glm::vec3 turning = handTurn[h].update(hand.orientation, mockNow());
            hand.angularVelocity    = vr_mock_turn_velocity.value ? turning : glm::vec3{0.f};
            if (const HandGlide& g = handGlide[h]; g.start >= 0.0)
            {
                hand.linearVelocity = (g.to - g.from) / static_cast<float>(za::max(g.length, 1e-3)); // the glide's own
            }
            if (played[h])
            {
                hand.linearVelocity  = playVel[h]; // vr_mock_play: the motion's own
                hand.angularVelocity = playAngVel[h];
            }
            hand.velocityValid = true;
        }

        // The mock stands for Quest controllers: its hands are the raw poses the real backend makes of a Touch
        // controller's grip pose, whose grip lies where it would (the Show Controller preview). With
        // vr_mock_grip_velocity, the grip's velocity too, as the OpenXR backend reports it (toLegacyPose): the raw
        // point's, less the turn's swing of the raw point about the grip.
        for (int h = 0; h < HAND_COUNT; h++)
        {
            Pose& hand             = tracking.hands[h];
            tracking.gripInHand[h] = legacyGripInRaw(true, h == HAND_MAIN ? 1 : 0);
            hand.gripVelocityValid = vr_mock_grip_velocity.value != 0.f;
            hand.gripVelocity = hand.gripVelocityValid
                                    ? hand.linearVelocity - glm::cross(hand.angularVelocity,
                                                                       -(hand.orientation * tracking.gripInHand[h].offset))
                                    : glm::vec3{0.f};
            // vr_mock_angvel_local: the angular velocity in the controller's own frame, as VirtualDesktopXR reports it,
            // and the legacy pose's velocity the OpenXR backend's toLegacyPose makes with it (vr_angvel.cpp fixes both).
            if (vr_mock_angvel_local.value)
            {
                hand.angularVelocity = glm::inverse(angvel::controllerFrame(hand, tracking.gripInHand[h])) *
                                       hand.angularVelocity;
                if (hand.gripVelocityValid)
                {
                    hand.linearVelocity = hand.gripVelocity +
                                          glm::cross(hand.angularVelocity,
                                                     -(hand.orientation * tracking.gripInHand[h].offset));
                }
            }
        }

        // vr_bodytrack_synth: a synthetic tracked body, the head moved as it carries it (vr_bodytrack.cpp).
        bodytrack::synthesize(tracking);

        // The head likewise (a lunge scripted with vr_mock_hand head).
        tracking.head.linearVelocity = headMotion.update(tracking.head.position, mockNow());
        tracking.head.velocityValid  = true;
        lastHead                     = tracking.head;

        frame.shouldRender = true;
        for (int eye = 0; eye < 2; eye++)
        {
            frame.eyes[eye].pose = tracking.head;
            if (mockCameraSet)
            {
                frame.eyes[eye].pose.position    = mockCameraPos;
                frame.eyes[eye].pose.orientation = mockCameraRot;
            }
            const hands::State& hs = hands::current();
            if (eyeCams.on && hs.valid)
            {
                // (the world point in the tracking space: from the head's world place, the play space's axes)
                glm::vec3   fwd, right, up;
                const float ps = hands::playSpaceYaw();
                hands::angleVectors(glm::vec3{0.f, ps, 0.f}, fwd, right, up);
                const glm::vec3 d             = (eyeCams.at[eye] - hs.head) / units::metresToUnits();
                frame.eyes[eye].pose.position = tracking.head.position +
                                                glm::vec3{glm::dot(d, right), glm::dot(d, up), -glm::dot(d, fwd)};
                frame.eyes[eye]
                    .pose.orientation = glm::angleAxis(glm::radians(eyeCams.yaw[eye] - ps), glm::vec3{0.f, 1.f, 0.f}) *
                                        glm::angleAxis(-glm::radians(eyeCams.pitch[eye]), glm::vec3{1.f, 0.f, 0.f});
                frame.eyes[eye].fov   = Fov{};
                continue;
            }
            frame.eyes[eye].pose.position.x += eye == 0 ? -halfIpd : halfIpd;
            const Fov f = mockEyeFov(eye);
            frame.eyes[eye].fov =
                {reducedFovAngle(f.left), reducedFovAngle(f.right), reducedFovAngle(f.up), reducedFovAngle(f.down)};
        }
        // vr_mock_gaze "right up" (degrees from the head's forward): a tracked gaze (vr_foveated_gaze).
        frame.gaze = Pose{};
        if (vr_mock_gaze.string[0] && vr_mock_eye_tracking.value != 0.f)
        {
            char*       end        = nullptr;
            const float right      = strtof(vr_mock_gaze.string, &end);
            const float up         = end ? strtof(end, nullptr) : 0.f;
            frame.gaze             = tracking.head;
            frame.gaze.orientation = tracking.head.orientation *
                                     glm::angleAxis(glm::radians(-right), glm::vec3{0.f, 1.f, 0.f}) *
                                     glm::angleAxis(glm::radians(up), glm::vec3{1.f, 0.f, 0.f});
            frame.gaze.valid       = true;
        }

        return true;
    }

    void eyeResolution(int& width, int& height) const override
    {
        width  = width_;
        height = height_;
    }

    [[nodiscard]] EyeSizes eyeSizes() const override
    {
        EyeSizes s;
        s.recommendedWidth  = imageWidth;
        s.recommendedHeight = imageHeight;
        s.maxWidth = s.maxHeight = maxImageSize;
        s.width                  = width_;
        s.height                 = height_;
        return s;
    }

    // vr_mock_hidden_area 1: the corners outside a circle a little wider than the image (about
    // 17% of it, as a headset's lenses hide), to test vr_visibility_mask.
    [[nodiscard]] const HiddenArea* hiddenArea(int /* eye */) const override
    {
        if (vr_mock_hidden_area.value == 0.f)
        {
            return nullptr;
        }
        if (hidden_.vertices.empty())
        {
            makeHiddenArea();
        }
        return &hidden_;
    }

    // (as OpenXR's projection layer would show the part: nothing here reads the images after the frame)
    bool setEyeImageRect(int /* eye */, int /* width */, int /* height */, int /* x */ = 0, int /* y */ = 0) override
    {
        return true;
    }

    [[nodiscard]] unsigned acquireEyeImage(int eye) override
    {
        return textures[eye];
    }

    void releaseEyeImage(int /* eye */) override
    {
    }

    // As OpenXR's: a frame finished (the eyes submitted, or the panel's frame) is not rendered again by a second
    // SCR_UpdateScreen in the same host frame (a loading plaque's).
    [[nodiscard]] bool frameActive() const override
    {
        return frameBegun;
    }

    // The runtime's panel as a runtime shows it while the eyes are not rendered (menus before a map), placed as
    // OpenXR's is: no image, but the menus' laser pointer meets it (tests of it with vr_mock_hand).
    void endFrame(bool rendered) override
    {
        frameBegun = false;
        // vr_debug_frame_stall_ms: the held frames' test (vr_xr_stall.cpp), the end timed as OpenXR's xrEndFrame
        const double t0 = Sys_DoubleTime();
        xrstall::debugStall();
        xrstall::frame(0.0, (Sys_DoubleTime() - t0) * 1000.0, 0.0, "MOCK");
        if (!rendered && lastHead.valid)
        {
            if (!panelShown && realtime - panelLastShown > 1.0)
            {
                panelPlaced = placeRuntimePanel(lastHead);
            }
            panelLastShown = realtime;
        }
        panelShown = !rendered && lastHead.valid;
    }

    [[nodiscard]] bool runtimePanel(Pose& pose, glm::vec2& size) const override
    {
        if (!panelShown)
        {
            return false;
        }
        const glm::vec2 canvas{static_cast<float>(glwidth), static_cast<float>(glheight)};
        pose = panelPlaced;
        size = {runtimePanelWidth, canvas.x > 0.f ? runtimePanelWidth * canvas.y / canvas.x : 0.f};
        return true;
    }

private:
    bool   frameBegun{false};
    Pose   lastHead;
    Pose   panelPlaced;
    bool   panelShown{false};
    double panelLastShown{-10.0};

    gfx::Texture       textures[2]{};
    int                width_{0};
    int                height_{0};
    mutable HiddenArea hidden_;

    // The eye images, at the recommended size like a runtime's (vr_render_scale does not change
    // them: the eyes are resampled into them).
    void ensureTextures()
    {
        if (textures[0])
        {
            return;
        }
        // vr_mock_eye_size: other sizes, to measure the resample (vr_upscale) at a headset's.
        const int size = vr_mock_eye_size.value > 0.f
                             ? za::clamp(static_cast<int>(vr_mock_eye_size.value), 256, maxImageSize)
                             : imageWidth;
        // vr_mock_eye_height: a headset's taller images (the GPU benchmark's Quest 3 at VD's Ultra).
        const int height = vr_mock_eye_height.value > 0.f
                               ? za::clamp(static_cast<int>(vr_mock_eye_height.value), 256, maxImageSize)
                               : size;
        for (gfx::Texture& tex : textures)
        {
            tex = gfx::createTexture(size, height, nullptr, false, "xr swapchain image (mock)");
        }
        width_  = size;
        height_ = height;
    }

    // Between a circle of radius 1.04 (the image's half-width 1) and the image's edge, in quads
    // from the circle out to the edge along rays from the middle (the corners among them), scaled
    // to the mock's field of view (Fov{}: 0.8 radians each way).
    void makeHiddenArea() const
    {
        constexpr int   segments = 64; // a multiple of 8: the corners' rays are among them
        constexpr float radius   = 1.04f;
        const float     tangent  = za::tan(Fov{}.right);
        for (int i = 0; i < segments; i++)
        {
            const float     a = 2.f * 3.14159265f * static_cast<float>(i) / segments;
            const glm::vec2 dir{za::cos(a), za::sin(a)};
            const float     toEdge = 1.f / za::max(za::fabs(dir.x), za::fabs(dir.y));
            hidden_.vertices.pushBack(dir * za::min(radius, toEdge) * tangent); // inner
            hidden_.vertices.pushBack(dir * toEdge * tangent);                  // outer
        }
        for (int i = 0; i < segments; i++)
        {
            const za::U32 in0 = 2 * i, out0 = 2 * i + 1;
            const za::U32 in1 = 2 * ((i + 1) % segments), out1 = in1 + 1;
            for (za::U32 v : {in0, out0, out1, in0, out1, in1})
            {
                hidden_.indices.pushBack(v);
            }
        }
    }
    ScriptedMotion handMotion[HAND_COUNT];
    ScriptedTurn   handTurn[HAND_COUNT];
    ScriptedMotion headMotion; // headbutts
    struct
    {
        double start{-1.0}; // realtime when the shake started (vr_mock_shake)
        int    frame{-10};  // the last frame it moved the head (host_framecount): a gap starts it again
    } shake;
    za::U64 seenResets = 0; // mockResetCount when the scripted moves last started again
};

} // namespace

TrackingState standingPose()
{
    constexpr float eyeHeight = 1.7f;

    TrackingState out;
    out.head.position = {0.f, eyeHeight, 0.f};
    out.head.valid    = true;

    // Hands at chest height, 40cm forward, 20cm to each side.
    out.hands[HAND_OFF].position  = {-0.2f, eyeHeight - 0.4f, -0.4f};
    out.hands[HAND_MAIN].position = {0.2f, eyeHeight - 0.4f, -0.4f};
    for (Pose& hand : out.hands)
    {
        hand.valid = true;
    }

    return out;
}

void registerMockCommands()
{
    Cmd_AddCommand("vr_mock_button", mockButton_f);
    Cmd_AddCommand("vr_mock_stick", mockStick_f);
    Cmd_AddCommand("vr_mock_hand", mockHand_f);
    Cmd_AddCommand("vr_mock_hand_turn", mockHandTurn_f);
    Cmd_AddCommand("vr_mock_hand_to", mockHandTo_f);
    Cmd_AddCommand("vr_mock_hand_aim", mockHandAim_f);
    Cmd_AddCommand("vr_mock_hand_follow", mockHandFollow_f);
    Cmd_AddCommand("vr_mock_walk_to", mockWalkTo_f);
    Cmd_AddCommand("vr_mock_turn_to", mockTurnTo_f);
    Cmd_AddCommand("vr_mock_look", mockLook_f);
    Cmd_AddCommand("vr_mock_camera", mockCamera_f);
    Cmd_AddCommand("vr_mock_fingers", mockFingers_f);
    Cmd_AddCommand("vr_mock_play", mockPlay_f);
    Cmd_AddCommand("vr_mock_stall", mockStall_f);
}

void resetMockState()
{
    mockInput = InputState{};
    za::fill(mockHandPos, glm::vec3{0.f});
    za::fill(mockHandSet, false);
    za::fill(mockHandRot, glm::quat{1.f, 0.f, 0.f, 0.f});
    za::fill(mockHandRotSet, false);
    za::fill(handGlide, HandGlide{});
    mockHeadOrientation = glm::quat{1.f, 0.f, 0.f, 0.f};
    za::fill(playAnchor, glm::vec3{0.f});
    za::fill(playAnchored, false);
    for (za::Vector<PlayKey>& keys : playKeys)
    {
        keys.clear();
    }
    playButtons.clear();
    for (za::Vector<PlayGrip>& grips : playGrips)
    {
        grips.clear();
    }
    playNextButton = 0;
    playStart      = -1.0;
    playEnd        = 0.0;
    za::fill(mockAim, MockAim{});
    mockWalk      = MockWalk{};
    mockTurn      = MockTurn{};
    mockCameraSet = false;
    mockCameraPos = glm::vec3{0.f};
    mockCameraRot = glm::quat{1.f, 0.f, 0.f, 0.f};
    eyeCams       = EyeCams{};
    mockClock     = MockClock{};
    mockStall     = MockStall{};
    mockResetCount++;
}

void setMockEyeCameras(bool on, const glm::vec3* at, const float* pitchDeg, const float* yawDeg)
{
    eyeCams.on = on && at && pitchDeg && yawDeg;
    for (int eye = 0; eye < 2 && eyeCams.on; eye++)
    {
        eyeCams.at[eye]    = at[eye];
        eyeCams.pitch[eye] = pitchDeg[eye];
        eyeCams.yaw[eye]   = yawDeg[eye];
    }
}

za::UniquePtr<Backend> makeMockBackend()
{
    return za::makeUnique<MockBackend>();
}

} // namespace qvr
