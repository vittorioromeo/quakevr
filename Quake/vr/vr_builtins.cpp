#include "vr_api_coopsave.h"
// vr_builtins.cpp -- Quake VR QuakeC builtins.
//
// The QC declares these as `= #0`; after Ironwail's own by-name binding they are still
// unbound, so they are given numbers from a private range here and bound by name.

#include "vr_grip_geometry.hpp"
#include "vr_weapon_geometry.hpp"
#include "vr_model_space.hpp"
#include "vr_held_place.hpp"
#include "vr_local_effects.hpp"
#include "vr_modelcollide_hosted.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "vr_arenadirector.hpp"
#include "vr_arenawaves.hpp"
#include "vr_progs.hpp"
#include "vr_playersteps.hpp"
#include "vr_playerhit.hpp"
#include "vr_playerhit_geometry.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "Zancle/Math/Pow.hpp"
#include "vr_predict_server.hpp"
#include "vr_bloodstream.hpp"
#include "vr_brushes.hpp"
#include "vr_ladders.hpp"
#include "vr_edictindex.hpp"
#include "vr_goresound.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/Unique.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "vr_melee_shared.h"
#include "vr_meleetell.hpp" // (meleetell: the readable swing, vr_builtins_agpose.inc)
#include "vr_weapon_ids.h"
#include "vr_agkick.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "vr_srvrandom.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarms.hpp"
#include "vr_agonesaw.hpp"
#include "vr_agrigbase.hpp"
#include "vr_beastarmour.hpp"
#include "vr_axestick.hpp"
#include "vr_attach.hpp"
#include "vr_box3d.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_permanent.hpp"
#include "vr_carry2h.hpp"
#include "vr_clientprefs.hpp"
#include "vr_crates.hpp"
#include "vr_dazzledata.hpp"
#include "vr_debris.hpp"
#include "vr_blowline.hpp"
#include "vr_dirparryviz.hpp"
#include "vr_disarmviz.hpp"
#include "vr_disarmhull.hpp"
#include "vr_drawnpose.hpp"
#include "vr_foegrab.hpp"
#include "vr_mgroups.hpp"
#include "vr_modelcollide.hpp"
#include "vr_grip.hpp"
#include "vr_held.hpp"
#include "vr_heldpose.hpp"
#include "vr_highlights.hpp"
#include "vr_hitmodel.hpp"
#include "vr_mapstyle.hpp"
#include "vr_mpavatar.hpp"
#include "vr_selfshot.hpp"
#include "vr_hitreact.hpp"
#include "vr_motion.hpp"
#include "vr_mem.hpp"
#include "vr_netquat.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>
#include "q_stdinc.h"         /* (the C library its included pieces call) */
#include "progdefs.h"         // (its .inc files)
#include "protocol.h"         // (its .inc files)
#include "render.h"           // (its .inc files)
#include "vr_agpose_shared.h" // (its .inc files)
#include "vr_backend.hpp"     // (its .inc files)
#include "vr_pmove.hpp"       // (its .inc files)
#include "vr_ragdoll.hpp"     // (its .inc files)
#include "vr_rigpose.hpp"     // (its .inc files)
#include "host.h"             // developer, host_framecount (the .inc files)
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "vr_engine_server.hpp"
#include "vr_engine_sound.hpp"
#include "vr_tunables_api.hpp"
#include "vr_bot_pose.hpp"
#include "vr_physics.hpp"
#include "vr_physsound.hpp"
#include "vr_portals.hpp"
#include "vr_nav.hpp"
#include "vr_navfollow.hpp"
#include "vr_navshaft.hpp"
#include "vr_props.hpp"
#include "vr_propthink.hpp"
#include "vr_protocol.hpp"
#include "vr_ropesim.hpp"
#include "vr_climbrope.hpp"
#include "vr_body.hpp"
#include "vr_bodycontact.hpp"
#include "vr_magholster.hpp"
#include "vr_collectfx.hpp"
#include "vr_server.hpp"
#include "vr_shock.hpp"
#include "vr_impacts.hpp"
#include "vr_stealth.hpp"
#include "vr_selfcollide.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_units_bot.hpp" /* (vr_builtins_melee.inc) */
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "vr_hull.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_misc_q.hpp"
#include "vr_tips.hpp"
#include "vr_gadget.hpp"
#include "vr_worldtext.hpp"
#include "vr_admelee.hpp"
#include "vr_agholds.hpp"
#include "vr_agoffgrip.hpp"
#include "vr_agpose.hpp"
#include "vr_agposerec.hpp"
#include "vr_poselive.hpp"
#include "vr_posestudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_adtank.hpp" // (hitmodel_segment's class -1: a tank's hose)
#include "vr_blade.hpp"
#include "vr_lagcomp.hpp"
#include "vr_meleeshow.hpp"
#include "vr_weapons.hpp"
#include "vr_weight.hpp"
#include "vr_walltorch.hpp"
#include "vr_geom_closest.hpp" // (the .inc files use the closest-point helpers)
#include "vr_testkit.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "vr_api_proto.h"
#include "vr_api_content.h"
#include "pr_bicore.h" // (qcidiom11: the PFC_* value cores of tracebox, makeforward, isragdoll)


// The game's inline cvar_hget (game_rt.h qbi::cvar_hget): each handle's cvar value when it is no per-player preference
// (read straight), else null (cvarHGet's per-player read); kept in step with the handles below.
const float* const* vr_qc_cvar_fast  = nullptr; // seat-shared: the server's game code (one per game, as cvarHandles)
int                 vr_qc_cvar_count = 0;       // seat-shared: as vr_qc_cvar_fast

namespace qvr::progs
{
namespace
{

// Ironwail numbers its unnumbered builtins downwards from MAX_BUILTINS - 2 (none today: its highest numbered one is
// #627). The VR ones from 800 (1000, then 900, until they filled the slots below the 200 kept for Ironwail's).
constexpr int firstVrBuiltin = 800;

// ----------------------------------------------------------------------------
// Math and vectors

void PF_makeforward()
{
    PFC_makeforward(G_VECTOR(OFS_PARM0));
}

// The bounds of an entity's model (its mins with `max` 0, maxs otherwise), in model space:
// vector(entity e, float max) modelbounds.
void PF_modelbounds()
{
    edict_t*   ent = G_EDICT(OFS_PARM0);
    const bool max = G_FLOAT(OFS_PARM1) != 0.f;
    float*     out = G_VECTOR(OFS_RETURN);
    VectorCopy(vec3_origin, out);

    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (model)
    {
        VectorCopy(max ? model->maxs : model->mins, out);
    }
}

// An entity's drawn box (its model as drawn: the weapon models' own scale and offset, a prop's Size, its model_scale
// about model_scale_origin and model_offset), not turned, about its origin: its lo (`max` 0) or hi corner:
// vector(entity e, float max) drawnbounds. A weapon model's raw bounds (modelbounds) are not where it is drawn.
void PF_drawnbounds()
{
    edict_t*   ent = G_EDICT(OFS_PARM0);
    const bool max = G_FLOAT(OFS_PARM1) != 0.f;
    float*     out = G_VECTOR(OFS_RETURN);
    VectorCopy(vec3_origin, out);

    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model)
    {
        return;
    }
    const FieldOffsets& f = fields();
    glm::vec3           lo, hi;
    held::modelBox(model, fieldVec(ent, f.model_scale), fieldVec(ent, f.model_scale_origin), fieldVec(ent, f.model_offset), lo, hi);
    const glm::vec3& v = max ? hi : lo;
    out[0]             = v.x;
    out[1]             = v.y;
    out[2]             = v.z;
}

// The model_offset that puts the middle of an entity's drawn box (drawnbounds, with its model_scale and
// model_scale_origin; its model_offset ignored) at `at` (about its origin, not turned): vector(entity e, vector at)
// modeloffsetto. An alias model's model_offset is in its stored vertices' units (before the weapon models' and its
// own scale), so the drawn shift it gives is measured (it is linear in it).
void PF_modeloffsetto()
{
    edict_t*     ent = G_EDICT(OFS_PARM0);
    const float* a   = G_VECTOR(OFS_PARM1);
    float*       out = G_VECTOR(OFS_RETURN);
    VectorCopy(vec3_origin, out);

    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model)
    {
        return;
    }
    const FieldOffsets& f     = fields();
    const glm::vec3     scale = fieldVec(ent, f.model_scale), scaleOrigin = fieldVec(ent, f.model_scale_origin);
    glm::vec3           lo0, hi0, lo1, hi1;
    held::modelBox(model, scale, scaleOrigin, glm::vec3{0.f}, lo0, hi0);
    held::modelBox(model, scale, scaleOrigin, glm::vec3{1.f}, lo1, hi1);
    const glm::vec3 c0      = (lo0 + hi0) * 0.5f;
    const glm::vec3 perUnit = (lo1 + hi1) * 0.5f - c0; // the drawn shift of a unit of offset, an axis
    for (int i = 0; i < 3; i++)
    {
        out[i] = ZA_MATH_FABSF(perUnit[i]) > 1e-6f ? (a[i] - c0[i]) / perUnit[i] : 0.f;
    }
}

