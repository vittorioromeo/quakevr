#include "vr_map_resources.hpp"
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_engine_server.hpp"
#include "vr_brushes.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_held.hpp"
#include "vr_jobs.hpp"
#include "vr_carveperf.hpp"
#include "vr_physsound.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_ragdoll.hpp"
#include "vr_tracy.h"
#include "vr_weapons.hpp"
// vr_box3d_props.cpp -- props: their shapes, kinds, bodies made and followed, fed and written back, the entities' sync.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in
// vr_box3d_internal.hpp.

#include "cvars/vr_cvars_prop.hpp"
#include "vr_attach.hpp"
#include "vr_box3d_internal.hpp"
#include "vr_edictindex.hpp"
#include "vr_monsterdata.hpp"
#include "vr_shared_world.hpp"
#include "vr_trace_server.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "vr_climbrope.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "vr_motion.hpp"
#include "tunables/vr_tunables_corpse.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_core.h"
#include "vr_api_runtime.h"
#include "vr_api_progs.h"

namespace box3d::detail
{
namespace
{
// The prop's shapes on `body`: its hull or its box.
void addPropShapes(edict_t* ent, int num, qmodel_t* model, const glm::vec3& lo, const glm::vec3& hi, b3BodyId body, bool held)
{
    if (!held && isChunk(model))
    {
        addChunkShape(ent, num, body);
        return;
    }
    if (addLimbShapes(ent, num, body, held))
    {
        return; // (a jointed limb: its root part's hull)
    }
    // geomoddoors: a door blown off its hinges, its brushes' convex pieces (its mover body's: moverHulls), as heavy as
    // its material makes it (densityOf: geomoddoors::density).
    if (!held && model->type == mod_brush && geomoddoors::isBody(ent))
    {
        b3ShapeDef door                     = shapeDef(num, catProp, propMask);
        door.density                        = densityOf(ent, model);
        door.baseMaterial.restitution       = 0.1f;
        door.baseMaterial.rollingResistance = 0.1f;
        door.enableContactEvents            = true;
        door.enableHitEvents                = true;
        door.enablePreSolveEvents           = true; // (its way out of its frame: preSolve doorBornInside)
        door.enableCustomFiltering          = true; // (shouldCollide: not its door's other leaves)
        for (b3HullData* hull : moverHulls(model))
        {
            b3CreateHullShape(body, &door, hull);
        }
        return;
    }
    b3ShapeDef def = shapeDef(num, held ? catHeld : catProp, held ? catProp | catCorpse : propMask);
    if (!held && isSolidProp(ent))
    {
        def.filter.categoryBits |= catSolid; // pushed and tipped by the hands' bodies
        def.filter.maskBits |= catHand | catReachWeapon;
    }
    else if (!held)
    {
        def.filter.maskBits |= catReach; // pushed and held up by the empty hands and the held weapons (syncReach)
    }
    def.density                  = densityOf(ent, model);
    def.baseMaterial.restitution = isSoft(ent, model) ? 0.f : CLAMP(0.f, vr_throw_restitution.value, 1.f);
    def.enableContactEvents      = !held;
    def.enableHitEvents          = !held;
    def.enablePreSolveEvents     = true;
    if (isGrenade(model))
    {
        def.baseMaterial.restitution = grenadeRestitution;
        def.enableCustomFiltering    = !held; // (shouldCollide: not with its thrower)
    }
    else if (!held && (isSmallGib(ent) || monsterDropAge(ent) >= 0.f))
    {
        def.enableCustomFiltering = true; // (shouldCollide: not the body it was made inside, until clear: noteBornInside)
    }
    // propguns: a gun with its parts open (the super shotgun broken open, the revolver's cylinder out) its shape posed so
    const float     open  = model->type == mod_alias && isGun(ent) ? held::propOpen(ent) : 0.f;
    b3HullData*     posed = open > 0.f ? posedPropHull(ent, model, open, lo, hi) : nullptr;
    b3HullData*     hull  = posed ? posed : propHull(ent, model, lo, hi);
    const glm::vec3 half  = (hi - lo) * 0.5f / world->m2u;
    // A Mass set for its model: the density that gives it (Held Object Offsets).
    if (const float mass = massSetting(ent, model); mass > 0.f)
    {
        const float volume = hull ? hull->volume : 8.f * half.x * half.y * half.z;
        def.density        = mass / za::max(volume, 1e-6f);
    }
    else
    {
        def.density *= props::massScale(model); // its estimate's Mass x (Held Object Weights)
    }
    // geomoddoors2: a broken door's piece, as heavy as its door's material (in a hand too); its rubble (cosmetic) meets
    // the level and the movers alone, nothing else meets it.
    if (!held && geomoddoors::isBit(ent))
    {
        def.baseMaterial.restitution       = 0.1f;
        def.baseMaterial.rollingResistance = 0.1f;
        def.enableCustomFiltering          = true; // (shouldCollide: not another leaf's pieces of its break, at first)
        if (geomoddoors::bitCosmetic(ent))
        {
            def.filter.categoryBits = catChunk;
            def.filter.maskBits     = catWorld | catMover;
        }
    }
    // A gun's extra pieces, solid with it, the gun weighing as before: its seated magazine, its attachment (a bayonet:
    // it strikes and sticks by its point, vr_axestick.cpp, and lies on it).
    za::Array<const b3HullData*, 2> extras{nullptr, nullptr};
    float                           extrasVolume = 0.f;
    if (!held && hull && model->type == mod_alias)
    {
        if (const qmodel_t* magModel = seatedMagazine(ent, model))
        {
            za::Vector<glm::vec3>& magVertices = scratch.magVerts;
            if (held::drawnMagazineVertices(ent, magModel, magVertices))
            {
                extras[0] = magazineHull(magModel, -6, magVertices);
            }
        }
        extras[1] = attachmentHull(ent, model);
        for (const b3HullData* extra : extras)
        {
            extrasVolume += extra ? extra->volume : 0.f;
        }
    }
    const auto addExtras = [&](const b3ShapeDef& with)
    {
        for (const b3HullData* extra : extras)
        {
            if (extra)
            {
                b3CreateHullShape(body, &with, extra);
            }
        }
    };
    // A gun: its convex pieces, as dense as its one hull would weigh (its mass as before, its shape as drawn).
    if (hull && isGun(ent) && model->type == mod_alias)
    {
        const PropHullKey              key    = lyingGunKey(ent, model, posed ? open : 0.f, lo, hi);
        const za::Vector<b3HullData*>* pieces = &gunPieces(key,
                                                           [&](za::Vector<glm::vec3>& out)
        {
            return key.frame == inHandFrame ? held::modelTriangles(model, false, out)
                   : posed                  ? held::drawnPosedVertices(ent, open, out)
                                            : held::drawnVertices(ent, out);
        });
        if (!pieces->empty())
        {
            float volume = extrasVolume;
            for (const b3HullData* piece : *pieces)
            {
                volume += piece->volume;
            }
            b3ShapeDef pieceDef = def;
            pieceDef.density    = def.density * hull->volume / za::max(volume, 1e-9f);
            for (const b3HullData* piece : *pieces)
            {
                b3CreateHullShape(body, &pieceDef, piece);
            }
            addExtras(pieceDef);
            return;
        }
    }
    if (hull)
    {
        // (One hull: its extra pieces too, as the pieces'.)
        b3ShapeDef hullDef = def;
        hullDef.density    = def.density * hull->volume / za::max(hull->volume + extrasVolume, 1e-9f);
        b3CreateHullShape(body, &hullDef, hull);
        addExtras(hullDef);
        return;
    }
    const b3BoxHull box = b3MakeOffsetBoxHull(half.x, half.y, half.z, world->toM((lo + hi) * 0.5f));
    b3CreateHullShape(body, &def, &box.base);
}

// The gibs on a dropped or thrown blade (QC vr_skewer.qc): a sphere each, solid with it, its mass in the body's (so its
// centre of mass moves with them). One body rather than a joint per gib: they never move on the blade, and it is remade
// when one goes on or off.
void addSkeweredShapes(edict_t* ent, int num, b3BodyId body)
{
    const auto& f = fields();
    if (f.vr_skewer_w < 0 || f.vr_skewer_at < 0 || f.vr_skewer_mass < 0 || fieldFloatOr(ent, f.vr_skewer_gen, 0.f) <= 0.f)
    {
        return;
    }
    const int self = EDICT_TO_PROG(ent);
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; ++i)
    {
        edict_t* g = EDICT_NUM(i);
        if (g->free || fieldInt(g, f.vr_skewer_w) != self)
        {
            continue;
        }
        if (b3Body_GetShapeCount(body) >= maxBodyShapes) // (the shapes' lists hold that many: the gibs past it have none)
        {
            Con_DPrintf("box3d: a skewered gib on the thrown blade past its body's %d shapes: none for it\n", maxBodyShapes);
            break;
        }
        // (As QC's VR_Skewer_Radius; forward, right, up to the model's forward, left, up.)
        const glm::vec3 size   = vec(g->v.maxs) - vec(g->v.mins);
        const float     radius = za::max(2.f, (size.x + size.y + size.z) / 6.f) / world->m2u;
        const glm::vec3 at     = fieldVec(g, f.vr_skewer_at);
        b3ShapeDef      def    = shapeDef(num, catProp, propMask | catReach);
        def.density = za::max(fieldFloat(g, f.vr_skewer_mass), 1e-4f) / za::max(4.18879f * radius * radius * radius, 1e-9f);
        def.baseMaterial.restitution       = 0.f;
        def.baseMaterial.rollingResistance = 0.2f;
        def.enableContactEvents            = false;
        def.enableHitEvents                = false;
        def.enablePreSolveEvents           = true;
        const b3Sphere sphere{world->toM(glm::vec3{at.x, -at.y, at.z}), radius};
        b3CreateSphereShape(body, &def, &sphere);
        Con_DPrintf("box3d: a skewered gib on the thrown blade: its body now %.2f kg\n", b3Body_GetMass(body));
    }
}
} // namespace

