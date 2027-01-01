// A bounded set of scars on static surfaces. A pellet touches memory only. Once a frame, a threshold crossing
// can submit one real cut to the same worker pipeline as rockets. No world edits while the game traces a volley.
#include "vr_breach.hpp"
#include "q_types.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "strl_fn.h"
#include "vr_blastcarve.hpp"
#include "vr_carve_view.hpp"
#include "vr_carveperf.hpp"
#include "vr_entref.hpp"
#include "vr_files.hpp"
#include "vr_geom.hpp"
#include "vr_physsound.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"
#include "vr_shared_world.hpp"
#include "vr_svstatus.hpp"
#include "vr_trace_server.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>
#include <glm/common.hpp>

namespace qvr::breach
{
namespace
{
using blastcarve::Material;
constexpr int   capacity     = 128;
constexpr int   backlog      = 3; // leave room for rockets and the drill
constexpr float thresholds[] = {0.f, 38.f, 86.f, 158.f};

struct Scar
{
    glm::vec3     at{}, normal{};
    float         work{}, depth{}, radius{};
    int           stage{};
    brushes::Face face;
};

struct Shot
{
    Weapon    weapon{};
    EntRef    shooter;
    glm::vec3 at{}, dir{};
    float     damage{}, power{}, distance{};
};

struct Spot : Scar
{
    double   nextSound{}, retryAt{};
    int      retries{};
    unsigned used{};
    bool     dirty{}, busy{};
    Shot     last, cutting;
    int      goal{};
    bool     exit{};
    unsigned generation{};
    Material material{};
    float    size{}, resist{};

