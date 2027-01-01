#include "vr_axestick_pose.hpp"
// vr_axestick.cpp -- thrown axes stick: see vr_axestick.hpp and docs/vr-port/archive/ROUND21.md, "Thrown axes stick" and
// "Thrown axes: the blade decides".
//
// The test, once a step for each thrown axe in flight (before Box3D moves it, so the blade meets the surface before the
// body bounces off it): points all over the axe as drawn (its model's vertices, its blades' edges and outlines and faces:
// samplesOf), each knowing what of the axe it is (a blade, how far behind its edge; the handle, the head's middle), are
// swept from where they are to where the axe's motion (its velocity and spin) takes them this step, against the level,
// brush entities and monsters (SV_Move, monsters at their drawn models) and the props (Box3D's ray). Whichever goes in
// first decides: the blade's cutting part (its edge, its corners, and the blade a share of its width behind them,
// vr_axestick_leniency) sticks; anything else bounces, and never sticks after. Then a few sanity checks only: what it
// struck must be something an axe sticks in, the point's speed into it (relative to it) at least vr_axestick_speed,
// not the blade's side first (its way out of the blade's plane within vr_axestick_angle), not glancing (within
// vr_axestick_incidence of straight in). It sticks as it was turned when it struck, pushed the way the point went (in the
// blade's plane) until it is its depth under the surface (vr_axestick_depth at twice the least speed, half at it, never
// more than 60% of the blade), and only if its handle stays out of the wall.
//
// Embedded blades (archive/ROUND23.md, "Embedded blades"): weapons.txt's `embed` says how a weapon sticks: by its edge (the test
// above, the edges' numbers its own keys) or by its point (a sword: its tip, from the Muzzle anchor; what goes in first
// must be within vr_embed_sword_tip of it, going along the blade's line within vr_embed_sword_angle and within
// vr_embed_sword_incidence of straight in; vr_embed_sword_depth_* say how deep). A sword in the level sags under its
// weight on a spring about where it went in (stepSag), stopping at what is below. Bodies lying down (touchable, not solid:
// SV_Move's MOVE_NORMAL passes them) are looked for too (findBodies). An unbroken plate stops either (QC's
// VR_AxeStick_Plate). vr_embed 0: the two axes alone, as before.
//
// Where it is kept: the axe's pose in the frame of what it is in (its origin and angles: a door's, a prop's as drawn,
// a monster's yaw; the world's; or the monster model's triangle it went into, as drawn now: vr_hitmodel.cpp's
// anchorFrame), in QC fields, so that a saved game keeps it. Each server frame puts it back there.

#include "vr_api_progs.h"
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "pr_comp.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "server.h"
#include "console.h"
#include "modelgen.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "vr_engine_server.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_axestick.hpp"
#include "vr_attach.hpp"
#include "vr_blade.hpp"
#include "vr_avatar.hpp"

#include "vr_box3d.hpp"
#include "vr_lines.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_embed.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_embed.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "tunables/vr_tunables_shootlights.hpp"
#include "vr_held.hpp"
#include "vr_heldpose.hpp"
#include "vr_hitmodel.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_edictindex.hpp"
#include "vr_progs.hpp"
#include "vr_playerhit.hpp"
#include "vr_server.hpp"
#include "vr_ragdoll_server.hpp"
#include "vr_shootlights.hpp"
#include "vr_protocol.hpp"
#include "vr_grip_mode.hpp"
#include "vr_units.hpp"
#include "vr_grip_geometry.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_geom.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"

#include <stdarg.h>

using namespace qvr;
using namespace qvr::progs;

namespace
{

// A blade's edge, in its model's own space (an alias model's vertices as scale * v + scale_origin): its ends, and the
// way the blade faces (out of the edge, square to it, in the blade's plane).
struct Edge
{
    glm::vec3 a, b, out;
};

// How a weapon sticks (weapons.txt's `embed`; QC AXESTICK_POINT, AXESTICK_EDGE).
constexpr int howNone  = 0;
constexpr int howPoint = 1;
constexpr int howEdge  = 2;

// A weapon's blade, in its model's own space (shapeOf: from its weapons.txt keys).
struct Blade
{
    int                how{howNone};
    za::Array<Edge, 2> edges{};
    glm::vec3 head{0.f};   // an edge's: the head's middle on the handle's axis (the blade's width: from it to the edge)
    glm::vec3 handle{0.f}; // the handle's far end
    glm::vec3 tip{0.f};    // a point's: its tip (the Muzzle anchor and offset),
    glm::vec3 hand{0.f};   // where the hand holds it (the line to its tip: the blade's axis),
    glm::vec3 from{0.f};   // and where the blade proper starts on that line (BladeFrom)
    bool pole{false}; // a pole weapon's (twohand::poleWeapon: the spear): thrown, it flies point first (stickByPoint)
};

// The kinds of thing it is in (.vr_stick_kind).
enum AxestickKind : int
{
    Out        = -1, // it came out: it never sticks again
    None       = 0,
    Level      = 1, // the world or a brush entity (a door, a lift): its origin and angles
    Prop       = 2, // a Box3D prop: its origin and angles as drawn
    Model      = 3, // a monster's model: the triangle it went into
    MonsterBox = 4, // a monster without a model to go by (no Quake .mdl): its origin and yaw
};

using geom::vec;

using geom::store;

// .vr_stick_kind set in C: the edict index told (serverFrame steps through the edicts with it not 0, questopt5-17).
void setStickKind(edict_t* ent, float kind)
{
    setFieldFloat(ent, fields().vr_stick_kind, kind);
    edictindex::fieldStored(ent, fields().vr_stick_kind);
}

[[nodiscard]] qmodel_t* modelOf(edict_t* ent)
{
    const int index = static_cast<int>(ent->v.modelindex);
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}

[[nodiscard]] bool isProp(edict_t* ent)
{
    const int rigid    = fields().vr_rigid;
    const int movetype = static_cast<int>(ent->v.movetype);
    return rigid >= 0 && fieldFloat(ent, rigid) != 0.f && (movetype == MOVETYPE_TOSS || movetype == MOVETYPE_BOUNCE);
}

[[nodiscard]] glm::mat3 rotation(const glm::vec3& spin, float t)
{
    const float angle = glm::length(spin) * t;
    if (angle < 1e-6f)
    {
        return glm::mat3{1.f};
    }
    return glm::mat3_cast(glm::angleAxis(angle, spin / glm::length(spin)));
}

[[nodiscard]] float degrees(const glm::vec3& a, const glm::vec3& b)
{
    return glm::degrees(za::acos(za::clamp(glm::dot(a, b), -1.f, 1.f)));
}

// The frame of what an axe is in (`kind`, `anchor` for a model's triangle): where its origin is and its axes, now.
bool frameOf(edict_t* host, int kind, const glm::vec3& anchor, glm::vec3& point, glm::mat3& axes)
{
    if (host == qcvm->edicts)
    {
        point = glm::vec3{0.f};
        axes  = glm::mat3{1.f};
        return true;
    }
    if (host->free)
    {
        return false;
    }
    point = vec(host->v.origin);
    switch (kind)
    {
        case Level:
            axes = held::axesFromAngles(host->v.angles, true);
            return true;
        case Prop:
        {
            const qmodel_t* model = modelOf(host);
            axes                  = held::axesFromAngles(host->v.angles, model && model->type == mod_brush);
            return true;
        }
        case Model:
            // (vr_embed: it stays in a body dying, not solid for now.) Its bone's frame when it was stuck in a model with a
            // rig (anchor -(v0 + 1), v1, v2: the stick), else the triangle's (tri, u, v; a saved game's before too).
            if (anchor.x < 0.f)
            {
                const int verts[3]{static_cast<int>(-anchor.x) - 1, static_cast<int>(anchor.y), static_cast<int>(anchor.z)};
                return hitmodel::vertsFrame(host, verts, point, axes, vr_embed.value != 0.f);
            }
            return hitmodel::anchorFrame(host, static_cast<int>(anchor.x), anchor.y, anchor.z, point, axes, vr_embed.value != 0.f);
        case MonsterBox:
        {
            const float yaw[3]{0.f, host->v.angles[1], 0.f};
            axes = held::axesFromAngles(yaw, false);
            return true;
        }
        default:
            return false;
    }
}

// The blade's edge `e` of `ent` as drawn, in its axes from its origin: its ends, middle and facing.
struct DrawnEdge
{
    glm::vec3 a, b, mid, out;
    float     width; // from the head's middle to the edge, along the facing
};

[[nodiscard]] DrawnEdge drawnEdge(edict_t* ent, const Blade& blade, int e)
{
    const Edge& edge = blade.edges[static_cast<za::SizeT>(e)];
    DrawnEdge   d{};
    d.a                  = held::drawnModelPoint(ent, edge.a);
    d.b                  = held::drawnModelPoint(ent, edge.b);
    d.mid                = (d.a + d.b) * 0.5f;
    const glm::vec3 head = held::drawnModelPoint(ent, blade.head);
    const glm::vec3 out  = held::drawnModelPoint(ent, blade.head + edge.out) - head;
    d.out                = glm::length(out) > 1e-6f ? glm::normalize(out) : glm::vec3{1.f, 0.f, 0.f};
    d.width              = za::max(0.f, glm::dot(d.mid - head, d.out));
    return d;
}

// The points of the axe the test sweeps, in its model's own space (an alias model's first pose: scale * v +
// scale_origin), and what of the axe each is: each blade's edge at sevenths of its length (both its corners among
// them), every vertex (one within 1.5 units of a point already taken left out: the handle's rings, the head's), and the
// sides of the triangles that reach into a blade every 3 units (the blade's outline, its top and bottom edges in from
// the corners, and its faces). About 75 for the axe.
struct Sample
{
    glm::vec3 p{0.f};
    int       bit{-1};    // the blade (its edge in Blade::edges) it is on; -1: the handle, the head's middle
    float     back{1.f};  // how far behind that edge, a share of the blade's width (0: on the edge)
    float     along{0.f}; // where along the edge (0 and 1: its corners)
};

// Each model's blade and its samples, as they were made (models' slots: a game dir change, a model reload).
struct Shape
{
    const qmodel_t* model{nullptr};
    int             attach{0}; // the weapon's attachment (vr_attach.hpp): a bayonet makes a gun a point
    float           open{0.f}; // its parts' pose (held::propOpen): the open super shotgun's bayonet on its barrels
    Blade           blade;
    za::SizeT       firstSample{0}, sampleCount{0};
    bool            sampled{false};
};
struct StickCache
{
    za::Vector<Sample> samples;
    za::Vector<Shape>  shapes;
    // What they were made under: weapons::settingsGeneration(), cvar_changes (the attachments' offsets, the scales).
    unsigned weapons{0}, cvars{0};
};
mem::Cache<StickCache> cache{"axe stick", mem::GameDirChange | mem::ModelSlots | mem::ModelReload};

// The test's buffers (Box3D's step: the main thread).
struct StickScratch
{
    za::Vector<glm::vec3> drawn;  // the samples as drawn, in the axe's axes from its origin (beforeStep)
    za::Vector<int>       bodies; // the lying bodies near it (findBodies)
};
mem::Scratch<StickScratch> axestickScratch{"axe stick"};

constexpr int       edgePoints    = 7;    // along each edge
constexpr float     vertexSpacing = 1.5f; // units (the model's own)
constexpr float     sideSpacing   = 3.f;
constexpr za::SizeT maxSamples    = 256;

// Which blade the point `p` (the model's own space) is on, how far behind its edge and where along it; none (-1) for
// the handle, the head's middle (more than 90% of the way back from the edge to the handle's axis), past a corner.
[[nodiscard]] Sample classify(const Blade& blade, const glm::vec3& p)
{
    Sample s;
    s.p = p;
    if (blade.how == howPoint)
    {
        // How far behind its tip, a share of the way from the hand to it (the front half: vr_embed_sword_tip takes less).
        const glm::vec3 line = blade.tip - blade.hand;
        const float     back = glm::dot(blade.tip - p, line) / za::max(1e-6f, glm::dot(line, line));
        if (back >= -0.1f && back <= 0.5f)
        {
            s.bit   = 0;
            s.back  = za::max(0.f, back);
            s.along = 0.5f;
        }
        return s;
    }
    for (int e = 0; e < 2; e++)
    {
        const Edge&     edge  = blade.edges[static_cast<za::SizeT>(e)];
        const float     width = za::max(1e-3f, glm::dot(edge.a - blade.head, edge.out));
        const glm::vec3 run   = edge.b - edge.a;
        const float     along = glm::dot(p - edge.a, run) / za::max(1e-6f, glm::dot(run, run));
        const float     back  = glm::dot(edge.a - p, edge.out) / width;
        if (along >= -0.15f && along <= 1.15f && back >= -0.1f && back <= 0.9f && (s.bit < 0 || back < s.back))
        {
            s.bit   = e;
            s.back  = za::max(0.f, back);
            s.along = along;
        }
    }
    return s;
}

// A point's blade, from the weapon's Muzzle anchor and offset (modelgrip::weaponLocalGeometry: as drawn from its
// origin, where a hand holds it; turned back into its model's own space, as the drawn transform is a scale and a move).
[[nodiscard]] Blade pointBlade(edict_t* ent, qmodel_t* model, int slot)
{
    Blade     b;
    glm::vec3 muzzle{0.f}, butt{0.f}, second{0.f};
    int       secondType = 0;
    if (!modelgrip::weaponLocalGeometry(model, muzzle, butt, second, secondType) || glm::length(muzzle) < 1.f)
    {
        return b;
    }
    const glm::vec3 zero  = held::drawnModelPoint(ent, glm::vec3{0.f});
    const glm::vec3 scale = held::drawnModelPoint(ent, glm::vec3{1.f}) - zero;
    if (za::abs(scale.x) < 1e-4f || za::abs(scale.y) < 1e-4f || za::abs(scale.z) < 1e-4f)
    {
        return b;
    }
    const auto own = [&](const glm::vec3& drawn) { return (drawn - zero) / scale; };
    // The drawn Blade Start: its own bl_from, else its kind's (a point's weapon is a sword's kind:
    // blade::swordKindFrom, QC VR_BLADE_FROM_SWORD; before bladeone a guessed 0.25).
    const float from = weapons::value(slot, weapons::Key::BladeFrom);
    b.how            = howPoint;
    b.tip            = own(muzzle);
    b.hand           = own(glm::vec3{0.f});
    b.handle         = own(butt);
    b.from           = glm::mix(b.hand, b.tip, from > 0.f ? za::min(from, 0.9f) : blade::swordKindFrom);
    b.pole           = twohand::poleWeapon(slot);
    return b;
}

// A pointed blade's length for its stab's depth shares (its tip to its Blade Start, `drawn`): Dwell's Crystal Lance
// (lance3; his note vrtesthall_2026-11-23_23-00-45: a very shallow stab by the pointed bits at the top of its head)
// counts only vr_dw_lance_embed_length units of it, so it goes in a sword's share of those (held or thrown). A gun's
// bayonet (attachBlade: its base to its tip, about 5 units) counts times vr_embed_bayonet_depth (bayonet2, his VR note
// 2026-11-27: "a bit too shallow"; 1.25: 37-100% of it in by speed, a sword's 30-80%).
[[nodiscard]] float pointLength(edict_t* ent, float drawn)
{
    int kind = attach::kindOfRef(ent, progs::fields().weaponinst);
    if (kind == attach::None) // (sysauditB2: a loose attachment, no weapon slot: the same blade as on a gun, the same share)
    {
        const qmodel_t* const loose = modelOf(ent);
        kind = loose && weapons::slotForModel(loose) < 0 ? attach::kindOfModel(loose) : attach::None;
    }
    if (kind == attach::Bayonet)
    {
        return drawn * za::max(0.1f, vr_embed_bayonet_depth.value);
    }
    if (kind == attach::Dagger) // (daggerattach: its blade about 7 units, base to tip)
    {
        return drawn * za::max(0.1f, vr_embed_attdagger_depth.value);
    }
    const qmodel_t* m = modelOf(ent);
    return m && ZA_STRSTR(m->name, "dw_lance") ? za::min(drawn, za::max(0.5f, vr_dw_lance_embed_length.value)) : drawn;
}

// The blade of the model `ent` is drawn with, as its weapons.txt keys say.
// wpnany (his VR note vrtesthall_2026-12-03_01-24-15: the bayonet "should act like a very basic makeshift dagger"): an
// attachment loose on its own (the bayonet taken off: its own model, no weapon slot) is a point as the dagger is, from
// its kind's numbers (attach::KindInfo): its tip, its blade from its base, held at its socket (its origin, level with
// the blade's root). It flies point first, sticks in the level and in bodies by the one point rule.
[[nodiscard]] Blade looseBlade(qmodel_t* model)
{
    Blade                         b;
    const attach::KindInfo* const info = attach::info(attach::kindOfModel(model));
    if (!info || info->throwPoint <= 0.f || glm::length(info->tip - info->base) < 1e-3f)
    {
        return b;
    }
    b.how    = howPoint;
    b.tip    = info->tip;
    b.from   = info->base;
    b.hand   = glm::vec3{0.f, info->base.y, info->base.z};
    b.handle = b.hand;
    b.pole   = false;
    return b;
}

[[nodiscard]] Blade bladeFromKeys(edict_t* ent, qmodel_t* model)
{
    using weapons::Key;
    Blade     b;
    const int slot = weapons::slotForModel(model);
    if (slot < 0)
    {
        return looseBlade(model);
    }
    const int how = static_cast<int>(weapons::value(slot, Key::Embed));
    if (how == howPoint)
    {
        return pointBlade(ent, model, slot);
    }
    if (how == howEdge)
    {
        b.how      = howEdge;
        b.edges[0] = {weapons::vec(slot, Key::EmbedE1AX, Key::EmbedE1AY, Key::EmbedE1AZ),
                      weapons::vec(slot, Key::EmbedE1BX, Key::EmbedE1BY, Key::EmbedE1BZ),
                      weapons::vec(slot, Key::EmbedE1OX, Key::EmbedE1OY, Key::EmbedE1OZ)};
        b.edges[1] = {weapons::vec(slot, Key::EmbedE2AX, Key::EmbedE2AY, Key::EmbedE2AZ),
                      weapons::vec(slot, Key::EmbedE2BX, Key::EmbedE2BY, Key::EmbedE2BZ),
                      weapons::vec(slot, Key::EmbedE2OX, Key::EmbedE2OY, Key::EmbedE2OZ)};
        b.head     = weapons::vec(slot, Key::EmbedHeadX, Key::EmbedHeadY, Key::EmbedHeadZ);
        b.handle   = weapons::vec(slot, Key::EmbedButtX, Key::EmbedButtY, Key::EmbedButtZ);
    }
    return b;
}

// A weapon with an attachment that strikes (vr_attach.hpp: the bayonet): a point, its tip the attachment's, its blade's
// start the attachment's own, the rest (the hand, the handle) the gun's as a point's (pointBlade); none if it doesn't fit.
[[nodiscard]] Blade attachBlade(edict_t* ent, qmodel_t* model, int kind)
{
    const int                     slot = weapons::slotForModel(model);
    const attach::Mount           m    = attach::mount(slot, kind);
    const attach::KindInfo* const info = attach::info(kind);
    if (!m.fits || !info || glm::length(info->tip) < 1e-3f)
    {
        return bladeFromKeys(ent, model);
    }
    Blade b = pointBlade(ent, model, slot);
    if (b.how != howPoint)
    {
        return bladeFromKeys(ent, model);
    }
    // (propguns: on the part that carries the mount as it is posed: the open super shotgun's barrels)
    const float open = held::propOpen(ent);
    b.tip            = held::posedMountPoint(model, open, attach::onGun(m, info->tip));
    b.from           = held::posedMountPoint(model, open, attach::onGun(m, info->base));
    b.pole           = false;
    return b;
}

[[nodiscard]] Shape& shapeOf(edict_t* ent, qmodel_t* model)
{
    if (cache.weapons != weapons::settingsGeneration() || cache.cvars != cvar_changes)
    {
        cache.shapes.clear();
        cache.samples.clear();
        cache.weapons = weapons::settingsGeneration();
        cache.cvars   = cvar_changes;
    }
    const int   kind = attach::kindOfRef(ent, progs::fields().weaponinst);
    const float open = kind != attach::None ? held::propOpen(ent) : 0.f; // (propguns: its bayonet's point posed)
    for (Shape& s : cache.shapes)
    {
        if (s.model == model && s.attach == kind && s.open == open)
        {
            return s;
        }
    }
    Shape made;
    made.model  = model;
    made.attach = kind;
    made.open   = open;
    made.blade  = kind != attach::None ? attachBlade(ent, model, kind) : bladeFromKeys(ent, model);
    cache.shapes.pushBack(made);
    return cache.shapes.back();
}

// How `ent` sticks (null: it doesn't). vr_embed 0: the axe and the Shadow Axe alone, as before it.
[[nodiscard]] const Blade* bladeOf(edict_t* ent)
{
    qmodel_t* model = modelOf(ent);
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    if (!vr_embed.value)
    {
        const auto& info = modelmeta::get(model);
        if (!info.is(modelmeta::Id::VAxe) && !info.is(modelmeta::Id::AdVrAxe))
        {
            return nullptr;
        }
    }
    const Blade& blade = shapeOf(ent, model).blade;
    return blade.how != howNone ? &blade : nullptr;
}

// A view of a model's samples.
struct SampleRange
{
    const Sample*           first{nullptr};
    za::SizeT               count{0};
    [[nodiscard]] za::SizeT size() const
    {
        return count;
    }
    [[nodiscard]] const Sample& operator[](za::SizeT i) const
    {
        return first[i];
    }
    [[nodiscard]] const Sample* begin() const
    {
        return first;
    }
    [[nodiscard]] const Sample* end() const
    {
        return first + count;
    }
};

[[nodiscard]] SampleRange samplesOf(edict_t* ent, const Blade& blade)
{
    qmodel_t*           model = modelOf(ent);
    Shape&              shape = shapeOf(ent, model);
    za::Vector<Sample>& out   = cache.samples;
    if (shape.sampled)
    {
        return {out.data() + shape.firstSample, shape.sampleCount};
    }
    shape.sampled               = true;
    shape.firstSample           = out.size();
    const za::SizeT firstOfThis = out.size();
    const auto      done        = [&]
    {
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: a [&] capture/reference seen as unset
        shape.sampleCount = out.size() - firstOfThis;
        return SampleRange{out.data() + firstOfThis, shape.sampleCount};
    };
    const auto add = [&](const glm::vec3& p, float spacing)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: a [&] capture/reference seen as unset
        if (out.size() - firstOfThis >= maxSamples)
        {
            return;
        }
        for (za::SizeT i = firstOfThis; i < out.size(); i++)
        {
            if (glm::distance(out[i].p, p) < spacing)
            {
                return;
            }
        }
        out.pushBack(classify(blade, p));
    };
    if (blade.how == howPoint)
    {
        add(blade.tip, 0.5f);
    }
    else
    {
        for (const Edge& e : blade.edges)
        {
            for (int i = 0; i < edgePoints; i++)
            {
                add(glm::mix(e.a, e.b, static_cast<float>(i) / static_cast<float>(edgePoints - 1)), 0.5f);
            }
        }
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0)
    {
        return done(); // (its edges alone)
    }
    const auto* base = reinterpret_cast<const byte*>(hdr);
    const auto* verts = reinterpret_cast<const trivertx_t*>(base + hdr->vertexes) + hdr->frames[0].firstpose * hdr->numverts;
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    const auto  vertex  = [&](int i)
    {
        const trivertx_t& v = verts[mesh[indexes[i]].vertindex];
        return glm::vec3{hdr->scale[0] * v.v[0] + hdr->scale_origin[0],
                         hdr->scale[1] * v.v[1] + hdr->scale_origin[1],
                         hdr->scale[2] * v.v[2] + hdr->scale_origin[2]};
    };
    for (int i = 0; i < hdr->numindexes; i++)
    {
        add(vertex(i), vertexSpacing);
    }
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        for (int k = 0; k < 3; k++)
        {
            const glm::vec3 a = vertex(i + k), b = vertex(i + (k + 1) % 3);
            if (classify(blade, a).bit < 0 && classify(blade, b).bit < 0)
            {
                continue;
            }
            const int n = static_cast<int>(glm::distance(a, b) / sideSpacing);
            for (int j = 1; j <= n; j++)
            {
                add(glm::mix(a, b, static_cast<float>(j) / static_cast<float>(n + 1)), vertexSpacing);
            }
        }
    }
    return done();
}