[[nodiscard]] bool isRigid(edict_t* ent)
{
    const int ofs = fields().vr_rigid;
    return ofs >= 0 && fieldFloat(ent, ofs) != 0.f;
}
[[nodiscard]] Kind kindOf(edict_t* ent, int num, const za::Vector<za::U8>& carried)
{
    const int movetype = static_cast<int>(ent->v.movetype);
    qmodel_t* model    = modelOf(ent);
    if (!model)
    {
        return Kind::None;
    }
    if (num < static_cast<int>(carried.size()) && carried[num])
    {
        return Kind::Held;
    }
    const int  solid     = static_cast<int>(ent->v.solid);
    const bool tossed    = movetype == MOVETYPE_TOSS || movetype == MOVETYPE_BOUNCE;
    const bool pinnedAny = !toolRecords.pinned.empty();
    // A pickup hanging in the air or on a rack, not a rigid body until a hand knocks it loose: the map's pickups
    // (triggers), and those that become objects once taken (armour, weapons, keys: touchable, still).
    const bool pickup = hasFlag(ent, FL_ITEM) && movetype != MOVETYPE_NOCLIP &&
                        (solid == SOLID_TRIGGER || (solid == SOLID_NOT_BUT_TOUCHABLE && movetype == MOVETYPE_NONE)) &&
                        (model->type == mod_alias || model->type == mod_brush);
    // .vr_rigid (a cache line of its own on AD's big edicts) read only where it decides (questopt5-19: the brush
    // entities, the monsters, the decorations never need it).
    const bool rigid = (tossed || pinnedAny || pickup) && isRigid(ent);
    // Pinned by the toolgun (frozen, or in the physgun's beam): a kinematic body where its entity is, as a pickup hanging.
    if (rigid && pinnedAny && toolPinned(num))
    {
        return model->type == mod_alias || model->type == mod_brush ? Kind::Fixture : Kind::None;
    }
    if (rigid && tossed)
    {
        return model->type == mod_alias || model->type == mod_brush ? Kind::Prop : Kind::None;
    }
    if (!rigid && pickup)
    {
        // A pack a body wears has no body of its own: a still one inside its wearer kept the ragdoll awake, pushed about.
        const float worn = fieldFloatOr(ent, fields().vr_wp_state, 0.f);
        if (worn == 1.f || worn == 2.f)
        {
            return Kind::None;
        }
        return Kind::Fixture;
    }
    // (A monster that is not solid: every yes of wantsRagdoll's and isCorpse's needs this.)
    const bool lying = hasFlag(ent, FL_MONSTER) && (solid == SOLID_NOT || solid == SOLID_NOT_BUT_TOUCHABLE);
    if (lying && (wantsRagdoll(ent, num) || (corpseMode() != 0 && isCorpse(ent, num))))
    {
        return Kind::Corpse;
    }
    if (num <= svs.maxclients)
    {
        return vr_box3d_player_push.value && solid != SOLID_NOT && ent->v.health > 0.f ? Kind::Player : Kind::None;
    }
    if (solid == SOLID_BSP && model->type == mod_brush)
    {
        return Kind::Mover;
    }
    if (solid == SOLID_BBOX || solid == SOLID_SLIDEBOX)
    {
        const glm::vec3 size = vec(ent->v.maxs) - vec(ent->v.mins);
        return size.x >= 2.f && size.y >= 2.f && size.z >= 2.f ? Kind::Actor : Kind::None; // (missiles have none)
    }
    return Kind::None;
}
[[nodiscard]] za::Array<float, 9> scaleFields(edict_t* ent)
{
    const FieldOffsets& f = fields();
    const glm::vec3     a = fieldVec(ent, f.model_scale), b = fieldVec(ent, f.model_scale_origin),
                        c = fieldVec(ent, f.model_offset);
    return {a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z};
}

namespace
{
[[nodiscard]] float playerRadius()
{
    return za::max(vr_box3d_player_radius.value, 1.f) * 0.01f; // metres
}

// What a prop's drawn box and Mass are made from besides its entity (localBox, massSetting): the weapon and prop
// settings (their changes counted), the scales and offsets every weapon's drawing follows, Quake VR's protocol, and the
// ragdolls' masses a monster's head weighs a share of (Mass -1: headPropMass; tracked at the source). Its count goes up
// whenever any of them changes (updateShapeGeneration, once a frame).
struct ShapeInputs
{
    unsigned weapons{0}, props{0}, masses{0};
    bool     quakevr{false};
    float    scales[10]{};
    bool     operator==(const ShapeInputs& o) const
    {
        return weapons == o.weapons && props == o.props && masses == o.masses && quakevr == o.quakevr &&
               !ZA_MEMCMP(scales, o.scales, sizeof(scales));
    }
};
struct ShapeState
{
    ShapeInputs inputs;
    unsigned    revision{1};
};
seat::SharedWorld<ShapeState, seat::Replication::Authoritative> shapeState{"prop shapes"};

void updateShapeGeneration()
{
    const ShapeInputs now{weapons::settingsGeneration(),
                          props::settingsGeneration(),
                          monsterdata::massGeneration(),
                          mapresources::vrModels(),
                          {vr_world_scale.value,
                           vr_gunmodelscale.value,
                           vr_gunmodely.value,
                           vr_leg_holster_model_scale.value,
                           vr_leg_holster_model_x_offset.value,
                           vr_leg_holster_model_y_offset.value,
                           vr_leg_holster_model_z_offset.value,
                           vr_ragdoll_mass.value,
                           vr_limbs_mass_scale.value,
                           geomoddoors::weight()}}; // (Door Debris Weight: the pieces lying about weigh by it at once)
    auto&             state = shapeState.get();
    if (!(now == state.inputs))
    {
        state.inputs = now;
        ++state.revision;
    }
}

// The hulls of a runtime brush's older revisions (moverHulls) freed once no mover body made with them is left (its
// slot made again with the new ones, or gone): one per piece per Move, Resize or Paint, kept otherwise to the map's end.
void freeRetiredHulls()
{
    za::Vector<World::RetiredHull>& retired = world->retiredHulls;
    const za::SizeT                 before  = retired.size();
    for (za::SizeT i = 0; i < retired.size();)
    {
        const World::RetiredHull& r    = retired[i];
        bool                      used = false;
        for (const Slot& s : world->slots)
        {
            if (s.kind == Kind::Mover && s.model == r.model && s.modelRev == r.rev && B3_IS_NON_NULL(s.body))
            {
                used = true;
                break;
            }
        }
        if (used)
        {
            i++;
            continue;
        }
        b3DestroyHull(r.hull);
        retired[i] = retired.back();
        retired.popBack();
    }
    if (vr_debug_box3d.value && retired.size() != before)
    {
        Con_Printf("box3d: %d retired hulls freed, %d kept\n",
                   static_cast<int>(before - retired.size()),
                   static_cast<int>(retired.size()));
    }
}

// The prop hulls' cache (propHulls) cut back once it holds more than propHullsMax: its keys hold each thing's drawn box,
// and the gibs, heads and dropped things of every size made new ones all along (an arena's 32 waves: ~4000 hulls, a
// few MB, growing wave after wave until the map changed; MP_PLAN B21). The actors' (frame -1) stay: their slots keep
// them (Slot::hull). The others are only read as a body is made (the world copies a shape's hull): made again on demand.
constexpr za::SizeT propHullsMax = 1024;

void trimPropHulls()
{
    if (world->propHulls.size() <= propHullsMax)
    {
        return;
    }
    za::Vector<PropHullKey>& gone = scratch.propHullsGone;
    gone.clear();
    for (auto& [key, hull] : world->propHulls)
    {
        if (key.frame != -1)
        {
            gone.pushBack(key);
            if (hull)
            {
                b3DestroyHull(hull);
            }
        }
    }
    for (const PropHullKey& key : gone)
    {
        world->propHulls.erase(key);
    }
    hullBuilds.trimmed += static_cast<int>(gone.size());
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: %d prop hulls let go, %d kept\n",
                   static_cast<int>(gone.size()),
                   static_cast<int>(world->propHulls.size()));
    }
}

// Whether the body made for `s` no longer fits the entity (its model, frame, scale or box changed).
[[nodiscard]] bool stale(edict_t* ent, Slot& s)
{
    switch (s.kind)
    {
        case Kind::Prop:
        case Kind::Held:
        case Kind::Fixture:
        {
            qmodel_t* model = modelOf(ent);
            if (s.model != model || s.frame != static_cast<int>(ent->v.frame) || s.scale != scaleFields(ent))
            {
                return true;
            }
            // (Only a gun has a magazine, a bayonet or parts to open; one that is a gun no longer may still have them.)
            const bool gun = s.kind != Kind::Fixture && isGun(ent);
            if (s.kind == Kind::Prop && (gun || s.mag || s.attach != qvr::attach::None) &&
                (s.mag != seatedMagazine(ent, model) || s.attach != fittedAttachment(ent, model)))
            {
                return true; // (its magazine taken out or put in: vr_reload_mag_collide; its bayonet put on or taken off)
            }
            if (gun && s.open != held::propOpen(ent))
            {
                return true; // (propguns: its parts opened or shut: the super shotgun's break, the revolver's cylinder)
            }
            if (s.skewerGen != fieldFloatOr(ent, fields().vr_skewer_gen, 0.f))
            {
                return true; // (a gib on it gone or come: addSkeweredShapes)
            }
            // The drawn box and the Mass: made from the settings (a weapon's box: weapons::modelTransform, the world
            // scale, the gun model scale, each weapon's own), which can change while it lies there, and the entity's
            // box and solidity (a model drawn as its box).
            const glm::vec3 mins = vec(ent->v.mins), maxs = vec(ent->v.maxs);
            const bool      solid = isSolidProp(ent);
            if (s.checkedGeneration == shapeState.get().revision && s.checkedMins == mins && s.checkedMaxs == maxs &&
                s.checkedSolid == solid)
            {
                return false;
            }
            if (s.massSetting != massSetting(ent, model) || s.massScale != props::massScale(model))
            {
                return true;
            }
            if (s.doorBody && s.doorDensity != densityOf(ent, model))
            {
                return true; // (Door Debris Weight moved)
            }
            glm::vec3 lo, hi;
            localBox(ent, model, lo, hi);
            if (glm::any(glm::greaterThan(glm::abs(lo - s.mins), glm::vec3{0.01f})) ||
                glm::any(glm::greaterThan(glm::abs(hi - s.maxs), glm::vec3{0.01f})))
            {
                return true;
            }
            s.checkedGeneration = shapeState.get().revision;
            s.checkedMins       = mins;
            s.checkedMaxs       = maxs;
            s.checkedSolid      = solid;
            return false;
        }
        case Kind::Mover:
            return s.model != modelOf(ent) || s.modelRev != moverRevision(s.model);
        case Kind::Actor:
            return s.model != modelOf(ent) || s.mins != vec(ent->v.mins) || s.maxs != vec(ent->v.maxs);
        case Kind::Player:
            return s.radius != playerRadius() || s.mins != vec(ent->v.mins) || s.maxs != vec(ent->v.maxs);
        case Kind::Corpse:
        {
            const int num = NUM_FOR_EDICT(ent);
            if (s.ragdoll >= 0 || (wantsRagdoll(ent, num) && !roomRefused(num)))
            {
                // A ragdoll stays one while it is wanted (its frames, its box are its own); a corpse becomes one.
                return s.ragdoll < 0 || s.model != modelOf(ent) || !wantsRagdoll(ent, num);
            }
            glm::vec3 lo, hi;
            corpseBox(ent, lo, hi);
            return s.model != modelOf(ent) || s.corpseMode != corpseMode() || s.corpseMask != corpseMask() ||
                   s.mins != lo || s.maxs != hi || (s.corpseFitted && s.frame != static_cast<int>(ent->v.frame)) ||
                   s.massSetting != vr_corpse_collide_mass.value ||
                   s.corpseFriction != vr_corpse_collide_friction.value || s.corpseDynamic != corpsePushable(ent);
        }
        default:
            return false;
    }
}

