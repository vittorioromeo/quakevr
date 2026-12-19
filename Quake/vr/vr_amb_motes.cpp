// vr_amb_motes.cpp -- dust motes and ash in the light, on the GPU (vr_amb_motes.hpp).

#include "vr_amb_motes.hpp"
#include "vr_amb_sunvol.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_profile.hpp"
#include "vr_weather.hpp"

namespace qvr::ambshafts::motes
{
namespace
{

// vr_amb_motes 1..3: the most motes a view, the most in one volume (the still lights').
constexpr int   LEVEL_TOTAL[4]      = {0, 600, 1600, 4000};
constexpr int   LEVEL_PER_VOLUME[4] = {0, 120, 320, 800};
constexpr float BOX_UNIT            = 64.f * 64.f * 64.f;
constexpr float MOTES_PER_BOX       = 26.f; // in a 64-unit cube of lit air, at density 1
constexpr int   MIN_PER_VOLUME      = 6;
// A moving light's (your torch's beam): world tiles of TILE units, LEVEL_PER_TILE motes each at density 1 (about the
// still lights' density in a cone), at most MAX_MOVING_TILES tiles (its own budget: it no longer takes the others').
constexpr float TILE              = 64.f;
constexpr int   LEVEL_PER_TILE[4] = {0, 2, 4, 8};
constexpr int   MAX_MOVING_TILES  = 1024;
// The sun volume's lit cubes (shaftsold): SUN_PER_TILE times a tile's motes (only the lit air's show), at most
// SUN_SHARE times the level's total; a mote fades in over the baked light SUN_LIT_LO..SUN_LIT_HI (the open sky's haze,
// 0.04 as shipped, none).
constexpr int   SUN_PER_TILE = 2;
constexpr int   SUN_SHARE    = 2;
constexpr float SUN_LIT_LO   = sunvol::MOTE_LIGHT_MIN;
constexpr float SUN_LIT_HI   = 0.45f;
// The speed probe: motes of a volume followed from one frame to the next (vr_amb_motes_speed_info, the test).
constexpr int   PROBE_MOTES = 384;
constexpr float PROBE_LIT   = 0.003f; // (the shader's least light drawn)

struct Speed
{
    float mean{0.f}, most{0.f};
    int   lit{0};
};

struct MotesState
{
    int  drawn{0}, draws{0}, ash{0}, moving{0}, sun{0};
    char line[2][160]{};
    // (the speed probe: once a host frame)
    int    probeFrame{-1};
    double probeTime{-1.0};
    double probeUntil{-1.0}; // realtime: the probe runs only while asked (its line shown, its command, the test)
    Volume prevBeam;
    bool   prevBeamOk{false};
    Speed  beam, beamOld, still;
};
MotesState motesState; // seat-shared: the last view's counts

// The shader's placement mirrored on the CPU (the speed probe's; amb_motes_vertex_shader).
[[nodiscard]] za::U32 pcg(const za::U32 v)
{
    const za::U32 s = v * 747796405u + 2891336453u;
    const za::U32 w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;
    return (w >> 22u) ^ w;
}

[[nodiscard]] glm::vec4 rand4(const za::U32 i)
{
    const za::U32 a = pcg(i), b = pcg(a), c = pcg(b), d = pcg(c);
    return glm::vec4{static_cast<float>(a >> 8u),
                     static_cast<float>(b >> 8u),
                     static_cast<float>(c >> 8u),
                     static_cast<float>(d >> 8u)} *
           (1.f / 16777216.f);
}

[[nodiscard]] float gmod(const float x, const float y)
{
    return x - y * za::floor(x / y);
}

struct Consts
{
    glm::vec3 drift{0.f};
    glm::vec3 blown{0.f}; // by the map's gusts so far (the frame data's Wind[5])
    float     wander{0.f};
    float     ashShare{0.f};
};

struct Mote
{
    glm::vec3 p{0.f};
    float     light{0.f};
};

[[nodiscard]] float volumeLight(const Volume& v, const glm::vec3& q)
{
    const float L = v.length, R = v.radius;
    const float s      = q.x / L;
    const float across = glm::length(glm::vec2{q.y, q.z});
    if (v.kind == VolumeKind::Shaft)
    {
        return (1.f - glm::smoothstep(0.55f * R, R, across)) * glm::smoothstep(0.f, 0.1f, s) *
               (1.f - glm::smoothstep(0.6f, 1.f, s));
    }
    if (v.kind == VolumeKind::Cone)
    {
        if (s <= 0.f)
        {
            return 0.f;
        }
        const float rc = R * s;
        return (1.f - glm::smoothstep(0.6f * rc, rc, across)) * (1.f - glm::smoothstep(0.7f, 1.f, s)) * 2.f /
               (1.f + 4.f * s);
    }
    const float b = za::max(1.f - glm::length(q - glm::vec3{L * 0.5f, 0.f, 0.f}) / R, 0.f);
    return b * b;
}

void basis(const Volume& v, glm::vec3& side, glm::vec3& up2)
{
    side = glm::normalize(
        glm::cross(v.axis, za::fabs(v.axis.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    up2 = glm::cross(v.axis, side);
}

[[nodiscard]] glm::vec3 offsetAt(const glm::vec4& r, const glm::vec4& r2, const bool ash, const Volume& v, const Consts& k, const float t)
{
    glm::vec3 off = (k.drift * t + k.blown) * (ash ? 0.6f : 1.f);
    off += k.wander * glm::vec3{za::sin(t * 0.31f + r2.y * 6.283f),
                                za::sin(t * 0.27f + r2.z * 6.283f),
                                0.6f * za::sin(t * 0.23f + r2.w * 6.283f)};
    if (ash)
    {
        off.z += v.rise * t + 2.f * za::sin(t * 1.3f + r.w * 6.283f);
    }
    return off;
}

// A still light's mote `inst` (in its own box).
[[nodiscard]] Mote moteLocal(const Volume& v, const za::U32 inst, const float ashShare, const Consts& k, const float t)
{
    const za::U32   id = inst * 2654435761u + (v.seed & 0xFFFFFFu) * 40503u;
    const glm::vec4 r = rand4(id), r2 = rand4(id ^ 0x9e3779b9u);
    const bool      ash = r2.x < ashShare;
    const glm::vec3 off = offsetAt(r, r2, ash, v, k, t);
    glm::vec3       side, up2;
    basis(v, side, up2);
    glm::vec3 q{r.x * v.length, (r.y * 2.f - 1.f) * v.radius, (r.z * 2.f - 1.f) * v.radius};
    q += glm::vec3{glm::dot(off, v.axis), glm::dot(off, side), glm::dot(off, up2)};
    q.x = gmod(q.x, v.length);
    q.y = gmod(q.y + v.radius, 2.f * v.radius) - v.radius;
    q.z = gmod(q.z + v.radius, 2.f * v.radius) - v.radius;
    return Mote{v.base + v.axis * q.x + side * q.y + up2 * q.z, volumeLight(v, q) * v.fade};
}

// A moving light's mote `slot` of world tile `tile` (its place a function of the tile, the slot and the clock alone).
[[nodiscard]] Mote moteWorld(const Volume& v, const glm::ivec3& tile, const za::U32 slot, const Consts& k, const float t)
{
    const za::U32   id = pcg(static_cast<za::U32>(tile.x) * 73856093u ^ static_cast<za::U32>(tile.y) * 19349663u ^
                             static_cast<za::U32>(tile.z) * 83492791u) +
                         slot * 2654435761u + (v.seed & 0xFFFFFFu) * 40503u;
    const glm::vec4 r = rand4(id), r2 = rand4(id ^ 0x9e3779b9u);
    const glm::vec3 off = offsetAt(r, r2, false, v, k, t);
    const glm::vec3 local{gmod(r.x * TILE + off.x, TILE), gmod(r.y * TILE + off.y, TILE), gmod(r.z * TILE + off.z, TILE)};
    const glm::vec3 e = glm::min(local, glm::vec3{TILE} - local);
    const glm::vec3 p = glm::vec3{tile} * TILE + local;
    if (v.kind == VolumeKind::Sun)
    {
        // (the GPU's is the volume's filtered light; this the nearest cell's)
        return Mote{p,
                    glm::smoothstep(0.f, 4.f, za::min(e.x, za::min(e.y, e.z))) *
                        glm::smoothstep(SUN_LIT_LO, SUN_LIT_HI, sunvol::sample(p)) * v.fade};
    }
    glm::vec3 side, up2;
    basis(v, side, up2);
    const glm::vec3 d = p - v.base;
    const glm::vec3 q{glm::dot(d, v.axis), glm::dot(d, side), glm::dot(d, up2)};
    return Mote{p, glm::smoothstep(0.f, 4.f, za::min(e.x, za::min(e.y, e.z))) * volumeLight(v, q) * v.fade};
}

// A moving light's world tiles: the first and how many each way (its box's). A cone's box is its tip's and its end
// disc's (gemrev 6: the loose box, radius padded at both ends, passed MAX_MOVING_TILES aimed diagonally: no motes).
void tilesOf(const Volume& v, glm::ivec3& first, glm::ivec3& dims)
{
    const glm::vec3 end = v.base + v.axis * v.length;
    glm::vec3       lo, hi;
    if (v.kind == VolumeKind::Sun)
    {
        lo = v.base;
        hi = v.base + v.axis * v.length - glm::vec3{0.5f}; // (a cube on the tiles' grid, its diagonal: its own tiles only)
    }
    else if (v.kind == VolumeKind::Cone)
    {
        const glm::vec3 disc = v.radius * glm::sqrt(glm::max(glm::vec3{0.f}, glm::vec3{1.f} - v.axis * v.axis));
        lo                   = glm::min(v.base, end - disc);
        hi                   = glm::max(v.base, end + disc);
    }
    else
    {
        lo = glm::min(v.base, end) - glm::vec3{v.radius};
        hi = glm::max(v.base, end) + glm::vec3{v.radius};
    }
    first = glm::ivec3{glm::floor(lo / TILE)};
    dims  = glm::ivec3{glm::floor(hi / TILE)} - first + glm::ivec3{1};
}

// The motes' drift now (the grass's wind sways the blades; the dust drifts slowly with it, and settles).
[[nodiscard]] Consts consts()
{
    const float speed = za::max(0.f, vr_amb_motes_speed.value);
    const float wind  = za::clamp(vr_grass_wind.value, 0.f, 2.5f);
    Consts      k;
    glm::vec3   way{2.2f, 0.9f, 0.f};
    glm::vec2   dir;
    float       strength = 1.f;
    if (weather::wind(dir, strength)) // (a map's own: vr_weather.hpp)
    {
        way = glm::vec3{dir * (2.38f * strength), 0.f};
    }
    k.drift  = way * (wind * speed) + glm::vec3{0.f, 0.f, -0.35f * speed};
    k.wander = 3.f * za::min(1.f, speed);
    k.blown  = glm::vec3{r_framedata.wind[5][0], r_framedata.wind[5][1], 0.f};
    return k;
}

// A moving light's motes a world tile (the sun volume's cubes: SUN_PER_TILE times more).
[[nodiscard]] int perTileOf(const Volume& v, const int lvl)
{
    const int share = v.kind == VolumeKind::Sun ? SUN_PER_TILE : 1;
    return za::max(1,
                   static_cast<int>(
                       static_cast<float>(LEVEL_PER_TILE[lvl] * share) * za::max(0.f, vr_amb_motes_density.value) + 0.5f));
}

[[nodiscard]] int motesLevel()
{
    return za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3);
}

void addSpeed(Speed& s, const float v)
{
    s.mean += v;
    s.most = za::max(s.most, v);
    s.lit++;
}

void finishSpeed(Speed& s)
{
    s.mean = s.lit > 0 ? s.mean / static_cast<float>(s.lit) : 0.f;
}

// Once a host frame: how fast the lit motes move in the world from the last frame to this one (the beam's motes the
// way they are now and the old way, riding in the beam's box; the nearest still light's).
void probeSpeeds(const za::Span<const Volume> volumes, const Consts& k, const float ashShare)
{
    if (motesState.probeFrame == host_framecount)
    {
        return;
    }
    // (thousands of motes mirrored on the CPU: 0.3-0.5 ms a frame, so only while someone reads it)
    if (realtime > motesState.probeUntil)
    {
        motesState.prevBeamOk = false;
        motesState.probeTime  = -1.0;
        return;
    }
    motesState.probeFrame = host_framecount;
    const double now      = cl.time;
    const float  dt       = static_cast<float>(now - motesState.probeTime);
    motesState.probeTime  = now;
    motesState.beam = motesState.beamOld = motesState.still = Speed{};
    const Volume* beam                                      = nullptr;
    const Volume* still                                     = nullptr;
    for (const Volume& v : volumes)
    {
        if (v.moving && v.kind != VolumeKind::Sun && !beam)
        {
            beam = &v;
        }
        else if ((!v.moving || v.kind == VolumeKind::Sun) && !still)
        {
            still = &v; // (a still light's, or the sun volume's nearest lit cube: its light does not move either)
        }
    }
    const bool  ok = dt > 0.f && dt < 0.25f;
    const float t = static_cast<float>(now), t0 = t - dt;
    // A world-tiled volume's lit motes, from the last frame to this one.
    const auto tiled = [&](const Volume& v, Speed& out)
    {
        glm::ivec3 first, dims;
        tilesOf(v, first, dims);
        const int perTile = perTileOf(v, motesLevel());
        const int total   = za::min(dims.x * dims.y * dims.z, MAX_MOVING_TILES) * perTile;
        for (int i = 0; i < za::min(total, PROBE_MOTES * 8); ++i)
        {
            const int        ti   = i / perTile;
            const glm::ivec3 tile = first + glm::ivec3{ti % dims.x, (ti / dims.x) % dims.y, ti / (dims.x * dims.y)};
            const Mote       a    = moteWorld(v, tile, static_cast<za::U32>(i % perTile), k, t);
            if (a.light < PROBE_LIT)
            {
                continue;
            }
            const Mote b = moteWorld(v, tile, static_cast<za::U32>(i % perTile), k, t0);
            addSpeed(out, glm::length(a.p - b.p) / dt);
        }
    };
    if (ok && beam)
    {
        tiled(*beam, motesState.beam);
        if (motesState.prevBeamOk)
        {
            for (int i = 0; i < PROBE_MOTES; ++i)
            {
                const Mote a = moteLocal(*beam, static_cast<za::U32>(i), 0.f, k, t);
                const Mote b = moteLocal(motesState.prevBeam, static_cast<za::U32>(i), 0.f, k, t0);
                if (a.light >= PROBE_LIT && b.light >= PROBE_LIT)
                {
                    addSpeed(motesState.beamOld, glm::length(a.p - b.p) / dt);
                }
            }
        }
    }
    if (ok && still && still->kind == VolumeKind::Sun)
    {
        tiled(*still, motesState.still);
    }
    else if (ok && still)
    {
        for (int i = 0; i < PROBE_MOTES; ++i)
        {
            const Mote a = moteLocal(*still, static_cast<za::U32>(i), ashShare * still->hot, k, t);
            if (a.light >= PROBE_LIT)
            {
                const Mote b = moteLocal(*still, static_cast<za::U32>(i), ashShare * still->hot, k, t0);
                addSpeed(motesState.still, glm::length(a.p - b.p) / dt);
            }
        }
    }
    finishSpeed(motesState.beam);
    finishSpeed(motesState.beamOld);
    finishSpeed(motesState.still);
    motesState.prevBeamOk = beam != nullptr;
    if (beam)
    {
        motesState.prevBeam = *beam;
    }
}

// Keeps the speed probe running for PROBE_ASKED seconds more.
constexpr double PROBE_ASKED = 0.5;
void             askSpeeds()
{
    motesState.probeUntil = realtime + PROBE_ASKED;
}

void speedInfo_f()
{
    askSpeeds(); // (the first call starts it: its numbers from the next frames on)
    Con_Printf("%s\n", speedLine());
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_amb_motes_speed_info", speedInfo_f);
}

void shutdown()
{
}

void idle()
{
    motesState.drawn = motesState.draws = motesState.ash = motesState.moving = motesState.sun = 0;
}

void draw(const za::Span<const Volume> volumes)
{
    const int lvl = za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3);
    idle();
    if (lvl == 0 || volumes.size() == 0 || vr_amb_motes_density.value <= 0.f)
    {
        return;
    }
    if (!glprogs.amb_motes) // (gl_shaders.c's: its multiview twin made and checked with the others)
    {
        return;
    }
    QVR_GPU_PROFILE("amb motes");
    const Consts k     = consts();
    const float  ashOn = vr_amb_motes_ash.value != 0.f ? za::clamp(vr_amb_motes_ash_share.value, 0.f, 1.f) : 0.f;
    probeSpeeds(volumes, k, ashOn);

    GL_UseProgram(glprogs.amb_motes);
    GL_Uniform4fFunc(1, r_framedata.eyepos[0], r_framedata.eyepos[1], r_framedata.eyepos[2], static_cast<float>(cl.time));
    GL_Uniform4fFunc(2,
                     za::max(0.01f, vr_amb_motes_size.value),
                     za::max(0.f, vr_amb_motes_bright.value),
                     za::clamp(vr_amb_motes_twinkle.value, 0.f, 1.f),
                     za::clamp(vr_amb_motes_distance.value, 32.f, 8192.f));
    GL_Uniform4fFunc(7, k.drift.x, k.drift.y, k.drift.z, k.wander);
    const float most = za::clamp(za::floor(vr_amb_motes_pixels.value + 0.5f), 1.f, 16.f);
    GL_Uniform4fFunc(10, most, za::min(16.f, most * 2.f - 1.f), 0.f, 0.f);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    int         left      = LEVEL_TOTAL[lvl];
    const float density   = za::max(0.f, vr_amb_motes_density.value);
    const auto  setVolume = [](const Volume& v, const float ash)
    {
        GL_Uniform4fFunc(3, v.base.x, v.base.y, v.base.z, static_cast<float>(v.kind));
        GL_Uniform4fFunc(4, v.axis.x, v.axis.y, v.axis.z, v.length);
        GL_Uniform4fFunc(5, v.color.x, v.color.y, v.color.z, v.radius);
        GL_Uniform4fFunc(6, static_cast<float>(v.seed & 0xFFFFFFu), ash, v.rise, v.fade);
    };
    // The still lights' motes, in their own boxes, nearest first while the view's budget lasts.
    GL_Uniform4fFunc(8, 0.f, 0.f, 0.f, 0.f);
    for (const Volume& v : volumes)
    {
        if (left <= 0)
        {
            break;
        }
        if (v.moving)
        {
            continue;
        }
        const float box   = v.length * (2.f * v.radius) * (2.f * v.radius) / BOX_UNIT;
        const float share = v.kind == VolumeKind::Cone ? 1.4f : 1.f;
        const int   want  = za::clamp(static_cast<int>(box * MOTES_PER_BOX * share * density),
                                      MIN_PER_VOLUME,
                                      LEVEL_PER_VOLUME[lvl]);
        const int   n     = za::min(want, left);
        // An explosion's site is all ash (ash off: none).
        const float ash = v.hot > 0.f
                              ? (v.kind == VolumeKind::Sphere && v.rise < 0.f ? (ashOn > 0.f ? 0.9f : -1.f) : ashOn * v.hot)
                              : 0.f;
        if (ash < 0.f)
        {
            continue;
        }
        setVolume(v, ash);
        GL_DrawArraysInstancedFunc(GL_TRIANGLES, 0, 6, n);
        left -= n;
        motesState.drawn += n;
        motesState.ash += static_cast<int>(static_cast<float>(n) * ash);
        motesState.draws++;
    }
    // A moving light's (your torch's beam): the world tiles its box covers, a fixed number of motes each (its own
    // budget: as it sweeps, the still lights' motes stay as they are). The sun volume's lit cubes the same way, lit by
    // its baked light (their own budget, nearest first).
    int  sunLeft = LEVEL_TOTAL[lvl] * SUN_SHARE;
    bool sunTex  = false;
    for (const Volume& v : volumes)
    {
        if (!v.moving)
        {
            continue;
        }
        glm::ivec3 first, dims;
        tilesOf(v, first, dims);
        const int tiles   = movingTiles(v);
        const int perTile = perTileOf(v, lvl);
        if (tiles <= 0)
        {
            continue;
        }
        if (v.kind == VolumeKind::Sun)
        {
            if (sunLeft < tiles * perTile)
            {
                continue;
            }
            if (!sunTex)
            {
                glm::vec4 rows[3];
                if (!sunvol::bindTexture(rows))
                {
                    continue;
                }
                for (int i = 0; i < 3; ++i)
                {
                    GL_Uniform4fFunc(11 + i, rows[i].x, rows[i].y, rows[i].z, rows[i].w);
                }
                GL_Uniform4fFunc(14, SUN_LIT_LO, SUN_LIT_HI, 0.f, 0.f);
                sunTex = true;
            }
            sunLeft -= tiles * perTile;
            motesState.sun += tiles * perTile;
        }
        else
        {
            motesState.moving += tiles * perTile;
        }
        setVolume(v, 0.f);
        GL_Uniform4fFunc(8,
                         static_cast<float>(first.x),
                         static_cast<float>(first.y),
                         static_cast<float>(first.z),
                         static_cast<float>(perTile));
        GL_Uniform4fFunc(9, static_cast<float>(dims.x), static_cast<float>(dims.y), static_cast<float>(dims.z), TILE);
        GL_DrawArraysInstancedFunc(GL_TRIANGLES, 0, 6, tiles * perTile);
        motesState.drawn += tiles * perTile;
        motesState.draws++;
        GL_Uniform4fFunc(8, 0.f, 0.f, 0.f, 0.f);
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // (what GLS_BLEND_ALPHA expects)
}

int lastDrawn()
{
    return motesState.drawn;
}

int lastDraws()
{
    return motesState.draws;
}

int lastAsh()
{
    return motesState.ash;
}

int lastMoving()
{
    return motesState.moving;
}

int lastSun()
{
    return motesState.sun;
}

int litSunMotes(const za::Span<const Volume> volumes, float& least)
{
    least         = 1.f;
    const int lvl = motesLevel();
    if (lvl == 0)
    {
        return 0;
    }
    const Consts k   = consts();
    const float  t   = static_cast<float>(cl.time);
    int          lit = 0;
    for (const Volume& v : volumes)
    {
        if (v.kind != VolumeKind::Sun || movingTiles(v) <= 0)
        {
            continue;
        }
        glm::ivec3 first, dims;
        tilesOf(v, first, dims);
        const int perTile = perTileOf(v, lvl);
        for (int i = 0; i < dims.x * dims.y * dims.z * perTile; ++i)
        {
            const int        ti   = i / perTile;
            const glm::ivec3 tile = first + glm::ivec3{ti % dims.x, (ti / dims.x) % dims.y, ti / (dims.x * dims.y)};
            const Mote       m    = moteWorld(v, tile, static_cast<za::U32>(i % perTile), k, t);
            if (m.light >= PROBE_LIT)
            {
                ++lit;
                least = za::min(least, sunvol::sample(m.p));
            }
        }
    }
    return lit;
}

int movingTiles(const Volume& v)
{
    glm::ivec3 first, dims;
    tilesOf(v, first, dims);
    const int tiles = dims.x * dims.y * dims.z;
    return tiles > 0 && tiles <= MAX_MOVING_TILES ? tiles : 0;
}

void lastSpeeds(float out[6], int lit[3])
{
    askSpeeds();
    const Speed* s[3] = {&motesState.beam, &motesState.beamOld, &motesState.still};
    for (int i = 0; i < 3; ++i)
    {
        out[i * 2]     = s[i]->mean;
        out[i * 2 + 1] = s[i]->most;
        lit[i]         = s[i]->lit;
    }
}

const char* statsLine()
{
    q_snprintf(motesState.line[0],
               sizeof(motesState.line[0]),
               "Motes: %d drawn (%d ash, %d in your torch's beam, %d in the sun) in %d draws, of %d at most",
               motesState.drawn,
               motesState.ash,
               motesState.moving,
               motesState.sun,
               motesState.draws,
               LEVEL_TOTAL[za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3)]);
    return motesState.line[0];
}

const char* speedLine()
{
    askSpeeds(); // (the Dust Motes page shows it every frame: measured while it is open)
    q_snprintf(motesState.line[1],
               sizeof(motesState.line[1]),
               "Mote speed u/s (mean/most): beam %.1f/%.1f (%d; old way %.1f/%.1f), still lights %.1f/%.1f (%d)",
               static_cast<double>(motesState.beam.mean),
               static_cast<double>(motesState.beam.most),
               motesState.beam.lit,
               static_cast<double>(motesState.beamOld.mean),
               static_cast<double>(motesState.beamOld.most),
               static_cast<double>(motesState.still.mean),
               static_cast<double>(motesState.still.most),
               motesState.still.lit);
    return motesState.line[1];
}

} // namespace qvr::ambshafts::motes
