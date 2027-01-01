#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "pr_comp.h"
#include "progs.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "vr_progs.hpp"
#include "vr_ragdoll.hpp"
// vr_box3d_crush.cpp -- ragdolls crushed by doors, lifts, trains and crushers (vr_ragdoll_crush; QC vr_crush.qc;
// archive/ROUND26.md, "doorcrush"; the author, 2026-11-29: "dismembered where the door hits them if supported, or fully
// gibbed if they're completely crushed").
//
// Ragdolls are no solid to Quake's movement (a corpse is SOLID_NOT): a closing door never stops on one, its brush (a
// kinematic body while it moves, Kind::Mover) goes on into the parts in its way and Box3D's contacts push them out of
// it. A part with somewhere to go (the open floor ahead of the door) is pushed along; a part caught between the door
// and the wall, the floor or another door has none: both contacts sink into it as the gap closes. That is the rule, per
// part, after each frame's step:
//   - two contacts on the part from the level (the world, a door, a lift: catWorld | catMover), their faces pointing
//     into it from opposite sides (normals within crushOppose of head on), at least one a brush entity;
//   - the two closing on it as the squeeze begins: the brush's speed into the part (its contact point's: a rotating
//     door's too), both sides' added, at least crushClosing units/s (a door merely resting on a body, a lift standing
//     still, a door opening: none); begun, the squeeze holds while the brush is not drawing back (a door that shuts
//     on a hand and stops there, a unit off the floor, still crushes it);
//   - sunk into it: the two contacts' depths (Box3D's separations) added at least vr_ragdoll_crush_depth units (a body
//     lying against a door or pushed along by one: about nothing on the far side);
//   - all three held vr_ragdoll_crush_time s in a row (a brush's edge glancing a part passes).
// A part crushed so is cut off at the joint nearest the squeeze (its own joint or a child's: the elbow, the wrist, the
// knee; a neck or a clavicle gives way at its head or arm), as a cut (the limb gore's: QC VR_Limb_Cut, VR_Decap_Cut);
// the pelvis, spine or chest crushed, or vr_ragdoll_crush_whole of the body's mass at once, gibs the whole body. A
// loose piece (the grunt's shotgun) is never one. The QC decides what each monster allows (QC VR_Crush_Ragdoll).

#include "vr_box3d_internal.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "vr_region_shared.h"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace box3d::detail
{
namespace
{
constexpr float crushOppose = 0.7f; // the two faces' normals: dot under minus this (within about 45 degrees of head on)
constexpr float crushClosing = 4.f; // units/s: the two sides closing on the part at least this fast
constexpr float crushRearm = -0.5f; // s: a part whose crush was handed to the QC waits this long before it counts again
constexpr int   crushContactsMost = 16; // a part's contacts looked at

// One side of a squeeze: a level contact on a part.
struct CrushSide
{
    glm::vec3 n{0.f};       // its face's normal, into the part
    glm::vec3 at{0.f};      // its deepest point (units)
    float     depth{0.f};   // units sunk into the part (0: only touching, or speculative)
    float     closing{0.f}; // units/s: its brush's speed into the part (the world: 0)
    int       num{0};       // its edict (0 the world)
    bool      brush{false}; // a brush entity's
};

// The squeeze of a part now (crushed): the two sides' depths and closing speed, the brush's side's point and push.
struct Squeeze
{
    bool      on{false};
    float     depth{0.f}, closing{0.f};
    glm::vec3 at{0.f};  // midway between the two sides' points
    glm::vec3 dir{0.f}; // the brush's push (into the part)
    int       mover{0};
};

// `going`: a squeeze already begun on it (the brush need not be closing still, only not drawing back).
[[nodiscard]] Squeeze squeezeOf(b3BodyId body, bool going)
{
    za::Array<b3ContactData, crushContactsMost> contacts{};
    const int count = b3Body_GetContactData(body, contacts.data(), static_cast<int>(contacts.size()));
    za::Array<CrushSide, crushContactsMost> sides;
    int                                     n        = 0;
    bool                                    anyMover = false;
    for (int i = 0; i < count; i++)
    {
        const b3ContactData& c     = contacts[static_cast<za::SizeT>(i)];
        const bool           isA   = B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), body);
        const b3ShapeId      other = isA ? c.shapeIdB : c.shapeIdA;
        const za::U64        cat   = b3Shape_GetFilter(other).categoryBits;
        if ((cat & (catWorld | catMover)) == 0u)
        {
            continue;
        }
        for (int k = 0; k < c.manifoldCount; k++)
        {
            const b3Manifold& mf      = c.manifolds[k];
            float             least   = 0.f;
            int               deepest = -1;
            for (int q = 0; q < mf.pointCount; q++)
            {
                if (mf.points[q].separation < least)
                {
                    least   = mf.points[q].separation;
                    deepest = q;
                }
            }
            if (deepest < 0)
            {
                continue; // (touching, or a speculative point: no squeeze from it)
            }
            const b3ManifoldPoint& p = mf.points[deepest];
            CrushSide              s{};
            s.n                = (isA ? -1.f : 1.f) * glmv(mf.normal); // (from A to B: into the part when it is B)
            const b3Vec3 point = b3Add(b3Body_GetWorldCenter(body), isA ? p.anchorA : p.anchorB);
            s.at               = world->toU(point);
            s.depth            = -least * world->m2u;
            s.num              = numOf(other);
            if (cat & catMover)
            {
                s.brush           = true;
                const b3BodyId mb = b3Shape_GetBody(other);
                if (b3Body_GetType(mb) != b3_staticBody)
                {
                    s.closing = glm::dot(world->toU(b3Body_GetWorldPointVelocity(mb, point)), s.n);
                }
                anyMover = true;
            }
            sides[static_cast<za::SizeT>(n++)] = s;
            if (n == crushContactsMost)
            {
                break;
            }
        }
        if (n == crushContactsMost)
        {
            break;
        }
    }
    Squeeze best{};
    if (!anyMover || n < 2)
    {
        return best;
    }
    for (int i = 0; i < n; i++)
    {
        const CrushSide& a = sides[static_cast<za::SizeT>(i)];
        for (int j = i + 1; j < n; j++)
        {
            const CrushSide& b = sides[static_cast<za::SizeT>(j)];
            if ((!a.brush && !b.brush) || glm::dot(a.n, b.n) > -crushOppose)
            {
                continue;
            }
            const float closing = a.closing + b.closing;
            const float depth   = a.depth + b.depth;
            if (closing < (going ? -crushClosing : crushClosing) || depth <= best.depth)
            {
                continue;
            }
            const CrushSide& pusher = (a.closing > b.closing || (a.closing == b.closing && a.brush)) ? a : b;
            best.on                 = true;
            best.depth              = depth;
            best.closing            = closing;
            best.at                 = (a.at + b.at) * 0.5f;
            best.dir                = pusher.n;
            best.mover              = pusher.num;
        }
    }
    return best;
}

