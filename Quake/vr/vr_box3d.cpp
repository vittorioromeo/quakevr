#include "vr_api_progs.h"
#include <stdint.h>
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "progdefs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_engine_server.hpp"
#include "vr_entclass.hpp"
#include "vr_box3d.hpp"
#include "vr_geomod_water.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_held.hpp"
#include "vr_jobs.hpp"
#include "vr_mem_reset.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragdoll_server.hpp"
#include "vr_units.hpp"
#include "vr_weapons.hpp"
// vr_box3d.cpp -- the rigid bodies in Box3D, the only rigid-body physics; see vr_box3d.hpp and
// docs/vr-port/archive/ROUND21.md, "Box3D physics" and "Simplification: Box3D only".
//
// Every body lives in one Box3D world (Erin Catto's engine, Quake/vr/external/box3d), stepped once a server frame
// at the end of SV_Physics, after every entity has thought and moved (VR_PhysicsFrameEnd), so bodies also collide
// with each other (stacks, piles). (Quake VR's own solver, before, moved each body on its own and nothing stacked;
// it is kept on the branch archive/old-solver-stacking.)
//
// - The world: a static triangle mesh of the map's faces (the world model's, as drawn: sky and liquid faces left
//   out; clip brushes have no faces and point traces ignore them too, as the old solver's corners did).
// - Brush entities (doors, plats, trains, buttons, walls, rotating brushes: SOLID_BSP) are bodies made of their
//   model's solid leaves (hull 0: each a convex hull): kinematic while they move, driven each frame from their origin
//   and angles with the velocity that gets them there, so what rests on them rides them; static while they rest, so
//   nothing fast crosses them.
// - Monsters and other solid boxes (SOLID_BBOX, SOLID_SLIDEBOX with a size) are kinematic boxes, Quake's; players
//   (vr_box3d_player_push) kinematic capsules of their body's width. Kinematic bodies push props one way.
// - Props (.vr_rigid toss and bounce entities: thrown weapons, ammo and health boxes, backpacks, armour, gibs,
//   heads) are dynamic bodies: the convex hull of the drawn model (an alias model's frame: weapons, backpacks,
//   armour, gibs rest on their sides as drawn; a brush model's faces: the boxes as drawn, not Quake's padded box). Mass
//   from the volume and a density per kind (or the Mass set for its model: Held Object Offsets, vr_props.inc). Carried
//   ones (in a hand, or both) are kinematic, following the hand, so they push other props. Solid props (.vr_rigid 2:
//   the explosive boxes) stay SOLID_BBOX, their Quake box kept round them as they turn (solidBox), and report their
//   hard hits (.vr_impact).
// - Corpses lying still (vr_corpse_collide; "Corpses in the physics" below, archive/ROUND21.md, "Corpse collision") are
// bodies
//   props rest on and held things meet: fixed (kinematic) or heavy dynamic bodies, their lying box or hulls fitted to
//   their pose. Players and monsters meet them in Quake's moves as set (VR_CorpseBox).
// - The players' hands are kinematic spheres at their fists that push solid props (syncHands, vr_box3d_hand_push).
// - Players stand on solid props (vr_box3d_player_stand, "Standing on props": capsuleStandsOn, beforeStanding,
//   pressStanding, rideStanding): ground to Quake's movement, their weight pressing, carried as the prop moves. Their
//   boxes meet a solid prop's drawn box as turned, as a round column (vr_box3d_player_shape: VR_PropClip, propShape).
// - Shots and missiles (rockets, nails, grenades, lasers, the grappling hook; the guns' traces) meet a solid prop's
// drawn
//   box as turned, not its Quake box (vr_box3d_shot_shape: VR_PropShotClip, shotShape).
// - And kinematic bodies at full speed that push the other props and hold them up (syncReach, archive/ROUND21.md,
// "Hands and
//   weapons as bodies"): an empty hand's open hand or fist (vr_box3d_hand_props; not grenades, which the palm catches),
//   a held weapon's drawn hull (vr_box3d_weapon_push: a grenade is batted). What was inside one as it was made (let go
//   of, thrown, a weapon taken) passes through it until clear; what is heavier than vr_box3d_hand_hold_mass slips off.
//   They push by mass (pushShare, limitPushes: vr_box3d_hand_mass, vr_box3d_weapon_arm_mass and each weapon's Mass,
//   vr_box3d_push_force), as do the fists' spheres and the carried props: a flick barely moves a heavy prop.
// - Box3D is authoritative for props: their origin, angles, velocity (.velocity, the centre of mass's), spin
//   (.vr_spin, rad/s) and sleep (FL_ONGROUND and its groundentity) are written back every frame. What QC changes
//   (a throw, a nudge, a force grab's drop, a knock, a teleport, keepInWorld's put-back) is seen against what was
//   written last and fed in, waking the body.
// - The old solver's behaviours were kept: the monsters' hit box along a thrown thing's flight (vr_throw_hitbox),
//   touches of what props hit (QC's damage), water (lift by depth, drag, floating flat, the bob), the splashes (the
//   water transition), vr_throw_restitution and vr_throw_friction as the materials, vr_throw_spin_drag.
// - A throw's spin settles in the air (spinAlign, vr_throw_spin_align): Box3D integrates the gyroscopic torque
//   (solver.c's b3IntegrateVelocitiesTask: implicit, one Newton step, always on), so a free body precesses and flips
//   about its middle axis as a real one does, but nothing takes energy from a tumble, so it never settles on its
//   steadiest axis as a thrown axe does. spinAlign does that, until the throw first touches anything.
//
// Single-threaded: the world has one worker and no task callbacks, which Box3D runs serially (each task inline:
// b3DefaultAddTaskFcn in physics_world.c); no scheduler, no threads. Deterministic: the same calls in the same
// order (entities in edict order) give the same result.
//
// The code is in parts (vr_box3d_*.cpp, one area each; this file: the world, its helpers, settings,
// building and destroying it, tool joints); vr_box3d_internal.hpp has what they share and the list.

#include "vr_box3d_internal.hpp"
#include "vr_box3d_ahead.hpp"

#include "vr_admelee.hpp"
#include "vr_edictindex.hpp"
#include "vr_geom.hpp"
#include "vr_trace_server.hpp"
#include "cvars/vr_cvars_adgun.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_core.h"

