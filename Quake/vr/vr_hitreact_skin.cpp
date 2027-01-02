// vr_hitreact_skin.cpp -- relinkSkinned: an armed monster's arms posed by its weapons (vr_agarms) and those weapons
// drawn on its hands. Moved out of vr_hitreact.cpp (see vr_hitreact.hpp); what they share is vr_hitreact_internal.hpp.

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "protocol.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/String/String.hpp"
#include "vr_agarms.hpp"
#include "vr_agbody.hpp"
#include "vr_aggrip.hpp"
#include "vr_aglegs.hpp"
#include "vr_geom.hpp"
#include "vr_grip_mode.hpp"
#include "vr_model_space.hpp"
#include "vr_hitreact.hpp"
#include "vr_mem.hpp"
#include "vr_meleeaudit.hpp" // (the arms' motion log: what was drawn, read only)
#include "vr_poselive.hpp"
#include "vr_posestudio.hpp"
#include "vr_ragdoll.hpp"
#include "vr_agfeet.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"
#include "vr_rigseq.hpp"
#include "vr_rigstudio.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_hitreact_internal.hpp"
#include "glm/fwd.hpp"
#include "vr_weaponstudio.hpp" // (its hold preview: the arms solve's notes, read-only)
#include "vr_held.hpp"         // (the dazzle shield's head clearance: a weapon model's triangles)
#include "vr_tracy.h"
#include "vr_seat.hpp" // (the seat that posed a shared arm pose)
#include "cvars/vr_cvars_agrunt.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace hitreact_detail
{

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The dazzle shield's weapons out of its drawn head, on each client (archive/ROUND26.md "dazzle5";
// vr_agrunt_dazzle_clear). The server's agShieldClear only guesses where a weapon is drawn (its line from the targets,
// before the client's reach clamp and grip offsets): two-weapon shields and the wide melee weapons still came 1-10
// units into the head. Here, after the arms are solved: each held weapon's drawn surface (its model's triangles,
// sampled every clearSpacing) against the drawn head (its middle, a sphere clearHeadShare of the shielding arm's drawn
// length: the Dazzle Studio sweep's), less what its hand holds round its grip. A weapon in it: the least turn of its
// hand at the wrist that clears it (the shielding hand's alone: its forearm stays; the gun hand slides
// its forearm away to preserve aim), eased in over a few frames, laid on the hand's target before the next solve.
// Measured on the weapon as it is drawn less the correction (the same whatever the correction is), so the correction
// settles, and lets go when the shield drops (the server's off-hand block's 64: ArmPoseMsg::shield).
constexpr float clearHeadShare = 0.18f; // the head's radius: the shielding arm's drawn length (shoulder, elbow, grip) times this
constexpr float clearHandShare = 0.12f; // the weapon's length its hand holds either side of its grip (left out), as share
constexpr float clearMargin = 0.03f;    // kept this much further (share of the arm: the grunt's 0.6 units)
constexpr float clearShieldMost = 90.f; // the shielding hand (two weapons): degrees at its wrist, its forearm never moved
constexpr float clearStep    = 10.f;    // degrees: the turn pushed on at most this much a step
constexpr float clearEase    = 0.06f;   // seconds: the correction eased to the one wanted
constexpr float clearSpacing = 0.75f;   // units between a weapon's surface samples
constexpr int   clearSlots   = 32;      // shielding humanoids corrected at once
constexpr int   clearStale   = 36;      // host frames without a measure: a slot's correction forgotten

struct ClearSide
{
    glm::quat rot{1.f, 0.f, 0.f, 0.f}; // the hand's turn about its wrist (model space)
    glm::vec3 slide{0.f};              // ... then its slide (the gun hand's; model space)
    glm::vec3 wristIn{0.f};            // its wrist in its hand's grip frame (agarms::Placed::wristAt)
    bool      haveWrist{false};
    float     clear{0.f},
        raw{0.f};     // its weapon's drawn surface from the head (less its radius; units), and less the correction
    int measured{-1}; // host frame they were measured in
};

struct ClearEnt
{
    int       ent{0};
    double    time{0.0};
    int       frame{-1};
    ClearSide side[2];
};

struct HeadClear
{
    ClearEnt ents[clearSlots];
};
HeadClear headClear; // seat-shared: per drawn entity, its arms solved once a frame for every seat (the main thread)

void headClearForget()
{
    headClear = HeadClear{};
}
mem::Reset headClearReset{"dazzle head clearance", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &headClearForget}; // seat-shared: a registration

// A weapon model's surface sampled (its entity's axes, units; held::modelTriangles: as drawn), made once a model.
struct ClearSamples
{
    const qmodel_t*       model{nullptr};
    za::String            name;
    bool                  ok{false};
    za::Vector<glm::vec3> pts;
};
[[nodiscard]] za::SizeT heldBytes(const ClearSamples& s) // (vr_mem.hpp)
{
    return mem::memberBytes(s);
}
struct ClearCache
{
    za::Vector<ClearSamples> models;
};
mem::Cache<ClearCache> clearCache{"dazzle head clearance samples",
                                  mem::GameDirChange | mem::ModelSlots | mem::ModelReload}; // seat-shared: per model

struct ClearScratch
{
    za::Vector<glm::vec3>                 tris;  // (samplesOf: the model's triangles)
    ankerl::unordered_dense::set<za::U64> cells; // (samplesOf: the samples' cells, one sample a cell)
    za::Vector<glm::vec3> at; // (clearWant: the weapon's samples past its hand, model space, less the correction)
};
mem::Scratch<ClearScratch> clearScratch{"dazzle head clearance"}; // seat-shared: scratch (the main thread)

[[nodiscard]] const ClearSamples* samplesOf(const qmodel_t* model)
{
    if (!model)
    {
        return nullptr;
    }
    for (const ClearSamples& s : clearCache.models)
    {
        if (s.model == model && s.name == model->name)
        {
            return s.ok ? &s : nullptr;
        }
    }
    ClearSamples& s              = clearCache.models.emplaceBack();
    s.model                      = model;
    s.name                       = model->name;
    za::Vector<glm::vec3>& tris  = clearScratch.tris;
    auto&                  cells = clearScratch.cells;
    cells.clear();
    s.ok           = held::modelTriangles(model, false, tris);
    const auto add = [&](const glm::vec3& p)
    {
        // (one sample a cell of half the spacing: the triangles' shared edges and slivers sampled once)
        const float h = clearSpacing * 0.5f;
        const auto  c = [h](float v)
        { return static_cast<za::U64>(static_cast<za::I64>(za::floor(v / h)) + 0x100000) & 0x1fffff; };
        if (cells.insert(c(p.x) | (c(p.y) << 21) | (c(p.z) << 42)).second)
        {
            s.pts.pushBack(p);
        }
    };
    for (za::SizeT i = 0; s.ok && i + 2 < tris.size(); i += 3)
    {
        // (from the corner opposite its longest edge: a long sliver sampled along its length, not across it too)
        glm::vec3       v[3] = {tris[i], tris[i + 1], tris[i + 2]};
        const float     l[3] = {glm::distance(v[1], v[2]), glm::distance(v[2], v[0]), glm::distance(v[0], v[1])};
        const int       o    = l[0] >= l[1] && l[0] >= l[2] ? 0 : l[1] >= l[2] ? 1 : 2;
        const glm::vec3 a = v[o], ab = v[(o + 1) % 3] - a, ac = v[(o + 2) % 3] - a;
        const int       nb = za::clamp(static_cast<int>(za::ceil(glm::length(ab) / clearSpacing)), 1, 64);
        const int       nc = za::clamp(static_cast<int>(za::ceil(glm::length(ac) / clearSpacing)), 1, 64);
        for (int b = 0; b <= nb; b++)
        {
            for (int c = 0; c <= nc; c++)
            {
                const float u = static_cast<float>(b) / static_cast<float>(nb),
                            w = static_cast<float>(c) / static_cast<float>(nc);
                if (u + w <= 1.0001f)
                {
                    add(a + ab * u + ac * w);
                }
            }
        }
    }
    s.ok = s.ok && !s.pts.empty();
    return s.ok ? &s : nullptr;
}

[[nodiscard]] ClearEnt* clearFind(int ent)
{
    for (ClearEnt& c : headClear.ents)
    {
        if (c.ent == ent && ent > 0)
        {
            if (host_framecount - c.frame > clearStale)
            {
                c       = ClearEnt{}; // (not drawn a while: its correction forgotten)
                c.ent   = ent;
                c.time  = cl.time;
                c.frame = host_framecount;
            }
            return &c;
        }
    }
    return nullptr;
}

[[nodiscard]] ClearEnt* clearSlot(int ent)
{
    if (ClearEnt* c = clearFind(ent))
    {
        return c;
    }
    ClearEnt* old = nullptr;
    for (ClearEnt& c : headClear.ents)
    {
        if (c.ent == 0)
        {
            old = &c;
            break;
        }
        old = !old || c.frame < old->frame ? &c : old;
    }
    *old       = ClearEnt{};
    old->ent   = ent;
    old->time  = cl.time;
    old->frame = host_framecount;
    return old;
}

// How far into the head (`keep` less the distance from its middle; at most 0: clear) the deepest of `pts` comes, turned
// by `r` about `pivot` and slid by `slide`; `deep`: that point, moved.
[[nodiscard]] float clearDepth(
    const za::Vector<glm::vec3>& pts,
    const glm::quat&             r,
    const glm::vec3&             pivot,
    const glm::vec3&             slide,
    const glm::vec3&             head,
    float                        keep,
    glm::vec3*                   deep)
{
    float least = 1e30f;
    for (const glm::vec3& p : pts)
    {
        const glm::vec3 q  = pivot + r * (p - pivot) + slide;
        const glm::vec3 d  = q - head;
        const float     d2 = glm::dot(d, d);
        if (d2 < least)
        {
            least = d2;
            if (deep)
            {
                *deep = q;
            }
        }
    }
    return keep - za::sqrt(least);
}

// The correction wanted for hand `side`'s weapon (entity `num`) as placed (its clearances measured too): `wantR`,
// `wantS` as ClearSide's. `arm`: the shielding arm's drawn length.
void clearWant(ClearSide&             cs,
               int                    side,
               int                    num,
               const entity_t*        e,
               const agarms::Targets& t,
               const agarms::Placed&  placed,
               const glm::vec3&       head,
               float                  arm,
               glm::quat&             wantR,
               glm::vec3&             wantS)
{
    const entity_t&     p   = cl_entities[num];
    const ClearSamples* smp = samplesOf(p.model);
    if (!smp)
    {
        return;
    }
    // (model space: the weapon's own scale against its holder's)
    const float            sc    = za::max(ENTSCALE_DECODE(p.scale), 0.01f) / za::max(ENTSCALE_DECODE(e->scale), 0.01f);
    const rigpose::Rigid&  wd    = placed.weapon[side];
    const glm::vec3        pd    = placed.wristAt[side];
    const glm::quat        ri    = glm::inverse(cs.rot);
    const glm::vec3        pivot = pd - cs.slide; // (the wrist less the correction)
    const rigpose::Rigid   wu{ri * wd.rot, pivot + ri * (wd.pos - pd)};
    const float            gx = inverseRigid(t.offset[side]).pos.x; // (its grip along its forward, the weapon's frame)
    const float            handLen = clearHandShare * arm;
    za::Vector<glm::vec3>& at      = clearScratch.at;
    at.clear();
    for (const glm::vec3& v : smp->pts)
    {
        const glm::vec3 vs = v * sc;
        if (za::abs(vs.x - gx) >= handLen)
        {
            at.pushBack(rigpose::apply(wu, vs));
        }
    }
    if (at.empty())
    {
        return;
    }
    const float     radius = clearHeadShare * arm, keep = radius + clearMargin * arm;
    const glm::quat none{1.f, 0.f, 0.f, 0.f};
    glm::vec3       deep{0.f};
    const float     d0 = clearDepth(at, none, pivot, glm::vec3{0.f}, head, keep, &deep);
    cs.raw             = keep - d0 - radius;
    cs.clear           = keep - clearDepth(at, cs.rot, pivot, cs.slide, head, keep, nullptr) - radius;
    cs.measured        = host_framecount;
    if (vr_agrunt_dazzle_clear.value == 0.f || d0 <= 0.f)
    {
        return;
    }
    // (from the correction it has: let go as far as it stays clear, then pushed on, each step about the axis that takes
    // the deepest point straight away from the head's middle, as far as that point is in. Continuous from frame to frame:
    // a search from nothing each frame flipped between two ways round when two parts of a weapon were the deepest by turns)
    const float most     = side == 1 ? glm::radians(clearShieldMost) : 0.f;
    const float stepMost = glm::radians(clearStep);
    const auto  angleOf  = [](const glm::quat& q) { return 2.f * za::acos(za::min(1.f, za::abs(q.w))); };
    glm::quat   r        = cs.rot;
    for (int i = 0; i < 8; i++)
    {
        const glm::quat less = glm::normalize(glm::slerp(r, none, 0.25f));
        if (clearDepth(at, less, pivot, glm::vec3{0.f}, head, keep, nullptr) > 0.f)
        {
            break;
        }
        r = less;
    }
    for (int i = 0; i < 24; i++)
    {
        const float d = clearDepth(at, r, pivot, glm::vec3{0.f}, head, keep, &deep);
        if (d <= 0.f)
        {
            break;
        }
        glm::vec3 k = glm::cross(head - pivot, deep - pivot);
        if (glm::length(k) < 1e-4f)
        {
            k = glm::cross(head - pivot, glm::vec3{0.f, 0.f, 1.f});
        }
        if (glm::length(k) < 1e-4f)
        {
            break;
        }
        k                     = glm::normalize(k);
        const glm::vec3 lever = deep - pivot;
        const float     reach = za::max(0.5f, glm::length(lever - k * glm::dot(lever, k)));
        r                     = glm::normalize(glm::angleAxis(za::min(stepMost, (d + 0.05f * arm) / reach), k) * r);
        const float turned    = angleOf(r);
        if (turned > most)
        {
            r = glm::normalize(glm::slerp(none, r, most / turned)); // (its wrist's most)
            break;
        }
    }
    wantR = r;
    if (side == 1)
    {
        return; // (the shielding hand: as far as its wrist goes, its forearm stays before its eyes)
    }
    // (the gun hand: the rest by sliding its hand away, its forearm with it)
    glm::vec3 s{0.f};
    for (int i = 0; i < 4; i++)
    {
        const float d = clearDepth(at, wantR, pivot, s, head, keep, &deep);
        if (d <= 0.f)
        {
            break;
        }
        const glm::vec3 n = deep - head;
        s += (glm::length(n) > 1e-4f ? glm::normalize(n) : glm::vec3{0.f, -1.f, 0.f}) * (d + 0.02f * arm);
    }
    wantS = s;
}

// The natural arm solve (rigauto1): a two-handed hold's chest share. Its grips beyond the arms' comfortable reach
// (chestComfort of each arm, shoulder to wrist) turn the chest a few degrees toward them (yaw about its up, pitch about
// its side, through its joint; at most vr_agarms_chest_most, its pitch chestPitch of it): the turn that leaves least
// beyond reach, each degree costing a little, eased (agbody::upperShare). Laid on the chest and every bone on it (the
// shoulders with it, so both arms solve on the same chest) after the targets are built (they stay where they are), and
// kept for the bones drawn (agbody::upperShareSet, upperNow).
constexpr float chestComfort = 0.9f;  // (the grip a little past the wrist: about natComfort's reach of the wrist)
constexpr float chestPitch   = 0.67f; // its pitch's most, this share of the yaw's
constexpr float chestCost = 0.004f; // a turn of the most costs this much (each grip's shortfall: its share of its reach, squared)
constexpr int   chestSteps     = 4;   // the turns tried: this many each way of each axis
constexpr float chestGunWeight = 3.f; // the gun hand's shortfall weighed this much more (the weapon follows that hand)
constexpr float chestLetGo = 1.1f; // a second grip past this share of the off hand's let-go reach: no chest share (rigauto1b)
constexpr float chestStretchSpare = 0.15f; // ... its reach with this more IK stretch (the solve's base allowance)

void chestShare(int ent, const ragdoll::Rig& rig, const agarms::Spec& spec, const agarms::Targets& t, rigpose::Rigid* posed)
{
    const float most = za::clamp(vr_agarms_chest_most.value, 0.f, 20.f);
    if (most <= 0.f || t.goal[0] == agarms::Goal::None || t.cup || spec.chest < 0)
    {
        return;
    }
    glm::vec3 grip[2] = {t.weapon[0].pos, glm::vec3{0.f}};
    if (t.second)
    {
        grip[1] = rigpose::apply(t.weapon[0], t.secondAt.pos);
    }
    else if (t.goal[1] != agarms::Goal::None)
    {
        grip[1] = t.weapon[1].pos;
    }
    else
    {
        return; // (one-handed: the chest its own)
    }
    const int       chest = spec.chest;
    const glm::vec3 J     = rigpose::apply(posed[chest], rig.bones[chest].pivot);
    glm::vec3       sh[2];
    float           reach[2];
    for (int s = 0; s < 2; s++)
    {
        if (spec.upper[s] < 0 || spec.fore[s] < 0)
        {
            return;
        }
        const ragdoll::Bone& u = rig.bones[spec.upper[s]];
        const ragdoll::Bone& f = rig.bones[spec.fore[s]];
        sh[s]                  = rigpose::apply(posed[spec.upper[s]], u.pivot);
        reach[s] = za::max(chestComfort * (glm::length(f.pivot - u.pivot) + glm::length(f.end - f.pivot)), 1.f);
    }
    // (rigauto1b: a second grip so far that the off hand lets it go however the chest turns, vr_agarms_second of its
    // arm as far as its IK stretch takes it with some to spare: the hold one-handed, the chest its own; turning toward
    // it only took the off hand's free place further away)
    if (t.second &&
        glm::length(grip[1] - sh[1]) > chestLetGo * za::clamp(vr_agarms_second.value, 0.5f, 2.f) *
                                           (za::max(t.stretch, 1.f) + chestStretchSpare) * reach[1] / chestComfort)
    {
        return;
    }
    const glm::vec3 upAx   = posed[chest].rot * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 sideAx = posed[chest].rot * glm::vec3{0.f, 1.f, 0.f};
    const auto      turnOf = [&](float yaw, float pitch)
    { return glm::angleAxis(glm::radians(yaw), upAx) * glm::angleAxis(glm::radians(pitch), sideAx); };
    const auto cost = [&](float yaw, float pitch, const glm::quat& q)
    {
        float c = chestCost * (yaw * yaw + pitch * pitch) / (most * most);
        for (int s = 0; s < 2; s++)
        {
            const float e = za::max(0.f, glm::length(grip[s] - (J + q * (sh[s] - J))) - reach[s]) / reach[s];
            c += (s == 0 ? chestGunWeight : 1.f) * e * e;
        }
        return c;
    };
    glm::vec2     want{0.f};
    float         best  = cost(0.f, 0.f, turnOf(0.f, 0.f));
    constexpr int tries = 2 * chestSteps + 1;
    if (best > 1e-6f) // (else both grips within reach: no turn costs less than nothing)
    {
        // (turnOf's halves, each made once: the search is every two-handed humanoid's, every frame)
        glm::quat yaws[tries], pitches[tries];
        for (int i = 0; i < tries; i++)
        {
            const float at = static_cast<float>(i - chestSteps);
            yaws[i]        = glm::angleAxis(glm::radians(most * at / chestSteps), upAx);
            pitches[i]     = glm::angleAxis(glm::radians(chestPitch * most * at / chestSteps), sideAx);
        }
        for (int i = 0; i < tries; i++)
        {
            for (int k = 0; k < tries; k++)
            {
                const float yaw   = most * static_cast<float>(i - chestSteps) / chestSteps,
                            pitch = chestPitch * most * static_cast<float>(k - chestSteps) / chestSteps;
                const float c     = cost(yaw, pitch, yaws[i] * pitches[k]);
                if (c < best - 1e-6f)
                {
                    best = c;
                    want = glm::vec2{yaw, pitch};
                }
            }
        }
    }
    const glm::vec2 now = agbody::upperShare(ent, want);
    if (za::abs(now.x) + za::abs(now.y) < 0.01f)
    {
        return;
    }
    rigpose::Rigid turn;
    turn.rot = turnOf(now.x, now.y);
    turn.pos = J - turn.rot * J;
    layOnChest(rig, chest, turn, posed);
    agbody::upperShareSet(ent, turn);
}

// relinkSkinnedBegin's: the correction laid on the hands' targets (about the wrist each would have).
void headClearApply(const ArmPose& s, agarms::Targets& t)
{
    const ClearEnt* c = clearFind(s.ent);
    for (int side = 0; c && side < 2; side++)
    {
        const ClearSide& cs = c->side[side];
        if (t.goal[side] != agarms::Goal::Frame || (za::abs(cs.rot.w) >= 0.9999999f && glm::dot(cs.slide, cs.slide) < 1e-8f))
        {
            continue;
        }
        const rigpose::Rigid grip  = composeRigid(t.weapon[side], inverseRigid(t.offset[side]));
        const glm::vec3      pivot = cs.haveWrist ? rigpose::apply(grip, cs.wristIn) : grip.pos;
        t.weapon[side].rot         = glm::normalize(cs.rot * t.weapon[side].rot);
        t.weapon[side].pos         = pivot + cs.rot * (t.weapon[side].pos - pivot) + cs.slide;
    }
}

// relinkSkinnedEnd's: the arms as solved measured, the correction eased to the one they want now.
void headClearMeasure(const ArmPose& s, const entity_t* e, const agarms::Targets& t, const agarms::Placed& placed, bool hasR)
{
    ClearEnt* c = s.cur.shield ? clearSlot(s.ent) : clearFind(s.ent);
    if (!c)
    {
        return;
    }
    const float dt = za::clamp(static_cast<float>(cl.time - c->time), 0.f, 0.1f);
    c->time        = cl.time;
    c->frame       = host_framecount;
    glm::vec3   head{0.f};
    const bool  on   = s.cur.shield && agarms::drawnHead(s.ent, head);
    const float arm  = glm::distance(placed.shoulder[1], placed.elbow[1]) +
                       glm::distance(placed.elbow[1], placed.hand[1].pos);
    const float k    = 1.f - za::exp(-dt / clearEase);
    bool        left = false; // (a correction still on)
    for (int side = 0; side < 2; side++)
    {
        ClearSide& cs = c->side[side];
        glm::quat  wantR{1.f, 0.f, 0.f, 0.f};
        glm::vec3  wantS{0.f};
        const int  num = side == 0 ? (hasR ? s.prop : 0) : (placed.on[1] ? s.propL : 0);
        if (on && num > 0 && num < cl.num_entities && placed.on[side] && t.goal[side] == agarms::Goal::Frame && arm > 1.f)
        {
            cs.wristIn   = rigpose::apply(inverseRigid(placed.hand[side]), placed.wristAt[side]);
            cs.haveWrist = true;
            clearWant(cs, side, num, e, t, placed, head, arm, wantR, wantS);
        }
        if (vr_agrunt_dazzle_clear.value >= 2.f && cs.measured == host_framecount)
        {
            // (vr_agrunt_dazzle_clear 2: each correction's numbers, every frame)
            Con_Printf("dazzleclear ent %d side %d: clear %.2f uncorrected %.2f, turn %.1f wanted %.1f, slide %.2f wanted %.2f, wrist %.1f\n",
                       s.ent,
                       side,
                       static_cast<double>(cs.clear),
                       static_cast<double>(cs.raw),
                       static_cast<double>(glm::degrees(2.f * za::acos(za::min(1.f, za::abs(cs.rot.w))))),
                       static_cast<double>(glm::degrees(2.f * za::acos(za::min(1.f, za::abs(wantR.w))))),
                       static_cast<double>(glm::length(cs.slide)),
                       static_cast<double>(glm::length(wantS)),
                       static_cast<double>(placed.wrist[side]));
        }
        cs.rot   = glm::normalize(glm::slerp(cs.rot, wantR, k));
        cs.slide = glm::mix(cs.slide, wantS, k);
        left     = left || za::abs(cs.rot.w) < 0.9999999f || glm::dot(cs.slide, cs.slide) > 1e-4f;
    }
    if (!s.cur.shield && !left)
    {
        *c = ClearEnt{}; // (the shield down and the hands back: the slot given up)
    }
}

} // namespace

