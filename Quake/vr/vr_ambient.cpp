// vr_ambient.cpp -- see vr_ambient.hpp.

#include "vr_ambient.hpp"
#include "vr_textweaks.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_tunables_api.hpp"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_misc_m.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_aliasprep.hpp"
#include "vr_diskcache.hpp"
#include "vr_mem.hpp"
#include "vr_evict.hpp"
#include "vr_jobs.hpp"
#include "vr_lighting.hpp"
#include "vr_lines.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"

#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_render.h"


using namespace qvr;

namespace
{

// Rays from the model: the 6 axes, the 12 edges' and the 8 corners' directions of a cube.
constexpr int   NUM_RAYS   = 26;
constexpr float RAY_LENGTH = 1024.f;

// Retraced when it moved this far (held weapons and hands: less, they move with the hand and are
// seen closest) or this long passed (doors open, lights switch).
constexpr float  MOVE_UNITS      = 16.f;
constexpr float  MOVE_UNITS_VIEW = 6.f;
constexpr double REFRESH_SECONDS = 1.0;

// Traces a frame (entities drawn for the first time go first, then the held ones, then the stale):
// the cost stays small with many monsters in view.
constexpr int MAX_TRACED_PER_FRAME = 8;
constexpr int MAX_FRESH_PER_FRAME  = 24;

// How fast the cube fades from the last trace to a new one (per second).
constexpr float EASE_RATE = 5.f;

// How much of the model's directional shading (from vr_modellight's lights) the cube replaces:
// half, so a lamp in sight still lights its side, and the surroundings give the rest.
constexpr float DIR_REPLACED = 0.5f;

constexpr glm::vec3 AXES[6] =
    {{1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, 1.f}, {0.f, 0.f, -1.f}};

struct Rays
{
    glm::vec3 dir[NUM_RAYS];
    float     weight[NUM_RAYS][6]; // each face's cosine lobe over the rays, summing to 1 per face
};

// Built before main (no first-call guard): read by any thread.
const Rays rayTable = []
{
    Rays r{};
    int  n = 0;
    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            for (int z = -1; z <= 1; z++)
            {
                if (x || y || z)
                {
                    r.dir[n++] = glm::normalize(glm::vec3{x, y, z});
                }
            }
        }
    }
    for (int f = 0; f < 6; f++)
    {
        float sum = 0.f;
        for (int i = 0; i < NUM_RAYS; i++)
        {
            r.weight[i][f] = za::max(0.f, glm::dot(r.dir[i], AXES[f]));
            sum += r.weight[i][f];
        }
        for (int i = 0; i < NUM_RAYS; i++)
        {
            r.weight[i][f] /= sum;
        }
    }
    return r;
}();

const Rays& rays()
{
    return rayTable;
}

enum class HitKind
{
    None,
    Surface,
    Sky,
    Lava,
    Liquid // (a ray told to stop at slime or a teleporter: trace's stopAt)
};

struct Hit
{
    HitKind           kind{HitKind::None};
    const msurface_t* surf{nullptr};
    int               ds{0};
    int               dt{0};
};

// One light style's layer of a surface's lightmap at a point: coloured, bilinear between the luxels, 0..255, before the
// style's value.
glm::vec3 lightmapLayer(const msurface_t* surf, int ds, int dt, int layer)
{
    const int   smax = (surf->extents[0] >> 4) + 1;
    const int   tmax = (surf->extents[1] >> 4) + 1;
    const int   s0 = za::min(ds >> 4, smax - 1), t0 = za::min(dt >> 4, tmax - 1);
    const int   s1 = za::min(s0 + 1, smax - 1), t1 = za::min(t0 + 1, tmax - 1);
    const float fs = static_cast<float>(ds & 15) / 16.f, ft = static_cast<float>(dt & 15) / 16.f;
    const byte* lightmap = surf->samples + static_cast<za::SizeT>(layer) * smax * tmax * 3;
    const auto  at       = [&](int s, int t)
    {
        const byte* p = lightmap + (t * smax + s) * 3;
        return glm::vec3{p[0], p[1], p[2]};
    };
    return glm::mix(glm::mix(at(s0, t0), at(s1, t0), fs), glm::mix(at(s0, t1), at(s1, t1), fs), ft);
}

// The baked light at a point of a surface (InterpolateLightmap, gl_rlight.c): every light style at
// its current value. 0..255 (128: Quake's full light).
glm::vec3 lightmapAt(const msurface_t* surf, int ds, int dt)
{
    glm::vec3 c{0.f};
    for (int maps = 0; maps < MAXLIGHTMAPS && surf->styles[maps] != 255; maps++)
    {
        c += lightmapLayer(surf, ds, dt, maps) * (static_cast<float>(d_lightstylevalue[surf->styles[maps]]) / 256.f);
    }
    return c;
}

// RecursiveLightPoint (gl_rlight.c) along any ray: the first world surface the ray crosses that
// faces it, where the crossing is on the surface (its texture's extents are only the box round it: a thin diagonal
// band's box is half a room, of luxels outside it that are dark). Liquids other than `stopAt`'s are seen through (the
// floor under them is lit); surfaces without a lightmap are passed.
// `world`: the model whose tree `node` is in (passed, never cl.worldmodel read here: gridRelight's probes run on the
// pool across the main thread's frame, which may make another seat's client current meanwhile; modellight2).
bool trace(const qmodel_t*  world,
           const mnode_t*   node,
           const glm::vec3& dir,
           glm::vec3        start,
           const glm::vec3& end,
           Hit&             hit,
           int              stopAt = SURF_DRAWLAVA)
{
    while (node->contents >= 0)
    {
        const mplane_t* plane = node->plane;
        float           front, back;
        if (plane->type < 3)
        {
            front = start[plane->type] - plane->dist;
            back  = end[plane->type] - plane->dist;
        }
        else
        {
            const glm::vec3 n{plane->normal[0], plane->normal[1], plane->normal[2]};
            front = glm::dot(start, n) - plane->dist;
            back  = glm::dot(end, n) - plane->dist;
        }
        if ((back < 0.f) == (front < 0.f))
        {
            node = node->children[front < 0.f];
            continue;
        }

        const glm::vec3 mid = start + (end - start) * (front / (front - back));
        if (trace(world, node->children[front < 0.f], dir, start, mid, hit, stopAt))
        {
            return true;
        }

        const msurface_t* surf = world->surfaces + node->firstsurface;
        for (unsigned i = 0; i < node->numsurfaces; i++, surf++)
        {
            const float* pn     = surf->plane->normal;
            float        facing = pn[0] * dir.x + pn[1] * dir.y + pn[2] * dir.z;
            if (surf->flags & SURF_PLANEBACK)
            {
                facing = -facing;
            }
            if (facing >= 0.f)
            {
                continue;
            }
            const float* v0 = surf->texinfo->vecs[0];
            const float* v1 = surf->texinfo->vecs[1];
            int          ds = static_cast<int>(static_cast<double>(mid.x) * v0[0] + static_cast<double>(mid.y) * v0[1] +
                                               static_cast<double>(mid.z) * v0[2] + v0[3]);
            int          dt = static_cast<int>(static_cast<double>(mid.x) * v1[0] + static_cast<double>(mid.y) * v1[1] +
                                               static_cast<double>(mid.z) * v1[2] + v1[3]);
            if (ds < surf->texturemins[0] || dt < surf->texturemins[1])
            {
                continue;
            }
            ds -= surf->texturemins[0];
            dt -= surf->texturemins[1];
            if (ds > surf->extents[0] || dt > surf->extents[1] || !R_SurfaceHoldsPointOf(world, surf, &mid.x))
            {
                continue;
            }
            if (surf->flags & SURF_DRAWSKY)
            {
                hit.kind = HitKind::Sky;
                return true;
            }
            if (surf->flags & SURF_DRAWTURB)
            {
                if (surf->flags & stopAt)
                {
                    hit.kind = (surf->flags & SURF_DRAWLAVA) ? HitKind::Lava : HitKind::Liquid;
                    hit.surf = surf;
                    return true;
                }
                continue;
            }
            if ((surf->flags & SURF_DRAWTILED) || !surf->samples)
            {
                continue;
            }
            hit = Hit{HitKind::Surface, surf, ds, dt};
            return true;
        }

        node  = node->children[front >= 0.f];
        start = mid;
    }
    return false;
}

float luma(const glm::vec3& c)
{
    return glm::dot(c, glm::vec3{0.299f, 0.587f, 0.114f});
}

using Cube = glm::vec3[6];

constexpr int MAX_PROBE_STYLES = 8;

// What the rays from a point hit: kept, so that the light is read again at the current light
// styles (flickering and switched lights) without tracing again.
struct Probe
{
    Hit  hits[NUM_RAYS];
    bool animated{false}; // a surface hit has a light style other than the normal one
    // The light styles of the surfaces hit (-1: more than MAX_PROBE_STYLES), whose values its shading reads.
    int           numStyles{0};
    unsigned char styles[MAX_PROBE_STYLES]{};
};

void traceProbe(const glm::vec3& p, Probe& out)
{
    const Rays& r = rays();
    out.animated  = false;
    out.numStyles = 0;
    for (int i = 0; i < NUM_RAYS; i++)
    {
        out.hits[i] = Hit{};
        trace(cl.worldmodel, cl.worldmodel->nodes, r.dir[i], p, p + r.dir[i] * RAY_LENGTH, out.hits[i]);
        if (out.hits[i].kind == HitKind::Surface)
        {
            for (int m = 0; m < MAXLIGHTMAPS && out.hits[i].surf->styles[m] != 255; m++)
            {
                const unsigned char style = out.hits[i].surf->styles[m];
                out.animated |= style != 0;
                if (out.numStyles >= 0 &&
                    za::find(out.styles, out.styles + out.numStyles, style) == out.styles + out.numStyles)
                {
                    out.numStyles = out.numStyles < MAX_PROBE_STYLES ? out.numStyles + 1 : -1;
                    if (out.numStyles > 0)
                    {
                        out.styles[out.numStyles - 1] = style;
                    }
                }
            }
        }
    }
}

// The six faces' drawn light over their average, by channel (the sides keep their tints), a dark channel not divided by
// next to nothing; then sharpened (or softened) by vr_model_ambient_contrast, kept within 0.2 .. 2.5 (no side black)
// and brought back to 1 on average.
void ratiosFromFaces(const Cube& faces, Cube& out)
{
    glm::vec3 avg{0.f};
    for (const glm::vec3& f : faces)
    {
        avg += f / 6.f;
    }
    const float     top      = za::max(avg.r, za::max(avg.g, avg.b));
    const glm::vec3 denom    = glm::max(avg, glm::vec3{za::max(top * 0.3f, 1.f)});
    const float     contrast = za::clamp(vr_model_ambient_contrast.value, 0.f, 2.f);
    float           total    = 0.f;
    for (int f = 0; f < 6; f++)
    {
        const glm::vec3 ratio = glm::clamp(faces[f] / denom, glm::vec3{0.05f}, glm::vec3{8.f});
        out[f]                = glm::clamp(glm::pow(ratio, glm::vec3{contrast}), glm::vec3{0.2f}, glm::vec3{2.5f});
        total += luma(out[f]);
    }
    const float norm = total > 1e-3f ? 6.f / total : 1.f;
    for (int f = 0; f < 6; f++)
    {
        out[f] *= norm;
    }
}

// The six faces' light from what the rays hit, over their average (1 on average), sharpened by the
// contrast.
void shade(const Probe& probe, Cube& out)
{
    const Rays& r = rays();
    glm::vec3   light[NUM_RAYS];
    glm::vec3   sum{0.f};
    int         surfaces = 0;
    for (int i = 0; i < NUM_RAYS; i++)
    {
        const Hit& hit = probe.hits[i];
        light[i]       = glm::vec3{0.f};
        if (hit.kind == HitKind::Surface)
        {
            light[i] = lightmapAt(hit.surf, hit.ds, hit.dt);
            sum += light[i];
            surfaces++;
        }
        else if (hit.kind == HitKind::Lava)
        {
            light[i] = glm::vec3{220.f, 100.f, 35.f};
        }
    }

    // The sky is brighter than the walls round it (a neutral half again their average); nothing
    // hit (open space beyond the rays' reach) is as the rest.
    const glm::vec3 mean = surfaces ? sum / static_cast<float>(surfaces) : glm::vec3{96.f};
    for (int i = 0; i < NUM_RAYS; i++)
    {
        if (probe.hits[i].kind == HitKind::Sky)
        {
            light[i] = glm::vec3{za::max(luma(mean), 48.f) * 1.5f};
        }
        else if (probe.hits[i].kind == HitKind::None)
        {
            light[i] = mean;
        }
    }

    // The world's own fill light and lightmap contrast (vr_ambient_light, vr_light_contrast), so that
    // the sides match how bright the walls they face look (qvr::lighting::lightCurve, the same curve).
    const float curve = lighting::lightContrast();
    const float lift  = lighting::ambientFloor();
    Cube        faces{};
    for (int i = 0; i < NUM_RAYS; i++)
    {
        const glm::vec3 c = 128.f * glm::pow(glm::max(light[i], glm::vec3{0.f}) / 128.f + lift, glm::vec3{curve});
        for (int f = 0; f < 6; f++)
        {
            faces[f] += c * r.weight[i][f];
        }
    }

    ratiosFromFaces(faces, out);
}

// A probe's shade() (a pure function of the probe, its light styles' values and the settings it reads), and
// what it was worked out at.
struct ShadeMemo
{
    bool  valid{false};
    float lightContrast{0.f}, ambientContrast{0.f},
        ambient{0.f}; // qvr::lighting::lightContrast, vr_model_ambient_contrast, light::ambientFloor
    int  styles[MAX_PROBE_STYLES]{};
    Cube cube{};
};

struct Cached
{
    glm::vec3 samplePos{0.f};
    Probe     previous; // the last trace but one, faded out over EASE_RATE
    Probe     current;
    float     blend{1.f}; // from previous (0) to current (1)
    Cube      cube{};
    float     settings{-1.f}; // the contrast settings the cube was shaded with
    double    tracedAt{-1.0};
    int       frame{-1};
    ShadeMemo currentShaded, previousShaded; // shade() of current and previous
    // The model's middle the sample point was last found from, and the anchor: the same again find
    // the same point (the world does not move).
    glm::vec3 centerAsked{0.f}, anchorAsked{0.f}, openAt{0.f};
    bool      openValid{false};
};

// Whether `m` holds shade(probe) as it would be now: the same settings, its light styles at the same values.
[[nodiscard]] bool shadeFresh(const ShadeMemo& m, const Probe& probe)
{
    if (!m.valid || probe.numStyles < 0 || m.lightContrast != lighting::lightContrast() ||
        m.ambientContrast != vr_model_ambient_contrast.value || m.ambient != lighting::ambientFloor())
    {
        return false;
    }
    for (int k = 0; k < probe.numStyles; k++)
    {
        if (d_lightstylevalue[probe.styles[k]] != m.styles[k])
        {
            return false;
        }
    }
    return true;
}

// shade(probe), from the memo when it is fresh.
const Cube& shadeMemo(ShadeMemo& m, const Probe& probe)
{
    if (!shadeFresh(m, probe))
    {
        shade(probe, m.cube);
        m.valid           = probe.numStyles >= 0;
        m.lightContrast   = lighting::lightContrast();
        m.ambientContrast = vr_model_ambient_contrast.value;
        m.ambient         = lighting::ambientFloor();
        for (int k = 0; k < probe.numStyles; k++)
        {
            m.styles[k] = d_lightstylevalue[probe.styles[k]];
        }
    }
    return m.cube;
}

const qmodel_t*                                       loadedWorld      = nullptr;
int                                                   loadedGeneration = -1;
ankerl::unordered_dense::map<const entity_t*, Cached> cache;
Eviction                                              eviction;
int                                                   budgetFrame     = -1;
int                                                   tracedThisFrame = 0;
int                                                   freshThisFrame  = 0;
long long                                             samplesTaken    = 0; // for vr_model_ambient_show
double                                                sampleSeconds   = 0.0;

// The model's middle in the world: its frame's box through the drawn matrix (Quake's models: the
// held weapons' and hands' transforms included), or its origin and middle height.
glm::vec3 modelCenter(const entity_t* e, const float m[16], const aliashdr_t* hdr)
{
    glm::vec3 local{0.f};
    if (hdr && hdr->poseverttype == aliashdr_t::PV_QUAKE1 && hdr->numframes > 0)
    {
        const int                frame = e->frame >= 0 && e->frame < hdr->numframes ? e->frame : 0;
        const maliasframedesc_t& f     = hdr->frames[frame];
        for (int i = 0; i < 3; i++)
        {
            local[i] = (static_cast<float>(f.bboxmin.v[i]) + static_cast<float>(f.bboxmax.v[i])) * 0.5f;
        }
        return glm::vec3{m[0] * local.x + m[4] * local.y + m[8] * local.z + m[12],
                         m[1] * local.x + m[5] * local.y + m[9] * local.z + m[13],
                         m[2] * local.x + m[6] * local.y + m[10] * local.z + m[14]};
    }
    return glm::vec3{m[12], m[13], m[14] + (e->model->mins[2] + e->model->maxs[2]) * 0.5f};
}

bool solid(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return Mod_PointInLeaf(v, cl.worldmodel)->contents == CONTENTS_SOLID;
}

// A sample point in the open: rays from inside a wall (a hand pushed into it, a holster at the
// body's edge) would read the rooms behind it. Moved towards `anchor` (the eye for what you hold
// and wear, the origin for the rest) until it is out.
glm::vec3 openPoint(const glm::vec3& p, const glm::vec3& anchor)
{
    if (!solid(p))
    {
        return p;
    }
    for (const float t : {0.25f, 0.5f, 0.75f, 1.f})
    {
        const glm::vec3 q = glm::mix(p, anchor, t);
        if (!solid(q))
        {
            return q;
        }
    }
    return anchor;
}

void setOff(float out[6][4])
{
    for (int f = 0; f < 6; f++)
    {
        out[f][0] = out[f][1] = out[f][2] = 1.f;
        out[f][3]                         = 0.f;
    }
    out[1][3] = 1.f; // the directional shading kept whole
}