// The yaw a spinning pickup is drawn at (cl_main.c's bobjrotate for EF_ROTATE models: 100 degrees a second), by the
// server's clock (the client's trails it by at most a frame).
[[nodiscard]] float spinYaw()
{
    return anglemod(static_cast<float>(100.0 * sv.qcvm.time));
}
} // namespace

unsigned shapeGeneration()
{
    return shapeState.get().revision;
}

// A body's turn: an actor's hull turns with its yaw (Quake's box and the players' capsules don't turn), the rest
// with their angles.
[[nodiscard]] b3Quat rotationOf(edict_t* ent, const Slot& s)
{
    if (s.kind == Kind::Player || (s.kind == Kind::Actor && !s.hull) || (s.kind == Kind::Corpse && !s.corpseFitted))
    {
        return b3Quat_identity;
    }
    if (s.kind == Kind::Actor || s.kind == Kind::Corpse)
    {
        const float yaw[3] = {0.f, ent->v.angles[1], 0.f};
        return toB3(turnOf(yaw, s.brush));
    }
    if (s.kind == Kind::Fixture && s.spins)
    {
        const float angles[3] = {ent->v.angles[0], spinYaw(), ent->v.angles[2]};
        return toB3(turnOf(angles, s.brush));
    }
    return toB3(turnOf(ent->v.angles, s.brush));
}

namespace
{
constexpr float sidePokeMost = 2.f; // units: a corner this far into something's side at most is eased out by Box3D

// How far the prop's shapes (their corners, where its body is) are sunk into a floor: the deepest of its lower half's
// corners inside a solid, measured to the upward-facing surface above it, if that surface is below the prop's middle
// (not a table top it lies under). 0 if none is. A corner that pokes a little into the side of something (a ledge, a
// step) is not sunk in a floor: lifted onto it, a stack's crate beside a ledge hung 15 units over the barrel under it.
[[nodiscard]] float floorDepth(edict_t* ent, b3BodyId body)
{
    const b3WorldTransform xf = b3Body_GetTransform(body);
    b3ShapeId              shapes[maxBodyShapes];
    const int              n       = b3Body_GetShapes(body, shapes, maxBodyShapes);
    za::Vector<glm::vec3>& corners = scratch.corners;
    corners.clear();
    float lo = 1e9f, hi = -1e9f;
    for (int i = 0; i < n; i++)
    {
        const b3HullData* hull   = b3Shape_GetType(shapes[i]) == b3_hullShape ? b3Shape_GetHull(shapes[i]) : nullptr;
        const b3Vec3*     points = hull ? b3GetHullPoints(hull) : nullptr;
        for (int k = 0; points && k < hull->vertexCount; k++)
        {
            const glm::vec3 p = world->toU(b3Add(b3RotateVector(xf.q, points[k]), xf.p));
            corners.pushBack(p);
            lo = za::min(lo, p.z);
            hi = za::max(hi, p.z);
        }
    }
    const float     middle = (lo + hi) * 0.5f;
    const glm::vec3 centre = world->toU(b3Body_GetWorldCenter(body));
    float           depth  = 0.f;
    for (const glm::vec3& c : corners)
    {
        if (c.z > middle)
        {
            continue;
        }
        vec3_t at{c.x, c.y, c.z};
        if (!SV_Move(at, vec3_origin, vec3_origin, at, MOVE_NOMONSTERS, ent).startsolid)
        {
            continue;
        }
        vec3_t        from{c.x, c.y, middle};
        const trace_t tr = SV_Move(from, vec3_origin, vec3_origin, at, MOVE_NOMONSTERS, ent);
        if (!tr.startsolid && tr.fraction < 1.f && tr.plane.normal[2] > 0.7f)
        {
            const float up = tr.endpos[2] - c.z;
            // (from under its middle out to the corner: in the open till a steep side, nearer than the floor above)
            const trace_t side = worldtrace::serverLine({centre.x, centre.y, c.z}, c, ent);
            const float   poke = (1.f - side.fraction) * glm::distance(glm::vec2{centre}, glm::vec2{c});
            if (!side.startsolid && side.fraction < 1.f && za::abs(side.plane.normal[2]) < 0.7f &&
                poke < za::min(up, sidePokeMost))
            {
                continue;
            }
            depth = za::max(depth, up);
        }
    }
    return depth;
}

// A prop found sunk into a floor (made there: a weapon dropped where an ammo box stands on the floor, a map's item
// placed low; or come to rest in it) is lifted out, straight up, by how deep it is and a little more: Box3D's contacts
// against the world's one-sided triangles push a body out only while its corners are shallow, and a body made deep
// in a floor stays there. Returns the lift.
float liftOutOfFloor(edict_t* ent, Slot& s, const char* when)
{
    const float depth = floorDepth(ent, s.body);
    if (depth < 0.05f)
    {
        return 0.f;
    }
    const float      lift = za::min(depth + 0.05f, 64.f);
    b3WorldTransform xf   = b3Body_GetTransform(s.body);
    xf.p.z += lift / world->m2u;
    b3Body_SetTransform(s.body, xf.p, xf.q);
    ent->v.origin[2] += lift;
    s.origin.z += lift;
    SV_LinkEdict(ent, false);
    Con_DPrintf("box3d: %d %s %s %.2f units into the floor: lifted\n",
                NUM_FOR_EDICT(ent),
                PR_GetString(ent->v.classname),
                when,
                depth);
    return lift;
}

void solidBox(edict_t* ent, const Slot& s);
} // namespace

// Its shapes, drawn in a little all round (a corner touching a wall or a ledge beside it holds nothing up), cast from
// a little up to `reach` under it: how far down the first thing they land on is.
float gapBelow(int num, b3BodyId body, float reach)
{
    constexpr float supportUp    = 1.f;  // units up the cast starts (clear of what it touches)
    constexpr float supportInset = 1.5f; // units in from its sides

    const b3WorldTransform xf     = b3Body_GetTransform(body);
    const glm::vec3        centre = world->toU(b3Body_GetWorldCenter(body));
    b3ShapeId              shapes[maxBodyShapes];
    const int              n      = b3Body_GetShapes(body, shapes, maxBodyShapes);
    b3QueryFilter          filter = b3DefaultQueryFilter();
    filter.categoryBits           = catProp;
    filter.maskBits               = catWorld | catMover | catProp | catFixture | catCorpse;
    struct Query
    {
        int   num;
        float fraction;
        bool  found;
    } q{num, 1.f, false};
    const auto nearest = [](b3ShapeId shape, b3Pos, b3Vec3 normal, float fraction, za::U64, int, int, void* context) -> float
    {
        Query& query = *static_cast<Query*>(context);
        if (numOf(shape) == query.num || fraction <= 0.f || normal.z < 0.3f)
        {
            return -1.f; // (itself, what it starts in, a wall)
        }
        query.found    = true;
        query.fraction = za::min(query.fraction, fraction);
        return fraction;
    };
    for (int i = 0; i < n; i++)
    {
        za::Array<b3Vec3, B3_MAX_SHAPE_CAST_POINTS> points;
        int                                         count = 0;
        const auto                                  add   = [&](const glm::vec3& p)
        {
            const glm::vec2 out{p.x - centre.x, p.y - centre.y};
            const float     len                     = glm::length(out);
            const float     keep                    = len > 0.f ? za::max(len - supportInset, len * 0.5f) / len : 0.f;
            points[static_cast<za::SizeT>(count++)] = world->toM(glm::vec3{out * keep, p.z - centre.z});
        };
        if (b3Shape_GetType(shapes[i]) == b3_hullShape)
        {
            const b3HullData* hull = b3Shape_GetHull(shapes[i]);
            const b3Vec3*     from = b3GetHullPoints(hull);
            for (int k = 0; k < hull->vertexCount && count < B3_MAX_SHAPE_CAST_POINTS; k++)
            {
                add(world->toU(b3Add(b3RotateVector(xf.q, from[k]), xf.p)));
            }
        }
        else // (a ball, a capsule: its box)
        {
            const b3AABB    box = b3Shape_GetAABB(shapes[i]);
            const glm::vec3 lo = world->toU(box.lowerBound), hi = world->toU(box.upperBound);
            for (int k = 0; k < 8; k++)
            {
                add({(k & 1) ? hi.x : lo.x, (k & 2) ? hi.y : lo.y, (k & 4) ? hi.z : lo.z});
            }
        }
        if (count == 0)
        {
            continue;
        }
        const b3ShapeProxy proxy{points.data(), count, 0.f};
        b3World_CastShape(world->id,
                          world->toM(centre + glm::vec3{0.f, 0.f, supportUp}),
                          &proxy,
                          world->toM(glm::vec3{0.f, 0.f, -(supportUp + reach)}),
                          filter,
                          nearest,
                          &q);
    }
    if (q.found)
    {
        return za::max(q.fraction * (supportUp + reach) - supportUp, 0.f);
    }
    // A piece of the level it touches as the cast starts (an edge poking into it) is passed over whole, its floor too:
    // a ray down from its middle finds that one.
    const float        low  = b3Body_ComputeAABB(body).lowerBound.z * world->m2u;
    const float        down = centre.z - low + reach;
    const b3Vec3       zero = b3Vec3_zero;
    const b3ShapeProxy point{&zero, 1, 0.f};
    b3World_CastShape(world->id, world->toM(centre), &point, world->toM(glm::vec3{0.f, 0.f, -down}), filter, nearest, &q);
    return q.found ? za::max(q.fraction * down - (centre.z - low), 0.f) : -1.f;
}

bool supportedBelow(int num, b3BodyId body)
{
    return gapBelow(num, body, 2.f) >= 0.f;
}

Hang hangs(int num, const Slot& s, float& gap)
{
    constexpr float fallMost     = 4096.f; // units
    constexpr float itemFallMost = 32.f;   // units: an item's drop at most
    gap                          = 0.f;
    if (s.gravityScale <= 0.f || supportedBelow(num, s.body))
    {
        return Hang::No;
    }
    gap = gapBelow(num, s.body, fallMost);
    if (gap >= 0.f && gap <= 2.f)
    {
        return Hang::No;
    }
    return gap < 0.f || (gap > itemFallMost && hasFlag(EDICT_NUM(num), FL_ITEM)) ? Hang::Left : Hang::Falls;
}

