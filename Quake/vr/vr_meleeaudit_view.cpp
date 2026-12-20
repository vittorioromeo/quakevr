#include "vr_actor_tools.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_meleeaudit_view.hpp"
#include "console.h"
#include "host.h"
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "vr_testkit.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_geom.hpp"
#include "vr_seat_dispatch.hpp"
#include "client.h"
#include "render.h"
#include "vr_agarms.hpp"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
namespace qvr::meleeaudit
{
namespace
{
// ---- The arms' motion (meleesmooth): vr_armjitter_log, vr_armjitter_test ----
constexpr int   ajEnts = 16;
constexpr int   ajBins = 64;    // the histogram's bins (0.05 units each: to 3.2)
constexpr float ajBin  = 0.05f; // units at 72 Hz
// The test's bounds, the wrist's and the tip's (the tip carries the weapon's turn too): the change of step a frame,
constexpr float ajRmsMost[2] = {0.10f, 0.13f}; // ... rms (after: 0.06-0.08, 0.09-0.11; the old ways 0.12-0.17, 0.14-0.16),
constexpr float ajP99Most[2] = {0.40f, 0.60f}; // ... 99 of 100 frames under this (after 0.20-0.25, 0.40-0.45; old 0.50-0.75),
constexpr float       ajMaxMost = 0.9f;        // ... none over this (units at 72 Hz, the humanoid's own space)
constexpr const char* ajName    = "armjitter_test";

struct ArmTrack
{
    int       ent{0};
    int       n{0};       // samples in a row (drawn on consecutive frames, moving, not striking)
    int       frame{-1};  // host_framecount of the last
    double    t[2]{};     // the last two samples' times
    glm::vec3 wrist[2]{}; // ... its wrist and tip then (model space)
    glm::vec3 tip[2]{};
    glm::vec3 origin{0.f};
};

struct ArmJitter
{
    bool     log{false};
    bool     test{false};
    double   testEnds{0.0};
    ArmTrack track[ajEnts];
    int      n{0};
    double   sum2[2]{};         // the wrist's, the tip's squared second differences
    float    most[2]{};         // ... the most
    int      hist[2][ajBins]{}; // ... their counts by size
};
ArmJitter aj; // seat-shared: a debug measure of the humanoids as the first seat drew them

// vr_swingdrawn_cam (ROUND28 "swings5"): the mock's two eyes close on one humanoid's right hand over a window of the
// client's clock, an eyeshot each drawn frame of it (the left eye from its front, the right from its right side).
struct HandCam
{
    int    ent{0};
    double from{0.0}, to{0.0};
    float  dist{22.f};
};
constexpr int handCamMost = 8;
struct HandCams
{
    HandCam win[handCamMost];
    int     n{0};
    bool    on{false}; // the eyes are the cameras now
};
HandCams handCams; // seat-shared: a picture aid of the mock headset's own eyes

void handCam(const ArmsDrawn& a)
{
    for (int i = 0; i < handCams.n; i++)
    {
        const HandCam& w = handCams.win[i];
        // (the eyes take a camera set this frame on the next: placed from two frames before the window)
        if (w.ent != a.ent || cl.time < w.from - 0.03 || cl.time > w.to + 1e-4)
        {
            continue;
        }
        const float     yaw = a.yawDeg * (3.14159265f / 180.f);
        const glm::vec3 fw{za::cos(yaw), za::sin(yaw), 0.f}, left{-za::sin(yaw), za::cos(yaw), 0.f}, up{0.f, 0.f, 1.f};
        const auto world = [&](const glm::vec3& m) { return a.origin + (fw * m.x + left * m.y + up * m.z) * a.scale; };
        const glm::vec3 wrist = world(a.wrist), grip = world(a.grip), elbow = world(a.elbow);
        // (the left eye across the plane of the forearm and the weapon wanted, where the wrist's bend shows; the right
        // eye in that plane, square to the forearm; each from the side away from the chest. The same for any way of
        // placing the hand: the elbow, the wrist and the weapon wanted do not depend on it.)
        const glm::vec3 fore = wrist - elbow, aim = world(a.targetTip) - world(a.target), out = wrist - world(a.chest);
        glm::vec3       dirs[2];
        dirs[0] = glm::cross(fore, aim);
        if (glm::dot(dirs[0], dirs[0]) < 1e-4f)
        {
            dirs[0] = glm::cross(fore, up);
        }
        dirs[1] = glm::cross(dirs[0], fore);
        glm::vec3 at[2];
        float     pitch[2], yaws[2];
        for (int k = 0; k < 2; k++)
        {
            const float len = glm::length(dirs[k]);
            dirs[k]         = len > 1e-4f ? dirs[k] / len : fw;
            if (glm::dot(dirs[k], out) < 0.f)
            {
                dirs[k] = -dirs[k];
            }
            at[k]    = wrist + dirs[k] * w.dist;
            pitch[k] = za::asin(za::clamp(dirs[k].z, -1.f, 1.f)) * (180.f / 3.14159265f);
            yaws[k]  = za::atan2(-dirs[k].y, -dirs[k].x) * (180.f / 3.14159265f);
        }
        setMockEyeCameras(true, at, pitch, yaws);
        handCams.on = true;
        if (cl.time >= w.from - 1e-4 && vr_eyeshot.value <= 0.f)
        {
            Cvar_SetQuick(&vr_eyeshot, "1");
            Con_Printf("SWC|%.5f|%d|%d|%.3f %.3f %.3f|%.3f %.3f %.3f|%.3f %.3f %.3f|%.1f\n",
                       cl.time,
                       host_framecount,
                       a.ent,
                       static_cast<double>(wrist.x),
                       static_cast<double>(wrist.y),
                       static_cast<double>(wrist.z),
                       static_cast<double>(grip.x),
                       static_cast<double>(grip.y),
                       static_cast<double>(grip.z),
                       static_cast<double>(elbow.x),
                       static_cast<double>(elbow.y),
                       static_cast<double>(elbow.z),
                       static_cast<double>(a.why[4]));
        }
        return;
    }
}

// (no window is open any more: the eyes back in the head)
void handCamFrame()
{
    if (!handCams.on)
    {
        return;
    }
    for (int i = 0; i < handCams.n; i++)
    {
        if (cl.time >= handCams.win[i].from - 0.03 && cl.time <= handCams.win[i].to + 0.03)
        {
            return;
        }
    }
    setMockEyeCameras(false);
    handCams.on = false;
}

void handCam_f()
{
    if (Cmd_Argc() < 4)
    {
        handCams.n = 0;
        Con_Printf("vr_swingdrawn_cam <entity> <from> <to> [<distance>]: none now\n");
        return;
    }
    if (handCams.n >= handCamMost)
    {
        Con_Printf("vr_swingdrawn_cam: %d windows at most\n", handCamMost);
        return;
    }
    HandCam& w = handCams.win[handCams.n++];
    w.ent      = Q_atoi(Cmd_Argv(1));
    w.from     = static_cast<double>(Q_atof(Cmd_Argv(2)));
    w.to       = static_cast<double>(Q_atof(Cmd_Argv(3)));
    w.dist     = Cmd_Argc() >= 5 ? za::clamp(Q_atof(Cmd_Argv(4)), 8.f, 200.f) : 22.f;
}

void armLog_f()
{
    if (Cmd_Argc() >= 2)
    {
        aj.log = Q_atoi(Cmd_Argv(1)) != 0;
    }
    Con_Printf("vr_armjitter_log %d\n", aj.log ? 1 : 0);
}

void armTest_f()
{
    const bool keep = aj.log;
    aj              = ArmJitter{};
    aj.log          = keep;
    aj.test         = true;
    aj.testEnds     = cl.time + (Cmd_Argc() >= 2 ? Q_atof(Cmd_Argv(1)) : 6.0);
}

[[nodiscard]] float ajShare(int which, float share)
{
    int total = 0;
    for (int i = 0; i < ajBins; i++)
    {
        total += aj.hist[which][i];
    }
    int seen = 0;
    for (int i = 0; i < ajBins; i++)
    {
        seen += aj.hist[which][i];
        if (static_cast<float>(seen) >= share * static_cast<float>(total))
        {
            return static_cast<float>(i + 1) * ajBin;
        }
    }
    return static_cast<float>(ajBins) * ajBin;
}

void armTestEnd()
{
    aj.test = false;
    testkit::Tally tally;
    const char*    names[2] = {"wrist", "tip"};
    tally.check(aj.n >= 100, ajName, "fewer than 100 frames of a moving armed humanoid measured");
    for (int w = 0; w < 2; w++)
    {
        const float rms = aj.n > 0 ? static_cast<float>(za::sqrt(aj.sum2[w] / static_cast<double>(aj.n))) : 0.f;
        const float p99 = ajShare(w, 0.99f);
        Con_Printf("armjitter: %s: %d frames, change of step a frame rms %.3f, p50 %.2f, p99 %.2f, most %.2f (units at 72 Hz)\n",
                   names[w],
                   aj.n,
                   static_cast<double>(rms),
                   static_cast<double>(ajShare(w, 0.5f)),
                   static_cast<double>(p99),
                   static_cast<double>(aj.most[w]));
        tally.check(rms <= ajRmsMost[w],
                    ajName,
                    va("the %s's change of step a frame, rms, over %.2f", names[w], static_cast<double>(ajRmsMost[w])));
        tally.check(p99 <= ajP99Most[w],
                    ajName,
                    va("the %s's change of step a frame, 99 of 100, over %.2f", names[w], static_cast<double>(ajP99Most[w])));
        tally.check(aj.most[w] <= ajMaxMost,
                    ajName,
                    va("the %s's change of step a frame, most, over %.2f", names[w], static_cast<double>(ajMaxMost)));
    }
    tally.verdict(ajName);
}

void armMeasure(const ArmsDrawn& a)
{
    ArmTrack* tr = nullptr;
    for (ArmTrack& x : aj.track)
    {
        if (x.ent == a.ent)
        {
            tr = &x;
            break;
        }
        if (!tr && x.ent == 0)
        {
            tr = &x;
        }
    }
    if (!tr)
    {
        return;
    }
    const bool   next = tr->ent == a.ent && tr->frame == host_framecount - 1 && cl.time > tr->t[1];
    const double dt   = next ? cl.time - tr->t[1] : 0.0;
    const bool moving = next && glm::length(a.origin - tr->origin) > static_cast<float>(dt) * 40.f; // (units a second)
    if (!next || !moving || a.striking)
    {
        tr->n = 0;
    }
    if (tr->n >= 2)
    {
        // (the second difference at uneven steps, as units at 72 Hz: the acceleration times a 72 Hz frame squared)
        const double    dt0 = tr->t[1] - tr->t[0];
        const float     k   = static_cast<float>((1.0 / 72.0) * (1.0 / 72.0) / (0.5 * (dt + dt0)));
        const float     f1 = static_cast<float>(dt), f0 = static_cast<float>(dt0);
        const glm::vec3 d[2] = {((a.wrist - tr->wrist[1]) / f1 - (tr->wrist[1] - tr->wrist[0]) / f0) * k,
                                ((a.tip - tr->tip[1]) / f1 - (tr->tip[1] - tr->tip[0]) / f0) * k};
        aj.n++;
        for (int w = 0; w < 2; w++)
        {
            const float l = glm::length(d[w]);
            aj.sum2[w] += static_cast<double>(l) * static_cast<double>(l);
            aj.most[w] = za::max(aj.most[w], l);
            aj.hist[w][za::clamp(static_cast<int>(l / ajBin), 0, ajBins - 1)]++;
        }
    }
    tr->ent      = a.ent;
    tr->frame    = host_framecount;
    tr->t[0]     = tr->t[1];
    tr->wrist[0] = tr->wrist[1];
    tr->tip[0]   = tr->tip[1];
    tr->t[1]     = cl.time;
    tr->wrist[1] = a.wrist;
    tr->tip[1]   = a.tip;
    tr->origin   = a.origin;
    tr->n++;
}


} // namespace
void initView()
{
    Cmd_AddCommand("vr_armjitter_log", armLog_f);
    Cmd_AddCommand("vr_armjitter_test", armTest_f);
    // vr_swingdrawn_cam <entity> <from> <to> [<distance>]: over that window of the client's clock (seconds) the mock
    // headset's eyes are drawn close on that armed humanoid's right hand (the left eye from its front, the right eye
    // from its right side, `distance` units off, 22) and each frame is written as an eyeshot, with an `SWC|` line (its
    // time, frame, the wrist, grip and elbow in the world, the wrist's turn past its most). Up to 8 windows; alone:
    // none. Misc/quakevr/meleeaudit/wriststrip.py makes the old-against-new strip (ROUND28 "swings5").
    Cmd_AddCommand("vr_swingdrawn_cam", handCam_f);
#ifndef QVR_NO_TESTS
    // vr_armjitter_old <bits>: the old ways for a before and after (agarms::setOldWays: 1 the elbow, 2 the turn out,
    // 4 the anchor, 8 the turn out's rate, 16 the waist at its origin; 31 all of meleesmooth's; 32 a strike's hands
    // eased and its wrist turned back as before swings4; 64 its wrist turned back alone; 0 as shipped). Not kept: a
    // comparison's aid.
    Cmd_AddCommand("vr_armjitter_old",
                   []()
    {
        if (Cmd_Argc() >= 2)
        {
            agarms::setOldWays(Q_atoi(Cmd_Argv(1)));
        }
        Con_Printf("vr_armjitter_old %d\n", agarms::oldWays());
    });
#endif
}
bool wantsArms()
{
    return aj.log || aj.test || handCams.n > 0;
}

void arms(const ArmsDrawn& drawn)
{
    ArmsDrawn a = drawn;
    // (the right weapon in the world: its grip and 30 units along it, as drawn and as the game has it this frame)
    glm::vec3 world[4]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    bool      haveWorld = false;

    glm::vec3 origin, angles;
    if (localpose::host().actors.propPose(a, origin, angles) && a.prop < cl.num_entities)
    {
        const auto along = [](const float* origin, const float* angles, glm::vec3& at, glm::vec3& tip)
        {
            vec3_t ang{-angles[0], angles[1], angles[2]}, fw, right, up;
            AngleVectors(ang, fw, right, up);
            at  = geom::vec(origin);
            tip = at + geom::vec(fw) * 30.f;
        };
        const entity_t& c = cl_entities[a.prop];
        along(c.origin, c.angles, world[0], world[1]);
        along(&origin[0], &angles[0], world[2], world[3]);
        haveWorld = true;
    }
    if (aj.test)
    {
        armMeasure(a);
    }
    if (handCams.n > 0)
    {
        handCam(a);
    }
    if (!aj.log)
    {
        return;
    }
    // (one line, made whole: the console's log takes a line a print)
    char             line[800];
    int              at       = q_snprintf(line,
                                           sizeof(line),
                                           "MJ|%.5f|%d|%d|%d|%d|%d|%.4f|%d|%.5f|%.5f|%.3f %.3f %.3f %.3f %.3f",
                                           cl.time,
                                           host_framecount,
                                           a.ent,
                                           a.frame,
                                           a.pose1,
                                           a.pose2,
                                           static_cast<double>(a.blend),
                                           a.striking ? 1 : 0,
                                           a.msgTime,
                                           a.msgPrev,
                                           static_cast<double>(a.origin.x),
                                           static_cast<double>(a.origin.y),
                                           static_cast<double>(a.origin.z),
                                           static_cast<double>(a.yawDeg),
                                           static_cast<double>(a.scale));
    const glm::vec3* points[] = {&a.anchor, &a.chest, &a.target, &a.grip, &a.tip, &a.wrist, &a.elbow, &a.wristL};
    auto             append   = [&](int n)
    {
        if (n < 0 || at < 0)
        {
            at = static_cast<int>(sizeof(line));
            return;
        }
        at += n;
        if (static_cast<size_t>(at) >= sizeof(line))
        {
            at = static_cast<int>(sizeof(line)) - 1;
        }
    };
    if (at < 0 || static_cast<size_t>(at) >= sizeof(line))
    {
        at = static_cast<int>(sizeof(line)) - 1;
    }
    for (const glm::vec3* v : points)
    {
        if (static_cast<size_t>(at) + 1 >= sizeof(line))
        {
            break;
        }
        append(q_snprintf(line + at,
                          sizeof(line) - static_cast<size_t>(at),
                          "|%.3f %.3f %.3f",
                          static_cast<double>(v->x),
                          static_cast<double>(v->y),
                          static_cast<double>(v->z)));
    }
    if (static_cast<size_t>(at) + 1 < sizeof(line))
    {
        append(q_snprintf(line + at,
                          sizeof(line) - static_cast<size_t>(at),
                          "|%.2f %.2f %.2f %.2f %.1f %g %g %.3f %.2f %.2f %.2f",
                          static_cast<double>(a.why[0]),
                          static_cast<double>(a.why[1]),
                          static_cast<double>(a.why[2]),
                          static_cast<double>(a.why[3]),
                          static_cast<double>(a.why[4]),
                          static_cast<double>(a.why[5]),
                          static_cast<double>(a.why[6]),
                          static_cast<double>(a.why[7]),
                          static_cast<double>(a.why[8]),
                          static_cast<double>(a.why[9]),
                          static_cast<double>(a.why[10])));
    }
    for (int i = 0; haveWorld && i < 4 && static_cast<size_t>(at) + 1 < sizeof(line); i++)
    {
        append(q_snprintf(line + at,
                          sizeof(line) - static_cast<size_t>(at),
                          "|%.3f %.3f %.3f",
                          static_cast<double>(world[i].x),
                          static_cast<double>(world[i].y),
                          static_cast<double>(world[i].z)));
    }
    Con_Printf("%s\n", line);
}


void trailImpl(const glm::vec3& from, const glm::vec3& to)
{
    vec3_t a{from.x, from.y, from.z}, b{to.x, to.y, to.z};
    R_RocketTrail(a, b, 3);
}
void frame()
{
    localpose::host().actors.auditFrame(seat::currentCtx({}).index(), cls.state == ca_connected);
    if (aj.test && cl.time >= aj.testEnds)
    {
        armTestEnd();
    }
    handCamFrame();
}
} // namespace qvr::meleeaudit
