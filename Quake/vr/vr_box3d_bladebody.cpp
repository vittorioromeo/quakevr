#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_progs.hpp"
// vr_box3d_bladebody.cpp -- Stuck Blade Meets Floor (vr_embed_blade_collide; fallstick (4), his decision 2026-12-05:
// "the hilt/blade must not be pushed through the floor by the host's body"): a blade stuck in a ragdoll (knocked down,
// staggering or dead) rides the part it is in as drawn (vr_axestick.cpp: its bone's frame) but was no shape of it, so a
// body falling onto its hilt took the blade through the floor with it. Now the blade out of the body (from where it
// went in to its hilt's end) is a capsule on that part, meeting the level (the world, doors, lifts) and nothing else:
// not its own parts, other bodies, props or players. It weighs nothing: the part turns and weighs as before; lying on
// it, the body rests on its blade.

#include "vr_box3d.hpp"
#include "vr_box3d_internal.hpp"
#include "tunables/vr_tunables_embed.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/Array.hpp"
#include "vr_mem.hpp"


namespace box3d::detail
{
namespace
{
constexpr float bladeRadius = 2.0f; // units: the capsule's (a sword's blade, its guard a little more; thicker: no tunnel)
// units: remade when an end moved this far on its part (it slid, eased or leant). Not often: a shape remade where it
// already lies in the floor is pushed out the far side (seen at 0.5: the capsule 20 units under the floor)
constexpr float bladeRefit  = 3.0f;
constexpr float bladeShort  = 2.0f; // units: a blade out of the body less than this gets no capsule
constexpr float bladeInside = 4.0f; // units: the part chosen nearest this far in from where it went in
constexpr float bladeKeep   = 3.0f; // units: another part nearer than the one it is on by this takes it
constexpr int   modelKind   = 3;    // vr_axestick.cpp's Model: stuck in a monster's model
// units: a capsule is "in the level" when its line comes nearer the level than this (its radius less this sinks in):
// lying on the floor it is not; made there, Box3D pushes it out wherever is nearest (often the floor's far side) and
// the continuous collision that keeps a falling part's shapes out of the floor gives up on a shape already in it
constexpr float bladeSink = 1.0f;
// units: one made is taken off once its line comes this near the level (pushed in past most of its radius: its contact
// would push it out the far side); less deep, its contact pushes it back out
constexpr float bladeDeep = 0.25f;

// Whether a line from `a` to `b` (world units) comes within `radius` units of the level (the world, doors and lifts).
[[nodiscard]] bool inLevel(const glm::vec3& a, const glm::vec3& b, float radius = bladeRadius - bladeSink)
{
    const za::Array<b3Vec3, 2> points{b3Vec3_zero, world->toM(b - a)};
    const b3ShapeProxy         proxy{points.data(), 2, radius / world->m2u};
    b3QueryFilter              filter = b3DefaultQueryFilter();
    filter.categoryBits               = catCorpse;
    filter.maskBits                   = catWorld | catMover;
    bool hit                          = false;
    b3World_OverlapShape(world->id,
                         world->toM(a),
                         &proxy,
                         filter,
                         [](b3ShapeId, void* context)
    {
        *static_cast<bool*>(context) = true;
        return false; // (one is enough)
    },
                         &hit);
    return hit;
}

// fallstick (6): the hosts going down under a fall's stab (QC vr_embedhold's collapse window: ragdollBladeWindow) and
// until when (sv.time). With vr_embed_blade_collide 2 a capsule is on only meanwhile: the other embeds keep none.
struct BladeWindow
{
    int    num   = 0;
    double until = -1.0;
};
constexpr int    bladeWindowSlots = 8;
constexpr double bladeWindowMost  = 10.0; // s: a window longer than this is a past map's
// seat-shared: server state (the host edicts going down under a fall's stab), not a player's
za::Array<BladeWindow, bladeWindowSlots> bladeWindows{};

// (gemrev 2.10) A new map or a loaded game (vr_mem.hpp's ServerWorld) forgets them: by edict and on sv.time, a past
// map's window within bladeWindowMost of the new clock matched another body in its slot.
void forgetBladeWindows()
{
    bladeWindows = {};
}
// seat-shared: a reset hook
qvr::mem::Reset bladeWindowsReset{"bladebody", qvr::mem::ResetEvent::ServerWorld, qvr::mem::ResetPhase::State, &forgetBladeWindows};

// Whether edict `num`'s ragdoll may have blade capsules now (vr_embed_blade_collide 0 none, 1 always, 2 in a window).
[[nodiscard]] bool bladeAllowed(int num)
{
    const float mode = vr_embed_blade_collide.value;
    if (mode == 0.f || mode == 1.f)
    {
        return mode != 0.f;
    }
    for (const BladeWindow& w : bladeWindows)
    {
        if (w.num == num && sv.qcvm.time < w.until && w.until - sv.qcvm.time <= bladeWindowMost)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool bladeOn(const RagdollBodies& r, int i)
{
    const za::SizeT s = static_cast<za::SizeT>(i);
    return r.bladeEnt[s] > 0 && B3_IS_NON_NULL(r.blade[s]) && b3Shape_IsValid(r.blade[s]) && r.bladePart[s] >= 0 &&
           r.bladePart[s] < r.count;
}

// Blade edict `num` still stuck in `host`'s model.
[[nodiscard]] bool stillIn(int num, const edict_t* host)
{
    const FieldOffsets& f = fields();
    if (num <= 0 || num >= sv.qcvm.num_edicts || f.vr_stick_ent < 0 || f.vr_stick_kind < 0)
    {
        return false;
    }
    edict_t* b = EDICT_NUM(num);
    return !b->free && PROG_TO_EDICT(fieldInt(b, f.vr_stick_ent)) == host &&
           static_cast<int>(fieldFloat(b, f.vr_stick_kind)) == modelKind;
}

void dropBlade(RagdollBodies& r, int i, const char* why)
{
    const za::SizeT s = static_cast<za::SizeT>(i);
    if (bladeOn(r, i))
    {
        b3DestroyShape(r.blade[s], true);
    }
    if (vr_knockdown_debug.value >= 2.f && r.bladeEnt[s] > 0)
    {
        Con_Printf("bladebody: %d's blade %d capsule off (%s)\n", r.num, r.bladeEnt[s], why);
    }
    r.blade[s]     = b3_nullShapeId;
    r.bladeEnt[s]  = 0;
    r.bladePart[s] = -1;
}

[[nodiscard]] b3ShapeId makeBladeShape(b3BodyId body, int num, const glm::vec3& a, const glm::vec3& b)
{
    // (catCorpse, as the level's mask has it; its own mask the level only: never its own parts or other bodies)
    b3ShapeDef sd         = shapeDef(num, catCorpse, catWorld | catMover);
    sd.density            = 0.f; // (the part weighs and turns as before)
    sd.enableSensorEvents = false;
    sd.enableHitEvents    = false; // (no fall damage from the blade's knock)
    const b3Capsule capsule{b3Vec3{a.x, a.y, a.z}, b3Vec3{b.x, b.y, b.z}, bladeRadius / world->m2u};
    return b3CreateCapsuleShape(body, &sd, &capsule);
}
} // namespace

void createRagdollBlades(RagdollBodies& r)
{
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        const za::SizeT s = static_cast<za::SizeT>(i);
        r.blade[s]        = b3_nullShapeId;
        r.bladeEnt[s]     = 0;
        r.bladePart[s]    = -1;
    }
}

void updateRagdollBlades(RagdollBodies& r, edict_t* ent)
{
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        const za::SizeT s = static_cast<za::SizeT>(i);
        if (r.bladeEnt[s] <= 0)
        {
            continue;
        }
        const bool on      = bladeOn(r, i);
        const bool allowed = bladeAllowed(r.num);
        if (on && stillIn(r.bladeEnt[s], ent) && !partCut(r, r.bladePart[s]) && allowed)
        {
            continue;
        }
        dropBlade(r, i, !on ? "its part gone" : !allowed ? "off or its window over" : "out of the body");
    }
}

bool isRagdollBlade(const RagdollBodies& r, b3ShapeId shape)
{
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        if (bladeOn(r, i) && B3_ID_EQUALS(r.blade[static_cast<za::SizeT>(i)], shape))
        {
            return true;
        }
    }
    return false;
}

