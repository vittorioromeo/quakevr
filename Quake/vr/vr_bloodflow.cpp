// vr_bloodflow.cpp -- see vr_bloodflow.hpp.

#include "vr_bloodflow.hpp"

#include "q_types.h"
#include "vr_client.hpp"
#include "vr_decals.hpp"
#include "vr_geom.hpp"
#include "vr_geom_closest.hpp"
#include "vr_gore.hpp"
#include "vr_goresound.hpp"
#include "vr_gravity.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_random.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_surfheight.hpp"
#include "vr_trace_client.hpp"
#include "vr_wounds.hpp"
#include "vr_entlists.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "tunables/vr_tunables_gore.hpp"

#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "mathlib.h"
#include "render.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"

#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr::bloodflow
{
namespace
{

constexpr int    hardMaxFronts    = 256;
constexpr int    maxStepsPerFrame = 24; // strict CPU/trace budget per frame
constexpr int    maxPoolFeeders   = 32;
constexpr int    moverWays        = 8;   // the movers' table: sets of this many, by the key's hash
constexpr int    moverSets        = 128; // (a crowd of ragdolls has a dozen each)
constexpr float  minFrontVolume   = 0.08f;
constexpr float  minBranchVolume  = 0.38f;
constexpr double moverScanGap     = 0.035; // ~28 Hz scan for dragged bloody ragdolls/props

za::FastNonCryptoRng rng{vrand::runSeed() ^ 0x9E3779B97F4A7C15ULL};

[[nodiscard]] float sizeMult()
{
    return za::clamp(vr_gore_size.value, 0.25f, 4.f);
}

[[nodiscard]] const qmodel_t* world()
{
    return cl.worldmodel;
}

[[nodiscard]] int maxFronts()
{
    return za::clamp(static_cast<int>(vr_gore_flow_max.value), 16, hardMaxFronts);
}

// How fast blood runs, of its speed at Quake's gravity (sv_gravity 800): it stands still with none.
[[nodiscard]] float gravityRate()
{
    return za::clamp(sv_gravity.value / 800.f, 0.f, 4.f);
}

[[nodiscard]] bool inLiquid(const glm::vec3& p)
{
    return worldtrace::isLiquid(worldtrace::clientContents(p));
}

[[nodiscard]] glm::vec3 projectOnPlane(const glm::vec3& v, const glm::vec3& n)
{
    return v - n * glm::dot(v, n);
}

using geom::safeNormalize;

[[nodiscard]] glm::vec3 tangentFallback(const glm::vec3& n)
{
    const glm::vec3 ref = za::fabs(n.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    return safeNormalize(glm::cross(n, ref), glm::vec3{1.f, 0.f, 0.f});
}

// Smooth organic meandering angle perturbation in radians.
[[nodiscard]] float wanderAngle(float phase, float seed)
{
    return 0.42f * za::sin(phase * 1.15f + seed) + 0.26f * za::sin(phase * 2.73f + seed * 1.91f) +
           0.14f * za::sin(phase * 5.41f + seed * 0.67f);
}

[[nodiscard]] glm::vec3 rotateAround(const glm::vec3& v, const glm::vec3& axis, float rad)
{
    const float c = za::cos(rad);
    const float s = za::sin(rad);
    return v * c + glm::cross(axis, v) * s + axis * (glm::dot(axis, v) * (1.f - c));
}

struct FlowFront
{
    bool      active = false;
    glm::vec3 pos{0.f};
    glm::vec3 normal{0.f, 0.f, 1.f};
    glm::vec3 dir{1.f, 0.f, 0.f};
    float     volume         = 0.f; // remaining blood budget (dries out when <= minFrontVolume)
    float     initialVolume  = 1.f; // starting volume (so width stays thick early and tapers smoothly near the end)
    float     width          = 4.f; // current rivulet width in world units
    float     maxWidth       = 8.f;
    float     drawn          = 0.f; // its marks' width now, easing to drawnWidth (0: none laid yet)
    float     phase          = 0.f; // noise phase advancing with distance
    float     seed           = 0.f; // per-front wander seed
    float     stepAccum      = 0.f; // time accumulator for stepping
    float     branchCooldown = 0.f; // distance before eligible to branch
    int       depth          = 0;   // 0 = primary, 1..2 = branches
    int       steps          = 0;
    int       wraps          = 0;     // ledge wraps performed (capped so it won't loop)
    bool      atEdge         = false; // laid up to an edge with nothing under it: dripping off it
    double    born           = 0.0;
};

struct PoolFeeder
{
    glm::vec3 pos{0.f};
    glm::vec3 normal{0.f, 0.f, 1.f};
    double    lastFed   = 0.0;
    float     fedVolume = 0.f;
    float     maxVolume = 8.f; // finite cap per pool site so streams don't flood forever
    int       tendrils  = 0;
};

struct Mover
{
    int       key = 0;
    glm::vec3 lastPos{0.f};
    glm::vec3 lastSmear{0.f};
    float     charge   = 0.f; // 0..1 blood carried on contact surface
    double    lastSeen = 0.0;
    bool      hasSmear = false;
};

struct FlowStats
{
    long long frontsSpawned = 0;
    long long segmentsLaid  = 0;
    long long ledgeWraps    = 0;
    long long branches      = 0;
    long long creasePools   = 0;
    long long dripsOffEdge  = 0;
    long long smearsLaid    = 0;
};

FlowFront  fronts[hardMaxFronts];
PoolFeeder feeders[maxPoolFeeders];
int        feederNext = 0;
Mover      movers[moverSets * moverWays];
FlowStats  stats{};
double     lastTime      = -1.0;
double     nextMoverScan = 0.0;
int        stepCursor    = 0;

[[nodiscard]] int activeFrontCount()
{
    int n = 0;
    for (int i = 0; i < hardMaxFronts; i++)
    {
        n += fronts[i].active ? 1 : 0;
    }
    return n;
}

[[nodiscard]] FlowFront* allocFront(float newVolume)
{
    const int cap   = maxFronts();
    int       worst = -1;
    float     minV  = newVolume;
    for (int i = 0; i < cap; i++)
    {
        if (!fronts[i].active)
        {
            return &fronts[i];
        }
        if (fronts[i].volume < minV)
        {
            minV  = fronts[i].volume;
            worst = i;
        }
    }
    return worst >= 0 ? &fronts[worst] : nullptr;
}

[[nodiscard]] int maxBranchDepth()
{
    return za::clamp(static_cast<int>(vr_gore_flow_max_depth.value + 0.5f), 0, 4);
}

bool launchFront(const glm::vec3& pos,
                 const glm::vec3& normal,
                 const glm::vec3& dir,
                 float            volume,
                 float            width,
                 int              depth,
                 float            branchDelay = 12.f,
                 float            delay       = 0.f) // s before it starts (the blood still flying to it)
{
    if (volume <= minFrontVolume || width < 1.2f || depth > maxBranchDepth() || inLiquid(pos + normal * 1.5f))
    {
        return false;
    }
    FlowFront* f = allocFront(volume);
    if (!f)
    {
        return false;
    }
    const glm::vec3 tanDir = safeNormalize(projectOnPlane(dir, normal), tangentFallback(normal));
    *f                     = FlowFront{};
    f->active              = true;
    f->pos                 = pos;
    f->normal              = normal;
    f->dir                 = tanDir;
    f->volume              = volume;
    f->initialVolume       = za::max(volume, 0.25f);
    f->width               = width;
    f->maxWidth            = width;
    f->phase               = vrand::range(rng, 0.f, 6.2831853f);
    f->seed                = vrand::range(rng, 0.f, 100.f);
    f->stepAccum           = vrand::range(rng, 0.f, 0.08f) - za::max(delay, 0.f);
    f->branchCooldown      = branchDelay;
    f->depth               = depth;
    f->born                = cl.time + za::max(delay, 0.f);
    stats.frontsSpawned++;
    return true;
}

// How wide `f`'s marks are to be: a stream thins out smoothly as its blood runs low (vr_gore_flow_thin_tail), as it is
// a narrow one, or a branch of a branch.
[[nodiscard]] float drawnWidth(const FlowFront& f)
{
    const float thinThres = za::clamp(vr_gore_flow_thin_tail.value, 0.f, 1.f);
    const float left      = f.volume / za::max(f.initialVolume, 0.25f);
    float       thin      = f.depth >= 2 ? 1.f : za::clamp((9.f - f.width) / 4.f, 0.f, 1.f);
    if (thinThres > 0.f)
    {
        thin = za::max(thin, za::clamp((thinThres * 1.2f - left) / (thinThres * 0.7f), 0.f, 1.f));
    }
    return f.width * (1.15f - 0.67f * thin);
}

// Stamp one crawling liquid segment from `from` to `to` on `normal`, `width` (drawnWidth's) wide. Its round ends lie on
// the two points: one ending at a ledge's lip is cut by the lip, one starting there comes out from under it.
void stampSegment(const glm::vec3& from,
                  const glm::vec3& to,
                  const glm::vec3& normal,
                  float            width,
                  float            growTime,
                  float            beadSize = 0.f) // a last drop at its end (0: none)
{
    const glm::vec3 delta = projectOnPlane(to - from, normal);
    const float     len   = glm::length(delta);
    if (len < 0.5f)
    {
        return;
    }
    const glm::vec3     mid = (from + to) * 0.5f;
    decals::MarkOptions o;
    o.along           = delta / len;
    o.aspect          = za::clamp(len / (decals::flowCellEnd * za::max(width, 0.5f)), 1.f, 8.f);
    o.grow            = growTime;
    o.growFrom        = 0.20f;
    o.fromStart       = true;
    o.darken          = 0.22f;
    const float halfU = width * 0.5f * o.aspect;
    if (decals::place(decals::Mark::Flow, mid - o.along * halfU, normal, width, o)) // (from its start: its middle at `mid`)
    {
        stats.segmentsLaid++;
        // (Wet underfoot; not noted again where it already is: a flow's many segments pushed the real pools out of the
        // sounds' short list.)
        if (normal.z > 0.65f && width >= 4.5f && !goresound::poolUnder(mid, 0.f))
        {
            goresound::notePool(mid, normal, width * 1.6f);
        }
    }
    if (beadSize > 0.f)
    {
        decals::MarkOptions bead;
        bead.delay    = growTime * 0.65f;
        bead.grow     = 0.35f;
        bead.growFrom = 0.20f;
        bead.darken   = 0.28f;
        decals::place(decals::Mark::Drop, to, normal, za::clamp(beadSize, 1.6f, 6.5f), bead);
    }
}

// ---- Over a ledge ------------------------------------------------------------------------------

// Where a floor ends and a face goes down from it.
struct Lip
{
    glm::vec3 at{0.f};    // a point of the edge, on both planes
    glm::vec3 wallN{0.f}; // the face's normal
    glm::vec3 up{0.f};    // up the face, to the edge
    glm::vec3 along{0.f}; // along the edge
    glm::vec3 out{0.f};   // off the floor, over the edge (in the floor's plane)
};

// The edge of the surface at `pos` (normal `n`) met within `reach` along `dir`: found from beyond it, looking back in
// just under the surface (then further down, under a thin lip).
[[nodiscard]] bool findLip(const glm::vec3& pos, const glm::vec3& n, const glm::vec3& dir, float reach, Lip& lip)
{
    for (const float under : {1.5f, 3.8f})
    {
        glm::vec3 hit, hn;
        float     frac;
        if (!decals::trace(pos + dir * reach - n * under, pos - n * under, hit, hn, frac) || glm::dot(hn, n) >= 0.55f)
        {
            continue;
        }
        lip.wallN = hn;
        lip.up    = safeNormalize(projectOnPlane(n, hn), n);
        lip.along = safeNormalize(glm::cross(hn, n), tangentFallback(hn));
        lip.out   = safeNormalize(projectOnPlane(hn, n), dir);
        lip.at    = hit + lip.up * (glm::dot(pos - hit, n) / za::max(glm::dot(lip.up, n), 0.2f));
        return true;
    }
    return false;
}

constexpr float spillStretch = 1.3f; // a pool's part hanging over a ledge, drawn out down the face by its weight

// The part of the pool mark at `centre` (`size` across, laid with `o`: its cell and its way given) past `lip`, folded
// down onto the face: the same mark, turned about the edge, so that its outline goes on over it unbroken, at every
// moment of its spreading. (Its middle is as far above the edge as the pool's is behind it: only what is under the edge
// is on the face.) `stretch`: drawn out down the face; only for a mark laid along the edge.
void foldOver(const glm::vec3& centre, const Lip& lip, float size, decals::MarkOptions o, float stretch)
{
    const glm::vec3 to   = lip.at - centre;
    const glm::vec3 foot = lip.at - lip.along * glm::dot(to, lip.along);
    o.along              = lip.along * glm::dot(o.along, lip.along) - lip.up * glm::dot(o.along, lip.out);
    o.aspect             = 1.f / stretch;
    decals::place(decals::Mark::Pool, foot + lip.up * (glm::dot(to, lip.out) * stretch), lip.wallN, size * stretch, o);
}

[[nodiscard]] int randomPoolCell()
{
    const int n = decals::variants(decals::Mark::Pool);
    return za::min(static_cast<int>(vrand::range(rng, 0.f, static_cast<float>(n))), n - 1);
}

// Runs down the face from `lip`, from all along the part of it that the pool at `centre` (`size` across, spreading as
// `o`) covers: the most from its middle, each once the pool has reached it.
void spillRuns(const glm::vec3& centre, const Lip& lip, float size, const decals::MarkOptions& o)
{
    const float     radius = size * 0.5f * 0.58f; // (the pool cell's body, and some of its fingers)
    const glm::vec3 to     = lip.at - centre;
    const float     d      = za::max(glm::dot(to, lip.out), 0.f);
    if (d >= radius * 0.95f)
    {
        return;
    }
    const float     half     = za::sqrt(radius * radius - d * d); // of the edge, wet
    const glm::vec3 foot     = lip.at - lip.along * glm::dot(to, lip.along);
    const glm::vec3 wallDown = safeNormalize(projectOnPlane(glm::vec3{0.f, 0.f, -1.f}, lip.wallN), -lip.up);
    const int       most     = 1 + 2 * za::clamp(static_cast<int>(vr_gore_flow_ledge_branches.value + 0.5f), 0, 4);
    const int       count    = za::clamp(static_cast<int>(half * 2.f / 8.f + 0.5f), 1, most);
    const float     scale    = za::clamp(size / 64.f, 0.4f, 1.4f);
    for (int i = 0; i < count; i++)
    {
        const float x = ((static_cast<float>(i) + vrand::range(rng, 0.15f, 0.85f)) / static_cast<float>(count) * 2.f - 1.f) *
                        half * 0.92f;
        const glm::vec3 start = foot + lip.along * x;
        glm::vec3       w, n;
        float           frac;
        if (!decals::trace(start - lip.up * 2.f + lip.wallN * 1.5f, start - lip.up * 2.f - lip.wallN * 1.5f, w, n, frac) ||
            glm::dot(n, lip.wallN) < 0.9f)
        {
            continue; // past the face's end
        }
        // When the pool, easing out from growFrom, gets there.
        const float part  = za::sqrt(d * d + x * x) / radius;
        const float grown = za::clamp((part - o.growFrom) / za::max(1.f - o.growFrom, 0.05f), 0.f, 0.99f);
        const float delay = (1.f - za::sqrt(1.f - grown)) * o.grow + vrand::range(rng, 0.1f, 1.8f);
        const float mass  = za::sqrt(za::max(1.f - (x * x) / (half * half), 0.f)); // 1 in the middle, 0 at the ends
        launchFront(start,
                    lip.wallN,
                    wallDown + lip.along * vrand::range(rng, -0.35f, 0.35f),
                    vrand::range(rng, 0.45f, 1.15f) * (0.3f + 0.7f * mass) * scale *
                        za::clamp(vr_gore_flow_volume.value, 0.2f, 4.f),
                    vrand::range(rng, 8.f, 15.f) * (0.45f + 0.55f * mass) * scale * sizeMult() *
                        za::clamp(vr_gore_flow_width.value, 0.2f, 4.f),
                    0,
                    vrand::range(rng, 8.f, 16.f),
                    delay);
    }
}

// A pool on a floor, `size` across, spreading as `o`; where it reaches past ledges, over them and down their faces.
void placePool(const glm::vec3& where, const glm::vec3& normal, float size, decals::MarkOptions o)
{
    constexpr int   maxLips = 3, ways = 16;
    Lip             lips[maxLips];
    float           dist[maxLips];
    int             count = 0, nearest = 0;
    const float     reach = size * 0.5f * 0.85f;
    const glm::vec3 first = tangentFallback(normal);
    for (int i = 0; i < ways && count < maxLips; i++)
    {
        Lip             lip;
        const glm::vec3 dir = rotateAround(first, normal, static_cast<float>(i) / ways * 6.2831853f);
        if (!findLip(where, normal, dir, reach, lip) || glm::dot(lip.out, dir) < 0.05f)
        {
            continue;
        }
        // The pool's own floor goes up to it (not the far side of a wall, or of a gap).
        glm::vec3       w, n;
        float           frac;
        const glm::vec3 inside = lip.at - lip.out;
        if (!decals::trace(inside + normal * 1.5f, inside - normal * 1.5f, w, n, frac) || glm::dot(n, normal) < 0.9f)
        {
            continue;
        }
        const float d     = za::max(glm::dot(lip.at - where, lip.out), 0.f);
        bool        known = false;
        for (int k = 0; k < count; k++)
        {
            known = known || (glm::dot(lips[k].wallN, lip.wallN) > 0.98f && za::fabs(dist[k] - d) < 1.5f);
        }
        if (!known)
        {
            lips[count] = lip;
            dist[count] = d;
            nearest     = d < dist[nearest] ? count : nearest;
            count++;
        }
    }
    if (count > 0)
    {
        o.variant = randomPoolCell();
        o.along   = lips[nearest].along * (vrand::range(rng, 0.f, 1.f) < 0.5f ? -1.f : 1.f);
    }
    decals::place(decals::Mark::Pool, where, normal, size, o);
    for (int k = 0; k < count; k++)
    {
        foldOver(where, lips[k], size, o, k == nearest ? spillStretch : 1.f);
        spillRuns(where, lips[k], size, o);
        stats.ledgeWraps++;
    }
}

void retireWithBead(FlowFront& f)
{
    decals::MarkOptions bead;
    bead.grow     = 0.4f;
    bead.growFrom = 0.35f;
    bead.darken   = 0.3f;
    decals::place(decals::Mark::Drop, f.pos, f.normal, za::clamp(f.width * 0.95f, 2.2f, 7.5f), bead);
    f.active = false;
}

// bloodrelief: of the ways round `dir` (`stepLen` on), the one that keeps lowest in the texture's relief, a turn
// weighed against it; on a wall never up it (`fall`: the way down, 0 on the level). `rel`: how high it lies there,
// against the texture's average (-1..1, below 0 a groove).
[[nodiscard]] glm::vec3 alongGrooves(
    const surfheight::Face& face,
    const FlowFront&        f,
    const glm::vec3&        dir,
    const glm::vec3&        fall,
    float                   stepLen,
    float                   strength,
    float&                  rel)
{
    constexpr float turns[] = {0.f, 0.26f, -0.26f, 0.55f, -0.55f, 0.9f, -0.9f, 1.3f, -1.3f};
    const bool      falls   = glm::length(fall) > 0.5f;
    glm::vec3       best    = dir;
    float           least   = 1e9f;
    for (const float turn : turns)
    {
        const glm::vec3 way = turn == 0.f ? dir : rotateAround(dir, f.normal, turn);
        if (falls && turn != 0.f && glm::dot(way, fall) < 0.12f)
        {
            continue;
        }
        float high = 0.f;
        for (int k = 1; k <= 4; k++)
        {
            high += surfheight::heightAt(face, f.pos + way * (stepLen * 0.25f * static_cast<float>(k))) *
                    (k == 4 ? 0.4f : 0.2f);
        }
        const float cost = high * 1.6f * strength + turn * turn * (falls ? 0.22f : 0.12f);
        if (cost < least)
        {
            least = cost;
            best  = way;
            rel   = high - face.mean;
        }
    }
    return best;
}

void stepFront(FlowFront& f)
{
    if (!f.active || f.volume <= minFrontVolume || f.steps >= 96 || cl.time - f.born > 32.0)
    {
        retireWithBead(f);
        return;
    }
    if (inLiquid(f.pos + f.normal * 1.5f))
    {
        f.active = false;
        return;
    }

    const glm::vec3 down{0.f, 0.f, -1.f};
    const glm::vec3 gravTan  = projectOnPlane(down, f.normal);
    const float     slopeMag = glm::length(gravTan); // 0 on flat floor, 1 on vertical wall
    const bool      onWall   = f.normal.z < 0.45f && f.normal.z > -0.45f;
    const bool      onSlope  = !onWall && slopeMag > 0.12f;
    const bool      onFloor  = f.normal.z >= 0.45f;

    // Combine current tangent direction, gravity pull (strong on walls & slanted surfaces), and organic meandering.
    glm::vec3 nextDir = f.dir;
    if (slopeMag > 0.06f)
    {
        const glm::vec3 gDir = gravTan / slopeMag;
        const float     pull = onWall ? 0.72f : onSlope ? za::clamp(slopeMag * 0.95f, 0.35f, 0.78f) : 0.22f;
        nextDir              = safeNormalize(nextDir * (1.f - pull) + gDir * pull, gDir);
    }
    const float wobbleScale = (onWall    ? 0.38f
                               : onSlope ? 0.48f
                                         : 0.62f) *
                              za::clamp(vr_gore_flow_wobble.value, 0.f, 4.f);
    nextDir                 = rotateAround(nextDir, f.normal, wanderAngle(f.phase, f.seed) * wobbleScale);
    nextDir                 = safeNormalize(projectOnPlane(nextDir, f.normal), f.dir);

    // Step length scales with current width; flat floors ooze slowly in shorter lobes; slopes/walls run further.
    const float stepLen  = za::clamp(f.width * (onWall ? 0.85f : onSlope ? 0.72f : 0.40f), 2.5f, 11.5f);
    const float growTime = (onWall ? 0.30f : onSlope ? 0.38f : 1.05f) / za::max(gravityRate(), 0.1f);

    // The texture's relief: it turns into the grooves, and goes further in them than over what stands out.
    const float      relief = za::clamp(vr_gore_relief.value, 0.f, 2.f);
    float            rel    = 0.f;
    surfheight::Face face;
    if (relief > 0.f && surfheight::faceAt(world(), f.pos, f.normal, face))
    {
        nextDir = alongGrooves(face, f, nextDir, slopeMag > 0.12f ? gravTan / slopeMag : glm::vec3{0.f}, stepLen, relief, rel);
    }
    f.drawn = f.drawn <= 0.f ? drawnWidth(f) : f.drawn + (drawnWidth(f) - f.drawn) * 0.4f;

    // Probe 1: Forward trace along the surface to catch obstacles, floors at bottom of walls, or concave corners.
    const glm::vec3 liftStart = f.pos + f.normal * 1.6f;
    const glm::vec3 probeEnd  = liftStart + nextDir * stepLen;
    glm::vec3       hitPos, hitNorm;
    float           frac = 1.f;
    if (decals::trace(liftStart, probeEnd, hitPos, hitNorm, frac))
    {
        // Hit a surface ahead (e.g. a wall rivulet hitting the floor crease, or a floor tendril hitting a wall).
        if (onWall && hitNorm.z > 0.6f)
        {
            // Wall rivulet reached the floor! Stamp the final wall segment and form a small floor crease pool.
            stampSegment(f.pos, hitPos, f.normal, f.drawn, growTime);
            decals::MarkOptions po;
            po.delay             = growTime * 0.6f;
            po.grow              = vrand::range(rng, 2.5f, 4.5f);
            po.growFrom          = 0.2f;
            po.darken            = 0.32f;
            const float poolSize = za::clamp(f.width * 2.6f * (0.6f + 0.5f * f.volume), 7.f, 24.f);
            decals::place(decals::Mark::Pool, hitPos, hitNorm, poolSize, po);
            stats.creasePools++;
            // Transition onto the floor with remaining volume (reduced) so it can creep out a little: away from the wall.
            f.dir    = safeNormalize(projectOnPlane(f.normal, hitNorm), tangentFallback(hitNorm));
            f.pos    = hitPos;
            f.normal = hitNorm;
            f.volume *= 0.45f;
            f.width = za::max(2.2f, f.width * 0.9f);
            f.steps++;
            return;
        }
        if (onFloor && za::fabs(hitNorm.z) < 0.45f)
        {
            // Floor tendril hit a vertical wall: up to its foot, then deflect along the wall or stop.
            stampSegment(f.pos, hitPos, f.normal, f.drawn, growTime);
            f.pos                 = hitPos - f.normal * glm::dot(hitPos - f.pos, f.normal) + hitNorm * 0.5f;
            const glm::vec3 along = projectOnPlane(nextDir, hitNorm);
            if (glm::length(along) > 0.25f)
            {
                f.dir = safeNormalize(projectOnPlane(along, f.normal), f.dir);
                f.volume *= 0.72f;
                f.steps++;
                return;
            }
            retireWithBead(f);
            return;
        }
        // Concave bend onto a gentler slope: transition smoothly.
        stampSegment(f.pos, hitPos, f.normal, f.drawn, growTime);
        f.pos    = hitPos;
        f.normal = hitNorm;
        f.dir    = safeNormalize(projectOnPlane(nextDir, hitNorm), tangentFallback(hitNorm));
        f.volume -= 0.09f;
        f.steps++;
        return;
    }

    // Probe 2: Trace down into the surface at `probeEnd` to follow flat floors, slopes, ramps, and walls.
    if (decals::trace(probeEnd + f.normal * 1.2f, probeEnd - f.normal * 5.2f, hitPos, hitNorm, frac))
    {
        const float dotN = glm::dot(hitNorm, f.normal);
        if (dotN > 0.35f)
        {
            const float dist = glm::distance(f.pos, hitPos);
            // Flat ground drains much faster (compact organic pool), while slopes and walls stay liquid and flow far!
            const float baseDrain = onWall    ? za::clamp(vr_gore_flow_wall_drain.value, 0.002f, 0.5f)
                                    : onSlope ? za::clamp(vr_gore_flow_slope_drain.value, 0.002f, 0.5f)
                                              : za::clamp(vr_gore_flow_flat_drain.value, 0.005f, 1.f);
            const float drain     = baseDrain * (dist / 5.5f) * za::clamp(1.f + rel * relief, 0.6f, 1.5f);
            const float nextVol   = f.volume - drain;
            const bool  ending    = nextVol <= minFrontVolume;

            if (dotN < 0.95f)
            {
                stampSegment(f.pos, hitPos, f.normal, f.drawn, growTime); // over a bend: its part on the face it leaves
            }
            stampSegment(f.pos, hitPos, hitNorm, f.drawn, growTime, ending ? f.width * 0.6f : 0.f);

            f.pos    = hitPos;
            f.normal = hitNorm;
            f.dir    = safeNormalize(projectOnPlane(nextDir, hitNorm), nextDir);
            f.volume = nextVol;
            // Stay thick for the first half of the flow, then taper smoothly down into delicate thin rivulets at the end!
            const float volFrac = za::clamp(f.volume / za::max(f.initialVolume, 0.25f), 0.f, 1.f);
            const float taper   = volFrac > 0.48f ? 1.f : (0.18f + 0.82f * (volFrac / 0.48f));
            f.width             = za::max(1.5f, f.maxWidth * taper);
            f.phase += dist * 0.18f;
            f.branchCooldown -= dist;
            f.steps++;

            // Recursive branching: prominent on walls/slopes, subtle/rare on flat ground (no long spider-legs).
            const float branchMult = za::clamp(vr_gore_flow_branch.value, 0.f, 2.f);
            if (!ending && branchMult > 0.f && f.depth < maxBranchDepth() && f.volume >= minBranchVolume &&
                f.branchCooldown <= 0.f)
            {
                const float chance = (onWall ? 0.28f : onSlope ? 0.24f : (f.depth == 0 ? 0.08f : 0.f)) * branchMult;
                if (chance > 0.f && vrand::range(rng, 0.f, 1.f) < chance)
                {
                    const float     side   = vrand::range(rng, 0.f, 1.f) < 0.5f ? -1.f : 1.f;
                    const float     angle  = side * vrand::range(rng, 0.38f, 0.78f);
                    const glm::vec3 bDir   = rotateAround(f.dir, f.normal, angle);
                    const float     share  = vrand::range(rng, 0.36f, 0.48f);
                    const float     bVol   = f.volume * share;
                    const float     bWidth = za::max(2.2f, f.width * vrand::range(rng, 0.56f, 0.76f));
                    if (launchFront(f.pos, f.normal, bDir, bVol, bWidth, f.depth + 1, vrand::range(rng, 10.f, 18.f)))
                    {
                        f.volume *= (1.f - share * 0.58f);
                        f.width          = za::max(2.4f, f.width * 0.88f);
                        f.branchCooldown = vrand::range(rng, 12.f, 22.f);
                        stats.branches++;
                    }
                }
            }
            if (ending)
            {
                f.active = false;
            }
            return;
        }
    }

    // Probe 3: the surface ended under `probeEnd`: over its edge, onto the face under it.
    Lip lip;
    if (f.wraps < 3 && findLip(f.pos, f.normal, nextDir, stepLen, lip) && lip.wallN.z > -0.45f)
    {
        stampSegment(f.pos, lip.at, f.normal, f.drawn, growTime * 0.7f);
        float wet = f.drawn * 0.3f; // of the edge, to either side
        if (onFloor)
        {
            // It gathers at the edge, wider than it came, then goes over it: one small pool, folded over the edge.
            decals::MarkOptions o;
            o.grow           = 1.4f;
            o.growFrom       = 0.3f;
            o.darken         = 0.28f;
            o.variant        = randomPoolCell();
            o.along          = lip.along;
            const float size = za::clamp(f.drawn * vrand::range(rng, 1.5f, 2.1f), 5.f, 36.f);
            decals::place(decals::Mark::Pool, lip.at, f.normal, size, o);
            foldOver(lip.at, lip, size, o, spillStretch);
            wet = size * 0.24f;
        }

        const glm::vec3 wallDown = safeNormalize(projectOnPlane(down, lip.wallN), -lip.up);
        // It keeps some of the way it came along the edge.
        const glm::vec3 over = safeNormalize(wallDown + lip.along * (glm::dot(nextDir, lip.along) * 0.4f), wallDown);
        f.pos                = lip.at;
        f.normal             = lip.wallN;
        f.dir                = over;
        f.wraps++;
        f.branchCooldown = 6.f;
        stats.ledgeWraps++;

        // Thinner runs beside it, from the wet part of the edge.
        const float branchMult = za::clamp(vr_gore_flow_branch.value, 0.f, 2.f);
        const int   ledgeMax   = za::clamp(static_cast<int>(vr_gore_flow_ledge_branches.value + 0.5f), 0, 4);
        if (onFloor && branchMult > 0.f && ledgeMax > 0 && f.depth < maxBranchDepth() && f.volume >= 0.45f)
        {
            const int   extra = f.volume > 1.1f ? ledgeMax : 1;
            const float first = vrand::range(rng, 0.f, 1.f) < 0.5f ? -1.f : 1.f;
            for (int k = 0; k < extra; k++)
            {
                const float     offset = (k % 2 == 0 ? first : -first) * wet * vrand::range(rng, 0.45f, 1.f);
                const glm::vec3 start  = lip.at + lip.along * offset;
                const glm::vec3 under  = start - lip.up * 2.f;
                glm::vec3       sw, sn;
                float           sf;
                if (decals::trace(under + lip.wallN * 1.5f, under - lip.wallN * 1.5f, sw, sn, sf) &&
                    glm::dot(sn, lip.wallN) > 0.85f)
                {
                    const float sideVol   = f.volume * vrand::range(rng, 0.25f, 0.6f);
                    const float sideWidth = za::max(1.8f, f.width * vrand::range(rng, 0.35f, 0.7f));
                    if (launchFront(start,
                                    lip.wallN,
                                    wallDown,
                                    sideVol,
                                    sideWidth,
                                    f.depth + 1,
                                    vrand::range(rng, 8.f, 16.f),
                                    vrand::range(rng, 0.2f, 1.6f)))
                    {
                        stats.branches++;
                    }
                }
            }
        }
        return;
    }

    // Nothing underneath (an overhang, a thin catwalk, a wall's foot over a drop): up to the edge, then dripping off it.
    if ((f.normal.z > 0.3f || onWall) && f.volume >= 0.25f)
    {
        if (!f.atEdge)
        {
            f.atEdge = true;
            stampSegment(f.pos, probeEnd, f.normal, f.drawn, growTime);
        }
        const glm::vec3 dropStart = probeEnd - glm::vec3{0.f, 0.f, 1.5f};
        const glm::vec3 col       = gore::bloodColorAt(dropStart);
        if (gore::dropFrom(0, dropStart, vrand::range(rng, 0.6f, 0.9f), glm::vec4{col, 1.f}, 0.85f))
        {
            stats.dripsOffEdge++;
        }
        f.volume -= 0.3f;
        f.steps += 4;
        f.stepAccum -= vrand::range(rng, 0.3f, 0.9f); // (a drip, not a pour)
        if (f.volume <= minFrontVolume)
        {
            f.active = false;
        }
        return;
    }

    retireWithBead(f);
}

[[nodiscard]] Mover* findOrAddMover(int key)
{
    const za::U32 set      = (static_cast<za::U32>(key) * 2654435761u) >> 25; // (0..127: moverSets)
    const int     first    = static_cast<int>(set) * moverWays;
    int           freeSlot = -1;
    int           oldest   = first;
    double        oldTime  = 1e18;
    static_assert(moverSets == 128);
    for (int i = first; i < first + moverWays; i++)
    {
        if (movers[i].key == key)
        {
            return &movers[i];
        }
        if (movers[i].key == 0 && freeSlot < 0)
        {
            freeSlot = i;
        }
        if (movers[i].lastSeen < oldTime)
        {
            oldTime = movers[i].lastSeen;
            oldest  = i;
        }
    }
    const int idx   = freeSlot >= 0 ? freeSlot : oldest;
    movers[idx]     = Mover{};
    movers[idx].key = key;
    return &movers[idx];
}

constexpr float usualGib = 12.f; // units long: a gib this big or bigger smears as before (gib1.mdl 16, a zombie's 8)

// Entity `num`'s box as drawn (units): its model's by its scale and the network's per-axis one (a small gib's size).
[[nodiscard]] glm::vec3 drawnBox(const entity_t& e, int num)
{
    const client::EntityVr* net   = client::entityVr(num);
    const float             scale = e.scale ? ENTSCALE_DECODE(e.scale) : 1.f;
    return (geom::vec(e.model->maxs) - geom::vec(e.model->mins)) * scale *
           (glm::vec3{1.f} + (net ? net->scale : glm::vec3{0.f}));
}

// A small piece's smear's width, `n` the floor's normal, `way` the way it goes: the piece as drawn, seen along its way. The
// Smear mark's streak is 0.42 of its cell wide (vr_decals.cpp, goreShape); a turned box is wider than what it holds.
[[nodiscard]] float pieceSmearWidth(const entity_t& e, int num, const glm::vec3& n, const glm::vec3& way)
{
    constexpr float streak = 0.42f, filled = 0.85f, least = 1.6f;
    const glm::vec3 across = safeNormalize(glm::cross(n, way), tangentFallback(n));
    const glm::vec3 box    = drawnBox(e, num);
    vec3_t          angles{-e.angles[0], e.angles[1], e.angles[2]}, f, r, u; // (a model's pitch)
    AngleVectors(angles, f, r, u);
    const float width = za::fabs(glm::dot(geom::vec(f), across)) * box.x +
                        za::fabs(glm::dot(geom::vec(r), across)) * box.y + za::fabs(glm::dot(geom::vec(u), across)) * box.z;
    return za::max(least, width * filled / streak);
}

// A player playing here (one a split-screen seat).
struct LocalPlayer
{
    int       num{0};
    glm::vec3 at{0.f};
};

// Scan nearby bloody ragdolls (sampling actual torso/upper/lower body parts!) and props so dragging leaves bold smears.
// Near any player here: the pools and smears are one world's, drawn in every split-screen view.
void scanMovingBodies()
{
    if (!smearEnabled() || !cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    LocalPlayer players[seat::maxSeats];
    int         numPlayers = 0;
    players[numPlayers++]  = {cl.viewentity, geom::vec(cl_entities[cl.viewentity].origin)};
    seat::forEachLocalSeat([&](const SeatCtx& view)
    {
        if (view.viewEntity() != players[0].num && numPlayers < seat::maxSeats)
        {
            players[numPlayers++] = {view.viewEntity(), geom::vec(view.entities()[view.viewEntity()].origin)};
        }
    });
    // (a player's own body: from the others)
    const auto near = [&](const int num, const glm::vec3& at, const float range)
    {
        for (int k = 0; k < numPlayers; k++)
        {
            if (players[k].num != num && glm::distance(at, players[k].at) <= range)
            {
                return true;
            }
        }
        return false;
    };
    for (const int i : entlists::here(ENTLIST_MODEL))
    {
        if (i == players[0].num)
        {
            continue;
        }
        const entity_t& e = cl_entities[i];
        if (!e.model || e.msgtime < cl.mtime[1] - 0.3)
        {
            continue;
        }
        // Check actual ragdoll body parts (e.origin stays at the death site while the ragdoll is dragged!).
        glm::quat rot;
        glm::vec3 partPos;
        float     scale = 1.f;
        if (e.model->type == mod_alias && ragdoll::drawnPart(i, 0, rot, partPos, scale))
        {
            if (near(i, partPos, 640.f))
            {
                // Track torso/pelvis (thick heavy smear) and up to 3 major limbs/chest parts.
                // (a live one only knocked down, unhurt: no blood of its own, as its limbs' trails)
                const bool isBloody = wounds::bloody(&e);
                trackMover(moverKey(MoverKind::Part, i * 8), partPos, isBloody || ragdoll::drawnBleeds(i), 18.f);
                for (int p = 1; p <= 3; p++)
                {
                    if (ragdoll::drawnPart(i, p, rot, partPos, scale))
                    {
                        trackMover(moverKey(MoverKind::Part, i * 8 + p), partPos, isBloody, 12.f);
                    }
                }
            }
            continue;
        }
        const glm::vec3 org = geom::vec(e.origin);
        if (!near(i, org, 512.f))
        {
            continue;
        }
        if (wounds::bloody(&e))
        {
            trackMover(moverKey(MoverKind::Entity, i), org, true, 12.f, &e);
        }
    }
}

void infoCmd()
{
    Con_Printf(
        "bloodflow (vr_gore_flow %g, vr_gore_smear %g): %d/%d active fronts | total: %lld fronts, %lld segments, "
        "%lld ledge wraps, %lld branches, %lld crease pools, %lld edge drips, %lld smears\n",
        vr_gore_flow.value,
        vr_gore_smear.value,
        activeFrontCount(),
        maxFronts(),
        stats.frontsSpawned,
        stats.segmentsLaid,
        stats.ledgeWraps,
        stats.branches,
        stats.creasePools,
        stats.dripsOffEdge,
        stats.smearsLaid);
}

void testCmd()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        Con_Printf("vr_bloodflow_test: needs a map\n");
        return;
    }
    vec3_t fwd, right, up;
    AngleVectors(cl.viewangles, fwd, right, up);
    const glm::vec3 f{fwd[0], fwd[1], fwd[2]};
    const entity_t& pl  = cl_entities[cl.viewentity];
    const glm::vec3 eye = geom::vec(pl.origin) + glm::vec3{0.f, 0.f, 22.f};
    glm::vec3       where, n;
    float           frac;
    if (!decals::trace(eye, eye + f * 256.f, where, n, frac))
    {
        Con_Printf("vr_bloodflow_test: no surface ahead\n");
        return;
    }
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "smear"))
    {
        const glm::vec3 dir = safeNormalize(projectOnPlane(glm::vec3{right[0], right[1], right[2]}, n), tangentFallback(n));
        smear(where, n, dir, 12.f, 36.f, 1.f);
        Con_Printf("vr_bloodflow_test: smear at %.1f %.1f %.1f\n", where.x, where.y, where.z);
        return;
    }
    if (n.z > 0.55f)
    {
        spawnCorpsePool(where, n, 64.f * sizeMult());
        Con_Printf("vr_bloodflow_test: corpse pool + tendrils at %.1f %.1f %.1f (%d active fronts)\n",
                   where.x,
                   where.y,
                   where.z,
                   activeFrontCount());
    }
    else
    {
        spawnWallRun(where, n, 7.f * sizeMult(), 1.4f);
        Con_Printf("vr_bloodflow_test: wall rivulets at %.1f %.1f %.1f (%d active fronts)\n",
                   where.x,
                   where.y,
                   where.z,
                   activeFrontCount());
    }
}

} // namespace

