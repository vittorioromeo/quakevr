#include "vr_ladder_material.hpp"
#include "vr_edictindex.hpp"
// vr_ladders.cpp -- climbable ladders the toolgun makes (vr_ladders.hpp; docs/vr-port/TOOLGUN.md, "Ladders"): an entity
// that holds the ladder, runtime brushes that are its solid rails, rungs and brackets (climbed as any brush ladder),
// seen as the world with id1's wood or metal textures (as the climbing poles' tubes while it moves); and vr_ladder_test.

#include "vr_seat_observations.hpp"
#include "vr_ladder_pose.hpp"
#include "vr_ladders.hpp"
#include "q_types.h"
#include <stdio.h>

#include "q_stdinc.h"
#include "q_limits.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "pr_comp.h"
#include "server.h"
#include "vr_entclass.hpp"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "vr_alloccount.h"
#include "host.h"
#include "vr_api_progs.h"
#include "progs.h"
#include "strl_fn.h"
#include "cvars/vr_cvars_misc_l.hpp"
#include "vr_brushes.hpp"
#include "vr_climb.hpp"
#include "vr_engine_server.hpp"
#include "vr_connection.hpp"
#include "vr_geomod.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::ladders
{

namespace
{

constexpr int   stillFrames = 8;     // frames a moved ladder stands still before its brushes are made where it is
constexpr float sameEpsilon = 0.05f; // units (and degrees): a ladder that moved less has not moved
// Its brushes' alpha: the least that is still sent (1/254: unseen; alpha -1 is not sent, and a client's own moves --
// flat play, a headset's body -- meet only the brush entities it has).
constexpr float    hiddenAlpha = 0.002f;
constexpr int      brackets    = 4;   // brushes: a wall ladder's brackets (two each rail)
constexpr double   lookScale   = 0.5; // units a texel: a 3-unit rung shows its grain (the world's 1 would be 3 texels)
[[nodiscard]] bool samePose(const Pose& a, const Pose& b)
{
    return glm::length(a.foot - b.foot) < sameEpsilon && za::fabs(a.yaw - b.yaw) < sameEpsilon &&
           za::fabs(a.p.length - b.p.length) < sameEpsilon && za::fabs(a.p.width - b.p.width) < sameEpsilon &&
           za::fabs(a.p.spacing - b.p.spacing) < sameEpsilon && za::fabs(a.p.rail - b.p.rail) < sameEpsilon &&
           za::fabs(a.p.rung - b.p.rung) < sameEpsilon && a.p.metal == b.p.metal && a.p.wall == b.p.wall;
}

// Each ladder's brushes as made (its pose then), and the pose it was last seen at (a move: made again once still).
struct Built
{
    int  num{0};
    bool made{false};
    bool hidden{false}; // its brushes hidden while it moves (drawn as tubes)
    Pose builtAt;
    Pose seen;
    int  still{0};
};

struct LadderState
{
    za::Vector<Built> built;
    za::Vector<int>   ids;
    za::Vector<Pose>  drawn; // this frame's ladders (the server's)
    bool              pending = false;
};
LadderState laddersState; // seat-shared: the server's ladders (one server)

void forgetAll()
{
    laddersState.ids.clear();
    laddersState.built.clear();
    laddersState.drawn.clear();
    tubePoses().clear();
    laddersState.pending = false;
    forgetLookFailures();
}
// seat-shared: the server's reset hook
mem::Reset serverWorldReset{"ladders", mem::ResetEvent::ServerWorld, mem::ResetPhase::World, &forgetAll};

[[nodiscard]] glm::vec3 vecOf(const float* v)
{
    return glm::vec3{v[0], v[1], v[2]};
}

[[nodiscard]] bool fieldsThere()
{
    const progs::FieldOffsets& f = progs::fields();
    return f.rope_length >= 0 && f.rope_slack >= 0 && f.rope_segments >= 0 && f.rope_thickness >= 0 &&
           f.rope_mass >= 0 && f.rope_style >= 0 && f.rope_pinned >= 0;
}

void store(edict_t* e, const Params& p)
{
    const progs::FieldOffsets& f           = progs::fields();
    progs::fieldFloat(e, f.rope_length)    = p.length;
    progs::fieldFloat(e, f.rope_slack)     = p.width;
    progs::fieldFloat(e, f.rope_segments)  = p.spacing;
    progs::fieldFloat(e, f.rope_thickness) = p.rail;
    progs::fieldFloat(e, f.rope_mass)      = p.rung;
    progs::fieldFloat(e, f.rope_style)     = p.metal ? 1.f : 0.f;
    progs::fieldFloat(e, f.rope_pinned)    = p.wall ? 1.f : 0.f;
}

[[nodiscard]] Pose poseOf(edict_t* e)
{
    Pose s;
    s.foot = vecOf(e->v.origin);
    s.yaw  = e->v.angles[1];
    s.p    = paramsOf(e);
    return s;
}

// Its box (the ladder's, turned), for the aim and the label; linked.
void setBox(edict_t* e, const Pose& s)
{
    const glm::vec3 f = forwardOf(s.yaw), l = leftOf(s.yaw);
    const float     half = railHalf(s.p) + 0.5f * s.p.rail;
    const float     out  = standoff + 0.5f * za::max(s.p.rail, s.p.rung);
    glm::vec3       lo{1e30f}, hi{-1e30f};
    for (const float x : {0.f, out})
    {
        for (const float y : {-half, half})
        {
            const glm::vec3 c = f * x + l * y;
            lo                = glm::min(lo, c);
            hi                = glm::max(hi, c);
        }
    }
    lo.z = 0.f;
    hi.z = s.p.length;
    for (int i = 0; i < 3; i++)
    {
        e->v.mins[i] = lo[i];
        e->v.maxs[i] = hi[i];
        e->v.size[i] = hi[i] - lo[i];
    }
    SV_LinkEdict(e, false);
}

// The ids of ladder `num`'s brushes (into laddersState.ids).
void brushIds(int num)
{
    laddersState.ids.clear();
    brushes::forEach([num](const brushes::Brush& b)
    {
        if (b.group == groupBase + num)
        {
            laddersState.ids.pushBack(b.id);
        }
    });
}

void removeBrushes(int num)
{
    brushIds(num);
    for (const int id : laddersState.ids)
    {
        (void)brushes::remove(id);
    }
}

// Ladder `num`'s brushes seen (alpha 1) or not (hiddenAlpha).
void showBrushes(int num, bool shown)
{
    if (progs::fields().alpha < 0)
    {
        return;
    }
    brushIds(num);
    for (const int id : laddersState.ids)
    {
        const int en = brushes::entityOf(id);
        if (en > 0)
        {
            progs::fieldFloat(EDICT_NUM(en), progs::fields().alpha) = shown ? 1.f : hiddenAlpha;
        }
    }
}

// Whether ladder `num`'s brushes have the texture its look wants (a save's from before laddertex: the map's texture).
[[nodiscard]] bool brushesLook(int num, bool metal)
{
    const char* want = textureName(metal);
    bool        same = true;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (b.group == groupBase + num && (b.faces.empty() || q_strcasecmp(b.faces[0].texture, want)))
        {
            same = false;
        }
    });
    return same;
}