int bladePartAt(const RagdollBodies& r, const glm::vec3& wound, float within)
{
    int   best = -1;
    float near = within;
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        const za::SizeT s = static_cast<za::SizeT>(i);
        if (!bladeOn(r, i) || partCut(r, r.bladePart[s]))
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(r.bladePart[s])];
        const float    d    = glm::length(world->toU(b3Body_GetWorldPoint(body, b3v(r.bladeA[s]))) - wound);
        if (d <= near)
        {
            near = d;
            best = r.bladePart[s];
        }
    }
    return best;
}

float partClosestPoint(const RagdollBodies& r, int part, b3Vec3* closest, b3Vec3 target)
{
    const b3BodyId body   = r.body[static_cast<za::SizeT>(part)];
    bool           bladed = false;
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        bladed = bladed || (bladeOn(r, i) && r.bladePart[static_cast<za::SizeT>(i)] == part);
    }
    if (!bladed && r.gunPart[0] != part && r.gunPart[1] != part)
    {
        return b3Body_GetClosestPoint(body, closest, target);
    }
    // As b3Body_GetClosestPoint: each shape's core (no radii) against the point, in the body's frame.
    const b3WorldTransform              xf    = b3Body_GetTransform(body);
    const b3Vec3                        local = b3InvRotateVector(xf.q, b3Sub(target, xf.p));
    const b3ShapeProxy                  proxyB{&local, 1, 0.f};
    za::Array<b3ShapeId, maxBodyShapes> shapes{};
    const int                           n    = b3Body_GetShapes(body, shapes.data(), static_cast<int>(shapes.size()));
    float                               best = 1e30f;
    b3Vec3                              nearest{0.f, 0.f, 0.f};
    for (int k = 0; k < n; k++)
    {
        if (isRagdollBlade(r, shapes[k]) || (b3Shape_GetFilter(shapes[k]).categoryBits & catGun) != 0)
        {
            continue;
        }
        b3ShapeProxy proxyA{nullptr, 0, 0.f};
        b3Capsule    capsule;
        b3Sphere     sphere;
        switch (b3Shape_GetType(shapes[k]))
        {
            case b3_hullShape:
            {
                const b3HullData* hull = b3Shape_GetHull(shapes[k]);
                proxyA = b3ShapeProxy{b3GetHullPoints(hull), za::min(hull->vertexCount, B3_MAX_SHAPE_CAST_POINTS), 0.f};
                break;
            }
            case b3_capsuleShape:
                capsule = b3Shape_GetCapsule(shapes[k]);
                proxyA  = b3ShapeProxy{&capsule.center1, 2, 0.f};
                break;
            case b3_sphereShape:
                sphere = b3Shape_GetSphere(shapes[k]);
                proxyA = b3ShapeProxy{&sphere.center, 1, 0.f};
                break;
            default:
                break;
        }
        if (proxyA.count == 0)
        {
            continue;
        }
        const b3DistanceInput  input{proxyA, proxyB, b3Transform_identity, false};
        b3SimplexCache         cache{};
        const b3DistanceOutput out = b3ShapeDistance(&input, &cache, nullptr, 0);
        if (out.distance < best)
        {
            best    = out.distance;
            nearest = out.pointA;
        }
    }
    if (best >= 1e30f)
    {
        return b3Body_GetClosestPoint(body, closest, target);
    }
    *closest = b3Add(xf.p, b3RotateVector(xf.q, nearest));
    return best;
}

} // namespace box3d::detail

