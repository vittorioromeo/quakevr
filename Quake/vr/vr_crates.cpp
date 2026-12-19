// vr_crates.cpp -- wooden crates lying about the maps (their places), and what monsters can't see through; see
// vr_crates.hpp and docs/vr-port/archive/ROUND21.md, "Wooden crates". The models are Misc/quakevr/make_crates.py's; QC
// vr_crates.qc spawns them, breaks them and drops what they hold.

#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "cmd.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "vr_modelmetadata.hpp"
#include "vr_trace_server.hpp"
#include "vr_crates.hpp"
#include "vr_server_ctx.hpp"
#include "vr_api_content.h"
#include "cvars/vr_cvars_misc_d.hpp"

#include "vr_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "vr_debris.hpp"
#include "vr_held.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_srvrandom.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "vr_geom.hpp"


namespace qvr::crates
{
namespace
{

using debris::hashString;
using progs::fields;

// The crates' models and their half sizes (units, unscaled: make_crates.py's CRATES; the explosive boxes' size), and
// the barrel (make_crates.py's BARRELS: 22 across its belly's facets, 23 across their edges, 32 high; QC vr_barrel: a
// small crate in all but its shape). `kind`: QC's crate kind (1 small, 2 large).
struct CrateModel
{
    modelmeta::Id             id;
    [[nodiscard]] const char* name() const
    {
        return modelmeta::path(id);
    }
    glm::vec3 half;
    int       kind;
};
constexpr CrateModel models[] = {
    {modelmeta::Id::VrCrate1, {16.f, 16.f, 16.f}, 1},   // small (the small explosive box's size)
    {modelmeta::Id::VrCrate2, {20.f, 20.f, 24.f}, 2},   // large
    {modelmeta::Id::VrBarrel, {11.5f, 11.5f, 16.f}, 1}, // the barrel (upright: its axis the model's z)
};
constexpr int   barrelModel = 2;
constexpr float barrelBelly = 11.f; // units: its belly's facets from its axis (a lying barrel rests on one)
constexpr int   numModels   = static_cast<int>(za::getArraySize(models));
constexpr int   numSkins    = 3; // pine, brown, weathered

// Random numbers: a seed from the map's name, the same sequence at every load (vr_debris.cpp's).
struct Rng
{
    za::U64 s;
    za::U64 next()
    {
        za::U64 z = (s += 0x9E3779B97F4A7C15ull);
        z         = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z         = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }
    float uniform()
    {
        return static_cast<float>(next() >> 40) / static_cast<float>(1ull << 24);
    }
    float range(float a, float b)
    {
        return a + (b - a) * uniform();
    }
};

using geom::vec;

[[nodiscard]] trace_t sweepBox(vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int mode, edict_t* pass)
{
    return SV_Move(start, mins, maxs, end, mode, pass);
}

// The player's box (Quake's hull 1) from `a` to `b`, the level only.
[[nodiscard]] trace_t tracePlayer(const glm::vec3& a, const glm::vec3& b)
{
    vec3_t start{a.x, a.y, a.z}, end{b.x, b.y, b.z};
    vec3_t mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    return sweepBox(start, mins, maxs, end, MOVE_NOMONSTERS, qcvm->edicts);
}

[[nodiscard]] const qmodel_t* serverModel(const char* name)
{
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.model_precache[i], name))
        {
            return sv.models[i];
        }
    }
    return nullptr;
}

// A crate's size as drawn: its model's Size (Held Object Offsets).
[[nodiscard]] float sizeOf(int model)
{
    const qmodel_t* m = serverModel(models[model].name());
    return m ? props::drawnSize(m) : 1.f;
}

// A crate turned: its model's axes in the world (columns), and its half extents along the world's forward (its yaw),
// left and up. `face`: which of its six faces is up; its yaw about the vertical.
struct Orient
{
    glm::mat3 axes{1.f};
    float     yaw{0.f};
    float     hf{0.f}, hl{0.f}, hu{0.f};
    glm::vec3 fwd{1.f, 0.f, 0.f}, left{0.f, 1.f, 0.f};

    // Its half extent along the horizontal unit vector `d`.
    [[nodiscard]] float along(const glm::vec2& d) const
    {
        return za::abs(glm::dot(d, glm::vec2{fwd})) * hf + za::abs(glm::dot(d, glm::vec2{left})) * hl;
    }
};

[[nodiscard]] Orient orient(int model, int face, int forwardPick, float yawDeg)
{
    const glm::vec3 half = models[model].half * sizeOf(model);
    const int       ua   = face / 2;
    const float     us   = (face & 1) ? -1.f : 1.f;
    const int       fa   = (ua + 1 + (forwardPick & 1)) % 3;
    const float     fs   = (forwardPick & 2) ? -1.f : 1.f;
    glm::vec3       mUp{0.f}, mFwd{0.f};
    mUp[ua]               = us;
    mFwd[fa]              = fs;
    const glm::vec3 mLeft = glm::cross(mUp, mFwd);
    Orient          o;
    o.yaw         = yawDeg;
    const float y = glm::radians(yawDeg);
    o.fwd         = {za::cos(y), za::sin(y), 0.f};
    const glm::vec3 up{0.f, 0.f, 1.f};
    o.left = glm::cross(up, o.fwd);
    o.axes = glm::mat3{o.fwd, o.left, up} * glm::transpose(glm::mat3{mFwd, mLeft, mUp});
    o.hf   = half[fa];
    o.hl   = half[3 - ua - fa];
    o.hu   = half[ua];
    return o;
}

// A barrel turned (vr_crates_barrels): upright (`upsideDown`: on its other head), or lying on its side with its axis
// along `yawDeg`, rolled so that a facet of its belly rests on the floor (the model's x axis meets an edge
// between two: a 24th of a turn about its axis), its middle a facet's distance up (hu).
[[nodiscard]] Orient barrelOrient(bool lying, int upsideDown, float yawDeg)
{
    if (!lying)
    {
        return orient(barrelModel, 4 + (upsideDown & 1), 0, yawDeg);
    }
    Orient      o = orient(barrelModel, 0, 1, yawDeg); // the model's x up, its axis (z) level
    const float r = glm::radians(15.f);
    o.axes        = o.axes * glm::mat3{glm::vec3{za::cos(r), za::sin(r), 0.f},
                                       glm::vec3{-za::sin(r), za::cos(r), 0.f},
                                       glm::vec3{0.f, 0.f, 1.f}};
    o.hu          = barrelBelly * sizeOf(barrelModel);
    return o;
}

struct Placement
{
    int       model;
    int       skin;
    Orient    o;
    glm::vec3 centre;    // the box's middle (the model's origin)
    float     floorZ;    // what it stands on (the floor, or the crate under it's top)
    float     clearance; // open floor in front of it (units; a stacked one: its base's)
    int       below;     // the crate it stands on (-1: the floor)
    bool      corner;
    glm::vec2 out;      // the way out of the wall it stands by
    int       ringOpen; // of the 12 places round it the player fits (Planner::arcs; a stacked one: its base's)
};

za::Vector<Placement> placements;

// A crowbar lying on a crate's top (vr_crate_crowbar): the crate (the top one of a stack), its yaw, where on the top
// (-1 .. 1 of the room left along the top's forward and left: put fits it there by its drawn box).
struct CrowbarOn
{
    int   crate;
    float yaw;
    float u, v;
};
za::Vector<CrowbarOn> crowbars;
// A flare gun lying on a top (vr_crate_flaregun): as a crowbar's (QC vr_flaregun.qc); a crate may have both.
za::Vector<CrowbarOn> flareGuns;

// The crowbar just laid on a crate with both (putCrowbar: the crowbar first, then the flare gun beside it): the side of
// the top it takes.
struct SharedTop
{
    int   crate{-1};
    bool  alongLeft{false}; // which of the top's axes the two lie apart along (else its forward)
    float side{1.f};        // the crowbar's end of it
    float span{0.f};        // its width across it
};
SharedTop sharedTop;

// The last plan, kept for its key (debris::PlanKey: the map, the settings, the entities) for the session: a restart
// of the map plans the same crates. Another game directory drops it.
struct KeptPlan
{
    bool                  valid = false;
    za::U64               key   = 0;
    za::Vector<Placement> placements;
    za::Vector<CrowbarOn> crowbars;
    za::Vector<CrowbarOn> flareGuns;
    auto                  members()
    {
        return qvr::mem::list(valid, key, placements, crowbars, flareGuns);
    }
};
mem::Cache<KeptPlan> kept{"crates plan", mem::GameDirChange};

