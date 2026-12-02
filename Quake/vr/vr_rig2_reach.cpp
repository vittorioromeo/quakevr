// vr_rig2_reach.cpp -- vr_rig2_reach: how close the authored rig's arm limits (vr_rig2.hpp) let a held weapon come to
// the chest (adikrelax, 2026-12-03: his "hard to pose weapons close to their chest" on AD's death guard and crossbow
// knight). Pure kinematics on the rig file's limits, the torso at rest: the clavicle, upper arm, forearm and hand of
// each arm posed within their limits (random poses, then refined a coordinate at a time), the grip taken as the hand
// bone's middle. A pistol: the right hand's grip; a two-handed weapon: the middle of both hands' grips, the hands
// 8..12 units apart (a gun's grip to its fore-end). Measured: how far in front of the chest's axis (the chest bone,
// pivot to end) it gets, at the upper chest (0.6..0.9 of the axis) and within 6 units of its middle (0: the arms let it
// into the torso, the body not the limits stops it there); and each wrist's least distance from its shoulder, the
// elbow most bent (the one rig limit the game's arms feel: vr_rig2_game.cpp armsOnRig). Options override the arms'
// limits (both sides) to try others: `elbow <max>` (the forearm's range), `forward <max>` (the upper arm's swing x),
// `in <min>` (its swing y, negative: across the body), `band <lo> <hi>` the heights. `vr_rig2_reach test`: both AD
// knights, their limits against the ones before adikrelax (125, 46, -15). Debug > Automation "AD Knights: Weapons to
// the Chest". (The search is a sampled one: a few tenths of a unit of noise between limits.)

#include "q_types.h"
#include "vr_testkit.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

#include <stdlib.h>

namespace qvr::rig2
{

namespace
{

constexpr int   armBones   = 4;     // clavicle, upper arm, forearm, hand
constexpr float lateralMax = 6.f;   // the grip within this of the chest's middle (units, sideways)
constexpr float spacingMin = 8.f;   // a two-handed weapon's hands apart (its grip to its fore-end)
constexpr float spacingMax = 12.f;  //
constexpr float penalty    = 4.f;   // the refinement's cost per unit outside a bound
constexpr int   samples    = 20000; // random poses per arm
constexpr int   seeds1H    = 24;    // the best random poses refined (a pistol)
constexpr int   keep2H     = 240;   // each arm's poses paired (a two-handed weapon) ...
constexpr int   seeds2H    = 16;    // ... and the best pairs refined
constexpr float notReached = 1e9f;
constexpr float oldElbow   = 125.f; // the AD knights' arm limits before adikrelax
constexpr float oldForward = 46.f;
constexpr float oldIn      = -15.f;
// the reach test's bound: a two-handed weapon's middle this close in front of the axis (adikrelax's limits: the death
// guard 1.5, the crossbow knight 0; the old ones: 3.8 and 0)
constexpr float testWithin2H = 2.5f;

constexpr const char* sideNames[2][armBones] = {{"clavicle_r", "upperarm_r", "forearm_r", "hand_r"},
                                                {"clavicle_l", "upperarm_l", "forearm_l", "hand_l"}};

// (lo, hi: the heights along the chest's axis, 0 its pivot, 1 its end, the grip is measured at: the upper chest, where
// a weapon held to the chest sits; lower, at the belly, every pose reaches the axis itself. `band <lo> <hi>` sets it.)
struct Limits
{
    float elbow{-1.f}, forward{-1.f}, in{1.f}; // (unset: the rig's own; `in` set when <= 0)
    float lo{0.6f}, hi{0.9f};
};

struct Chest
{
    glm::vec3 pivot{0.f}, up{0.f, 0.f, 1.f}, fwd{1.f, 0.f, 0.f}, side{0.f, 1.f, 0.f};
    float     len{1.f}, lo{0.6f}, hi{0.9f};
};

struct Reading
{
    float fwd{notReached}, lateral{0.f}, height{0.f}, spacing{0.f};
    float outside{0.f}; // (how far its height is outside the band)
    bool  ok{false};
};

struct Reach
{
    Reading pistol, twoHand;
    float   fold[2]{}; // each wrist's least distance from its shoulder (the elbow most bent: the in-game limit)
    Pose    pistolPose, twoPose; // (the poses found)
    float   elbow{0.f}, forward{0.f}, in{0.f};
};

struct Arm
{
    int bone[armBones]{-1, -1, -1, -1};
};

// The grip's place against the chest: how far in front of its axis, sideways, how high along it (0 pivot, 1 end).
[[nodiscard]] Reading place(const Chest& c, const glm::vec3& p)
{
    Reading         r;
    const glm::vec3 d = p - c.pivot;
    r.height          = glm::dot(d, c.up) / c.len;
    const glm::vec3 q = d - c.up * glm::dot(d, c.up);
    r.fwd             = glm::dot(q, c.fwd);
    r.lateral         = glm::dot(q, c.side);
    r.outside         = za::max(c.lo - r.height, 0.f) + za::max(r.height - c.hi, 0.f);
    r.ok              = r.fwd >= 0.f && za::abs(r.lateral) <= lateralMax && r.outside <= 0.f;
    return r;
}

// The refinement's cost: the distance in front, plus each bound's overstep.
[[nodiscard]] float cost(const Reading& r)
{
    return za::max(r.fwd, 0.f) +
           penalty * (za::max(-r.fwd, 0.f) + za::max(za::abs(r.lateral) - lateralMax, 0.f) + r.outside * 9.f);
}

[[nodiscard]] float spacingCost(float s)
{
    return penalty * (za::max(spacingMin - s, 0.f) + za::max(s - spacingMax, 0.f));
}

[[nodiscard]] bool spacingOk(float s)
{
    return s >= spacingMin && s <= spacingMax;
}

struct Solver
{
    const Rig*     rig{nullptr};
    Chest          chest;
    Arm            arm[2];
    rigpose::Rigid F[maxBones];
    glm::vec3      gripLocal[2]{};
    za::U32        seed{0x9e3779b9u};
    Pose           bestPistol, bestTwo; // (the poses of the readings returned)