// ------------------------------------------------------------------------------------------------
// The light grid (vr_model_light_grid; the models' brightness and the cube): probes in the open, every
// vr_model_light_grid_cell units
// over the map, each gathering the same rays as above at the map's load (the light of every surface round it, whatever
// its side) and keeping one set of values per light style, so that flickering and switched lights still move on models.
// A model reads the eight probes round it, each frame, with no rays: blended by distance, so nothing pops; a probe in a
// wall, or one the model can't see (the next room's, through a thin wall), left out and the rest weighted up. What's
// drawn beside a model reads the same probes (ambient::lightPoint; the particles, gridLightOf). Lit liquids: below,
// "GLOW". The knobs, tuning constants (tune; Debug > Tunables > Graphics > Models and Effects > Light Grid):
// vr_model_light_grid_intensity, _mix, the liquids' strengths and ranges are read at each read;
// vr_model_light_grid_near is in the probes' values and vr_model_light_grid_cell is their spacing: a change of either
// builds the grid again. Show Light Probes (vr_model_light_grid_show): gridShow, below.

constexpr za::SizeT GRID_MAX_CELLS = 32u * 1024u * 1024u; // a larger map's cells are made twice the size until it fits

// The rays are gathered as a power mean with the default vr_light_contrast's power, not plain averages: the world is
// drawn through that curve, and one lit wall in view of a dark room lights a model as it looks, not as its luxels add
// up. Uniform surroundings come out exactly as their light.
constexpr float GRID_POWER = 2.5f;

constexpr unsigned GRID_CACHE_VERSION = 3u;  // a build's: bumped when gridProbe's values change
constexpr double   GRID_CACHE_SECONDS = 0.1; // a grid that took this long is kept on disk (the smaller read no faster)
bool gridBuildNoCache = false; // seat-shared: modellight's check (gridRelightVerify): a grid built from the relit samples, no file read or written
bool writeEveryGrid = false; // seat-shared: the shipped cache's writer (one game folder); setWriteEveryGrid: every grid
                             // kept, however quick (the shipped cache's)
constexpr float GRID_AIR       = 256.f; // a probe has a surface within this straight below it
constexpr float GRID_FIXED     = 128.f; // a GridEntry's values over Quake's lightmap units
constexpr float GRID_MASK_MOVE = 4.f;   // the probes in sight looked at again when it moved this far
constexpr float GRID_TELEPORT  = 128.f; // moved this far in a frame: no easing from where it was

// One light style's light at a probe, at the style's value 256.
struct GridEntry
{
    unsigned short style;    // or GRID_GLOW: a lit liquid's light, after the styles' (gridGlow)
    unsigned short level[3]; // what lights the model: the surfaces' light (the sky and lava as the rest; see gridProbe)
    unsigned short faces[6][3]; // the cube's six cosine lobes (as shade()'s)
};

// A cell (its probe, at its low corner): GRID_CLEAR, the entry count less one, the first entry.
constexpr unsigned GRID_CLEAR = 1u << 31; // its eight corners are probes that all see each other: no lines to look
constexpr unsigned GRID_COUNT_SHIFT = 27;
constexpr unsigned GRID_COUNT_MASK  = 15u; // (MAX_PROBE_STYLES styles and a liquid of each kind)
constexpr unsigned GRID_FIRST       = (1u << GRID_COUNT_SHIFT) - 1u;

// Lit liquids: what lights a model besides the baked light. Lava, slime and teleporters glow and no lightmap says so
// (water doesn't; a sky-lit room's surfaces already have the sky's light, and the sky is everywhere outdoors: neither
// counts). Each kind's entries are worked out with no strength and read with vr_model_light_<kind> and its _range, so
// both are live: `level` and `faces` are the liquid's colour by the square root of how much of the probe's view it
// fills (all of it: the colour; a bit of a pool past a shore's edge still lights a model, and over the pool it doesn't
// burn), and the style field holds the mean distance to it.
constexpr unsigned short GRID_GLOW            = 0x8000u;
constexpr int            GRID_GLOW_KIND_SHIFT = 12;
constexpr unsigned short GRID_GLOW_DISTANCE   = 0x0FFFu;
constexpr int            GLOW_KINDS           = 3;
constexpr int            GLOW_STOP            = SURF_DRAWLAVA | SURF_DRAWSLIME | SURF_DRAWTELE;
constexpr float          GLOW_BRIGHTEST = 220.f; // a liquid's colour: its texture's mean, its top channel this bright
constexpr float GLOW_GAIN = 1.5f; // strength 1: a model on a pool's shore (a twentieth of its view) gets some 50, over the pool some 190
constexpr glm::vec3 GLOW_COLOURS[GLOW_KINDS] = {{220.f, 100.f, 35.f}, {90.f, 220.f, 60.f}, {140.f, 90.f, 220.f}}; // (no texture to read)
constexpr float GLOW_REACH = 768.f; // the farthest a liquid counts (the range sliders' top)
constexpr int   GLOW_RAYS  = 128;   // a pool beside a model takes more rays to find than the 26
constexpr int   GLOW_BLOCK = 4;     // cells: a part of the grid with no liquid in reach traces none of them

struct GlowKnob
{
    const Tunable* strength;
    const Tunable* range;
};
const GlowKnob GLOW_KNOBS[GLOW_KINDS] = {{&vr_model_light_lava, &vr_model_light_lava_range},
                                         {&vr_model_light_slime, &vr_model_light_slime_range},
                                         {&vr_model_light_teleport, &vr_model_light_teleport_range}};

struct GlowRayTable
{
    glm::vec3 dir[GLOW_RAYS];
    float     weight[GLOW_RAYS][6]; // as Rays'
};

// A spiral over the sphere. Built before main (no first-call guard): read by any thread.
const GlowRayTable glowRays = []
{
    GlowRayTable    r{};
    constexpr float GOLDEN_ANGLE = 2.39996323f;
    for (int i = 0; i < GLOW_RAYS; i++)
    {
        const float z      = 1.f - (2.f * static_cast<float>(i) + 1.f) / static_cast<float>(GLOW_RAYS);
        const float across = glm::sqrt(za::max(0.f, 1.f - z * z));
        const float turn   = GOLDEN_ANGLE * static_cast<float>(i);
        r.dir[i]           = glm::vec3{glm::cos(turn) * across, glm::sin(turn) * across, z};
    }
    for (int f = 0; f < 6; f++)
    {
        float sum = 0.f;
        for (int i = 0; i < GLOW_RAYS; i++)
        {
            r.weight[i][f] = za::max(0.f, glm::dot(r.dir[i], AXES[f]));
            sum += r.weight[i][f];
        }
        for (int i = 0; i < GLOW_RAYS; i++)
        {
            r.weight[i][f] /= sum;
        }
    }
    return r;
}();

// The grid's cells by their place, stored in blocks of 4 x 4 x 4: most of a map's box is rock or open sky, and every
// block without a probe is the first one stored, whose cells are all GRID_FIRST (ad_tears: 27,910 of 300,495 blocks
// hold its probes, 8 MB; a value for each of its 18.8 million cells took 72).
class GridCells
{
public:
    void reset(const int (&size)[3]) // every cell without a probe
    {
        za::SizeT total = 1;
        for (int i = 0; i < 3; i++)
        {
            blocks_[i] = static_cast<za::SizeT>((size[i] + 3) / 4);
            total *= blocks_[i];
        }
        blockAt_.clear();
        blockAt_.resize(total, 0u);
        values_.clear();
        values_.resize(64, GRID_FIRST);
    }
    void release()
    {
        mem::release(blockAt_);
        mem::release(values_);
    }
    // Where the cell's value is stored (values(); the cells of the blocks without a probe share theirs).
    [[nodiscard]] za::SizeT slot(int x, int y, int z) const
    {
        return blockAt_[blockOf(x, y, z)] + within(x, y, z);
    }
    [[nodiscard]] unsigned at(int x, int y, int z) const
    {
        return values_[slot(x, y, z)];
    }
    // The eight cells from x, y, z up, x first (a spot's corners: in one block more often than not).
    [[nodiscard]] za::Array<unsigned, 8> corners(int x, int y, int z) const
    {
        za::Array<unsigned, 8> out;
        if ((x & 3) != 3 && (y & 3) != 3 && (z & 3) != 3)
        {
            const unsigned* v = &values_[slot(x, y, z)];
            out               = {v[0], v[1], v[4], v[5], v[16], v[17], v[20], v[21]};
        }
        else
        {
            for (int c = 0; c < 8; c++)
            {
                out[static_cast<za::SizeT>(c)] = at(x + (c & 1), y + ((c >> 1) & 1), z + (c >> 2));
            }
        }
        return out;
    }
    void set(int x, int y, int z, unsigned value)
    {
        za::U32& block = blockAt_[blockOf(x, y, z)];
        if (block == 0u)
        {
            block = static_cast<za::U32>(values_.size());
            values_.resize(values_.size() + 64, GRID_FIRST);
        }
        values_[block + within(x, y, z)] = value;
    }
    void addBits(za::SizeT slot, unsigned bits)
    {
        values_[slot] |= bits;
    }
    void shrink()
    {
        values_.shrinkToFit();
    }
    [[nodiscard]] const za::Vector<unsigned>& values() const // as stored: every probe's once, in no order
    {
        return values_;
    }
    [[nodiscard]] za::SizeT bytes() const
    {
        return mem::heldBytes(blockAt_) + mem::heldBytes(values_);
    }

private:
    [[nodiscard]] za::SizeT blockOf(int x, int y, int z) const
    {
        return (static_cast<za::SizeT>(z >> 2) * blocks_[1] + static_cast<za::SizeT>(y >> 2)) * blocks_[0] +
               static_cast<za::SizeT>(x >> 2);
    }
    [[nodiscard]] static za::SizeT within(int x, int y, int z)
    {
        return static_cast<za::SizeT>((z & 3) * 16 + (y & 3) * 4 + (x & 3));
    }

    za::SizeT            blocks_[3]{0, 0, 0};
    za::Vector<za::U32>  blockAt_; // its first value in values_ (0: without a probe)
    za::Vector<unsigned> values_;
};

struct Grid
{
    const qmodel_t*       world{nullptr};
    int                   generation{-1};
    glm::vec3             origin{0.f};
    float                 cell{48.f};        // what it was built with (doubled for a huge map)
    float                 cellSetting{48.f}; // vr_model_light_grid_cell when it was built
    int                   size[3]{0, 0, 0};
    GridCells             cells;
    za::Vector<GridEntry> entries;
    za::SizeT             probes{0}, clearCells{0}, styledProbes{0};
    double                buildMs{0.0};
    float                 nearWeight{64.f};                                // vr_model_light_grid_near when it was built
    ankerl::unordered_dense::map<const texture_t*, glm::vec3> glowColours; // the map's lit liquids' textures
    za::Vector<unsigned char> glowBlocks; // 1: a liquid within reach of the block (GLOW_BLOCK)
    int                       blocks[3]{0, 0, 0};
    unsigned long long        glowKey{0}; // the colours, for the disk cache's key
    glm::vec3 glowTint[GLOW_KINDS]{glm::vec3{1.f}, glm::vec3{1.f}, glm::vec3{1.f}}; // their looks' (glowLooks): 1 as made
    unsigned           glowLooks{0}; // how many times those were worked out
    unsigned long long builtKey{0};  // the disk cache's key of what cells/entries hold (0: unknown)
    za::SizeT          glowProbes[GLOW_KINDS]{};

    [[nodiscard]] za::SizeT index(int x, int y, int z) const
    {
        return (static_cast<za::SizeT>(z) * size[1] + y) * size[0] + x;
    }
    [[nodiscard]] glm::ivec3 place(za::SizeT index) const // index's x, y, z
    {
        const za::SizeT row = index / static_cast<za::SizeT>(size[0]);
        return {static_cast<int>(index % static_cast<za::SizeT>(size[0])),
                static_cast<int>(row % static_cast<za::SizeT>(size[1])),
                static_cast<int>(row / static_cast<za::SizeT>(size[1]))};
    }
    [[nodiscard]] unsigned cellAt(za::SizeT index) const
    {
        const glm::ivec3 c = place(index);
        return cells.at(c.x, c.y, c.z);
    }
    [[nodiscard]] za::SizeT cellCount() const
    {
        return static_cast<za::SizeT>(size[0]) * static_cast<za::SizeT>(size[1]) * static_cast<za::SizeT>(size[2]);
    }
    [[nodiscard]] za::SizeT bytes() const
    {
        return cells.bytes() + mem::heldBytes(entries);
    }
    [[nodiscard]] glm::vec3 point(int x, int y, int z) const
    {
        return origin + glm::vec3{x, y, z} * cell;
    }
    [[nodiscard]] glm::vec3 point(const glm::ivec3& c) const
    {
        return point(c.x, c.y, c.z);
    }
    void layer(int z, za::Vector<unsigned>& out) const // its cells' values (the file's order: x, then y)
    {
        out.clear();
        for (int y = 0; y < size[1]; y++)
        {
            for (int x = 0; x < size[0]; x++)
            {
                out.pushBack(cells.at(x, y, z));
            }
        }
    }
};

Grid       grid;
jobs::Site gridProbesSite{"model light grid probes"}; // (its parallelFor: vr_jobs_sites)
jobs::Site gridClearSite{"model light grid cells"};

[[nodiscard]] unsigned short gridFixed(float v)
{
    return static_cast<unsigned short>(za::clamp(v * GRID_FIXED + 0.5f, 0.f, 65535.f));
}

// How far along a ray from `p` the surface it hit is.
[[nodiscard]] float distanceTo(const msurface_t* surf, const glm::vec3& p, const glm::vec3& dir, float reach)
{
    const mplane_t* plane = surf->plane;
    const glm::vec3 n{plane->normal[0], plane->normal[1], plane->normal[2]};
    const float     across = glm::dot(n, dir);
    return glm::abs(across) > 1e-4f ? za::clamp((plane->dist - glm::dot(n, p)) / across, 0.f, reach) : reach;
}

[[nodiscard]] int glowKindOf(int surfFlags)
{
    return (surfFlags & SURF_DRAWLAVA) ? 0 : (surfFlags & SURF_DRAWSLIME) ? 1 : 2;
}

[[nodiscard]] const texture_t* surfaceTexture(const msurface_t* surf)
{
    return cl.worldmodel->textures[surf->texinfo->texnum];
}

// A lit liquid's colour: its texture's mean, its brighter texels counting more (what glows; the dark cracks don't), as
// bright as GLOW_BRIGHTEST (a map's green lava lights green). With a look (vr_textweaks.hpp): the liquid as it looks.
[[nodiscard]] glm::vec3 glowColourOf(const texture_t* tx, int kind, const textweaks::Transform* look = nullptr)
{
    const za::SizeT pixels = tx ? static_cast<za::SizeT>(tx->width) * static_cast<za::SizeT>(tx->height) : 0u;
    if (pixels == 0u || cl.worldmodel->bspversion == BSPVERSION_QUAKE64)
    {
        return GLOW_COLOURS[kind];
    }
    const byte* in = reinterpret_cast<const byte*>(tx + 1);
    glm::vec3   sum{0.f};
    for (za::SizeT i = 0; i < pixels; i++)
    {
        const unsigned rgba = d_8to24table[in[i]];
        glm::vec3      texel{static_cast<float>(rgba & 255u),
                             static_cast<float>((rgba >> 8) & 255u),
                             static_cast<float>((rgba >> 16) & 255u)};
        if (look)
        {
            texel = textweaks::apply(*look, texel / 255.f) * 255.f;
        }
        const float top = za::max(texel.r, za::max(texel.g, texel.b));
        sum += texel * top * top;
    }
    const float top = za::max(sum.r, za::max(sum.g, sum.b));
    return top > 0.f ? sum * (GLOW_BRIGHTEST / top) : GLOW_COLOURS[kind];
}

// Before the probes: the lit liquids' colours, and which blocks of the grid one can reach.
void glowPrepare()
{
    const qmodel_t* world = cl.worldmodel;
    grid.glowColours.clear();
    grid.glowKey    = diskcache::fnvStart;
    za::SizeT total = 1;
    for (int i = 0; i < 3; i++)
    {
        grid.blocks[i] = grid.size[i] / GLOW_BLOCK + 1;
        total *= static_cast<za::SizeT>(grid.blocks[i]);
    }
    grid.glowBlocks.clear();
    grid.glowBlocks.resize(total, static_cast<unsigned char>(0));
    const float block = grid.cell * static_cast<float>(GLOW_BLOCK);
    for (int s = 0; s < world->numsurfaces; s++)
    {
        const msurface_t& surf = world->surfaces[s];
        if (!(surf.flags & SURF_DRAWTURB) || !(surf.flags & GLOW_STOP))
        {
            continue;
        }
        const texture_t* tx = surfaceTexture(&surf);
        if (!grid.glowColours.contains(tx))
        {
            const glm::vec3 colour = glowColourOf(tx, glowKindOf(surf.flags));
            grid.glowColours[tx]   = colour;
            grid.glowKey           = diskcache::fnv(grid.glowKey, &colour, sizeof(colour));
        }
        int lo[3], hi[3];
        for (int i = 0; i < 3; i++)
        {
            lo[i] = za::clamp(static_cast<int>((surf.mins[i] - GLOW_REACH - grid.origin[i]) / block), 0, grid.blocks[i] - 1);
            hi[i] = za::clamp(static_cast<int>((surf.maxs[i] + GLOW_REACH - grid.origin[i]) / block), 0, grid.blocks[i] - 1);
        }
        for (int z = lo[2]; z <= hi[2]; z++)
        {
            for (int y = lo[1]; y <= hi[1]; y++)
            {
                for (int x = lo[0]; x <= hi[0]; x++)
                {
                    grid.glowBlocks[(static_cast<za::SizeT>(z) * grid.blocks[1] + y) * grid.blocks[0] + x] = 1;
                }
            }
        }
    }
    ambient::glowLooks();
}