// What the sample `s` of the axe is (the debug's lines).
[[nodiscard]] const char* partName(edict_t* ent, const Blade& blade, const Sample& s)
{
    if (blade.how == howPoint)
    {
        if (s.bit >= 0)
        {
            return s.back * 100.f <= vr_embed_sword_tip.value ? "the tip" : "the blade";
        }
        const glm::vec3 line = blade.tip - blade.hand;
        return glm::dot(s.p - blade.from, line) >= 0.f ? "the blade" : "the hilt";
    }
    if (s.bit >= 0)
    {
        return s.back > 0.1f                        ? "the blade behind its edge"
               : (s.along < 0.1f || s.along > 0.9f) ? "a corner"
                                                    : "an edge";
    }
    const glm::vec3 head   = held::drawnModelPoint(ent, blade.head);
    const glm::vec3 handle = held::drawnModelPoint(ent, blade.handle);
    const glm::vec3 axis   = glm::normalize(head - handle);
    const float     along  = glm::dot(held::drawnModelPoint(ent, s.p) - handle, axis);
    return along > glm::length(head - handle) - 3.f ? "the head" : along < 2.f ? "the handle's end" : "the handle";
}

struct Strike
{
    float       fraction{1e9f}; // of the step (negative: behind where the point was, sweepBack; more than 1: past it)
    float       len{0.f};       // the point's move this step (units)
    edict_t*    host{nullptr};
    int         kind{None};
    int         sample{0};    // which (samplesOf)
    glm::vec3   local{0.f};   // the point that struck (the axe's axes, from its origin)
    glm::vec3   point{0.f};   // where on the surface
    glm::vec3   normal{0.f};  // the surface's, out of it
    glm::vec3   anchor{0.f};  // Model: the triangle and where on it
    const char* why{nullptr}; // (not something an axe sticks in)
};

constexpr float sweepBack = 3.f;  // units each point's sweep starts behind it
constexpr float lookAhead = 16.f; // units past this step's move a monster is looked for
// vr_axestick_leniency's, at 1 (times it): units past this step's move the axe is looked for (the level, props); units
// the blade's cutting part may come after what goes in first (its corner a hair behind the head's top); the share of
// the blade's width behind its edge that cuts (and bandBase at 0: the edge and its corners); degrees more glancing;
// degrees the axe may be turned about its edge to keep its handle out of the wall.
constexpr float aheadUnits        = 4.f;
constexpr float tieUnits          = 1.f;
constexpr float bandBase          = 0.1f;
constexpr float bandLeniency      = 0.35f;
constexpr float incidenceLeniency = 10.f;
constexpr float stillGlance       = 20.f; // degrees less glancing an axe that hardly turns may be (beforeStep)
constexpr float handleLeniency    = 25.f;

// Embedded Blades' panel (vr_debug_embed): the last reasons.
constexpr int    sayMost = 7;
constexpr double sayKeep = 8.0; // s of real time: read in slow motion
struct SayLine
{
    double when{-1.0};
    char   text[150]{};
};
SayLine sayLines[sayMost];
int     sayNext = 0;

void report(edict_t* ent, const char* fmt, ...)
{
    if (!vr_debug_axestick.value)
    {
        return;
    }
    char    text[512];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    Con_Printf("axestick: %d %s\n", NUM_FOR_EDICT(ent), text);
}

// report(), and on the panel. (Forward: the namespace's.)
void reason(edict_t* ent, const char* fmt, ...)
{
    if (!vr_debug_axestick.value && !vr_debug_embed.value)
    {
        return;
    }
    char    text[512];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    report(ent, "%s", text);
    if (vr_debug_embed.value)
    {
        SayLine& l = sayLines[sayNext];
        q_strlcpy(l.text, text, sizeof(l.text));
        l.when  = realtime;
        sayNext = (sayNext + 1) % sayMost;
    }
}

// What the axe's sample `sample` (`local`, going from `from` to `to` this step) strikes first. `from` is `back` units
// behind the point, `to` `step` units past it (this step's move) and more (the look ahead). `monsters`: only a monster
// counts (the look ahead).
[[nodiscard]] Strike sweep(
    edict_t*         ent,
    int              sample,
    const glm::vec3& local,
    const glm::vec3& from,
    const glm::vec3& to,
    float            back,
    float            step,
    bool             monsters)
{
    Strike best;
    // (Fractions of the step: 0 where the point is, negative behind it, more than 1 past this step.)
    const float total     = glm::length(to - from);
    const auto  stepShare = [=](float fraction) { return (fraction * total - back) / za::max(1e-3f, step); };
    vec3_t      start, end, zero{0.f, 0.f, 0.f};
    store(from, start);
    store(to, end);
    const int     precise = MOVE_HITMODEL | (static_cast<int>(hitmodel::Class::Thrown) << MOVE_HITMODEL_CLASS_SHIFT);
    const trace_t tr      = SV_Move(start, zero, zero, end, MOVE_NORMAL | precise, ent);
    if (vr_debug_axestick.value >= 3 && tr.fraction < 1.f)
    {
        report(ent,
               "  sample %d %.1f %.1f %.1f -> %.1f %.1f %.1f: %.2f (%.2f of the step)%s %s",
               sample,
               from.x,
               from.y,
               from.z,
               to.x,
               to.y,
               to.z,
               tr.fraction,
               stepShare(tr.fraction),
               tr.startsolid ? " (starts in)" : "",
               tr.ent ? PR_GetString(tr.ent->v.classname) : "");
    }
    if (!tr.startsolid && !tr.allsolid && tr.fraction < 1.f && tr.ent && !isProp(tr.ent) &&
        (!monsters || (static_cast<int>(tr.ent->v.flags) & FL_MONSTER)))
    {
        Strike& s       = best;
        s.fraction      = stepShare(tr.fraction);
        s.host          = tr.ent;
        s.sample        = sample;
        s.local         = local;
        s.point         = vec(tr.endpos);
        s.normal        = vec(tr.plane.normal);
        edict_t*  h     = tr.ent;
        const int solid = static_cast<int>(h->v.solid);
        if (h == qcvm->edicts || solid == SOLID_BSP)
        {
            s.kind = Level;
            vec3_t beyond;
            store(s.point - s.normal * 2.f, beyond);
            if (SV_PointContents(beyond) == CONTENTS_SKY)
            {
                s.why = "the sky";
            }
        }
        else if (static_cast<int>(h->v.flags) & FL_MONSTER)
        {
            s.kind = MonsterBox;
            hitmodel::Hit hit;
            if (hitmodel::target(h) &&
                hitmodel::segment(h, from, to, hitmodel::tolerance(hitmodel::Class::Thrown), 1.f, hitmodel::Class::Thrown, hit) &&
                hit.tri >= 0)
            {
                s.kind   = Model;
                s.point  = hit.surface; // (the model itself, not its grown surface)
                s.normal = hit.normal;
                s.anchor = glm::vec3{static_cast<float>(hit.tri), hit.u, hit.v};
            }
        }
        else
        {
            s.why = (static_cast<int>(h->v.flags) & FL_CLIENT) ? "a player" : "not something axes stick in";
        }
    }

    // A body lying down (touchable, not solid: SV_Move passed it).
    for (const int num : axestickScratch.bodies)
    {
        edict_t*      h = EDICT_NUM(num);
        hitmodel::Hit hit;
        if (hitmodel::segment(h, from, to, hitmodel::tolerance(hitmodel::Class::Thrown), 1.f, hitmodel::Class::Thrown, hit) &&
            hit.tri >= 0 && stepShare(hit.t) < best.fraction)
        {
            best          = Strike{};
            best.fraction = stepShare(hit.t);
            best.host     = h;
            best.kind     = Model;
            best.sample   = sample;
            best.local    = local;
            best.point    = hit.surface;
            best.normal   = hit.normal;
            best.anchor   = glm::vec3{static_cast<float>(hit.tri), hit.u, hit.v};
        }
    }

    box3d::PropHit ph;
    if (!monsters && box3d::castProps(from, to, NUM_FOR_EDICT(ent), ph) && stepShare(ph.fraction) < best.fraction)
    {
        best          = Strike{};
        best.fraction = stepShare(ph.fraction);
        best.host     = EDICT_NUM(ph.num);
        best.kind     = Prop;
        best.sample   = sample;
        best.local    = local;
        best.point    = ph.point;
        best.normal   = ph.normal;
        // An explosive box is a metal drum (physsound::materialOf's metal): the blade rings off it, unless
        // vr_axestick_metal.
        const qmodel_t* model = modelOf(best.host);
        if (!vr_axestick_metal.value && model && model->type == mod_brush &&
            (modelmeta::has(model, modelmeta::Trait::ExplosiveBox) ||
             modelmeta::has(model, modelmeta::Trait::ExplosiveCrate)))
        {
            best.why = "metal (vr_axestick_metal 0)";
        }
    }
    return best;
}