bool enabled()
{
    return vr_gore_flow.value != 0.f && gore::level() > 0 && vr_decals.value != 0.f && world() != nullptr;
}

bool smearEnabled()
{
    return vr_gore_smear.value != 0.f && gore::level() > 0 && vr_decals.value != 0.f && cl.worldmodel != nullptr;
}

void spawnCorpsePool(const glm::vec3& where, const glm::vec3& normal, float size)
{
    if (!enabled() || inLiquid(where + normal * 2.f))
    {
        return;
    }
    const float clamped = za::clamp(size, 28.f, 180.f);

    // 1. Organic multi-lobe central pool (no spiky star!), spreading slowly and darkening as it thickens.
    {
        decals::MarkOptions o;
        o.grow     = vrand::range(rng, 9.f, 14.f);
        o.growFrom = 0.16f;
        o.darken   = 0.32f;
        placePool(where, normal, clamped * vrand::range(rng, 0.85f, 1.05f), o);
    }

    // 2. Spawn 3-4 thick primary flow fronts that blend seamlessly out of the pool:
    // compact thick lobes on flat ground, long thick-to-thin branching streams on slopes/ledges!
    const glm::vec3 down{0.f, 0.f, -1.f};
    const glm::vec3 gravTan  = projectOnPlane(down, normal);
    const float     slopeMag = glm::length(gravTan);
    const bool      slanted  = slopeMag > 0.12f;
    const glm::vec3 baseDir  = slopeMag > 0.08f ? gravTan / slopeMag : tangentFallback(normal);

    const int   count     = clamped > 72.f ? 4 : 3;
    const float baseAngle = vrand::range(rng, 0.f, 6.2831853f);
    for (int i = 0; i < count; i++)
    {
        const float a   = baseAngle + (static_cast<float>(i) + vrand::range(rng, -0.25f, 0.25f)) * (6.2831853f / count);
        glm::vec3   dir = rotateAround(baseDir, normal, a);
        if (slanted)
        {
            // Strong downhill bias on slopes/ramps.
            dir = safeNormalize(dir * 0.38f + (gravTan / slopeMag) * 0.62f, gravTan / slopeMag);
        }
        const glm::vec3 start = where + dir * (clamped * vrand::range(rng, 0.08f, 0.16f));
        glm::vec3       sw, sn;
        float           sf;
        if (!decals::trace(start + normal * 4.f, start - normal * 8.f, sw, sn, sf))
        {
            sw = where;
            sn = normal;
        }
        // Thick primary lobes: compact finite volume on flat ground, generous volume on slopes.
        const bool  lead    = (i == 0);
        const float volMult = za::clamp(vr_gore_flow_volume.value, 0.2f, 4.f);
        const float wMult   = za::clamp(vr_gore_flow_width.value, 0.2f, 4.f);
        const float vol     = (slanted ? (lead ? vrand::range(rng, 1.8f, 2.6f) : vrand::range(rng, 1.1f, 1.7f))
                                       : (lead ? vrand::range(rng, 0.95f, 1.35f) : vrand::range(rng, 0.55f, 0.90f))) *
                              za::clamp(clamped / 64.f, 0.75f, 1.5f) * volMult;
        const float width = (lead ? vrand::range(rng, 18.f, 25.f) : vrand::range(rng, 12.f, 18.f)) * sizeMult() * wMult;
        launchFront(sw, sn, dir, vol, width, 0, slanted ? vrand::range(rng, 10.f, 16.f) : vrand::range(rng, 16.f, 26.f));
    }
}