    [[nodiscard]] glm::vec3 grip(const Pose& p, int s)
    {
        forward(*rig, p, F);
        return rigpose::apply(F[arm[s].bone[armBones - 1]], gripLocal[s]);
    }

    [[nodiscard]] float poseCost(const Pose& p, bool two)
    {
        if (!two)
        {
            return cost(place(chest, grip(p, 0)));
        }
        forward(*rig, p, F);
        const glm::vec3 r = rigpose::apply(F[arm[0].bone[armBones - 1]], gripLocal[0]);
        const glm::vec3 l = rigpose::apply(F[arm[1].bone[armBones - 1]], gripLocal[1]);
        return cost(place(chest, (r + l) * 0.5f)) + spacingCost(glm::length(r - l));
    }

    // A coordinate at a time, both ways, smaller steps once none helps; within the limits throughout.
    void refine(Pose& p, bool two)
    {
        float best = poseCost(p, two);
        for (float step = 8.f; step >= 0.25f; step *= 0.5f)
        {
            for (int sweep = 0; sweep < 40; sweep++)
            {
                bool better = false;
                for (int s = 0; s < (two ? 2 : 1); s++)
                {
                    for (int k = 0; k < armBones; k++)
                    {
                        const int b     = arm[s].bone[k];
                        const int ncoor = rig->bones[b].joint == Joint::Hinge ? 1 : 3;
                        for (int i = 0; i < ncoor; i++)
                        {
                            for (int dir = -1; dir <= 1; dir += 2)
                            {
                                const glm::vec3 was = p.a[b];
                                glm::vec3       a   = was;
                                a[i] += static_cast<float>(dir) * step;
                                p.a[b]        = clampAngles(*rig, b, a);
                                const float c = poseCost(p, two);
                                if (c < best - 1e-4f)
                                {
                                    best   = c;
                                    better = true;
                                }
                                else
                                {
                                    p.a[b] = was;
                                }
                            }
                        }
                    }
                }
                if (!better)
                {
                    break;
                }
            }
        }
    }

