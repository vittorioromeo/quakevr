// vr_flatkick_tilt.cpp -- vr_flat_kick_tilt_test (kickaim; his words 2026-12-01, words_1201flat item 6: "Make the kicky
// and jump kick target slightly affected by the crosshair/camera aim, but not too much. The player should be able to kick
// down at a grunt who's on the floor, and adjust their aim a bit. However this should only affect the kick aim slightly
// and be capped, we don't want extreme angles and the kick should still mostly be a front kick. Make this tunable.";
// vr_flatkick.hpp aimTilt, torsoAim).
//
// vrtesthall, god, notarget, flat-screen. 1) The tilt's caps (aimTilt, logged): the camera 80 degrees down and up, 60 to
// either side, 10 down (under the cap: its share). 2) A grunt put 44 units ahead and knocked down (vr_knockdown_test 0),
// lying on the floor (its ragdoll's box low, its model met by level lines lowStep..lowMost over the floor for stillFrames),
// him moved to bodyGap units from it (each kick starts from his first place: the grunt thrown down the open hall):
// kicked with the camera looking down at it, first with vr_flat_kick_tilt_share 0 (the kick as it was: it misses), then
// as tuned (it hits: the game's sweep meets it); a fresh grunt each. 3) A kick with the camera 80
// degrees down (nothing ahead): the game's tilt is the down cap, the drawn leg's hip-to-foot line at full extension no
// steeper than legSteepest. 4) A jumping kick (pressed airFrames into a jump) at a fresh downed grunt, looking down at it:
// the game's tilt down too. `vr_flat_kick_tilt_test shots`: two more kicks at a downed grunt, a screenshot at full
// extension from his side (vr_flat_orbit) and one in his own eyes (his review). Each wait is a condition (the grunt
// there, down and still, the kick running, the game's blow counted, the kick over); a wait past giveUp frames is a FAIL
// "timed out". Ends "flat_kick_tilt_test: N passed, M failed".