// The middle of an entity's drawn model, turned with it, in the world (vr_rigid.cpp): vector(entity
// e) modelcentre. Dropped weapons and backpacks are drawn well off their box's middle.
void PF_modelcentre()
{
    const glm::vec3 c   = physics::modelCentre(G_EDICT(OFS_PARM0));
    float*          out = G_VECTOR(OFS_RETURN);
    out[0]              = c.x;
    out[1]              = c.y;
    out[2]              = c.z;
}

// float(entity e, float ssgOpen) loadportof: the loading port of the gun lying about as `e` (its model's:
// view::modelLoadPort, the super shotgun's barrels turned down `ssgOpen` degrees), as it is drawn where it lies (its
// drawn transform, angles and origin), into its .loadportpos, .loadportaxis, .loadportface; FALSE (and them zero) if
// its model has none (vr_reload.qc VR_Reload_PropsFrame: a gun lying about loads as a held one).
void PF_loadportof()
{
    edict_t*            ent  = G_EDICT(OFS_PARM0);
    const float         open = G_FLOAT(OFS_PARM1);
    const FieldOffsets& f    = fields();
    G_FLOAT(OFS_RETURN)      = 0.f;
    if (f.loadportpos < 0 || f.loadportaxis < 0 || f.loadportface < 0)
    {
        return;
    }
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    glm::vec3       at{0.f}, axis{0.f}, face{0.f};
    if (!view::modelLoadPort(model, open, at, axis, face))
    {
        setFieldVec(ent, f.loadportpos, glm::vec3{0.f});
        setFieldVec(ent, f.loadportaxis, glm::vec3{0.f});
        setFieldVec(ent, f.loadportface, glm::vec3{0.f});
        return;
    }
    const glm::mat3 axes = held::axesFromAngles(ent->v.angles, false);
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const glm::vec3 p   = held::drawnModelPoint(ent, at);
    const auto      way = [&](const glm::vec3& d)
    {
        const glm::vec3 w = axes * (held::drawnModelPoint(ent, at + d) - p);
        return glm::length(w) > 1e-4f ? glm::normalize(w) : glm::vec3{0.f};
    };
    setFieldVec(ent, f.loadportpos, origin + axes * p);
    setFieldVec(ent, f.loadportaxis, way(axis));
    setFieldVec(ent, f.loadportface, way(face));
    G_FLOAT(OFS_RETURN) = 1.f;
}