// The plan's checksum (vr_debug_crates, developer): the crates' models, skins, places and turns.
[[nodiscard]] unsigned layoutHash()
{
    za::U64 layout = 1469598103934665603ull;
    for (const Placement& p : placements)
    {
        const int q[5] = {p.model,
                          p.skin,
                          static_cast<int>(za::lround(p.centre.x * 8.f)),
                          static_cast<int>(za::lround(p.centre.y * 8.f)),
                          static_cast<int>(za::lround(p.o.yaw * 10.f))};
        for (const int v : q)
        {
            layout = (layout ^ static_cast<za::U32>(v)) * 1099511628211ull;
        }
    }
    return static_cast<unsigned>(layout ^ (layout >> 32));
}

// Rolls the crowbars on the crates' tops (after the plan): each top (a crate with none on it) at vr_crate_crowbar's
// chance, at most vr_crate_crowbar_max; a random way and place. Its own random numbers (from the map's name and
// vr_crates_seed): the crates' layout is the same whatever the chance.
void planCrowbars(za::U64 seed)
{
    crowbars.clear();
    const float chance = vr_crate_crowbar.value;
    const int   most   = static_cast<int>(za::max(vr_crate_crowbar_max.value, 0.f));
    if (chance <= 0.f || most <= 0)
    {
        return;
    }
    Rng              rng{seed ^ 0x6A09E667F3BCC909ull};
    za::Vector<bool> covered(placements.size(), false);
    for (const Placement& p : placements)
    {
        if (p.below >= 0)
        {
            covered[static_cast<za::SizeT>(p.below)] = true;
        }
    }
    for (za::SizeT i = 0; i < placements.size() && static_cast<int>(crowbars.size()) < most; i++)
    {
        // (Not on a barrel's round top, nor on a crate standing on a barrel: its weight off the middle tipped the crate.)
        const int under = placements[i].below;
        if (covered[i] || placements[i].model == barrelModel ||
            (under >= 0 && placements[static_cast<za::SizeT>(under)].model == barrelModel) || rng.uniform() >= chance)
        {
            continue;
        }
        const float yaw = rng.range(0.f, 360.f), u = rng.range(-1.f, 1.f), v = rng.range(-1.f, 1.f);
        crowbars.pushBack({static_cast<int>(i), yaw, u, v});
    }
}

// Rolls the flare guns on the tops: each top (a crate with none on it) at vr_crate_flaregun's chance, at most
// vr_crate_flaregun_max, whether or not a crowbar lies there (the two rolls are apart: both may pass); a random way and
// place, as the crowbars'. Its own random numbers (from the map's name and vr_crates_seed): the crates and the crowbars
// are the same whatever its chance.
void planFlareGuns(za::U64 seed)
{
    flareGuns.clear();
    const float chance = vr_crate_flaregun.value;
    const int   most   = static_cast<int>(za::max(vr_crate_flaregun_max.value, 0.f));
    if (chance <= 0.f || most <= 0)
    {
        return;
    }
    Rng              rng{seed ^ 0xBB67AE8584CAA73Bull};
    za::Vector<bool> covered(placements.size(), false);
    for (const Placement& p : placements)
    {
        if (p.below >= 0)
        {
            covered[static_cast<za::SizeT>(p.below)] = true;
        }
    }
    for (za::SizeT i = 0; i < placements.size() && static_cast<int>(flareGuns.size()) < most; i++)
    {
        // (A barrel's flat head: an upright one's, not a lying one's round side. Not on anything standing on a barrel:
        // as the crowbars, its weight off the middle tipped it.)
        const Placement& p     = placements[i];
        const bool       lying = p.model == barrelModel && za::abs(p.o.axes[2].z) < 0.5f;
        if (covered[i] || lying || (p.below >= 0 && placements[static_cast<za::SizeT>(p.below)].model == barrelModel) ||
            rng.uniform() >= chance)
        {
            continue;
        }
        const float yaw = rng.range(0.f, 360.f), u = rng.range(-1.f, 1.f), v = rng.range(-1.f, 1.f);
        flareGuns.pushBack({static_cast<int>(i), yaw, u, v});
    }
}

// Rejection reasons, counted for vr_debug_crates.
enum Reason
{
    RNoFloor,
    RUneven,
    RSolid,
    RLow,
    RLiquid,
    RBacked,
    RPassage,
    RSplits,
    REntity,
    RSpacing,
    RCount
};
constexpr const char* reasonNames[RCount] =
    {"no floor",
     "uneven or an edge",
     "in the level",
     "low ceiling",
     "liquid",
     "not against a wall",
     "would narrow a passage",
     "would part a way",
     "by an entity",
     "too near another crate"};

// A place at a wall's foot: a point of its bottom edge, the way out of the wall, along it.
struct Spot
{
    glm::vec3 at;
    glm::vec2 out, along;
};

// The fixed sight blockers (not Box3D's: an explosive box fixed in place), found once a server frame (sightBlocked).
struct SightCache
{
    double          time{-1.0};
    za::Vector<int> fixed;
    auto            members()
    {
        return qvr::mem::list(time, fixed);
    }
};
mem::Cache<SightCache> sightCache{"crates", mem::MapChange};

struct Planner
{
    Rng                          rng{0};
    za::Vector<debris::Obstacle> obstacles;
    int                          rejected[RCount]{};

    // The footprint's corners (inset) and its sides' middles, at height z.
    static void footprint(const Orient& o, const glm::vec3& c, float inset, glm::vec3 out[8])
    {
        const float     f = o.hf - inset, l = o.hl - inset;
        const glm::vec3 F = o.fwd * f, L = o.left * l;
        out[0] = c + F + L;
        out[1] = c + F - L;
        out[2] = c - F - L;
        out[3] = c - F + L;
        out[4] = c + F;
        out[5] = c - L;
        out[6] = c - F;
        out[7] = c + L;
    }

    // Whether crate `o` fits with its middle over `c` (x, y) standing at `floorZ` (a floor's: found under it and
    // checked flat, `onFloor`; or the crate under it's top). Nothing in its volume, no liquid, `headroom` open above.
    [[nodiscard]] bool fits(const Orient& o, glm::vec3 c, bool onFloor, float& floorZ, float headroom, int& reason)
    {
        if (onFloor)
        {
            const trace_t down = worldtrace::serverLine({c.x, c.y, floorZ + 6.f}, {c.x, c.y, floorZ - 6.f});
            if (down.fraction >= 1.f || down.startsolid || down.ent != qcvm->edicts || down.plane.normal[2] < 0.95f)
            {
                reason = RNoFloor;
                return false;
            }
            floorZ = down.endpos[2];
        }
        const float height = o.hu * 2.f;
        // Clear of the entities (their boxes grown by their margins): no traces, so first (a third of the rejected
        // spots were rejected here, after some 45 traces each: 150 ms of a big AD map's load; the same answer, every
        // test is needed to pass).
        if (!clearOfEntities(o, c, floorZ, height, reason))
        {
            return false;
        }
        if (onFloor)
        {
            glm::vec3 pts[8];
            footprint(o, {c.x, c.y, floorZ}, 1.f, pts);
            for (const glm::vec3& p : pts)
            {
                const trace_t t = worldtrace::serverLine(p + glm::vec3{0.f, 0.f, 4.f}, p - glm::vec3{0.f, 0.f, 4.f});
                if (t.fraction >= 1.f || t.startsolid || t.ent != qcvm->edicts ||
                    za::abs(t.endpos[2] - floorZ) > 1.5f || t.plane.normal[2] < 0.95f)
                {
                    reason = RUneven;
                    return false;
                }
            }
        }
        for (const float h : {2.f, height - 2.f})
        {
            const int inside = worldtrace::contents({c.x, c.y, floorZ + h});
            if (inside != CONTENTS_EMPTY)
            {
                if (vr_debug_crates.value >= 3)
                {
                    Con_Printf("crates: (%.0f %.0f %.0f) contents %d at %.0f up\n", c.x, c.y, floorZ, inside, h);
                }
                reason = inside == CONTENTS_SOLID ? RSolid : RLiquid;
                return false;
            }
        }
        // Nothing of the level in it: lines from its middle to its corners and sides, and round its edges, low, halfway
        // and high.
        for (const float h : {1.5f, height * 0.5f, height - 1.5f})
        {
            const glm::vec3 mid{c.x, c.y, floorZ + h};
            glm::vec3       pts[8];
            footprint(o, mid, 0.5f, pts);
            for (int k = 0; k < 8; k++)
            {
                if (worldtrace::serverLine(mid, pts[k]).fraction < 1.f ||
                    (k < 4 && worldtrace::serverLine(pts[k], pts[(k + 1) % 4]).fraction < 1.f))
                {
                    reason = RSolid;
                    return false;
                }
            }
        }
        // Open above: its middle and corners.
        glm::vec3 pts[8];
        footprint(o, {c.x, c.y, floorZ + 1.f}, 1.f, pts);
        for (int k = -1; k < 4; k++)
        {
            const glm::vec3 p = k < 0 ? glm::vec3{c.x, c.y, floorZ + 1.f} : pts[k];
            if (worldtrace::serverLine(p, p + glm::vec3{0.f, 0.f, height + headroom - 1.f}).fraction < 1.f)
            {
                reason = RLow;
                return false;
            }
        }
        return true;
    }