    void lookup()
    {
        const unsigned gen = geomodtex::generation();
        if (resist && generation == gen)
            return;
        const auto marks = geomodtex::marksOf(face.texture);
        generation       = gen;
        material         = blastcarve::materialOf(face.texture, marks);
        size             = za::clamp(marks.size, 0.f, 2.f);
        resist           = za::max(0.05f, marks.resist);
    }
};

struct World
{
    Spot     spots[capacity]{};
    unsigned serial{};
    int      high{}, next{};
    bool     dirty{};
    Stats    counts;
};
seat::SharedWorld<World, seat::Replication::Authoritative> world{"weapon scars"};

bool enabled()
{
    return progs::serverReady() && vr_geomod_impacts.value != 0.f && geomod::enabled();
}

bool wall(edict_t* target, const glm::vec3& at)
{
    if (!target || target->free || target->v.takedamage)
        return false;
    const int num = NUM_FOR_EDICT(target);
    if (!num)
        return true;
    if (static_cast<int>(target->v.solid) != SOLID_BSP)
        return false;
    const auto id = brushes::ofEntityAt(num, at);
    if (id)
    {
        const auto* brush = brushes::find(id);
        return brush && !geomod::isUncarvable(brush->group);
    }
    return geomod::carvableEntity(num);
}

Spot* findSpot(const glm::vec3& at, const glm::vec3& n)
{
    brushes::Face face;
    char          texture[16]{};
    const auto surface = [&] { return texture[0] || geomod::textureAt(glm::dvec3{at}, glm::dvec3{n}, texture, &face); };
    World&     w       = world.get();
    Spot*      nearest = nullptr;
    Spot*      oldest  = nullptr;
    float      best    = 1e9f;
    for (int i = 0; i < w.high; ++i)
    {
        Spot& s = w.spots[i];
        if (!s.used)
        {
            oldest = &s;
            continue;
        }
        // Prefer a free slot, then an old surface mark, then an old pit. Never reuse
        // a slot while it belongs to a pending cut or a volley waiting for its turn.
        if (w.high == capacity && !s.busy && !s.dirty && (!oldest || oldest->used))
        {
            if (!oldest || (bool(s.stage) != bool(oldest->stage) ? !s.stage : s.used < oldest->used))
                oldest = &s;
        }
        const auto  delta = at - s.at;
        const float plane = glm::dot(delta, s.normal);
        // After the first bite, a hit on the back of the pit still belongs to the original mouth.
        if (plane > 1.f || plane < -s.depth - 1.f || glm::dot(n, s.normal) < (s.stage ? 0.28f : 0.95f))
            continue;
        const float reach = za::max(10.f, s.radius);
        const float d2    = glm::dot(delta, delta);
        if (d2 - plane * plane <= reach * reach && d2 < best)
        {
            // A board and its steel trim can share a plane. Only merge fresh surface
            // hits on the same texture. Keep the angled rim and back of a pit with
            // the original face even when they expose a different inside texture.
            if (plane >= -0.125f && d2 > 0.0001f && glm::dot(n, s.normal) > 0.99f &&
                (!surface() || q_strcasecmp(texture, s.face.texture)))
                continue;
            nearest = &s;
            best    = d2;
        }
    }
    if (nearest)
        return nearest;
    if (!oldest && w.high == capacity)
        return nullptr;
    if (!surface())
        return nullptr;
    if (!oldest)
        oldest = &w.spots[w.high++];
    *oldest        = {};
    oldest->at     = at;
    oldest->normal = n;
    oldest->face   = face;
    ++w.counts.spots;
    return oldest;
}

float efficiency(Weapon weapon, Material m)
{
    if (m == Material::Glass)
        return 3.5f;
    switch (weapon)
    {
        case Weapon::Axe:
            return m == Material::Wood ? 1.95f : m == Material::Metal ? 0.35f : 0.8f;
        case Weapon::Blade:
            return m == Material::Wood ? 1.05f : 0.42f;
        case Weapon::Blunt:
            return m == Material::Wood || m == Material::Dirt ? 0.72f : 0.30f;
        case Weapon::Nail:
        case Weapon::SuperNail:
            return 1.35f;
        default:
            return 1.f;
    }
}

// Probe back toward the impact from *near to far*. Stop at the first exposed back face, even when another
// wall is in range. Pass no entity: passing edict 0 would skip world-owned promoted brushes.
// This only sizes a proposed tool. No shot crosses until collision confirms the actual edit.
float exitDepth(const glm::vec3& at, const glm::vec3& dir, float depth)
{
    for (float d = 1.5f;; d += 1.f)
    {
        const float distance = za::min(d, depth + 0.5f);
        const auto  sample   = at + dir * distance;
        if (worldtrace::contents(sample) == CONTENTS_SOLID)
        {
            if (distance >= depth + 0.5f)
                return 0.f;
            continue;
        }
        const auto tr = worldtrace::serverLine(sample, at - dir, nullptr);
        if (!tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
        {
            const float thick = glm::dot(geom::vec(tr.endpos) - at, dir);
            if (thick > 0.25f && thick <= depth && glm::dot(geom::vec(tr.plane.normal), dir) > 0.25f)
                return thick + 0.5f;
            return 0.f;
        }
        if (distance >= depth + 0.5f)
            return 0.f;
    }
}

void request(Spot& s, int index)
{
    s.dirty = false;
    s.lookup();
    const auto  mat  = vr_blastmat.value ? s.material : Material::Unknown;
    const float size = vr_blastmat.value ? s.size : 1.f;
    if (size <= 0.f)
        return;

    const bool bore   = s.last.power > 0.f;
    const bool narrow = s.last.weapon == Weapon::Nail || s.last.weapon == Weapon::SuperNail ||
                        s.last.weapon == Weapon::Lightning;
    const bool chop   = s.last.weapon == Weapon::Axe || s.last.weapon == Weapon::Blade;
    int        stage  = bore ? 1 : 0;
    while (stage < 3 && s.work >= thresholds[stage + 1])
        ++stage;
    if (stage <= s.stage && !bore)
        return;
    // The width at the mouth and the depth into the material are intentionally independent.
    constexpr float wide[]  = {0.f, 7.f, 14.f, 23.f};
    constexpr float deep[]  = {0.f, 3.f, 8.f, 21.f};
    constexpr float pin[]   = {0.f, 3.f, 6.f, 10.f};
    constexpr float shaft[] = {0.f, 6.f, 15.f, 30.f};
    const float     scale   = mat == Material::Glass          ? 1.45f
                              : chop && mat == Material::Wood ? (stage == 3 ? 1.4f : 1.18f)
                                                              : 1.f;
    // Keep the first bite and penetration depth. Only later pellet volleys widen more slowly.
    const float spread = s.last.weapon == Weapon::Pellet && stage > 1 ? 0.6f : 1.f;
    const float radius = za::clamp((narrow ? pin[stage] : wide[stage]) * size * scale * spread, 2.f, 32.f);
    float       depth  = za::clamp(za::max(narrow ? shaft[stage] : deep[stage], s.last.power) * size, 1.f, 40.f);
    if (s.stage)
        depth = za::max(depth, s.depth + 3.f);
    if (!narrow || glm::dot(s.last.dir, s.normal) > -0.5f)
        s.last.dir = -s.normal;
    // A previous pit cannot make a thin wall stronger. A piercing hit tests the solid
    // left from its *own* contact, even between stages. In a blind pit we still take
    // only one bite per threshold. Keep the tool on the firing line through the old mouth.
    const float air = bore ? za::max(0.f, glm::dot(s.last.at - s.at, s.normal) / glm::dot(s.last.dir, s.normal)) : 0.f;
    const auto  mouth = bore ? s.last.at - s.last.dir * air : s.at;
    const float reach = stage > s.stage ? za::max(depth - air, s.last.power * size) : s.last.power * size;
    const float exit  = exitDepth(mouth + s.last.dir * air, s.last.dir, za::min(40.f, reach));
    if (stage == s.stage && exit <= 0.f)
        return;
    s.exit = exit > 0.f;
    if (s.exit)
        depth = exit + air;
    else if (s.normal.z >= 0.7f && radius >= 16.f)
        depth = za::min(depth, 16.f); // a blind, player-sized pit stays below step height
    s.goal              = stage;
    const auto material = vr_geomod_fractures.value ? mat : Material::Unknown;
    auto       tool     = blastcarve::chip(glm::dvec3{mouth},
                                           glm::dvec3{s.normal},
                                           glm::dvec3{s.last.dir},
                                           radius,
                                           depth,
                                           s.exit,
                                           vr_geomod_roughness.value,
                                           material,
                                           s.face);
    // A long split can reach well beyond the nominal impact radius. Match the
    // next blow on its exposed rim to this wound, including after a reload.
    const auto newRadius = za::min(32.f, static_cast<float>(tool.shape.radius));
    const auto outcome   = blastcarve::wound(ZA_MOVE(tool), index);
    if (outcome == blastcarve::Outcome::Full)
    {
        // Retain the published mouth and accumulated hit. A busy queue or a
        // full brush reserve shouldn't erase the material or depth.
        s.goal = s.stage;
        // A permanently exhausted reserve must not pin every spot or send a
        // piercing shot long after the volley. A fresh hit can still promote it.
        if (++s.retries > 3)
        {
            s.last    = {};
            s.retryAt = 0.0;
            return;
        }
        s.retryAt = svstatus::local().mapTime + 0.15;
        s.dirty = world.get().dirty = true;
        return;
    }
    if (outcome == blastcarve::Outcome::Queued)
    {
        s.radius  = newRadius;
        s.retryAt = 0.0;
        s.at      = mouth;
        s.busy    = true;
        s.cutting = s.last;
        s.last    = {};
        ++world.get().counts.queued;
    }
    else
    {
        refused(index);
    }
}
} // namespace

void hit(Weapon           weapon,
         edict_t*         owner,
         edict_t*         target,
         const glm::vec3& at,
         const glm::vec3& normal,
         const glm::vec3& direction,
         float            damage,
         bool             quad,
         float            priorTravel)
{
    if (!(damage > 0.f) || !enabled() || !owner || owner->free || glm::dot(normal, normal) < 0.9f)
        return;
    // Scripted lightning, reflected world beams and nail traps use these weapon paths too.
    // Only combatants can wear away a wall. A looping map effect must not excavate a level.
    const int flags = static_cast<int>(owner->v.flags);
    if (!(flags & (FL_CLIENT | FL_MONSTER)) || !wall(target, at))
        return;
    Spot* spot = findSpot(at, normal);
    if (!spot)
        return;
    Spot& s = *spot;
    s.lookup();
    const bool  materials = vr_blastmat.value != 0.f;
    const auto  m         = materials ? s.material : Material::Unknown;
    const float scale     = materials ? blastcarve::materialScale(m) / s.resist : 1.f;
    if (scale <= 0.f || (materials && s.size <= 0.f))
        return;
    const bool  monster = (flags & FL_MONSTER) != 0;
    const float force   = damage * (quad ? 2.f : 1.f) * (monster ? 0.65f : 1.f) * scale;
    const float points  = za::min(200.f, force * efficiency(weapon, m));
    auto&       w       = world.get();
    s.used              = ++w.serial;
    s.retries           = 0;
    ++w.counts.hits;
    const bool pin = weapon == Weapon::Nail || weapon == Weapon::SuperNail || weapon == Weapon::Lightning;
    const auto dir = pin && glm::dot(direction, direction) > 0.0001f ? glm::normalize(direction) : -s.normal;
    const bool powerful = weapon == Weapon::SuperNail || weapon == Weapon::Lightning || (quad && weapon == Weapon::Nail);
    const bool  canBore = powerful && vr_geomod_penetration.value && glm::dot(s.normal, dir) < -0.5f;
    const float power   = canBore ? za::min(force * (weapon == Weapon::Lightning ? 0.74f : 1.f), 36.f) : 0.f;

    // A volley has one cut. Centre its first bite on the pellets' weighted mean, or on
    // the actual penetrating round. A later pellet cannot deflect it or steal credit.
    const bool take = !s.dirty || power >= s.last.power;
    if (!s.stage && !s.busy && take)
    {
        const auto delta = at - s.at;
        s.at = canBore ? at : s.at + (delta - s.normal * glm::dot(delta, s.normal)) * (points / (s.work + points));
    }
    s.work = za::min(200.f, s.work + points);
    // One positional sound per volley on this patch, even before a cut is due.
    const bool melting = m == Material::Metal && weapon == Weapon::Lightning;
    if (m == Material::Wood || melting)
    {
        const double now = svstatus::local().mapTime;
        if (now >= s.nextSound)
        {
            const int stage = (s.work >= thresholds[1]) + (s.work >= thresholds[2]) + (s.work >= thresholds[3]);
            physsound::wallDamage(at, melting, stage);
            s.nextSound = now + (melting ? 0.09 : 0.045);
        }
    }
    if (!take || s.goal == 3 || (!canBore && s.work < thresholds[s.goal + 1]))
        return;
    s.last = {weapon, EntRef{owner}, at, dir, damage, power, weapon == Weapon::Lightning ? priorTravel + glm::length(direction) : 0.f};
    s.dirty = w.dirty = true;
}

void submit(bool flush)
{
    auto& w = world.get();
    if (!w.dirty)
        return;
    if (!enabled())
    {
        w.dirty = false;
        for (Spot& s : w.spots)
            s.dirty = false;
        return;
    }
    if (!flush && blastcarve::pending() >= backlog)
        return;
    const progs::ServerVm vm;
    QVR_CARVE_PERF(Blast);
    w.dirty = false;
    // Continue after the last attempt. A stream of shots into one blind pit
    // must not spend every frame's allowance while another player waits.
    for (int n = 0; n < w.high; ++n)
    {
        if (w.next >= w.high)
            w.next = 0;
        const int i = w.next++;
        if (!w.spots[i].dirty || w.spots[i].busy)
            continue;
        if (!flush && w.spots[i].retryAt > svstatus::local().mapTime)
        {
            w.dirty = true;
            continue;
        }
        request(w.spots[i], i);
        if (!flush)
        {
            w.dirty = true;
            return;
        }
    }
}

void refused(int index)
{
    world.get().spots[index] = {};
    ++world.get().counts.refused;
}

void published(int index, carveview::Burst& fx)
{
    using carveview::Effect;
    Spot& s      = world.get().spots[index];
    auto& counts = world.get().counts;
    ++counts.cuts;
    // A later volley can build toward the next threshold while this one is on a worker.
    s.busy = false;
    world.get().dirty |= s.dirty;
    s.stage           = s.goal;
    s.depth           = glm::length(fx.tip - s.at);
    counts.lastDepth  = s.depth;
    counts.lastRadius = fx.radius;
    const bool hot    = s.cutting.weapon == Weapon::Lightning;
    fx.effect         = hot ? Effect::Hot : Effect::Chip;
    if (s.exit)
    {
        const auto path = worldtrace::serverLine(s.at - s.cutting.dir, fx.tip, nullptr);
        if (!path.startsolid && !path.allsolid && path.fraction == 1.f)
        {
            ++counts.exits;
            fx.effect        = hot ? Effect::HotExit : Effect::Exit;
            const auto& shot = s.cutting;
            if (shot.power > 0.f && vr_geomod_penetration.value)
            {
                // In an older cavity the contact can be off centre. Continue on the actual
                // firing line, and only through the portion still solid when this round hit.
                const float travel  = glm::dot(fx.tip - shot.at, s.normal) / glm::dot(shot.dir, s.normal);
                auto*       shooter = shot.shooter.get();
                if (shooter && travel > 0.f && travel <= shot.power + 0.6f)
                {
                    const auto  exit     = shot.at + shot.dir * travel;
                    const auto  ray      = worldtrace::serverLine(shot.at - shot.dir * 0.25f, exit, nullptr);
                    const float residual = shot.damage * za::clamp(0.75f - 0.42f * travel / shot.power, 0.25f, 0.70f);
                    progs::syncGameTime();
                    if (!ray.startsolid && !ray.allsolid && ray.fraction == 1.f &&
                        qc::VR_ContinueShot(shooter, exit, shot.dir, residual, shot.weapon, shot.distance + travel))
                    {
                        ++counts.continued;
                        counts.lastDamage = residual;
                    }
                }
            }
        }
        s = {};
    }
    else if (s.stage == 3)
    {
        s = {};
    }
}

Stats stats()
{
    return world.get().counts;
}

void appendSaveLines(za::String& text)
{
    for (const Spot& s : world.get().spots)
    {
        if (!s.used)
            continue;
        text += va("// qvrworld scar %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %d %s %u",
                   s.at.x,
                   s.at.y,
                   s.at.z,
                   s.normal.x,
                   s.normal.y,
                   s.normal.z,
                   s.work,
                   s.depth,
                   s.radius,
                   s.stage,
                   s.face.texture,
                   s.used);
        // The pit may already have cut away its original face. Keep its texture frame
        // so the next split follows the same grain or mortar line after a reload.
        double frame[brushes::faceNumberCount];
        brushes::faceNumbers(s.face, frame);
        for (double d : frame)
            text += va(" %.17g", d);
        text += '\n';
    }
}

void restoreAfterLoad(const za::Vector<za::String>& lines)
{
    auto& w = world.get();
    mem::reconstruct(w);
    for (const auto& line : lines)
    {
        if (w.high == capacity)
            break;
        files::Words   in{line};
        za::StringView tag;
        if (!in.next(tag) || tag != "scar")
            continue;
        Scar       s{};
        za::String texture;
        int        used{};
        in >> s.at.x >> s.at.y >> s.at.z >> s.normal.x >> s.normal.y >> s.normal.z >> s.work >> s.depth >> s.radius >>
            s.stage >> texture >> used;
        const bool valid = in && used > 0 && !texture.empty() && texture.size() < sizeof(s.face.texture) &&
                           s.stage >= 0 && s.stage <= 2 && s.work > 0.f && s.work <= 200.f && s.depth >= 0.f &&
                           s.depth <= 50.f && s.radius >= 0.f && s.radius <= 32.f &&
                           glm::abs(glm::length(s.normal) - 1.f) < 0.001f && glm::length(s.at) < 1e6f;
        if (!valid)
            continue;
        double frame[brushes::faceNumberCount]{};
        bool   finite = true;
        for (double& d : frame)
            finite = finite && in.next(d) && glm::abs(d) < 1e9;
        if (!finite)
            continue;
        brushes::setFaceNumbers(s.face, frame);
        q_strlcpy(s.face.texture, texture.cStr(), sizeof(s.face.texture));
        Spot& spot               = w.spots[w.high++];
        static_cast<Scar&>(spot) = s;
        spot.goal                = s.stage;
        spot.used                = static_cast<unsigned>(used);
        w.serial                 = za::max(w.serial, spot.used);
    }
}
} // namespace qvr::breach