namespace box3d::detail
{
[[nodiscard]] const char* kindName(Kind k)
{
    switch (k)
    {
        case Kind::Prop:
            return "prop";
        case Kind::Held:
            return "held";
        case Kind::Mover:
            return "mover";
        case Kind::Actor:
            return "actor";
        case Kind::Player:
            return "player";
        case Kind::Fixture:
            return "fixture";
        case Kind::Corpse:
            return "corpse";
        default:
            return "none";
    }
}
using geom::store;
using geom::vec;
[[nodiscard]] qmodel_t* modelOf(edict_t* ent)
{
    const int index = static_cast<int>(ent->v.modelindex);
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}
[[nodiscard]] bool hasFlag(edict_t* ent, int flag)
{
    return (static_cast<int>(ent->v.flags) & flag) != 0;
}
void setFlag(edict_t* ent, int flag, bool on)
{
    const int flags = static_cast<int>(ent->v.flags);
    ent->v.flags    = static_cast<float>(on ? flags | flag : flags & ~flag);
    VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
}
[[nodiscard]] float gravityScaleOf(edict_t* ent)
{
    const eval_t* val = GetEdictFieldValue(ent, qcvm->extfields.gravity);
    return val && val->_float ? val->_float : 1.f;
}

// A solid prop (.vr_rigid 2: an explosive box): SOLID_BBOX, so shots, players and monsters meet it, its Quake box kept
// round its drawn shape as it turns (solidBox).
[[nodiscard]] bool isSolidProp(edict_t* ent)
{
    const int ofs = fields().vr_rigid;
    return ofs >= 0 && fieldFloat(ent, ofs) >= 2.f;
}

// The prop's box as drawn, in its axes from its origin (vr_rigid.cpp's localBox: the networked scale and offset,
// the weapon scaling; never thinner than a unit).
void localBox(edict_t* ent, qmodel_t* model, glm::vec3& lo, glm::vec3& hi)
{
    if (model && model->type == mod_brush && geomoddoors::isBody(ent))
    {
        lo = geom::vec(model->mins); // (a door's body: its entity's box follows its turn, writeProp)
        hi = geom::vec(model->maxs);
        return;
    }
    if (model && model->type == mod_brush && isSolidProp(ent))
    {
        // (its Quake box follows its turn: solidBox; + its model_offset: a map's own box, a submodel drawn round its
        // middle, the rerelease's func_explode)
        const glm::vec3 offset = fields().model_offset >= 0 ? fieldVec(ent, fields().model_offset) : glm::vec3{0.f};
        lo                     = geom::vec(model->mins) + offset;
        hi                     = geom::vec(model->maxs) + offset;
        const float size       = props::drawnSize(model); // its Size (Held Object Offsets; the alias models': modelBox)
        lo *= size;
        hi *= size;
    }
    else if (!model || model->type != mod_alias)
    {
        lo = vec(ent->v.mins);
        hi = vec(ent->v.maxs);
        // A brush item's (an ammo box's) Size (Held Object Offsets). Not for a SOLID_BBOX one: solidBox writes its
        // Quake box from this, which would grow again each time.
        if (static_cast<int>(ent->v.solid) != SOLID_BBOX)
        {
            const float size = props::drawnSize(model);
            lo *= size;
            hi *= size;
        }
    }
    else
    {
        const FieldOffsets& f = fields();
        held::modelBox(model,
                       fieldVec(ent, f.model_scale),
                       fieldVec(ent, f.model_scale_origin),
                       fieldVec(ent, f.model_offset),
                       lo,
                       hi);
    }
    const glm::vec3 centre = (lo + hi) * 0.5f;
    const glm::vec3 half   = glm::max((hi - lo) * 0.5f, glm::vec3{0.5f});
    lo                     = centre - half;
    hi                     = centre + half;
}

namespace
{
// Water, as the old solver's: things float (items, backpacks, thrown weapons: 60% under at rest); gibs sink, slowly.
constexpr float floatDensity = 1.f / 0.6f; // relative to water's (the lift's scale)
constexpr float sinkDensity  = 0.5f;
} // namespace

[[nodiscard]] float waterDensity(edict_t* ent)
{
    const bool      gib   = hasFlag(ent, physics::FL_FORCEGRABBABLE) && !hasFlag(ent, FL_ITEM);
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const bool      wood  = modelmeta::is(model, modelmeta::Id::Vrtorch) ||
                            modelmeta::has(model, modelmeta::Trait::Plank); // (a crate's pieces float)
    if (model)
    {
        // The generic grabbable drag nearly suspends a small grenade for its
        // whole flight. Give the same shell the same response regardless of owner.
        if (isGrenade(model))
            return 0.15f;
        if (const float stone = props::stoneDensity(model); stone > 0.f)
        {
            return 1000.f / stone; // a rock or a brick (vr_debris.cpp) sinks as stone does, faster than a gib
        }
    }
    return gib && !wood ? sinkDensity : floatDensity; // (a taken wall torch, a crate's piece are wood: they float)
}

namespace
{
// The world's point hull: the liquid leaves' (SV_PointContents').
[[nodiscard]] hull_t* worldPointHull()
{
    return &sv.worldmodel->hulls[0];
}

// The deepest node of the world's hull 0 above every point (x, y, z), z from `zlo` to `zhi`: SV_HullPointContents
// from it gives what it gives from the root, for any point of that column. Each plane's distance is the expression
// SV_HullPointContents works out, a monotone function of z (x and y fixed), so the ends on one side put the whole
// column there. (A leaf's contents, below 0, when the column is in one leaf.)
[[nodiscard]] int columnNode(float x, float y, float zlo, float zhi)
{
    hull_t* hull = worldPointHull();
    vec3_t  a{x, y, zlo}, b{x, y, zhi};
    int     num = 0;
    while (num >= 0)
    {
        const mclipnode_t* node  = hull->clipnodes + num;
        const mplane_t*    plane = hull->planes + node->planenum;
        float              da, db;
        if (plane->type < 3)
        {
            da = a[plane->type] - plane->dist;
            db = b[plane->type] - plane->dist;
        }
        else
        {
            da = DoublePrecisionDotProduct(plane->normal, a) - plane->dist;
            db = DoublePrecisionDotProduct(plane->normal, b) - plane->dist;
        }
        if ((da < 0) != (db < 0))
        {
            break;
        }
        num = node->children[da < 0 ? 1 : 0];
    }
    return num;
}

// Whether (x, y, z) is in water, slime or lava (SV_PointContents' answer), the hull walked from `node`
// (columnNode's, for a point of its column). `mayFlood`: whether geomodwater::mayAffectColumn saw a flood in this column.
[[nodiscard]] int wetContentsFrom(int node, float x, float y, float z, bool mayFlood)
{
    vec3_t p{x, y, z};
    int    contents = SV_HullPointContents(&sv.worldmodel->hulls[0], node, p); // (SV_PointContents' steps)
    if (worldtrace::isLiquid(contents))
    {
        contents = worldtrace::liquidKind(contents); // (a current: water)
        mayFlood = true;
    }
    return mayFlood ? VR_LiquidContents(sv.worldmodel, p, contents) : contents;
}

[[nodiscard]] bool wetFrom(int node, float x, float y, float z, bool mayFlood)
{
    return worldtrace::isLiquid(wetContentsFrom(node, x, y, z, mayFlood));
}
} // namespace

// The part of the column from `lo` to `hi` (z) at `c` under water (0 to 1), by the BSP's liquid leaves. Every point
// it tries is on one column: the hull's walk down to that column's node is done once (MG3.md M3-28: a body's
// 2 to 15 point tests each step, 0.26 ms a frame of secret2's fight).
namespace
{
// submerged(), and what it found of the column for submergedKept: `wetLo` the lowest point found wet (lo, or the middle
// with the bottom in a floor; the column's bottom in one liquid leaf), `surface` the liquid's top (the column's top
// when all of it is under).
[[nodiscard]] float submergedColumn(const glm::vec3& c, float lo, float hi, int* outContents, float& wetLo, float& surface)
{
    const float zmin     = za::min(lo, c.z);
    const float zmax     = za::max(hi, c.z);
    const int   node     = columnNode(c.x, c.y, zmin, zmax);
    const bool  mayFlood = geomodwater::mayAffectColumn(c.x, c.y, zmin, zmax);
    // Single-leaf column clear of carved flood cells: no per-point walk or binary search needed.
    if (node < 0 && !mayFlood)
    {
        if (!worldtrace::isLiquid(node))
        {
            return 0.f;
        }
        const int liq = wetContentsFrom(node, c.x, c.y, c.z, false);
        if (!worldtrace::isLiquid(liq))
        {
            return 0.f;
        }
        if (outContents)
        {
            *outContents = liq;
        }
        wetLo   = zmin;
        surface = zmax;
        return 1.f;
    }
    float under = lo;
    int   liq   = wetContentsFrom(node, c.x, c.y, lo, mayFlood);
    if (!worldtrace::isLiquid(liq))
    {
        liq = wetContentsFrom(node, c.x, c.y, c.z, mayFlood);
        if (!worldtrace::isLiquid(liq))
        {
            return 0.f;
        }
        under = c.z; // the bottom in a floor
    }
    if (outContents)
    {
        *outContents = liq;
    }
    wetLo = under;
    if (wetFrom(node, c.x, c.y, hi, mayFlood))
    {
        surface = hi;
        return 1.f;
    }
    float above = hi;
    for (int i = 0; i < 7; i++)
    {
        const float mid                                          = (under + above) * 0.5f;
        (wetFrom(node, c.x, c.y, mid, mayFlood) ? under : above) = mid;
    }
    surface = (under + above) * 0.5f;
    return CLAMP(0.f, (surface - lo) / za::max(hi - lo, 0.01f), 1.f);
}
} // namespace

[[nodiscard]] float submerged(const glm::vec3& c, float lo, float hi, int* outContents)
{
    float wetLo = 0.f, surface = 0.f;
    return submergedColumn(c, lo, hi, outContents, wetLo, surface);
}

// (box3dpre) A body lying, floating or bobbing in place asked the world for its column's water every tick: up to ten
// points, each through the flood's cells and, in a crater under a flood, every piece of the carved brush there (his
// profiler3.sav: up to 50 us a body, 6 ms a tick). The column's water does not change while the floods and the carved
// world stay as they are (World::waterEpoch), so what one test found of it serves the next ticks: the surface between
// the lowest point found wet and the highest found dry (submerged()'s own assumption: one surface between them).
[[nodiscard]] float submergedKept(WaterColumn& k, const glm::vec3& c, float lo, float hi, int* outContents, bool* kept)
{
    using State           = WaterColumn::State;
    constexpr float tol   = 1.f; // units: the column's reach round where it was tested
    const za::U32   epoch = world->waterEpoch;
    const bool      same  = epoch != 0u && k.state != State::None && k.epoch == epoch && za::abs(c.x - k.x) <= tol &&
                            za::abs(c.y - k.y) <= tol;
    if (kept)
    {
        *kept = false;
    }
    if (same)
    {
        float part = -1.f;
        if (k.state == State::Dry)
        {
            part = za::abs(lo - k.wetLo) <= tol && za::abs(c.z - k.wetHi) <= tol ? 0.f : -1.f;
        }
        else if (k.state == State::Surface)
        {
            const bool under = (lo >= k.wetLo && lo < k.wetHi) || (c.z >= k.wetLo && c.z < k.wetHi);
            part = under && hi > k.wetHi && hi <= k.dryHi ? CLAMP(0.f, (k.wetHi - lo) / za::max(hi - lo, 0.01f), 1.f) : -1.f;
        }
        else
        {
            const bool under = (lo >= k.wetLo && lo <= k.wetHi) || (c.z >= k.wetLo && c.z <= k.wetHi);
            part             = under && hi >= k.wetLo && hi <= k.wetHi ? 1.f : -1.f;
        }
        if (part >= 0.f)
        {
            if (outContents && part > 0.f)
            {
                *outContents = k.contents;
            }
            if (kept)
            {
                *kept = true;
            }
            return part;
        }
    }
    float       wetLo = 0.f, surface = 0.f;
    int         liq  = CONTENTS_EMPTY;
    const float part = submergedColumn(c, lo, hi, &liq, wetLo, surface);
    if (outContents && part > 0.f)
    {
        *outContents = liq;
    }
    if (epoch == 0u)
    {
        k.state = State::None;
        return part;
    }
    WaterColumn n{};
    n.x        = same ? k.x : c.x; // (the column stays where it was first tested: it does not creep with the body)
    n.y        = same ? k.y : c.y;
    n.epoch    = epoch;
    n.contents = liq;
    if (part <= 0.f)
    {
        n.state = State::Dry;
        n.wetLo = lo;
        n.wetHi = c.z;
    }
    else if (surface < hi)
    {
        n.state = State::Surface;
        n.wetLo = wetLo;
        n.wetHi = surface;
        n.dryHi = hi;
        if (same && k.state == State::Surface && za::abs(k.wetHi - surface) <= 0.5f) // (the same surface: both known)
        {
            n.wetLo = za::min(n.wetLo, k.wetLo);
            n.dryHi = za::max(n.dryHi, k.dryHi);
        }
    }
    else
    {
        n.state = State::Full;
        n.wetLo = wetLo;
        n.wetHi = za::max(hi, surface);
        if (same && k.state == State::Full && n.wetLo <= k.wetHi && n.wetHi >= k.wetLo) // (they meet: one stretch)
        {
            n.wetLo = za::min(n.wetLo, k.wetLo);
            n.wetHi = za::max(n.wetHi, k.wetHi);
        }
    }
    k = n;
    return part;
}

// One check for a whole ragdoll (ragdollsInLiquids): the leaves of the world's hull 0 the box reaches
// (SV_PointContents' walk, both sides of a plane the box straddles), and the floods' reach (geomodwater::mayAffectBox).
[[nodiscard]] bool boxMayBeWet(const glm::vec3& lo, const glm::vec3& hi)
{
    if (geomodwater::mayAffectBox(lo, hi))
    {
        return true;
    }
    const hull_t* hull = worldPointHull();
    int           stack[64];
    int           n = 0;
    stack[n++]      = 0;
    while (n > 0)
    {
        int num = stack[--n];
        while (num >= 0)
        {
            const mclipnode_t* node  = hull->clipnodes + num;
            const mplane_t*    plane = hull->planes + node->planenum;
            float              dlo, dhi; // the box's least and greatest distance from the plane
            if (plane->type < 3)
            {
                dlo = lo[plane->type] - plane->dist;
                dhi = hi[plane->type] - plane->dist;
            }
            else
            {
                dlo = dhi = -plane->dist;
                for (int a = 0; a < 3; a++)
                {
                    const float nrm = plane->normal[a];
                    dlo += nrm * (nrm >= 0.f ? lo[a] : hi[a]);
                    dhi += nrm * (nrm >= 0.f ? hi[a] : lo[a]);
                }
            }
            if (dlo >= 0.f)
            {
                num = node->children[0];
            }
            else if (dhi < 0.f)
            {
                num = node->children[1];
            }
            else
            {
                if (n >= 64)
                {
                    return true; // (too many to walk: it may be)
                }
                stack[n++] = node->children[1];
                num        = node->children[0];
            }
        }
        if (worldtrace::isLiquid(num))
        {
            return true;
        }
    }
    return false;
}

// Weapons (thrown, dropped, or a map's weapon pickup) and keys: hard, detailed shapes.
[[nodiscard]] bool isWeaponLike(edict_t* ent)
{
    return entclass::isWeaponLike(ent);
}

// A live grenade that can be caught (QC vr_grenade.qc: an ogre's, a multi-grenade ogre's, or the player's with
// vr_grenade_catch 2) as a rigid body, or a pouch grenade (the proximity grenade too): Quake's grenade models. Hard and
// heavy, it bounces as Quake's grenades did, and never meets its thrower's own body (Quake's rule for a missile and its
// owner: it leaves the ogre it is thrown from).
[[nodiscard]] bool isGrenade(const qmodel_t* model)
{
    return model->type == mod_alias && modelmeta::isQuakeGrenade(model);
}

// Densities (kg/m^3) of the props' hulls: only their ratios matter (what knocks what how far).
[[nodiscard]] float densityOf(edict_t* ent, const qmodel_t* model)
{
    if (geomoddoors::isBody(ent))
    {
        return geomoddoors::density(ent); // a door off its hinges, its pieces: a crate's, by its material (doorgrab)
    }
    if (model->type == mod_brush)
    {
        return 400.f; // ammo and health boxes: full of shells, nails, cells, medkits
    }
    if (isGrenade(model))
    {
        return 2000.f; // an iron shell full of explosive
    }
    if (modelmeta::has(model, modelmeta::Trait::LiveShell))
    {
        return 1300.f; // a shotgun shell: plastic, lead shot, a brass head (its slot's Mass sets it: 40 g)
    }
    if (modelmeta::has(model, modelmeta::Trait::Magazine) || modelmeta::has(model, modelmeta::Trait::LiveRound))
    {
        return 1500.f; // a magazine: a steel box of nails, a cell (its slot's Mass sets it)
    }
    if (const float stone = props::stoneDensity(model); stone > 0.f)
    {
        return stone; // the rocks and bricks lying about (vr_debris.cpp)
    }
    if (isWeaponLike(ent))
    {
        return 700.f; // guns and blades (their hulls are partly air), keys
    }
    if (hasFlag(ent, FL_ITEM))
    {
        return modelmeta::has(model, modelmeta::Trait::ContainsArmor) ? 600.f : 250.f; // armour; backpacks
    }
    return 1000.f; // gibs and heads: flesh
}

// A Mass set for the prop's model (Held Object Offsets, vr_props.inc), kg; else a weapon's own (a weapon lying about or
// thrown weighs what it weighs in the hand: Weapon Weights' Mass, vr_weapons.inc); 0: none (its volume times its
// density: a crowbar's hull made it 0.6 kg of its 2.2, and it landed with the light metal sounds).
[[nodiscard]] float propMassSetting(const qmodel_t* model)
{
    return model ? za::max(props::valueFor(model, props::Key::Mass), 0.f) : 0.f;
}
[[nodiscard]] float weaponMassSetting(edict_t* ent, const qmodel_t* model)
{
    const int slot = model && isWeaponLike(ent) ? weapons::slotForModel(model) : -1;
    return slot >= 0 && slot != weapons::fistSlot() ? za::max(weapons::value(slot, weapons::Key::Mass), 0.f) : 0.f;
}
[[nodiscard]] float massSetting(edict_t* ent, const qmodel_t* model)
{
    // Its own (QC .vr_prop_mass: a small gib, the gibs' models scaled down) over its model's.
    if (const float own = ent && fields().vr_prop_mass >= 0 ? fieldFloat(ent, fields().vr_prop_mass) : 0.f; own > 0.f)
    {
        return own;
    }
    // A broken door's piece: its cell's volume in crates, by its material and Door Debris Weight (doorgrab).
    if (const float bit = ent ? geomoddoors::bitMass(ent) : 0.f; bit > 0.f)
    {
        return bit;
    }
    const float prop = propMassSetting(model);
    return prop > 0.f ? prop : weaponMassSetting(ent, model);
}

// Soft things (backpacks, gibs, heads) land with a thud: no bounce, and their tumble dies away fast on the ground (a
// rigid hull of a backpack lands on an edge and tumbles down a gentle slope like a crate).
[[nodiscard]] bool isSoft(edict_t* ent, const qmodel_t* model)
{
    return model->type == mod_alias && !isWeaponLike(ent) && !modelmeta::has(model, modelmeta::Trait::ContainsArmor) &&
           !isGrenade(model) && !modelmeta::has(model, modelmeta::Trait::LiveShell) &&
           !modelmeta::has(model, modelmeta::Trait::Magazine) && !modelmeta::has(model, modelmeta::Trait::LiveRound) &&
           props::stoneDensity(model) <= 0.f; // (rocks and bricks are hard; a shell bounces and rolls)
}

// Whether part `b` of `r` was cut off (its body is the part it was cut from's).
[[nodiscard]] bool partCut(const RagdollBodies& r, int b)
{
    return (r.cut & (1u << b)) != 0;
}

// How many parts `r` has (not cut off).
[[nodiscard]] int partsLeft(const RagdollBodies& r)
{
    int n = 0;
    for (int b = 0; b < r.count; b++)
    {
        n += (r.cut & (1u << b)) ? 0 : 1;
    }
    return n;
}
[[nodiscard]] bool toolPinned(int num)
{
    for (const ToolPin& pin : toolRecords.pinned)
        if (pin.num == num)
            return true;
    return false;
}

namespace
{
void runStepTask(void* p)
{
    StepTask&           t       = *static_cast<StepTask*>(p);
    qcvm_t* const       vm      = qcvm;
    globalvars_t* const globals = pr_global_struct;
    qcvm                        = t.vm;
    pr_global_struct            = t.globals;
    t.fn(t.context);
    qcvm             = vm;
    pr_global_struct = globals;
}
} // namespace

// Box3D's b3EnqueueTaskCallback (`user`: the world's StepTasks): on the pool; with one worker, no pool or past the
// bound, here and now (nullptr: nothing to finish).
void* enqueueStepTask(b3TaskCallback* fn, void* context, void* user, b3TaskType /*type*/)
{
    StepTasks&        w    = *static_cast<StepTasks*>(user);
    jobs::Pool* const pool = jobs::pool();
    const int         n    = static_cast<int>(w.tasks.size());
    const int         i    = w.workers > 1 && pool ? w.next.fetchAddRelaxed(1) : n;
    if (i >= n)
    {
        fn(context);
        return nullptr;
    }
    StepTask& t = w.tasks[static_cast<za::SizeT>(i)];
    t.fn        = fn;
    t.context   = context;
    t.vm        = qcvm;
    t.globals   = pr_global_struct;
    t.task.post(*pool, runStepTask, &t);
    return &t;
}

// Box3D's b3FinishTaskCallback: returns once the task ran (on this thread if no worker has started it).
void finishStepTask(void* task, void* /*user*/)
{
    static_cast<StepTask*>(task)->task.wait();
}

void applySimdWidth(b3WorldId id)
{
    b3World_EnableSSE2Fallback(id, true); // (SSE2's 4 lanes: AVX2's 8 measured no faster in the game, ROUND22; cleanup1 took its switch out)
    b3World_EnableMeshGhostHandling(id, vr_box3d_mesh_ghosts.value != 0.f); // (a Box3D local change: box3dup)
}

namespace
{
// Box3D's workers: the game's pool's and this thread, at most vr_box3d_workers (0: no cap but Box3D's 32); 1 (the step
// on this thread alone) with vr_box3d_threads 0, without a pool, with vr_jobs_parallel 0 (the single-threaded
// reference), while vr_debug_box3d 2 prints from the callbacks (only the main thread prints), or while fewer than vr_box3d_threads_bodies
// bodies are awake (`awake`; with `current` workers above one, back to one under three quarters of it, so it doesn't
// flip each frame): a smaller step costs more handed out than on one thread (archive/ROUND21.md, "Box3D on the pool").
[[nodiscard]] int stepWorkers(int awake, int current)
{
    const float least = za::max(vr_box3d_threads_bodies.value, 0.f) * (current > 1 ? 0.75f : 1.f);
    if (!vr_box3d_threads.value || !jobs::pool() || !jobs::parallel() || vr_debug_box3d.value >= 2.f ||
        static_cast<float>(awake) < least)
    {
        return 1;
    }
    const int cap = vr_box3d_workers.value >= 1.f ? static_cast<int>(vr_box3d_workers.value) : B3_MAX_WORKERS;
    return za::clamp(za::min(cap, jobs::workers() + 1), 1, B3_MAX_WORKERS);
}
} // namespace

[[nodiscard]] glm::quat turnOf(const float* angles, bool brush)
{
    return glm::normalize(glm::quat_cast(held::axesFromAngles(angles, brush)));
}
[[nodiscard]] void* userOf(int num)
{
    return reinterpret_cast<void*>(static_cast<intptr_t>(num));
}
[[nodiscard]] int numOf(b3ShapeId shape)
{
    return static_cast<int>(reinterpret_cast<intptr_t>(b3Shape_GetUserData(shape)));
}
[[nodiscard]] Slot& slotOf(int num)
{
    if (num >= static_cast<int>(world->slots.size()))
    {
        world->slots.resize(static_cast<za::SizeT>(num) + 64);
    }
    return world->slots[num];
}
void markSlotKind(int num, Kind kind)
{
    const auto word = static_cast<za::SizeT>(num) >> 6;
    if (word >= world->slotsActive.size())
    {
        world->slotsActive.resize(word + 1);
    }
    World::SlotBits& b = world->slotsActive[word];
    const auto set = [bit = za::U64{1} << (num & 63)](za::U64& bits, bool on) { bits = on ? bits | bit : bits & ~bit; };
    set(b.all, kind != Kind::None);
    set(b.prop, kind == Kind::Prop);
    set(b.held, kind == Kind::Held);
    set(b.corpse, kind == Kind::Corpse);
}
int nextActiveSlot(int from, unsigned kinds)
{
    const za::Vector<World::SlotBits>& bits   = world->slotsActive;
    const auto                         wanted = [kinds](const World::SlotBits& b)
    {
        return ((kinds & slotsAll) ? b.all : 0) | ((kinds & slotsProp) ? b.prop : 0) |
               ((kinds & slotsHeld) ? b.held : 0) | ((kinds & slotsCorpse) ? b.corpse : 0);
    };
    auto w = static_cast<za::SizeT>(from + 1) >> 6;
    if (w >= bits.size())
    {
        return 0;
    }
    za::U64 word = wanted(bits[w]) & (~za::U64{0} << ((from + 1) & 63));
    while (!word)
    {
        if (++w >= bits.size())
        {
            return 0;
        }
        word = wanted(bits[w]);
    }
    return static_cast<int>(w << 6) + __builtin_ctzll(word);
}
void destroyBody(Slot& s)
{
    markSlotKind(static_cast<int>(&s - world->slots.data()), Kind::None); // (first: both ends below empty the slot)
    if (s.ragdoll >= 0 && s.ragdoll < static_cast<int>(world->ragdolls.size()))
    {
        // A ragdoll's parts (their joints go with them), the hands holding it, and the client's drawing of it.
        RagdollBodies& r = world->ragdolls[static_cast<za::SizeT>(s.ragdoll)];
        // (The players' hand slots let go with the grabs (releaseHandSlots): gibbed in the hand, its entity is its head
        // gib from here on, no ragdoll, and the slot still holding it read as "handslot: mismatch" until the QC's next
        // hand frame: a held zombie gibbed, foeshove s0.)
        if (dropGrabsOf(r.num) > 0 && sv.active && r.num < qcvm->num_edicts)
        {
            releaseHandSlots(EDICT_NUM(r.num));
        }
        ragactive::end(r.active); // (its pin's anchor)
        for (int b = 0; b < r.count; b++)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            if (B3_IS_NON_NULL(body) && b3Body_IsValid(body))
            {
                b3DestroyBody(body);
            }
        }
        ragdoll::server::unpublish(r.num);
        --world->liveRagdolls;
        r = RagdollBodies{};
        s = Slot{};
        return;
    }
    if (B3_IS_NON_NULL(s.body) && b3Body_IsValid(s.body))
    {
        wakeUntried(s.body);
        b3DestroyBody(s.body);
    }
    s = Slot{};
}
void updateSettings()
{
    if (const int workers = stepWorkers(b3World_GetAwakeBodyCount(world->id), world->tasks.workers);
        workers != world->tasks.workers)
    {
        b3World_SetWorkerCount(world->id, workers);
        world->tasks.workers = workers;
    }
    const float g = sv_gravity.value;
    if (g != world->gravity)
    {
        b3World_SetGravity(world->id, b3Vec3{0.f, 0.f, -g / world->m2u});
        world->gravity = g;
    }
    const float friction = za::max(vr_throw_friction.value, 0.f), restitution = CLAMP(0.f, vr_throw_restitution.value, 1.f);
    if (friction == world->friction && restitution == world->restitution)
    {
        return;
    }
    const bool first   = world->friction < 0.f;
    world->friction    = friction;
    world->restitution = restitution;
    if (first)
    {
        return; // (made with them)
    }
    // The materials: vr_throw_friction everywhere (Box3D mixes sqrt(a * b)), the props' vr_throw_restitution (it
    // takes the larger).
    for (const World::LevelPart& p : world->level)
    {
        if (B3_IS_NON_NULL(p.shape))
        {
            b3Shape_SetFriction(p.shape, friction);
        }
    }
    for (const World::BoxSides& b : world->sides)
    {
        if (B3_IS_NON_NULL(b.shape))
        {
            b3Shape_SetFriction(b.shape, friction);
        }
    }
    za::Array<b3ShapeId, 64> shapes{};
    for (Slot& s : world->slots)
    {
        if (s.kind == Kind::None || s.kind == Kind::Corpse) // (a corpse's friction is its own: vr_corpse_collide_friction)
        {
            continue;
        }
        const int count = b3Body_GetShapes(s.body, shapes.data(), static_cast<int>(shapes.size()));
        for (int i = 0; i < count; i++)
        {
            b3Shape_SetFriction(shapes[i], friction);
            if ((s.kind == Kind::Prop || s.kind == Kind::Held) && !s.soft)
            {
                b3Shape_SetRestitution(shapes[i], s.model && isGrenade(s.model) ? grenadeRestitution : restitution);
            }
        }
        if (s.kind == Kind::Prop)
        {
            b3Body_SetAngularDamping(s.body, za::max(vr_throw_spin_drag.value, 0.f));
        }
    }
}
void destroyWorld()
{
    joinHeldGuns(nullptr, true); // (no cut left running past its world: gunShapes is the session's)
    if (!world)
    {
        return;
    }
    for (ToolJointRecord& j : toolRecords.joints)
    {
        j.id = b3_nullJointId; // (gone with the world: made again in the next one, syncToolJoints)
    }
    ragdoll::server::unpublishAll();
    if (b3World_IsValid(world->id))
    {
        letPartHullsGo();
        b3DestroyWorld(world->id);
    }
    ahead::begin(0.f);
    carveRelease();     // (its mesh's shape gone with the world)
    keepPendingHulls(); // (built ahead, not taken: freed below with the rest)
    for (auto& [key, hull] : world->propHulls)
    {
        if (hull)
        {
            b3DestroyHull(hull);
        }
    }
    for (auto* shapes : {world->bodyShapes, world->limbShapes})
    {
        for (int i = 0; i < ragdoll::maxBones; i++)
        {
            b3DestroyHull(shapes[i].hull);
        }
    }
    for (auto& [key, hulls] : world->corpseHulls)
    {
        for (b3HullData* hull : hulls)
        {
            b3DestroyHull(hull);
        }
    }
    for (auto& [key, hulls] : world->gunPieces)
    {
        for (b3HullData* hull : hulls)
        {
            b3DestroyHull(hull);
        }
    }
    for (auto& [model, hulls] : world->moverHulls)
    {
        for (b3HullData* hull : hulls)
        {
            b3DestroyHull(hull);
        }
    }
    for (const World::RetiredHull& r : world->retiredHulls)
    {
        b3DestroyHull(r.hull);
    }
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: world destroyed after %d steps\n", world->steps);
    }
    world.reset();
}
void buildWorld()
{
    world             = za::makeUnique<World>();
    world->map        = sv.worldmodel;
    world->generation = mem::serverWorldGeneration();
    world->m2u        = units::metresToUnits();
    ahead::begin(world->m2u);
    world->gravity     = sv_gravity.value;
    world->friction    = za::max(vr_throw_friction.value, 0.f);
    world->restitution = CLAMP(0.f, vr_throw_restitution.value, 1.f);

    b3WorldDef def       = b3DefaultWorldDef();
    def.gravity          = b3Vec3{0.f, 0.f, -world->gravity / world->m2u};
    def.enableSleep      = true;
    def.enableContinuous = true;
    // Gyroscopic torque on every body that is not exactly isotropic (upstream's default 0.2 leaves it out for near-
    // isotropic ones): the throw's spin alignment (spinAlign) relies on Box3D's gyroscopic step.
    def.isotropicInertiaTolerance = 0.f;
    // Its tasks on the game's pool (enqueueStepTask), with stepWorkers' workers (1: all of them on this thread).
    world->tasks.workers = stepWorkers(0, 1);
    def.workerCount      = static_cast<za::U32>(world->tasks.workers);
    def.enqueueTask      = enqueueStepTask;
    def.finishTask       = finishStepTask;
    def.userTaskContext  = &world->tasks;
    // Room for the map's entities as bodies and a pile's contacts from the start: no growing (a reallocation and copy
    // of Box3D's arrays) in the frame a pile collapses.
    const MeshCache& mesh = cachedWorldMesh(sv.worldmodel, world->m2u);
    buildLevel(mesh); // (geomodbox3d: the level's chunks, each a static shape)
    def.capacity.staticBodyCount   = 2;
    def.capacity.staticShapeCount  = za::max(static_cast<int>(world->level.size()), 1);
    def.capacity.dynamicBodyCount  = za::max(qcvm->num_edicts, 256);
    def.capacity.dynamicShapeCount = za::max(qcvm->num_edicts, 256) + 256;
    def.capacity.contactCount      = 4096;
    world->id                      = b3CreateWorld(&def);
    b3World_SetCustomFilterCallback(world->id, shouldCollide, nullptr);
    b3World_SetPreSolveCallback(world->id, preSolve, nullptr);

    makeLevelShapes();
    {
        // (A pushable corpse turning about its yaw only is held upright by a motion lock joint to this: Box3D's motion
        // locks became a joint upstream, #236. vr_box3d_props.cpp, makeBody.)
        b3BodyDef anchor = b3DefaultBodyDef();
        anchor.type      = b3_staticBody;
        world->anchor    = b3CreateBody(world->id, &anchor);
    }
    world->slots.resize(static_cast<za::SizeT>(qcvm->num_edicts) + 64);
    if (vr_debug_box3d.value)
    {
        int parted = 0;
        for (const World::LevelPart& p : world->level)
        {
            parted += p.base->triangleCount;
        }
        Con_Printf(
            "box3d: world for %s, %d triangles, %.1f units a metre; the level in %d parts (%.0f units; %d "
            "triangles, context too)\n",
            sv.worldmodel->name,
            mesh.stats.triangles,
            world->m2u,
            static_cast<int>(world->level.size()),
            levelChunk,
            parted);
    }
}
[[nodiscard]] bool wanted()
{
    return fields().vr_rigid >= 0 && sv.worldmodel; // (a mod without .vr_rigid has no rigid bodies)
}