    // Clear of the entities (their boxes grown by their margins).
    [[nodiscard]] bool clearOfEntities(const Orient& o, const glm::vec3& c, float floorZ, float height, int& reason) const
    {
        const float rx = za::abs(o.fwd.x) * o.hf + za::abs(o.left.x) * o.hl;
        const float ry = za::abs(o.fwd.y) * o.hf + za::abs(o.left.y) * o.hl;
        for (const debris::Obstacle& ob : obstacles)
        {
            if (c.x + rx > ob.lo.x && c.x - rx < ob.hi.x && c.y + ry > ob.lo.y && c.y - ry < ob.hi.y &&
                floorZ + height > ob.lo.z && floorZ < ob.hi.z)
            {
                if (vr_debug_crates.value >= 3)
                {
                    Con_Printf("crates: (%.0f %.0f %.0f) by %s\n", c.x, c.y, floorZ, ob.why);
                }
                reason = REntity;
                return false;
            }
        }
        return true;
    }

    // Whether the crate's back is against the wall along all of its width (not overhanging an opening beside it).
    [[nodiscard]] static bool backed(const Orient& o, const glm::vec3& c, float floorZ, const Spot& s, float gap)
    {
        const float back = o.along(s.out), side = o.along(s.along) - 2.f;
        for (const float h : {6.f, o.hu * 2.f - 4.f})
        {
            for (const float k : {-1.f, 1.f})
            {
                const glm::vec3 p = glm::vec3{c.x, c.y, floorZ + h} + glm::vec3{s.out * -back + s.along * (k * side), 0.f};
                if (worldtrace::serverLine(p + glm::vec3{s.out, 0.f}, p - glm::vec3{s.out * (gap + 6.f), 0.f}).fraction >= 1.f)
                {
                    return false;
                }
            }
        }
        return true;
    }

    // Whether it would split a way round it: the places the player's box fits on a ring round it (12, just clear of
    // it), and whether he can go from each to the next (the level only). One unbroken arc of them (all round it, or
    // along the room's side of a crate by a wall or in a corner): he can walk round it. Two or more: it stands where a
    // way passed (between two openings, in a doorway's side) and parts it. `free` gets how many places are open.
    [[nodiscard]] static int arcs(const Orient& o, const glm::vec3& c, float floorZ, int& free)
    {
        constexpr int n = 12;
        const float   r = za::sqrt(o.hf * o.hf + o.hl * o.hl) + 18.f;
        glm::vec3     pts[n];
        bool          open[n];
        free = 0;
        for (int k = 0; k < n; k++)
        {
            const float a   = static_cast<float>(k) * (6.2831853f / n);
            pts[k]          = glm::vec3{c.x + za::cos(a) * r, c.y + za::sin(a) * r, floorZ + 25.f};
            const trace_t t = tracePlayer(pts[k], pts[k]);
            open[k]         = !t.startsolid && !t.allsolid;
            free += open[k];
        }
        if (free == n)
        {
            bool all = true;
            for (int k = 0; k < n && all; k++)
            {
                all = tracePlayer(pts[k], pts[(k + 1) % n]).fraction >= 1.f;
            }
            if (all)
            {
                return 1;
            }
        }
        // Arcs: runs of open places each reachable from the one before.
        int count = 0;
        for (int k = 0; k < n; k++)
        {
            const int  prev   = (k + n - 1) % n;
            const bool linked = open[prev] && open[k] && tracePlayer(pts[prev], pts[k]).fraction >= 1.f;
            count += open[k] && !linked;
        }
        return count;
    }

    // The open floor in front of it: the player's box from its front, out from the wall (the least of its middle and
    // its two ends): how far across the room one could pass it. 0: no room for the player there.
    [[nodiscard]] static float clearance(const Orient& o, const glm::vec3& c, float floorZ, const Spot& s)
    {
        const float front = o.along(s.out), side = za::max(o.along(s.along) - 16.f, 0.f);
        float       least = 1e9f;
        for (const float k : {0.f, -1.f, 1.f})
        {
            const glm::vec3 p = glm::vec3{c.x, c.y, floorZ + 25.f} +
                                glm::vec3{s.out * (front + 17.f) + s.along * (k * side), 0.f};
            const trace_t   t = tracePlayer(p, p + glm::vec3{s.out * 256.f, 0.f});
            least             = za::min(least, t.startsolid || t.allsolid ? 0.f : 17.f + t.fraction * 256.f + 16.f);
        }
        return least;
    }
};

[[nodiscard]] int modelIndexOf(const char* name); // (below)

// The crates in the map now (the server's entities), each with its model, skin, place, health and whether it rests;
// the last plan's clearance for the placed ones; any two placed into each other.
void list_f()
{
    if (!sv.active)
    {
        return;
    }
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    int   n = 0, pieces = 0, moved = 0;
    float most = 0.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t*    e     = EDICT_NUM(i);
        const char* klass = e->free ? "" : PR_GetString(e->v.classname);
        if (!ZA_STRCMP(klass, "vr_crate_piece"))
        {
            pieces++;
            continue;
        }
        if (ZA_STRCMP(klass, "vr_crate") != 0)
        {
            continue;
        }
        n++;
        // How far it lies from the nearest place of the plan (settled where it was put, or knocked off it).
        float off = 1e9f;
        for (const Placement& p : placements)
        {
            off = za::min(off, glm::length(vec(e->v.origin) - p.centre));
        }
        if (!placements.empty())
        {
            moved += off > 2.f;
            most = za::max(most, off);
        }
        Con_Printf("crates: %d %s skin %d at (%.1f %.1f %.1f) angles (%.0f %.0f %.0f) health %.0f, %.1f units off its place%s%s\n",
                   i,
                   PR_GetString(e->v.model) + 6,
                   static_cast<int>(e->v.skin),
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2],
                   e->v.angles[0],
                   e->v.angles[1],
                   e->v.angles[2],
                   e->v.health,
                   placements.empty() ? 0.f : off,
                   (static_cast<int>(e->v.flags) & FL_ONGROUND) ? ", resting" : "",
                   box3d::isBox3DProp(i) ? ", a body" : "");
        // What would keep shots and blows off it: not damageable, not solid, or owned (a trace from its owner passes
        // through it: a crate thrown and never given back; NOTES.md e1m2_2026-10-01_02-52-58).
        if (e->v.takedamage == 0.f || static_cast<int>(e->v.solid) != SOLID_BBOX || e->v.owner != 0)
        {
            Con_Printf("crates: %d takedamage %.0f solid %.0f owner %d\n",
                       i,
                       e->v.takedamage,
                       e->v.solid,
                       NUM_FOR_EDICT(PROG_TO_EDICT(e->v.owner)));
        }
    }
    // Any two whose boxes (as drawn, turned as they lie) overlap by more than half a unit: a map's crates placed into
    // each other (the separating axis test: the 3 + 3 faces' normals and the 9 edges' crosses).
    struct Box
    {
        int       num;
        glm::vec3 c;
        glm::mat3 axes;
        glm::vec3 half;
    };
    za::Vector<Box> boxes;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        const int model = e->free || !entclass::is(e, entclass::Kind::VrCrate) ? -1 : modelIndexOf(PR_GetString(e->v.model));
        if (model >= 0)
        {
            boxes.pushBack(
                Box{i, vec(e->v.origin), held::axesFromAngles(e->v.angles, false), models[model].half * sizeOf(model)});
        }
    }
    int overlaps = 0;
    for (za::SizeT a = 0; a < boxes.size(); a++)
    {
        for (za::SizeT b = a + 1; b < boxes.size(); b++)
        {
            const Box&      A     = boxes[a];
            const Box&      B     = boxes[b];
            const glm::vec3 d     = B.c - A.c;
            float           least = 1e9f;
            const auto      test  = [&](glm::vec3 axis)
            {
                const float len = glm::length(axis);
                if (len < 1e-4f)
                {
                    return;
                }
                axis /= len;
                float ra = 0.f, rb = 0.f;
                for (int k = 0; k < 3; k++)
                {
                    ra += za::abs(glm::dot(A.axes[k], axis)) * A.half[k];
                    rb += za::abs(glm::dot(B.axes[k], axis)) * B.half[k];
                }
                least = za::min(least, ra + rb - za::abs(glm::dot(d, axis)));
            };
            for (int k = 0; k < 3; k++)
            {
                test(A.axes[k]);
                test(B.axes[k]);
                for (int j = 0; j < 3; j++)
                {
                    test(glm::cross(A.axes[k], B.axes[j]));
                }
            }
            if (least > 0.5f)
            {
                overlaps++;
                Con_Printf("crates: %d and %d overlap by %.1f units\n", A.num, B.num, least);
            }
        }
    }
    PR_PopQCVM(oldVm);
    Con_Printf("crates: %d crates, %d pieces, %d overlapping pairs; %d over 2 units off their planned places (at most %.1f)\n",
               n,
               pieces,
               overlaps,
               moved,
               placements.empty() ? 0.f : most);
}