// vr_agarms: `e`'s arms posed by its weapons (vr_agarms.cpp) and those drawn on its hands; `s` placed this frame.
SkinWork soloWork; // (relinkSkinned's)

bool relinkSkinnedBegin(const ArmPose&    s,
                        const entity_t*   e,
                        const aliashdr_t* hdr,
                        int               pose1,
                        int               pose2,
                        float             blend,
                        SkinWork&         w,
                        bool              batch)
{
    w.s                      = &s;
    w.e                      = e;
    w.hdr                    = hdr;
    w.pose1                  = pose1;
    w.pose2                  = pose2;
    w.blend                  = blend;
    w.ticket                 = -1;
    w.drawn.done             = false;
    const ArmedRig*     a    = armedRigOf(e->model);
    const ragdoll::Rig* rig  = ragdoll::rigFor(e->model);
    agarms::Spec&       spec = w.spec;
    spec                     = agarms::Spec{};
    w.rig                    = rig;
    if (!a || !rig || rig->numPoses != hdr->numposes || !specOf(*a, *rig, hdr, spec))
    {
        return false;
    }
    // Its bones as drawn (kickInstance's), their hit reactions (the chest's carries the shoulders, and the weapons).
    rigpose::Rigid* posed = w.posed;
    if (rig->authored)
    {
        QVR_TRACY_SCOPE(tracySmooth, "armed pose: smooth");
        rig2::posedSmooth(e, hdr, *rig, pose1, pose2, blend, posed); // (drawn from these: r_lerpmodels 3's spline)
    }
    else if (pose1 == pose2 || blend <= 0.f)
    {
        for (int i = 0; i < rig->numBones; i++)
        {
            posed[i] = rigpose::key(*rig, pose1, i);
        }
    }
    else
    {
        const float b = za::clamp(blend, 0.f, 1.f);
        for (int i = 0; i < rig->numBones; i++)
        {
            const rigpose::Rigid k1 = rigpose::key(*rig, pose1, i), k2 = rigpose::key(*rig, pose2, i);
            posed[i].rot = glm::slerp(k1.rot, k2.rot, b);
            posed[i].pos = glm::mix(k1.pos, k2.pos, b);
        }
    }
    // The Rig Studio's animations (vr_rigseq.cpp; kickInstance draws them so): its bones from them, the layers below on top.
    bool layerArms = false;
    // (the keys' torso: the chest on the hips as keyed against as the frame has it; the upper body's hold keeps it)
    rigpose::Rigid layerTorso;
    bool           layered = false;
    if (rigseq::wants(e))
    {
        rigpose::Rigid F[ragdoll::maxBones];
        if (rigseq::bones(e, *rig, hdr, pose1, pose2, blend, posed, F, &layerArms))
        {
            int hips = spec.chest;
            for (int n = 0; hips >= 0 && rig->bones[hips].parent >= 0 && n < ragdoll::maxBones; n++)
            {
                hips = rig->bones[hips].parent;
            }
            if (spec.chest >= 0 && hips >= 0 && hips != spec.chest)
            {
                const rigpose::Rigid was = composeRigid(inverseRigid(posed[hips]), posed[spec.chest]);
                const rigpose::Rigid now = composeRigid(inverseRigid(F[hips]), F[spec.chest]);
                layerTorso               = composeRigid(inverseRigid(was), now);
                layered                  = true;
            }
            for (int i = 0; i < rig->numBones; i++)
            {
                posed[i] = F[i];
            }
        }
    }
    // (the strafe lean's measure, vr_agrunt_lean_info: its pelvis's roll by it, its chest's as solved)
    const auto rollOf = [](const rigpose::Rigid& r)
    {
        const glm::vec3 u = r.rot * glm::vec3{0.f, 0.f, 1.f};
        return za::atan2(-u.y, u.z) * (180.f / 3.14159265f);
    };
    const auto yawOf = [](const rigpose::Rigid& r)
    {
        const glm::vec3 f = r.rot * glm::vec3{1.f, 0.f, 0.f};
        return za::atan2(f.y, f.x) * (180.f / 3.14159265f);
    };
    float leanPelvisYaw = 0.f;
    int   leanHips      = spec.chest;
    for (int n = 0; leanHips >= 0 && rig->bones[leanHips].parent >= 0 && n < ragdoll::maxBones; n++)
    {
        leanHips = rig->bones[leanHips].parent;
    }
    float leanPelvis = 0.f;
    rigpose::Rigid leanTurn; // (the strafe lean and turn laid on its bones: the targets placed from its anchor ride them too)
    bool leaned = false;
    // Its stance (vr_agstance.hpp): how its chest, and the weapons held against it, go with it.
    rigpose::Rigid stanceRide;
    agstance::Body sizes;
    const bool     stanced = s.stance.any() && aglegs::body(e, hdr, *rig, spec.kind, sizes);
    {
        QVR_TRACY_SCOPE(tracyLegs, "armed pose: legs and lean");
        // A take's kneel (vr_aglegs: its legs posed, the body above carried by its pelvis, the arms solved on it)
        float           yawDeg = 0.f;
        const glm::vec3 origin = drawnOrigin(e, &yawDeg);
        rigpose::Rigid  legs[ragdoll::maxBones];
        aglegs::Take    take;
        take.w       = s.take;
        take.side    = s.takeSide;
        const int hs = s.takeSide == 1 ? 1 : 0;
        if (s.take > 0.002f && spec.upper[hs] >= 0 && spec.fore[hs] >= 0 && spec.chest >= 0)
        {
            // (its hand reaching for the weapon lying, then taking it up: the pelvis bends as far as the hand needs)
            const ragdoll::Bone& u = rig->bones[spec.upper[hs]];
            const ragdoll::Bone& f = rig->bones[spec.fore[hs]];
            take.reach             = true;
            take.target            = hs ? s.left : s.right;
            take.shoulder          = u.pivot;
            take.chest             = rig->bones[spec.chest].pivot;
            take.armLen            = glm::length(f.pivot - u.pivot) + glm::length(f.end - f.pivot);
            take.torso             = s.torso;
        }
        if (aglegs::solve(e, hdr, *rig, spec.kind, posed, take, s.stance, origin, yawDeg, za::max(ENTSCALE_DECODE(e->scale), 0.01f), legs))
        {
            for (int i = 0; i < rig->numBones; i++)
            {
                posed[i] = composeRigid(legs[i], posed[i]);
            }
            if (take.w <= 0.002f && spec.chest >= 0)
            {
                stanceRide = legs[spec.chest]; // (its weapons go with its chest; a take's stay where they lie)
                leaned     = true;
            }
        }
        // The strafe lean (vr_agrunt_strafe_lean): moving sideways, its pelvis and legs tipped toward the way it goes,
        // about the floor under it, on every bone; the upper body's hold below keeps the chest aimed on the hips.
        if (aglegs::lean(e, *rig, origin, yawDeg, s.take > 0.002f || s.stance.legs(), leanTurn))
        {
            leaned                = true;
            const float before    = leanHips >= 0 ? rollOf(posed[leanHips]) : 0.f;
            const float beforeYaw = leanHips >= 0 ? yawOf(posed[leanHips]) : 0.f;
            for (int i = 0; i < rig->numBones; i++)
            {
                posed[i] = composeRigid(leanTurn, posed[i]);
            }
            leanPelvis    = leanHips >= 0 ? rollOf(posed[leanHips]) - before : 0.f;
            leanPelvisYaw = leanHips >= 0 ? za::remainder(yawOf(posed[leanHips]) - beforeYaw, 360.f) : 0.f;
        }
        // Its stance's sway (vr_agstance.hpp): out of its cover, into a charge; about the floor, its legs solved for it.
        if (stanced)
        {
            const rigpose::Rigid sway = agstance::swayOf(s.stance, sizes);
            for (int i = 0; i < rig->numBones; i++)
            {
                posed[i] = composeRigid(sway, posed[i]);
            }
            stanceRide = composeRigid(sway, composeRigid(leanTurn, stanceRide));
            leaned     = true;
        }
        else
        {
            stanceRide = composeRigid(leanTurn, stanceRide);
        }
    }
    // The procedural upper body (vr_agrunt_upper: the chest held on the hips, not the frames'; a pickup's crouch keeps
    // the frames'): laid under everything else, drawn too (boneTurns); the targets placed from the chest's anchor move
    // with it.
    rigpose::Rigid upperCorr;
    const bool     pickup = (s.flags & apReach) || ((s.flags & apBody) && (s.flags & apFixed));
    QVR_TRACY_SCOPE(tracyUpper, "armed pose: upper body, kicks, targets"); // (to the arms' solve)
    const bool uppered = agbody::upper(s.ent, *rig, spec.chest, posed, pickup, upperCorr, aglegs::twistNow(e));
    if (uppered)
    {
        layOnChest(*rig, spec.chest, upperCorr, posed);
        if (layered)
        {
            // (the Rig Studio's torso keys on the held chest: its turn on the hips as keyed, not taken out with the
            // frames')
            const rigpose::Rigid keyed = composeRigid(posed[spec.chest], layerTorso);
            layOnChest(*rig, spec.chest, composeRigid(keyed, inverseRigid(posed[spec.chest])), posed);
        }
    }
    // (its chest's share of the stance, about its waist as it is now: on top of the hold, which keeps it upright)
    rigpose::Rigid stanceChest;
    if (stanced && spec.chest >= 0)
    {
        stanceChest = agstance::about(agstance::chestTurn(s.stance),
                                      rigpose::apply(posed[spec.chest], rig->bones[spec.chest].pivot));
        layOnChest(*rig, spec.chest, stanceChest, posed);
    }
    aglegs::leanMeasured(e,
                         leanPelvis,
                         spec.chest >= 0 ? rollOf(posed[spec.chest]) : 0.f,
                         leanPelvisYaw,
                         spec.chest >= 0
                             ? za::remainder(yawOf(posed[spec.chest]) - yawOf(rigpose::key(*rig, 0, spec.chest)), 360.f)
                             : 0.f);
    // Its anchor as it rides the chest drawn: the frames' place (s.anchorAt) carried by the strafe lean and turn, then
    // by the hold on the hips (without the lean a strafing body's chest went a few units one way and its gun stayed, by
    // how far its chest stands from the turn's upright: the knights' and the death knights' most, vr_agrunt_test 205).
    const rigpose::Rigid anchorRide = composeRigid(stanceChest, uppered ? composeRigid(upperCorr, stanceRide) : stanceRide);
    const glm::vec3 anchorShift = uppered || leaned ? rigpose::apply(anchorRide, s.anchorAt) - s.anchorAt : glm::vec3{0.f};
    // A strike's body (bodyTurn: the torso, hips and head turned as QC turned the hands' targets) under the arms; the
    // same turns drawn on the bones (boneTurns).
    rigpose::Rigid body[ragdoll::maxBones];
    const bool     bodied = bodyTurn(*rig, posed, s, body);
    for (int i = 0; i < rig->numBones && bodied; i++)
    {
        posed[i] = composeRigid(body[i], posed[i]);
    }
    if (headLook(*rig, posed, s, body)) // (its head on its enemy: agpose)
    {
        for (int i = 0; i < rig->numBones; i++)
        {
            posed[i] = composeRigid(body[i], posed[i]);
        }
    }
    rigpose::Rigid* kick = w.kick;
    const bool kicked = vr_hit_react.value == 1.f && hitreact::reacting(e) && hitreact::boneKicks(e, *rig, posed, kick);
    const rigpose::Rigid chestKick = kicked && spec.chest >= 0 ? kick[spec.chest] : rigpose::Rigid{};
    // (the grips' and the Pose Studio's kind: AD's knights' rows take their own kinds (agpose::adKnight, adCrossbow),
    // as their pose keys do: adrigfix, adposekind)
    const int kind       = armedPoseKind(&armedRigs[spec.kind]);
    w.row                = spec.kind;
    agarms::Targets& t   = w.t;
    t                    = agarms::Targets{};
    const bool      hasR = heldProp(s.prop);
    qmodel_t* const gun  = hasR ? cl_entities[s.prop].model : nullptr;
    const int       slot = gun ? weapons::slotForModel(gun) : -1;
    if (hasR)
    {
        t.goal[0]       = agarms::Goal::Frame;
        t.weapon[0].rot = frameRot(s.fw, s.up);
        t.weapon[0].pos = s.right;
        t.offset[0]     = gripRigidOf(&armedRigs[w.row], slot, aggrip::Main);
    }
    else if (s.flags & apReach)
    {
        // (reaching for a weapon lying: its grip frame onto the weapon's handle, nothing drawn on it yet)
        t.goal[0]       = agarms::Goal::Frame;
        t.weapon[0].rot = frameRot(s.fw, s.up);
        t.weapon[0].pos = s.right;
        t.offset[0]     = gripRigidOf(&armedRigs[w.row], -1, aggrip::Main);
        t.reaching      = true;
    }
    else
    {
        t.goal[0]       = agarms::Goal::Point; // (its fists: a guard, a punch)
        t.weapon[0].pos = s.right;
    }
    int       slotL = -1;
    glm::vec3 secondPoint{0.f}; // (the second grip's point, the weapon's frame: vr_agholds_report)
    if ((s.flags & apLeftWeapon) && heldProp(s.propL))
    {
        slotL           = weapons::slotForModel(cl_entities[s.propL].model);
        t.goal[1]       = agarms::Goal::Frame;
        t.weapon[1].rot = frameRot(s.fwL, s.upL);
        t.weapon[1].pos = s.left;
        t.offset[1]     = gripRigidOf(&armedRigs[w.row], slotL, aggrip::Off);
    }
    else if (s.flags & apLeft)
    {
        t.goal[1]       = agarms::Goal::Point;
        t.weapon[1].pos = s.left;
        if (hasR && (s.flags & apTwo) && twohand::poleWeapon(slot))
        {
            // The pose specifies the hand's distance along the spear. Use the actual handle-to-tip
            // direction in the weapon model, which need not be its local X axis.
            const glm::vec3 zero{0.f};
            const glm::vec3 tip     = t.weapon[0].rot * modelspace::muzzle(gun, slot, zero, zero);
            const float     length2 = glm::dot(tip, tip);
            if (length2 > 1e-6f)
                t.weapon[1].pos = s.right + tip * za::clamp(glm::dot(s.left - s.right, tip) / length2, 0.f, 1.f);
        }
    }
    else if (!(s.flags & apLeftFree) && hasR)
    {
        // A two-handed weapon's second grip (view::secondGrip: its first Grip hotspot, or a front handle, the
        // Widowmaker's; in the weapon's frame), or a Cup under the right hand. QC's one-handed hold (the Weapon Holds)
        // sends apLeftFree; its two-handed one apTwo: a weapon with neither cupped.
        // riggrip: the hotspot the server picked (s.gripNth, vr_agoffgrip.hpp; one the weapon lacks here: the first).
        // The hand there is turned as that hotspot's helping hand is against the first's (the grips are the first's).
        int        type = 0, spot = -1, spot0 = -1;
        glm::quat  turn{1.f, 0.f, 0.f, 0.f};
        const auto gripTurn = [&](int selected, int base)
        {
            const auto turnOf = [&](int i)
            { return aggrip::toRigid(aggrip::Offset{glm::vec3{0.f}, weapons::hotspot(slot, i).angles}).rot; };
            return turnOf(selected) * glm::inverse(turnOf(base));
        };
        if (s.gripNth >= 2 && view::secondGripAt(gun, s.gripNth, secondPoint, type, &spot))
        {
            glm::vec3 first;
            int       type0 = 0;
            if (view::secondGripAt(gun, 1, first, type0, &spot0) && spot0 >= 0 && spot >= 0)
            {
                turn = gripTurn(spot, spot0);
            }
        }
        else
        {
            (void)view::secondGrip(gun, secondPoint, type);
        }
        if (type == 1)
        {
            const auto offset     = gripRigidOf(&armedRigs[w.row], slot, aggrip::Second);
            const auto secondGrip = [&](const glm::quat& rotation, const glm::vec3& position)
            { return composeRigid(rigpose::Rigid{rotation, position}, offset); };
            t.secondAt = secondGrip(turn, secondPoint);
            t.second   = true;
            if (rigstudio::wantsNotes())
            {
                // (rigsolve4) The Rig Studio's Use grip N: the gun's other two-handed Grip hotspots, each as the one
                // above, for agarms to try (Targets::trials).
                const int  count = za::min(4, view::secondGripCount(gun));
                glm::vec3  first{0.f};
                int        type0 = 0, firstSpot = -1;
                const int  used      = s.gripNth >= 2 && spot >= 0 ? static_cast<int>(s.gripNth) : 1;
                const bool haveFirst = view::secondGripAt(gun, 1, first, type0, &firstSpot);
                for (int nth = 1; nth <= count && t.trials < agarms::maxTrials; nth++)
                {
                    glm::vec3 at{0.f};
                    int       typeN = 0, spotN = -1;
                    if (nth == used || !view::secondGripAt(gun, nth, at, typeN, &spotN) || typeN != 1)
                    {
                        continue;
                    }
                    glm::quat turnN{1.f, 0.f, 0.f, 0.f};
                    if (nth >= 2 && haveFirst && firstSpot >= 0 && spotN >= 0)
                    {
                        turnN = gripTurn(spotN, firstSpot);
                    }
                    // (the pose keys' grip offset on that hotspot, its own: the studio knows the key held)
                    glm::vec3 offPos{0.f}, offTurn{0.f};
                    if (!rigstudio::trialGrip(s.ent, slot, nth, offPos, offTurn))
                    {
                        continue;
                    }
                    const float turnBy   = glm::length(offTurn);
                    t.trialNth[t.trials] = nth;
                    t.trialAt[t.trials]  = secondGrip(turnN, at);
                    t.trialOff[t.trials] = rigpose::Rigid{turnBy < 1e-4f
                                                              ? glm::quat{1.f, 0.f, 0.f, 0.f}
                                                              : glm::angleAxis(glm::radians(turnBy), offTurn / turnBy),
                                                          offPos};
                    t.trials++;
                }
            }
        }
        else if (type == 2 && (s.keyGun || !lowCarry(t)))
        {
            // (A pistol carried low, pointing down, in one hand: the other cupping it there
            // reached across the body, its upper arm through the torso; unless its pose key chose On the Gun)
            t.cup = true;
        }
        if (!t.second && !t.cup && (s.flags & apTwo) && (s.keyGun || !lowCarry(t)))
        {
            t.cup = true; // (two-handed and no second grip: the off hand under and round the right on its handle)
        }
        t.keyGun = s.keyGun; // (its second grip out of reach: cupping the right hand instead, vr_agarms)
    }
    const auto rotOf = [](const glm::vec3& r)
    {
        const float a = glm::length(r);
        return a < 1e-4f ? glm::quat{1.f, 0.f, 0.f, 0.f} : glm::angleAxis(glm::radians(a), r / a);
    };
    if (s.offKeyed && hasR && !(s.flags & (apLeft | apLeftWeapon)))
    {
        // The pose keys' off hand: its grip on the weapon moved and turned (the weapon's frame), the free hand's
        t.offKeyed = true;
        t.gripOff  = rigpose::Rigid{rotOf(s.gripTurn), s.gripPos};
        t.freeOff  = rigpose::Rigid{rotOf(s.freeTurn), s.freePos};
    }
    else if (s.offKeyed && (s.flags & apLeft) && !(s.flags & apLeftWeapon))
    {
        // The off hand on its own target turned at the wrist (the free hand's turn: the dazzle shield's bare hand, QC
        // VR_AGP_Shield; laid on as solved, vr_agarms)
        t.pointTurn = rotOf(s.freeTurn);
    }
    t.stretch = s.stretch;
    if (uppered || leaned)
    {
        t.weapon[0].pos += anchorShift * s.wr;
        t.weapon[1].pos += anchorShift * s.wl;
    }
    if (bodied && !(s.flags & apFixed))
    {
        // (QC turned the targets about its guess of the waist, `s.waist`; the chest turns about its own joint: the
        // targets moved by the difference, a shift, so the arms ride the chest exactly. apFixed: a take's bend, the
        // targets where the lying weapon is: not moved)
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): bodied: the rig has a chest (>= 0)
        const rigpose::Rigid& c     = body[spec.chest];
        const glm::vec3       shift = c.pos + c.rot * s.waist - s.waist;
        for (int side = 0; side < 2; side++)
        {
            t.weapon[side].pos += shift;
        }
    }
    for (int side = 0; side < 2 && kicked; side++)
    {
        t.weapon[side] = composeRigid(chestKick, t.weapon[side]); // (the torso's flinch carries the weapons)
    }
    if (bodied || (s.flags & apBody))
    {
        // (its elbows' poles in a strike: raised and drawn back in the wind-up, on its turned chest; the Pose Studio's
        // keys may send them with no turn: vr_agpose.hpp)
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): bodied: the rig has a chest (>= 0)
        const glm::quat cr = bodied ? body[spec.chest].rot : glm::quat{1.f, 0.f, 0.f, 0.f};
        t.pole[0]          = cr * s.elbowR;
        t.pole[1]          = cr * s.elbowL;
    }
    // (a target that is no place on its body: none solved, its weapons left where the server has them, never drawn far
    // off, at NaN or inside it: the note of 2026-10-24 03:11:45's invisible sword)
    for (int side = 0; side < 2; side++)
    {
        if (t.goal[side] != agarms::Goal::None && !placeable(t.weapon[side]))
        {
            return false;
        }
    }
    if (stanced && s.stance.roll > 0.f)
    {
        // Its roll: its head bent, its weapon held up along its chest, then all of it turned over.
        const agstance::RollShape shape = agstance::rollShape(s.stance.roll);
        if (rig->head >= 0)
        {
            const glm::vec3 neck = rigpose::apply(posed[rig->head], rig->bones[rig->head].pivot);
            layOnChest(*rig, rig->head, agstance::about(agstance::tip(shape.nod, 0.f), neck), posed);
        }
        const glm::quat held = agstance::rollWeapon(s.stance, shape);
        for (int side = 0; side < 2; side++)
        {
            t.weapon[side].rot = held * t.weapon[side].rot;
        }
        float           yawDeg = 0.f;
        const glm::vec3 origin = drawnOrigin(e, &yawDeg);
        const float     scale  = za::max(ENTSCALE_DECODE(e->scale), 0.01f);
        const rigpose::Rigid over = aglegs::rollOver(e, *rig, spec.kind, spec.upper, posed, s.stance, sizes, origin, yawDeg, scale);
        for (int i = 0; i < rig->numBones; i++)
        {
            posed[i] = composeRigid(over, posed[i]);
        }
        for (int side = 0; side < 2; side++)
        {
            t.weapon[side] = composeRigid(over, t.weapon[side]);
            t.pole[side]   = over.rot * t.pole[side];
        }
    }
    posestudio::adjust(s.ent, t); // (the Pose Studio's drag: a weapon held at the controller)
    if (layerArms)
    {
        rigseq::adjustTargets(*rig, spec, posed, kicked ? kick : nullptr, t); // (the Rig Studio's arms: the hands on their bones)
    }
    headClearApply(s, t); // (the dazzle shield's weapons out of its drawn head: the last frame's measure)
    if (uppered && !layerArms)
    {
        chestShare(s.ent, *rig, spec, t, posed); // (the natural arm solve's: a two-handed hold's chest share, rigauto1)
    }
    t.aimHold = s.cur.shield; // (shielding: its gun hand's aim kept past its wrist's comfort, dazzle6)
    t.strike  = (s.flags & apBody) && !(s.flags & apFixed); // (a blow's goals followed as they come: no jump ease)
    agarms::Placed& placed = w.placed;
    placed                 = agarms::Placed{};
    // (vr_agarms_lod: far ones' last solve reused between their turns; exact while reacting to a hit or the studios'
    // subject)
    const bool exact = kicked || hitreact::reacting(e) || posestudio::active() || rigstudio::wantsNotes() ||
                       weaponstudio::wantsNotes() || poselive::recording(s.ent) || vr_agrunt_ik_debug.value >= 2.f ||
                       s.stance.roll > 0.f;
    w.kicked         = kicked;
    w.layerArms      = layerArms;
    w.hasR           = hasR;
    w.kind           = kind;
    w.slot           = slot;
    w.slotL          = slotL;
    w.secondPoint    = secondPoint;
    if (!agarms::lodReuse(e, hdr, *rig, spec, posed, kicked ? kick : nullptr, t, exact, placed))
    {
        // (the arms' jobs: queued, solved on the job threads with the frame's others, taken in relinkSkinnedEnd)
        if (batch && (w.ticket = agarms::batchQueue(e, hdr, *rig, spec, posed, kicked ? kick : nullptr, t)) >= 0)
        {
            return true;
        }
        if (!agarms::solve(e, hdr, *rig, spec, posed, kicked ? kick : nullptr, t, placed))
        {
            return false;
        }
    }
    return true;
}