// A toolgun joint's body: a prop's (loose or pinned), null if it has none now.
[[nodiscard]] b3BodyId toolJointBody(int num)
{
    if (num <= 0 || num >= qcvm->num_edicts || num >= static_cast<int>(world->slots.size()) || EDICT_NUM(num)->free)
    {
        return b3_nullBodyId;
    }
    const Slot& s = world->slots[num];
    return s.kind == Kind::Prop || s.kind == Kind::Fixture || s.kind == Kind::Held ? s.body : b3_nullBodyId;
}

// Each toolgun joint made where it is missing (its bodies made again: a prop frozen or let go of, scaled, a new world),
// once both bodies are there and one of them moves (Box3D joins nothing to nothing that moves).
void syncToolJoints()
{
    for (ToolJointRecord& j : toolRecords.joints)
    {
        if (B3_IS_NON_NULL(j.id) && b3Joint_IsValid(j.id))
        {
            continue;
        }
        j.id             = b3_nullJointId;
        const b3BodyId a = toolJointBody(j.a), b = toolJointBody(j.b);
        if (B3_IS_NULL(a) || B3_IS_NULL(b) || (b3Body_GetType(a) != b3_dynamicBody && b3Body_GetType(b) != b3_dynamicBody))
        {
            continue;
        }
        const auto setBase = [&](b3JointDef& base)
        {
            base.bodyIdA          = a;
            base.bodyIdB          = b;
            base.localFrameA      = j.frameA;
            base.localFrameB      = j.frameB;
            base.collideConnected = j.kind == qvr::box3d::ToolJoint::Rope || j.kind == qvr::box3d::ToolJoint::Spring;
        };
        switch (j.kind)
        {
            case qvr::box3d::ToolJoint::Weld:
            {
                b3WeldJointDef jd = b3DefaultWeldJointDef();
                setBase(jd.base);
                j.id = b3CreateWeldJoint(world->id, &jd);
                break;
            }
            case qvr::box3d::ToolJoint::Ball:
            {
                b3SphericalJointDef jd = b3DefaultSphericalJointDef();
                setBase(jd.base);
                j.id = b3CreateSphericalJoint(world->id, &jd);
                break;
            }
            case qvr::box3d::ToolJoint::Hinge:
            {
                b3RevoluteJointDef jd = b3DefaultRevoluteJointDef();
                setBase(jd.base);
                j.id = b3CreateRevoluteJoint(world->id, &jd);
                break;
            }
            case qvr::box3d::ToolJoint::Slider:
            {
                b3PrismaticJointDef jd = b3DefaultPrismaticJointDef();
                setBase(jd.base);
                j.id = b3CreatePrismaticJoint(world->id, &jd);
                break;
            }
            case qvr::box3d::ToolJoint::Rope:
            case qvr::box3d::ToolJoint::Spring:
            {
                b3DistanceJointDef jd = b3DefaultDistanceJointDef();
                setBase(jd.base);
                jd.length       = j.length;
                jd.enableSpring = true; // (a rope: no stiffness, held within its length by the limit)
                if (j.kind == qvr::box3d::ToolJoint::Rope)
                {
                    jd.hertz       = 0.f;
                    jd.enableLimit = true;
                    jd.minLength   = 0.f;
                    jd.maxLength   = j.length;
                }
                else
                {
                    jd.hertz        = 2.f;
                    jd.dampingRatio = 0.2f;
                }
                j.id = b3CreateDistanceJoint(world->id, &jd);
                break;
            }
            default:
                break;
        }
        b3Body_SetAwake(a, true);
        b3Body_SetAwake(b, true);
    }
}

