// vr_amb_shafts.cpp -- light shafts: sky openings, torches' glows, spot lights' cones, lava haze (vr_amb_shafts.hpp).

#include "vr_amb_shafts.hpp"
#include "vr_portals.hpp"
#include "vr_amb_motes.hpp"
#include "vr_amb_sunvol.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include <stdio.h>
#include <stdlib.h>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "host.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "vr_api_render.h"
#include "vr_api_fs.h"
#include "vr_engine_render.hpp"
#include "vr_flashlight.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"

namespace qvr::ambshafts
{
namespace
{

constexpr float PI = 3.14159265f;

// The levels (vr_amb_shafts 1..3): how far off shafts are drawn (times vr_amb_shafts_distance).
constexpr float LEVEL_DISTANCE[4] = {0.f, 1024.f, 1536.f, 2048.f};
constexpr int   MAX_VOLUMES       = 64; // lit volumes handed to the motes a frame, nearest first
constexpr int   MAX_SUN_CUBES     = 64; // and the sun volume's lit cubes after them, nearest first (their own budget)
constexpr int   MAX_DLIGHT_GLOWS  = 24; // dynamic lights' glows a frame (High)
constexpr int   MAX_ASH_SITES     = 8;  // explosions' ash hanging at once
constexpr float ASH_SITE_RADIUS   = 120.f;
constexpr float EXPLOSION_RADIUS  = 250.f; // a dynamic light this large, new: an explosion (its ash)
constexpr int   CONE_SIDES        = 16;
// The sky openings weighed for a map's sun way (pickSun; the old prisms' rules and their shipped tunables' values,
// so the way is what it was: shaftsold).
constexpr float SKY_MIN_AREA   = 96.f;    // square units: a smaller sky face group (a sliver) counts for none
constexpr float SKY_MAX_AREA   = 40000.f; // and a larger one (an open courtyard's sky) neither
constexpr float SKY_MIN_WIDTH  = 12.f;    // units across its narrower way: a narrower opening counts for none
constexpr float SKY_FULL_WIDTH = 56.f;    // and from this width on in full
constexpr float SKY_MIN_LENGTH = 32.f;    // units: the light must reach this far into the room
constexpr float SKY_REACH      = 448.f;   // units: traced at most this far
// ambshafts2: the map's one sun. An opening facing it less squarely than SUN_MIN_FACING (dot of the sun's way and the
// opening's normal into the room: a window the sun barely grazes or that faces away) counts for none; in full from
// SUN_FULL_FACING. The sun's way is kept at least SUN_LEAST_DOWN downward (a map's low sun would cross whole rooms).
constexpr float SUN_MIN_FACING    = 0.12f;
constexpr float SUN_FULL_FACING   = 0.4f;
constexpr float SUN_LEAST_DOWN    = 0.35f;
constexpr float SPOT_MAX_LENGTH   = 512.f;
constexpr float LAVA_LAYERS[3][2] = {{6.f, 1.f}, {18.f, 0.6f}, {34.f, 0.3f}}; // height over the lava, weight

// The program's vertex: 4 vec4s (64 bytes). Cone sides and lava sheets: pos.xyz the world, pos.w along the cone (0 at
// its tip, 1 at its end); normal.xyz the face's normal, normal.w the kind; color.rgb the light (its strength in it),
// color.w along the perimeter (the noise's); extra: x light style (-1 none), y softness share, z a glow's radius, w a
// cone's end fade start (a glow's flicker seed). Glows: pos.xyz the middle, pos.w and color.w the corner.
struct Vertex
{
    glm::vec4 pos;
    glm::vec4 normal;
    glm::vec4 color;
    glm::vec4 extra;
};
static_assert(sizeof(Vertex) == 64);

constexpr int SHAPE_N = 7;             // the tunables a build depends on (shape())
constexpr float SUNVOL_SCALE = 0.008f; // the sun volume's light a unit of lit air crossed, per Sky: Strength (calibrated on shots)
constexpr float KIND_SIDE  = 0.f;
constexpr float KIND_SHEET = 1.f;
constexpr float KIND_GLOW  = 2.f;
constexpr int   KINDS      = 4;
// The sky's motes' light (the sun volume's cubes): warm white, about the old prisms' (shaftsold).
constexpr glm::vec3 SUN_MOTE_COLOR{1.f, 0.93f, 0.8f};

enum class SourceKind : za::U8
{
    Torch,
    Spot,
    Lava,
    Lamp,
};

struct Source
{
    SourceKind kind{SourceKind::Torch};
    glm::vec3  mins{0.f}, maxs{0.f};
    za::U32    first{0}, count{0}; // its vertices in the buffer
    Volume     volume;             // what lights the motes
    int        style{-1};          // its light style (-1 none)
};

// A run of the static buffer drawn (the sources in view next to each other in it).
struct Range
{
    uint32_t first, count;
};

struct AshSite
{
    glm::vec3 pos{0.f};
    double    born{-1.0};
};

struct Stats
{
    int         sunOpenings{0}, torches{0}, spots{0}, lava{0}, lamps{0};
    int         spotsDropped{0}; // spot lights left without a cone: no solid within vr_amb_shafts_spot_anchor of them
    za::SizeT   vertices{0};
    double      buildMs{0.0};
    glm::vec3   sun{0.f, 0.f, -1.f}; // the sun's one way
    const char* sunFrom{"default"};  // where from: "worldspawn", "a _sun light", "default" (Sky: Sun Yaw, Slant)
    int         unlitWindows{0};     // sky openings the sun does not shine through
    int         drawnSources{0}, drawnGlows{0}, drawCalls{0}, views{0};
    int         volumeDrawn{0};  // views the sun volume was drawn in (since the build)
    double      cpuMs{0.0};      // the last frame's (volumes and the draws' CPU side)
    double      cpuMsFrame{0.0}; // being summed for this frame
    za::U64     hash{0};         // the placed geometry's
};

struct State
{
    const qmodel_t*    builtModel{nullptr};
    int                builtGen{-1};
    float              builtShape[SHAPE_N]{};
    za::Vector<Source> sources;
    za::Vector<Vertex> vertices; // the static ones (kept for the hash and a buffer made again)
    qvk_buffer         vbo{};
    bool               uploaded{false};
    za::Vector<Volume> frameVolumes;
    za::Vector<float>  volumeDist;
    za::Vector<Volume> sunCubes; // (this frame's, before they join frameVolumes)
    za::Vector<float>  sunCubeDist;
    za::Vector<Vertex> glows; // the dynamic lights' this frame
    za::Vector<Vertex> glowUpload;
    za::Vector<Range>  ranges;
    float              uploadedStrength[KINDS]{}; // the kinds' strengths baked into the buffer
    int                frame{-1};
    AshSite            ash[MAX_ASH_SITES];
    float              dlightDie[MAX_DLIGHTS]{};
    int                ashMade{0}; // ash sites made since the map (ambfix3: the test's count)
    bool               active{false};
    bool               volume{false}; // the current view's march
    qvk_query          probes[32]{};  // occlusion queries in flight, only for the test
    int                pending{0};
    qvk_query          activeProbe{};
    int                probeViews{0};
    za::U64            probeSamples{0};
    bool               probeDone{false};
    Stats              stats;
    // (vr_amb_shafts_test)
    int            testStep{0};
    int            testWait{0};
    int            testFrames{0};
    float          savedShafts{0.f}, savedMotes{0.f};
    float          sweepBeam{0.f}, sweepBeamOld{0.f}, sweepStill{0.f}; // (the speed checks: the most mean seen)
    int            sweepLit{0}, sweepOldLit{0}, sweepStillLit{0};
    int            ashAtTorch{0}, ashAtBlast{0}; // (ambfix3: ash sites made before the torch lit, before a blast)
    za::U64        testHash{0};
    testkit::Tally tally;
    char           testMap[64]{};
    char           line[3][160]{};
};
State state; // seat-shared: the map's shafts, one GPU buffer and program; the lit volumes round the first view

} // namespace

bool allowed()
{
    return VR_Android() == 0;
}

namespace
{

[[nodiscard]] int level()
{
    return allowed() ? za::clamp(static_cast<int>(vr_amb_shafts.value), 0, 3) : 0;
}

[[nodiscard]] bool anyOn()
{
    return level() > 0 || vr_amb_motes.value > 0.f;
}

using geom::vec;

void hashBytes(za::U64& h, const void* data, const za::SizeT n)
{
    const auto* p = static_cast<const unsigned char*>(data);
    for (za::SizeT i = 0; i < n; ++i)
    {
        h = (h ^ p[i]) * 1099511628211ull;
    }
}

void shape(float out[SHAPE_N])
{
    out[0] = vr_amb_shafts_slant.value;
    out[1] = vr_amb_shafts_yaw.value;
    out[2] = vr_amb_shafts_sun_auto.value;
    out[3] = vr_amb_shafts_sun_size.value; // (the sun volume's: shafts3)
    out[4] = vr_amb_shafts_vol_cell.value;
    out[5] = vr_amb_shafts_open_radius.value;
    out[6] = vr_amb_shafts_open_fade.value;
}

void releaseGpu()
{
    qvk_buffer_destroy(&state.vbo);
    state.uploaded = false;
}

void facePoly(const qmodel_t* m, const msurface_t* s, za::Vector<glm::vec3>& out)
{
    out.clear();
    for (int i = 0; i < s->numedges; ++i)
    {
        const int    e = m->surfedges[s->firstedge + i];
        const float* v = e >= 0 ? m->vertexes[m->edges[e].v[0]].position : m->vertexes[m->edges[-e].v[1]].position;
        out.pushBack(vec(v));
    }
}

[[nodiscard]] float polyArea(const za::Vector<glm::vec3>& p, glm::vec3& centroid)
{
    glm::vec3 sum{0.f};
    float     area = 0.f;
    for (za::SizeT i = 1; i + 1 < p.size(); ++i)
    {
        const float a = 0.5f * glm::length(glm::cross(p[i] - p[0], p[i + 1] - p[0]));
        sum += a * (p[0] + p[i] + p[i + 1]) * (1.f / 3.f);
        area += a;
    }
    centroid = area > 0.f ? sum / area : p.empty() ? glm::vec3{0.f} : p[0];
    return area;
}

// How far from `from` along `dir` the world lets the light go (at most `most`).
[[nodiscard]] float reach(const glm::vec3& from, const glm::vec3& dir, const float most)
{
    const trace_t tr = worldtrace::worldOnly(from, from + dir * most);
    if (tr.startsolid || tr.allsolid)
    {
        return 0.f;
    }
    return za::max(0.f, tr.fraction * most - 1.f);
}

void addGlow(za::Vector<Vertex>& out, const glm::vec3& c, const float radius, const glm::vec3& color, const int style, const float flicker)
{
    const float st    = static_cast<float>(style);
    const float cx[6] = {-1.f, 1.f, 1.f, -1.f, 1.f, -1.f};
    const float cy[6] = {-1.f, -1.f, 1.f, -1.f, 1.f, 1.f};
    for (int i = 0; i < 6; ++i)
    {
        out.pushBack(Vertex{glm::vec4{c, cx[i]},
                            glm::vec4{0.f, 0.f, 1.f, KIND_GLOW},
                            glm::vec4{color, cy[i]},
                            glm::vec4{st, 0.5f, radius, flicker}});
    }
}

void finishSource(Source& s)
{
    s.count = static_cast<za::U32>(state.vertices.size()) - s.first;
    s.mins  = glm::vec3{1e9f};
    s.maxs  = glm::vec3{-1e9f};
    for (za::U32 i = s.first; i < s.first + s.count; ++i)
    {
        const glm::vec3 p{state.vertices[i].pos};
        const float     r = state.vertices[i].normal.w > 1.5f ? state.vertices[i].extra.z * 3.f : 0.f;
        s.mins            = glm::min(s.mins, p - glm::vec3{r});
        s.maxs            = glm::max(s.maxs, p + glm::vec3{r});
    }
    state.sources.pushBack(s);
}

// ---------------------------------------------------------------------------------------------------------------------
// Sky openings: weighed for a map's sun way (the sun volume shows the light: the old prisms built here were removed,
// shaftsold).

struct SkyFace
{
    const msurface_t* surf;
    glm::vec3         n; // into the room
    int               parent;
};

[[nodiscard]] int findRoot(za::Vector<SkyFace>& f, int i)
{
    while (f[static_cast<za::SizeT>(i)].parent != i)
    {
        f[static_cast<za::SizeT>(i)].parent = f[static_cast<za::SizeT>(f[static_cast<za::SizeT>(i)].parent)].parent;
        i                                   = f[static_cast<za::SizeT>(i)].parent;
    }
    return i;
}

// The sun's way for the map (state.stats.sun): `sun` as named, or on a map that names none (Sky: Sun Way Per Map) the
// way round that shines through the most of its sky openings; the openings it shines through counted.
void pickSun(const qmodel_t* m, glm::vec3 sun)
{
    state.stats.sun = sun;
    za::Vector<SkyFace> faces;
    for (int i = 0; i < m->nummodelsurfaces; ++i)
    {
        const msurface_t* s = m->surfaces + m->firstmodelsurface + i;
        if (!(s->flags & SURF_DRAWSKY) || s->numedges < 3)
        {
            continue;
        }
        glm::vec3 n = vec(s->plane->normal);
        if (s->flags & SURF_PLANEBACK)
        {
            n = -n;
        }
        if (n.z > 0.3f)
        {
            continue; // (a sky floor: a pit's)
        }
        faces.pushBack(SkyFace{s, n, static_cast<int>(faces.size())});
    }
    if (faces.empty())
    {
        return;
    }
    // Faces sharing an edge and a plane are one opening.
    za::Vector<int> edgeFace(static_cast<za::SizeT>(m->numedges), -1);
    for (za::SizeT i = 0; i < faces.size(); ++i)
    {
        const msurface_t* s = faces[i].surf;
        for (int k = 0; k < s->numedges; ++k)
        {
            const int e = za::abs(m->surfedges[s->firstedge + k]);
            int&      o = edgeFace[static_cast<za::SizeT>(e)];
            if (o < 0)
            {
                o = static_cast<int>(i);
            }
            else if (glm::dot(faces[static_cast<za::SizeT>(o)].n, faces[i].n) > 0.98f)
            {
                const int ra = findRoot(faces, o), rb = findRoot(faces, static_cast<int>(i));
                faces[static_cast<za::SizeT>(za::max(ra, rb))].parent = za::min(ra, rb);
            }
        }
    }

    const float most = SKY_REACH;
    const float maxA = SKY_MAX_AREA;

    za::Vector<glm::vec3> poly;

    // The openings: their faces (members), area, middle, normal into the room, narrower width.
    struct Opening
    {
        za::SizeT first{0}, count{0}; // in openingFaces
        float     area{0.f}, width{0.f};
        glm::vec3 centre{0.f}, n{0.f};
    };
    za::Vector<Opening> openings;
    za::Vector<int>     openingFaces;
    for (za::SizeT root = 0; root < faces.size(); ++root)
    {
        if (findRoot(faces, static_cast<int>(root)) != static_cast<int>(root))
        {
            continue;
        }
        Opening o;
        o.first = openingFaces.size();
        for (za::SizeT i = root; i < faces.size(); ++i)
        {
            if (findRoot(faces, static_cast<int>(i)) == static_cast<int>(root))
            {
                openingFaces.pushBack(static_cast<int>(i));
                facePoly(m, faces[i].surf, poly);
                glm::vec3   c;
                const float a = polyArea(poly, c);
                o.centre += c * a;
                o.area += a;
            }
        }
        o.count = openingFaces.size() - o.first;
        if (o.area < SKY_MIN_AREA || o.area > maxA)
        {
            continue;
        }
        o.centre /= o.area;
        o.n = faces[root].n;
        // (its narrower way across: a slit, the gap over a wall's top or a crack, would make a thin bright line)
        const glm::vec3 pu = glm::normalize(
            glm::cross(o.n, za::fabs(o.n.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 pv = glm::cross(o.n, pu);
        float           lo[2]{1e9f, 1e9f}, hi[2]{-1e9f, -1e9f};
        for (za::SizeT j = o.first; j < o.first + o.count; ++j)
        {
            facePoly(m, faces[static_cast<za::SizeT>(openingFaces[j])].surf, poly);
            for (const glm::vec3& q : poly)
            {
                const float d[2] = {glm::dot(q, pu), glm::dot(q, pv)};
                for (int k = 0; k < 2; ++k)
                {
                    lo[k] = za::min(lo[k], d[k]);
                    hi[k] = za::max(hi[k], d[k]);
                }
            }
        }
        o.width = za::min(hi[0] - lo[0], hi[1] - lo[1]);
        if (o.width >= SKY_MIN_WIDTH)
        {
            openings.pushBack(o);
        }
    }
    const auto shaftStrength = [&](const Opening& o, const glm::vec3& way)
    {
        return glm::smoothstep(SUN_MIN_FACING, SUN_FULL_FACING, glm::dot(way, o.n)) *
               glm::smoothstep(SKY_MIN_WIDTH, SKY_FULL_WIDTH, o.width);
    };

    // A map that names no sun (id's): of the ways round at Sky: Slant (Sky: Sun Yaw first, every 15 degrees), the one
    // giving the most shafts (their openings' area by strength, those reaching SKY_MIN_LENGTH into the room; a tie
    // keeps the earlier). One way for the whole map all the same: its windows on that side get shafts, the others none.
    if (vr_amb_shafts_sun_auto.value != 0.f && !ZA_STRCMP(state.stats.sunFrom, "default"))
    {
        const float slant = za::clamp(vr_amb_shafts_slant.value, 0.f, 3.f);
        float       best  = -1.f;
        for (int k = 0; k < 24; ++k)
        {
            const float     yaw = (vr_amb_shafts_yaw.value + 15.f * static_cast<float>(k)) * (PI / 180.f);
            const glm::vec3 way = glm::normalize(glm::vec3{za::cos(yaw) * slant, za::sin(yaw) * slant, -1.f});
            float           lit = 0.f;
            for (const Opening& o : openings)
            {
                const float w = shaftStrength(o, way);
                if (w > 0.f && reach(o.centre + o.n, way, most) >= SKY_MIN_LENGTH)
                {
                    lit += o.area * w;
                }
            }
            if (lit > best * 1.001f + 1.f)
            {
                best = lit;
                sun  = way;
            }
        }
        state.stats.sunFrom = "auto: the most sky lit";
    }
    state.stats.sun = sun;
    for (const Opening& o : openings)
    {
        if (shaftStrength(o, sun) <= 0.f)
        {
            state.stats.unlitWindows++;
            Con_DPrintf(
                "vr_amb_shafts: the sky opening at (%.0f %.0f %.0f), %.0f square units, facing (%.2f %.2f %.2f): "
                "the sun does not shine through it\n",
                static_cast<double>(o.centre.x),
                static_cast<double>(o.centre.y),
                static_cast<double>(o.centre.z),
                static_cast<double>(o.area),
                static_cast<double>(o.n.x),
                static_cast<double>(o.n.y),
                static_cast<double>(o.n.z));
        }
        else if (reach(o.centre + o.n, sun, most) >= SKY_MIN_LENGTH)
        {
            state.stats.sunOpenings++;
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The map's lights: torches and flames, spot lights, plain lamps.

struct Ent
{
    char      classname[64]{};
    char      target[64]{};
    char      targetname[64]{};
    glm::vec3 origin{0.f};
    glm::vec3 color{1.f};
    glm::vec3 mangle{0.f};
    float     light{300.f};
    float     angle{40.f};
    int       style{0};
    bool      hasMangle{false};
    glm::vec3 sunMangle{0.f}; // worldspawn's _sunlight_mangle / _sun_mangle / sun_mangle
    bool      hasSunMangle{false};
    bool      isSun{false}; // a light with "_sun" "1" (ericw-tools: the sun's way by its mangle or target)
};

using strings::startsWith;

void parseEntities(const qmodel_t* m, za::Vector<Ent>& out)
{
    const char* data = m->entities;
    if (!data)
    {
        return;
    }
    while ((data = COM_Parse(data)) && com_token[0] == '{')
    {
        Ent e;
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
                q_strlcpy(e.classname, v, sizeof(e.classname));
            }
            else if (!ZA_STRCMP(key, "target"))
            {
                q_strlcpy(e.target, v, sizeof(e.target));
            }
            else if (!ZA_STRCMP(key, "targetname"))
            {
                q_strlcpy(e.targetname, v, sizeof(e.targetname));
            }
            else if (!ZA_STRCMP(key, "origin"))
            {
                sscanf(v, "%f %f %f", &e.origin.x, &e.origin.y, &e.origin.z);
            }
            else if (!ZA_STRCMP(key, "light") || !ZA_STRCMP(key, "_light"))
            {
                e.light = static_cast<float>(atof(v));
            }
            else if (!ZA_STRCMP(key, "_color") || !ZA_STRCMP(key, "color"))
            {
                sscanf(v, "%f %f %f", &e.color.x, &e.color.y, &e.color.z);
                const float peak = za::max(e.color.x, za::max(e.color.y, e.color.z));
                e.color          = peak > 0.f ? e.color / peak : glm::vec3{1.f};
            }
            else if (!ZA_STRCMP(key, "style"))
            {
                e.style = atoi(v);
            }
            else if (!ZA_STRCMP(key, "angle"))
            {
                e.angle = static_cast<float>(atof(v));
            }
            else if (!ZA_STRCMP(key, "mangle") || !ZA_STRCMP(key, "_mangle"))
            {
                sscanf(v, "%f %f %f", &e.mangle.x, &e.mangle.y, &e.mangle.z);
                e.hasMangle = true;
            }
            else if (!ZA_STRCMP(key, "_sunlight_mangle") || !ZA_STRCMP(key, "_sun_mangle") || !ZA_STRCMP(key, "sun_mangle"))
            {
                sscanf(v, "%f %f %f", &e.sunMangle.x, &e.sunMangle.y, &e.sunMangle.z);
                e.hasSunMangle = true;
            }
            else if (!ZA_STRCMP(key, "_sun"))
            {
                e.isSun = atoi(v) != 0;
            }
        }
        out.pushBack(e);
    }
}

[[nodiscard]] glm::vec3 mangleDir(const glm::vec3& mangle) // (yaw, pitch: -90 straight down)
{
    const float y = mangle.x * (PI / 180.f), p = mangle.y * (PI / 180.f);
    return glm::vec3{za::cos(y) * za::cos(p), za::sin(y) * za::cos(p), za::sin(p)};
}

// The map's sun, the way its light goes: the worldspawn's _sunlight_mangle (or _sun_mangle, sun_mangle: ericw-tools'
// keys), else a light with "_sun" "1" (its mangle, or toward its target), else straight down leaning by Sky: Slant
// toward Sky: Sun Yaw (id's maps name none). At least SUN_LEAST_DOWN downward.
[[nodiscard]] glm::vec3 sunDirection(const za::Vector<Ent>& ents, const char*& from)
{
    glm::vec3 dir{0.f};
    from = "default";
    for (const Ent& e : ents)
    {
        if (!ZA_STRCMP(e.classname, "worldspawn") && e.hasSunMangle)
        {
            dir  = mangleDir(e.sunMangle);
            from = "worldspawn";
            break;
        }
    }
    for (const Ent& e : ents)
    {
        if (glm::length(dir) > 0.5f)
        {
            break;
        }
        if (!e.isSun)
        {
            continue;
        }
        if (e.target[0])
        {
            for (const Ent& t : ents)
            {
                if (t.targetname[0] && !ZA_STRCMP(t.targetname, e.target) && glm::length(t.origin - e.origin) > 1.f)
                {
                    dir = glm::normalize(t.origin - e.origin);
                    break;
                }
            }
        }
        else if (e.hasMangle)
        {
            dir = mangleDir(e.mangle);
        }
        from = "a _sun light";
    }
    if (glm::length(dir) < 0.5f)
    {
        const float yaw   = vr_amb_shafts_yaw.value * (PI / 180.f);
        const float slant = za::clamp(vr_amb_shafts_slant.value, 0.f, 3.f);
        dir               = glm::normalize(glm::vec3{za::cos(yaw) * slant, za::sin(yaw) * slant, -1.f});
        from              = "default";
    }
    if (dir.z > -SUN_LEAST_DOWN)
    {
        const glm::vec2 h{dir.x, dir.y};
        const float     hl = glm::length(h);
        const glm::vec2 hd = hl > 0.001f ? h / hl : glm::vec2{1.f, 0.f};
        const float     hz = za::sqrt(1.f - SUN_LEAST_DOWN * SUN_LEAST_DOWN);
        dir                = glm::vec3{hd.x * hz, hd.y * hz, -SUN_LEAST_DOWN};
    }
    return dir;
}

// Is solid within `within` units of `p` (along the six axes): the world, or a brush entity at its spawn place (a
// func_wall, a door, a platform)? A light placed in mid-air has none.
[[nodiscard]] bool nearSolid(const glm::vec3& p, const float within)
{
    const glm::vec3 ways[6] =
        {{1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, 1.f}, {0.f, 0.f, -1.f}};
    for (const glm::vec3& w : ways)
    {
        const trace_t tr = worldtrace::world(p, p + w * within);
        if (tr.startsolid || tr.allsolid || tr.fraction * within < within - 1.f)
        {
            return true;
        }
    }
    return false;
}

void buildSpot(const Ent& e, const glm::vec3& dir)
{
    const float anchor = vr_amb_shafts_spot_anchor.value;
    if (anchor > 0.f && !nearSolid(e.origin, anchor))
    {
        state.stats.spotsDropped++; // (placed in mid-air: a cone hanging from nothing)
        Con_DPrintf("vr_amb_shafts: spot light at (%.0f %.0f %.0f) has no solid within %.0f units: no cone\n",
                    static_cast<double>(e.origin.x),
                    static_cast<double>(e.origin.y),
                    static_cast<double>(e.origin.z),
                    static_cast<double>(anchor));
        return;
    }
    const float half  = za::clamp(e.angle, 10.f, 120.f) * 0.5f * (PI / 180.f);
    const float slope = za::sin(half) / za::max(0.05f, za::cos(half));
    const float most  = za::clamp(e.light * 1.2f, 96.f, SPOT_MAX_LENGTH);
    const float axisL = reach(e.origin, dir, most);
    if (axisL < 32.f)
    {
        return;
    }
    const glm::vec3 side = glm::normalize(
        glm::cross(dir, za::fabs(dir.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 up = glm::cross(dir, side);
    glm::vec3       rim[CONE_SIDES];
    glm::vec3       rimN[CONE_SIDES];
    for (int j = 0; j < CONE_SIDES; ++j)
    {
        const float     a   = 2.f * PI * static_cast<float>(j) / CONE_SIDES;
        const glm::vec3 out = side * za::cos(a) + up * za::sin(a);
        const glm::vec3 ray = glm::normalize(dir + out * slope);
        rim[j]              = e.origin + ray * reach(e.origin, ray, most / za::max(0.2f, glm::dot(ray, dir)));
        rimN[j]             = glm::normalize(out - dir * slope);
    }
    const float     strength = za::clamp(e.light / 300.f, 0.3f, 2.f);
    const glm::vec3 color    = e.color * strength;
    Source          src;
    src.kind       = SourceKind::Spot;
    src.style      = e.style > 0 && e.style < 64 ? e.style : -1;
    src.first      = static_cast<za::U32>(state.vertices.size());
    const float st = static_cast<float>(src.style);
    for (int j = 0; j < CONE_SIDES; ++j)
    {
        const int       k  = (j + 1) % CONE_SIDES;
        const glm::vec3 nm = glm::normalize(rimN[j] + rimN[k]);
        const float     u0 = static_cast<float>(j) * 0.5f, u1 = static_cast<float>(j + 1) * 0.5f;
        const auto      v = [&](const glm::vec3& p, const glm::vec3& n, const float t, const float u)
        { return Vertex{glm::vec4{p, t}, glm::vec4{n, KIND_SIDE}, glm::vec4{color, u}, glm::vec4{st, 1.f, 0.f, 0.25f}}; };
        state.vertices.pushBackMultiple(v(e.origin, nm, 0.f, 0.5f * (u0 + u1)),
                                        v(rim[j], rimN[j], 1.f, u0),
                                        v(rim[k], rimN[k], 1.f, u1));
    }
    src.volume = Volume{e.origin,
                        axisL * 0.8f,
                        dir,
                        axisL * 0.8f * slope,
                        color,
                        VolumeKind::Cone,
                        0.f,
                        0.f,
                        static_cast<za::U32>(state.sources.size()) * 2246822519u + 7u,
                        1.f};
    finishSource(src);
    state.stats.spots++;
}

void buildLights(const za::Vector<Ent>& ents)
{
    for (const Ent& e : ents)
    {
        if (e.isSun)
        {
            continue; // (the sky shafts' way, not a spot light's cone)
        }
        const bool torch = startsWith(e.classname, "light_torch");
        const bool flame = startsWith(e.classname, "light_flame");
        if (torch || flame)
        {
            const bool large = startsWith(e.classname, "light_flame_large") || startsWith(e.classname, "light_flame_pyre") ||
                               startsWith(e.classname, "light_flame_brazier");
            const float     lift   = torch ? 10.f : large ? 14.f : 4.f;
            const float     radius = torch ? 34.f : large ? 54.f : 26.f;
            const glm::vec3 warm{1.f, 0.58f, 0.26f};
            const glm::vec3 c = e.origin + glm::vec3{0.f, 0.f, lift};
            Source          src;
            src.kind  = SourceKind::Torch;
            src.style = e.style > 0 && e.style < 64 ? e.style : -1;
            src.first = static_cast<za::U32>(state.vertices.size());
            addGlow(state.vertices, c, radius, warm, src.style, 0.2f + static_cast<float>(state.sources.size() % 17) * 0.05f);
            src.volume = Volume{c - glm::vec3{0.f, 0.f, 60.f},
                                120.f,
                                glm::vec3{0.f, 0.f, 1.f},
                                60.f,
                                warm * 0.8f,
                                VolumeKind::Sphere,
                                1.f,
                                7.f,
                                static_cast<za::U32>(state.sources.size()) * 3266489917u + 3u,
                                1.f};
            finishSource(src);
            state.stats.torches++;
            continue;
        }
        if (ZA_STRCMP(e.classname, "light") != 0 && !startsWith(e.classname, "light_fluoro"))
        {
            continue;
        }
        // A spot light: aimed at its target (an info_null's place) or by its mangle.
        glm::vec3 dir{0.f};
        if (e.target[0])
        {
            for (const Ent& t : ents)
            {
                if (t.targetname[0] && !ZA_STRCMP(t.targetname, e.target))
                {
                    const glm::vec3 d = t.origin - e.origin;
                    dir               = glm::length(d) > 1.f ? glm::normalize(d) : glm::vec3{0.f};
                    break;
                }
            }
        }
        else if (e.hasMangle)
        {
            dir = mangleDir(e.mangle);
        }
        if (glm::length(dir) > 0.5f)
        {
            buildSpot(e, dir);
            continue;
        }
        if (e.light >= 300.f)
        {
            Source src;
            src.kind      = SourceKind::Lamp;
            src.style     = e.style > 0 && e.style < 64 ? e.style : -1;
            src.first     = static_cast<za::U32>(state.vertices.size());
            const float r = za::clamp(e.light * 0.1f, 20.f, 56.f);
            addGlow(state.vertices, e.origin, r, e.color * za::clamp(e.light / 400.f, 0.5f, 1.5f), src.style, 0.f);
            src.volume = Volume{e.origin - glm::vec3{0.f, 0.f, r * 1.5f},
                                r * 3.f,
                                glm::vec3{0.f, 0.f, 1.f},
                                r * 1.5f,
                                e.color * 0.6f,
                                VolumeKind::Sphere,
                                0.f,
                                0.f,
                                static_cast<za::U32>(state.sources.size()) * 668265263u + 5u,
                                1.f};
            finishSource(src);
            state.stats.lamps++;
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Lava: sheets of glow over it, in pieces for culling.

void buildLava(const qmodel_t* m)
{
    za::Vector<glm::vec3> poly;
    const glm::vec3       lavaColor{1.f, 0.42f, 0.12f};
    for (int i = 0; i < m->nummodelsurfaces; ++i)
    {
        const msurface_t* s = m->surfaces + m->firstmodelsurface + i;
        if (!(s->flags & SURF_DRAWLAVA) || s->numedges < 3)
        {
            continue;
        }
        glm::vec3 n = vec(s->plane->normal);
        if (s->flags & SURF_PLANEBACK)
        {
            n = -n;
        }
        if (n.z < 0.7f)
        {
            continue; // (only lava lying face up)
        }
        facePoly(m, s, poly);
        glm::vec3   c;
        const float area = polyArea(poly, c);
        if (area < 64.f)
        {
            continue;
        }
        Source src;
        src.kind  = SourceKind::Lava;
        src.first = static_cast<za::U32>(state.vertices.size());
        for (const auto& layer : LAVA_LAYERS)
        {
            const glm::vec3 lift{0.f, 0.f, layer[0]};
            const glm::vec3 col = lavaColor * layer[1];
            for (za::SizeT k = 1; k + 1 < poly.size(); ++k)
            {
                const auto v = [&](const glm::vec3& p)
                {
                    return Vertex{glm::vec4{p + lift, 0.f},
                                  glm::vec4{0.f, 0.f, 1.f, KIND_SHEET},
                                  glm::vec4{col, (p.x + p.y) / 64.f},
                                  glm::vec4{-1.f, 1.f, 0.f, 1.f}};
                };
                state.vertices.pushBackMultiple(v(poly[0]), v(poly[k]), v(poly[k + 1]));
            }
        }
        const float r = za::clamp(za::sqrt(area / PI), 24.f, 128.f);
        src.volume    = Volume{c + glm::vec3{0.f, 0.f, 2.f},
                               72.f,
                               glm::vec3{0.f, 0.f, 1.f},
                               r,
                               lavaColor * 0.7f,
                               VolumeKind::Shaft,
                               1.f,
                               12.f,
                               static_cast<za::U32>(i) * 374761393u + 11u,
                               1.f};
        finishSource(src);
        state.stats.lava++;
    }
}

void build(const qmodel_t* m)
{
    const double t0 = Sys_DoubleTime();
    releaseGpu();
    state.sources.clear();
    state.vertices.clear();
    state.stats = Stats{};
    for (AshSite& a : state.ash)
    {
        a = AshSite{}; // (gemrev 7: the last map's ash, born at its cl.time, came back here once the clock got there)
    }
    for (float& die : state.dlightDie)
    {
        die = 0.f;
    }
    state.builtModel = m;
    state.builtGen   = worldGeneration();
    shape(state.builtShape);
    if (!m)
    {
        return;
    }
    za::Vector<Ent> ents;
    parseEntities(m, ents);
    pickSun(m, sunDirection(ents, state.stats.sunFrom));
    sunvol::bake(m, state.stats.sun); // (the sky's shafts as lit air: shafts3; its lit cubes the motes', shaftsold)
    buildLights(ents);
    buildLava(m);
    state.stats.vertices = state.vertices.size();
    state.stats.hash     = 1469598103934665603ull;
    hashBytes(state.stats.hash, state.vertices.data(), state.vertices.size() * sizeof(Vertex));
    state.stats.buildMs = (Sys_DoubleTime() - t0) * 1000.0;
}

[[nodiscard]] bool shapeChanged()
{
    float now[SHAPE_N];
    shape(now);
    for (int i = 0; i < SHAPE_N; ++i)
    {
        if (now[i] != state.builtShape[i])
        {
            return true;
        }
    }
    return false;
}

void ensureBuilt()
{
    if (state.builtModel != cl.worldmodel || state.builtGen != worldGeneration() || shapeChanged())
    {
        build(cl.worldmodel);
    }
}

[[nodiscard]] bool sourceOn(const SourceKind k, const int lvl)
{
    switch (k)
    {
        case SourceKind::Torch:
        case SourceKind::Spot:
            return vr_amb_shafts_static.value != 0.f && lvl >= 2;
        case SourceKind::Lava:
            return vr_amb_shafts_lava.value != 0.f && lvl >= 2;
        case SourceKind::Lamp:
            return vr_amb_shafts_lamps.value != 0.f && lvl >= 2;
    }
    return false;
}

[[nodiscard]] float kindStrength(const SourceKind k)
{
    switch (k)
    {
        case SourceKind::Torch:
        case SourceKind::Lamp:
            return vr_amb_shafts_halo_bright.value;
        case SourceKind::Spot:
            return vr_amb_shafts_spot_bright.value;
        case SourceKind::Lava:
            return vr_amb_shafts_lava_bright.value;
    }
    return 0.f;
}

// The sky's light (the sun volume): Sky Openings on, at any level; Sky: Strength.
[[nodiscard]] bool skyOn()
{
    return vr_amb_shafts_sky.value != 0.f;
}

[[nodiscard]] float skyStrength()
{
    return za::max(0.f, vr_amb_shafts_sky_bright.value);
}

[[nodiscard]] float boxDistance(const glm::vec3& p, const glm::vec3& mins, const glm::vec3& maxs)
{
    return glm::length(glm::clamp(p, mins, maxs) - p);
}

// Into `list` (its distances `dist`), nearest first (insertion; at most `cap` kept).
void addVolumeTo(const Volume&       v,
                 const glm::vec3&    eye,
                 const float         most,
                 za::Vector<Volume>& list,
                 za::Vector<float>&  dist,
                 const int           cap)
{
    const glm::vec3 mid = v.base + v.axis * (v.length * 0.5f);
    const float     d   = za::max(0.f, glm::length(mid - eye) - 0.5f * v.length - v.radius);
    if (d > most || v.length <= 0.f || v.radius <= 0.f)
    {
        return;
    }
    za::SizeT at = list.size();
    while (at > 0 && dist[at - 1] > d)
    {
        --at;
    }
    if (at >= static_cast<za::SizeT>(cap))
    {
        return;
    }
    if (list.size() < static_cast<za::SizeT>(cap))
    {
        list.pushBack(v);
        dist.pushBack(d);
    }
    for (za::SizeT i = list.size() - 1; i > at; --i)
    {
        list[i] = list[i - 1];
        dist[i] = dist[i - 1];
    }
    list[at] = v;
    dist[at] = d;
}

void addVolume(const Volume& v, const glm::vec3& eye, const float most)
{
    addVolumeTo(v, eye, most, state.frameVolumes, state.volumeDist, MAX_VOLUMES);
}

[[nodiscard]] float styleLevel(const int style)
{
    return style >= 0 && style < MAX_LIGHTSTYLES ? static_cast<float>(d_lightstylevalue[style]) / 256.f : 1.f;
}

// Once a frame: the lit volumes near you (the motes'), the dynamic lights' glows, new explosions' ash.
void frameUpdate()
{
    if (state.frame == host_framecount)
    {
        return;
    }
    state.frame = host_framecount;
    state.frameVolumes.clear();
    state.volumeDist.clear();
    state.glows.clear();
    state.stats.cpuMs      = state.stats.cpuMsFrame;
    state.stats.cpuMsFrame = 0.0;
    if (!anyOn() || !cl.worldmodel)
    {
        return;
    }
    const double    t0       = Sys_DoubleTime();
    const glm::vec3 eye      = portals::cameraOrigin(); // (a gate's view drawn first: its camera's, seatviews)
    const int       lvl      = level();
    const float     motesFar = za::clamp(vr_amb_motes_distance.value, 32.f, 8192.f);
    const int       motesLvl = za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3);

    // The static sources (the motes light by every kind switched on, whatever the shafts' level).
    for (const Source& s : state.sources)
    {
        if (!sourceOn(s.kind, motesLvl > 0 ? 3 : lvl))
        {
            continue;
        }
        if (boxDistance(eye, s.mins, s.maxs) > motesFar)
        {
            continue;
        }
        Volume v = s.volume;
        v.color *= styleLevel(s.style);
        addVolume(v, eye, motesFar);
    }
    // The sky's light: the sun volume's lit cubes near you (shaftsold: the motes sit in its lit air, each lit by it),
    // their own list (the other lights keep theirs), after the others in frameVolumes (below).
    state.sunCubes.clear();
    state.sunCubeDist.clear();
    if (skyOn() && motesLvl > 0 && sunvol::ready())
    {
        constexpr float   B = sunvol::MOTE_BRICK;
        const glm::vec3   diagonal{1.f / 1.7320508f};
        const glm::ivec3* bricks = sunvol::moteBricks().data();
        const za::SizeT   n      = sunvol::moteBricks().size();
        for (za::SizeT i = 0; i < n; ++i)
        {
            const glm::vec3 lo = glm::vec3{bricks[i]} * B;
            if (boxDistance(eye, lo, lo + glm::vec3{B}) > motesFar)
            {
                continue;
            }
            addVolumeTo(Volume{lo, B * 1.7320508f, diagonal, 1.f, SUN_MOTE_COLOR, VolumeKind::Sun, 0.f, 0.f, 0x50a1u, 1.f, true},
                        eye,
                        motesFar,
                        state.sunCubes,
                        state.sunCubeDist,
                        MAX_SUN_CUBES);
        }
    }

    // Explosions (a new large dynamic light): their ash hangs a while.
    const double now  = cl.time;
    const float  life = za::max(0.f, vr_amb_motes_ash_life.value);
    for (int i = 0; i < MAX_DLIGHTS; ++i)
    {
        const dlight_t& dl = cl_dlights[i];
        if (dl.die < cl.time || dl.radius <= 1.f)
        {
            state.dlightDie[i] = 0.f;
            continue;
        }
        // ambfix3: an explosion's light is new in its slot (not alive the frame before) and lives a while (Quake's 0.5
        // s). A light renewed every frame (your torch's: its die moves on each frame; a rocket's, a powerup's glow, a
        // muzzle flash: 0.1 s at most) is not one: it made a fresh ash site, reseeded, every frame, so the flakes round
        // your lit torch jumped about as fast-flickering dark specks (his flat notes e1m1 15-44-23, 16-24-21).
        const bool fresh   = state.dlightDie[i] == 0.f && dl.die - static_cast<float>(cl.time) >= 0.25f &&
                             !flashlight::ownsLight(dl.key);
        state.dlightDie[i] = dl.die;
        if (fresh && dl.radius >= EXPLOSION_RADIUS && life > 0.f)
        {
            int slot = 0;
            for (int k = 1; k < MAX_ASH_SITES; ++k)
            {
                if (state.ash[k].born < state.ash[slot].born)
                {
                    slot = k;
                }
            }
            state.ash[slot] = AshSite{vec(dl.origin), now};
            ++state.ashMade;
        }
        // High: a glow round each dynamic light (yours: your torch's beam is its own).
        if (lvl >= 3 && vr_amb_shafts_dlights.value != 0.f &&
            static_cast<int>(state.glows.size()) < MAX_DLIGHT_GLOWS * 6 && !flashlight::ownsLight(dl.key))
        {
            const glm::vec3 p = vec(dl.origin);
            if (glm::length(p - eye) < LEVEL_DISTANCE[3])
            {
                const glm::vec3 c{dl.color[0], dl.color[1], dl.color[2]};
                const glm::vec3 col = glm::length(c) > 0.01f ? c : glm::vec3{1.f, 0.8f, 0.5f};
                addGlow(state.glows, p, za::clamp(dl.radius * 0.18f, 12.f, 64.f), col * 0.8f, -1, 0.f);
            }
        }
    }
    if (vr_amb_motes_ash.value != 0.f)
    {
        for (AshSite& a : state.ash)
        {
            const double age = now - a.born;
            if (age < 0.0)
            {
                a = AshSite{}; // (cl.time gone back: a load; that ash is another time's)
            }
            if (a.born < 0.0 || age < 0.0 || age > life)
            {
                continue;
            }
            const float fade = 1.f - static_cast<float>(age / life);
            addVolume(Volume{a.pos - glm::vec3{0.f, 0.f, ASH_SITE_RADIUS},
                             ASH_SITE_RADIUS * 2.f,
                             glm::vec3{0.f, 0.f, 1.f},
                             ASH_SITE_RADIUS,
                             glm::vec3{0.4f, 0.36f, 0.32f},
                             VolumeKind::Sphere,
                             1.f,
                             -3.f,
                             static_cast<za::U32>(a.born * 1000.0) * 2654435761u,
                             fade * fade},
                      eye,
                      motesFar);
        }
    }
    // Your torch's beam.
    glm::vec3 lens, dir;
    float     range = 0.f, cosOuter = 1.f;
    if (vr_amb_motes_flashlight.value != 0.f && flashlight::beamNow(lens, dir, range, cosOuter) && range > 8.f)
    {
        const float len  = za::min(range, 420.f);
        const float tanA = za::sqrt(za::max(0.f, 1.f - cosOuter * cosOuter)) / za::max(0.1f, cosOuter);
        addVolume(Volume{lens, len, dir, len * tanA, glm::vec3{1.f, 0.95f, 0.85f}, VolumeKind::Cone, 0.f, 0.f, 0x5eedu, 1.f, true},
                  eye,
                  motesFar);
    }
    for (za::SizeT i = 0; i < state.sunCubes.size(); ++i)
    {
        state.frameVolumes.pushBack(state.sunCubes[i]);
        state.volumeDist.pushBack(state.sunCubeDist[i]);
    }
    state.stats.cpuMsFrame += (Sys_DoubleTime() - t0) * 1000.0;
}

[[nodiscard]] float distanceLimit()
{
    return LEVEL_DISTANCE[level()] * za::clamp(vr_amb_shafts_distance.value, 0.1f, 8.f);
}

void gatherShafts(r_view_t& view)
{
    const int       lvl = level();
    const double    t0  = Sys_DoubleTime();
    const glm::vec3 eye = vec(view.middle);
    const float     far = distanceLimit();

    // The static glows, cones and lava near and in view: their ranges (one draw for each run of them in the buffer).
    za::Vector<Range>& ranges = state.ranges;
    ranges.clear();
    int drawn = 0;
    for (const Source& s : state.sources)
    {
        if (s.count == 0 || !sourceOn(s.kind, lvl) || kindStrength(s.kind) <= 0.f || boxDistance(eye, s.mins, s.maxs) > far)
        {
            continue;
        }
        vec3_t mins{s.mins.x, s.mins.y, s.mins.z}, maxs{s.maxs.x, s.maxs.y, s.maxs.z};
        if (R_CullBox(mins, maxs))
        {
            continue;
        }
        ++drawn;
        // (its kind's strength baked in below: a uniform per kind would split the runs; the vertices hold the colour)
        if (!ranges.empty() && ranges.back().first + ranges.back().count == s.first)
        {
            ranges.back().count += s.count;
        }
        else
        {
            ranges.pushBack(Range{s.first, s.count});
        }
    }
    state.stats.drawnSources = drawn;
    state.stats.drawnGlows   = static_cast<int>(state.glows.size() / 6);
    if (ranges.empty() && state.glows.empty())
    {
        state.stats.cpuMsFrame += (Sys_DoubleTime() - t0) * 1000.0;
        return;
    }
    const float strength[KINDS] = {kindStrength(SourceKind::Torch),
                                   kindStrength(SourceKind::Spot),
                                   kindStrength(SourceKind::Lava),
                                   kindStrength(SourceKind::Lamp)};
    for (int i = 0; i < KINDS; ++i)
    {
        state.uploaded            = state.uploaded && strength[i] == state.uploadedStrength[i];
        state.uploadedStrength[i] = strength[i];
    }
    if (!state.uploaded)
    {
        // The kinds' strengths go into the colours here (the buffer made again when one changes).
        za::Vector<Vertex>& scaled = state.glowUpload;
        scaled                     = state.vertices;
        for (const Source& s : state.sources)
        {
            const float k = za::max(0.f, kindStrength(s.kind));
            for (za::U32 i = s.first; i < s.first + s.count; ++i)
            {
                scaled[i].color.x *= k;
                scaled[i].color.y *= k;
                scaled[i].color.z *= k;
            }
        }
        qvk_buffer_destroy(&state.vbo);
        if (!scaled.empty())
        {
            state.vbo = qvk_buffer_create("vr ambient light shafts",
                                          static_cast<uint32_t>(scaled.size() * sizeof(Vertex)),
                                          scaled.data());
        }
        state.uploaded = true;
    }
    // A portal has oblique depth. As with particles, its glows keep the hard depth test.
    if (!view.direct && view.kind != R_VIEW_PORTAL && vr_amb_shafts_soft.value > 0.f)
    {
        view.wants_distances = true;
        view.wants_late_distances |= R_SoftSpritesPending() != 0;
    }
    state.stats.cpuMsFrame += (Sys_DoubleTime() - t0) * 1000.0;
}

void collectProbes()
{
    for (int i = 0; i < state.pending;)
    {
        uint64_t out[4];
        if (!qvk_query_done(state.probes[i], out))
        {
            ++i;
            continue;
        }
        state.probeSamples += out[0];
        state.probes[i] = state.probes[--state.pending];
        state.probeDone = state.pending == 0 && state.probeViews == 0;
    }
}

// The volume and the glows share the effects pass. Count their samples together, before the motes.
void startProbe(qvk_cmd* cmd)
{
    if (state.probeViews && state.pending < 32)
    {
        state.activeProbe             = qvk_query_begin(cmd, QVK_Q_SAMPLES, "shaft probe");
        state.probes[state.pending++] = state.activeProbe;
        --state.probeViews;
    }
}

void drawShafts()
{
    const double t0 = Sys_DoubleTime();
    QVR_GPU_PROFILE("amb shafts");
    const r_view_t* view;
    qvk_cmd* const  cmd   = R_OpenPass(&view);
    int             calls = state.volume ? 1 : 0;
    if (!state.volume)
    {
        startProbe(cmd);
    }
    if (!state.ranges.empty() || !state.glows.empty())
    {
        const auto* eye = view->middle;
        qvk_block_light_shafts
            block{.Eye        = {eye[0], eye[1], eye[2], static_cast<float>(cl.time)},
                  .Params     = {za::max(0.f, vr_amb_shafts_bright.value),
                                 !view->direct && view->kind != R_VIEW_PORTAL && view->distances.id ? 1.f : 0.f,
                                 distanceLimit(),
                                 za::clamp(vr_amb_shafts_noise.value, 0.f, 1.f)},
                  .Params2    = {vr_amb_shafts_scroll.value,
                                 za::clamp(vr_amb_shafts_dither.value, 0.f, 2.f),
                                 40.f,
                                 za::max(0.f, vr_amb_shafts_soft.value)},
                  .GlowParams = {za::max(0.05f, vr_amb_shafts_halo.value), 0.6f, 0.f, 0.f}};
        for (int i = 0; i < 64; ++i)
        {
            block.Styles[i / 4][i % 4] = styleLevel(i);
        }
        static constexpr qvk_state shafts{.program = QVK_LIGHT_SHAFTS,
                                          .vertex  = QVK_V_VEC4_4,
                                          .blend   = QVK_BLEND_PREMUL,
                                          .cull    = QVK_CULL_NONE,
                                          .z       = QVK_Z_TEST};
        qvk_draw_desc              draw{.state = &shafts, .block = &block, .blocksize = sizeof(block)};
        if (!state.ranges.empty())
        {
            draw.vertices[0] = qvk_all(state.vbo);
            for (const Range& r : state.ranges)
            {
                draw.first = r.first;
                draw.count = r.count;
                qvk_draw(cmd, &draw);
                ++calls;
            }
        }
        if (!state.glows.empty())
        {
            const float         k  = za::max(0.f, vr_amb_shafts_halo_bright.value);
            za::Vector<Vertex>& up = state.glowUpload;
            up                     = state.glows;
            for (Vertex& v : up)
            {
                v.color.x *= k;
                v.color.y *= k;
                v.color.z *= k;
            }
            draw.first       = 0;
            draw.count       = static_cast<uint32_t>(up.size());
            draw.vertices[0] = qvk_upload(up.data(), static_cast<uint32_t>(up.size() * sizeof(Vertex)));
            qvk_draw(cmd, &draw);
            ++calls;
        }
    }
    if (state.activeProbe.id)
    {
        qvk_query_end(cmd, state.activeProbe);
        state.activeProbe = {};
    }
    state.stats.drawCalls = calls;
    state.stats.views++;
    state.stats.cpuMsFrame += (Sys_DoubleTime() - t0) * 1000.0;
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands.

[[nodiscard]] const char* kindName(const SourceKind k)
{
    switch (k)
    {
        case SourceKind::Torch:
            return "torch";
        case SourceKind::Spot:
            return "spot";
        case SourceKind::Lava:
            return "lava";
        case SourceKind::Lamp:
            return "lamp";
    }
    return "?";
}

void info_f()
{
    if (!cl.worldmodel)
    {
        Con_Printf("vr_amb_shafts_info: no map\n");
        return;
    }
    ensureBuilt();
    const Stats& s = state.stats;
    Con_Printf(
        "vr_amb_shafts_info: level %d: %d torch glows, %d spot cones (%d spot lights in mid-air without), %d lava pieces, %d lamps; "
        "%u vertices (%.2f MB), built in %.2f ms; hash %016llx\n",
        level(),
        s.torches,
        s.spots,
        s.spotsDropped,
        s.lava,
        s.lamps,
        static_cast<unsigned>(s.vertices),
        static_cast<double>(s.vertices * sizeof(Vertex)) / (1024.0 * 1024.0),
        s.buildMs,
        static_cast<unsigned long long>(s.hash));
    Con_Printf("  sun (%s): way (%.2f %.2f %.2f); it shines through %d sky openings, %d face away from it\n",
               s.sunFrom,
               static_cast<double>(s.sun.x),
               static_cast<double>(s.sun.y),
               static_cast<double>(s.sun.z),
               s.sunOpenings,
               s.unlitWindows);
    const sunvol::Stats& v = sunvol::stats();
    Con_Printf(
        "  sun volume: %dx%dx%d cells of %.0f/%.0f u, %.2f MB, %d lit (%d sky, %d air; %d sky leaves), baked in %.1f ms (columns %.1f, light %.1f, rest %.1f), hash "
        "%016llx; strongest shaft (%.0f %.0f %.0f), %.0f u of light; %d lit %.0f-unit cubes for the motes\n",
        v.nu,
        v.nv,
        v.nw,
        static_cast<double>(v.cellU),
        static_cast<double>(v.cellW),
        static_cast<double>(v.megabytes),
        v.litCells,
        v.skyCells,
        v.airCells,
        v.skyLeaves,
        v.bakeMs,
        v.columnsMs,
        v.lightMs,
        v.bakeMs - v.columnsMs - v.lightMs,
        static_cast<unsigned long long>(v.hash),
        static_cast<double>(v.best.x),
        static_cast<double>(v.best.y),
        static_cast<double>(v.best.z),
        static_cast<double>(v.bestLength),
        v.moteBricks,
        static_cast<double>(sunvol::MOTE_BRICK));
    Con_Printf("  sun volume march: vr_amb_shafts_clip %g, the lit cells' box %.1f%% of the volume\n",
               static_cast<double>(vr_amb_shafts_clip.value),
               static_cast<double>(v.litBoxShare) * 100.0);
    Con_Printf("  last frame: %d sources drawn, %d dynamic glows, %d draw calls, %d volumes lit, CPU %.3f ms\n",
               s.drawnSources,
               s.drawnGlows,
               s.drawCalls,
               static_cast<int>(state.frameVolumes.size()),
               s.cpuMs);
    const bool all = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "all");
    int        n   = 0;
    for (const Source& src : state.sources)
    {
        if (!all && n >= 12)
        {
            break;
        }
        const glm::vec3 c = 0.5f * (src.mins + src.maxs);
        Con_Printf("  %s %d: middle (%.0f %.0f %.0f), size (%.0f %.0f %.0f), reach %.0f\n",
                   kindName(src.kind),
                   n,
                   c.x,
                   c.y,
                   c.z,
                   src.maxs.x - src.mins.x,
                   src.maxs.y - src.mins.y,
                   src.maxs.z - src.mins.z,
                   src.volume.length);
        ++n;
    }
}

[[nodiscard]] const Source* findSource(const char* kind, int index)
{
    for (const Source& s : state.sources)
    {
        if (!ZA_STRCMP(kindName(s.kind), kind) && index-- == 0)
        {
            return &s;
        }
    }
    return nullptr;
}

// Stands you beside a source, looking at its middle. False: none of that kind.
void gotoTarget(const glm::vec3& target, bool sideOn);

bool gotoSource(const char* kind, const int index)
{
    ensureBuilt();
    if (!ZA_STRCMP(kind, "sun") || !ZA_STRCMP(kind, "sky")) // ("sky": the old prisms', removed: shaftsold)
    {
        // The sun volume's strongest shaft (shafts3): its middle.
        if (!sunvol::stats().hasBest)
        {
            return false;
        }
        gotoTarget(sunvol::stats().best, true);
        return true;
    }
    const Source* s = findSource(kind, index);
    if (!s)
    {
        return false;
    }
    const Volume& v = s->volume;
    // (a glow's middle; a shaft's or cone's lower part, where it is seen side-on from the floor)
    const float along = s->kind == SourceKind::Torch || s->kind == SourceKind::Lamp ? 0.5f : 0.65f;
    gotoTarget(v.base + v.axis * (v.length * along), false);
    return true;
}

// Standing on a floor in open air with the target in plain sight, side-on and not too near (Go to a Sun Shaft).
[[nodiscard]] bool viewpointFor(const glm::vec3& target, glm::vec3& origin)
{
    float bestScore = -1e30f;
    for (int k = 0; k < 16; ++k)
    {
        const float     a = 2.f * PI * static_cast<float>(k) / 16.f;
        const glm::vec3 d{za::cos(a), za::sin(a), 0.f};
        const float     out = za::min(reach(target, d, 384.f), 384.f) - 24.f;
        for (float dist = 96.f; dist <= out; dist += 48.f)
        {
            const glm::vec3 at   = target + d * dist;
            const float     drop = reach(at, glm::vec3{0.f, 0.f, -1.f}, 512.f);
            const glm::vec3 org  = at + glm::vec3{0.f, 0.f, 24.f - drop};
            const glm::vec3 eye  = org + glm::vec3{0.f, 0.f, 22.f};
            const glm::vec3 look = target - eye;
            const float     len  = glm::length(look);
            vec3_t          ep{eye.x, eye.y, eye.z};
            const mleaf_t*  leaf  = Mod_PointInLeaf(ep, cl.worldmodel);
            const bool      dry   = leaf && leaf->contents == CONTENTS_EMPTY;
            const bool      floor = drop < 500.f;
            if (!dry || !floor || len < 64.f || reach(eye, look / len, len) < len - 8.f)
            {
                continue;
            }
            const float score = za::min(dist, 256.f) - za::fabs(look.z) * 0.5f;
            if (score > bestScore)
            {
                bestScore = score;
                origin    = org;
            }
        }
    }
    return bestScore > -1e29f;
}

void gotoTarget(const glm::vec3& target, const bool sideOn)
{
    glm::vec3 seen;
    if (sideOn && viewpointFor(target, seen))
    {
        const glm::vec3 look = target - (seen + glm::vec3{0.f, 0.f, 22.f});
        const char*     go   = va("setpos %.1f %.1f %.1f %.1f %.1f 0\n",
                                  static_cast<double>(seen.x),
                                  static_cast<double>(seen.y),
                                  static_cast<double>(seen.z),
                                  static_cast<double>(
                                      -za::atan2(look.z, za::sqrt(look.x * look.x + look.y * look.y)) * (180.f / PI)),
                                  static_cast<double>(za::atan2(look.y, look.x) * (180.f / PI)));
        Con_Printf("vr_amb_shafts_goto: %s", go); // (the spot, for a scene or a shot)
        Cbuf_InsertText(go);
        return;
    }
    // (none found: the floor under the target, then the way round it with the most room)
    const glm::vec3 below = target + glm::vec3{0.f, 0.f, -1.f} * reach(target, glm::vec3{0.f, 0.f, -1.f}, 1024.f);
    glm::vec3       best  = below;
    float           room  = -1.f;
    for (int k = 0; k < 8; ++k)
    {
        const float     a = 2.f * PI * static_cast<float>(k) / 8.f;
        const glm::vec3 d{za::cos(a), za::sin(a), 0.f};
        const glm::vec3 from = below + glm::vec3{0.f, 0.f, 30.f};
        const float     r    = za::min(reach(from, d, 320.f), 320.f);
        if (r > room)
        {
            room = r;
            best = from + d * za::max(0.f, r - 24.f);
        }
    }
    const glm::vec3 eye  = best + glm::vec3{0.f, 0.f, 22.f};
    const glm::vec3 look = target - eye;
    const float     yaw  = za::atan2(look.y, look.x) * (180.f / PI);
    const float     pit  = -za::atan2(look.z, za::sqrt(look.x * look.x + look.y * look.y)) * (180.f / PI);
    const char*     go   = va("setpos %.1f %.1f %.1f %.1f %.1f 0\n",
                              static_cast<double>(best.x),
                              static_cast<double>(best.y),
                              static_cast<double>(best.z),
                              static_cast<double>(pit),
                              static_cast<double>(yaw));
    Con_Printf("vr_amb_shafts_goto: %s", go); // (the spot, for a scene or a shot)
    Cbuf_InsertText(go);
}

void goto_f()
{
    const char* kind  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "sun";
    const int   index = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
    if (!cl.worldmodel || !gotoSource(kind, index))
    {
        Con_Printf("vr_amb_shafts_goto: no %s %d on this map (vr_amb_shafts_info lists them)\n", kind, index);
    }
}

void rebuild_f()
{
    state.builtModel = nullptr;
    ensureBuilt();
    Con_Printf("vr_amb_shafts_rebuild: %u vertices, hash %016llx\n",
               static_cast<unsigned>(state.stats.vertices),
               static_cast<unsigned long long>(state.stats.hash));
}

void probe_f()
{
    state.probeViews   = Cmd_Argc() > 1 ? za::max(1, atoi(Cmd_Argv(1))) : 2;
    state.pending      = 0;
    state.probeSamples = 0;
    state.probeDone    = false;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_amb_shafts_test [map]: the shafts placed, the same when made again; the sun volume baked, the same when baked
// again, its lit cubes holding its light, drawn (samples on the GPU) beside its strongest shaft, dust motes lit in it
// (only in its lit air: shaftsold); a torch's glow and its ash; your torch's beam full of motes; both Off: nothing drawn, nothing kept.

constexpr const char* TEST_NAME    = "vr_amb_shafts_test";
constexpr int         TEST_SETTLE  = 4;
constexpr int         TEST_GIVE_UP = 900;

enum TestStep : int
{
    TestIdle = 0,
    TestLoad,
    TestPlaced,
    TestSkyView,
    TestTorchView,
    TestBeamView,
    TestBeamSweep,
    TestStill,
    TestOff,
    TestDone,
};

void testCheck(const bool ok, const char* what)
{
    state.tally.check(ok, TEST_NAME, what);
}

void testEnd()
{
    Cvar_SetValueQuick(&vr_amb_shafts, state.savedShafts);
    Cvar_SetValueQuick(&vr_amb_motes, state.savedMotes);
    state.tally.verdict(TEST_NAME);
    state.testStep = TestIdle;
}

void test_f()
{
    q_strlcpy(state.testMap, Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m5", sizeof(state.testMap));
    state.tally.reset();
    state.savedShafts = vr_amb_shafts.value;
    state.savedMotes  = vr_amb_motes.value;
    Cvar_SetValueQuick(&vr_amb_shafts, 3.f);
    Cvar_SetValueQuick(&vr_amb_motes, 3.f);
    state.testStep   = TestLoad;
    state.testWait   = 0;
    state.testFrames = 0;
    Cbuf_AddText(va("map %s\n", Cmd_Quote(state.testMap)));
}

void testStartProbe()
{
    state.probeViews   = 2;
    state.pending      = 0;
    state.probeSamples = 0;
    state.probeDone    = false;
}

} // namespace

void testFrame()
{
    collectProbes();
    if (state.testStep == TestIdle)
    {
        return;
    }
    if (++state.testFrames > TEST_GIVE_UP)
    {
        testCheck(false, "timed out");
        testEnd();
        return;
    }
    if (cls.signon != SIGNONS || !cl.worldmodel)
    {
        state.testWait = 0;
        return;
    }
    if (++state.testWait < TEST_SETTLE)
    {
        return;
    }
    switch (state.testStep)
    {
        case TestLoad:
        {
            ensureBuilt();
            const Stats s = state.stats;
            Con_Printf(
                "%s: %s: the sun through %d sky openings, %d torch glows, %d spot cones kept, %d dropped (mid-air), %d lava pieces, %u vertices, "
                "built in %.2f ms, hash %016llx\n",
                TEST_NAME,
                state.testMap,
                s.sunOpenings,
                s.torches,
                s.spots,
                s.spotsDropped,
                s.lava,
                static_cast<unsigned>(s.vertices),
                s.buildMs,
                static_cast<unsigned long long>(s.hash));
            if (!ZA_STRCMP(state.testMap, "e1m5"))
            {
                testCheck(s.spots == 0 && s.spotsDropped == 5, "e1m5: its 5 mid-air spot lights keep no cone");
            }
            if (s.torches == 0)
            {
                Con_Printf("%s: %s has no torch: the torch checks skipped\n", TEST_NAME, state.testMap);
            }
            state.testHash          = s.hash;
            const za::U64 sunHash   = sunvol::stats().hash;
            const double  sunBakeMs = sunvol::stats().bakeMs;
            state.builtModel        = nullptr; // made again: the same
            ensureBuilt();
            testCheck(state.stats.hash == state.testHash, "the shafts differ when made again");
            testCheck(state.stats.buildMs < 250.0, "the build took over 250 ms");
            {
                // shafts3: the sun volume baked, lit, the same when made again, its strongest shaft lit.
                const sunvol::Stats& v = sunvol::stats();
                Con_Printf("%s: sun volume %dx%dx%d, %d lit cells, baked in %.1f ms, hash %016llx (again %016llx)\n",
                           TEST_NAME,
                           v.nu,
                           v.nv,
                           v.nw,
                           v.litCells,
                           sunBakeMs,
                           static_cast<unsigned long long>(sunHash),
                           static_cast<unsigned long long>(v.hash));
                testCheck(v.litCells > 0, "the sun volume has no light");
                Con_Printf("%s: the bake's working rows %.2f MB, %llu bytes kept after it\n",
                           TEST_NAME,
                           static_cast<double>(v.workMegabytes),
                           static_cast<unsigned long long>(sunvol::workKeptBytes()));
                testCheck(v.workMegabytes > 0.f && sunvol::workKeptBytes() == 0,
                          "the bake's working rows kept after it (gemrev2 perf 1)");
                testCheck(v.hash == sunHash, "the sun volume differs when baked again");
                testCheck(sunBakeMs < 200.0, "the sun volume's bake took over 200 ms");
                testCheck(v.hasBest && sunvol::sample(v.best) > 0.25f, "the sun volume's strongest shaft is not lit");
                // shaftsold: the motes' lit cubes, each holding a shaft's light (the old prisms' volumes are gone).
                int unlit = 0, missed = 0;
                for (const glm::ivec3& b : sunvol::moteBricks())
                {
                    float most = 0.f;
                    for (int c = 0; c < 64; ++c) // (a 4x4x4 lattice of the cube's points)
                    {
                        const glm::vec3 f{static_cast<float>(c & 3),
                                          static_cast<float>((c >> 2) & 3),
                                          static_cast<float>(c >> 4)};
                        most = za::max(most, sunvol::sample((glm::vec3{b} + (f + 0.5f) * 0.25f) * sunvol::MOTE_BRICK));
                    }
                    missed += most < sunvol::MOTE_LIGHT_MIN * 0.5f ? 1 : 0;
                    unlit += !sunvol::hasLitCell(b) ? 1 : 0;
                }
                Con_Printf("%s: %d lit cubes for the motes, %d missed by the 4x4x4 lattice, %d with no lit cell centre\n",
                           TEST_NAME,
                           v.moteBricks,
                           missed,
                           unlit);
                testCheck(v.moteBricks > 0, "the sun volume has no lit cube for the motes");
                testCheck(unlit == 0, "a mote cube holds no lit cell centre");
            }
            Con_Printf("%s: sun (%s) way (%.2f %.2f %.2f): through %d sky openings, %d facing away\n",
                       TEST_NAME,
                       state.stats.sunFrom,
                       static_cast<double>(state.stats.sun.x),
                       static_cast<double>(state.stats.sun.y),
                       static_cast<double>(state.stats.sun.z),
                       state.stats.sunOpenings,
                       state.stats.unlitWindows);
            testCheck(state.stats.sun.z <= -SUN_LEAST_DOWN + 0.001f, "the sun's way not downward enough");
            testCheck(gotoSource("sun", 0), "no sun shaft to go to");
            state.testStep = TestPlaced;
            state.testWait = 0;
            break;
        }
        case TestPlaced:
            testStartProbe();
            state.testStep = TestSkyView;
            state.testWait = 0;
            break;
        case TestSkyView:
            if (!state.probeDone)
            {
                return;
            }
            {
                int sunCubes = 0;
                for (const Volume& v : state.frameVolumes)
                {
                    sunCubes += v.kind == VolumeKind::Sun ? 1 : 0;
                }
                float     least = 1.f;
                const int lit   = motes::litSunMotes(volumes(), least);
                Con_Printf(
                    "%s: beside the sun shaft: volume drawn %d, %llu samples, %d volumes (%d sun cubes), %d motes (%d in "
                    "the sun, %d of them lit, the least light a lit one is in %.2f; %d draws), CPU %.3f ms\n",
                    TEST_NAME,
                    state.stats.volumeDrawn,
                    static_cast<unsigned long long>(state.probeSamples),
                    static_cast<int>(state.frameVolumes.size()),
                    sunCubes,
                    motes::lastDrawn(),
                    motes::lastSun(),
                    lit,
                    static_cast<double>(least),
                    motes::lastDraws(),
                    state.stats.cpuMs);
                testCheck(state.stats.volumeDrawn > 0, "the sun volume not drawn beside its shaft");
                testCheck(state.probeSamples > 0, "the shafts reached no pixel");
                testCheck(sunCubes > 0, "no lit sun cube beside the sun shaft");
                testCheck(motes::lastSun() > 0, "no dust motes drawn in the sun's light");
                testCheck(lit > 0, "no dust mote lit in the sun's light");
                testCheck(least >= sunvol::MOTE_LIGHT_MIN * 0.5f, "a lit dust mote outside the sun's lit air");
            }
            if (state.stats.torches > 0)
            {
                testCheck(gotoSource("torch", 0), "no torch to go to");
                state.testStep = TestTorchView;
            }
            else
            {
                Cbuf_InsertText("vr_flashlight 1\nvr_flashlight_toggle\n");
                state.ashAtTorch = state.ashMade;
                state.testStep   = TestBeamView;
            }
            state.testWait = 0;
            break;
        case TestTorchView:
            if (state.testWait < TEST_SETTLE + 2)
            {
                return;
            }
            Con_Printf("%s: beside torch 0: %d drawn, %d motes, %d ash\n",
                       TEST_NAME,
                       state.stats.drawnSources,
                       motes::lastDrawn(),
                       motes::lastAsh());
            testCheck(state.stats.drawnSources > 0, "no glow drawn beside a torch");
            testCheck(motes::lastAsh() > 0, "no ash near a torch");
            Cbuf_InsertText("vr_flashlight 1\nvr_flashlight_toggle\n");
            state.ashAtTorch = state.ashMade;
            state.testStep   = TestBeamView;
            state.testWait   = 0;
            break;
        case TestBeamView:
        {
            if (state.testWait < TEST_SETTLE + 4)
            {
                return;
            }
            glm::vec3  lens, dir;
            float      range = 0.f, cosOuter = 1.f;
            const bool lit = flashlight::beamNow(lens, dir, range, cosOuter);
            Con_Printf("%s: your torch lit %d (reach %.0f): %d volumes, %d motes\n",
                       TEST_NAME,
                       lit ? 1 : 0,
                       static_cast<double>(range),
                       static_cast<int>(state.frameVolumes.size()),
                       motes::lastDrawn());
            bool beamVolume = false;
            for (const Volume& v : state.frameVolumes)
            {
                beamVolume = beamVolume || v.seed == 0x5eedu;
            }
            testCheck(lit, "your torch did not light");
            testCheck(beamVolume, "no lit volume in your torch's beam");
            // ambfix3: your lit torch's light is renewed every frame: no explosion, so no ash (each frame's fresh
            // site was the fast-flickering dark specks in the beam); a blast's light, new and lasting, still makes it.
            Con_Printf("%s: ash sites made while your torch lit: %d\n", TEST_NAME, state.ashMade - state.ashAtTorch);
            testCheck(state.ashMade == state.ashAtTorch, "your lit torch makes ash (explosion sites) every frame");
            if (dlight_t* blast = CL_AllocDlight(0))
            {
                blast->origin[0] = lens.x + dir.x * 96.f;
                blast->origin[1] = lens.y + dir.y * 96.f;
                blast->origin[2] = lens.z + dir.z * 96.f;
                blast->radius    = 350.f; // (Quake's TE_EXPLOSION light: 350, 0.5 s, decaying 300 a second)
                blast->die       = static_cast<float>(cl.time) + 0.5f;
                blast->decay     = 300.f;
            }
            state.ashAtBlast = state.ashMade;
            // gemrev 6: the beam at its longest aimed diagonally (35 degrees up, 45 across) still gets its motes
            {
                const float     tanA = za::sqrt(za::max(0.f, 1.f - cosOuter * cosOuter)) / za::max(0.1f, cosOuter);
                const glm::vec3 diag = glm::normalize(glm::vec3{0.5792f, 0.5792f, 0.5736f});
                Volume cone{lens, 420.f, diag, 420.f * tanA, glm::vec3{1.f}, VolumeKind::Cone, 0.f, 0.f, 0x5eedu, 1.f, true};
                const int tiles = motes::movingTiles(cone);
                Con_Printf("%s: your torch's beam aimed diagonally: %d world tiles\n", TEST_NAME, tiles);
                testCheck(lit && tiles > 0, "your torch's beam aimed diagonally covers too many tiles: no motes");
            }
            // ambshafts2: turn round with the torch lit: its motes stay put in the world (the old way raced them).
            state.sweepBeam = state.sweepBeamOld = state.sweepStill = 0.f;
            state.sweepLit = state.sweepOldLit = state.sweepStillLit = 0;
            Cbuf_InsertText(va("vr_mock_turn_to %.0f\n", static_cast<double>(cl.viewangles[YAW] + 90.f)));
            state.testStep = TestBeamSweep;
            state.testWait = 0;
            break;
        }
        case TestBeamSweep:
        case TestStill:
        {
            float speeds[6];
            int   lit[3];
            motes::lastSpeeds(speeds, lit);
            if (state.testStep == TestBeamSweep)
            {
                state.sweepBeam    = za::max(state.sweepBeam, speeds[0]);
                state.sweepBeamOld = za::max(state.sweepBeamOld, speeds[2]);
                state.sweepLit += lit[0];
                state.sweepOldLit += lit[1];
            }
            else
            {
                state.sweepStill = za::max(state.sweepStill, speeds[4]);
                state.sweepStillLit += lit[2];
            }
            if (state.testWait < TEST_SETTLE + 48) // (the turn: about 2/3 s at 72 frames a second)
            {
                return;
            }
            if (state.testStep == TestBeamSweep)
            {
                Con_Printf(
                    "%s: turning with your torch lit: its lit motes move %.1f u/s at most (mean a frame; %d seen), the "
                    "old way %.1f u/s (%d seen)\n",
                    TEST_NAME,
                    static_cast<double>(state.sweepBeam),
                    state.sweepLit,
                    static_cast<double>(state.sweepBeamOld),
                    state.sweepOldLit);
                testCheck(state.sweepLit > 0, "no lit motes in your torch's beam while turning");
                testCheck(state.sweepBeam < 12.f, "your torch's motes race (over 12 u/s) while you turn");
                Con_Printf("%s: ash sites made by a blast's light: %d\n", TEST_NAME, state.ashMade - state.ashAtBlast);
                testCheck(state.ashMade - state.ashAtBlast == 1, "a blast's light makes one ash site");
                Cbuf_InsertText("vr_flashlight_toggle\n");
                state.testStep = TestStill;
            }
            else
            {
                Con_Printf("%s: torch off: the still lights' motes move %.1f u/s at most (mean a frame; %d seen)\n",
                           TEST_NAME,
                           static_cast<double>(state.sweepStill),
                           state.sweepStillLit);
                testCheck(state.sweepStillLit > 0, "no lit motes in a still light");
                testCheck(state.sweepStill < 12.f, "the still lights' motes race (over 12 u/s)");
                Cvar_SetValueQuick(&vr_amb_shafts, 0.f);
                Cvar_SetValueQuick(&vr_amb_motes, 0.f);
                state.testStep = TestOff;
            }
            state.testWait = 0;
            break;
        }
        case TestOff:
            if (state.testWait < TEST_SETTLE + 2)
            {
                return;
            }
            testCheck(state.stats.drawCalls == 0 && state.stats.drawnSources == 0, "Off still draws");
            testCheck(!state.vbo.id && state.sources.empty(), "Off keeps its buffer");
            testCheck(!sunvol::ready(), "Off keeps its sun volume");
            testCheck(state.frameVolumes.empty() && motes::lastDrawn() == 0, "Off still lights motes");
            testCheck(state.stats.cpuMs < 0.01, "Off still costs CPU time");
            testEnd();
            break;
        default:
            testEnd();
            break;
    }
}

void init()
{
    Cmd_AddCommand("vr_amb_shafts_info", info_f);
    Cmd_AddCommand("vr_amb_shafts_goto", goto_f);
    Cmd_AddCommand("vr_amb_shafts_rebuild", rebuild_f);
    Cmd_AddCommand("vr_amb_shafts_probe", probe_f);
    Cmd_AddCommand("vr_amb_shafts_test", test_f);
    motes::init();
}

void prepare()
{
    if (anyOn() && cl.worldmodel)
    {
        ensureBuilt();
    }
}

void shutdown()
{
    releaseGpu();
    sunvol::release();
    motes::shutdown();
}

extern "C" bool VR_Shafts_Gather(r_view_t* view)
{
    state.active = anyOn() && cl.worldmodel;
    state.volume = false;
    if (!state.active)
    {
        if (state.builtModel || state.vbo.id)
        {
            // Off: nothing kept.
            releaseGpu();
            sunvol::release();
            state.sources.clear();
            state.vertices.clear();
            state.builtModel = nullptr;
        }
        state.frameVolumes.clear();
        state.stats.drawCalls    = 0;
        state.stats.drawnSources = 0;
        state.stats.drawnGlows   = 0;
        state.stats.cpuMs        = 0.0;
        motes::idle();
        return false;
    }
    ensureBuilt();
    frameUpdate();
    if (!state.sunCubes.empty())
    {
        sunvol::prepareTexture(*view);
    }
    if (level() > 0)
    {
        gatherShafts(*view);
    }
    else
    {
        state.stats.drawCalls    = 0;
        state.stats.drawnSources = 0;
    }
    return true;
}

extern "C" bool VR_SunVolume_Gather(r_view_t* view)
{
    // A gate's still keeps the local glows but not the sun volume in front of them.
    if (!state.active || view->kind == R_VIEW_PORTAL || view->kind == R_VIEW_STILL || !level() || !skyOn() ||
        skyStrength() <= 0.f)
    {
        return false;
    }
    const float k = za::max(0.f, vr_amb_shafts_bright.value) * skyStrength() * SUNVOL_SCALE;
    state.volume  = sunvol::gather(*view,
                                   SUN_MOTE_COLOR * k,
                                   distanceLimit(),
                                   vr_amb_shafts_noise.value,
                                   vr_amb_shafts_scroll.value,
                                   static_cast<float>(cl.time));
    return state.volume;
}

extern "C" void VR_SunVolume_Draw(qvk_cmd* cmd, const r_view_t* view)
{
    startProbe(cmd);
    sunvol::draw(cmd, *view);
    ++state.stats.volumeDrawn;
}

void drawTranslucent()
{
    if (!state.active)
    {
        return;
    }
    if (level() > 0)
    {
        drawShafts();
    }
    motes::draw(volumes());
}

za::Span<const Volume> volumes()
{
    return {state.frameVolumes.data(), state.frameVolumes.size()};
}

const char* statsLine(const int line)
{
    const Stats& s = state.stats;
    char*        o = state.line[za::clamp(line, 0, 2)];
    if (line == 0)
    {
        q_snprintf(o,
                   160,
                   "Placed: sun through %d openings (%d lit cubes), %d torches, %d spots, %d lava, %d lamps",
                   s.sunOpenings,
                   sunvol::stats().moteBricks,
                   s.torches,
                   s.spots,
                   s.lava,
                   s.lamps);
    }
    else if (line == 1)
    {
        q_snprintf(o,
                   160,
                   "Drawn: %d sources, %d glows, %d calls; %d lit volumes",
                   s.drawnSources,
                   s.drawnGlows,
                   s.drawCalls,
                   static_cast<int>(state.frameVolumes.size()));
    }
    else
    {
        q_snprintf(o,
                   160,
                   "%.2f MB, built %.1f ms, CPU %.3f ms a frame",
                   static_cast<double>(s.vertices * sizeof(Vertex)) / 1048576.0,
                   s.buildMs,
                   s.cpuMs);
    }
    return o;
}

} // namespace qvr::ambshafts