void GripTarget::consider(const entity_t* e, int modelKind, int mainSlot, int offSlot)
{
    const float d = viewDistance(e);
    if (d < distance)
        *this = {modelKind, mainSlot, offSlot, d};
}

bool relinkSkinnedDrawBegin(SkinWork& w)
{
    if (!w.rig->authored)
    {
        return false;
    }
    const ArmedRig* row    = armedRigOf(w.rig->model);
    const float     stands = row && seat::nearView(drawnOrigin(w.e, nullptr), vr_agrunt_feet_far.value)
                                 ? agfeet::standing(static_cast<int>(row - armedRigs), w.pose1, w.pose2, w.blend)
                                 : 0.f;
    return rig2::armedBegin(w.drawn, w.e, *w.rig, w.layerArms, stands);
}

void relinkSkinnedEnd(SkinWork& w, GripTarget* target)
{
    if (w.ticket >= 0 && !agarms::batchTake(w.ticket, w.placed))
    {
        return;
    }
    const ArmPose&         s     = *w.s;
    const entity_t*        e     = w.e;
    const ragdoll::Rig*    rig   = w.rig;
    const int              pose1 = w.pose1, pose2 = w.pose2;
    const float            blend  = w.blend;
    const rigpose::Rigid*  posed  = w.posed;
    const rigpose::Rigid*  kick   = w.kick;
    const bool             kicked = w.kicked;
    const bool             hasR   = w.hasR;
    const int              kind = w.kind, slot = w.slot, slotL = w.slotL;
    const glm::vec3&       secondPoint = w.secondPoint;
    const agarms::Targets& t           = w.t;
    agarms::Placed&        placed      = w.placed;
    if (rig->authored)
    {
        // drawn on the authored rig, its arms laid on its arm bones within their limits, its weapons carried
        // by its hands as drawn (vr_rig2_game.cpp)
        QVR_TRACY_SCOPE(tracyLive, "armed pose: rig2 live armed");
        if (!w.drawn.done && relinkSkinnedDrawBegin(w))
        {
            rig2::armedPose(w.drawn, *rig, posed, kicked ? kick : nullptr, placed);
        }
        if (w.drawn.done)
        {
            rig2::armedDraw(w.drawn, *rig, placed, pose1, pose2, blend);
        }
    }
    if (ArmPose* seen = armPoseOf(s.ent, false))
    {
        seen->seenFrame  = host_framecount;
        seen->seenKind   = kind;
        seen->seenSlot   = slot;
        seen->seenLeft   = t.second                           ? 1
                           : t.cup                            ? 2
                           : t.goal[1] == agarms::Goal::Frame ? 4
                           : t.goal[1] == agarms::Goal::Point ? 3
                                                              : 0;
        seen->seenHeld2  = placed.held2;
        seen->seenSecond = secondPoint;
        ArmSeen& as      = armSeen[seen - armPoses.slots];
        as.hand[0]       = placed.hand[0].pos;
        as.hand[1]       = placed.hand[1].pos;
        as.handRot[0]    = placed.hand[0].rot;
        as.handRot[1]    = placed.hand[1].rot;
        for (int h = 0; h < 2; h++)
        {
            as.elbow[h]        = placed.elbow[h];
            as.shoulder[h]     = placed.shoulder[h];
            as.retargetWant[h] = placed.retargetWant[h];
            as.retargetFrom[h] = placed.retargetFrom[h];
        }
        as.retargetMoved = placed.retargetMoved;
        as.weapon        = placed.weapon[0];
    }
    if (posestudio::active() || rigstudio::wantsNotes() || weaponstudio::wantsNotes())
    {
        posestudio::Note n;
        n.ent          = s.ent;
        n.kind         = kind;
        n.row          = w.row;
        n.slot         = slot;
        n.slotL        = slotL;
        n.prop         = hasR ? s.prop : 0;
        n.propL        = placed.on[1] ? s.propL : 0;
        n.pose         = (s.flags & apReach)                         ? "pickup (reaching)"
                         : (s.flags & apBody) && (s.flags & apFixed) ? "pickup (the bend)"
                         : (s.flags & apBody)                        ? "a strike"
                         : !hasR                                     ? "fists"
                         : vr_agrunt_freeze.value != 0.f             ? "idle, weapon ready (frozen)"
                                                                     : "live";
        n.space.origin = drawnOrigin(e, &n.space.yawDeg);
        n.space.scale  = za::max(ENTSCALE_DECODE(e->scale), 0.01f);
        n.t            = t;
        n.placed       = placed;
        n.bodyFlag     = (s.flags & apBody) != 0;
        n.torso        = n.bodyFlag ? s.torso : glm::vec3{0.f};
        n.elbowPole[0] = n.bodyFlag ? s.elbowR : glm::vec3{0.f};
        n.elbowPole[1] = n.bodyFlag ? s.elbowL : glm::vec3{0.f};
        n.waist        = s.waist;
        if (posestudio::active())
        {
            posestudio::note(n);
        }
        rigstudio::note(n); // (the Rig Studio's display: its subject's IK targets and grips)
        if (weaponstudio::wantsNotes())
        {
            weaponstudio::note(n); // (the Weapon Studio's hold preview: the same note, kept only for its readout)
        }
    }
    headClearMeasure(s, e, t, placed, hasR); // (the next frame's correction)
    if (placed.on[0] && hasR && placeable(placed.weapon[0]))
    {
        placeProp(cl_entities[s.prop], e, placed.weapon[0], nullptr);
    }
    if (placed.on[1] && placeable(placed.weapon[1]))
    {
        placeProp(cl_entities[s.propL], e, placed.weapon[1], nullptr);
    }
    if (w.share)
    {
        // (seat-shared arm poses: the other seats drawing it from the same inputs this frame place its weapons so)
        ArmShared& sh = armShared[&s - armPoses.slots];
        sh.frame      = host_framecount;
        sh.seat       = w.seat;
        sh.sig        = w.sig;
        sh.kind       = kind;
        sh.slot       = slot;
        sh.slotL      = slotL;
        sh.on[0]      = placed.on[0] && hasR && placeable(placed.weapon[0]);
        sh.on[1]      = placed.on[1] && placeable(placed.weapon[1]);
        sh.weapon[0]  = placed.weapon[0];
        sh.weapon[1]  = placed.weapon[1];
        armShareCount.noted++;
    }
    if (vr_agrunt_ik_debug.value >= 2.f && hasR)
    {
        const entity_t& p = cl_entities[s.prop];
        Con_Printf(
            "agarms ent %d prop %d: want %.1f %.1f %.1f, placed %d %.1f %.1f %.1f, drawn at %.0f %.0f %.0f (it %.0f %.0f %.0f), "
            "model %s\n",
            s.ent,
            s.prop,
            t.weapon[0].pos.x,
            t.weapon[0].pos.y,
            t.weapon[0].pos.z,
            placed.on[0] ? 1 : 0,
            placed.weapon[0].pos.x,
            placed.weapon[0].pos.y,
            placed.weapon[0].pos.z,
            p.origin[0],
            p.origin[1],
            p.origin[2],
            e->origin[0],
            e->origin[1],
            e->origin[2],
            p.model ? p.model->name : "none");
    }
    // (vr_agrunt_ik_err: how far its held weapons are drawn from it, most)
    for (const int num : {hasR ? s.prop : 0, placed.on[1] ? s.propL : 0})
    {
        if (num > 0)
        {
            const entity_t& p = cl_entities[num];
            ragErr.propFar    = za::max(ragErr.propFar, glm::length(geom::vec(p.origin) - drawnOrigin(e, nullptr)));
        }
    }
    if (target)
        target->consider(e, kind, slot, slotL);
    if (meleeaudit::wantsArms() && placed.on[0])
    {
        // (the arms' motion log and test, vr_meleeaudit.hpp: what was drawn, read only)
        meleeaudit::ArmsDrawn a;
        a.ent     = s.ent;
        a.frame   = e->frame;
        a.pose1   = pose1;
        a.pose2   = pose2;
        a.blend   = blend;
        a.origin  = drawnOrigin(e, &a.yawDeg);
        a.scale   = za::max(ENTSCALE_DECODE(e->scale), 0.01f);
        a.msgTime = s.cur.t;
        a.msgPrev = s.prev.t;
        a.anchor  = s.anchorAt;
        a.chest = w.spec.chest >= 0 ? rigpose::apply(posed[w.spec.chest], rig->bones[w.spec.chest].pivot) : glm::vec3{0.f};
        a.target    = t.weapon[0].pos;
        a.targetTip = t.weapon[0].pos + t.weapon[0].rot * glm::vec3{30.f, 0.f, 0.f};
        a.grip      = placed.weapon[0].pos;
        a.tip       = placed.weapon[0].pos + placed.weapon[0].rot * glm::vec3{30.f, 0.f, 0.f};
        a.wrist     = placed.wristAt[0];
        a.elbow     = placed.elbow[0];
        a.wristL    = placed.wristAt[1];
        a.why[0]    = placed.reach[0];
        a.why[1]    = placed.limited[0];
        a.why[2]    = placed.cleared[0];
        a.why[3]    = placed.pushed[0];
        a.why[4]    = placed.wrist[0];
        a.why[5]    = static_cast<float>(placed.poleWhy[0]);
        a.why[6]    = static_cast<float>(placed.skinRetry[0]);
        a.why[7]    = placed.easing[0];
        a.why[8]    = placed.retargetMoved;
        a.why[9]    = placed.held2 ? 1.f + placed.slid : 0.f;
        a.why[10]   = placed.rigMoved[0];
        a.prop      = s.prop;
        meleeaudit::arms(a);
    }
}