void spawnGibPool(const glm::vec3& where, const glm::vec3& normal, float size)
{
    if (!enabled() || inLiquid(where + normal * 2.f))
    {
        return;
    }
    decals::MarkOptions o;
    o.grow     = vrand::range(rng, 4.5f, 7.5f);
    o.growFrom = 0.2f;
    o.darken   = 0.3f;
    placePool(where, normal, size, o);

    const glm::vec3 down{0.f, 0.f, -1.f};
    const glm::vec3 gravTan = projectOnPlane(down, normal);
    const glm::vec3 baseDir = glm::length(gravTan) > 0.08f ? glm::normalize(gravTan) : tangentFallback(normal);
    const int       n       = vrand::range(rng, 0.f, 1.f) < 0.6f ? 2 : 1;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 dir = rotateAround(baseDir, normal, vrand::range(rng, -1.4f, 1.4f));
        launchFront(where,
                    normal,
                    dir,
                    vrand::range(rng, 0.45f, 0.85f),
                    vrand::range(rng, 3.0f, 5.0f) * sizeMult(),
                    za::min(1, maxBranchDepth()),
                    14.f);
    }
}

void spawnWallRun(const glm::vec3& where, const glm::vec3& normal, float width, float volumeScale, float delay)
{
    if (!enabled() || width < 1.5f || inLiquid(where + normal * 1.5f))
    {
        return;
    }
    const glm::vec3 down{0.f, 0.f, -1.f};
    const glm::vec3 gravTan = projectOnPlane(down, normal);
    if (glm::length(gravTan) < 0.35f)
    {
        return;
    }
    const glm::vec3 gDir  = glm::normalize(gravTan);
    const glm::vec3 right = safeNormalize(glm::cross(normal, gDir), tangentFallback(normal));
    const int       runs  = width > 5.5f ? 3 : width > 3.2f ? 2 : 1;
    for (int i = 0; i < runs; i++)
    {
        const float     off   = runs == 1 ? 0.f : (static_cast<float>(i) - 0.5f * (runs - 1)) * width * 0.65f;
        const glm::vec3 start = where + right * off + normal * 1.5f;
        glm::vec3       sw, sn;
        float           sf;
        if (!decals::trace(start, start - normal * 4.f, sw, sn, sf))
        {
            sw = where;
            sn = normal;
        }
        const float w = za::clamp(width * vrand::range(rng, 0.42f, 0.72f) * za::clamp(vr_gore_flow_width.value, 0.2f, 4.f),
                                  2.0f,
                                  14.f);
        const float vol = vrand::range(rng, 0.75f, 1.55f) * za::clamp(volumeScale, 0.4f, 2.2f) *
                          za::clamp(vr_gore_flow_volume.value, 0.2f, 4.f);
        launchFront(sw, sn, gDir, vol, w, 0, vrand::range(rng, 8.f, 16.f), delay);
    }
}

