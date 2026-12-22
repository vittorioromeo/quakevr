// vr_agbody.cpp -- armed humanoids' body proxies (vr_agbody.hpp; archive/ROUND22.md, "Armed humanoids in motion: the
// glitch finder and a robust solve").

#include "vr_agbody.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_mem.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Trait/IsTriviallyCopyable.hpp"

using namespace qvr;

namespace
{

// (rigsolve3: 8, was 4: six armed kinds stand in the Rig Studio's grid and on AD's maps, and a fifth model's fit
// threw the first's away: every solve fitted its model anew)
constexpr int   maxModels    = 8;
constexpr float fitShare     = 0.8f; // a radius: this share of its bone's vertices within it along that axis
constexpr int   maxUppers    = rigpose::maxArmedPosed;
constexpr float upperEase    = 0.25f; // seconds the procedural upper body takes to come in or go (a pickup's crouch)
constexpr float breathPeriod = 3.4f;  // seconds a breath
constexpr float upperTilt = 35.f; // degrees the hips tip (from their rest) past which the frames' chest is kept (falls, deaths)
constexpr float shareEase = 0.12f; // seconds the chest's share of a two-handed hold eases over (upperShare, rigauto1)
constexpr float upperLag = 0.04f; // seconds the upper body takes to follow its hips (an unlerped frame's jump smoothed)

// The procedural upper body of one armed humanoid.
struct Upper
{
    int            ent{0};
    int            frame{-1}; // host_framecount laid on
    double         time{0.0}; // cl.time then
    float          w{0.f};    // its share (eased)
    rigpose::Rigid corr;
    bool           on{false};
    rigpose::Rigid chest; // the chest wanted (rest -> now), followed
    bool           have{false};
    // The natural arm solve (rigauto1): the chest's share of a two-handed hold (upperShare: yaw, pitch degrees, eased),
    // and its turn as laid this frame (on the left of corr for upperNow)
    glm::vec2      share{0.f};
    double         shareTime{-1.0};
    rigpose::Rigid shareTurn;
    int            shareFrame{-1};
};

struct AgbodyState
{
    agbody::Proxies   models[maxModels];
    int               next{0};
    za::Vector<float> scratch[6]; // (the fit's distances, per axis and side)
    Upper             uppers[maxUppers];
};
AgbodyState agbodyState;

// The client's state cleared (cl_entities and cl.time start over): each entity's upper body forgotten (kept by entity
// number: the next map's entity of that number took it on; vr_agarms.cpp's clearEnts).
void clearUppers()
{
    for (Upper& u : agbodyState.uppers)
    {
        u = Upper{};
    }
}
mem::Reset agbodyClientStateReset{"agbody", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clearUppers}; // seat-shared: a registration

[[nodiscard]] rigpose::Rigid composeR(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    rigpose::Rigid r;
    r.rot = glm::normalize(a.rot * b.rot);
    r.pos = a.rot * b.pos + a.pos;
    return r;
}

[[nodiscard]] rigpose::Rigid inverseR(const rigpose::Rigid& a)
{
    rigpose::Rigid r;
    r.rot = glm::inverse(a.rot);
    r.pos = -(r.rot * a.pos);
    return r;
}

[[nodiscard]] Upper* upperOf(int ent, bool make)
{
    Upper* free = nullptr;
    for (Upper& u : agbodyState.uppers)
    {
        if (u.ent == ent)
        {
            return &u;
        }
        if (!free && (u.ent == 0 || u.time < cl.time - 1.0 || u.time > cl.time + 1.0))
        {
            free = &u;
        }
    }
    if (!make || !free)
    {
        return nullptr;
    }
    *free     = Upper{};
    free->ent = ent;
    return free;
}

[[nodiscard]] glm::vec3 closest(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab   = b - a;
    const float     len2 = glm::dot(ab, ab);
    const float     t    = len2 > 1e-6f ? za::clamp(glm::dot(p - a, ab) / len2, 0.f, 1.f) : 0.f;
    return a + t * ab;
}

bool fit(const ragdoll::Rig& rig, int bone, agbody::Proxy& out, float sides = 1.f)
{
    if (bone < 0 || bone >= rig.numBones || rig.bones[bone].points.size() < 8)
    {
        return false;
    }
    const ragdoll::Bone& b = rig.bones[bone];
    out.bone               = bone;
    out.a                  = b.pivot;
    out.b                  = b.end;
    for (za::Vector<float>& s : agbodyState.scratch)
    {
        s.clear();
    }
    const glm::vec3 ab   = out.b - out.a;
    const float     len2 = za::max(glm::dot(ab, ab), 1e-6f);
    for (const glm::vec3& p : b.points)
    {
        const glm::vec3 q   = p - closest(p, out.a, out.b);
        const bool      low = sides >= 1.f || glm::dot(p - out.a, ab) / len2 <= sides;
        for (int i = 0; i < 3; i++)
        {
            // (each side its own: a chest, a backpack; the sides and back from the lower part only when `sides` < 1)
            if (low || (i == 0 && q[i] >= 0.f) || i == 2)
            {
                agbodyState.scratch[q[i] >= 0.f ? i : 3 + i].pushBack(za::abs(q[i]));
            }
        }
    }
    // (a side with a few points, 1 to 3, its farthest: the enforcer's chest front under its rifle has 2 (the rifle the
    // weapon's), and its other side's radius was its power pack's, 15 units ahead of its chest)
    const auto radius = [](za::Vector<float>& s)
    {
        za::quickSort(s.begin(), s.end());
        return s.empty()      ? -1.f
               : s.size() < 4 ? za::max(0.5f, s[s.size() - 1])
                              : za::max(0.5f, s[static_cast<za::SizeT>(fitShare * static_cast<float>(s.size() - 1))]);
    };
    for (int i = 0; i < 3; i++)
    {
        const float pos = radius(agbodyState.scratch[i]), neg = radius(agbodyState.scratch[3 + i]);
        out.radii[i] = pos > 0.f ? pos : za::max(neg, 0.5f);
        out.back[i]  = neg > 0.f ? neg : out.radii[i];
    }
    // (along the bone the segment's ends are capped as round as its thinner side)
    const glm::vec3 axis = glm::normalize(out.b - out.a + glm::vec3{0.f, 0.f, 1e-4f});
    for (int i = 0; i < 3; i++)
    {
        if (za::abs(axis[i]) > 0.7f)
        {
            const float thin = za::min(za::min(out.radii[(i + 1) % 3], out.radii[(i + 2) % 3]),
                                       za::min(out.back[(i + 1) % 3], out.back[(i + 2) % 3]));
            out.radii[i]     = thin;
            out.back[i]      = thin;
        }
    }
    return true;
}

} // namespace

