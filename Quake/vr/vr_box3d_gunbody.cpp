#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_progs.hpp"
// vr_box3d_gunbody.cpp -- Gun Collides With Owner (vr_knockdown_gun_collide; his note 2026-12-01: "a knocked down enemy
// holding a gun has its gun penetrate its body"): a knocked-down or staggering armed humanoid's held weapon (QC's
// vr_ag_weapon entity, drawn on its ragdoll's hand) as a box shape on that hand's part, where the weapon is as the
// ragdoll is made, meeting the body's own torso, head, legs and upper arms (gunMeets) and nothing else: not the hands
// and forearms that hold it, not the level, props, other bodies or queries (catGun). A grunt's or enforcer's own gun
// (its rig's loose piece, welded in its hand) meets the same parts (looseMeets). Off: the loose piece meets the torso
// and head only, as before, and no box is made.

#include "vr_box3d.hpp"
#include "vr_box3d_internal.hpp"
#include "vr_agarms.hpp"
#include "vr_hitreact.hpp"
#include "vr_region_shared.h"
#include "vr_view.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace box3d::detail
{
namespace
{
constexpr float gunShrink = 0.85f; // its box a little inside the weapon model's bounds (every frame's; its rounded stock)
constexpr float gunThin  = 0.75f; // units: its box's least half size
constexpr float gunNear  = 40.f;  // units: a weapon farther than this from the hand's part is not held by it (yet)
constexpr int   heldFx   = 128;   // QC VR_AG_EF_HELD: a weapon in a monster's hand
constexpr float gunRefit = 0.25f; // units: its box remade on the drawn hand when a corner is this far off it

[[nodiscard]] bool gunOn(const RagdollBodies& r, int side)
{
    const za::SizeT i = static_cast<za::SizeT>(side);
    return B3_IS_NON_NULL(r.gun[i]) && b3Shape_IsValid(r.gun[i]) && r.gunPart[i] >= 0 && r.gunPart[i] < r.count;
}

// The weapon `ent` holds in field `ofs` (QC .vr_ag_prop, .vr_ag_prop2), nullptr none: its own, in its hand.
[[nodiscard]] edict_t* heldWeapon(edict_t* ent, int ofs)
{
    if (ofs < 0 || !sv.qcvm.edicts)
    {
        return nullptr;
    }
    edict_t* p = PROG_TO_EDICT(fieldInt(ent, ofs));
    if (!p || p == sv.qcvm.edicts || p->free || PROG_TO_EDICT(p->v.owner) != ent ||
        (static_cast<int>(p->v.effects) & heldFx) == 0 || ZA_STRCMP(PR_GetString(p->v.classname), "vr_ag_weapon") != 0)
    {
        return nullptr;
    }
    return p;
}

[[nodiscard]] const qmodel_t* aliasOf(const edict_t* e)
{
    const int       mi = static_cast<int>(e->v.modelindex);
    const qmodel_t* m  = mi > 0 && mi < MAX_MODELS ? sv.models[mi] : nullptr;
    return m && m->type == mod_alias ? m : nullptr;
}

// Weapon `p`'s frame (world: its origin, units, and its turn) as its entity has it (an alias model's angles: pitch
// negated).
void weaponFrame(const edict_t* p, glm::vec3& origin, glm::quat& turn)
{
    vec3_t a{-p->v.angles[0], p->v.angles[1], p->v.angles[2]}, f, r, u;
    AngleVectors(a, f, r, u);
    const glm::mat3 m{glm::vec3{f[0], f[1], f[2]}, -glm::vec3{r[0], r[1], r[2]}, glm::vec3{u[0], u[1], u[2]}};
    origin = glm::vec3{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
    turn   = glm::normalize(glm::quat_cast(m));
}

// Weapon `p`'s box in its own frame: its middle and half sizes (units), its model's bounds shrunk.
void weaponBox(const qmodel_t* m, glm::vec3& mid, glm::vec3& half)
{
    const glm::vec3 lo{m->mins[0], m->mins[1], m->mins[2]}, hi{m->maxs[0], m->maxs[1], m->maxs[2]};
    mid  = (lo + hi) * 0.5f;
    half = glm::max((hi - lo) * (0.5f * gunShrink), glm::vec3{gunThin});
}

// Weapon `p` (model `wm`)'s box in the frame of part body `body`: `xf` its middle and turn there, `h` its half sizes
// (metres). False: the weapon farther from the part than a hand holds it (`scale`: the body's).
[[nodiscard]] bool box3dGunbodyLocalBox(b3BodyId body, const edict_t* p, const qmodel_t* wm, float scale, b3Transform& xf, glm::vec3& h)
{
    glm::vec3 origin, mid, half;
    glm::quat turn;
    weaponFrame(p, origin, turn);
    weaponBox(wm, mid, half);
    if (glm::distance(world->toU(b3Body_GetPosition(body)), origin) > gunNear * scale)
    {
        return false;
    }
    const glm::quat local = glm::normalize(glm::inverse(fromB3(b3Body_GetRotation(body))) * turn);
    xf                    = b3Transform{b3Body_GetLocalPoint(body, world->toM(origin + turn * mid)), toB3(local)};
    h                     = half / world->m2u;
    return true;
}

// The parts of its own body a held weapon meets: torso, head, legs, upper arms (not a hand, a forearm, a loose piece, a
// tail or a wing).
[[nodiscard]] bool weaponMeetsPart(const RagdollBodies& r, int part)
{
    if (part < 0 || part >= r.count || partCut(r, part))
    {
        return false;
    }
    const ragdoll::Bone& b = r.rig->bones[part];
    if (b.joint == ragdoll::Joint::Loose)
    {
        return false;
    }
    // (Not a clavicle: the shoulder a long gun is shouldered on, the arm's root.)
    const int region = ragdoll::boneRegion(b);
    return (region == VR_REGION_BODY && ZA_STRNCMP(b.name, "clavicle", 8) != 0) || region == VR_REGION_HEAD ||
           region == VR_REGION_LEG || (region == VR_REGION_ARM && !ZA_STRNCMP(b.name, "upperarm", 8));
}

// A gun shape: the box (half sizes `h`, metres) at `xf` in hand part body `body` of ragdoll `num`.
[[nodiscard]] b3ShapeId makeGunShape(b3BodyId body, int num, float friction, const b3Transform& xf, const glm::vec3& h)
{
    const b3BoxHull box      = b3MakeTransformedBoxHull(h.x, h.y, h.z, xf);
    b3ShapeDef      sd       = shapeDef(num, catGun, catCorpse | gunLevelMask);
    sd.enableCustomFiltering = true; // (shouldCollide: gunMeets)
    sd.enablePreSolveEvents  = true; // (selfTouches: a stagger's, a get-up's, a reach's, a deep overlap's)
    sd.baseMaterial.friction = friction;
    sd.density               = 0.f; // (the hand weighs and turns as before)
    return b3CreateHullShape(body, &sd, &box.base);
}

// The farthest two placings `a` and `b` (in one body: metres) of a box (half sizes `h`, metres) put any of its corners
// apart (units).
[[nodiscard]] float boxDrift(const b3Transform& a, const b3Transform& b, const glm::vec3& h)
{
    float most = 0.f;
    for (int c = 0; c < 8; c++)
    {
        const b3Vec3 corner{(c & 1) ? h.x : -h.x, (c & 2) ? h.y : -h.y, (c & 4) ? h.z : -h.z};
        const b3Vec3 d = b3Sub(b3Add(a.p, b3RotateVector(a.q, corner)), b3Add(b.p, b3RotateVector(b.q, corner)));
        most           = za::max(most, b3Length(d));
    }
    return most * world->m2u;
}

// Ragdoll `r`'s weapon on `side` placed as its hand is drawn on the latest step (hitreact::ragdollWeaponStep): `xf` its
// box's place in its hand part's body (metres). False: not known (the shape stays where it is).
[[nodiscard]] bool fittedBox(const RagdollBodies& r, edict_t* ent, int side, b3Transform& xf)
{
    const za::SizeT i  = static_cast<za::SizeT>(side);
    const edict_t*  p  = r.gunProp[i] > 0 && r.gunProp[i] < sv.qcvm.num_edicts ? EDICT_NUM(r.gunProp[i]) : nullptr;
    const qmodel_t* wm = p && !p->free ? aliasOf(p) : nullptr;
    rigpose::Rigid  w;
    if (!wm || !qvr::hitreact::ragdollWeaponStep(r.num, modelOf(ent), wm, side, r.scale, w))
    {
        return false;
    }
    glm::vec3 mid, half;
    weaponBox(wm, mid, half);
    const b3BodyId body = r.body[static_cast<za::SizeT>(r.gunPart[i])];
    xf                  = b3Transform{b3Body_GetLocalPoint(body, world->toM(w.pos + w.rot * mid)),
                                      toB3(glm::normalize(glm::inverse(fromB3(b3Body_GetRotation(body))) * w.rot))};
    return true;
}

constexpr float levelProbe     = 0.25f; // units: levelPointDepth's step
constexpr float levelProbeMost = 16.f;  // units: and the most it looks

// How deep (units) world point `at` is in the level's solid (the world's BSP; 0 in the open): the shortest way out
// along the six axes, levelProbeMost at most.
[[nodiscard]] float levelPointDepth(const glm::vec3& at)
{
    vec3_t p{at.x, at.y, at.z};
    if (SV_PointContents(p) != CONTENTS_SOLID)
    {
        return 0.f;
    }
    float best = levelProbeMost;
    for (int axis = 0; axis < 6; axis++)
    {
        glm::vec3 dir{0.f};
        dir[axis / 2] = (axis & 1) ? -1.f : 1.f;
        for (float t = levelProbe; t < best; t += levelProbe)
        {
            const glm::vec3 q = at + dir * t;
            vec3_t          qp{q.x, q.y, q.z};
            if (SV_PointContents(qp) != CONTENTS_SOLID)
            {
                best = t;
                break;
            }
        }
    }
    return best;
}

// How deep (units) a box (world: its middle and turn; half sizes, units) lies in the level: the deepest of
// (2 n + 1)^3 points through it (n 2: the tests' 5 x 5 x 5; 1: the refit's 3 x 3 x 3).
[[nodiscard]] float boxLevelDepth(const glm::vec3& mid, const glm::quat& turn, const glm::vec3& half, int n = 2)
{
    float deepest = 0.f;
    for (int x = -n; x <= n; x++)
    {
        for (int y = -n; y <= n; y++)
        {
            for (int z = -n; z <= n; z++)
            {
                const glm::vec3 grid{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
                deepest = za::max(deepest, levelPointDepth(mid + turn * (half * (grid / static_cast<float>(n)))));
            }
        }
    }
    return deepest;
}

// How deep world point `at` (metres) lies in shape `shape` (metres; 0 outside): a hull's planes, a capsule's radius.
[[nodiscard]] float pointDepth(b3ShapeId shape, b3Pos at)
{
    const b3Vec3 p = b3Body_GetLocalPoint(b3Shape_GetBody(shape), at);
    switch (b3Shape_GetType(shape))
    {
        case b3_hullShape:
        {
            const b3HullData* hull   = b3Shape_GetHull(shape);
            const b3Plane*    planes = b3GetHullPlanes(hull);
            float             most   = -1e30f;
            for (int i = 0; i < hull->faceCount; i++)
            {
                most = za::max(most, b3Dot(planes[i].normal, p) - planes[i].offset);
            }
            return za::max(-most, 0.f);
        }
        case b3_capsuleShape:
        {
            const b3Capsule c  = b3Shape_GetCapsule(shape);
            const b3Vec3    d  = b3Sub(c.center2, c.center1);
            const float     dd = b3Dot(d, d);
            const float     t  = dd > 0.f ? za::clamp(b3Dot(b3Sub(p, c.center1), d) / dd, 0.f, 1.f) : 0.f;
            return za::max(c.radius - b3Length(b3Sub(p, b3MulAdd(c.center1, t, d))), 0.f);
        }
        default:
            return 0.f;
    }
}
} // namespace

b3AABB partBox(const RagdollBodies& r, int part)
{
    const b3BodyId body = r.body[static_cast<za::SizeT>(part)];
    if (part != r.gunPart[0] && part != r.gunPart[1])
    {
        return b3Body_ComputeAABB(body);
    }
    za::Array<b3ShapeId, maxBodyShapes> shapes{};
    const int                           n = b3Body_GetShapes(body, shapes.data(), static_cast<int>(shapes.size()));
    b3AABB                              box{};
    bool                                any = false;
    for (int k = 0; k < n; k++)
    {
        const b3ShapeId shape = shapes[static_cast<za::SizeT>(k)];
        if (b3Shape_GetFilter(shape).categoryBits & catGun)
        {
            continue;
        }
        box = any ? b3AABB_Union(box, b3Shape_GetAABB(shape)) : b3Shape_GetAABB(shape);
        any = true;
    }
    return any ? box : b3Body_ComputeAABB(body);
}

bool hasGuns(const RagdollBodies& r)
{
    return gunOn(r, 0) || gunOn(r, 1);
}

bool ragdollSecondGrip(const RagdollBodies& r, int& part, glm::vec3& at)
{
    part = gunOn(r, 0) ? r.gunPart[0] : -1;
    if (part < 0 || gunOn(r, 1) || r.gunProp[0] <= 0 || r.gunProp[0] >= sv.qcvm.num_edicts)
    {
        return false;
    }
    const edict_t*  p  = EDICT_NUM(r.gunProp[0]);
    const qmodel_t* wm = p->free ? nullptr : aliasOf(p);
    glm::vec3       second, mid, half;
    int             type = 0;
    if (!wm || !qvr::view::secondGrip(const_cast<qmodel_t*>(wm), second, type) || type != 1)
    {
        return false;
    }
    // (The weapon's frame by its box: the box's middle and turn on its hand's part, the second grip from that middle.)
    weaponBox(wm, mid, half);
    const b3BodyId  body = r.body[static_cast<za::SizeT>(part)];
    const b3Vec3    c    = b3Body_GetWorldPoint(body, r.gunLocal[0].p);
    const glm::quat turn = fromB3(b3Body_GetRotation(body)) * fromB3(r.gunLocal[0].q);
    at                   = glm::vec3{c.x, c.y, c.z} + turn * ((second - mid) / world->m2u);
    return true;
}

bool gunMeets(const RagdollBodies& r, int part)
{
    return vr_knockdown_gun_collide.value != 0.f && weaponMeetsPart(r, part);
}

bool looseMeets(const RagdollBodies& r, int part)
{
    return vr_knockdown_gun_collide.value != 0.f && !hasGuns(r) && weaponMeetsPart(r, part);
}

void createRagdollGuns(RagdollBodies& r, edict_t* ent, int num, const Slot& s)
{
    for (int side = 0; side < 2; side++)
    {
        r.gun[static_cast<za::SizeT>(side)]     = b3_nullShapeId;
        r.gunPart[static_cast<za::SizeT>(side)] = -1;
        r.gunProp[static_cast<za::SizeT>(side)] = 0;
    }
    const qmodel_t* model = modelOf(ent);
    // (corpsegun: a dead one's too, while it still holds its gun (deathgun: vr_armedgrunt_deathgun.cpp), knocked down
    // first or not.)
    if (!(r.knocked || ent->v.health <= 0.f) || vr_knockdown_gun_collide.value == 0.f || !r.rig || !model)
    {
        return;
    }
    for (const int ofs : {fields().vr_ag_prop, fields().vr_ag_prop2})
    {
        edict_t*        p  = heldWeapon(ent, ofs);
        const qmodel_t* wm = p ? aliasOf(p) : nullptr;
        if (!wm)
        {
            continue;
        }
        const int      side = fieldFloatOr(p, fields().vr_ag_left, 0.f) != 0.f ? 1 : 0;
        rigpose::Rigid grip;
        int            hand = -1;
        if (gunOn(r, side) || !qvr::agarms::ragdollGrip(model, side, grip, hand) || hand < 0 || hand >= r.count ||
            r.rig->bones[hand].joint == ragdoll::Joint::Loose || partCut(r, hand))
        {
            continue;
        }
        // On the hand's part where the weapon is now (the server's weapon: on its drawn hand, QC VR_AG_RagProp);
        // refitted to the hand as drawn after each step (fitRagdollGuns).
        const b3BodyId body = r.body[static_cast<za::SizeT>(hand)];
        b3Transform    xf;
        glm::vec3      h;
        if (!box3dGunbodyLocalBox(body, p, wm, r.scale, xf, h))
        {
            continue; // (not on this hand: a weapon left where the standing body held it)
        }
        const glm::vec3 half = h * world->m2u;
        const za::SizeT i    = static_cast<za::SizeT>(side);
        r.gun[i]             = makeGunShape(body, num, s.corpseFriction, xf, h);
        r.gunPart[i]         = hand;
        r.gunLocal[i]        = xf;
        r.gunHalf[i]         = h;
        r.gunProp[i]         = NUM_FOR_EDICT(p);
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("gunbody: %d's weapon %d (side %d) a %.0f x %.0f x %.0f box on its %s\n",
                       num,
                       r.gunProp[i],
                       side,
                       half.x * 2.f,
                       half.y * 2.f,
                       half.z * 2.f,
                       r.rig->bones[hand].name);
        }
    }
}

void updateRagdollGuns(RagdollBodies& r, edict_t* ent)
{
    for (int side = 0; side < 2; side++)
    {
        const za::SizeT i = static_cast<za::SizeT>(side);
        if (B3_IS_NULL(r.gun[i]))
        {
            continue;
        }
        const bool valid = gunOn(r, side) && !partCut(r, r.gunPart[i]);
        bool       held  = false;
        for (const int ofs : {fields().vr_ag_prop, fields().vr_ag_prop2})
        {
            edict_t* p = heldWeapon(ent, ofs);
            held       = held || (p && NUM_FOR_EDICT(p) == r.gunProp[i]);
        }
        // (Kept through its death while its dead hand holds it: deathgun's hold, then its drop takes it off.)
        if (valid && (r.knocked || ent->v.health <= 0.f) && held)
        {
            continue;
        }
        if (valid)
        {
            b3DestroyShape(r.gun[i], true);
        }
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("gunbody: %d's weapon %d box off (%s)\n",
                       r.num,
                       r.gunProp[i],
                       !valid  ? "its hand gone"
                       : !held ? (ent->v.health <= 0.f ? "let go of, dead" : "not held")
                               : "up");
        }
        r.gun[i]     = b3_nullShapeId;
        r.gunPart[i] = -1;
        r.gunProp[i] = 0;
    }
}

void fitRagdollGuns(RagdollBodies& r, edict_t* ent, const Slot& s)
{
    for (int side = 0; side < 2; side++)
    {
        const za::SizeT i = static_cast<za::SizeT>(side);
        b3Transform     xf;
        if (!gunOn(r, side) || !fittedBox(r, ent, side, xf))
        {
            continue;
        }
        // (Remade only past the tolerance: a new shape's contacts begin again, without their last step's push.)
        const float drift = boxDrift(xf, r.gunLocal[i], r.gunHalf[i]);
        if (drift <= gunRefit)
        {
            continue;
        }
        const b3BodyId body = r.body[static_cast<za::SizeT>(r.gunPart[i])];
        // corpsegun: never refitted deeper into the level than it is (a wall, the floor): the shape there kept its
        // contacts and held the hand out; remade in the wall (the drawn hand up to 40 units off in a fall), it had none
        // and stayed in (a rocket launcher 16 units into the wall for half a second).
        const glm::vec3 half  = r.gunHalf[i] * world->m2u;
        const glm::quat rot   = fromB3(b3Body_GetRotation(body));
        const float     now   = boxLevelDepth(world->toU(b3Body_GetWorldPoint(body, r.gunLocal[i].p)),
                                              glm::normalize(rot * fromB3(r.gunLocal[i].q)),
                                              half,
                                              1);
        const float     there = boxLevelDepth(world->toU(b3Body_GetWorldPoint(body, xf.p)),
                                              glm::normalize(rot * fromB3(xf.q)),
                                              half,
                                              1);
        // (Nor while it rests on the level: remade, its contacts begin again without their warm start.)
        za::Array<b3ContactData, 4> touching{};
        const int                   n       = b3Shape_GetContactData(r.gun[i], touching.data(), 4);
        bool                        onLevel = false;
        for (int k = 0; k < n; k++)
        {
            const b3ContactData& c = touching[static_cast<za::SizeT>(k)];
            const b3ShapeId      o = B3_ID_EQUALS(c.shapeIdA, r.gun[i]) ? c.shapeIdB : c.shapeIdA;
            onLevel                = onLevel || (b3Shape_GetFilter(o).categoryBits & gunLevelMask) != 0;
        }
        if (there > now || onLevel)
        {
            continue;
        }
        b3DestroyShape(r.gun[i], false);
        r.gun[i]      = makeGunShape(body, r.num, s.corpseFriction, xf, r.gunHalf[i]);
        r.gunLocal[i] = xf;
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("gunbody: %d's weapon %d box refitted to its drawn hand (%.2f units off)\n", r.num, r.gunProp[i], drift);
        }
    }
}

} // namespace box3d::detail