namespace qvr::box3d
{
using namespace ::box3d::detail;

bool ragdollBlade(edict_t* host, edict_t* blade, const glm::vec3& entry, const glm::vec3& butt, glm::vec3& keptEntry, glm::vec3& keptButt)
{
    if (!host || !blade || host->free || blade->free || !bladeAllowed(NUM_FOR_EDICT(host)))
    {
        return false;
    }
    RagdollBodies* r = ragdollOf(NUM_FOR_EDICT(host));
    if (!r || r->count < 1)
    {
        return false;
    }
    const glm::vec3 out = butt - entry;
    const float     len = glm::length(out);
    const int       num = NUM_FOR_EDICT(blade);
    int             at = -1, freeSlot = -1;
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        const int e = r->bladeEnt[static_cast<za::SizeT>(i)];
        at          = e == num ? i : at;
        freeSlot    = freeSlot < 0 && e <= 0 ? i : freeSlot;
    }
    if (at >= 0 && bladeOn(*r, at))
    {
        // fallstick (5): never kept in the level (pushed in by a weight on him, or a mover): it would hold him from
        // below the floor; taken off, made again once its blade is out of the level
        const za::SizeT s  = static_cast<za::SizeT>(at);
        const b3BodyId  on = r->body[static_cast<za::SizeT>(r->bladePart[s])];
        if (inLevel(world->toU(b3Body_GetWorldPoint(on, b3v(r->bladeA[s]))),
                    world->toU(b3Body_GetWorldPoint(on, b3v(r->bladeB[s]))),
                    bladeDeep))
        {
            dropBlade(*r, at, "in the level");
            freeSlot = at;
            at       = -1;
        }
    }
    if (len < bladeShort)
    {
        if (at >= 0)
        {
            dropBlade(*r, at, "all in");
        }
        return false;
    }
    // The part it is in: nearest a point a little in from where it went in.
    // (Its own capsule is no surface of the part: partClosestPoint. The part it is on now kept unless another is
    // nearer by bladeKeep: a blade between two parts doesn't flit between them.)
    float           distance = 0.f;
    const glm::vec3 inside   = entry - out * (bladeInside / len);
    int             part     = nearestPart(*r, inside, distance);
    if (at >= 0 && bladeOn(*r, at) && part != r->bladePart[static_cast<za::SizeT>(at)] &&
        !partCut(*r, r->bladePart[static_cast<za::SizeT>(at)]))
    {
        b3Vec3 closest;
        if (partClosestPoint(*r, r->bladePart[static_cast<za::SizeT>(at)], &closest, world->toM(inside)) * world->m2u <=
            distance + bladeKeep)
        {
            part = r->bladePart[static_cast<za::SizeT>(at)];
        }
    }
    if (part < 0 || partCut(*r, part))
    {
        return false;
    }
    const b3BodyId  body = r->body[static_cast<za::SizeT>(part)];
    const glm::vec3 a    = glmv(b3Body_GetLocalPoint(body, world->toM(entry)));
    const glm::vec3 b    = glmv(b3Body_GetLocalPoint(body, world->toM(butt)));
    // fallstick (5): never made in the level (the blade as drawn leant or slid into the floor): one there would be pushed
    // out its far side (seen: 20 units under). One already made stays where it is meanwhile; none is made until it's out.
    const bool clear = !inLevel(entry, butt);
    // (Kept: the blade drawn on it, its line where the capsule is now: what the body lies on is what is seen.)
    const auto keep = [&](int i)
    {
        const za::SizeT s  = static_cast<za::SizeT>(i);
        const b3BodyId  on = r->body[static_cast<za::SizeT>(r->bladePart[s])];
        keptEntry          = world->toU(b3Body_GetWorldPoint(on, b3v(r->bladeA[s])));
        keptButt           = world->toU(b3Body_GetWorldPoint(on, b3v(r->bladeB[s])));
        return true;
    };
    if (!clear && vr_knockdown_debug.value >= 3.f)
    {
        Con_Printf("bladebody: %d's blade %d in the level: %s\n", r->num, num, at >= 0 ? "kept where it was" : "not made");
    }
    if (at >= 0 && bladeOn(*r, at) && r->bladePart[static_cast<za::SizeT>(at)] == part)
    {
        const za::SizeT s = static_cast<za::SizeT>(at);
        if (!clear)
        {
            return keep(at);
        }
        if (za::max(glm::length(a - r->bladeA[s]), glm::length(b - r->bladeB[s])) * world->m2u <= bladeRefit)
        {
            return false;
        }
        b3DestroyShape(r->blade[s], false);
    }
    else if (at >= 0)
    {
        if (!clear && bladeOn(*r, at))
        {
            return keep(at);
        }
        dropBlade(*r, at, "another part");
        freeSlot = at;
        if (!clear)
        {
            return false;
        }
    }
    else if (freeSlot < 0 || !clear)
    {
        return false; // (more blades in one body than slots: the rest pass through, as before)
    }
    const int       i    = at >= 0 ? at : freeSlot;
    const za::SizeT s    = static_cast<za::SizeT>(i);
    const bool      made = r->bladeEnt[s] != num;
    r->blade[s]          = makeBladeShape(body, r->num, a, b);
    r->bladeEnt[s]       = num;
    r->bladePart[s]      = part;
    r->bladeA[s]         = a;
    r->bladeB[s]         = b;
    if (vr_knockdown_debug.value >= (made ? 2.f : 3.f))
    {
        const glm::vec3 wa = world->toU(b3Body_GetWorldPoint(body, b3v(a))),
                        wb = world->toU(b3Body_GetWorldPoint(body, b3v(b)));
        Con_Printf(
            "bladebody: %d's blade %d a %.0f-unit capsule on its %s%s: in at %.0f %.0f %.0f, hilt %.0f %.0f %.0f "
            "(shape %.0f..%.0f high)\n",
            r->num,
            num,
            len,
            r->rig->bones[part].name,
            made ? "" : " (refitted)",
            entry.x,
            entry.y,
            entry.z,
            butt.x,
            butt.y,
            butt.z,
            wa.z,
            wb.z);
    }
    return false;
}

