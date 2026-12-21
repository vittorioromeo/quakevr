// vr_bloodflow.cpp -- see vr_bloodflow.hpp.

#include "vr_bloodflow.hpp"

#include "q_types.h"
#include "vr_decals.hpp"
#include "vr_geom.hpp"
#include "vr_gore.hpp"
#include "vr_goresound.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_random.hpp"
#include "vr_trace_client.hpp"
#include "vr_wounds.hpp"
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
#include "Zancle/Chrono/Clock.hpp"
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

za::FastNonCryptoRng rng{static_cast<za::U64>(za::Clock::nowNanoseconds()) ^ 0x9E3779B97F4A7C15ULL};

[[nodiscard]] float sizeMult()
{
    return za::clamp(vr_gore_size.value, 0.25f, 4.f);
}

[[nodiscard]] int maxFronts()
{
    return za::clamp(static_cast<int>(vr_gore_flow_max.value), 16, hardMaxFronts);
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
    float     phase          = 0.f; // noise phase advancing with distance
    float     seed           = 0.f; // per-front wander seed
    float     stepAccum      = 0.f; // time accumulator for stepping
    float     branchCooldown = 0.f; // distance before eligible to branch
    int       depth          = 0;   // 0 = primary, 1..2 = branches
    int       steps          = 0;
    int       wraps          = 0; // ledge wraps performed (capped so it won't loop)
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
    f->born                = cl.time;
    stats.frontsSpawned++;
    return true;
}