void feedStream(const glm::vec3& where, const glm::vec3& normal, float strength, const glm::vec3& velocity)
{
    if (!enabled() || inLiquid(where + normal * 2.f))
    {
        return;
    }
    const float str = za::clamp(strength, 0.15f, 2.f);
    if (normal.z > 0.55f)
    {
        // Floor/slope landing: find or create a pool feeder so the waterfall organically grows & pushes tendrils!
        PoolFeeder* pf = nullptr;
        for (int i = 0; i < maxPoolFeeders; i++)
        {
            if (feeders[i].lastFed > 0.0 && cl.time - feeders[i].lastFed < 15.0 &&
                glm::distance(feeders[i].pos, where) < 22.f)
            {
                pf = &feeders[i];
                break;
            }
        }
        if (!pf)
        {
            pf            = &feeders[feederNext];
            feederNext    = (feederNext + 1) % maxPoolFeeders;
            *pf           = PoolFeeder{};
            pf->pos       = where;
            pf->normal    = normal;
            pf->maxVolume = 6.5f * za::clamp(vr_gore_pools.value, 0.5f, 2.5f);

            decals::MarkOptions o;
            o.grow     = vrand::range(rng, 3.f, 6.f);
            o.growFrom = 0.18f;
            o.darken   = 0.35f;
            placePool(where, normal, vrand::range(rng, 16.f, 24.f) * sizeMult() * za::sqrt(str), o);
        }
        pf->lastFed = cl.time;
        if (pf->fedVolume < pf->maxVolume)
        {
            const float add = 0.45f * str;
            pf->fedVolume += add;
            // Launch a creeping outward/downhill tendril every ~0.9 units of fed volume.
            if (pf->tendrils < 6 && pf->fedVolume >= static_cast<float>(pf->tendrils + 1) * 0.85f)
            {
                const glm::vec3 down{0.f, 0.f, -1.f};
                const glm::vec3 gravTan = projectOnPlane(down, normal);
                const glm::vec3 velTan  = projectOnPlane(velocity, normal);
                glm::vec3 dir = glm::length(gravTan) > 0.1f
                                    ? glm::normalize(gravTan)
                                    : (glm::length(velTan) > 5.f ? glm::normalize(velTan) : tangentFallback(normal));
                dir           = rotateAround(dir, normal, vrand::range(rng, -1.8f, 1.8f));
                launchFront(where,
                            normal,
                            dir,
                            vrand::range(rng, 0.8f, 1.45f) * za::sqrt(str),
                            vrand::range(rng, 4.f, 7.5f) * sizeMult(),
                            0,
                            10.f);
                pf->tendrils++;
            }
        }
    }
    else if (za::fabs(normal.z) < 0.45f)
    {
        spawnWallRun(where, normal, vrand::range(rng, 3.2f, 5.5f) * sizeMult(), str);
    }
}