namespace qvr::agbody
{

const Proxies* fitted(const qmodel_t* model)
{
    for (const Proxies& m : agbodyState.models)
    {
        if (m.model == model && model)
        {
            return m.ok ? &m : nullptr;
        }
    }
    return nullptr;
}

const Proxies* of(const qmodel_t* model, const ragdoll::Rig& rig, int chest, float sides, float wide)
{
    sides          = za::clamp(sides, 0.2f, 1.f);
    Proxies* again = nullptr;
    for (Proxies& m : agbodyState.models)
    {
        if (m.model == model)
        {
            if (m.sides == sides && m.wide == wide)
            {
                return m.ok ? &m : nullptr;
            }
            again = &m; // (fitted with another share: fitted again in place)
            break;
        }
    }
    Proxies& m = again ? *again : agbodyState.models[agbodyState.next];
    if (!again)
    {
        agbodyState.next = (agbodyState.next + 1) % maxModels;
    }
    m       = Proxies{};
    m.model = model;
    m.sides = sides;
    m.wide  = wide;
    if (chest < 0 || chest >= rig.numBones)
    {
        return nullptr;
    }
    const int bones[maxProxies] = {chest, rig.bones[chest].parent, rig.head};
    for (int i = 0; i < maxProxies; i++)
    {
        if (fit(rig, bones[i], m.p[m.n], i == Torso ? sides : 1.f))
        {
            m.n++;
        }
        else if (i == Torso)
        {
            // (said once a model: it is kept as failed. Its arms then go unchecked against its body: origin/next's
            // death knight, its chest's hull 4 points of weight 0.5 or more; archive/ROUND23.md, "Rig polish")
            Con_DPrintf(
                "agbody: %s: no body proxies (its chest, bone %d, has %d hull points, 8 wanted): its arms not kept "
                "out of its body\n",
                model->name,
                bones[i],
                static_cast<int>(rig.bones[bones[i]].points.size()));
            return nullptr;
        }
        else
        {
            m.p[m.n] = Proxy{}; // (a part it lacks: none there)
            m.n++;
        }
    }
    // An authored rig's chest with a backpack (its back more than twice as deep as its front: the enforcer's power
    // pack, rigid on the chest) and little torso of its own (the enforcer's lower chest is its spine's and the pack's:
    // its sides were the pack's width, its front under the rifle): the torso's shape from the derived rig's chest, the
    // one tuned for it (same rest mesh), carried by the authored chest.
    // (rigsolve3: not a rig with `wide`: AD's crossbow knight's chest is 5.8 deep behind and 2.7 in front with no
    // pack on it, and the derived chest's lower 0.4 gave it a front of 4.2, where its chest's front is 3.0 from
    // the bone, and sides of 6.3 and 7.0, its right shoulder joint 0.2 from the proxy: its weapon arm's skin read
    // as in the torso on nearly every pose key)
    if (rig.authored && wide <= 0.f && m.p[Torso].back.x > 2.f * m.p[Torso].radii.x)
    {
        const ragdoll::Rig* d  = ragdoll::derivedRigFor(const_cast<qmodel_t*>(model));
        int                 dc = -1;
        for (int b = 0; d && b < d->numBones; b++)
        {
            dc = dc < 0 && !ZA_STRCMP(d->bones[b].name, "chest") ? b : dc;
        }
        Proxy p;
        // (its sides from the lower 0.4: 6.4 units each way, the waist up to the chest's middle; from the lower 0.6,
        // the derived rig's tuning, 7.5 and 9.1: its right fist's and the pads' edges in them, the authored arms' inner
        // sides read as in the torso aiming: armpen 1.8 against 0.2 p95)
        if (dc >= 0 && fit(*d, dc, p, za::min(sides, 0.4f)))
        {
            p.bone     = chest;
            m.p[Torso] = p;
        }
    }
    if (wide > 0.f)
    {
        // (rigsolve3: its own chest's fit, its sides at most `wide`: ArmedRig::torsoWide, AD's crossbow knight)
        m.p[Torso].radii.y = za::min(m.p[Torso].radii.y, wide);
        m.p[Torso].back.y  = za::min(m.p[Torso].back.y, wide);
    }
    m.ok = true;
    return &m;
}

Posed pose(const Proxies& px, const rigpose::Rigid* posed, const rigpose::Rigid* kick)
{
    Posed q;
    q.n = px.n;
    for (int i = 0; i < px.n; i++)
    {
        const Proxy& p = px.p[i];
        if (p.bone < 0)
        {
            q.radii[i] = glm::vec3{0.f};
            continue;
        }
        rigpose::Rigid r = posed[p.bone];
        if (kick)
        {
            const rigpose::Rigid& k = kick[p.bone];
            r.rot                   = glm::normalize(k.rot * r.rot);
            r.pos                   = k.rot * r.pos + k.pos;
        }
        q.a[i]     = rigpose::apply(r, p.a);
        q.b[i]     = rigpose::apply(r, p.b);
        q.rot[i]   = r.rot;
        q.radii[i] = p.radii;
        q.back[i]  = p.back;
        q.inv[i]   = glm::inverse(r.rot);
        q.mid[i]   = (q.a[i] + q.b[i]) * 0.5f;
        q.reach[i] = 0.5f * glm::length(q.b[i] - q.a[i]) + za::max(za::max(za::max(p.radii.x, p.radii.y), p.radii.z),
                                                                   za::max(za::max(p.back.x, p.back.y), p.back.z));
    }
    return q;
}

namespace
{

// Proxy `i`'s depth at `p` (depth's and depthIn's one formula: their values alike to the bit); `d` the way out from
// its axis, `len` its length.
[[nodiscard]] float proxyDepth(const Posed& q, const int i, const glm::vec3& p, const float margin, glm::vec3& d, float& len)
{
    const glm::vec3 c = closest(p, q.a[i], q.b[i]);
    d                 = p - c;
    const glm::vec3 l = q.inv[i] * d; // (its rest axes)
    const glm::vec3 r = glm::vec3{l.x >= 0.f ? q.radii[i].x : q.back[i].x,
                                  l.y >= 0.f ? q.radii[i].y : q.back[i].y,
                                  l.z >= 0.f ? q.radii[i].z : q.back[i].z} +
                        glm::vec3{margin};
    const float     e = za::sqrt((l.x / r.x) * (l.x / r.x) + (l.y / r.y) * (l.y / r.y) + (l.z / r.z) * (l.z / r.z));
    len               = glm::length(d);
    // (its depth: from it out to the surface along the line from the axis; on the axis, the thinnest radius)
    return e > 1e-4f ? len * (1.f / e - 1.f) : za::min(r.x, za::min(r.y, r.z));
}

[[nodiscard]] glm::vec3 pushOf(const Posed& q, const int i, const glm::vec3& d, const float len, const float dep)
{
    const glm::vec3 dir = len > 1e-4f ? d / len : q.rot[i] * glm::vec3{1.f, 0.f, 0.f};
    return dep > 0.f ? dir * dep : glm::vec3{0.f};
}

} // namespace

float depthIn(const Posed& q, const glm::vec3& p, float margin, glm::vec3* push)
{
    // (only an inside depth counts: the result is depth's whenever depth's > 0, the first deepest proxy's as there. A
    // point farther from a proxy's middle than its reach (2% and 0.01 units over, float's error) is farther from its
    // axis than its widest radius: outside it, its depth < 0, skipped)
    float most = 0.f;
    if (push)
    {
        *push = glm::vec3{0.f};
    }
    for (int i = 0; i < q.n; i++)
    {
        if (q.radii[i].x <= 0.f)
        {
            continue;
        }
        const glm::vec3 m     = p - q.mid[i];
        const float     bound = (q.reach[i] + margin) * 1.02f + 0.01f;
        if (margin >= 0.f && glm::dot(m, m) > bound * bound)
        {
            continue;
        }
        glm::vec3   d;
        float       len;
        const float dep = proxyDepth(q, i, p, margin, d, len);
        if (dep > most)
        {
            most = dep;
            if (push)
            {
                *push = pushOf(q, i, d, len, dep);
            }
        }
    }
    return most;
}

float depth(const Posed& q, const glm::vec3& p, float margin, glm::vec3* push, int* part)
{
    float most = -1e9f;
    if (push)
    {
        *push = glm::vec3{0.f};
    }
    for (int i = 0; i < q.n; i++)
    {
        if (q.radii[i].x <= 0.f)
        {
            continue;
        }
        glm::vec3   d;
        float       len;
        const float dep = proxyDepth(q, i, p, margin, d, len);
        if (dep > most)
        {
            most = dep;
            if (part)
            {
                *part = i;
            }
            if (push)
            {
                *push = pushOf(q, i, d, len, dep);
            }
        }
    }
    return most;
}

bool upper(int                   ent,
           const ragdoll::Rig&   rig,
           int                   chest,
           const rigpose::Rigid* posed,
           bool                  keepFrames,
           rigpose::Rigid&       corr,
           const glm::quat&      hipsTwist)
{
    corr       = rigpose::Rigid{};
    int pelvis = chest >= 0 && chest < rig.numBones ? rig.bones[chest].parent : -1;
    while (rig.authored && pelvis >= 0 && rig.bones[pelvis].parent >= 0)
    {
        pelvis = rig.bones[pelvis].parent; // (the authored chest on its spine on the pelvis: the hips the root's)
    }
    Upper* u = vr_agrunt_upper.value != 0.f && pelvis >= 0 ? upperOf(ent, true) : nullptr;
    if (!u)
    {
        if (Upper* old = upperOf(ent, false))
        {
            old->on = false;
        }
        return false;
    }
    if (u->frame == host_framecount)
    {
        corr = u->corr;
        return u->on;
    }
    const float dt = u->frame < 0 ? 0.f : static_cast<float>(za::clamp(cl.time - u->time, 0.0, 0.25));
    // (hips tipped well over, a fall's or a death's frames: theirs, readable)
    const rigpose::Rigid hips = composeR(posed[pelvis], inverseR(rigpose::key(rig, 0, pelvis)));
    const float tilt = za::acos(za::clamp(glm::dot(hips.rot * glm::vec3{0.f, 0.f, 1.f}, glm::vec3{0.f, 0.f, 1.f}), -1.f, 1.f)) *
                       (180.f / 3.14159265f);
    const bool frames = keepFrames || tilt > upperTilt;
    u->w     = u->frame < 0 ? (frames ? 0.f : 1.f) : za::clamp(u->w + (frames ? -dt : dt) / upperEase, 0.f, 1.f);
    u->frame = host_framecount;
    u->time  = cl.time;
    // The chest upright as at rest (pose 0; turned with the hips by vr_agrunt_upper_hips of theirs), its waist where the
    // hips have it; followed over upperLag (a frame drawn unlerped, a shot's, jumps the hips: not the arms and the gun).
    const rigpose::Rigid rest   = rigpose::key(rig, 0, chest);
    const rigpose::Rigid onHips = composeR(posed[pelvis], composeR(inverseR(rigpose::key(rig, 0, pelvis)), rest));
    rigpose::Rigid       want;
    // (the strafe turn not shared: the chest's share of the hips' turn without it)
    const glm::quat hipsShared = glm::inverse(hipsTwist) * onHips.rot;
    want.rot = glm::normalize(glm::slerp(rest.rot, hipsShared, za::clamp(vr_agrunt_upper_hips.value, 0.f, 1.f)));
    const glm::vec3 waistNow = rigpose::apply(onHips, rig.bones[chest].pivot);
    want.pos                 = waistNow - want.rot * rig.bones[chest].pivot;
    if (u->have && dt > 0.f)
    {
        const float k = 1.f - za::exp(-dt / upperLag);
        want.rot      = glm::normalize(glm::slerp(u->chest.rot, want.rot, k));
        want.pos      = u->chest.pos + (want.pos - u->chest.pos) * k;
    }
    u->chest              = want;
    u->have               = true;
    const glm::vec3 waist = rigpose::apply(want, rig.bones[chest].pivot);
    const float breath = (vr_agrunt_freeze.value != 0.f ? 0.f : vr_agrunt_upper_breath.value) *
                         (3.14159265f / 180.f) * // (held still: none)
                         za::sin(static_cast<float>(cl.time) * (6.2831853f / breathPeriod) + 0.37f * static_cast<float>(ent));
    rigpose::Rigid lean;
    lean.rot                  = glm::angleAxis(breath, want.rot * glm::vec3{0.f, 1.f, 0.f});
    lean.pos                  = waist - lean.rot * waist;
    const rigpose::Rigid full = composeR(composeR(lean, want), inverseR(posed[chest]));
    // (its share: the turn's angle so much about the frames' waist, the waist moved so much)
    const float     w = u->w * u->w * (3.f - 2.f * u->w);
    const glm::vec3 j = rigpose::apply(posed[chest], rig.bones[chest].pivot);
    corr.rot          = glm::normalize(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, full.rot, w));
    corr.pos          = j + (rigpose::apply(full, j) - j) * w - corr.rot * j;
    u->corr           = corr;
    u->on             = w > 0.f;
    return u->on;
}