// "vr_crates_goto [i | crowbar [k]]": you in front of crate i of the last plan, or the next one (a test aid: setpos,
// 110 units out from it, looking at it from a little above; Debug > Tests: Go to the Next Crate); or over the next
// crate with a crowbar on it, or the k-th (Go to a Crowbar on a Crate).
int gotoNext    = 0; // vr_crates_goto with no number: the next crate each time
int gotoCrowbar = 0; // vr_crates_goto crowbar: the next crate with a crowbar on it each time

void goto_f()
{
    const int count = static_cast<int>(placements.size());
    int       i     = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : (count ? gotoNext++ % count : 0);
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "crowbar"))
    {
        if (crowbars.empty())
        {
            Con_Printf("vr_crates_goto crowbar: no crowbar on a crate in this map's plan\n");
            return;
        }
        // Above it and 64 units out (setpos: noclip, floating), looking down at it.
        const int        k   = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : gotoCrowbar++;
        const CrowbarOn& c   = crowbars[static_cast<za::SizeT>(za::max(k, 0)) % crowbars.size()];
        const Placement& p   = placements[static_cast<za::SizeT>(c.crate)];
        const glm::vec2  out = p.out;
        const glm::vec2  at  = glm::vec2{p.centre} + out * 64.f;
        const float      yaw = glm::degrees(za::atan2(-out.y, -out.x));
        Con_Printf("vr_crates_goto crowbar: crate %d, looking at the crowbar at yaw %.0f, pitch 30\n", c.crate, yaw);
        Cbuf_InsertText(va("setpos %.1f %.1f %.1f 30 %.1f 0\n", at.x, at.y, p.centre.z + p.o.hu + 15.f, yaw));
        return;
    }
    if (i < 0 || i >= static_cast<int>(placements.size()))
    {
        Con_Printf("vr_crates_goto <0..%d>: crate i of this map's plan\n", static_cast<int>(placements.size()) - 1);
        return;
    }
    const Placement& p   = placements[static_cast<za::SizeT>(i)];
    const glm::vec2  at  = glm::vec2{p.centre} + p.out * 110.f;
    const float      yaw = glm::degrees(za::atan2(-p.out.y, -p.out.x));
    Cbuf_InsertText(va("setpos %.1f %.1f %.1f 12 %.1f 0\n", at.x, at.y, p.floorZ + 30.f, yaw));
}

} // namespace

void reset()
{
    placements.clear();
    crowbars.clear();
    flareGuns.clear();
    gotoNext    = 0;
    gotoCrowbar = 0;
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the last map's plan.
mem::Reset serverWorldReset{"crates", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset};
} // namespace

namespace
{
bool commandsRegistered = false; // (vr_crates_list, vr_crates_goto: registered on the first call)
} // namespace