// Stamp one crawling liquid segment from `from` to `to` on `normal`.
void stampSegment(const glm::vec3& from,
                  const glm::vec3& to,
                  const glm::vec3& normal,
                  float            width,
                  float            growTime,
                  bool             isEndBead,
                  bool             thinTail)
{
    const glm::vec3 delta = to - from;
    const float     len   = glm::length(delta);
    if (len < 0.5f)
    {
        return;
    }
    const glm::vec3     mid = (from + to) * 0.5f;
    decals::MarkOptions o;
    o.along     = delta / len;
    o.aspect    = za::clamp((len * 1.45f) / za::max(width, 1.f), 1.0f, 3.8f);
    o.grow      = growTime;
    o.growFrom  = 0.20f;
    o.fromStart = true;
    o.darken    = 0.22f;
    o.variant   = thinTail ? 1 : 0; // 0: thick primary liquid flow, 1: delicate thin tail rivulet
    if (decals::place(decals::Mark::Flow, mid, normal, width, o))
    {
        stats.segmentsLaid++;
        // (Wet underfoot; not noted again where it already is: a flow's many segments pushed the real pools out of the
        // sounds' short list.)
        if (normal.z > 0.65f && width >= 4.5f && !goresound::poolUnder(mid, 0.f))
        {
            goresound::notePool(mid, normal, width * 1.6f);
        }
    }
    if (isEndBead)
    {
        decals::MarkOptions bead;
        bead.delay    = growTime * 0.65f;
        bead.grow     = 0.35f;
        bead.growFrom = 0.20f;
        bead.darken   = 0.28f;
        decals::place(decals::Mark::Drop, to, normal, za::clamp(width * (thinTail ? 0.6f : 0.85f), 1.6f, 6.5f), bead);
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
    const float stepLen   = za::clamp(f.width * (onWall ? 0.85f : onSlope ? 0.72f : 0.40f), 2.5f, 11.5f);
    const float growTime  = onWall ? 0.30f : onSlope ? 0.38f : 1.05f;
    const float thinThres = za::clamp(vr_gore_flow_thin_tail.value, 0.f, 1.f);
    const bool thinTail = (f.depth >= 2) || (f.volume / za::max(f.initialVolume, 0.25f) < thinThres) || (f.width < 8.f);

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
            stampSegment(f.pos, hitPos, f.normal, f.width, growTime, false, thinTail);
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
            // Floor tendril hit a vertical wall: deflect along the wall or stop.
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
        stampSegment(f.pos, hitPos, f.normal, f.width, growTime, false, thinTail);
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
            const float drain     = baseDrain * (dist / 5.5f);
            const float nextVol   = f.volume - drain;
            const bool  ending    = nextVol <= minFrontVolume;

            stampSegment(f.pos, hitPos, hitNorm, f.width, growTime, ending, thinTail);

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

    // Probe 3: 90-degree Ledge / Edge Wrap!
    // Surface ended under `probeEnd` (e.g. blood pool reached the edge of a ledge/platform/stair!).
    // Trace backwards underneath the edge to find the vertical wall drop face.
    if (f.wraps < 3)
    {
        const glm::vec3 belowOut = probeEnd - f.normal * 3.8f;
        const glm::vec3 belowIn  = f.pos - f.normal * 3.8f;
        if (decals::trace(belowOut, belowIn, hitPos, hitNorm, frac) && glm::dot(hitNorm, f.normal) < 0.55f)
        {
            // Wrap cleanly over the ledge!
            const glm::vec3 edgePt = f.pos + nextDir * (stepLen * 0.5f);
            stampSegment(f.pos, edgePt, f.normal, f.width * 1.05f, growTime * 0.7f, false, thinTail);

            // Place a connecting edge-lip blot on the vertical face right below the lip.
            decals::MarkOptions lip;
            lip.grow     = 0.35f;
            lip.growFrom = 0.3f;
            lip.darken   = 0.25f;
            decals::place(decals::Mark::Splat, hitPos, hitNorm, za::clamp(f.width * 1.5f, 4.f, 14.f), lip);

            const glm::vec3 wallDown = safeNormalize(projectOnPlane(down, hitNorm), -f.normal);
            f.pos                    = hitPos;
            f.normal                 = hitNorm;
            f.dir                    = wallDown;
            f.wraps++;
            f.branchCooldown = 6.f;
            stats.ledgeWraps++;

            // When a thick floor pool spills over a ledge, spawn extra thinner side-rivulets along the lip.
            const float branchMult = za::clamp(vr_gore_flow_branch.value, 0.f, 2.f);
            const int   ledgeMax   = za::clamp(static_cast<int>(vr_gore_flow_ledge_branches.value + 0.5f), 0, 4);
            if (branchMult > 0.f && ledgeMax > 0 && f.depth < maxBranchDepth() && f.volume >= 0.45f)
            {
                const glm::vec3 ledgeAlong = safeNormalize(glm::cross(hitNorm, down), tangentFallback(hitNorm));
                const int       extra      = za::min(ledgeMax, f.volume > 1.1f ? ledgeMax : 1);
                for (int k = 0; k < extra; k++)
                {
                    const float     sign   = (k == 0 ? 1.f : -1.f) * (vrand::range(rng, 0.f, 1.f) < 0.5f ? 1.f : -1.f);
                    const float     offset = sign * vrand::range(rng, f.width * 0.9f, f.width * 2.2f);
                    const glm::vec3 sideStart = hitPos + ledgeAlong * offset + hitNorm * 1.5f;
                    glm::vec3       sw, sn;
                    float           sf;
                    if (decals::trace(sideStart, sideStart - hitNorm * 4.f, sw, sn, sf) && glm::dot(sn, hitNorm) > 0.85f)
                    {
                        const float sideVol   = f.volume * vrand::range(rng, 0.32f, 0.55f);
                        const float sideWidth = za::max(1.8f, f.width * vrand::range(rng, 0.45f, 0.72f));
                        if (launchFront(sw, sn, wallDown, sideVol, sideWidth, f.depth + 1, vrand::range(rng, 8.f, 16.f)))
                        {
                            stats.branches++;
                        }
                    }
                }
            }
            return;
        }
    }

    // Nothing underneath (an overhang / thin catwalk): drip blood off the edge onto whatever is below!
    if (f.normal.z > 0.3f && f.volume >= 0.25f)
    {
        const glm::vec3 dropStart = probeEnd - glm::vec3{0.f, 0.f, 1.5f};
        const glm::vec3 col       = gore::bloodColorAt(dropStart);
        if (gore::dropFrom(0, dropStart, vrand::range(rng, 0.6f, 0.9f), glm::vec4{col, 1.f}, 0.85f))
        {
            stats.dripsOffEdge++;
        }
        f.volume -= 0.3f;
        f.steps += 4;
        if (f.volume <= minFrontVolume)
        {
            retireWithBead(f);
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

// Scan nearby bloody ragdolls (sampling actual torso/upper/lower body parts!) and props so dragging leaves bold smears.
void scanMovingBodies()
{
    if (!smearEnabled() || !cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const entity_t& pl   = cl_entities[cl.viewentity];
    const glm::vec3 pOrg = geom::vec(pl.origin);
    for (int i = 1; i < cl.num_entities; i++)
    {
        if (i == cl.viewentity)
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
            if (glm::distance(partPos, pOrg) <= 640.f)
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
        if (glm::distance(org, pOrg) > 512.f)
        {
            continue;
        }
        if (wounds::bloody(&e))
        {
            trackMover(moverKey(MoverKind::Entity, i), org, true, 12.f);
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
    return vr_gore_flow.value != 0.f && gore::level() > 0 && vr_decals.value != 0.f && cl.worldmodel != nullptr;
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
        decals::place(decals::Mark::Pool, where, normal, clamped * vrand::range(rng, 0.85f, 1.05f), o);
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
    decals::place(decals::Mark::Pool, where, normal, size, o);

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
            decals::place(decals::Mark::Pool, where, normal, vrand::range(rng, 16.f, 24.f) * sizeMult() * za::sqrt(str), o);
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
    o.along  = tanDir;
    o.aspect = za::clamp(length / za::max(width, 1.f), 1.2f, 4.5f);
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

void trackMover(int key, const glm::vec3& at, bool bloody, float radius)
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
    const float     segW    = za::clamp(radius * (0.72f + 0.50f * m->charge) * sizeMult() * wScale, 5.f, 36.f);
    smear(mid, normal, moveVec, segW, segLen, m->charge);
    if (vrand::range(rng, 0.f, 1.f) < za::clamp(vr_gore_smear_drops.value, 0.f, 1.f))
    {
        const glm::vec3 side = safeNormalize(glm::cross(normal, moveVec), tangentFallback(normal));
        const glm::vec3 dp   = where + side * vrand::range(rng, -segW * 0.65f, segW * 0.65f);
        decals::place(decals::Mark::Drop, dp, normal, vrand::range(rng, 2.2f, 4.5f) * sizeMult());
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

    if (enabled())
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
            f.stepAccum += dt;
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