unsigned long long poseSig(const ArmPose& s, const entity_t* e, int pose1, int pose2, float blend)
{
    unsigned long long h   = 14695981039346656037ull; // (FNV-1a)
    const auto         add = [&h](const void* p, int n)
    {
        const auto* b = static_cast<const unsigned char*>(p);
        for (int i = 0; i < n; i++)
        {
            h = (h ^ b[i]) * 1099511628211ull;
        }
    };
    const qmodel_t* models[3]{e->model,
                              heldProp(s.prop) ? cl_entities[s.prop].model : nullptr,
                              heldProp(s.propL) ? cl_entities[s.propL].model : nullptr};
    const int       ints[6]{pose1, pose2, s.prop, s.propL, s.flags, static_cast<int>(e->scale)};
    const double    times[2]{cl.time, s.cur.t};
    add(models, static_cast<int>(sizeof(models)));
    add(e->origin, static_cast<int>(sizeof(vec3_t)));
    add(e->angles, static_cast<int>(sizeof(vec3_t)));
    // (its place and turn as drawn, render::drawnPlace: the move's lerp, each seat's own; its weapons placed from it)
    float           yaw   = 0.f;
    const glm::vec3 drawn = drawnOrigin(e, &yaw);
    add(&drawn, static_cast<int>(sizeof(drawn)));
    add(&yaw, static_cast<int>(sizeof(yaw)));
    add(ints, static_cast<int>(sizeof(ints)));
    add(&blend, static_cast<int>(sizeof(blend)));
    add(times, static_cast<int>(sizeof(times)));
    return h;
}