int plan()
{
    if (!commandsRegistered) // (no init hook of its own)
    {
        commandsRegistered = true;
        Cmd_AddCommand("vr_crates_list", list_f);
        Cmd_AddCommand("vr_crates_goto", goto_f);
    }
    placements.clear();
    crowbars.clear();
    flareGuns.clear();
    const float worldspawn = sv.worldmodel ? debris::worldspawnValue("_vr_crates") : 0.f;
    if (vr_crates.value == 0.f || !sv.active || !sv.worldmodel || svs.maxclients != 1 ||
        debris::inList(vr_crates_exclude.string, sv.name) || worldspawn <= 0.f)
    {
        if (vr_debug_crates.value && sv.active)
        {
            const char* why = vr_crates.value == 0.f ? "vr_crates 0"
                              : svs.maxclients != 1  ? "multiplayer"
                              : debris::inList(vr_crates_exclude.string, sv.name)
                                  ? "in vr_crates_exclude"
                                  : "its worldspawn's _vr_crates is 0";
            Con_Printf("crates: %s: none (%s)\n", sv.name, why);
        }
        return 0;
    }
    const double t0 = Sys_DoubleTime();
    Planner      pl;
    // (the map's content seed: 0 with vr_fresh_map_seeds 0, the map's name alone as before)
    const za::U64 seed = hashString(sv.name) ^
                         (static_cast<za::U64>(static_cast<za::I64>(vr_crates_seed.value)) * 0xD1B54A32D192ED03ull) ^
                         (static_cast<za::U64>(srvrandom::mapSeed()) * 0xA0761D6478BD642Full);
    pl.rng.s           = seed;
    const float margin = za::max(vr_crates_margin.value, 0.f);
    debris::gatherObstacles(pl.obstacles, za::max(margin - 24.f, 0.f));
    // The player's start: well clear (where the map begins, and the way out of it).
    for (debris::Obstacle& ob : pl.obstacles)
    {
        if (!ZA_STRNCMP(ob.why, "info_player", 11))
        {
            ob.lo -= glm::vec3{64.f, 64.f, 0.f};
            ob.hi += glm::vec3{64.f, 64.f, 0.f};
        }
    }

    // The same map, settings and entities as the last plan: its crates and crowbars again.
    debris::PlanKey key = debris::planKey(pl.obstacles);
    for (int m = 0; m < numModels; m++)
    {
        key.add(sizeOf(m)); // (the props' sizes: vr_props.cpp)
    }
    if (vr_debug_crates.value)
    {
        Con_Printf("crates: plan key: settings %08x, map %08x, entities %08x, all %08x\n",
                   static_cast<unsigned>(key.parts[0]),
                   static_cast<unsigned>(key.parts[1]),
                   static_cast<unsigned>(key.parts[2]),
                   static_cast<unsigned>(key.h));
    }
    if (kept.valid && kept.key == key.h)
    {
        placements = kept.placements;
        crowbars   = kept.crowbars;
        flareGuns  = kept.flareGuns;
        if (vr_debug_crates.value || developer.value)
        {
            Con_Printf(
                "crates: %s: %d crates (%d crowbars on them), the last plan's (the same map, settings and entities); "
                "%.1f ms; layout %08x\n",
                sv.name,
                static_cast<int>(placements.size()),
                static_cast<int>(crowbars.size()),
                (Sys_DoubleTime() - t0) * 1000.0,
                layoutHash());
        }
        return static_cast<int>(placements.size());
    }

    // The spots: along each wall's bottom edge, every 24 units, where a floor of the world meets it.
    const qmodel_t*  map = sv.worldmodel;
    za::Vector<Spot> spots;
    int              noFloor = 0;
    for (int i = 0; i < map->nummodelsurfaces; i++)
    {
        const msurface_t& surf = map->surfaces[map->firstmodelsurface + i];
        if (surf.numedges < 3 || !surf.texinfo || (surf.flags & (SURF_DRAWSKY | SURF_DRAWTURB)))
        {
            continue;
        }
        glm::vec3 n = vec(surf.plane->normal);
        if (surf.flags & SURF_PLANEBACK)
        {
            n = -n;
        }
        const int        texnum = surf.texinfo->texnum;
        const texture_t* tex    = texnum >= 0 && texnum < map->numtextures ? map->textures[texnum] : nullptr;
        if (za::abs(n.z) > 0.3f || glm::length(glm::vec2{n}) < 0.9f ||
            debris::materialOf(tex ? tex->name : "") == debris::Material::None)
        {
            continue;
        }
        float lo = 1e9f;
        for (int k = 0; k < surf.numedges; k++)
        {
            const int e = map->surfedges[surf.firstedge + k];
            const int v = static_cast<int>(e >= 0 ? map->edges[e].v[0] : map->edges[-e].v[1]);
            lo          = za::min(lo, map->vertexes[v].position[2]);
        }
        const glm::vec2 out = glm::normalize(glm::vec2{n});
        for (int k = 0; k < surf.numedges; k++)
        {
            const int       e0 = map->surfedges[surf.firstedge + k];
            const int       e1 = map->surfedges[surf.firstedge + (k + 1) % surf.numedges];
            const int       va = static_cast<int>(e0 >= 0 ? map->edges[e0].v[0] : map->edges[-e0].v[1]);
            const int       vb = static_cast<int>(e1 >= 0 ? map->edges[e1].v[0] : map->edges[-e1].v[1]);
            const glm::vec3 a = vec(map->vertexes[va].position), b = vec(map->vertexes[vb].position);
            if (za::abs(a.z - lo) > 0.5f || za::abs(b.z - lo) > 0.5f || glm::length(b - a) < 32.f)
            {
                continue;
            }
            const glm::vec3 edge  = b - a;
            const float     len   = glm::length(edge);
            const glm::vec2 along = glm::normalize(glm::vec2{edge});
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float t = 12.f; t < len - 4.f; t += 24.f)
            {
                const glm::vec3 at    = a + edge * (t / len);
                const glm::vec3 probe = at + glm::vec3{out * 2.f, 0.f};
                const trace_t   down  = worldtrace::serverLine(probe + glm::vec3{0.f, 0.f, 4.f},
                                                               probe - glm::vec3{0.f, 0.f, 4.f});
                if (down.fraction >= 1.f || down.startsolid || down.ent != qcvm->edicts ||
                    za::abs(down.endpos[2] - at.z) > 1.5f)
                {
                    noFloor++;
                    continue;
                }
                spots.pushBack({vec(down.endpos), out, along});
            }
        }
    }
    // In a random order (the same each load), so that the limits leave no part of the map favoured.
    for (za::SizeT i = spots.size(); i > 1; i--)
    {
        za::genericSwap(spots[i - 1], spots[pl.rng.next() % i]);
    }

    const int freeEdicts = qcvm->max_edicts - qcvm->num_edicts - static_cast<int>(za::max(vr_debris_edicts_left.value, 0.f));
    const int   most        = za::min(static_cast<int>(za::max(vr_crates_max.value, 0.f)), za::max(freeEdicts, 0));
    const float chance      = za::max(vr_crates_chance.value, 0.f) * worldspawn;
    const float cornerMult  = za::max(vr_crates_corner.value, 0.f);
    const float spacing     = za::max(vr_crates_spacing.value, 0.f);
    const float needClear   = za::max(vr_crates_clearance.value, 0.f);
    const float largeShare  = za::clamp(vr_crates_large.value, 0.f, 1.f);
    const float stackChance = za::clamp(vr_crates_stack.value, 0.f, 1.f);
    const float barrelShare = za::clamp(vr_crates_barrels.value, 0.f, 1.f);
    const float lyingShare  = za::clamp(vr_crates_barrel_lying.value, 0.f, 1.f);
    // The barrels' own random numbers: the crates' layout draws the same numbers whatever vr_crates_barrels.
    Rng barrelRng{seed ^ 0x3C6EF372FE94F82Bull};
    int rolled = 0, stacks = 0;

    for (const Spot& s : spots)
    {
        if (static_cast<int>(placements.size()) >= most)
        {
            break;
        }
        // A corner: a wall beside the spot, along its own wall (either way), and how far.
        const glm::vec3 side   = s.at + glm::vec3{s.out * 8.f, 6.f};
        const trace_t   plus   = worldtrace::serverLine(side, side + glm::vec3{s.along * 36.f, 0.f});
        const trace_t   minus  = worldtrace::serverLine(side, side - glm::vec3{s.along * 36.f, 0.f});
        const bool      corner = plus.fraction < 1.f || minus.fraction < 1.f;
        if (pl.rng.uniform() >= chance * (corner ? cornerMult : 1.f))
        {
            continue;
        }
        rolled++;
        const float wallYaw = glm::degrees(za::atan2(s.along.y, s.along.x));
        // A barrel instead (vr_crates_barrels; rolled once a spot, so that a barrel's smaller footprint, which fits
        // more often, doesn't raise their share): upright, or alone lying along the wall (vr_crates_barrel_lying).
        const bool  barrel    = barrelRng.uniform() < barrelShare;
        const float lyingRoll = barrelRng.uniform();
        bool        placed    = false;
        int         reason    = RCount;
        for (int attempt = 0; attempt < 4 && !placed; attempt++)
        {
            int         model = pl.rng.uniform() < largeShare ? 1 : 0;
            const int   face = static_cast<int>(pl.rng.next() % 6), forwardPick = static_cast<int>(pl.rng.next() & 3);
            const float yaw = wallYaw + pl.rng.range(-45.f, 45.f);
            Orient      o   = orient(model, face, forwardPick, yaw);
            if (barrel)
            {
                model = barrelModel;
                o     = barrelOrient(false, forwardPick, yaw);
            }
            const float gap    = pl.rng.range(0.5f, 5.f);
            const float extOut = o.along(s.out), extAlong = o.along(s.along);
            float       slide = pl.rng.range(-6.f, 6.f);
            if (corner)
            {
                // Into the corner, a little off it.
                const bool towardsPlus = plus.fraction < 1.f && (minus.fraction >= 1.f || plus.fraction <= minus.fraction);
                const float d = (towardsPlus ? plus.fraction : minus.fraction) * 36.f;
                slide         = (towardsPlus ? 1.f : -1.f) * (d - extAlong - pl.rng.range(0.5f, 4.f));
            }
            glm::vec3  c      = s.at + glm::vec3{s.out * (extOut + gap) + s.along * slide, 0.f};
            float      floorZ = s.at.z;
            const bool stack  = pl.rng.uniform() < stackChance && static_cast<int>(placements.size()) + 2 <= most;
            if (barrel && !stack && lyingRoll < lyingShare)
            {
                o = barrelOrient(true, 0, wallYaw + (lyingRoll < lyingShare * 0.5f ? 0.f : 180.f));
            }
            if (!pl.fits(o, c, true, floorZ, stack ? 8.f + 2.f * 24.f : 8.f, reason))
            {
                continue;
            }
            if (!Planner::backed(o, {c.x, c.y, floorZ}, floorZ, s, gap))
            {
                reason = RBacked;
                continue;
            }
            const float clear    = Planner::clearance(o, c, floorZ, s);
            int         ringFree = 0;
            const int   ways     = Planner::arcs(o, {c.x, c.y, floorZ}, floorZ, ringFree);
            if (ways > 1)
            {
                reason = RSplits;
                if (vr_debug_crates.value >= 3)
                {
                    Con_Printf("crates: (%.0f %.0f %.0f) would part %d ways round it (%d of 12 places open)\n",
                               c.x,
                               c.y,
                               floorZ,
                               ways,
                               ringFree);
                }
                continue;
            }
            if (clear < needClear)
            {
                reason = RPassage;
                if (vr_debug_crates.value >= 3)
                {
                    Con_Printf("crates: (%.0f %.0f %.0f) would leave %.0f units in front\n", c.x, c.y, floorZ, clear);
                }
                continue;
            }
            bool tooNear = false;
            for (const Placement& p : placements)
            {
                if (glm::length(glm::vec3{p.centre.x, p.centre.y, p.floorZ} - glm::vec3{c.x, c.y, floorZ}) < spacing)
                {
                    tooNear = true;
                    break;
                }
            }
            if (tooNear)
            {
                reason = RSpacing;
                break; // (another spot)
            }
            Placement p{model,
                        static_cast<int>(pl.rng.next() % numSkins),
                        o,
                        glm::vec3{c.x, c.y, floorZ + o.hu},
                        floorZ,
                        clear,
                        -1,
                        corner,
                        s.out,
                        ringFree};
            placements.pushBack(p);
            placed = true;

            // Another on it: no bigger than it, turned a little, off its middle a little (its weight well over the
            // lower one's top), room above for both.
            if (stack)
            {
                int       topModel = model == 1 && pl.rng.uniform() < 0.4f ? 1 : 0;
                const int topFace = static_cast<int>(pl.rng.next() % 6), topPick = static_cast<int>(pl.rng.next() & 3);
                const float topYaw = o.yaw + pl.rng.range(-25.f, 25.f);
                // Crates and barrels mixed: an upright barrel on a crate or a barrel (vr_crates_barrels), or a small
                // crate on a barrel (its middle within a third of the barrel's radius of the barrel's: well on its top).
                Orient t = orient(topModel, topFace, topPick, topYaw);
                if (barrelRng.uniform() < barrelShare)
                {
                    topModel = barrelModel;
                    t        = barrelOrient(false, topPick, topYaw);
                }
                const float     room      = za::max(za::min(o.hf, o.hl) * (model == barrelModel ? 0.15f : 0.3f),
                                                    0.f); // (a barrel's top: round, smaller)
                const glm::vec3 off       = o.fwd * pl.rng.range(-room, room) + o.left * pl.rng.range(-room, room);
                float           topZ      = floorZ + o.hu * 2.f + 0.05f;
                const glm::vec3 tc        = glm::vec3{c.x, c.y, 0.f} + off;
                int             topReason = RCount;
                if (pl.fits(t, tc, false, topZ, 8.f, topReason))
                {
                    placements.pushBack(
                        {topModel,
                         pl.rng.uniform() < 0.7f ? p.skin : static_cast<int>(pl.rng.next() % numSkins),
                         t,
                         glm::vec3{tc.x, tc.y, topZ + t.hu},
                         topZ,
                         clear,
                         static_cast<int>(placements.size()) - 1,
                         corner,
                         s.out,
                         ringFree});
                    stacks++;
                }
            }
        }
        if (!placed && reason < RCount)
        {
            pl.rejected[reason]++;
        }
    }

    planCrowbars(seed);
    planFlareGuns(seed);
    kept.valid      = true;
    kept.key        = key.h;
    kept.placements = placements;
    kept.crowbars   = crowbars;
    kept.flareGuns  = flareGuns;

    if (vr_debug_crates.value || developer.value)
    {
        int   large = 0, corners = 0, barrels = 0, lying = 0, mixed = 0;
        float leastClear = 1e9f;
        for (const Placement& p : placements)
        {
            large += p.model == 1;
            barrels += p.model == barrelModel;
            lying += p.model == barrelModel && p.o.axes[2].z < 0.5f && p.o.axes[2].z > -0.5f;
            mixed += p.below >= 0 &&
                     (p.model == barrelModel) != (placements[static_cast<za::SizeT>(p.below)].model == barrelModel);
            corners += p.below < 0 && p.corner;
            leastClear = za::min(leastClear, p.clearance);
        }
        Con_Printf(
            "crates: %s: %d crates (%d large, %d barrels, %d of them lying, %d stacked on another, %d of those a barrel "
            "and a crate; %d in corners; %d crowbars and %d flare guns on them) from %d spots, %d rolled; limit %d; least "
            "clearance %.0f units; %.1f ms; layout %08x\n",
            sv.name,
            static_cast<int>(placements.size()),
            large,
            barrels,
            lying,
            stacks,
            mixed,
            corners,
            static_cast<int>(crowbars.size()),
            static_cast<int>(flareGuns.size()),
            static_cast<int>(spots.size()),
            rolled,
            most,
            placements.empty() ? 0.f : leastClear,
            (Sys_DoubleTime() - t0) * 1000.0,
            layoutHash());
        if (vr_debug_crates.value >= 1)
        {
            za::String why;
            for (int r = 0; r < RCount; r++)
            {
                if (pl.rejected[r])
                {
                    why += va("%s%d %s", why.empty() ? "" : ", ", pl.rejected[r], reasonNames[r]);
                }
            }
            Con_Printf("crates: rolled spots rejected: %s (%d wall points had no floor)\n",
                       why.empty() ? "none" : why.cStr(),
                       noFloor);
            for (const CrowbarOn& c : crowbars)
            {
                Con_Printf("crates: a crowbar on crate %d (yaw %.0f, place %.2f %.2f)\n", c.crate, c.yaw, c.u, c.v);
            }
            for (const CrowbarOn& c : flareGuns)
            {
                Con_Printf("crates: a flare gun on %s %d (yaw %.0f, place %.2f %.2f)\n",
                           placements[static_cast<za::SizeT>(c.crate)].model == barrelModel ? "barrel" : "crate",
                           c.crate,
                           c.yaw,
                           c.u,
                           c.v);
            }
        }
        if (vr_debug_crates.value >= 2)
        {
            for (za::SizeT i = 0; i < placements.size(); i++)
            {
                const Placement& p = placements[i];
                // The nearest entity's box (before its margin) from the crate's footprint.
                Con_Printf(
                    "crates: %d %s skin %d at (%.1f %.1f %.1f) yaw %.0f%s%s; clearance %.0f units, %d of 12 places round "
                    "it open (one way round)\n",
                    static_cast<int>(i),
                    models[p.model].name() + 6,
                    p.skin,
                    p.centre.x,
                    p.centre.y,
                    p.centre.z,
                    p.o.yaw,
                    p.below >= 0 ? va(", on crate %d", p.below) : "",
                    p.corner && p.below < 0 ? ", in a corner" : "",
                    p.clearance,
                    p.ringOpen);
            }
        }
    }
    return static_cast<int>(placements.size());
}