// The bodies lying down within `reach` units of the blade's centre `com` and that its sweeps look at (scratch.bodies):
// a corpse, a knocked down monster: touchable, a move passes them.
void findBodies(edict_t* ent, const glm::vec3& com, float reach)
{
    za::Vector<int>& out = axestickScratch.bodies;
    out.clear();
    if (!vr_embed.value)
    {
        return;
    }
    constexpr float limbs = 48.f; // (units a limb lies out of its box)
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        edict_t* const e = EDICT_NUM(num);
        if (e == ent || static_cast<int>(e->v.solid) != SOLID_NOT_BUT_TOUCHABLE)
        {
            continue;
        }
        const glm::vec3 lo = vec(e->v.absmin), hi = vec(e->v.absmax);
        if (glm::distance(com, (lo + hi) * 0.5f) <= reach + glm::distance(lo, hi) * 0.5f + limbs && hitmodel::target(e))
        {
            out.pushBack(num);
        }
    }
}

// Whether anything (the level, a door, a monster's box, a prop) is within `size` units of the axe's centre `com` along
// its move this step and `reach` units further: the sweeps' broad phase (most steps of a flight meet nothing).
[[nodiscard]] bool anythingNear(edict_t* ent, const glm::vec3& com, const glm::vec3& move, float size, float reach)
{
    const float     len = glm::length(move);
    const glm::vec3 to  = len > 1e-3f ? com + move * ((len + reach) / len) : com;
    vec3_t          start, end, mins, maxs;
    store(com, start);
    store(to, end);
    store(glm::vec3{-size}, mins);
    store(glm::vec3{size}, maxs);
    const trace_t tr = SV_Move(start, mins, maxs, end, MOVE_NORMAL, ent);
    if (tr.startsolid || tr.allsolid || tr.fraction < 1.f)
    {
        return true;
    }
    const int      self = NUM_FOR_EDICT(ent);
    box3d::RopeHit hit;
    return box3d::ropeOverlaps(com, size, self, 0) || box3d::ropeCast(com, to, size, self, 0, hit);
}

// Which part of the axe the world point `p` is on (its debug: what Box3D's body touched).
[[nodiscard]] const char* partOf(edict_t* ent, const Blade& blade, const glm::vec3& p)
{
    const glm::vec3   local   = glm::transpose(held::axesFromAngles(ent->v.angles, false)) * (p - vec(ent->v.origin));
    const SampleRange samples = samplesOf(ent, blade);
    const Sample*     nearest = nullptr;
    float             best    = 1e9f;
    for (const Sample& s : samples)
    {
        const float d = glm::distance(held::drawnModelPoint(ent, s.p), local);
        if (d < best)
        {
            best    = d;
            nearest = &s;
        }
    }
    return nearest ? partName(ent, blade, *nearest) : "?";
}

void callStuck(func_t fn, edict_t* ent, edict_t* host, int kind, float speed)
{
    // shootlights6: a blade in a lamp breaks it as a thrown thing's hard hit does (its own contact ends here, stuck:
    // vr_box3d_step.cpp's noteLampHits never sees it)
    if (kind == Level)
    {
        shootlights::strike(fieldVec(ent, fields().vr_stick_at),
                            fieldVec(ent, fields().vr_stick_dir),
                            speed / units::metresToUnits() * static_cast<float>(vr_shootlights_prop.value),
                            host,
                            2.f);
    }
    const int oldSelf       = pr_global_struct->self;
    const int oldOther      = pr_global_struct->other;
    pr_global_struct->self  = EDICT_TO_PROG(ent);
    pr_global_struct->other = EDICT_TO_PROG(host);
    pr_global_struct->time  = qcvm->time;
    G_FLOAT(OFS_PARM0)      = static_cast<float>(kind);
    G_FLOAT(OFS_PARM1)      = speed;
    PR_ExecuteProgram(fn);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
}

// The pose `o`, `r` given: the entity's, and for QC the place it went in at (`at`) and the way into what it is in (`dir`).
void setPose(edict_t* ent, const glm::vec3& o, const glm::mat3& r, const glm::vec3& at, const glm::vec3& dir)
{
    const FieldOffsets& f = fields();
    vec3_t              angles;
    held::anglesFromAxes(r, angles, false);
    const bool moved = glm::distance(o, vec(ent->v.origin)) > 1e-3f || glm::distance(vec(angles), vec(ent->v.angles)) > 1e-3f;
    store(o, ent->v.origin);
    store(vec(angles), ent->v.angles);
    setFieldVec(ent, f.vr_stick_at, at);
    setFieldVec(ent, f.vr_stick_dir, dir);
    if (vr_debug_axestick.value >= 3)
    {
        const glm::vec3 d = fieldVec(ent, f.vr_stick_dir);
        report(ent, "placed at %.1f %.1f %.1f, facing %.2f %.2f %.2f (field %d)", o.x, o.y, o.z, d.x, d.y, d.z, f.vr_stick_dir);
    }
    if (moved)
    {
        SV_LinkEdict(ent, false);
    }
}

// A sword's way along its line (the model's own turned by its axes: from the hand to the tip), as drawn, and where it
// went in (from its origin): `.vr_stick_depth` back from its tip.
struct PointLine
{
    glm::vec3 tip{0.f}, entry{0.f}, butt{0.f}, along{1.f, 0.f, 0.f};
};
[[nodiscard]] PointLine pointLine(edict_t* ent, const Blade& blade)
{
    PointLine l;
    l.tip                = held::drawnModelPoint(ent, blade.tip);
    l.butt               = held::drawnModelPoint(ent, blade.handle);
    const glm::vec3 line = l.tip - held::drawnModelPoint(ent, blade.hand);
    l.along              = glm::length(line) > 1e-3f ? glm::normalize(line) : l.along;
    // (Slid: its tip further in, or back, where it went in the same place.)
    l.entry = l.tip - l.along * (fieldFloatOr(ent, fields().vr_stick_depth, 0.f) +
                                 fieldFloatOr(ent, fields().vr_stick_slide, 0.f));
    return l;
}

// The turn a sag of `degrees` makes of a blade going `in` (its tip's way): about where it went in, its hilt towards the
// floor. None for a blade upright (nothing to pull it over).
[[nodiscard]] glm::mat3 sagTurn(const glm::vec3& in, float deg)
{
    const glm::vec3 side  = glm::cross(-in, glm::vec3{0.f, 0.f, -1.f});
    const float     lever = glm::length(side);
    return lever > 0.05f ? glm::mat3_cast(glm::angleAxis(glm::radians(deg), side / lever)) : glm::mat3{1.f};
}

// A sword in the level: its sag's spring this frame (`origin`, `axes`: as it stuck, in the world). Gravity pulls it as a
// rod hung where it went in (1.5 g / length, by how level it lies), the spring vr_embed_sag_stiffness and
// vr_embed_sag_damping hold it back, at most vr_embed_sag_most; what is under its hilt stops it.
void stepSag(edict_t* ent, const Blade& blade, const glm::vec3& origin, const glm::mat3& axes, float dt)
{
    const FieldOffsets& f    = fields();
    const float         most = za::max(0.f, vr_embed_sag_most.value);
    float               sag  = fieldFloatOr(ent, f.vr_stick_sag, 0.f);
    float               rate = fieldFloatOr(ent, f.vr_stick_sagv, 0.f);
    if (most <= 0.f)
    {
        setFieldFloat(ent, f.vr_stick_sag, 0.f);
        setFieldFloat(ent, f.vr_stick_sagv, 0.f);
        return;
    }
    if (dt <= 0.f)
    {
        return;
    }
    dt                     = za::min(dt, 0.05f);
    const PointLine l      = pointLine(ent, blade);
    const glm::vec3 pivot  = origin + axes * l.entry;
    const glm::vec3 butt   = origin + axes * l.butt;
    const glm::vec3 in     = axes * l.along;
    const float     length = za::max(8.f, glm::distance(pivot, butt));
    const float     lever  = glm::length(glm::cross(in, glm::vec3{0.f, 0.f, 1.f}));
    const float     pull   = glm::degrees(1.5f * sv_gravity.value / length * lever);
    rate += (pull - za::max(1.f, vr_embed_sag_stiffness.value) * sag - za::max(0.f, vr_embed_sag_damping.value) * rate) * dt;
    float next = sag + rate * dt;
    if (next < 0.f || next > most)
    {
        next = za::clamp(next, 0.f, most);
        rate = 0.f;
    }
    if (za::abs(next - sag) > 0.02f)
    {
        // From just out of the wall to its hilt, sagged that far: anything there holds it where it was (it bounces a little).
        const glm::vec3 buttNext = pivot + sagTurn(in, next) * (butt - pivot);
        vec3_t          a, b, zero{0.f, 0.f, 0.f};
        store(pivot + glm::normalize(buttNext - pivot) * 2.f, a);
        store(buttNext, b);
        const trace_t tr = SV_Move(a, zero, zero, b, MOVE_NOMONSTERS, ent);
        if (!tr.startsolid && tr.fraction < 1.f)
        {
            next = sag;
            rate *= -0.3f;
        }
    }
    setFieldFloat(ent, f.vr_stick_sag, next);
    setFieldFloat(ent, f.vr_stick_sagv, rate);
}

// A hand's turn as Quake's view angles say it (AngleVectors): x forward, y left, z up.
[[nodiscard]] glm::mat3 viewTurn(const glm::vec3& a)
{
    vec3_t in{a.x, a.y, a.z}, fw, rt, up;
    AngleVectors(in, fw, rt, up);
    return glm::mat3{vec(fw), -vec(rt), vec(up)};
}

// The turn about `axisDeg`'s way by its length in degrees.
[[nodiscard]] glm::mat3 turnOf(const glm::vec3& axisDeg)
{
    const float deg = glm::length(axisDeg);
    return deg > 1e-4f ? glm::mat3_cast(glm::angleAxis(glm::radians(deg), axisDeg / deg)) : glm::mat3{1.f};
}

// A blade held in a body: how far its holder's hand on its handle has turned since it took hold, at most its leeway
// (vr_embed_lean_sword, vr_embed_lean_axe; his note 2026-11-05: "a little bit of leeway, maybe just a few degrees... on
// any axis"): the world's axis times degrees. Nothing held, nothing.
[[nodiscard]] glm::vec3 leanWanted(edict_t* ent, const Blade& blade)
{
    const FieldOffsets& f      = fields();
    const int           handle = static_cast<int>(fieldFloatOr(ent, f.vr_hold_handle, 0.f));
    if (!vr_embed.value || f.vr_hold_player < 0 || f.vr_hold_rot0 < 0 || f.handrot < 0 || f.offhandrot < 0 ||
        (handle != 1 && handle != 2))
    {
        return glm::vec3{0.f};
    }
    edict_t* holder = PROG_TO_EDICT(fieldInt(ent, f.vr_hold_player));
    if (holder == qcvm->edicts || holder->free)
    {
        return glm::vec3{0.f};
    }
    const float most = za::max(0.f, blade.how == howPoint ? vr_embed_lean_sword.value : vr_embed_lean_axe.value);
    if (most <= 0.f)
    {
        return glm::vec3{0.f};
    }
    const glm::mat3 now = viewTurn(fieldVec(holder, handle == 2 ? f.handrot : f.offhandrot));
    glm::quat       q   = glm::normalize(glm::quat_cast(now * glm::transpose(viewTurn(fieldVec(ent, f.vr_hold_rot0)))));
    if (q.w < 0.f)
    {
        q = -q;
    }
    const float deg = glm::degrees(glm::angle(q));
    return deg > 1e-3f ? glm::axis(q) * za::min(deg, most) : glm::vec3{0.f};
}

// The blade in what it is in: its pose there (the frame's), the blade's edge (or where its point went in) and facing in
// the world. Its holder's leeway (.vr_stick_lean, eased: serverFrame) and a tug's shake (.vr_stick_shake, QC's) turn it
// about where it went in, the hand on its handle with it; .vr_stick_base keeps its angles without them (easeOnBody's).
// (embedfix2) A blade in a body whose part it was anchored to can't say where it is now (the part squashed in this pose:
// a grunt's gun bone gone as it dies, a limb hidden): anchored afresh, where it is, to the part of the body nearest it
// (its bone, else that triangle), so it keeps riding the body (vr_embed_test 47: a flung corpse's blade was left in the
// air, up to 40 units off it, until it fell). False: no part near can say either. `point`, `axes`: the new frame.
bool reanchor(edict_t* ent, edict_t* host, glm::vec3& point, glm::mat3& axes)
{
    const FieldOffsets& f = fields();
    if (!host || host->free || host == qcvm->edicts || f.vr_stick_base < 0)
    {
        return false;
    }
    const glm::vec3 at = vec(ent->v.origin);
    hitmodel::Hit   hit;
    float           dist = 0.f;
    if (!hitmodel::nearestAny(host, at, hit, dist) || hit.tri < 0)
    {
        return false;
    }
    glm::vec3  anchor{static_cast<float>(hit.tri), hit.u, hit.v};
    int        verts[3];
    bool       ok = false;
    glm::vec3  hand{0.f}, tip{0.f};
    const bool pointed = qvr::axestick::pointLine(ent, hand, tip);
    if (hitmodel::boneAnchor(host, hit.tri, verts, pointed ? &tip : nullptr))
    {
        const glm::vec3 bone{-static_cast<float>(verts[0] + 1), static_cast<float>(verts[1]), static_cast<float>(verts[2])};
        ok     = frameOf(host, Model, bone, point, axes);
        anchor = ok ? bone : anchor;
    }
    if (!ok && !frameOf(host, Model, anchor, point, axes))
    {
        return false;
    }
    const glm::vec3 base = fieldVec(ent, f.vr_stick_base); // (the stuck axes as last placed: axestickPlace)
    const float     b[3]{base.x, base.y, base.z};
    const glm::mat3 inv = glm::transpose(axes);
    vec3_t          localAngles;
    held::anglesFromAxes(inv * held::axesFromAngles(b, false), localAngles, true);
    setFieldVec(ent, f.vr_stick_ofs, inv * (at - point));
    setFieldVec(ent, f.vr_stick_ang, vec(localAngles));
    setFieldVec(ent, f.vr_stick_anchor, anchor);
    reason(ent, "its part of the body can't say where it is now: anchored afresh to the part nearest (%g units)", dist);
    return true;
}

void axestickPlace(edict_t* ent, const Blade& blade, const glm::vec3& origin, const glm::mat3& axes)
{
    const FieldOffsets& f = fields();
    glm::vec3           o = origin;
    glm::mat3           r = axes;
    if (f.vr_stick_base >= 0)
    {
        vec3_t base;
        held::anglesFromAxes(axes, base, false);
        setFieldVec(ent, f.vr_stick_base, vec(base));
    }
    glm::mat3 extra = f.vr_stick_lean >= 0 ? turnOf(fieldVec(ent, f.vr_stick_lean)) : glm::mat3{1.f};
    if (const float shake = fieldFloatOr(ent, f.vr_stick_shake, 0.f); shake > 0.f && vr_embed_tug_shake.value > 0.f)
    {
        // (Three sines out of step: a tremble, not a swing. About the blade's own axes.)
        const float     t   = static_cast<float>(qcvm->time) * 6.2831853f;
        const float     amp = vr_embed_tug_shake.value * shake * shake;
        const glm::vec3 local{za::sin(t * 13.f) * 0.5f, za::sin(t * 17.f + 1.3f), za::sin(t * 11.f + 2.1f)};
        extra = turnOf(axes * (local * amp)) * extra;
    }
    const bool  turned = extra != glm::mat3{1.f};
    const float wiggle = fieldFloatOr(ent, f.vr_stick_wiggle, 0.f);
    const float slide  = fieldFloatOr(ent, f.vr_stick_slide, 0.f);
    if (blade.how == howPoint)
    {
        const PointLine l = pointLine(ent, blade);
        o += r * l.along * slide; // (a hand's hold: along its line, QC's)
        const glm::vec3 pivot     = o + r * l.entry;
        const auto      turnAbout = [&](const glm::mat3& turn)
        {
            r = turn * r;
            o = pivot + turn * (o - pivot);
        };
        const float sag = fieldFloatOr(ent, f.vr_stick_sag, 0.f);
        if (sag != 0.f)
        {
            turnAbout(sagTurn(r * l.along, sag));
        }
        if (wiggle != 0.f)
        {
            turnAbout(glm::mat3_cast(glm::angleAxis(glm::radians(wiggle), glm::normalize(r[1]))));
        }
        if (turned)
        {
            turnAbout(extra);
        }
        setPose(ent, o, r, pivot, r * l.along);
        return;
    }
    const DrawnEdge e     = drawnEdge(ent, blade, za::clamp(static_cast<int>(fieldFloat(ent, f.vr_stick_edge)), 0, 1));
    const glm::vec3 wound = o + r * e.mid; // (a hand's hold slides it along its facing, from where it went in)
    o += r * e.out * slide;
    if (wiggle != 0.f)
    {
        // Rocked about the edge's middle, across the blade (the head is thin along its model's y).
        const glm::vec3 pivot = o + r * e.mid;
        const glm::mat3 turn  = glm::mat3_cast(glm::angleAxis(glm::radians(wiggle), glm::normalize(r[1])));
        r                     = turn * r;
        o                     = pivot + turn * (o - pivot);
    }
    if (turned)
    {
        const glm::vec3 pivot = o + r * e.mid;
        r                     = extra * r;
        o                     = pivot + extra * (o - pivot);
    }
    setPose(ent, o, r, wiggle != 0.f || turned ? o + r * e.mid : wound, r * e.out);
}