bool upperNow(int ent, rigpose::Rigid& corr)
{
    const Upper* u = upperOf(ent, false);
    corr           = u && u->frame == host_framecount && u->on ? u->corr : rigpose::Rigid{};
    if (u && u->frame == host_framecount && u->on && u->shareFrame == host_framecount)
    {
        corr = composeR(u->shareTurn, corr); // (the natural arm solve's chest share laid on it, upperShareSet)
    }
    return u && u->frame == host_framecount && u->on;
}

glm::vec2 upperShare(int ent, const glm::vec2& want)
{
    Upper* u = upperOf(ent, false);
    if (!u || !u->on || u->frame != host_framecount)
    {
        return glm::vec2{0.f};
    }
    const float dt = u->shareTime < 0.0 ? -1.f : static_cast<float>(za::clamp(cl.time - u->shareTime, 0.0, 0.25));
    u->share       = dt < 0.f ? want : u->share + (want - u->share) * (1.f - za::exp(-dt / shareEase));
    u->shareTime   = cl.time;
    return u->share;
}

void upperShareSet(int ent, const rigpose::Rigid& turn)
{
    if (Upper* u = upperOf(ent, false))
    {
        u->shareTurn  = turn;
        u->shareFrame = host_framecount;
    }
}

void print()
{
    for (const Proxies& m : agbodyState.models)
    {
        if (!m.model || !m.ok)
        {
            continue;
        }
        for (int i = 0; i < m.n; i++)
        {
            const Proxy& p = m.p[i];
            Con_Printf("agbody %s %s: bone %d, %.1f %.1f %.1f to %.1f %.1f %.1f, radii %.1f %.1f %.1f, back %.1f %.1f %.1f%s\n",
                       m.model->name,
                       i == Torso    ? "torso"
                       : i == Pelvis ? "pelvis"
                                     : "head",
                       p.bone,
                       p.a.x,
                       p.a.y,
                       p.a.z,
                       p.b.x,
                       p.b.y,
                       p.b.z,
                       p.radii.x,
                       p.radii.y,
                       p.radii.z,
                       p.back.x,
                       p.back.y,
                       p.back.z,
                       i == Torso && m.wide > 0.f    ? va(" (sides at most %.1f)", static_cast<double>(m.wide))
                       : i == Torso && m.sides < 1.f ? va(" (sides from its lower %.2f)", static_cast<double>(m.sides))
                                                     : "");
        }
    }
}