// Two bodies made asleep have a contact Box3D never worked out (it leaves the ones between sleepers alone), so the
// lower one going or moved did not wake the upper one: a stack's crate hung in the air over the one just broken. Once
// awake a prop's contacts are known and Box3D wakes it itself.
void wakeUntried(b3BodyId body)
{
    if (B3_IS_NULL(body) || !b3Body_IsValid(body))
    {
        return;
    }
    constexpr float margin = 2.f; // units round its box
    b3AABB          box    = b3Body_ComputeAABB(body);
    box.lowerBound         = world->toM(world->toU(box.lowerBound) - glm::vec3{margin});
    box.upperBound         = world->toM(world->toU(box.upperBound) + glm::vec3{margin});
    b3QueryFilter filter   = b3DefaultQueryFilter();
    filter.maskBits        = catProp;
    za::Vector<int>& near  = scratch.untried; // (woken after the query)
    near.clear();
    b3World_OverlapAABB(world->id,
                        box,
                        filter,
                        [](b3ShapeId shape, void* context)
    {
        const int num = numOf(shape);
        if (num > 0 && num < static_cast<int>(world->slots.size()) && world->slots[static_cast<za::SizeT>(num)].untried)
        {
            static_cast<za::Vector<int>*>(context)->pushBack(num);
        }
        return true;
    },
                        &near);
    for (const int num : near)
    {
        Slot& s = world->slots[static_cast<za::SizeT>(num)];
        if (s.untried && b3Body_IsValid(s.body) && !B3_ID_EQUALS(s.body, body))
        {
            s.untried = false;
            s.asleep  = false;
            b3Body_SetAwake(s.body, true);
        }
    }
}