// vector(entity e, vector a, vector b) shapenearest: the point of `e`'s shape (its Box3D body's, as it lies or a hand
// holds it: its hull, a gun's convex pieces) nearest the segment `a`..`b`; without a body, its box's (origin + mins ..
// maxs) nearest, tried at nine points along the segment (vr_reload.qc: a held prop hits a magazine or the super
// shotgun's barrels with its surface, not its box).
void PF_shapenearest()
{
    edict_t*        ent = G_EDICT(OFS_PARM0);
    const glm::vec3 a   = progs::vecParm(OFS_PARM1);
    const glm::vec3 b   = progs::vecParm(OFS_PARM2);
    glm::vec3       best{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    if (!box3d::shapeNearest(NUM_FOR_EDICT(ent), a, b, best))
    {
        const glm::vec3 lo       = best + geom::vec(ent->v.mins);
        const glm::vec3 hi       = best + geom::vec(ent->v.maxs);
        float           bestDist = 1e9f;
        for (int i = 0; i <= 8; i++)
        {
            const glm::vec3 p = a + (b - a) * (static_cast<float>(i) / 8.f);
            const glm::vec3 q = glm::clamp(p, lo, hi);
            if (glm::distance(p, q) < bestDist)
            {
                bestDist = glm::distance(p, q);
                best     = q;
            }
        }
    }
    float* out = G_VECTOR(OFS_RETURN);
    out[0]     = best.x;
    out[1]     = best.y;
    out[2]     = best.z;
}

// entity(vector org, float rad, vector dir, float mincos) findcone: findradius's chain (the same entities, in the same
// order: the last first), less those that have no model or whose drawn middle (modelcentre) is out of the cone from
// `org` along `dir` (a unit vector) whose cosine is `mincos`, or within a unit of `org`. A little wider than that cone:
// the caller tests each again as before (QC VR_Forcegrab_FindTarget: everything within reach of a hand, every frame;
// a pile of props in reach was hundreds of them through QC).
void PF_findcone()
{
    const float*    org = G_VECTOR(OFS_PARM0);
    const float     rad = G_FLOAT(OFS_PARM1) * G_FLOAT(OFS_PARM1);
    const glm::vec3 from{org[0], org[1], org[2]};
    const float*    d = G_VECTOR(OFS_PARM2);
    const glm::vec3 dir{d[0], d[1], d[2]};
    const float     minCos = G_FLOAT(OFS_PARM3) - 1e-4f;
    edict_t*        chain  = qcvm->edicts;
    edict_t*        ent    = NEXT_EDICT(qcvm->edicts);
    for (int i = 1; i < qcvm->num_edicts; i++, ent = NEXT_EDICT(ent))
    {
        if (ent->free || static_cast<int>(ent->v.solid) == SOLID_NOT)
        {
            continue;
        }
        // (findradius's test, in its order and precision)
        float x     = org[0] - (ent->v.origin[0] + (ent->v.mins[0] + ent->v.maxs[0]) * 0.5);
        float lensq = x * x;
        if (lensq > rad)
        {
            continue;
        }
        x = org[1] - (ent->v.origin[1] + (ent->v.mins[1] + ent->v.maxs[1]) * 0.5);
        lensq += x * x;
        if (lensq > rad)
        {
            continue;
        }
        x = org[2] - (ent->v.origin[2] + (ent->v.mins[2] + ent->v.maxs[2]) * 0.5);
        lensq += x * x;
        if (lensq > rad)
        {
            continue;
        }
        if (!ent->v.model || !*PR_GetString(ent->v.model))
        {
            continue;
        }
        const glm::vec3 to   = physics::modelCentre(ent) - from;
        const float     dist = glm::length(to);
        if (dist < 0.999f || glm::dot(to, dir) < minCos * dist)
        {
            continue;
        }
        ent->v.chain = EDICT_TO_PROG(chain);
        chain        = ent;
    }
    G_INT(OFS_RETURN) = EDICT_TO_PROG(chain);
}

struct PullSearchScratch
{
    za::Vector<glm::vec3> origins;
    za::Vector<edict_t*>  found; // the area grid's edicts near the origins
    auto                  members()
    {
        return mem::list(origins, found);
    }
};
mem::Scratch<PullSearchScratch> pullSearch{"force-grab search"};

// The force grab search's counts (vr_forcegrab_grid_stats): searches and edicts tested (by the grid; by the walk for a
// range the grid can't take).
struct ForcegrabGridStats
{
    long long searches = 0, tested = 0, walked = 0;
};
ForcegrabGridStats forcegrabGridStats;

// How far an edict's drawn middle (physics::modelCentre) may lie outside its linked box for the area grid to find it:
// a knocked-down ogre's lies 47 units out (the most measured: secret2, map2's kill-all, combined, combat_48), a weapon
// or a backpack's 6-12. The edicts found are then tested exactly as the walk tests every edict.
constexpr float forcegrabGridSlack = 128.f;

// Exact live model centres, rather than Quake collision bounds (a dropped gun's
// centre can be well outside them). Destination-room searches are conservative:
// aperture, occlusion and closest-image selection remain pullImage's responsibility.
[[nodiscard]] bool nearPullSearch(const glm::vec3& point, float range)
{
    if (!(range >= 0.f))
    {
        return true;
    } // preserve the original comparisons for unusual QC inputs
    if (!(point.x - point.x == 0.f && point.y - point.y == 0.f && point.z - point.z == 0.f))
    {
        return true;
    } // (a NaN centre: the original comparisons decide, as before)
    for (const glm::vec3& origin : pullSearch.origins)
    {
        // Account for float cancellation and the portal rotation's rounding. The
        // final original distance/cone tests still decide every candidate.
        const float margin = 1e-4f * (1.f + glm::dot(glm::abs(origin) + glm::abs(point), glm::vec3{1.f}));
        if (glm::all(glm::lessThanEqual(glm::abs(point - origin), glm::vec3{range + margin})))
        {
            return true;
        }
    }
    return false;
}

// findportalcone's test of one edict (the walk's and the area grid's alike): in the cone, within range, near one of
// the search's origins (the hand, its images through teleporters).
[[nodiscard]] bool inPortalCone(edict_t* ent, const glm::vec3& from, float range, const glm::vec3& aim, float minCos)
{
    if (ent->free || static_cast<int>(ent->v.solid) == SOLID_NOT || !ent->v.model)
    {
        return false;
    }
    const glm::vec3 centre = physics::modelCentre(ent);
    if (!nearPullSearch(centre, range))
    {
        return false;
    }
    const glm::vec3 to       = portals::pullImage(from, centre) - from;
    const float     distance = glm::length(to);
    return !(distance < 0.999f || distance > range || glm::dot(to, aim) < minCos * distance);
}

// The edicts the area grid links near the search's origins (every edict that can pass is linked:
// only SOLID_NOT isn't, as VR_TouchLinks takes it), each once, in edict order (the walk's order, so the same chain).
// A box round each origin: the range, nearPullSearch's margin and forcegrabGridSlack.
void gatherPortalConeCandidates(float range)
{
    za::Vector<edict_t*>& found = pullSearch.found;
    found.clear();
    const int space = qcvm->num_edicts;
    for (const glm::vec3& origin : pullSearch.origins)
    {
        const float     margin = 1e-4f * (1.f + 2.f * glm::dot(glm::abs(origin), glm::vec3{1.f})) + 1.f;
        const float     reach  = range + margin + forcegrabGridSlack;
        const float     lo[3]  = {origin.x - reach, origin.y - reach, origin.z - reach};
        const float     hi[3]  = {origin.x + reach, origin.y + reach, origin.z + reach};
        const za::SizeT before = found.size();
        found.resize(before + static_cast<za::SizeT>(space));
        int count = 0;
        SV_AreaEdictsUnordered(lo, hi, found.data() + before, &count, space);
        found.resize(before + static_cast<za::SizeT>(count));
    }
    za::quickSort(found.data(), found.data() + found.size()); // edict order (the edicts are one array), each once
    found.resize(static_cast<za::SizeT>(za::unique(found.data(), found.data() + found.size()) - found.data()));
}

void PF_findportalcone()
{
    const float*    p = G_VECTOR(OFS_PARM0);
    const glm::vec3 from{p[0], p[1], p[2]};
    const float     range = G_FLOAT(OFS_PARM1);
    const float*    d     = G_VECTOR(OFS_PARM2);
    const glm::vec3 aim{d[0], d[1], d[2]};
    const float     minCos = G_FLOAT(OFS_PARM3) - 1e-4f;
    portals::pullSearchOrigins(from, pullSearch.origins, range);
    edict_t* chain = qcvm->edicts;
    // (A range that isn't a number or is below 0: nearPullSearch lets everything through; the walk, as before.)
    // The grid's chain was checked against the walk's (vr_forcegrab_grid_verify, removed 2026-10-09): 0 differences
    // in 14,186 searches (PERF_DECISIONS.md 11); vr_prop_query_verify still compares it with the full scan.
    const bool grid = range >= 0.f && range < 1e6f;
    forcegrabGridStats.searches++;
    if (grid)
    {
        gatherPortalConeCandidates(range);
        for (edict_t* ent : pullSearch.found)
        {
            forcegrabGridStats.tested++;
            if (ent == qcvm->edicts || !inPortalCone(ent, from, range, aim, minCos))
            {
                continue;
            }
            ent->v.chain = EDICT_TO_PROG(chain);
            chain        = ent;
        }
    }
    else
    {
        edict_t* ent = NEXT_EDICT(qcvm->edicts);
        for (int i = 1; i < qcvm->num_edicts; ++i, ent = NEXT_EDICT(ent))
        {
            forcegrabGridStats.walked++;
            if (!inPortalCone(ent, from, range, aim, minCos))
            {
                continue;
            }
            ent->v.chain = EDICT_TO_PROG(chain);
            chain        = ent;
        }
    }
    if (vr_prop_query_verify.value)
    {
        // Re-run the original full scan without the broad phase. Compare the exact
        // chain (including order), without writing chain fields or calling QC.
        edict_t* expected = qcvm->edicts;
        edict_t* ent      = NEXT_EDICT(qcvm->edicts);
        for (int i = 1; i < qcvm->num_edicts; ++i, ent = NEXT_EDICT(ent))
        {
            if (ent->free || static_cast<int>(ent->v.solid) == SOLID_NOT || !ent->v.model)
            {
                continue;
            }
            const glm::vec3 to       = portals::pullImage(from, physics::modelCentre(ent)) - from;
            const float     distance = glm::length(to);
            if (distance < 0.999f || distance > range || glm::dot(to, aim) < minCos * distance)
            {
                continue;
            }
            if (ent->v.chain != EDICT_TO_PROG(expected))
            {
                Sys_Error("force-grab broad phase changed chain at %d", i);
            }
            expected = ent;
        }
        if (chain != expected)
        {
            Sys_Error("force-grab broad phase changed chain head");
        }
    }
    G_INT(OFS_RETURN) = EDICT_TO_PROG(chain);
}

void PF_portal_pullimage()
{
    const float *   a = G_VECTOR(OFS_PARM0), *b = G_VECTOR(OFS_PARM1);
    const glm::vec3 result = portals::pullImage({a[0], a[1], a[2]}, {b[0], b[1], b[2]});
    progs::returnVec(result);
}

extern "C" void VR_PortalPullTarget(edict_t* ent, const float hand[3], int begin, float out[3]);
void            PF_portal_pulltarget()
{
    VR_PortalPullTarget(G_EDICT(OFS_PARM0), G_VECTOR(OFS_PARM1), G_FLOAT(OFS_PARM2) != 0.f, G_VECTOR(OFS_RETURN));
}

// Where the force grab takes an entity, in the world (vector(entity e) forcegrabpoint): a weapon by its handle, its
// origin (weapons::heldAtOrigin: it arrives in the hand as it is held), anything else by its drawn middle.
void PF_forcegrabpoint()
{
    edict_t*        e     = G_EDICT(OFS_PARM0);
    const int       index = static_cast<int>(e->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const glm::vec3 c     = weapons::heldAtOrigin(model) ? geom::vec(e->v.origin) : physics::modelCentre(e);
    float*          out   = G_VECTOR(OFS_RETURN);
    out[0]                = c.x;
    out[1]                = c.y;
    out[2]                = c.z;
}

// void(vector v1, vector mins, vector maxs, vector v2, float nomonsters, entity forent) tracebox:
// traceline with a box (the engine's own collision, hulls and all); sets the trace_ globals.
void PF_tracebox()
{
    PFC_tracebox(G_VECTOR(OFS_PARM0),
                 G_VECTOR(OFS_PARM1),
                 G_VECTOR(OFS_PARM2),
                 G_VECTOR(OFS_PARM3),
                 G_FLOAT(OFS_PARM4),
                 G_INT(OFS_PARM5));
}

// ----------------------------------------------------------------------------
// Cvar handles: QC resolves cvar names once per map, then reads them by index.

za::Vector<const cvar_t*> cvarHandles; // (a tuning constant's: its stand-in, tunableFind)
za::Vector<int>           cvarPrefs;   // each handle's per-player preference (clientprefs::indexOf), or -1
za::Vector<const float*>  cvarFast;    // seat-shared: vr_qc_cvar_fast's storage (as cvarHandles)

void cvarHandlesClear()
{
    cvarHandles.clear();
    cvarPrefs.clear();
    cvarFast.clear();
    vr_qc_cvar_fast  = nullptr;
    vr_qc_cvar_count = 0;
}

[[nodiscard]] const cvar_t* cvarFromHandle(float handle)
{
    const int i = static_cast<int>(handle);
    if (i < 0 || i >= static_cast<int>(cvarHandles.size()))
    {
        Con_DPrintf("VR: invalid cvar handle %d\n", i);
        return nullptr;
    }

    return cvarHandles[i];
}

void PF_cvar_hmake()
{
    const char*   name = G_STRING(OFS_PARM0);
    const cvar_t* var  = Cvar_FindVar(name);
    if (!var)
    {
        var = tunableFind(name); // a tuning constant (vr_tunables.inc)
    }
    if (!var)
    {
        var = localeffects::dedicatedClientCvar(name);
    }
    if (!var)
    {
        Con_Printf("VR: cvar_hmake: unknown cvar \"%s\"\n", name);
        G_FLOAT(OFS_RETURN) = -1.f;
        return;
    }

    cvarHandles.pushBack(var);
    const int pref = clientprefs::indexOf(var);
    cvarPrefs.pushBack(pref);
    cvarFast.pushBack(pref >= 0 ? nullptr : &var->value);
    vr_qc_cvar_fast     = cvarFast.data();
    vr_qc_cvar_count    = static_cast<int>(cvarFast.size());
    G_FLOAT(OFS_RETURN) = static_cast<float>(cvarHandles.size() - 1);
}

// A per-player preference (vr_clientprefs.hpp): the value of the player the QC runs for (`self` when a player, else
// `other`), the server's own when neither is a player or his have not come (a bot's, a just-joined player's: never
// another's; single player: always the game's own, no slot has any).
float cvarHGet(float h)
{
    const int     i   = static_cast<int>(h);
    const cvar_t* var = cvarFromHandle(h);
    if (var && cvarPrefs[i] >= 0)
        return clientprefs::forQc(cvarPrefs[i], var);
    return var ? var->value : 0.f;
}

void PF_cvar_hget()
{
    G_FLOAT(OFS_RETURN) = cvarHGet(G_FLOAT(OFS_PARM0));
}

// clientpref(player, handle): cvar_hget's setting as `player` chose it (a per-player preference, multiplayer), else as
// cvar_hget.
void PF_clientpref()
{
    const int     i     = static_cast<int>(G_FLOAT(OFS_PARM1));
    const cvar_t* var   = cvarFromHandle(G_FLOAT(OFS_PARM1));
    G_FLOAT(OFS_RETURN) = var ? clientprefs::value(cvarPrefs[i], var, G_EDICT(OFS_PARM0)) : 0.f;
}

void PF_cvar_hclear()
{
    cvarHandlesClear();
}

// ----------------------------------------------------------------------------
// World text (see vr_worldtext.hpp)

[[nodiscard]] int worldTextHandle()
{
    return static_cast<int>(G_FLOAT(OFS_PARM0));
}

[[nodiscard]] glm::vec3 vecParm1()
{
    const float* v = G_VECTOR(OFS_PARM1);
    return {v[0], v[1], v[2]};
}

void PF_worldtext_hmake()
{
    G_FLOAT(OFS_RETURN) = static_cast<float>(worldtext::serverMake());
}

void PF_worldtext_hsettext()
{
    worldtext::serverSetText(worldTextHandle(), G_STRING(OFS_PARM1));
}

void PF_worldtext_hgettext()
{
    G_INT(OFS_RETURN) = PR_SetEngineString(
        worldtext::serverTextList()[static_cast<za::SizeT>(worldTextHandle())].text.cStr());
}

// string functionname(float i): the name of the progs' function i ("" past the last): the run mutators' check that
// every monster spawn function is classified (QC vr_monster_kinds.qc VR_MonsterKinds_Unclassified).
void PF_functionname()
{
    const int i       = static_cast<int>(G_FLOAT(OFS_PARM0));
    G_INT(OFS_RETURN) = (i > 0 && i < qcvm->progs->numfunctions) ? qcvm->functions[i].s_name : 0;
}

// float callspawn(string name): runs the QC function `name` (a spawn function: void()) on self, as a map's entity of
// that class is spawned; FALSE: no such function (Randomized Pickups' swaps: QC vr_run_pickups.qc VR_RPK_Make).
void PF_callspawn()
{
    dfunction_t* const fn = VR_ED_FindFunction(G_STRING(OFS_PARM0));
    if (!fn || fn->numparms != 0)
    {
        G_FLOAT(OFS_RETURN) = 0.f;
        return;
    }
    PR_ExecuteProgram(static_cast<func_t>(fn - qcvm->functions));
    G_FLOAT(OFS_RETURN) = 1.f; // (after the call: its own return was in OFS_RETURN)
}

// float panelboard_read(string text, float x, float y, float w, float h, float what): gadget::panelBoardRead (the tests').
void PF_panelboard_read()
{
    G_FLOAT(OFS_RETURN) = gadget::panelBoardRead(G_STRING(OFS_PARM0),
                                                 G_FLOAT(OFS_PARM1),
                                                 G_FLOAT(OFS_PARM2),
                                                 G_FLOAT(OFS_PARM3),
                                                 G_FLOAT(OFS_PARM4),
                                                 static_cast<int>(G_FLOAT(OFS_PARM5)));
}

void PF_worldtext_hsetpos()
{
    worldtext::serverSetPos(worldTextHandle(), vecParm1());
}

extern "C" float VR_PortalHandles(edict_t* trig, edict_t* who); // vr_portals.cpp

// float(entity trig, entity who) portal_handles: 1 if the engine carries this player through the trigger's teleporter
// (vr_portals_walk; teleport_touch then leaves him be).
void PF_portal_handles()
{
    G_FLOAT(OFS_RETURN) = VR_PortalHandles(G_EDICT(OFS_PARM0), G_EDICT(OFS_PARM1));
}

extern "C" float VR_PortalCrossings(void); // vr_portals.cpp
extern "C" void  VR_PortalEntry(int i, float out[3]);
extern "C" void  VR_PortalExit(int i, float out[3]);
extern "C" void  VR_PortalTurn(const float v[3], float out[3]);
extern "C" float VR_PortalFromImage(void);

// float() portal_crossings: how many teleporters the last MOVE_PORTALS traceline went through (0 none).
void PF_portal_crossings()
{
    G_FLOAT(OFS_RETURN) = VR_PortalCrossings();
}

// float() portal_from_image: 1 if it began at the player's image, his muzzle held through a teleporter (it may hit him).
void PF_portal_from_image()
{
    G_FLOAT(OFS_RETURN) = VR_PortalFromImage();
}

// vector(float i) portal_entry, portal_exit: where it went into the i-th (from 0) and came out of it.
void PF_portal_entry()
{
    VR_PortalEntry(static_cast<int>(G_FLOAT(OFS_PARM0)), G_VECTOR(OFS_RETURN));
}

void PF_portal_exit()
{
    VR_PortalExit(static_cast<int>(G_FLOAT(OFS_PARM0)), G_VECTOR(OFS_RETURN));
}

// vector(vector v) portal_turn: v turned as the last MOVE_PORTALS traceline was by its gates.
void PF_portal_turn()
{
    const float v[3] = {G_VECTOR(OFS_PARM0)[0], G_VECTOR(OFS_PARM0)[1], G_VECTOR(OFS_PARM0)[2]};
    VR_PortalTurn(v, G_VECTOR(OFS_RETURN));
}

void PF_worldtext_hsetangles()
{
    worldtext::serverSetAngles(worldTextHandle(), vecParm1());
}

void PF_worldtext_hsethalign()
{
    worldtext::serverSetHAlign(worldTextHandle(), static_cast<worldtext::HAlign>(static_cast<int>(G_FLOAT(OFS_PARM1))));
}

void PF_worldtext_hsetscale()
{
    worldtext::serverSetScale(worldTextHandle(), G_FLOAT(OFS_PARM1));
}

// worldtext_hsetlook(handle, look, greyed, box): letters cut into the surface the text stands on (worldtext::Look),
// `box` the room they have there (x across, y down, in units); `greyed`: what it names can't be used.
void PF_worldtext_hsetlook()
{
    const int    look = static_cast<int>(G_FLOAT(OFS_PARM1));
    const float* box  = G_VECTOR(OFS_PARM3);
    worldtext::serverSetLook(worldTextHandle(),
                             static_cast<worldtext::Look>(CLAMP(0, look, static_cast<int>(worldtext::Look::Count) - 1)),
                             G_FLOAT(OFS_PARM2) != 0.f,
                             {box[0], box[1]});
}

// floattext(origin, text, colour, scale): a text that rises from `origin` and fades, facing
// whoever looks (a damage number), shown to every client.
void PF_floattext()
{
    const float* org   = G_VECTOR(OFS_PARM0);
    const float* color = G_VECTOR(OFS_PARM2);
    worldtext::serverFloatText({org[0], org[1], org[2]}, G_STRING(OFS_PARM1), {color[0], color[1], color[2]}, G_FLOAT(OFS_PARM3));
}

// ----------------------------------------------------------------------------
// Map tips (func_vr_tip: QC/vr_tips.qc; see vr_tips.hpp)

[[nodiscard]] int tipHandle()
{
    return static_cast<int>(G_FLOAT(OFS_PARM0));
}

void PF_vr_tip_make()
{
    G_FLOAT(OFS_RETURN) = static_cast<float>(tips::serverMake());
}

void PF_vr_tip_setname()
{
    tips::serverSetName(tipHandle(), G_STRING(OFS_PARM1));
}

void PF_vr_tip_settext()
{
    tips::serverSetText(tipHandle(), G_STRING(OFS_PARM1));
}

void PF_vr_tip_setpos()
{
    tips::serverSetPos(tipHandle(), vecParm1());
}

// void(float h, entity e) vr_tip_setentity: the tip follows that entity (the client follows it live). The world: a
// fixed point in the map (the client is told -1).
void PF_vr_tip_setentity()
{
    edict_t*  ed  = G_EDICT(OFS_PARM1);
    const int num = NUM_FOR_EDICT(ed);
    tips::serverSetEntity(tipHandle(), num > 0 ? num : -1, PR_GetString(ed->v.classname));
}

void PF_vr_tip_setdistance()
{
    tips::serverSetDistance(tipHandle(), G_FLOAT(OFS_PARM1));
}

void PF_vr_tip_setsize()
{
    tips::serverSetSize(tipHandle(), G_FLOAT(OFS_PARM1));
}

void PF_vr_tip_setdelay()
{
    tips::serverSetDelay(tipHandle(), G_FLOAT(OFS_PARM1));
}

void PF_vr_tip_setflags()
{
    tips::serverSetFlags(tipHandle(), static_cast<int>(G_FLOAT(OFS_PARM1)));
}

// ----------------------------------------------------------------------------
// Files

// float(string path) fileexists: whether a file is in the game's search path. Precaching a missing
// model is an error, so the QC checks first for data that may not be installed (the mission packs'
// monsters: vrfiringrange's monster buttons).
void PF_fileexists()
{
    G_FLOAT(OFS_RETURN) = COM_FileExists(G_STRING(OFS_PARM0), nullptr) ? 1.f : 0.f;
}

// vector(entity p) avatarbody: player p's avatar body as his dead body takes it (QC vr_deathdoll.qc; avatardoll): x his
// build (0..3: progs/vrdoll_lean, vrdoll, vrdoll_brawny, vrdoll_fem), y its size (model units -> world units), z 1; '-1
// 0 0' none (not a player, vr_mp_body 0, his body mode none: id's ranger). mpavatar::serverBody.
void PF_avatarbody()
{
    const int  num   = NUM_FOR_EDICT(G_EDICT(OFS_PARM0));
    float*     out   = G_VECTOR(OFS_RETURN);
    int        build = 0;
    float      scale = 1.f;
    const bool has   = num >= 1 && num <= svs.maxclients && mpavatar::serverBody(num - 1, build, scale);
    out[0]           = has ? static_cast<float>(build) : -1.f;
    out[1]           = has ? scale : 0.f;
    out[2]           = has ? 1.f : 0.f;
}

// float(string folder, float track) campaignmusic: a campaign's own CD track's number for target_vr_music
// (vr_music.cpp: "hipnotic", 4 is Scourge of Armagon's "Ranger Infiltration"), 0 when the player's Quake doesn't have
// it (no such campaign or track, no music file in its folders or the owned installs, external music off).
void PF_campaignmusic()
{
    const int track     = VR_MusicCampaignTrack(G_STRING(OFS_PARM0), static_cast<int>(G_FLOAT(OFS_PARM1)));
    G_FLOAT(OFS_RETURN) = track && VR_MusicTrackAvailable(track) ? static_cast<float>(track) : 0.f;
}

// ----------------------------------------------------------------------------
// Highlight markers (vr_highlights.cpp; QC vr_highlights.qc)

// float() highlighting: whether a highlight log is running (the QC skips its work when not).
void PF_highlighting()
{
    G_FLOAT(OFS_RETURN) = highlights::active() ? 1.f : 0.f;
}

// highlight(kind, score, subject, detail, since): a moment for the log; `subject`'s classname (world: none); `score` 0:
// the kind's own; `since` the game time it began (0: now).
void PF_highlight()
{
    if (!highlights::active())
    {
        return;
    }
    const edict_t* subject = G_EDICT(OFS_PARM2);
    const char*    name    = subject != qcvm->edicts && !subject->free ? PR_GetString(subject->v.classname) : "";
    highlights::event(G_STRING(OFS_PARM0), G_FLOAT(OFS_PARM1), name, G_STRING(OFS_PARM3), G_FLOAT(OFS_PARM4));
}

// ----------------------------------------------------------------------------
// Messages

// Same destinations as Ironwail's (static) WriteDest in pr_cmds.c (`len`: the most bytes the write takes, for
// MSG_BROADCAST's room; VR_BroadcastWritten after it).
[[nodiscard]] sizebuf_t* writeDest(int len)
{
    enum
    {
        MSG_BROADCAST = 0,
        MSG_ONE       = 1,
        MSG_ALL       = 2,
        MSG_INIT      = 3
    };

    switch (static_cast<int>(G_FLOAT(OFS_PARM0)))
    {
        case MSG_BROADCAST:
            return VR_BroadcastDest(len); // sv.datagram, or nowhere when full (vr_server.cpp)
        case MSG_ONE:
        {
            edict_t*  ent    = PROG_TO_EDICT(pr_global_struct->msg_entity);
            const int entnum = NUM_FOR_EDICT(ent);
            if (entnum < 1 || entnum > svs.maxclients)
            {
                PR_RunError("WriteDest: not a client");
            }
            return &svs.clients[entnum - 1].message;
        }
        case MSG_ALL:
            return &sv.reliable_datagram;
        case MSG_INIT:
            return sv.signon;
        default:
            PR_RunError("WriteDest: bad destination");
            return nullptr;
    }
}

void PF_WriteVec3()
{
    sizebuf_t*   dest = writeDest(12);
    const float* v    = G_VECTOR(OFS_PARM1);
    for (int i = 0; i < 3; i++)
    {
        MSG_WriteCoord(dest, v[i], sv.protocolflags);
    }
    VR_BroadcastWritten(dest);
}

// ----------------------------------------------------------------------------
// Effects and the player's hands


#include "vr_api_progs.h"
#include "vr_builtins_melee.inc"
#include "vr_builtins_ragdoll.inc"
#include "vr_builtins_nav.inc"
#include "vr_builtins_held.inc"
#include "vr_builtins_hitmodel.inc"
#include "vr_builtins_agpose.inc"
#include "vr_builtins_agthink.inc"

// ----------------------------------------------------------------------------
// The console

// localcmd's text, but ahead of what the command buffer holds: void(string s) localcmdfirst. It runs at the buffer's
// next pass, as localcmd's does when the buffer is empty; localcmd's waits behind a script's queued `wait`s (a run's
// `vr_x_test 1; wait600; quit`), this does not. Two in one frame run the later first: one call per step.
void PF_localcmdfirst()
{
    Cbuf_InsertText(G_STRING(OFS_PARM0));
}

struct VrBuiltin
{
    const char* name;
    builtin_t   func;
};

constexpr VrBuiltin vrBuiltins[] = {
    {"makeforward", PF_makeforward},
    {"weaponhotspot", PF_weaponhotspot},
    {"weaponhotspotinfo", PF_weaponhotspotinfo},
    {"weapongrabspot", PF_weapongrabspot},
    {"weaponanygrip", PF_weaponanygrip},
    {"weapondrawnpose", PF_weapondrawnpose},
    {"embedstick", PF_embedstick},
    {"embedproppull", PF_embedproppull},
    {"embedprophold", PF_embedprophold},
    {"propdrag", PF_propdrag},
    {"arenawavesload", arenawaves::pfLoad},
    {"arenawavesfield", arenawaves::pfField},
    {"arenawavesreport", arenawaves::pfReport},
    {"isarenamap", arenawaves::pfIsArenaMap},
    {"arenadirstart", arenadirector::pfStart},
    {"arenadirplan", arenadirector::pfPlan},
    {"arenadirget", arenadirector::pfGet},
    {"arenadirname", arenadirector::pfName},
    {"arenadirsupply", arenadirector::pfSupply},
    {"agposekey", PF_agposekey},
    {"agpose", PF_agpose},
    {"agstruck", PF_agstruck},
    {"agparry", PF_agparry},
    {"agstrikeblend", PF_agstrikeblend},
    {"agkeytime", PF_agkeytime},
    {"agdrawnframe", PF_agdrawnframe},
    {"agweaponextent", PF_agweaponextent},
    {"agposesend", PF_agposesend},
    {"admeleebend", PF_admeleebend},
    {"admeleehead", PF_admeleehead},
    {"meleeshow", PF_meleeshow},
    {"meleeshowfoe", PF_meleeshowfoe},
    {"flatthrowaim", PF_flatthrowaim},
    {"flatthrowfrom", PF_flatthrowfrom},
    {"weaponmasscentre", PF_weaponmasscentre},
    {"embedsay", PF_embedsay},
    {"bladewound", PF_bladewound},
    {"bladewoundage", PF_bladewoundage},
    {"bladespinto", PF_bladespinto},
    {"magholsterpoll", PF_magholsterpoll},
    {"holsterpos", PF_holsterpos},
    {"modelbounds", PF_modelbounds},
    {"modelcentre", PF_modelcentre},
    {"shapenearest", PF_shapenearest},
    {"loadportof", PF_loadportof},
    {"drawnbounds", PF_drawnbounds},
    {"modeloffsetto", PF_modeloffsetto},
    {"findcone", PF_findcone},
    {"findportalcone", PF_findportalcone},
    {"portal_pullimage", PF_portal_pullimage},
    {"portal_pulltarget", PF_portal_pulltarget},
    {"forcegrabpoint", PF_forcegrabpoint},
    {"catchblend", PF_catchblend},
    {"physicsblast", PF_physicsblast},
    {"propvalue", PF_propvalue},
    {"propgrip", PF_propgrip},
    {"weaponvalue", PF_weaponvalue},
    {"attachinfo", PF_attachinfo},
    {"functionname", PF_functionname},
    {"callspawn", PF_callspawn},
    {"weightdamage", PF_weightdamage},
    {"weightleniency", PF_weightleniency},
    {"throwvelocity", PF_throwvelocity},
    {"throwweight", PF_throwweight},
    {"mapstyle", mapstyle::builtin},
    {"debrisplan", PF_debrisplan},
    {"debrismodel", PF_debrismodel},
    {"debrisput", PF_debrisput},
    {"debrisplace", PF_debrisplace},
    {"crateplan", PF_crateplan},
    {"cratemodel", PF_cratemodel},
    {"crateput", PF_crateput},
    {"cratecrowbar", PF_cratecrowbar},
    {"cratecrowbarput", PF_cratecrowbarput},
    {"crateplace", PF_crateplace},
    {"sightblocked", PF_sightblocked},
    {"unseenfar", PF_unseenfar},
    {"thinkruns", PF_thinkruns},
    {"findradiusmoving", PF_findradiusmoving},
    {"movernear", PF_movernear},
    {"turnrpy", PF_turnrpy},
    {"heldshape", PF_heldshape},
    {"heldbox", PF_heldbox},
    {"modelpoint", PF_modelpoint},
    {"physicspush", PF_physicspush},
    {"isragdoll", PF_isragdoll},
    {"ragdollgrab", PF_ragdollgrab},
    {"canragdoll", PF_canragdoll},
    {"ragdollknockdown", PF_ragdollknockdown},
    {"ragdollshovetopple", PF_ragdollshovetopple},
    {"ragdollgetup", PF_ragdollgetup},
    {"ragdollcanstagger", PF_ragdollcanstagger},
    {"monstergroup", mgroups::PF_monstergroup},
    {"monstergroupget", mgroups::PF_monstergroupget},
    {"ragdolldrown", PF_ragdolldrown},
    {"ragdollguard", PF_ragdollguard},
    {"ragdollstagger", PF_ragdollstagger},
    {"ragdollstaggered", PF_ragdollstaggered},
    {"ragdollrelease", PF_ragdollrelease},
    {"ragdollfling", PF_ragdollfling},
    {"ragdollheld", PF_ragdollheld},
    {"ragdollreach", PF_ragdollreach},
    {"ragdollbone", PF_ragdollbone},
    {"ragdollinbox", PF_ragdollinbox},
    {"ragdollboxpart", PF_ragdollboxpart},
    {"ragdollpoint", PF_ragdollpoint},
    {"ragdolldecap", PF_ragdolldecap},
    {"ragdollcut", PF_ragdollcut},
    {"ragdollhead", PF_ragdollhead},
    {"physsoundinfo", PF_physsoundinfo},
    {"ragdollcutlimb", PF_ragdollcutlimb},
    {"ragdolllimb", PF_ragdolllimb},
    {"ragdolllimbs", PF_ragdolllimbs},
    {"limbmodel", PF_limbmodel},
    {"limbpiece", PF_limbpiece},
    {"limbplace", PF_limbplace},
    {"physicsshot", PF_physicsshot},
    {"physicsdamp", PF_physicsdamp},
    {"ropestep", PF_ropestep},
    {"ropepivot", PF_ropepivot},
    {"ropesend", PF_ropesend},
    {"roperetract", PF_roperetract},
    {"ropeend", PF_ropeend},
    {"tracebox", PF_tracebox},
    {"cvar_hmake", PF_cvar_hmake},
    {"cvar_hget", PF_cvar_hget},
    {"cvar_hclear", PF_cvar_hclear},
    {"clientpref", PF_clientpref},
    {"worldtext_hmake", PF_worldtext_hmake},
    {"worldtext_hsettext", PF_worldtext_hsettext},
    {"worldtext_hgettext", PF_worldtext_hgettext},
    {"panelboard_read", PF_panelboard_read},
    {"worldtext_hsetpos", PF_worldtext_hsetpos},
    {"worldtext_hsetangles", PF_worldtext_hsetangles},
    {"portal_handles", PF_portal_handles},
    {"portal_crossings", PF_portal_crossings},
    {"portal_entry", PF_portal_entry},
    {"portal_exit", PF_portal_exit},
    {"portal_turn", PF_portal_turn},
    {"portal_from_image", PF_portal_from_image},
    {"worldtext_hsethalign", PF_worldtext_hsethalign},
    {"worldtext_hsetscale", PF_worldtext_hsetscale},
    {"worldtext_hsetlook", PF_worldtext_hsetlook},
    {"WriteVec3", PF_WriteVec3},
    {"particle2", PF_particle2},
    {"woundevent", PF_woundevent},
    {"hitreact", PF_hitreact},
    {"goresound", PF_goresound},
    {"haptic", PF_haptic},
    {"handimpact", PF_handimpact},
    {"carryangles", PF_carryangles},
    {"carrygrip", PF_carrygrip},
    {"carryplace", PF_carryplace},
    {"carrypouch", PF_carrypouch},
    {"carryfrontpouch", PF_carryfrontpouch},
    {"carryfit", PF_carryfit},
    {"skewerhold", PF_skewerhold},
    {"skewerplace", PF_skewerplace},
    {"carry2h", PF_carry2h},
    {"carrybody", PF_carrybody},
    {"carryreach", PF_carryreach},
    {"carry2hoff", PF_carry2hoff},
    {"carry2hkeep", PF_carry2hkeep},
    {"floattext", PF_floattext},
    {"vr_tip_make", PF_vr_tip_make},
    {"vr_tip_setname", PF_vr_tip_setname},
    {"vr_tip_settext", PF_vr_tip_settext},
    {"vr_tip_setpos", PF_vr_tip_setpos},
    {"vr_tip_setentity", PF_vr_tip_setentity},
    {"vr_tip_setdistance", PF_vr_tip_setdistance},
    {"vr_tip_setsize", PF_vr_tip_setsize},
    {"vr_tip_setdelay", PF_vr_tip_setdelay},
    {"vr_tip_setflags", PF_vr_tip_setflags},
    {"ejectcasings", PF_ejectcasings},
    {"weaponfired", PF_weaponfired},
    {"tracer", PF_tracer},
    {"watershock", PF_watershock},
    {"watershockdrawn", PF_watershockdrawn},
    {"playershock", PF_playershock},
    {"viewmessage", PF_viewmessage},
    {"navplace", PF_navplace},
    {"portal_ai_sight", PF_portal_ai_sight},
    {"portal_ai_map", PF_portal_ai_map},
    {"portal_ai_client", PF_portal_ai_client},
    {"portal_ai_gateinfo", PF_portal_ai_gateinfo},
    {"portal_ai_gate", PF_portal_ai_gate},
    {"navsteer", PF_navsteer},
    {"navlink", PF_navlink},
    {"navobstacles", PF_navobstacles},
    {"navbot", PF_navbot},
    {"navreach", PF_navreach},
    {"navshaft", PF_navshaft},
    {"navshaftclear", PF_navshaftclear},
    {"navshaftbot", PF_navshaftbot},
    {"bodyshock", PF_bodyshock},
    {"bodyshockdeath", PF_bodyshockdeath},
    {"collectfx", PF_collectfx},
    {"bodysmoulder", PF_bodysmoulder},
    {"portal_carry", PF_portal_carry},
    {"findflags", PF_findflags},
    {"findflagsdue", PF_findflagsdue},
    {"propthink", propthink::PF_propthink},
    {"findflagsinview", PF_findflagsinview},
    {"liquidentry", PF_liquidentry},
    {"watersplash", PF_watersplash},
    {"grapplehold", PF_grapplehold},
    {"grapplereel", PF_grapplereel},
    {"botmovethink", PF_botmovethink},
    {"botmovewalk", PF_botmovewalk},
    {"botflatpose", PF_botflatpose},
    {"botcarryparms", PF_botcarryparms},
    {"fileexists", PF_fileexists},
    {"avatarbody", PF_avatarbody},
    {"campaignmusic", PF_campaignmusic},
    {"highlighting", PF_highlighting},
    {"highlight", PF_highlight},
    {"motionevent", PF_motionevent},
    {"motionpoint", PF_motionpoint},
    {"motionvalue", PF_motionvalue},
    {"animevent", PF_animevent},
    {"hitmodel_target", PF_hitmodel_target},
    {"hitmodel_segment", PF_hitmodel_segment},
    {"hitmodel_any", PF_hitmodel_any},
    {"lagcompbegin", lagcomp::PF_lagcompbegin},
    {"lagcompend", lagcomp::PF_lagcompend},
    {"lagcompcount", lagcomp::PF_lagcompcount},
    {"bodygap", PF_bodygap},
    {"modelanchor", PF_modelanchor},
    {"modelanchorpoint", PF_modelanchorpoint},
    {"hitmodel_rest", PF_hitmodel_rest},
    {"hitmodel_part", PF_hitmodel_part},
    {"hitmodel_skin", PF_hitmodel_skin},
    {"selfhit_segment", selfshot::PF_selfhit_segment},
    {"selfhit_info", selfshot::PF_selfhit_info},
    {"selfhit_point", selfshot::PF_selfhit_point},
    {"debughitzone", PF_debughitzone},
    {"playerhitzone", PF_playerhitzone},
    {"playerbodypoint", PF_playerbodypoint},
    {"debugdisarm", disarmviz::PF_debugdisarm},
    {"debugdisarmnote", disarmviz::PF_debugdisarmnote},
    {"blowline", blowline::PF_blowline},
    {"blowlunge", blowline::PF_blowlunge},
    {"handlineadd", blowline::PF_handlineadd},
    {"handlineat", blowline::PF_handlineat},
    {"debugdirparry", dirparryviz::PF_debugdirparry},
    {"debugdirparryline", dirparryviz::PF_debugdirparryline},
    {"debugdirparrynote", dirparryviz::PF_debugdirparrynote},
    {"disarmhull", disarmhull::PF_disarmhull},
    {"torchflametouch", PF_torchflametouch},
    {"mapflametouch", PF_mapflametouch},
    {"playerstepsilent", PF_playerstepsilent},
    {"anglemod", PF_anglemod},
    {"stealthlight", stealth::PF_stealthlight},
    {"flashlightbeam", stealth::PF_flashlightbeam},
    {"pvsvisible", stealth::PF_pvsvisible},
    {"traceseethrough", stealth::PF_traceseethrough},
    {"clientlight", stealth::PF_clientlight},
    {"dazzletweak", dazzledata::PF_dazzletweak},
    {"stealthprofile", stealth::PF_stealthprofile},
    {"meleerun", PF_meleerun},
    {"meleewristspeed", PF_meleewristspeed},
    {"meleewiggled", PF_meleewiggled},
    {"meleegripago", PF_meleegripago},
    {"meleearc", PF_meleearc},
    {"weaponheft", PF_weaponheft},
    {"impact", impacts::PF_impact},
    {"impactsound", impacts::PF_impactsound},
    {"localcmdfirst", PF_localcmdfirst},
};

static_assert(firstVrBuiltin + za::getArraySize(vrBuiltins) < MAX_BUILTINS - 200,
              "VR builtins must not overlap Ironwail's downward-allocated builtins");

} // namespace

void sendWound(int num, const float* org, const float* dir, int kind, int amount, int extra)
{
    sendWoundEvent(num, org, dir, kind, amount, extra);
}

int woundEventsOn(int num)
{
    return num >= 0 && num < static_cast<int>(woundEventCounts.size()) ? woundEventCounts[static_cast<za::SizeT>(num)] : 0;
}

void sendParticle2(const float* org, const float* dir, int preset, int count)
{
    particle2Message(org, dir, preset, count);
}

// vr_forcegrab_grid_stats: the force grab's searches since the last (and resets them).
void forcegrabGridStats_f()
{
    ForcegrabGridStats& s = forcegrabGridStats;
    Con_Printf("vr_forcegrab_grid: %lld searches, %.1f edicts tested a search by the grid, %.1f by the walk\n",
               s.searches,
               s.searches ? static_cast<double>(s.tested) / static_cast<double>(s.searches) : 0.0,
               s.searches ? static_cast<double>(s.walked) / static_cast<double>(s.searches) : 0.0);
    s = ForcegrabGridStats{};
}

void propQueriesTest_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_prop_query_test: enter a map first\n");
        testkit::verdict("vr_prop_query_test", 0, 1);
        return;
    }
    const auto* subject = progs::placementPlayer(Cmd_LocalSeat());
    if (!subject)
    {
        Con_Printf("vr_prop_query_test: no active player\n");
        testkit::verdict("vr_prop_query_test", 0, 1);
        return;
    }
    const progs::ServerVm vm;
    const float           verify = vr_prop_query_verify.value;
    vr_prop_query_verify.value   = 1.f;
    physics::testModelQueries();
    float saved[OFS_PARM3 + 3 - OFS_PARM0];
    ZA_MEMCPY(saved, qcvm->globals + OFS_PARM0, sizeof(saved));
    const glm::vec3 player = geom::vec(subject->v.origin);
    for (int k = 0; k < 96; k++)
    {
        const glm::vec3 from = player + glm::vec3{float((k % 8 - 4) * 32), float((k / 8 - 6) * 32), float(k % 3 * 16)};
        const glm::vec3 aim  = glm::normalize(glm::vec3{float(k % 3 - 1), float(k % 5 - 2), .5f});
        progs::setVecParm(OFS_PARM0, from);
        progs::setVecParm(OFS_PARM2, aim);
        G_FLOAT(OFS_PARM1) = k % 4 == 0 ? 0.f : k % 4 == 1 ? 1.f : k % 4 == 2 ? 200.f : 4096.f;
        G_FLOAT(OFS_PARM3) = k % 2 == 0 ? -1.f : .85f;
        PF_findportalcone();
    }
    ZA_MEMCPY(qcvm->globals + OFS_PARM0, saved, sizeof(saved));
    vr_prop_query_verify.value = verify;
    Con_Printf("prop force-grab queries: PASS 96 exact ordered-chain comparisons\n");
    testkit::verdict("vr_prop_query_test", 97, 0); // (a difference stops the game, with its numbers: Sys_Error)
}