float segmentDepth(const Posed& q, const glm::vec3& p0, const glm::vec3& p1, int steps, float margin)
{
    float most = -1e9f;
    for (int k = 0; k <= steps; k++)
    {
        most = za::max(most,
                       depth(q, p0 + (p1 - p0) * (static_cast<float>(k) / static_cast<float>(za::max(steps, 1))), margin));
    }
    return most;
}

int saveState(int ent, unsigned char* out)
{
    static_assert(sizeof(Upper) <= stateBytes, "the Live tape's room for its state");
    static_assert(ZA_IS_TRIVIALLY_COPYABLE(Upper), "copied as bytes");
    const Upper* st = upperOf(ent, false);
    if (!st)
    {
        return 0;
    }
    ZA_MEMCPY(out, st, sizeof(Upper));
    return static_cast<int>(sizeof(Upper));
}

void loadState(int ent, const unsigned char* in, int len)
{
    Upper* st = upperOf(ent, len > 0);
    if (!st)
    {
        return;
    }
    if (len != static_cast<int>(sizeof(Upper)))
    {
        *st = Upper{}; // (none then: dropped)
        return;
    }
    ZA_MEMCPY(st, in, sizeof(Upper));
}

void resetModels()
{
    agbodyState = AgbodyState{};
}

} // namespace qvr::agbody