    // One arm's angles from a random pose, the rest of `p` kept.
    void randomArm(Pose& p, int s)
    {
        const Pose r = randomPose(*rig, seed);
        for (int k = 0; k < armBones; k++)
        {
            p.a[arm[s].bone[k]] = r.a[arm[s].bone[k]];
        }
    }

    [[nodiscard]] Reading pistol()
    {
        const Pose rest = restPose(*rig);
        Pose       best[seeds1H];
        float      bestC[seeds1H];
        for (int i = 0; i < seeds1H; i++)
        {
            best[i]  = rest;
            bestC[i] = notReached;
        }
        for (int i = 0; i < samples; i++)
        {
            Pose p = rest;
            randomArm(p, 0);
            const float c = poseCost(p, false);
            int         w = 0;
            for (int j = 1; j < seeds1H; j++)
            {
                w = bestC[j] > bestC[w] ? j : w;
            }
            if (c < bestC[w])
            {
                best[w]  = p;
                bestC[w] = c;
            }
        }
        Reading out;
        for (int i = 0; i < seeds1H; i++)
        {
            refine(best[i], false);
            const Reading r = place(chest, grip(best[i], 0));
            if (r.ok && r.fwd < out.fwd)
            {
                out        = r;
                bestPistol = best[i];
            }
        }
        return out;
    }

