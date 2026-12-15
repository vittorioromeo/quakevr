// vr_flatkick_jump.cpp -- vr_flat_kick_jump_test (jumpkick; his words 2026-12-01, words_1201n item 4: "Kicking while
// jumping should work, at the moment the kicking leg doesn't look correct (it seems to move unpredictably as you jump).
// The kicking leg should ignore the jumping animation when animating and kicking towards the target"; vr_flatkick.hpp).
//
// vrtesthall, god, notarget, nothing ahead (the kick goes at his own torso height). A kick on the ground, then one
// pressed a few frames into a jump (+jump straight up): the kicking leg as posed each frame (its knee and ankle off its
// hip, flatkick::posed) sampled by the kick's frame; then 1) the jumping kick pressed in the air and the game told so,
// the ground one not; 2) the leg's pose the same in both (the chamber's whole share: within poseFull units; the frames
// easing in and out of it: within poseBlend), the jumping kick's own Jumping Target/Foot rows at 0 for these two kicks
// (his tuned ones move it on purpose); 3) the jumping kick's stamina (a miss's), push and damage its
// vr_flat_kick_jump_* (1.2) times the ground one's. `vr_flat_kick_jump_test shots`: two more jumping kicks, six
// screenshots through the first from his side (vr_flat_orbit) and six through the second in his own eyes
// (Misc/quakevr/flat_kick_strip.py makes the strip). kicks (his words 2026-12-03, vr_flat_kick_jump_hold): the jumping
// kick's leg held fully out through the air and let go just before landing, still in the air (a miss, its one blow told
// then), coming back at once; the ground kick not held; then a third kick, jumping, with a grunt (spawned well ahead)
// put onto the held foot hitAfter frames into the hold: the hold ends on it in the air, the game's one blow a melee hit
// on its body, no wound event (blunt), the leg back at once. Each wait is a condition (on the ground, in the air, the
// kick running, the game's blow counted, the kick over); a wait past giveUp frames is a FAIL "timed out". Ends
// "flat_kick_jump_test: N passed, M failed".

#include "vr_flatkick_pose.hpp"
#include "q_limits.h"
#include "tunables/vr_tunables_flat.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include <glm/geometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "server.h"
#include "progs.h"
#include "world.h"
#include "host.h"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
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
constexpr float blendLeast = 0.25f;     // ... from this share of the chamber (under it the leg hands back to the jump's
                                        // legs, about 5 units off the ground's stance at the kick's last frame)
constexpr float ratioSlack     = 0.01f; // the multipliers' ratios within this
constexpr int   letGoFrames    = 4;   // kicks: the leg read this many frames after its hold ended (coming back by then)
constexpr int   hitAfter       = 4;   // ... the hit kick's grunt moved onto the foot this many frames into the hold
constexpr int   heldLeast      = 10;  // ... frames a jump's hold lasts at least (nothing met: till the ground nears)
constexpr float ankleBend      = 3.f; // jumpkick2: degrees the held foot may bend sideways at the ankle at most
constexpr float ankleTurnSlack = 10.f; // ... and its turn about the shin off Jumping Foot Roll (the leg's own: ~4 seen)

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
    float     e{0.f}; // kicks: the extension's share
};

struct Blow
{
    bool  jump{false};      // the game's say (GameReport::jump)
    bool  drawnJump{false}; // the drawn kick's (jumping() while it ran)
    float push{0.f}, damage{0.f}, stamina{0.f};
    // kicks (vr_flat_kick_jump_hold): the leg held out through the air, how the hold ended, the leg after it.
    JumpHold hold;
    int      heldSeen{0}, heldOut{0}; // frames of the hold the leg was seen posed, and fully out (e 1) then
    float    afterE{-1.f};            // the leg's extension letGoFrames after the hold ended
    int      kicksBy{0};              // the game's kicks (VR_FlatKick) through it
    int      footMelee{0};            // ... the foot's melee hits on a body through it
    int      footWounds{0};           // ... the wound events the last one sent
    // jumpkick2: the foot's ankle through the hold (Posed::ankleRoll / ankleTurn): frames seen, the largest sideways
    // bend (either way), the turn about the shin (its mean).
    int   ankleN{0};
    float rollMax{0.f};
    float turnSum{0.f};
};

struct JumpTest
{
    int            seat{-1};
    bool           on{false};
    bool           shots{false};
    Stage          stage{Stage::Wait};
    int            kick{0}; // 0 the ground kick, 1 the jumping one, 2 and 3 the shots' jumping ones
    int            frames{0};
    int            total{0};
    int            kicksWas{0};
    int            meleeWas{0};
    int            shot{0};
    int            grunt{0}; // kicks: the hit kick's grunt (its edict), moved onto the held foot's path
    bool           gruntMoved{false};
    Sample         samples[2][sampleCount];
    Blow           blows[3];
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
    return t.shots ? 5 : 3;
}