// Where a blade went in, in its own axes from its origin (not slid: as it stuck; a sword's where its depth says, an edge's middle).
[[nodiscard]] glm::vec3 woundLocal(edict_t* ent, const Blade& blade)
{
    if (blade.how == howPoint)
    {
        const PointLine l = pointLine(ent, blade);
        return l.tip - l.along * fieldFloatOr(ent, fields().vr_stick_depth, 0.f);
    }
    return drawnEdge(ent, blade, za::clamp(static_cast<int>(fieldFloat(ent, fields().vr_stick_edge)), 0, 1)).mid;
}

// A blade in a body's model: where it went in stays on its triangle, its turn follows the triangle's eased (from how it lies now, its
// angles): fast in the torso, the pelvis and the head (vr_embed_torso_follow), slower in an arm or a leg (.vr_stick_loose,
// vr_embed_limb_follow; their animations are fast). 0: rigid. `origin`, `axes`: rigid on it, then as it is.
void easeOnBody(edict_t* ent, const Blade& blade, glm::vec3& origin, glm::mat3& axes, float dt)
{
    const float follow = fieldFloatOr(ent, fields().vr_stick_loose, 0.f) != 0.f
                             ? vr_embed_limb_follow.value
                             : vr_embed_torso_follow.value;
    if (follow <= 0.f || dt <= 0.f)
    {
        return;
    }
    const glm::vec3 local = woundLocal(ent, blade);
    const glm::vec3 wound = origin + axes * local;
    // (From its angles without the hand's leeway or the tug's shake: place's .vr_stick_base.)
    const FieldOffsets& f    = fields();
    const glm::vec3     base = f.vr_stick_base >= 0 ? fieldVec(ent, f.vr_stick_base) : vec(ent->v.angles);
    const float         ba[3]{base.x, base.y, base.z};
    const glm::quat     from = glm::quat_cast(held::axesFromAngles(ba, false));
    const glm::quat     to   = glm::quat_cast(axes);
    axes                     = glm::mat3_cast(glm::slerp(from, to, 1.f - za::exp(-za::min(dt, 0.05f) * follow)));
    origin                   = wound - axes * local;
}

// Whether an unbroken plate of the body `host` stops the blade at `at` going along `dir` (QC's, with its spark). It
// never sticks after.
[[nodiscard]] bool plateStops(edict_t* ent, edict_t* host, const glm::vec3& at, const glm::vec3& dir)
{
    const func_t fn = bindings().AxeStick_Plate;
    if (!fn || !vr_embed.value)
    {
        return false;
    }
    const int oldSelf       = pr_global_struct->self;
    const int oldOther      = pr_global_struct->other;
    pr_global_struct->self  = EDICT_TO_PROG(ent);
    pr_global_struct->other = EDICT_TO_PROG(host);
    pr_global_struct->time  = qcvm->time;
    store(at, G_VECTOR(OFS_PARM0));
    store(dir, G_VECTOR(OFS_PARM1));
    PR_ExecuteProgram(fn);
    const bool stops        = G_FLOAT(OFS_RETURN) != 0.f;
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    if (stops)
    {
        setStickKind(ent, static_cast<float>(Out));
    }
    return stops;
}

constexpr double handleCheckEvery = 0.25; // s between two looks at a free blade's handle in its body (vr_embed_handle_free)
constexpr float leanEase       = 20.f; // 1/s: how fast a held blade's leeway follows the hand (and settles back)
constexpr float handleClear    = 1.5f; // units a handle turned out of the body is left clear of its surface
constexpr float handleTurnStep = 15.f; // degrees it is turned at most at one look
constexpr float handleTurnMost = 45.f; // degrees all told

// A blade in a body's model that no hand holds, its handle (where the hand takes it) in the model as drawn now (a
// flinch, an arm across it; his note 2026-11-05: "sometimes the handle of the axe or the sword gets stuck into the
// enemy geometry"): turned out of it about the wound, as little as it takes, at most handleTurnStep a look and
// handleTurnMost all told, so that a hand can take it. Cheap: one nearest-point look a quarter second per blade
// (`point`, `axes`: its frame; `stuckAt`, `stuckAxes`: its pose there, changed).
void freeHandle(edict_t*         ent,
                const Blade&     blade,
                edict_t*         host,
                const glm::vec3& point,
                const glm::mat3& axes,
                glm::vec3&       stuckAt,
                glm::mat3&       stuckAxes)
{
    const FieldOffsets& f     = fields();
    const float         freed = fieldFloatOr(ent, f.vr_stick_freed, 0.f);
    if (freed >= handleTurnMost)
    {
        return;
    }
    const glm::vec3 pivot = stuckAt + stuckAxes * woundLocal(ent, blade);
    // (Where the hand takes it as drawn: slid along its line, or its edge's facing, as place puts it.)
    const float slide = fieldFloatOr(ent, f.vr_stick_slide, 0.f);
    const glm::vec3
        way = blade.how == howPoint
                  ? pointLine(ent, blade).along
                  : drawnEdge(ent, blade, za::clamp(static_cast<int>(fieldFloat(ent, f.vr_stick_edge)), 0, 1)).out;
    const glm::vec3 grip = stuckAt + stuckAxes * (held::drawnModelPoint(ent, blade.hand) + way * slide);
    hitmodel::Hit   hit;
    float           away = 0.f;
    if (!hitmodel::nearestAny(host, grip, hit, away) || hit.tri < 0)
    {
        return;
    }
    const float     in     = -glm::dot(grip - hit.surface, hit.normal); // (> 0: inside)
    const glm::vec3 lever  = grip - pivot;
    const float     length = glm::length(lever);
    const glm::vec3 across = glm::cross(lever, hit.normal);
    if (in <= 0.f || length < 2.f || glm::length(across) < 1e-3f)
    {
        return;
    }
    const float     deg  = za::min(za::min(handleTurnStep, handleTurnMost - freed),
                                   glm::degrees(za::asin(za::clamp((in + handleClear) / length, 0.f, 1.f))));
    const glm::mat3 turn = glm::mat3_cast(
        glm::angleAxis(glm::radians(deg), glm::normalize(across))); // (the lever towards the normal)
    stuckAxes           = turn * stuckAxes;
    stuckAt             = pivot + turn * (stuckAt - pivot);
    const glm::mat3 inv = glm::transpose(axes);
    vec3_t          localAngles;
    held::anglesFromAxes(inv * stuckAxes, localAngles, true);
    setFieldVec(ent, f.vr_stick_ofs, inv * (stuckAt - point));
    setFieldVec(ent, f.vr_stick_ang, vec(localAngles));
    setFieldFloat(ent, f.vr_stick_freed, freed + deg);
    reason(ent,
           "its handle was %.1f units in %s: turned %.1f deg out about the wound (%.1f all told)",
           in,
           PR_GetString(host->v.classname),
           deg,
           freed + deg);
}

// Stuck: `ent`'s pose in what it is in (`best`'s), for the frames to come. False: no frame there.
[[nodiscard]] bool keepPose(
    edict_t*         ent,
    const Blade&     blade,
    const Strike&    best,
    int              bit,
    const glm::vec3& stuckOrigin,
    const glm::mat3& stuckAxes,
    float            depth,
    const glm::vec3& pointVel,
    bool             pushProp = true)
{
    const FieldOffsets& f = fields();
    glm::vec3           framePoint;
    glm::mat3           frameAxes;
    // (embedfix2) In a model with a rig: anchored to the bone it went into (hitmodel::boneAnchor), not the one
    // triangle. A point's blade: the bone nearest its point, in the body (as drawn, from where it is stuck now).
    glm::vec3       anchor = best.anchor;
    int             boneVerts[3];
    const glm::vec3 tipAt = stuckOrigin + stuckAxes * held::drawnModelPoint(ent, blade.tip);
    if (best.kind == Model &&
        hitmodel::boneAnchor(best.host, static_cast<int>(best.anchor.x), boneVerts, blade.how == howPoint ? &tipAt : nullptr))
    {
        const glm::vec3 boneAnchor{-static_cast<float>(boneVerts[0] + 1),
                                   static_cast<float>(boneVerts[1]),
                                   static_cast<float>(boneVerts[2])};
        if (frameOf(best.host, best.kind, boneAnchor, framePoint, frameAxes))
        {
            anchor = boneAnchor;
        }
    }
    if (anchor == best.anchor && !frameOf(best.host, best.kind, best.anchor, framePoint, frameAxes))
    {
        return false;
    }
    const glm::mat3 inv = glm::transpose(frameAxes); // (orthonormal)
    vec3_t          localAngles;
    held::anglesFromAxes(inv * stuckAxes, localAngles, true);
    setStickKind(ent, static_cast<float>(best.kind));
    fieldInt(ent, f.vr_stick_ent) = EDICT_TO_PROG(best.host);
    setFieldVec(ent, f.vr_stick_ofs, inv * (stuckOrigin - framePoint));
    setFieldVec(ent, f.vr_stick_ang, vec(localAngles));
    setFieldVec(ent, f.vr_stick_anchor, anchor);
    setFieldFloat(ent, f.vr_stick_edge, static_cast<float>(bit));
    setFieldFloat(ent, f.vr_stick_wiggle, 0.f);
    setFieldFloat(ent, f.vr_stick_embed, static_cast<float>(blade.how));
    setFieldFloat(ent, f.vr_stick_depth, depth);
    setFieldFloat(ent, f.vr_stick_sag, 0.f);
    setFieldFloat(ent, f.vr_stick_sagv, 0.f);
    setFieldVec(ent, f.vr_stick_lean, glm::vec3{0.f});
    setFieldFloat(ent, f.vr_stick_freecheck, 0.f);
    setFieldFloat(ent, f.vr_stick_freed, 0.f);
    store(pointVel, ent->v.velocity); // (the throw's, for QC's blow)
    VR_FindRadius_MayMove(ent);       // (findradiusmoving's movers)
    axestickPlace(ent, blade, stuckOrigin, stuckAxes);

    // A prop takes the blow.
    if (best.kind == Prop && pushProp)
    {
        box3d::push(best.host, best.point, pointVel, box3d::propMass(ent));
    }
    return true;
}

// Degrees between the level part of the way `dir` and the level way from `point` to the upright line through the middle
// of the body `host`'s box (0 when it goes straight at that line, or the point is on it).
[[nodiscard]] float bodyGlance(const edict_t* host, const glm::vec3& point, const glm::vec3& dir)
{
    const glm::vec3 mid = (vec(host->v.absmin) + vec(host->v.absmax)) * 0.5f;
    const glm::vec2 in{mid.x - point.x, mid.y - point.y}, go{dir.x, dir.y};
    if (glm::length(in) < 1.f || glm::length(go) < 1e-3f)
    {
        return 0.f;
    }
    return glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(in), glm::normalize(go)), -1.f, 1.f)));
}

// How far a point's cutting part (its tip, its Blade Start) is from the centre `com` as drawn now: its spin times this
// bounds the point's speed from its turn (beforeStep's least-speed gate, the same for a dagger, a sword, a bayonet gun).
[[nodiscard]] float pointReach(edict_t* ent, const Blade& blade, const glm::vec3& com)
{
    const glm::vec3 origin = vec(ent->v.origin);
    const glm::mat3 axes   = held::axesFromAngles(ent->v.angles, false);
    return za::max(glm::distance(origin + axes * held::drawnModelPoint(ent, blade.tip), com),
                   glm::distance(origin + axes * held::drawnModelPoint(ent, blade.from), com));
}

// A pointed blade's point going in, the one rule for every point (a sword, the dagger, the spear, a gun's bayonet:
// attachBlade): its checks and its depth, by the point's own velocity into what it struck (`best`, what went in first),
// never the weapon's length or mass behind it. True if it stuck.
[[nodiscard]] bool stickByPoint(
    edict_t*         ent,
    const Blade&     blade,
    const Strike&    best,
    const glm::vec3& com,
    const glm::vec3& vel,
    const glm::vec3& spin,
    float            dt,
    float            minSpeed,
    func_t           stuckFn)
{
    const float     m2u      = units::metresToUnits();
    edict_t*        host     = best.host;
    const float     stepAt   = za::clamp(best.fraction, 0.f, 1.f); // (of the step; a monster further on: its end)
    const glm::mat3 turnAt   = rotation(spin, dt * stepAt);
    const glm::mat3 axesAt   = turnAt * held::axesFromAngles(ent->v.angles, false);
    const glm::vec3 originAt = com + vel * dt * stepAt + turnAt * (vec(ent->v.origin) - com);
    const glm::vec3 pointAt  = originAt + axesAt * best.local;
    const glm::vec3 hostVel  = host == qcvm->edicts ? glm::vec3{0.f} : vec(host->v.velocity);
    const glm::vec3 pointVel = vel + glm::cross(spin, pointAt - com);
    const glm::vec3 rel      = pointVel - hostVel;
    const float     speed    = glm::length(rel);
    const glm::vec3 tip      = held::drawnModelPoint(ent, blade.tip);
    const glm::vec3 line     = tip - held::drawnModelPoint(ent, blade.hand);
    const glm::vec3 along    = axesAt * glm::normalize(line);
    const glm::vec3 relDir   = speed > 1e-3f ? rel / speed : along;
    const float     sideOn   = degrees(relDir, along);
    const char*     hostName = host == qcvm->edicts ? "the level" : PR_GetString(host->v.classname);
    const bool      inBody   = best.kind == Model || best.kind == MonsterBox;
    // A thrown pole weapon (the spear) flies point first along its flight: in a body its glance is the lesser of the
    // surface's and the body's (its flight against the way to the body's upright middle, level), up to
    // vr_embed_pole_incidence; a moving model's limbs and folds met it far off straight in (spearfix: 1 throw in 3 stuck).
    const bool  poleIn       = blade.pole && inBody;
    const float incidence    = poleIn ? za::min(degrees(relDir, -best.normal), bodyGlance(host, best.point, relDir))
                                      : degrees(relDir, -best.normal);
    const float incidenceMax = poleIn ? vr_embed_pole_incidence.value : vr_embed_sword_incidence.value;

    const char* why = best.why;
    if (!why && speed < minSpeed)
    {
        why = "too slow";
    }
    else if (!why && glm::dot(rel, best.normal) >= 0.f)
    {
        why = "not going into it";
    }
    else if (!why && sideOn > vr_embed_sword_angle.value)
    {
        why = "side on";
    }
    else if (!why && incidence > incidenceMax)
    {
        why = poleIn ? "too glancing (a pole weapon's: vr_embed_pole_incidence)" : "too glancing";
    }

    // How deep, by its speed: a share of the blade, less in the level and props; along its line from where it struck.
    const float bladeLength = pointLength(ent, glm::distance(tip, held::drawnModelPoint(ent, blade.from)));
    const float least = za::max(0.f, vr_embed_sword_depth_min.value), full = za::max(least, vr_embed_sword_depth_max.value);
    const float share = za::clamp((speed - minSpeed) / za::max(1.f, vr_embed_sword_depth_speed.value * m2u - minSpeed),
                                  0.f,
                                  1.f);
    const float depth = glm::mix(least, full, share) * 0.01f * bladeLength *
                        (inBody ? 1.f : za::max(0.f, vr_embed_sword_wall.value));
    const glm::vec3 stuckOrigin = originAt + (best.point - pointAt) + along * depth;
    const float     tipDepth    = glm::dot(stuckOrigin + axesAt * tip - best.point, along);

    // Its hilt out of the wall (the level's, a door's, a prop's).
    if (!why && !inBody)
    {
        vec3_t          a, b, zero{0.f, 0.f, 0.f};
        const glm::vec3 entry = best.point - along * 2.f;
        store(entry, a);
        store(glm::mix(entry, stuckOrigin + axesAt * held::drawnModelPoint(ent, blade.handle), 0.9f), b);
        const trace_t tr = SV_Move(a, zero, zero, b, MOVE_NOMONSTERS, ent);
        if (tr.startsolid || tr.fraction < 1.f)
        {
            why = "its hilt would be in the wall";
        }
    }
    if (!why && inBody && plateStops(ent, host, best.point, relDir))
    {
        why = "an unbroken plate";
    }
    if (why)
    {
        reason(ent,
               "the point struck %s at %.0f u/s (%.1f m/s), %.0f deg off its line, %.0f deg off straight in, %.2f of the step: "
               "bounces (%s)",
               hostName,
               speed,
               speed / m2u,
               sideOn,
               incidence,
               best.fraction,
               why);
        return false;
    }
    if (!keepPose(ent, blade, best, 0, stuckOrigin, axesAt, tipDepth, pointVel))
    {
        reason(ent, "no frame on %s: bounces", hostName);
        return false;
    }
    setFieldFloat(ent, fields().vr_stick_bladelen, bladeLength);
    reason(ent,
           "the point stuck in %s (%d, kind %d) at %.0f u/s (%.1f m/s), %.0f deg off its line, %.0f deg off straight in, "
           "%.2f of the step, %.1f units deep (%.0f%% of the blade %.1f long)",
           hostName,
           NUM_FOR_EDICT(host),
           best.kind,
           speed,
           speed / m2u,
           sideOn,
           incidence,
           best.fraction,
           tipDepth,
           depth / za::max(bladeLength, 1e-3f) * 100.f,
           bladeLength);
    callStuck(stuckFn, ent, host, best.kind, speed);
    return true;
}

} // namespace