    [[nodiscard]] Reading twoHand()
    {
        const Pose rest = restPose(*rig);
        // each arm's poses nearest the chest (its own grip, sideways loosely), then paired
        za::U32 kept = 0;
        Pose    side[2][keep2H];
        float   sideC[2][keep2H];
        for (int s = 0; s < 2; s++)
        {
            for (int i = 0; i < keep2H; i++)
            {
                side[s][i]  = rest;
                sideC[s][i] = notReached;
            }
            for (int i = 0; i < samples; i++)
            {
                Pose p = rest;
                randomArm(p, s);
                Reading r = place(chest, grip(p, s));
                r.lateral = za::max(za::abs(r.lateral) - spacingMax, 0.f); // (one hand off the middle by up to the spacing)
                const float c = cost(r);
                int         w = 0;
                for (int j = 1; j < keep2H; j++)
                {
                    w = sideC[s][j] > sideC[s][w] ? j : w;
                }
                if (c < sideC[s][w])
                {
                    side[s][w]  = p;
                    sideC[s][w] = c;
                    kept++;
                }
            }
        }
        glm::vec3 g[2][keep2H];
        for (int s = 0; s < 2; s++)
        {
            for (int i = 0; i < keep2H; i++)
            {
                g[s][i] = grip(side[s][i], s);
            }
        }
        int   pi[seeds2H], pj[seeds2H];
        float pc[seeds2H];
        for (int k = 0; k < seeds2H; k++)
        {
            pi[k] = pj[k] = 0;
            pc[k]         = notReached;
        }
        for (int i = 0; i < keep2H; i++)
        {
            for (int j = 0; j < keep2H; j++)
            {
                const float c = cost(place(chest, (g[0][i] + g[1][j]) * 0.5f)) +
                                spacingCost(glm::length(g[0][i] - g[1][j]));
                int         w = 0;
                for (int k = 1; k < seeds2H; k++)
                {
                    w = pc[k] > pc[w] ? k : w;
                }
                if (c < pc[w])
                {
                    pi[w] = i;
                    pj[w] = j;
                    pc[w] = c;
                }
            }
        }
        Reading out;
        for (int k = 0; k < seeds2H && kept > 0; k++)
        {
            Pose p = rest;
            for (int b = 0; b < armBones; b++)
            {
                p.a[arm[0].bone[b]] = side[0][pi[k]].a[arm[0].bone[b]];
                p.a[arm[1].bone[b]] = side[1][pj[k]].a[arm[1].bone[b]];
            }
            refine(p, true);
            const glm::vec3 r = grip(p, 0), l = grip(p, 1);
            Reading         m = place(chest, (r + l) * 0.5f);
            m.spacing         = glm::length(r - l);
            m.ok              = m.ok && spacingOk(m.spacing);
            if (m.ok && m.fwd < out.fwd)
            {
                out     = m;
                bestTwo = p;
            }
        }
        return out;
    }
};

// The rig's arms with `lim` laid over both sides' limits.
void overrideLimits(Rig& rig, const Limits& lim)
{
    for (int s = 0; s < 2; s++)
    {
        const int up = boneByName(rig, sideNames[s][1]), fore = boneByName(rig, sideNames[s][2]);
        if (up >= 0 && lim.forward > 0.f)
        {
            rig.bones[up].swingX.y = lim.forward;
        }
        if (up >= 0 && lim.in <= 0.f)
        {
            rig.bones[up].swingY.x = lim.in;
        }
        if (fore >= 0 && lim.elbow > 0.f)
        {
            rig.bones[fore].range.y = lim.elbow;
        }
    }
}

// The reach of `rig`, `lim` over its arms: false no chest or no arms.
[[nodiscard]] bool measureRig(Rig& rig, const Limits& lim, Reach& out)
{
    overrideLimits(rig, lim);
    Solver sv;
    sv.rig       = &rig;
    const int ch = boneByName(rig, "chest");
    if (ch < 0)
    {
        return false;
    }
    for (int s = 0; s < 2; s++)
    {
        for (int k = 0; k < armBones; k++)
        {
            sv.arm[s].bone[k] = boneByName(rig, sideNames[s][k]);
            if (sv.arm[s].bone[k] < 0)
            {
                return false;
            }
        }
        const Bone& h   = rig.bones[sv.arm[s].bone[armBones - 1]];
        sv.gripLocal[s] = (h.pivot + h.end) * 0.5f;
    }
    const Bone& c  = rig.bones[ch];
    sv.chest.lo    = lim.lo;
    sv.chest.hi    = lim.hi;
    sv.chest.pivot = c.pivot;
    sv.chest.len   = za::max(glm::length(c.end - c.pivot), 1e-3f);
    sv.chest.up    = (c.end - c.pivot) / sv.chest.len;
    sv.chest.fwd   = glm::normalize(glm::vec3{1.f, 0.f, 0.f} - sv.chest.up * sv.chest.up.x);
    sv.chest.side  = glm::cross(sv.chest.up, sv.chest.fwd);
    sv.bestPistol = sv.bestTwo = restPose(rig);
    out.pistol                 = sv.pistol();
    out.twoHand                = sv.twoHand();
    out.pistolPose             = sv.bestPistol;
    out.twoPose                = sv.bestTwo;
    for (int s = 0; s < 2; s++)
    {
        // the elbow at its most bent (its hinge bends in one plane: the wrist nearest the shoulder there)
        Pose      p    = restPose(rig);
        const int fore = sv.arm[s].bone[2];
        p.a[fore].x    = rig.bones[fore].range.y;
        forward(rig, p, sv.F);
        const int up = sv.arm[s].bone[1], hand = sv.arm[s].bone[3];
        out.fold[s] = glm::length(
            rigpose::apply(sv.F[hand], rig.bones[hand].pivot) - rigpose::apply(sv.F[up], rig.bones[up].pivot));
    }
    const int up = sv.arm[0].bone[1];
    out.elbow    = rig.bones[sv.arm[0].bone[2]].range.y;
    out.forward  = rig.bones[up].swingX.y;
    out.in       = rig.bones[up].swingY.x;
    return true;
}

// The same of `model`'s rig (its file).
[[nodiscard]] bool measure(const char* model, const Limits& lim, Reach& out)
{
    Rig rig;
    return peek(model, rig) && measureRig(rig, lim, out);
}

void print(const char* model, const Reach& r)
{
    Con_Printf(
        "rig2 reach: %s (elbow %g, forward %g, in %g): pistol %s%.2f units in front of the chest's axis "
        "(sideways %.1f, height %.2f); two-handed %s%.2f (hands %.1f apart, sideways %.1f, height %.2f); "
        "wrists from their shoulders at least %.2f (right), %.2f (left)\n",
        model,
        r.elbow,
        r.forward,
        r.in,
        r.pistol.ok ? "" : "not reached ",
        r.pistol.ok ? r.pistol.fwd : 0.f,
        r.pistol.lateral,
        r.pistol.height,
        r.twoHand.ok ? "" : "not reached ",
        r.twoHand.ok ? r.twoHand.fwd : 0.f,
        r.twoHand.spacing,
        r.twoHand.lateral,
        r.twoHand.height,
        r.fold[0],
        r.fold[1]);
}

constexpr const char* adKnights[2] = {"progs/vrdguard.mdl", "progs/vrdcrossbow.mdl"};

void reachTest()
{
    testkit::Tally t;
    Limits         old;
    old.elbow   = oldElbow;
    old.forward = oldForward;
    old.in      = oldIn;
    for (const char* model : adKnights)
    {
        Reach      now, before;
        const bool read = measure(model, Limits{}, now) && measure(model, old, before);
        t.check(read, "rig2reach", va("%s: its rig read, with its arms", model));
        if (!read)
        {
            continue;
        }
        print(model, before);
        print(model, now);
        t.check(now.twoHand.ok && now.twoHand.fwd <= testWithin2H,
                "rig2reach",
                va("%s: a two-handed weapon within %g units in front of the chest (%.2f)",
                   model,
                   testWithin2H,
                   now.twoHand.fwd));
        t.check(now.twoHand.ok && before.twoHand.ok && now.twoHand.fwd <= before.twoHand.fwd + 0.05f,
                "rig2reach",
                va("%s: a two-handed weapon comes in at least as close as before adikrelax (%.2f, was %.2f)",
                   model,
                   now.twoHand.fwd,
                   before.twoHand.fwd));
        for (int s = 0; s < 2; s++)
        {
            t.check(now.fold[s] < before.fold[s] - 1.f,
                    "rig2reach",
                    va("%s: the %s wrist comes over a unit nearer its shoulder (%.2f, was %.2f)",
                       model,
                       s ? "left" : "right",
                       now.fold[s],
                       before.fold[s]));
        }
        t.check(now.pistol.ok && before.pistol.ok && now.pistol.fwd <= before.pistol.fwd + 0.05f,
                "rig2reach",
                va("%s: a pistol comes in at least as close as before (%.2f, was %.2f)",
                   model,
                   now.pistol.fwd,
                   before.pistol.fwd));
        Con_Printf("rig2reach: %s: pistol %.2f -> %.2f, two-handed %.2f -> %.2f units in front of the chest's axis\n",
                   model,
                   before.pistol.fwd,
                   now.pistol.fwd,
                   before.twoHand.fwd,
                   now.twoHand.fwd);
    }
    t.verdict("rig2reach");
}

void reach_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_rig2_reach <model> [elbow <max>] [forward <max>] [in <min>] [band <lo> <hi>] | test\n");
        return;
    }
    if (!ZA_STRCMP(Cmd_Argv(1), "test"))
    {
        reachTest();
        return;
    }
    Limits lim;
    for (int i = 2; i + 1 < Cmd_Argc(); i += 2)
    {
        const float v = static_cast<float>(atof(Cmd_Argv(i + 1)));
        if (!ZA_STRCMP(Cmd_Argv(i), "elbow"))
        {
            lim.elbow = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(i), "forward"))
        {
            lim.forward = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(i), "in"))
        {
            lim.in = za::min(v, 0.f);
        }
        else if (!ZA_STRCMP(Cmd_Argv(i), "band") && i + 2 < Cmd_Argc())
        {
            lim.lo = v;
            lim.hi = static_cast<float>(atof(Cmd_Argv(i + 2)));
            i++;
        }
    }
    Reach r;
    if (!measure(Cmd_Argv(1), lim, r))
    {
        Con_Printf("rig2 reach: %s: no authored rig with a chest and both arms\n", Cmd_Argv(1));
        return;
    }
    print(Cmd_Argv(1), r);
}

} // namespace

bool reachPose(const Rig& rig, bool twoHand, Pose& out)
{
    Rig   copy = rig;
    Reach r;
    if (!measureRig(copy, Limits{}, r) || !(twoHand ? r.twoHand.ok : r.pistol.ok))
    {
        return false;
    }
    out = twoHand ? r.twoPose : r.pistolPose;
    return true;
}

void reachInit()
{
    Cmd_AddCommand("vr_rig2_reach", reach_f);
}

} // namespace qvr::rig2
