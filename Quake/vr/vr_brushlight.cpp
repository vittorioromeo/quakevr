// vr_brushlight.cpp -- the runtime brushes' light (vr_brushlight.hpp): the faces' lightmaps laid out in their brush's
// rectangle, the flat light, and the bake from the map's lights (Quake's and ericw-tools' light formulas, traced).

#include "vr_brushlight.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "vr_carveperf.hpp"
#include "vr_engine_render.hpp"
#include "vr_engine_server.hpp"

#include "vr_brushes.hpp"
#include "vr_jobs.hpp"   // (the bake on the pool)
#include "vr_mem.hpp"    // (... stopped at the resets)
#include "vr_hull.hpp"   // (the carved world: its traces and contents where a carve promoted the world)
#include "vr_geomod.hpp" // (... and its bedrock, baked darker)
#include "vr_worldcells.hpp"
#include "vr_worldrelight.hpp" // (its sync with the bake's)
#include "cvars/vr_cvars_misc_b.hpp"
#include "tunables/vr_tunables_misc_b.hpp"

#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <stdio.h>
#include <stdlib.h>

namespace qvr::brushlight
{
namespace
{

constexpr double rangeScale = 0.5; // light.exe's (id's and ericw's -range): a light value of 256 is a lightmap byte of 128
constexpr double   falloffUnit = 128.0;       // ericw's LF_SCALE: the inverse falloffs' unit distance
constexpr double   normalStyle = 264.0;       // d_lightstylevalue of 'm' (a lightmap byte drawn at 264 / 256)
constexpr unsigned straightOn  = 0xffff8080u; // a lux texel: the light along the normal
constexpr int worldOnly = -2; // (a brush id for the occlusion tests: the world alone, as the map's own light was made)

// ---------------------------------------------------------------------------------------------------------------------
// The map's lights (its entities), read once a world.

struct Light
{
    glm::dvec3 origin{0.0};
    double     value{300.0};
    double     atten{1.0}; // "wait"
    int        delay{0};   // 0 linear, 1 1/x, 2 1/x^2, 3 none, 5 1/(x+128)^2 (4, a local minimum: not baked)
    glm::dvec3 colour{1.0};
    int        style{0};
    double     angleScale{0.5};
    bool       spot{false};
    glm::dvec3 spotDir{0.0, 0.0, -1.0};
    double     cosOuter{1.0}, cosInner{1.0};
    char       target[64]{};
    // geomodlights: switched off (its fixture destroyed, vr_lightfixtures.cpp: its share 0, its compiled light taken
    // off the world's surfaces by carveDelta); made by an ericw "_surface" template at one of the world's surfaces (its
    // surface item: the light's compiled share is in the lightmap, but the bake never adds it -- its fill has it).
    bool off{false}, generated{false};
    int  surface{-1};
};

// skylight: one sun of the sky's dome (ericw's "_sunlight2", from above; "_sunlight3", from below): the sky's soft
// light as light.exe makes it, many weak suns all over a hemisphere.
struct DomeSun
{
    glm::dvec3 toSun{0.0, 0.0, 1.0}; // the way to it
    glm::dvec3 light{0.0};           // light units, a face straight on
};

struct MapLights
{
    const qmodel_t*   world{nullptr};
    za::Vector<Light> lights;
    bool              sun{false};
    double            sunValue{0.0};
    glm::dvec3        sunDir{0.0, 0.0, -1.0}; // the way it shines
    glm::dvec3        sunColour{1.0};
    double            sunAngleScale{0.5};
    glm::dvec3        minlight{0.0}; // light units
    // skylight: the dome's suns (none: the map has no "_sunlight2"/"_sunlight3", or vr_brush_bake_sky_suns is 0), the
    // sine of the lowest one's height over the horizon, and whether some shine from above / from below
    za::Vector<DomeSun> dome;
    double              domeLowest{1.0};
    bool                domeUp{false}, domeDown{false};
    double              domeValue[2]{0.0, 0.0}; // "_sunlight2", "_sunlight3" as the map has them
};
MapLights mapLights;

// skylight: the sky dome's suns as ericw-tools' light.exe places them (SetupSkyDome, light/entities.cc): rings of suns
// at even heights, each ring turned a little on from the last, and one straight up; `samples` its -sunsamples (64 by
// default: 65 suns), each sun the dome's light over their count. The same suns in the same order on every machine: a
// carve's light is the same for every client, seat and load.
void makeDome(MapLights& m, int samples, double upper, const glm::dvec3& upperColour, double lower, const glm::dvec3& lowerColour)
{
    m.dome.clear();
    m.domeUp = m.domeDown = false;
    m.domeLowest          = 1.0;
    m.domeValue[0]        = upper;
    m.domeValue[1]        = lower;
    if (samples <= 0 || (upper <= 0.0 && lower <= 0.0))
    {
        return;
    }
    const int iterations     = za::max(static_cast<int>(za::floor(za::sqrt((samples - 1) / 4.0) + 0.5)) + 1, 2);
    const int elevationSteps = iterations - 1, angleSteps = elevationSteps * 4;
    const int numSuns = angleSteps * elevationSteps + 1;
    const double elevationStep = glm::radians(90.0 / (elevationSteps + 1)), angleStep = glm::radians(360.0 / angleSteps);
    const auto add = [&](const glm::dvec3& up)
    {
        if (upper > 0.0)
        {
            m.dome.pushBack(DomeSun{up, upperColour * (upper / numSuns)});
            m.domeUp = true;
        }
        if (lower > 0.0)
        {
            m.dome.pushBack(DomeSun{glm::dvec3{up.x, up.y, -up.z}, lowerColour * (lower / numSuns)});
            m.domeDown = true;
        }
    };
    double elevation = elevationStep * 0.5, angle = 0.0;
    m.domeLowest = za::sin(elevation);
    for (int i = 0; i < elevationSteps; i++)
    {
        for (int k = 0; k < angleSteps; k++)
        {
            add(glm::dvec3{-za::cos(angle) * za::cos(elevation), -za::sin(angle) * za::cos(elevation), za::sin(elevation)});
            angle += angleStep;
        }
        elevation += elevationStep;
        angle += angleStep / elevationSteps;
    }
    add(glm::dvec3{0.0, 0.0, 1.0});
}

[[nodiscard]] const qmodel_t* currentWorld()
{
    return sv.active ? sv.worldmodel : cl.worldmodel; // (a remote client: its own map, the carved world's replica)
}

// The client's world (the lightmaps, the render BSP) the bake's jobs read (modellight2): taken as they are posted
// (run), never cl on the pool, which is whichever seat's client the main thread has current meanwhile
// (Key_ClearStates goes through all four, a seat without a game's NULL).
const qmodel_t* bakeRenderWorld = nullptr; // seat-shared: the one world's

// worldcells: the world's surfaces in the cells (vr_worldcells.hpp; item i: the model's surface firstmodelsurface + i),
// made on the main thread before the bakes start (run), read by them (beginFace: a face's coplanar world surfaces near
// it, not every surface of the map for every face). seat-shared: the bake's (one world).
// geomodrelight: or made on the job pool (worldSurfacesReady: the world's relight, not to hold its first carve's
// frame), adopted when ready or at the next sync.
cells::Index       worldSurfaceCells; // seat-shared: the bake's (one world)
cells::Index       worldSurfaceBuilt; // seat-shared: as worldSurfaceCells (the pool's build)
jobs::Future<void> worldSurfaceJob;   // seat-shared: ... its job

void adoptWorldSurfaceCells()
{
    if (worldSurfaceJob.valid())
    {
        const carveperf::Scope waiting{carveperf::Step::Wait}; // (geomodperf4)
        worldSurfaceJob.get();
        worldSurfaceCells = ZA_MOVE(worldSurfaceBuilt);
    }
}

// The surfaces' bounds (main thread), the index made from them (here, or on the pool: `pool`).
void buildWorldSurfaceCells(bool pool)
{
    const qmodel_t* w = currentWorld();
    cells::ensureGrid();
    adoptWorldSurfaceCells();
    if (!w || worldSurfaceCells.valid())
    {
        return;
    }
    za::Vector<glm::vec3> lo, hi;
    lo.reserve(static_cast<za::SizeT>(w->nummodelsurfaces));
    hi.reserve(static_cast<za::SizeT>(w->nummodelsurfaces));
    for (int i = 0; i < w->nummodelsurfaces; i++)
    {
        const msurface_t& s = w->surfaces[w->firstmodelsurface + i];
        lo.pushBack(glm::vec3{s.mins[0], s.mins[1], s.mins[2]} - 1.f);
        hi.pushBack(glm::vec3{s.maxs[0], s.maxs[1], s.maxs[2]} + 1.f);
    }
    if (!pool)
    {
        cells::build(worldSurfaceCells, lo, hi);
        return;
    }
    worldSurfaceJob = jobs::async([lo = ZA_MOVE(lo), hi = ZA_MOVE(hi)] { cells::build(worldSurfaceBuilt, lo, hi); });
}

void ensureWorldSurfaceCells()
{
    buildWorldSurfaceCells(false);
}

[[nodiscard]] glm::dvec3 parseVec(const char* s)
{
    double v[3]{0.0, 0.0, 0.0};
    (void)sscanf(s, "%lf %lf %lf", &v[0], &v[1], &v[2]);
    return glm::dvec3{v[0], v[1], v[2]};
}

// "_color": 0..1 or 0..255.
[[nodiscard]] glm::dvec3 parseColour(const char* s)
{
    glm::dvec3 c = parseVec(s);
    if (c.x > 1.0 || c.y > 1.0 || c.z > 1.0)
    {
        c /= 255.0;
    }
    return glm::clamp(c, glm::dvec3{0.0}, glm::dvec3{1.0});
}

// ericw's vec_from_mangle: yaw, then pitch up (90 straight up, -90 straight down).
[[nodiscard]] glm::dvec3 fromMangle(const glm::dvec3& m)
{
    const double y = glm::radians(m.x), p = glm::radians(m.y);
    return glm::dvec3{za::cos(p) * za::cos(y), za::cos(p) * za::sin(y), za::sin(p)};
}

const MapLights& lights()
{
    MapLights&      m = mapLights;
    const qmodel_t* w = currentWorld();
    if (m.world == w)
    {
        return m;
    }
    m       = MapLights{};
    m.world = w;
    if (!w || !w->entities)
    {
        return m;
    }
    struct Named
    {
        char       name[64];
        glm::dvec3 origin;
    };
    za::Vector<Named> targets;
    // ericw's "_surface" templates: a light at each world surface of that texture, "_surface_offset" off it
    struct Template
    {
        char   texture[32];
        Light  light;
        double offset;
    };
    za::Vector<Template> templates;
    const char*          data  = w->entities;
    bool                 first = true;
    while ((data = COM_Parse(data)) && com_token[0] == '{')
    {
        char       classname[64] = "", targetname[64] = "";
        Light      l;
        bool       hasOrigin = false, surface = false, sunEntity = false, haveAngle = false, haveMangle = false;
        double     angle = 40.0, softAngle = 0.0;
        glm::dvec3 mangle{0.0};
        double     sunlight = 0.0, minlight = -1.0, anglescale = -1.0, surfaceOffset = 2.0;
        double     sunlight2 = 0.0, sunlight3 = 0.0;
        char       surfaceTexture[32] = "";
        glm::dvec3 sunMangle{0.0, -90.0, 0.0}, sunColour{1.0}, minColour{1.0}, sun2Colour{1.0}, sun3Colour{1.0};
        while ((data = COM_Parse(data)) && com_token[0] != '}')
        {
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            if (!(data = COM_Parse(data)))
            {
                break;
            }
            const char* v = com_token;
            if (!ZA_STRCMP(key, "classname"))
            {
                q_strlcpy(classname, v, sizeof(classname));
            }
            else if (!ZA_STRCMP(key, "origin"))
            {
                l.origin  = parseVec(v);
                hasOrigin = true;
            }
            else if (!ZA_STRCMP(key, "light") || !ZA_STRCMP(key, "_light"))
            {
                // (a "_light" of four numbers: Half-Life's colour and brightness; its last)
                double    n[4]{0.0, 0.0, 0.0, 0.0};
                const int got = sscanf(v, "%lf %lf %lf %lf", &n[0], &n[1], &n[2], &n[3]);
                l.value       = got == 4 ? n[3] : n[0];
                minlight      = l.value; // (worldspawn's "light": its minimum)
            }
            else if (!ZA_STRCMP(key, "wait"))
            {
                l.atten = atof(v);
            }
            else if (!ZA_STRCMP(key, "delay"))
            {
                l.delay = atoi(v);
            }
            else if (!ZA_STRCMP(key, "_color") || !ZA_STRCMP(key, "color"))
            {
                l.colour  = parseColour(v);
                minColour = l.colour;
            }
            else if (!ZA_STRCMP(key, "style"))
            {
                l.style = atoi(v);
            }
            else if (!ZA_STRCMP(key, "angle"))
            {
                angle     = atof(v);
                haveAngle = true;
            }
            else if (!ZA_STRCMP(key, "_softangle"))
            {
                softAngle = atof(v);
            }
            else if (!ZA_STRCMP(key, "mangle") || !ZA_STRCMP(key, "_mangle"))
            {
                mangle     = parseVec(v);
                haveMangle = true;
            }
            else if (!ZA_STRCMP(key, "target"))
            {
                q_strlcpy(l.target, v, sizeof(l.target));
            }
            else if (!ZA_STRCMP(key, "targetname"))
            {
                q_strlcpy(targetname, v, sizeof(targetname));
            }
            else if (!ZA_STRCMP(key, "_surface"))
            {
                surface = v[0] != '\0';
                q_strlcpy(surfaceTexture, v, sizeof(surfaceTexture));
            }
            else if (!ZA_STRCMP(key, "_surface_offset"))
            {
                surfaceOffset = atof(v);
            }
            else if (!ZA_STRCMP(key, "_sun"))
            {
                sunEntity = atoi(v) != 0;
            }
            else if (!ZA_STRCMP(key, "_anglescale") || !ZA_STRCMP(key, "_anglesense"))
            {
                anglescale = atof(v);
            }
            else if (!ZA_STRCMP(key, "_sunlight") || !ZA_STRCMP(key, "_sun_light"))
            {
                sunlight = atof(v);
            }
            else if (!ZA_STRCMP(key, "_sun_mangle") || !ZA_STRCMP(key, "_sunlight_mangle"))
            {
                sunMangle = parseVec(v);
            }
            else if (!ZA_STRCMP(key, "_sunlight_color") || !ZA_STRCMP(key, "_sun_color"))
            {
                sunColour = parseColour(v);
            }
            else if (!ZA_STRCMP(key, "_sunlight2"))
            {
                sunlight2 = atof(v);
            }
            else if (!ZA_STRCMP(key, "_sunlight2_color") || !ZA_STRCMP(key, "_sunlight_color2"))
            {
                sun2Colour = parseColour(v);
            }
            else if (!ZA_STRCMP(key, "_sunlight3"))
            {
                sunlight3 = atof(v);
            }
            else if (!ZA_STRCMP(key, "_sunlight3_color") || !ZA_STRCMP(key, "_sunlight_color3"))
            {
                sun3Colour = parseColour(v);
            }
            else if (!ZA_STRCMP(key, "_minlight"))
            {
                minlight = atof(v);
            }
            else if (!ZA_STRCMP(key, "_minlight_color"))
            {
                minColour = parseColour(v);
            }
        }
        if (!data)
        {
            break;
        }
        if (first)
        {
            // worldspawn: the sun, the minimum, the angle term for every light
            first           = false;
            m.sunAngleScale = anglescale >= 0.0 ? anglescale : 0.5;
            if (sunlight > 0.0)
            {
                m.sun       = true;
                m.sunValue  = sunlight;
                m.sunDir    = fromMangle(sunMangle);
                m.sunColour = sunColour;
            }
            // (vr_brush_bake_sky_gain: 1, the light light.exe gives a hole of that shape; more is brighter than right)
            const double gain = za::max(static_cast<double>(vr_brush_bake_sky_gain.value), 0.0);
            makeDome(m, static_cast<int>(vr_brush_bake_sky_suns.value), sunlight2 * gain, sun2Colour, sunlight3 * gain, sun3Colour);
            if (minlight > 0.0)
            {
                m.minlight = minColour * minlight;
            }
            continue;
        }
        if (targetname[0] && hasOrigin)
        {
            Named n{};
            q_strlcpy(n.name, targetname, sizeof(n.name));
            n.origin = l.origin;
            targets.pushBack(n);
        }
        if (ZA_STRNCMP(classname, "light", 5) != 0 || sunEntity || (!hasOrigin && !surface) || l.value <= 0.0 ||
            l.delay == 4)
        {
            continue;
        }
        l.atten      = l.atten > 0.0 ? l.atten : 1.0;
        l.angleScale = anglescale >= 0.0 ? anglescale : m.sunAngleScale;
        l.style      = za::clamp(l.style, 0, 254);
        if (surface)
        {
            Template t{};
            q_strlcpy(t.texture, surfaceTexture, sizeof(t.texture));
            t.light  = l;
            t.offset = surfaceOffset;
            templates.pushBack(t);
            continue;
        }
        if (haveMangle)
        {
            l.spot    = true;
            l.spotDir = fromMangle(mangle);
        }
        if (l.spot || l.target[0])
        {
            l.cosOuter = za::cos(glm::radians(za::clamp(haveAngle ? angle : 40.0, 1.0, 179.0) * 0.5));
            l.cosInner = softAngle > 0.0 ? za::cos(glm::radians(za::clamp(softAngle, 1.0, 179.0) * 0.5)) : l.cosOuter;
        }
        m.lights.pushBack(l);
    }
    // Spotlights by "target": their way to the target's origin.
    for (Light& l : m.lights)
    {
        if (l.spot || !l.target[0])
        {
            continue;
        }
        for (const Named& n : targets)
        {
            if (!ZA_STRCMP(n.name, l.target) && glm::length(n.origin - l.origin) > 1e-3)
            {
                l.spot    = true;
                l.spotDir = glm::normalize(n.origin - l.origin);
                break;
            }
        }
    }
    // geomodlights: the "_surface" templates' lights, one at the middle of each world surface of the texture, off it by
    // the offset (ericw's own split its faces at -surflight_subdivide first: an estimate of where they are)
    for (const Template& t : templates)
    {
        for (int i = 0; i < w->nummodelsurfaces; i++)
        {
            const msurface_t& s = w->surfaces[w->firstmodelsurface + i];
            if (!s.texinfo || s.texinfo->texnum < 0 || s.texinfo->texnum >= w->numtextures ||
                !w->textures[s.texinfo->texnum] || !s.plane || s.numedges < 3 ||
                q_strcasecmp(w->textures[s.texinfo->texnum]->name, t.texture) != 0)
            {
                continue;
            }
            glm::dvec3 c{0.0};
            for (int k = 0; k < s.numedges; k++)
            {
                const int    e = w->surfedges[s.firstedge + k];
                const float* v = w->vertexes[e >= 0 ? w->edges[e].v[0] : w->edges[-e].v[1]].position;
                c += glm::dvec3{v[0], v[1], v[2]} / static_cast<double>(s.numedges);
            }
            const double side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
            Light        l    = t.light;
            l.origin = c + glm::dvec3{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]} * (side * t.offset);
            l.generated = true;
            l.surface   = i;
            m.lights.pushBack(l);
        }
    }
    return m;
}

// A light's value at `dist` units (before the angle term), Quake's and ericw's falloffs.
[[nodiscard]] double lightValue(const Light& l, double dist)
{
    const double d = za::max(dist * l.atten, 1.0);
    switch (l.delay)
    {
        case 0:
            return l.value - d;
        case 1:
            return l.value / (d / falloffUnit);
        case 2:
            return l.value / ((d / falloffUnit) * (d / falloffUnit));
        case 3:
            return l.value;
        case 5:
        {
            const double e = (d + falloffUnit) / falloffUnit;
            return l.value / (e * e);
        }
        default:
            return 0.0;
    }
}

// The first contents along a..b through the world's hull 0 that light doesn't cross (solid or sky: Quake's trace
// crosses sky); CONTENTS_EMPTY if none (liquids let it through).
[[nodiscard]] int firstContents(const hull_t* hull, int num, const glm::dvec3& p1, const glm::dvec3& p2)
{
    while (num >= 0)
    {
        const mclipnode_t& node  = hull->clipnodes[num];
        const mplane_t&    plane = hull->planes[node.planenum];
        const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
        const double       t1 = glm::dot(n, p1) - plane.dist, t2 = glm::dot(n, p2) - plane.dist;
        if (t1 >= 0.0 && t2 >= 0.0)
        {
            num = node.children[0];
            continue;
        }
        if (t1 < 0.0 && t2 < 0.0)
        {
            num = node.children[1];
            continue;
        }
        const int        side = t1 < 0.0 ? 1 : 0;
        const glm::dvec3 mid  = p1 + (p2 - p1) * (t1 / (t1 - t2));
        const int        c    = firstContents(hull, node.children[side], p1, mid);
        if (c != CONTENTS_EMPTY)
        {
            return c;
        }
        return firstContents(hull, node.children[side ^ 1], mid, p2);
    }
    return num == CONTENTS_SOLID || num == CONTENTS_SKY ? num : CONTENTS_EMPTY;
}

// skylight: firstContents, and where on the way (its share: f1 at p1, f2 at p2) that solid or sky begins.
[[nodiscard]] int firstBlock(const hull_t* hull, int num, const glm::dvec3& p1, const glm::dvec3& p2, double f1, double f2, double& at)
{
    while (num >= 0)
    {
        const mclipnode_t& node  = hull->clipnodes[num];
        const mplane_t&    plane = hull->planes[node.planenum];
        const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
        const double       t1 = glm::dot(n, p1) - plane.dist, t2 = glm::dot(n, p2) - plane.dist;
        if (t1 >= 0.0 && t2 >= 0.0)
        {
            num = node.children[0];
            continue;
        }
        if (t1 < 0.0 && t2 < 0.0)
        {
            num = node.children[1];
            continue;
        }
        const int        side  = t1 < 0.0 ? 1 : 0;
        const double     share = t1 / (t1 - t2);
        const glm::dvec3 mid   = p1 + (p2 - p1) * share;
        const double     fm    = f1 + (f2 - f1) * share;
        const int        c     = firstBlock(hull, node.children[side], p1, mid, f1, fm, at);
        if (c != CONTENTS_EMPTY)
        {
            return c;
        }
        return firstBlock(hull, node.children[side ^ 1], mid, p2, fm, f2, at);
    }
    if (num == CONTENTS_SOLID || num == CONTENTS_SKY)
    {
        at = f1;
        return num;
    }
    return CONTENTS_EMPTY;
}

// Where p1..p2 first comes into the compiled world's open space (hull 0: an empty leaf), as its share of the way (f1
// at p1, f2 at p2); false: nowhere. (firstContents' walk.)
[[nodiscard]] bool firstOpen(const hull_t* hull, int num, const glm::dvec3& p1, const glm::dvec3& p2, double f1, double f2, double& at)
{
    while (num >= 0)
    {
        const mclipnode_t& node  = hull->clipnodes[num];
        const mplane_t&    plane = hull->planes[node.planenum];
        const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
        const double       t1 = glm::dot(n, p1) - plane.dist, t2 = glm::dot(n, p2) - plane.dist;
        if (t1 >= 0.0 && t2 >= 0.0)
        {
            num = node.children[0];
            continue;
        }
        if (t1 < 0.0 && t2 < 0.0)
        {
            num = node.children[1];
            continue;
        }
        const int        side  = t1 < 0.0 ? 1 : 0;
        const double     share = t1 / (t1 - t2);
        const glm::dvec3 mid   = p1 + (p2 - p1) * share;
        const double     fm    = f1 + (f2 - f1) * share;
        if (firstOpen(hull, node.children[side], p1, mid, f1, fm, at))
        {
            return true;
        }
        return firstOpen(hull, node.children[side ^ 1], mid, p2, fm, f2, at);
    }
    if (num == CONTENTS_EMPTY)
    {
        at = f1;
        return true;
    }
    return false;
}

[[nodiscard]] int worldFirst(const glm::dvec3& a, const glm::dvec3& b)
{
    const qmodel_t* w = currentWorld();
    if (!w)
    {
        return CONTENTS_EMPTY;
    }
    // The carved world (vr_geomod.cpp): where a line reaches a promoted box, the world is its brushes less the promoted
    // ones (the pieces are runtime brushes: brushes::blocks has them) -- else a crater's faces, inside the compiled
    // world's solid, would see no light at all. What it meets: the sky if the compiled world is sky just past the hit.
    trace_t tr;
    if (hull::carvedReach(glm::vec3{glm::min(a, b)}, glm::vec3{glm::max(a, b)}) &&
        hull::carvedTrace(glm::vec3{a}, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{b}, false, tr))
    {
        if (tr.startsolid)
        {
            return CONTENTS_SOLID;
        }
        if (tr.fraction >= 1.f)
        {
            return CONTENTS_EMPTY;
        }
        const glm::dvec3 hit = a + (b - a) * static_cast<double>(tr.fraction) + glm::normalize(b - a) * 0.5;
        vec3_t           q{static_cast<float>(hit.x), static_cast<float>(hit.y), static_cast<float>(hit.z)};
        return SV_HullPointContents(const_cast<hull_t*>(&w->hulls[0]), w->hulls[0].firstclipnode, q) == CONTENTS_SKY
                   ? CONTENTS_SKY
                   : CONTENTS_SOLID;
    }
    return firstContents(&w->hulls[0], w->hulls[0].firstclipnode, a, b);
}

// True if nothing solid (the world's, its sky, then the other brushes) is in the way from `a` to `b`.
[[nodiscard]] bool clearLine(const glm::dvec3& a, const glm::dvec3& b, int brush)
{
    return worldFirst(a, b) == CONTENTS_EMPTY &&
           (brush == worldOnly || !brushes::blocks(glm::vec3{a}, glm::vec3{b}, brush));
}

[[nodiscard]] int contentsAt(const glm::dvec3& p)
{
    const qmodel_t* w = currentWorld();
    if (!w)
    {
        return CONTENTS_EMPTY;
    }
    int carved = CONTENTS_EMPTY;
    if (hull::carvedContents(glm::vec3{p}, carved)) // (inside a promoted box: the carved world's, as worldFirst)
    {
        return carved;
    }
    vec3_t q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    return SV_HullPointContents(const_cast<hull_t*>(&w->hulls[0]), w->hulls[0].firstclipnode, q);
}

// Whether `p` is in solid for brush `brush`'s light: the carved world's, or another brush's (under a neighbour).
[[nodiscard]] bool inSolid(const glm::dvec3& p, int brush)
{
    return contentsAt(p) == CONTENTS_SOLID || brushes::blocks(glm::vec3{p}, glm::vec3{p}, brush);
}

// The sun at `p` (off a face whose normal is `n`): seen, its light (light units) and its way; false if not.
[[nodiscard]] bool sunAt(const MapLights& m, const glm::dvec3& p, const glm::dvec3& n, int brush, glm::dvec3& light)
{
    if (!m.sun)
    {
        return false;
    }
    const glm::dvec3 toSun = -m.sunDir;
    const double     c     = glm::dot(n, toSun);
    if (c <= 0.0)
    {
        return false;
    }
    // (the sun is seen if the way to it meets the sky before anything solid)
    const glm::dvec3 farPoint = p + toSun * 16384.0;
    if (worldFirst(p, farPoint) != CONTENTS_SKY ||
        (brush != worldOnly && brushes::blocks(glm::vec3{p}, glm::vec3{farPoint}, brush)))
    {
        return false;
    }
    light = m.sunColour * (m.sunValue * ((1.0 - m.sunAngleScale) + m.sunAngleScale * c));
    return true;
}

// Light `l`'s share at `p` (off a face whose normal is `n`), light units, unshadowed, as compiled (switched off or
// not); 0: none.
[[nodiscard]] double compiledShare(const Light& l, const glm::dvec3& p, const glm::dvec3& n, glm::dvec3& way)
{
    const glm::dvec3 d    = l.origin - p;
    const double     dist = glm::length(d);
    if (dist < 1e-3)
    {
        return 0.0;
    }
    way      = d / dist;
    double v = lightValue(l, dist);
    if (v <= 0.0)
    {
        return 0.0;
    }
    if (l.spot)
    {
        const double c = glm::dot(l.spotDir, -way);
        if (c < l.cosOuter)
        {
            return 0.0;
        }
        if (c < l.cosInner && l.cosInner > l.cosOuter)
        {
            v *= (c - l.cosOuter) / (l.cosInner - l.cosOuter);
        }
    }
    const double angle = (1.0 - l.angleScale) + l.angleScale * glm::dot(n, way);
    return angle > 0.0 ? v * angle : 0.0;
}

// ... as it is now: 0 for a light switched off or one the bake never adds (geomodlights).
[[nodiscard]] double share(const Light& l, const glm::dvec3& p, const glm::dvec3& n, glm::dvec3& way)
{
    return l.off || l.generated ? 0.0 : compiledShare(l, p, n, way);
}

// The lights that may reach a face (in front of its plane, in reach of its polygon's sphere): their indices; and its
// styles (0 first, up to four: a light of a fifth is left out).
void candidates(const Face& f, const MapLights& m, za::Vector<int>& out, za::U8 (&styles)[4], int& numStyles)
{
    out.clear();
    styles[0] = 0;
    styles[1] = styles[2] = styles[3] = 255;
    numStyles                         = 1;
    glm::dvec3 c{0.0};
    for (const glm::dvec3& p : f.poly)
    {
        c += p / static_cast<double>(f.poly.size());
    }
    double r = 0.0;
    for (const glm::dvec3& p : f.poly)
    {
        r = za::max(r, glm::length(p - c));
    }
    for (za::SizeT i = 0; i < m.lights.size(); i++)
    {
        const Light& l = m.lights[i];
        if (l.generated || glm::dot(f.normal, l.origin) - f.dist <= 0.0)
        {
            continue; // (behind the face: id's light skips it; a "_surface" light: the bake's fill has it)
        }
        const double nearest = za::max(glm::length(l.origin - c) - r, 1.0);
        if (lightValue(l, nearest) * rangeScale < 0.5)
        {
            continue;
        }
        int s = 0;
        while (s < numStyles && styles[s] != l.style)
        {
            s++;
        }
        if (s == numStyles)
        {
            if (numStyles == 4)
            {
                continue;
            }
            styles[numStyles++] = static_cast<za::U8>(l.style);
        }
        out.pushBack(static_cast<int>(i));
    }
}

static_assert(sizeof(StyleLevels::level) / sizeof(int) == MAX_LIGHTSTYLES);

} // namespace

