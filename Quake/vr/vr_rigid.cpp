#include "vr_map_resources.hpp"
// vr_rigid.cpp -- what the rigid bodies (entities whose QC sets .vr_rigid: thrown weapons, ammo and health
// boxes, backpacks, armour, gibs, heads) need around Box3D (vr_box3d.cpp), which moves them:
// - VR_RigidToss, SV_Physics_Toss's hook: items and rigid bodies are kept in the world (keepInWorld), the water
//   transition of what Quake still moves is seen first, and a rigid body is handed to Box3D.
// - The drawn model's box (localBox), for the hands (pointInModelBox, modelCentre) and keepInWorld.
// - Held objects' angles (carryAngles), and the vr_rigid_place test command.
//
// (Until the simplification of 2026-09-28 this was also Quake VR's own solver, the other physics engine: each body an
// oriented box colliding by its corners, never with the others. It is kept on the branch
// archive/old-solver-stacking; docs/vr-port/archive/ROUND21.md, "Simplification: Box3D only".)

#include "q_types.h"
#include "vr_box3d.hpp"
#include "vr_carry2h.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "vr_mem.hpp"
#include "vr_weapons.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/vector_relational.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "progdefs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_physics.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_geom.hpp"
#include "vr_edictindex.hpp"

#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_api_core.h"
#include "vr_api_progs.h"


using namespace qvr;
using namespace qvr::progs;