// Whether bone `b` is the trunk's core (the pelvis, the spine, the chest: crushed, the whole body gibs).
[[nodiscard]] bool trunkCore(const ragdoll::Rig& rig, int b)
{
    const ragdoll::Bone& bone = rig.bones[b];
    if (bone.joint == ragdoll::Joint::Root || bone.parent < 0)
    {
        return true;
    }
    return !ragdoll::limbJoint(rig, b) && b != rig.head && ragdoll::boneRegion(bone) == VR_REGION_BODY &&
           ZA_STRNCMP(bone.name, "neck", 4) != 0 && ZA_STRNCMP(bone.name, "clavicle", 8) != 0;
}

// Joint `j`'s place now (units): its own part's turn and place on its rest pivot.
[[nodiscard]] glm::vec3 jointAt(const RagdollBodies& r, int j)
{
    const b3WorldTransform x = b3Body_GetTransform(r.body[static_cast<za::SizeT>(j)]);
    return fromB3(x.q) * (r.rig->bones[j].pivot * r.scale) + world->toU(x.p);
}

// The joint a crush of part `b` at `at` cuts: the nearest of its own joint and its children's (a limb's, or the head's;
// none cut yet); none of those: its nearest limb ancestor's. -1: nothing to cut (a loose piece, or up to the trunk).
[[nodiscard]] int crushJoint(const RagdollBodies& r, int b, const glm::vec3& at)
{
    const ragdoll::Rig& rig  = *r.rig;
    const za::U32       head = ragdoll::headBones(rig);
    if (rig.bones[b].joint == ragdoll::Joint::Loose ||
        (ragdoll::boneRegion(rig.bones[b]) == VR_REGION_NONE && !ragdoll::limbJoint(rig, b)))
    {
        return -1; // (a loose piece, a weapon welded in a hand: never the hand's cut)
    }
    if (head & (1u << b))
    {
        return rig.head; // (the head, or a bone on it: a jaw)
    }
    const auto cuttable = [&](int j)
    {
        return j > 0 && j < r.count && !(r.cut & (1u << j)) && rig.bones[j].joint != ragdoll::Joint::Loose &&
               (j == rig.head || ragdoll::limbJoint(rig, j));
    };
    int        best     = -1;
    float      bestD    = 1e30f;
    const auto consider = [&](int j)
    {
        const float d = glm::distance(jointAt(r, j), at);
        if (d < bestD)
        {
            bestD = d;
            best  = j;
        }
    };
    if (cuttable(b))
    {
        consider(b);
    }
    for (int c = b + 1; c < r.count; c++)
    {
        if (rig.bones[c].parent == b && cuttable(c))
        {
            consider(c);
        }
    }
    if (best >= 0)
    {
        return best;
    }
    for (int a = rig.bones[b].parent; a > 0 && !trunkCore(rig, a); a = rig.bones[a].parent)
    {
        if (cuttable(a))
        {
            return a;
        }
    }
    return -1;
}