namespace
{
// s: a brush entity's kinematic body still this long is made static. Less than the 0.5 s Box3D waits to put bodies to
// sleep: what rests on it is awake then, so nothing asleep is woken for it.
constexpr float moverStillToStatic = 0.25f;

// A brush entity's body made static or kinematic. Box3D makes its contacts again in the next step (what reads them
// before it, beforeStep, sees none that tick): the props touching it are noted (World::stillTouching), so that QC sees
// no new touch. It wakes nothing for a body that changes type: what touches one that starts is woken here, in the
// same frame.
void setMoverType(int num, const Slot& s, b3BodyType type)
{
    za::Vector<b3ContactData>& contacts = scratch.moverContacts;
    contacts.resize(static_cast<za::SizeT>(b3Body_GetContactCapacity(s.body)));
    const int count = b3Body_GetContactData(s.body, contacts.data(), static_cast<int>(contacts.size()));
    contacts.resize(static_cast<za::SizeT>(za::max(count, 0)));
    for (const b3ContactData& c : contacts)
    {
        const b3ShapeId other = numOf(c.shapeIdA) == num ? c.shapeIdB : c.shapeIdA;
        world->stillTouching.emplaceBack(numOf(other), num);
        if (type == b3_kinematicBody)
        {
            b3Body_SetAwake(b3Shape_GetBody(other), true);
        }
    }
    if (type == b3_kinematicBody)
    {
        wakeUntried(s.body);
    }
    b3Body_SetType(s.body, type);
}

// What sleeps where a brush entity came up in the middle of a game, woken: Box3D wakes nothing for a static body.
void wakeAround(b3BodyId mover)
{
    za::Vector<b3BodyId>& sleepers = scratch.sleepers;
    za::Vector<b3ShapeId> shapes(static_cast<za::SizeT>(b3Body_GetShapeCount(mover)));
    b3QueryFilter         filter = b3DefaultQueryFilter();
    filter.maskBits              = catProp | catCorpse | catGun;
    sleepers.clear(); // (woken after the queries)
    b3Body_GetShapes(mover, shapes.data(), static_cast<int>(shapes.size()));
    for (const b3ShapeId shape : shapes)
    {
        b3World_OverlapAABB(world->id,
                            b3Shape_GetAABB(shape),
                            filter,
                            [](b3ShapeId other, void* context)
        {
            const b3BodyId body = b3Shape_GetBody(other);
            if (b3Body_GetType(body) == b3_dynamicBody && !b3Body_IsAwake(body))
            {
                static_cast<za::Vector<b3BodyId>*>(context)->pushBack(body);
            }
            return true;
        },
                            &sleepers);
    }
    for (const b3BodyId body : sleepers)
    {
        b3Body_SetAwake(body, true);
    }
}

// The props made asleep (a map's, a saved game's, one put at rest) that hang in the air (hangs): woken, they fall and
// settle. Once each, when every body waiting to be made is (what they rest on may be one of them).
void wakeUnsupported()
{
    for (const int num : world->madeAsleep)
    {
        Slot& s = world->slots[static_cast<za::SizeT>(num)];
        if (s.kind != Kind::Prop || !s.untried || !b3Body_IsValid(s.body) || b3Body_IsAwake(s.body) ||
            sv_gravity.value <= 0.f)
        {
            continue;
        }
        float      gap  = 0.f;
        const Hang hang = hangs(num, s, gap);
        if (hang == Hang::No)
        {
            continue;
        }
        if (hang == Hang::Falls)
        {
            b3Body_SetAwake(s.body, true);
            s.asleep = false;
        }
        Con_DPrintf("box3d: %d %s at rest with nothing under it (%.1f units): %s\n",
                    num,
                    PR_GetString(EDICT_NUM(num)->v.classname),
                    gap,
                    hang == Hang::Falls ? "woken" : "left there");
    }
    world->madeAsleep.clear();
}

// carvefast5 (4b): a group mover whose model was made again (a carve changed the group: its revision) -- its body
// kept: the shapes of the pieces the model still has (the same planes: forEachMoverPart; a chunk the cut does not touch
// is made again with the same planes) stay, with their contacts; the others' are destroyed (what rested on them
// woken) and the new pieces' made. Was: the body destroyed and made again, hundreds of shapes for a few new pieces
// (up to 1.9 ms a carve's commit, 2-4 times a crater). The same shapes in the end as a body made anew (the check:
// box3d::moverUpdateCheck). False: not such a body (no parts noted, another model): made the plain way.
[[nodiscard]] bool updateMoverBody(edict_t* ent, int num, Slot& s)
{
    qmodel_t*  model = modelOf(ent);
    const auto it    = world->moverParts.find(num);
    if (!model || s.model != model || it == world->moverParts.end() || B3_IS_NULL(s.body) ||
        !B3_ID_EQUALS(it->second.body, s.body) || !b3Body_IsValid(s.body))
    {
        return false;
    }
    World::MoverParts& old = it->second;
    if (old.shapes.size() != old.keys.size())
    {
        return false;
    }
    // The first old piece of a key not taken yet: the model made again has most of its pieces in the order they were in,
    // so it is nearly always the next one (a map of all the keys, made for each carve, cost more than the whole match).
    const auto find = [&](za::U64 key, const za::Vector<za::U8>& taken, za::SizeT from) -> za::SizeT
    {
        const za::SizeT count = old.keys.size();
        for (za::SizeT i = from; i < count; i++)
        {
            if (old.keys[i] == key && !taken[i])
            {
                return i;
            }
        }
        for (za::SizeT i = 0; i < from; i++)
        {
            if (old.keys[i] == key && !taken[i])
            {
                return i;
            }
        }
        return count;
    };
    za::SizeT  next     = 0;
    b3ShapeDef def2     = shapeDef(num, catMover, catProp | catCorpse | catGun);
    def2.updateBodyMass = false;
    za::Vector<b3ShapeId> shapes;
    za::Vector<za::U64>   keys;
    za::Vector<za::U8>    taken(old.keys.size(), 0);
    shapes.reserve(old.shapes.size());
    keys.reserve(old.keys.size());
    int kept = 0, made = 0, gone = 0;
    // (the model's pieces in their order: one the body has keeps its shape; a hull is asked for only for one it has
    // not -- the model's whole list of hulls, a clone a kept piece, was three quarters of this)
    const bool group = forEachMoverPart(model,
                                        [&](za::U64 key, za::Span<const glm::dvec4> planes)
    {
        if (const za::SizeT j = find(key, taken, next); j < old.keys.size())
        {
            next     = j + 1;
            taken[j] = 1;
            shapes.pushBack(old.shapes[j]);
            keys.pushBack(key);
            kept++;
            return;
        }
        const b3HullData* hull = partHull(key, planes);
        if (hull)
        {
            const b3ShapeId shape = b3CreateHullShape(s.body, &def2, hull);
            if (B3_IS_NON_NULL(shape))
            {
                shapes.pushBack(shape);
                keys.pushBack(key);
                made++;
            }
        }
    });
    if (!group)
    {
        return false; // (its model no group's now: nothing changed above)
    }
    for (za::SizeT j = 0; j < old.shapes.size(); j++)
    {
        if (!taken[j])
        {
            b3DestroyShape(old.shapes[j], false);
            gone++;
        }
    }
    b3Body_ApplyMassFromShapes(s.body);
    old.shapes = ZA_MOVE(shapes);
    old.keys   = ZA_MOVE(keys);
    s.modelRev = moverRevision(model);
    world->moverUpdated++;
    world->moverKept += kept;
    world->moverMade += made;
    world->moverGone += gone;
    if (world->moverCheck)
    {
        // (the body's shapes: as many as the model's pieces made the plain way, each its piece's hull)
        const za::Vector<b3HullData*>& hulls = moverHulls(model);
        bool same = b3Body_GetShapeCount(s.body) == static_cast<int>(hulls.size()) && old.shapes.size() == hulls.size();
        for (za::SizeT i = 0; same && i < hulls.size(); i++)
        {
            const b3HullData* h = b3Shape_GetHull(old.shapes[i]);
            same                = h && h->hash == hulls[i]->hash;
        }
        world->moverChecked++;
        world->moverWrong += same ? 0 : 1;
    }
    return true;
}

// resized: a prop made again for its new Size (Held Object Offsets), woken to settle at it (a smaller one resting
// would hang in the air).
void createBody(edict_t* ent, int num, Slot& s, Kind kind, bool resized = false)
{
    qmodel_t* model = modelOf(ent);
    s.size          = props::drawnSize(model);
    s.kind          = kind;
    markSlotKind(num, kind);
    s.flight      = false;
    s.flightAge   = 0.f;
    s.model       = model;
    s.modelRev    = moverRevision(model); // (a runtime brush's model is made again in place: vr_brushes.cpp)
    s.hull        = kind == Kind::Actor && model && model->type == mod_alias ? actorHull(ent, model) : nullptr;
    s.frame       = static_cast<int>(ent->v.frame);
    s.scale       = scaleFields(ent);
    s.brush       = model && model->type == mod_brush;
    s.doorBody    = kind == Kind::Prop && geomoddoors::isBody(ent); // (a whole door's brush body, or a piece's)
    s.doorLeaf    = s.doorBody ? geomoddoors::leafOf(ent) : 0;
    s.doorDensity = s.doorBody && model ? densityOf(ent, model) : 0.f;
    s.mag         = kind == Kind::Prop ? seatedMagazine(ent, model) : nullptr;
    s.attach      = kind == Kind::Prop ? fittedAttachment(ent, model) : 0;
    s.open        = (kind == Kind::Prop || kind == Kind::Held) && model && isGun(ent) ? held::propOpen(ent) : 0.f;
    s.spins       = kind == Kind::Fixture && model &&
                    ((model->flags & EF_ROTATE) ||
                     fieldFloatOr(ent, fields().vr_pickup_spin, 0.f) != 0.f); // (a weapon pickup drawn as its prop)
    s.massSetting = massSetting(ent, model);
    s.skewerGen   = fieldFloatOr(ent, fields().vr_skewer_gen, 0.f);
    s.massScale   = props::massScale(model);
    s.soft        = model && isSoft(ent, model);
    s.chunk       = isChunk(model);
    s.gib         = kind == Kind::Prop && isGibProp(ent, model);
    s.sound       = physsound::materialOf(ent, model);
    s.origin      = vec(ent->v.origin);
    s.angles      = vec(ent->v.angles);
    s.born        = qcvm->time;
    s.still       = 0.f;
    if (kind == Kind::Prop)
    {
        world->made.pushBack(num); // (noteThrows)
    }
    if (kind == Kind::Corpse)
    {
        s.corpseMode     = corpseMode();
        s.corpseMask     = corpseMask();
        s.corpseFitted   = s.corpseMode >= 3;
        s.corpseDynamic  = corpsePushable(ent);
        s.massSetting    = vr_corpse_collide_mass.value;
        s.corpseFriction = vr_corpse_collide_friction.value;
    }

    b3BodyDef def = b3DefaultBodyDef();
    def.userData  = userOf(num);
    def.position  = world->toM(s.origin);
    def.rotation  = rotationOf(ent, s);
    def.type      = kind == Kind::Prop || (kind == Kind::Corpse && s.corpseDynamic) ? b3_dynamicBody
                    : kind == Kind::Mover ? b3_staticBody // (until it moves: follow)
                                          : b3_kinematicBody;
    if (kind == Kind::Corpse && s.corpseDynamic)
    {
        // Lying as it lies (asleep until something meets it), upright: it slides and turns about its yaw (a box: not
        // even that, square to Quake's box), slowed as a heavy thing dragged.
        // (The yaw-only turn is a motion lock joint to the world's anchor, below: Box3D's motion locks became a joint
        // upstream, #236; a box's no turn at all is the body's fixed rotation.)
        def.isAwake        = false;
        def.fixedRotation  = !s.corpseFitted;
        def.linearDamping  = 0.5f;
        def.angularDamping = 2.f;
    }

    if (kind == Kind::Prop)
    {
        const bool resting = hasFlag(ent, FL_ONGROUND) && glm::length(vec(ent->v.velocity)) <= 1.f;
        def.isAwake        = !resting || resized;
        s.gravityScale     = gravityScaleOf(ent);
        def.gravityScale   = s.gravityScale;
        def.angularDamping = za::max(vr_throw_spin_drag.value, 0.f);
        if (fields().vr_prop_mass >= 0 && fieldFloat(ent, fields().vr_prop_mass) > 0.f)
        {
            def.sleepThreshold = smallPropSleepThreshold; // a small gib: asleep sooner (they come by the dozen)
        }
        if (s.doorBody)
        {
            // A door off its hinges: a heavy slab leaning on a jamb crept for over a minute (a real-time MP run,
            // mp_test geomoddoors) at a speed no one sees: asleep as a small gib is.
            def.sleepThreshold = smallPropSleepThreshold;
        }
        if (vr_box3d_gib_sleep.value > 0.f &&
            isGibProp(ent, model)) // questspikes3: gore and debris sooner still (Standalone)
        {
            def.sleepThreshold = za::max(def.sleepThreshold, vr_box3d_gib_sleep.value);
        }
    }
    s.body   = b3CreateBody(world->id, &def);
    s.madeAt = static_cast<float>(qcvm->time);
    if (kind == Kind::Corpse && s.corpseDynamic && s.corpseFitted && B3_IS_NON_NULL(world->anchor))
    {
        // Upright: its z axis kept on the world's (the body is made turned about z alone: rotationOf). The joint goes
        // with the body (b3DestroyBody destroys its joints).
        b3MotionLockJointDef lock = b3DefaultMotionLockJointDef();
        lock.base.bodyIdA         = world->anchor;
        lock.base.bodyIdB         = s.body;
        lock.base.localFrameA     = b3Transform{def.position, b3Quat_identity};
        lock.base.localFrameB     = b3Transform{b3Vec3_zero, b3Conjugate(def.rotation)};
        lock.lockAngularXY        = true;
        b3CreateMotionLockJoint(world->id, &lock);
    }

    switch (kind)
    {
        case Kind::Prop:
        case Kind::Held:
        {
            glm::vec3 lo, hi;
            localBox(ent, model, lo, hi);
            s.mins = lo;
            s.maxs = hi;
            addPropShapes(ent, num, model, lo, hi, s.body, kind == Kind::Held);
            if (kind == Kind::Prop)
            {
                addSkeweredShapes(ent, num, s.body);
            }
            break;
        }
        case Kind::Mover:
        {
            QVR_CARVE_PERF(Body); // (carvefast3: ... and its new one's pieces and shapes)
            b3ShapeDef def2 = shapeDef(num, catMover, catProp | catCorpse | catGun); // (catGun: gunLevelMask)
            // geomoddraw: its mass made once, from all its shapes (each shape's own update walked all those before it:
            // a crater group's hundreds of pieces, 30 ms a group made again)
            def2.updateBodyMass = false;
            // carvefast5 (4b): a group's pieces' shapes and keys kept, for its model made again (updateMoverBody)
            // (each from the world's kept copy, made ahead on the pool: ahead::prepare)
            World::MoverParts parts;
            bool              whole = true;
            const bool        group = forEachMoverPart(model,
                                                       [&](za::U64 key, za::Span<const glm::dvec4> planes)
            {
                if (const b3HullData* hull = partHull(key, planes))
                {
                    const b3ShapeId shape = b3CreateHullShape(s.body, &def2, hull);
                    whole                 = whole && B3_IS_NON_NULL(shape);
                    parts.shapes.pushBack(shape);
                    parts.keys.pushBack(key);
                }
            }) && !parts.keys.empty();
            if (!group)
            {
                for (b3HullData* hull : moverHulls(model))
                {
                    b3CreateHullShape(s.body, &def2, hull);
                }
            }
            b3Body_ApplyMassFromShapes(s.body);
            if (group && whole)
            {
                parts.body             = s.body;
                world->moverParts[num] = ZA_MOVE(parts);
            }
            else
            {
                world->moverParts.erase(num);
            }
            if (!group && world->steps > 0)
            {
                wakeAround(s.body); // (a carve wakes those near its groups itself)
            }
            break;
        }
        case Kind::Actor:
        {
            s.mins                = vec(ent->v.mins);
            s.maxs                = vec(ent->v.maxs);
            const b3ShapeDef def2 = shapeDef(num, catActor, catProp);
            if (s.hull)
            {
                b3CreateHullShape(s.body, &def2, s.hull);
                break;
            }
            const glm::vec3 half = (s.maxs - s.mins) * 0.5f / world->m2u;
            const b3BoxHull box  = b3MakeOffsetBoxHull(half.x, half.y, half.z, world->toM((s.mins + s.maxs) * 0.5f));
            b3CreateHullShape(s.body, &def2, &box.base);
            break;
        }
        case Kind::Corpse:
            addCorpseShapes(ent, num, model, s);
            break;
        case Kind::Fixture:
        {
            glm::vec3 lo, hi;
            localBox(ent, model, lo, hi);
            s.mins                = lo;
            s.maxs                = hi;
            const b3ShapeDef def2 = shapeDef(num, catFixture, catProp);
            if (b3HullData* hull = propHull(ent, model, lo, hi))
            {
                b3CreateHullShape(s.body, &def2, hull);
                break;
            }
            const glm::vec3 half = (hi - lo) * 0.5f / world->m2u;
            const b3BoxHull box  = b3MakeOffsetBoxHull(half.x, half.y, half.z, world->toM((lo + hi) * 0.5f));
            b3CreateHullShape(s.body, &def2, &box.base);
            break;
        }
        case Kind::Player:
        {
            s.mins             = vec(ent->v.mins);
            s.maxs             = vec(ent->v.maxs);
            s.radius           = playerRadius();
            const float r      = s.radius;
            const float bottom = s.mins.z / world->m2u + r, top = za::max(s.maxs.z / world->m2u - r, bottom + 0.01f);
            const b3Capsule capsule{b3Vec3{0.f, 0.f, bottom}, b3Vec3{0.f, 0.f, top}, r};
            b3ShapeDef      def2      = shapeDef(num, catPlayer, catProp);
            def2.enablePreSolveEvents = true; // (preSolve: not what it stands on, standOn)
            b3CreateCapsuleShape(s.body, &def2, &capsule);
            break;
        }
        default:
            break;
    }

    if (kind == Kind::Prop)
    {
        if (resized && static_cast<int>(ent->v.solid) == SOLID_BBOX)
        {
            solidBox(ent, s); // (its Quake box at its new size now, not when it next moves)
            SV_LinkEdict(ent, false);
        }
        (void)liftOutOfFloor(ent, s, "made");

        // Asleep in water deeper than it floats (a map's item under water, a saved game's): it rises (as the old
        // solver's asleep bodies are "lifted").
        if (def.isAwake == false && sv_gravity.value > 0.f)
        {
            const b3AABB box  = b3Body_ComputeAABB(s.body);
            const float  part = submerged(world->toU(b3Body_GetWorldCenter(s.body)),
                                          box.lowerBound.z * world->m2u,
                                          box.upperBound.z * world->m2u);
            if (waterDensity(ent) * part > 1.02f)
            {
                b3Body_SetAwake(s.body, true);
            }
        }
        s.asleep  = !b3Body_IsAwake(s.body);
        s.untried = s.asleep;
        if (s.asleep)
        {
            world->madeAsleep.pushBack(num);
        }
        s.velocity = vec(ent->v.velocity);
        s.spin     = fieldVec(ent, fields().vr_spin);
        if (!s.asleep)
        {
            b3Body_SetLinearVelocity(s.body, world->toM(s.velocity));
            b3Body_SetAngularVelocity(s.body, b3v(s.spin));
        }
    }
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: %d %s: a %s body%s\n",
                   num,
                   PR_GetString(ent->v.classname),
                   kindName(kind),
                   kind == Kind::Prop ? (s.asleep ? ", asleep" : ", awake") : "");
    }
}