#include "vr_flatkick_pose.hpp"
#include "q_limits.h"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec2.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "vr_geom.hpp"
#include "vr_hitmodel.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::flatkick
{
namespace
{

constexpr int   giveUp      = 600;  // frames any one wait may take
constexpr int   stillFrames = 12;   // the downed grunt's body seen on the floor this many frames before the kick
constexpr int   airFrames   = 3;    // frames off the ground before the jumping kick is pressed
constexpr float legSteepest = 50.f; // degrees: the drawn hip-to-foot line at full extension, the most it points down
constexpr float capSlack    = 0.01f;
constexpr float bodyGap  = 24.f; // units: the downed grunt's body (on the floor) ahead of him for the kick: kick range
constexpr float bodyUp   = 8.f;  // units: where he looks, over the floor (the body on it) ...
constexpr float bodyLook = 32.f; // ... and this far ahead
constexpr float lyingHeight = 32.f; // units: the downed grunt's box (its ragdoll's) under this tall: lying on the floor
constexpr float lowStep     = 4.f;  // bodyAhead's lines: every this many units up ...
constexpr float lowMost     = 12.f; // ... to this over the floor
constexpr float probeLength = 240.f; // ... this long

enum class FlatkickTiltKind
{
    Before,   // the downed grunt, share 0 (the kick as it was)
    Tilted,   // the downed grunt, as tuned
    Steep,    // the camera steeply down (80, or just under the stomp threshold: steepPitch), nothing ahead
    Jump,     // a jumping kick at the downed grunt
    ShotSide, // shots: the downed grunt, from his side
    ShotEyes  // ... in his eyes
};

enum class Stage
{
    Wait,   // the map, him there
    Spawn,  // the last grunt removed, a fresh one asked for
    Down,   // knocked down: waiting for it to lie still
    Settle, // on the ground, the last kick over
    Rise,   // jumped: waiting to be airFrames in the air
    Kick,   // the kick asked until it runs
    Run,    // the kick running; the game's blow
    Done
};

struct Result
{
    int   hits{0};
    int   target{0};
    float aimZ{0.f}, tilt{0.f}, viewPitch{0.f}, legPitch{0.f}, legYaw{0.f};
    bool  legSeen{false};
    bool  jump{false};
};

struct TiltTest
{
    int            seat{-1};
    bool           on{false};
    bool           shots{false};
    Stage          stage{Stage::Wait};
    int            kick{0};
    int            frames{0};
    int            total{0};
    int            grunt{0};
    bool           spawned{false};
    int            kicksWas{0};
    int            still{0}; // frames the downed grunt has lain still
    int            shot{0};
    float          pitch{0.f}; // the camera's pitch held through the kick
    float          yaw{0.f};   // ... and its yaw (facing the downed grunt)
    glm::vec3      home{0.f};  // where he started (each kick's grunt spawned from there)
    float          homeYaw{0.f};
    float          shareWas{0.4f};
    float          stompWas{0.f};
    Result         results[6];
    testkit::Tally tally;
};

TiltTest tt; // seat-shared: a test's own (one at a time)

constexpr FlatkickTiltKind kinds[] = {FlatkickTiltKind::Before,
                                      FlatkickTiltKind::Tilted,
                                      FlatkickTiltKind::Steep,
                                      FlatkickTiltKind::Jump,
                                      FlatkickTiltKind::ShotSide,
                                      FlatkickTiltKind::ShotEyes};

[[nodiscard]] FlatkickTiltKind kindOf(const TiltTest& t)
{
    return kinds[t.kick];
}

[[nodiscard]] int kicksWanted(const TiltTest& t)
{
    return t.shots ? 6 : 4;
}

[[nodiscard]] bool wantsGrunt(FlatkickTiltKind k)
{
    return k != FlatkickTiltKind::Steep;
}

// The steep kick's camera pitch: 80 down, or just under the stomp's threshold (kickstomp: past it the kick key stomps).
[[nodiscard]] float steepPitch()
{
    return za::min(80.f, vr_flat_kick_stomp_pitch.value - 2.f);
}

void check(bool ok, const char* what)
{
    if (tt.tally.check(ok, "flat_kick_tilt_test", what))
    {
        Con_Printf("flat_kick_tilt_test: PASS %s\n", what);
    }
}

[[nodiscard]] edict_t* liveMonsterAt(int n)
{
    if (n <= 0 || n >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(n);
    return !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f ? e : nullptr;
}

// The nearest living monster within 120 units of him.
[[nodiscard]] int nearGrunt(const edict_t* p)
{
    int   best  = 0;
    float bestD = 120.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = liveMonsterAt(i);
        if (!e)
        {
            continue;
        }
        const float d = glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin));
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return best;
}

[[nodiscard]] float knockdownOf(edict_t* e)
{
    const eval_t* kd = e ? GetEdictFieldValueByName(e, "vr_knockdown") : nullptr;
    return kd ? kd->_float : 0.f;
}

// The camera's pitch (down +) from his eye to the body lying on the floor: bodyLook units ahead, bodyUp over the floor.
[[nodiscard]] float pitchAt(const edict_t* p)
{
    const float eye = p->v.origin[2] + p->v.view_ofs[2];
    return glm::degrees(za::atan2(eye - (p->v.absmin[2] + bodyUp), bodyLook));
}

// The game's blows cooling down for him (VR_FlatShove refuses one before his vr_bash_time).
[[nodiscard]] bool bashCooling(edict_t* p)
{
    const eval_t* bt = GetEdictFieldValueByName(p, "vr_bash_time");
    return bt && bt->_float > static_cast<float>(qcvm->time);
}

// The way from him to the downed grunt's box middle (level, unit).
[[nodiscard]] glm::vec2 wayTo(const edict_t* p, const edict_t* g)
{
    const glm::vec2 mid{0.5f * (g->v.absmin[0] + g->v.absmax[0]), 0.5f * (g->v.absmin[1] + g->v.absmax[1])};
    const glm::vec2 d   = mid - glm::vec2{p->v.origin[0], p->v.origin[1]};
    const float     len = glm::length(d);
    return len > 1.f ? d / len : glm::vec2{1.f, 0.f};
}

// The body lying on the floor (its model as the game's precise test sees it): level lines from him through its box's
// middle, every lowStep units up to lowMost over the floor (his box bottom); the nearest met (units ahead), -1 none.
[[nodiscard]] float bodyAhead(const edict_t* p, edict_t* g)
{
    const glm::vec2 d    = wayTo(p, g);
    float           best = -1.f;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float up = lowStep; up <= lowMost; up += lowStep)
    {
        const glm::vec3 a{p->v.origin[0], p->v.origin[1], p->v.absmin[2] + up};
        hitmodel::Hit   h;
        if (hitmodel::segment(g, a, a + glm::vec3{d.x, d.y, 0.f} * probeLength, 0.f, 1.f, hitmodel::Class::Melee, h) &&
            (best < 0.f || h.t * probeLength < best))
        {
            best = h.t * probeLength;
        }
    }
    return best;
}