void bindBuiltins()
{
    int number = firstVrBuiltin;
    for (const VrBuiltin& b : vrBuiltins)
    {
        if (qcvm->builtins[number] != qcvm->builtins[0])
        {
            Sys_Error("VR builtin #%d (%s) collides with an engine builtin", number, b.name);
        }

        qcvm->builtins[number]    = b.func;
        qcvm->builtin_ext[number] = STD_QC;

        if (const func_t f = findFunction(b.name))
        {
            dfunction_t& fn = qcvm->functions[f];
            if (fn.first_statement == 0)
            {
                fn.first_statement = -number;
            }
        }

        number++;
    }
}

void onEdictFree(edict_t* ed)
{
    // An entity removed: what the server keeps by its number is forgotten (physics::forgetEntity), and for a wounded
    // one the clients free its mask, else the next entity put in its slot (edicts are reused), with the same model (a
    // monster from the same spawner, a gib), would show its wounds. Reliable: once, at its end.
    if (qcvm != &sv.qcvm || !sv.active)
    {
        return;
    }
    // Checked: ED_Free runs for any edict, one a saved game's parse frees among them.
    const int num = NUM_FOR_EDICT_CHECKED(ed);
    if (num > 0)
    {
        physics::forgetEntity(num);
        ropesim::forget(num);
        climbrope::forget(num);   // (a climbable rope: the clients told it is gone)
        box3d::toolForget(num);   // (the toolgun's pins and joints on it)
        toolgun::forget(num);     // (and what its tools hold)
        permanent::forget(num);   // (no longer a permanent entity: its number is another's next)
        brushes::edictFreed(num); // (a box made in the game: its brush goes with it)
        ladders::edictFreed(num); // (a ladder: its rails and rungs go with it)
    }
    if (num <= 0 || num >= static_cast<int>(woundsSent.size()) || !woundsSent[static_cast<za::SizeT>(num)])
    {
        return;
    }
    woundsSent[static_cast<za::SizeT>(num)] = 0;
    if (sv.reliable_datagram.cursize + 4 > sv.reliable_datagram.maxsize)
    {
        return;
    }
    MSG_WriteByte(&sv.reliable_datagram, protocol::svc_quakevr);
    MSG_WriteByte(&sv.reliable_datagram, protocol::QVR_SVC_WOUNDCLEAR);
    MSG_WriteShort(&sv.reliable_datagram, num);
}