// A kinematic body follows its entity: the velocity that gets it where the entity is by the end of the step (what
// rests on it rides it), or there at once for a jump (a teleport, a respawn). A brush entity's is static until it moves
// and again once still for a moment: Box3D sweeps a fast body against static bodies only (a bullet against the others
// too), so a kinematic door, grating or piece of a wall let through what crosses it within a step.
void follow(edict_t* ent, Slot& s, float dt)
{
    // (A carried prop: held back with its hand, pressed into a prop with nowhere to go: notePress.)
    const glm::vec3 origin = vec(ent->v.origin) + (s.kind == Kind::Held ? heldPress(NUM_FOR_EDICT(ent)) : glm::vec3{0.f});
    const glm::vec3 angles = vec(ent->v.angles);
    const bool      moved  = origin != s.origin || angles != s.angles || s.spins;
    if (s.kind == Kind::Mover)
    {
        const bool still = b3Body_GetType(s.body) == b3_staticBody;
        s.still          = moved ? 0.f : s.still + dt;
        if (moved)
        {
            if (still)
            {
                setMoverType(NUM_FOR_EDICT(ent), s, b3_kinematicBody);
            }
        }
        else if (still)
        {
            return;
        }
        else if (s.still >= moverStillToStatic)
        {
            setMoverType(NUM_FOR_EDICT(ent), s, b3_staticBody);
            return;
        }
    }
    if (!moved && !b3Body_IsAwake(s.body))
    {
        return;
    }
    const b3Quat rot      = rotationOf(ent, s);
    const float  distance = glm::distance(origin, s.origin);
    if (distance > 64.f)
    {
        if (s.kind == Kind::Mover)
        {
            wakeUntried(s.body); // (what was made asleep on it, before it is gone)
        }
        b3Body_SetTransform(s.body, world->toM(origin), rot);
        b3Body_SetLinearVelocity(s.body, b3Vec3_zero);
        b3Body_SetAngularVelocity(s.body, b3Vec3_zero);
    }
    else
    {
        // A player's body shoves props at most at vr_box3d_player_push_speed: it jumps the rest of its move, and
        // the props it then overlaps are eased out of it (Box3D's contact softness, a few metres a second), rather
        // than kicked ahead at a run's speed (Quake's 320 units a second is 8 m/s). Props don't stop players (they
        // are not solid in Quake's movement): walking into a stack pushes through it, not into a wall of boxes.
        // A monster's likewise (vr_box3d_monster_push_speed): its steps are a frame's jumps of 8-30 units (a dog's run,
        // a grunt's walk), a body tens of metres a second fast for that step: walking into a crate it kicked it at
        // that, and the crate broke and flung into it (NOTES.md e1m1_2026-10-01_02-45-57, 02-50-44).
        const float pushSpeed = s.kind == Kind::Player ? za::max(vr_box3d_player_push_speed.value, 0.1f)
                                : s.kind == Kind::Actor && vr_box3d_monster_push_speed.value > 0.f
                                    ? vr_box3d_monster_push_speed.value
                                    : 0.f;
        const float most      = pushSpeed * world->m2u * dt;
        if (pushSpeed > 0.f && distance > most)
        {
            const glm::vec3 from = origin - (origin - s.origin) * (most / distance);
            b3Body_SetTransform(s.body, world->toM(from), rot);
        }
        b3Body_SetTargetTransform(s.body, b3WorldTransform{world->toM(origin), rot}, dt, true);
        if (s.kind == Kind::Mover)
        {
            world->brushesMoved.pushBack(NUM_FOR_EDICT(ent));
        }
    }
    s.origin = origin;
    s.angles = angles;
}
} // namespace

// A prop: what QC did to it since the last frame goes in (a place, a velocity, a spin, a wake).
void feedProp(edict_t* ent, Slot& s)
{
    const glm::vec3 origin = vec(ent->v.origin), angles = vec(ent->v.angles);
    const glm::vec3 velocity = vec(ent->v.velocity), spin = fieldVec(ent, fields().vr_spin);
    bool            wake = false;
    if (origin != s.origin || angles != s.angles)
    {
        wakeUntried(s.body);
        s.lifts = 0;
        b3Body_SetTransform(s.body, world->toM(origin), toB3(turnOf(ent->v.angles, s.brush)));
        wake = true;
        if (vr_debug_box3d.value)
        {
            Con_Printf("box3d: %d moved by QC to %.1f %.1f %.1f\n", NUM_FOR_EDICT(ent), origin.x, origin.y, origin.z);
        }
    }
    if (velocity != s.velocity || spin != s.spin)
    {
        glm::vec3   v     = velocity;
        const float speed = glm::length(v);
        if (speed > sv_maxvelocity.value && speed > 0.f)
        {
            v *= sv_maxvelocity.value / speed;
        }
        b3Body_SetAwake(s.body, true);
        limbKnocked(NUM_FOR_EDICT(ent), v - world->toU(b3Body_GetLinearVelocity(s.body)));
        b3Body_SetLinearVelocity(s.body, world->toM(v));
        b3Body_SetAngularVelocity(s.body, b3v(spin));
        wake = true;
        if (vr_debug_box3d.value)
        {
            Con_Printf("box3d: %d pushed by QC: %.0f u/s, spin %.1f\n", NUM_FOR_EDICT(ent), glm::length(v), glm::length(spin));
        }
    }
    if (s.asleep && !hasFlag(ent, FL_ONGROUND))
    {
        wake = true; // QC took it off the ground
    }
    if (wake)
    {
        b3Body_SetAwake(s.body, true);
        s.asleep = false;
    }
    const float g = gravityScaleOf(ent);
    if (g != s.gravityScale)
    {
        b3Body_SetGravityScale(s.body, g);
        s.gravityScale = g;
    }
    s.origin   = origin;
    s.angles   = angles;
    s.velocity = velocity;
    s.spin     = spin;
}

namespace
{
// The props about to get their first body this frame (kindOf's Prop: a rigid entity tossed or bouncing, not held, not
// pinned; not a chunk), whose hull (propHull's key) isn't made yet: each one's built on the pool now, before the loop
// below makes the bodies, so a gib burst's hulls (a monster's head, gibs, brains: 4-8 at once) are built side by side
// instead of one after another in the sync (VRTRACE_20261016: 13 frames of 6-7.5 ms). The same points and the same
// propHullOf: the same hulls (round 22 compared them: Box3D's hash of every hull the same). Without a pool, each is
// built as its body is made.
void prebuildPropHulls(const za::Vector<za::U8>& carried)
{
    if (!jobs::pool() || !jobs::parallel())
    {
        return;
    }
    const int rigid = fields().vr_rigid;
    if (rigid < 0)
    {
        return;
    }
    // (the edict index's rigid ones: 7 of the 1,123 without a body in ad_tears' fight, fightsync 2026-12-23)
    for (int num = edictindex::nextNonzero(svs.maxclients, rigid); num > 0; num = edictindex::nextNonzero(num, rigid))
    {
        // (what the slot says before the entity is read)
        if ((num < static_cast<int>(world->slots.size()) && world->slots[num].kind != Kind::None) ||
            (num < static_cast<int>(carried.size()) && carried[num]))
        {
            continue;
        }
        edict_t*  ent      = EDICT_NUM(num);
        const int movetype = static_cast<int>(ent->v.movetype);
        if (movetype != MOVETYPE_TOSS && movetype != MOVETYPE_BOUNCE)
        {
            continue;
        }
        qmodel_t* model = modelOf(ent);
        if (!model || (model->type != mod_alias && model->type != mod_brush) || isChunk(model) || limbFor(num) ||
            (!toolRecords.pinned.empty() && toolPinned(num)))
        {
            continue;
        }
        glm::vec3 lo, hi;
        localBox(ent, model, lo, hi);
        const PropHullKey key{model, static_cast<int>(ent->v.frame), {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}};
        if (world->propHulls.contains(key) || world->pendingHulls.contains(key))
        {
            continue;
        }
        za::Vector<b3Vec3> points;
        if (!propHullPoints(ent, points))
        {
            continue;
        }
        const HullDetail detail = hullDetail(ent, model);
        const float      m2u    = world->m2u;
        world->pendingHulls.emplace(key,
                                    jobs::async([points = ZA_MOVE(points), detail, m2u]() mutable
        {
            QVR_TRACY_SCOPE(tracyScope, "prop hull ahead");
            return propHullOf(points, detail, m2u);
        }));
        hullBuilds.posted++;
    }
}
} // namespace

// The hulls built ahead whose bodies weren't made after all (another kind this frame): kept for their key.
void keepPendingHulls()
{
    for (auto& [key, job] : world->pendingHulls)
    {
        b3HullData* hull = job.get();
        if (!world->propHulls.emplace(key, hull).second && hull)
        {
            b3DestroyHull(hull);
        }
    }
    world->pendingHulls.clear();
}

namespace
{
za::Vector<climbrope::PoleLine> poleLinesNow; // (syncPoles: the poles this frame)
constexpr double poleStillToStatic = 1.0;     // s: a moving pole's kinematic body still this long is made static again

void makePoleBody(World::PoleBody& p, const climbrope::PoleLine& l, bool moving)
{
    b3BodyDef def = b3DefaultBodyDef();
    def.userData  = userOf(0);
    def.position  = world->toM(l.a);
    def.rotation  = b3Quat_identity;
    def.type      = moving ? b3_kinematicBody : b3_staticBody; // (static: a fast prop's continuous collision meets it)
    p.body        = b3CreateBody(world->id, &def);
    const b3ShapeDef shape = shapeDef(0, catWorld, catProp | catCorpse); // (as the world's: the props and corpses only)
    b3Capsule        capsule{};
    capsule.center1 = b3Vec3_zero;
    capsule.center2 = world->toM(l.b - l.a);
    capsule.radius  = za::max(l.radius, 0.25f) / world->m2u;
    b3CreateCapsuleShape(p.body, &shape, &capsule);
    p.a      = l.a;
    p.b      = l.b;
    p.radius = l.radius;
}
} // namespace