// Him moved along the way to the downed grunt so that its body on the floor is `bodyGap` units ahead (`ahead` now),
// facing it: kick range (a knockdown throws it out of reach).
void placeBy(edict_t* p, const edict_t* g, float ahead, TiltTest& t)
{
    const glm::vec2 d  = wayTo(p, g);
    const glm::vec2 at = glm::vec2{p->v.origin[0], p->v.origin[1]} + d * (ahead - bodyGap);
    p->v.origin[0]     = at.x;
    p->v.origin[1]     = at.y;
    p->v.velocity[0] = p->v.velocity[1] = 0.f;
    SV_LinkEdict(p, false);
    t.yaw = glm::degrees(za::atan2(d.y, d.x));
}

void checkCaps()
{
    const float share = vr_flat_kick_tilt_share.value;
    const float down  = vr_flat_kick_tilt_down.value;
    const float up    = vr_flat_kick_tilt_up.value;
    const float side  = vr_flat_kick_tilt_yaw.value;
    const Tilt  d80   = aimTilt(0.f, 0.f, 80.f);
    const Tilt  u80   = aimTilt(0.f, 0.f, -80.f);
    const Tilt  l60   = aimTilt(0.f, 60.f, 0.f);
    const Tilt  r60   = aimTilt(0.f, -60.f, 0.f);
    const Tilt  d10   = aimTilt(0.f, 0.f, 10.f);
    const Tilt  wrap  = aimTilt(0.f, 0.f, 350.f); // (a pitch sent as 0..360: 10 up)
    Con_Printf(
        "flat_kick_tilt_test: share %.2f caps down %.1f up %.1f side %.1f; camera 80 down -> %.1f, 80 up -> %.1f, 60 left -> "
        "yaw %.1f, 60 right -> yaw %.1f, 10 down -> %.1f, 350 -> %.1f\n",
        share,
        down,
        up,
        side,
        d80.pitch,
        u80.pitch,
        l60.yaw,
        r60.yaw,
        d10.pitch,
        wrap.pitch);
    check(za::abs(d80.pitch - za::min(share * 80.f, down)) < capSlack && d80.yaw == 0.f,
          "the camera 80 deg down tilts the kick down by the share, capped");
    const float upShare = vr_flat_kick_tilt_up_share.value; // (mpgame: looking up, its own share)
    check(za::abs(u80.pitch + za::min(upShare * 80.f, up)) < capSlack,
          "the camera 80 deg up tilts the kick up by the up share, capped");
    check(za::abs(l60.yaw - za::min(share * 60.f, side)) < capSlack &&
              za::abs(r60.yaw + za::min(share * 60.f, side)) < capSlack && l60.pitch == 0.f,
          "the camera 60 deg to either side turns the kick by the share, capped");
    check(za::abs(d10.pitch - za::min(share * 10.f, down)) < capSlack, "a small look down tilts the kick by the share");
    check(za::abs(wrap.pitch + za::min(upShare * 10.f, up)) < capSlack, "a pitch of 350 reads as 10 up");
}

void finish()
{
    TiltTest&     t = tt;
    const Result& b = t.results[0];
    const Result& a = t.results[1];
    const Result& s = t.results[2];
    const Result& j = t.results[3];
    for (int i = 0; i < kicksWanted(t); i++)
    {
        const Result& r = t.results[i];
        Con_Printf(
            "flat_kick_tilt_test: kick %d: view %.1f down, tilt %.1f, aim z %.1f, target %d, hits %d, jump %d; leg at full "
            "extension %.1f down, %.1f off the view%s\n",
            i,
            r.viewPitch,
            r.tilt,
            r.aimZ,
            r.target,
            r.hits,
            r.jump ? 1 : 0,
            r.legPitch,
            r.legYaw,
            r.legSeen ? "" : " (unseen)");
    }
    check(b.hits == 0, "without the tilt (share 0) the kick looking down misses the downed grunt");
    check(a.hits > 0, "with the tilt the kick looking down hits the downed grunt");
    check(a.tilt > 0.f && a.tilt <= vr_flat_kick_tilt_down.value + capSlack,
          "the kick at the downed grunt tilted down, within the cap");
    check(za::abs(s.tilt - za::min(vr_flat_kick_tilt_share.value * steepPitch(), vr_flat_kick_tilt_down.value)) < 0.1f,
          "the camera steeply down: the game's tilt is capped");
    check(s.legSeen && s.legPitch > 0.f && s.legPitch <= legSteepest,
          "the camera steeply down: the drawn leg points down, not steeply");
    check(a.legSeen && za::abs(a.legYaw) < 10.f, "the tilted kick's leg still goes straight ahead");
    check(j.jump && j.tilt > 0.f, "the jumping kick looking down is tilted down too");
    Con_Printf("flat_kick_tilt_test: jumping kick at the downed grunt: hits %d\n", j.hits);
    Cbuf_AddText(va("vr_flat_orbit\nvr_flat_kick_tilt_share %g\nvr_flat_kick_stomp_pitch %g\n", t.shareWas, t.stompWas));
    t.tally.verdict("flat_kick_tilt_test");
    t.on = false;
}