namespace
{

[[nodiscard]] qmodel_t* modelOf(edict_t* ent)
{
    const int index = static_cast<int>(ent->v.modelindex);
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}

// Whether `ent` is drawn as a brush model (the ammo and health boxes, maps/b_*.bsp).
[[nodiscard]] bool brushModel(edict_t* ent)
{
    const qmodel_t* model = modelOf(ent);
    return model && model->type == mod_brush;
}

[[nodiscard]] glm::mat3 orthonormalize(const glm::mat3& m)
{
    const glm::vec3 x = glm::normalize(m[0]);
    const glm::vec3 y = glm::normalize(m[1] - x * glm::dot(x, m[1]));
    return glm::mat3{x, y, glm::cross(x, y)};
}

// The box the model is drawn in, in its axes, relative to the entity's origin (as vr_render.cpp
// transforms alias models: the networked scale about model_scale_origin, the weapon scaling,
// then the model's own, the post scale and the networked offset on raw vertices).
void makeLocalBox(edict_t* ent, glm::vec3& lo, glm::vec3& hi)
{
    qmodel_t* model = modelOf(ent);
    if (model && model->type == mod_brush && fields().vr_rigid >= 0 && fieldFloat(ent, fields().vr_rigid) >= 2.f)
    {
        // A solid prop (.vr_rigid 2, an explosive box): its Quake box follows its turn (vr_box3d.cpp solidBox); its
        // model's own is the drawn one.
        // (+ its model_offset: a map's own box, a submodel drawn round its middle: the rerelease's func_explode)
        const glm::vec3 offset = fields().model_offset >= 0 ? fieldVec(ent, fields().model_offset) : glm::vec3{0.f};
        lo                     = geom::vec(model->mins) + offset;
        hi                     = geom::vec(model->maxs) + offset;
        const float size       = props::drawnSize(model); // its Size (Held Object Offsets; the alias models': modelBox)
        lo *= size;
        hi *= size;
        return;
    }
    if (!model || model->type != mod_alias)
    {
        lo = geom::vec(ent->v.mins);
        hi = geom::vec(ent->v.maxs);
        if (static_cast<int>(ent->v.solid) != SOLID_BBOX) // (as vr_box3d.cpp's localBox)
        {
            const float size = props::drawnSize(model); // a brush item's Size (Held Object Offsets)
            lo *= size;
            hi *= size;
        }
        return;
    }

    const FieldOffsets& f = fields();
    held::modelBox(model, fieldVec(ent, f.model_scale), fieldVec(ent, f.model_scale_origin), fieldVec(ent, f.model_offset), lo, hi);

    // Never thinner than a unit, so that the corners span a volume.
    const glm::vec3 centre = (lo + hi) * 0.5f;
    const glm::vec3 half   = glm::max((hi - lo) * 0.5f, glm::vec3{0.5f});
    lo                     = centre - half;
    hi                     = centre + half;
}

// Repeated hand/force-grab/physics queries share a shape until its live inputs change.
// A frame stamp alone is insufficient: QC can move or rescale an entity between the hands.
struct ShapeKey
{
    const qmodel_t* model = nullptr;
    unsigned        props = 0, weapons = 0;
    bool            quakevr = false;
    float           values[24]{};
};
struct ShapeMemo
{
    bool      valid = false, axesValid = false;
    ShapeKey  key;
    glm::vec3 lo{0.f}, hi{0.f}, angles{0.f};
    glm::mat3 axes{1.f};
};
struct RigidShapeCache
{
    za::Vector<ShapeMemo> entities;
    auto                  members()
    {
        return mem::list(entities);
    }
};
mem::Cache<RigidShapeCache> shapes{"rigid drawn boxes", mem::MapChange | mem::GameDirChange | mem::ModelReload};

// Everything makeLocalBox (and the drawn transform, held::drawnCentre's) reads but the pose: the shape's key.
[[nodiscard]] ShapeKey shapeKeyOf(edict_t* ent)
{
    const auto&     f     = fields();
    const glm::vec3 scale = fieldVec(ent, f.model_scale), origin = fieldVec(ent, f.model_scale_origin),
                    offset = fieldVec(ent, f.model_offset);
    const ShapeKey
        key{modelOf(ent),
            props::settingsGeneration(),
            weapons::settingsGeneration(),
            mapresources::vrModels(),
            {ent->v.mins[0],
             ent->v.mins[1],
             ent->v.mins[2],
             ent->v.maxs[0],
             ent->v.maxs[1],
             ent->v.maxs[2],
             scale.x,
             scale.y,
             scale.z,
             origin.x,
             origin.y,
             origin.z,
             offset.x,
             offset.y,
             offset.z,
             ent->v.solid,
             fieldFloatOr(ent, f.vr_rigid, 0.f),
             vr_world_scale.value,
             vr_gunmodelscale.value,
             vr_gunmodely.value,
             vr_leg_holster_model_scale.value,
             vr_leg_holster_model_x_offset.value,
             vr_leg_holster_model_y_offset.value,
             vr_leg_holster_model_z_offset.value}};
    return key;
}

[[nodiscard]] bool sameShapeKey(const ShapeKey& a, const ShapeKey& b)
{
    return a.model == b.model && a.props == b.props && a.weapons == b.weapons && a.quakevr == b.quakevr &&
           ZA_MEMCMP(a.values, b.values, sizeof(a.values)) == 0;
}

[[nodiscard]] ShapeMemo& shapeOf(edict_t* ent)
{
    const int num = NUM_FOR_EDICT(ent);
    if (num >= static_cast<int>(shapes.entities.size()))
    {
        shapes.entities.resize(static_cast<za::SizeT>(num) + 64);
    }
    const ShapeKey key  = shapeKeyOf(ent);
    ShapeMemo&     memo = shapes.entities[num];
    if (!memo.valid || !sameShapeKey(memo.key, key))
    {
        const bool changedModel = !memo.valid || memo.key.model != key.model;
        makeLocalBox(ent, memo.lo, memo.hi);
        memo.key   = key;
        memo.valid = true;
        if (changedModel)
        {
            memo.axesValid = false;
        }
    }
    if (vr_prop_query_verify.value)
    {
        glm::vec3 lo, hi;
        makeLocalBox(ent, lo, hi);
        if (memo.lo != lo || memo.hi != hi)
        {
            Sys_Error("rigid box cache changed entity %d", num);
        }
    }
    return memo;
}

void localBox(edict_t* ent, glm::vec3& lo, glm::vec3& hi)
{
    const ShapeMemo& memo = shapeOf(ent);
    lo                    = memo.lo;
    hi                    = memo.hi;
}

[[nodiscard]] const glm::mat3& shapeAxes(edict_t* ent, ShapeMemo& memo)
{
    const glm::vec3 angles = geom::vec(ent->v.angles);
    if (!memo.axesValid || memo.angles != angles)
    {
        memo.axes      = held::axesFromAngles(ent->v.angles, memo.key.model && memo.key.model->type == mod_brush);
        memo.angles    = angles;
        memo.axesValid = true;
    }
    if (vr_prop_query_verify.value && memo.axes != held::axesFromAngles(ent->v.angles, brushModel(ent)))
    {
        Sys_Error("rigid axes cache changed entity %d", NUM_FOR_EDICT(ent));
    }
    return memo.axes;
}

// Items must never fall out of the world. Quake lets an entity whose box is buried in the level
// (a trace that starts and ends in solid) move freely, and it falls forever: a small ammo box
// clips with the player-sized hull, which a force grab that ends at a hand near a wall or a low
// ceiling can bury. A rigid body whose centre is inside a wall falls through Box3D's world mesh
// the same way (the mesh has no inside). So the last place each item or rigid body was free is
// kept, and one found buried goes back there, still.

// How deep it is in the level: Free, Partly (a rigid body with one of its two middles in a wall: neither a place to go
// back to nor one to leave), or Buried.
enum class Depth
{
    Free,
    Partly,
    Buried,
};

// A rigid body's last buried() answer and everything it was worked out from (svtickopt2): the shape's key (localBox's
// and the drawn transform's inputs), its origin, angles and frame (the drawn pose) bit for bit, and the world (its
// contents: SV_PointContents reads the world's hull only). The same inputs give the same answer, so a body lying
// still (AD's sepulcher: ~500 a tick, not on the ground, so not skipped by keepInWorld's resting test) is not asked
// again. vr_prop_query_verify 1 asks anyway and compares; sv_perf_off 131072: always asked, as before.
// The two middles in its axes (buried's: the box's and the drawn shape's) depend on its shape and frame alone, so a body
// moving with the same ones (an awake body: a new origin and angles every frame) does not work them out again
// (rigidtoss: a third of the asks a frame under a pile of gore landing, each the shape's key, the drawn centre's key,
// hash and lookup, and the box's memo).
struct BuriedMemo
{
    ShapeKey        shape;
    float           origin[3]{}, angles[3]{}, frame = 0.f;
    const qmodel_t* world = nullptr;
    Depth           depth = Depth::Free;
    bool            valid = false;
    glm::vec3       boxMiddle{0.f}, shapeMiddle{0.f}; // (in its axes, from its origin; valid with `valid`)
    bool            hasShapeMiddle = false;           // (held::drawnCentre's answer)
};

struct FreePlace
{
    glm::vec3 origin{0.f};
    bool      valid       = false;
    double    lastPutBack = -1.0; // (the server's time)
    int       putBacks    = 0;    // put back each within putBackStreakTime of the last
};
za::Vector<FreePlace> freePlaces; // by entity number, for this server
// The rigid bodies' memos, by entity number: forgotten with the drawn boxes (a reloaded model's shape and drawn centre
// change under the same qmodel_t: gemrev5).
struct BuriedMemoCache
{
    za::Vector<BuriedMemo> entities;
    auto                   members()
    {
        return mem::list(entities);
    }
};
mem::Cache<BuriedMemoCache> buriedMemos{"rigid buried memos",
                                        mem::MapChange | mem::GameDirChange |
                                            mem::ModelReload}; // seat-shared: the server's, as freePlaces

// Put back this many times in a row, each within this long of the last: it is not buried but held there (Box3D pushing
// it out of what it rests against as it is put back), and it is left to Box3D.
constexpr int    putBackStreak     = 8;
constexpr double putBackStreakTime = 0.25;

// A rigid body's two middles in its axes (buried's): its box's, and its drawn shape's (false: it has none).
[[nodiscard]] bool rigidMiddles(edict_t* ent, glm::vec3& box, glm::vec3& shape)
{
    glm::vec3 lo, hi;
    localBox(ent, lo, hi);
    box = (lo + hi) * 0.5f;
    return held::drawnCentre(ent, shape); // (the mean of its drawn corners, kept by model, pose and transform)
}

// How deep a rigid body is, from its middles (rigidMiddles) where it is now.
[[nodiscard]] Depth rigidDepth(edict_t* ent, const glm::vec3& boxMiddle, const glm::vec3& shapeMiddle, bool hasShapeMiddle)
{
    // Its box's middle, and its drawn shape's (the mean of its corners: inside its convex hull, the body Box3D keeps
    // out of the level). Buried with both in a wall, free with neither. The box's middle alone is often outside the
    // shape: a nailgun resting against the firing range's south wall had it in the wall, and was put back every frame
    // ("buried at -233 -952", round 21); an axe sinking into the floor has it in first.
    const glm::mat3 axes    = held::axesFromAngles(ent->v.angles, brushModel(ent));
    const auto      inSolid = [&](const glm::vec3& local)
    {
        const glm::vec3 at = geom::vec(ent->v.origin) + axes * local;
        vec3_t          c{at.x, at.y, at.z};
        return SV_PointContents(c) == CONTENTS_SOLID;
    };
    const bool box = inSolid(boxMiddle);
    if (!hasShapeMiddle)
    {
        return box ? Depth::Buried : Depth::Free;
    }
    const bool shape = inSolid(shapeMiddle);
    return box && shape ? Depth::Buried : box || shape ? Depth::Partly : Depth::Free;
}

[[nodiscard]] Depth buried(edict_t* ent, bool rigid)
{
    if (!rigid)
    {
        const trace_t tr = SV_Move(ent->v.origin, ent->v.mins, ent->v.maxs, ent->v.origin, MOVE_NOMONSTERS, ent);
        return tr.allsolid ? Depth::Buried : Depth::Free;
    }
    glm::vec3  box, shape;
    const bool hasShape = rigidMiddles(ent, box, shape);
    return rigidDepth(ent, box, shape, hasShape);
}

// buried(ent, true) through the place's memo (BuriedMemo).
[[nodiscard]] Depth buriedRigid(edict_t* ent, BuriedMemo& memo)
{
    if (static_cast<int>(sv_perf_off.value) & 131072)
    {
        memo.valid = false;
        return buried(ent, true);
    }
    const ShapeKey shape = shapeKeyOf(ent);
    if (memo.valid && memo.world == sv.worldmodel && memo.frame == ent->v.frame &&
        ZA_MEMCMP(memo.origin, ent->v.origin, sizeof(memo.origin)) == 0 &&
        ZA_MEMCMP(memo.angles, ent->v.angles, sizeof(memo.angles)) == 0 && sameShapeKey(memo.shape, shape))
    {
        if (vr_prop_query_verify.value && buried(ent, true) != memo.depth)
        {
            Sys_Error("rigid buried cache changed entity %d", NUM_FOR_EDICT(ent));
        }
        return memo.depth;
    }
    // Moved or turned with the same shape and frame (an awake body): the same middles, asked where it is now.
    if (!memo.valid || memo.frame != ent->v.frame || !sameShapeKey(memo.shape, shape))
    {
        memo.hasShapeMiddle = rigidMiddles(ent, memo.boxMiddle, memo.shapeMiddle);
    }
    memo.shape = shape;
    memo.world = sv.worldmodel;
    memo.frame = ent->v.frame;
    ZA_MEMCPY(memo.origin, ent->v.origin, sizeof(memo.origin));
    ZA_MEMCPY(memo.angles, ent->v.angles, sizeof(memo.angles));
    memo.depth = rigidDepth(ent, memo.boxMiddle, memo.shapeMiddle, memo.hasShapeMiddle);
    memo.valid = true;
    if (vr_prop_query_verify.value && buried(ent, true) != memo.depth)
    {
        Sys_Error("rigid buried middles cache changed entity %d", NUM_FOR_EDICT(ent));
    }
    return memo.depth;
}

[[nodiscard]] FreePlace& freePlaceOf(int num)
{
    if (num >= static_cast<int>(freePlaces.size()))
    {
        freePlaces.resize(static_cast<za::SizeT>(num) + 64);
    }
    return freePlaces[static_cast<za::SizeT>(num)];
}

// Resting where it was last found free: whether it is buried changes nothing (buried or not, it stays and its free
// place is this one), so it is not asked (a trace every frame for every item). Box3D's bodies asleep (FL_ONGROUND, the
// same origin every frame) are most of a settled pile.
[[nodiscard]] bool restsWhereFree(const edict_t* ent, const FreePlace& place)
{
    return place.valid && (static_cast<int>(ent->v.flags) & FL_ONGROUND) && geom::vec(ent->v.origin) == place.origin;
}

void keepInWorld(edict_t* ent, bool rigid)
{
    const bool item = (static_cast<int>(ent->v.flags) & (FL_ITEM | physics::FL_FORCEGRABBABLE)) != 0;
    if (!rigid && !item)
    {
        return;
    }

    const int  num   = NUM_FOR_EDICT(ent);
    FreePlace& place = freePlaceOf(num);
    if (restsWhereFree(ent, place))
    {
        return;
    }
    if (rigid && num >= static_cast<int>(buriedMemos.entities.size()))
    {
        buriedMemos.entities.resize(static_cast<za::SizeT>(num) + 64);
    }
    const Depth depth = rigid ? buriedRigid(ent, buriedMemos.entities[num]) : buried(ent, false);
    if (depth == Depth::Free)
    {
        place.origin = geom::vec(ent->v.origin);
        place.valid  = true;
        return;
    }
    if (depth == Depth::Partly)
    {
        return;
    }
    // Resting on the ground it does not move (Quake skips it): only one moving is at risk.
    if (!place.valid || (static_cast<int>(ent->v.flags) & FL_ONGROUND))
    {
        return;
    }
    // Already put back there and still buried (a door or a lift moved in): moving it back again would
    // loop every frame. Leave it to fall or be moved.
    if (geom::vec(ent->v.origin) == place.origin)
    {
        place.valid = false;
        return;
    }
    const double now  = qcvm->time;
    place.putBacks    = now - place.lastPutBack <= putBackStreakTime ? place.putBacks + 1 : 1;
    place.lastPutBack = now;
    if (place.putBacks > putBackStreak)
    {
        Con_DPrintf("VR: %s buried at %.0f %.0f %.0f again and again: left there\n",
                    PR_GetString(ent->v.classname),
                    ent->v.origin[0],
                    ent->v.origin[1],
                    ent->v.origin[2]);
        place.valid    = false;
        place.putBacks = 0;
        return;
    }
    Con_DPrintf("VR: %s buried at %.0f %.0f %.0f, back to %.0f %.0f %.0f\n",
                PR_GetString(ent->v.classname),
                ent->v.origin[0],
                ent->v.origin[1],
                ent->v.origin[2],
                place.origin.x,
                place.origin.y,
                place.origin.z);
    geom::store(place.origin, ent->v.origin);
    VectorCopy(vec3_origin, ent->v.velocity);
    VectorCopy(vec3_origin, ent->v.avelocity);
    if (rigid)
    {
        setFieldVec(ent, fields().vr_spin, glm::vec3{0.f}); // put back still, not spinning on
    }
    SV_LinkEdict(ent, false);
}

// Held objects (QC's carryangles): the object keeps the turn it had in the hand when gripped. At
// the grip (`grab`), the object's rotation relative to the hand's is kept; after, the object's
// angles are the hand's rotation times that, in the object's own convention (brush or alias).
ankerl::unordered_dense::map<int, glm::mat3> carried; // entity -> its axes in the hand's frame

// For physics tests: "vr_rigid_place <entity> <x> <y> <z> [<pitch> <yaw> <roll> [<vx> <vy> <vz> [<sx> <sy> <sz>]]]"
// puts a rigid body there, turned so, moving so and spinning so (radians per second), awake;
// "vr_rigid_place <entity> main|off [<forward> <left> <up> [<pitch> <yaw> <roll>]]" at the first player's hand
// (and so far from it along its axes), still. <entity>: its number, a classname (the newest), or "new" (the
// newest rigid body: a backpack just dropped), or "near:<classname>" (the nearest of them to the first player).
void place_f()
{
    if (!sv.active || Cmd_Argc() < 3)
    {
        Con_Printf(
            "usage: vr_rigid_place <number | classname | new> <x> <y> <z> [<pitch> <yaw> <roll> [<vx> <vy> <vz> [<sx> <sy> <sz>]]]\n"
            "       vr_rigid_place <number | classname | new> main|off [<forward> <left> <up> [<pitch> <yaw> <roll>]]\n");
        return;
    }
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    struct Restore
    {
        qcvm_t* vm;
        ~Restore()
        {
            PR_PopQCVM(vm);
        }
    } restore{oldVm};
    const FieldOffsets& f     = fields();
    edict_t*            ent   = nullptr;
    const char*         which = Cmd_Argv(1);
    if (which[0] >= '0' && which[0] <= '9')
    {
        const int num = Q_atoi(which);
        ent           = num > 0 && num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
    }
#ifndef QVR_NO_TESTS
    else if (!ZA_STRNCMP(which, "model:", 6))
    {
        for (int i = 1; i < qcvm->num_edicts; ++i)
        {
            edict_t* e = EDICT_NUM(i);
            if (!e->free && e->v.model && !ZA_STRCMP(PR_GetString(e->v.model), which + 6))
            {
                ent = e;
                break;
            }
        }
    }
#endif
    else if (!ZA_STRNCMP(which, "near:", 5))
    {
        // The nearest to the first player of a classname: what a test just let go of, whatever its edict number.
        const auto* subject = progs::placementPlayer(Cmd_LocalSeat());
        if (!subject)
            return;
        const glm::vec3 from = geom::vec(subject->v.origin);
        float           best = ZA_FLOAT_MAX;
        for (int i = 1; i < qcvm->num_edicts; i++)
        {
            edict_t* e = EDICT_NUM(i);
            if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), which + 5) != 0)
            {
                continue;
            }
            const float d = glm::length(geom::vec(e->v.origin) - from);
            if (d < best)
            {
                best = d;
                ent  = e;
            }
        }
    }
    else
    {
        for (int i = qcvm->num_edicts - 1; i > 0 && !ent; i--)
        {
            edict_t*   e      = EDICT_NUM(i);
            const bool newest = !ZA_STRCMP(which, "new") && f.vr_rigid >= 0 && fieldFloat(e, f.vr_rigid) != 0.f;
            if (!e->free && (newest || !ZA_STRCMP(PR_GetString(e->v.classname), which)))
            {
                ent = e;
            }
        }
    }
    if (!ent || ent->free)
    {
        Con_Printf("vr_rigid_place: no such entity\n");
        return;
    }
    const auto arg = [](int i) { return i < Cmd_Argc() ? Q_atof(Cmd_Argv(i)) : 0.f; };
    if (const bool main = !ZA_STRCMP(Cmd_Argv(2), "main"); main || !ZA_STRCMP(Cmd_Argv(2), "off"))
    {
        // At the first player's hand, and so far along its forward, left and up.
        edict_t* player = progs::placementPlayer(Cmd_LocalSeat());
        if (!player)
            return;
        const glm::vec3 angles = fieldVec(player, progs::handFields(main).rot);
        const glm::vec3 at     = fieldVec(player, progs::handFields(main).pos) +
                                 held::axesFromAngles(&angles[0], true) * glm::vec3{arg(3), arg(4), arg(5)};
        geom::store(at, ent->v.origin);
        if (Cmd_Argc() >= 9)
        {
            for (int i = 0; i < 3; i++)
            {
                ent->v.angles[i] = arg(6 + i);
            }
        }
#ifndef QVR_NO_TESTS
        // Optional model-space anchor to put a long prop's handle at the hand.
        if (Cmd_Argc() >= 12)
            geom::store(at - held::axesFromAngles(ent->v.angles, false) * glm::vec3{arg(9), arg(10), arg(11)},
                        ent->v.origin);
#endif
        VectorCopy(vec3_origin, ent->v.velocity);
        setFieldVec(ent, f.vr_spin, glm::vec3{0.f});
        SV_LinkEdict(ent, false);
        Con_Printf("vr_rigid_place: %d %s at the %s hand\n",
                   NUM_FOR_EDICT(ent),
                   PR_GetString(ent->v.classname),
                   main ? "main" : "off");
        return;
    }
    if (Cmd_Argc() < 5)
    {
        Con_Printf("vr_rigid_place: where?\n");
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        ent->v.origin[i]   = arg(2 + i);
        ent->v.angles[i]   = arg(5 + i);
        ent->v.velocity[i] = arg(8 + i);
        VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
    }
    setFieldVec(ent, f.vr_spin, glm::vec3{arg(11), arg(12), arg(13)});
    ent->v.flags = static_cast<float>(static_cast<int>(ent->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(ent, false);
    Con_Printf("vr_rigid_place: %d %s\n", NUM_FOR_EDICT(ent), PR_GetString(ent->v.classname));
}

} // namespace