// (ropes9) The climbing poles meet the physics props (and corpses) as the world does: a capsule each along the drawn
// pole, static; a pole that moves (its entity on a mover, the physgun) kinematic, carried to it, until still a second.
// Players, monsters and shots keep the poles' Quake boxes (QC vr_pole_solid): Box3D's player and monster bodies are
// kinematic and never meet a static or kinematic body.
void syncPoles(float dt)
{
    climbrope::poleLines(poleLinesNow);
    for (World::PoleBody& p : world->poles)
    {
        p.seen = false;
    }
    for (const climbrope::PoleLine& l : poleLinesNow)
    {
        World::PoleBody* found = nullptr;
        for (World::PoleBody& p : world->poles)
        {
            found = p.ent == l.ent ? &p : found;
        }
        if (!found)
        {
            world->poles.pushBack(World::PoleBody{});
            found      = &world->poles.back();
            found->ent = l.ent;
            makePoleBody(*found, l, false);
            if (vr_debug_box3d.value)
            {
                Con_Printf("box3d: pole %d's body: %.1f %.1f %.1f to %.1f %.1f %.1f, radius %.1f\n",
                           l.ent,
                           l.a.x,
                           l.a.y,
                           l.a.z,
                           l.b.x,
                           l.b.y,
                           l.b.z,
                           l.radius);
            }
        }
        World::PoleBody& p   = *found;
        p.seen               = true;
        const bool same      = glm::distance(l.b - l.a, p.b - p.a) < 0.05f && za::abs(l.radius - p.radius) < 0.01f;
        const bool moved     = glm::distance(l.a, p.a) >= 0.01f;
        const bool kinematic = b3Body_GetType(p.body) == b3_kinematicBody;
        if (!same || (moved && !kinematic))
        {
            b3DestroyBody(p.body);
            makePoleBody(p, l, moved || kinematic);
            p.stillSince = qcvm->time;
            continue;
        }
        if (kinematic)
        {
            b3Body_SetTargetTransform(p.body, b3WorldTransform{world->toM(l.a), b3Quat_identity}, dt, true);
            p.a = l.a;
            p.b = l.b;
            if (moved)
            {
                p.stillSince = qcvm->time;
            }
            else if (qcvm->time - p.stillSince >= poleStillToStatic)
            {
                b3DestroyBody(p.body);
                makePoleBody(p, l, false);
            }
        }
    }
    for (za::SizeT i = 0; i < world->poles.size();)
    {
        if (world->poles[i].seen)
        {
            i++;
            continue;
        }
        b3DestroyBody(world->poles[i].body);
        world->poles[i] = world->poles.back();
        world->poles.popBack();
    }
}

// The next edict after `num` syncEntities visits (questopt5-4): one with a model (the edict index's .modelindex not 0)
// or whose slot has a body (World::slotsActive); any other's visit does nothing (no model: Kind::None, and so is
// its slot). num + 1 without the index (sv_perf_off 128). qcvm->num_edicts: none.
[[nodiscard]] int nextSynced(int num)
{
    const int model = VR_EdictIndex_NextModel(num);
    if (model < 0)
    {
        return num + 1;
    }
    const int slot = nextActiveSlot(num, slotsAll);
    return za::min(model > 0 ? model : qcvm->num_edicts, slot > 0 ? slot : qcvm->num_edicts);
}

// The slots grown as the walk of every edict up to `num` grows them (slotOf's 64 at a time from the first it lacks).
void growSlotsTo(int num)
{
    while (static_cast<int>(world->slots.size()) <= num)
    {
        (void)slotOf(static_cast<int>(world->slots.size()));
    }
}

// vr_prop_query_verify 1: each slot found by nextActiveSlot as its kind says, and a ragdoll's is a corpse's.
void verifySlotBits()
{
    for (int num = 1; num < static_cast<int>(world->slots.size()); num++)
    {
        const Slot& s     = world->slots[static_cast<za::SizeT>(num)];
        const auto  found = [num](unsigned kinds) { return nextActiveSlot(num - 1, kinds) == num; };
        if (found(slotsAll) != (s.kind != Kind::None) || found(slotsProp) != (s.kind == Kind::Prop) ||
            found(slotsHeld) != (s.kind == Kind::Held) || found(slotsCorpse) != (s.kind == Kind::Corpse) ||
            (s.ragdoll >= 0 && s.kind != Kind::Corpse))
        {
            Sys_Error("box3d: slot %d's bits are not its kind's (%s)", num, kindName(s.kind));
        }
    }
}

// The entities, every server frame in edict order: each one's body made, moved, fed or destroyed.
void syncEntities(float dt)
{
    const FieldOffsets& f       = fields();
    za::Vector<za::U8>& carried = scratch.carried;
    carried.clear();
    carried.resize(static_cast<za::SizeT>(qcvm->num_edicts), 0);
    for (int i = 1; i <= svs.maxclients && i < qcvm->num_edicts; i++)
    {
        edict_t* player = EDICT_NUM(i);
        if (player->free)
        {
            continue;
        }
        for (const int ofs : {f.mainhand_held, f.offhand_held})
        {
            const int held = ofs >= 0 ? fieldInt(player, ofs) : 0;
            if (held > 0)
            {
                const int n = NUM_FOR_EDICT(PROG_TO_EDICT(held));
                if (n > svs.maxclients && n < qcvm->num_edicts &&
                    !(n < static_cast<int>(world->slots.size()) && world->slots[n].ragdoll >= 0)) // (a limb held: grabs)
                {
                    carried[n] = 1;
                }
            }
        }
    }

    updateShapeGeneration();
    takePreparedHulls();
    if (!world->retiredHulls.empty())
    {
        freeRetiredHulls();
    }
    trimPropHulls();
    watchCorpses();
    settleCorpses();
    joinHeldGuns(nullptr, false); // (the guns cut on the pool since: added once done)
    prepareHeldGuns();
    if (vr_ragdoll.value >= 1.f && !world->ragdollsWarmed)
    {
        // The rigs made now (tens of milliseconds each, as the map starts), not as the first grunt dies.
        world->ragdollsWarmed = true;
        // Reserve the usual pool during map warmup without committing a custom high cap up front.
        const int slots = za::clamp(static_cast<int>(vr_ragdoll_max.value), 0, 8);
        world->ragdolls.reserve(static_cast<za::SizeT>(slots));
        za::Vector<qmodel_t*> rigged;
        for (int i = 1; i < MAX_MODELS && sv.models[i]; i++)
        {
            if (ragdoll::eligible(sv.models[i]))
            {
                rigged.pushBack(sv.models[i]);
            }
        }
        const double w0 = Sys_DoubleTime();
        ragdoll::warmRigs(rigged.data(), static_cast<int>(rigged.size()));
        VR_TimeAdd("ragdoll: the map's rigs (warmRigs)", Sys_DoubleTime() - w0); // load timing (vr_startup_times)
        Con_DPrintf("ragdoll: the map's rigs (%d models) ready in %.1f ms\n",
                    static_cast<int>(rigged.size()),
                    (Sys_DoubleTime() - w0) * 1000.0);
    }
    if (!world->moverHullsPrebuilt)
    {
        // The map's brush movers' convex pieces (doors, lifts, func_walls: 12-23 ms each on AD's big ones) made on the
        // pool at once, the same pieces the loop's bodies then take, in the order they ask for them.
        world->moverHullsPrebuilt = true;
        za::Vector<qmodel_t*> movers;
        for (int num = nextSynced(0); num < qcvm->num_edicts; num = nextSynced(num))
        {
            edict_t* ent = EDICT_NUM(num);
            if (ent->free || static_cast<int>(ent->v.solid) != SOLID_BSP)
            {
                continue;
            }
            qmodel_t* model = modelOf(ent);
            if (model && model->type == mod_brush && kindOf(ent, num, carried) == Kind::Mover)
            {
                movers.pushBack(model);
            }
        }
        prebuildMoverHulls(movers);
    }
    // The corpses refused a ragdoll once (a full pool) are forgotten once they are something else.
    za::vectorEraseIf(world->roomRefused, [](int n) {
        return n >= qcvm->num_edicts || EDICT_NUM(n)->free || slotOf(n).kind != Kind::Corpse;
    });
    {
        QVR_PROFILE("box3d prebuild hulls");
        prebuildPropHulls(carried);
    }
    // New ragdolls this frame (vr_ragdoll_per_frame): the queue's oldest first, then this frame's deaths in edict order;
    // the rest queued (no body meanwhile: their death frames play), the oldest the next frame's first. Knockdowns at once.
    za::vectorEraseIf(world->ragdollQueue,
                      [](int n)
    {
        return n >= qcvm->num_edicts || EDICT_NUM(n)->free || slotOf(n).ragdoll >= 0 || roomRefused(n) ||
               !wantsRagdoll(EDICT_NUM(n), n);
    });
    auto&      queued    = world->queuedIndex;
    const auto numEdicts = static_cast<za::SizeT>(qcvm->num_edicts);
    if (queued.size() < numEdicts)
        queued.resize(numEdicts, 0);
    for (za::SizeT i = 0; i < world->ragdollQueue.size(); ++i)
        queued[static_cast<za::SizeT>(world->ragdollQueue[i])] = static_cast<int>(i + 1);
    const int  ragdollsMost = static_cast<int>(vr_ragdoll_per_frame.value);
    const int  queuedTurn   = za::min(ragdollsMost, static_cast<int>(world->ragdollQueue.size()));
    int        newMade      = 0;
    const auto ragdollTurn  = [&](edict_t* ent, int num)
    {
        if (ragdollsMost < 1 || knockedDown(ent))
        {
            return true;
        }
        const auto key = static_cast<za::SizeT>(num);
        const int  at  = key < queued.size() ? queued[key] - 1 : -1;
        if (at >= 0 && at < static_cast<int>(world->ragdollQueue.size()) &&
            world->ragdollQueue[static_cast<za::SizeT>(at)] == num)
            return at < queuedTurn;
        if (newMade < ragdollsMost - queuedTurn)
        {
            ++newMade;
            return true;
        }
        world->ragdollQueue.pushBack(num);
        return false;
    };
    // questspikes2: a burst's new prop bodies (a crowd's gibs, a blast's debris: up to 8 ms of the Quest's frame) made
    // while the frame's new bodies (props and ragdolls) have taken less than vr_box3d_new_props_ms (the first always);
    // the rest the next frames, in edict order. Not in a test's fixed frames (vr_fixed_frames 1): the budget is
    // wall-clock time, so which bodies waited would vary from run to run (combat_48's monsters apart from the first
    // tick, qcleak ROUND26); all at once there, as before.
    const double newPropsMs = qvr::motion::gameClockFixed() ? 0.0 : za::max(vr_box3d_new_props_ms.value, 0.f);
    double       newSpentMs = 0.0;
    int          newProps   = 0;
    bool         propsWait  = false; // (some left for the next frame)
    world->syncingEntities  = true;
    world->brushesMoved.clear();
    // (The next one looked for after each visit: a visit can give a later edict a body.)
    for (int num = nextSynced(0); num < qcvm->num_edicts; num = nextSynced(num))
    {
        edict_t* ent = EDICT_NUM(num);
        growSlotsTo(num);
        Slot&      s    = slotOf(num);
        const Kind want = ent->free ? Kind::None : kindOf(ent, num, carried);
        if (want != s.kind || (want != Kind::None && stale(ent, s)))
        {
            const bool newProp = want == Kind::Prop && s.kind == Kind::None;
            if (newProp && newPropsMs > 0.0 && newProps > 0 && newSpentMs >= newPropsMs)
            {
                world->newPropsHeld++;
                propsWait = true;
                continue; // (vr_box3d_new_props_ms: its body made a later frame; Quake moves it meanwhile)
            }
            newProps += newProp ? 1 : 0;
            if (want == Kind::Mover && s.kind == Kind::Mover)
            {
                QVR_CARVE_PERF(Body); // (carvefast5: a group made again by a carve: its body updated in place)
                if (updateMoverBody(ent, num, s))
                {
                    if (b3Body_GetType(s.body) != b3_staticBody)
                    {
                        world->brushesMoved.pushBack(num); // (its body keeps the last frame's speed)
                    }
                    continue;
                }
            }
            const double made0 = Sys_DoubleTime();
            const bool resized = want == Kind::Prop && s.kind == Kind::Prop && s.size != props::drawnSize(modelOf(ent));
            {
                QVR_PROFILE("box3d destroy body"); // (questspikes2: a burst's shares of the sync, for the hitch log)
                if (s.kind == Kind::Mover)
                {
                    QVR_CARVE_PERF(Body); // (carvefast3: a group made again by a carve: its old body's shapes)
                    destroyBody(s);
                }
                else
                {
                    destroyBody(s);
                }
            }
            if (want == Kind::Corpse && wantsRagdoll(ent, num))
            {
                if (!ragdollTurn(ent, num))
                {
                    continue; // (queued: no body till its turn)
                }
                QVR_PROFILE("box3d new ragdoll");
                const auto result = createRagdoll(ent, num, s);
                newSpentMs += (Sys_DoubleTime() - made0) * 1000.0;
                if (result == RagdollResult::Pending)
                    continue; // queued for admission, avoid a temporary corpse
                if (result == RagdollResult::Created)
                {
                    writeRagdoll(ent, s); // (drawn as one at once)
                    continue;
                }
            }
            if (want == Kind::Prop)
            {
                QVR_PROFILE("box3d new prop");
                createBody(ent, num, s, want, resized);
                newSpentMs += (Sys_DoubleTime() - made0) * 1000.0;
            }
            else if (want == Kind::Actor)
            {
                QVR_PROFILE("box3d new actor");
                createBody(ent, num, s, want, resized);
            }
            else if (want == Kind::Corpse)
            {
                QVR_PROFILE("box3d new corpse");
                createBody(ent, num, s, want, resized);
            }
            else if (want != Kind::None)
            {
                QVR_PROFILE("box3d new body");
                createBody(ent, num, s, want, resized);
            }
            continue;
        }
        switch (s.kind)
        {
            case Kind::Prop:
                feedProp(ent, s);
                break;
            case Kind::Held:
            case Kind::Mover:
            case Kind::Actor:
            case Kind::Player:
            case Kind::Fixture:
                follow(ent, s, dt);
                break;
            case Kind::Corpse:
                if (s.ragdoll >= 0)
                {
                    traceWallGlue(ent, world->ragdolls[static_cast<za::SizeT>(s.ragdoll)], dt);
                    feedRagdoll(ent, s);
                    driveShove(world->ragdolls[static_cast<za::SizeT>(s.ragdoll)], dt);
                    shockRagdoll(ent, s, dt);
                    driveActive(s, dt);
                }
                else if (s.corpseDynamic)
                {
                    feedCorpse(ent, s);
                }
                else
                {
                    follow(ent, s, dt);
                }
                break;
            default:
                break;
        }
    }
    world->syncingEntities = false;
    if (!propsWait)
    {
        wakeUnsupported();
    }
    growSlotsTo(qcvm->num_edicts - 1); // (the slots of the edicts it passed over, as the walk)
    syncPoles(dt);
    {
        QVR_PROFILE("box3d keep hulls");
        keepPendingHulls();
    }
    // At capacity, admit the first waiting death on the next pass. Subsequent requests retry
    // against actual occupancy, without making temporary corpses or promising the same slot twice.
    const int waiting = world->roomWanted;
    world->roomWanted = 0;
    if (waiting && waiting < qcvm->num_edicts && !EDICT_NUM(waiting)->free && !roomRefused(waiting) &&
        ragdollCount() >= static_cast<int>(za::max(1.f, vr_ragdoll_max.value)) && !makeRagdollRoom(EDICT_NUM(waiting)))
        world->roomRefused.pushBack(waiting);
    for (int num = nextActiveSlot(qcvm->num_edicts - 1, slotsAll); num; num = nextActiveSlot(num, slotsAll))
    {
        destroyBody(world->slots[num]);
    }
    if (vr_prop_query_verify.value)
    {
        verifySlotBits();
    }
}

