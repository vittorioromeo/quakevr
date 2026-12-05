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
constexpr int   modelKind   = 3;    // vr_axestick.cpp's Model: stuck in a monster's model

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
        const bool on = bladeOn(r, i);
        if (on && stillIn(r.bladeEnt[s], ent) && !partCut(r, r.bladePart[s]) && vr_embed_blade_collide.value != 0.f)
        {
            continue;
        }
        dropBlade(r, i, !on ? "its part gone" : vr_embed_blade_collide.value == 0.f ? "off" : "out of the body");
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

} // namespace box3d::detail

namespace qvr::box3d
{
using namespace ::box3d::detail;

void ragdollBlade(edict_t* host, edict_t* blade, const glm::vec3& entry, const glm::vec3& butt)
{
    if (vr_embed_blade_collide.value == 0.f || !host || !blade || host->free || blade->free)
    {
        return;
    }
    RagdollBodies* r = ragdollOf(NUM_FOR_EDICT(host));
    if (!r || r->count < 1)
    {
        return;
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
    if (len < bladeShort)
    {
        if (at >= 0)
        {
            dropBlade(*r, at, "all in");
        }
        return;
    }
    // The part it is in: nearest a point a little in from where it went in.
    float     distance = 0.f;
    const int part     = nearestPart(*r, entry - out * (bladeInside / len), distance);
    if (part < 0 || partCut(*r, part))
    {
        return;
    }
    const b3BodyId  body = r->body[static_cast<za::SizeT>(part)];
    const glm::vec3 a    = glmv(b3Body_GetLocalPoint(body, world->toM(entry)));
    const glm::vec3 b    = glmv(b3Body_GetLocalPoint(body, world->toM(butt)));
    if (at >= 0 && bladeOn(*r, at) && r->bladePart[static_cast<za::SizeT>(at)] == part)
    {
        const za::SizeT s = static_cast<za::SizeT>(at);
        if (za::max(glm::length(a - r->bladeA[s]), glm::length(b - r->bladeB[s])) * world->m2u <= bladeRefit)
        {
            return;
        }
        b3DestroyShape(r->blade[s], false);
    }
    else if (at >= 0)
    {
        dropBlade(*r, at, "another part");
        freeSlot = at;
    }
    else if (freeSlot < 0)
    {
        return; // (more blades in one body than slots: the rest pass through, as before)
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