void ragdollBladeWindow(int num, float seconds)
{
    BladeWindow* slot = &bladeWindows[0];
    for (BladeWindow& w : bladeWindows)
    {
        if (w.num == num || w.until < slot->until)
        {
            slot = &w; // (his own, else the oldest)
        }
        if (w.num == num)
        {
            break;
        }
    }
    *slot = BladeWindow{num, ::sv.qcvm.time + za::max(seconds, 0.f)};
}

int ragdollBladeShapes(int num, float& lowest)
{
    lowest                 = 0.f;
    const RagdollBodies* r = ragdollOf(num);
    if (!r)
    {
        return 0;
    }
    int  n     = 0;
    bool first = true;
    for (int i = 0; i < RagdollBodies::maxBlades; i++)
    {
        if (!bladeOn(*r, i))
        {
            continue;
        }
        const za::SizeT s    = static_cast<za::SizeT>(i);
        const b3BodyId  body = r->body[static_cast<za::SizeT>(r->bladePart[s])];
        for (const glm::vec3& p : {r->bladeA[s], r->bladeB[s]})
        {
            const float z = world->toU(b3Body_GetWorldPoint(body, b3v(p))).z - bladeRadius;
            lowest        = first ? z : za::min(lowest, z);
            first         = false;
        }
        n++;
    }
    return n;
}

} // namespace qvr::box3d