// Every face of `b` (made and turned: world space) `texture`, laid along `along` (the texture's t: wizwood1_3's grain
// runs down it), its s round the piece, lookScale units a texel; shifted `shift` texels (no two pieces alike).
void lay(brushes::Brush& b, const char* texture, const glm::dvec3& along, double shift)
{
    for (brushes::Face& f : b.faces)
    {
        glm::dvec3 t = along;
        if (za::fabs(glm::dot(f.normal, along)) > 0.9) // (an end: two axes on it)
        {
            t = za::fabs(f.normal.z) < 0.9 ? glm::dvec3{0.0, 0.0, 1.0} : glm::dvec3{1.0, 0.0, 0.0};
        }
        t = glm::normalize(t - f.normal * glm::dot(t, f.normal));
        q_strlcpy(f.texture, texture, sizeof(f.texture));
        f.uAxis    = glm::cross(f.normal, t);
        f.vAxis    = -t;
        f.uOffset  = shift;
        f.vOffset  = 1.7 * shift;
        f.rotation = 0.0;
        f.scaleU   = lookScale;
        f.scaleV   = lookScale;
    }
}

// Its rails, rungs and brackets made as brushes where it stands (its old ones gone), with its look's texture laid along
// each; seen if that texture is there (else hidden: drawn as tubes).
void makeBrushes(int num, const Pose& s)
{
    removeBrushes(num);
    const Params&    p = s.p;
    const glm::dvec3 foot{s.foot};
    const glm::dmat3 turn    = brushes::turnFromAngles(glm::dvec3{0.0, static_cast<double>(s.yaw), 0.0});
    const bool       seen    = texturedLook(p.metal);
    const char*      texture = seen ? textureName(p.metal) : brushes::defaultTexture();
    const double     half = railHalf(p), rail = 0.5 * p.rail, rung = 0.5 * p.rung, x = standoff;
    double           shift = 0.0;
    const auto       made  = [&](brushes::Brush b, const glm::dvec3& along)
    {
        brushes::rotate(b, turn, foot, false);
        if (seen)
        {
            lay(b, texture, turn * along, shift);
            shift += 23.0;
        }
        b.group      = groupBase + num;
        const int id = brushes::create(b);
        const int en = id ? brushes::entityOf(id) : 0;
        if (en > 0 && progs::fields().alpha >= 0)
        {
            progs::fieldFloat(EDICT_NUM(en), progs::fields().alpha) = seen ? 1.f : hiddenAlpha;
        }
    };
    // (Laid out facing +x, the wall at x 0, then turned about the foot.) Metal rails round, wooden ones square bars.
    const glm::dvec3 up{0.0, 0.0, 1.0}, across{0.0, 1.0, 0.0}, out{1.0, 0.0, 0.0};
    for (const double y : {-half, half})
    {
        const glm::dvec3 lo = foot + glm::dvec3{x - rail, y - rail, 0.0},
                         hi = foot + glm::dvec3{x + rail, y + rail, p.length};
        made(p.metal ? brushes::shape(brushes::Shape::Cylinder, lo, hi, 2, 1.0, 0, 1.0, 8, texture)
                     : brushes::box(lo, hi, texture),
             up);
    }
    for (int k = 1; k <= rungCount(p); k++)
    {
        const double z = rungHeight(p, k);
        made(brushes::shape(brushes::Shape::Cylinder,
                            foot + glm::dvec3{x - rung, -half, z - rung},
                            foot + glm::dvec3{x + rung, half, z + rung},
                            1,
                            1.0,
                            0,
                            1.0,
                            8,
                            texture),
             across);
    }
    if (p.wall)
    {
        // Brackets to the wall, near its foot and its top, from the wall to the rail's back.
        const double inset = za::min(12.0, 0.25 * p.length), b = 0.5 * p.rail * bracketScale;
        for (const double y : {-half, half})
        {
            for (const double z : {inset, p.length - inset})
            {
                made(brushes::box(foot + glm::dvec3{0.0, y - b, z - b}, foot + glm::dvec3{x - rail, y + b, z + b}, texture),
                     out);
            }
        }
    }
}