namespace qvr::axestick
{

bool pointLine(edict_t* ent, glm::vec3& hand, glm::vec3& tip)
{
    qmodel_t* model = modelOf(ent);
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const Blade& blade = shapeOf(ent, model).blade;
    if (blade.how != howPoint)
    {
        return false;
    }
    const glm::mat3 axes = held::axesFromAngles(ent->v.angles, false);
    hand                 = vec(ent->v.origin) + axes * held::drawnModelPoint(ent, blade.hand);
    tip                  = vec(ent->v.origin) + axes * held::drawnModelPoint(ent, blade.tip);
    return glm::distance(hand, tip) > 1.f;
}

float pointLeniency(edict_t* ent)
{
    qmodel_t*                     model = modelOf(ent);
    const int                     slot  = model ? weapons::slotForModel(model) : -1;
    const attach::KindInfo* const loose = slot < 0 ? attach::info(attach::kindOfModel(model)) : nullptr;
    const float k = slot >= 0 ? weapons::value(slot, weapons::Key::ThrowPoint) : loose ? loose->throwPoint : 1.f;
    return k > 0.f ? k : 1.f;
}

bool pointPole(edict_t* ent)
{
    qmodel_t* model = modelOf(ent);
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const Blade& blade = shapeOf(ent, model).blade;
    return blade.how == howPoint && blade.pole;
}

int bladeHow(edict_t* ent)
{
    const Blade* blade = ent && !ent->free ? bladeOf(ent) : nullptr;
    return blade ? blade->how : howNone;
}

bool sharpAt(edict_t* ent, const glm::vec3& at, glm::vec3& line)
{
    const Blade* blade = ent && !ent->free ? bladeOf(ent) : nullptr;
    if (!blade || (blade->how != howPoint && blade->how != howEdge))
    {
        return false;
    }
    const glm::mat3 axes  = held::axesFromAngles(ent->v.angles, false);
    const glm::vec3 org   = vec(ent->v.origin);
    const auto      world = [&](const glm::vec3& p) { return org + axes * held::drawnModelPoint(ent, p); };
    const bool      point = blade->how == howPoint;
    const glm::vec3 a     = world(point ? blade->hand : blade->handle);
    const glm::vec3 b     = world(point ? blade->tip : blade->head);
    const glm::vec3 ab    = b - a;
    const float     len2  = glm::dot(ab, ab);
    if (len2 < 1.f)
    {
        return false;
    }
    line              = glm::normalize(ab);
    const float share = glm::dot(at - a, ab) / len2;
    const float from  = point ? glm::dot(world(blade->from) - a, ab) / len2 : 0.55f;
    return share >= from;
}

int metalPoints(edict_t* ent, glm::vec3* out, int most)
{
    qmodel_t* model = ent && !ent->free ? modelOf(ent) : nullptr;
    if (!model || model->type != mod_alias || most <= 0)
    {
        return 0;
    }
    const Blade&    blade = shapeOf(ent, model).blade; // (vr_embed 0 too: the heat isn't the embed's)
    const glm::mat3 axes  = held::axesFromAngles(ent->v.angles, false);
    const glm::vec3 org   = vec(ent->v.origin);
    const auto      world = [&](const glm::vec3& p) { return org + axes * held::drawnModelPoint(ent, p); };
    int             n     = 0;
    const auto      put   = [&](const glm::vec3& p)
    {
        if (n < most)
        {
            out[n++] = world(p);
        }
    };
    if (blade.how == howPoint)
    {
        put(blade.tip);
        put(glm::mix(blade.from, blade.tip, 0.5f));
        put(blade.from);
    }
    else if (blade.how == howEdge)
    {
        for (const Edge& e : blade.edges)
        {
            if (glm::distance(e.a, e.b) > 1e-3f)
            {
                put(glm::mix(e.a, e.b, 0.5f));
                put(e.a);
                put(e.b);
            }
        }
    }
    return n;
}

bool timeSpin(edict_t* ent, float least, float most, glm::vec3& spin, float& flight, glm::vec3& at)
{
    qmodel_t*   model = modelOf(ent);
    const float spun  = glm::length(spin);
    if (!model || model->type != mod_alias || spun < 0.1f)
    {
        return false;
    }
    const Blade& blade = shapeOf(ent, model).blade;
    if (blade.how != howPoint && blade.how != howEdge)
    {
        return false;
    }

    // Its flight, Quake's arc (Box3D's free flight: gravity alone, times its .gravity as Box3D's: a throw's lighter
    // fall), a frame at a time to what it meets (3 s at most).
    constexpr float step      = 1.f / 72.f;
    constexpr int   mostSteps = 216;
    const eval_t*   gravity   = GetEdictFieldValue(ent, qcvm->extfields.gravity);
    const glm::vec3 down{0.f, 0.f, -sv_gravity.value * (gravity && gravity->_float ? gravity->_float : 1.f)};
    glm::vec3       p = vec(ent->v.origin), v = vec(ent->v.velocity);
    vec3_t          a, b, zero{0.f, 0.f, 0.f};
    glm::vec3       normal{0.f};
    bool            met = false;
    for (int n = 0; n < mostSteps && !met; n++)
    {
        const glm::vec3 next = p + v * step + down * (0.5f * step * step);
        store(p, a);
        store(next, b);
        const trace_t tr = SV_Move(a, zero, zero, b, MOVE_NORMAL, ent);
        if (tr.startsolid || tr.allsolid)
        {
            return false;
        }
        met               = tr.fraction < 1.f;
        const float share = met ? tr.fraction : 1.f;
        p                 = met ? vec(tr.endpos) : next;
        normal            = vec(tr.plane.normal);
        v += down * (step * share);
        flight = (static_cast<float>(n) + share) * step;
    }
    if (!met || flight < 1e-3f || glm::length(v) < 1.f)
    {
        return false;
    }
    at = p;

    // The turn about its spin's axis that brings what cuts (an edge's facing, the point's line) round to lead there:
    // halfway between its way and straight into the surface (a long throw meets the floor glancing: its way alone left
    // the handle's end lower, first on the floor); the spin nearest its own that makes that turn (whole turns more or
    // less), within least..most of it.
    const glm::vec3 k      = spin / spun;
    const glm::mat3 axes   = held::axesFromAngles(ent->v.angles, false);
    const auto      across = [&](const glm::vec3& d) { return d - k * glm::dot(k, d); };
    const glm::vec3 way    = across(glm::normalize(v) - normal);
    if (glm::length(way) < 1e-3f)
    {
        return false;
    }
    // (Best: no turn left over at the end, then nearest its own spin; a point's the slowest, from a tenth of it: its
    // spin swings the point across its way, 9.7 rad/s on a sword's 30 units side on at 12 m/s. Too short a flight for
    // any within the range, e.g. a throw from a metre off: the end of it that leaves the least turn.)
    constexpr float twoPi = 6.2831853f;
    const bool      point = blade.how == howPoint;
    const float     lo = spun * (point ? za::min(least, 0.1f) : least), hi = spun * za::max(least, most);
    const float     aim  = point ? 0.f : spun;
    float           best = -1.f, bestLeft = 0.f;
    const auto      offer = [&](float w, float left)
    {
        if (best < 0.f || left < bestLeft - 1e-4f || (left <= bestLeft + 1e-4f && za::abs(w - aim) < za::abs(best - aim)))
        {
            best     = w;
            bestLeft = left;
        }
    };
    const auto consider = [&](const glm::vec3& lead)
    {
        const glm::vec3 l = across(lead);
        if (glm::length(l) < 1e-3f)
        {
            return;
        }
        float turn = za::atan2(glm::dot(k, glm::cross(l, way)), glm::dot(l, way));
        if (turn < 0.f)
        {
            turn += twoPi;
        }
        for (int whole = 0; whole < 64; whole++)
        {
            const float w = (turn + twoPi * static_cast<float>(whole)) / flight;
            if (w > hi)
            {
                break;
            }
            if (w >= lo)
            {
                offer(w, 0.f);
            }
        }
        for (const float w : {lo, hi})
        {
            const float over = glm::mod(w * flight - turn, twoPi); // (0..2pi: turned past it by this much)
            offer(w, za::min(over, twoPi - over));
        }
    };
    if (blade.how == howPoint)
    {
        consider(axes * (held::drawnModelPoint(ent, blade.tip) - held::drawnModelPoint(ent, blade.hand)));
    }
    else
    {
        for (int e = 0; e < 2; e++)
        {
            if (glm::length(blade.edges[static_cast<za::SizeT>(e)].out) > 1e-3f)
            {
                consider(axes * drawnEdge(ent, blade, e).out);
            }
        }
    }
    if (best < 0.f)
    {
        return false;
    }
    spin = k * best;
    return true;
}

bool beforeStep(edict_t* ent, const glm::vec3& com, const glm::vec3& vel, const glm::vec3& spin, float dt)
{
    const FieldOffsets& f = fields();
    if ((!vr_axestick.value && !vr_embed.value) || f.vr_stick_kind < 0 || f.vr_stick_ent < 0 ||
        fieldFloat(ent, f.vr_stick_kind) != 0.f || dt <= 0.f)
    {
        if (vr_debug_axestick.value >= 3 && f.vr_stick_kind >= 0 && fieldFloat(ent, f.vr_stick_kind) == 0.f)
        {
            report(ent, "not looked at: dt %.4f", dt);
        }
        return false;
    }
    // Thrown by a player (not a weapon dropped or knocked off a rack: those fall as before). A hard throw gives its owner up
    // vr_throw_self_grace (0.35 s) after it leaves the hand (QC VR_Throw_SelfFrame: .vr_throw_self 2, it may hurt him now)
    // and is still his throw: its thrower is then the hand that let go (QC VR_Throw_Thrower). (A throw at a wall over 6 m
    // off, the flat throw's lesson 12 target, flew past the grace and was never looked at: it bounced off.)
    int owner = NUM_FOR_EDICT(PROG_TO_EDICT(ent->v.owner));
    if (owner == 0 && f.vr_throw_self >= 0 && f.carry_letgo >= 0 && fieldFloat(ent, f.vr_throw_self) == 2.f)
    {
        owner = NUM_FOR_EDICT(PROG_TO_EDICT(fieldInt(ent, f.carry_letgo)));
    }
    if (owner < 1 || owner > svs.maxclients)
    {
        if (vr_debug_axestick.value >= 3 && entclass::is(ent, entclass::Kind::ThrownWeapon))
        {
            report(ent, "not looked at: its owner is %d, not a player", owner);
        }
        return false;
    }
    const Blade* blade = bladeOf(ent);
    if (!blade || (blade->how == howEdge && !vr_axestick.value))
    {
        return false;
    }
    const bool byPoint = blade->how == howPoint;

    // Only its first contact may stick it: Box3D's body pushed against something last step (the handle first, the
    // head's side), or its flight changed more than gravity does (a touch QC made): it never sticks after. (Not its
    // spin: a throw spun off its steadiest axis turns its spin about in the air, Box3D's gyroscopic step and Spin
    // Alignment, by more than a light hit would; that once ended real throws' chances in mid-air.)
    const glm::vec3 lastVel = fieldVec(ent, f.vr_stick_vel), lastSpin = fieldVec(ent, f.vr_stick_spin);
    setFieldVec(ent, f.vr_stick_vel, vel);
    setFieldVec(ent, f.vr_stick_spin, spin);
    glm::vec3 touch{0.f};
    // (A touch out of its reach is another body's: a thrown blade given the edict number of one just removed read that
    // one's last contact, far off, as its own on its first step, and never stuck -- test 1's second sword, "hit
    // something with the hilt" 1000 units away.)
    const float reachOf  = glm::distance(blade->tip, blade->handle) + glm::distance(blade->head, blade->handle) + 16.f;
    const bool  touched  = box3d::contactPoint(NUM_FOR_EDICT(ent), touch) && glm::distance(touch, com) <= reachOf;
    const glm::vec3 dv   = vel - lastVel;
    const float     fall = sv_gravity.value * dt * 1.5f;
    const bool      changed = lastVel != glm::vec3{0.f} &&
                              (glm::length(glm::vec2{dv.x, dv.y}) > 25.f || dv.z > 25.f || dv.z < -fall - 25.f);
    if (touched || changed)
    {
        setStickKind(ent, static_cast<float>(Out));
        reason(ent,
               "hit something with %s at %.0f %.0f %.0f (%.0f u/s, spin %.1f rad/s changed): never sticks now",
               touched ? partOf(ent, *blade, touch) : "?",
               touch.x,
               touch.y,
               touch.z,
               glm::length(dv),
               glm::length(spin - lastSpin));
        return false;
    }

    const float m2u      = units::metresToUnits();
    const float minSpeed = za::max(0.1f, byPoint ? vr_embed_sword_speed.value : vr_axestick_speed.value) * m2u;
    // (A blade 40 units from its centre at most. A point: its own reach from the centre, its tip's or its Blade
    // Start's, whatever is behind it: a bayonet gun's length counts no more than a dagger's hilt (bayostick).)
    const float bladeReach = byPoint ? pointReach(ent, *blade, com) : 40.f;
    if (glm::length(vel) + glm::length(spin) * bladeReach < minSpeed)
    {
        return false;
    }
    const func_t stuckFn = bindings().AxeStick_Stuck;
    if (!stuckFn)
    {
        return false; // (progs without the feature)
    }
    QVR_PROFILE("axe stick");
    if (vr_debug_axestick.value >= 2)
    {
        report(ent,
               "flying: %.0f u/s at %.0f %.0f %.0f, spin %.2f %.2f %.2f, angles %.1f %.1f %.1f",
               glm::length(vel),
               com.x,
               com.y,
               com.z,
               spin.x,
               spin.y,
               spin.z,
               ent->v.angles[0],
               ent->v.angles[1],
               ent->v.angles[2]);
    }

    const glm::vec3 origin = vec(ent->v.origin);
    const glm::mat3 axes   = held::axesFromAngles(ent->v.angles, false);
    const glm::mat3 turn   = rotation(spin, dt);
    const glm::vec3 move   = vel * dt;

    // Leniency (vr_axestick_leniency, 0..2): how much of the blade behind its edge cuts (a tenth of its width at 0: the
    // edge and its corners; 45% at 1, 80% at 2: the blade's top and bottom edges in from the corners), how much later
    // than what goes in first it may come (a unit at 1), how far past this step's move the axe is looked for (the
    // blade about to meet what the body meets first), how glancing, how far it may be turned to keep its handle out.
    const float leniency = za::clamp(vr_axestick_leniency.value, 0.f, 2.f);
    const float ahead    = aheadUnits * leniency;
    const float band = byPoint ? za::max(0.f, vr_embed_sword_tip.value) * 0.01f : bandBase + bandLeniency * leniency;
    const float tie  = tieUnits * leniency;

    // The axe's points as drawn now, and how far they reach from its centre.
    const SampleRange      samples = samplesOf(ent, *blade);
    za::Vector<glm::vec3>& drawn   = axestickScratch.drawn;
    drawn.clear();
    float radius = 0.f;
    for (const Sample& s : samples)
    {
        drawn.pushBack(held::drawnModelPoint(ent, s.p));
        radius = za::max(radius, glm::distance(origin + axes * drawn.back(), com));
    }
    const float nearSize = radius * (1.f + glm::length(spin) * dt) + sweepBack + 1.f;
    findBodies(ent, com, nearSize + glm::length(move) + za::max(lookAhead, ahead));
    if (axestickScratch.bodies.empty() && !anythingNear(ent, com, move, nearSize, za::max(lookAhead, ahead)))
    {
        return false;
    }

    // Each point swept along its move (its velocity and spin), from a little behind it: Box3D's hull is inside the
    // drawn model by its rounding, so a drawn point may be in the surface already, a step before the body meets it.
    // What any point strikes first, and what the blade's cutting part strikes first.
    Strike     first, cut;
    const auto pass = [&](bool monsters)
    {
        for (za::SizeT i = 0; i < samples.size(); i++)
        {
            // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: a [&] capture/reference seen as unset
            const glm::vec3 at  = origin + axes * drawn[i];
            const glm::vec3 to  = com + move + turn * (at - com);
            const float     len = glm::length(to - at);
            if (len < 1e-3f)
            {
                continue;
            }
            const glm::vec3 dir  = (to - at) / len;
            const float     past = monsters ? za::max(lookAhead, ahead) : ahead;
            Strike s = sweep(ent, static_cast<int>(i), drawn[i], at - dir * sweepBack, to + dir * past, sweepBack, len, monsters);
            s.len = len;
            if (!s.host)
            {
                continue;
            }
            if (s.fraction < first.fraction)
            {
                first = s;
            }
            if (samples[i].bit >= 0 && samples[i].back <= band && s.fraction < cut.fraction)
            {
                cut = s;
            }
        }
    };
    pass(false);
    // A monster a little further on: Box3D meets it at its body's hull (its standing pose's, round it), before the
    // axe reaches the model as drawn; the blade then goes into the model a step early (no more than lookAhead).
    if (!first.host || first.fraction > 1.f)
    {
        pass(true);
    }
    if (!first.host)
    {
        return false;
    }

    // What goes in first decides: the blade's cutting part sticks (or comes `tie` units after it), anything else (the
    // handle, its end, the head's middle, the blade too far behind its edge) bounces, and if it meets it this step,
    // that was its first contact: it never sticks after.
    const char* firstHost = first.host == qcvm->edicts ? "the level" : PR_GetString(first.host->v.classname);
    if (!cut.host || cut.fraction > first.fraction + tie / za::max(first.len, 1e-3f))
    {
        const Sample& s   = samples[static_cast<za::SizeT>(first.sample)];
        const bool    now = first.fraction <= 1.f;
        if (now)
        {
            setStickKind(ent, static_cast<float>(Out));
        }
        if (now || vr_debug_axestick.value >= 2)
        {
            reason(ent,
                   "%s%s struck %s first, %.2f of the step (the blade %s): bounces (%s first)%s",
                   partName(ent, *blade, s),
                   s.bit >= 0 ? va(" (blade %d, %.0f%% behind its edge)", s.bit, s.back * 100.f) : "",
                   firstHost,
                   first.fraction,
                   cut.host ? va("%.1f units after", (cut.fraction - first.fraction) * first.len) : "not near",
                   partName(ent, *blade, s),
                   now ? ", never sticks now" : "");
        }
        return false;
    }

    // As it strikes: its turn, where it is, the point's velocity (relative to what it strikes), the blade's facing and
    // the way across it.
    const Strike& best = cut;
    if (byPoint)
    {
        return stickByPoint(ent, *blade, best, com, vel, spin, dt, minSpeed, stuckFn);
    }
    const Sample&   part     = samples[static_cast<za::SizeT>(best.sample)];
    edict_t*        host     = best.host;
    const DrawnEdge edge     = drawnEdge(ent, *blade, part.bit);
    const float     at       = za::clamp(best.fraction, 0.f, 1.f); // (of the step; a monster further on: its end)
    const glm::mat3 turnAt   = rotation(spin, dt * at);
    const glm::mat3 axesAt   = turnAt * axes;
    const glm::vec3 originAt = com + move * at + turnAt * (origin - com);
    const glm::vec3 pointAt  = originAt + axesAt * best.local;
    const glm::vec3 hostVel  = host == qcvm->edicts ? glm::vec3{0.f} : vec(host->v.velocity);
    const glm::vec3 edgeVel  = vel + glm::cross(spin, pointAt - com);
    const glm::vec3 rel      = edgeVel - hostVel;
    const float     speed    = glm::length(rel);
    const glm::vec3 facing   = glm::normalize(axesAt * edge.out);
    const glm::vec3 across   = glm::normalize(axesAt * glm::cross(edge.b - edge.a, edge.out));
    const glm::vec3 relDir   = speed > 1e-3f ? rel / speed : -facing;
    // The sanity checks: fast enough, going into it, not the blade's side first (its way out of the blade's plane), not
    // glancing (its way off straight into the surface).
    const float sideOn    = glm::degrees(za::asin(za::clamp(za::abs(glm::dot(relDir, across)), 0.f, 1.f)));
    const float incidence = degrees(relDir, -best.normal);
    const float offFacing = degrees(facing, relDir);                              // (the debug's: the old test's angle)
    const float spinIn = glm::dot(glm::cross(spin, pointAt - com), -best.normal); // (u/s the spin drives the point in)
    const float incidenceMax = vr_axestick_incidence.value + incidenceLeniency * leniency;
    // A blow more glancing than vr_axestick_incidence - stillGlance (45 degrees) skids unless the axe turns (its spin a
    // tenth of the point's speed): the spin drives the point in, a still blade slides along (a handle-first throw
    // falling bit down onto the floor).
    const float spinShare = glm::length(glm::cross(spin, pointAt - com)) / za::max(glm::length(edgeVel), 1e-3f);
    const char* hostName  = host == qcvm->edicts ? "the level" : PR_GetString(host->v.classname);
    const char* partLabel = partName(ent, *blade, part);

    const char* why = best.why;
    if (!why && speed < minSpeed)
    {
        why = "too slow";
    }
    else if (!why && glm::dot(rel, best.normal) >= 0.f)
    {
        why = "not going into it";
    }
    else if (!why && sideOn > vr_axestick_angle.value)
    {
        why = "its side first";
    }
    else if (!why && incidence > incidenceMax)
    {
        why = "too glancing";
    }
    else if (!why && incidence > vr_axestick_incidence.value - stillGlance && spinShare < 0.1f)
    {
        why = "glancing, not turning";
    }

    // How deep: the depth at twice the least speed, half as deep at it, never more than 60% of the blade; pushed the
    // way the point goes in the blade's plane (a corner along the way it came, the edge straight in).
    const glm::vec3 inPlane = relDir - across * glm::dot(relDir, across);
    const glm::vec3 push    = glm::length(inPlane) > 1e-3f ? glm::normalize(inPlane) : facing;
    const float depthMax = za::max(0.f, vr_embed.value ? vr_embed_axe_depth.value : vr_axestick_depth.value) * 0.01f * m2u;
    const float depth       = za::min(depthMax * za::clamp(speed / (2.f * minSpeed), 0.5f, 1.f), 0.6f * edge.width);
    const float along       = depth / za::max(0.35f, glm::dot(push, -best.normal));
    glm::vec3   stuckOrigin = originAt + (best.point - pointAt) + push * along;
    glm::mat3   stuckAxes   = axesAt;
    float       tilted      = 0.f;

    // Its handle out of the wall (the level's, a door's, a prop's): from the head's middle to the handle's end. With
    // leniency, if it would be in, the axe is turned about the point where it went in, the handle away from the wall,
    // by up to handleLeniency degrees (at 1) before it gives up.
    if (!why && best.kind != Model && best.kind != MonsterBox)
    {
        const auto handleIn = [&](const glm::vec3& o, const glm::mat3& r)
        {
            const glm::vec3 head = o + r * held::drawnModelPoint(ent, blade->head);
            // (To 90% of the handle's length: its end may touch the wall.)
            const glm::vec3 handle = glm::mix(head, o + r * held::drawnModelPoint(ent, blade->handle), 0.9f);
            vec3_t          a, b, zero{0.f, 0.f, 0.f};
            store(head, a);
            store(handle, b);
            const trace_t tr = SV_Move(a, zero, zero, b, MOVE_NOMONSTERS, ent);
            return SV_PointContents(a) == CONTENTS_SOLID || tr.startsolid || tr.fraction < 1.f;
        };
        if (handleIn(stuckOrigin, stuckAxes))
        {
            why = "its handle would be in the wall";
            const glm::vec3 butt = axesAt *
                                   (held::drawnModelPoint(ent, blade->handle) - held::drawnModelPoint(ent, blade->head));
            const glm::vec3 pivotAxis = glm::cross(butt, best.normal);
            const float     most      = handleLeniency * leniency;
            if (glm::length(pivotAxis) > 1e-4f && most > 0.f)
            {
                const glm::vec3 pivot = best.point - push * along * 0.5f; // (in the wall, where it went in)
                // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
                for (float deg = 5.f; deg <= most + 1e-3f; deg += 5.f)
                {
                    const glm::mat3 t = glm::mat3_cast(glm::angleAxis(glm::radians(deg), glm::normalize(pivotAxis)));
                    const glm::vec3 o = pivot + t * (stuckOrigin - pivot);
                    if (!handleIn(o, t * axesAt))
                    {
                        stuckOrigin = o;
                        stuckAxes   = t * axesAt;
                        tilted      = deg;
                        why         = nullptr;
                        break;
                    }
                }
            }
        }
    }

    if (vr_debug_axestick.value >= 2)
    {
        report(ent,
               "angles %.1f %.1f %.1f spin %.2f %.2f %.2f, %d points, blade %d %.2f wide, %s %.0f%% behind its edge (%.0f%% "
               "cuts), first at %.2f of the step, the blade at %.2f",
               ent->v.angles[0],
               ent->v.angles[1],
               ent->v.angles[2],
               spin.x,
               spin.y,
               spin.z,
               static_cast<int>(samples.size()),
               part.bit,
               edge.width,
               partLabel,
               part.back * 100.f,
               band * 100.f,
               first.fraction,
               best.fraction);
    }
    if (!why && (best.kind == Model || best.kind == MonsterBox) && plateStops(ent, host, best.point, relDir))
    {
        why = "an unbroken plate";
    }
    if (why)
    {
        reason(ent,
               "blade %d (%s) struck %s at %.0f u/s (%.1f m/s), %.0f deg side on, %.0f deg off straight in (%.0f off its "
               "facing), %.2f of the step: bounces (%s)",
               part.bit,
               partLabel,
               hostName,
               speed,
               speed / m2u,
               sideOn,
               incidence,
               offFacing,
               best.fraction,
               why);
        return false;
    }

    // Stuck: its pose in what it is in.
    const int kind = best.kind;
    if (!keepPose(ent, *blade, best, part.bit, stuckOrigin, stuckAxes, 0.f, edgeVel))
    {
        reason(ent, "no frame on %s: bounces", hostName);
        return false;
    }
    reason(ent,
           "blade %d stuck in %s (%d, kind %d) by %s (%.0f%% behind its edge) at %.0f u/s (%.1f m/s), %.0f deg side on, "
           "%.0f deg off straight in (%.0f off its facing), spin in %.0f u/s, %.2f of the step, %.2f units deep (%.1f cm; the "
           "blade %.2f wide)%s",
           part.bit,
           hostName,
           NUM_FOR_EDICT(host),
           kind,
           partLabel,
           part.back * 100.f,
           speed,
           speed / m2u,
           sideOn,
           incidence,
           offFacing,
           spinIn,
           best.fraction,
           depth,
           depth / m2u * 100.f,
           edge.width,
           tilted > 0.f ? va(", turned %.0f deg to keep its handle out", tilted) : "");

    callStuck(stuckFn, ent, host, kind, speed);
    return true;
}

// Whether the blade as drawn (`origin`, `axes`, going at `vel`) truly meets the drawn model of `host`, in `hit` where:
// its cutting line (a sword's blade from its root to its tip, an axe's edge) crossing it or in it, or crossing it this
// frame on its way, or no further from it than vr_embed_touch (vr_model_collide holds a drawn weapon about a centimetre
// off a surface: that's all that is for). The melee's sweep is no judge: its lines have width and a target's tolerance.
// `gap`: units to the model if it doesn't, 0 if it does.
[[nodiscard]] bool bladeMeets(
    edict_t*         ent,
    const Blade&     blade,
    int              bit,
    edict_t*         host,
    const glm::vec3& origin,
    const glm::mat3& axes,
    const glm::vec3& vel,
    hitmodel::Hit&   hit,
    float&           gap)
{
    glm::vec3 a, b;
    if (blade.how == howPoint)
    {
        a = origin + axes * held::drawnModelPoint(ent, blade.from);
        b = origin + axes * held::drawnModelPoint(ent, blade.tip);
    }
    else
    {
        const DrawnEdge e = drawnEdge(ent, blade, bit);
        a                 = origin + axes * e.a;
        b                 = origin + axes * e.b;
    }
    const auto crossed = [&](const glm::vec3& from, const glm::vec3& to)
    {
        hitmodel::Hit h;
        if (!hitmodel::segment(host, from, to, 0.f, 1.f, hitmodel::Class::Melee, h))
        {
            return false;
        }
        if (!h.startInside && h.tri >= 0)
        {
            hit = h;
            return true;
        }
        // (In it already: where it is nearest, from the far end.)
        float d = 0.f;
        return hitmodel::nearestAny(host, to, hit, d) && hit.tri >= 0;
    };
    gap = 0.f;
    if (crossed(a, b))
    {
        return true;
    }
    constexpr float frameMost = 1.f / 60.f; // s: as far as it came since the last frame (its speed is the blow's, at the grip or more)
    const glm::vec3 came = vel * frameMost;
    const glm::vec3 mid  = (a + b) * 0.5f;
    if (crossed(b - came, b) || crossed(mid - came, mid) || crossed(a - came, a))
    {
        return true;
    }
    constexpr int samples = 6;
    gap                   = 1e30f;
    bool any              = false;
    for (int i = 0; i < samples; i++)
    {
        hitmodel::Hit h;
        float         d = 0.f;
        if (hitmodel::nearestAny(host, glm::mix(a, b, static_cast<float>(i) / static_cast<float>(samples - 1)), h, d) &&
            h.tri >= 0 && d < gap)
        {
            gap = d;
            hit = h;
            any = true;
        }
    }
    return any && gap <= za::max(0.f, vr_embed_touch.value) * 0.01f * units::metresToUnits();
}

// As bladeMeets, against a prop's Box3D body (a wooden crate or barrel: QC VR_Embed_PropHost): where the blade's
// cutting line first meets it from its root (a sword's: the way in) or along the way it came this frame, or the shape's
// point nearest it within vr_embed_touch (in it already, or a hair off). `point` there, `gap` units to it if not.
[[nodiscard]] bool propMeets(
    edict_t*         ent,
    const Blade&     blade,
    int              bit,
    edict_t*         host,
    const glm::vec3& origin,
    const glm::mat3& axes,
    const glm::vec3& vel,
    glm::vec3&       point,
    float&           gap)
{
    glm::vec3 a, b;
    if (blade.how == howPoint)
    {
        a = origin + axes * held::drawnModelPoint(ent, blade.from);
        b = origin + axes * held::drawnModelPoint(ent, blade.tip);
    }
    else
    {
        const DrawnEdge e = drawnEdge(ent, blade, bit);
        a                 = origin + axes * e.a;
        b                 = origin + axes * e.b;
    }
    const int  num     = NUM_FOR_EDICT(host);
    const auto crossed = [&](const glm::vec3& from, const glm::vec3& to)
    {
        float fraction = 1.f;
        bool  hasBody  = false;
        if (!box3d::castAt(num, from, to, 0.f, fraction, hasBody) || fraction <= 0.f)
        {
            return false; // (no body, missed, or in it from the start: the nearest point below)
        }
        point = from + (to - from) * fraction;
        return true;
    };
    gap                       = 0.f;
    constexpr float frameMost = 1.f / 60.f; // s (as bladeMeets)
    const glm::vec3 came      = vel * frameMost;
    const glm::vec3 mid       = (a + b) * 0.5f;
    if ((blade.how == howPoint && crossed(a, b)) || crossed(b - came, b) || crossed(mid - came, mid) ||
        crossed(a - came, a))
    {
        return true;
    }
    glm::vec3 nearest;
    if (!box3d::shapeNearest(num, a, b, nearest))
    {
        gap = 1e30f;
        return false;
    }
    const glm::vec3 ab = b - a;
    const float t = glm::dot(ab, ab) > 1e-6f ? za::clamp(glm::dot(nearest - a, ab) / glm::dot(ab, ab), 0.f, 1.f) : 0.f;
    gap           = glm::distance(nearest, a + ab * t);
    point         = nearest;
    return gap <= za::max(0.f, vr_embed_touch.value) * 0.01f * units::metresToUnits();
}

int stickHeld(edict_t* ent, edict_t* host, const glm::vec3& at, const glm::vec3& vel, int hand)
{
    const FieldOffsets& f       = fields();
    const func_t        stuckFn = bindings().AxeStick_Stuck;
    const Blade*        blade   = bladeOf(ent);
    if (!stuckFn || !blade || blade->how == howNone || !vr_embed.value || host == qcvm->edicts || host->free)
    {
        return 0;
    }
    // Where the hand's weapon is: as drawn in the hand (the local player's), placed on the hand of the move the server
    // runs, as the melee's line is (QC VR_Melee_FreeLine): the blow's way (`vel`) is that hand's. Not the drawn
    // weapon's own place: it lags the hand by a frame, and flat play draws its swing on a pose of its own, the drawn
    // axe up to 90 degrees off the game's hand mid-swing (an edge-first blow read as driven along the handle: flat axes
    // stuck 1 in 3; embedregress 2026-11-24). Else the drawn place; else QC's (the hand's own place, off it by its
    // settings' angles). sysseat (part B top 10, Embed 3): as the stabbing player's own seat drew it (ent.owner's seat,
    // splitscreen's too); a remote client's or a bot's: QC's place (no seat here drew his weapon).
    edict_t*  player = PROG_TO_EDICT(ent->v.owner);
    const int seatOf = player != qcvm->edicts && !player->free ? progs::loopbackSeat(player) : -1;

    Pose        pose;
    const auto  placement = drawnPose(seatOf, hand, modelOf(ent), pose);
    const char* placed    = "its own place"; // (vr_debug_axestick: which of the three placed the blade)
    bool        carried   = false;           // a blade carried in the hand (a loose bayonet), placed on it below

    if (placement == Placement::Hand)
    {
        placed = "as drawn, on the move's hand";
        glm::vec3 handAt;
        glm::mat3 handAxes;
        heldpose::handPose(player, hand, handAt, handAxes);
        glm::mat4 handMat{handAxes};
        handMat[3]        = glm::vec4{handAt, 1.f};
        const glm::mat4 m = handMat * pose.inHand;
        const glm::mat3 turn{glm::normalize(glm::vec3{m[0]}),
                             glm::normalize(glm::vec3{m[1]}),
                             glm::normalize(glm::vec3{m[2]})};
        store(glm::vec3{m[3]}, ent->v.origin);
        held::anglesFromAxes(turn, ent->v.angles, false);
    }

    else if (placement == Placement::World)
    {
        placed = "where drawn";
        store(pose.origin, ent->v.origin);
        store(pose.angles, ent->v.angles);
    }
    else if ((hand == 0 || hand == 1) && player != qcvm->edicts && !player->free && f.carry_offset >= 0 &&
             f.carry_player >= 0 && PROG_TO_EDICT(fieldInt(ent, f.carry_player)) == player &&
             (hand == 0 ? f.offhandrot : f.handrot) >= 0)
    {
        // blades3 (his flat note 2026-12-04: V's thrust with a loose bayonet "always seems to hit, but the bayonet
        // doesn't embed"): a blade carried in the hand (a loose bayonet: a prop, not the hand's weapon, so not the
        // drawn weapon above) is placed on the move's hand at its place in the hand (QC .carry_offset, its turn in the
        // hand as the server last left it), as the drawn weapon is. Its own place trails the hand of a fast thrust (the
        // carry follows it a frame on, eased): the blow landed with the blade still 6 to 9 units short of the body,
        // which the blow then shoved away (flat V's push and stagger), so it never stuck. vrblade: VR too (it was flat
        // only: test 56's regrip missed it then; it passes now, the VR blow a blade's), as the dagger is placed as drawn.
        const glm::vec3 o          = fieldVec(ent, f.carry_offset);
        const glm::vec3 rotAngles  = fieldVec(player, hand == 0 ? f.offhandrot : f.handrot);
        const glm::mat3 serverHand = held::axesFromAngles(&rotAngles[0], true);
        const glm::mat3 inHand     = glm::transpose(serverHand) * held::axesFromAngles(ent->v.angles, false);
        glm::vec3       handAt;
        glm::mat3       handAxes;
        heldpose::handPose(player, hand, handAt, handAxes);
        placed  = "carried, on the move's hand";
        carried = true;
        store(handAt + handAxes * glm::vec3{o.x, -o.y, o.z}, ent->v.origin);
        held::anglesFromAxes(handAxes * inHand, ent->v.angles, false);
    }
    const glm::vec3 origin   = vec(ent->v.origin);
    const glm::mat3 axes     = held::axesFromAngles(ent->v.angles, false);
    const float     speed    = glm::length(vel);
    const glm::vec3 way      = speed > 1e-3f ? vel / speed : axes[0];
    const char*     hostName = PR_GetString(host->v.classname);

    // The edge leading the blow.
    int   bit      = 0;
    float bestLead = -2.f;
    if (blade->how != howPoint)
    {
        for (int e = 0; e < 2; e++)
        {
            const float lead = glm::dot(axes * drawnEdge(ent, *blade, e).out, way);
            if (lead > bestLead)
            {
                bestLead = lead;
                bit      = e;
            }
        }
    }

    Strike best;
    best.host = host;
    hitmodel::Hit hit;
    float         away = 0.f;
    // (hand -1: the tests' own blades, put there by hand: near the model will do.)
    constexpr float nearEnough = 32.f; // units
    // A wooden crate or barrel (QC VR_Embed_PropHost): its Box3D body, the blade riding its origin and angles (kind Prop).
    glm::vec3 propPoint{0.f};
    // (Not a body: a ragdoll, staggering or dead, is a rigid toss too, and its model is what a blade goes into.)
    const int  hostNum = NUM_FOR_EDICT(host);
    const bool prop = isProp(host) && !(static_cast<int>(host->v.flags) & FL_MONSTER) && !box3d::isRagdoll(hostNum) &&
                      box3d::isBox3DProp(hostNum);
    if (prop && hand < 0)
    {
        propPoint = at;
    }
    bool met = prop        ? (hand < 0 || propMeets(ent, *blade, bit, host, origin, axes, vel, propPoint, away))
               : hand >= 0 ? bladeMeets(ent, *blade, bit, host, origin, axes, vel, hit, away)
                           : hitmodel::nearestAny(host, at, hit, away) && hit.tri >= 0 && away <= nearEnough;
    // blades3: a carried blade's blow that landed goes in from a little further off than a weapon's: its hand's thrust
    // ends short of the body (flat V's with the loose bayonet: 2.9 to 4.0 cm off the model at its fullest, a weapon's
    // 0.7 to 1.5), and the body the blow shoves back is gone before the blade comes on (VR_Embed_Wait).
    // vrblade: VR's held stab too (placed on the move's hand above): its blow lands with the tip up to the melee's blow
    // radius off the body (VR_MELEE_RADIUS, 3 units: 7.6 cm), the body's hit reaction bending the model away from it
    // before it comes on (a slow thrust measured 6.6 cm off at its blow, then 8 to 16 cm: never stuck; the dagger, a
    // hand's weapon placed as drawn, is in at its blow). 1.8 + 6 cm: within the blow's own radius.
    // testfails3: a hand weapon's stab too (a blow with the point leading: QC VR_Embed_StabWhy let it by). Straight
    // sword thrusts at a standing grunt, 4.5 to 8 m/s, landed 1.3 to 3 units short, and he was pushed back at about the
    // hand's own speed: 3 of 36 stayed in, however deep the hand went on.
    // closeswing: and an edge's, from the melee blow's whole radius: an axe's blow landed 2.4 to 2.5 units short of a
    // lying body, which slid off before it (the tries after: 4.4, 6.2, 9.8 units). Its edge must still lead and not
    // come side on (below).
    constexpr float stabTouchMore = 6.f; // cm past vr_embed_touch
    // A ragdoll from further: the held weapon's own body pushes it ahead, at the hand's speed, for a frame or two before
    // the blow lands (measured: the edge 3.3 to 4.0 units short at the first try, where the others were 2.4 or in it).
    const float edgeTouch = box3d::isRagdoll(hostNum) ? 4.5f : 3.f; // units (3: QC VR_MELEE_RADIUS)
    const bool  stab      = carried || blade->how == howPoint;
    const float stabTouch = (za::max(0.f, vr_embed_touch.value) + stabTouchMore) * 0.01f * units::metresToUnits();
    if (!met && (carried || hand >= 0) && !prop && hit.tri >= 0 && away <= (stab ? stabTouch : edgeTouch))
    {
        met = true;
    }
    if (met && prop)
    {
        best.kind   = Prop;
        best.point  = propPoint;
        best.normal = -way;
    }
    else if (met)
    {
        best.kind   = Model;
        best.point  = hit.surface;
        best.normal = hit.normal;
        best.anchor = glm::vec3{static_cast<float>(hit.tri), hit.u, hit.v};
    }
    else if ((static_cast<int>(host->v.flags) & FL_MONSTER) && !hitmodel::hasMesh(host))
    {
        // (Only a body with no model to go by. One the stab itself killed is no target any more, not solid, but still drawn:
        // by its box, the blade would stay where the body stood as it falls, floating at the hand (his note 2026-11-08 17:16).)
        best.kind   = MonsterBox;
        best.point  = at;
        best.normal = -way;
    }
    else
    {
        // (The blow landed short of its drawn model, or it isn't there. QC tries again as the blade comes on:
        // VR_Embed_Wait.) (An edge's blow: how far its edge leads the way it goes, 1 dead ahead: a swing that leads
        // with the cheek or the back is told from one that falls short.)
        reason(ent,
               "a hand's blow at %s: the blade %.1f units short of its model (placed %s, its edge leading %.2f, going %.2f %.2f %.2f)",
               hostName,
               away,
               placed,
               blade->how != howPoint ? bestLead : 1.f,
               way.x,
               way.y,
               way.z);
        setFieldFloat(ent, f.vr_stick_depth, away);
        return -1;
    }

    const float m2u         = units::metresToUnits();
    glm::vec3   stuckOrigin = origin;
    float       depth = 0.f, goal = 0.f, bladeLength = 0.f;
    if (blade->how == howPoint)
    {
        const glm::vec3 tip   = held::drawnModelPoint(ent, blade->tip);
        const glm::vec3 along = axes * glm::normalize(tip - held::drawnModelPoint(ent, blade->hand));
        bladeLength           = pointLength(ent, glm::distance(tip, held::drawnModelPoint(ent, blade->from)));
        // How deep it goes on to, by the blow's speed; as it is struck it is in as far as it is, the hand's own motion
        // and QC's ease take it on (a hand must not be flung there).
        const float least = vr_embed_stab_speed.value * m2u;
        const float lo = za::max(0.f, vr_embed_sword_depth_min.value), hi = za::max(lo, vr_embed_sword_depth_max.value);
        const float share = za::clamp((speed - least) / za::max(1.f, vr_embed_sword_depth_speed.value * m2u - least), 0.f, 1.f);
        goal            = glm::mix(lo, hi, share) * 0.01f * bladeLength;
        const float now = glm::dot(origin + axes * tip - best.point, along);
        depth           = za::clamp(now, za::min(1.f, goal), za::max(goal, 1.f));
        stuckOrigin     = origin + along * (depth - now);
        if (best.kind == Model || best.kind == Prop)
        {
            // (Its line through where it met the model: it met it a moment ago or a hair off, not in the gap.)
            stuckOrigin += best.point - (origin + axes * tip - along * now);
        }
    }
    else
    {
        // Edge first, not its side nor along the handle.
        const DrawnEdge e      = drawnEdge(ent, *blade, bit);
        const glm::vec3 out    = axes * e.out;
        const glm::vec3 run    = axes * (e.b - e.a);
        const glm::vec3 across = glm::length(glm::cross(run, out)) > 1e-4f ? glm::normalize(glm::cross(run, out))
                                                                           : glm::vec3{0.f, 0.f, 1.f};
        const float     sideOn = glm::degrees(za::asin(za::clamp(za::abs(glm::dot(way, across)), 0.f, 1.f)));
        const glm::vec3 handleWay = axes *
                                    (held::drawnModelPoint(ent, blade->head) - held::drawnModelPoint(ent, blade->handle));
        const float alongHandle = glm::length(handleWay) > 1e-3f ? za::abs(glm::dot(way, glm::normalize(handleWay))) : 0.f;
        constexpr float leadLeast  = 0.25f; // the way the blow goes on the edge's facing: less, along its edge
        constexpr float handleMost = 0.8f;  // the way the blow goes along the handle: more, driven head first, a stab
        if (sideOn > vr_embed_swing_angle.value || bestLead < leadLeast || alongHandle > handleMost)
        {
            reason(ent,
                   "swing at %s NOT STUCK: side on %.0f of %.0f deg, edge first %.2f (least %.2f), along the handle %.2f (most %.2f)",
                   hostName,
                   sideOn,
                   vr_embed_swing_angle.value,
                   bestLead,
                   leadLeast,
                   alongHandle,
                   handleMost);
            return 0;
        }
        const float     most   = za::max(0.f, vr_embed_axe_depth.value) * 0.01f * m2u;
        const float     wanted = za::min(most * za::clamp(speed / (2.f * vr_embed_swing_speed.value * m2u), 0.5f, 1.f),
                                         0.6f * e.width);
        const float     now    = glm::dot(origin + axes * e.mid - best.point, out);
        constexpr float shiftMost = 8.f; // units a blow's edge is moved to its depth (a hand must not be flung there)
        const float     shift     = za::clamp(wanted - now, -shiftMost, shiftMost);
        stuckOrigin               = origin + out * shift;
        depth                     = za::max(1.f, now + shift); // (what a pull has to take out of it, 1:1: QC's hold)
        if (best.kind == Model || best.kind == Prop)
        {
            // (Its plane through where it met the model, as a point's line is.)
            stuckOrigin += across * glm::dot(best.point - (origin + axes * e.mid), across);
        }
    }
    if ((best.kind == Model || best.kind == MonsterBox) && plateStops(ent, host, best.point, way))
    {
        reason(ent, "a hand's blow at %s: an unbroken plate", hostName);
        return 0;
    }
    setFieldFloat(ent, f.vr_stick_slide, 0.f);
    if (!keepPose(ent, *blade, best, bit, stuckOrigin, axes, depth, vel, false)) // (a prop: the melee's blow pushed it)
    {
        reason(ent, "a hand's blow at %s: no frame there", hostName);
        return 0;
    }
    setFieldFloat(ent, f.vr_stick_goal, goal);
    setFieldFloat(ent, f.vr_stick_bladelen, bladeLength);
    reason(ent,
           "STUCK by the hand in %s (%d, kind %d) at %.1f m/s, %.1f units deep, going to %.1f (the blade %.1f long), %.1f cm off its model",
           hostName,
           NUM_FOR_EDICT(host),
           best.kind,
           speed / m2u,
           depth,
           goal,
           bladeLength,
           away / m2u * 100.f);
    SV_LinkEdict(ent, false);
    callStuck(stuckFn, ent, host, best.kind, speed);
    return 1;
}

void calcStats(edict_t* player, int* statsi)
{
    using namespace protocol;
    const FieldOffsets& f      = fields();
    const int           handle = static_cast<int>(fieldFloatOr(player, f.vr_embed_handle, 0.f));
    for (int h = 0; h < 2; h++)
    {
        const int ofs  = h ? f.vr_embed_main : f.vr_embed_off;
        int       stat = 0;
        if (ofs >= 0)
        {
            const edict_t* w = PROG_TO_EDICT(fieldInt(player, ofs));
            if (w != qcvm->edicts && !w->free)
            {
                // (The edict * 8, held by its handle 1, reversed 2: QC's QVR_WPNFLAG_REVGRIP on it, blade down; in a
                // ragdoll 4: its drawn smoothing, view::embedSmoothStep; view::embedStat*, heldEnt.)
                const int flags     = static_cast<int>(fieldFloatOr(const_cast<edict_t*>(w), f.weaponflags, 0.f));
                bool      inRagdoll = false;
                if (f.vr_stick_ent >= 0)
                {
                    const edict_t* host = PROG_TO_EDICT(fieldInt(const_cast<edict_t*>(w), f.vr_stick_ent));
                    inRagdoll           = host != qcvm->edicts && !host->free &&
                                          ragdoll::server::published(NUM_FOR_EDICT(const_cast<edict_t*>(host)));
                }
                stat = NUM_FOR_EDICT(const_cast<edict_t*>(w)) * 8 + (inRagdoll ? 4 : 0) + ((flags & 8192) ? 2 : 0) +
                       ((handle & (1 << h)) ? 1 : 0);
            }
        }
        statsi[h ? STAT_QVR_EMBEDMAIN : STAT_QVR_EMBEDOFF] = stat;
    }
    // (A local player's arms, as his own seat's avatar solved them (sysseat, part B Embed 4: every splitscreen seat's,
    // not only the host's first): how far each hand drawn on a blade is past its stretched arm. QC lets go.)
    const int seatOf = progs::loopbackSeat(player);
    if (f.vr_embed_armgap >= 0 && seatOf >= 0)
    {
        setFieldVec(player,
                    f.vr_embed_armgap,
                    glm::vec3{avatar::embedArmGapCmOf(seatOf, HAND_OFF), avatar::embedArmGapCmOf(seatOf, HAND_MAIN), 0.f});
    }
    else if (f.vr_embed_armgap >= 0 && sv.active && NUM_FOR_EDICT(player) >= 1 && NUM_FOR_EDICT(player) <= svs.maxclients &&
             svs.clients[NUM_FOR_EDICT(player) - 1].active && svs.clients[NUM_FOR_EDICT(player) - 1].netconnection)
    {
        // A remote client's (no seat here solved his arms): how far his hand, as his move has it, is from the handle of the
        // blade it is drawn on (cm; QC goes by the rise since the hold began, so the hand's rest off the handle drops out).
        glm::vec3        gap{0.f}, overreach{0.f}, seen[2]{};
        playerhit::Pose  pose;
        playerhit::Shape body;
        const bool       held = statsi[STAT_QVR_EMBEDOFF] != 0 || statsi[STAT_QVR_EMBEDMAIN] != 0;
        const bool       flat = held && fieldFloatOr(player, f.vr_flatscreen, 0.f) != 0.f &&
                                server::avatarPose(NUM_FOR_EDICT(player) - 1, pose, true);
        if (flat)
            playerhit::build(pose, vec(player->v.origin), body);
        for (int h = 0; h < 2; h++)
        {
            const int      ofs = h ? f.vr_embed_main : f.vr_embed_off;
            edict_t* const w   = ofs >= 0 ? PROG_TO_EDICT(fieldInt(player, ofs)) : qcvm->edicts;
            const Blade*   b   = w != qcvm->edicts && !w->free ? bladeOf(w) : nullptr;
            if (!b || b->how == howNone)
            {
                continue;
            }
            glm::vec3 handAt;
            glm::mat3 handAxes;
            heldpose::handPose(player, h ? HAND_MAIN : HAND_OFF, handAt, handAxes);
            const glm::vec3 handle = vec(w->v.origin) +
                                     held::axesFromAngles(w->v.angles, false) * held::drawnModelPoint(w, b->hand);
            gap[h]                 = glm::distance(handAt, handle) / units::metresToUnits() * 100.f;
            if (flat)
            {
                const glm::vec3 shoulder = body.c[2 + 4 * h].a;
                const float     reach    = playerhit::armReach(pose);
                overreach[h]             = (glm::distance(handle, shoulder) - reach) * 100.f / units::metresToUnits();
                seen[h]                  = vec(w->v.origin);
            }
        }
        if (f.vr_embed_armpast >= 0 && f.vr_embed_armseenoff >= 0 && f.vr_embed_armseenmain >= 0 && f.vr_embed_armeye >= 0)
        {
            setFieldVec(player, f.vr_embed_armpast, overreach);
            setFieldVec(player, f.vr_embed_armseenoff, seen[0]);
            setFieldVec(player, f.vr_embed_armseenmain, seen[1]);
            setFieldVec(player, f.vr_embed_armeye, flat ? vec(player->v.origin) + pose.head : glm::vec3{0.f});
        }
        setFieldVec(player, f.vr_embed_armgap, gap);
    }
    if (f.vr_embed_armpast >= 0 && seatOf >= 0)
    {
        setFieldVec(player,
                    f.vr_embed_armpast,
                    glm::vec3{avatar::embedArmPastCmOf(seatOf, HAND_OFF), avatar::embedArmPastCmOf(seatOf, HAND_MAIN), 0.f});
        glm::vec3 seenOff, seenMain, eye;
        avatar::embedArmPastFromOf(seatOf, HAND_OFF, seenOff, eye);
        avatar::embedArmPastFromOf(seatOf, HAND_MAIN, seenMain, eye);
        if (f.vr_embed_armseenoff >= 0 && f.vr_embed_armseenmain >= 0 && f.vr_embed_armeye >= 0)
        {
            // (Only while a hand holds an embedded blade, QC's one reader, vr_embedhold.qc; else zero. The eye is the
            // last drawn frame's view: which frame drew first after a map's load varies from run to run, and with it
            // these at that load's first ticks: fixed-frame runs' states apart, qcleak ROUND26.)
            const bool held = statsi[STAT_QVR_EMBEDOFF] != 0 || statsi[STAT_QVR_EMBEDMAIN] != 0;
            setFieldVec(player, f.vr_embed_armseenoff, held ? seenOff : glm::vec3{0.f});
            setFieldVec(player, f.vr_embed_armseenmain, held ? seenMain : glm::vec3{0.f});
            setFieldVec(player, f.vr_embed_armeye, held ? eye : glm::vec3{0.f});
        }
    }
}

void serverFrame(bool worldRan)
{
    const FieldOffsets& f  = fields();
    const float         dt = worldRan ? static_cast<float>(host_frametime) : 0.f; // (paused: the eases and sags stand)
    if (!sv.active || f.vr_stick_kind < 0 || f.vr_stick_ent < 0 || f.vr_stick_ofs < 0 || f.vr_stick_ang < 0)
    {
        return;
    }
    QVR_PROFILE("axe stick");
    const auto visit = [&](edict_t* ent)
    {
        if (fieldFloat(ent, f.vr_stick_kind) <= 0.f || static_cast<int>(ent->v.movetype) != MOVETYPE_NONE)
        {
            return;
        }
        // wpnany: a stuck prop (a loose bayonet: no think of its own) runs QC's stuck think as a thrown weapon does
        // from its own (wpnthrow_think): a hand's tug pulls it out, it falls with its host, its wound bleeds. One path.
        if (const func_t thinkFn = bindings().AxeStick_Think;
            thinkFn && worldRan && !entclass::is(ent, entclass::Kind::ThrownWeapon))
        {
            const int oldSelf      = pr_global_struct->self;
            pr_global_struct->self = EDICT_TO_PROG(ent);
            pr_global_struct->time = qcvm->time;
            PR_ExecuteProgram(thinkFn);
            pr_global_struct->self = oldSelf;
            if (ent->free || fieldFloat(ent, f.vr_stick_kind) <= 0.f || static_cast<int>(ent->v.movetype) != MOVETYPE_NONE)
            {
                return;
            }
        }
        const Blade* blade = bladeOf(ent);
        edict_t*     host  = PROG_TO_EDICT(fieldInt(ent, f.vr_stick_ent));
        glm::vec3    point;
        glm::mat3    axes;
        const int    stuckKind = static_cast<int>(fieldFloat(ent, f.vr_stick_kind));
        if (!blade || (!frameOf(host, stuckKind, fieldVec(ent, f.vr_stick_anchor), point, axes) &&
                       !(stuckKind == Model && reanchor(ent, host, point, axes))))
        {
            // (Gone, or its model can't say: QC drops it. A body whose triangle it is in is squashed in its pose (a
            // grunt's gun gone from its hands as it dies, his note 2026-11-15: the blade left floating where the body
            // was), and no other part of it near (reanchor): since when, QC's VR_AxeStick_Think lets it fall.)
            if (blade && f.vr_stick_lost >= 0 && fieldFloat(ent, f.vr_stick_lost) <= 0.f)
            {
                setFieldFloat(ent, f.vr_stick_lost, static_cast<float>(qcvm->time));
                reason(ent, "what it is in can't say where it is now (its triangle squashed or gone): it falls");
            }
            return;
        }
        if (f.vr_stick_lost >= 0 && fieldFloat(ent, f.vr_stick_lost) > 0.f)
        {
            setFieldFloat(ent, f.vr_stick_lost, 0.f);
        }
        const glm::vec3 ang = fieldVec(ent, f.vr_stick_ang);
        const float     a[3]{ang.x, ang.y, ang.z};
        glm::vec3       stuckAt   = point + axes * fieldVec(ent, f.vr_stick_ofs);
        glm::mat3       stuckAxes = axes * held::axesFromAngles(a, true);
        if (vr_embed.value && static_cast<int>(fieldFloat(ent, f.vr_stick_kind)) == Model)
        {
            easeOnBody(ent, *blade, stuckAt, stuckAxes, dt);
        }
        if (blade->how == howPoint && static_cast<int>(fieldFloat(ent, f.vr_stick_kind)) == Level)
        {
            stepSag(ent, *blade, stuckAt, stuckAxes, dt);
        }
        const int kind = static_cast<int>(fieldFloat(ent, f.vr_stick_kind));
        if (vr_embed.value && vr_embed_handle_free.value && kind == Model && f.vr_stick_freecheck >= 0 &&
            fieldFloatOr(ent, f.vr_hold_hands, 0.f) == 0.f &&
            qcvm->time >= fieldFloat(ent, f.vr_stick_freecheck) + handleCheckEvery)
        {
            setFieldFloat(ent, f.vr_stick_freecheck, static_cast<float>(qcvm->time));
            freeHandle(ent, *blade, host, point, axes, stuckAt, stuckAxes);
        }
        if (f.vr_stick_lean >= 0)
        {
            // The holder's leeway, eased (a hand let go: it settles back).
            glm::vec3       lean = fieldVec(ent, f.vr_stick_lean);
            const glm::vec3 want = kind == Model || kind == MonsterBox ? leanWanted(ent, *blade) : glm::vec3{0.f};
            lean += (want - lean) * (1.f - za::exp(-za::min(dt, 0.1f) * leanEase));
            setFieldVec(ent, f.vr_stick_lean, glm::length(lean) < 1e-3f ? glm::vec3{0.f} : lean);
        }
        axestickPlace(ent, *blade, stuckAt, stuckAxes);
        if (kind == Model && blade->how == howPoint && worldRan)
        {
            // fallstick (4): its blade out of the body a shape of the ragdoll's part it is in (vr_embed_blade_collide)
            const PointLine l    = pointLine(ent, *blade); // (in its axes from its origin, as placed)
            const glm::mat3 turn = held::axesFromAngles(ent->v.angles, false);
            const glm::vec3 o    = vec(ent->v.origin);
            glm::vec3       keptIn{0.f}, keptOut{0.f};
            if (box3d::ragdollBlade(host, ent, o + turn * l.entry, o + turn * l.butt, keptIn, keptOut))
            {
                // fallstick (5): placed into the level (leant or eased there), its capsule kept where it was: drawn on
                // it, turned about where it goes in onto the capsule's line (the hilt never under the floor)
                const glm::vec3 from = glm::normalize(turn * (l.butt - l.entry));
                const glm::vec3 to   = keptOut - keptIn;
                const glm::vec3 axis = glm::cross(from, to);
                glm::mat3       r    = turn;
                if (glm::length(to) > 1e-3f && glm::length(axis) > 1e-4f * glm::length(to))
                {
                    const float angle = za::atan2(glm::length(axis), glm::dot(from, to));
                    r                 = glm::mat3_cast(glm::angleAxis(angle, glm::normalize(axis))) * turn;
                }
                setPose(ent, keptIn - r * l.entry, r, keptIn, r * l.along);
            }
        }
    };
    if (static_cast<int>(sv_perf_off.value) & 4096)
    {
        progs::forEachEdict(1, visit);
        return;
    }
    // (questopt5-17: the edicts with .vr_stick_kind not 0, the edict index's, in the same order, rather than a read of
    // every edict's: 0.12 ms a server tick on the PC in ad_sepulcher)
    for (int e = edictindex::nextNonzero(0, f.vr_stick_kind); e > 0; e = edictindex::nextNonzero(e, f.vr_stick_kind))
    {
        visit(EDICT_NUM(e));
    }
}

void say(const char* fmt, ...)
{
    if (!vr_debug_embed.value)
    {
        return;
    }
    char    text[512];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    SayLine& l = sayLines[sayNext];
    q_strlcpy(l.text, text, sizeof(l.text));
    Con_DPrintf("embedsay: %s\n", text); // (the panel's line in the log too: meleedisarm_test.py --raw)
    l.when  = realtime;
    sayNext = (sayNext + 1) % sayMost;
}

void debugDraw(const glm::vec3& eye, const glm::vec3& headAngles)
{
    const FieldOffsets& f = fields();
    if (vr_debug_embed.value == 0.f || !sv.active || f.vr_stick_kind < 0 || f.vr_stick_ent < 0)
    {
        return;
    }
    const progs::ServerVm vm; // (the view's: the edicts and the fields need the server's VM)
    const glm::vec4       white{1.f, 1.f, 1.f, 0.9f}, yellow{1.f, 0.9f, 0.1f, 1.f}, red{1.f, 0.15f, 0.1f, 1.f},
        green{0.2f, 1.f, 0.3f, 1.f}, blue{0.3f, 0.6f, 1.f, 1.f}, magenta{1.f, 0.2f, 1.f, 1.f};
    progs::forEachEdict(1,
                        [&](edict_t* ent)
    {
        const int    kind  = static_cast<int>(fieldFloat(ent, f.vr_stick_kind));
        const Blade* blade = kind > 0 && static_cast<int>(ent->v.movetype) == MOVETYPE_NONE ? bladeOf(ent) : nullptr;
        if (!blade)
        {
            return;
        }
        edict_t*        host  = PROG_TO_EDICT(fieldInt(ent, f.vr_stick_ent));
        const glm::vec3 at    = fieldVec(ent, f.vr_stick_at);
        const glm::vec3 dir   = fieldVec(ent, f.vr_stick_dir);
        const int       hands = static_cast<int>(fieldFloatOr(ent, f.vr_hold_hands, 0.f));
        const float     slide = fieldFloatOr(ent, f.vr_stick_slide, 0.f);
        const float     depth = fieldFloatOr(ent, f.vr_stick_depth, 0.f) + slide;
        const glm::vec3 from  = vec(ent->v.origin);
        // The axis: outside as far back as the handle (an edge's: a hand's length), inside to the tip, which is the depth.
        const float back = blade->how == howPoint ? za::max(glm::distance(from, at), 4.f) : 12.f;
        lines::line(at - dir * back, at, 0.25f, hands ? yellow : white, hands ? yellow : white);
        const glm::vec3 tip = at + dir * za::max(depth, 0.f);
        lines::line(at, tip, 0.35f, red, red);
        lines::point(tip, 1.2f, red);   // its tip
        lines::point(at, 1.2f, yellow); // where it went in
        lines::point(from, 1.f, white); // its origin, the handle
        glm::vec3 anchor;
        glm::mat3 axes;
        if (frameOf(host, kind, fieldVec(ent, f.vr_stick_anchor), anchor, axes))
        {
            lines::point(anchor, 1.2f, magenta); // what carries it: on the body's triangle, or its box
            lines::line(anchor, at, 0.1f, magenta, magenta);
        }
        float force = 0.f;
        if (hands && f.vr_hold_player >= 0)
        {
            // The hold: the hand's motion along the axis it hasn't followed, and off it, drawn from where it went in; the spring, on the handle's hand.
            const float err = fieldFloatOr(ent, f.vr_hold_err, 0.f);
            lines::line(at, at + dir * err, 0.5f, blue, blue);
            lines::line(at, at + fieldVec(ent, f.vr_hold_off), 0.5f, blue, blue);
            const int handle = static_cast<int>(fieldFloatOr(ent, f.vr_hold_handle, 0.f));
            const int player = NUM_FOR_EDICT(PROG_TO_EDICT(fieldInt(ent, f.vr_hold_player)));
            glm::vec3 limb, target;
            if (box3d::ragdollBladeSpring(player, (handle ? handle : hands) == 2 ? 1 : 0, limb, target, force))
            {
                lines::line(limb, target, 0.4f, green, green);
                lines::point(limb, 1.5f, green);
            }
        }
        const float cmPer = 100.f / units::metresToUnits();
        char        text[160];
        q_snprintf(text,
                   sizeof(text),
                   "%s %.1f in\nalong %.1f of %.1f cm, off %.1f of %.0f cm\nfurther %.1f of %.0f cm, %.0f N",
                   blade->how == howPoint ? "point" : "edge",
                   depth,
                   fieldFloatOr(ent, f.vr_hold_err, 0.f) * cmPer,
                   fieldFloatOr(ent, f.vr_hold_stick, 0.f),
                   glm::length(fieldVec(ent, f.vr_hold_off)) * cmPer,
                   vr_embed_hold_break.value,
                   fieldFloatOr(ent, f.vr_hold_far, 0.f),
                   fieldFloatOr(ent, f.vr_hold_farmost, 0.f),
                   force);
        overlayLines(text, at - dir * 2.f + glm::vec3{0.f, 0.f, 6.f}, eye, 0.05f, 60, 1.6f);
    });

    // The reasons, newest last, ahead of you and a little low, in real time.
    char panel[(sizeof(SayLine::text) + 1) * sayMost + 1];
    panel[0] = 0;
    for (int i = 0; i < sayMost; i++)
    {
        const SayLine& l = sayLines[(sayNext + i) % sayMost];
        if (l.when >= 0.0 && realtime - l.when < sayKeep)
        {
            q_strlcat(panel, l.text, sizeof(panel));
            q_strlcat(panel, "\n", sizeof(panel));
        }
    }
    if (panel[0])
    {
        const float     yaw   = glm::radians(headAngles.y);
        const float     pitch = glm::radians(za::clamp(headAngles.x, -30.f, 30.f));
        const glm::vec3 fw{za::cos(pitch) * za::cos(yaw), za::cos(pitch) * za::sin(yaw), -za::sin(pitch)};
        const glm::vec3 at = eye + fw * 44.f + glm::vec3{0.f, 0.f, -8.f};
        overlayLines(panel, at, eye, 0.07f, 60, 2.2f);
    }
}

} // namespace qvr::axestick