bool hasCrowbar(int i)
{
    return za::anyOf(crowbars.begin(), crowbars.end(), [i](const CrowbarOn& c) { return c.crate == i; });
}

bool hasFlareGun(int i)
{
    return za::anyOf(flareGuns.begin(), flareGuns.end(), [i](const CrowbarOn& c) { return c.crate == i; });
}

const char* modelOf(int i)
{
    return i >= 0 && i < static_cast<int>(placements.size())
               ? models[placements[static_cast<za::SizeT>(i)].model].name()
               : "";
}

namespace
{

// Sets `e`'s turn (`axes`), its middle at `centre`, its box round its turned shape, on the ground and still.
void rest(edict_t* e, const glm::mat3& axes, const glm::vec3& centre, const glm::vec3& half)
{
    held::anglesFromAxes(axes, e->v.angles, false);
    glm::vec3 ext{0.f};
    for (int k = 0; k < 3; k++)
    {
        ext += glm::abs(axes[k]) * half[k];
    }
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = centre[k];
        e->v.mins[k]   = -ext[k];
        e->v.maxs[k]   = ext[k];
        e->v.size[k]   = 2.f * ext[k];
    }
    e->v.flags        = static_cast<float>(static_cast<int>(e->v.flags) | FL_ONGROUND);
    e->v.groundentity = EDICT_TO_PROG(qcvm->edicts);
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    e->v.avelocity[0] = e->v.avelocity[1] = e->v.avelocity[2] = 0.f;
    SV_LinkEdict(e, false);
}

[[nodiscard]] int modelIndexOf(const char* name)
{
    const auto id = modelmeta::identifyPath(name);
    for (int k = 0; k < numModels; k++)
    {
        if (models[k].id == id)
        {
            return k;
        }
    }
    return -1;
}

} // namespace

Supply Supplies::inCrate(int i) const
{
    const auto it = za::findIf(crates.begin(), crates.end(), [i](const SupplyCrate& c) { return c.crate == i; });
    return it == crates.end() ? Supply::None : it->kind;
}