// A probe's lit liquids: an entry for each kind its rays reach (walls stop them, as any ray). Water is seen through.
void gridGlow(const glm::vec3& p, int x, int y, int z, za::Vector<GridEntry>& out, int& entries)
{
    if (grid.glowColours.empty() ||
        !grid.glowBlocks[(static_cast<za::SizeT>(z / GLOW_BLOCK) * grid.blocks[1] + y / GLOW_BLOCK) * grid.blocks[0] + x / GLOW_BLOCK])
    {
        return;
    }
    struct Sum
    {
        glm::vec3 level{0.f};
        glm::vec3 faces[6]{};
        float     distance{0.f};
        int       rays{0};
    };
    Sum sums[GLOW_KINDS];
    for (int i = 0; i < GLOW_RAYS; i++)
    {
        const glm::vec3& dir = glowRays.dir[i];
        Hit              hit;
        trace(cl.worldmodel, cl.worldmodel->nodes, dir, p, p + dir * GLOW_REACH, hit, GLOW_STOP);
        if ((hit.kind != HitKind::Lava && hit.kind != HitKind::Liquid) || !hit.surf)
        {
            continue;
        }
        Sum&       sum    = sums[glowKindOf(hit.surf->flags)];
        const auto colour = grid.glowColours.find(surfaceTexture(hit.surf));
        const glm::vec3 c = colour != grid.glowColours.end() ? colour->second : GLOW_COLOURS[glowKindOf(hit.surf->flags)];
        sum.level += c;
        for (int f = 0; f < 6; f++)
        {
            sum.faces[f] += c * glowRays.weight[i][f];
        }
        sum.distance += distanceTo(hit.surf, p, dir, GLOW_REACH);
        sum.rays++;
    }
    for (int k = 0; k < GLOW_KINDS; k++)
    {
        const Sum& sum = sums[k];
        if (sum.rays == 0)
        {
            continue;
        }
        GridEntry entry{};
        const int distance = za::min(static_cast<int>(sum.distance / static_cast<float>(sum.rays) + 0.5f),
                                     static_cast<int>(GRID_GLOW_DISTANCE));
        entry.style        = static_cast<unsigned short>(GRID_GLOW | (k << GRID_GLOW_KIND_SHIFT) | distance);
        const float eased  = 1.f / glm::sqrt(static_cast<float>(sum.rays) /
                                             static_cast<float>(GLOW_RAYS)); // (the square root's, on the sum)
        for (int c = 0; c < 3; c++)
        {
            entry.level[c] = gridFixed(sum.level[c] * eased / static_cast<float>(GLOW_RAYS));
            for (int f = 0; f < 6; f++)
            {
                entry.faces[f][c] = gridFixed(sum.faces[f][c] * eased);
            }
        }
        out.pushBack(entry);
        entries++;
    }
}

// One probe: the entries of the styles of the surfaces its rays hit (the first MAX_PROBE_STYLES, later ones as the
// first), then its lit liquids' (gridGlow). The sky is brighter than the walls round it, on the cube as in shade(), but
// it isn't baked light: what lights the model (`level`) takes it as the rest of the surfaces, as it does the rays that
// hit nothing or lava (whose light is its own entry).
// A probe's light styles' entries (its first ones; the lit liquids' follow: gridGlow), appended to `out`: their count.
// Reads the world's samples (any thread: modellight's gathering again, gridRelight, runs on the pool).
int gridProbeStyles(const qmodel_t* world, const glm::vec3& p, auto& out)
{
    const Rays&   r = rays();
    Hit           hits[NUM_RAYS];
    unsigned char styles[MAX_PROBE_STYLES];
    glm::vec3     sum[MAX_PROBE_STYLES];
    int           numStyles  = 0;
    int           surfaces   = 0;
    const auto    styleIndex = [&](unsigned char style)
    {
        const unsigned char* const found = za::find(styles, styles + numStyles, style);
        if (found != styles + numStyles)
        {
            return static_cast<int>(found - styles);
        }
        if (numStyles == MAX_PROBE_STYLES)
        {
            return 0;
        }
        styles[numStyles] = style;
        sum[numStyles]    = glm::vec3{0.f};
        return numStyles++;
    };

    glm::vec3 layers[NUM_RAYS][MAXLIGHTMAPS];
    int       layerStyle[NUM_RAYS][MAXLIGHTMAPS];
    for (int i = 0; i < NUM_RAYS; i++)
    {
        trace(world, world->nodes, r.dir[i], p, p + r.dir[i] * RAY_LENGTH, hits[i]);
        if (hits[i].kind != HitKind::Surface)
        {
            continue;
        }
        surfaces++;
        const msurface_t* surf = hits[i].surf;
        for (int m = 0; m < MAXLIGHTMAPS; m++)
        {
            layerStyle[i][m] = -1;
            if (surf->styles[m] != 255)
            {
                layerStyle[i][m] = styleIndex(surf->styles[m]);
                layers[i][m]     = lightmapLayer(surf, hits[i].ds, hits[i].dt, m);
                sum[layerStyle[i][m]] += layers[i][m];
            }
        }
    }
    if (numStyles == 0)
    {
        styles[0] = 0;
        sum[0]    = glm::vec3{0.f};
        numStyles = 1;
    }

    const auto gathered = [](const glm::vec3& c)
    { return glm::pow(glm::max(c, glm::vec3{0.f}) / 128.f, glm::vec3{GRID_POWER}); };
    const auto spread = [](const glm::vec3& c) { return glm::pow(c, glm::vec3{1.f / GRID_POWER}) * 128.f; };

    for (int s = 0; s < numStyles; s++)
    {
        const glm::vec3 mean     = surfaces ? sum[s] / static_cast<float>(surfaces) : glm::vec3{s == 0 ? 96.f : 0.f};
        const float     meanLuma = luma(mean);
        const glm::vec3 sky{(s == 0 ? za::max(meanLuma, 48.f) : meanLuma) * 1.5f};
        glm::vec3       faces[6]{};
        glm::vec3       level{0.f};
        float           levelWeight = 0.f;
        for (int i = 0; i < NUM_RAYS; i++)
        {
            glm::vec3 surface{0.f};
            glm::vec3 lobes = mean;
            if (hits[i].kind == HitKind::Surface)
            {
                for (int m = 0; m < MAXLIGHTMAPS; m++)
                {
                    if (layerStyle[i][m] == s)
                    {
                        surface += layers[i][m];
                    }
                }
                lobes = surface;
            }
            else
            {
                surface = mean;
                lobes   = hits[i].kind == HitKind::Sky ? sky : mean;
            }
            const glm::vec3 lobesGathered   = gathered(lobes);
            const glm::vec3 surfaceGathered = gathered(surface);
            float           rayWeight       = 0.f;
            for (int f = 0; f < 6; f++)
            {
                faces[f] += lobesGathered * r.weight[i][f];
                rayWeight += r.weight[i][f];
            }
            // A surface's lightmap says how much light fell where it is, so the nearer it is the more it says about
            // here (a lamp's pool beside the model: the lamp lights the model too; far walls, little).
            float along = RAY_LENGTH;
            if (hits[i].kind == HitKind::Surface)
            {
                along = distanceTo(hits[i].surf, p, r.dir[i], RAY_LENGTH);
            }
            rayWeight /= along + grid.nearWeight;
            level += surfaceGathered * rayWeight;
            levelWeight += rayWeight;
        }
        level = spread(level / levelWeight);
        GridEntry entry{};
        entry.style = styles[s];
        for (int c = 0; c < 3; c++)
        {
            entry.level[c] = gridFixed(level[c]);
        }
        for (int f = 0; f < 6; f++)
        {
            const glm::vec3 face = spread(faces[f]);
            for (int c = 0; c < 3; c++)
            {
                entry.faces[f][c] = gridFixed(face[c]);
            }
        }
        out.pushBack(entry);
    }
    return numStyles;
}

// Its entries added to `out`; its cell's value.
[[nodiscard]] unsigned gridProbe(const glm::vec3& p, int x, int y, int z, za::Vector<GridEntry>& out)
{
    const unsigned first   = static_cast<unsigned>(out.size());
    int            entries = gridProbeStyles(cl.worldmodel, p, out);
    gridGlow(p, x, y, z, out, entries);
    return first | (static_cast<unsigned>(entries - 1) << GRID_COUNT_SHIFT);
}

// The file's key: all that gridProbe reads that can change without the planes changing (the lightmaps, their styles),
// and the planes for the rest. (The lightmaps' length is the furthest a surface's samples go.)
[[nodiscard]] unsigned long long lightKeyOf(const qmodel_t* world)
{
    za::SizeT          lightBytes = 0;
    unsigned long long h          = diskcache::fnvStart;
    for (int i = 0; i < world->numsurfaces; i++)
    {
        const msurface_t& surf = world->surfaces[i];
        h                      = diskcache::fnv(h, surf.styles, sizeof(surf.styles));
        if (surf.samples)
        {
            int layers = 0;
            while (layers < MAXLIGHTMAPS && surf.styles[layers] != 255)
            {
                layers++;
            }
            const za::SizeT size = static_cast<za::SizeT>((surf.extents[0] >> 4) + 1) *
                                   static_cast<za::SizeT>((surf.extents[1] >> 4) + 1) * 3u * layers;
            lightBytes           = za::max(lightBytes, static_cast<za::SizeT>(surf.samples - world->lightdata) + size);
        }
    }
    return diskcache::wideHash(h, world->lightdata, lightBytes);
}

[[nodiscard]] unsigned long long gridCacheKey()
{
    const qmodel_t*    world = cl.worldmodel;
    unsigned long long h     = lightKeyOf(world);
    h = diskcache::wideHash(h, world->planes, static_cast<za::SizeT>(world->numplanes) * sizeof(mplane_t));
    h = diskcache::fnv(h, &grid.nearWeight, sizeof(grid.nearWeight));
    h = diskcache::fnv(h, &grid.cell, sizeof(grid.cell));
    h = diskcache::fnv(h, &grid.glowKey, sizeof(grid.glowKey));
    return diskcache::fnv(h, grid.size, sizeof(grid.size));
}