// One crush for the QC (callCrushes): its ragdoll's edict, the brush, the joint (-1: the whole body), where and the push.
struct Crush
{
    int       num{0};
    int       mover{0};
    int       joint{-1};
    glm::vec3 at{0.f};
    glm::vec3 dir{0.f};
};
constexpr int                 crushesMost = 32;
za::Array<Crush, crushesMost> crushes{};      // seat-shared: server-side (the Box3D step), no seat's
int                           crushCount = 0; // seat-shared: server-side (the Box3D step), no seat's

// The ragdolls' parts that the brushes which moved this frame touch (RagdollBodies::brushTouched). A squeeze begins
// only on one of them: it needs a brush going into the part at crushClosing at least.
void noteBrushTouches()
{
    for (RagdollBodies& r : world->ragdolls)
    {
        r.brushTouched = 0u;
    }
    za::Vector<b3ContactData>& contacts = scratch.moverContacts;
    for (const int num : world->brushesMoved)
    {
        const b3BodyId brush = world->slots[static_cast<za::SizeT>(num)].body;
        if (B3_IS_NULL(brush) || !b3Body_IsValid(brush))
        {
            continue;
        }
        // (every contact of it: a part left out would never be crushed)
        contacts.resize(static_cast<za::SizeT>(b3Body_GetContactCapacity(brush)));
        const int count = b3Body_GetContactData(brush, contacts.data(), static_cast<int>(contacts.size()));
        for (int i = 0; i < count; i++)
        {
            const b3ContactData& c     = contacts[static_cast<za::SizeT>(i)];
            const b3ShapeId      other = B3_ID_EQUALS(b3Shape_GetBody(c.shapeIdA), brush) ? c.shapeIdB : c.shapeIdA;
            const int            n     = numOf(other);
            if (n <= 0 || n >= static_cast<int>(world->slots.size()) || world->slots[n].ragdoll < 0)
            {
                continue;
            }
            RagdollBodies& r    = world->ragdolls[static_cast<za::SizeT>(world->slots[n].ragdoll)];
            const b3BodyId part = b3Shape_GetBody(other);
            for (int b = 0; b < r.count; b++)
            {
                if (B3_ID_EQUALS(r.body[static_cast<za::SizeT>(b)], part))
                {
                    r.brushTouched |= 1u << b;
                    break;
                }
            }
        }
    }
}

void addCrush(const Crush& c)
{
    for (int i = 0; i < crushCount; i++)
    {
        const Crush& o = crushes[static_cast<za::SizeT>(i)];
        if (o.num == c.num && (o.joint == c.joint || o.joint < 0))
        {
            return; // (the same cut, or the whole body already)
        }
    }
    if (crushCount < crushesMost)
    {
        crushes[static_cast<za::SizeT>(crushCount++)] = c;
    }
}
} // namespace