Supplies supplies(const ServerCtx& ctx)
{
    Supplies result;
    // How much there is against the usual: every chance below times this; over 1 the loose ones' limits a map too.
    const float amount = za::clamp(vr_dynamite_chance.value, 0.f, 10.f);
    const float more   = za::max(amount, 1.f);
    const int   most   = static_cast<int>(za::lround(more)); // loose bundles
    if (!vr_dynamite_world.value || amount <= 0.f || !ctx.world || !q_strncasecmp(ctx.mapName, "vr", 2) ||
        debris::inList("start end dm1 dm2 dm3 dm4 dm5 dm6 hub", ctx.mapName) ||
        debris::worldspawnValue("_vr_dynamite") <= 0.f)
        return result;

    // A separate stream never changes crate placement, the ammo table or game randomness.
    Rng rng{hashString(ctx.mapName) ^ (static_cast<za::U64>(VR_ActiveCampaign() + 1) * 0x94D049BB133111EBull) ^
            static_cast<za::U64>(srvrandom::mapSeed())};
    // One crate or barrel in eight holds some, however many that makes on the map (his word 2026-12-19); one of those
    // in 18 a bundle. What lies on a crate (a crowbar, a flare gun) is that one's reward.
    constexpr float holds = .125f, holdsBundle = .007f;
    for (za::SizeT i = 0; i < placements.size(); ++i)
    {
        const int crate = static_cast<int>(i);
        if (hasCrowbar(crate) || hasFlareGun(crate))
            continue;
        const float roll = rng.uniform();
        if (roll >= holds * amount)
            continue;
        const bool many = roll < holdsBundle * amount;
        result.crates.pushBack({crate, many ? Supply::Bundle : Supply::Stick});
        if (vr_debug_crates.value)
            Con_Printf("supplies: %s %d holds a %s\n",
                       placements[i].model == barrelModel ? "barrel" : "crate",
                       crate,
                       many ? "bundle" : "stick");
    }

    za::Vector<debris::Obstacle> avoid;
    debris::gatherObstacles(avoid);
    // Stand on a dry, level floor in the same room as the supplies. Keep clear of the full
    // travel of doors and lifts, triggers, spawn points, monsters and the original pickups.
    const auto place = [&](glm::vec3 start, glm::vec3 candidate, Supply kind)
    {
        if (worldtrace::serverLine(start, candidate).fraction < 1.f)
            return false;
        const auto floor = worldtrace::serverLine(candidate, candidate - glm::vec3{0, 0, 112});
        if (vr_debug_crates.value >= 3.f)
            Con_Printf("supplies: candidate %.1f %.1f %.1f -> %.1f\n", candidate.x, candidate.y, candidate.z, floor.endpos[2]);
        if (floor.startsolid || floor.allsolid || floor.fraction >= 1.f || floor.plane.normal[2] < .96f)
            return false;
        // Leave the bottom above a sloped floor even at the outer edge of the clearance box.
        const auto p = geom::vec(floor.endpos) + glm::vec3{0, 0, 6};
        if (worldtrace::contents(p) != CONTENTS_EMPTY || worldtrace::serverLine(start, p).fraction < 1.f)
            return false;
        for (const SupplySpot& spot : result.loose)
            if (glm::distance(p, spot.at) < 320.f)
                return false;
        for (const auto& block : avoid)
            if (glm::all(glm::greaterThanEqual(p, block.lo)) && glm::all(glm::lessThanEqual(p, block.hi)))
            {
                if (vr_debug_crates.value >= 3.f)
                    Con_Printf("supplies: clear of %s required\n", block.why);
                return false;
            }
        vec3_t        at{p.x, p.y, p.z}, lo{-3, -3, -4.5f}, hi{3, 3, 7};
        const trace_t clear = sweepBox(at, lo, hi, at, MOVE_NORMAL, nullptr);
        if (clear.startsolid || clear.allsolid)
        {
            if (vr_debug_crates.value >= 3.f)
                Con_Printf("supplies: no box clearance\n");
            return false;
        }
        result.loose.pushBack({p, kind});
        return true;
    };
    // Spread across the map, preferring ammo, machinery and caches by secret entrances over arbitrary floors.
    int bundles  = 0;
    int attempts = 0;
    for (const auto& anchor : avoid)
    {
        if (static_cast<float>(result.loose.size()) >= 4.f * more || static_cast<float>(attempts) >= 96.f * more)
            break;
        const char* name   = anchor.why;
        const bool  secret = !ZA_STRCMP(name, "trigger_secret");
        if (!secret && ZA_STRCMP(name, "item_shells") && ZA_STRCMP(name, "item_spikes") &&
            ZA_STRCMP(name, "item_rockets") && ZA_STRCMP(name, "item_cells") && ZA_STRCMP(name, "misc_explobox") &&
            ZA_STRCMP(name, "misc_explobox2") && ZA_STRCMP(name, "vr_crate"))
            continue;
        if (rng.uniform() > (secret ? .55f : .12f) * amount)
            continue;
        const auto from  = (anchor.lo + anchor.hi) * .5f + glm::vec3{0, 0, 8};
        const bool many  = bundles < most && rng.uniform() < (secret ? .35f : .025f);
        const int  first = static_cast<int>(rng.next() % 8);
        for (int j = 0; j < 8; ++j)
        {
            const float a = (first + j) * .785398163f;
            ++attempts;
            if (place(from, from + glm::vec3{za::cos(a), za::sin(a), 0} * 72.f, many ? Supply::Bundle : Supply::Stick))
            {
                bundles += many ? 1 : 0;
                break;
            }
        }
    }
    if (vr_debug_crates.value)
        for (const SupplySpot& spot : result.loose)
            Con_Printf("supplies: %s at %.1f %.1f %.1f\n",
                       spot.kind == Supply::Bundle ? "bundle" : "stick",
                       spot.at.x,
                       spot.at.y,
                       spot.at.z);
    return result;
}

int put(edict_t* e, int i)
{
    if (i < 0 || i >= static_cast<int>(placements.size()))
    {
        return 0;
    }
    const Placement& p = placements[static_cast<za::SizeT>(i)];
    e->v.skin          = static_cast<float>(p.skin);
    e->v.frame         = 0.f;
    const glm::vec3 up = p.centre + glm::vec3{0.f, 0.f, 0.02f};
    rest(e, p.o.axes, up, models[p.model].half * sizeOf(p.model));
    return models[p.model].kind;
}