[[nodiscard]] Built* builtOf(int num)
{
    for (Built& b : laddersState.built)
    {
        if (b.num == num)
        {
            return &b;
        }
    }
    return nullptr;
}

// Ladder `num` standing as `s`: its brushes made there (at once if it has none, or a save's are not its own; after a
// move once it has stood still stillFrames).
void keep(int num, edict_t* e, const Pose& s)
{
    Built* b = builtOf(num);
    if (!b)
    {
        laddersState.built.pushBack(Built{num, false, false, s, s, 0});
        b = &laddersState.built.back();
        // (A saved game's, made again from its lines: they are where it is. One from before laddertex -- no brackets,
        // the map's texture -- is made again. geomodcap2: one the carved world cut -- its rails and rungs in pieces,
        // more or fewer than it is made of -- kept as saved, not made whole again.)
        const bool textured = texturedLook(s.p.metal);
        const int  count    = brushCount(num);
        if ((count == brushesWanted(s.p) || (count > 0 && geomod::boxCount() > 0)) &&
            (!textured || brushesLook(num, s.p.metal)))
        {
            b->made = true;
            showBrushes(num, textured);
            setBox(e, s);
            return;
        }
    }
    if (b->made && samePose(b->builtAt, s))
    {
        if (b->hidden) // (moved and back where its brushes are)
        {
            b->hidden = false;
            showBrushes(num, texturedLook(s.p.metal));
        }
        return;
    }
    if (b->made && !b->hidden)
    {
        b->hidden = true;
        showBrushes(num, false); // (moved: drawn as tubes where it is until it stands still)
    }
    if (samePose(b->seen, s))
    {
        b->still++;
    }
    else
    {
        b->seen  = s;
        b->still = 0;
        setBox(e, s); // (its box follows it: the aim, the label)
    }
    if (!b->made || b->still >= stillFrames)
    {
        makeBrushes(num, s);
        setBox(e, s);
        b->made    = true;
        b->hidden  = false;
        b->builtAt = s;
    }
}

// Whether ladder `num` is drawn as tubes this frame: its brushes not seen (moving, not yet made, or no texture).
[[nodiscard]] bool drawnAsTubes(int num, const Pose& s)
{
    const Built* b = builtOf(num);
    return !b || !b->made || b->hidden || !samePose(b->builtAt, s) || !texturedLook(s.p.metal);
}

// ---------------------------------------------------------------------------------------------------------------------
// The test: vr_ladder_test <flat|vr> <wood|metal> [play] (docs/vr-port/TOOLGUN.md, "Ladders"): a ladder made against a
// wall the player faces (or turns to) in the map running, then climbed: flat screen walking into it with forward held
// (the flat ladder), in a headset by the mock's hands (a climb_plays.py play: hand over hand up its rungs). Its brushes
// there once each and drawn with its look's texture (no tubes); the feet at least testRise over the floor with a hand on it (VR) or on the flat ladder.

struct LaddersTest
{
    int            seat{};
    int            stage{0};
    int            frames{0};
    testkit::Tally tally;
    bool           vr{false};
    bool           metal{false};
    char           play[256]{};
    int            ladder{0};
    float          floorZ{0.f};
    float          maxFeet{-1e9f};
    float          yaw{0.f};
    int            handBits{0};
    int            flatBefore{0};
    bool           flatClimbed{false};
};
LaddersTest           test; // seat-shared: a debug test (one at a time)
constexpr const char* testName = "vr_ladder_test";
constexpr float       testRise = 64.f; // units the feet must climb (flat: three rungs)
constexpr float testVrRise = 40.f;  // ... in a headset: hand over hand, each hand on a rung (the play's fixed reaches
                                    // drift off its rungs after two pulls)
constexpr float testFlatOut = 40.f; // units from the wall the flat player starts (walks into it)
constexpr float testVrReach = 21.f; // units from the rungs' middle to the VR player (vrclimb's rungs' top's middle)
constexpr float testFirstTop = 61.f; // units over the floor: the first rung's top (the play's grips 62 up: just under them)
constexpr float testVrSpacing = 23.f; // units: the VR ladder's rungs (the play's pull lifts the body about 23: each grip just over one)
constexpr int testSettle = 72;      // frames the ladder's brushes and the player settle before the climb
constexpr int testGiveUp = 72 * 30; // frames of climbing at most (FAIL timed out)

