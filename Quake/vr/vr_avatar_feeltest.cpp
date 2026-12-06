// vr_avatar_feeltest.cpp -- vr_flatfeel_test (flatfeel, his flat-screen notes of 2026-12-07): walking and running
// forward on vrarena's open floor (bodylean's run, vr_avatar_leantest.cpp), looking level and then straight down, the
// view and the drawn body measured each frame against the camera. Per phase: the camera's bob along the view (towards
// the feet and back, looking down) and across it (up and down on the screen), off the player's entity; the drawn
// torso's sideways sway seen from the camera (the chest's, the pelvis's and the shoulders' middle along the view's
// right, peak to peak, units; and the pelvis's as an angle seen from the eye). Checks: level, the bob as before (Quake's
// cl_bob: vertical, its full span at a run); looking down, little of it along the view (vr_flat_bob_look_down) and the
// torso's sway small seen from above (vr_body_motion_look_down); level, the torso's sway as before. Verdict flatfeel.
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "render.h"
#include "host.h"
#include "vr_testkit.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_api_host.h"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_body.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Atan2.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

struct Span
{
    float lo{1e9f}, hi{-1e9f};
    void  add(float v)
    {
        lo = za::min(lo, v);
        hi = za::max(hi, v);
    }
    [[nodiscard]] float span() const
    {
        return hi >= lo ? hi - lo : 0.f;
    }
};

struct PhaseDef
{
    const char* name;
    float       pitch; // degrees, down positive (Quake's)
    bool        run;
};
constexpr PhaseDef phases[] = {
    {"level walk", 0.f, false},
    {"level run", 0.f, true},
    {"down walk", 85.f, false},
    {"down run", 85.f, true},
};
constexpr int         phaseCount   = static_cast<int>(sizeof(phases) / sizeof(phases[0]));
constexpr int         settleFrames = 40;  // before the first phase (the map's start)
constexpr int         phaseFrames  = 120; // each phase (1/72 s each: up to speed by 45, then a stride and more)
constexpr int         steadyFrom   = 45;
constexpr const char* startAt      = "-550 -700 24"; // (bodylean's run east along vrarena's south wall)

struct Stats
{
    Span   along, across, chest, pelvis, shoulders, pelvisDeg;
    double pitchSum{0.0};
    int    n{0};
};

struct FeelTest
{
    int            phase{-2}; // -2 off, -1 settling
    int            frame{0};
    int            hostFrame{-1};
    Stats          st;
    Stats          done[phaseCount];
    testkit::Tally tally;
};
FeelTest ft; // seat-shared: a test's own (one at a time, the local body)

void ftCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("flatfeel: PASS %s\n", line);
    }
    ft.tally.check(ok, "flatfeel", line);
}

void begin(int p)
{
    ft.phase = p;
    ft.frame = 0;
    ft.st    = Stats{};
    if (p >= 0 && p < phaseCount)
    {
        Cbuf_InsertText(va("-forward\ncl_alwaysrun %d\nsetpos %s %g 0 0\nnoclip\n+forward\n",
                           phases[p].run ? 1 : 0,
                           startAt,
                           static_cast<double>(phases[p].pitch)));
    }
}

void finish()
{
    const Stats& s = ft.st;
    Con_Printf(
        "flatfeel: %s (pitch %.1f): camera bob along the view %.2f, across it %.2f; torso sideways: chest %.2f, "
        "pelvis %.2f, shoulders %.2f units, pelvis %.2f deg seen from the eye\n",
        phases[ft.phase].name,
        s.n ? s.pitchSum / s.n : 0.0,
        s.along.span(),
        s.across.span(),
        s.chest.span(),
        s.pelvis.span(),
        s.shoulders.span(),
        s.pelvisDeg.span());
    ft.done[ft.phase] = s;
}