bool relinkShared(int seat, const ArmPose& s, const entity_t* e, unsigned long long sig, GripTarget* target)
{
    ArmShared& sh = armShared[&s - armPoses.slots];
    if (sh.frame != host_framecount || sh.seat == seat || posestudio::active() || rigstudio::wantsNotes() ||
        weaponstudio::wantsNotes() || poselive::recording(s.ent) || vr_agrunt_ik_debug.value >= 2.f)
    {
        return false;
    }
    if (sh.sig != sig)
    {
        armShareCount.unlike++;
        return false;
    }
    if (sh.on[0])
    {
        placeProp(cl_entities[s.prop], e, sh.weapon[0], nullptr);
    }
    if (sh.on[1])
    {
        placeProp(cl_entities[s.propL], e, sh.weapon[1], nullptr);
    }
    if (target)
        target->consider(e, sh.kind, sh.slot, sh.slotL);
    sh.sharedFrame = host_framecount;
    armShareCount.shared++;
    return true;
}

// relinkSkinnedBegin and End at once (each solved in place).
void relinkSkinned(const ArmPose& s, const entity_t* e, const aliashdr_t* hdr, int pose1, int pose2, float blend, GripTarget* target)
{
    if (relinkSkinnedBegin(s, e, hdr, pose1, pose2, blend, soloWork, false))
    {
        relinkSkinnedEnd(soloWork, target);
    }
}

} // namespace hitreact_detail