void testEnd()
{
    Cbuf_AddText(test.vr ? "vr_mock_play\n" : "-forward\n");
    test.tally.verdict(testName);
    test.stage = 0;
}

// A wall the ladder can stand against from the player: along his yaw first, then round him (16 ways), tall enough for
// the ladder (traces at every 32 units up meet it as far out), floor under it. False: none within 512.
bool findWall(edict_t* pl, const Params& p, glm::vec3& point, glm::vec3& normal)
{
    const glm::vec3 o    = vecOf(pl->v.origin);
    const float     feet = o.z + pl->v.mins[2];
    for (int k = 0; k < 16; k++)
    {
        const float     yaw = pl->v.angles[1] + 22.5f * static_cast<float>(k);
        const glm::vec3 d   = forwardOf(yaw);
        vec3_t          from{o.x, o.y, feet + 32.f}, to{o.x + d.x * 512.f, o.y + d.y * 512.f, feet + 32.f};
        const trace_t   tr = SV_Move(from, vec3_origin, vec3_origin, to, MOVE_NOMONSTERS, pl);
        if (tr.fraction >= 1.f || tr.allsolid || za::fabs(tr.plane.normal[2]) > 0.05f || tr.fraction * 512.f < 64.f)
        {
            continue;
        }
        const glm::vec3 n    = glm::normalize(glm::vec3{tr.plane.normal[0], tr.plane.normal[1], 0.f});
        const glm::vec3 hit  = vecOf(tr.endpos);
        bool            tall = true;
        float           h    = 8.f;
        // NOLINTNEXTLINE(bugprone-float-loop-counter): sampling by a tuned step: a last-sample drift is harmless
        for (; h <= p.length && tall; h += 32.f)
        {
            const glm::vec3 a = glm::vec3{hit.x, hit.y, feet + h} + n * 24.f;
            vec3_t          fa{a.x, a.y, a.z}, fb{a.x - n.x * 32.f, a.y - n.y * 32.f, a.z};
            const trace_t   w = SV_Move(fa, vec3_origin, vec3_origin, fb, MOVE_NOMONSTERS, pl);
            tall              = !w.startsolid && w.fraction < 1.f && za::fabs(w.fraction * 32.f - 24.f) < 1.f;
        }
        Con_DPrintf("ladder: wall %.0f units off at yaw %.0f: %s\n",
                    tr.fraction * 512.f,
                    yaw,
                    tall ? "tall enough" : va("not at %.0f up", h - 32.f));
        if (tall)
        {
            point  = hit;
            normal = n;
            return true;
        }
    }
    return false;
}

void testStart(edict_t* pl)
{
    Params p  = fromCvars();
    p.metal   = test.metal;
    p.spacing = test.vr ? testVrSpacing : 20.f; // (the play's pulls; flat: vrtutorial's)
    p.length  = 128.f;
    glm::vec3 point{0.f}, normal{0.f};
    if (!findWall(pl, p, point, normal))
    {
        test.tally.check(false, testName, "a wall to stand it against within 512 units");
        testEnd();
        return;
    }
    glm::vec3 foot{0.f};
    float     yaw  = 0.f;
    bool      wall = false;
    placeAt(point, normal, 0.f, foot, yaw, wall);
    test.tally.check(wall, testName, "placed against the wall");
    p.wall      = wall; // (as the toolgun's: its brackets to the wall)
    test.floorZ = foot.z;
    if (test.vr)
    {
        foot.z += testFirstTop - rungHeight(p, 1) - 0.5f * p.rung; // (its first rung's top at vrclimb's)
    }
    edict_t* e = make(foot, yaw, p);
    if (!e)
    {
        test.tally.check(false, testName, "the ladder made");
        testEnd();
        return;
    }
    test.ladder = NUM_FOR_EDICT(e);
    // The player before it, facing it.
    const glm::vec3 f     = forwardOf(yaw);
    const glm::vec3 stand = glm::vec3{foot.x, foot.y, test.floorZ - pl->v.mins[2] + 1.f} +
                            f * (standoff + (test.vr ? testVrReach : testFlatOut));
    for (int i = 0; i < 3; i++)
    {
        pl->v.origin[i] = pl->v.oldorigin[i] = stand[i];
        pl->v.velocity[i]                    = 0.f;
    }
    test.yaw        = yaw + 180.f;
    pl->v.angles[1] = test.yaw;
    pl->v.fixangle  = 1.f;
    SV_LinkEdict(pl, false);
    Con_Printf("%s: %s ladder %d at %.0f %.0f %.0f facing %.0f; player at %.0f %.0f %.0f\n",
               testName,
               p.metal ? "metal" : "wood",
               test.ladder,
               foot.x,
               foot.y,
               foot.z,
               yaw,
               stand.x,
               stand.y,
               stand.z);
    test.stage  = 2;
    test.frames = 0;
}