void smear(const glm::vec3& at, const glm::vec3& normal, const glm::vec3& dir, float width, float length, float strength)
{
    if (!smearEnabled() || width < 1.5f || length < 2.f || inLiquid(at + normal * 1.5f))
    {
        return;
    }
    const glm::vec3     tanDir = safeNormalize(projectOnPlane(dir, normal), tangentFallback(normal));
    decals::MarkOptions o;
    o.along = tanDir;
    o.aspect = za::clamp(length / za::max(width, 1.f), 1.2f, za::max(4.5f, 22.f / za::max(width, 1.f))); // (a narrow one unbroken)
    o.darken = 0.25f + 0.15f * (1.f - za::clamp(strength, 0.f, 1.f));
    if (decals::place(decals::Mark::Smear, at, normal, width, o))
    {
        stats.smearsLaid++;
    }

    // Perturb any active flow fronts right under the smear so dragging/walking through wet pools affects them!
    const float reach = za::max(width * 1.6f, 10.f);
    const int   cap   = maxFronts();
    for (int i = 0; i < cap; i++)
    {
        FlowFront& f = fronts[i];
        if (!f.active || glm::distance(f.pos, at) > reach)
        {
            continue;
        }
        f.dir = safeNormalize(projectOnPlane(f.dir * 0.4f + tanDir * 0.6f, f.normal), f.dir);
        f.volume = za::max(f.volume, za::min(f.volume + 0.12f * strength, 2.2f)); // (never less: a big flow keeps its own)
    }
}