namespace
{
// Where a rope holds a body, in its frame (units; the body's frame is its edict's origin and angles, its shapes the
// model as drawn: vr_box3d_props.cpp createBody): the model's point `p` as drawn.
[[nodiscard]] glm::vec3 drawnEnd(edict_t* e, const glm::vec3& p)
{
    const int           index = static_cast<int>(e->v.modelindex);
    const qmodel_t*     model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const FieldOffsets& f     = fields();
    return held::drawnPoint(model, fieldVec(e, f.model_scale), fieldVec(e, f.model_scale_origin), fieldVec(e, f.model_offset), p);
}
} // namespace

// The things lying about held to a weapon lying about (a thrown_weapon) by a rope, each naming the other by
// .vr_fuellink: the fuelled guns' tanks (QC vr_ad_enemyguns.qc "Fuel tanks"; classname vr_fueltank), from the gun's
// origin (its grip) to the tank's (its middle), slack to vr_adgun_tank_rope m (or as far apart as they are when it is
// made, a little more); the death sergeant's flails' heads (QC vr_ad_melee.qc "The flail lying about"; vr_flailhead),
// from the handle's tip (its made model's: admelee::tipOf) to the head's ring (+x ringReach from its ball's middle),
// slack to the chain's length, vr_flail_chain m (the held head's rope: vr_box3d_flail.cpp). Box3D's distance joint, no
// spring. Found again each frame, so a saved game, a new world or a body made again (a hand carrying either: a
// kinematic body) has its rope again; a pair gone, its joint goes.
void syncPropRopes()
{
    const int link = fields().vr_fuellink;
    if (link < 0)
    {
        return;
    }
    const int frame = ++world->fuelFrame;
    // (the tanks and the flails' heads only, in edict order: the edict index's classnames)
    const auto nextEnd = [](int from)
    {
        const int a = qvr::edictindex::nextClassname(from, "vr_fueltank");
        const int b = qvr::edictindex::nextClassname(from, "vr_flailhead");
        return a > 0 && b > 0 ? za::min(a, b) : za::max(a, b);
    };
    for (int n = nextEnd(svs.maxclients); n > 0; n = nextEnd(n))
    {
        edict_t* t = EDICT_NUM(n);
        if (t->free || fieldInt(t, link) == 0)
        {
            continue;
        }
        const auto tk   = qvr::entclass::kind(t);
        const bool tank = tk == qvr::entclass::Kind::VrFueltank;
        if (!tank && tk != qvr::entclass::Kind::VrFlailhead)
        {
            continue;
        }
        const World::RopeKind kind = tank ? World::RopeKind::Tank : World::RopeKind::Flail;
        edict_t*              g    = PROG_TO_EDICT(fieldInt(t, link));
        const int             gn   = NUM_FOR_EDICT(g);
        if (gn <= svs.maxclients || g->free || fieldInt(g, link) != EDICT_TO_PROG(t) ||
            !qvr::entclass::is(g, qvr::entclass::Kind::ThrownWeapon) ||
            (!tank && ZA_STRCMP(PR_GetString(g->v.model), qvr::admelee::flailModel) != 0))
        {
            continue;
        }
        World::FuelRope* r = nullptr;
        for (World::FuelRope& x : world->fuelRopes)
        {
            if (x.tank == n && x.kind == kind)
            {
                r = &x;
                break;
            }
        }
        if (!r)
        {
            world->fuelRopes.pushBack(World::FuelRope{});
            r       = &world->fuelRopes.back();
            r->tank = n;
            r->kind = kind;
        }
        r->seen           = frame;
        const b3BodyId gb = toolJointBody(gn), tb = toolJointBody(n);
        const bool     live = B3_IS_NON_NULL(r->id) && b3Joint_IsValid(r->id);
        if (live && r->gun == gn && B3_ID_EQUALS(gb, r->gunBody) && B3_ID_EQUALS(tb, r->tankBody))
        {
            continue;
        }
        if (live)
        {
            b3DestroyJoint(r->id, true);
        }
        r->id       = b3_nullJointId;
        r->gun      = gn;
        r->gunBody  = gb;
        r->tankBody = tb;
        if (B3_IS_NULL(gb) || B3_IS_NULL(tb) ||
            (b3Body_GetType(gb) != b3_dynamicBody && b3Body_GetType(tb) != b3_dynamicBody))
        {
            continue; // (made once both are there and one of them moves)
        }
        if (tank)
        {
            const float apart = glm::length(glmv(b3Body_GetPosition(gb)) - glmv(b3Body_GetPosition(tb)));
            r->length         = za::max(za::max(vr_adgun_tank_rope.value, 0.1f), apart + 0.02f);
            r->gunEnd = r->tankEnd = glm::vec3{0.f};
        }
        else
        {
            glm::vec3 tip, hand;
            if (!qvr::admelee::tipOf(qvr::admelee::flailModel, tip, hand))
            {
                continue; // (no flail made: AD's data not there)
            }
            r->gunEnd  = drawnEnd(g, tip);
            r->tankEnd = drawnEnd(t, glm::vec3{qvr::admelee::flailRingReach, 0.f, 0.f});
            r->length  = za::clamp(vr_flail_chain.value, 0.1f, 2.f);
        }
        b3DistanceJointDef jd    = b3DefaultDistanceJointDef();
        jd.base.bodyIdA          = gb;
        jd.base.bodyIdB          = tb;
        jd.base.localFrameA      = b3Transform{world->toM(r->gunEnd), toB3(glm::quat{1.f, 0.f, 0.f, 0.f})};
        jd.base.localFrameB      = b3Transform{world->toM(r->tankEnd), toB3(glm::quat{1.f, 0.f, 0.f, 0.f})};
        jd.base.collideConnected = false;
        jd.length                = r->length;
        jd.enableSpring          = true; // (a rope: no stiffness, held within its length by the limit; the toolgun's)
        jd.hertz                 = 0.f;
        jd.enableLimit           = true;
        jd.minLength             = 0.f;
        jd.maxLength             = r->length;
        r->id                    = b3CreateDistanceJoint(world->id, &jd);
        b3Body_SetAwake(gb, true);
        b3Body_SetAwake(tb, true);
    }
    za::vectorEraseIf(world->fuelRopes,
                      [frame](const World::FuelRope& r)
    {
        if (r.seen == frame)
        {
            return false;
        }
        if (B3_IS_NON_NULL(r.id) && b3Joint_IsValid(r.id))
        {
            b3DestroyJoint(r.id, true);
        }
        return true;
    });
}
} // namespace box3d::detail