void testFrame()
{
    if (test.stage == 0)
    {
        return;
    }
    test.frames++;
    edict_t* pl = progs::loopbackPlayer(test.seat);
    if (!pl || !seatobs::signedOn(test.seat))
    {
        if (test.frames > testGiveUp)
        {
            test.tally.check(false, testName, "timed out waiting for the map");
            testEnd();
        }
        return;
    }
    if (!test.vr)
    {
        seatobs::aim(test.seat, test.yaw, 0.f);
    }
    switch (test.stage)
    {
        case 1:
            testStart(pl);
            return;
        case 2:
        {
            edict_t* e = test.ladder < qcvm->num_edicts ? EDICT_NUM(test.ladder) : nullptr;
            if (!e || e->free)
            {
                test.tally.check(false, testName, "the ladder still there");
                testEnd();
                return;
            }
            const Params p = paramsOf(e);
            if (test.frames < testSettle)
            {
                return;
            }
            const int want = brushesWanted(p);
            test.tally.check(brushCount(test.ladder) == want,
                             testName,
                             va("its brushes made once: %d (want %d: 2 rails, %d rungs, %d brackets)",
                                brushCount(test.ladder),
                                want,
                                rungCount(p),
                                p.wall ? brackets : 0));
            // (laddertex) Seen as the world, with its look's texture (id1's, loaded whatever the map), and no tubes.
            int seen = 0;
            brushIds(test.ladder);
            for (const int id : laddersState.ids)
            {
                const int en = brushes::entityOf(id);
                seen += en > 0 && progs::fieldFloatOr(EDICT_NUM(en), progs::fields().alpha, 0.f) == 1.f ? 1 : 0;
            }
            const bool textured = texturedLook(p.metal);
            test.tally.check(textured && seen == want && brushesLook(test.ladder, p.metal),
                             testName,
                             va("its brushes drawn with %s (%s: %s; %d of %d seen)",
                                textureName(p.metal),
                                sourceName(p.metal),
                                textured ? "loaded" : "NOT loaded",
                                seen,
                                want));
            test.tally.check(tubePoses().empty(), testName, va("no tubes drawn (%d)", static_cast<int>(tubePoses().size())));
            bool climbing   = false;
            test.flatBefore = climb::flatLadders(pl, climbing);
            test.maxFeet    = pl->v.origin[2] + pl->v.mins[2];
            Cbuf_AddText(test.vr ? va("vr_mock_play %s\n", Cmd_Quote(test.play)) : "+forward\n");
            test.stage  = 3;
            test.frames = 0;
            return;
        }
        default:
        {
            const float feet = pl->v.origin[2] + pl->v.mins[2];
            int         bits = 0;
            glm::vec3   at{}, out{};
            for (int h = 0; h < 2; ++h)
                if (climb::serverHold(pl, h, at, out))
                    bits |= 1 << h;
            bool      climbing = false;
            const int flat     = climb::flatLadders(pl, climbing);
            test.flatClimbed   = test.flatClimbed || (flat > test.flatBefore && climbing);
            if (bits)
            {
                test.handBits |= bits;
                test.maxFeet = za::max(test.maxFeet, feet);
            }
            if (test.frames % 72 == 0)
            {
                Con_DPrintf("%s: at %.1f %.1f, feet %.1f, hands %d, flat ladders %d (%s)\n",
                            testName,
                            pl->v.origin[0],
                            pl->v.origin[1],
                            feet,
                            bits,
                            flat,
                            climbing ? "climbing" : "not climbing");
            }
            const float rise  = test.vr ? testVrRise : testRise;
            const bool  risen = test.maxFeet >= test.floorZ + rise;
            if (risen && (test.vr ? test.handBits == 3 : test.flatClimbed))
            {
                test.tally.check(true);
                Con_Printf("%s: ok climbed %.0f units (%s; hands %d)\n",
                           testName,
                           test.maxFeet - test.floorZ,
                           test.vr ? "the mock's hands on its rungs" : "the flat ladder",
                           test.handBits);
                testEnd();
                return;
            }
            if (test.frames > testGiveUp)
            {
                test.tally.check(false,
                                 testName,
                                 va("timed out: climbed %.0f of %.0f (hands seen %d, flat ladder %d)",
                                    test.maxFeet - test.floorZ,
                                    rise,
                                    test.handBits,
                                    test.flatClimbed ? 1 : 0));
                testEnd();
            }
            return;
        }
    }
}

void laddersTest_f()
{
    if (!sv.active || !fieldsThere() || Cmd_Argc() < 3 || (!ZA_STRCMP(Cmd_Argv(1), "vr") && Cmd_Argc() < 4))
    {
        Con_Printf(
            "%s: FAIL usage: %s <flat|vr> <wood|metal> [<play> (vr: a climb_plays.py ladder play)] in a game with "
            "Quake VR's progs\n",
            testName,
            testName);
        testkit::verdict(testName, 0, 1);
        return;
    }
    test       = LaddersTest{};
    test.seat  = Cmd_LocalSeat();
    test.vr    = !ZA_STRCMP(Cmd_Argv(1), "vr");
    test.metal = !ZA_STRCMP(Cmd_Argv(2), "metal");
    if (test.vr)
    {
        q_strlcpy(test.play, Cmd_Argv(3), sizeof(test.play));
    }
    test.stage = 1;
}