namespace qvr::box3d
{
using namespace ::box3d::detail;

namespace
{
// How deep (units) a box (world: its middle and turn; half sizes, units) lies in ragdoll `r`'s torso and leg parts'
// shapes (its gun shapes not): the deepest of 5 x 5 x 5 points through it; `part` the part it is deepest in (-1 none).
[[nodiscard]] float boxDepth(const RagdollBodies& r, const glm::vec3& mid, const glm::quat& turn, const glm::vec3& half, int& part)
{
    float deepest = 0.f;
    part          = -1;
    for (int b = 0; b < r.count; b++)
    {
        const int region = partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose
                               ? VR_REGION_NONE
                               : ragdoll::boneRegion(r.rig->bones[b]);
        if ((region != VR_REGION_BODY && region != VR_REGION_LEG) || !ZA_STRNCMP(r.rig->bones[b].name, "clavicle", 8))
        {
            continue;
        }
        za::Array<b3ShapeId, maxBodyShapes> shapes{};
        const int n = b3Body_GetShapes(r.body[static_cast<za::SizeT>(b)], shapes.data(), static_cast<int>(shapes.size()));
        for (int k = 0; k < n; k++)
        {
            const b3ShapeId shape = shapes[static_cast<za::SizeT>(k)];
            if (b3Shape_GetFilter(shape).categoryBits & catGun)
            {
                continue;
            }
            for (int x = -2; x <= 2; x++)
            {
                for (int y = -2; y <= 2; y++)
                {
                    for (int z = -2; z <= 2; z++)
                    {
                        const glm::vec3 grid{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
                        const float     d = pointDepth(shape, world->toM(mid + turn * (half * (grid * 0.5f))));
                        if (d > deepest)
                        {
                            deepest = d;
                            part    = b;
                        }
                    }
                }
            }
        }
    }
    return deepest * world->m2u;
}

} // namespace

float ragdollGunLevelDepth(int num, int& guns, float& drawn)
{
    guns                   = 0;
    drawn                  = 0.f;
    const RagdollBodies* r = ragdollOf(num);
    edict_t*             e = num > 0 && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    if (!r || r->count < 1 || !e)
    {
        return -1.f;
    }
    for (const int ofs : {fields().vr_ag_prop, fields().vr_ag_prop2})
    {
        const edict_t*  p  = heldWeapon(e, ofs);
        const qmodel_t* wm = p ? aliasOf(p) : nullptr;
        if (!wm)
        {
            continue;
        }
        glm::vec3 origin, mid, half;
        glm::quat turn;
        weaponFrame(p, origin, turn);
        weaponBox(wm, mid, half);
        drawn = za::max(drawn, boxLevelDepth(origin + turn * mid, turn, half));
    }
    float deepest = 0.f;
    for (int side = 0; side < 2; side++)
    {
        if (!gunOn(*r, side))
        {
            continue;
        }
        guns++;
        const za::SizeT i    = static_cast<za::SizeT>(side);
        const b3BodyId  body = r->body[static_cast<za::SizeT>(r->gunPart[i])];
        const glm::vec3 mid  = world->toU(b3Body_GetWorldPoint(body, r->gunLocal[i].p));
        const glm::quat turn = glm::normalize(fromB3(b3Body_GetRotation(body)) * fromB3(r->gunLocal[i].q));
        const float     d    = boxLevelDepth(mid, turn, r->gunHalf[i] * world->m2u);
        deepest              = za::max(deepest, d);
        if (vr_knockdown_debug.value >= 3.f)
        {
            za::Array<b3ContactData, 8> touching{};
            const int                   n     = b3Shape_GetContactData(r->gun[i], touching.data(), 8);
            int                         level = 0;
            for (int k = 0; k < n; k++)
            {
                const b3ShapeId o = B3_ID_EQUALS(touching[static_cast<za::SizeT>(k)].shapeIdA, r->gun[i])
                                        ? touching[static_cast<za::SizeT>(k)].shapeIdB
                                        : touching[static_cast<za::SizeT>(k)].shapeIdA;
                level += (b3Shape_GetFilter(o).categoryBits & gunLevelMask) ? 1 : 0;
            }
            Con_Printf("gunbody: %d gun %d lvl %.2f hand %.2f v %.0f c %d/%d w %.2f\n",
                       num,
                       side,
                       d,
                       levelPointDepth(world->toU(b3Body_GetPosition(body))),
                       glm::length(glmv(b3Body_GetLinearVelocity(body))) * world->m2u,
                       level,
                       n,
                       drawn);
        }
    }
    return deepest;
}

float weaponGap(int num, const glm::vec3& at)
{
    const edict_t*  p  = num > 0 && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    const qmodel_t* wm = p && !p->free ? aliasOf(p) : nullptr;
    if (!wm)
    {
        return -1.f;
    }
    glm::vec3 origin;
    glm::quat turn;
    weaponFrame(p, origin, turn);
    const glm::vec3 lo{wm->mins[0], wm->mins[1], wm->mins[2]}, hi{wm->maxs[0], wm->maxs[1], wm->maxs[2]};
    const glm::vec3 local = glm::inverse(turn) * (at - origin) - (lo + hi) * 0.5f;
    return glm::length(glm::max(glm::abs(local) - (hi - lo) * 0.5f, glm::vec3{0.f}));
}

float ragdollGunDepth(int num, int& guns, float& drawn, float& drift)
{
    guns                   = 0;
    drawn                  = 0.f;
    drift                  = 0.f;
    const RagdollBodies* r = ragdollOf(num);
    edict_t*             e = num > 0 && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    if (!r || r->count < 1 || !e)
    {
        return -1.f;
    }
    // The weapons as the server has them (their entities: a frame behind the drawn ones), their boxes (weaponBox).
    for (const int ofs : {fields().vr_ag_prop, fields().vr_ag_prop2})
    {
        const edict_t*  p  = heldWeapon(e, ofs);
        const qmodel_t* wm = p ? aliasOf(p) : nullptr;
        if (!wm)
        {
            continue;
        }
        glm::vec3 origin, mid, half;
        glm::quat turn;
        weaponFrame(p, origin, turn);
        weaponBox(wm, mid, half);
        int part = -1;
        drawn    = za::max(drawn, boxDepth(*r, origin + turn * mid, turn, half, part));
    }
    // Its gun shapes: what meets the body.
    float deepest = 0.f;
    for (int side = 0; side < 2; side++)
    {
        if (!gunOn(*r, side))
        {
            continue;
        }
        guns++;
        const za::SizeT i = static_cast<za::SizeT>(side);
        // (How far it is off the weapon as drawn on its hand from the latest step: -1 not known.)
        b3Transform fit;
        drift                = drift < 0.f || !fittedBox(*r, e, side, fit)
                                   ? -1.f
                                   : za::max(drift, boxDrift(fit, r->gunLocal[i], r->gunHalf[i]));
        const b3BodyId  body = r->body[static_cast<za::SizeT>(r->gunPart[i])];
        const glm::vec3 mid  = world->toU(b3Body_GetWorldPoint(body, r->gunLocal[i].p));
        const glm::quat turn = glm::normalize(fromB3(b3Body_GetRotation(body)) * fromB3(r->gunLocal[i].q));
        int             part = -1;
        const float     d    = boxDepth(*r, mid, turn, r->gunHalf[i] * world->m2u, part);
        deepest              = za::max(deepest, d);
        if (vr_knockdown_debug.value >= 3.f)
        {
            Con_Printf("gunbody: %d's gun shape %d %.2f units in its %s (its entity %.2f; off the drawn hand's %.2f)\n",
                       num,
                       side,
                       d,
                       part >= 0 ? r->rig->bones[part].name : "-",
                       drawn,
                       drift);
        }
    }
    return deepest;
}

} // namespace qvr::box3d