// kicks: the hit kick (kick 2) and the shots' (3: from his side, 4: in his eyes).
constexpr int hitKick   = 2;
constexpr int firstShot = 3;

// kicks: a living grunt on the server (the hit kick's, spawned for it), 0 none.
[[nodiscard]] int findGrunt()
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (!e->free && e->v.health > 0.f && (static_cast<int>(e->v.flags) & FL_MONSTER) &&
            !q_strcasecmp(PR_GetString(e->v.classname), "monster_army"))
        {
            return i;
        }
    }
    return 0;
}

// kicks: the hit kick's grunt put onto the held foot (its box's middle just past the foot's full extension, still).
[[nodiscard]] bool moveGruntOntoFoot(const TestView& input, const JumpTest& t)
{
    if (!sv.active)
    {
        return false;
    }
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(input.seat);
    if (!p || t.grunt <= 0 || t.grunt >= qcvm->num_edicts || EDICT_NUM(t.grunt)->free)
    {
        return false;
    }
    edict_t*  g = EDICT_NUM(t.grunt);
    glm::vec3 from, to;
    footPath(p, p->v.v_angle[1], p->v.origin[2], from, to); // (the drawn leg's: the aim's height unused then)
    glm::vec3 fwd = to - from;
    fwd.z         = 0.f;
    if (glm::length(fwd) < 1e-3f)
    {
        return false;
    }
    fwd                  = glm::normalize(fwd);
    const glm::vec3 mid  = 0.5f * (geom::vec(g->v.mins) + geom::vec(g->v.maxs));
    const float     half = 0.5f * (g->v.maxs[0] - g->v.mins[0]);
    geom::store(to + fwd * (0.5f * half) - mid, g->v.origin);
    geom::store(glm::vec3{0.f}, g->v.velocity);
    SV_LinkEdict(g, false);
    Con_Printf("flat_kick_jump_test: the grunt (%d) put onto the held foot at %.0f %.0f %.0f\n", t.grunt, to.x, to.y, to.z);
    return true;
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
        // (kicks: the jumping kick's retraction starts on its own frame once its hold lets go, a frame's sampling off
        // the ground one's: frames where the two legs are not equally out count as easing.)
        airFull += g.c >= 0.999f && j.c >= 0.999f && j.air ? 1 : 0;
        if (g.c >= 0.999f && j.c >= 0.999f && za::abs(g.e - j.e) < 0.01f)
        {
            fullMax = za::max(fullMax, d);
            fullN++;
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
    // (jumpkick2: the hold's frames share one sample, its kick clock stopped: counted here, held out in the air; the
    // lower let-go leaves fewer frames in the air after it.)
    const int airHeld = airFull + za::max(0, j.heldSeen - 1);
    Con_Printf("flat_kick_jump_test: chambered in the air %d frames (%d sampled, %d more held)\n",
               airHeld,
               airFull,
               za::max(0, j.heldSeen - 1));
    check(airHeld >= 10, "the jumping kick's leg chambered in the air 10 frames or more (its hold's frames counted)");
    check(fullN >= 4 && fullMax <= poseFull,
          "chambered and out, the kicking leg's pose off its hip is the ground kick's in the jump");
    check(blendN >= 2 && blendMax <= poseBlend,
          "easing into and out of the chamber, the kicking leg stays near the ground kick's");
    check(g.push > 0.f && za::abs(ratio(j.push, g.push) - za::max(0.f, vr_flat_kick_jump_push.value)) < ratioSlack,
          "the jumping kick's push is vr_flat_kick_jump_push times the ground kick's");
    check(g.damage > 0.f && za::abs(ratio(j.damage, g.damage) - za::max(0.f, vr_flat_kick_jump_damage.value)) < ratioSlack,
          "the jumping kick's damage is vr_flat_kick_jump_damage times the ground kick's");
    check(g.stamina > 0.f && za::abs(ratio(j.stamina, g.stamina) - za::max(0.f, vr_flat_kick_jump_stamina.value)) < ratioSlack,
          "the jumping kick's stamina is vr_flat_kick_jump_stamina times the ground kick's");
    // kicks (his words 2026-12-03: "my leg should be extended for the duration that I'm in the air ... retracted as I'm
    // touching the ground and if I hit an enemy during any moment where the leg is extended, that should count as a
    // jump kick and at that point it should retract automatically"; vr_flat_kick_jump_hold).
    const Blow&       h        = t.blows[hitKick];
    const Blow* const blows[3] = {&g, &j, &h}; // (an array: no std::initializer_list in a unity group without it)
    for (const Blow* b : blows)
    {
        const char* name = b == &g ? "ground" : b == &j ? "jumping" : "jumping, the grunt met";
        Con_Printf(
            "flat_kick_jump_test: %s kick: held %d frames (%.2f s; seen %d, fully out %d), let go %s (%s), the "
            "leg %d frames on %.2f out; game kicks %d, foot hits %d, wound events %d\n",
            name,
            b->hold.frames,
            b->hold.heldFor,
            b->heldSeen,
            b->heldOut,
            b->hold.end == 1   ? "on a hit"
            : b->hold.end == 2 ? "the ground near"
            : b->hold.end == 3 ? "at its longest"
            : b->hold.end == 4 ? "off"
                               : "never held",
            b->hold.endAir ? "in the air" : "on the ground",
            letGoFrames,
            b->afterE,
            b->kicksBy,
            b->footMelee,
            b->footWounds);
        Con_Printf(
            "flat_kick_jump_test: %s kick: let go %.1f u over the ground falling %.0f u/s; ankle %d frames held: "
            "bent sideways %.1f deg at most, turned about the shin %.1f deg\n",
            name,
            b->hold.endHeight,
            b->hold.endFall,
            b->ankleN,
            b->rollMax,
            b->ankleN > 0 ? b->turnSum / static_cast<float>(b->ankleN) : 0.f);
    }
    check(g.hold.frames == 0 && g.hold.end == 0, "the ground kick's leg is not held out (its own timing)");
    check(j.hold.end == 2 && j.hold.frames >= heldLeast && j.hold.endAir,
          "the jumping kick's leg is held out through the air and let go just before landing (the ground near, still in "
          "the air)");
    check(j.heldSeen >= heldLeast - 2 && j.heldOut == j.heldSeen,
          "through the hold the jumping kick's leg stays fully extended");
    // jumpkick2 (his words 2026-12-04: "a tweakable to configure the ground distance where the leg begins retracting"):
    // let go within vr_flat_kick_jump_retract_height of the ground, not more than a frame's fall under it.
    const float height = za::clamp(vr_flat_kick_jump_retract_height.value, 0.f, 256.f);
    check(j.hold.endHeight >= 0.f && j.hold.endHeight <= height + 0.5f &&
              j.hold.endHeight >= height - j.hold.endFall / 72.f - 1.f,
          "the jumping kick's leg starts back at vr_flat_kick_jump_retract_height over the ground (within a frame's fall)");
    // jumpkick2 (his words: "the ankle itself should not rotate inward, so the foot should not be bent inwards, only
    // rotated"): no sideways bend at the ankle, with the foot rows at 0 and with his (Roll: the turn about the shin).
    check(j.ankleN > 0 && za::abs(j.rollMax) < ankleBend,
          "held out (the foot rows at 0), the foot is not bent sideways at the ankle");
    const float turn = h.ankleN > 0 ? h.turnSum / static_cast<float>(h.ankleN) : 0.f;
    check(h.ankleN > 0 && za::abs(h.rollMax) < ankleBend,
          "held out (his foot rows), the foot is not bent sideways at the ankle");
    check(h.ankleN > 0 && za::abs(turn + za::clamp(vr_flat_kick_jump_foot_roll.value, -90.f, 90.f)) < ankleTurnSlack,
          "held out (his foot rows), the foot is turned about the shin by Jumping Foot Roll (the toes towards the other leg)");
    check(j.afterE >= 0.f && j.afterE < 0.95f, "let go, the jumping kick's leg comes back at once");
    check(j.kicksBy == 1 && j.footMelee == 0, "the jumping kick that met nothing is one blow, a miss, told at the let-go");
    check(h.hold.end == 1 && h.hold.met == t.grunt && t.grunt > 0 && h.hold.endAir,
          "a grunt put onto the held foot ends the hold in the air: the foot met it");
    check(h.kicksBy == 1 && h.footMelee == 1 && h.jump,
          "the held foot meeting the grunt is the jumping kick's blow (one, a melee hit on its body)");
    check(h.afterE >= 0.f && h.afterE < 0.95f, "after the hit the leg comes back at once");
    // kicks: the jump kick's blunt hit draws no blood (his words 2026-12-03: "the jump kick ... like blunt hits that
    // don't cause bleeding").
    check(h.footMelee == 1 && h.footWounds == 0, "the jumping kick's hit on the grunt draws no blood (no wound event)");
    Cbuf_AddText("-jump\nvr_flat_orbit\n");
    restoreJumpRows();
    t.tally.verdict("flat_kick_jump_test");
    t.on = false;
}

// The shots' kicks (2: from his side, 3: in his eyes) through flatkick::shotTime.
void takeShots(const TestView& input, JumpTest& t, float since)
{
    if (t.kick < firstShot)
    {
        return;
    }
    while (t.shot < shotCount && since >= pose::shotTime(input.kick, t.shot))
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

[[nodiscard]] bool stepTest(const TestView& input, JumpTest& t)
{
    t.frames++;
    const bool jumpKick = t.kick >= 1;
    switch (t.stage)
    {
        case Stage::Wait:
            if (input.grounded && t.frames > 2)
            {
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText("-jump\nvr_stamina_set 1\n");
                if (t.kick == hitKick && t.grunt == 0)
                {
                    // (kicks: the hit kick's grunt, spawned well ahead: out of the foot's reach until moved onto it)
                    Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 200; impulse 241\n");
                }
                if (t.shots && t.kick == firstShot)
                {
                    Cbuf_AddText("vr_flat_orbit 90 80 6\n");
                }
                if (t.shots && t.kick == firstShot + 1)
                {
                    Cbuf_AddText("vr_flat_orbit\n");
                }
            }
            if (t.kick == hitKick && t.grunt == 0)
            {
                t.grunt = findGrunt();
            }
            if (!input.grounded || input.kick.running || (t.kick == hitKick && t.grunt == 0))
            {
                t.frames = 2; // (still landing, the last kick still going, or the grunt not there yet: wait on)
            }
            else if (t.frames >= settleFrames)
            {
                t.gruntMoved = false;
                t.kicksWas   = gameReport().kicks;
                t.meleeWas   = gameReport().footMelee;
                t.shot       = 0;
                t.stage      = jumpKick ? Stage::Rise : Stage::Kick;
                t.frames     = 0;
                if (jumpKick)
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
                if (t.kick <= hitKick)
                {
                    t.blows[t.kick].drawnJump = input.kick.jump;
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
            Posed       p;
            const bool  seen = pose::legPose(input.kick, p);
            const auto& h    = input.kick.hold;
            if (seen)
            {
                takeShots(input, t, p.since);
                const int i = static_cast<int>(p.since * 72.f + 0.5f);
                if (t.kick < 2 && i >= 0 && i < sampleCount)
                {
                    t.samples[t.kick][i] = {true, p.air, p.c, p.knee, p.foot, p.hipUp, p.e};
                }
            }
            if (t.kick <= hitKick)
            {
                // kicks: the leg through the hold (from its second frame: the first's pose was drawn before it), and
                // letGoFrames after it ended.
                Blow& b = t.blows[t.kick];
                if (h.holding && h.frames >= 2 && seen)
                {
                    b.heldSeen++;
                    b.heldOut += p.e >= 0.999f ? 1 : 0;
                    if (p.ankleSeen)
                    {
                        b.ankleN++;
                        b.rollMax = za::abs(p.ankleRoll) > za::abs(b.rollMax) ? p.ankleRoll : b.rollMax;
                        b.turnSum += p.ankleTurn;
                    }
                }
                if (h.done && h.endFrame >= 0 && b.afterE < 0.f && host_framecount - h.endFrame >= letGoFrames && seen)
                {
                    b.afterE = p.e;
                }
            }
            if (t.kick == hitKick && h.holding && h.frames >= hitAfter && !t.gruntMoved)
            {
                t.gruntMoved = moveGruntOntoFoot(input, t);
            }
            const GameReport& r = gameReport();
            if (!input.kick.running && r.kicks != t.kicksWas)
            {
                if (t.kick <= hitKick)
                {
                    Blow& b      = t.blows[t.kick];
                    b.jump       = r.jump;
                    b.push       = r.push;
                    b.damage     = r.damage;
                    b.stamina    = r.missPaid;
                    b.hold       = h;
                    b.kicksBy    = r.kicks - t.kicksWas;
                    b.footMelee  = r.footMelee - t.meleeWas;
                    b.footWounds = r.footWounds;
                }
                if (t.kick == hitKick && t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                }
                if (++t.kick >= kicksWanted(t))
                {
                    return true;
                }
                if (t.kick == hitKick)
                {
                    restoreJumpRows(); // (the hit kick and the shots: his jumping kick as he tuned it; jumpkick2: its ankle)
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
    jt      = JumpTest{};
    jt.seat = Cmd_LocalSeat();
    if (jt.seat < 0)
        return;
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

void jumpTestFrame(const TestView& input)
{
    JumpTest& t = jt;
    if (!t.on || t.seat != input.seat || !sv.active || !input.signedOn)
    {
        return;
    }
    if (++t.total > giveUp * 12 || stepTest(input, t))
    {
        if (t.total > giveUp * 12)
        {
            check(false, "timed out (the whole test)");
        }
        finish();
    }
}

} // namespace qvr::flatkick