// vr_ladder_spawn [wood|metal] [side]: a ladder of the spawn panel's settings against the wall found round the player
// (the test's search: ahead first), `side` units along the wall (for a pair side by side): a look for screenshots.
void spawn_f()
{
    edict_t* pl = sv.active ? progs::loopbackPlayer(Cmd_LocalSeat()) : nullptr;
    if (!pl || !fieldsThere())
    {
        Con_Printf("vr_ladder_spawn: in a game with Quake VR's progs\n");
        return;
    }
    const progs::ServerVm vm;
    Params                p = fromCvars();
    if (Cmd_Argc() > 1)
    {
        p.metal = !ZA_STRCMP(Cmd_Argv(1), "metal");
    }
    glm::vec3 point{0.f}, normal{0.f};
    if (!findWall(pl, p, point, normal))
    {
        Con_Printf("vr_ladder_spawn: no wall within 512 units tall enough for it\n");
        return;
    }
    const float side = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 0.f;
    glm::vec3   foot{0.f};
    float       yaw = 0.f;
    placeAt(point + glm::vec3{-normal.y, normal.x, 0.f} * side, normal, 0.f, foot, yaw, p.wall);
    edict_t* e = make(foot, yaw, p);
    Con_Printf("vr_ladder_spawn: %s ladder %d at %.0f %.0f %.0f facing %.0f\n",
               p.metal ? "metal" : "wood",
               e ? NUM_FOR_EDICT(e) : 0,
               foot.x,
               foot.y,
               foot.z,
               yaw);
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

Params paramsOf(edict_t* e)
{
    const progs::FieldOffsets& f = progs::fields();
    Params                     p;
    p.length  = progs::fieldFloatOr(e, f.rope_length, p.length);
    p.width   = progs::fieldFloatOr(e, f.rope_slack, p.width);
    p.spacing = progs::fieldFloatOr(e, f.rope_segments, p.spacing);
    p.rail    = progs::fieldFloatOr(e, f.rope_thickness, p.rail);
    p.rung    = progs::fieldFloatOr(e, f.rope_mass, p.rung);
    p.metal   = progs::fieldFloatOr(e, f.rope_style, 0.f) != 0.f;
    p.wall    = progs::fieldFloatOr(e, f.rope_pinned, 0.f) != 0.f;
    return clamped(p);
}

int brushesWanted(const Params& p)
{
    return 2 + rungCount(p) + (p.wall ? brackets : 0);
}

void placeAt(const glm::vec3& point, const glm::vec3& normal, float facingYaw, glm::vec3& foot, float& yaw, bool& wall)
{
    wall = normal != glm::vec3{0.f} && za::fabs(normal.z) < 0.7f;
    if (!wall)
    {
        foot = point;
        yaw  = facingYaw;
        return;
    }
    const glm::vec3 n = glm::normalize(glm::vec3{normal.x, normal.y, 0.f});
    yaw               = glm::degrees(za::atan2(n.y, n.x));
    // The floor under it (just out of the wall), at most 1024 down; none: the point itself.
    const glm::vec3 from = point + n * 1.f;
    vec3_t          a{from.x, from.y, from.z}, b{from.x, from.y, from.z - 1024.f};
    const trace_t   tr = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, nullptr);
    foot               = point;
    if (!tr.allsolid && tr.fraction < 1.f && tr.plane.normal[2] >= 0.7f)
    {
        foot.z = tr.endpos[2];
    }
}

edict_t* make(const glm::vec3& foot, float yaw, const Params& p)
{
    if (!sv.worldmodel || !fieldsThere()) // (not sv.active: the map's permanent ones are made in its load)
    {
        Con_Printf("ladder: not made (Quake VR's progs only)\n");
        return nullptr;
    }
    edict_t* e     = ED_Alloc();
    e->v.classname = PR_SetConstEngineString(className);
    VR_EdictIndex_Touch(e); // (the edict index: a classname set in C)
    e->v.solid    = SOLID_NOT;
    e->v.movetype = MOVETYPE_NONE;
    for (int i = 0; i < 3; i++)
    {
        e->v.origin[i] = foot[i];
        e->v.angles[i] = 0.f;
    }
    e->v.angles[1] = yaw;
    store(e, clamped(p));
    setBox(e, poseOf(e));
    return e;
}

void keysOf(edict_t* e, za::FunctionRef<void(const char* key, const char* value)> f)
{
    const Params p = paramsOf(e);
    f("length", va("%g", static_cast<double>(p.length)));
    f("width", va("%g", static_cast<double>(p.width)));
    f("spacing", va("%g", static_cast<double>(p.spacing)));
    f("rail", va("%g", static_cast<double>(p.rail)));
    f("rung", va("%g", static_cast<double>(p.rung)));
    f("material", p.metal ? "metal" : "wood");
    f("wall", p.wall ? "1" : "0");
}

edict_t* makeFromKeys(za::FunctionRef<const char*(const char* key)> get)
{
    const auto number = [&get](const char* key, float fallback)
    {
        const char* v = get(key);
        return v && v[0] ? static_cast<float>(atof(v)) : fallback;
    };
    Params p;
    p.length             = number("length", p.length);
    p.width              = number("width", p.width);
    p.spacing            = number("spacing", p.spacing);
    p.rail               = number("rail", p.rail);
    p.rung               = number("rung", p.rung);
    const char* material = get("material");
    p.metal              = material && !ZA_STRCMP(material, "metal");
    p.wall               = number("wall", 0.f) != 0.f;
    glm::vec3 foot{0.f}, angles{0.f};
    if (const char* o = get("origin"))
    {
        sscanf(o, "%f %f %f", &foot.x, &foot.y, &foot.z);
    }
    if (const char* a = get("angles"))
    {
        sscanf(a, "%f %f %f", &angles.x, &angles.y, &angles.z);
    }
    return make(foot, angles.y, p);
}

