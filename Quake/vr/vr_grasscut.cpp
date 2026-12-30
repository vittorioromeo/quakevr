// vr_grasscut.cpp -- cutting the grass with a blade (grasscut; vr_grasscut.hpp).

#include "vr_grasscut.hpp"
#include "vr_amb_moss.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "vr_carvedecor.hpp"
#include "vr_flatplay.hpp"
#include "vr_framestep.hpp"
#include "vr_grass.hpp"
#include "vr_grassburn.hpp"
#include "vr_grasshands.hpp"
#include "vr_treeboughs.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_visible_movers.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>

#include "q_stdinc.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "q_sound.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_grass.hpp"
#ifndef QVR_RELEASE
    #include "vr_tunables_api.hpp"
#endif
#include "vr_mem.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_worldcells.hpp"
#include "vr_hash.hpp"

extern "C" vec3_t lightcolor; // (gl_rlight.c: R_LightPoint's result)

namespace qvr::grass::cut
{
namespace
{

constexpr int         MAX_CLIPS       = 256;   // the clippings' pool (vr_grass_cut_clippings at most this)
constexpr int         SPAWNS_A_FRAME  = 8;     // clippings dropped by one frame's cuts at most
constexpr float       SAMPLE          = 4.f;   // units between the points a blade's sweep is sampled at (half a cell)
constexpr int         MOST_SAMPLES    = 64;    // along the blade, and from last frame's place to now
constexpr float       SHRINK          = 1.f;   // seconds a lying clipping takes to shrink away
constexpr float       FLAT_BELOW      = 160.f; // the flat swing: grass this far under its path is in front of you
constexpr float       FLAT_SWATH      = 6.f;   // the flat swing: its swath, this far either side of its path
constexpr float       CLIP_HALF_WIDTH = 0.7f;  // a clipping's half width (a blade's, a little narrower)
constexpr float       SOUND_GAP       = 0.15f; // seconds between the swishes at most
constexpr float       HALF_PI         = 1.5707963f;
constexpr float       LIE_OVER        = 0.3f;   // a lying clipping, this far over its floor
constexpr float       HOLE_DEEPEST    = 1024.f; // the floor of a hole looked for this far down
constexpr const char* SOUND           = "vr/grass/rustle2.wav";
constexpr glm::vec3   GRASS_COLOUR{0.24f, 0.23f, 0.12f};

struct Clip
{
    glm::vec3 bottom{0.f};
    glm::vec3 vel{0.f};
    glm::vec3 light{0.f};
    glm::vec3 colour{GRASS_COLOUR};
    float     len{0.f};
    float     halfWidth{CLIP_HALF_WIDTH}; // negative for kelp, as on the standing blade
    float     tilt{0.f}; // from upright (radians; pi/2 lying)
    float     tiltSpeed{0.f};
    float     heading{0.f}; // its tilt's way (radians)
    float     headingSpeed{0.f};
    float     floorZ{0.f};
    float     lying{-1.f}; // seconds lying (-1 falling)
    float     seed{0.f};
};

struct BladeHistory
{
    bool      had[2]{false, false}; // a blade swept last frame (its ends below)
    glm::vec3 lastA[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 lastB[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    int       slot[2]{-1, -1};
    int       flatCount[2]{-1, -1}; // the flat swing last cut (lastStrike's count)
    int       frame{-1};
};

struct CutState
{
    Clip                                                                          clips[MAX_CLIPS];
    Blade                                                                         drawn[MAX_CLIPS];
    int                                                                           count{0};
    int                                                                           spawnsThisFrame{0};
    seat::PerSeat<BladeHistory, seat::Lifetime::Client, seat::Replication::Local> blades{"grass blades"};
    double                                                                        nextSound{0.0}; // realtime
    sfx_t*                                                                        sfx{nullptr};
    bool                                                                          sfxLoaded{false};
    glm::vec3                                                                     soundAt{0.f};
    bool                                                                          soundWanted{false};
    Stats                                                                         stats;
    // (cutburn: the projectiles seen last frame, per client entity: their path through the grass this frame)
    VisibleMovers movers;
};

// seat-shared: the local player's blades cut the one grass (one per client).
CutState st;

// carvebits: the world's cells a carve changed since the last frame (vr_worldcells.hpp): the clippings lying there ask
// for their floor again.
cells::Subscriber clipCells{"grass clippings", cells::KindBox | cells::KindBrush, 2.f}; // seat-shared: as st
cells::Taken      clipTaken; // seat-shared: frame()'s scratch

[[nodiscard]] bool on()
{
    return vr_grass.value != 0.f && vr_grass_cut.value != 0.f && cl.worldmodel != nullptr;
}

// (the trees' boughs are cut by the same sweeps, whether grass grows or not: vr_treeboughs.hpp)
[[nodiscard]] bool cutsAny()
{
    return on() || (vr_grass_cut.value != 0.f && treeboughs::any());
}

[[nodiscard]] float hashF(const za::U32 h)
{
    return static_cast<float>(hashU32(h) & 0xffffu) * (1.f / 65535.f);
}

[[nodiscard]] glm::vec3 lightAt(const glm::vec3& p)
{
    if (!cl.worldmodel || !cl.worldmodel->lightdata)
    {
        return glm::vec3{0.85f};
    }
    vec3_t       q{p.x, p.y, p.z + 2.f};
    lightcache_t cache{};
    (void)R_LightPoint(q, 0.f, &cache);
    return glm::clamp(glm::vec3{lightcolor[0], lightcolor[1], lightcolor[2]} * (1.f / 128.f),
                      glm::vec3{0.06f},
                      glm::vec3{2.2f});
}

// Room for one more clipping in the pool: the oldest goes (nullptr: none wanted, or enough this frame).
[[nodiscard]] Clip* newClip()
{
    const int cap = za::clamp(static_cast<int>(vr_grass_cut_clippings.value), 0, MAX_CLIPS);
    if (cap == 0 || st.spawnsThisFrame >= SPAWNS_A_FRAME)
    {
        return nullptr;
    }
    if (st.count >= cap)
    {
        // Keep the newest cap - 1 clips in one pass, even when the limit was just lowered.
        const int discard = st.count - cap + 1;
        for (int i = discard; i < st.count; ++i)
        {
            st.clips[i - discard] = st.clips[i];
        }
        st.count = cap - 1;
    }
    ++st.spawnsThisFrame;
    ++st.stats.spawned;
    Clip& c = st.clips[st.count++];
    c       = Clip{};
    return &c;
}

// Its tumble, of its own hash `k`, thrown by a blade moving at `bladeVel`.
void tumble(Clip& c, const za::U32 k, const glm::vec3& bladeVel)
{
    c.vel          = glm::vec3{bladeVel.x * 0.12f + (hashF(k + 4u) - 0.5f) * 40.f,
                               bladeVel.y * 0.12f + (hashF(k + 5u) - 0.5f) * 40.f,
                               10.f + 25.f * hashF(k + 6u)};
    c.light        = lightAt(c.bottom);
    c.tilt         = 0.1f + 0.4f * hashF(k + 7u);
    c.tiltSpeed    = 3.f + 5.f * hashF(k + 8u);
    c.heading      = 6.2831853f * hashF(k + 9u);
    c.headingSpeed = (hashF(k + 10u) - 0.5f) * 8.f;
    c.seed         = hashF(k + 11u) * 0.999f;
}

// A clipping dropped from the cell at `gx`, `gy` cut to `h` over the floor at `floorZ`: the blade's piece over the cut.
void spawnClip(const int gx, const int gy, const float floorZ, const float h, const glm::vec3& bladeVel, const glm::vec4* blade)
{
    const za::U32 k = static_cast<za::U32>(gx) * 73856093u ^ static_cast<za::U32>(gy) * 19349663u ^
                      static_cast<za::U32>(h * 4.f) * 83492791u;
    if (hashF(k) > 0.55f)
    {
        return; // (not every cut cell drops one)
    }
    const float span = burnmap::cutSpan();
    const float len  = (blade ? blade->w : span * (0.45f + 0.45f * hashF(k + 1u))) - h;
    if (len < 1.5f)
    {
        return;
    }
    Clip* const made = newClip();
    if (!made)
    {
        return;
    }
    const float cell = burnmap::CELL;
    Clip&       c    = *made;
    c.bottom         = blade ? glm::vec3{blade->x, blade->y, blade->z + h}
                             : glm::vec3{(static_cast<float>(gx) + 0.2f + 0.6f * hashF(k + 2u)) * cell,
                                         (static_cast<float>(gy) + 0.2f + 0.6f * hashF(k + 3u)) * cell,
                                         floorZ + h};
    c.len            = len;
    c.floorZ         = blade ? blade->z : floorZ;
    if (worldtrace::clientLiquidContents({c.bottom.x, c.bottom.y, c.floorZ + 2.f}) == CONTENTS_WATER)
    {
        c.halfWidth = -CLIP_HALF_WIDTH;
    }
    tumble(c, k, bladeVel);
}

// The cut at sample `p` (`flatHeight` >= 0: the flat swing's, grass under a path over it cut to that); true if newly cut.
bool cutPoint(const glm::vec3& p, const float span, const float minH, const float flatHeight, const glm::vec3& vel, const float below)
{
    float floorZ = 0.f;
    bool  sparse = false;
    if (!grass::turfBelow(p, below, floorZ, &sparse))
    {
        return false;
    }
    if (carvedecor::supportGone(glm::vec3{p.x, p.y, floorZ}, glm::vec3{0.f, 0.f, -1.f}))
    {
        return false; // (a hole: the turf and its blades went with the carve)
    }
    float h = p.z - floorZ;
    if (h >= span)
    {
        if (flatHeight < 0.f)
        {
            return false;
        }
        h = flatHeight;
    }
    h               = za::max(h, minH);
    const float cur = burnmap::cutAt(p);
    if (cur >= 0.f && cur <= h)
    {
        return false;
    }
    glm::vec4 blade{};
    if (sparse && !grass::cutBlade(p, floorZ, h, blade))
        return false;
    if (!grass::cutReachesTurf(p, floorZ) || !burnmap::cut(glm::vec2{p}, h))
    {
        return false;
    }
    const int gx = static_cast<int>(za::floor(p.x / burnmap::CELL));
    const int gy = static_cast<int>(za::floor(p.y / burnmap::CELL));
    if (sparse && cur >= 0.f)
        blade.w = za::min(blade.w, cur);
    spawnClip(gx, gy, floorZ, h, vel, sparse ? &blade : nullptr);
    st.soundAt     = p;
    st.soundWanted = true;
    return true;
}

[[nodiscard]] int countFor(const float len)
{
    return za::clamp(static_cast<int>(za::ceil(len / SAMPLE)), 1, MOST_SAMPLES);
}

// The flat screen swing of hand `h` (a new blow's strike begun): its path cut (vr_grass_cut_flat 1: the grass under it
// in front of you too). The cells cut.
int flatSwing(BladeHistory& blade, const int h)
{
    float since = 0.f, mass = 0.f;
    int   count = 0;
    if (!flatplay::lastStrike(h, since, count, mass))
    {
        return 0;
    }
    if (count == blade.flatCount[h] || since < 0.f)
    {
        return 0;
    }
    blade.flatCount[h] = count;
    if (since > 0.5f)
    {
        return 0; // (a blow from before: its count first seen now)
    }
    float at[3 * 4], rad[4], vel[3 * 4], ha[3], hb[3];
    int   slot = -2;
    (void)grass::grasshands::handPoints(h, at, rad, vel, 4, ha, hb, slot);
    glm::vec3 pts[flatplay::strikePathMost];
    int       n = 0;
    if (!grass::grasshands::bladeHeld(h, slot) || !flatplay::strikePath(h, pts, n) || n < 2)
    {
        return 0;
    }
    const float     span  = burnmap::cutSpan();
    const float     minH  = za::clamp(vr_grass_cut_min.value, 0.f, 64.f);
    const qmodel_t* model = weapons::heldModel(h);
    const bool      spear = model && q_strcasestr(model->name, "spear");
    const float     flatH = !spear && vr_grass_cut_flat.value != 0.f
                                ? za::max(za::clamp(vr_grass_cut_flat_height.value, 0.f, 64.f), minH)
                                : -1.f;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec2 fwd   = glm::length(glm::vec2{pts[n - 1] - eye}) > 1.f ? glm::normalize(glm::vec2{pts[n - 1] - eye})
                                                                           : glm::vec2{1.f, 0.f};
    int             cells = 0;
    for (int i = 0; i + 1 < n; ++i)
    {
        const int       k = countFor(glm::length(pts[i + 1] - pts[i]));
        const glm::vec3 v = (pts[i + 1] - pts[i]) * 30.f;
        // (the blade's own width across its way: a swath, not a line)
        const glm::vec2 way  = glm::vec2{pts[i + 1] - pts[i]};
        const glm::vec2 side = glm::length(way) > 0.01f ? glm::vec2{-way.y, way.x} / glm::length(way) * FLAT_SWATH
                                                        : glm::vec2{-fwd.y, fwd.x} * FLAT_SWATH;
        for (const glm::vec3& wide : {glm::vec3{side, 0.f}, glm::vec3{0.f, 0.f, FLAT_SWATH}})
        {
            (void)treeboughs::cut(pts[i] - wide, pts[i] + wide, pts[i + 1] - wide, pts[i + 1] + wide, v);
        }
        if (!on())
        {
            continue;
        }
        for (int j = 0; j <= k; ++j)
        {
            const glm::vec3 p = pts[i] + (pts[i + 1] - pts[i]) * (static_cast<float>(j) / static_cast<float>(k));
            if (glm::dot(glm::vec2{p - eye}, fwd) < 8.f)
            {
                continue; // (only in front of you)
            }
            if (spear)
            {
                cells += cutPoint(p, span, minH, -1.f, v, span + 8.f) ? 1 : 0;
                continue;
            }
            for (const float s : {-1.f, 0.f, 1.f})
            {
                const glm::vec3 q{p.x + side.x * s, p.y + side.y * s, p.z};
                cells += cutPoint(q, span, minH, flatH, v, flatH >= 0.f ? FLAT_BELOW : span + 8.f) ? 1 : 0;
            }
        }
    }
    st.stats.flatSwings += cells > 0 ? 1u : 0u;
    return cells;
}

// A clipping can drift across a slope or off a ledge. Trace at its landing
// coordinates once, then again only if a carve takes its support.
[[nodiscard]] bool floorUnder(Clip& c)
{
    const glm::vec3 at{c.bottom.x, c.bottom.y, c.floorZ};
    if (c.lying >= 0.f && !carvedecor::supportGone(at, glm::vec3{0.f, 0.f, -1.f}))
    {
        return true;
    }
    const glm::vec3 end{at.x, at.y, at.z - HOLE_DEEPEST};
    const float     top = za::max(at.z, c.bottom.z);
    auto            tr  = worldtrace::worldOnly(glm::vec3{at.x, at.y, top + (c.lying < 0.f ? 12.f : 1.f)}, end);
    // Keep the high start for uphill drift, retry below a low ceiling only when blocked.
    if (tr.startsolid && c.lying < 0.f)
        tr = worldtrace::worldOnly(glm::vec3{at.x, at.y, top + 1.f}, end);
    if (tr.startsolid || tr.fraction >= 1.f)
    {
        return false;
    }
    const float z = tr.endpos[2];
    // Lay the clipping along the slope rather than horizontally above it.
    if (tr.plane.normal[2] > 0.1f)
    {
        const float uphill = tr.plane.normal[0] * za::cos(c.heading) + tr.plane.normal[1] * za::sin(c.heading);
        c.tilt             = HALF_PI + za::atan2(uphill, tr.plane.normal[2]);
    }
    if (z < c.floorZ - 0.5f)
    {
        c.floorZ = z;
        c.vel    = glm::vec3{0.f, 0.f, za::min(c.vel.z, 0.f)};
        c.lying  = -1.f;
        ++st.stats.refloored;
    }
    else if (c.lying < 0.f)
    {
        c.floorZ = z;
    }
    return true;
}

void clipsStep(const float dt)
{
    const float life = za::clamp(vr_grass_cut_clip_life.value, 0.f, 120.f);
    int         w    = 0;
    st.stats.falling = 0;
    for (int i = 0; i < st.count; ++i)
    {
        Clip& c = st.clips[i];
        if (c.lying >= 0.f && clipTaken.any() && clipTaken.meets(c.bottom - 1.f, c.bottom + 1.f) && !floorUnder(c))
        {
            continue;
        }
        if (c.lying < 0.f)
        {
            c.vel.z          = za::max(c.vel.z - 260.f * dt, -70.f); // (light: it flutters down)
            const bool  sunk = c.vel.x == 0.f && c.vel.y == 0.f;     // (into a hole: straight down, clear of its sides)
            const float sway = sunk ? 0.f : za::sin(c.heading * 3.f + static_cast<float>(cl.time) * 9.f) * 14.f;
            c.bottom += c.vel * dt + glm::vec3{-za::sin(c.heading), za::cos(c.heading), 0.f} * (sway * dt);
            c.tilt = za::min(c.tilt + c.tiltSpeed * dt, HALF_PI);
            c.heading += c.headingSpeed * dt;
            if (c.bottom.z <= c.floorZ + LIE_OVER && c.vel.z <= 0.f && !floorUnder(c))
            {
                continue; // (over a hole with no floor)
            }
            if (c.bottom.z <= c.floorZ + LIE_OVER && c.vel.z <= 0.f)
            {
                c.bottom.z = c.floorZ + LIE_OVER;
                c.lying    = 0.f;
            }
            else
            {
                ++st.stats.falling;
            }
        }
        else
        {
            c.lying += dt;
        }
        const float share = c.lying < 0.f ? 1.f : za::clamp(1.f - (c.lying - life) / SHRINK, 0.f, 1.f);
        if (share <= 0.f)
        {
            continue;
        }
        st.clips[w] = c;
        Blade& b    = st.drawn[w];
        ++w;
        const glm::vec3 axis{za::sin(c.tilt) * za::cos(c.heading), za::sin(c.tilt) * za::sin(c.heading), za::cos(c.tilt)};
        b.posHeight  = glm::vec4{c.bottom, c.len * share};
        b.normYaw    = glm::vec4{axis, c.heading + HALF_PI};
        b.lightWidth = glm::vec4{c.light, c.halfWidth * (0.4f + 0.6f * share)};
        b.floorSeed  = glm::vec4{c.colour, 2.f + c.seed};
    }
    st.count           = w;
    st.stats.clippings = static_cast<za::U32>(w);
}

void playSound()
{
    if (!st.soundWanted || vr_grass_sound.value == 0.f || realtime < st.nextSound)
    {
        st.soundWanted = false;
        return;
    }
    st.soundWanted  = false;
    const float vol = 0.35f * za::clamp(vr_grass_cut_sound.value, 0.f, 4.f) *
                      za::clamp(vr_grass_sound_volume.value, 0.f, 4.f);
    if (vol <= 0.f)
    {
        return;
    }
    if (!st.sfxLoaded)
    {
        st.sfxLoaded = true;
        st.sfx       = S_PrecacheSound(SOUND);
    }
    if (!st.sfx)
    {
        return;
    }
    st.nextSound = realtime + SOUND_GAP;
    vec3_t org{st.soundAt.x, st.soundAt.y, st.soundAt.z};
    S_StartSoundPitch(0, 0, st.sfx, org, za::min(vol, 1.f), 1.5f, 1.45f + 0.1f * hashF(static_cast<za::U32>(st.stats.cells)));
}

void clearClips()
{
    st.count           = 0;
    st.stats.clippings = 0;
    st.stats.falling   = 0;
}

void clientReset()
{
    clearClips();
    st.stats = Stats{};
    st.movers.clear();
}
// seat-shared: a registration, not state.
mem::Reset cutClientStateReset{"grasscut", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};

// vr_grass_cut_bench [frames]: the cut's own CPU time a frame (frame(): the hands' blades, the clippings, the sweeps),
// its first half idle (nothing cut), then a blade swept on through the grass where you look, 6 units a frame (a fresh
// swath: the cells, clippings and burn map tiles a real sweep makes).
struct CutBench
{
    int       frames{0}; // left
    int       total{0};
    glm::vec3 from{0.f};
    glm::vec2 fwd{1.f, 0.f};
    double    idleMs{0.0}, idleMost{0.0}, sweepMs{0.0}, sweepMost{0.0};
    int       idleN{0}, sweepN{0};
    za::U32   cells0{0}, uploads0{0};
};
// seat-shared: one bench at a time.
CutBench bench;

[[nodiscard]] bool benchSweeping()
{
    return bench.frames > 0 && bench.frames <= bench.total / 2;
}

void benchStep()
{
    if (!benchSweeping())
    {
        return;
    }
    const float     k = static_cast<float>(bench.total / 2 - bench.frames) * 6.f;
    const glm::vec2 side{-bench.fwd.y, bench.fwd.x};
    const glm::vec3 d{bench.fwd.x * k, bench.fwd.y * k, 0.f};
    const glm::vec3 s{side.x * 20.f, side.y * 20.f, 0.f};
    const glm::vec3 step{bench.fwd.x * 6.f, bench.fwd.y * 6.f, 0.f};
    (void)sweep(bench.from + d - s, bench.from + d + s, bench.from + d - s + step, bench.from + d + s + step, step * 72.f);
}

void benchNote(const double ms)
{
    if (bench.frames <= 0)
    {
        return;
    }
    if (benchSweeping())
    {
        bench.sweepMs += ms;
        bench.sweepMost = za::max(bench.sweepMost, ms);
        ++bench.sweepN;
    }
    else
    {
        bench.idleMs += ms;
        bench.idleMost = za::max(bench.idleMost, ms);
        ++bench.idleN;
    }
    if (--bench.frames == 0)
    {
        Con_Printf(
            "vr_grass_cut_bench: idle %.4f ms a frame (most %.4f, %d frames); sweeping %.4f ms (most %.4f, %d "
            "frames): %u cells cut, %u burn map tiles sent, %d clippings\n",
            bench.idleN ? bench.idleMs / bench.idleN : 0.0,
            bench.idleMost,
            bench.idleN,
            bench.sweepN ? bench.sweepMs / bench.sweepN : 0.0,
            bench.sweepMost,
            bench.sweepN,
            st.stats.cells - bench.cells0,
            burnmap::stats().uploadsTotal - bench.uploads0,
            st.count);
    }
}

} // namespace

int sweep(const glm::vec3& a0, const glm::vec3& b0, const glm::vec3& a1, const glm::vec3& b1, const glm::vec3& vel)
{
    if (!on())
    {
        return 0;
    }
    const float span = burnmap::cutSpan();
    const float minH = za::clamp(vr_grass_cut_min.value, 0.f, 64.f);
    // (a cheap way out: none of the sweep's corners nor its middle within the blades' reach over grass; each corner
    // tried, not the lowest alone: a sweep from stone onto turf, or over a step, still cuts: gemrev medium 3)
    const auto reaches = [span](const glm::vec3& p)
    {
        float floorZ = 0.f;
        return grass::turfBelow(p, span + 64.f, floorZ) && p.z - floorZ <= span + 2.f;
    };
    if (!reaches(a0) && !reaches(b0) && !reaches(a1) && !reaches(b1) && !reaches((a0 + b0 + a1 + b1) * 0.25f))
    {
        return 0;
    }
    const int across = countFor(za::max(glm::length(a1 - a0), glm::length(b1 - b0)));
    const int along  = countFor(za::max(glm::length(b0 - a0), glm::length(b1 - a1)));
    int       cells  = 0;
    for (int i = 0; i <= across; ++i)
    {
        const float     s = static_cast<float>(i) / static_cast<float>(across);
        const glm::vec3 a = a0 + (a1 - a0) * s;
        const glm::vec3 b = b0 + (b1 - b0) * s;
        for (int j = 0; j <= along; ++j)
        {
            const glm::vec3 p = a + (b - a) * (static_cast<float>(j) / static_cast<float>(along));
            cells += cutPoint(p, span, minH, -1.f, vel, span + 8.f) ? 1 : 0;
        }
    }
    st.stats.cells += static_cast<za::U32>(cells);
    st.stats.sweeps += cells > 0 ? 1u : 0u;
    return cells;
}

int shotLine(const glm::vec3& from, const glm::vec3& to)
{
    // (cutburn, his VR note 2026-12-05 16:31: "gunfire would also cut blades of grass a little bit, so maybe not as
    // intense as a bladed weapon": a share (vr_grass_cut_shot) of the 8-unit cells the path goes through low in the
    // blades cut to its height; which ones hashed from the cell and the shot's start: the same on every client)
    const float share = za::clamp(vr_grass_cut_shot.value, 0.f, 1.f);
    const float len   = glm::length(to - from);
    if (share > 0.f && cutsAny())
    {
        (void)treeboughs::shot(from, to, share);
    }
    if (!on() || share <= 0.f || len < 1.f)
    {
        return 0;
    }
    const float     span  = burnmap::cutSpan();
    const float     minH  = za::clamp(vr_grass_cut_min.value, 0.f, 64.f);
    const glm::vec3 dir   = (to - from) / len;
    const za::U32   seed  = hashU32(static_cast<za::U32>(static_cast<za::I32>(from.x * 8.f)) * 73856093u ^
                                    static_cast<za::U32>(static_cast<za::I32>(from.y * 8.f)) * 19349663u ^
                                    static_cast<za::U32>(static_cast<za::I32>(from.z * 8.f)) * 83492791u);
    const int       steps = za::min(static_cast<int>(za::ceil(len / SAMPLE)), 1024);
    const float     cell  = burnmap::CELL;
    int             cells = 0;
    za::U64         last  = 0;
    for (int i = 0; i <= steps; ++i)
    {
        // Test each cell at its lowest sample. A downward shot can enter the
        // impact cell above the tips and stay in it all the way to the floor.
        const int       step = dir.z < 0.f ? steps - i : i;
        const float     dist = static_cast<float>(step) * SAMPLE;
        const glm::vec3 p    = dist >= len ? to : from + dir * dist;
        const za::I32 gx = static_cast<za::I32>(za::floor(p.x / cell)), gy = static_cast<za::I32>(za::floor(p.y / cell));
        const za::U64 key = (static_cast<za::U64>(static_cast<za::U32>(gx)) << 32) | static_cast<za::U32>(gy);
        if (i && key == last)
        {
            continue; // (one draw a cell)
        }
        last = key;
        if (hashF(seed ^ (static_cast<za::U32>(gx) * 2654435761u) ^ (static_cast<za::U32>(gy) * 40503u)) >= share)
        {
            continue;
        }
        cells += cutPoint(p, span, minH, -1.f, dir * 300.f, span + 2.f) ? 1 : 0;
    }
    st.stats.cells += static_cast<za::U32>(cells);
    return cells;
}

void frame(const SeatStep& seat, const WorldStep* world)
{
    const SeatCtx& view  = seat.ctx();
    BladeHistory&  blade = st.blades.get(view);
    if (blade.frame != host_framecount - 1)
    {
        blade.had[0] = blade.had[1] = false;
    }
    blade.frame = host_framecount;
    if (world)
    {
        st.stats.lastSpeed = 0.f;
        st.spawnsThisFrame = 0;
    }
    if (!on() && st.count > 0)
    {
        clearClips();
    }
    const bool blades = cutsAny();
    const bool moss   = ambmoss::takesShots();
    if (!blades)
    {
        blade.had[0] = blade.had[1] = false;
        if (!moss)
            return;
    }
    const double t0      = Sys_DoubleTime();
    const int    spawned = st.spawnsThisFrame;
    for (int h = 0; blades && h < 2; ++h)
    {
        glm::vec3  a{0.f}, b{0.f}, vel{0.f};
        const bool held = grass::grasshands::bladeSweep(h, 0.f, a, b, vel); // (any speed: the threshold below)
        if (held)
        {
            const int slot     = weapons::slotForModel(weapons::heldModel(h));
            blade.had[h]       = blade.had[h] && slot == blade.slot[h];
            blade.slot[h]      = slot;
            const float speed  = glm::length(vel);
            st.stats.lastSpeed = za::max(st.stats.lastSpeed, speed);
            if (speed >= za::clamp(vr_grass_cut_speed.value, 0.f, 2000.f))
            {
                // (from where it was last frame, held then too; else its place now alone)
                const glm::vec3 a0 = blade.had[h] ? blade.lastA[h] : a, b0 = blade.had[h] ? blade.lastB[h] : b;
                (void)sweep(a0, b0, a, b, vel);
                (void)treeboughs::cut(a0, b0, a, b, vel);
            }
        }
        blade.had[h]   = held;
        blade.lastA[h] = a;
        blade.lastB[h] = b;
        if (flatplay::active())
        {
            const int cells = flatSwing(blade, h);
            st.stats.cells += static_cast<za::U32>(cells);
        }
    }
    // A projectile might be visible only to this seat. The shared history
    // suppresses duplicate shots without advancing clippings more than once.
    const bool foliage = blades && vr_grass_cut_shot.value > 0.f;
    if (foliage || moss)
    {
        st.movers.visit(view,
                        0.f,
                        [foliage, moss](const qmodel_t&, const glm::vec3& from, const glm::vec3& at, float dist2, float dt)
        {
            const float minMove = 400.f * dt;
            if (dist2 > minMove * minMove)
            {
                if (moss)
                    (void)ambmoss::shotLine(from, at);
                if (foliage)
                    (void)shotLine(from, at);
            }
        });
    }
    if (!blades)
        return;
    if (!world)
    {
        // Refresh the draw list for new clippings without advancing old ones twice.
        if (st.spawnsThisFrame != spawned)
        {
            clipsStep(0.f);
        }
        playSound();
        return;
    }
    benchStep();
    (void)cells::take(clipCells, clipTaken);
    if (st.count > 0)
    {
        // (dt 0 too, paused or a first frame: st.drawn made again for this frame's clippings, a new one's included;
        // gemrev medium 2)
        clipsStep(world->seconds(0.1));
    }
    playSound();
    st.stats.lastMs = (Sys_DoubleTime() - t0) * 1000.0;
    benchNote(st.stats.lastMs);
}

void dropBit(const glm::vec3& at, const glm::vec3& vel, const float len, const glm::vec3& colour)
{
    Clip* const made = on() ? newClip() : nullptr;
    if (!made)
    {
        return;
    }
    Clip& c         = *made;
    c.bottom        = at;
    c.colour        = colour;
    c.len           = len;
    const trace_t t = worldtrace::worldOnly(at, at - glm::vec3{0.f, 0.f, HOLE_DEEPEST});
    c.floorZ        = t.startsolid ? at.z : t.endpos[2];
    tumble(c,
           static_cast<za::U32>(static_cast<za::I32>(at.x * 4.f)) * 73856093u ^
               static_cast<za::U32>(static_cast<za::I32>(at.y * 4.f)) * 19349663u ^
               static_cast<za::U32>(static_cast<za::I32>(at.z * 4.f)) * 83492791u,
           vel);
    st.soundAt     = at;
    st.soundWanted = true;
}

const Blade* clippings(int& count)
{
    count = st.count;
    return st.count > 0 ? st.drawn : nullptr;
}

const Stats& stats()
{
    return st.stats;
}

void hovering(const glm::vec3& at, const float radius, int& near, int& lying, int& over)
{
    near = lying = over = 0;
    for (int i = 0; i < st.count; ++i)
    {
        const Clip& c = st.clips[i];
        if (glm::length(glm::vec2{c.bottom - at}) > radius)
        {
            continue;
        }
        ++near;
        lying += c.lying >= 0.f ? 1 : 0;
        over += c.lying >= 0.f && !worldtrace::clientSolid(c.bottom - glm::vec3{0.f, 0.f, LIE_OVER + 0.7f}) ? 1 : 0;
    }
}

// ---- commands and vr_grass_cut_test -----------------------------------------------------------------------------------

namespace
{

constexpr const char* TEST_NAME    = "vr_grass_cut_test";
constexpr int         TEST_GIVE_UP = 3000; // frames any one step may wait (a safety net: "timed out")
constexpr int         TEST_SETTLE  = 4;
constexpr int         STILL_FRAMES = 36; // the axe held still in the blades (1/2 s)
constexpr float       PLAYER_FEET  = 24.f;
constexpr float       LINE_Y       = 46.f; // the hand's sweep line, ahead of you (+y)
constexpr float HAND_UP = 18.f; // the hand over the floor (the axe pointed down ahead of it, its head clear of the floor)
constexpr float AWAY = 4000.f;

enum class TestStep : za::U8
{
    Off,
    Load,
    Place,
    Probe,   // the grass counted on the GPU before any cut
    HandSet, // VR: the axe in the main hand, low ahead
    Slow,
    OffFast,
    Fast,
    Crowbar,     // cutburn: the crowbar first, resting in the grass as the axe will, the blade speed 0: nothing cut
    FlatCrowbar, // cutburn, flat: the crowbar's swing first: nothing cut
    FlatSet,     // flat screen: the axe out, looking down at the grass
    FlatSwing,
    Fall, // the clippings coming down
    Gone, // and shrinking away
    Cut,  // a wide cut at your feet: the grass counted again
    Away, // far off: its grass chunk freed
    Back, // back: grown again, the cut still there
    Walkway,
    Grout,
};

struct TestTunable
{
    const Tunable* tunable;
    const char*    value;
};
constexpr za::SizeT TEST_TUNABLE_COUNT                = 9;
const TestTunable   TEST_TUNABLES[TEST_TUNABLE_COUNT] = {
    {&vr_grass_cut, "1"},
    {&vr_grass_cut_speed, "80"},
    {&vr_grass_cut_min, "3"},
    {&vr_grass_cut_clippings, "48"},
    {&vr_grass_cut_clip_life, "0.5"},
    {&vr_grass_cut_regrow, "0"},
    {&vr_grass_cut_flat, "1"},
    {&vr_grass_cut_flat_height, "5"},
    {&vr_grass_cut_shot, "0.5"}, // the partial-cut check needs a fractional share
};

struct CutTest
{
    TestStep                                  step{TestStep::Off};
    testkit::Tally                            tally;
    za::String                                map;
    int                                       frames{0};
    int                                       settled{0};
    glm::vec3                                 spot{0.f}; // the grassy floor's middle (its floor's height)
    za::U64                                   before{0}; // the grass's GPU samples before any cut
    za::U64                                   cutSamples{0};
    za::U64                                   lastSamples{0}; // (Back: the last count)
    bool                                      probing{false};
    bool                                      flat{false};
    float                                     fastest{0.f}; // the fastest blade seen in a sweep
    float                                     sampleCut{-1.f};
    int                                       crowbarStrikes{-1}; // (FlatCrowbar: the blows' count when it swung)
    za::String                                savedGrout;
    za::String                                savedGrass;
    za::Array<za::String, TEST_TUNABLE_COUNT> saved;
};

// seat-shared: one test at a time, the local game's (it loads maps).
CutTest test;

void check(const bool ok, const char* what)
{
    test.tally.check(ok, TEST_NAME, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", TEST_NAME, what);
    }
}

void setTunable(const Tunable& t, const char* value)
{
#ifndef QVR_RELEASE
    tunableSet(tunableIndex(t.name), value);
#else
    (void)t;
    (void)value;
#endif
}

void testTunables(const bool set)
{
#ifndef QVR_RELEASE
    for (za::SizeT i = 0; i < TEST_TUNABLE_COUNT; ++i)
    {
        const int id = tunableIndex(TEST_TUNABLES[i].tunable->name);
        if (set)
        {
            test.saved[i] = tunableChanged(id) ? za::String{TEST_TUNABLES[i].tunable->string} : za::String{};
            tunableSet(id, TEST_TUNABLES[i].value);
        }
        else if (test.saved[i].empty())
        {
            tunableReset(id);
        }
        else
        {
            tunableSet(id, test.saved[i].cStr());
        }
    }
#else
    (void)set;
#endif
}

void finish()
{
    testTunables(false);
    Cvar_SetQuick(&vr_grass, test.savedGrass.cStr());
    Cvar_SetQuick(&vr_grass_grout, test.savedGrout.cStr());
    if (!test.flat)
    {
        Cbuf_AddText("-grabright\nvr_mock_button main grip 0\nvr_mock_hand_aim main off\n");
    }
    Cbuf_AddText("-attack\nvr_grass_burn_show 0\n");
    test.tally.verdict(TEST_NAME);
    test.step = TestStep::Off;
}

void next(const TestStep s)
{
    test.step    = s;
    test.frames  = 0;
    test.settled = 0;
}

[[nodiscard]] float floorAt(const glm::vec3& p)
{
    float z = test.spot.z;
    return grass::turfBelow(glm::vec3{p.x, p.y, test.spot.z + 48.f}, 96.f, z) ? z : test.spot.z;
}

[[nodiscard]] glm::vec3 overTurf(const float x, const float y, const float up)
{
    const glm::vec3 p = test.spot + glm::vec3{x, y, 0.f};
    return glm::vec3{p.x, p.y, floorAt(p) + up};
}

[[nodiscard]] glm::vec3 handLine(const float t)
{
    return overTurf(4.f + 40.f * t, LINE_Y, HAND_UP); // (on your right: the main hand's side)
}

void handTo(const glm::vec3& p)
{
    Cbuf_AddText(va("vr_mock_hand_to main %.2f %.2f %.2f\n", p.x, p.y, p.z));
}

// Cut cells in the square of `half` units round the spot (x0..x1, y0..y1 inside it: those left out when `outside`).
[[nodiscard]] int cutCells(
    const float x0,
    const float x1,
    const float y0,
    const float y1,
    const bool  outside,
    const float half,
    float&      lo,
    float&      hi)
{
    int n = 0;
    lo    = 1e9f;
    hi    = -1e9f;
    for (float y = -half; y <= half; y += burnmap::CELL)
    {
        for (float x = -half; x <= half; x += burnmap::CELL)
        {
            const bool in = x >= x0 && x <= x1 && y >= y0 && y <= y1;
            if (in == outside)
            {
                continue;
            }
            const float c = burnmap::cutAt(test.spot + glm::vec3{x, y, 0.f});
            if (c >= 0.f)
            {
                ++n;
                lo = za::min(lo, c);
                hi = za::max(hi, c);
            }
        }
    }
    return n;
}

// The direct checks (cut::sweep, the burn map's cut layer), on the spot's flat grass.
void testDirect()
{
    const glm::vec3 f    = test.spot;
    const float     span = burnmap::cutSpan();
    burnmap::clearCuts();
    clearClips();

    // A clipping drifted off a ledge 12 units above the turf. Its cached
    // cut height must not stop it from falling all the way to the ground.
    Clip& drift  = st.clips[0];
    drift        = Clip{};
    drift.bottom = f + glm::vec3{0.f, 0.f, 12.f};
    drift.floorZ = drift.bottom.z;
    drift.len    = 6.f;
    st.count     = 1;
    for (int i = 0; i < 36 && st.count && drift.lying < 0.f; ++i)
    {
        clipsStep(1.f / 72.f);
    }
    check(st.count == 1 && drift.lying >= 0.f && za::fabs(drift.bottom.z - f.z) < 1.f,
          va("clipping settles on terrain below a ledge (%.2f units over turf)", drift.bottom.z - f.z));
    clearClips();

    // Off: nothing
    setTunable(vr_grass_cut, "0");
    const int offCells = sweep(f + glm::vec3{-16.f, -8.f, 6.f},
                               f + glm::vec3{16.f, -8.f, 6.f},
                               f + glm::vec3{-16.f, 8.f, 6.f},
                               f + glm::vec3{16.f, 8.f, 6.f},
                               glm::vec3{0.f, 300.f, 0.f});
    check(offCells == 0 && burnmap::stats().cutCells == 0 && burnmap::cutAt(f) < 0.f,
          va("Off (vr_grass_cut 0): a blade swept through the grass cuts nothing (%d cells)", offCells));
    setTunable(vr_grass_cut, "1");

    // A blade lying level 6 over the floor, 32 long along x, swept 16 along y: the cells it crossed cut to 6, none
    // past it
    const int  cells = sweep(f + glm::vec3{-16.f, -8.f, 6.f},
                             f + glm::vec3{16.f, -8.f, 6.f},
                             f + glm::vec3{-16.f, 8.f, 6.f},
                             f + glm::vec3{16.f, 8.f, 6.f},
                             glm::vec3{0.f, 300.f, 0.f});
    float      lo = 0.f, hi = 0.f;
    const int  inside  = cutCells(-16.f, 16.f, -8.f, 8.f, false, 64.f, lo, hi);
    const bool heights = inside > 0 && za::fabs(lo - 6.f) < 0.6f && za::fabs(hi - 6.f) < 0.6f;
    check(cells >= 9 && inside == cells && heights,
          va("a blade 6 over the floor swept across: %d cells cut, at %.2f .. %.2f units (span %.1f)", cells, lo, hi, span));
    float     lo2 = 0.f, hi2 = 0.f;
    const int out = cutCells(-17.f, 17.f, -9.f, 9.f, true, 64.f, lo2, hi2);
    check(out == 0, va("nothing cut outside the swept band (%d cells)", out));
    test.sampleCut = burnmap::cutAt(f);
    Con_Printf("%s: hash %016llx (cuts and burns, for two runs' comparison)\n",
               TEST_NAME,
               static_cast<unsigned long long>(burnmap::hash()));

    // Over the blades' tops: nothing; along the floor: the lowest cut
    const za::U64 h0   = burnmap::hash();
    const int     high = sweep(f + glm::vec3{30.f, -8.f, span + 4.f},
                               f + glm::vec3{50.f, -8.f, span + 4.f},
                               f + glm::vec3{30.f, 8.f, span + 4.f},
                               f + glm::vec3{50.f, 8.f, span + 4.f},
                               glm::vec3{0.f});
    check(high == 0 && burnmap::hash() == h0, va("a blade over the tallest blades' tops (%.0f) cuts nothing", span + 4.f));
    (void)sweep(f + glm::vec3{30.f, -8.f, 0.5f},
                f + glm::vec3{50.f, -8.f, 0.5f},
                f + glm::vec3{30.f, 8.f, 0.5f},
                f + glm::vec3{50.f, 8.f, 0.5f},
                glm::vec3{0.f});
    const float low = burnmap::cutAt(f + glm::vec3{40.f, 0.f, 0.f});
    check(za::fabs(low - vr_grass_cut_min.value) < 0.6f,
          va("a blade along the floor leaves the lowest stub (%.2f, vr_grass_cut_min %.1f)", low, vr_grass_cut_min.value));

    // Two cuts either way round: the lowest kept, the same map
    auto two = [&f](const bool lowFirst)
    {
        burnmap::clearCuts();
        for (int i = 0; i < 2; ++i)
        {
            const float z = (i == 0) == lowFirst ? 5.f : 10.f;
            (void)sweep(f + glm::vec3{-60.f, 20.f, z},
                        f + glm::vec3{-40.f, 20.f, z},
                        f + glm::vec3{-60.f, 36.f, z},
                        f + glm::vec3{-40.f, 36.f, z},
                        glm::vec3{0.f});
        }
        return burnmap::hash();
    };
    const za::U64 lh = two(true), hl = two(false);
    const float   kept = burnmap::cutAt(f + glm::vec3{-50.f, 28.f, 0.f});
    check(lh == hl && za::fabs(kept - 5.f) < 0.6f,
          va("two cuts either way round: the lower kept (%.2f), the same map", kept));
    check(st.count > 0 && st.stats.spawned > 0, va("clippings dropped (%d now, %u dropped)", st.count, st.stats.spawned));
    burnmap::clearCuts();
    clearClips();
    st.stats.spawned = 0;

    // cutburn: a shot's path low through the grass nicks a few of the cells it goes through (vr_grass_cut_shot of
    // them), to its height; one high over the blades nothing; with the share 0 nothing
    {
        const glm::vec3 a = f + glm::vec3{-60.f, -50.f, 5.f}, b = f + glm::vec3{60.f, -50.f, 5.f};
        const int       along = static_cast<int>(120.f / 8.f) + 1;
        const int       low   = shotLine(a, b);
        float           lo = 0.f, hi = 0.f;
        (void)cutCells(-70.f, 70.f, -58.f, -42.f, false, 96.f, lo, hi); // (its band's heights)
        burnmap::clearCuts();
        const int        high = shotLine(a + glm::vec3{0.f, 0.f, 60.f}, b + glm::vec3{0.f, 0.f, 60.f});
        const za::String was{vr_grass_cut_shot.string};
        setTunable(vr_grass_cut_shot, "0");
        const int none = shotLine(a, b);
        setTunable(vr_grass_cut_shot, "1");
        const int down = shotLine(f + glm::vec3{0.f, 0.f, span + 20.f}, f);
        check(down == 1 && za::fabs(burnmap::cutAt(f) - vr_grass_cut_min.value) < 0.6f,
              "a shot straight down from above the tips cuts its one cell to the minimum height");
        setTunable(vr_grass_cut_shot, was.cStr());
        check(low > 0 && low < along && high == 0 && none == 0 && lo > 4.f && hi < 6.f,
              va("a shot's path 5 over the grass nicks a few cells (%d of the %d it crosses, %.1f .. %.1f units); 60 "
                 "over nothing (%d); Shots Nick 0 nothing (%d)",
                 low,
                 along,
                 lo,
                 hi,
                 high,
                 none));
        burnmap::clearCuts();
        clearClips();
        st.stats.spawned = 0;
    }
}

void startHands()
{
    // (the crowbar first, then the axe, in the main hand, gripped, low ahead of you; pointed down ahead: its head in
    // the blades)
    Cbuf_AddText("+grabright\nvr_mock_button main grip 1\nimpulse 167\n"); // (150 + WID_CROWBAR: given)
    handTo(handLine(0.f));
    // (the axe's length runs back from the fist along the hand's aim: aimed back and up, its head ahead and down)
    const glm::vec3 aim = overTurf(0.f, LINE_Y - 600.f, -300.f);
    Cbuf_AddText(va("vr_mock_hand_aim main %.1f %.1f %.1f\n", aim.x, aim.y, aim.z));
    setTunable(vr_grass_cut_speed, "0");
    next(TestStep::Crowbar);
}

void startFlat()
{
    Cbuf_AddText("impulse 167\n"); // (the crowbar: given)
    cl.viewangles[PITCH] = 40.f;
    cl.viewangles[YAW]   = 90.f;
    test.crowbarStrikes  = -1;
    next(TestStep::FlatCrowbar);
}

// The model in the main hand's name has `word` (the mock's or the flat screen's weapon drawn).
[[nodiscard]] bool mainHolds(const char* word)
{
    const qmodel_t* m = weapons::heldModel(1);
    return m && q_strcasestr(m->name, word);
}

void afterHands()
{
    const float span = burnmap::cutSpan();
    float       lo = 0.f, hi = 0.f;
    const int   n   = cutCells(-12.f, 60.f, LINE_Y - 28.f, LINE_Y + 40.f, false, 96.f, lo, hi);
    float       lo2 = 0.f, hi2 = 0.f;
    const int   out = cutCells(-12.f, 60.f, LINE_Y - 28.f, LINE_Y + 40.f, true, 96.f, lo2, hi2);
    check(n > 0 && lo >= vr_grass_cut_min.value - 0.6f && hi < span,
          va("the axe in the grass, the blade speed 0: %d cells cut along it, %.1f .. %.1f units over the floor", n, lo, hi));
    check(out == 0, va("nothing cut away from the axe's way (%d cells)", out));
    if (st.count == 0)
    {
        // (a cut beside it for the clippings' fall: the axe's own cells may drop none)
        const glm::vec3 f = test.spot;
        (void)sweep(f + glm::vec3{-70.f, -40.f, 8.f},
                    f + glm::vec3{-30.f, -40.f, 8.f},
                    f + glm::vec3{-70.f, -20.f, 8.f},
                    f + glm::vec3{-30.f, -20.f, 8.f},
                    glm::vec3{0.f, 200.f, 0.f});
    }
    check(st.count > 0, va("clippings fall (%d)", st.count));
    Cbuf_AddText("screenshot\n");
    next(TestStep::Fall);
}

void bigCut()
{
    // A wide cut at your feet to the lowest stub: the grass lower on the screen
    const glm::vec3 f = test.spot;
    (void)sweep(f + glm::vec3{-100.f, -60.f, 0.5f},
                f + glm::vec3{100.f, -60.f, 0.5f},
                f + glm::vec3{-100.f, 140.f, 0.5f},
                f + glm::vec3{100.f, 140.f, 0.5f},
                glm::vec3{0.f});
    test.sampleCut = burnmap::cutAt(f + glm::vec3{0.f, 40.f, 0.f});
    clearClips();
    next(TestStep::Cut);
}

void test_f()
{
    if (test.step != TestStep::Off)
    {
        Con_Printf("%s: already running\n", TEST_NAME);
        return;
    }
    test            = CutTest{};
    test.map        = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3"};
    test.savedGrout = za::String{vr_grass_grout.string};
    Cvar_SetQuick(&vr_grass_grout, "1");
    test.savedGrass = za::String{vr_grass.string};
    test.flat       = flatplay::active();
    Cvar_SetQuick(&vr_grass, "1");
    testTunables(true);
    test.step = TestStep::Walkway;
    Cbuf_AddText("map vrfiringrange\n");
}

// vr_grass_cut_here: a blade swept across the grass where you look (the view's ray to the grassy floor, within 400
// units; else 48 ahead of you), 4 over the floor (Debug > Grass).
void here_f()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const float     yaw = cl.viewangles[YAW] * (3.14159265f / 180.f);
    const entity_t& pe  = cl_entities[cl.viewentity];
    glm::vec3       o{pe.origin[0] + za::cos(yaw) * 48.f, pe.origin[1] + za::sin(yaw) * 48.f, pe.origin[2] - 20.f};
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 ray{vpn[0], vpn[1], vpn[2]};
    float           floorZ = 0.f;
    for (float d = 16.f; d < 400.f && ray.z < -0.05f; d += 4.f)
    {
        const glm::vec3 p = eye + ray * d;
        if (grass::turfBelow(p, 4.f, floorZ))
        {
            o = glm::vec3{p.x, p.y, floorZ + 4.f};
            break;
        }
    }
    const glm::vec2 fwd = glm::length(glm::vec2{ray}) > 0.05f ? glm::normalize(glm::vec2{ray})
                                                              : glm::vec2{za::cos(yaw), za::sin(yaw)};
    const glm::vec2 side{-fwd.y, fwd.x};
    const float     z = grass::turfBelow(o + glm::vec3{0.f, 0.f, 24.f}, 64.f, floorZ) ? floorZ + 4.f : o.z;
    const glm::vec3 a0{o.x - side.x * 24.f - fwd.x * 16.f, o.y - side.y * 24.f - fwd.y * 16.f, z};
    const glm::vec3 b0{o.x + side.x * 24.f - fwd.x * 16.f, o.y + side.y * 24.f - fwd.y * 16.f, z};
    const glm::vec3 d{fwd.x * 32.f, fwd.y * 32.f, 0.f};
    const int       n = sweep(a0, b0, a0 + d, b0 + d, glm::vec3{d * 10.f});
    Con_Printf("vr_grass_cut_here: %d cells cut%s\n", n, n ? "" : " (no grass there, or Cut by Blades off)");
}

void clear_f()
{
    burnmap::clearCuts();
    clearClips();
}

void bench_f()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const int       frames = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 20, 100000) : 600;
    const float     yaw    = cl.viewangles[YAW] * (3.14159265f / 180.f);
    const entity_t& pe     = cl_entities[cl.viewentity];
    bench                  = CutBench{};
    bench.fwd              = glm::vec2{za::cos(yaw), za::sin(yaw)};
    bench.from   = glm::vec3{pe.origin[0] + bench.fwd.x * 32.f, pe.origin[1] + bench.fwd.y * 32.f, pe.origin[2] - 20.f};
    float floorZ = 0.f;
    if (grass::turfBelow(bench.from + glm::vec3{0.f, 0.f, 24.f}, 64.f, floorZ))
    {
        bench.from.z = floorZ + 4.f;
    }
    bench.total    = frames;
    bench.frames   = frames;
    bench.cells0   = st.stats.cells;
    bench.uploads0 = burnmap::stats().uploadsTotal;
    Con_Printf("vr_grass_cut_bench: %d frames (%s)\n", frames, on() ? "the first half idle" : "Cut by Blades off: nothing");
}

void info_f()
{
    seat::forEachLocalSeat([](const SeatCtx& ctx)
    {
        const auto& n = st.movers.last(ctx);
        Con_Printf("grass cut movers seat %d: %d unique, %d already seen, %d moving\n",
                   ctx.index() + 1,
                   n.unique,
                   n.shared,
                   n.moved);
    });
    const Stats& s = st.stats;
    Con_Printf(
        "grass cut: %s; %u cells cut now (%u since the map's start, %u sweeps, %u flat swings); %u clippings (%u "
        "falling, %u dropped); last frame %.3f ms, the fastest blade %.0f u/s\n",
        on() ? "on" : "off",
        burnmap::stats().cutCells,
        s.cells,
        s.sweeps,
        s.flatSwings,
        s.clippings,
        s.falling,
        s.spawned,
        s.lastMs,
        s.lastSpeed);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_grass_cut_test", test_f);   // vr_grass_cut_test [map]
    Cmd_AddCommand("vr_grass_cut_here", here_f);   // a cut 48 ahead of you
    Cmd_AddCommand("vr_grass_cut_clear", clear_f); // every cut gone
    Cmd_AddCommand("vr_grass_cut_info", info_f);
    Cmd_AddCommand("vr_grass_cut_bench", bench_f); // vr_grass_cut_bench [frames]
}

void testFrame()
{
    CutTest& t = test;
    if (t.step == TestStep::Off)
    {
        return;
    }
    if (++t.frames > TEST_GIVE_UP)
    {
        check(false, va("step %d timed out", static_cast<int>(t.step)));
        finish();
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 &&
                        cl.viewentity < cl.num_entities;
    t.fastest         = za::max(t.fastest, st.stats.lastSpeed);
    switch (t.step)
    {
        case TestStep::Grout:
        case TestStep::Walkway:
        case TestStep::Load:
        {
            const char* map = t.step == TestStep::Walkway ? "vrfiringrange"
                              : t.step == TestStep::Grout ? "start"
                                                          : t.map.cStr();
            t.settled = inGame && grass::ready() && ZA_STRSTR(cl.worldmodel->name, va("/%s.bsp", map)) ? t.settled + 1 : 0;
            if (t.settled < TEST_SETTLE)
            {
                return;
            }
            if (t.step == TestStep::Walkway)
            {
                // Recorded walkway: metal at z 17 over turf at 12. Sweep just above the metal and down through it.
                const glm::vec3 a{-102.f, -747.f, 18.f}, b{-70.f, -747.f, 18.f}, d{0.f, 32.f, -8.f};
                float           floorZ = 0.f;
                check(grass::turfBelow(a, 8.f, floorZ) && za::fabs(floorZ - 12.f) < 0.5f,
                      "vrfiringrange: turf in reach below the metal walkway");
                const za::U64 hash    = burnmap::hash();
                const auto    spawned = st.stats.spawned;
                const int     cells   = sweep(a, b, a + d, b + d, d * 10.f);
                check(cells == 0 && burnmap::hash() == hash && st.stats.spawned == spawned,
                      va("metal over grass: %d cells cut, %u clippings", cells, st.stats.spawned - spawned));
                next(TestStep::Grout);
                Cbuf_AddText("map start\n");
                return;
            }
            if (t.step == TestStep::Grout)
            {
                glm::vec3  bare{}, weed{};
                const bool pair = grass::groutCutPair(bare, weed);
                check(pair, "start: bare tile and weed on one grout face");
                if (pair)
                {
                    const auto tryCut = [](const glm::vec3& p)
                    { return cutPoint(p, burnmap::cutSpan(), 3.f, -1.f, glm::vec3{120.f, 0.f, 0.f}, 16.f); };
                    const auto before  = burnmap::hash();
                    const auto spawned = st.stats.spawned;
                    const bool cut     = tryCut(bare);
                    check(!cut && burnmap::hash() == before && spawned == st.stats.spawned,
                          va("bare grout at %.0f %.0f %.0f: %d cuts, %u clippings",
                             bare.x,
                             bare.y,
                             bare.z,
                             cut ? 1 : 0,
                             st.stats.spawned - spawned));
                    check(tryCut(weed), va("weed on the same floor at %.2f %.2f %.2f takes a cut", weed.x, weed.y, weed.z));
                }
                next(TestStep::Load);
                Cbuf_AddText(va("map %s\n", Cmd_Quote(t.map.cStr())));
                return;
            }
            if (!q_strcasecmp(map, "e1m3"))
            {
                // The widest grassy face runs under closed doors. Use the exposed flat patch west of them.
                t.spot = glm::vec3{-1196.f, -952.f, -32.f};
            }
            else if (!grass::landSpot(t.spot))
            {
                check(false, va("%s: a grassy floor to stand on", t.map.cStr()));
                finish();
                return;
            }
            Cbuf_AddText(va("god\nsetpos %.1f %.1f %.1f\n", t.spot.x, t.spot.y, t.spot.z + PLAYER_FEET + 1.f));
            if (!t.flat)
            {
                Cbuf_AddText("vr_mock_look 45 90\n");
            }
            next(TestStep::Place);
            return;
        }
        case TestStep::Place:
        {
            // (the player's entity read only in game: cl.viewentity checked first; gemrev low)
            const entity_t* pe = inGame ? &cl_entities[cl.viewentity] : nullptr;
            const glm::vec2 d  = pe ? glm::vec2{pe->origin[0] - t.spot.x, pe->origin[1] - t.spot.y} : glm::vec2{1e9f};
            t.settled          = (pe && glm::dot(d, d) < 16.f && cl.onground) ? t.settled + 1 : 0;
            if (t.settled < 16)
            {
                return;
            }
            float      z     = 0.f;
            const bool under = grass::turfBelow(t.spot + glm::vec3{0.f, 0.f, 8.f}, 32.f, z);
            check(under, va("%s: on the grass (its floor %.1f)", t.map.cStr(), z));
            t.spot.z = under ? z : t.spot.z;
            testDirect();
            if (t.flat)
            {
                startFlat();
            }
            else
            {
                startHands();
            }
            return;
        }
        case TestStep::Probe:
        {
            // (the grass counted on the GPU before the wide cut, you standing still on the spot)
            if (!t.probing)
            {
                const entity_t& pe = cl_entities[cl.viewentity];
                const glm::vec2 d{pe.origin[0] - t.spot.x, pe.origin[1] - t.spot.y};
                t.settled = inGame && cl.onground && glm::dot(d, d) < 16.f ? t.settled + 1 : 0;
                if (t.settled >= 8)
                {
                    grass::probeStart(2);
                    t.probing = true;
                }
                return;
            }
            unsigned long long samples = 0;
            if (!grass::probeResult(samples))
            {
                return;
            }
            t.probing = false;
            t.before  = samples;
            bigCut();
            return;
        }
        case TestStep::Crowbar:
        {
            // cutburn: the crowbar is blunt: resting in the grass where the axe will, the blade speed 0, it cuts nothing
            float     at[12], rad[4], vel[12], ha[3], hb[3];
            int       slot = -2;
            const int n    = grass::grasshands::handPoints(1, at, rad, vel, 4, ha, hb, slot);
            t.settled      = n > 1 && mainHolds("crowbar") && st.stats.lastSpeed < 10.f ? t.settled + 1 : 0;
            if (t.settled == 12)
            {
                burnmap::clearCuts(); // (whatever it did on its way there: nothing, being blunt)
                clearClips();
            }
            if (t.settled < 12 + STILL_FRAMES / 3)
            {
                return;
            }
            check(!grass::grasshands::bladeHeld(1, slot) && burnmap::stats().cutCells == 0 && st.count == 0,
                  va("the crowbar (blunt) in the grass, the blade speed 0, cuts nothing (%u cells; a blade: %s)",
                     burnmap::stats().cutCells,
                     grass::grasshands::bladeHeld(1, slot) ? "yes" : "no"));
            check(grass::grasshands::bluntModel("progs/v_crowbar.mdl") &&
                      grass::grasshands::bluntModel("progs/v_hammer.mdl") &&
                      !grass::grasshands::bluntModel("progs/v_axe.mdl") && grass::grasshands::sharpModel("progs/v_axe.mdl") &&
                      grass::grasshands::sharpModel("progs/v_ksword.mdl") &&
                      grass::grasshands::sharpModel("progs/v_spear.mdl") &&
                      grass::grasshands::sharpModel("progs/bayonet.mdl") &&
                      grass::grasshands::sharpModel("progs/v_chainsaw.mdl"),
                  "blunt: the crowbar, Mjolnir; bladed: the axe, the swords, the bayonet, the chainsaw");
            setTunable(vr_grass_cut_speed, "80");
            Cbuf_AddText("impulse 152\n"); // (150 + WID_AXE: given)
            next(TestStep::HandSet);
            return;
        }
        case TestStep::FlatCrowbar:
        {
            // cutburn, flat: the crowbar's swing cuts no grass (the axe's after it does)
            cl.viewangles[PITCH] = 40.f;
            cl.viewangles[YAW]   = 90.f;
            float since = 0.f, mass = 0.f;
            int   count = 0;
            (void)flatplay::lastStrike(1, since, count, mass);
            if (t.crowbarStrikes < 0)
            {
                t.settled = mainHolds("crowbar") ? t.settled + 1 : 0;
                if (t.settled >= 24)
                {
                    burnmap::clearCuts();
                    t.crowbarStrikes = count;
                    t.frames         = 0;
                    Cbuf_AddText("+attack\n");
                }
                return;
            }
            if (t.frames == 6)
            {
                Cbuf_AddText("-attack\n");
            }
            if (count == t.crowbarStrikes || t.frames < 48)
            {
                return; // (its blow begun, and through)
            }
            check(burnmap::stats().cutCells == 0,
                  va("flat screen: the crowbar's swing (blunt) cuts no grass (%u cells)", burnmap::stats().cutCells));
            Cbuf_AddText("impulse 152\n"); // (the axe: given)
            next(TestStep::FlatSet);
            return;
        }
        case TestStep::HandSet:
        {
            // (held and still: the axe drawn and the hand come to its place, 12 frames under 10 u/s)
            float      at[12], rad[4], vel[12], ha[3], hb[3];
            int        slot  = -2;
            const int  n     = grass::grasshands::handPoints(1, at, rad, vel, 4, ha, hb, slot);
            const bool blade = n > 1 && grass::grasshands::bladeHeld(1, slot);
            t.settled        = blade && st.stats.lastSpeed < 10.f ? t.settled + 1 : 0;
            if (t.settled < 12)
            {
                return;
            }
            check(blade,
                  va("the axe in the main hand is a blade (slot %d, %d points, its head %.1f over the floor)",
                     slot,
                     n,
                     za::min(ha[2], hb[2]) - t.spot.z));
            burnmap::clearCuts(); // (whatever the axe did on its way there)
            clearClips();
            t.fastest = 0.f;
            next(TestStep::Slow);
            return;
        }
        case TestStep::Slow:
        {
            // (held still in the blades: under the blade speed, nothing cut)
            if (t.frames <= STILL_FRAMES)
            {
                return;
            }
            check(burnmap::stats().cutCells == 0 && t.fastest < vr_grass_cut_speed.value,
                  va("the axe held still in the grass (%.0f u/s, under %.0f) cuts nothing (%u cells)",
                     t.fastest,
                     vr_grass_cut_speed.value,
                     burnmap::stats().cutCells));
            setTunable(vr_grass_cut, "0");
            setTunable(vr_grass_cut_speed, "0");
            next(TestStep::OffFast);
            return;
        }
        case TestStep::OffFast:
        case TestStep::Fast:
        {
            // The whole path (the hands' points, bladeSweep, the frame's sweep) with the axe resting in the blades and
            // the blade speed at 0 (the mock's held axe does not follow vr_mock_hand_to's sweeps reliably: ROUND26
            // "grasscut"): Off, then on
            const bool there = t.step == TestStep::OffFast;
            if (t.frames < STILL_FRAMES / 3)
            {
                return;
            }
            if (there)
            {
                check(burnmap::stats().cutCells == 0 && st.count == 0,
                      va("Off: the axe in the grass, the blade speed 0, cuts nothing (%u cells), drops nothing",
                         burnmap::stats().cutCells));
                setTunable(vr_grass_cut, "1");
                next(TestStep::Fast);
                return;
            }
            setTunable(vr_grass_cut_speed, "80");
            afterHands();
            return;
        }
        case TestStep::FlatSet:
        {
            cl.viewangles[PITCH] = 40.f;
            cl.viewangles[YAW]   = 90.f;
            float     at[12], rad[4], vel[12], ha[3], hb[3];
            int       slot = -2;
            const int n    = grass::grasshands::handPoints(1, at, rad, vel, 4, ha, hb, slot);
            t.settled      = n > 0 && grass::grasshands::bladeHeld(1, slot) ? t.settled + 1 : 0;
            if (t.settled < 24)
            {
                return;
            }
            check(true, va("flat screen: the axe out (slot %d)", slot));
            Cbuf_AddText("+attack\n");
            next(TestStep::FlatSwing);
            return;
        }
        case TestStep::FlatSwing:
        {
            cl.viewangles[PITCH] = 40.f;
            if (t.frames == 6)
            {
                Cbuf_AddText("-attack\n");
            }
            if (st.stats.flatSwings == 0)
            {
                return;
            }
            const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
            float           lo = 0.f, hi = 0.f;
            const int       ahead = cutCells(-64.f, 64.f, 4.f, 160.f, false, 192.f, lo, hi);
            float           lo2 = 0.f, hi2 = 0.f;
            const int       behind = cutCells(-64.f, 64.f, 4.f, 160.f, true, 192.f, lo2, hi2);
            check(ahead > 0 && behind == 0,
                  va("flat screen: the axe's swing cut the grass in front of you (%d cells, %.1f .. %.1f units; %d "
                     "elsewhere; your eye %.0f over the floor)",
                     ahead,
                     lo,
                     hi,
                     behind,
                     eye.z - t.spot.z));
            Cbuf_AddText("screenshot\n");
            next(TestStep::Fall);
            return;
        }
        case TestStep::Fall:
        {
            if (st.stats.falling > 0 && t.frames < 600)
            {
                return;
            }
            float worst = 0.f;
            for (int i = 0; i < st.count; ++i)
            {
                worst = za::max(worst, za::fabs(st.clips[i].bottom.z - st.clips[i].floorZ));
            }
            check(st.stats.falling == 0 && worst < 1.f,
                  va("the clippings came down and lie on the floor (%d, %u falling, the farthest %.2f off it)",
                     st.count,
                     st.stats.falling,
                     worst));
            next(TestStep::Gone);
            return;
        }
        case TestStep::Gone:
        {
            if (st.count > 0)
            {
                return;
            }
            check(true, va("the clippings shrank away (%d frames after lying)", t.frames));
            Cbuf_AddText("-grabright\nvr_mock_button main grip 0\nvr_mock_hand_aim main off\n");
            next(TestStep::Probe);
            return;
        }
        case TestStep::Cut:
        {
            ++t.settled;
            if (t.settled == 2)
            {
                grass::probeStart(2);
                t.probing = true;
                return;
            }
            unsigned long long samples = 0;
            if (!t.probing || !grass::probeResult(samples))
            {
                return;
            }
            t.probing    = false;
            t.cutSamples = samples;
            check(t.before > 0 && samples < t.before * 9 / 10,
                  va("the cut grass is lower on the screen: %llu samples, %llu before",
                     static_cast<unsigned long long>(samples),
                     static_cast<unsigned long long>(t.before)));
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", t.spot.x + AWAY, t.spot.y, t.spot.z + PLAYER_FEET + 1.f));
            next(TestStep::Away);
            return;
        }
        case TestStep::Away:
        {
            if (grass::chunkLive(t.spot))
            {
                return;
            }
            check(true, va("away %.0f units: the grass chunk under the cut freed (%d frames)", AWAY, t.frames));
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", t.spot.x, t.spot.y, t.spot.z + PLAYER_FEET + 1.f));
            next(TestStep::Back);
            return;
        }
        case TestStep::Back:
        {
            if (!t.probing)
            {
                const entity_t& pe = cl_entities[cl.viewentity];
                const glm::vec2 d{pe.origin[0] - t.spot.x, pe.origin[1] - t.spot.y};
                t.settled = grass::chunkLive(t.spot) && inGame && cl.onground && glm::dot(d, d) < 16.f ? t.settled + 1 : 0;
                if (t.settled < 8)
                {
                    return;
                }
                grass::probeStart(2);
                t.probing = true;
                return;
            }
            unsigned long long samples = 0;
            if (!grass::probeResult(samples))
            {
                return;
            }
            t.probing = false;
            // (the chunks round streamed back over a few frames: counted again until two counts agree)
            const bool same = t.lastSamples > 0 && samples * 100 <= t.lastSamples * 101 &&
                              t.lastSamples * 100 <= samples * 101;
            t.lastSamples   = samples;
            if (!same)
            {
                return;
            }
            int         compared = 0;
            const int   differs  = burnmap::textureDiffers(compared);
            const float again    = burnmap::cutAt(t.spot + glm::vec3{0.f, 40.f, 0.f});
            check(differs == 0 && compared > 0 && za::fabs(again - t.sampleCut) < 0.01f,
                  va("back: the cut kept (%.2f, was %.2f), the texture the same as the store (%d of %d tiles differ)",
                     again,
                     t.sampleCut,
                     differs,
                     compared));
            // (the low-impact mock's counts move with the view a little: against the uncut grass's)
            check(t.before > 0 && samples < t.before * 9 / 10,
                  va("the grass grown again drawn cut (%llu samples; %llu before going away, %llu uncut)",
                     static_cast<unsigned long long>(samples),
                     static_cast<unsigned long long>(t.cutSamples),
                     static_cast<unsigned long long>(t.before)));
            finish();
            return;
        }
        case TestStep::Off:
            return;
    }
}

} // namespace qvr::grass::cut