float pieceShare(const entity_t& piece, int num)
{
    if (!piece.model || piece.model->type != mod_alias)
    {
        return 1.f;
    }
    const glm::vec3 box = drawnBox(piece, num);
    return za::clamp(za::max(box.x, za::max(box.y, box.z)) / usualGib, 0.1f, 1.f);
}

void trackMover(int key, const glm::vec3& at, bool bloody, float radius, const entity_t* piece)
{
    if (!smearEnabled() || !cl.worldmodel)
    {
        return;
    }
    Mover* m = findOrAddMover(key);
    if (!m)
    {
        return;
    }
    const bool fresh = (cl.time - m->lastSeen > 0.8) || (m->lastSeen <= 0.0);
    m->lastSeen      = cl.time;
    if (fresh)
    {
        m->lastPos   = at;
        m->lastSmear = at;
        m->hasSmear  = false;
        m->charge    = bloody ? 0.90f : 0.f;
        return;
    }

    // Measure directly from lastSmear so even very slow corpse dragging always accumulates distance and never stalls!
    const glm::vec3 moveVec    = at - m->lastSmear;
    const float     sinceSmear = glm::length(moveVec);
    m->lastPos                 = at;
    if (sinceSmear > 128.f) // ignore teleports
    {
        m->lastSmear = at;
        return;
    }
    const float stepDist = za::clamp(vr_gore_smear_step.value, 1.5f, 24.f);
    if (sinceSmear < stepDist)
    {
        return;
    }

    // Check if near a floor surface (dragged corpse, sliding gib, pushed crate).
    glm::vec3 where, normal;
    float     frac;
    if (!decals::trace(at + glm::vec3{0.f, 0.f, 8.f}, at - glm::vec3{0.f, 0.f, radius + 14.f}, where, normal, frac) ||
        normal.z < 0.5f)
    {
        // Off the floor: measured from here on (not looked for again until it has moved another step, and no smear laid
        // back along the way it flew).
        m->lastSmear = at;
        m->hasSmear  = false;
        return;
    }

    const bool inPool = goresound::poolUnder(where, 10.f);
    if (inPool)
    {
        m->charge = 1.f;
    }
    else if (bloody && m->charge < 0.75f)
    {
        m->charge = 0.90f;
    }

    if (m->charge <= 0.08f)
    {
        m->lastSmear = at;
        m->hasSmear  = false;
        return;
    }

    // Place centered between lastSmear and current position with generous overlap so symmetric Smear cells
    // union seamlessly via min()/GL_MIN into one continuous drag streak with zero segment seams!
    const glm::vec3 mid = (where + (m->hasSmear ? glm::vec3{m->lastSmear.x, m->lastSmear.y, where.z} : where)) * 0.5f;
    const float     overlap = za::clamp(vr_gore_smear_overlap.value, 1.f, 4.f);
    const float     wScale  = za::clamp(vr_gore_smear_width.value, 0.2f, 4.f);
    const float     segLen  = za::clamp(sinceSmear * overlap, 10.f, 42.f);
    const float     usualW  = za::clamp(radius * (0.72f + 0.50f * m->charge) * sizeMult() * wScale, 5.f, 36.f);
    const int       num     = piece ? key - moverKey(MoverKind::Entity, 0) : 0;
    const float     share   = piece ? pieceShare(*piece, num) : 1.f;
    const float segW = share < 1.f ? za::min(usualW, pieceSmearWidth(*piece, num, normal, moveVec) * wScale) : usualW;
    smear(mid, normal, moveVec, segW, segLen, m->charge);
    if (vrand::range(rng, 0.f, 1.f) < za::clamp(vr_gore_smear_drops.value, 0.f, 1.f))
    {
        const glm::vec3 side = safeNormalize(glm::cross(normal, moveVec), tangentFallback(normal));
        const glm::vec3 dp   = where + side * vrand::range(rng, -segW * 0.65f, segW * 0.65f);
        decals::place(decals::Mark::Drop, dp, normal, vrand::range(rng, 2.2f, 4.5f) * sizeMult() * za::max(share, 0.35f));
    }
    m->lastSmear = at;
    m->hasSmear  = true;
    if (!inPool)
    {
        const float drain = za::clamp(vr_gore_smear_drain.value, 0.f, 0.5f);
        m->charge         = za::max(0.f, m->charge - (bloody ? drain : drain * 3.2f));
    }
}