void resetBuiltinState()
{
    cvarHandlesClear(); // (the preferences too: they were left, so a new map's handles read the old ones' preferences)
    woundsSent.clear();
    woundEventCounts.clear();
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the QC's cvar handles, the wounds sent.
mem::Reset serverWorldReset{"builtins", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &resetBuiltinState};
} // namespace

} // namespace qvr::progs

// The C++ QuakeC's cvar_hget (qccpp/qccpp_rt.h's qbi::cvar_hget, called straight): PF_cvar_hget's value.
float VR_QC_CvarHGet(float h)
{
    return qvr::progs::cvarHGet(h);
}

// The ogre's saw in one hand for the game's pose code (game_rt.h).
bool VR_QC_AgOneSaw(edict_t* g, edict_t* p, edict_t* gun)
{
    return qvr::progs::agOneSawPose(g, p, gun);
}
bool VR_QC_AgOneSawTorso(edict_t* g)
{
    return qvr::progs::agOneSawBody(g);
}

// ----------------------------------------------------------------------------
// (qcidiom11) The value cores (pr_bicore.h, C linkage, so at file scope): each PF_* above reads its OFS_PARM* into
// its core; the game's bi:: wrappers (Quake/game/game_bicore.h) call the cores with no OFS_PARM stores.

// makeforward: v_forward only.
void PFC_makeforward(const float* angles)
{
    vec3_t a, right, up;
    VectorCopy(angles, a); // (the caller's may be v_forward itself)
    AngleVectors(a, pr_global_struct->v_forward, right, up);
}