int ofBrushEntity(int num)
{
    const brushes::Brush* b = brushes::find(brushes::ofEntity(num));
    if (!b || b->group <= groupBase)
    {
        return 0;
    }
    const int ladder = b->group - groupBase;
    return ladder < qcvm->num_edicts && !EDICT_NUM(ladder)->free && isClass(PR_GetString(EDICT_NUM(ladder)->v.classname))
               ? ladder
               : 0;
}

int pick(const glm::vec3& from, const glm::vec3& dir, float range, float& distance)
{
    int best = 0;
    distance = range;
    for (const Built& b : laddersState.built)
    {
        if (b.num <= 0 || b.num >= qcvm->num_edicts || EDICT_NUM(b.num)->free)
        {
            continue;
        }
        const edict_t* e = EDICT_NUM(b.num);
        // (The slab method on its box, a unit grown.)
        float t0 = 0.f, t1 = distance;
        bool  hit = true;
        for (int i = 0; i < 3 && hit; i++)
        {
            const float lo = e->v.absmin[i] - 1.f, hi = e->v.absmax[i] + 1.f;
            if (za::fabs(dir[i]) < 1e-6f)
            {
                hit = from[i] >= lo && from[i] <= hi;
                continue;
            }
            float a = (lo - from[i]) / dir[i], c = (hi - from[i]) / dir[i];
            if (a > c)
            {
                const float s = a;
                a             = c;
                c             = s;
            }
            t0  = za::max(t0, a);
            t1  = za::min(t1, c);
            hit = t0 <= t1;
        }
        if (hit && t0 > 0.f && t0 < distance)
        {
            distance = t0;
            best     = b.num;
        }
    }
    return best;
}

int brushCount(int num)
{
    int n = 0;
    brushes::forEach([num, &n](const brushes::Brush& b) { n += b.group == groupBase + num ? 1 : 0; });
    return n;
}

void edictFreed(int num)
{
    if (!builtOf(num) && brushCount(num) == 0)
    {
        return;
    }
    za::vectorEraseIf(laddersState.built, [num](const Built& b) { return b.num == num; });
    removeBrushes(num);
}

namespace
{
// Only remote clients subscribe. Coalesce motion while a reliable packet is backed up.
// An idle map costs no network traffic. An empty page retires removed ladders.
struct Subscription
{
    int first = -1, end = 0;
};
seat::PerMapConnection<Subscription, seat::Replication::Replicated> subscribers{"ladder subscribers"};

void subscribe()
{
    if (cmd_source != src_client || !host_client || SV_IsLocalClient(host_client))
        return;
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot >= 0 && slot < svs.maxclients)
    {
        subscribers.get(slot) = {0, MAX_EDICTS};
        laddersState.pending  = true;
    }
}

void sendPoses(int first, int end)
{
    if (first == MAX_EDICTS && !laddersState.pending)
        return;
    const int count      = static_cast<int>(laddersState.drawn.size());
    laddersState.pending = false;
    for (int i = 0; i < svs.maxclients; ++i)
    {
        auto& sub = subscribers.get(i);
        if (sub.first < 0)
            continue;
        sub.first = za::min(sub.first, first);
        if (sub.first == MAX_EDICTS)
            continue;
        sub.end          = za::min(count, za::max(end, sub.end));
        const int n      = za::min(pagePoses, sub.end - sub.first);
        auto&     client = svs.clients[i];
        auto&     msg    = client.message;
        if (!client.active || !client.spawned || msg.cursize + 7 + n * poseBytes > za::min(16000, msg.maxsize))
        {
            laddersState.pending = true;
            continue;
        }
        MSG_WriteByte(&msg, protocol::svc_quakevr);
        MSG_WriteByte(&msg, protocol::QVR_SVC_LADDERS);
        MSG_WriteShort(&msg, count);
        MSG_WriteShort(&msg, sub.first);
        MSG_WriteByte(&msg, n);
        for (int k = 0; k < n; ++k)
        {
            const Pose& s = laddersState.drawn[sub.first++];
            for (float v : {s.foot.x, s.foot.y, s.foot.z, s.yaw, s.p.length, s.p.width, s.p.spacing, s.p.rail, s.p.rung})
                MSG_WriteFloat(&msg, v);
            MSG_WriteByte(&msg, (s.p.metal ? 1 : 0) | (s.p.wall ? 2 : 0));
        }
        if (sub.first == sub.end)
            sub = {MAX_EDICTS, 0};
        else
            laddersState.pending = true;
    }
}
} // namespace