bool putCrowbar(edict_t* e, int i, TopItem what)
{
    const za::Vector<CrowbarOn>& list = what == TopCrowbar ? crowbars : flareGuns;
    const auto      it    = za::findIf(list.begin(), list.end(), [i](const CrowbarOn& c) { return c.crate == i; });
    const int       index = static_cast<int>(e->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (it == list.end() || !model)
    {
        return false;
    }
    const CrowbarOn& c = *it;
    const Placement& p = placements[static_cast<za::SizeT>(c.crate)];
    // A crate with both: the two square to the top, apart along one of its axes; the crowbar at one end of it (below),
    // the flare gun in what the crowbar left at the other.
    const bool      both  = hasCrowbar(i) && hasFlareGun(i);
    constexpr float apart = 1.f; // units between them at least
    float           halfF = p.o.hf, halfL = p.o.hl, midF = 0.f, midL = 0.f;
    const bool      beside = what == TopFlareGun && both && sharedTop.crate == i;
    if (beside)
    {
        float&      half = sharedTop.alongLeft ? halfL : halfF;
        float&      mid  = sharedTop.alongLeft ? midL : midF;
        const float left = za::max(0.f, half * 2.f - sharedTop.span - apart);
        mid              = -sharedTop.side * (half - left * 0.5f);
        half             = left * 0.5f;
    }
    // Its box as drawn (the weapon's scaling), in its axes from its origin.
    const progs::FieldOffsets& f = fields();
    glm::vec3                  lo, hi;
    held::modelBox(model,
                   progs::fieldVec(e, f.model_scale),
                   progs::fieldVec(e, f.model_scale_origin),
                   progs::fieldVec(e, f.model_offset),
                   lo,
                   hi);
    // Lying flat (rolled a quarter turn: the hook's plane level) at its yaw, or a quarter turn more if that overhangs
    // the top less: its box's reach along the top's forward and left (from its origin), and below it.
    struct Fit
    {
        float yaw, fLo, fHi, lLo, lHi, zLo, over;
    };
    Fit best{};
    for (int k = 0; k < 2; k++)
    {
        const float     squared   = p.o.yaw + (c.yaw >= 180.f ? 180.f : 0.f); // (its random way: either end first)
        const float     yaw       = za::fmod((both ? squared : c.yaw) + 90.f * static_cast<float>(k), 360.f);
        const float     angles[3] = {0.f, yaw, 90.f};
        const glm::mat3 axes      = held::axesFromAngles(angles, false);
        Fit             fit{yaw, 1e9f, -1e9f, 1e9f, -1e9f, 1e9f, 0.f};
        for (int n = 0; n < 8; n++)
        {
            const glm::vec3 w  = axes * glm::vec3{(n & 1) ? hi.x : lo.x, (n & 2) ? hi.y : lo.y, (n & 4) ? hi.z : lo.z};
            const float     fw = glm::dot(w, p.o.fwd), lf = glm::dot(w, p.o.left);
            fit.fLo = za::min(fit.fLo, fw);
            fit.fHi = za::max(fit.fHi, fw);
            fit.lLo = za::min(fit.lLo, lf);
            fit.lHi = za::max(fit.lHi, lf);
            fit.zLo = za::min(fit.zLo, w.z);
        }
        fit.over = za::max(0.f, (fit.fHi - fit.fLo) * 0.5f - halfF) + za::max(0.f, (fit.lHi - fit.lLo) * 0.5f - halfL);
        if (k == 0 || fit.over < best.over - 0.01f)
        {
            best = fit;
        }
    }
    // Somewhere on the top it stays within (the plan's u, v of the room left; none left: in the middle).
    const float spanF = best.fHi - best.fLo, spanL = best.lHi - best.lLo;
    const float roomF = za::max(0.f, halfF - spanF * 0.5f);
    const float roomL = za::max(0.f, halfL - spanL * 0.5f);
    // (A barrel: in the middle of its round head. Near its edge one ended up on the floor, e4m2's barrel 1; in the middle none.)
    const float jitter = p.model == barrelModel ? 0.f : 0.9f;
    float       placeF = midF + c.u * roomF * jitter, placeL = midL + c.v * roomL * jitter;
    if (beside && (sharedTop.alongLeft ? spanL > halfL * 2.f : spanF > halfF * 2.f))
    {
        return false; // no room beside the crowbar: it stays out rather than lie on it
    }
    if (what == TopCrowbar && both)
    {
        // To one end of the axis with the more room across it, which the flare gun then has.
        sharedTop.crate                         = i;
        sharedTop.alongLeft                     = roomL >= roomF;
        sharedTop.side                          = (sharedTop.alongLeft ? c.v : c.u) >= 0.f ? 1.f : -1.f;
        sharedTop.span                          = sharedTop.alongLeft ? spanL : spanF;
        (sharedTop.alongLeft ? placeL : placeF) = sharedTop.side * (sharedTop.alongLeft ? roomL : roomF);
    }
    const float atF  = placeF - (best.fLo + best.fHi) * 0.5f;
    const float atL  = placeL - (best.lLo + best.lHi) * 0.5f;
    const float topZ = p.centre.z + p.o.hu;
    const glm::vec3 origin = glm::vec3{p.centre.x, p.centre.y, topZ + 0.25f - best.zLo} + p.o.fwd * atF + p.o.left * atL;
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k]    = origin[k];
        e->v.velocity[k]  = 0.f;
        e->v.avelocity[k] = 0.f;
    }
    e->v.angles[0] = 0.f;
    e->v.angles[1] = best.yaw;
    e->v.angles[2] = 90.f;
    SV_LinkEdict(e, false);
    if (vr_debug_crates.value)
    {
        Con_Printf(
            "crates: a %s on %s %d: %.1f x %.1f units lying at yaw %.0f on its %.0f x %.0f top (z %.1f), %.1f units "
            "past its edges; origin (%.1f %.1f %.1f); box f %.1f .. %.1f l %.1f .. %.1f%s\n",
            what == TopCrowbar ? "crowbar" : "flare gun",
            p.model == barrelModel ? "barrel" : "crate",
            c.crate,
            spanF,
            spanL,
            best.yaw,
            p.o.hf * 2.f,
            p.o.hl * 2.f,
            topZ,
            best.over,
            origin.x,
            origin.y,
            origin.z,
            placeF - spanF * 0.5f,
            placeF + spanF * 0.5f,
            placeL - spanL * 0.5f,
            placeL + spanL * 0.5f,
            both ? " (both on this top)" : "");
    }
    return true;
}

int putPlaced(edict_t* e)
{
    const int model = modelIndexOf(PR_GetString(e->v.model));
    if (model < 0)
    {
        return 0;
    }
    const Orient    o  = orient(model, 4, 0, e->v.angles[1]); // (upright)
    const glm::vec3 at = vec(e->v.origin);
    // On the highest floor under its footprint (its middle and corners): not sunk into a step it stands over.
    glm::vec3 pts[8];
    Planner::footprint(o, at, 1.f, pts);
    float top = -1e9f;
    for (int k = -1; k < 4; k++)
    {
        const glm::vec3 p = k < 0 ? at : pts[k];
        // (passing nothing: with the world passed, SV_Move skips what it owns -- the carved world's pieces too, and a
        // crate placed over a crater went through its floor into the rock: craterfloor)
        const trace_t down = worldtrace::serverLine(p + glm::vec3{0.f, 0.f, 1.f}, p - glm::vec3{0.f, 0.f, 128.f}, nullptr);
        if (!down.startsolid && down.fraction < 1.f)
        {
            top = za::max(top, down.endpos[2]);
        }
    }
    // Or on a crate placed before it whose middle is under its origin (a map's stack: the trace above sees no crates,
    // which put the top one into the ones it stands on; vrstart's range, the author's note vrstart_2026-10-07_23-36-45).
    const int self = NUM_FOR_EDICT(e);
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* c = EDICT_NUM(i);
        if (i == self || c->free || !entclass::is(c, entclass::Kind::VrCrate) || c->v.origin[2] >= at.z)
        {
            continue;
        }
        const int cm = modelIndexOf(PR_GetString(c->v.model));
        if (cm < 0)
        {
            continue;
        }
        const glm::mat3 axes   = held::axesFromAngles(c->v.angles, false);
        const glm::vec3 half   = models[cm].half * sizeOf(cm);
        const glm::vec3 centre = vec(c->v.origin);
        const float     cTop   = centre.z + c->v.maxs[2];
        for (int k = -1; k < 4; k++)
        {
            const glm::vec3 p = k < 0 ? at : pts[k];
            // (under p: within its turned box across, seen from above; its top no more than 128 below)
            const glm::vec3 d{p.x - centre.x, p.y - centre.y, 0.f};
            if (cTop >= p.z - 128.f && za::abs(glm::dot(d, axes[0])) <= half.x && za::abs(glm::dot(d, axes[1])) <= half.y)
            {
                top = za::max(top, cTop);
                break;
            }
        }
    }
    const float floorZ = top > -1e9f ? top : at.z;
    e->v.frame         = 0.f;
    rest(e, o.axes, glm::vec3{at.x, at.y, floorZ + o.hu + 0.02f}, models[model].half * sizeOf(model));
    return models[model].kind;
}

int sightBlocked(const glm::vec3& start, const glm::vec3& end, int ignoreA, int ignoreB)
{
    if (const int n = box3d::sightRay(start, end, ignoreA, ignoreB))
    {
        return n;
    }
    const int field = fields().vr_blocksight;
    if (field < 0)
    {
        return 0;
    }
    // The blockers Box3D doesn't hold (an explosive box fixed in place: its box is its shape), found once a frame.
    SightCache& c = sightCache;
    if (c.time != qcvm->time)
    {
        c.time = qcvm->time;
        c.fixed.clear();
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
        {
            edict_t* e = EDICT_NUM(i);
            if (!e->free && progs::fieldFloat(e, field) > 0.f && static_cast<int>(e->v.solid) == SOLID_BBOX &&
                !box3d::isBox3DProp(i))
            {
                c.fixed.pushBack(i);
            }
        }
    }
    const glm::vec3 d = end - start;
    for (const int i : c.fixed)
    {
        if (i == ignoreA || i == ignoreB || i >= qcvm->num_edicts)
        {
            continue;
        }
        edict_t* e = EDICT_NUM(i);
        if (e->free || progs::fieldFloat(e, field) <= 0.f || static_cast<int>(e->v.solid) != SOLID_BBOX)
        {
            continue;
        }
        // The segment against its box (slabs).
        float t0 = 0.f, t1 = 1.f;
        bool  hit = true;
        for (int k = 0; k < 3 && hit; k++)
        {
            const float lo = e->v.absmin[k], hi = e->v.absmax[k];
            if (za::abs(d[k]) < 1e-6f)
            {
                hit = start[k] >= lo && start[k] <= hi;
                continue;
            }
            float u = (lo - start[k]) / d[k], v = (hi - start[k]) / d[k];
            if (u > v)
            {
                za::genericSwap(u, v);
            }
            t0  = za::max(t0, u);
            t1  = za::min(t1, v);
            hit = t0 <= t1;
        }
        if (hit)
        {
            return i;
        }
    }
    return 0;
}

} // namespace qvr::crates
