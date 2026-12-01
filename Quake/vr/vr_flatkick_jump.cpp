// vr_flatkick_jump.cpp -- vr_flat_kick_jump_test (jumpkick; his words 2026-12-01, words_1201n item 4: "Kicking while
// jumping should work, at the moment the kicking leg doesn't look correct (it seems to move unpredictably as you jump). The
// kicking leg should ignore the jumping animation when animating and kicking towards the target"; vr_flatkick.hpp).
//
// vrtesthall, god, notarget, nothing ahead (the kick goes at his own torso height). A kick on the ground, then one pressed
// a few frames into a jump (+jump straight up): the kicking leg as posed each frame (its knee and ankle off its hip,
// flatkick::posed) sampled by the kick's frame; then 1) the jumping kick pressed in the air and the game told so, the ground
// one not; 2) the leg's pose the same in both (the chamber's whole share: within poseFull units; the frames easing in and
// out of it: within poseBlend), the jumping kick's own Jumping Target/Foot rows at 0 for these two kicks (his tuned ones
// move it on purpose); 3) the jumping kick's stamina (a miss's), push and damage its vr_flat_kick_jump_* (1.2)
// times the ground one's. `vr_flat_kick_jump_test shots`: two more jumping kicks, six screenshots through the first from
// his side (vr_flat_orbit) and six through the second in his own eyes (Misc/quakevr/flat_kick_strip.py makes the strip).
// Each wait is a condition (on the ground, in the air, the kick running, the game's blow counted, the kick over); a wait
// past giveUp frames is a FAIL "timed out". Ends "flat_kick_jump_test: N passed, M failed".

