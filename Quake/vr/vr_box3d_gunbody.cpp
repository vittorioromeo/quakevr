#include "vr_ragdoll_server.hpp"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "server.h"
#include "console.h"
#include "host.h"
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
#include "vr_arm_bindings.hpp"
#include "vr_hitreact.hpp"
#include "vr_region_shared.h"
#include "vr_grip_geometry.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include "tunables/vr_tunables_raggoals.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace box3d::detail
{
namespace
{
constexpr float gunShrink = 0.85f; // its box a little inside the weapon model's bounds (every frame's; its rounded stock)
constexpr float gunThin      = 0.75f;  // units: its box's least half size
constexpr float gunCoreLeast = 0.004f; // m: its shape's least half size, as much of it as its body may take
constexpr float gunNear      = 40.f;   // units: a weapon farther than this from the hand's part is not held by it (yet)
constexpr int   heldFx       = 128;    // QC VR_AG_EF_HELD: a weapon in a monster's hand
constexpr float gunRefit     = 0.25f;  // units: its box remade on the drawn hand when a corner is this far off it
// corpsegun: units: a refit makes its box no deeper in the level than this (or than it is), nor than half its least
// half size (its middle near the triangles' planes, past which Box3D's mesh contacts leave it in, culled as back
// faces); the contacts push it out from there within a frame or two
constexpr float gunRefitDeep = 1.f;
constexpr float gunRefitStep = 8.f; // units: a refit moves its box's corners at most this far (a step's)
// corpsegun: its hand's part's continuous collision safety factor while it carries a gun shape (Box3D's default 0.5:
// a long gun swung into the floor at 140 units/s went 4 units in before its first contact; 0.1: swept against the level)
constexpr float gunSafety = 0.1f;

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
        (static_cast<int>(p->v.effects) & heldFx) == 0 || !qvr::entclass::is(p, qvr::entclass::Kind::AgWeapon))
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

// Ragdoll `r`'s weapon's friction: its corpse's on the level (`level`) and on its own body while it staggers; none on
// its own body while it aims, falls or lies, so that a shouldered gun slides out along it. (gunfriction: without it in
// a stagger too, a held knight's sword slid over its legs and it lost its stance, and a grunt's gun arm stayed a hand's
// width short of its off hand.)
[[nodiscard]] float gunFriction(const RagdollBodies& r, bool level)
{
    const bool staggers = r.active.on && r.active.stagger.on && !r.active.aim.on;
    return level || staggers ? world->slots[r.num].corpseFriction : 0.f;
}

// A gun shape: the box (half sizes `h`, metres) at `xf` in hand part body `body` of ragdoll `num`, `density` (kg/m^3).
// corpsegun: it weighs (vr_knockdown_gun_weight). Weightless (before), its contacts with the level held only the hand's
// own tiny mass and turn at the end of a 24-unit lever: Box3D's soft contacts scale with the mass they move, so the
// arm's drive and the body's weight pressed its far end into the floor (12-17 units deep with all four contact points
// alive) while the hand stayed out. Its weight and turn on the hand stiffen those contacts in proportion.
// `level`: it meets the level too (RagdollBodies::gunLevel), else only its own body (next's).
// `friction`: gunFriction's.
[[nodiscard]] b3ShapeId makeGunShape(
    b3BodyId           body,
    int                num,
    float              friction,
    const b3Transform& xf,
    const glm::vec3&   h,
    float              density,
    bool               level)
{
    const b3BoxHull box      = b3MakeTransformedBoxHull(h.x, h.y, h.z, xf);
    b3ShapeDef      sd       = shapeDef(num, catGun, catCorpse | (level ? gunLevelMask : 0));
    sd.enableCustomFiltering = true; // (shouldCollide: gunMeets)
    sd.enablePreSolveEvents  = true; // (selfTouches: a stagger's, a get-up's, a reach's, a deep overlap's)
    sd.baseMaterial.friction = friction;
    sd.density               = density;
    return b3CreateHullShape(body, &sd, &box.base);
}

// Ragdoll `r`'s gun shape's half sizes (metres) on side `i`: its weapon's box, less what it may go into its own body
// (gunGiven), its middle line always left; and its density, its mass the same.
[[nodiscard]] glm::vec3 gunSolid(const RagdollBodies& r, za::SizeT i)
{
    return glm::max(r.gunHalf[i] - glm::vec3{r.gunGiven[i]}, glm::min(r.gunHalf[i], glm::vec3{gunCoreLeast}));
}
[[nodiscard]] float gunSolidDensity(const RagdollBodies& r, za::SizeT i)
{
    const glm::vec3 &h = r.gunHalf[i], s = gunSolid(r, i);
    return r.gunDensity[i] * r.gunShare[i] * (h.x * h.y * h.z) / za::max(s.x * s.y * s.z, 1e-9f);
}

// Part `b`'s own joint (to its parent's part, a ball or a hinge), found on its body: r.joints is not set yet as the
// ragdoll's guns are made. Null: none.
[[nodiscard]] b3JointId ownJoint(const RagdollBodies& r, int b)
{
    const int parent = b >= 0 && b < r.count ? r.rig->bones[b].parent : -1;
    if (parent < 0 || parent >= r.count)
    {
        return b3_nullJointId;
    }
    const b3BodyId                          body = r.body[static_cast<za::SizeT>(b)];
    za::Array<b3JointId, ragdoll::maxBones> joints{};
    const int                               n = b3Body_GetJoints(body, joints.data(), static_cast<int>(joints.size()));
    for (int k = 0; k < n; k++)
    {
        const b3JointId   j    = joints[static_cast<za::SizeT>(k)];
        const b3JointType type = b3Joint_GetType(j);
        if ((type == b3_sphericalJoint || type == b3_revoluteJoint) &&
            B3_ID_EQUALS(b3Joint_GetBodyA(j), r.body[static_cast<za::SizeT>(parent)]) &&
            B3_ID_EQUALS(b3Joint_GetBodyB(j), body))
        {
            return j;
        }
    }
    return b3_nullJointId;
}

// Part `b`'s own joint's limits: which are on (bits: 1 its cone or hinge limit, 2 its twist limit), as they were;
// then set to `bits` (`set`), or off. (Welded, a held wrist past the rig's limits had them pull against the weld: the
// hand 9-17 degrees off it. Its spring and motor stay: the drive's, that the weld follows.)
za::U8 ownLimits(const RagdollBodies& r, int b, za::U8 bits, bool set)
{
    const b3JointId j = ownJoint(r, b);
    if (B3_IS_NULL(j) || !b3Joint_IsValid(j))
    {
        return 0u;
    }
    const auto on  = [&](unsigned bit) { return set && (bits & bit) != 0u; };
    unsigned   was = 0u;
    if (b3Joint_GetType(j) == b3_sphericalJoint)
    {
        was = (b3SphericalJoint_IsConeLimitEnabled(j) ? 1u : 0u) | (b3SphericalJoint_IsTwistLimitEnabled(j) ? 2u : 0u);
        b3SphericalJoint_EnableConeLimit(j, on(1u));
        b3SphericalJoint_EnableTwistLimit(j, on(2u));
    }
    else
    {
        was = b3RevoluteJoint_IsLimitEnabled(j) ? 1u : 0u;
        b3RevoluteJoint_EnableLimit(j, on(1u));
    }
    return static_cast<za::U8>(was);
}

constexpr float weldShare = 0.1f;  // a bone with this share of the hand's skin weights is welded to the gun's part
constexpr float weldEase  = 0.06f; // s: a weld eased towards its drive's wrist (the drive's own parts' ease)

// The parts (bits) the skin of ragdoll `r`'s hand on `side` (agarms::handSkin's vertices, the drawn hand's fit) is
// weighted on, each with at least weldShare of the weight.
[[nodiscard]] za::U32 handSkinParts(const RagdollBodies& r, const qmodel_t* model, int side)
{
    const za::Vector<int>*       verts = nullptr;
    const za::Vector<glm::vec3>* rest  = nullptr;
    rigpose::Rigid               grip;
    if (!model || !qvr::agarms::handSkin(model, side, verts, rest, grip) || !verts)
    {
        return 0u;
    }
    za::Array<float, ragdoll::maxBones> share{};
    float                               total = 0.f;
    const ragdoll::Rig&                 rig   = *r.rig;
    for (const int v : *verts)
    {
        if (v < 0 || v >= rig.numVerts)
        {
            continue;
        }
        const bool blended = rig.authored && v < static_cast<int>(rig.weights.size()) &&
                             rig.weights[static_cast<za::SizeT>(v)].n > 1;
        const int  n       = blended ? rig.weights[static_cast<za::SizeT>(v)].n : 1;
        for (int k = 0; k < n; k++)
        {
            const int   b = blended ? rig.weights[static_cast<za::SizeT>(v)].bone[k]
                                    : rig.vertBone[static_cast<za::SizeT>(v)];
            const float w = blended ? rig.weights[static_cast<za::SizeT>(v)].w[k] : 1.f;
            if (b >= 0 && b < ragdoll::maxBones)
            {
                share[static_cast<za::SizeT>(b)] += w;
                total += w;
            }
        }
    }
    za::U32 bits = 0u;
    for (int b = 0; b < r.count && total > 0.f; b++)
    {
        bits |= share[static_cast<za::SizeT>(b)] >= weldShare * total ? 1u << b : 0u;
    }
    return bits;
}

// corpsegun: ragdoll `r`'s gun hand on `side` welded as it is now, while it carries a gun shape: each joint between the
// gun's part and a part its hand's skin is weighted on (a hand bone on the gun's forearm part: the wrist). The hand as
// drawn is a fit of those vertices (hitreact drawnHandFit, over the hand and the forearm): with the wrist free it
// turned apart from the gun's part, and a shape on that part and the gun drawn in the hand parted by up to 10-20 units
// as it rested on the level. Welded, the drawn hand moves with the part: the shape stays in the drawn hand and the
// level's contacts on it push the hand and forearm out with it. The weld turns with the wrist's drive (followDrive).
void weldWrist(RagdollBodies& r, const qmodel_t* model, int side)
{
    const za::SizeT i   = static_cast<za::SizeT>(side);
    const int       gun = r.gunPart[i];
    if (vr_knockdown_gun_weld.value == 0.f || gun < 0 || gun >= r.count)
    {
        return;
    }
    const za::U32 skin = handSkinParts(r, model, side);
    int           k    = 0;
    for (int b = 0; b < r.count && k < RagdollBodies::gunWeldsPerHand; b++)
    {
        // (the joint's child: the skin's part on the gun's, or the gun's part on the skin's)
        const int child = (skin & (1u << b)) == 0u || b == gun ? -1
                          : r.rig->bones[b].parent == gun      ? b
                          : r.rig->bones[gun].parent == b      ? gun
                                                               : -1;
        if (child < 0 || partCut(r, b) || r.rig->bones[child].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        const int              parent = r.rig->bones[child].parent;
        const b3BodyId         a = r.body[static_cast<za::SizeT>(parent)], c = r.body[static_cast<za::SizeT>(child)];
        const b3WorldTransform xa = b3Body_GetTransform(a), xc = b3Body_GetTransform(c);
        const glm::quat        qa = fromB3(xa.q);
        b3WeldJointDef         jd = b3DefaultWeldJointDef();
        jd.base.bodyIdA           = a;
        jd.base.bodyIdB           = c;
        jd.base.localFrameA       = b3Transform{b3v(glm::inverse(qa) * (glmv(xc.p) - glmv(xa.p))),
                                                toB3(glm::normalize(glm::inverse(qa) * fromB3(xc.q)))};
        jd.base.localFrameB       = b3Transform{b3Vec3_zero, b3Quat_identity};
        // (At its own joint's anchors: a weld elsewhere pulled against that joint's point (the ragdoll made from a
        // pose whose wrist is not quite on it) and held the hand 9-17 degrees off.)
        const b3JointId own = ownJoint(r, child);
        if (B3_IS_NON_NULL(own) && b3Joint_IsValid(own))
        {
            jd.base.localFrameA.p = b3Joint_GetLocalFrameA(own).p;
            jd.base.localFrameB.p = b3Joint_GetLocalFrameB(own).p;
        }
        jd.base.collideConnected = false;
        const za::SizeT w        = static_cast<za::SizeT>(k);
        r.gunWeld[i][w]          = b3CreateWeldJoint(world->id, &jd);
        r.gunWeldBone[i][w]      = child;
        r.gunLimitsWas[i][w]     = ownLimits(r, child, 0u, false);
        k++;
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("gunbody: %d's gun hand %d: its %s welded to its %s%s\n",
                       r.num,
                       side,
                       r.rig->bones[child].name,
                       r.rig->bones[parent].name,
                       B3_IS_NON_NULL(own) && b3Joint_IsValid(own) ? "" : " (no joint of its own found)");
        }
    }
}

// Its gun hand's welds turned, eased, to where their parts' own joints' springs pull: the active drive's wrist as its
// clip moves it (or a corpse's rest pose), rigid against the load in between. (Welded as held when it fell, the drive
// left out: a rocket launcher shouldered as alive was pressed 2 units into its chest for 0.4 s of the fall, 0.4 so.)
void followDrive(RagdollBodies& r, int side, float dt)
{
    const za::SizeT i = static_cast<za::SizeT>(side);
    const float     t = 1.f - glm::exp(-za::max(dt, 0.f) / weldEase);
    for (int k = 0; k < RagdollBodies::gunWeldsPerHand; k++)
    {
        const b3JointId weld  = r.gunWeld[i][static_cast<za::SizeT>(k)];
        const int       child = r.gunWeldBone[i][static_cast<za::SizeT>(k)];
        const b3JointId own   = ownJoint(r, child);
        if (B3_IS_NULL(weld) || !b3Joint_IsValid(weld) || B3_IS_NULL(own) || !b3Joint_IsValid(own))
        {
            continue;
        }
        glm::quat target{1.f, 0.f, 0.f, 0.f};
        if (b3Joint_GetType(own) == b3_sphericalJoint && b3SphericalJoint_IsSpringEnabled(own))
        {
            target = fromB3(b3SphericalJoint_GetTargetRotation(own));
        }
        else if (b3Joint_GetType(own) == b3_revoluteJoint && b3RevoluteJoint_IsSpringEnabled(own))
        {
            target = glm::angleAxis(b3RevoluteJoint_GetTargetAngle(own), glm::vec3{0.f, 0.f, 1.f});
        }
        else
        {
            continue; // (no spring: held as it is)
        }
        // (the child's turn on its parent's, its own joint's frames: frameA * target * frameB^-1)
        const glm::quat goal = glm::normalize(
            fromB3(b3Joint_GetLocalFrameA(own).q) * target * glm::inverse(fromB3(b3Joint_GetLocalFrameB(own).q)));
        b3Transform fa = b3Joint_GetLocalFrameA(weld);
        fa.q           = toB3(glm::slerp(fromB3(fa.q), goal, t));
        b3Joint_SetLocalFrameA(weld, fa);
    }
}

void unweldWrist(RagdollBodies& r, int side)
{
    const za::SizeT i = static_cast<za::SizeT>(side);
    for (int k = 0; k < RagdollBodies::gunWeldsPerHand; k++)
    {
        const za::SizeT w = static_cast<za::SizeT>(k);
        if (B3_IS_NON_NULL(r.gunWeld[i][w]) && b3Joint_IsValid(r.gunWeld[i][w]))
        {
            b3DestroyJoint(r.gunWeld[i][w], true);
            (void)ownLimits(r, r.gunWeldBone[i][w], r.gunLimitsWas[i][w], true); // (its own joint's limits back)
        }
        r.gunWeld[i][w]     = b3_nullJointId;
        r.gunWeldBone[i][w] = -1;
    }
}

// corpsegun (fifth worker): the gun's mass (vr_knockdown_gun_weight) only where it needs it: once its shape is pressed
// into the level (gunMassDeep: the arm's drive and the body's weight winning over its soft contacts, the sink) until
// it leaves the level, and on a corpse. A living ragdoll's gun off the level or resting on it, under its arm's drive, a
// get-up and a player's tugs, is weightless as before (its drive and the tugs were tuned on that: with the mass always
// on, the two-hand tug, an elite's get-up, a parry and the stagger's aims failed; on while near the level (2 units, or
// 0.1 s ahead) or touching it, a downed grunt aiming along the floor had it half the time and failed ragspring). Eased
// in and out, and held a little after its last touch (a gun bumping along the floor). Pressed in, its own body's
// contacts on it yield (gunPressed, selfTouches): a grunt lying on its gun pinched the light gun between its heavy
// torso and the floor and pushed it 7-9 units in, at full mass too; its body settles on the gun instead.
constexpr float gunMassEase = 0.04f;     // s: its mass eased in or out over this (3 steps at 72 Hz)
constexpr float gunMassDeep = 0.5f;      // units: on once a contact point with the level is this deep (resting: ~0.2)
constexpr float gunMassHold = 0.1f;      // s: kept this long after its shape last touched the level
constexpr float gunForearmCarry = 0.25f; // a staggering one's forearm gun: its most weight on its own body (easeSelfMass)
// s: and on as it comes at the level fast: where its fastest corner gets in this (a fall's impact: weightless as it
// landed, a downed shotgun grunt's gun went 3 units into the floor at once, a rocket launcher 16)
constexpr float gunMassAhead = 0.1f;
constexpr float gunMassFast  = 1.f; // units: ... that far at least (a gun moving slower is not coming at it)

// Whether ragdoll `r`'s gun box on `side` gets to the level within gunMassAhead at its fastest corner's speed.
[[nodiscard]] bool gunComing(const RagdollBodies& r, int side)
{
    const za::SizeT      i    = static_cast<za::SizeT>(side);
    const b3BodyId       body = b3Shape_GetBody(r.gun[i]);
    const b3Transform&   xf   = r.gunLocal[i];
    const glm::vec3&     h    = r.gunHalf[i];
    const b3Pos          o    = b3Body_GetPosition(body);
    za::Array<b3Vec3, 8> corners{};
    float                fastest = 0.f;
    for (int k = 0; k < 8; k++)
    {
        const b3Vec3 c{(k & 1) ? h.x : -h.x, (k & 2) ? h.y : -h.y, (k & 4) ? h.z : -h.z};
        const b3Pos  w                     = b3Body_GetWorldPoint(body, b3Add(xf.p, b3RotateVector(xf.q, c)));
        corners[static_cast<za::SizeT>(k)] = b3Sub(w, o);
        fastest                            = za::max(fastest, b3Length(b3Body_GetWorldPointVelocity(body, w)));
    }
    const float reach = fastest * gunMassAhead;
    if (reach * world->m2u < gunMassFast)
    {
        return false;
    }
    const b3ShapeProxy proxy{corners.data(), 8, reach};
    b3QueryFilter      filter = b3DefaultQueryFilter();
    filter.categoryBits       = catGun;
    filter.maskBits           = gunLevelMask;
    bool hit                  = false;
    b3World_OverlapShape(world->id,
                         o,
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

// Gun shape `gun`'s deepest contact point with the level (the world, doors, lifts), units (negative: in it); `touching`
// whether it has any contact point there.
[[nodiscard]] float gunLevelSeparation(b3ShapeId gun, bool& touching)
{
    za::Array<b3ContactData, 16> contacts{};
    const int                    n   = b3Shape_GetContactData(gun, contacts.data(), 16);
    float                        sep = 1e9f;
    touching                         = false;
    for (int k = 0; k < n; k++)
    {
        const b3ContactData& c = contacts[static_cast<za::SizeT>(k)];
        const b3ShapeId      o = B3_ID_EQUALS(c.shapeIdA, gun) ? c.shapeIdB : c.shapeIdA;
        if ((b3Shape_GetFilter(o).categoryBits & gunLevelMask) == 0)
        {
            continue;
        }
        for (int m = 0; m < c.manifoldCount; m++)
        {
            for (int q = 0; q < c.manifolds[m].pointCount; q++)
            {
                touching = true;
                sep      = za::min(sep, c.manifolds[m].points[q].separation * world->m2u);
            }
        }
    }
    return sep;
}

// Its mass towards its goal (all on a corpse, as it comes at the level fast, or from a press into the level until it
// leaves it; else none): at once as it comes or is pressed, eased out over gunMassEase (the hand's part's mass, centre
// and inertia updated with it).
void easeGunMass(RagdollBodies& r, int side, bool dead, float dt)
{
    const za::SizeT i        = static_cast<za::SizeT>(side);
    bool            touching = false;
    const float     sep      = gunLevelSeparation(r.gun[i], touching);
    const bool      pressed  = sep < -gunMassDeep || (touching && r.gunUntouched[i] <= gunMassHold);
    r.gunUntouched[i]        = pressed ? 0.f : r.gunUntouched[i] + za::max(dt, 0.f);
    const bool  always       = dead || vr_knockdown_gun_heavy.value == 0.f;
    const bool  coming       = !always && !pressed && r.gunDensity[i] > 0.f && gunComing(r, side);
    const bool  heavy        = always || coming || r.gunUntouched[i] <= gunMassHold;
    const float goal         = r.gunDensity[i] > 0.f && heavy ? 1.f : 0.f;
    const float most         = za::max(dt, 0.f) / gunMassEase;
    const float now          = r.gunShare[i] + glm::clamp(goal - r.gunShare[i], -most, pressed || coming ? 1.f : most);
    if (now != r.gunShare[i])
    {
        r.gunShare[i] = now;
        b3Shape_SetDensity(r.gun[i], r.gunDensity[i] * now, true);
    }
}

// gunbody258: whether ragdoll `r`'s gun shape on `side` was pushed by one of its own parts this step (a contact point
// with impulse: one its self-collision refused, a tug's, has none).
[[nodiscard]] bool gunSelfPushed(const RagdollBodies& r, int side)
{
    const b3ShapeId              gun = r.gun[static_cast<za::SizeT>(side)];
    za::Array<b3ContactData, 16> contacts{};
    const int                    n = b3Shape_GetContactData(gun, contacts.data(), 16);
    for (int k = 0; k < n; k++)
    {
        const b3ContactData& c    = contacts[static_cast<za::SizeT>(k)];
        const b3BodyId       body = b3Shape_GetBody(B3_ID_EQUALS(c.shapeIdA, gun) ? c.shapeIdB : c.shapeIdA);
        bool                 own  = false;
        for (int p = 0; p < r.count && !own; p++)
        {
            own = B3_ID_EQUALS(r.body[static_cast<za::SizeT>(p)], body);
        }
        for (int m = 0; own && m < c.manifoldCount; m++)
        {
            for (int q = 0; q < c.manifolds[m].pointCount; q++)
            {
                if (c.manifolds[m].points[q].totalNormalImpulse > 0.f)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

// Whether ragdoll `r`'s gun hand on `side` is welded (weldWrist).
[[nodiscard]] bool wristWelded(const RagdollBodies& r, int side)
{
    const b3JointId j = r.gunWeld[static_cast<za::SizeT>(side)][0];
    return B3_IS_NON_NULL(j) && b3Joint_IsValid(j);
}

// gunbody258: a living ragdoll's gun off the level (vr_knockdown_gun_level < 2): its wrist welded from its making
// (createRagdollGuns; turning with the drive's, followDrive) and its hand's part swept (gunSafety); it weighs
// vr_knockdown_gun_self_weight times vr_knockdown_gun_weight while its own body pushes on it (made against it, a fall
// onto it, lying on it), at once, held gunMassHold after the last push, then eased out over gunMassEase. Weightless
// with a free wrist (as corpsegun5-6 left it), the hand's tiny mass at the end of the gun's lever gave way to the
// falling torso and legs, and the drawn hand turning off its part remade the shape nearly every step, each new shape's
// contacts without their last push (agrunt 258: a shotgun 1.7 units into them as it fell, a rocket launcher 2.1). The
// weight alone left the shotgun at 1.6, the weld alone both; welded from the first push only, the rocket launcher
// 2-3. A downed aiming arm keeps its light wrist drive.
// A body swung by a player needs the temporary mass until its weapon comes clear again.
void easeSelfMass(RagdollBodies& r, int side, float dt)
{
    const za::SizeT i = static_cast<za::SizeT>(side);
    // (gunfriction: on its feet, staggering, it carries its gun in across the chest to the off hand, the gun touches the
    // chest, and at twice its weight it sagged short of that hand: the enforcer's rifle 5-7 units, the grunt's gun over 6
    // in 6 of 14 staggers at once to twice its weight (3 of 29 at 0 to 0.75). So none for a gun on the hand, at most
    // gunForearmCarry for one fixed on the forearm (the grunt's). A fall and a player's hold keep the whole of it.)
    const bool  onHand  = ZA_STRNCMP(r.rig->bones[r.gunPart[i]].name, "forearm", 7) != 0;
    const bool  carries = r.active.on && r.active.stagger.on && !r.manhandled;
    const float set     = za::clamp(vr_knockdown_gun_self_weight.value, 0.f, 10.f);
    const bool  clears  = gunClears(r);
    const float weight  = clears     ? za::max(vr_raggoals_gun_solid_weight.value, 0.f)
                          : !carries ? set
                          : onHand   ? 0.f
                                     : za::min(set, gunForearmCarry);
    const bool  pushed  = (r.manhandled || clears || !(r.active.on && r.active.aim.on)) && r.gunDensity[i] > 0.f &&
                          weight > 0.f && gunSelfPushed(r, side);
    r.gunUntouched[i]   = pushed ? 0.f : r.gunUntouched[i] + za::max(dt, 0.f);
    const float goal    = pushed || r.gunUntouched[i] <= gunMassHold ? weight : 0.f;
    const float most    = za::max(weight, 1.f) * za::max(dt, 0.f) / gunMassEase;
    const float now     = goal > r.gunShare[i] ? goal : za::max(goal, r.gunShare[i] - most);
    if (now != r.gunShare[i])
    {
        r.gunShare[i] = now;
        b3Shape_SetDensity(r.gun[i], gunSolidDensity(r, i), true);
    }
    // (Kept welded when it no longer weighs: unwelded then and welded again at the next push, as it was then, the
    // rocket launcher went 2.4-3 units in and two more of agrunt 264's aims failed.)
    if (wristWelded(r, side))
    {
        followDrive(r, side, dt);
    }
}
} // namespace

void holdWeldPoses(const RagdollBodies& r, glm::quat* rot, glm::vec3* pos)
{
    for (const za::Array<b3JointId, RagdollBodies::gunWeldsPerHand>& welds : r.gunWeld)
    {
        for (const b3JointId j : welds)
        {
            if (B3_IS_NULL(j) || !b3Joint_IsValid(j))
            {
                continue;
            }
            int a = -1, c = -1;
            for (int b = 0; b < r.count; b++)
            {
                a = B3_ID_EQUALS(r.body[static_cast<za::SizeT>(b)], b3Joint_GetBodyA(j)) ? b : a;
                c = B3_ID_EQUALS(r.body[static_cast<za::SizeT>(b)], b3Joint_GetBodyB(j)) ? b : c;
            }
            if (a < 0 || c < 0)
            {
                continue;
            }
            // (child = parent * frameA * frameC^-1; positions in units)
            const b3Transform fa = b3Joint_GetLocalFrameA(j), fc = b3Joint_GetLocalFrameB(j);
            const glm::quat   qa = rot[a], qc = glm::normalize(qa * fromB3(fa.q) * glm::inverse(fromB3(fc.q)));
            rot[c] = qc;
            pos[c] = pos[a] + (qa * glmv(fa.p) - qc * glmv(fc.p)) * world->m2u;
        }
    }
}

namespace
{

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
[[nodiscard]] bool fittedBox(const RagdollBodies& r, edict_t* ent, int side, b3Transform& xf, glm::vec3* midOut = nullptr)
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
    if (midOut)
    {
        *midOut = mid;
    }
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
// (2 n + 1)^3 points through it (n 2: the tests' 5 x 5 x 5; 1: the refit's 3 x 3 x 3). `enough`: the search stops once
// it is deeper than this (a caller that only asks whether it is; a point deep in the solid is 380 content checks).
[[nodiscard]] float boxLevelDepth(const glm::vec3& mid, const glm::quat& turn, const glm::vec3& half, int n = 2, float enough = levelProbeMost)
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
                if (deepest > enough)
                {
                    return deepest;
                }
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
    if (!wm || !qvr::modelgrip::secondGrip(const_cast<qmodel_t*>(wm), second, type) || type != 1)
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

int ragdollGunBox(const RagdollBodies& r, glm::vec3& mid, glm::vec3& half, glm::quat& turn)
{
    const int side = r.active.aim.gunArm < 0 ? -1 : 1 - r.active.aim.gunArm;
    if (side < 0 || !gunOn(r, side))
    {
        return -1;
    }
    const za::SizeT i    = static_cast<za::SizeT>(side);
    const b3BodyId  body = r.body[static_cast<za::SizeT>(r.gunPart[i])];
    mid                  = glmv(b3Body_GetWorldPoint(body, r.gunLocal[i].p));
    half                 = r.gunHalf[i];
    turn                 = glm::normalize(fromB3(b3Body_GetRotation(body)) * fromB3(r.gunLocal[i].q));
    return r.gunPart[i];
}

void describeGuns(const RagdollBodies& r)
{
    const auto partOf = [&r](b3BodyId body)
    {
        for (int q = 0; q < r.count; q++)
        {
            if (B3_ID_EQUALS(r.body[static_cast<za::SizeT>(q)], body))
            {
                return q;
            }
        }
        return -1;
    };
    const auto nameOf = [&r](int part) { return part >= 0 ? r.rig->bones[part].name : "not its own"; };
    for (int side = 0; side < 2; side++)
    {
        const za::SizeT i = static_cast<za::SizeT>(side);
        if (!gunOn(r, side) || B3_IS_NULL(r.gun[i]))
        {
            continue;
        }
        const int gun = r.gunPart[i];
        Con_Printf("  gun %d on its %s: weighs %.2f of its weight, its wrist %s\n",
                   side,
                   nameOf(gun),
                   r.gunShare[i],
                   wristWelded(r, side) ? "welded" : "free");
        // (Its gun's part, the hand welded to it or the forearm it is welded to: every joint on each (what holds it
        // to what, how far apart, with what force and torque) and every contact that pushes it.)
        const int other = r.gunWeldBone[i][0] >= 0 && r.gunWeldBone[i][0] != gun
                              ? r.gunWeldBone[i][0]
                              : r.rig->bones[gun].parent;
        for (const int part : {gun, other})
        {
            if (part < 0 || part >= r.count || partCut(r, part))
            {
                continue;
            }
            const b3BodyId                          body = r.body[static_cast<za::SizeT>(part)];
            za::Array<b3JointId, ragdoll::maxBones> joints{};
            const int n = b3Body_GetJoints(body, joints.data(), static_cast<int>(joints.size()));
            for (int k = 0; k < n; k++)
            {
                const b3JointId   j  = joints[static_cast<za::SizeT>(k)];
                const b3BodyId    ja = b3Joint_GetBodyA(j), jb = b3Joint_GetBodyB(j);
                const b3JointType type = b3Joint_GetType(j);
                Con_Printf("    %s: %s to its %s: %.2f units apart, %.0f N, %.1f N m\n",
                           nameOf(part),
                           type == b3_weldJoint        ? "welded"
                           : type == b3_sphericalJoint ? "a ball joint"
                           : type == b3_revoluteJoint  ? "a hinge"
                                                       : "another joint",
                           nameOf(partOf(B3_ID_EQUALS(ja, body) ? jb : ja)),
                           b3Joint_GetLinearSeparation(j) * world->m2u,
                           glm::length(glmv(b3Joint_GetConstraintForce(j))),
                           glm::length(glmv(b3Joint_GetConstraintTorque(j))));
            }
            za::Array<b3ContactData, 16> contacts{};
            const int                    m = b3Body_GetContactData(body, contacts.data(), 16);
            for (int k = 0; k < m; k++)
            {
                const b3ContactData& c  = contacts[static_cast<za::SizeT>(k)];
                const b3BodyId       ba = b3Shape_GetBody(c.shapeIdA), bb = b3Shape_GetBody(c.shapeIdB);
                float                push = 0.f, deep = 0.f;
                for (int f = 0; f < c.manifoldCount; f++)
                {
                    for (int q = 0; q < c.manifolds[f].pointCount; q++)
                    {
                        push += c.manifolds[f].points[q].totalNormalImpulse;
                        deep = za::max(deep, -c.manifolds[f].points[q].separation);
                    }
                }
                if (push > 0.f)
                {
                    Con_Printf("    %s: pressed by %s: %.2f N s this step, %.2f units deep\n",
                               nameOf(part),
                               nameOf(partOf(B3_ID_EQUALS(ba, body) ? bb : ba)),
                               push,
                               deep * world->m2u);
                }
            }
        }
    }
}

bool gunPressed(const RagdollBodies& r, b3ShapeId shape)
{
    for (za::SizeT i = 0; i < 2; i++)
    {
        if (B3_IS_NON_NULL(r.gun[i]) && B3_ID_EQUALS(r.gun[i], shape))
        {
            return r.gunLevel[i] && r.gunUntouched[i] <= 0.f; // (off the level: its own body's push, easeSelfMass)
        }
    }
    return false;
}

bool gunClears(const RagdollBodies& r)
{
    const ragactive::State& a = r.active;
    return r.knocked && !r.manhandled && a.on && a.aim.on && !a.stagger.on && !a.rise.on && !a.climb.on &&
           (a.mode == ragactive::Mode::Limp || a.mode == ragactive::Mode::Falling);
}

float gunGive(const RagdollBodies& r)
{
    return gunClears(r) ? za::clamp(vr_agrunt_ragfire_overlap.value, 0.f, 8.f) / world->m2u : 0.f;
}

float gunGraze(const RagdollBodies& r)
{
    return gunGive(r) * za::clamp(vr_agrunt_ragfire_graze.value, 0.f, 8.f);
}

namespace
{
// Whether part `part` is the forearm of the arm that does not hold the gun on `gunPart`.
[[nodiscard]] bool otherForearm(const RagdollBodies& r, int part, int gunPart)
{
    if (part < 0 || part >= r.count || gunPart < 0 || partCut(r, part) ||
        ZA_STRNCMP(r.rig->bones[part].name, "forearm", 7) != 0)
    {
        return false;
    }
    for (int b = gunPart; b >= 0; b = r.rig->bones[b].parent)
    {
        if (b == part)
        {
            return false;
        }
    }
    return true;
}
} // namespace

bool gunMeets(const RagdollBodies& r, int part, int gunPart)
{
    if (vr_knockdown_gun_collide.value == 0.f ||
        !(weaponMeetsPart(r, part) || (gunClears(r) && otherForearm(r, part, gunPart))))
    {
        return false;
    }
    // (foeshove6) Not the arm that holds it while its wrist is welded: the gun turns with that forearm then, and only
    // the elbow's bend decides whether its box is in the upper arm above it: nothing the contact can push but the
    // joints themselves. An armed grunt's left gun (a 49 unit box on its hand, 0.7 units into its own left upper arm
    // through a stagger, the box remade in its drawn hand every frame) pulled its elbow 2.9 units apart and its wrist
    // 1.2 for as long as it staggered, held or not (vr_ragdoll_list 1: "pressed by upperarm_l").
    for (int side = 0; side < 2; side++)
    {
        if (r.gunPart[static_cast<za::SizeT>(side)] != gunPart || !gunOn(r, side) || !wristWelded(r, side))
        {
            continue;
        }
        for (int b = r.rig->bones[gunPart].parent; b >= 0 && ragdoll::boneRegion(r.rig->bones[b]) == VR_REGION_ARM;
             b     = r.rig->bones[b].parent)
        {
            if (b == part)
            {
                return false;
            }
        }
    }
    return true;
}

bool looseMeets(const RagdollBodies& r, int part)
{
    return vr_knockdown_gun_collide.value != 0.f && !hasGuns(r) && weaponMeetsPart(r, part);
}

namespace
{
// corpsegun6: whether ragdoll `ent`'s held gun meets the level (vr_knockdown_gun_level: 1 a dead one's, 2 a living
// one's too).
[[nodiscard]] bool levelFor(const edict_t* ent)
{
    return vr_knockdown_gun_level.value >= (ent->v.health <= 0.f ? 1.f : 2.f);
}

// A living ragdoll's gun (next's: weightless, on its own body only) as its ragdoll dies holding it: it meets the
// level, its wrist welded where it is, its mass eased in (easeGunMass). Not while its box is in the level (a living
// one's passes through it): there the level would cull its contacts as back faces and hold it in; asked again each
// step until it is out.
void levelOn(RagdollBodies& r, edict_t* ent, int side)
{
    const za::SizeT i    = static_cast<za::SizeT>(side);
    const b3BodyId  body = r.body[static_cast<za::SizeT>(r.gunPart[i])];
    const glm::vec3 mid  = world->toU(b3Body_GetWorldPoint(body, r.gunLocal[i].p));
    const glm::quat turn = glm::normalize(fromB3(b3Body_GetRotation(body)) * fromB3(r.gunLocal[i].q));
    // (a little in: pushed out gently)
    if (boxLevelDepth(mid, turn, r.gunHalf[i] * world->m2u, 2, gunRefitDeep) > gunRefitDeep)
    {
        return;
    }
    b3Filter f = b3Shape_GetFilter(r.gun[i]);
    f.maskBits |= gunLevelMask;
    b3Shape_SetFilter(r.gun[i], f, true);
    b3Shape_SetFriction(r.gun[i], world->slots[r.num].corpseFriction);
    r.gunLevel[i]     = true;
    r.gunShare[i]     = 0.f;
    r.gunUntouched[i] = gunMassHold + 1.f;
    b3Body_SetSafetyFactor(body, gunSafety);
    unweldWrist(r, side); // (welded while its own body pushed on it, easeSelfMass: welded again as it is now)
    weldWrist(r, modelOf(ent), side);
    if (vr_knockdown_debug.value >= 2.f)
    {
        Con_Printf("gunbody: %d's weapon %d box meets the level now (dead)\n", r.num, r.gunProp[i]);
    }
}
} // namespace

void createRagdollGuns(RagdollBodies& r, edict_t* ent, int num, const Slot& s)
{
    for (int side = 0; side < 2; side++)
    {
        r.gun[static_cast<za::SizeT>(side)]      = b3_nullShapeId;
        r.gunPart[static_cast<za::SizeT>(side)]  = -1;
        r.gunProp[static_cast<za::SizeT>(side)]  = 0;
        r.gunLevel[static_cast<za::SizeT>(side)] = false;
        for (int k = 0; k < RagdollBodies::gunWeldsPerHand; k++)
        {
            r.gunWeld[static_cast<za::SizeT>(side)][static_cast<za::SizeT>(k)]     = b3_nullJointId;
            r.gunWeldBone[static_cast<za::SizeT>(side)][static_cast<za::SizeT>(k)] = -1;
        }
    }
    const qmodel_t* model = modelOf(ent);
    // (corpsegun: a dead one's too, while it still holds its gun (deathgun: vr_armedgrunt_deathgun.cpp), knocked down
    // first or not.)
    if (!(r.knocked || (ent->v.health <= 0.f && vr_knockdown_gun_level.value >= 1.f)) ||
        vr_knockdown_gun_collide.value == 0.f || !r.rig || !model)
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
        // (Its mass: vr_knockdown_gun_weight times its hand's part's, as that part is without it.)
        r.gunDensity[i] = za::max(vr_knockdown_gun_weight.value, 0.f) * b3Body_GetMass(body) /
                          za::max(8.f * h.x * h.y * h.z, 1e-6f);
        r.gunPart[i]    = hand;
        r.gunGiven[i]   = 0.f;
        r.gunLocal[i]   = xf;
        r.gunHalf[i]    = h;
        // (made weighing on a corpse; a living one's from its first touch of the level; off the level weighing as its
        // body's push would make it (gunbody258: made against its chest, a shouldered rocket launcher was still 1.7
        // units in as the fall began), eased out 0.1 s on if nothing pushes it)
        r.gunLevel[i]          = levelFor(ent);
        const float selfWeight = za::clamp(vr_knockdown_gun_self_weight.value, 0.f, 10.f);
        r.gunShare[i] = r.gunLevel[i] ? (ent->v.health <= 0.f || vr_knockdown_gun_heavy.value == 0.f ? 1.f : 0.f) : selfWeight;
        r.gunUntouched[i] = r.gunLevel[i] ? gunMassHold + 1.f : 0.f;
        r.gun[i] = makeGunShape(body, num, gunFriction(r, r.gunLevel[i]), xf, h, r.gunDensity[i] * r.gunShare[i], r.gunLevel[i]);
        r.gunProp[i] = NUM_FOR_EDICT(p);
        // (gunbody258: a living one's off the level welded and swept too, its weight while its body pushes on it:
        // easeSelfMass)
        if (r.gunLevel[i] || (selfWeight > 0.f && r.gunDensity[i] > 0.f))
        {
            b3Body_SetSafetyFactor(body, gunSafety);
            weldWrist(r, model, side);
        }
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
    r.active.aim.gunArm = -1;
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
            if (p && NUM_FOR_EDICT(p) == r.gunProp[i])
            {
                held = true;
                if (valid && ofs == fields().vr_ag_prop)
                {
                    // Weapon slots are main/right first. Ragactive chains are left first.
                    r.active.aim.gunArm = 1 - side;
                }
                break;
            }
        }
        // (Kept through its death while its dead hand holds it: deathgun's hold, then its drop takes it off; with
        // vr_knockdown_gun_level 0 off at its death, as before corpsegun.)
        const bool dead = ent->v.health <= 0.f;
        if (valid && (r.knocked || dead) && held && (!dead || vr_knockdown_gun_level.value >= 1.f))
        {
            // (Lying and aiming it may go a little into its own body: vr_agrunt_ragfire_overlap.)
            const float give = dead || r.gunLevel[i] ? 0.f : gunGive(r);
            if (give != r.gunGiven[i])
            {
                const b3BodyId hand = b3Shape_GetBody(r.gun[i]);
                r.gunGiven[i]       = give;
                b3DestroyShape(r.gun[i], false);
                r.gun[i] = makeGunShape(hand,
                                        r.num,
                                        gunFriction(r, r.gunLevel[i]),
                                        r.gunLocal[i],
                                        gunSolid(r, i),
                                        gunSolidDensity(r, i),
                                        r.gunLevel[i]);
            }
            if (!r.gunLevel[i] && levelFor(ent))
            {
                levelOn(r, ent, side);
            }
            if (r.gunLevel[i])
            {
                followDrive(r, side, static_cast<float>(host_frametime));
                easeGunMass(r, side, dead, static_cast<float>(host_frametime));
            }
            else
            {
                easeSelfMass(r, side, static_cast<float>(host_frametime));
            }
            b3Shape_SetFriction(r.gun[i], gunFriction(r, r.gunLevel[i]));
            continue;
        }
        if (valid)
        {
            const b3BodyId hand = b3Shape_GetBody(r.gun[i]);
            b3DestroyShape(r.gun[i], true);
            if (r.gunLevel[i] || wristWelded(r, side))
            {
                b3Body_SetSafetyFactor(hand, b3DefaultBodyDef().safetyFactor);
            }
        }
        unweldWrist(r, side);
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("gunbody: %d's weapon %d box off (%s)\n",
                       r.num,
                       r.gunProp[i],
                       !valid  ? "its hand gone"
                       : !held ? (ent->v.health <= 0.f ? "let go of, dead" : "not held")
                               : "up");
        }
        r.gun[i]      = b3_nullShapeId;
        r.gunPart[i]  = -1;
        r.gunProp[i]  = 0;
        r.gunLevel[i] = false;
    }
}

namespace
{
void refitGun(RagdollBodies& r, int side, b3Transform xf, const Slot& s);
} // namespace

void fitRagdollGuns(RagdollBodies& r, edict_t* ent, const Slot& s)
{
    for (int side = 0; side < 2; side++)
    {
        const za::SizeT i = static_cast<za::SizeT>(side);
        b3Transform     drawn;
        if (!gunOn(r, side) || !fittedBox(r, ent, side, drawn))
        {
            continue;
        }
        if (vr_knockdown_debug.value >= 3.f)
        {
            // (its hand's welds: the most a part turned on its neighbour's from where it was welded, degrees)
            float off = -1.f;
            for (const b3JointId j : r.gunWeld[i])
            {
                if (B3_IS_NON_NULL(j) && b3Joint_IsValid(j))
                {
                    const glm::quat fa  = fromB3(b3Body_GetRotation(b3Joint_GetBodyA(j)));
                    const glm::quat hb  = fromB3(b3Body_GetRotation(b3Joint_GetBodyB(j)));
                    const glm::quat rel = glm::inverse(fa * fromB3(b3Joint_GetLocalFrameA(j).q)) * hb;
                    off = za::max(off, glm::degrees(2.f * glm::acos(glm::clamp(glm::abs(rel.w), 0.f, 1.f))));
                }
            }
            Con_Printf("gunbody: %d's wrist %d weld off %.1f deg, the drawn hand %.2f units off its shape, mass %.2f\n",
                       r.num,
                       side,
                       off,
                       boxDrift(drawn, r.gunLocal[i], r.gunHalf[i]),
                       r.gunShare[i]);
        }
        refitGun(r, side, drawn, s);
    }
}

namespace
{
void refitGun(RagdollBodies& r, int side, b3Transform xf, const Slot& s)
{
    const za::SizeT i = static_cast<za::SizeT>(side);
    // (Remade only past the tolerance: a new shape's contacts begin again, without their last step's push.)
    const float drift = boxDrift(xf, r.gunLocal[i], r.gunHalf[i]);
    if (drift <= gunRefit)
    {
        return;
    }
    const b3BodyId body = r.body[static_cast<za::SizeT>(r.gunPart[i])];
    if (!r.gunLevel[i])
    {
        b3DestroyShape(r.gun[i], false);
        r.gun[i] = makeGunShape(body, r.num, gunFriction(r, false), xf, gunSolid(r, i), gunSolidDensity(r, i), false);
        r.gunLocal[i] = xf;
        if (vr_knockdown_debug.value >= 2.f)
        {
            Con_Printf("gunbody: %d's weapon %d box refitted to its drawn hand (%.2f units off)\n", r.num, r.gunProp[i], drift);
        }
        return;
    }
    // corpsegun: while it touches the level (resting on the floor, against a wall) only no deeper than it is: a shape
    // remade each step into the floor after its drawn hand bounced in and out of it, no nearer. (With its wrist
    // welded (weldWrist) the drawn hand stays on its part and refits are rare: as it is made, the drive's wrist turns.)
    za::Array<b3ContactData, 16> touching{};
    const int                    n       = b3Shape_GetContactData(r.gun[i], touching.data(), 16);
    bool                         onLevel = false;
    for (int k = 0; k < n; k++)
    {
        const b3ContactData& c = touching[static_cast<za::SizeT>(k)];
        const b3ShapeId      o = B3_ID_EQUALS(c.shapeIdA, r.gun[i]) ? c.shapeIdB : c.shapeIdA;
        onLevel                = onLevel || (b3Shape_GetFilter(o).categoryBits & gunLevelMask) != 0;
    }
    // Nor remade deep in the level: past its middle there Box3D culls its contacts as back faces and it stays in (the
    // drawn hand up to 40 units off in a fall: a rocket launcher 16 units into the wall for half a second). A part of
    // the way at a time (gunRefitStep: the gun drawn on it glides back into the hand), the most that is not too deep.
    const glm::vec3 half  = r.gunHalf[i] * world->m2u;
    const glm::quat rot   = fromB3(b3Body_GetRotation(body));
    const auto      depth = [&](const b3Transform& at, float enough)
    {
        return boxLevelDepth(world->toU(b3Body_GetWorldPoint(body, at.p)), glm::normalize(rot * fromB3(at.q)), half, 1, enough);
    };
    const float allowed = za::max(depth(r.gunLocal[i], levelProbeMost),
                                  onLevel ? 0.f : za::min(gunRefitDeep, 0.5f * za::min(half.x, za::min(half.y, half.z))));
    const float most = za::min(1.f, gunRefitStep / drift);
    bool        fits = false;
    for (const float t : {most, 0.5f * most, 0.25f * most})
    {
        const b3Transform part{b3Lerp(r.gunLocal[i].p, xf.p, t), b3NLerp(r.gunLocal[i].q, xf.q, t)};
        if (depth(part, allowed) <= allowed)
        {
            xf   = part;
            fits = true;
            break;
        }
    }
    if (!fits)
    {
        return;
    }
    b3DestroyShape(r.gun[i], false);
    r.gun[i]      = makeGunShape(body,
                                 r.num,
                                 gunFriction(r, r.gunLevel[i]),
                                 xf,
                                 r.gunHalf[i],
                                 r.gunDensity[i] * r.gunShare[i],
                                 r.gunLevel[i]);
    r.gunLocal[i] = xf;
    if (vr_knockdown_debug.value >= 2.f)
    {
        Con_Printf("gunbody: %d's weapon %d box refitted to its drawn hand (%.2f units off)\n", r.num, r.gunProp[i], drift);
    }
}
} // namespace

} // namespace box3d::detail

namespace qvr::box3d
{
using namespace ::box3d::detail;

namespace
{
// How deep (units) a box (world: its middle and turn; half sizes, units) lies in ragdoll `r`'s torso and leg parts'
// shapes (its gun shapes not): the deepest of 5 x 5 x 5 points through it; `part` the part it is deepest in (-1 none).
[[nodiscard]] float boxDepth(const RagdollBodies& r,
                             const glm::vec3&     mid,
                             const glm::quat&     turn,
                             const glm::vec3&     half,
                             int&                 part,
                             bool                 head = false)
{
    float deepest = 0.f;
    part          = -1;
    for (int b = 0; b < r.count; b++)
    {
        const int region = partCut(r, b) || r.rig->bones[b].joint == ragdoll::Joint::Loose
                               ? VR_REGION_NONE
                               : ragdoll::boneRegion(r.rig->bones[b]);
        if ((region != VR_REGION_BODY && region != VR_REGION_LEG && !(head && region == VR_REGION_HEAD)) ||
            !ZA_STRNCMP(r.rig->bones[b].name, "clavicle", 8))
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
            int                         level = 0, points = 0;
            float                       sep = 0.f;
            for (int k = 0; k < n; k++)
            {
                const b3ContactData& c = touching[static_cast<za::SizeT>(k)];
                const b3ShapeId      o = B3_ID_EQUALS(c.shapeIdA, r->gun[i]) ? c.shapeIdB : c.shapeIdA;
                if ((b3Shape_GetFilter(o).categoryBits & gunLevelMask) == 0)
                {
                    continue;
                }
                level++;
                for (int m = 0; m < c.manifoldCount; m++)
                {
                    for (int q = 0; q < c.manifolds[m].pointCount; q++)
                    {
                        points++;
                        sep = za::min(sep, c.manifolds[m].points[q].separation * world->m2u);
                    }
                }
            }
            const glm::vec3 h = r->gunHalf[i] * world->m2u;
            Con_Printf("gunbody: %d gun %d lvl %.2f hand %.2f v %.0f c %d/%d w %.2f mid %.2f pts %d sep %.2f h %.1f %.1f %.1f\n",
                       num,
                       side,
                       d,
                       levelPointDepth(world->toU(b3Body_GetPosition(body))),
                       glm::length(glmv(b3Body_GetLinearVelocity(body))) * world->m2u,
                       level,
                       n,
                       drawn,
                       levelPointDepth(mid),
                       points,
                       sep,
                       h.x,
                       h.y,
                       h.z);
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

bool ragdollPanicDue(int num)
{
    RagdollBodies* r = ragdollOf(num);
    if (!r || !r->manhandled || qcvm->time < r->nextPanic)
        return false;
    r->nextPanic = qcvm->time + 3.4 + 0.15 * static_cast<double>((num + static_cast<int>(qcvm->time)) % 9);
    return true;
}

edict_t* ragdollHolder(int num)
{
    if (world)
    {
        for (const auto& g : world->ragdollGrabs)
        {
            if (g.num == num && !g.tug && g.player > 0 && g.player <= svs.maxclients)
            {
                edict_t* player = EDICT_NUM(g.player);
                if (!player->free && player->v.health > 0 && player->v.takedamage)
                {
                    return player;
                }
            }
        }
    }
    return nullptr;
}

// Count consecutive frames of clipping on the actual grip-to-muzzle line. A stock resting on a shoulder is normal.
void ragdollCheckBarrel(int num, float dt, const glm::vec3& grip, const glm::vec3& muzzle, bool onTarget)
{
    RagdollBodies* r = ragdollOf(num);
    if (!r || !r->rig || !r->active.on || !r->active.aim.on || r->manhandled || glm::length(grip - muzzle) < 1.f)
        return;
    ragactive::Aim& aim   = r->active.aim;
    const float     h     = za::clamp(dt, 0.f, 0.1f);
    const bool      jam   = aim.buried >= ragactive::barrelStuckSeconds; // (kept: its lower body met from then on)
    const auto      at    = world->toM(muzzle);
    const auto      delta = world->toM(grip - muzzle);
    for (int b = 0; b < r->count; ++b)
    {
        if (!weaponMeetsPart(*r, b) || ragdoll::boneRegion(r->rig->bones[b]) == VR_REGION_ARM)
            continue;
        za::Array<b3ShapeId, maxBodyShapes> shapes{};
        const int n = b3Body_GetShapes(r->body[static_cast<za::SizeT>(b)], shapes.data(), static_cast<int>(shapes.size()));
        for (int i = 0; i < n; ++i)
        {
            const auto shape = shapes[static_cast<za::SizeT>(i)];
            if (!(b3Shape_GetFilter(shape).categoryBits & catGun) &&
                (pointDepth(shape, at) > 0.f || b3Shape_RayCast(shape, at, delta).hit))
            {
                // Let the stock turn past the body during acquisition. Once
                // aimed, sustained clipping already costs a shot.
                aim.buried += jam ? 0.f : h;
                if (!jam && onTarget && aim.buried >= 1.f)
                    aim.buried = ragactive::barrelStuckSeconds;
                if (aim.buried > 0.3f)
                    aim.lift = za::min(za::max(1.f, vr_raggoals_gun_clear_most.value), // (its first step soon, more slowly)
                                       aim.lift + h * (aim.lift < 1.f ? 3.f : 1.f));
                return;
            }
        }
    }
    aim.buried = jam ? aim.buried : 0.f;
    aim.lift = za::max(0.f, aim.lift - h * 0.4f * za::max(1.f, aim.lift)); // (slowly: back down at once it lay in its hips again)
}

namespace
{
// Whether the line from `from` along `way` (metres) goes deeper than `give` into shape `shape`.
[[nodiscard]] bool linePast(b3ShapeId shape, b3Pos from, const b3Vec3& way, float give)
{
    const b3Pos end = b3OffsetPos(from, way);
    const bool  in = pointDepth(shape, from) > 0.f, out = pointDepth(shape, end) > 0.f;
    const auto  there = b3Shape_RayCast(shape, from, way);
    if (!in && !there.hit)
    {
        return false;
    }
    if (give <= 0.f)
    {
        return true;
    }
    // (its way through it, from where it goes in to where it comes out: the deepest of points along that)
    const auto    back  = b3Shape_RayCast(shape, end, b3Neg(way));
    const float   a     = in ? 0.f : there.fraction;
    const float   b     = out || !back.hit ? 1.f : 1.f - back.fraction;
    constexpr int steps = 12;
    for (int k = 0; k <= steps; k++)
    {
        const float t = a + (b - a) * static_cast<float>(k) / static_cast<float>(steps);
        if (pointDepth(shape, b3OffsetPos(from, b3MulSV(t, way))) > give)
        {
            return true;
        }
    }
    return false;
}
} // namespace

// Game traces deliberately skip the shooter. Check the drawn barrel and outgoing ray against
// its actual articulated parts, including a muzzle that starts inside a shape (ray casts miss it). A graze no deeper
// than gunGraze is let by; the barrel no deeper than its gun may go into its body (gunGive).
bool ragdollBlocksShot(int num, const edict_t* gun, const glm::vec3& muzzle, const glm::vec3& end)
{
    const RagdollBodies* r = ragdollOf(num);
    if (!r || !r->rig || !gun)
    {
        return false;
    }
    const glm::vec3 grip{gun->v.origin[0], gun->v.origin[1], gun->v.origin[2]};
    const auto      at     = world->toM(muzzle);
    const auto      barrel = world->toM(grip - muzzle);
    const auto      shot   = world->toM(end - muzzle);
    const float     give = gunGive(*r), graze = gunGraze(*r);
    for (int b = 0; b < r->count; ++b)
    {
        if (partCut(*r, b) || r->rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        za::Array<b3ShapeId, maxBodyShapes> shapes{};
        const int n = b3Body_GetShapes(r->body[static_cast<za::SizeT>(b)], shapes.data(), static_cast<int>(shapes.size()));
        for (int i = 0; i < n; ++i)
        {
            const b3ShapeId shape = shapes[static_cast<za::SizeT>(i)];
            if ((b3Shape_GetFilter(shape).categoryBits & catGun) == 0 &&
                (linePast(shape, at, shot, graze) || (weaponMeetsPart(*r, b) && linePast(shape, at, barrel, give))))
            {
                return true;
            }
        }
    }
    return false;
}

#ifndef QVR_NO_TESTS
namespace
{
za::Vector<glm::vec3> gripTestSkin; // seat-shared: scratch for a server test, overwritten on every sample.
}
// Centre penetration, in game units. A stock brushing a shoulder should not count.
void ragdollGripDepth(int num, float& hand, float& gun)
{
    hand = gun             = -1.f;
    const RagdollBodies* r = ragdollOf(num);
    if (!r || !gunOn(*r, 0))
    {
        return;
    }
    const za::Vector<int>*       verts = nullptr;
    const za::Vector<glm::vec3>* rest  = nullptr;
    rigpose::Rigid               frame;
    auto&                        skin = gripTestSkin;
    b3Transform                  fit;
    edict_t*                     ent = EDICT_NUM(num);
    if (!qvr::agarms::handSkin(modelOf(ent), 0, verts, rest, frame) || !verts || !verts->size() ||
        !ragdoll::server::skinnedVertices(num, skin) || !fittedBox(*r, ent, 0, fit))
    {
        return;
    }
    glm::vec3 sum{};
    for (int v : *verts)
    {
        if (v < 0 || static_cast<za::SizeT>(v) >= skin.size())
        {
            return;
        }
        sum += skin[static_cast<za::SizeT>(v)];
    }
    hand = gun       = 0.f;
    const b3Pos palm = world->toM(sum / static_cast<float>(verts->size()));
    const b3Pos grip = b3Body_GetWorldPoint(r->body[static_cast<za::SizeT>(r->gunPart[0])], fit.p);
    for (int b = 0; b < r->count; ++b)
    {
        if (ragdoll::boneRegion(r->rig->bones[b]) != VR_REGION_BODY || partCut(*r, b))
        {
            continue;
        }
        za::Array<b3ShapeId, maxBodyShapes> shapes{};
        const int n = b3Body_GetShapes(r->body[static_cast<za::SizeT>(b)], shapes.data(), static_cast<int>(shapes.size()));
        for (int i = 0; i < n; ++i)
        {
            const b3ShapeId shape = shapes[static_cast<za::SizeT>(i)];
            hand                  = za::max(hand, world->m2u * pointDepth(shape, palm));
            gun                   = za::max(gun, world->m2u * pointDepth(shape, grip));
        }
    }
}

float ragdollLineInside(int num, const glm::vec3& from, const glm::vec3& to, const char*& part)
{
    part                   = "-";
    const RagdollBodies* r = ragdollOf(num);
    if (!r || !r->rig)
    {
        return -1.f;
    }
    constexpr int                     steps = 48;
    za::Array<int, ragdoll::maxBones> in{};
    int                               any = 0;
    for (int k = 0; k <= steps; k++)
    {
        const b3Pos at    = world->toM(glm::mix(from, to, static_cast<float>(k) / static_cast<float>(steps)));
        bool        inOne = false;
        for (int b = 0; b < r->count; b++)
        {
            if (!weaponMeetsPart(*r, b) || ragdoll::boneRegion(r->rig->bones[b]) == VR_REGION_ARM)
            {
                continue;
            }
            za::Array<b3ShapeId, maxBodyShapes> shapes{};
            const int n = b3Body_GetShapes(r->body[static_cast<za::SizeT>(b)], shapes.data(), static_cast<int>(shapes.size()));
            for (int i = 0; i < n; i++)
            {
                const b3ShapeId shape = shapes[static_cast<za::SizeT>(i)];
                if ((b3Shape_GetFilter(shape).categoryBits & catGun) == 0 && pointDepth(shape, at) > 0.f)
                {
                    in[static_cast<za::SizeT>(b)]++;
                    inOne = true;
                    break;
                }
            }
        }
        any += inOne ? 1 : 0;
    }
    int most = 0;
    for (int b = 0; b < r->count; b++)
    {
        if (in[static_cast<za::SizeT>(b)] > most)
        {
            most = in[static_cast<za::SizeT>(b)];
            part = r->rig->bones[b].name;
        }
    }
    return glm::distance(from, to) * static_cast<float>(any) / static_cast<float>(steps + 1);
}
#endif

float ragdollGunInBody(int num, float& chest, const char*& part)
{
    chest                  = 0.f;
    part                   = "-";
    const RagdollBodies* r = ragdollOf(num);
    if (!r || !r->rig)
    {
        return -1.f;
    }
    edict_t*  e    = EDICT_NUM(num);
    const int side = r->active.aim.gunArm >= 0 ? 1 - r->active.aim.gunArm : gunOn(*r, 0) ? 0 : 1;
    if (!gunOn(*r, side))
    {
        return -1.f;
    }
    const za::SizeT i = static_cast<za::SizeT>(side);
    b3Transform     at;
    if (!fittedBox(*r, e, side, at))
    {
        at = r->gunLocal[i];
    }
    const b3BodyId hand = r->body[static_cast<za::SizeT>(r->gunPart[i])];
    float          most = 0.f;
    for (int b = 0; b < r->count; b++)
    {
        const ragdoll::Bone& bone   = r->rig->bones[b];
        const int            region = ragdoll::boneRegion(bone);
        bool                 own    = false; // (the arm that holds it)
        for (int q = r->gunPart[i]; q >= 0 && ragdoll::boneRegion(r->rig->bones[q]) == VR_REGION_ARM;
             q     = r->rig->bones[q].parent)
        {
            own = own || q == b;
        }
        if (own || partCut(*r, b) || bone.joint == ragdoll::Joint::Loose || !ZA_STRNCMP(bone.name, "clavicle", 8) ||
            (region == VR_REGION_ARM && !ZA_STRNCMP(bone.name, "hand", 4)))
        {
            continue; // (the other hand may hold it too)
        }
        za::Array<b3ShapeId, maxBodyShapes> shapes{};
        const int n = b3Body_GetShapes(r->body[static_cast<za::SizeT>(b)], shapes.data(), static_cast<int>(shapes.size()));
        for (int k = 0; k < n; k++)
        {
            const b3ShapeId shape = shapes[static_cast<za::SizeT>(k)];
            if (b3Shape_GetFilter(shape).categoryBits & catGun)
            {
                continue;
            }
            constexpr int steps = 4; // (each way from its middle)
            for (int g = 0; g < (2 * steps + 1) * 9; g++)
            {
                const glm::vec3 grid{static_cast<float>(g / 9 - steps) / static_cast<float>(steps),
                                     static_cast<float>(g % 9 / 3 - 1),
                                     static_cast<float>(g % 3 - 1)};
                const b3Vec3    p = b3Add(at.p, b3RotateVector(at.q, b3v(r->gunHalf[i] * grid)));
                const float     d = 100.f * pointDepth(shape, b3Body_GetWorldPoint(hand, p));
                if (!ZA_STRNCMP(bone.name, "chest", 5))
                {
                    chest = za::max(chest, d);
                }
                else if (d > most)
                {
                    most = d;
                    part = bone.name;
                }
            }
        }
    }
    return most;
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
            // Sample the hand fitted to this step's skeleton. Its network entity can be one
            // step behind it, and measuring the collision shape alone misses a slipping grip.
            if (drift >= 0.f)
            {
                const auto  centre      = world->toU(b3Body_GetWorldPoint(body, fit.p));
                const auto  rot         = glm::normalize(fromB3(b3Body_GetRotation(body)) * fromB3(fit.q));
                int         deepestPart = -1;
                const float posed       = boxDepth(*r, centre, rot, r->gunHalf[i] * world->m2u, deepestPart, true);
                Con_Printf("gun pose: %d side %d depth %.3f in %s, collision %.3f drift %.3f\n",
                           num,
                           side,
                           posed,
                           deepestPart < 0 ? "-" : r->rig->bones[deepestPart].name,
                           d,
                           drift);
            }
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