namespace
{
bool placeCommandRegistered = false; // (vr_rigid_place: registered on the first call)
} // namespace

// SV_Physics_Toss, after the think. Items and rigid bodies are kept in the world first; a rigid body is then
// Box3D's (nonzero: Quake's toss leaves it), and everything else goes on with Quake's toss (zero).
namespace
{
// A rigid body's part of VR_RigidToss once it is kept in the world and its first contents are known.
[[nodiscard]] int handRigidToBox3D(edict_t* ent)
{
    // Through a teleporter its path crosses (vr_portals.cpp): moved, turned and sped on as a teleport, which Box3D takes up.
    VR_PortalToss(ent);

    // Box3D moves it, with the others, at the frame's end (VR_PhysicsFrameEnd; its water transitions too).
    return box3d::toss(ent) ? 1 : 0;
}
} // namespace

extern "C" int VR_RigidToss(edict_t* ent)
{
    if (!placeCommandRegistered) // a test command (no init hook of its own)
    {
        placeCommandRegistered = true;
        Cmd_AddCommand("vr_rigid_place", place_f);
    }
    const FieldOffsets& f        = fields();
    const bool          rigid    = f.vr_rigid >= 0 && fieldFloat(ent, f.vr_rigid) != 0.f;
    const int           movetype = static_cast<int>(ent->v.movetype);
    const bool          boxed    = rigid && (movetype == MOVETYPE_TOSS || movetype == MOVETYPE_BOUNCE); // (Box3D's)
    // (Not an explosion's chunk, vr_explosiondebris.cpp: a sphere at its origin that Box3D keeps out of the level; its
    // drawn centre and box asked every frame were the most of its cost.)
    const bool xdebris = rigid && f.vr_xdebris >= 0 && fieldFloat(ent, f.vr_xdebris) > 0.f;

    // A body of Box3D's asleep where it was last found free (keepInWorld: nothing to ask), its first contents known:
    // only handed on, outside the profiler's scope (its begin and end were most of such a body's cost). Most of a
    // settled pile of gore and debris (rigidtoss: 460 of 480 a tick on profiler3.sav's): the same steps as below.
    const bool asleep = (static_cast<int>(ent->v.flags) & FL_ONGROUND) != 0; // (Box3D's write-back)
    if (boxed && asleep && ent->v.watertype != 0.f && (xdebris || restsWhereFree(ent, freePlaceOf(NUM_FOR_EDICT(ent)))))
    {
        return handRigidToBox3D(ent);
    }

    QVR_PROFILE("rigid bodies");
    if (!xdebris)
    {
        keepInWorld(ent, rigid);
    }

    // Its first move: SV_CheckWaterTransition takes the contents it ends in as where it spawned, so a
    // rocket or a nail fired into water from close by never went in (no splash, vr_physics.cpp). One
    // starting in the open is in the open.
    if (ent->v.watertype == 0.f && SV_PointContents(ent->v.origin) == CONTENTS_EMPTY)
    {
        ent->v.watertype = CONTENTS_EMPTY;
    }

    if (!boxed)
    {
        physics::predictWaterEntry(ent); // its splash, if it goes into water in this move
        return 0;
    }
    return handRigidToBox3D(ent);
}