void PFC_tracebox(const float* a, const float* mn, const float* mx, const float* b, float nomonsters, int entofs)
{
    // (copied first: the caller's may be the entity's own fields, as the builtin's parameter slots were copies)
    vec3_t v1, mins, maxs, v2;
    VectorCopy(a, v1);
    VectorCopy(mn, mins);
    VectorCopy(mx, maxs);
    VectorCopy(b, v2);
    const trace_t trace = SV_Move(v1, mins, maxs, v2, static_cast<int>(nomonsters), PROG_TO_EDICT(entofs));

    pr_global_struct->trace_allsolid   = trace.allsolid;
    pr_global_struct->trace_startsolid = trace.startsolid;
    pr_global_struct->trace_fraction   = trace.fraction;
    pr_global_struct->trace_inwater    = trace.inwater;
    pr_global_struct->trace_inopen     = trace.inopen;
    VectorCopy(trace.endpos, pr_global_struct->trace_endpos);
    VectorCopy(trace.plane.normal, pr_global_struct->trace_plane_normal);
    pr_global_struct->trace_plane_dist = trace.plane.dist;
    edict_t* hit                       = trace.ent ? trace.ent : qcvm->edicts;
    pr_global_struct->trace_ent        = EDICT_TO_PROG(hit);
}

// isragdoll(e): 1 while e is a ragdoll.
float PFC_isragdoll(int entofs)
{
    return qvr::box3d::isRagdoll(NUM_FOR_EDICT(PROG_TO_EDICT(entofs))) ? 1.f : 0.f;
}