[[nodiscard]] bool stepTest(const TestView& input, TiltTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(input.seat);
    t.frames++;
    const FlatkickTiltKind kind = kindOf(t);
    // The camera held from the settle to the kick's end (the client sends it; the game reads it at the blow).
    if (t.stage == Stage::Settle || t.stage == Stage::Rise || t.stage == Stage::Kick || t.stage == Stage::Run)
    {
        input.pitch = t.pitch;
        input.yaw   = t.yaw;
    }
    switch (t.stage)
    {
        case Stage::Wait:
            if (p && input.grounded && t.frames > 2)
            {
                checkCaps();
                t.home    = geom::vec(p->v.origin);
                t.homeYaw = input.yaw;
                t.stage   = Stage::Spawn;
                t.frames  = 0;
            }
            break;
        case Stage::Spawn:
            if (t.frames == 1)
            {
                t.spawned   = false;
                input.pitch = 0.f;
                // (Back where he started, facing as then: each grunt thrown down the same open hall, not into a wall.)
                if (p)
                {
                    p->v.origin[0]   = t.home.x;
                    p->v.origin[1]   = t.home.y;
                    p->v.origin[2]   = t.home.z;
                    p->v.velocity[0] = p->v.velocity[1] = p->v.velocity[2] = 0.f;
                    SV_LinkEdict(p, false);
                }
                input.yaw = t.homeYaw;
                if (t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                    t.grunt = 0;
                }
                Cbuf_AddText(va("vr_flat_kick_tilt_share %g\n", kind == FlatkickTiltKind::Before ? 0.f : t.shareWas));
                Cbuf_AddText(
                    "vr_flat_orbit\n"); // (his own eyes till the kick: the body's pose as drawn is what the game's test meets)
            }
            if (!wantsGrunt(kind))
            {
                if (t.frames > 2 && p && nearGrunt(p) == 0)
                {
                    t.pitch  = steepPitch();
                    t.yaw    = input.yaw;
                    t.stage  = Stage::Settle;
                    t.frames = 0;
                }
            }
            else if (!t.spawned && t.frames > 2 && p && nearGrunt(p) == 0)
            {
                t.spawned = true;
                Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 44; impulse 241\n");
            }
            else if (t.spawned && p && (t.grunt = nearGrunt(p)) > 0)
            {
                Cbuf_AddText("vr_knockdown_test 0\n");
                t.stage  = Stage::Down;
                t.frames = 0;
                t.still  = 0;
            }
            break;
        case Stage::Down:
        {
            edict_t*   g    = liveMonsterAt(t.grunt);
            const bool down = g && knockdownOf(g) == 1.f;
            // (Lying: its box (the ragdoll's) low, under lyingHeight; the body's near side that far from him.)
            const bool  lying = down && p && g->v.absmax[2] - g->v.absmin[2] < lyingHeight;
            const float ahead = lying ? bodyAhead(p, g) : -1.f;
            if (vr_flatplay_debug.value && g && t.frames % 12 == 0)
            {
                Con_Printf("flat_kick_tilt_test: down frame %d: knockdown %g, box z %.1f..%.1f, its near side %.1f ahead, precise %d\n",
                           t.frames,
                           knockdownOf(g),
                           g->v.absmin[2],
                           g->v.absmax[2],
                           ahead,
                           hitmodel::target(g) ? 1 : 0);
            }
            t.still = ahead >= 0.f ? t.still + 1 : 0;
            if (!down && t.frames % 30 == 0)
            {
                Cbuf_AddText("vr_knockdown_test 0\n"); // (asked again: the first came before it was ready)
            }
            if (t.still >= stillFrames && p)
            {
                placeBy(p, g, ahead, t);
                t.pitch = pitchAt(p);
                Con_Printf(
                    "flat_kick_tilt_test: kick %d: the downed grunt %d lying %.1f units ahead (moved to %.1f), its box z "
                    "%.1f..%.1f (his bottom %.1f); looking %.1f down at it\n",
                    t.kick,
                    t.grunt,
                    ahead,
                    bodyAhead(p, g),
                    g->v.absmin[2],
                    g->v.absmax[2],
                    p->v.absmin[2],
                    t.pitch);
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        }
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText("-jump\nvr_stamina_set 1\n");
                if (kind == FlatkickTiltKind::ShotSide)
                {
                    Cbuf_AddText("vr_flat_orbit 90 80 6\n");
                }
            }
            if (!input.grounded || input.kick.running || (p && bashCooling(p)))
            {
                t.frames = 2; // (landing, the last kick still drawn, or the game's blow cooling down: a landed one's vr_bash_time)
            }
            else if (t.frames >= 4)
            {
                t.kicksWas = gameReport().kicks;
                t.shot     = 0;
                t.stage    = kind == FlatkickTiltKind::Jump ? Stage::Rise : Stage::Kick;
                t.frames   = 0;
                if (kind == FlatkickTiltKind::Jump)
                {
                    Cbuf_AddText("+jump\n");
                }
            }
            break;
        case Stage::Rise:
            if (input.grounded)
            {
                t.frames = 0;
            }
            else if (t.frames >= airFrames)
            {
                Cbuf_AddText("-jump\n");
                t.stage  = Stage::Kick;
                t.frames = 0;
            }
            break;
        case Stage::Kick:
            if (input.kick.running)
            {
                t.stage  = Stage::Run;
                t.frames = 0;
            }
            else
            {
                Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            }
            break;
        case Stage::Run:
        {
            Posed ps;
            if ((kind == FlatkickTiltKind::ShotSide || kind == FlatkickTiltKind::ShotEyes) && t.shot == 0 &&
                pose::legPose(input.kick, ps) && ps.since >= pose::shotTime(input.kick, 3))
            {
                Cbuf_AddText("screenshot\n");
                t.shot = 1;
            }
            const GameReport& r = gameReport();
            if (!input.kick.running && r.kicks != t.kicksWas)
            {
                Result& res   = t.results[t.kick];
                res.hits      = r.hits;
                res.target    = r.target;
                res.aimZ      = r.aimZ;
                res.tilt      = r.tiltPitch;
                res.viewPitch = r.viewPitch;
                res.jump      = r.jump;
                res.legSeen   = input.kick.extended;
                res.legYaw    = input.kick.footYaw;
                res.legPitch  = input.kick.footPitch;
                if (vr_flatplay_debug.value && p)
                {
                    Con_Printf("flat_kick_tilt_test: kick %d: the foot's path z %.1f -> %.1f, %.1f units out; his bottom %.1f\n",
                               t.kick,
                               r.footFrom.z,
                               r.footTo.z,
                               glm::length(glm::vec2{r.footTo.x - r.footFrom.x, r.footTo.y - r.footFrom.y}),
                               p->v.absmin[2]);
                }
                if (++t.kick >= kicksWanted(t))
                {
                    return true;
                }
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        }
        case Stage::Done:
            return true;
    }
    if (t.frames > giveUp)
    {
        edict_t* g = liveMonsterAt(t.grunt);
        check(false,
              va("timed out (kick %d, stage %d, grunt %d, spawned %d, its knockdown %g, busy %d, game kicks %d/%d)",
                 t.kick,
                 static_cast<int>(t.stage),
                 t.grunt,
                 t.spawned ? 1 : 0,
                 g ? knockdownOf(g) : -1.f,
                 input.kick.running ? 1 : 0,
                 gameReport().kicks,
                 t.kicksWas));
        return true;
    }
    return false;
}

void tiltTest_f()
{
    tt      = TiltTest{};
    tt.seat = Cmd_LocalSeat();
    if (tt.seat < 0)
        return;
    tt.on       = true;
    tt.shots    = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    tt.shareWas = vr_flat_kick_tilt_share.value;
    tt.stompWas = vr_flat_kick_stomp_pitch.value;
    // (testdebt2: the front kick's tilt measured: looking down at a downed grunt past vr_flat_kick_stomp_pitch is a
    // stomp since kickstomp (no kick counted: kick 0 timed out), so no stomp for the test's run, put back at its end)
    Cbuf_AddText("vr_flat_kick_stomp_pitch 90\n");
    Con_Printf("flat_kick_tilt_test: started\n");
}

} // namespace

void tiltTestInit()
{
    Cmd_AddCommand("vr_flat_kick_tilt_test", tiltTest_f);
}

void tiltTestFrame(const TestView& input)
{
    TiltTest& t = tt;
    if (!t.on || t.seat != input.seat || !sv.active || !input.signedOn)
    {
        return;
    }
    if (++t.total > giveUp * 16 || stepTest(input, t))
    {
        if (t.total > giveUp * 16)
        {
            check(false, "timed out (the whole test)");
        }
        input.pitch = 0.f;
        finish();
    }
}

} // namespace qvr::flatkick