namespace qvr::physics
{

void carryAngles(edict_t* ent, const float* handAngles, bool grab, float* out)
{
    const bool      brush = brushModel(ent);
    const glm::mat3 hand  = held::axesFromAngles(handAngles, true); // view angles: pitch as a brush model's
    const int       num   = NUM_FOR_EDICT(ent);
    const auto      it    = carried.find(num);
    if (grab || it == carried.end())
    {
        carried[num] = glm::transpose(hand) * held::axesFromAngles(ent->v.angles, brush);
        VectorCopy(ent->v.angles, out);
        return;
    }
    held::anglesFromAxes(orthonormalize(hand * it->second), out, brush);
}

void setCarryTurn(edict_t* ent, const float* handAngles, const glm::mat3& turnInHand)
{
    const bool brush            = brushModel(ent);
    carried[NUM_FOR_EDICT(ent)] = turnInHand;
    held::anglesFromAxes(orthonormalize(held::axesFromAngles(handAngles, true) * turnInHand), ent->v.angles, brush);
}

bool pointInModelBox(edict_t* ent, const glm::vec3& p, float margin)
{
    ShapeMemo&      memo = shapeOf(ent);
    const glm::vec3 lo = memo.lo, hi = memo.hi;
    const glm::vec3 local = glm::transpose(shapeAxes(ent, memo)) * (p - geom::vec(ent->v.origin));
    // Thin things (a dropped gun) at least 6 units thick, so a hand can still find them.
    const glm::vec3 half = glm::max((hi - lo) * 0.5f, glm::vec3{3.f}) + glm::vec3{margin};
    return glm::all(glm::lessThanEqual(glm::abs(local - (lo + hi) * 0.5f), half));
}

glm::vec3 modelCentre(edict_t* ent)
{
    if (!modelOf(ent) || box3d::isRagdoll(NUM_FOR_EDICT(ent))) // (a ragdoll's box: round its parts, vr_box3d.cpp)
    {
        return geom::vec(ent->v.origin) + (geom::vec(ent->v.mins) + geom::vec(ent->v.maxs)) * 0.5f;
    }
    ShapeMemo& memo = shapeOf(ent);
    return geom::vec(ent->v.origin) + shapeAxes(ent, memo) * ((memo.lo + memo.hi) * 0.5f);
}

void testModelQueries()
{
    int                                                 checked = 0;
    ankerl::unordered_dense::map<const qmodel_t*, bool> seen;
    const auto&                                         f = fields();
    for (int num = 1; num < qcvm->num_edicts; num++)
    {
        edict_t*        ent   = EDICT_NUM(num);
        const qmodel_t* model = modelOf(ent);
        if (ent->free || !model || seen.contains(model))
        {
            continue;
        }
        seen.emplace(model, true);
        const entvars_t saved = ent->v;
        const glm::vec3 scale = fieldVec(ent, f.model_scale), scaleOrigin = fieldVec(ent, f.model_scale_origin),
                        offset = fieldVec(ent, f.model_offset);
        const float     rigid  = fieldFloatOr(ent, f.vr_rigid, 0.f);
        const auto      check  = [&]
        {
            glm::vec3 lo, hi;
            makeLocalBox(ent, lo, hi);
            const glm::mat3 axes = held::axesFromAngles(ent->v.angles, brushModel(ent));
            const glm::vec3 expected = !modelOf(ent) || box3d::isRagdoll(num)
                                           ? geom::vec(ent->v.origin) + (geom::vec(ent->v.mins) + geom::vec(ent->v.maxs)) * 0.5f
                                           : geom::vec(ent->v.origin) + axes * ((lo + hi) * 0.5f);
            if (modelCentre(ent) != expected)
            {
                Sys_Error("model centre cache differs at %d", num);
            }
            for (const glm::vec3 delta : {glm::vec3{0.f}, glm::vec3{2.f}, glm::vec3{-8.f}, glm::vec3{128.f}})
            {
                const glm::vec3 point  = expected + delta;
                const glm::vec3 local  = glm::transpose(axes) * (point - geom::vec(ent->v.origin));
                const glm::vec3 half   = glm::max((hi - lo) * 0.5f, glm::vec3{3.f}) + glm::vec3{2.f};
                const bool      inside = glm::all(glm::lessThanEqual(glm::abs(local - (lo + hi) * 0.5f), half));
                if (pointInModelBox(ent, point, 2.f) != inside)
                {
                    Sys_Error("model point query differs at %d", num);
                }
            }
            checked++;
        };
        check();
        check(); // cache hit
        for (int axis = 0; axis < 3; axis++)
        {
            ent->v.origin[axis] += 123.25f;
            check();
            ent->v.angles[axis] += 73.5f;
            check();
            ent->v.mins[axis] -= 12.f;
            ent->v.maxs[axis] += 20.f;
            check();
        }
        ent->v.solid = SOLID_BBOX;
        check();
        setFieldFloat(ent, f.vr_rigid, 2.f);
        edictindex::fieldStored(ent, f.vr_rigid);
        check();
        setFieldVec(ent, f.model_scale, {-.8f, 1.5f, -1.25f});
        check();
        setFieldVec(ent, f.model_scale_origin, {20.f, -13.f, 11.f});
        check();
        setFieldVec(ent, f.model_offset, {100.f, -250.f, 75.f});
        check();
        float* globals[] = {&vr_world_scale.value,
                            &vr_gunmodelscale.value,
                            &vr_gunmodely.value,
                            &vr_leg_holster_model_scale.value,
                            &vr_leg_holster_model_x_offset.value,
                            &vr_leg_holster_model_y_offset.value,
                            &vr_leg_holster_model_z_offset.value};
        for (float* value : globals)
        {
            const float original = *value;
            *value += .125f;
            check();
            *value = original;
            check();
        }
        props::resetModelCache();
        weapons::resetCaches();
        check();
        shapes.entities[num] = ShapeMemo{};
        check();
        ent->v = saved;
        setFieldVec(ent, f.model_scale, scale);
        setFieldVec(ent, f.model_scale_origin, scaleOrigin);
        setFieldVec(ent, f.model_offset, offset);
        setFieldFloat(ent, f.vr_rigid, rigid);
        edictindex::fieldStored(ent, f.vr_rigid);
        check();
    }
    Con_Printf("prop model queries: PASS %d transform cases across %d models (centre and four point queries each)\n",
               checked,
               static_cast<int>(seen.size()));
}

void resetRigidBodies()
{
    freePlaces.clear();
    buriedMemos.entities.clear();
    shapes.entities.clear();
    held::forgetDrawnCentres();
    carried.clear();
    carry2h::resetServer();
    grip::resetServer();
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the free places, drawn boxes and carried props, with the
// two-handed holds and the grips.
mem::Reset serverWorldReset{"physics", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetRigidBodies};
} // namespace

void forgetEntity(int num)
{
    if (num >= 0 && num < static_cast<int>(freePlaces.size()))
    {
        freePlaces[static_cast<za::SizeT>(num)] = FreePlace{};
    }
    if (num >= 0 && num < static_cast<int>(buriedMemos.entities.size()))
    {
        buriedMemos.entities[static_cast<za::SizeT>(num)] = BuriedMemo{};
    }
    if (num >= 0 && num < static_cast<int>(shapes.entities.size()))
    {
        shapes.entities[num] = ShapeMemo{};
    }
    carried.erase(num);
    carry2h::forgetEntity(num);
    grip::forget(num);
}

} // namespace qvr::physics