void verdicts()
{
    const Stats& lw = ft.done[0];
    const Stats& lr = ft.done[1];
    const Stats& dw = ft.done[2];
    const Stats& dr = ft.done[3];
    // Level: Quake's bob, vertical: all of it across the view (cl_bob 0.02 at a run: 6.4 units peak to peak).
    ftCheck(lr.across.span() > 5.f && lr.along.span() < 0.5f,
            "level run: the camera's bob as Quake's, across the view %.2f (> 5), along it %.2f",
            lr.across.span(),
            lr.along.span());
    ftCheck(lw.across.span() > 2.f, "level walk: the camera bobs (%.2f across the view, > 2)", lw.across.span());
    // Looking down: the bob towards the feet and back small (the level run's along-view span would be its whole 6.4).
    const float keep = za::max(0.f, vr_flat_bob_look_down.value);
    ftCheck(dr.along.span() < 0.3f * lr.across.span() + 0.5f && dr.along.span() < (keep + 0.1f) * lr.across.span() + 0.5f,
            "down run: the camera's bob towards the feet %.2f (level's %.2f, vr_flat_bob_look_down %.2f)",
            dr.along.span(),
            lr.across.span(),
            keep);
    ftCheck(dw.along.span() < 0.3f * lw.across.span() + 0.5f,
            "down walk: the camera's bob towards the feet %.2f (level's %.2f)",
            dw.along.span(),
            lw.across.span());
    // Looking down: the torso's sway seen from above small.
    ftCheck(dr.pelvisDeg.span() < 3.f && dw.pelvisDeg.span() < 3.f,
            "looking down, the pelvis sways %.2f deg running, %.2f walking, seen from the eye (< 3; 9.9 and 9.4 at vr_body_motion_look_down 1)",
            dr.pelvisDeg.span(),
            dw.pelvisDeg.span());
    // Level: the stride's sway still there (the look from the side unchanged).
    ftCheck(lr.pelvis.span() > 1.f, "level run: the hips still sway with the stride (%.2f units, > 1)", lr.pelvis.span());
    Cbuf_InsertText("-forward\n");
    ft.tally.verdict("flatfeel");
}

void ftFrame(const hands::State& st)
{
    if (ft.phase < -1 || ft.phase >= phaseCount || ft.hostFrame == host_framecount)
    {
        return;
    }
    ft.hostFrame = host_framecount;
    if (ft.phase >= 0 && ft.frame >= steadyFrom)
    {
        Stats&          s = ft.st;
        const glm::vec3 cam{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        const entity_t& ent = cl_entities[cl.viewentity];
        const glm::vec3 org{ent.origin[0], ent.origin[1], ent.origin[2]};
        glm::vec3       fwd, right, up;
        hands::angleVectors(glm::vec3{r_refdef.viewangles[0], r_refdef.viewangles[1], 0.f}, fwd, right, up);
        s.along.add(glm::dot(cam - org, fwd));
        s.across.add(glm::dot(cam - org, up));
        s.pitchSum += r_refdef.viewangles[0];
        s.n++;
        Skeleton k;
        if (flatplay::drawnSkeleton(st, k) && k.legs)
        {
            const glm::vec3 pel = k.pelvis - cam;
            s.pelvis.add(glm::dot(pel, right));
            s.chest.add(glm::dot(k.chestFrame.pos - cam, right));
            s.shoulders.add(glm::dot(0.5f * (k.shoulder[0] + k.shoulder[1]) - cam, right));
            s.pelvisDeg.add(glm::degrees(za::atan2(glm::dot(pel, right), za::max(1.f, glm::dot(pel, fwd)))));
        }
    }
    if (++ft.frame < (ft.phase < 0 ? settleFrames : phaseFrames))
    {
        return;
    }
    if (ft.phase >= 0)
    {
        finish();
    }
    if (ft.phase + 1 >= phaseCount)
    {
        ft.phase = phaseCount;
        verdicts();
        return;
    }
    begin(ft.phase + 1);
}

void test_f()
{
    ft = FeelTest{};
    if (!cl.worldmodel || !q_strcasestr(cl.worldmodel->name, "vrarena") || !flatplay::active())
    {
        Con_Printf("flatfeel: FAIL needs flat-screen play (-flatscreenmode) on map vrarena (its open floor)\n");
        testkit::verdict("flatfeel", 0, 1);
        return;
    }
    Cbuf_InsertText("-forward\n-back\n-left\n-moveright\n");
    begin(-1);
}

} // namespace

void feelTestFrame(const hands::State& s)
{
    if (!posingOther())
    {
        ftFrame(s);
    }
}

void initFeelTest()
{
    Cmd_AddCommand("vr_flatfeel_test", test_f);
}

} // namespace qvr::avatar::detail
