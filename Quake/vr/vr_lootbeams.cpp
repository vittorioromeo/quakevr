#include "vr_framestep.hpp"
#include "vr_seat_observations.hpp"
// vr_lootbeams.cpp -- see vr_lootbeams.hpp.

#include "vr_hand_seat_test.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_lootbeams.hpp"
#include "cvar_type.h"
#include "vr_client.hpp"
#include "vr_client_scene.hpp"
#include "vr_api_core.h"
#include "vr_particle_events.hpp"
#include "vr_particles.hpp"
#include "vr_hash.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_i.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_color.hpp"
#include "cvars/vr_cvars_enemy.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "tunables/vr_tunables_lootbeam.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_held.hpp"
#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_portals.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::lootbeams
{
namespace
{

enum class Category : int
{
    None = -1,
    Weapons,
    Mags,
    Ammo,
    Health,
    Armor,
    Powerups,
    Keys,
    Backpacks,
    Count
};
constexpr int categoryCount     = static_cast<int>(Category::Count);
constexpr int monsterHeldEffect = 128; // QC VR_AG_EF_HELD (vr_armedgrunt.qc): a weapon in an armed grunt's hand
constexpr const char* categoryNames[categoryCount] = {"weapons", "mags", "ammo", "health", "armor", "powerups", "keys", "backpacks"};
cvar_t* const categoryOn[categoryCount] =
    {&vr_lootbeam_weapons,
     &vr_lootbeam_mags,
     &vr_lootbeam_ammo,
     &vr_lootbeam_health,
     &vr_lootbeam_armor,
     &vr_lootbeam_powerups,
     &vr_lootbeam_keys,
     &vr_lootbeam_backpacks};
const Tunable* const categoryHue[categoryCount] =
    {&vr_lootbeam_hue_weapons,
     &vr_lootbeam_hue_mags,
     &vr_lootbeam_hue_ammo,
     &vr_lootbeam_hue_health,
     &vr_lootbeam_hue_armor,
     &vr_lootbeam_hue_powerups,
     &vr_lootbeam_hue_keys,
     &vr_lootbeam_hue_backpacks};

// The power-ups' and runes' models (id's, the mission packs'), by a part of their names.
constexpr const char* toolgunModel = "_toolgun.mdl"; // a dropped toolgun, drawn as progs/v_toolgun.mdl (vr_toolgun.cpp)

constexpr float  moveSlack   = 4.f;  // units a thing may drift (a rigid body settling, a bob) and still be at rest
constexpr float  fadeOutTime = 0.1f; // seconds its beam takes to go as it is picked up and moves
constexpr double forgetAfter = 0.5; // seconds out of sight after which a thing is seen afresh (its beam fades in again)

// A visible entity's rest (by entity number).
struct Track
{
    const qmodel_t* model{nullptr};
    glm::vec3       anchor{0.f};  // where it last came to (it moved: farther than moveSlack from here)
    double          movedAt{0.0}; // when (ctx.client().time)
    double          seen{-1.0};   // when last seen
    float           alpha{0.f};   // its beam's fade (0..1)
};

// This frame's beams.
struct Beam
{
    glm::vec3 base;       // the foot of its beam: under the middle of the thing's drawn bounds, at their lowest point
    glm::vec3 middle;     // the middle of the drawn bounds (the flare)
    glm::vec3 corners[8]; // the drawn bounds' corners (vr_lootbeam_debug)
    glm::vec3 origin;     // the entity's origin (vr_lootbeam_debug)
    glm::vec3 color;
    float     alpha;       // its fade (0..1)
    float     lengthScale; // times vr_lootbeam_length (a toolgun's: vr_lootbeam_toolgun_length)
    int       num;         // its entity (vr_lootbeams_report)
    Category  category;
    bool      toolgun;  // a dropped toolgun (a weapon, its own hue and length: found among many weapons)
    bool      emptyGun; // a reloadable weapon with its magazine empty or out (vr_lootbeam_hue_weapons_empty)
};

struct LootBeamScratch
{
    za::Vector<gfx::Vertex> triangles; // a view's (drawTranslucent)
    auto                    members()
    {
        return mem::list(triangles);
    }
};
mem::Scratch<LootBeamScratch> lootbeamsScratch{"lootbeams"};

// The frame's counts (vr_lootbeam_debug, vr_lootbeams_report).
struct Counts
{
    int drawn[categoryCount]{};
    int carried{0};
    int moving{0};
    int emptyMags{0};
    int spentGuns{0}; // spent single-use enemy guns (vr_enemy_weapon_depleted_loot 0)
    int emptyGuns{0}; // of the weapons' beams, reloadable guns with an empty magazine (vr_lootbeam_hue_weapons_empty)
    int toolguns{0};  // of the weapons' beams, dropped toolguns'
};

struct LootbeamsState
{
    double            lastTime{-1.0};  // its ctx.client().time
    double            printedAt{-1.0}; // vr_lootbeam_debug's last line (realtime)
    Counts            counts;
    za::Vector<Track> tracks; // by entity number
    za::Vector<Beam>  beams;  // this frame's (update)
};
seat::PerSeat<LootbeamsState, seat::Lifetime::Client, seat::Replication::Local> perView{"loot beams"};

// What `e` is, as loot (None: not loot).
[[nodiscard]] Category classify(const entity_t& e, const client::EntityVr* net)
{
    using T           = modelmeta::Trait;
    const qmodel_t* m = e.model;
    if (e.effects & monsterHeldEffect)
    {
        return Category::None; // a weapon in an armed grunt's hand: loot once it lies about
    }
    if (net && (net->weaponUid != 0 || net->spin))
    {
        return Category::Weapons; // a weapon prop (dropped, thrown, a map's drawn as its prop: any weapon, AD's too)
    }
    const modelmeta::ModelMetadata& meta = modelmeta::get(m);
    if (m->type == mod_brush)
    {
        if (meta.has(T::HealthBox))
        {
            return Category::Health;
        }
        if (meta.has(T::AmmoBox) && !meta.has(T::ExplosiveBox) && !meta.has(T::ExplosiveCrate))
        {
            return Category::Ammo;
        }
        return Category::None;
    }
    if (m->type != mod_alias || meta.has(T::Gib) || meta.has(T::Head) || meta.has(T::Ragdoll) || meta.has(T::Limb) ||
        meta.has(T::Body))
    {
        return Category::None;
    }
    if (meta.has(T::Magazine))
    {
        return Category::Mags;
    }
    if (meta.has(T::WorldWeapon))
    {
        return Category::Weapons; // a weapon pickup's own g_ model
    }
    if (meta.has(T::ContainsBackpack))
    {
        return Category::Backpacks;
    }
    if (meta.has(T::ContainsArmor))
    {
        return Category::Armor;
    }
    if (meta.has(T::ContainsKey) || meta.rune)
    {
        return Category::Keys;
    }
    if (meta.powerup)
    {
        return Category::Powerups;
    }
    return Category::None;
}

// Where `e` visibly is, in `b`: the bounds of its model as drawn (held::drawnBox: its pose, the networked scale and
// offset, the weapon prop's own scale and offset, a prop's Size, Ironwail's scale), turned with the entity's drawn
// (lerped) origin and angles. `b.middle` is their middle; `b.base` is under it, at their lowest corner, so the beam
// rises from where the thing lies. Without a drawn box (a sprite): the origin.
void lootbeamsPlace(const entity_t& e, int num, Beam& b)
{
    b.origin = geom::vec(e.origin);
    glm::vec3 lo, hi;
    if (!held::drawnBox(num, lo, hi))
    {
        b.base = b.middle = b.origin;
        for (glm::vec3& c : b.corners)
        {
            c = b.origin;
        }
        return;
    }
    const glm::mat3 axes   = held::axesFromAngles(e.angles, e.model->type == mod_brush);
    float           lowest = 1e30f;
    for (int i = 0; i < 8; i++)
    {
        b.corners[i] = b.origin + axes * glm::vec3{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z};
        lowest       = za::min(lowest, b.corners[i].z);
    }
    b.middle = b.origin + axes * ((lo + hi) * 0.5f);
    b.base   = glm::vec3{b.middle.x, b.middle.y, lowest};
}

// All views share the pool. Consume each entity's server-time ticks only once, including
// when two local seats see the same item on different frames. No backlog on PVS entry or load.
struct Sparkles
{
    struct Clock
    {
        const qmodel_t* model{};
        za::U32         through{};
    };
    za::Vector<Clock> clocks;
#ifndef QVR_NO_TESTS
    za::U32 drops{}, weapons{}, fingerprint{};
#endif
};
mem::ClientScene<Sparkles> sparkles{"pickup sparkles"};

[[nodiscard]] bool hasDust(Category c, const entity_t& e, const client::EntityVr& net)
{
    switch (c)
    {
        case Category::Weapons:
            return true;
        case Category::Armor:
            return vr_armor_wear.value != 0.f;
        case Category::Keys:
            return vr_item_objects.value != 0.f;
        case Category::Powerups:
            return vr_item_objects.value != 0.f && modelmeta::get(e.model).wearablePowerup;
        case Category::Backpacks:
            return net.noRotate && !net.hose;
        case Category::Health:
        case Category::Ammo:
            return net.noRotate;
        default:
            return false;
    }
}

void sparkle(const entity_t& e, int num, Category c, const client::EntityVr& net, za::U32 tick, bool show, bool resting)
{
    auto& fx    = sparkles.get();
    auto& clock = fx.clocks[static_cast<za::SizeT>(num)];
    if (clock.model != e.model || (tick < clock.through && clock.through - tick > 40u))
    {
        clock = {e.model, tick};
        return;
    }
    if (tick <= clock.through)
        return;
    const za::U32 before = clock.through;
    clock.through        = tick;
    if (!show || tick - before > 4)
        return;
    const bool weapon = c == Category::Weapons && !net.weaponUid;
    const bool dust   = vr_weapondrop_particles.value && hasDust(c, e, net);
    if (!weapon && !dust)
        return;
    // Map weapons get their regular quarter-second sparkle even with drop dust off.
    // The old prop think rolled one in five, usually 36 to 45 times per second.
    const za::U32 phase = hashU32(static_cast<za::U32>(num));
    const auto    emit  = [&](bool regular, za::U32 seed)
    {
        glm::vec3 at = geom::vec(e.msg_origins[0]);
        if (!regular && !resting)
        {
            if (!worldtrace::isLiquid(worldtrace::clientLiquidContents(at)))
                return;
        }
        // Uncentred classic models have their origin at the base.
        if (!regular && e.model->type == mod_alias && !net.spin && !net.weaponUid)
        {
            glm::vec3 lo, hi;
            if (held::drawnBox(num, lo, hi))
                at += held::axesFromAngles(e.msg_angles[0], false) * ((lo + hi) * 0.5f);
        }
        particles::burst(at, glm::vec3{0.f}, particles::Preset::GunPickup, 1, seed);
#ifndef QVR_NO_TESTS
        ++(regular ? fx.weapons : fx.drops);
        fx.fingerprint ^= seed;
#endif
    };
    for (za::U32 t = before; t != tick; ++t)
    {
        const za::U32 event = t + phase;
        if (weapon && event % 10 == 0)
            emit(true, hashU32(event ^ 0x5745504eu));
        if (dust)
        {
            const za::U32 draw = hashU32(event);
            if (draw % 5 == 0)
                emit(false, hashU32(draw));
        }
    }
}

// Once a frame: the things to pick up in view, whether each rests (its fade).
void update(const SeatCtx& ctx, LootbeamsState& state)
{
    auto& s = state;
    s.beams.clear();
    state.counts     = Counts{};
    const double now = ctx.client().time;
    if (now < state.lastTime)
    {
        s.tracks.clear(); // a new map, a loaded game
    }
    const float dt     = static_cast<float>(za::clamp(now - za::max(state.lastTime, 0.0), 0.0, 0.1));
    state.lastTime     = now;
    const bool beams   = vr_lootbeams.value != 0.f;
    const bool pickups = (ctx.client().protocolflags & PRFL_QUAKEVR_CLIENT_FX) != 0;
    if ((!beams && !pickups) || !ctx.hasWorld() || !ctx.entities() || ctx.client().num_entities <= 0)
    {
        return;
    }
    QVR_PROFILE("loot beams");
    if (static_cast<int>(s.tracks.size()) < ctx.client().num_entities)
    {
        s.tracks.resize(static_cast<za::SizeT>(ctx.client().num_entities));
    }
    auto& clocks = sparkles.get().clocks;
    if (pickups && clocks.size() < s.tracks.size())
        clocks.resize(s.tracks.size());
    const za::U32 tick       = static_cast<za::U32>(za::max(0.0, ctx.client().mtime[0]) * 40.0);
    const float   settle     = za::max(vr_lootbeam_settle.value, 0.f);
    const float   fadeIn     = za::max(vr_lootbeam_fade_in.value, 0.01f);
    const float   magMin     = za::max(vr_lootbeam_mag_min.value, 0.f);
    const float   saturation = za::clamp(vr_lootbeam_saturation.value, 0.f, 1.f);
    for (int i = 0; i < ctx.visibleCount(); i++)
    {
        const entity_t* e = ctx.visible(i);
        if (!e || !e->model || e < ctx.entities() || e >= ctx.entities() + ctx.client().num_entities)
        {
            continue;
        }
        const int num = static_cast<int>(e - ctx.entities());
        if (num <= ctx.client().maxclients || num == ctx.client().viewentity || view::find(e))
        {
            continue; // a player, or drawn by the view (in a hand, a holster)
        }
        const client::EntityVr* net = client::entityVr(num);
        const Category          c   = classify(*e, net);
        if (c == Category::None)
        {
            continue;
        }
        const bool beam = beams && categoryOn[static_cast<int>(c)]->value != 0.f;
        if (!beam && (!pickups || !net || c == Category::Mags))
            continue;
        Track&          t = s.tracks[static_cast<za::SizeT>(num)];
        const glm::vec3 origin{e->origin[0], e->origin[1], e->origin[2]};
        if (t.model != e->model || t.seen < 0.0 || now - t.seen > forgetAfter)
        {
            // Seen afresh (come into view, or a new thing): at rest unless it moves, fading in.
            t = Track{e->model, origin, now - static_cast<double>(settle) - 1.0, now, 0.f};
        }
        t.seen = now;
        if (glm::distance(origin, t.anchor) > moveSlack)
        {
            t.anchor  = origin;
            t.movedAt = now;
        }
        bool show = true;
        if (net && net->loot >= 0 && (net->loot & 0x80))
        {
            show = false; // carried in a hand
            state.counts.carried += beam;
        }
        if (show && c == Category::Weapons && net && net->depleted && vr_enemy_weapon_depleted_loot.value == 0.f)
        {
            show = false; // a spent enemy gun: never fired again
            state.counts.spentGuns += beam;
        }
        if (pickups && net && c != Category::Mags)
            sparkle(*e, num, c, *net, tick, show, now - t.movedAt >= 0.1);
        if (!beam)
            continue;
        if (show && c == Category::Mags && net && net->loot >= 0 && (net->loot & 127) != 127 &&
            static_cast<float>(net->loot & 127) / 100.f <= magMin)
        {
            show = false; // empty, or nearly
            state.counts.emptyMags++;
        }
        const bool rested = now - t.movedAt >= static_cast<double>(settle);
        if (show && !rested)
        {
            state.counts.moving++;
        }
        const float target = show && rested ? 1.f : 0.f;
        t.alpha = t.alpha < target ? za::min(target, t.alpha + dt / fadeIn) : za::max(target, t.alpha - dt / fadeOutTime);
        if (t.alpha <= 0.001f)
        {
            continue;
        }
        Beam b{};
        b.toolgun = c == Category::Weapons && ZA_STRSTR(e->model->name, toolgunModel) != nullptr;
        // A reloadable gun with its magazine empty (or out): its own hue, so it is known to need ammo before it is grabbed.
        b.emptyGun      = !b.toolgun && c == Category::Weapons && net && !net->depleted && net->clipSize > 0 &&
                          net->clip <= 0 && ctx.client().stats[protocol::STAT_QVR_RELOADMODE] != 0 &&
                          vr_lootbeam_hue_weapons_empty.value >= 0.f;
        const float hue = (b.toolgun    ? &vr_lootbeam_hue_toolgun
                           : b.emptyGun ? &vr_lootbeam_hue_weapons_empty
                                        : categoryHue[static_cast<int>(c)])
                              ->value;
        lootbeamsPlace(*e, num, b);
        b.color       = hsv(hue, saturation, 1.f);
        b.alpha       = t.alpha;
        b.lengthScale = b.toolgun ? za::max(vr_lootbeam_toolgun_length.value, 0.f) : 1.f;
        b.num         = num;
        b.category    = c;
        s.beams.pushBack(b);
        state.counts.drawn[static_cast<int>(c)]++;
        state.counts.toolguns += b.toolgun ? 1 : 0;
        state.counts.emptyGuns += b.emptyGun ? 1 : 0;
    }

    if (vr_lootbeam_debug.value != 0.f && realtime >= state.printedAt + 1.0)
    {
        state.printedAt = realtime;
        Con_Printf(
            "lootbeams: %d drawn (weapons %d mags %d ammo %d health %d armor %d powerups %d keys %d backpacks %d), "
            "carried %d, moving %d, empty mags %d, spent enemy guns %d\n",
            static_cast<int>(s.beams.size()),
            state.counts.drawn[0],
            state.counts.drawn[1],
            state.counts.drawn[2],
            state.counts.drawn[3],
            state.counts.drawn[4],
            state.counts.drawn[5],
            state.counts.drawn[6],
            state.counts.drawn[7],
            state.counts.carried,
            state.counts.moving,
            state.counts.emptyMags,
            state.counts.spentGuns);
    }
}

void pushQuad(za::Vector<gfx::Vertex>& out, const glm::vec3 (&p)[4], const glm::vec2 (&uv)[4], const glm::vec4 (&c)[4])
{
    for (const int i : {0, 1, 2, 0, 2, 3})
    {
        out.pushBack({p[i], uv[i], c[i]});
    }
}

// A beam's vertices for the view at `eye` (camera `right`, `up`): a pillar of light (appendPillar) from the lowest
// point of the thing's drawn bounds, its flare round their middle, fading near the eye and far away.
void appendBeam(za::Vector<gfx::Vertex>& out,
                const Beam&              b,
                const glm::vec3&         eye,
                const glm::vec3&         right,
                const glm::vec3&         up,
                float                    length,
                float                    half,
                float                    opacity,
                float                    m2u)
{
    glm::vec3 toEye      = eye - b.base;
    toEye.z              = 0.f;
    const float across   = glm::length(toEye);
    float       fade     = b.alpha * opacity;
    const float nearFade = za::max(vr_lootbeam_near.value, 0.f) * m2u;
    if (nearFade > 0.f)
    {
        fade *= za::clamp((across - nearFade * 0.5f) / (nearFade * 0.5f), 0.f, 1.f);
    }
    const float farFade = za::max(vr_lootbeam_far.value, 0.f) * m2u;
    if (farFade > 0.f)
    {
        fade *= za::clamp((farFade - glm::distance(eye, b.base)) / (farFade * 0.25f), 0.f, 1.f);
    }
    if (fade <= 0.002f)
    {
        return;
    }
    appendPillar(out,
                 {.base = b.base, .flare = b.middle, .color = b.color, .light = fade, .length = length, .half = half},
                 eye,
                 right,
                 up);
}
} // namespace

void appendPillar(za::Vector<gfx::Vertex>& out, const Pillar& b, const glm::vec3& eye, const glm::vec3& right, const glm::vec3& up)
{
    glm::vec3 toEye        = eye - b.base;
    toEye.z                = 0.f;
    const float     across = glm::length(toEye);
    const float     length = b.length, half = b.half, fade = b.light;
    const glm::vec3 side = across > 0.01f ? glm::vec3{-toEye.y, toEye.x, 0.f} / across : right;

    // The rows up the beam: their heights (shares of its length) and brightness.
    constexpr float rowAt[4]      = {-0.04f, 0.06f, 0.4f, 1.f};
    constexpr float rowLight[4]   = {0.f, 1.f, 0.35f, 0.f};
    constexpr float shellWidth[2] = {1.f, 3.f};
    constexpr float shellLight[2] = {1.f, 0.35f};
    for (int shell = 0; shell < 2; shell++)
    {
        const glm::vec3 w = side * (half * shellWidth[shell]);
        for (int row = 0; row < 3; row++)
        {
            const glm::vec3 lo = b.base + glm::vec3{0.f, 0.f, rowAt[row] * length};
            const glm::vec3 hi = b.base + glm::vec3{0.f, 0.f, rowAt[row + 1] * length};
            const glm::vec4 cl0{b.color, rowLight[row] * shellLight[shell] * fade};
            const glm::vec4 cl1{b.color, rowLight[row + 1] * shellLight[shell] * fade};
            const glm::vec3 p[4]{lo - w, hi - w, hi + w, lo + w};
            const glm::vec2 uv[4]{{-1.f, 0.f}, {-1.f, 0.f}, {1.f, 0.f}, {1.f, 0.f}};
            const glm::vec4 c[4]{cl0, cl1, cl1, cl0};
            pushQuad(out, p, uv, c);
        }
    }
    // The flare: a soft disc facing the eye, round the thing's middle (mostly behind it: a glow round its edges).
    const float     r  = half * 4.f;
    const glm::vec3 rx = right * r;
    const glm::vec3 ry = up * r;
    const glm::vec4 fc{b.color, 0.6f * fade};
    const glm::vec3 p[4]{b.flare - rx - ry, b.flare - rx + ry, b.flare + rx + ry, b.flare + rx - ry};
    const glm::vec2 uv[4]{{-1.f, -1.f}, {-1.f, 1.f}, {1.f, 1.f}, {1.f, -1.f}};
    const glm::vec4 c[4]{fc, fc, fc, fc};
    pushQuad(out, p, uv, c);
}

namespace
{

// A line from `a` to `b` as a thin quad facing the eye.
void appendLine(za::Vector<gfx::Vertex>& out,
                const glm::vec3&         a,
                const glm::vec3&         b,
                const glm::vec3&         eye,
                float                    half,
                const glm::vec4&         color)
{
    const glm::vec3 d    = b - a;
    glm::vec3       side = glm::cross(d, eye - (a + b) * 0.5f);
    if (glm::length(side) < 1e-4f)
    {
        return;
    }
    side = glm::normalize(side) * half;
    const glm::vec3 p[4]{a - side, b - side, b + side, a + side};
    const glm::vec2 uv[4]{{0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}, {0.f, 0.f}};
    const glm::vec4 c[4]{color, color, color, color};
    pushQuad(out, p, uv, c);
}

// vr_lootbeam_debug: each beam's drawn bounds (yellow), its entity's origin (red cross) and the beam's foot (green cross).
void appendDebug(za::Vector<gfx::Vertex>& out, const Beam& b, const glm::vec3& eye)
{
    constexpr float half = 0.35f;
    constexpr int   edges[12][2] =
        {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3}, {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
    for (const auto& ed : edges)
    {
        appendLine(out, b.corners[ed[0]], b.corners[ed[1]], eye, half, glm::vec4{1.f, 0.9f, 0.1f, 1.f});
    }
    const auto cross = [&](const glm::vec3& at, const glm::vec4& col)
    {
        for (int ax = 0; ax < 3; ax++)
        {
            glm::vec3 d{0.f};
            d[ax] = 3.f;
            appendLine(out, at - d, at + d, eye, half, col);
        }
    };
    cross(b.origin, glm::vec4{1.f, 0.1f, 0.1f, 1.f});
    cross(b.base, glm::vec4{0.1f, 1.f, 0.1f, 1.f});
}

// vr_lootbeams_report: this frame's beams (entity, category, model, fade, where) and the counts.
void lootbeamsReport_f()
{
    const auto  ctx   = seat::currentCtx({});
    const auto& state = perView.get(ctx);
    const auto& s     = state;
    for (const Beam& b : s.beams)
    {
        if (!ctx.entities() || b.num <= 0 || b.num >= ctx.client().num_entities)
            continue;
        const entity_t&         e   = ctx.entities()[b.num];
        const client::EntityVr* net = client::entityVr(b.num);
        // (A local game's edict: who carries it, as the server sees it.)
        const int carrier = qvr::seatobs::fixture().carrierOf(b.num);
        Con_Printf("lootbeam %d %s %s fade %.2f at %.0f %.0f %.0f (server's byte %d, carried by %d)",
                   b.num,
                   categoryNames[static_cast<int>(b.category)],
                   e.model ? e.model->name : "?",
                   static_cast<double>(b.alpha),
                   static_cast<double>(b.base.x),
                   static_cast<double>(b.base.y),
                   static_cast<double>(b.base.z),
                   net ? net->loot : -1,
                   carrier);
        if (b.toolgun)
        {
            Con_Printf(" toolgun: hue %.0f, length x%.2f",
                       static_cast<double>(vr_lootbeam_hue_toolgun.value),
                       static_cast<double>(b.lengthScale));
        }
        if (b.category == Category::Weapons && net)
        {
            Con_Printf(" clip %d/%d%s, colour %.2f %.2f %.2f",
                       net->clip,
                       net->clipSize,
                       b.emptyGun ? " EMPTY" : "",
                       static_cast<double>(b.color.r),
                       static_cast<double>(b.color.g),
                       static_cast<double>(b.color.b));
        }
        Con_Printf("\n");
    }
#ifndef QVR_NO_TESTS
    const auto& fx = sparkles.get();
    Con_Printf("pickupfx: drops=%u weapons=%u hash=%08x\n", fx.drops, fx.weapons, fx.fingerprint);
#endif
    const Counts& n = state.counts;
    Con_Printf(
        "lootbeams: %d drawn (weapons %d mags %d ammo %d health %d armor %d powerups %d keys %d backpacks %d), "
        "carried %d, moving %d, empty mags %d, spent enemy guns %d, toolguns %d, empty guns %d\n",
        static_cast<int>(s.beams.size()),
        n.drawn[0],
        n.drawn[1],
        n.drawn[2],
        n.drawn[3],
        n.drawn[4],
        n.drawn[5],
        n.drawn[6],
        n.drawn[7],
        n.carried,
        n.moving,
        n.emptyMags,
        n.spentGuns,
        n.toolguns,
        n.emptyGuns);
}
} // namespace

#ifndef QVR_NO_TESTS
bool checkSeats(const SeatCtx& a, const SeatCtx& b)
{
    auto&        first  = perView.get(a);
    auto&        second = perView.get(b);
    const double old    = first.lastTime;
    const double other  = second.lastTime;
    first.lastTime      = other + 1.0;
    const bool separate = second.lastTime == other && &first.beams != &second.beams && &first.tracks != &second.tracks;
    first.lastTime      = old;
    return separate;
}
#endif
void init()
{
    Cmd_AddCommand("vr_lootbeams_report", lootbeamsReport_f);
}

void frame(const SeatStep& own)
{
    update(own.ctx(), perView.get(own.ctx()));
}

void drawTranslucent()
{
    if (portals::viewing())
        return;
    const auto  ctx = seat::currentCtx({});
    const auto& s   = perView.get(ctx);
    if (s.beams.empty() || vr_lootbeams.value == 0.f)
    {
        return;
    }
    QVR_GPU_PROFILE("loot beams");
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    const float m2u     = units::metresToUnits();
    const float length  = za::max(vr_lootbeam_length.value, 0.f) * m2u;
    const float half    = za::max(vr_lootbeam_thickness.value, 0.f) * m2u * 0.5f;
    const float opacity = za::clamp(vr_lootbeam_opacity.value, 0.f, 1.f);
    if (length <= 0.f || half <= 0.f || opacity <= 0.f)
    {
        return;
    }
    za::Vector<gfx::Vertex>& out = lootbeamsScratch.triangles;
    out.clear();
    out.reserve(s.beams.size() * 42);
    for (const Beam& b : s.beams)
    {
        appendBeam(out, b, eye, right, up, length * b.lengthScale, half, opacity, m2u);
    }
    if (!out.empty())
    {
        gfx::draw(out,
                  gfx::sceneViewProjection(),
                  gfx::State{.shade = gfx::Shade::SoftEdge, .blend = gfx::Blend::Additive, .depthTest = true, .depthWrite = false});
    }
    if (vr_lootbeam_debug.value != 0.f)
    {
        out.clear();
        for (const Beam& b : s.beams)
        {
            appendDebug(out, b, eye);
        }
        if (!out.empty())
        {
            gfx::draw(out,
                      gfx::sceneViewProjection(),
                      gfx::State{.shade      = gfx::Shade::Color,
                                 .blend      = gfx::Blend::Additive,
                                 .depthTest  = false,
                                 .depthWrite = false});
        }
    }
}

} // namespace qvr::lootbeams