void noteCrushes(float dt)
{
    crushCount = 0;
    if (vr_ragdoll_crush.value <= 0.f)
    {
        return;
    }
    const float needDepth  = za::max(vr_ragdoll_crush_depth.value, 0.1f);
    const float needTime   = za::max(vr_ragdoll_crush_time.value, 0.f);
    const float wholeShare = vr_ragdoll_crush_whole.value > 0.f ? vr_ragdoll_crush_whole.value : 2.f;
    noteBrushTouches();
    for (RagdollBodies& r : world->ragdolls)
    {
        if (r.num <= 0 || !r.rig)
        {
            continue;
        }
        // (a part squeezed or rearming goes on whatever touches it)
        if (r.brushTouched == 0u &&
            !za::anyOf(r.crushFor.begin(), r.crushFor.begin() + r.count, [](float held) { return held != 0.f; }))
        {
            continue;
        }
        float                               crushedMass = 0.f;
        bool                                trunk       = false;
        za::Array<Crush, ragdoll::maxBones> parts;
        int                                 partCount = 0;
        for (int b = 0; b < r.count; b++)
        {
            float& held = r.crushFor[static_cast<za::SizeT>(b)];
            if (partCut(r, b))
            {
                held = 0.f;
                continue;
            }
            if (held < 0.f)
            {
                held = za::min(held + dt, 0.f); // (rearming after a crush handed on)
                continue;
            }
            if (held == 0.f && !(r.brushTouched & (1u << b)))
            {
                continue;
            }
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            if (!b3Body_IsAwake(body)) // (a brush moving into it wakes it)
            {
                if (held > 0.f && vr_debug_ragdoll.value >= 2.f)
                {
                    Con_Printf("ragdoll crush: %d part %d (%s) let go after %.3f s (asleep)\n",
                               r.num,
                               b,
                               r.rig->bones[b].name,
                               held);
                }
                held = 0.f;
                continue;
            }
            const Squeeze sq = squeezeOf(body, held > 0.f);
            if (!sq.on || sq.depth < needDepth)
            {
                if (held > 0.f && vr_debug_ragdoll.value >= 2.f)
                {
                    Con_Printf("ragdoll crush: %d part %d (%s) let go after %.3f s (%s, %.1f units deep, closing %.0f u/s)\n",
                               r.num,
                               b,
                               r.rig->bones[b].name,
                               held,
                               sq.on ? "too shallow" : "no squeeze",
                               sq.depth,
                               sq.closing);
                }
                held = 0.f;
                continue;
            }
            held += dt;
            if (vr_debug_ragdoll.value >= 2.f)
            {
                Con_Printf("ragdoll crush: %d part %d (%s) squeezed by %d: %.1f units deep, closing %.0f u/s, %.3f s\n",
                           r.num,
                           b,
                           r.rig->bones[b].name,
                           sq.mover,
                           sq.depth,
                           sq.closing,
                           held);
            }
            if (held < needTime)
            {
                continue;
            }
            held = crushRearm;
            crushedMass += b3Body_GetMass(body);
            if (trunkCore(*r.rig, b))
            {
                trunk = true;
            }
            Crush c{};
            c.num                                      = r.num;
            c.mover                                    = sq.mover;
            c.joint                                    = trunk ? -1 : crushJoint(r, b, sq.at);
            c.at                                       = sq.at;
            c.dir                                      = sq.dir;
            parts[static_cast<za::SizeT>(partCount++)] = c;
        }
        if (partCount == 0)
        {
            continue;
        }
        float mass = 0.f;
        for (int b = 0; b < r.count; b++)
        {
            if (!partCut(r, b))
            {
                mass += b3Body_GetMass(r.body[static_cast<za::SizeT>(b)]);
            }
        }
        if (trunk || (mass > 0.f && crushedMass >= wholeShare * mass))
        {
            Crush c = parts[0];
            for (int i = 0; i < partCount; i++)
            {
                if (parts[static_cast<za::SizeT>(i)].joint < 0)
                {
                    c = parts[static_cast<za::SizeT>(i)];
                }
            }
            c.joint = -1;
            addCrush(c);
            continue;
        }
        for (int i = 0; i < partCount; i++)
        {
            if (parts[static_cast<za::SizeT>(i)].joint >= 0)
            {
                addCrush(parts[static_cast<za::SizeT>(i)]);
            }
        }
    }
}

// The frame's crushes to QC's VR_Crush_Ragdoll(entity m, entity mover, float joint, vector at, vector dir): joint -1
// the whole body.
void callCrushes()
{
    const func_t fn = qvr::progs::bindings().Crush_Ragdoll;
    for (int i = 0; i < crushCount; i++)
    {
        const Crush& c = crushes[static_cast<za::SizeT>(i)];
        if (!fn || c.num >= qcvm->num_edicts || c.mover >= qcvm->num_edicts)
        {
            continue;
        }
        edict_t* ent = EDICT_NUM(c.num);
        if (ent->free || world->slots[c.num].ragdoll < 0)
        {
            continue; // (gibbed or gone by an earlier one this frame)
        }
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll crush: %d %s %s by %d %s at %.0f %.0f %.0f\n",
                       c.num,
                       PR_GetString(ent->v.classname),
                       c.joint < 0
                           ? "whole body"
                           : world->ragdolls[static_cast<za::SizeT>(world->slots[c.num].ragdoll)].rig->bones[c.joint].name,
                       c.mover,
                       PR_GetString(EDICT_NUM(c.mover)->v.classname),
                       c.at.x,
                       c.at.y,
                       c.at.z);
        }
        QcCallGuard guard;
        pr_global_struct->time = qcvm->time;
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(ent);
        G_INT(OFS_PARM1)       = EDICT_TO_PROG(EDICT_NUM(c.mover));
        G_FLOAT(OFS_PARM2)     = static_cast<float>(c.joint);
        G_FLOAT(OFS_PARM3 + 0) = c.at.x;
        G_FLOAT(OFS_PARM3 + 1) = c.at.y;
        G_FLOAT(OFS_PARM3 + 2) = c.at.z;
        G_FLOAT(OFS_PARM4 + 0) = c.dir.x;
        G_FLOAT(OFS_PARM4 + 1) = c.dir.y;
        G_FLOAT(OFS_PARM4 + 2) = c.dir.z;
        PR_ExecuteProgram(fn);
    }
    crushCount = 0;
}
} // namespace box3d::detail