void frame()
{
    QVR_PROFILE("bloodflow");
    if (!cl.worldmodel)
    {
        return;
    }
    const double now = cl.time;
    const float dt = lastTime < 0.0 || now < lastTime || now - lastTime > 0.25 ? 0.016f : static_cast<float>(now - lastTime);
    lastTime = now;

    const float rate = gravityRate();
    if (enabled() && rate > 0.f)
    {
        const int cap    = maxFronts();
        int       budget = maxStepsPerFrame;
        for (int n = 0; n < cap && budget > 0; n++)
        {
            const int  idx = (stepCursor + n) % cap;
            FlowFront& f   = fronts[idx];
            if (!f.active)
            {
                continue;
            }
            const bool  onWall   = f.normal.z < 0.45f && f.normal.z > -0.45f;
            const bool  onSlope  = !onWall && (1.f - f.normal.z * f.normal.z) > 0.015f;
            const float interval = onWall    ? za::clamp(vr_gore_flow_wall_interval.value, 0.02f, 3.f)
                                   : onSlope ? za::clamp(vr_gore_flow_slope_interval.value, 0.03f, 3.f)
                                             : za::clamp(vr_gore_flow_flat_interval.value, 0.04f, 5.f);
            f.stepAccum += dt * rate;
            f.born += static_cast<double>(dt * (1.f - rate)); // (its age, too, goes by how fast it runs)
            if (f.stepAccum >= interval)
            {
                f.stepAccum -= interval;
                stepFront(f);
                budget--;
            }
        }
        stepCursor = (stepCursor + 1) % za::max(1, cap);
    }

    if (smearEnabled() && (now >= nextMoverScan || now < nextMoverScan - 1.0))
    {
        nextMoverScan = now + moverScanGap;
        scanMovingBodies();
    }
}

void clear()
{
    for (FlowFront& f : fronts)
    {
        f = FlowFront{};
    }
    for (PoolFeeder& pf : feeders)
    {
        pf = PoolFeeder{};
    }
    for (Mover& m : movers)
    {
        m = Mover{};
    }
    feederNext    = 0;
    lastTime      = -1.0;
    nextMoverScan = 0.0;
    stepCursor    = 0;
}

void count()
{
    infoCmd();
}

void registerCommands()
{
    Cmd_AddCommand("vr_bloodflow_info", infoCmd);
    Cmd_AddCommand("vr_bloodflow_test", testCmd);
}

} // namespace qvr::bloodflow