#include "vr_flatkick.hpp"
#include "q_limits.h"
#include "tunables/vr_tunables_flat.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include <glm/geometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "server.h"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::flatkick
{
namespace
{

constexpr int   giveUp       = 600; // frames any one wait may take
constexpr int   airFrames    = 3;   // frames off the ground before the jumping kick is pressed
constexpr int   settleFrames = 6;   // frames on the ground, still, before a kick
constexpr int   sampleCount  = 128; // the kick's frames sampled (1/72 s each: vr_fixed_frames)
constexpr float poseFull  = 1.5f; // units: the leg off its hip, the ground kick's against the jumping one's, chambered
constexpr float poseBlend = 4.f; // ... easing into and out of the chamber (the jump's legs still a little in: 2.7 seen)
constexpr float blendLeast = 0.25f; // ... from this share of the chamber (under it the leg hands back to the jump's
                                    // legs, about 5 units off the ground's stance at the kick's last frame)
constexpr float ratioSlack = 0.01f; // the multipliers' ratios within this

enum class Stage
{
    Wait,   // the map, him there
    Settle, // on the ground, still: then the kick (or the jump)
    Rise,   // jumped: waiting to be airFrames in the air
    Kick,   // the kick asked until it runs
    Run,    // the kick running: its leg sampled
    Done
};

struct Sample
{
    bool      seen{false};
    bool      air{false};
    float     c{0.f};
    glm::vec3 knee{0.f}, foot{0.f};
    float     hipUp{0.f};
};

struct Blow
{
    bool  jump{false};      // the game's say (GameReport::jump)
    bool  drawnJump{false}; // the drawn kick's (jumping() while it ran)
    float push{0.f}, damage{0.f}, stamina{0.f};
};

struct JumpTest
{
    bool           on{false};
    bool           shots{false};
    Stage          stage{Stage::Wait};
    int            kick{0}; // 0 the ground kick, 1 the jumping one, 2 and 3 the shots' jumping ones
    int            frames{0};
    int            total{0};
    int            kicksWas{0};
    int            shot{0};
    Sample         samples[2][sampleCount];
    Blow           blows[2];
    testkit::Tally tally;
};

JumpTest jt; // seat-shared: a test's own (one at a time)

// kickmelee2: the jumping kick's own target and foot rows (Front Kick: Jumping Target / Foot) move its leg off the ground
// kick's on purpose (his promoted vr_flat_kick_jump_target_up -10, _foot_roll -50): the pose comparison (kicks 0 and 1) runs
// with them at 0, the jump's legs' own motion the only difference; his values back for the shots and at the end.
const Tunable* const jumpRows[] =
    {&vr_flat_kick_jump_target_fwd,
     &vr_flat_kick_jump_target_out,
     &vr_flat_kick_jump_target_up,
     &vr_flat_kick_jump_target_yaw,
     &vr_flat_kick_jump_target_pitch,
     &vr_flat_kick_jump_foot_fwd,
     &vr_flat_kick_jump_foot_out,
     &vr_flat_kick_jump_foot_up,
     &vr_flat_kick_jump_foot_yaw,
     &vr_flat_kick_jump_foot_pitch,
     &vr_flat_kick_jump_foot_roll};
constexpr int jumpRowCount = static_cast<int>(sizeof(jumpRows) / sizeof(jumpRows[0]));

struct JumpRowsWas
{
    bool  saved{false};
    float value[jumpRowCount]{};
};

JumpRowsWas jumpRowsWas; // seat-shared: the test's own

void neutralJumpRows()
{
    for (int i = 0; i < jumpRowCount; i++)
    {
        if (!jumpRowsWas.saved) // (a test cut short before keeps his values from then)
        {
            jumpRowsWas.value[i] = jumpRows[i]->value;
        }
        Cbuf_AddText(va("%s 0\n", jumpRows[i]->name));
    }
    jumpRowsWas.saved = true;
}

void restoreJumpRows()
{
    if (!jumpRowsWas.saved)
    {
        return;
    }
    for (int i = 0; i < jumpRowCount; i++)
    {
        Cbuf_AddText(va("%s %g\n", jumpRows[i]->name, jumpRowsWas.value[i]));
    }
    jumpRowsWas.saved = false;
}

[[nodiscard]] int kicksWanted(const JumpTest& t)
{
    return t.shots ? 4 : 2;
}

void check(bool ok, const char* what)
{
    if (jt.tally.check(ok, "flat_kick_jump_test", what))
    {
        Con_Printf("flat_kick_jump_test: PASS %s\n", what);
    }
}

[[nodiscard]] float ratio(float a, float b)
{
    return za::abs(b) > 1e-6f ? a / b : 0.f;
}

void finish()
{
    JumpTest& t = jt;
    // The leg's pose, the ground kick's against the jumping one's, frame by frame.
    float fullMax = 0.f, blendMax = 0.f;
    int   fullN = 0, blendN = 0, airFull = 0;
    for (int i = 0; i < sampleCount; i++)
    {
        const Sample& g = t.samples[0][i];
        const Sample& j = t.samples[1][i];
        if (!g.seen || !j.seen)
        {
            continue;
        }
        const float d = za::max(glm::length(g.foot - j.foot), glm::length(g.knee - j.knee));
        if (vr_flatplay_debug.value)
        {
            const glm::vec3 df = j.foot - g.foot;
            const glm::vec3 dk = j.knee - g.knee;
            Con_Printf("flat_kick_jump_test: frame %d c %.2f/%.2f air %d: foot %.1f %.1f %.1f (off %.1f %.1f %.1f) knee %.1f %.1f %.1f hip %.1f/%.1f\n",
                       i,
                       g.c,
                       j.c,
                       j.air ? 1 : 0,
                       df.x,
                       df.y,
                       df.z,
                       g.foot.x,
                       g.foot.y,
                       g.foot.z,
                       dk.x,
                       dk.y,
                       dk.z,
                       g.hipUp,
                       j.hipUp);
        }
        if (g.c >= 0.999f && j.c >= 0.999f)
        {
            fullMax = za::max(fullMax, d);
            fullN++;
            airFull += j.air ? 1 : 0;
        }
        else if (g.c >= blendLeast && j.c >= blendLeast)
        {
            blendMax = za::max(blendMax, d);
            blendN++;
        }
    }
    Con_Printf(
        "flat_kick_jump_test: leg off the hip, ground against jumping: chambered %d frames (%d in the air) at most %.2f u, "
        "easing %d frames at most %.2f u\n",
        fullN,
        airFull,
        fullMax,
        blendN,
        blendMax);
    const Blow& g = t.blows[0];
    const Blow& j = t.blows[1];
    Con_Printf(
        "flat_kick_jump_test: ground kick: jump %d/%d push %.2f damage %.2f stamina %.2f; jumping kick: jump %d/%d push %.2f "
        "damage %.2f stamina %.2f\n",
        g.drawnJump ? 1 : 0,
        g.jump ? 1 : 0,
        g.push,
        g.damage,
        g.stamina,
        j.drawnJump ? 1 : 0,
        j.jump ? 1 : 0,
        j.push,
        j.damage,
        j.stamina);
    check(!g.drawnJump && !g.jump, "the kick on the ground is not a jumping one");
    check(j.drawnJump && j.jump, "the kick pressed in the air is a jumping one (drawn and in the game)");
    check(fullN >= 10 && airFull >= 10, "the jumping kick's leg sampled chambered in the air (10 frames or more)");
    check(fullN >= 10 && fullMax <= poseFull,
          "chambered and out, the kicking leg's pose off its hip is the ground kick's in the jump");
    check(blendN >= 2 && blendMax <= poseBlend,
          "easing into and out of the chamber, the kicking leg stays near the ground kick's");
    check(g.push > 0.f && za::abs(ratio(j.push, g.push) - za::max(0.f, vr_flat_kick_jump_push.value)) < ratioSlack,
          "the jumping kick's push is vr_flat_kick_jump_push times the ground kick's");
    check(g.damage > 0.f && za::abs(ratio(j.damage, g.damage) - za::max(0.f, vr_flat_kick_jump_damage.value)) < ratioSlack,
          "the jumping kick's damage is vr_flat_kick_jump_damage times the ground kick's");
    check(g.stamina > 0.f && za::abs(ratio(j.stamina, g.stamina) - za::max(0.f, vr_flat_kick_jump_stamina.value)) < ratioSlack,
          "the jumping kick's stamina is vr_flat_kick_jump_stamina times the ground kick's");
    Cbuf_AddText("-jump\nvr_flat_orbit\n");
    restoreJumpRows();
    t.tally.verdict("flat_kick_jump_test");
    t.on = false;
}

// The shots' kicks (2: from his side, 3: in his eyes) through flatkick::shotTime.
void takeShots(JumpTest& t, float since)
{
    if (t.kick < 2)
    {
        return;
    }
    while (t.shot < shotCount && since >= shotTime(t.shot))
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

[[nodiscard]] bool stepTest(JumpTest& t)
{
    t.frames++;
    const bool jumpKick = t.kick >= 1;
    switch (t.stage)
    {
        case Stage::Wait:
            if (cl.onground && t.frames > 2)
            {
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText("-jump\nvr_stamina_set 1\n");
                if (t.shots && t.kick == 2)
                {
                    Cbuf_AddText("vr_flat_orbit 90 80 6\n");
                }
                if (t.shots && t.kick == 3)
                {
                    Cbuf_AddText("vr_flat_orbit\n");
                }
            }
            if (!cl.onground || busy())
            {
                t.frames = 2; // (still landing, or the last kick still going: wait on)
            }
            else if (t.frames >= settleFrames)
            {
                t.kicksWas = gameReport().kicks;
                t.shot     = 0;
                t.stage    = jumpKick ? Stage::Rise : Stage::Kick;
                t.frames   = 0;
                if (jumpKick)
                {
                    Cbuf_AddText("+jump\n");
                }
            }
            break;
        case Stage::Rise:
            if (cl.onground)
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
            if (busy())
            {
                if (t.kick < 2)
                {
                    t.blows[t.kick].drawnJump = jumping();
                }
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
            Posed p;
            if (posed(p))
            {
                takeShots(t, p.since);
                const int i = static_cast<int>(p.since * 72.f + 0.5f);
                if (t.kick < 2 && i >= 0 && i < sampleCount)
                {
                    t.samples[t.kick][i] = {true, p.air, p.c, p.knee, p.foot, p.hipUp};
                }
            }
            const GameReport& r = gameReport();
            if (!busy() && r.kicks != t.kicksWas)
            {
                if (t.kick < 2)
                {
                    Blow& b   = t.blows[t.kick];
                    b.jump    = r.jump;
                    b.push    = r.push;
                    b.damage  = r.damage;
                    b.stamina = r.missPaid;
                }
                if (++t.kick >= kicksWanted(t))
                {
                    return true;
                }
                if (t.kick == 2)
                {
                    restoreJumpRows(); // (the shots: his jumping kick as he tuned it)
                }
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        }
        case Stage::Done:
            return true;
    }
    if (t.frames > giveUp)
    {
        check(false, "timed out");
        return true;
    }
    return false;
}

void jumpTest_f()
{
    jt       = JumpTest{};
    jt.on    = true;
    jt.shots = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    neutralJumpRows();
    Con_Printf("flat_kick_jump_test: started\n");
}

} // namespace

void jumpTestInit()
{
    Cmd_AddCommand("vr_flat_kick_jump_test", jumpTest_f);
}

void jumpTestFrame()
{
    JumpTest& t = jt;
    if (!t.on || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    if (++t.total > giveUp * 12 || stepTest(t))
    {
        if (t.total > giveUp * 12)
        {
            check(false, "timed out (the whole test)");
        }
        finish();
    }
}

} // namespace qvr::flatkick