// The counts, and the line of a load's log.
void gridFinish(double start)
{
    grid.probes = grid.clearCells = grid.styledProbes = 0;
    for (za::SizeT& n : grid.glowProbes)
    {
        n = 0;
    }
    for (const unsigned cell : grid.cells.values())
    {
        if ((cell & GRID_FIRST) != GRID_FIRST)
        {
            grid.probes++;
            const GridEntry* entry = &grid.entries[cell & GRID_FIRST];
            const unsigned   count = ((cell >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1u;
            grid.styledProbes += count > 1u && !(entry[1].style & GRID_GLOW) ? 1u : 0u;
            for (unsigned k = 0; k < count; k++)
            {
                if (entry[k].style & GRID_GLOW)
                {
                    grid.glowProbes[(entry[k].style >> GRID_GLOW_KIND_SHIFT) & 7]++;
                }
            }
            grid.clearCells += (cell & GRID_CLEAR) != 0u ? 1u : 0u;
        }
    }
    grid.buildMs = (Sys_DoubleTime() - start) * 1000.0;
    Con_DPrintf("model light grid: %d x %d x %d of %.0f, %zu probes, %zu entries, %.1f MB, %.0f ms\n",
                grid.size[0],
                grid.size[1],
                grid.size[2],
                grid.cell,
                static_cast<za::SizeT>(grid.probes),
                static_cast<za::SizeT>(grid.entries.size()),
                static_cast<double>(grid.bytes()) / 1048576.0,
                grid.buildMs);
}

[[nodiscard]] float gridNearSetting()
{
    return za::clamp(vr_model_light_grid_near.value, 1.f, 1024.f);
}

[[nodiscard]] float gridCellSetting()
{
    return za::clamp(vr_model_light_grid_cell.value, 16.f, 256.f);
}

void gridRelightClear();

// The grid's file (its cells' values a layer at a time, then its entries) read straight into it.
[[nodiscard]] bool gridTake(diskcache::Source& from, unsigned cells, unsigned entries)
{
    if (cells != grid.cellCount() ||
        from.left() != za::SizeT{cells} * sizeof(unsigned) + za::SizeT{entries} * sizeof(GridEntry))
    {
        return false;
    }
    grid.cells.reset(grid.size);
    za::Vector<unsigned> layer;
    layer.resize(static_cast<za::SizeT>(grid.size[0]) * static_cast<za::SizeT>(grid.size[1]));
    for (int z = 0; z < grid.size[2]; z++)
    {
        if (!from.read(layer.data(), layer.size() * sizeof(unsigned)))
        {
            return false;
        }
        const unsigned* value = layer.data();
        for (int y = 0; y < grid.size[1]; y++)
        {
            for (int x = 0; x < grid.size[0]; x++, value++)
            {
                if (*value != GRID_FIRST)
                {
                    grid.cells.set(x, y, z, *value);
                }
            }
        }
    }
    grid.cells.shrink();
    mem::release(grid.entries);
    grid.entries.reserve(entries);
    grid.entries.unsafeSetSize(entries); // (filled by the read)
    return from.read(grid.entries.data(), za::SizeT{entries} * sizeof(GridEntry));
}

// What it holds, hashed as the file has it (vr_model_light_grid_info, the test).
[[nodiscard]] unsigned long long gridHash()
{
    diskcache::WideHash  cells{diskcache::fnvStart};
    za::Vector<unsigned> layer;
    for (int z = 0; z < grid.size[2]; z++)
    {
        grid.layer(z, layer);
        cells.add(layer.data(), layer.size() * sizeof(unsigned));
    }
    return diskcache::wideHash(cells.value(), grid.entries.data(), grid.entries.size() * sizeof(GridEntry));
}

// The grid of the current map: built when it loads, on the job threads (there are no rays left to trace after this).
void gridBuild()
{
    gridRelightClear(); // (modellight: its jobs read the grid's lattice; the new grid reads the samples as they are)
    const double start = Sys_DoubleTime();
    // The last build's cells and entries stay for now: the same map loaded again (a restart, a level change back) has
    // them already when its key (the disk cache's: the lightmaps, the planes, the settings) is the same
    // (archive/ROUND24.md, "Tracy session 11-07"); let go before anything is read or built for another.
    const unsigned long long lastKey = grid.builtKey;
    grid.builtKey                    = 0ull;
    grid.world                       = cl.worldmodel;
    grid.generation                  = worldGeneration();
    grid.probes = grid.clearCells = grid.styledProbes = 0;
    grid.size[0] = grid.size[1] = grid.size[2] = 0;
    grid.nearWeight                            = gridNearSetting();
    grid.cellSetting                           = gridCellSetting();
    if (!cl.worldmodel || !cl.worldmodel->lightdata)
    {
        grid.cells.release();
        mem::release(grid.entries);
        return;
    }

    // On a lattice over the whole world, a little off the multiples of 16 where the map's planes tend to lie.
    constexpr float GRID_OFF = 2.5f;
    grid.cell                = grid.cellSetting;
    for (;;)
    {
        for (int i = 0; i < 3; i++)
        {
            grid.origin[i] = glm::floor(cl.worldmodel->mins[i] / grid.cell) * grid.cell - GRID_OFF;
            grid.size[i]   = static_cast<int>((cl.worldmodel->maxs[i] - grid.origin[i]) / grid.cell) + 2;
        }
        if (grid.cellCount() <= GRID_MAX_CELLS)
        {
            break;
        }
        grid.cell *= 2.f;
    }

    glowPrepare();

    // A big map's grid, kept from an earlier load (always: its switch vr_model_light_grid_cache retired 2026-11-11).
    const unsigned long long cacheKey = gridCacheKey();
    if (cacheKey != 0ull && cacheKey == lastKey) // (the grid's sizes are in the key)
    {
        grid.builtKey = cacheKey;
        gridFinish(start);
        return;
    }
    grid.cells.release();
    mem::release(grid.entries);
    const za::String cacheBuild  = diskcache::buildOf(&GRID_CACHE_VERSION, 1);
    unsigned         cachedCells = 0u, cachedEntries = 0u;
    const bool       hit = !gridBuildNoCache &&
                           diskcache::readPieces(diskcache::Product::LightGrid,
                                                 cacheBuild.cStr(),
                                                 cacheKey,
                                                 "mlg",
                                                 "QMLG",
                                                 cachedCells,
                                                 cachedEntries,
                                                 [&cachedCells, &cachedEntries](diskcache::Source& from)
    { return gridTake(from, cachedCells, cachedEntries); },
                                           "(the model light grid)");
    if (hit)
    {
        grid.builtKey = cacheKey;
        gridFinish(start);
        return;
    }
    grid.cells.reset(grid.size);
    mem::release(grid.entries); // (a damaged file's)

    // The probes, a layer at a time; each layer's entries are its own until they are all in one list.
    // A row (of x) a chunk: a layer a chunk left the main thread waiting seconds for the last few (a big map's dozens
    // of layers, uneven), its loading panel still (flatloadbar); the entries merged in the same order, the same grid.
    struct RowProbe
    {
        int      x;
        unsigned cell; // its first entry counted from the row's
    };
    struct Row
    {
        za::Vector<GridEntry> entries;
        za::Vector<RowProbe>  probes;
    };
    const int       layers    = grid.size[2];
    const int       rowsY     = grid.size[1];
    const int       probeRows = layers * rowsY;
    za::Vector<Row> rows(static_cast<za::SizeT>(probeRows));
    za::Atomic<int> rowsDone{0};   // (the loading panel's count: drawn by the main thread as it ends one)
    int             mainRows  = 0; // (those the main thread made: developer 1)
    const int       totalRows = probeRows + za::max(layers - 1, 0) * za::max(rowsY - 1, 0); // (both passes)
    jobs::parallelFor(gridProbesSite,
                      static_cast<za::SizeT>(probeRows),
                      1,
                      [&rows, &rowsDone, &mainRows, totalRows, rowsY](za::SizeT r0, za::SizeT r1)
    {
        for (int r = static_cast<int>(r0); r < static_cast<int>(r1); r++)
        {
            Row&      row = rows[static_cast<za::SizeT>(r)];
            const int z   = r / rowsY;
            {
                const int y = r % rowsY;
                for (int x = 0; x < grid.size[0]; x++)
                {
                    const glm::vec3 p = grid.point(x, y, z);
                    vec3_t          v{p.x, p.y, p.z};
                    const int       contents = Mod_PointInLeaf(v, cl.worldmodel)->contents;
                    if (contents == CONTENTS_SOLID || contents == CONTENTS_SKY)
                    {
                        continue;
                    }
                    // Not in the open air, where nothing stands (an outdoor map's sky is nearly all of its cells).
                    Hit                 below;
                    constexpr glm::vec3 DOWN{0.f, 0.f, -1.f};
                    trace(cl.worldmodel, cl.worldmodel->nodes, DOWN, p, p + DOWN * GRID_AIR, below);
                    if (below.kind == HitKind::Surface || below.kind == HitKind::Lava)
                    {
                        row.probes.pushBack(RowProbe{x, gridProbe(p, x, y, z, row.entries)});
                    }
                }
                const int done = rowsDone.fetchAddRelaxed(1) + 1;
                if (VR_OnMainThread())
                {
                    mainRows++;
                    VR_LoadCount(done, totalRows);
                }
            }
        }
    });
    const double probesDone   = Sys_DoubleTime();
    za::SizeT    totalEntries = 0;
    for (const Row& row : rows)
    {
        totalEntries += row.entries.size();
    }
    grid.entries.reserve(totalEntries);
    for (int r = 0; r < probeRows; r++)
    {
        Row&           row  = rows[static_cast<za::SizeT>(r)];
        const unsigned base = static_cast<unsigned>(grid.entries.size());
        for (const GridEntry& entry : row.entries)
        {
            grid.entries.pushBack(entry);
        }
        for (const RowProbe& probe : row.probes)
        {
            grid.cells.set(probe.x, r % rowsY, r / rowsY, probe.cell + base);
        }
        mem::release(row.entries); // (as it goes: the entries aren't in memory twice)
        mem::release(row.probes);
    }
    grid.cells.shrink();

    // The cells with nothing in them: all eight corners probes, and the long diagonals clear.
    za::Vector<unsigned char> clear(grid.cells.values().size(), static_cast<unsigned char>(0)); // [slot]
    const int                 clearY = za::max(rowsY - 1, 0); // (a row a chunk, as the probes)
    jobs::parallelFor(gridClearSite,
                      static_cast<za::SizeT>(za::max(layers - 1, 0) * clearY),
                      1,
                      [&clear, &rowsDone, totalRows, clearY](za::SizeT r0, za::SizeT r1)
    {
        for (int r = static_cast<int>(r0); r < static_cast<int>(r1); r++)
        {
            const int z = r / clearY;
            {
                const int y = r % clearY;
                for (int x = 0; x + 1 < grid.size[0]; x++)
                {
                    bool open = true;
                    for (int c = 0; c < 8 && open; c++)
                    {
                        open = (grid.cells.at(x + (c & 1), y + ((c >> 1) & 1), z + (c >> 2)) & GRID_FIRST) != GRID_FIRST;
                    }
                    if (!open)
                    {
                        continue; // (its slot may be the empty blocks', which every row's share)
                    }
                    for (int c = 0; c < 4 && open; c++)
                    {
                        const glm::vec3 a = grid.point(x + (c & 1), y + (c >> 1), z);
                        const glm::vec3 b = grid.point(x + 1 - (c & 1), y + 1 - (c >> 1), z + 1);
                        open              = worldtrace::line(a, b) >= 1.f;
                    }
                    clear[grid.cells.slot(x, y, z)] = open ? 1 : 0;
                }
                const int done = rowsDone.fetchAddRelaxed(1) + 1;
                if (VR_OnMainThread())
                {
                    VR_LoadCount(done, totalRows);
                }
            }
        }
    });
    Con_DPrintf("model light grid: probes %.0f ms (%d of %d rows on the main thread), clear cells %.0f ms\n",
                (probesDone - start) * 1000.0,
                mainRows,
                probeRows,
                (Sys_DoubleTime() - probesDone) * 1000.0);
    for (za::SizeT i = 0; i < clear.size(); i++)
    {
        if (clear[i])
        {
            grid.cells.addBits(i, GRID_CLEAR);
        }
    }

    const za::SizeT entryBytes = grid.entries.size() * sizeof(GridEntry);
    if (!gridBuildNoCache && (Sys_DoubleTime() - start >= GRID_CACHE_SECONDS || writeEveryGrid))
    {
        za::Vector<char>     bytes;
        za::Vector<unsigned> layer;
        const za::SizeT      layerBytes = static_cast<za::SizeT>(grid.size[0]) * grid.size[1] * sizeof(unsigned);
        const za::SizeT      cellBytes  = grid.cellCount() * sizeof(unsigned);
        bytes.resize(cellBytes + entryBytes);
        for (int z = 0; z < grid.size[2]; z++)
        {
            grid.layer(z, layer);
            ZA_MEMCPY(bytes.data() + static_cast<za::SizeT>(z) * layerBytes, layer.data(), layerBytes);
        }
        ZA_MEMCPY(bytes.data() + cellBytes, grid.entries.data(), entryBytes);
        diskcache::write(diskcache::Product::LightGrid,
                         cacheBuild.cStr(),
                         cacheKey,
                         "mlg",
                         "QMLG",
                         static_cast<unsigned>(grid.cellCount()),
                         static_cast<unsigned>(grid.entries.size()),
                         bytes.data(),
                         bytes.size());
    }
    grid.builtKey = cacheKey;
    gridFinish(start);
}

[[nodiscard]] bool gridReady()
{
    if (grid.world != cl.worldmodel || grid.generation != worldGeneration() || grid.nearWeight != gridNearSetting() ||
        grid.cellSetting != gridCellSetting())
    {
        gridBuild(); // (on switching the setting on or moving vr_model_light_grid_near or _cell: a map's load has built it otherwise)
    }
    return grid.probes != 0;
}

// modellight: the probes round a world surface the game relit (vr_worldrelight.cpp apply: a crater's light, a light
// out) gathered again from its new samples, so that models follow the walls (the grid was the map's compiled light
// until then: a monster under a lamp blasted out stayed lit). Which probes: those within
// vr_model_light_grid_relight_reach of a changed surface's box, in front of its plane, nearest the view first. A round:
// the surfaces changed meanwhile made into its probes (a few at a time on the main thread), then their styles' entries
// gathered on the pool (vr_brush_bake_workers jobs of vr_brush_bake_ms a frame, as the relight's own; the lit liquids'
// entries kept: no sample of theirs changes), each handed over and faded from what it read to its new light over
// vr_brush_bake_world_fade (the walls' fade; begun when its surfaces' new light was, at most half a fade back, so the
// model goes with the wall and never ahead of it). The pool's jobs run only while the relight has nothing queued or
// running (the samples stay as they are); a surface changed during a round sends the round's probes round again, so
// every probe ends gathered from the last samples, whatever the timing (every side the same light). Nothing runs when
// nothing was relit.
// Most probes see one light style. Keep that entry with the probe and spill for mixed styles.
// Reserving MAX_PROBE_STYLES in every result would multiply the memory used by a large round.
using ProbeStyles = za::SmallVector<GridEntry, 1>;

struct GridFade
{
    ProbeStyles from,
        to; // its styles' entries (grid.entries from the cell's first): what it read, what it reads at the end
    double start{0.0}; // realtime
};

struct GridRelight
{
    za::Vector<int>                  surfaces;        // relit world surfaces (worldmodel items) for the next round
    za::SizeT                        expanded{0};     // ... those made into `work` so far
    double                           surfacesAt{0.0}; // ... the latest one's change (realtime)
    za::Vector<za::U32>              carry;           // probe cells of an interrupted round, in the next one
    za::Vector<za::U8>               marked;  // per cell stored (GridCells::slot): in `work` (the round being made)
    za::Vector<za::U32>              work;    // the round's probe cells
    za::Vector<ProbeStyles>          results; // ... each one's styles' entries (the pool's)
    bool                             ready{false}; // the round made: its probes gathered
    double                           roundAt{0.0}; // ... its surfaces' latest change
    za::SizeT                        handed{0};    // ... those handed over
    za::Atomic<int>                  next{0}, stop{0};
    za::Vector<jobs::Future<double>> running;
    // The world the jobs on the pool read (modellight2): captured at their post, never cl.worldmodel (the pool's jobs
    // run across the main thread's frame, which makes other seats' clients current, and a load's frames clear it),
    // with its grid's generation. Bumped `generation` (gridRelightClear: any world change, the jobs waited for
    // first) and a round made of another world's grid dropped whole, never handed over.
    const qmodel_t*                                 world{nullptr};
    int                                             worldGeneration{-1};
    za::Atomic<int>                                 generation{0};
    ankerl::unordered_dense::map<za::U32, GridFade> fades; // by probe cell
    za::Vector<za::U32>                             gone;  // (gridRelightFades' scratch)
    unsigned                  revision{0}; // bumped when grid.entries change (gridReadKey: the models read again)
    ambient::GridRelightStats stats;
};
GridRelight relight; // seat-shared: the one world's grid

[[nodiscard]] bool gridRelightLive()
{
    return vr_model_light_grid.value != 0.f && cl.worldmodel && grid.world == cl.worldmodel &&
           grid.generation == worldGeneration() && grid.probes != 0;
}

// A worker's share of the round (any thread): the next probes in turn until `ms` or a stop; its milliseconds.
double gridRelightWork(double ms, int posted)
{
    const double t0    = Sys_DoubleTime();
    const double until = t0 + ms * 0.001;
    const int    n     = static_cast<int>(relight.work.size());
    while (relight.stop.loadRelaxed() == 0 && relight.generation.loadRelaxed() == posted)
    {
        const int i = relight.next.fetchAddRelaxed(1);
        if (i >= n)
        {
            break;
        }
        auto& out = relight.results[static_cast<za::SizeT>(i)];
        out.clear();
        (void)gridProbeStyles(relight.world, grid.point(grid.place(relight.work[static_cast<za::SizeT>(i)])), out);
        if (Sys_DoubleTime() >= until)
        {
            break;
        }
    }
    return (Sys_DoubleTime() - t0) * 1000.0;
}

// The round's probe cells: the surfaces' (and the interrupted round's) until `until`; true once all are in.
bool gridRelightExpand(double until)
{
    GridRelight& g = relight;
    if (g.marked.size() != grid.cells.values().size())
    {
        g.marked.assign(grid.cells.values().size(), 0);
    }
    const auto slotOf = [](za::U32 c)
    {
        const glm::ivec3 at = grid.place(c);
        return grid.cells.slot(at.x, at.y, at.z);
    };
    const auto add = [](za::U32 c, za::SizeT slot)
    {
        if (!relight.marked[slot])
        {
            relight.marked[slot] = 1;
            relight.work.pushBack(c);
        }
    };
    for (const za::U32 c : g.carry)
    {
        add(c, slotOf(c));
    }
    g.carry.clear();
    const float reach = za::clamp(vr_model_light_grid_relight_reach.value, 0.f, RAY_LENGTH);
    while (g.expanded < g.surfaces.size())
    {
        const int         item = g.surfaces[g.expanded++];
        const msurface_t& s    = cl.worldmodel->surfaces[cl.worldmodel->firstmodelsurface + item];
        const mplane_t*   pl   = s.plane;
        const float       side = (s.flags & SURF_PLANEBACK) ? -1.f : 1.f;
        const glm::vec3   n    = glm::vec3{pl->normal[0], pl->normal[1], pl->normal[2]} * side;
        const float       dist = pl->dist * side;
        int               lo[3], hi[3];
        for (int k = 0; k < 3; k++)
        {
            lo[k] = za::max(static_cast<int>(glm::ceil((s.mins[k] - reach - grid.origin[k]) / grid.cell)), 0);
            hi[k] = za::min(static_cast<int>(glm::floor((s.maxs[k] + reach - grid.origin[k]) / grid.cell)),
                            grid.size[k] - 1);
        }
        for (int z = lo[2]; z <= hi[2]; z++)
        {
            for (int y = lo[1]; y <= hi[1]; y++)
            {
                for (int x = lo[0]; x <= hi[0]; x++)
                {
                    const za::SizeT slot = grid.cells.slot(x, y, z);
                    if ((grid.cells.values()[slot] & GRID_FIRST) != GRID_FIRST && !g.marked[slot] &&
                        glm::dot(n, grid.point(x, y, z)) - dist > 0.f)
                    {
                        add(static_cast<za::U32>(grid.index(x, y, z)), slot);
                    }
                }
            }
        }
        if (Sys_DoubleTime() >= until && g.expanded < g.surfaces.size())
        {
            return false;
        }
    }
    for (const za::U32 c : g.work)
    {
        g.marked[slotOf(c)] = 0;
    }
    // (nearest the view first: what is in sight follows first; the order changes when, never what)
    const glm::vec3 view = geom::vec(r_refdef.vieworg);
    za::quickSort(g.work.begin(),
                  g.work.end(),
                  [&view](za::U32 a, za::U32 b)
    {
        const float da = glm::distance(grid.point(grid.place(a)), view),
                    db = glm::distance(grid.point(grid.place(b)), view);
        return da < db || (da == db && a < b);
    });
    g.results.clear();
    g.results.resize(g.work.size());
    g.roundAt = g.surfacesAt;
    g.surfaces.clear();
    g.expanded = 0;
    g.handed   = 0;
    g.next.storeRelaxed(0);
    g.ready           = true;
    g.world           = grid.world; // (what the jobs read: live, gridRelightFrame)
    g.worldGeneration = grid.generation;
    g.stats.rounds++;
    g.stats.roundProbes = static_cast<int>(g.work.size());
    return true;
}

// Probe `cell` gathered again (`styles`: its styles' entries): faded to them from what it reads now.
void gridRelightHandOver(za::U32 cell, const ProbeStyles& styles)
{
    GridRelight&     g     = relight;
    const unsigned   value = grid.cellAt(cell);
    const unsigned   first = value & GRID_FIRST;
    const unsigned   count = ((value >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1u;
    const GridEntry* e     = &grid.entries[first];
    unsigned         had   = 0; // its styles' entries now (the lit liquids' follow)
    while (had < count && !(e[had].style & GRID_GLOW))
    {
        had++;
    }
    g.stats.probes++;
    if (styles.size() == had)
    {
        bool same = true;
        for (unsigned k = 0; k < had && same; k++)
        {
            same = ZA_MEMCMP(&e[k], &styles[k], sizeof(GridEntry)) == 0;
        }
        const auto it = g.fades.find(cell);
        if (same && it == g.fades.end())
        {
            return;
        }
        if (it != g.fades.end() && it->second.to.size() == styles.size() && !same)
        {
            bool sameEnd = true;
            for (unsigned k = 0; k < had && sameEnd; k++)
            {
                sameEnd = ZA_MEMCMP(&it->second.to[k], &styles[k], sizeof(GridEntry)) == 0;
            }
            if (sameEnd)
            {
                return; // (fading to it already)
            }
        }
        g.stats.changed++;
        GridFade& f = g.fades[cell];
        f.from.clear();
        for (unsigned k = 0; k < had; k++)
        {
            f.from.pushBack(e[k]);
        }
        f.to = styles;
        f.start = za::max(g.roundAt, realtime - 0.5 * za::max(static_cast<double>(vr_brush_bake_world_fade.value), 0.0));
        return;
    }
    // (another set of styles: never from a relight, its traces the compiled world's; in at once, at the list's end)
    const za::SizeT at    = grid.entries.size();
    const unsigned  total = static_cast<unsigned>(styles.size()) + (count - had);
    if (styles.empty() || total - 1u > GRID_COUNT_MASK || at + total >= GRID_FIRST)
    {
        return;
    }
    for (const GridEntry& s : styles)
    {
        grid.entries.pushBack(s);
    }
    for (unsigned k = had; k < count; k++)
    {
        const GridEntry glow = grid.entries[first + k]; // (a copy: the list may have moved)
        grid.entries.pushBack(glow);
    }
    const glm::ivec3 c = grid.place(cell);
    grid.cells.set(c.x, c.y, c.z, (value & GRID_CLEAR) | static_cast<unsigned>(at) | ((total - 1u) << GRID_COUNT_SHIFT));
    g.fades.erase(cell);
    g.stats.changed++;
    g.revision++;
    grid.builtKey = 0ull;
}

// The pool's jobs stopped and waited for (their milliseconds counted).
void gridRelightStopJobs()
{
    GridRelight& g = relight;
    if (g.running.empty())
    {
        return;
    }
    g.stop.storeRelaxed(1);
    for (jobs::Future<double>& f : g.running)
    {
        g.stats.poolMs += f.get();
    }
    g.running.clear();
    g.stop.storeRelaxed(0);
}

// carvefast5: ... by `deadlineNs` (jobs::doneBy), false if one is still running then (the stop left asked: the next
// stop, or this again, ends it).
[[nodiscard]] bool gridRelightStopJobsBy(za::I64 deadlineNs)
{
    GridRelight& g = relight;
    if (g.running.empty())
    {
        return true;
    }
    g.stop.storeRelaxed(1);
    if (!jobs::doneBy(g.running, deadlineNs))
    {
        return false;
    }
    gridRelightStopJobs();
    return true;
}

// Everything dropped (another grid, another world): the entries as they are.
void gridRelightClear()
{
    gridRelightStopJobs();
    GridRelight& g = relight;
    g.surfaces.clear();
    g.expanded = 0;
    g.carry.clear();
    g.marked.clear();
    g.work.clear();
    g.results.clear();
    g.ready  = false;
    g.handed = 0;
    g.fades.clear();
    g.world           = nullptr;
    g.worldGeneration = -1;
    g.generation.fetchAddRelaxed(1);
    g.revision++;
}

// The fades a frame: each probe's styles' entries at their step (from -> to); those ended dropped.
void gridRelightFades()
{
    GridRelight& g = relight;
    if (g.fades.empty())
    {
        return;
    }
    const double fade = za::max(static_cast<double>(vr_brush_bake_world_fade.value), 0.0);
    g.gone.clear();
    for (auto& [cell, f] : g.fades)
    {
        const double t = fade > 0.0 ? za::clamp((realtime - f.start) / fade, 0.0, 1.0) : 1.0;
        GridEntry*   e = &grid.entries[grid.cellAt(cell) & GRID_FIRST];
        const float  a = static_cast<float>(t);
        for (za::SizeT k = 0; k < f.to.size(); k++)
        {
            e[k].style = f.to[k].style;
            for (int c = 0; c < 3; c++)
            {
                e[k].level[c] = static_cast<unsigned short>(
                    glm::mix(static_cast<float>(f.from[k].level[c]), static_cast<float>(f.to[k].level[c]), a) + 0.5f);
                for (int s = 0; s < 6; s++)
                {
                    e[k].faces[s][c] = static_cast<unsigned short>(
                        glm::mix(static_cast<float>(f.from[k].faces[s][c]), static_cast<float>(f.to[k].faces[s][c]), a) +
                        0.5f);
                }
            }
        }
        if (t >= 1.0)
        {
            g.gone.pushBack(cell);
        }
    }
    for (const za::U32 cell : g.gone)
    {
        g.fades.erase(cell);
    }
    g.revision++;
    grid.builtKey = 0ull; // (no longer the compiled light's: a load of the same map builds it again)
}

// The light of a grid's probes at their styles' current values.
struct GridRead
{
    glm::vec3 level{0.f};
    Cube      faces{};
};

// Where a point is in the grid: its cell and how far across.
struct GridSpot
{
    int                 x, y, z;
    glm::vec3           across;
    [[nodiscard]] float weight(int c) const
    {
        return ((c & 1) ? across.x : 1.f - across.x) * (((c >> 1) & 1) ? across.y : 1.f - across.y) *
               ((c >> 2) ? across.z : 1.f - across.z);
    }
    [[nodiscard]] za::Array<unsigned, 8> corners() const // their cells' values
    {
        return grid.cells.corners(x, y, z);
    }
};

[[nodiscard]] GridSpot gridSpot(const glm::vec3& p)
{
    const glm::vec3 f = (p - grid.origin) / grid.cell;
    GridSpot        s{};
    s.x      = za::clamp(static_cast<int>(glm::floor(f.x)), 0, grid.size[0] - 2);
    s.y      = za::clamp(static_cast<int>(glm::floor(f.y)), 0, grid.size[1] - 2);
    s.z      = za::clamp(static_cast<int>(glm::floor(f.z)), 0, grid.size[2] - 2);
    s.across = glm::clamp(f - glm::vec3{s.x, s.y, s.z}, glm::vec3{0.f}, glm::vec3{1.f});
    return s;
}

// Which of the cell's corners `p` sees: all in a clear cell; else a line to each (its light through the wall left out).
[[nodiscard]] unsigned gridSeen(const GridSpot& s, const glm::vec3& p)
{
    const za::Array<unsigned, 8> cells = s.corners();
    if (cells[0] & GRID_CLEAR)
    {
        return 255u;
    }
    unsigned seen = 0u;
    for (int c = 0; c < 8; c++)
    {
        if (s.weight(c) > 0.f && (cells[static_cast<za::SizeT>(c)] & GRID_FIRST) != GRID_FIRST &&
            worldtrace::line(p, grid.point(s.x + (c & 1), s.y + ((c >> 1) & 1), s.z + (c >> 2))) >= 1.f)
        {
            seen |= 1u << c;
        }
    }
    return seen;
}

// What a lit liquid's entry is read at: the kind's strength, fading out by its range from the probe's distance to it.
[[nodiscard]] float glowScale(unsigned short style)
{
    const GlowKnob& knob  = GLOW_KNOBS[(style >> GRID_GLOW_KIND_SHIFT) & 7];
    const float     range = knob.range->value;
    const float     left  = range > 0.f ? 1.f - static_cast<float>(style & GRID_GLOW_DISTANCE) / range : 0.f;
    return left > 0.f ? GLOW_GAIN * za::max(knob.strength->value, 0.f) * left * left : 0.f;
}

// The light at a spot from the corners seen, weighted up to make up for the rest; false when there are none.
// (`withFaces` false: its level only, what's drawn beside the models needs no more.)
[[nodiscard]] bool gridRead(const GridSpot& s, unsigned seen, GridRead& out, bool withFaces = true, bool* styled = nullptr)
{
    if (styled) // (questopt5-9: whether a light style other than 0 is read: those move, lerped, every frame)
    {
        *styled = false;
    }
    out                                = GridRead{};
    float                        total = 0.f;
    const za::Array<unsigned, 8> cells = s.corners();
    for (int c = 0; c < 8; c++)
    {
        const float    w    = s.weight(c);
        const unsigned cell = cells[static_cast<za::SizeT>(c)];
        if (w <= 0.f || !(seen & (1u << c)) || (cell & GRID_FIRST) == GRID_FIRST)
        {
            continue;
        }
        total += w;
        const GridEntry* entry = &grid.entries[cell & GRID_FIRST];
        const int        count = static_cast<int>((cell >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1;
        for (int k = 0; k < count; k++, entry++)
        {
            if (styled && !(entry->style & GRID_GLOW) && entry->style != 0)
            {
                *styled = true;
            }
            const bool      glow  = (entry->style & GRID_GLOW) != 0;
            const float     value = w *
                                    (glow ? glowScale(entry->style)
                                          : static_cast<float>(d_lightstylevalue[entry->style]) / 256.f) /
                                    GRID_FIXED;
            const glm::vec3 scale = glow ? grid.glowTint[(entry->style >> GRID_GLOW_KIND_SHIFT) & 7] * value
                                         : glm::vec3{value};
            out.level += glm::vec3{entry->level[0], entry->level[1], entry->level[2]} * scale;
            for (int f = 0; withFaces && f < 6; f++)
            {
                out.faces[f] += glm::vec3{entry->faces[f][0], entry->faces[f][1], entry->faces[f][2]} * scale;
            }
        }
    }
    if (total <= 1e-4f)
    {
        return false;
    }
    out.level *= za::max(vr_model_light_grid_intensity.value, 0.f) / total;
    for (glm::vec3& f : out.faces)
    {
        f /= total;
    }
    return true;
}

// Whether the light of the corners seen moves with a light style.
[[nodiscard]] bool gridStyled(const GridSpot& s, unsigned seen)
{
    const za::Array<unsigned, 8> cells = s.corners();
    for (int c = 0; c < 8; c++)
    {
        const unsigned cell = cells[static_cast<za::SizeT>(c)];
        if (!(seen & (1u << c)) || (cell & GRID_FIRST) == GRID_FIRST)
        {
            continue;
        }
        const GridEntry* entry = &grid.entries[cell & GRID_FIRST];
        const int        count = static_cast<int>((cell >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1;
        for (int k = 0; k < count; k++, entry++)
        {
            if (!(entry->style & GRID_GLOW) && entry->style != 0)
            {
                return true;
            }
        }
    }
    return false;
}

// What's drawn beside the models reads the same probes (ambient::lightPoint), a read for each 16 units a frame at most:
// a burst of blood asks a few hundred times, all in one place.
struct PointRead
{
    int       frame{-1};
    int       key[3]{};
    bool      found{false};
    glm::vec3 level{0.f};
};
constexpr za::SizeT POINT_READS     = 256; // (a power of two)
constexpr float     POINT_READ_SIZE = 16.f;
PointRead           pointReads[POINT_READS];

// One entity's reading, once a frame. `drawnLevel`, `drawnCube`: what it is lit by; off them by the part of a step (a
// probe coming into sight or going out of it) still fading, so that those don't pop either.
struct GridCached
{
    int       frame{-1};
    bool      valid{false};
    glm::vec3 point{0.f}, seenAt{0.f};
    za::SizeT cell{0};
    unsigned  seen{0u};
    GridRead  read;
    float     settings{-1.f};
    Cube      cube{};
    glm::vec3 fadeLevel{0.f};
    Cube      fadeCube{};
    glm::vec3 drawnLevel{0.f};
    Cube      drawnCube{};
    // questopt5-9: its open point as last found (openPoint of rawAt towards rawAnchor), and the frame `read` was last
    // read at `point` with `readKey` (gridReadKey): read again only when one of them changed
    bool      openOk{false};
    glm::vec3 rawAt{0.f}, rawAnchor{0.f}, openAt{0.f};
    int       readFrame{-1};
    unsigned  readKey{0u};
};

ankerl::unordered_dense::map<const entity_t*, GridCached> gridCache;

// questopt5-9: what an unstyled grid read depends on besides its spot and the corners seen (gridRead): light style 0's
// value, the lit liquids' knobs, the intensity and the probes' revision (modellight), as one key, taken once a frame
// (as gridLight reads once a frame). (A read of other styles is made each frame: Ironwail lerps the styles, so they
// move every frame.)
unsigned gridReadKeyValue = 0u; // seat-shared: the frame's light styles, one world
int      gridReadKeyFrame = -1; // seat-shared: the host frame it was taken in
int      gridAgainChecked = 0;  // seat-shared: r_perf_off 4096's reads compared (vr_model_light_grid_info prints them)
int      gridAgainBad     = 0;  // seat-shared: and those that differed

[[nodiscard]] unsigned gridReadKey()
{
    if (gridReadKeyFrame != host_framecount)
    {
        unsigned h = (2166136261u ^ static_cast<unsigned>(d_lightstylevalue[0])) * 16777619u;
        for (const GlowKnob& k : GLOW_KNOBS)
        {
            for (const float v : {k.strength->value, k.range->value})
            {
                unsigned bits;
                ZA_MEMCPY(&bits, &v, sizeof(bits));
                h = (h ^ bits) * 16777619u;
            }
        }
        h = (h ^ grid.glowLooks) * 16777619u; // (the liquids' looks)
        unsigned bits;
        ZA_MEMCPY(&bits, &vr_model_light_grid_intensity.value, sizeof(bits));
        h                = (h ^ relight.revision) * 16777619u; // (modellight: the probes gathered again, fading)
        gridReadKeyValue = (h ^ bits) * 16777619u;
        gridReadKeyFrame = host_framecount;
    }
    return gridReadKeyValue;
}
Eviction        gridEviction;
const qmodel_t* gridCacheWorld      = nullptr;
int             gridCacheGeneration = -1;
float           gridCacheCell       = 0.f; // (another spacing: the entries' cells are other cells)

// Where a model reads the light: its origin (VR_AliasLightOrigin: a climbing hand's as if not moved for looks) at the
// middle of its height; held weapons and hands at their origin, what's round them being a hand's width away.
[[nodiscard]] glm::vec3 gridPoint(const entity_t* e, bool view, GridCached* keep = nullptr)
{
    float origin[3];
    VR_AliasLightOrigin(e, origin);
    glm::vec3 at{origin[0], origin[1], origin[2]};
    glm::vec3 anchor = geom::vec(r_refdef.vieworg);
    if (!view)
    {
        anchor = at + glm::vec3{0.f, 0.f, 8.f};
        at.z += (e->model->mins[2] + e->model->maxs[2]) * 0.5f;
    }
    if (!keep) // (questopt5-9: an entity's kept, the world's leaves the same while its cache is: r_perf_off 1024 anew)
    {
        return openPoint(at, anchor);
    }
    if (!keep->openOk || at != keep->rawAt || anchor != keep->rawAnchor || (r_perf_mask & 1024))
    {
        keep->rawAt     = at;
        keep->rawAnchor = anchor;
        keep->openAt    = openPoint(at, anchor);
        keep->openOk    = true;
    }
    return keep->openAt;
}

// The entity's light from the grid this frame; null when the grid is off or has nothing for it (the old way, then).
void gridCacheWorldCheck();
void gridAdvance(const entity_t* e, GridCached& c, bool mayCheck);
bool gridTakeAhead(const entity_t* e, GridCached& c);

[[nodiscard]] const GridCached* gridLight(const entity_t* e)
{
    if (vr_model_light_grid.value == 0.f || !cl.worldmodel || !cl.worldmodel->lightdata || !e || !e->model ||
        (e->model->flags & MOD_FBRIGHTHACK) || !gridReady())
    {
        return nullptr;
    }
    gridCacheWorldCheck();

    GridCached* entry = &gridCache[e];
    if (entry->frame == host_framecount)
    {
        return entry->valid ? entry : nullptr;
    }
    if (!gridTakeAhead(e, *entry))
    {
        gridAdvance(e, *entry, true);
    }

    const za::SizeT before = gridCache.size();
    evictStale(gridCache, 2048, 100, host_framecount, gridEviction);
    if (gridCache.size() != before)
    {
        entry = &gridCache.find(e)->second;
    }
    return entry->valid ? entry : nullptr;
}

// The entries made for another world (or grid spacing) dropped: gridLight's, and gridPrepBegin's before the pool.
void gridCacheWorldCheck()
{
    if (cl.worldmodel != gridCacheWorld || worldGeneration() != gridCacheGeneration || grid.cell != gridCacheCell)
    {
        gridCacheCell = grid.cell;
        gridCache.clear();
        gridCache.reserve(128);
        gridEviction        = {};
        gridCacheWorld      = cl.worldmodel;
        gridCacheGeneration = worldGeneration();
    }
}

// gridLight's step for one entity: its entry `c` (not this frame's yet) read for this frame. Reads only `e`, the view,
// the grid, the world and the frame's light styles; writes only `c` (run ahead on the job pool: aliasprep, `mayCheck`
// false: r_perf_off 4096's check counts as it goes, so it runs here only).
void gridAdvance(const entity_t* e, GridCached& c, bool mayCheck)
{
    {
        const bool      view = e == &cl.viewent || VR_IsViewEntity(e);
        const glm::vec3 p    = gridPoint(e, view, &c);
        // questopt5-9: read at the same point the frame before, its light styles and knobs as they were: the same
        // spot, corners seen (that frame's test of them stands) and read, so no step and nothing to keep; only the
        // fades below go on (r_perf_off 1024: read anew)
        const int      lastFrame = c.frame;
        const unsigned readKey   = gridReadKey();
        const bool again = c.valid && c.readFrame == lastFrame && lastFrame == host_framecount - 1 && p == c.point &&
                           readKey == c.readKey && !(r_perf_mask & 1024) &&
                           c.settings == lighting::ambientFloor() * 4096.f + vr_model_ambient_contrast.value * 16.f +
                                             lighting::lightContrast() + lighting::capKey() * 65536.f;
        c.frame          = host_framecount;
        const bool       check  = mayCheck && again && (r_perf_mask & 4096); // (r_perf_off 4096: read anew, compared)
        const GridCached before = check ? c : GridCached{};
        if (again && !check)
        {
            c.readFrame = host_framecount;
        }
        else
        {
            const GridSpot  spot     = gridSpot(p);
            const za::SizeT cell     = grid.index(spot.x, spot.y, spot.z);
            const bool      clear    = (grid.cells.at(spot.x, spot.y, spot.z) & GRID_CLEAR) != 0u;
            const bool      sameCell = c.valid && cell == c.cell;
            unsigned        seen     = c.seen;
            if (!sameCell || (!clear && glm::distance(p, c.seenAt) > GRID_MASK_MOVE))
            {
                seen     = gridSeen(spot, p);
                c.seenAt = p;
            }

            GridRead   read;
            const bool teleported = c.valid && glm::distance(p, c.point) > GRID_TELEPORT;
            bool       styled     = true;
            const bool readable   = gridRead(spot, seen, read, true, &styled);
            if (readable)
            {
                // A step in what is read: from one set of corners to another. A step into another clear cell is none:
                // the two cells share the corners that count there.
                const bool  stepped  = c.valid && !teleported &&
                                       (sameCell ? seen != c.seen : !(clear && (grid.cellAt(c.cell) & GRID_CLEAR)));
                const float settings = lighting::ambientFloor() * 4096.f + vr_model_ambient_contrast.value * 16.f +
                                       lighting::lightContrast() + lighting::capKey() * 65536.f;
                if (!c.valid || settings != c.settings || ZA_MEMCMP(&read, &c.read, sizeof(GridRead)) != 0)
                {
                    Cube faces{};
                    for (int f = 0; f < 6; f++)
                    {
                        faces[f] = read.faces[f];
                        lighting::lightCurve(&faces[f].x);
                    }
                    ratiosFromFaces(faces, c.cube);
                    c.settings = settings;
                }
                if (stepped)
                {
                    c.fadeLevel = c.drawnLevel - read.level;
                    for (int f = 0; f < 6; f++)
                    {
                        c.fadeCube[f] = c.drawnCube[f] - c.cube[f];
                    }
                }
                else if (!c.valid || teleported)
                {
                    c.fadeLevel = glm::vec3{0.f};
                    for (glm::vec3& f : c.fadeCube)
                    {
                        f = glm::vec3{0.f};
                    }
                }
                c.read      = read;
                c.seen      = seen;
                c.cell      = cell;
                c.point     = p;
                c.valid     = true;
                c.readFrame = styled ? -1 : host_framecount; // (a styled read: read again each frame)
                c.readKey   = readKey;
            }
        } // (read anew)
        if (check)
        {
            gridAgainChecked++;
            const bool same = c.point == before.point && c.seenAt == before.seenAt && c.cell == before.cell &&
                              c.seen == before.seen && c.settings == before.settings &&
                              ZA_MEMCMP(&c.read, &before.read, sizeof(GridRead)) == 0 &&
                              ZA_MEMCMP(&c.cube, &before.cube, sizeof(Cube)) == 0 && c.fadeLevel == before.fadeLevel &&
                              ZA_MEMCMP(&c.fadeCube, &before.fadeCube, sizeof(Cube)) == 0;
            if (!same && gridAgainBad++ < 8)
            {
                Con_Printf("light grid check: %s read again differs\n", e->model->name);
            }
        }
        // (None in sight, the point in a wall's corner: the light it last had, or the old way if it has none.)
        if (c.valid)
        {
            const float fade = za::exp(-static_cast<float>(host_frametime) * EASE_RATE);
            c.fadeLevel *= fade;
            c.drawnLevel = c.read.level + c.fadeLevel;
            for (int f = 0; f < 6; f++)
            {
                c.fadeCube[f] *= fade;
                c.drawnCube[f] = c.cube[f] + c.fadeCube[f];
            }
        }
    }
}

// aliaspool (vr_alias_jobs): an entity's grid reading run ahead on the job pool from its entry then (startFrame: that
// entry's frame), from where it reads (at, anchor: gridPoint's); taken when gridLight is called for it unchanged
struct GridAhead
{
    bool       ok{false};
    int        startFrame{-1};
    glm::vec3  at{0.f}, anchor{0.f};
    GridCached state;
};
struct GridAheadScratch
{
    za::Vector<GridAhead> ahead; // by the R_DrawAliasModels list's order (aliasprep's slots)
    auto                  members()
    {
        return qvr::mem::list(ahead);
    }
};
mem::Scratch<GridAheadScratch> gridAheadScratch{
    "light grid ahead"}; // seat-shared: one R_DrawAliasModels list at a time (main thread)

// Where e reads the grid from (gridPoint's at and anchor, before the open point)
void gridFrom(const entity_t* e, glm::vec3& at, glm::vec3& anchor)
{
    float origin[3];
    VR_AliasLightOrigin(e, origin);
    at     = glm::vec3{origin[0], origin[1], origin[2]};
    anchor = geom::vec(r_refdef.vieworg);
}

bool gridTakeAhead(const entity_t* e, GridCached& c)
{
    za::Vector<GridAhead>& ahead = gridAheadScratch.ahead;
    const int              slot  = aliasprep::slotOf(e);
    if (slot < 0 || static_cast<za::SizeT>(slot) >= ahead.size())
    {
        return false;
    }
    GridAhead& a = ahead[static_cast<za::SizeT>(slot)];
    glm::vec3  at, anchor;
    gridFrom(e, at, anchor);
    if (!a.ok || a.startFrame != c.frame || at != a.at || anchor != a.anchor)
    {
        return false;
    }
    a.ok = false;
    if (aliasprep::checking())
    {
        gridAdvance(e, c, true);
        const GridCached& k = a.state;
        aliasprep::checked(aliasprep::Part::Grid,
                           c.frame == k.frame && c.valid == k.valid && c.point == k.point && c.seenAt == k.seenAt &&
                               c.cell == k.cell && c.seen == k.seen && c.settings == k.settings &&
                               ZA_MEMCMP(&c.read, &k.read, sizeof(GridRead)) == 0 &&
                               ZA_MEMCMP(&c.cube, &k.cube, sizeof(Cube)) == 0 && c.fadeLevel == k.fadeLevel &&
                               ZA_MEMCMP(&c.fadeCube, &k.fadeCube, sizeof(Cube)) == 0 && c.drawnLevel == k.drawnLevel &&
                               ZA_MEMCMP(&c.drawnCube, &k.drawnCube, sizeof(Cube)) == 0 && c.openOk == k.openOk &&
                               c.rawAt == k.rawAt && c.rawAnchor == k.rawAnchor && c.openAt == k.openAt &&
                               c.readFrame == k.readFrame && c.readKey == k.readKey);
        return true;
    }
    c = a.state;
    aliasprep::taken(aliasprep::Part::Grid);
    return true;
}

// Show Light Probes (vr_model_light_grid_show): each probe within GRID_SHOW_REACH of `at` as a cross, the colour white
// paint has under what a model there would be lit by (its styles as they are now, the intensity and the world's curve:
// full light is white), hidden behind what is in front of it. Then the model looked at, or else the nearest: a line
// from where it reads to each of the eight corners it reads, as thick as that corner's say and the corner's colour (one
// it can't see: thin and red), and a dot there in the colour it reads. Compare a cross with the floor beside it. The
// count of crosses drawn (the test's).
constexpr float GRID_SHOW_REACH = 256.f;
constexpr float GRID_SHOW_CROSS = 2.5f;  // half a cross's arm
constexpr float GRID_SHOW_LOOK  = 48.f;  // a model this near the line of sight is the one looked at
constexpr float GRID_SHOW_MODEL = 768.f; // or the nearest within this

[[nodiscard]] glm::vec4 gridShowColour(glm::vec3 light)
{
    lighting::lightCurve(&light.x);
    return glm::vec4{glm::min(light / 128.f, glm::vec3{1.f}), 1.f};
}

// A probe's own light, what a model right on it would read.
[[nodiscard]] bool gridProbeColour(int x, int y, int z, glm::vec4& out)
{
    GridRead read;
    if ((grid.cells.at(x, y, z) & GRID_FIRST) == GRID_FIRST || !gridRead(GridSpot{x, y, z, glm::vec3{0.f}}, 1u, read, false))
    {
        return false;
    }
    out = gridShowColour(read.level);
    return true;
}

za::SizeT gridShowProbes(const glm::vec3& at)
{
    za::SizeT      drawn  = 0;
    const GridSpot centre = gridSpot(at);
    const int      reach  = static_cast<int>(glm::ceil(GRID_SHOW_REACH / grid.cell));
    for (int z = za::max(centre.z - reach, 0); z <= za::min(centre.z + reach + 1, grid.size[2] - 2); z++)
    {
        for (int y = za::max(centre.y - reach, 0); y <= za::min(centre.y + reach + 1, grid.size[1] - 2); y++)
        {
            for (int x = za::max(centre.x - reach, 0); x <= za::min(centre.x + reach + 1, grid.size[0] - 2); x++)
            {
                const glm::vec3 p = grid.point(x, y, z);
                glm::vec4       colour;
                if (glm::distance(p, at) > GRID_SHOW_REACH || !gridProbeColour(x, y, z, colour))
                {
                    continue;
                }
                for (int axis = 0; axis < 3; axis++)
                {
                    glm::vec3 arm{0.f};
                    arm[axis] = GRID_SHOW_CROSS;
                    lines::sceneLine(p - arm, p + arm, 1.f, colour, colour);
                }
                drawn++;
            }
        }
    }
    return drawn;
}

// The model looked at from `at` along `forward`, or else the nearest; null when there's none.
[[nodiscard]] const entity_t* gridShowModel(const glm::vec3& at, const glm::vec3& forward)
{
    const entity_t* looked   = nullptr;
    const entity_t* nearest  = nullptr;
    float           lookedBy = GRID_SHOW_LOOK, nearestBy = GRID_SHOW_MODEL;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e->model->type != mod_alias || (e->model->flags & MOD_FBRIGHTHACK) || e == &cl.viewent ||
            VR_IsViewEntity(e))
        {
            continue;
        }
        const glm::vec3 to    = gridPoint(e, false) - at;
        const float     along = glm::dot(to, forward);
        const float     off   = glm::length(to - forward * along);
        if (along > 0.f && off < lookedBy)
        {
            lookedBy = off;
            looked   = e;
        }
        if (glm::length(to) < nearestBy)
        {
            nearestBy = glm::length(to);
            nearest   = e;
        }
    }
    return looked ? looked : nearest;
}

void gridShowModelProbes(const entity_t* e)
{
    const glm::vec3 p    = gridPoint(e, false);
    const GridSpot  spot = gridSpot(p);
    const unsigned  seen = gridSeen(spot, p);
    const glm::vec4 unseen{1.f, 0.1f, 0.1f, 0.8f};
    for (int c = 0; c < 8; c++)
    {
        const int x = spot.x + (c & 1), y = spot.y + ((c >> 1) & 1), z = spot.z + (c >> 2);
        glm::vec4 colour;
        if ((grid.cells.at(x, y, z) & GRID_FIRST) == GRID_FIRST)
        {
            continue;
        }
        if ((seen & (1u << c)) && x + 1 < grid.size[0] && y + 1 < grid.size[1] && z + 1 < grid.size[2] &&
            gridProbeColour(x, y, z, colour))
        {
            lines::line(p, grid.point(x, y, z), 0.2f + 1.3f * spot.weight(c), colour, colour);
        }
        else
        {
            lines::line(p, grid.point(x, y, z), 0.2f, unseen, unseen);
        }
    }
    GridRead read;
    if (gridRead(spot, seen, read, false))
    {
        lines::point(p, 5.f, gridShowColour(read.level));
    }
}

// vr_model_light_grid_info: what the map's grid holds; the light read at the view.
void gridInfo_f()
{
    // questopt5-9 (r_perf_off 4096): the models' reads at the same point as the frame before, read anew and compared
    Con_Printf("model light grid check: %d reads again compared, %d differ\n", gridAgainChecked, gridAgainBad);
    gridAgainChecked = gridAgainBad = 0;
    if (!cl.worldmodel || !gridReady())
    {
        Con_Printf("model light grid: none (no lit world)\n");
        return;
    }
    Con_Printf("model light grid: %d x %d x %d cells of %.0f, %zu probes (%zu with more than one light style), %zu clear cells, %.1f MB, built in %.0f ms\n",
               grid.size[0],
               grid.size[1],
               grid.size[2],
               grid.cell,
               static_cast<za::SizeT>(grid.probes),
               static_cast<za::SizeT>(grid.styledProbes),
               static_cast<za::SizeT>(grid.clearCells),
               static_cast<double>(grid.bytes()) / 1048576.0,
               grid.buildMs);
    Con_Printf("model light grid: lit liquids in reach of %zu probes (lava), %zu (slime), %zu (teleporter); %zu entries\n",
               static_cast<za::SizeT>(grid.glowProbes[0]),
               static_cast<za::SizeT>(grid.glowProbes[1]),
               static_cast<za::SizeT>(grid.glowProbes[2]),
               static_cast<za::SizeT>(grid.entries.size()));
    Con_Printf("model light grid: contents hash %016llx (key %016llx)\n", gridHash(), grid.builtKey);
    for (const auto& [tx, colour] : grid.glowColours)
    {
        Con_Printf("model light grid: liquid %s lights %.0f %.0f %.0f\n",
                   tx ? tx->name : "?",
                   colour.r,
                   colour.g,
                   colour.b);
    }

    // At the view (the eye: a model's middle, about): the grid's level with and without the liquids, the floor's.
    {
        const glm::vec3 eye  = geom::vec(r_refdef.vieworg);
        const GridSpot  spot = gridSpot(eye);
        const unsigned  seen = gridSeen(spot, eye);
        GridRead        read;
        if (gridRead(spot, seen, read, false))
        {
            glm::vec3                    baked{0.f};
            float                        total = 0.f;
            const za::Array<unsigned, 8> cells = spot.corners();
            for (int c = 0; c < 8; c++)
            {
                const unsigned cell = cells[static_cast<za::SizeT>(c)];
                if (!(seen & (1u << c)) || (cell & GRID_FIRST) == GRID_FIRST || spot.weight(c) <= 0.f)
                {
                    continue;
                }
                total += spot.weight(c);
                const GridEntry* entry = &grid.entries[cell & GRID_FIRST];
                const int        count = static_cast<int>((cell >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1;
                for (int k = 0; k < count; k++)
                {
                    if (!(entry[k].style & GRID_GLOW))
                    {
                        baked += glm::vec3{entry[k].level[0], entry[k].level[1], entry[k].level[2]} * spot.weight(c) *
                                 (static_cast<float>(d_lightstylevalue[entry[k].style]) / (256.f * GRID_FIXED));
                    }
                }
            }
            baked *= za::max(vr_model_light_grid_intensity.value, 0.f) / za::max(total, 1e-4f);
            vec3_t       v{eye.x, eye.y, eye.z};
            lightcache_t floorCache{};
            (void)R_LightPoint(v, 0.f, &floorCache);
            const glm::vec3 floorLight{lightcolor[0], lightcolor[1], lightcolor[2]};
            glm::vec3       drawn = read.level;
            lighting::lightCurve(&drawn.x);
            Con_Printf("model light grid: at the view: baked %.0f %.0f %.0f, with liquids %.0f %.0f %.0f, drawn %.0f %.0f %.0f; the floor's %.0f %.0f %.0f\n",
                       baked.r,
                       baked.g,
                       baked.b,
                       read.level.r,
                       read.level.g,
                       read.level.b,
                       drawn.r,
                       drawn.g,
                       drawn.b,
                       floorLight.r,
                       floorLight.g,
                       floorLight.b);
        }
    }

    // The model looked at (or the nearest), and every probe just over a floor: what a model reads, drawn, against the
    // floor under it, drawn: is the probes' light on a par with the world's?
    {
        const auto drawnFloor = [](const glm::vec3& at)
        {
            vec3_t       v{at.x, at.y, at.z};
            lightcache_t cache{};
            (void)R_LightPoint(v, 0.f, &cache);
            glm::vec3 light{lightcolor[0], lightcolor[1], lightcolor[2]};
            lighting::lightCurve(&light.x);
            return light;
        };
        const glm::vec3 eye = geom::vec(r_refdef.vieworg);
        if (const entity_t* e = gridShowModel(eye, geom::vec(vpn)))
        {
            const glm::vec3 p    = gridPoint(e, false);
            const GridSpot  spot = gridSpot(p);
            GridRead        read;
            if (gridRead(spot, gridSeen(spot, p), read, false))
            {
                lighting::lightCurve(&read.level.x);
                const glm::vec3 under = drawnFloor(geom::vec(e->origin));
                Con_Printf("model light grid: %s reads %.0f %.0f %.0f drawn; the floor under it %.0f %.0f %.0f drawn\n",
                           e->model->name,
                           read.level.r,
                           read.level.g,
                           read.level.b,
                           under.r,
                           under.g,
                           under.b);
            }
        }
        constexpr float OVER_FLOOR = 64.f;
        float           gridSum = 0.f, floorSum = 0.f;
        int             spots = 0, dimmer = 0, brighter = 0;
        for (int z = 0; z + 1 < grid.size[2]; z++)
        {
            for (int y = 0; y + 1 < grid.size[1]; y++)
            {
                for (int x = 0; x + 1 < grid.size[0]; x++)
                {
                    const glm::vec3 p = grid.point(x, y, z);
                    GridRead        read;
                    if ((grid.cells.at(x, y, z) & GRID_FIRST) == GRID_FIRST ||
                        worldtrace::line(p, p - glm::vec3{0.f, 0.f, OVER_FLOOR}) >= 1.f ||
                        !gridRead(GridSpot{x, y, z, glm::vec3{0.f}}, 1u, read, false))
                    {
                        continue;
                    }
                    lighting::lightCurve(&read.level.x);
                    const float     at    = (read.level.r + read.level.g + read.level.b) / 3.f;
                    const glm::vec3 under = drawnFloor(p);
                    const float     below = (under.r + under.g + under.b) / 3.f;
                    gridSum += at;
                    floorSum += below;
                    spots++;
                    dimmer += at < below * 0.7f ? 1 : 0;
                    brighter += at > below * 1.3f ? 1 : 0;
                }
            }
        }
        Con_Printf("model light grid: at %d probes over a floor, drawn: the probes' mean %.1f, the floors' %.1f; %d probes under 0.7 of their floor, %d over 1.3\n",
                   spots,
                   gridSum / static_cast<float>(za::max(spots, 1)),
                   floorSum / static_cast<float>(za::max(spots, 1)),
                   dimmer,
                   brighter);
    }

    // Thin walls: at the middle of each cell with something in it, how much light the probes out of sight would add.
    int       spots = 0, kept = 0;
    float     worst = 0.f;
    glm::vec3 worstAt{0.f};
    for (int z = 0; z + 1 < grid.size[2]; z++)
    {
        for (int y = 0; y + 1 < grid.size[1]; y++)
        {
            for (int x = 0; x + 1 < grid.size[0]; x++)
            {
                if (grid.cells.at(x, y, z) & GRID_CLEAR)
                {
                    continue;
                }
                const glm::vec3 p = grid.point(x, y, z) + glm::vec3{grid.cell * 0.5f};
                if (solid(p))
                {
                    continue;
                }
                const GridSpot spot = gridSpot(p);
                GridRead       inSight, all;
                if (!gridRead(spot, gridSeen(spot, p), inSight) || !gridRead(spot, 255u, all))
                {
                    continue;
                }
                spots++;
                lighting::lightCurve(&inSight.level.x);
                lighting::lightCurve(&all.level.x);
                const float more = luma(all.level) - luma(inSight.level);
                kept += more > 16.f ? 1 : 0;
                if (more > worst)
                {
                    worst   = more;
                    worstAt = p;
                }
            }
        }
    }
    Con_Printf("model light grid: %d cells with walls in them; the probes out of sight would add over 16 drawn light at %d, %.0f at worst, at %.0f %.0f %.0f\n",
               spots,
               kept,
               worst,
               worstAt.x,
               worstAt.y,
               worstAt.z);

    // What a model's reading costs: every cell's middle, with its lines where it has walls.
    const za::Clock clock;
    int             reads   = 0;
    float           readSum = 0.f;
    for (int z = 0; z + 1 < grid.size[2]; z += 3)
    {
        for (int y = 0; y + 1 < grid.size[1]; y += 3)
        {
            for (int x = 0; x + 1 < grid.size[0]; x += 3)
            {
                const glm::vec3 p    = grid.point(x, y, z) + glm::vec3{grid.cell * 0.5f};
                const GridSpot  spot = gridSpot(p);
                GridRead        read;
                if (gridRead(spot, gridSeen(spot, p), read))
                {
                    Cube faces{};
                    for (int f = 0; f < 6; f++)
                    {
                        faces[f] = read.faces[f];
                        lighting::lightCurve(&faces[f].x);
                    }
                    Cube cube{};
                    ratiosFromFaces(faces, cube);
                    readSum += cube[0].r;
                    reads++;
                }
            }
        }
    }
    Con_Printf("model light grid: a model's reading %.2f us (of %d; checksum %.0f), its own rays %.1f us (of %lld)\n",
               static_cast<double>(clock.getElapsedTime().asMicroseconds()) / za::max(reads, 1),
               reads,
               static_cast<double>(readSum),
               samplesTaken ? sampleSeconds * 1e6 / static_cast<double>(samplesTaken) : 0.0,
               samplesTaken);

    // Light styles: the first probe with an animated style that gives it some light, as it is read now (run it a few
    // frames apart to see it move).
    for (za::SizeT i = 0; i < grid.cellCount(); i++)
    {
        const unsigned   cell  = grid.cellAt(i);
        const GridEntry* entry = (cell & GRID_FIRST) != GRID_FIRST ? &grid.entries[cell & GRID_FIRST] : nullptr;
        if (entry && ((cell >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) != 0u && !(entry[1].style & GRID_GLOW) &&
            entry[1].level[0] >= 16.f * GRID_FIXED && d_lightstylevalue[entry[1].style] != 0)
        {
            const float now = (static_cast<float>(entry[0].level[0]) * static_cast<float>(d_lightstylevalue[entry[0].style]) +
                               static_cast<float>(entry[1].level[0]) *
                                   static_cast<float>(d_lightstylevalue[entry[1].style])) /
                              (256.f * GRID_FIXED);
            Con_Printf("model light grid: a probe's styles %d %d, their values now %d %d, its light now %.1f\n",
                       entry[0].style,
                       entry[1].style,
                       d_lightstylevalue[entry[0].style],
                       d_lightstylevalue[entry[1].style],
                       now);
            break;
        }
    }
}

// vr_model_light_walk <x0 y0 z0> <x1 y1 z1>: the light a model would have walking that line, the floor's under it (the
// old way) and the grid's, both drawn (lighting::lightCurve): the largest change in a 4-unit step, the verdict line
// last (a seam shows as a step in the floor's).
void gridWalk_f()
{
    if (Cmd_Argc() < 7 || !cl.worldmodel || !gridReady())
    {
        Con_Printf("vr_model_light_walk <x0 y0 z0> <x1 y1 z1>\n");
        return;
    }
    const glm::vec3 a{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    const glm::vec3 b{Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6))};
    constexpr float WALK_STEP = 4.f;
    const int       steps     = za::max(1, static_cast<int>(glm::distance(a, b) / WALK_STEP));
    float           lastFloor = -1.f, lastGrid = -1.f, jumpFloor = 0.f, jumpGrid = 0.f, loFloor = 1e9f, hiFloor = 0.f,
                    loGrid = 1e9f, hiGrid = 0.f;
    for (int i = 0; i <= steps; i++)
    {
        const glm::vec3 p     = glm::mix(a, b, static_cast<float>(i) / static_cast<float>(steps));
        lightcache_t    cache = {};
        vec3_t          v{p.x, p.y, p.z};
        R_LightPoint(v, 0.f, &cache);
        float floorLight[3] = {lightcolor[0], lightcolor[1], lightcolor[2]};
        lighting::lightCurve(floorLight);
        const GridSpot spot = gridSpot(p);
        GridRead       read;
        if (!gridRead(spot, gridSeen(spot, p), read))
        {
            continue;
        }
        lighting::lightCurve(&read.level.x);
        const float f = luma(glm::vec3{floorLight[0], floorLight[1], floorLight[2]});
        const float g = luma(read.level);
        jumpFloor     = lastFloor >= 0.f ? za::max(jumpFloor, glm::abs(f - lastFloor)) : 0.f;
        jumpGrid      = lastGrid >= 0.f ? za::max(jumpGrid, glm::abs(g - lastGrid)) : 0.f;
        lastFloor     = f;
        lastGrid      = g;
        loFloor       = za::min(loFloor, f);
        hiFloor       = za::max(hiFloor, f);
        loGrid        = za::min(loGrid, g);
        hiGrid        = za::max(hiGrid, g);
    }
    Con_Printf("model light walk: floor %.0f..%.0f step %.1f, grid %.0f..%.0f step %.1f (drawn light, 128 full)\n",
               loFloor,
               hiFloor,
               jumpFloor,
               loGrid,
               hiGrid,
               jumpGrid);
}

} // namespace

unsigned long long ambient::lightKey(const qmodel_t* world)
{
    return lightKeyOf(world);
}

bool ambient::gridPrepBegin(za::SizeT count)
{
    za::Vector<GridAhead>& ahead = gridAheadScratch.ahead;
    ahead.clear();
    if (vr_model_light_grid.value == 0.f || !cl.worldmodel || !cl.worldmodel->lightdata || !gridReady() ||
        (r_perf_mask & 4096))
    {
        return false; // (off; or r_perf_off 4096's check, which counts as it goes)
    }
    gridCacheWorldCheck(); // (what gridLight does first, on the main thread)
    (void)gridReadKey();   // (taken once a frame)
    ahead.resize(count);
    return true;
}

void ambient::gridPrepEntity(za::SizeT slot, const entity_t* e)
{
    GridAhead& a = gridAheadScratch.ahead[slot];
    a.ok         = false;
    if (!e || !e->model || (e->model->flags & MOD_FBRIGHTHACK))
    {
        return;
    }
    const auto found = gridCache.find(e); // (read only: the main thread waits at the join)
    a.state          = found != gridCache.end() ? found->second : GridCached{};
    a.startFrame     = a.state.frame;
    if (a.startFrame == host_framecount)
    {
        return;
    }
    gridFrom(e, a.at, a.anchor);
    gridAdvance(e, a.state, false);
    a.ok = true;
}

namespace
{

// vr_model_ambient_show [1]: the cubes of the models nearest the view (1: not the held ones or the body; tuning).
void show_f()
{
    struct Near
    {
        float           dist;
        const entity_t* e;
        const Cached*   c;
    };
    za::Vector<Near> nearest;
    const glm::vec3  eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    for (const auto& [e, c] : cache)
    {
        if (c.tracedAt >= 0.0 && c.frame >= host_framecount - 2 && (Cmd_Argc() < 2 || !VR_IsViewEntity(e)))
        {
            nearest.pushBack({glm::distance(eye, c.samplePos), e, &c});
        }
    }
    za::quickSort(nearest.begin(), nearest.end(), [](const Near& a, const Near& b) { return a.dist < b.dist; });
    Con_Printf("AMB %lld samples, %.1f us each (%d rays), %d entities cached\n",
               samplesTaken,
               samplesTaken ? sampleSeconds * 1e6 / static_cast<double>(samplesTaken) : 0.0,
               NUM_RAYS,
               static_cast<int>(cache.size()));
    static constexpr const char* names[6] = {"+X", "-X", "+Y", "-Y", "+Z", "-Z"};
    for (za::SizeT i = 0; i < nearest.size() && i < 6; i++)
    {
        const Cached& c = *nearest[i].c;
        Con_Printf("AMB %s at %.0f %.0f %.0f (%.0f away):",
                   nearest[i].e->model ? nearest[i].e->model->name : "?",
                   c.samplePos.x,
                   c.samplePos.y,
                   c.samplePos.z,
                   nearest[i].dist);
        for (int f = 0; f < 6; f++)
        {
            Con_Printf(" %s %.2f %.2f %.2f", names[f], c.cube[f].r, c.cube[f].g, c.cube[f].b);
        }
        Con_Printf("\n");
    }
}

} // namespace

namespace
{
bool showCommandRegistered = false; // (vr_model_ambient_show: registered on the first call)
} // namespace

void ambient::entityCube(const entity_t* e, const float modelMatrix[16], const void* aliashdr, bool enabled, float out[6][4])
{
    setOff(out);
    if (!showCommandRegistered) // a tuning command (no init hook of its own)
    {
        showCommandRegistered = true;
        Cmd_AddCommand("vr_model_ambient_show", show_f);
    }
    if (!enabled || vr_model_ambient_dir.value == 0.f || !cl.worldmodel || !cl.worldmodel->lightdata || !e ||
        !e->model || (e->model->flags & MOD_FBRIGHTHACK))
    {
        return;
    }
    if (const GridCached* lit = gridLight(e))
    {
        for (int f = 0; f < 6; f++)
        {
            out[f][0] = lit->drawnCube[f].r;
            out[f][1] = lit->drawnCube[f].g;
            out[f][2] = lit->drawnCube[f].b;
        }
        // vr_model_light_grid_mix: 0 the map's lights' directional shading alone, 0.5 half of it under the whole cube
        // (as the rays below), 1 the cube alone.
        const float mix = za::clamp(vr_model_light_grid_mix.value, 0.f, 1.f);
        out[0][3]       = za::min(mix * 2.f, 1.f);
        out[1][3]       = 1.f - mix;
        return;
    }
    if (cl.worldmodel != loadedWorld ||
        worldGeneration() !=
            loadedGeneration) // the same model can hold another map: a map name loaded again (vr_relit_maps switched)
    {
        cache.clear();
        eviction         = {};
        loadedWorld      = cl.worldmodel;
        loadedGeneration = worldGeneration();
    }
    if (budgetFrame != host_framecount)
    {
        budgetFrame     = host_framecount;
        tracedThisFrame = 0;
        freshThisFrame  = 0;
    }

    Cached* entry = &cache[e];
    if (entry->frame != host_framecount)
    {
        Cached& c = *entry;
        QVR_PROFILE("model ambient");
        const bool      view   = e == &cl.viewent || VR_IsViewEntity(e);
        const glm::vec3 anchor = view ? geom::vec(r_refdef.vieworg)
                                      : glm::vec3{e->origin[0], e->origin[1], e->origin[2] + 8.f};
        const glm::vec3 center = modelCenter(e, modelMatrix, static_cast<const aliashdr_t*>(aliashdr));
        if (!c.openValid || center != c.centerAsked || anchor != c.anchorAsked)
        {
            c.centerAsked = center;
            c.anchorAsked = anchor;
            c.openAt      = openPoint(center, anchor);
            c.openValid   = true;
        }
        const glm::vec3 p     = c.openAt;
        const bool      fresh = c.tracedAt < 0.0;
        const float     moved = fresh ? 0.f : glm::distance(p, c.samplePos);
        // Staggered between entities, so that they don't all come due in the same frame.
        const double stagger = static_cast<double>(reinterpret_cast<za::UIntPtrT>(e) % 97) * 0.005;
        const bool   due     = fresh || moved > (view ? MOVE_UNITS_VIEW : MOVE_UNITS) ||
                               realtime - c.tracedAt > REFRESH_SECONDS + stagger;
        const bool allowed = fresh ? freshThisFrame < MAX_FRESH_PER_FRAME : view || tracedThisFrame < MAX_TRACED_PER_FRAME;
        bool reshade = false;
        if (due && !fresh && p == c.samplePos)
        {
            // Due by time alone, from the same point: the rays (the world's, which does not move) would hit
            // the same surfaces again, and their light is read as it is now anyway.
            c.tracedAt = realtime;
        }
        else if (due && allowed)
        {
            const za::Clock clock;
            if (fresh || moved > 128.f) // new, or teleported: no easing from where it was
            {
                traceProbe(p, c.current);
                c.currentShaded.valid = false;
                c.blend               = 1.f;
            }
            else
            {
                if (c.blend >= 0.5f) // mid-way the older of the two goes
                {
                    c.previous       = c.current;
                    c.previousShaded = c.currentShaded;
                }
                traceProbe(p, c.current);
                c.currentShaded.valid = false;
                c.blend               = 0.f;
            }
            sampleSeconds += static_cast<double>(clock.getElapsedTime().asMicroseconds()) / 1e6;
            samplesTaken++;
            c.samplePos = p;
            c.tracedAt  = realtime;
            (fresh ? freshThisFrame : tracedThisFrame)++;
            reshade = true;
        }
        if (c.tracedAt >= 0.0)
        {
            if (c.blend < 1.f)
            {
                c.blend = 1.f - (1.f - c.blend) * za::exp(-static_cast<float>(host_frametime) * EASE_RATE);
                c.blend = c.blend > 0.995f ? 1.f : c.blend;
                reshade = true;
            }
            // Flickering or switched lights: read every frame, in step with the world's.
            const float settings = lighting::ambientFloor() * 4096.f + vr_model_ambient_contrast.value * 16.f +
                                   lighting::lightContrast() +
                                   lighting::capKey() * 65536.f; // the settings shade() reads, as one number
            // (Each probe's shading is kept while its light styles hold still: easing only mixes them.)
            if (reshade || (c.current.animated && !shadeFresh(c.currentShaded, c.current)) ||
                (c.blend < 1.f && c.previous.animated) || settings != c.settings)
            {
                c.settings      = settings;
                const Cube& now = shadeMemo(c.currentShaded, c.current);
                za::copy(now, now + 6, c.cube); // (a Cube's six faces)
                if (c.blend < 1.f)
                {
                    const Cube& older = shadeMemo(c.previousShaded, c.previous);
                    for (int f = 0; f < 6; f++)
                    {
                        c.cube[f] = glm::mix(older[f], c.cube[f], c.blend);
                    }
                }
            }
        }
        c.frame = host_framecount;

        // Evict entities not drawn for a while (temporary entities come and go): at most once a frame (vr_evict.hpp).
        // `e` is still there (the eviction leaves the entities drawn this frame), but maybe not where it was: a dense
        // map's erase moves its last value into the erased slot.
        const za::SizeT before = cache.size();
        evictStale(cache, 2048, 100, host_framecount, eviction);
        if (cache.size() != before)
        {
            entry = &cache.find(e)->second;
        }
    }

    const Cached& c = *entry;
    if (c.tracedAt < 0.0)
    {
        return; // not traced yet (over this frame's budget): shaded as before
    }
    for (int f = 0; f < 6; f++)
    {
        out[f][0] = c.cube[f].r;
        out[f][1] = c.cube[f].g;
        out[f][2] = c.cube[f].b;
    }
    out[0][3] = 1.f;
    out[1][3] = 1.f - DIR_REPLACED;
}


extern "C" void VR_AliasAmbient(const entity_t* e, const float matrix[16], const void* aliashdr, int enabled, float out[24])
{
    ambient::entityCube(e, matrix, aliashdr, enabled != 0, reinterpret_cast<float (*)[4]>(out));
}

// R_AliasLightPoint: the model's light from the grid into `lightcolor` (R_LightPoint's units), nonzero; 0 for the old way.
extern "C" int VR_ModelLightGrid(const entity_t* e, float out[3])
{
    const GridCached* lit = gridLight(e);
    if (!lit)
    {
        return 0;
    }
    out[0] = lit->drawnLevel.r;
    out[1] = lit->drawnLevel.g;
    out[2] = lit->drawnLevel.b;
    return 1;
}

void ambient::gridDebugDraw(const glm::vec3& head)
{
    if (vr_model_light_grid_show.value == 0.f || !ambient::gridOn())
    {
        return;
    }
    (void)gridShowProbes(head);
    if (const entity_t* e = gridShowModel(head, geom::vec(vpn)))
    {
        gridShowModelProbes(e);
    }
}

bool ambient::gridOn()
{
    return vr_model_light_grid.value != 0.f && cl.worldmodel && cl.worldmodel->lightdata && gridReady();
}

bool ambient::gridLightAt(const glm::vec3& p, glm::vec3& out, bool* styled)
{
    const GridSpot spot = gridSpot(p);
    const unsigned seen = gridSeen(spot, p);
    GridRead       read;
    if (!gridRead(spot, seen, read, false))
    {
        return false;
    }
    out = read.level;
    if (styled)
    {
        *styled = gridStyled(spot, seen);
    }
    return true;
}

int ambient::lightPoint(const glm::vec3& p, lightcache_t& cache)
{
    if (gridOn())
    {
        const int      key[3] = {static_cast<int>(glm::floor(p.x / POINT_READ_SIZE)),
                                 static_cast<int>(glm::floor(p.y / POINT_READ_SIZE)),
                                 static_cast<int>(glm::floor(p.z / POINT_READ_SIZE))};
        const unsigned hash = (static_cast<unsigned>(key[0]) * 73856093u) ^
                              (static_cast<unsigned>(key[1]) * 19349663u) ^ (static_cast<unsigned>(key[2]) * 83492791u);
        PointRead&     read = pointReads[hash & (POINT_READS - 1)];
        if (read.frame != host_framecount || read.key[0] != key[0] || read.key[1] != key[1] || read.key[2] != key[2])
        {
            read.frame = host_framecount;
            za::copy(key, key + 3, read.key);
            read.found = gridLightAt(p, read.level);
        }
        if (read.found)
        {
            lightcolor[0] = read.level.r;
            lightcolor[1] = read.level.g;
            lightcolor[2] = read.level.b;
            return static_cast<int>((lightcolor[0] + lightcolor[1] + lightcolor[2]) * (1.f / 3.f));
        }
    }
    vec3_t v{p.x, p.y, p.z};
    return R_LightPoint(v, 0.f, &cache);
}

namespace
{

// vr_model_light_grid_test: on this map, the reads' sums and every knob; ends with its verdict line. (A development
// build's: it sets tuning constants, by the setter `tune` uses, and puts them back.)
#ifdef QVR_RELEASE
void gridTest_f()
{
    Con_Printf("vr_model_light_grid_test: a development build's\n");
}
#else
void setKnob(const Tunable& knob, float value)
{
    tunableSet(tunableIndex(knob.name), va("%g", static_cast<double>(value)));
}

void gridTest_f()
{
    static constexpr const char* GLOW_NAMES[GLOW_KINDS] = {"lava", "slime", "teleporter"};
    testkit::Tally               tally;
    const auto                   check = [&](bool ok, const char* what, double a, double b)
    {
        tally.check(ok);
        Con_Printf("light grid test: %s: %s (%.3f, %.3f)\n", ok ? "ok" : "FAIL", what, a, b);
    };
    if (!ambient::gridOn() || grid.probes == 0)
    {
        check(false, "the map has a grid", 0.0, 0.0);
        tally.verdict("light grid test");
        return;
    }
    Con_Printf("light grid test: %s, %zu probes, %zu entries, %zu lava, %zu slime, %zu teleporter\n",
               cl.worldmodel->name,
               static_cast<za::SizeT>(grid.probes),
               static_cast<za::SizeT>(grid.entries.size()),
               static_cast<za::SizeT>(grid.glowProbes[0]),
               static_cast<za::SizeT>(grid.glowProbes[1]),
               static_cast<za::SizeT>(grid.glowProbes[2]));

    // Spots over the map: the middles of cells with a reading.
    za::Vector<glm::vec3> spots;
    for (int z = 0; z + 1 < grid.size[2]; z += 2)
    {
        for (int y = 0; y + 1 < grid.size[1]; y += 3)
        {
            for (int x = 0; x + 1 < grid.size[0] && spots.size() < 2000; x += 3)
            {
                const glm::vec3 p    = grid.point(x, y, z) + glm::vec3{grid.cell * 0.5f};
                const GridSpot  spot = gridSpot(p);
                GridRead        read;
                if (!solid(p) && gridRead(spot, gridSeen(spot, p), read, false))
                {
                    spots.pushBack(p);
                }
            }
        }
    }
    check(!spots.empty(), "spots with a reading", static_cast<double>(spots.size()), 0.0);

    // What's drawn beside a model reads what the model there reads; cached in its cell within a frame; costs little.
    const za::Clock readClock;
    float           worst = 0.f;
    for (const glm::vec3& p : spots)
    {
        const GridSpot spot = gridSpot(p);
        GridRead       read;
        (void)gridRead(spot, gridSeen(spot, p), read);
        for (PointRead& r : pointReads)
        {
            r.frame = -1;
        }
        lightcache_t cache{};
        (void)ambient::lightPoint(p, cache);
        worst = za::max(worst, glm::distance(read.level, glm::vec3{lightcolor[0], lightcolor[1], lightcolor[2]}));
    }
    check(worst < 0.01f, "an effect's light = a model's there, largest difference", static_cast<double>(worst), 0.0);
    const double readUs = static_cast<double>(readClock.getElapsedTime().asMicroseconds()) /
                          za::max(static_cast<int>(spots.size()), 1);
    {
        for (PointRead& r : pointReads)
        {
            r.frame = -1;
        }
        lightcache_t    cache{};
        const glm::vec3 p = spots[0];
        const za::Clock clock;
        int             sum = 0;
        for (int i = 0; i < 10000; i++)
        {
            sum += ambient::lightPoint(p, cache);
        }
        Con_Printf("light grid test: both reads of a spot %.2f us; a cached read %.4f us (checksum %d)\n",
                   readUs,
                   static_cast<double>(clock.getElapsedTime().asMicroseconds()) / 10000.0,
                   sum);
    }

    // Overall intensity: the level, live; not the probes.
    {
        const float     was = vr_model_light_grid_intensity.value;
        const glm::vec3 p   = spots[spots.size() / 2];
        glm::vec3       one{0.f}, two{0.f};
        (void)ambient::gridLightAt(p, one);
        setKnob(vr_model_light_grid_intensity, was * 2.f);
        (void)ambient::gridLightAt(p, two);
        setKnob(vr_model_light_grid_intensity, was);
        check(glm::distance(one * 2.f, two) < 0.05f,
              "intensity x2 doubles the level",
              static_cast<double>(luma(one)),
              static_cast<double>(luma(two)));
    }

    // The mix: how the cube and the map's lights' directional shading share the model.
    const entity_t* entity = cl.viewent.model ? &cl.viewent : nullptr;
    for (int i = 1; !entity && i < cl.num_entities; i++)
    {
        const entity_t* e = &cl_entities[i];
        entity = e->model && e->model->type == mod_alias && !(e->model->flags & MOD_FBRIGHTHACK) ? e : nullptr;
    }
    if (entity && gridLight(entity))
    {
        const float was = vr_model_light_grid_mix.value;
        float       cube[6][4];
        const float mixes[3]    = {0.f, 0.5f, 1.f};
        const float wantCube[3] = {0.f, 1.f, 1.f};
        const float wantDir[3]  = {1.f, 0.5f, 0.f};
        for (int m = 0; m < 3; m++)
        {
            setKnob(vr_model_light_grid_mix, mixes[m]);
            ambient::entityCube(entity, nullptr, nullptr, true, cube);
            check(cube[0][3] == wantCube[m] && cube[1][3] == wantDir[m],
                  "the mix's cube and directional shares",
                  static_cast<double>(cube[0][3]),
                  static_cast<double>(cube[1][3]));
        }
        setKnob(vr_model_light_grid_mix, was);
    }
    else
    {
        Con_Printf("light grid test: no model to read the mix from (not counted)\n");
    }

    // The near weight: another grid at once, and the same one back. Nothing else changes.
    {
        const float              was     = vr_model_light_grid_near.value;
        const unsigned long long before  = gridHash();
        const za::SizeT          entries = grid.entries.size();
        setKnob(vr_model_light_grid_near, was * 0.25f);
        (void)ambient::gridOn();
        const unsigned long long nearer        = gridHash();
        const za::SizeT          entriesNearer = grid.entries.size();
        setKnob(vr_model_light_grid_near, was);
        (void)ambient::gridOn();
        check(nearer != before && entriesNearer == entries,
              "another near weight: new values, same entries",
              static_cast<double>(entriesNearer),
              static_cast<double>(entries));
        check(gridHash() == before, "the near weight put back: the same grid", 0.0, 0.0);
    }

    // The spacing: built again at once, without a reload, every probe still read; and the same grid back. Show Light
    // Probes draws what's there.
    {
        const float              was    = vr_model_light_grid_cell.value;
        const unsigned long long before = gridHash();
        const za::SizeT          probes = grid.probes;
        const float              cell   = grid.cell;
        const za::SizeT          shown  = gridShowProbes(spots[0]);
        setKnob(vr_model_light_grid_cell, cell * 2.f);
        (void)ambient::gridOn();
        const za::SizeT coarser      = grid.probes;
        const za::SizeT shownCoarser = gridShowProbes(spots[0]);
        check(grid.cell == cell * 2.f && coarser > 0u && coarser < probes,
              "twice the spacing: built again, fewer probes",
              static_cast<double>(coarser),
              static_cast<double>(probes));
        check(shown > 0u && shownCoarser > 0u && shownCoarser < shown,
              "Show Light Probes: fewer crosses at twice the spacing",
              static_cast<double>(shownCoarser),
              static_cast<double>(shown));
        GridRead       coarseRead;
        const GridSpot spot        = gridSpot(spots[0]);
        const bool     coarseReads = gridRead(spot, gridSeen(spot, spots[0]), coarseRead);
        check(coarseReads, "twice the spacing: a spot still reads", static_cast<double>(coarseRead.level.g), 0.0);
        setKnob(vr_model_light_grid_cell, was);
        (void)ambient::gridOn();
        check(grid.cell == cell && gridHash() == before,
              "the spacing put back: the same grid",
              static_cast<double>(grid.cell),
              static_cast<double>(cell));
    }

    // Off: the floor's, as R_LightPoint.
    {
        const float was = vr_model_light_grid.value;
        Cvar_SetValueQuick(&vr_model_light_grid, 0.f);
        vec3_t       v{spots[0].x, spots[0].y, spots[0].z};
        lightcache_t a{}, b{};
        const int    floorLight = R_LightPoint(v, 0.f, &a);
        check(ambient::lightPoint(spots[0], b) == floorLight,
              "vr_model_light_grid 0: effects read the floor",
              static_cast<double>(floorLight),
              0.0);
        Cvar_SetValueQuick(&vr_model_light_grid, was);
    }

    // Each kind of lit liquid, probe by probe (a probe's own place: only it is read).
    for (int kind = 0; kind < GLOW_KINDS; kind++)
    {
        if (grid.glowProbes[kind] == 0)
        {
            Con_Printf("light grid test: no %s here\n", GLOW_NAMES[kind]);
            continue;
        }
        const Tunable& strength    = *GLOW_KNOBS[kind].strength;
        const Tunable& range       = *GLOW_KNOBS[kind].range;
        const float    wasStrength = strength.value, wasRange = range.value;
        const float    testStrength = za::max(wasStrength, 0.5f);
        int            counted = 0, warmer = 0, linear = 0, rangeZero = 0, sideLit = 0;
        float          nearGlow = 0.f, farGlow = 0.f;
        int            nearCount = 0, farCount = 0;
        int            rays = 0, raysClear = 0;
        const auto     readAt = [](const GridSpot& spot, float s, const Tunable& knob)
        {
            setKnob(knob, s);
            GridRead r;
            (void)gridRead(spot, 1u, r);
            return r;
        };
        for (int z = 0; z + 1 < grid.size[2]; z++)
        {
            for (int y = 0; y + 1 < grid.size[1]; y++)
            {
                for (int x = 0; x + 1 < grid.size[0] && counted < 4000; x++)
                {
                    const unsigned cell = grid.cells.at(x, y, z);
                    if ((cell & GRID_FIRST) == GRID_FIRST)
                    {
                        continue;
                    }
                    const GridEntry* entry = &grid.entries[cell & GRID_FIRST];
                    const int        count = static_cast<int>((cell >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1;
                    const GridEntry* mine  = nullptr;
                    for (int k = 0; k < count; k++)
                    {
                        if ((entry[k].style & GRID_GLOW) && ((entry[k].style >> GRID_GLOW_KIND_SHIFT) & 7) == kind)
                        {
                            mine = &entry[k];
                        }
                    }
                    if (!mine)
                    {
                        continue;
                    }
                    counted++;
                    const glm::vec3 p = grid.point(x, y, z);
                    GridSpot        spot{};
                    spot.x      = x;
                    spot.y      = y;
                    spot.z      = z;
                    spot.across = glm::vec3{0.f};
                    setKnob(range, wasRange);
                    const GridRead  none  = readAt(spot, 0.f, strength);
                    const GridRead  some  = readAt(spot, testStrength, strength);
                    const GridRead  twice = readAt(spot, testStrength * 2.f, strength);
                    const glm::vec3 glow  = some.level - none.level;
                    setKnob(strength, testStrength);
                    const GridRead rangeOff = readAt(spot, 0.f, range);
                    setKnob(range, wasRange);
                    const float distance = static_cast<float>(mine->style & GRID_GLOW_DISTANCE);
                    if (glow.r + glow.g + glow.b > 0.f || distance >= wasRange ||
                        mine->level[0] + mine->level[1] + mine->level[2] < 8)
                    {
                        warmer++;
                    }
                    linear += glm::distance(twice.level - none.level, glow * 2.f) < 0.1f ? 1 : 0;
                    rangeZero += glm::distance(rangeOff.level, none.level) < 0.01f ? 1 : 0;
                    float sideDiff = 0.f;
                    for (int f = 0; f < 6; f++)
                    {
                        sideDiff += glm::distance(some.faces[f], none.faces[f]);
                    }
                    sideLit += sideDiff > 0.f || distance >= wasRange || mine->level[0] + mine->level[1] + mine->level[2] < 8
                                   ? 1
                                   : 0;
                    if (distance < 96.f)
                    {
                        nearGlow += luma(glow);
                        nearCount++;
                    }
                    else if (distance >= 256.f)
                    {
                        farGlow += luma(glow);
                        farCount++;
                    }
                    // Walls: each ray that counted a liquid, by the world's own line (another tracer than the rays').
                    if ((counted & 15) == 0)
                    {
                        for (int i = 0; i < GLOW_RAYS; i++)
                        {
                            const glm::vec3& dir = glowRays.dir[i];
                            Hit              hit;
                            trace(cl.worldmodel, cl.worldmodel->nodes, dir, p, p + dir * GLOW_REACH, hit, GLOW_STOP);
                            if ((hit.kind == HitKind::Lava || hit.kind == HitKind::Liquid) && hit.surf &&
                                glowKindOf(hit.surf->flags) == kind)
                            {
                                const float along = distanceTo(hit.surf, p, dir, GLOW_REACH);
                                rays++;
                                raysClear += worldtrace::line(p, p + dir * za::max(along - 2.f, 0.f)) >= 1.f ? 1 : 0;
                            }
                        }
                    }
                }
            }
        }
        setKnob(strength, wasStrength);
        setKnob(range, wasRange);
        Con_Printf("light grid test: %s: %d probes read; near (under 96) mean %.1f of %d, far (256 up) mean %.1f of %d\n",
                   GLOW_NAMES[kind],
                   counted,
                   nearCount ? static_cast<double>(nearGlow) / nearCount : 0.0,
                   nearCount,
                   farCount ? static_cast<double>(farGlow) / farCount : 0.0,
                   farCount);
        check(warmer == counted,
              "its light adds to the probes in range",
              static_cast<double>(warmer),
              static_cast<double>(counted));
        check(sideLit == counted, "and to the cube's sides", static_cast<double>(sideLit), static_cast<double>(counted));
        check(linear == counted, "strength x2 doubles it", static_cast<double>(linear), static_cast<double>(counted));
        check(rangeZero == counted, "range 0: as strength 0", static_cast<double>(rangeZero), static_cast<double>(counted));
        if (nearCount && farCount)
        {
            check(nearGlow / static_cast<float>(nearCount) > 3.f * farGlow / static_cast<float>(farCount),
                  "falls off with distance",
                  static_cast<double>(nearGlow) / nearCount,
                  static_cast<double>(farGlow) / farCount);
        }
        check(rays > 0 && static_cast<float>(raysClear) >= 0.97f * static_cast<float>(rays),
              "walls block it: the rays that count it are clear by the world's line",
              static_cast<double>(raysClear),
              static_cast<double>(rays));
    }
    tally.verdict("light grid test");
}
#endif

} // namespace

void ambient::setWriteEveryGrid(bool on)
{
    writeEveryGrid = on;
}

// The grid and its file hold the liquids' light in their own colours; a look only tints it where it is read (gridRead):
// a tweak neither builds the grid again (36 s on the Quest for vrstart) nor drops the cache shipped for it. A kind's
// tint: its looked colour over its own, over the map's textures of the kind (one, nearly always).
void ambient::glowLooks()
{
    glm::vec3 own[GLOW_KINDS]{}, looked[GLOW_KINDS]{};
    bool      tweaked[GLOW_KINDS]{};
    for (const auto& [tx, colour] : grid.glowColours)
    {
        const int            kind = !tx || tx->type == TEXTYPE_TELE ? 2 : tx->type == TEXTYPE_SLIME ? 1 : 0;
        textweaks::Transform look;
        const bool           has = tx && textweaks::transformOf(tx, look);
        own[kind] += colour;
        looked[kind] += has ? glowColourOf(tx, kind, &look) : colour;
        tweaked[kind] = tweaked[kind] || has;
    }
    for (int k = 0; k < GLOW_KINDS; k++)
    {
        grid.glowTint[k] = tweaked[k] ? looked[k] / glm::max(own[k], glm::vec3{1.f}) : glm::vec3{1.f};
    }
    grid.glowLooks++;
}

glm::vec3 ambient::glowTint(const int kind)
{
    return grid.glowTint[za::clamp(kind, 0, GLOW_KINDS - 1)];
}

unsigned long long ambient::gridKey()
{
    return grid.builtKey;
}

int ambient::glowKinds()
{
    int kinds = 0;
    for (int k = 0; k < GLOW_KINDS; k++)
    {
        kinds |= grid.glowProbes[k] > 0u ? 1 << k : 0;
    }
    return kinds;
}

// VR_NewMap (prewarm): the grid is built with the map's load, not at its first frame.
void ambient::prepareGrid()
{
    if (vr_model_light_grid.value != 0.f)
    {
        gridBuild();
    }
    if (!Cmd_Exists("vr_model_light_grid_info"))
    {
        Cmd_AddCommand("vr_model_light_grid_info", gridInfo_f);
        Cmd_AddCommand("vr_model_light_walk", gridWalk_f);
        Cmd_AddCommand("vr_model_light_grid_test", gridTest_f);
    }
}

void ambient::gridRelit(int item)
{
    GridRelight& g = relight;
    if (!gridRelightLive() || vr_model_light_grid_relight_reach.value <= 0.f || item < 0 ||
        item >= cl.worldmodel->nummodelsurfaces)
    {
        return;
    }
    g.surfaces.pushBack(item);
    g.surfacesAt = realtime;
    if (g.ready) // (its samples changed under the round: its probes again in the next, gathered from these)
    {
        for (const za::U32 c : g.work)
        {
            g.carry.pushBack(c);
        }
        g.work.clear();
        g.results.clear();
        g.ready  = false;
        g.handed = 0;
        g.stats.interrupted++;
    }
}

void ambient::gridRelightStop()
{
    gridRelightStopJobs();
}

bool ambient::gridRelightStopBy(za::I64 deadlineNs)
{
    return gridRelightStopJobsBy(deadlineNs);
}

void ambient::gridRelightDrop()
{
    gridRelightClear();
}

void ambient::gridRelightFrame(bool relightBusy)
{
    GridRelight& g = relight;
    gridRelightStopJobs();
    if (g.surfaces.empty() && g.carry.empty() && !g.ready && g.fades.empty())
    {
        return; // (nothing relit: no cost)
    }
    if (!gridRelightLive())
    {
        gridRelightClear();
        return;
    }
    const double t0   = Sys_DoubleTime();
    double       mark = t0;
    const auto   part = [&mark](int k)
    {
        const double t               = Sys_DoubleTime();
        relight.stats.partMsWorst[k] = za::max(relight.stats.partMsWorst[k], (t - mark) * 1000.0);
        mark                         = t;
    };
    if (g.ready && (g.world != grid.world || g.worldGeneration != grid.generation))
    {
        gridRelightClear(); // (a round of another world's grid: dropped, never handed over)
        return;
    }
    if (g.ready)
    {
        const za::SizeT done = za::min(static_cast<za::SizeT>(za::max(g.next.loadRelaxed(), 0)), g.work.size());
        for (za::SizeT i = g.handed; i < done; i++)
        {
            gridRelightHandOver(g.work[i], g.results[i]);
        }
        g.handed = done;
        if (g.handed == g.work.size())
        {
            g.work.clear();
            g.results.clear();
            g.ready           = false;
            g.stats.doneFrame = host_framecount;
        }
    }
    part(0);
    gridRelightFades();
    part(1);
    if (!g.ready && (!g.surfaces.empty() || !g.carry.empty()))
    {
        (void)gridRelightExpand(t0 + 0.25e-3); // (a few surfaces a frame: a light out changes hundreds)
    }
    part(2);
    if (g.ready && !relightBusy && g.handed < g.work.size())
    {
        const int    workers = za::max(static_cast<int>(vr_brush_bake_workers.value), 1);
        const double ms      = za::max(static_cast<double>(vr_brush_bake_ms.value), 0.1);
        const int    posted  = g.generation.loadRelaxed();
        for (int k = 0; k < workers; k++)
        {
            g.running.pushBack(jobs::async([ms, posted] { return gridRelightWork(ms, posted); }));
        }
    }
    part(3);
    const double mainMs = (Sys_DoubleTime() - t0) * 1000.0;
    g.stats.mainMsWorst = za::max(g.stats.mainMsWorst, mainMs);
    g.stats.fading      = static_cast<int>(g.fades.size());
}

bool ambient::gridRelightIdle()
{
    const GridRelight& g = relight;
    return g.surfaces.empty() && g.carry.empty() && !g.ready && g.fades.empty();
}

bool ambient::gridRelightJobsRunning()
{
    return !relight.running.empty();
}

const ambient::GridRelightStats& ambient::gridRelightStats()
{
    relight.stats.fading = static_cast<int>(relight.fades.size());
    return relight.stats;
}

void ambient::gridRelightResetStats()
{
    relight.stats = GridRelightStats{};
}

ambient::GridRelightCheck ambient::gridRelightVerify()
{
    GridRelightCheck out;
    if (!gridOn())
    {
        return out;
    }
    const GridCells             cells   = grid.cells;
    const za::Vector<GridEntry> entries = grid.entries;
    const glm::ivec3            size{grid.size[0], grid.size[1], grid.size[2]};
    gridBuildNoCache = true;
    gridBuild();
    gridBuildNoCache = false;
    if (size != glm::ivec3{grid.size[0], grid.size[1], grid.size[2]})
    {
        return out;
    }
    out.ok = true;
    for (za::SizeT i = 0; i < grid.cellCount(); i++)
    {
        const glm::ivec3 at = grid.place(i);
        const unsigned   a = cells.at(at.x, at.y, at.z), b = grid.cells.at(at.x, at.y, at.z);
        if ((a & GRID_FIRST) == GRID_FIRST || (b & GRID_FIRST) == GRID_FIRST)
        {
            continue;
        }
        const GridEntry* ea = &entries[a & GRID_FIRST];
        const GridEntry* eb = &grid.entries[b & GRID_FIRST];
        const unsigned   na = ((a >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1u;
        const unsigned   nb = ((b >> GRID_COUNT_SHIFT) & GRID_COUNT_MASK) + 1u;
        out.probes++;
        float worst = na == nb ? 0.f : 2.f;
        for (unsigned k = 0; k < za::min(na, nb); k++)
        {
            for (int c = 0; c < 3; c++)
            {
                const float va = static_cast<float>(ea[k].level[c]), vb = static_cast<float>(eb[k].level[c]);
                // (a lightmap unit, or 2% of it)
                worst = za::max(worst, glm::abs(va - vb) / za::max(0.02f * vb, GRID_FIXED));
            }
        }
        out.differ += worst > 1.f ? 1 : 0;
        out.exact += worst == 0.f ? 1 : 0;
    }
    return out;
}

za::SizeT ambient::gridBytes()
{
    return grid.bytes();
}

void ambient::onGameDirChanged()
{
    gridRelightClear();
    gridCache.clear();
    gridEviction        = {};
    gridCacheWorld      = nullptr;
    gridCacheGeneration = -1;
    grid.world          = nullptr;
    grid.generation     = -1;
    grid.probes         = 0;
    cache.clear();
    eviction         = {};
    loadedWorld      = nullptr;
    loadedGeneration = -1;
}