void frame()
{
    tubePoses().clear();
    if (!sv.active || !sv.worldmodel || !fieldsThere())
    {
        laddersState.built.clear();
        laddersState.drawn.clear();
        return;
    }
    const progs::ServerVm vm;
    int                   count = 0, first = MAX_EDICTS, end = 0;
    auto&                 poses = laddersState.drawn;
    for (int i = edictindex::nextClassname(svs.maxclients, className); i; i = edictindex::nextClassname(i, className))
    {
        edict_t*   e     = EDICT_NUM(i);
        const Pose s     = poseOf(e);
        const bool added = count == static_cast<int>(poses.size());
        if (added || !samePose(poses[count], s))
        {
            first = za::min(first, count);
            end   = count + 1;
            if (added)
                poses.pushBack(s);
            else
                poses[count] = s;
        }
        ++count;
        keep(i, e, s);
        if (drawnAsTubes(i, s))
        {
            tubePoses().pushBack(s);
        }
    }
    if (count < static_cast<int>(poses.size()))
    {
        first = za::min(first, count);
        end   = count;
        poses.resize(count);
    }
    sendPoses(first, end);
    za::vectorEraseIf(laddersState.built,
                      [](const Built& b)
    {
        return b.num >= qcvm->num_edicts || EDICT_NUM(b.num)->free ||
               !isClass(PR_GetString(EDICT_NUM(b.num)->v.classname));
    });
    testFrame();
}

int drawnNear(const glm::vec3& at, float within)
{
    int n = 0;
    for (const Pose& s : laddersState.drawn)
    {
        n += glm::length(s.foot - at) <= within ? 1 : 0;
    }
    return n;
}


// vr_ladder_pvs_test (fixes1206; map e1m1): lying under the low overhang at 632 738 40 (his note's spot), the eye the
// server takes his PVS from (origin + view_ofs, 22 up) is inside the overhang's solid: the vr_ladder 90 units ahead
// (550 704 0) was not sent, culled. The test puts the player there (view_ofs as it is), checks the raw eye is in the
// solid and the ladder is in his PVS (SV_VisibleToClient: sv_main.c's SV_ClientPvsEye), and puts him back.
// Verdict "ladderpvs: N passed, M failed".
void ladderPvsTest_f()
{
    constexpr const char* name = "ladderpvs";
    testkit::Tally        t;
    edict_t*              p = sv.active ? progs::loopbackPlayer(Cmd_LocalSeat()) : nullptr;
    if (!t.check(p && !q_strcasecmp(sv.name, "e1m1"), name, "a game on e1m1 with a player"))
    {
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    edict_t*              ladder = nullptr;
    for (int n = 1; n < qcvm->num_edicts && !ladder; n++)
    {
        edict_t* e = EDICT_NUM(n);
        if (!e->free && entclass::is(e, entclass::Kind::VrLadder) &&
            glm::distance(glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]}, glm::vec3{550.f, 704.f, 0.f}) < 16.f)
        {
            ladder = e;
        }
    }
    t.check(ladder != nullptr, name, "the vr_ladder at 550 704 0 (permanent/id1/e1m1.ent)");
    const glm::vec3 was{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
    p->v.origin[0] = 632.f;
    p->v.origin[1] = 738.f;
    p->v.origin[2] = 40.f;
    SV_LinkEdict(p, false);
    vec3_t eye;
    VectorAdd(p->v.origin, p->v.view_ofs, eye);
    const bool inSolid = SV_PointContents(eye) == CONTENTS_SOLID;
    // (The ladder is drawn by its brush entities, its rails and rungs, each a model sent as any entity: those in its box.)
    int pieces = 0, seen = 0;
    for (int n = 1; n < qcvm->num_edicts; n++)
    {
        edict_t* e = EDICT_NUM(n);
        if (e->free || e == p || !e->v.modelindex || e->v.absmin[0] > 575.f || e->v.absmax[0] < 530.f ||
            e->v.absmin[1] > 730.f || e->v.absmax[1] < 680.f || e->v.absmin[2] > 96.f || e->v.absmax[2] < 0.f ||
            e->v.absmax[0] - e->v.absmin[0] > 80.f || e->v.absmax[1] - e->v.absmin[1] > 80.f)
        {
            continue;
        }
        pieces++;
        seen += SV_VisibleToClient(p, e, sv.worldmodel) ? 1 : 0;
    }
    Con_Printf("ladderpvs: eye %.0f %.0f %.0f (view_ofs %.0f) %s; the ladder's pieces in his PVS: %d of %d\n",
               eye[0],
               eye[1],
               eye[2],
               p->v.view_ofs[2],
               inSolid ? "in the overhang's solid" : "in the open",
               seen,
               pieces);
    t.check(inSolid, name, "origin + view_ofs is inside the overhang (the case)");
    t.check(pieces >= 3, name, "the ladder's brush pieces (rails, rungs)");
    t.check(seen == pieces, name, "the ladder's pieces are all in his PVS (sent, drawn)");
    for (int k = 0; k < 3; k++)
    {
        p->v.origin[k] = was[k];
    }
    SV_LinkEdict(p, false);
    t.verdict(name);
}

void registerCommands()
{
    Cmd_AddCommand(testName, laddersTest_f);
    Cmd_AddCommand("vr_ladder_pvs_test", ladderPvsTest_f);
    Cmd_AddCommand("vr_ladder_spawn", spawn_f);
    Cmd_AddCommand_ClientCommand("vr_ladder_replica", subscribe);
}

} // namespace qvr::ladders