namespace qvr::box3d
{
void forEachNearbyBody(
    const glm::vec3& origin,
    float            maxDist,
    za::FunctionRef<void(const glm::vec3& pos, float radius, const glm::vec3& vel, float footprint, float halfHeight)> fn)
{
    using namespace box3d::detail;
    if (!world || maxDist <= 0.f)
    {
        return;
    }
    const float maxDist2 = maxDist * maxDist;

    // Active dynamic props and corpses
    constexpr unsigned kinds = slotsProp | slotsCorpse;
    for (int num = nextActiveSlot(0, kinds); num > 0; num = nextActiveSlot(num, kinds))
    {
        if (static_cast<za::SizeT>(num) >= world->slots.size())
        {
            break;
        }
        const Slot& s = world->slots[static_cast<za::SizeT>(num)];
        if (s.chunk)
        {
            continue;
        }
        if (B3_IS_NULL(s.body) || !b3Body_IsValid(s.body))
        {
            continue;
        }
        const glm::vec3 pos = world->toU(b3Body_GetPosition(s.body));
        const glm::vec3 d   = pos - origin;
        if (glm::dot(d, d) > maxDist2)
        {
            continue;
        }
        const glm::vec3 ext = (s.maxs - s.mins) * 0.5f;
        const float     rad = za::clamp(za::max(ext.x, ext.y) + 6.f, 10.f, 44.f);
        const glm::vec3 vel = world->toU(b3Body_GetLinearVelocity(s.body));
        // (the body's origin is the entity's: its bottom at its mins, as it stands upright)
        fn(pos, rad, vel, za::max(ext.x, ext.y), za::max(-s.mins.z, 0.f));
    }

    // Active ragdoll limb bodies (sample pelvis/torso/head/limbs so fallen bodies flatten grass realistically)
    for (const RagdollBodies& r : world->ragdolls)
    {
        if (r.count <= 0)
        {
            continue;
        }
        const int step = (r.count > 6) ? 2 : 1;
        for (int b = 0; b < r.count; b += step)
        {
            const b3BodyId body = r.body[static_cast<za::SizeT>(b)];
            if (B3_IS_NULL(body) || !b3Body_IsValid(body))
            {
                continue;
            }
            const glm::vec3 pos = world->toU(b3Body_GetPosition(body));
            const glm::vec3 d   = pos - origin;
            if (glm::dot(d, d) > maxDist2)
            {
                continue;
            }
            const glm::vec3 vel = world->toU(b3Body_GetLinearVelocity(body));
            fn(pos, 16.f, vel, 7.f, 5.f); // (a limb: about 14 wide and 10 thick)
        }
    }
}
} // namespace qvr::box3d