StyleLevels styleLevels()
{
    StyleLevels out;
    for (int j = 0; j < MAX_LIGHTSTYLES; j++)
    {
        out.level[j] = cl_lightstyle[j].length ? (cl_lightstyle[j].average - 'a') * 22 : 256;
    }
    return out;
}

namespace
{

// The world's light at `p` (R_LightPoint: the lightmap under it), every style at its average; lightmap units as a
// style at 'm' draws them. Reads only the world (any thread).
// (carvefast3: `reads`, a bake's: the surface whose samples it read noted there)
void noteWorldRead(za::Vector<int>& reads, int item)
{
    for (const int have : reads)
    {
        if (have == item)
        {
            return;
        }
    }
    reads.pushBack(item);
}

[[nodiscard]] glm::dvec3 worldLight(const qmodel_t* w, const glm::dvec3& p, const StyleLevels& styles, za::Vector<int>* reads = nullptr)
{
    if (!w)
    {
        return glm::dvec3{0.0};
    }
    vec3_t       q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    vec3_t       colour{0.f, 0.f, 0.f};
    lightcache_t cache{};
    const int    level = R_LightPointStyles(w, q, 0.f, &cache, colour, styles.level);
    if (reads && cache.surfidx > 0)
    {
        noteWorldRead(*reads, cache.surfidx - 1 - w->firstmodelsurface);
    }
    if (level <= 0 && colour[0] <= 0.f && colour[1] <= 0.f && colour[2] <= 0.f)
    {
        return glm::dvec3{-1.0}; // (over nothing lit: the void, the sky)
    }
    return glm::dvec3{colour[0], colour[1], colour[2]} * (256.0 / normalStyle);
}

[[nodiscard]] unsigned brushlightPack(const glm::dvec3& c)
{
    const auto channel = [](double v) { return static_cast<unsigned>(za::clamp(v, 0.0, 255.0) + 0.5); };
    return channel(c.r) | (channel(c.g) << 8) | (channel(c.b) << 16) | 0xff000000u;
}

[[nodiscard]] glm::dvec3 centreOf(const Face& f)
{
    glm::dvec3 c{0.0};
    for (const glm::dvec3& p : f.poly)
    {
        c += p / static_cast<double>(f.poly.empty() ? 1 : f.poly.size());
    }
    return c;
}

// ---------------------------------------------------------------------------------------------------------------------
// The bakes.

struct Job
{
    int              id{0};
    za::U32          serial{0};
    za::Vector<Face> faces;
    za::Vector<Map>  maps;
    Texels           out;
    int              face{-1};        // the face being baked (-1: none begun)
    int              luxel{0};        // its next luxel
    bool             finished{false}; // every face baked (handed over at the next run)
    // The face being baked:
    za::Vector<int>        lights;       // its lights (MapLights indices)
    glm::dmat3             toWorld{1.0}; // (s, t, plane distance) -> the point
    za::Vector<glm::dvec4> edges;        // its polygon's edges' inward planes (in its plane)
    glm::dvec3             centre{0.0};
    glm::dvec3             residual{0.0};                            // lightmap units added to its first style
    glm::dvec3             lux0{1.0, 0.0, 0.0}, lux1{0.0, 1.0, 0.0}; // the lux frame's first two axes
    double shade{1.0};        // the brush's light times this (a carved world's bedrock: vr_brush_bedrock_shade)
    bool   worldPiece{false}; // a carved world's piece: its light the world's where a face lies on its
    bool   crater{false};     // the face is inside the compiled world's solid (a crater's cut): its fill craterFill's
    bool   middleOpen{true};  // a unit off the face's middle is not in solid (luxelPoint moves a luxel towards it)
    za::Vector<za::U8> lit, spread; // its luxels: 1 lit at its own point, 0 in solid (spreadFace); spreadFace's scratch
    // A crater face's luxels lit by the bake (not the world's, not in solid): the lights' light in the first style
    // (lightmap units), the other styles' average share, the fill (craterFill: made at every other luxel each way,
    // the rest from those when the face is done -- fillFace).
    struct CraterLuxel
    {
        glm::dvec3 lights{0.0}, others{0.0}, fill{0.0};
        bool       own{false}, filled{false};
    };
    za::Vector<CraterLuxel>       craterLuxels;
    za::Vector<const msurface_t*> worldOn;      // ... the world's surfaces in the face's plane (beginFace)
    za::Vector<const msurface_t*> worldShown;   // ... those of them the face shows a part of (darksquare)
    za::Vector<za::U32>           nearSurfaces; // ... the world's surfaces near the face (beginFace's scratch)
    double                        ms{0.0};
    int                           luxels{0}, traces{0};
    int                           worldLuxels{0}, worldOnFaces{0}; // (the report: luxels the world's, faces on it)
};

struct Bakes
{
    za::Vector<za::UniquePtr<Job>> queue;
    ankerl::unordered_dense::map<int, Job*> byId; // a brush's queued job (geomodcutpool: queue and cancel without a walk)
    int    done{0};
    double ms{0.0};
    int    luxels{0}, traces{0};
    // geomodperf2: the slices on the job pool (run .. sync), each a queued job's; what they read that the main thread
    // keeps (the styles' levels: written only while none runs).
    za::Vector<jobs::Future<void>> running;
    za::Atomic<int>                stop{0}; // 1: the slices return at their next check (sync)
    za::Atomic<int>                next{0}; // the next queued job a worker takes (bakeWork)
    StyleLevels                    styles;
};
Bakes bakes; // seat-shared: the one world's bakes (the listen server's or the replica's)

void syncReset()
{
    sync();
}
// The bake stopped before a world goes (it reads the server's and the client's): first in each event.
mem::Reset serverWorldStop{"brush light bake",
                           mem::ResetEvent::ServerWorld,
                           mem::ResetPhase::World,
                           &syncReset}; // seat-shared: a registration
mem::Reset clientStateStop{"brush light bake",
                           mem::ResetEvent::ClientState,
                           mem::ResetPhase::World,
                           &syncReset}; // seat-shared: a registration

[[nodiscard]] bool       firstLitSurface(const qmodel_t&    w,
                                         const mnode_t*     node,
                                         glm::dvec3         a,
                                         const glm::dvec3&  b,
                                         const msurface_t*& hit,
                                         glm::dvec3&        at);
[[nodiscard]] glm::dvec3 facingOf(const msurface_t& s);
[[nodiscard]] glm::dvec3 worldLuxel(const msurface_t& s, const glm::dvec3& p, int style);

[[nodiscard]] bool compiledSolid(const glm::dvec3& p)
{
    const qmodel_t* w = currentWorld();
    vec3_t          q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    return w && SV_HullPointContents(const_cast<hull_t*>(&w->hulls[0]), w->hulls[0].firstclipnode, q) == CONTENTS_SOLID;
}

// World surface `s`'s compiled light at p (on it), every style it has at its average (the bake's levels): lightmap
// units as drawn.
[[nodiscard]] glm::dvec3 worldLuxelAveraged(const msurface_t& s, const glm::dvec3& p)
{
    glm::dvec3 sum{0.0};
    for (int slot = 0; slot < MAXLIGHTMAPS && s.styles[slot] != 255; slot++)
    {
        const int style = s.styles[slot];
        sum += worldLuxel(s, p, style) * ((style < MAX_LIGHTSTYLES ? bakes.styles.level[style] : 256) / normalStyle);
    }
    return sum;
}

constexpr double craterReach  = 256.0; // an opening further than this from a luxel gives it no light
constexpr double craterBounce = 0.5;   // the share of the openings' light the crater's own faces throw back

// The fill of a luxel inside a crater (its point `q`, a unit off a face of normal `n`, in the compiled world's solid:
// no lightmap of the map's describes it): the light the crater's openings let in. Along the ways of a cube's faces,
// edges and corners that leave the face or run along it, the world's lit surface where the solid the map had ends
// (within craterReach: the clip hull's first open point, firstOpen -- the render BSP walked only there, 2 units), if
// `q` sees it through the carved world and the brushes: its light there, as the wall beside the opening has it. The fill:
// those lights by each way's cosine to the face over every way's (the openings' light on the face), and what the crater's
// other faces throw back into the rest of its view: craterBounce of the openings' mean light, by how open the place is
// (half its ways open: fully). A way that sees no opening counts as dark, so a face is as dark as its view of the openings
// is small and its neighbours, with nearly its view, nearly as dark. (carvelight: the face's middle's six axes were tried
// and the ones that saw an opening averaged -- one seen: the whole face as bright as the floor outside, none: black, beside
// each other all over a drilled hole) A luxel just out of the solid (a crater's rim): the light of the surface it left.
// `stopped` (a slice's): set, and nothing returned, if the bake is asked to stop between two ways (a way's lines
// through a crowd of pieces take up to 0.1 ms, a luxel's 17 ways too long to wait for: the luxel is made again).
[[nodiscard]] glm::dvec3 craterFill(const glm::dvec3& q, const glm::dvec3& n, int brush, za::Vector<int>& reads, bool* stopped)
{
    const qmodel_t* w  = bakeRenderWorld;
    const qmodel_t* cw = currentWorld();
    if (!w || !w->lightdata || !w->nodes || !cw)
    {
        return glm::dvec3{0.0};
    }
    const hull_t*     hull = &cw->hulls[0];
    const msurface_t* s    = nullptr;
    glm::dvec3        at{0.0};
    const auto        read = [&] { noteWorldRead(reads, static_cast<int>(s - (w->surfaces + w->firstmodelsurface))); };
    if (!compiledSolid(q))
    {
        if (firstLitSurface(*w, w->nodes, q, q - n * 8.0, s, at))
        {
            read();
            return worldLuxelAveraged(*s, at);
        }
        const glm::dvec3 under = worldLight(w, q, bakes.styles, &reads);
        return under.x >= 0.0 ? under : glm::dvec3{0.0};
    }
    glm::dvec3 onFace{0.0}, seenLight{0.0};
    double     cosines = 0.0, cosinesSeen = 0.0;
    int        ways = 0, seen = 0;
    for (int k = 0; k < 27; k++)
    {
        if (k == 13)
        {
            continue; // (no way)
        }
        const glm::dvec3 d = glm::normalize(
            glm::dvec3{static_cast<double>(k % 3 - 1), static_cast<double>((k / 3) % 3 - 1), static_cast<double>(k / 9 - 1)});
        const double c = glm::dot(d, n);
        if (c < -0.1)
        {
            continue;
        }
        if (stopped && bakes.stop.loadRelaxed() != 0)
        {
            *stopped = true;
            return glm::dvec3{0.0};
        }
        ways++;
        cosines += za::max(c, 0.0);
        double share = 0.0;
        if (!firstOpen(hull, hull->firstclipnode, q, q + d * craterReach, 0.0, 1.0, share))
        {
            continue;
        }
        // (a way into the face meets its own brush too)
        const glm::dvec3 out = q + d * (share * craterReach);
        if (!firstLitSurface(*w, w->nodes, out - d, out + d, s, at) || glm::dot(facingOf(*s), d) <= 0.0 ||
            !clearLine(q, out + d * 2.0, c >= 0.0 ? brush : 0))
        {
            continue;
        }
        read();
        const glm::dvec3 light = worldLuxelAveraged(*s, at);
        onFace += light * za::max(c, 0.0);
        cosinesSeen += za::max(c, 0.0);
        seenLight += light;
        seen++;
    }
    if (seen == 0)
    {
        return glm::dvec3{0.0};
    }
    // (every cube has a way within 55 degrees of the normal: cosines > 0)
    const double dark = 1.0 - cosinesSeen / cosines; // the share of the face's view that sees no opening
    const double open = za::min(2.0 * static_cast<double>(seen) / static_cast<double>(ways), 1.0);
    return onFace / cosines + seenLight * (craterBounce * dark * open / static_cast<double>(seen));
}

// The face's light at the floor under a point off its middle that the lights (and sun, minimum) don't explain (a
// face in the open: a crater's has craterFill).
[[nodiscard]] glm::dvec3 residualFor(const Face& f, const MapLights& m, int brush, za::Vector<int>& reads)
{
    if (vr_brush_bake_fill.value <= 0.f)
    {
        return glm::dvec3{0.0};
    }
    const glm::dvec3 p    = centreOf(f) + f.normal * 4.0;
    const glm::dvec3 have = worldLight(bakeRenderWorld, p, bakes.styles, &reads);
    if (have.x < 0.0)
    {
        return glm::dvec3{0.0};
    }
    const qmodel_t* w = currentWorld();
    trace_t         tr;
    ZA_MEMSET(&tr, 0, sizeof(tr));
    tr.fraction = 1.f;
    tr.allsolid = true;
    vec3_t p1{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    vec3_t p2{p1[0], p1[1], p1[2] - 8192.f};
    SV_RecursiveHullCheck(const_cast<hull_t*>(&w->hulls[0]), w->hulls[0].firstclipnode, 0.f, 1.f, p1, p2, &tr);
    if (tr.startsolid || tr.fraction >= 1.f)
    {
        return glm::dvec3{0.0};
    }
    const glm::dvec3 n{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    const glm::dvec3 at = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]} + n * 1.0;
    glm::dvec3       sum{0.0}, way;
    for (const Light& l : m.lights)
    {
        if (glm::dot(n, l.origin - at) <= 0.0)
        {
            continue;
        }
        const double v = share(l, at, n, way);
        if (v * rangeScale >= 0.5 && clearLine(at, l.origin, worldOnly))
        {
            const double level = l.style >= 0 && l.style < MAX_LIGHTSTYLES ? bakes.styles.level[l.style] : 256.0;
            sum += l.colour * (v * level / normalStyle);
        }
    }
    glm::dvec3 sun;
    if (sunAt(m, at, n, worldOnly, sun))
    {
        sum += sun;
    }
    sum = glm::max(sum, m.minlight) * rangeScale;
    (void)brush;
    return glm::max(have - sum, glm::dvec3{0.0}) * static_cast<double>(vr_brush_bake_fill.value);
}

// The face's frame for luxelPoint: (s, t, plane distance) -> the point, its middle, its edges' inward planes.
void faceFrame(Job& j, const Face& f)
{
    const glm::dmat3 rows{glm::dvec3{f.s}, glm::dvec3{f.t}, f.normal};
    j.toWorld = glm::inverse(glm::transpose(rows));
    j.centre  = centreOf(f);
    j.edges.clear();
    for (za::SizeT i = 0; i < f.poly.size(); i++)
    {
        const glm::dvec3 a = f.poly[i], b = f.poly[(i + 1) % f.poly.size()];
        glm::dvec3       in = glm::cross(f.normal, b - a);
        if (glm::length(in) < 1e-9)
        {
            continue;
        }
        in = glm::normalize(in);
        if (glm::dot(in, j.centre - a) < 0.0)
        {
            in = -in;
        }
        j.edges.pushBack(glm::dvec4{in, glm::dot(in, a)});
    }
}

// Whether world surface `s` and face `f`, in one plane, share more than an edge (both convex: no edge of either has all
// of the other past it).
[[nodiscard]] bool facesMeet(const qmodel_t& w, const msurface_t& s, const Face& f)
{
    const auto vert = [&](int k)
    {
        const int    e = w.surfedges[s.firstedge + k];
        const float* v = w.vertexes[e >= 0 ? w.edges[e].v[0] : w.edges[-e].v[1]].position;
        return glm::dvec3{v[0], v[1], v[2]};
    };
    const auto corner = [&](int k) { return f.poly[static_cast<za::SizeT>(k)]; };
    const auto parted = [&](const auto& a, int na, const auto& b, int nb)
    {
        glm::dvec3 middle{0.0};
        for (int k = 0; k < na; k++)
        {
            middle += a(k) / static_cast<double>(na);
        }
        for (int k = 0; k < na; k++)
        {
            const glm::dvec3 from = a(k);
            glm::dvec3       in   = glm::cross(f.normal, a((k + 1) % na) - from);
            const double     len  = glm::length(in);
            if (len < 1e-6)
            {
                continue;
            }
            in /= glm::dot(in, middle - from) < 0.0 ? -len : len;
            double deepest = -1e30;
            for (int i = 0; i < nb; i++)
            {
                deepest = za::max(deepest, glm::dot(in, b(i) - from));
            }
            if (deepest < 0.1)
            {
                return true;
            }
        }
        return false;
    };
    const int n = static_cast<int>(f.poly.size());
    return s.numedges >= 3 && n >= 3 && !parted(vert, s.numedges, corner, n) && !parted(corner, n, vert, s.numedges);
}

void beginFace(Job& j)
{
    const Face&      f   = j.faces[static_cast<za::SizeT>(j.face)];
    const Map&       map = j.maps[static_cast<za::SizeT>(j.face)];
    const MapLights& m   = lights();
    // (a carved world's piece: the world's lit surfaces in this face's plane, whose compiled light it takes)
    j.worldOn.clear();
    j.worldShown.clear();
    if (const qmodel_t* w = currentWorld(); w && j.worldPiece)
    {
        // (worldcells: the surfaces in the cells round the face's luxels -- its polygon grown by two luxels and the
        // lookup's unit -- in the model's order, when the index is this world's; else every surface as before)
        const double step = map.step / za::max(za::min(glm::length(glm::dvec3{f.s}), glm::length(glm::dvec3{f.t})), 1e-3);
        glm::dvec3 plo{1e30}, phi{-1e30};
        for (const glm::dvec3& p : f.poly)
        {
            plo = glm::min(plo, p);
            phi = glm::max(phi, p);
        }
        const bool near = worldSurfaceCells.valid() && worldSurfaceCells.world == w && !f.poly.empty();
        if (near)
        {
            cells::listIn(worldSurfaceCells,
                          glm::vec3{plo - (2.0 * step + 2.0)},
                          glm::vec3{phi + (2.0 * step + 2.0)},
                          j.nearSurfaces);
        }
        const int count = near ? static_cast<int>(j.nearSurfaces.size()) : w->nummodelsurfaces;
        for (int k = 0; k < count; k++)
        {
            const int         i = near ? static_cast<int>(j.nearSurfaces[static_cast<za::SizeT>(k)]) : k;
            const msurface_t& s = w->surfaces[w->firstmodelsurface + i];
            if ((s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) || !s.samples || !s.texinfo)
            {
                continue;
            }
            const double     side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
            const glm::dvec3 sn{s.plane->normal[0] * side, s.plane->normal[1] * side, s.plane->normal[2] * side};
            if (glm::dot(sn, f.normal) > 0.999 && za::abs(s.plane->dist * side - f.dist) < 0.1)
            {
                j.worldOn.pushBack(&s);
                noteWorldRead(j.out.worldReads, i); // (carvefast3: its light read at the luxels on it)
            }
        }
        j.worldOnFaces += j.worldOn.empty() ? 0 : 1;
        for (const msurface_t* s : j.worldOn)
        {
            if (facesMeet(*w, *s, f))
            {
                j.worldShown.pushBack(s);
            }
        }
    }
    za::U8 styles[4];
    int    numStyles = 0;
    candidates(f, m, j.lights, styles, numStyles);
    // (the layout's styles are the ones baked: a light of another style left out)
    za::SizeT keep = 0;
    for (za::SizeT i = 0; i < j.lights.size(); i++)
    {
        const int style = m.lights[static_cast<za::SizeT>(j.lights[i])].style;
        bool      in    = false;
        for (int s = 0; s < map.numStyles; s++)
        {
            in = in || map.styles[s] == style;
        }
        if (in)
        {
            j.lights[keep++] = j.lights[i];
        }
    }
    j.lights.resize(keep);
    faceFrame(j, f);
    j.crater     = vr_brush_bake_fill.value > 0.f && compiledSolid(j.centre + f.normal);
    j.middleOpen = !inSolid(j.centre + f.normal, j.id);
    j.residual   = j.crater ? glm::dvec3{0.0} : residualFor(f, m, j.id, j.out.worldReads);
    j.lit.clear();
    j.lit.resize(static_cast<za::SizeT>(map.w * map.h), 0);
    j.craterLuxels.clear();
    j.craterLuxels.resize(j.crater ? static_cast<za::SizeT>(map.w * map.h) : 0);
    // The lux frame (VR_FillSurfaceLux's): the texture's s axis on the face, the normal crossed with it, the normal.
    glm::dvec3 t = glm::dvec3{f.s} - f.normal * glm::dot(glm::dvec3{f.s}, f.normal);
    t            = glm::length(t) > 1e-6 ? glm::normalize(t) : glm::dvec3{1.0, 0.0, 0.0};
    j.lux0       = t;
    j.lux1       = glm::cross(f.normal, t);
    j.luxel      = 0;
}

// A luxel's own place on the face's plane (its texture's grid), in its polygon or past an edge of it.
[[nodiscard]] glm::dvec3 gridPoint(const Job& j, const Face& f, const Map& map, int i, int k)
{
    return j.toWorld * glm::dvec3{map.s0 + i * map.step - f.s.w, map.t0 + k * map.step - f.t.w, f.dist};
}

// The point a luxel lights: its place on the face's plane, kept inside its polygon (a luxel past an edge lit as the
// edge is), a unit off the face; moved towards the face's middle while it is in solid (the world's or another
// brush's: a small face's luxels lie on its edges, where a neighbour at a sharp corner covers them -- carvelight),
// if the middle is open itself (a face wholly under a neighbour: left where it is, not lit).
[[nodiscard]] glm::dvec3 luxelPoint(const Job& j, const Face& f, const Map& map, int i, int k)
{
    glm::dvec3 p = gridPoint(j, f, map, i, k);
    for (int pass = 0; pass < 3; pass++)
    {
        for (const glm::dvec4& e : j.edges)
        {
            const double d = glm::dot(glm::dvec3{e}, p) - e.w;
            if (d < 0.5)
            {
                p += glm::dvec3{e} * (0.5 - d);
            }
        }
    }
    glm::dvec3 q = p + f.normal;
    for (int tries = 0; tries < 6 && j.middleOpen && inSolid(q, j.id); tries++)
    {
        p += (j.centre - p) * 0.35;
        q = p + f.normal;
    }
    return q;
}

// One luxel of the face being baked (all its styles), into the job's texels.
// World surface `s`'s compiled light at p (on it) in light style `style` (bilinear between its luxels, 16 apart from
// its texture's mins: the texels the world draws there); 0 where the surface has none of that style.
[[nodiscard]] glm::dvec3 worldLuxel(const msurface_t& s, const glm::dvec3& p, int style)
{
    const int smax = (s.extents[0] >> 4) + 1, tmax = (s.extents[1] >> 4) + 1;
    for (int slot = 0; slot < MAXLIGHTMAPS && s.styles[slot] != 255; slot++)
    {
        if (s.styles[slot] != style)
        {
            continue;
        }
        const float* v[2] = {s.texinfo->vecs[0], s.texinfo->vecs[1]};
        double       c[2];
        for (int a = 0; a < 2; a++)
        {
            c[a] = (p.x * v[a][0] + p.y * v[a][1] + p.z * v[a][2] + v[a][3] - s.texturemins[a]) / 16.0;
        }
        const double x  = za::clamp(c[0], 0.0, static_cast<double>(smax - 1)),
                     y  = za::clamp(c[1], 0.0, static_cast<double>(tmax - 1));
        const int    x0 = static_cast<int>(x), y0 = static_cast<int>(y);
        const int    x1 = za::min(x0 + 1, smax - 1), y1 = za::min(y0 + 1, tmax - 1);
        const double fx = x - x0, fy = y - y0;
        const byte*  lm = s.samples + static_cast<za::SizeT>(slot) * static_cast<za::SizeT>(smax * tmax * 3);
        const auto   at = [&](int px, int py)
        {
            const byte* t = lm + (py * smax + px) * 3;
            return glm::dvec3{t[0], t[1], t[2]};
        };
        return (at(x0, y0) * (1.0 - fx) + at(x1, y0) * fx) * (1.0 - fy) + (at(x0, y1) * (1.0 - fx) + at(x1, y1) * fx) * fy;
    }
    return glm::dvec3{0.0};
}

// World surface `s`'s light direction at its luxel nearest p, as the world draws it (VR_FillSurfaceLux); 0: it has none
// (no .lux: the shader guesses there, and must in a piece's face on it too).
[[nodiscard]] unsigned worldLux(const msurface_t& s, const glm::dvec3& p)
{
    const int smax = (s.extents[0] >> 4) + 1, tmax = (s.extents[1] >> 4) + 1;
    int       c[2];
    for (int a = 0; a < 2; a++)
    {
        const float* v = s.texinfo->vecs[a];
        c[a] = za::clamp(static_cast<int>(
                             za::floor((p.x * v[0] + p.y * v[1] + p.z * v[2] + v[3] - s.texturemins[a]) / 16.0 + 0.5)),
                         0,
                         (a ? tmax : smax) - 1);
    }
    return VR_SurfaceLuxel(&s, c[1] * smax + c[0]);
}

void bakeLuxel(Job& j)
{
    const Face&      f   = j.faces[static_cast<za::SizeT>(j.face)];
    const Map&       map = j.maps[static_cast<za::SizeT>(j.face)];
    const MapLights& m   = lights();
    const int        i = j.luxel % map.w, k = j.luxel / map.w;
    const glm::dvec3 q = luxelPoint(j, f, map, i, k);
    // A carved world's piece whose face lies on the world's own (the part of a promoted brush no carve cut): the
    // compiled lightmap there, so it looks as the world it replaces did (geomodB: "their texture changes").
    // (tested and read on the face: the luxel's point q is a unit off it, which the plane test's tolerance of a unit
    // took or not by rounding -- most of a crater's floor-top luxels were lit by the lights instead, ~20% brighter than
    // the floor round them, geomoddraw)
    // darksquare: the surface holding that point, read at the luxel's own place (worldLuxel keeps it on the surface's
    // lightmap). Read at the point itself, a luxel past the piece's edge had the edge's light instead of the world's luxel
    // there, and the filter bent the light near every cut: faint patches as wide as a luxel all round an untouched wall.
    const glm::dvec3  onFace = q - f.normal, own = gridPoint(j, f, map, i, k);
    const msurface_t* world = nullptr;
    // (a surface the face shows a part of, the one the point is on before one it is only beside: a neighbour it shows
    // nothing of holds a point at the edge too, with other light in its luxel there)
    const za::Vector<const msurface_t*>& on = j.worldShown.empty() ? j.worldOn : j.worldShown;
    for (const double tol : {0.01, 0.5})
    {
        for (za::SizeT n = 0; !world && n < on.size(); n++)
        {
            world = surfaceHolds(currentWorld(), on[n], onFace, tol) ? on[n] : nullptr;
        }
    }
    const bool held = world != nullptr;
    // (no surface holds it -- a part another brush covered, or a cut -- but the filter blends it into the light of a
    // surface the face shows a part of, whose lightmap has that very luxel: that one, the nearest surface's. Lit here
    // instead, it lay black or bright across the untouched part beside it.)
    double nearest = 1e30;
    for (za::SizeT n = 0; !held && n < j.worldShown.size(); n++)
    {
        const msurface_t* s = j.worldShown[n];
        const double c0 = glm::dot(own, glm::dvec3{s->texinfo->vecs[0][0], s->texinfo->vecs[0][1], s->texinfo->vecs[0][2]}) +
                          s->texinfo->vecs[0][3] - s->texturemins[0];
        const double c1 = glm::dot(own, glm::dvec3{s->texinfo->vecs[1][0], s->texinfo->vecs[1][1], s->texinfo->vecs[1][2]}) +
                          s->texinfo->vecs[1][3] - s->texturemins[1];
        if (c0 < -0.1 || c0 > s->extents[0] + 0.1 || c1 < -0.1 || c1 > s->extents[1] + 0.1)
        {
            continue;
        }
        const glm::dvec3 lo{s->mins[0], s->mins[1], s->mins[2]}, hi{s->maxs[0], s->maxs[1], s->maxs[2]};
        const double     away = glm::length(own - glm::clamp(own, lo, hi));
        if (away < nearest)
        {
            nearest = away;
            world   = s;
        }
    }
    if (world)
    {
        for (int st = 0; st < map.numStyles; st++)
        {
            const int x = map.x + st * map.w + i, y = map.y + k;
            if (x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
            {
                j.out.light[static_cast<za::SizeT>(y * rectWidth + x)] = brushlightPack(
                    worldLuxel(*world, own, map.styles[st]));
            }
        }
        // darksquare: and where it comes from. Left straight on, the whole cell's bumps and their shade showed another
        // light than the wall round it.
        if (const int x = map.x + i, y = map.y + k; x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
        {
            j.out.lux[static_cast<za::SizeT>(y * rectWidth + x)] = worldLux(*world, own);
        }
        j.lit[static_cast<za::SizeT>(j.luxel)] = 1;
        j.luxels++;
        j.worldLuxels++;
        j.luxel++;
        return;
    }
    glm::dvec3 acc[4]{glm::dvec3{0.0}, glm::dvec3{0.0}, glm::dvec3{0.0}, glm::dvec3{0.0}};
    glm::dvec3 dir{0.0}, way;
    // (still in solid: under a neighbour or the world, no light of its own -- spreadFace)
    const bool solid                       = inSolid(q, j.id);
    j.lit[static_cast<za::SizeT>(j.luxel)] = solid ? 0 : 1;
    for (const int li : j.lights)
    {
        if (solid)
        {
            break;
        }
        const Light& l = m.lights[static_cast<za::SizeT>(li)];
        const double v = share(l, q, f.normal, way);
        if (v * rangeScale < 0.25)
        {
            continue;
        }
        j.traces++;
        if (!clearLine(q, l.origin, j.id))
        {
            continue;
        }
        int s = 0;
        while (s < map.numStyles && map.styles[s] != l.style)
        {
            s++;
        }
        if (s < map.numStyles)
        {
            acc[s] += l.colour * v;
            dir += way * (v * (l.colour.r + l.colour.g + l.colour.b));
        }
    }
    glm::dvec3 sun;
    if (!solid && sunAt(m, q, f.normal, j.id, sun))
    {
        acc[0] += sun;
        dir += -m.sunDir * (sun.r + sun.g + sun.b);
    }
    acc[0] = glm::max(acc[0], m.minlight);
    // A crater's luxel: its first style is the openings' light where the lights' own is less (fillFace, when the
    // face's luxels are done: here the lights' own), the fill made at every other luxel each way.
    if (j.crater && !solid)
    {
        Job::CraterLuxel& c = j.craterLuxels[static_cast<za::SizeT>(j.luxel)];
        if ((i & 1) == 0 && (k & 1) == 0)
        {
            bool stopped = false;
            c.fill       = craterFill(q, f.normal, j.id, j.out.worldReads, &stopped);
            if (stopped)
            {
                return; // (this luxel again in the next slice)
            }
            c.filled = true;
        }
        c.own    = true;
        c.lights = acc[0] * rangeScale;
        c.others = glm::dvec3{0.0};
        for (int s = 1; s < map.numStyles; s++)
        {
            c.others += acc[s] * (rangeScale * bakes.styles.level[map.styles[s] < MAX_LIGHTSTYLES ? map.styles[s] : 0] /
                                  normalStyle);
        }
    }
    for (int s = 0; s < map.numStyles; s++)
    {
        glm::dvec3 bytes = acc[s] * rangeScale;
        if (s == 0 && !j.crater)
        {
            bytes += j.residual;
        }
        bytes *= j.shade;
        const int x = map.x + s * map.w + i, y = map.y + k;
        if (x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
        {
            j.out.light[static_cast<za::SizeT>(y * rectWidth + x)] = brushlightPack(bytes);
        }
    }
    // (the light's way where the first style is: the shader reads one)
    const int x = map.x + i, y = map.y + k;
    if (x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
    {
        unsigned luxel = straightOn;
        if (!j.worldShown.empty() && !j.worldShown[0]->luxsamples)
        {
            luxel = 0u; // (the face's other luxels, the world's, have no direction: the filter can't mix the two)
        }
        else if (glm::length(dir) > 1e-6)
        {
            const glm::dvec3 d   = glm::normalize(dir);
            const auto       enc = [](double v)
            { return static_cast<unsigned>(za::clamp(v * 127.5 + 127.5, 0.0, 255.0) + 0.5); };
            luxel = enc(glm::dot(d, j.lux0)) | (enc(glm::dot(d, j.lux1)) << 8) | (enc(glm::dot(d, f.normal)) << 16) |
                    0xff000000u;
        }
        j.out.lux[static_cast<za::SizeT>(y * rectWidth + x)] = luxel;
    }
    j.luxels++;
    j.luxel++;
}

// A crater face's luxels are baked: the fill of those it was not made at, from the luxels beside them it was made
// at (every other one each way: the nearer weighing more; none lit there: made at the luxel now), and each luxel's
// first style written: the fill (times vr_brush_bake_fill, less the other styles' share of it: it holds every
// style's light at its average) where the lights' own light is less. Never their sum: the fill is the compiled light
// of the surfaces round the crater, the same lights' (carvelight: a face that saw both was twice as bright).
void fillFace(Job& j)
{
    if (!j.crater)
    {
        return;
    }
    const Face&  f   = j.faces[static_cast<za::SizeT>(j.face)];
    const Map&   map = j.maps[static_cast<za::SizeT>(j.face)];
    const int    w = map.w, h = map.h;
    const double scale = static_cast<double>(vr_brush_bake_fill.value);
    for (int k = 0; k < h; k++)
    {
        for (int i = 0; i < w; i++)
        {
            Job::CraterLuxel& c = j.craterLuxels[static_cast<za::SizeT>(k * w + i)];
            if (!c.own)
            {
                continue;
            }
            if (!c.filled)
            {
                glm::dvec3 sum{0.0};
                double     weights = 0.0;
                for (int dk = (k & 1) ? -1 : 0; dk <= ((k & 1) ? 1 : 0); dk += 2)
                {
                    for (int di = (i & 1) ? -1 : 0; di <= ((i & 1) ? 1 : 0); di += 2)
                    {
                        const int ni = i + di, nk = k + dk;
                        if (ni < w && nk < h && j.craterLuxels[static_cast<za::SizeT>(nk * w + ni)].filled)
                        {
                            sum += j.craterLuxels[static_cast<za::SizeT>(nk * w + ni)].fill;
                            weights += 1.0;
                        }
                    }
                }
                c.fill = weights > 0.0
                             ? sum / weights
                             : craterFill(luxelPoint(j, f, map, i, k), f.normal, j.id, j.out.worldReads, nullptr);
            }
            const int x = map.x + i, y = map.y + k;
            if (x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
            {
                j.out.light[static_cast<za::SizeT>(y * rectWidth + x)] = brushlightPack(
                    glm::max(c.lights, c.fill * scale - c.others) * j.shade);
            }
        }
    }
}

// The face's luxels are baked: those whose point was in solid (under a neighbouring brush or the world: never seen
// themselves) take the light of the lit ones beside them, ring by ring. The lightmap's filter draws a lit luxel
// blended with them: a face went dark towards each neighbour that covers a part of it (carvelight).
void spreadFace(Job& j)
{
    const Map& map = j.maps[static_cast<za::SizeT>(j.face)];
    const int  w = map.w, h = map.h;
    const auto texel = [&](za::Vector<unsigned>& texels, int st, int i, int k) -> unsigned*
    {
        const int x = map.x + st * w + i, y = map.y + k;
        return x >= 0 && x < rectWidth && y >= 0 && y < rectHeight
                   ? &texels[static_cast<za::SizeT>(y * rectWidth + x)]
                   : nullptr;
    };
    // (`to`, a luxel in solid: the mean of the lit luxels round it, a byte each)
    const auto mean = [&](za::Vector<unsigned>& texels, int st, int i, int k)
    {
        unsigned sum[4]{0, 0, 0, 0}, n = 0;
        for (int dk = -1; dk <= 1; dk++)
        {
            for (int di = -1; di <= 1; di++)
            {
                const int ni = i + di, nk = k + dk;
                const unsigned* from = ni >= 0 && ni < w && nk >= 0 && nk < h && j.lit[static_cast<za::SizeT>(nk * w + ni)]
                                           ? texel(texels, st, ni, nk)
                                           : nullptr;
                if (from)
                {
                    for (int b = 0; b < 4; b++)
                    {
                        sum[b] += (*from >> (8 * b)) & 0xffu;
                    }
                    n++;
                }
            }
        }
        unsigned* to = texel(texels, st, i, k);
        if (to && n)
        {
            *to = 0;
            for (int b = 0; b < 4; b++)
            {
                *to |= ((sum[b] + n / 2) / n) << (8 * b);
            }
        }
    };
    for (int pass = 0; pass < w + h; pass++)
    {
        bool more = false, left = false;
        j.spread = j.lit;
        for (int k = 0; k < h; k++)
        {
            for (int i = 0; i < w; i++)
            {
                if (j.lit[static_cast<za::SizeT>(k * w + i)])
                {
                    continue;
                }
                bool beside = false;
                for (int dk = -1; dk <= 1 && !beside; dk++)
                {
                    for (int di = -1; di <= 1 && !beside; di++)
                    {
                        const int ni = i + di, nk = k + dk;
                        beside = ni >= 0 && ni < w && nk >= 0 && nk < h && j.lit[static_cast<za::SizeT>(nk * w + ni)];
                    }
                }
                if (!beside)
                {
                    left = true;
                    continue;
                }
                for (int st = 0; st < map.numStyles; st++)
                {
                    mean(j.out.light, st, i, k);
                }
                mean(j.out.lux, 0, i, k);
                j.spread[static_cast<za::SizeT>(k * w + i)] = 1;
                more                                        = true;
            }
        }
        j.lit.swap(j.spread);
        if (!more || !left)
        {
            break;
        }
    }
}

} // namespace

void prepare()
{
    (void)lights();
}

void layout(const za::Vector<Face>& faces, za::Vector<Map>& out)
{
    const MapLights& m = lights();
    out.clear();
    out.resize(faces.size());
    za::Vector<int> scratch;
    // (each face's styles and s, t ranges once)
    za::Vector<glm::dvec4> ranges;
    for (za::SizeT k = 0; k < faces.size(); k++)
    {
        const Face& f = faces[k];
        candidates(f, m, scratch, out[k].styles, out[k].numStyles);
        glm::dvec4 r{1e30, -1e30, 1e30, -1e30};
        for (const glm::dvec3& p : f.poly)
        {
            const double s = glm::dot(p, glm::dvec3{f.s}) + f.s.w, t = glm::dot(p, glm::dvec3{f.t}) + f.t.w;
            r = glm::dvec4{za::min(r.x, s), za::max(r.y, s), za::min(r.z, t), za::max(r.w, t)};
        }
        ranges.pushBack(r);
    }
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): a k/16 step: no drift that changes the count
    for (double step = za::clamp(static_cast<double>(vr_brush_luxel.value), 2.0, 64.0); step <= 65536.0; step *= 2.0)
    {
        for (za::SizeT k = 0; k < faces.size(); k++)
        {
            Map&              mp = out[k];
            const glm::dvec4& r  = ranges[k];
            const double      bs = za::floor(r.x / step), bt = za::floor(r.z / step);
            mp.step = step;
            mp.s0   = bs * step;
            mp.t0   = bt * step;
            mp.w    = static_cast<int>(za::ceil(r.y / step) - bs) + 1;
            mp.h    = static_cast<int>(za::ceil(r.w / step) - bt) + 1;
        }
        if (pack(out))
        {
            return;
        }
    }
}

bool pack(za::Vector<Map>& maps)
{
    // Shelves, the tallest first.
    za::Vector<int> order;
    for (za::SizeT k = 0; k < maps.size(); k++)
    {
        order.pushBack(static_cast<int>(k));
    }
    za::stableSort(order.begin(), order.end(), [&](int a, int b) {
        return maps[static_cast<za::SizeT>(a)].h > maps[static_cast<za::SizeT>(b)].h;
    });
    int x = 0, y = 0, shelf = 0;
    for (const int k : order)
    {
        Map&      mp = maps[static_cast<za::SizeT>(k)];
        const int w  = mp.w * mp.numStyles;
        if (w > rectWidth || mp.h > rectHeight)
        {
            return false;
        }
        if (x + w > rectWidth)
        {
            x = 0;
            y += shelf;
            shelf = 0;
        }
        if (y + mp.h > rectHeight)
        {
            return false;
        }
        mp.x = x;
        mp.y = y;
        x += w;
        shelf = za::max(shelf, mp.h);
    }
    return true;
}

glm::vec3 flatLight(const qmodel_t* world, const Face& f, const StyleLevels& styles, double shadeShare)
{
    glm::dvec3 c = worldLight(world, centreOf(f) + f.normal * 4.0, styles);
    if (c.x < 0.0)
    {
        c = glm::dvec3{24.0};
    }
    const double n     = f.normal.z;
    const double shade = n >= 0.0 ? 0.8 + 0.2 * n : 0.8 + 0.25 * n;
    c *= 1.0 + (shade - 1.0) * za::clamp(shadeShare, 0.0, 1.0);
    return glm::vec3{c};
}

namespace
{

// The first world surface with a lightmap that segment a -> b crosses, and where (RecursiveLightPoint's walk of the
// render BSP, any way, not only down); false: none. Reads only the world (any thread).
// NOLINTNEXTLINE(misc-no-recursion): the BSP's depth
bool firstLitSurface(const qmodel_t& w, const mnode_t* node, glm::dvec3 a, const glm::dvec3& b, const msurface_t*& hit, glm::dvec3& at)
{
    while (node && node->contents >= 0)
    {
        const mplane_t*  pl = node->plane;
        const glm::dvec3 n{pl->normal[0], pl->normal[1], pl->normal[2]};
        const double     front = glm::dot(a, n) - pl->dist, back = glm::dot(b, n) - pl->dist;
        const int        near = front < 0.0 ? 1 : 0;
        if ((back < 0.0) == (front < 0.0))
        {
            node = node->children[near];
            continue;
        }
        const glm::dvec3 mid = a + (b - a) * (front / (front - back));
        if (firstLitSurface(w, node->children[near], a, mid, hit, at))
        {
            return true;
        }
        const msurface_t* s = w.surfaces + node->firstsurface;
        for (unsigned i = 0; i < node->numsurfaces; i++, s++)
        {
            if ((s->flags & (SURF_DRAWTILED | SURF_DRAWSKY | SURF_DRAWTURB)) || !s->samples || !s->texinfo)
            {
                continue;
            }
            if (surfaceHolds(&w, s, mid, 0.5))
            {
                hit = s;
                at  = mid;
                return true;
            }
        }
        node = node->children[1 - near];
        a    = mid;
    }
    return false;
}

[[nodiscard]] glm::dvec3 facingOf(const msurface_t& s)
{
    const double side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
    return glm::dvec3{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]} * side;
}

} // namespace

void seed(const qmodel_t*         world,
          const za::Vector<Face>& faces,
          const za::Vector<Map>&  maps,
          const StyleLevels&      styles,
          double                  shadeShare,
          double                  shade,
          Texels&                 out)
{
    out.light.clear();
    out.light.resize(static_cast<za::SizeT>(rectWidth * rectHeight), 0xff000000u);
    out.lux.clear();
    out.lux.resize(static_cast<za::SizeT>(rectWidth * rectHeight), straightOn);
    const qmodel_t*  w   = world;          // (the lightmaps and the render BSP: R_LightPoint's)
    const qmodel_t*  hw  = currentWorld(); // (the compiled hull: what the map had solid)
    const bool       lit = w && w->lightdata && w->nodes;
    const MapLights& m   = lights(); // (read before: prepare)
    Job              j;
    for (za::SizeT k = 0; k < faces.size() && k < maps.size(); k++)
    {
        const Face& f   = faces[k];
        const Map&  map = maps[k];
        if (f.poly.empty())
        {
            continue;
        }
        faceFrame(j, f);
        bool       haveFlat = false;
        glm::dvec3 flat{0.0};
        za::U8     faceStyles[4];
        int        faceNumStyles = 0;
        candidates(f, m, j.lights, faceStyles, faceNumStyles);
        // The first style's lights' direct light at p facing n, unshadowed (lightmap units, as the bake adds them).
        const auto direct = [&](const glm::dvec3& p, const glm::dvec3& n)
        {
            glm::dvec3 sum{0.0}, way;
            for (const int li : j.lights)
            {
                const Light& l = m.lights[static_cast<za::SizeT>(li)];
                if (l.style == 0 && glm::dot(n, l.origin - p) > 0.0)
                {
                    sum += l.colour * (share(l, p, n, way) * rangeScale);
                }
            }
            return sum;
        };
        for (int row = 0; row < map.h; row++)
        {
            for (int col = 0; col < map.w; col++)
            {
                // (the luxel's point as the bake's luxelPoint places it, without its carved-world test: the hull may
                // change while a layout runs on the pool)
                const glm::dvec3 own = gridPoint(j, f, map, col, row);
                glm::dvec3       p   = own;
                for (int pass = 0; pass < 3; pass++)
                {
                    for (const glm::dvec4& e : j.edges)
                    {
                        const double d = glm::dot(glm::dvec3{e}, p) - e.w;
                        if (d < 0.5)
                        {
                            p += glm::dvec3{e} * (0.5 - d);
                        }
                    }
                }
                const glm::dvec3  q = p + f.normal;
                glm::dvec3        light[4]{glm::dvec3{0.0}, glm::dvec3{0.0}, glm::dvec3{0.0}, glm::dvec3{0.0}};
                bool              got   = false;
                double            scale = shade;
                const msurface_t* s     = nullptr;
                glm::dvec3        at{0.0};
                if (lit && firstLitSurface(*w, w->nodes, q, q - f.normal * 3.0, s, at) &&
                    glm::dot(facingOf(*s), f.normal) > 0.99)
                {
                    // (on the world's own surface: its light, as the bake's worldOn gives it, unshaded)
                    for (int st = 0; st < map.numStyles; st++)
                    {
                        light[st] = worldLuxel(*s, own, map.styles[st]);
                    }
                    if (const int x = map.x + col, y = map.y + row; x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
                    {
                        out.lux[static_cast<za::SizeT>(y * rectWidth + x)] = worldLux(*s, own);
                    }
                    got   = true;
                    scale = 1.0;
                }
                else if (lit && hw)
                {
                    vec3_t qf{static_cast<float>(q.x), static_cast<float>(q.y), static_cast<float>(q.z)};
                    if (SV_HullPointContents(const_cast<hull_t*>(&hw->hulls[0]), hw->hulls[0].firstclipnode, qf) ==
                        CONTENTS_SOLID)
                    {
                        double           weights = 0.0;
                        const glm::dvec3 here    = direct(q, f.normal);
                        for (int axis = 0; axis < 6; axis++)
                        {
                            glm::dvec3 d{0.0};
                            d[axis / 2]         = (axis & 1) ? -1.0 : 1.0;
                            const double toward = 0.5 + 0.5 * glm::dot(d, f.normal);
                            if (toward < 0.01 || !firstLitSurface(*w, w->nodes, q, q + d * 128.0, s, at) ||
                                glm::dot(facingOf(*s), d) <= 0.0)
                            {
                                continue; // (behind the face, or no surface where the solid ends that way)
                            }
                            const double weight = toward * 32.0 / (32.0 + glm::length(at - q));
                            // (the first style turned to the face: the surface's light less the share of the lights'
                            // direct light it shows (as much of their unshadowed light as its light holds), plus that
                            // share as the face, facing its own way, would have it)
                            const glm::dvec3 ne    = facingOf(*s);
                            const glm::dvec3 there = worldLuxel(*s, at, 0);
                            const glm::dvec3 lit0  = direct(at + ne, ne);
                            const double     shown = there.r + there.g + there.b, could = lit0.r + lit0.g + lit0.b;
                            const double     seen = could > 1.0 ? za::clamp(shown / could, 0.0, 1.0) : 0.0;
                            light[0] += glm::max(there + (here - lit0) * seen, glm::dvec3{0.0}) * weight;
                            for (int st = 1; st < map.numStyles; st++)
                            {
                                light[st] += worldLuxel(*s, at, map.styles[st]) * weight;
                            }
                            weights += weight;
                        }
                        if (weights > 0.0)
                        {
                            for (int st = 0; st < map.numStyles; st++)
                            {
                                light[st] /= weights;
                            }
                            got = true;
                        }
                    }
                }
                if (!got)
                {
                    if (!haveFlat)
                    {
                        flat     = glm::dvec3{flatLight(w, f, styles, shadeShare)};
                        haveFlat = true;
                    }
                    light[0] = flat;
                }
                for (int st = 0; st < map.numStyles; st++)
                {
                    const int x = map.x + st * map.w + col, y = map.y + row;
                    if (x >= 0 && x < rectWidth && y >= 0 && y < rectHeight)
                    {
                        out.light[static_cast<za::SizeT>(y * rectWidth + x)] = brushlightPack(light[st] * scale);
                    }
                }
            }
        }
    }
}

double groupShade(int group)
{
    return group == geomod::bedrockGroup ? za::clamp(static_cast<double>(vr_brush_bedrock_shade.value), 0.0, 1.0) : 1.0;
}

void blendTexels(const unsigned* from, const unsigned* to, za::SizeT n, unsigned a, unsigned* out)
{
    for (za::SizeT i = 0; i < n; i++)
    {
        const unsigned f = from[i], g = to[i];
        unsigned       o = 0;
        for (int sh = 0; sh < 32; sh += 8)
        {
            const unsigned x = (f >> sh) & 255u, y = (g >> sh) & 255u;
            o |= ((x * (256u - a) + y * a + 128u) >> 8) << sh;
        }
        out[i] = o;
    }
}

bool drawnDiffers(const za::Vector<Map>& maps)
{
    for (const Map& m : maps)
    {
        if (m.numStyles >= 3)
        {
            return true;
        }
    }
    return false;
}

void drawnTexels(const za::Vector<Map>& maps, const unsigned* light, unsigned* out)
{
    ZA_MEMCPY(out, light, static_cast<za::SizeT>(rectWidth * rectHeight) * sizeof(unsigned));
    for (const Map& m : maps)
    {
        if (m.numStyles < 3 || m.x < 0 || m.y < 0 || m.x + 3 * m.w > rectWidth || m.y + m.h > rectHeight)
        {
            continue;
        }
        for (int k = 0; k < m.h; k++)
        {
            for (int i = 0; i < m.w; i++)
            {
                unsigned rgb[3]{0u, 0u, 0u};
                for (int st = 0; st < m.numStyles && m.x + st * m.w + i < rectWidth; st++)
                {
                    const unsigned c = light[(m.y + k) * rectWidth + m.x + st * m.w + i];
                    for (int ch = 0; ch < 3; ch++)
                    {
                        rgb[ch] |= ((c >> (8 * ch)) & 255u) << (8 * st);
                    }
                }
                for (int ch = 0; ch < 3; ch++)
                {
                    out[(m.y + k) * rectWidth + m.x + ch * m.w + i] = rgb[ch];
                }
            }
        }
    }
}

unsigned drawnStyle(const Map& m, const unsigned* drawn, int i, int k, int st)
{
    const unsigned* row = drawn + (m.y + k) * rectWidth + m.x + i;
    if (m.numStyles < 3)
    {
        return row[st * m.w] & 0xffffffu;
    }
    return ((row[0] >> (8 * st)) & 255u) | (((row[m.w] >> (8 * st)) & 255u) << 8) |
           (((row[2 * m.w] >> (8 * st)) & 255u) << 16);
}

bool surfaceHolds(const void* world, const void* surf, const glm::dvec3& p, double tol)
{
    const qmodel_t*   m    = static_cast<const qmodel_t*>(world);
    const msurface_t& s    = *static_cast<const msurface_t*>(surf);
    const double      side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
    const glm::dvec3  n{s.plane->normal[0] * side, s.plane->normal[1] * side, s.plane->normal[2] * side};
    if (za::abs(glm::dot(n, p) - s.plane->dist * side) > tol)
    {
        return false;
    }
    const auto vert = [&](int k)
    {
        const int    e = m->surfedges[s.firstedge + k];
        const float* v = m->vertexes[e >= 0 ? m->edges[e].v[0] : m->edges[-e].v[1]].position;
        return glm::dvec3{v[0], v[1], v[2]};
    };
    glm::dvec3 c{0.0};
    for (int k = 0; k < s.numedges; k++)
    {
        c += vert(k) / static_cast<double>(s.numedges);
    }
    for (int k = 0; k < s.numedges; k++)
    {
        const glm::dvec3 a = vert(k), b = vert((k + 1) % s.numedges);
        glm::dvec3       in  = glm::cross(n, b - a);
        const double     len = glm::length(in);
        if (len < 1e-6)
        {
            continue;
        }
        in /= len;
        in = glm::dot(in, c - a) < 0.0 ? -in : in;
        if (glm::dot(in, p - a) < -tol)
        {
            return false;
        }
    }
    return s.numedges >= 3;
}

void compareWorld(const Face& f, const Map& map, const unsigned* light, const unsigned* lux, WorldDiff& out)
{
    const qmodel_t* w = currentWorld();
    if (!w || f.poly.empty())
    {
        return;
    }
    Job j;
    faceFrame(j, f);
    glm::dvec3 plo{1e30}, phi{-1e30};
    for (const glm::dvec3& p : f.poly)
    {
        plo = glm::min(plo, p);
        phi = glm::max(phi, p);
    }
    za::Vector<za::U32> items;
    cells::listIn(worldSurfaces(), glm::vec3{plo - 1.0}, glm::vec3{phi + 1.0}, items);
    const auto luxel = [&](int st, int i, int k)
    {
        const unsigned c = light[(map.y + k) * rectWidth + map.x + st * map.w + i];
        return glm::dvec3{c & 0xffu, (c >> 8) & 0xffu, (c >> 16) & 0xffu};
    };
    // (the face's own axes: along its texture's s, and across it)
    const glm::dvec3 sn = glm::dvec3{f.s} - f.normal * glm::dot(glm::dvec3{f.s}, f.normal);
    const glm::dvec3 u = glm::normalize(sn), v = glm::cross(f.normal, u);
    glm::dvec2       lo{1e30}, hi{-1e30};
    for (const glm::dvec3& p : f.poly)
    {
        const glm::dvec2 c{glm::dot(p - j.centre, u), glm::dot(p - j.centre, v)};
        lo = glm::min(lo, c);
        hi = glm::max(hi, c);
    }
    bool       any = false;
    const int  nu = static_cast<int>((hi.x - lo.x) / 4.0) + 1, nv = static_cast<int>((hi.y - lo.y) / 4.0) + 1;
    const auto over = [](const glm::dvec3& a) { return za::max(a.x, za::max(a.y, a.z)); };
    for (int c = 0; c < nu * nv; c++)
    {
        const glm::dvec3 p  = j.centre + u * (lo.x + 4.0 * (c % nu) + 1.0) + v * (lo.y + 4.0 * (c / nu) + 1.0);
        bool             in = true;
        for (const glm::dvec4& e : j.edges)
        {
            in = in && glm::dot(glm::dvec3{e}, p) - e.w > 0.1;
        }
        const msurface_t* on = nullptr;
        for (za::SizeT n = 0; in && !on && n < items.size(); n++)
        {
            const msurface_t& s    = w->surfaces[w->firstmodelsurface + static_cast<int>(items[n])];
            const double      side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
            if ((s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) || !s.samples || !s.texinfo ||
                glm::dot(glm::dvec3{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]} * side, f.normal) < 0.999)
            {
                continue;
            }
            on = surfaceHolds(w, &s, p, 0.05) ? &s : nullptr;
        }
        if (!on)
        {
            continue;
        }
        any             = true;
        const double x  = za::clamp((glm::dot(p, glm::dvec3{f.s}) + f.s.w - map.s0) / map.step, 0.0, map.w - 1.0);
        const double y  = za::clamp((glm::dot(p, glm::dvec3{f.t}) + f.t.w - map.t0) / map.step, 0.0, map.h - 1.0);
        const int    x0 = static_cast<int>(x), y0 = static_cast<int>(y);
        const int    x1 = za::min(x0 + 1, map.w - 1), y1 = za::min(y0 + 1, map.h - 1);
        double       most = 0.0;
        for (int st = 0; st < map.numStyles; st++)
        {
            const glm::dvec3 has  = glm::mix(glm::mix(luxel(st, x0, y0), luxel(st, x1, y0), x - x0),
                                             glm::mix(luxel(st, x0, y1), luxel(st, x1, y1), x - x0),
                                             y - y0);
            const glm::dvec3 want = worldLuxel(*on, p, map.styles[st]);
            const double     d    = over(glm::abs(has - want));
            most                  = za::max(most, d);
            if (d > out.worst)
            {
                out.worst = d;
                out.at    = p;
                out.has   = has;
                out.want  = want;
                ZA_MEMCPY(out.styles, on->styles, sizeof(out.styles));
            }
        }
        // (the luxel nearest, if the surface's lightmap has it)
        const int        nx = static_cast<int>(x + 0.5), ny = static_cast<int>(y + 0.5);
        const glm::dvec3 near = gridPoint(j, f, map, nx, ny);
        const unsigned   la = lux[(map.y + ny) * rectWidth + map.x + nx], lb = worldLux(*on, near);
        int              turn = 0;
        for (int b = 0; b < 32; b += 8)
        {
            turn = za::max(turn, za::abs(static_cast<int>((la >> b) & 0xffu) - static_cast<int>((lb >> b) & 0xffu)));
        }
        out.turned += turn > 8 ? 1 : 0;
        out.points++;
        out.differ += most > 2.0 ? 1 : 0;
        out.visible += most > 8.0 ? 1 : 0;
    }
    out.faces += any ? 1 : 0;
}

const cells::Index& worldSurfaces()
{
    ensureWorldSurfaceCells();
    return worldSurfaceCells;
}

bool worldSurfacesReady()
{
    if (worldSurfaceJob.valid() && !worldSurfaceJob.ready())
    {
        return false;
    }
    buildWorldSurfaceCells(true);
    return worldSurfaceCells.valid();
}

namespace
{

// The skip of geomodlights2 (firstOutside below) on; off: the bench's A (setOutsideSkip).
bool outsideSkip = true; // seat-shared: the world relight's (one world, one relight)

// A part of a segment (its fractions).
struct Span
{
    double t0, t1;
};

// Whether the segment a..b crosses one of `boxes` (lo, hi pairs) grown by `grow` (slabs); if so, the parts of it inside
// them, sorted and merged, into `spans`.
// (skylight: `boxes`, `count` of them: a part of a list, a dome sun's own boxes)
[[nodiscard]] bool crossesBox(const glm::dvec3& a,
                              const glm::dvec3& b,
                              const glm::dvec3* boxes,
                              za::SizeT         count,
                              double            grow,
                              za::Vector<Span>& spans)
{
    spans.clear();
    const glm::dvec3 d = b - a;
    for (za::SizeT i = 0; i + 1 < count; i += 2)
    {
        const glm::dvec3 lo = boxes[i] - grow, hi = boxes[i + 1] + grow;
        double           t0 = 0.0, t1 = 1.0;
        bool             in = true;
        for (int k = 0; k < 3 && in; k++)
        {
            if (za::abs(d[k]) < 1e-12)
            {
                in = a[k] >= lo[k] && a[k] <= hi[k];
                continue;
            }
            double u = (lo[k] - a[k]) / d[k], v = (hi[k] - a[k]) / d[k];
            if (u > v)
            {
                const double w = u;
                u              = v;
                v              = w;
            }
            t0 = za::max(t0, u);
            t1 = za::min(t1, v);
            in = t0 <= t1;
        }
        if (in)
        {
            if (!outsideSkip)
            {
                return true; // (the bench's A: as before geomodlights2)
            }
            // (kept sorted by t0: a line crosses a few boxes)
            za::SizeT at = spans.size();
            spans.pushBack(Span{t0, t1});
            for (; at > 0 && spans[at - 1].t0 > t0; at--)
            {
                spans[at] = spans[at - 1];
            }
            spans[at] = Span{t0, t1};
        }
    }
    if (spans.size() > 1)
    {
        za::SizeT n = 1;
        for (za::SizeT i = 1; i < spans.size(); i++)
        {
            if (spans[i].t0 <= spans[n - 1].t1)
            {
                spans[n - 1].t1 = za::max(spans[n - 1].t1, spans[i].t1);
            }
            else
            {
                spans[n++] = spans[i];
            }
        }
        spans.resize(n);
    }
    return !spans.empty();
}

[[nodiscard]] bool crossesBox(const glm::dvec3&             a,
                              const glm::dvec3&             b,
                              const za::Vector<glm::dvec3>& boxes,
                              double                        grow,
                              za::Vector<Span>&             spans)
{
    return crossesBox(a, b, boxes.data(), boxes.size(), grow, spans);
}

// skylight: whether a line from some point of the box plo..phi along `d` (its whole length) can cross the box lo..hi:
// the segment from the origin against the box less the points' box (their Minkowski difference; slabs).
[[nodiscard]] bool sweepMeets(const glm::dvec3& plo,
                              const glm::dvec3& phi,
                              const glm::dvec3& d,
                              const glm::dvec3& lo,
                              const glm::dvec3& hi)
{
    double t0 = 0.0, t1 = 1.0;
    for (int k = 0; k < 3; k++)
    {
        const double a = lo[k] - phi[k], b = hi[k] - plo[k];
        if (za::abs(d[k]) < 1e-12)
        {
            if (a > 0.0 || b < 0.0)
            {
                return false;
            }
            continue;
        }
        const double u = a / d[k], v = b / d[k];
        t0 = za::max(t0, za::min(u, v));
        t1 = za::min(t1, za::max(u, v));
        if (t0 > t1)
        {
            return false;
        }
    }
    return true;
}

// geomodlights2: the first contents light doesn't cross (firstContents) on a..b from `a` to its first box (`spans`:
// crossesBox's), then (`farEnd`) from its last box to `b`; CONTENTS_EMPTY if none. Outside every box the carved world
// is the compiled one (a carve takes solid away only inside its boxes; its pieces only add), so a line the compiled
// world blocks there is blocked now as well: its carved-world trace can be skipped (the same result). Only the ends:
// between two boxes the compiled world's solid may be a sealed hollow (filled by the compiler, no brush of the carved
// world), opened by the boxes on either side. The sun's line: the near end alone (a box further on may hold a sky the
// line reaches first now; its far end lies past the map).
[[nodiscard]] int firstOutside(const hull_t* h, const glm::dvec3& a, const glm::dvec3& b, const za::Vector<Span>& spans, bool farEnd)
{
    if (spans.empty())
    {
        return CONTENTS_EMPTY;
    }
    const glm::dvec3 d = b - a;
    if (spans.front().t0 > 0.0)
    {
        const int c = firstContents(h, h->firstclipnode, a, a + d * spans.front().t0);
        if (c != CONTENTS_EMPTY)
        {
            return c;
        }
    }
    return farEnd && spans.back().t1 < 1.0 ? firstContents(h, h->firstclipnode, a + d * spans.back().t1, b) : CONTENTS_EMPTY;
}

} // namespace

void setOutsideSkip(bool on)
{
    outsideSkip = on;
}

glm::dvec3 minlightBytes()
{
    return lights().minlight * rangeScale;
}

void setMinlight(const glm::dvec3& light)
{
    (void)lights();
    mapLights.minlight = light;
}

bool carveDelta(const void*                   surf,
                const za::Vector<glm::dvec3>& boxes,
                za::Vector<float>&            out,
                int&                          row,
                int&                          traces,
                za::FunctionRef<bool()>       stop,
                za::FunctionRef<bool()>       abort)
{
    const qmodel_t*   w    = currentWorld();
    const msurface_t& s    = *static_cast<const msurface_t*>(surf);
    int               nsty = 0;
    while (nsty < MAXLIGHTMAPS && s.styles[nsty] != 255)
    {
        nsty++;
    }
    if (!w || !s.texinfo || !s.plane || s.numedges < 3 || !s.samples || nsty == 0 ||
        (s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)))
    {
        out.clear();
        return true;
    }
    const int smax = (s.extents[0] >> 4) + 1, tmax = (s.extents[1] >> 4) + 1;
    if (row <= 0 || out.size() != static_cast<za::SizeT>(nsty * smax * tmax * 3))
    {
        row = 0;
        out.assign(static_cast<za::SizeT>(nsty * smax * tmax * 3), 0.f);
    }
    // The surface as the bake's face (its luxels on Quake's grid: luxelPoint).
    Job          j;
    Face         f;
    Map          map;
    const double side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
    f.normal          = glm::dvec3{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]} * side;
    f.dist            = s.plane->dist * side;
    for (int k = 0; k < s.numedges; k++)
    {
        const int    e = w->surfedges[s.firstedge + k];
        const float* v = w->vertexes[e >= 0 ? w->edges[e].v[0] : w->edges[-e].v[1]].position;
        f.poly.pushBack(glm::dvec3{v[0], v[1], v[2]});
    }
    const float* sv = s.texinfo->vecs[0];
    const float* tv = s.texinfo->vecs[1];
    f.s             = glm::dvec4{sv[0], sv[1], sv[2], sv[3]};
    f.t             = glm::dvec4{tv[0], tv[1], tv[2], tv[3]};
    map.w           = smax;
    map.h           = tmax;
    map.step        = 16.0;
    map.s0          = s.texturemins[0];
    map.t0          = s.texturemins[1];
    faceFrame(j, f);
    // Its lights: in front of it, in reach of its polygon, of one of its styles (their slot).
    const MapLights& m = lights();
    double           r = 0.0;
    for (const glm::dvec3& p : f.poly)
    {
        r = za::max(r, glm::length(p - j.centre));
    }
    // geomodlights: only the boxes a luxel's line can cross (those meeting the box round the surface and the light) are
    // tested, and a light none meets is left out (its light unchanged): each luxel tested every box of the map for
    // every light before, in a map carved all over hundreds a line.
    glm::dvec3 plo{1e30}, phi{-1e30};
    for (const glm::dvec3& p : f.poly)
    {
        plo = glm::min(plo, p);
        phi = glm::max(phi, p);
    }
    plo -= 2.0; // (a luxel's point: in its polygon, a unit off it)
    phi += 2.0;
    const auto meets = [&](const glm::dvec3& lo, const glm::dvec3& hi)
    {
        for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
        {
            if (glm::all(glm::lessThanEqual(boxes[i] - 1.0, hi)) && glm::all(glm::greaterThanEqual(boxes[i + 1] + 1.0, lo)))
            {
                return true;
            }
        }
        return false;
    };
    const glm::dvec3 toSun = -m.sunDir;
    glm::dvec3       allLo = glm::min(plo, plo + toSun * 16384.0), allHi = glm::max(phi, phi + toSun * 16384.0);
    const bool       sunBox = meets(allLo, allHi);
    allLo                   = plo;
    allHi                   = phi;
    za::Vector<int>& lit    = j.lights;
    za::Vector<int>  slots;
    for (za::SizeT i = 0; i < m.lights.size(); i++)
    {
        const Light& l    = m.lights[i];
        int          slot = 0;
        while (slot < nsty && s.styles[slot] != l.style)
        {
            slot++;
        }
        if (slot == nsty || (l.generated && !l.off) || glm::dot(f.normal, l.origin) - f.dist <= 0.0 ||
            lightValue(l, za::max(glm::length(l.origin - j.centre) - r, 1.0)) * rangeScale < 0.5 ||
            (!l.off && !meets(glm::min(plo, l.origin), glm::max(phi, l.origin))))
        {
            continue;
        }
        if (!l.off)
        {
            allLo = glm::min(allLo, l.origin);
            allHi = glm::max(allHi, l.origin);
        }
        lit.pushBack(static_cast<int>(i));
        slots.pushBack(slot);
    }
    const bool sunSlot = m.sun && s.styles[0] == 0 && glm::dot(f.normal, -m.sunDir) > 0.0 && sunBox;
    if (sunSlot)
    {
        allLo = glm::min(allLo, plo + toSun * 16384.0);
        allHi = glm::max(allHi, phi + toSun * 16384.0);
    }
    za::Vector<glm::dvec3> nearBoxes;
    for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
    {
        if (glm::all(glm::lessThanEqual(boxes[i] - 1.0, allHi)) &&
            glm::all(glm::greaterThanEqual(boxes[i + 1] + 1.0, allLo)))
        {
            nearBoxes.pushBack(boxes[i]);
            nearBoxes.pushBack(boxes[i + 1]);
        }
    }
    const za::Vector<glm::dvec3>& crossed = nearBoxes;
    // skylight: the dome's suns this surface faces whose lines from it can cross a box (sweepMeets), each with those
    // boxes -- a luxel's line tests only them, and a surface no box stands over (a floor's crater, a wall's) has none:
    // the boxes first cut down to those on the dome's side of the surface's box, in front of its plane and no further
    // off sideways than the lowest sun's line gets by their height.
    struct DomeWay
    {
        int       sun;
        za::SizeT first, count; // its boxes in domeBoxes
        double    scale;        // ericw's angle term for this face
    };
    // A box further than domeReach along a sun's line is left out: from there it takes up a sun or two of the dome's
    // 65 at most, under domeLeast (a luxel's dome light changed by less is left as compiled: nothing to see, and a
    // surface so changed would be uploaded through its fade and the brushes and models by it lit again for it).
    constexpr double       domeReach = 320.0;
    constexpr double       domeLeast = 2.5; // lightmap units
    za::Vector<DomeWay>    domeWays;
    za::Vector<glm::dvec3> domeBoxes;
    if (!m.dome.empty() && s.styles[0] == 0)
    {
        const double           cotLowest = za::sqrt(za::max(1.0 - m.domeLowest * m.domeLowest, 0.0)) / m.domeLowest;
        za::Vector<glm::dvec3> over;
        for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
        {
            const glm::dvec3 lo = boxes[i] - 1.0, hi = boxes[i + 1] + 1.0;
            const double     rise = za::max(m.domeUp ? hi.z - plo.z : 0.0, m.domeDown ? phi.z - lo.z : 0.0);
            if (rise <= 0.0)
            {
                continue;
            }
            const double gx = za::max(za::max(lo.x - phi.x, plo.x - hi.x), 0.0),
                         gy = za::max(za::max(lo.y - phi.y, plo.y - hi.y), 0.0);
            const double gz = za::max(za::max(lo.z - phi.z, plo.z - hi.z), 0.0);
            if (gx * gx + gy * gy > rise * rise * cotLowest * cotLowest ||
                gx * gx + gy * gy + gz * gz > domeReach * domeReach)
            {
                continue;
            }
            // (its corner furthest along the normal: behind the plane, no line from the face meets it)
            const glm::dvec3 furthest{f.normal.x > 0.0 ? hi.x : lo.x,
                                      f.normal.y > 0.0 ? hi.y : lo.y,
                                      f.normal.z > 0.0 ? hi.z : lo.z};
            if (glm::dot(f.normal, furthest) - f.dist <= 0.0)
            {
                continue;
            }
            over.pushBack(lo);
            over.pushBack(hi);
        }
        for (za::SizeT k = 0; !over.empty() && k < m.dome.size(); k++)
        {
            const DomeSun& d = m.dome[k];
            const double   c = glm::dot(f.normal, d.toSun);
            if (c < -0.001) // (light.exe's ANGLE_EPSILON: a face turned from a sun gets none of it)
            {
                continue;
            }
            const za::SizeT first = domeBoxes.size();
            for (za::SizeT i = 0; i + 1 < over.size(); i += 2)
            {
                if (sweepMeets(plo, phi, d.toSun * domeReach, over[i], over[i + 1]))
                {
                    domeBoxes.pushBack(over[i] + 1.0); // (as the list has them: crossesBox grows them again)
                    domeBoxes.pushBack(over[i + 1] - 1.0);
                }
            }
            if (domeBoxes.size() != first)
            {
                domeWays.pushBack(DomeWay{static_cast<int>(k),
                                          first,
                                          domeBoxes.size() - first,
                                          (1.0 - m.sunAngleScale) + m.sunAngleScale * za::max(c, 0.0)});
            }
        }
    }
    if (lit.empty() && !sunSlot && domeWays.empty())
    {
        row = tmax;
        return true;
    }
    const hull_t*    h0 = &w->hulls[0];
    glm::dvec3       way;
    za::Vector<Span> spans; // (a line's parts in the boxes: crossesBox)
    // The sky along `toSky` from a luxel's point `q`, if its line crosses one of the `count` boxes: seen now and not as
    // compiled (1), as compiled and not now (-1), the same (0). (the sun's line and each of the dome's)
    // skylight: the compiled world's line is traced once, to what stops it and where. Stopped by a solid that is still
    // there (the point half a unit into it: solid in the carved world, or in a piece): stopped now as well, with no
    // trace of the carved world -- most lines through a box, whose crater is a small part of it. (This takes
    // firstOutside's place here: a solid outside every box is the compiled one's.) A dome sun seen as compiled is seen
    // now: a carve takes solid away, and what is left of a wall is no more than the wall (a loose piece's shadow in one
    // sun of 65 is not looked for; the one sun's is, as before). So a dome sun's compiled line is traced only as far as
    // it leaves its last box: nothing in the way till there, nothing a carve could have changed -- a face in the open
    // walks the map's tree to the box, not to the sky's edge.
    const auto skyChange =
        [&](const glm::dvec3& q, const glm::dvec3& toSky, const glm::dvec3* lineBoxes, za::SizeT count, bool dome)
    {
        const glm::dvec3 farPoint = q + toSky * 16384.0;
        const double     reach    = dome ? domeReach : 16384.0;
        if (!crossesBox(q, q + toSky * reach, lineBoxes, count, 1.0, spans))
        {
            return 0;
        }
        traces++;
        // (how far the compiled line is traced; `at`: where it is stopped, units from q)
        const double far = dome && !spans.empty() ? reach * spans.back().t1 : 16384.0;
        double       at  = far;
        const int    c   = firstBlock(h0, h0->firstclipnode, q, q + toSky * far, 0.0, far, at);
        const bool   was = c == CONTENTS_SKY;
        if ((dome && c != CONTENTS_SOLID) || (c == CONTENTS_SOLID && outsideSkip && inSolid(q + toSky * (at + 0.5), -1)))
        {
            return 0;
        }
        traces++;
        const bool now = worldFirst(q, farPoint) == CONTENTS_SKY && !brushes::blocks(glm::vec3{q}, glm::vec3{farPoint}, -1);
        return was == now ? 0 : now ? 1 : -1;
    };
    // skylight: the dome's lines are made at every fourth luxel each way and the surface's last (the nodes), and a
    // luxel between nodes traces a sun's line only if that sun's changed at one of the nodes round it (or one is in
    // solid): the sky's light is soft and a rocket's hole 90 units and more across, wider than the nodes are apart, so
    // the lines that change are found, and the many that don't (a face in the open, a room's far wall) cost a
    // sixteenth. A node's answers are kept for this call (a slice; the next makes those it needs again).
    constexpr int domeStride = 4;
    const int nodesS = (smax - 1 + domeStride - 1) / domeStride + 1, nodesT = (tmax - 1 + domeStride - 1) / domeStride + 1;
    enum : signed char
    {
        NodeUnmade,
        NodeSame,
        NodeSeen,   // (the sky seen now, not as compiled)
        NodeHidden, // (as compiled, not now)
        NodeSolid   // (no point of its own: the luxels round it make their own lines)
    };
    za::Vector<signed char> domeNodes, nodeOpen; // (node, way); (node): 0 not looked at, 1 open, 2 in solid
    if (!domeWays.empty())
    {
        domeNodes.assign(static_cast<za::SizeT>(nodesS * nodesT) * domeWays.size(), NodeUnmade);
        nodeOpen.assign(static_cast<za::SizeT>(nodesS * nodesT), 0);
    }
    bool       aborted  = false;
    const auto domeNode = [&](int a, int b, za::SizeT wi)
    {
        const za::SizeT node = static_cast<za::SizeT>(b * nodesS + a);
        signed char&    v    = domeNodes[node * domeWays.size() + wi];
        if (v == NodeUnmade)
        {
            const glm::dvec3 q = luxelPoint(j, f, map, za::min(a * domeStride, smax - 1), za::min(b * domeStride, tmax - 1));
            if (nodeOpen[node] == 0)
            {
                nodeOpen[node] = contentsAt(q) == CONTENTS_SOLID ? 2 : 1;
            }
            if (nodeOpen[node] == 2)
            {
                v = NodeSolid;
                return v;
            }
            const DomeWay& dw     = domeWays[wi];
            const int      t      = traces;
            const int      change = skyChange(q,
                                              m.dome[static_cast<za::SizeT>(dw.sun)].toSun,
                                              domeBoxes.data() + dw.first,
                                              dw.count,
                                              true);
            v                     = change == 0 ? NodeSame : change > 0 ? NodeSeen : NodeHidden;
            aborted = aborted || (traces != t && abort()); // (after a line traced: the luxel done again from its start)
        }
        return v;
    };
    // (a luxel at a time from `row`, the luxels' index: a stop waits for one luxel's traces at most)
    for (; row < tmax * smax; row++)
    {
        if (stop())
        {
            return false;
        }
        const int i = row % smax, k = row / smax;
        {
            const glm::dvec3 q = luxelPoint(j, f, map, i, k);
            if (contentsAt(q) == CONTENTS_SOLID)
            {
                continue;
            }
            // (geomodperf4: the luxel's sums kept aside and added at its end, so an abort between its lights leaves
            // `out` as it was, the luxel done again from the start)
            glm::dvec3 sums[MAXLIGHTMAPS]{};
            const auto add = [&](int slot, const glm::dvec3& c) { sums[slot] += c; };
            for (za::SizeT li = 0; li < lit.size(); li++)
            {
                if (abort())
                {
                    return false;
                }
                const Light& l = m.lights[static_cast<za::SizeT>(lit[li])];
                const double v = compiledShare(l, q, f.normal, way);
                if (v * rangeScale < 0.25)
                {
                    continue;
                }
                if (l.off)
                {
                    // geomodlights: switched off -- its compiled light here taken off (every line: none is lit now)
                    traces++;
                    if (firstContents(h0, h0->firstclipnode, q, l.origin) == CONTENTS_EMPTY)
                    {
                        add(slots[li], l.colour * -(v * rangeScale));
                    }
                    continue;
                }
                if (!crossesBox(q, l.origin, crossed, 1.0, spans))
                {
                    continue;
                }
                traces++;
                const bool was = firstContents(h0, h0->firstclipnode, q, l.origin) == CONTENTS_EMPTY;
                if (!was && outsideSkip && firstOutside(h0, q, l.origin, spans, true) != CONTENTS_EMPTY)
                {
                    continue; // (geomodlights2: blocked outside the boxes -- so now as well)
                }
                traces++;
                const bool now = clearLine(q, l.origin, -1);
                if (was != now)
                {
                    add(slots[li], l.colour * (v * rangeScale * (now ? 1.0 : -1.0)));
                }
            }
            if (sunSlot)
            {
                if (const int change = skyChange(q, toSun, crossed.data(), crossed.size(), false); change != 0)
                {
                    const double c = glm::dot(f.normal, toSun);
                    add(0, m.sunColour * (m.sunValue * ((1.0 - m.sunAngleScale) + m.sunAngleScale * c) * rangeScale * change));
                }
            }
            // skylight: the dome's suns the same way, each its small share: a holed roof lets the sky's soft light in
            // (its nodes: the one it is, the two it lies between on a nodes' row or column, or the four round it)
            const bool onS = i % domeStride == 0, onT = k % domeStride == 0;
            const int  a1 = za::min(i / domeStride + 1, nodesS - 1), b1 = za::min(k / domeStride + 1, nodesT - 1);
            const int  aLo = onS || i != smax - 1 ? i / domeStride : a1, aHi = onS ? aLo : a1;
            const int  bLo = onT || k != tmax - 1 ? k / domeStride : b1, bHi = onT ? bLo : b1;
            glm::dvec3 domeSum{0.0};
            for (za::SizeT wi = 0; wi < domeWays.size(); wi++)
            {
                const DomeWay& dw     = domeWays[wi];
                const DomeSun& d      = m.dome[static_cast<za::SizeT>(dw.sun)];
                int            change = 0;
                if (aLo == aHi && bLo == bHi)
                {
                    const signed char v = domeNode(aLo, bLo, wi);
                    change              = v == NodeSeen ? 1 : v == NodeHidden ? -1 : 0;
                }
                else
                {
                    const bool same = domeNode(aLo, bLo, wi) == NodeSame && domeNode(aHi, bLo, wi) == NodeSame &&
                                      domeNode(aLo, bHi, wi) == NodeSame && domeNode(aHi, bHi, wi) == NodeSame;
                    if (!same && !aborted)
                    {
                        const int t = traces;
                        change      = skyChange(q, d.toSun, domeBoxes.data() + dw.first, dw.count, true);
                        aborted     = traces != t && abort();
                    }
                }
                if (aborted)
                {
                    return false;
                }
                if (change != 0)
                {
                    domeSum += d.light * (dw.scale * rangeScale * change);
                }
            }
            if (za::max(za::max(za::abs(domeSum.r), za::abs(domeSum.g)), za::abs(domeSum.b)) >= domeLeast)
            {
                add(0, domeSum);
            }
            for (int slot = 0; slot < nsty; slot++)
            {
                float* o = out.data() + ((static_cast<za::SizeT>(slot) * tmax + k) * smax + i) * 3;
                o[0] += static_cast<float>(sums[slot].r);
                o[1] += static_cast<float>(sums[slot].g);
                o[2] += static_cast<float>(sums[slot].b);
            }
        }
    }
    row = tmax * smax;
    return true;
}

// geomodcutpool: a brush queued again takes its queued job's place, begun afresh (was: that job removed by a walk of
// the queue, then a new one added at its end), and the job's rectangle is made when a worker begins it (was: here,
// both 64x32 arrays filled). A carve in his destroyed e1m1 queued ~3500 pieces again in one frame: 8-19 ms here.
void queue(int id, za::U32 serial, const za::Vector<Face>& faces, const za::Vector<Map>& maps)
{
    sync(); // (it may be baking)
    const auto it = bakes.byId.find(id);
    Job*       j  = it != bakes.byId.end() ? it->second : nullptr;
    if (j)
    {
        za::Vector<Face> keepFaces = ZA_MOVE(j->faces);
        za::Vector<Map>  keepMaps  = ZA_MOVE(j->maps);
        *j                         = Job{}; // (as new: no face begun, its rectangle made again at its start)
        j->faces                   = ZA_MOVE(keepFaces); // (their storage kept: assigned below)
        j->maps                    = ZA_MOVE(keepMaps);
    }
    else
    {
        za::UniquePtr<Job> made = za::makeUnique<Job>();
        j                       = made.get();
        bakes.queue.pushBack(ZA_MOVE(made));
        bakes.byId[id] = j;
    }
    j->id                       = id;
    j->serial                   = serial;
    const brushes::Brush* brush = brushes::find(id);
    j->worldPiece               = brush && geomod::isWorldPiece(brush->group);
    j->shade                    = brush ? groupShade(brush->group) : 1.0;
    j->faces                    = faces;
    j->maps                     = maps;
    j->out.worldStamp           = worldrelight::changes(); // (carvefast3: the world's light as it is read from here on)
}

void cancel(int id)
{
    const auto it = bakes.byId.find(id);
    if (it == bakes.byId.end())
    {
        return; // (none queued: nothing to stop)
    }
    sync(); // (it may be baking)
    const Job* j = it->second;
    bakes.byId.erase(it);
    for (za::SizeT i = 0; i < bakes.queue.size(); i++)
    {
        if (bakes.queue[i].get() == j)
        {
            bakes.queue.erase(bakes.queue.begin() + i);
            return;
        }
    }
}

void clear()
{
    sync();
    bakes.queue.clear();
    bakes.byId.clear();
    mapLights = MapLights{};
}

namespace
{

// Job `j` baked until `until` (Sys_DoubleTime) or a stop (sync), a few luxels between checks; any thread. Reads the
// world, the carved world, the runtime brushes and bakes.styles, none of which changes while it runs.
void bakeSlice(Job& j, double until)
{
    const double t0 = Sys_DoubleTime();
    if (j.out.light.empty()) // (its rectangle made at its start: geomodcutpool)
    {
        j.out.light.resize(static_cast<za::SizeT>(rectWidth * rectHeight), 0xff000000u);
        j.out.lux.resize(static_cast<za::SizeT>(rectWidth * rectHeight), straightOn);
    }
    for (int n = 0;; n++)
    {
        if (j.face < 0 || j.luxel >= j.maps[static_cast<za::SizeT>(j.face)].w * j.maps[static_cast<za::SizeT>(j.face)].h)
        {
            if (j.face >= 0)
            {
                fillFace(j);
                spreadFace(j);
            }
            j.face++;
            if (j.face >= static_cast<int>(j.faces.size()))
            {
                j.finished = true;
                break;
            }
            beginFace(j);
            if (bakes.stop.loadRelaxed() != 0)
            {
                break;
            }
            continue;
        }
        bakeLuxel(j);
        if (bakes.stop.loadRelaxed() != 0 ||
            ((n & 7) == 7 && Sys_DoubleTime() >= until)) // (a stop at the next luxel: geomodperf4)
        {
            break;
        }
    }
    j.ms += (Sys_DoubleTime() - t0) * 1000.0;
}

// A worker's share of the frame (any thread): the queued jobs in order, each taken once (the shared counter), until
// `until` or a stop. The queue does not change while it runs (queue, cancel and run sync first).
void bakeWork(double until)
{
    const carveperf::PoolScope poolTime{carveperf::Pool::Bake};
    for (;;)
    {
        const int i = bakes.next.fetchAddRelaxed(1);
        if (i >= static_cast<int>(bakes.queue.size()) || bakes.stop.loadRelaxed() != 0)
        {
            return;
        }
        Job& j = *bakes.queue[static_cast<za::SizeT>(i)];
        if (!j.finished)
        {
            bakeSlice(j, until);
        }
        if (Sys_DoubleTime() >= until)
        {
            return;
        }
    }
}

} // namespace

namespace
{

// The bake's own slices stopped and waited for.
void syncBakes()
{
    if (bakes.running.empty())
    {
        return;
    }
    const carveperf::Scope waiting{carveperf::Step::Wait}; // (geomodperf4)
    bakes.stop.storeRelaxed(1);
    for (jobs::Future<void>& f : bakes.running)
    {
        f.get(); // (one not started yet runs here, sees the stop and returns)
    }
    bakes.running.clear();
    bakes.stop.storeRelaxed(0);
}

} // namespace

void sync()
{
    worldrelight::sync(); // (geomodrelight: the world's relight reads what the bake reads; stopped at the same times)
    adoptWorldSurfaceCells(); // (... and the surfaces' index made on the pool: done before the grid can change)
    syncBakes();
}

namespace
{
// (a test's: vr_geomodx_test late)
int     lateEvery{0}; // seat-shared: the one world's bakes (setLate)
int     lateTries{0}; // seat-shared: ... trySync's calls since
int     lateCount{0}; // seat-shared: ... those that said "still running"
za::U32 lateSeed{1};  // seat-shared: ... which ones are made to (a fixed order: the same every run)

[[nodiscard]] bool trySyncNow();
} // namespace

void setLate(int every)
{
    lateEvery = za::max(every, 0);
    lateTries = lateCount = 0;
    lateSeed              = 1;
}

void lateCounts(int& tries, int& late)
{
    tries = lateTries;
    late  = lateCount;
}

bool trySync()
{
    lateTries++;
    // (not every (N + 1)th call: two calls a frame -- the frame's light step, a crater's step -- would put the same
    // one off every frame)
    lateSeed          = lateSeed * 1664525u + 1013904223u;
    const bool forced = lateEvery > 0 && (lateSeed >> 16) % static_cast<za::U32>(lateEvery + 1) != 0;
    if (forced || !trySyncNow())
    {
        lateCount++;
        return false;
    }
    return true;
}

namespace
{

bool trySyncNow()
{
    // (every slice asked first, then all of them given the one bound)
    const za::I64 by = jobs::deadlineIn(za::max(static_cast<double>(vr_brush_sync_ms.value), 0.0));
    if (!bakes.running.empty())
    {
        bakes.stop.storeRelaxed(1);
    }
    bool stopped = worldrelight::trySync(by);
    if (!bakes.running.empty())
    {
        const carveperf::Scope waiting{carveperf::Step::Wait};
        if (jobs::doneBy(bakes.running, by))
        {
            bakes.running.clear();
            bakes.stop.storeRelaxed(0);
        }
        else
        {
            stopped = false; // (the stop left asked: syncBakes, or this again, ends it)
        }
    }
    if (!stopped || (worldSurfaceJob.valid() && !worldSurfaceJob.ready()))
    {
        return false;
    }
    adoptWorldSurfaceCells();
    return true;
}

} // namespace

void run(double ms, za::FunctionRef<void(int id, za::U32 serial, const Texels& texels)> done)
{
    // (the bake's slices alone: the world relight's, started this frame after the frame's sync (vr_brushes.cpp
    // frame), read nothing this changes and go on beside the bake's -- geomodrelight2: stopped here, they ran inline
    // for a few luxels a frame and a blast's relight took ~0.7 s. The surfaces' index is the one thing both read that
    // this may change: its adoption waits for the relight)
    syncBakes();
    if (worldSurfaceJob.valid())
    {
        worldrelight::sync();
        adoptWorldSurfaceCells();
    }
    // The bakes finished since the last run handed over, in the queue's order (taken out in one pass first:
    // geomodcutpool, was an erase each from a queue of thousands).
    za::Vector<za::UniquePtr<Job>> finished;
    za::SizeT                      kept = 0;
    for (za::SizeT i = 0; i < bakes.queue.size(); i++)
    {
        if (bakes.queue[i]->finished)
        {
            bakes.byId.erase(bakes.queue[i]->id);
            finished.pushBack(ZA_MOVE(bakes.queue[i]));
        }
        else
        {
            bakes.queue[kept++] = ZA_MOVE(bakes.queue[i]);
        }
    }
    bakes.queue.resize(kept);
    for (const za::UniquePtr<Job>& job : finished)
    {
        bakes.done++;
        bakes.ms += job->ms;
        bakes.luxels += job->luxels;
        bakes.traces += job->traces;
        if (developer.value || vr_brush_bake_report.value)
        {
            Con_Printf(
                "brush light: %d baked, %d faces (%d on the world's), %d luxels (%d the world's), %d traces in "
                "%.1f ms\n",
                job->id,
                static_cast<int>(job->faces.size()),
                job->worldOnFaces,
                job->luxels,
                job->worldLuxels,
                job->traces,
                job->ms);
        }
        done(job->id, job->serial, job->out);
    }
    if (bakes.queue.empty() || !currentWorld() || !cl.worldmodel)
    {
        return;
    }
    // What the slices read that is made on first use or kept by the client: made and taken here.
    (void)lights();
    bakes.styles    = styleLevels();
    bakeRenderWorld = cl.worldmodel; // (what the jobs read for it: renderWorld)
    ensureWorldSurfaceCells();
    // The jobs in order on up to vr_brush_bake_workers workers, each taking the next one when its own ends, for up to
    // `ms` (without a pool, here one after the other: the old slice). geomodrelight2: a worker took one job a frame
    // before, so a crater's ~40 pieces (0.2-1 ms each) took ~20 frames to show their light.
    const za::SizeT n     = za::min(bakes.queue.size(),
                                    static_cast<za::SizeT>(za::max(static_cast<int>(vr_brush_bake_workers.value), 1)));
    const double    until = Sys_DoubleTime() + ms * 0.001;
    bakes.next.storeRelaxed(0);
    for (za::SizeT k = 0; k < n; k++)
    {
        bakes.running.pushBack(jobs::async([until] { bakeWork(until); }));
    }
}

int pending()
{
    return static_cast<int>(bakes.queue.size());
}

za::U32 queuedStamp(int id)
{
    const auto it = bakes.byId.find(id);
    return it != bakes.byId.end() ? it->second->out.worldStamp : 0u;
}

bool lightInfo(int i, glm::dvec3& origin, double& value, int& style)
{
    const MapLights& m = lights();
    if (i < 0 || i >= static_cast<int>(m.lights.size()))
    {
        return false;
    }
    const Light& l = m.lights[static_cast<za::SizeT>(i)];
    origin         = l.origin;
    value          = l.value;
    style          = l.style;
    return true;
}

int lightCount()
{
    return static_cast<int>(lights().lights.size());
}

bool lightView(int i, LightView& out)
{
    const MapLights& m = lights();
    if (i < 0 || i >= static_cast<int>(m.lights.size()))
    {
        return false;
    }
    const Light& l = m.lights[static_cast<za::SizeT>(i)];
    out.origin     = l.origin;
    out.value      = l.value;
    out.style      = l.style;
    out.surface    = l.surface;
    out.off        = l.off;
    out.generated  = l.generated;
    out.colour     = l.colour;
    // (its reach: where its value falls under half a lightmap byte, as candidates' test; doubled out to the most)
    double r = 8.0;
    while (r < 8192.0 && lightValue(l, r) * rangeScale >= 0.5)
    {
        r *= 1.25;
    }
    out.reach = r;
    return true;
}

double lightShareAt(int i, const glm::dvec3& p, const glm::dvec3& n)
{
    const MapLights& m = lights();
    if (i < 0 || i >= static_cast<int>(m.lights.size()))
    {
        return 0.0;
    }
    glm::dvec3 way;
    return compiledShare(m.lights[static_cast<za::SizeT>(i)], p, n, way) * rangeScale;
}

void setLightOff(int i, bool off)
{
    (void)lights();
    if (i >= 0 && i < static_cast<int>(mapLights.lights.size()))
    {
        mapLights.lights[static_cast<za::SizeT>(i)].off = off;
    }
}

void listLights(const glm::vec3* nearPoint, bool onlyStyled)
{
    const MapLights& m      = lights();
    int              styled = 0;
    for (const Light& l : m.lights)
    {
        styled += l.style != 0 ? 1 : 0;
    }
    Con_Printf("brush lights: %d (%d of a style), sun %s %.0f, minimum %.0f; bakes: %d done (%d luxels, %d traces, %.1f ms), %d queued\n",
               static_cast<int>(m.lights.size()),
               styled,
               m.sun ? "on" : "off",
               m.sunValue,
               m.minlight.x,
               bakes.done,
               bakes.luxels,
               bakes.traces,
               bakes.ms,
               pending());
    Con_Printf("brush lights: sky dome %d suns (_sunlight2 %.0f, _sunlight3 %.0f)\n",
               static_cast<int>(m.dome.size()),
               m.domeValue[0],
               m.domeValue[1]);
    for (const Light& l : m.lights)
    {
        if (onlyStyled && l.style != 0)
        {
            Con_Printf("  light at %.0f %.0f %.0f: %.0f, style %d (%s)\n",
                       l.origin.x,
                       l.origin.y,
                       l.origin.z,
                       l.value,
                       l.style,
                       l.style < MAX_LIGHTSTYLES && cl_lightstyle[l.style].length ? cl_lightstyle[l.style].map : "-");
        }
    }
    if (!nearPoint)
    {
        return;
    }
    za::Vector<int> order;
    for (za::SizeT i = 0; i < m.lights.size(); i++)
    {
        order.pushBack(static_cast<int>(i));
    }
    const glm::dvec3 p{*nearPoint};
    if (m.sun && currentWorld())
    {
        // (the way to the sun from there: the first thing on it, the sky or a solid)
        glm::dvec3 sun{0.0};
        const bool seen = sunAt(m, p, -m.sunDir, -1, sun);
        Con_Printf("  sun from %.2f %.2f %.2f: the way meets %s; a face facing it there gets %.0f\n",
                   -m.sunDir.x,
                   -m.sunDir.y,
                   -m.sunDir.z,
                   worldFirst(p, p - m.sunDir * 16384.0) == CONTENTS_SKY ? "the sky" : "a solid",
                   seen ? sun.x * rangeScale : 0.0);
    }
    if (!m.dome.empty() && currentWorld())
    {
        // skylight: the dome from there -- how many of its suns' ways meet the sky now, and as the map was compiled;
        // what a floor there gets of them (lightmap units)
        const hull_t* h0  = &currentWorld()->hulls[0];
        int           now = 0, was = 0;
        glm::dvec3    floorNow{0.0}, floorWas{0.0};
        for (const DomeSun& d : m.dome)
        {
            const glm::dvec3 farPoint = p + d.toSun * 16384.0;
            const glm::dvec3 share = d.light *
                                     (((1.0 - m.sunAngleScale) + m.sunAngleScale * za::max(d.toSun.z, 0.0)) * rangeScale);
            if (firstContents(h0, h0->firstclipnode, p, farPoint) == CONTENTS_SKY)
            {
                was++;
                floorWas += d.toSun.z > 0.0 ? share : glm::dvec3{0.0};
            }
            if (worldFirst(p, farPoint) == CONTENTS_SKY && !brushes::blocks(glm::vec3{p}, glm::vec3{farPoint}, -1))
            {
                now++;
                floorNow += d.toSun.z > 0.0 ? share : glm::dvec3{0.0};
            }
        }
        Con_Printf(
            "  sky dome from there: %d of %d suns' ways meet the sky (%d as compiled); a floor there gets %.1f %.1f "
            "%.1f of them (%.1f %.1f %.1f as compiled)\n",
            now,
            static_cast<int>(m.dome.size()),
            was,
            floorNow.x,
            floorNow.y,
            floorNow.z,
            floorWas.x,
            floorWas.y,
            floorWas.z);
        // (the carved boxes the relight tests its lines against: how many, and the nearest one's size)
        const za::Vector<glm::dvec3>& boxes = geomod::boxList();
        glm::dvec3                    size{0.0};
        double                        best = 1e30;
        for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
        {
            const double away = glm::length(p - glm::clamp(p, boxes[i], boxes[i + 1]));
            if (away < best)
            {
                best = away;
                size = boxes[i + 1] - boxes[i];
            }
        }
        Con_Printf("  carved boxes: %d; the nearest %.0f away, %.0f x %.0f x %.0f\n",
                   static_cast<int>(boxes.size() / 2),
                   boxes.empty() ? 0.0 : best,
                   size.x,
                   size.y,
                   size.z);
    }
    za::stableSort(order.begin(),
                   order.end(),
                   [&](int a, int b)
    {
        return glm::length(m.lights[static_cast<za::SizeT>(a)].origin - p) <
               glm::length(m.lights[static_cast<za::SizeT>(b)].origin - p);
    });
    for (za::SizeT i = 0; i < order.size() && i < 5; i++)
    {
        const Light& l = m.lights[static_cast<za::SizeT>(order[i])];
        Con_Printf("  light at %.0f %.0f %.0f: %.0f, wait %.2f, delay %d, style %d%s, %.0f away\n",
                   l.origin.x,
                   l.origin.y,
                   l.origin.z,
                   l.value,
                   l.atten,
                   l.delay,
                   l.style,
                   l.spot ? ", spot" : "",
                   glm::length(l.origin - p));
    }
}

} // namespace qvr::brushlight