namespace
{
// A prop's state from its body into its entity (awake, or just fallen asleep).
// A solid prop's Quake box (SOLID_BBOX: what shots, players and monsters meet) round its drawn box as it is turned now,
// so a tipped explosive box is hit and walked into where it lies.
void solidBox(edict_t* ent, const Slot& s)
{
    const glm::mat3 axes = held::axesFromAngles(ent->v.angles, s.brush);
    glm::vec3       lo{1e9f}, hi{-1e9f};
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 corner{(i & 1) ? s.maxs.x : s.mins.x, (i & 2) ? s.maxs.y : s.mins.y, (i & 4) ? s.maxs.z : s.mins.z};
        const glm::vec3 p = axes * corner;
        lo                = glm::min(lo, p);
        hi                = glm::max(hi, p);
    }
    store(lo, ent->v.mins);
    store(hi, ent->v.maxs);
    store(hi - lo, ent->v.size);
}
} // namespace

void writeProp(edict_t* ent, Slot& s)
{
    const FieldOffsets& f = fields();
    // Fallen out of the world (made inside a wall, where the mesh has no inside to push it out of, and keepInWorld
    // could not put it back): it stops there, asleep, instead of falling for ever.
    if (b3Body_IsAwake(s.body) && b3Body_GetPosition(s.body).z * world->m2u < world->map->mins[2] - 1024.f)
    {
        b3Body_SetLinearVelocity(s.body, b3Vec3_zero);
        b3Body_SetAngularVelocity(s.body, b3Vec3_zero);
        b3Body_SetAwake(s.body, false);
        Con_DPrintf("box3d: %d %s fell out of the world, stopped\n", NUM_FOR_EDICT(ent), PR_GetString(ent->v.classname));
    }
    bool asleep = !b3Body_IsAwake(s.body);
    // Just come to rest: not in a floor (a safety net; Box3D's contacts keep a landing body out of it).
    if (asleep && !s.asleep && liftOutOfFloor(ent, s, "come to rest") > 0.f)
    {
        // (lifted off what held it up: it falls again, a few times at most -- not for ever where it sinks back in)
        constexpr int liftsMost = 3;
        if (s.lifts < liftsMost && !supportedBelow(NUM_FOR_EDICT(ent), s.body))
        {
            s.lifts++;
            b3Body_SetAwake(s.body, true);
        }
        asleep = !b3Body_IsAwake(s.body);
    }
    s.untried                     = s.untried && asleep;
    const b3WorldTransform xf     = b3Body_GetTransform(s.body);
    const glm::vec3        origin = world->toU(xf.p);
    glm::vec3              velocity{0.f}, spin{0.f};
    if (!asleep)
    {
        velocity = world->toU(b3Body_GetLinearVelocity(s.body));
        spin     = glmv(b3Body_GetAngularVelocity(s.body));
    }
    const glm::vec3 was = vec(ent->v.origin);
    store(origin, ent->v.origin);
    held::anglesFromAxes(glm::mat3_cast(fromB3(xf.q)), ent->v.angles, s.brush);
    if (static_cast<int>(ent->v.solid) == SOLID_BBOX)
    {
        solidBox(ent, s); // (a solid prop, an explosive box: Quake's box round it as it turned)
    }
    store(velocity, ent->v.velocity);
    VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
    VectorCopy(vec3_origin, ent->v.avelocity);
    setFieldVec(ent, f.vr_spin, spin);
    setFlag(ent, FL_ONGROUND, asleep);
    if (asleep)
    {
        ent->v.groundentity = EDICT_TO_PROG(supportOf(s));
        if (vr_debug_box3d.value)
        {
            edict_t* ground = PROG_TO_EDICT(ent->v.groundentity);
            Con_Printf("box3d: %d %s asleep at %.1f %.1f %.1f on %s\n",
                       NUM_FOR_EDICT(ent),
                       PR_GetString(ent->v.classname),
                       origin.x,
                       origin.y,
                       origin.z,
                       ground == qcvm->edicts ? "the world" : PR_GetString(ground->v.classname));
        }
    }
    s.origin   = origin;
    s.angles   = vec(ent->v.angles);
    s.velocity = velocity;
    s.spin     = spin;
    s.asleep   = asleep;
    if (s.doorBody && s.brush)
    {
        // A door's body turns about its middle, far from its model's origin (the map's): its box from its body as it
        // lies now, so the clients get it where it is seen (the PVS) and findradius finds it there.
        const b3AABB box = b3Body_ComputeAABB(s.body);
        store(world->toU(box.lowerBound) - origin, ent->v.mins);
        store(world->toU(box.upperBound) - origin, ent->v.maxs);
        VectorSubtract(ent->v.maxs, ent->v.mins, ent->v.size);
    }
    SV_LinkEdict(ent, !s.chunk); // (its triggers; an explosion's chunk has none to touch, nor splashes: silent, as before)
    if (!ent->free && origin != was && !s.chunk)
    {
        SV_CheckWaterTransition(ent);
    }
    if (vr_debug_box3d.value >= 2 && !asleep)
    {
        Con_Printf("box3d: %d at %.1f %.1f %.1f, %.0f u/s (%.1f %.1f %.1f), spin %.1f rad/s\n",
                   NUM_FOR_EDICT(ent),
                   origin.x,
                   origin.y,
                   origin.z,
                   glm::length(velocity),
                   velocity.x,
                   velocity.y,
                   velocity.z,
                   glm::length(spin));
    }
}
} // namespace box3d::detail