namespace qvr::hitreact
{

bool shieldHeadClear(int ent, float& drawn, float& uncorrected)
{
    const ClearEnt* c = nullptr;
    for (const ClearEnt& o : headClear.ents)
    {
        c = o.ent == ent && ent > 0 ? &o : c;
    }
    drawn = uncorrected = 1e9f;
    bool any            = false;
    for (int side = 0; c && side < 2; side++)
    {
        const ClearSide& cs = c->side[side];
        if (cs.measured >= 0 && host_framecount - cs.measured <= 2)
        {
            drawn       = za::min(drawn, cs.clear);
            uncorrected = za::min(uncorrected, cs.raw);
            any         = true;
        }
    }
    return any;
}

bool drawnWrist(int ent, int side, glm::vec3& out)
{
    const ArmPose*  s = armPoseOf(ent, false);
    const ClearEnt* c = nullptr;
    for (const ClearEnt& o : headClear.ents)
    {
        c = o.ent == ent && ent > 0 ? &o : c;
    }
    if (!s || !c || side < 0 || side > 1 || !c->side[side].haveWrist || ent >= cl.num_entities || s->seenFrame < 0 ||
        host_framecount - s->seenFrame > 36)
    {
        return false;
    }
    const ArmSeen& as = armSeen[s - armPoses.slots];
    out               = toWorld(&cl_entities[ent], as.hand[side] + as.handRot[side] * c->side[side].wristIn);
    return true;
}

bool clearedGrip(int ent, int side, glm::vec3& out)
{
    const ArmPose*  s = armPoseOf(ent, false);
    const ClearEnt* c = nullptr;
    for (const ClearEnt& o : headClear.ents)
    {
        c = o.ent == ent && ent > 0 ? &o : c;
    }
    if (!s || !c || side < 0 || side > 1 || !c->side[side].haveWrist || ent >= cl.num_entities || s->seenFrame < 0 ||
        host_framecount - s->seenFrame > 36)
    {
        return false;
    }
    const ArmSeen&   as    = armSeen[s - armPoses.slots];
    const ClearSide& cs    = c->side[side];
    const glm::vec3  wrist = as.hand[side] + as.handRot[side] * cs.wristIn;
    out = toWorld(&cl_entities[ent], wrist - cs.slide + glm::inverse(cs.rot) * (as.hand[side] - wrist));
    return true;
}

} // namespace qvr::hitreact
