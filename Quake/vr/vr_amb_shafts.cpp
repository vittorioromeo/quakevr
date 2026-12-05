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
#include "host.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "vr_api_render.h"
#include "vr_engine_render.hpp"
#include "vr_flashlight.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_water.hpp"

namespace qvr::ambshafts
{
namespace
{

constexpr float PI = 3.14159265f;

// The levels (vr_amb_shafts 1..3): how far off shafts are drawn (times vr_amb_shafts_distance).
constexpr float LEVEL_DISTANCE[4] = {0.f, 1024.f, 1536.f, 2048.f};
constexpr int   MAX_VOLUMES       = 64; // lit volumes handed to the motes a frame, nearest first
constexpr int   MAX_DLIGHT_GLOWS  = 24; // dynamic lights' glows a frame (High)
constexpr int   MAX_ASH_SITES     = 8;  // explosions' ash hanging at once
constexpr float ASH_SITE_RADIUS   = 120.f;
constexpr float EXPLOSION_RADIUS  = 250.f; // a dynamic light this large, new: an explosion (its ash)
constexpr int   CONE_SIDES        = 16;
constexpr float SKY_INSET         = 2.f;  // units a sky shaft's corners are traced from inside its opening
constexpr float SKY_MIN_AREA      = 96.f; // square units: a smaller sky face group (a sliver) has no shaft
constexpr float SKY_MIN_WIDTH     = 12.f; // units across its narrower way: a narrower opening has no shaft
constexpr float SKY_FULL_WIDTH    = 56.f; // and from this width on its full strength
constexpr float SKY_MIN_LENGTH    = 32.f; // units: a shaft that stops sooner is none
// ambshafts2: the map's one sun. An opening facing it less squarely than SUN_MIN_FACING (dot of the sun's way and the
// opening's normal into the room: a window the sun barely grazes or that faces away) has no shaft; full strength from
// SUN_FULL_FACING. The sun's way is kept at least SUN_LEAST_DOWN downward (a map's low sun would cross whole rooms).
constexpr float SUN_MIN_FACING    = 0.12f;
constexpr float SUN_FULL_FACING   = 0.4f;
constexpr float SUN_LEAST_DOWN    = 0.35f;
constexpr float SPOT_MAX_LENGTH   = 512.f;
constexpr float LAVA_LAYERS[3][2] = {{6.f, 1.f}, {18.f, 0.6f}, {34.f, 0.3f}}; // height over the lava, weight
constexpr float LAVA_CELL         = 256.f; // lava faces are cut into pieces no larger than this for the cull

// The program's vertex: 4 vec4s (64 bytes). Shaft sides and lava sheets: pos.xyz the world, pos.w along the shaft (0 at
// its opening, 1 at its end); normal.xyz the face's normal, normal.w the kind; color.rgb the light (its strength in
// it), color.w along the perimeter (the noise's); extra: x light style (-1 none), y softness share, z a glow's radius,
// w a shaft's end fade start (a glow's flicker seed). Glows: pos.xyz the middle, pos.w and color.w the corner.
struct Vertex
{
    glm::vec4 pos;
    glm::vec4 normal;
    glm::vec4 color;
    glm::vec4 extra;
};
static_assert(sizeof(Vertex) == 64);

constexpr int SHAPE_N = 10;            // the tunables a build depends on (shape())
constexpr float SUNVOL_SCALE = 0.008f; // the sun volume's light a unit of lit air crossed, per Sky: Strength (calibrated on shots)
constexpr float KIND_SIDE  = 0.f;
constexpr float KIND_SHEET = 1.f;
constexpr float KIND_GLOW  = 2.f;

enum class SourceKind : za::U8
{
    Sky,
    Torch,
    Spot,
    Lava,
    Lamp,
};

struct Source
{
    SourceKind kind{SourceKind::Sky};
    glm::vec3  mins{0.f}, maxs{0.f};
    za::U32    first{0}, count{0}; // its vertices in the buffer
    Volume     volume;             // what lights the motes
    int        style{-1};          // its light style (-1 none)
};

// A run of the static buffer drawn (the sources in view next to each other in it).
struct Range
{
    GLint   first;
    GLsizei count;
};

struct AshSite
{
    glm::vec3 pos{0.f};
    double    born{-1.0};
};

struct Stats
{
    int         sky{0}, torches{0}, spots{0}, lava{0}, lamps{0};
    za::SizeT   vertices{0};
    double      buildMs{0.0};
    glm::vec3   sun{0.f, 0.f, -1.f}; // the sky shafts' one way
    const char* sunFrom{"default"};  // where from: "worldspawn", "a _sun light", "default" (Sky: Sun Yaw, Slant)
    int         unlitWindows{0};     // sky openings the sun does not shine through (no shaft)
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
    GLuint             vbo{0};
    bool               uploaded{false};
    za::Vector<Volume> frameVolumes;
    za::Vector<float>  volumeDist;
    za::Vector<Vertex> glows; // the dynamic lights' this frame
    za::Vector<Vertex> glowUpload;
    za::Vector<Range>  ranges;
    float              uploadedStrength[5]{}; // the kinds' strengths baked into the buffer
    int                frame{-1};
    AshSite            ash[MAX_ASH_SITES];
    float              dlightDie[MAX_DLIGHTS]{};
    int                ashMade{0}; // ash sites made since the map (ambfix3: the test's count)
    GLuint             query{0};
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

[[nodiscard]] int level()
{
    return za::clamp(static_cast<int>(vr_amb_shafts.value), 0, 3);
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
    out[0] = vr_amb_shafts_length.value;
    out[1] = vr_amb_shafts_slant.value;
    out[2] = vr_amb_shafts_yaw.value;
    out[3] = vr_amb_shafts_max_area.value;
    out[4] = vr_amb_shafts_tint.value;
    out[5] = vr_amb_shafts_sun_auto.value;
    out[6] = vr_amb_shafts_sun_size.value; // (the sun volume's: shafts3)
    out[7] = vr_amb_shafts_vol_cell.value;
    out[8] = vr_amb_shafts_open_radius.value;
    out[9] = vr_amb_shafts_open_fade.value;
}

void releaseGpu()
{
    if (state.vbo)
    {
        GL_DeleteBuffer(state.vbo);
        state.vbo = 0;
    }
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

// The floor light where a shaft lands (lightmap units, 0..~255 a channel).
[[nodiscard]] glm::vec3 floorLight(const glm::vec3& p)
{
    vec3_t       at{p.x, p.y, p.z};
    lightcache_t cache{};
    R_LightPoint(at, 0.f, &cache);
    return glm::vec3{lightcolor[0], lightcolor[1], lightcolor[2]};
}

void addSide(const glm::vec3& a,
             const glm::vec3& b,
             const glm::vec3& a2,
             const glm::vec3& b2,
             const glm::vec3& n,
             const glm::vec3& color,
             const float      u0,
             const float      u1,
             const float      endFade,
             const int        style)
{
    const float st = static_cast<float>(style);
    const auto  v  = [&](const glm::vec3& p, const float t, const float u)
    { return Vertex{glm::vec4{p, t}, glm::vec4{n, KIND_SIDE}, glm::vec4{color, u}, glm::vec4{st, 1.f, 0.f, endFade}}; };
    state.vertices.pushBackMultiple(v(a, 0.f, u0), v(b, 0.f, u1), v(b2, 1.f, u1), v(a, 0.f, u0), v(b2, 1.f, u1), v(a2, 1.f, u0));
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
// Sky openings.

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

void buildSky(const qmodel_t* m, glm::vec3 sun)
{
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

    const float most = za::clamp(vr_amb_shafts_length.value, 16.f, 4096.f);
    const float tint = za::clamp(vr_amb_shafts_tint.value, 0.f, 1.f);
    const float maxA = za::max(0.f, vr_amb_shafts_max_area.value);

    za::Vector<glm::vec3> poly;
    za::Vector<int>       edgeCount(static_cast<za::SizeT>(m->numedges), 0);
    za::Vector<int>       members;

    // The openings: their faces (members), area, middle, normal into the room, narrower width.
    struct Opening
    {
        int       root{0};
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
        o.root  = static_cast<int>(root);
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
        const int root = o.root;
        members.clear();
        for (za::SizeT j = o.first; j < o.first + o.count; ++j)
        {
            members.pushBack(openingFaces[j]);
        }
        const float     area   = o.area;
        const glm::vec3 centre = o.centre;
        const glm::vec3 n      = o.n;
        // Every sky shaft of the map goes the sun's one way, so none crosses another (ambshafts2: a window's went
        // along its own normal, down and into the room, so a sky recess's walls and a dome's faces sent shafts every
        // way). An opening lets the sun in by how squarely it faces it; one it barely grazes or faces away has none.
        // A slit's strength fades out under SKY_FULL_WIDTH across its narrower way (none under SKY_MIN_WIDTH).
        const glm::vec3 dir      = sun;
        const float     strength = shaftStrength(o, sun);
        if (strength <= 0.f)
        {
            state.stats.unlitWindows++;
            Con_DPrintf(
                "vr_amb_shafts: the sky opening at (%.0f %.0f %.0f), %.0f square units, facing (%.2f %.2f %.2f): "
                "the sun does not shine through it\n",
                static_cast<double>(centre.x),
                static_cast<double>(centre.y),
                static_cast<double>(centre.z),
                static_cast<double>(area),
                static_cast<double>(n.x),
                static_cast<double>(n.y),
                static_cast<double>(n.z));
            continue;
        }
        const float length = reach(centre + n, dir, most);
        if (length < SKY_MIN_LENGTH)
        {
            continue;
        }
        // Its colour: a dusty daylight, toward the floor light it lands on, as strong as that is.
        const glm::vec3 lit  = floorLight(centre + n + dir * za::max(0.f, length - 8.f));
        const float     peak = za::max(lit.x, za::max(lit.y, lit.z));
        const glm::vec3 hue  = peak > 1.f ? lit / peak : glm::vec3{1.f};
        // (a narrower range than 0.3..1.5: id's maps light the floor under a hole with lamps, not the sky, so the floor
        // light varies far more than the sky's would; ambshafts2)
        const float     power = za::clamp(peak / 160.f, 0.6f, 1.25f);
        const glm::vec3 base{1.f, 0.95f, 0.86f};
        const glm::vec3 color = glm::mix(base, hue, tint * 0.7f) * (glm::mix(1.f, power, tint) * strength);

        // The opening's outline: the edges only one of its faces has.
        for (const int i : members)
        {
            const msurface_t* s = faces[static_cast<za::SizeT>(i)].surf;
            for (int k = 0; k < s->numedges; ++k)
            {
                edgeCount[static_cast<za::SizeT>(za::abs(m->surfedges[s->firstedge + k]))]++;
            }
        }
        Source src;
        src.kind  = SourceKind::Sky;
        src.first = static_cast<za::U32>(state.vertices.size());
        float u   = 0.f;
        for (const int i : members)
        {
            const msurface_t* s = faces[static_cast<za::SizeT>(i)].surf;
            for (int k = 0; k < s->numedges; ++k)
            {
                const int se = m->surfedges[s->firstedge + k];
                if (edgeCount[static_cast<za::SizeT>(za::abs(se))] != 1)
                {
                    continue;
                }
                const medge_t&  e  = m->edges[za::abs(se)];
                const glm::vec3 a  = vec(m->vertexes[se >= 0 ? e.v[0] : e.v[1]].position);
                const glm::vec3 b  = vec(m->vertexes[se >= 0 ? e.v[1] : e.v[0]].position);
                const auto      in = [&](const glm::vec3& p)
                {
                    const glm::vec3 toC = centre - p;
                    const float     d   = glm::length(toC);
                    return p + (d > SKY_INSET ? toC * (SKY_INSET / d) : toC * 0.5f) + n;
                };
                const glm::vec3 ai = in(a), bi = in(b);
                // (a corner in a wall's corner starts in solid: the opening's own length there)
                const float     la0 = reach(ai, dir, most), lb0 = reach(bi, dir, most);
                const float     la = la0 < 8.f ? length : la0, lb = lb0 < 8.f ? length : lb0;
                const glm::vec3 side = glm::cross(b - a, dir);
                const float     sl   = glm::length(side);
                if (sl < 0.001f)
                {
                    continue;
                }
                const float du = glm::length(b - a) / 64.f;
                addSide(ai, bi, ai + dir * la, bi + dir * lb, side / sl, color, u, u + du, 0.55f, -1);
                u += du;
            }
        }
        for (const int i : members)
        {
            const msurface_t* s = faces[static_cast<za::SizeT>(i)].surf;
            for (int k = 0; k < s->numedges; ++k)
            {
                edgeCount[static_cast<za::SizeT>(za::abs(m->surfedges[s->firstedge + k]))] = 0;
            }
        }
        if (state.vertices.size() == src.first)
        {
            continue;
        }
        src.volume = Volume{centre + n * 2.f,
                            length,
                            dir,
                            za::min(160.f, za::sqrt(area / PI) * 0.9f),
                            color,
                            VolumeKind::Shaft,
                            0.f,
                            0.f,
                            static_cast<za::U32>(root) * 2654435761u,
                            1.f};
        finishSource(src);
        state.stats.sky++;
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

void buildSpot(const Ent& e, const glm::vec3& dir)
{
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
// Lava: sheets of glow over it, in pieces no larger than LAVA_CELL for the cull.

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
    buildSky(m, sunDirection(ents, state.stats.sunFrom));
    sunvol::bake(m, state.stats.sun); // (the sky's shafts as lit air: shafts3; the prisms above stay for the motes and A/B)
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
        case SourceKind::Sky:
            return vr_amb_shafts_sky.value != 0.f;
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
        case SourceKind::Sky:
            return vr_amb_shafts_sky_bright.value;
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

[[nodiscard]] float boxDistance(const glm::vec3& p, const glm::vec3& mins, const glm::vec3& maxs)
{
    return glm::length(glm::clamp(p, mins, maxs) - p);
}

void addVolume(const Volume& v, const glm::vec3& eye, const float most)
{
    const glm::vec3 mid = v.base + v.axis * (v.length * 0.5f);
    const float     d   = za::max(0.f, glm::length(mid - eye) - 0.5f * v.length - v.radius);
    if (d > most || v.length <= 0.f || v.radius <= 0.f)
    {
        return;
    }
    // Nearest first (insertion; at most MAX_VOLUMES kept).
    za::SizeT at = state.frameVolumes.size();
    while (at > 0 && state.volumeDist[at - 1] > d)
    {
        --at;
    }
    if (at >= static_cast<za::SizeT>(MAX_VOLUMES))
    {
        return;
    }
    if (state.frameVolumes.size() < static_cast<za::SizeT>(MAX_VOLUMES))
    {
        state.frameVolumes.pushBack(v);
        state.volumeDist.pushBack(d);
    }
    for (za::SizeT i = state.frameVolumes.size() - 1; i > at; --i)
    {
        state.frameVolumes[i] = state.frameVolumes[i - 1];
        state.volumeDist[i]   = state.volumeDist[i - 1];
    }
    state.frameVolumes[at] = v;
    state.volumeDist[at]   = d;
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
    state.stats.cpuMsFrame += (Sys_DoubleTime() - t0) * 1000.0;
}

// (gl_shaders.c's: its multiview twin made and checked with the others)
[[nodiscard]] bool ensureProgram()
{
    return glprogs.amb_shafts != 0;
}

void bindVertices(const GLuint buf, const GLbyte* ofs)
{
    GL_BindBuffer(GL_ARRAY_BUFFER, buf);
    for (GLuint a = 0; a < 4; ++a)
    {
        GL_VertexAttribPointerFunc(a, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), ofs + a * sizeof(glm::vec4));
    }
}

void drawShafts()
{
    const int lvl = level();
    if (lvl == 0 || !ensureProgram())
    {
        return;
    }
    const double    t0  = Sys_DoubleTime();
    const glm::vec3 eye = vec(r_framedata.eyepos);
    const float     far = LEVEL_DISTANCE[lvl] * za::clamp(vr_amb_shafts_distance.value, 0.1f, 8.f);

    // The static shafts near and in view: their ranges (one draw for each run of them in the buffer).
    za::Vector<Range>& ranges = state.ranges;
    ranges.clear();
    int        drawn     = 0;
    const bool skyVolume = vr_amb_shafts_sky_volume.value != 0.f;
    const bool volume = skyVolume && sunvol::ready() && sourceOn(SourceKind::Sky, lvl) && kindStrength(SourceKind::Sky) > 0.f;
    for (const Source& s : state.sources)
    {
        if (s.count == 0 || (skyVolume && s.kind == SourceKind::Sky) || !sourceOn(s.kind, lvl) ||
            kindStrength(s.kind) <= 0.f || boxDistance(eye, s.mins, s.maxs) > far)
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
        if (!ranges.empty() && ranges.back().first + ranges.back().count == static_cast<GLint>(s.first))
        {
            ranges.back().count += static_cast<GLsizei>(s.count);
        }
        else
        {
            ranges.pushBack(Range{static_cast<GLint>(s.first), static_cast<GLsizei>(s.count)});
        }
    }
    state.stats.drawnSources = drawn;
    state.stats.drawnGlows   = static_cast<int>(state.glows.size() / 6);
    if (ranges.empty() && state.glows.empty() && !volume)
    {
        state.stats.cpuMsFrame += (Sys_DoubleTime() - t0) * 1000.0;
        return;
    }
    const float strength[5] = {kindStrength(SourceKind::Sky),
                               kindStrength(SourceKind::Torch),
                               kindStrength(SourceKind::Spot),
                               kindStrength(SourceKind::Lava),
                               kindStrength(SourceKind::Lamp)};
    for (int i = 0; i < 5; ++i)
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
        if (!state.vbo)
        {
            GL_GenBuffersFunc(1, &state.vbo);
        }
        GL_BindBuffer(GL_ARRAY_BUFFER, state.vbo);
        GL_BufferDataFunc(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(scaled.size() * sizeof(Vertex)), scaled.data(), GL_STATIC_DRAW);
        GL_ObjectLabelFunc(GL_BUFFER, state.vbo, -1, "vr ambient light shafts");
        state.uploaded = true;
    }

    QVR_GPU_PROFILE("amb shafts");
    const bool  probe     = state.probeViews > 0;
    GLuint      distances = 0;
    const float soft      = za::max(0.f, vr_amb_shafts_soft.value);
    if (soft > 0.f || volume)
    {
        distances = water::opaqueSceneDistances();
    }
    if (probe)
    {
        if (!state.query)
        {
            GL_GenQueriesFunc(1, &state.query);
        }
#ifdef __ANDROID__
        GL_BeginQueryFunc(GL_ANY_SAMPLES_PASSED, state.query);
#else
        GL_BeginQueryFunc(GL_SAMPLES_PASSED, state.query);
#endif
    }
    int calls = 0;
    if (volume)
    {
        // The sun's light: warm white, the sky's strength (Sky: Strength 0.12 about as bright as the prisms were).
        const float k = za::max(0.f, vr_amb_shafts_bright.value) * za::max(0.f, kindStrength(SourceKind::Sky)) * SUNVOL_SCALE;
        if (sunvol::draw(glm::vec3{1.f, 0.93f, 0.8f} * k, far, distances))
        {
            ++calls;
            ++state.stats.volumeDrawn;
        }
    }
    GL_UseProgram(glprogs.amb_shafts);
    if (distances)
    {
        GL_BindNative(GL_TEXTURE8, GL_TEXTURE_2D, distances);
    }
    float styles[64];
    for (int i = 0; i < 64; ++i)
    {
        styles[i] = styleLevel(i);
    }
    GL_Uniform4fFunc(1, eye.x, eye.y, eye.z, static_cast<float>(cl.time));
    GL_Uniform4fFunc(2,
                     za::max(0.f, vr_amb_shafts_bright.value),
                     distances ? 1.f : 0.f,
                     far,
                     za::clamp(vr_amb_shafts_noise.value, 0.f, 1.f));
    GL_Uniform4fFunc(3, vr_amb_shafts_scroll.value, za::clamp(vr_amb_shafts_dither.value, 0.f, 2.f), 40.f, soft);
    GL_Uniform4fFunc(4, za::max(0.05f, vr_amb_shafts_halo.value), 0.6f, 0.f, 0.f);
    GL_Uniform4fvFunc(8, 16, styles);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(4));
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    if (!ranges.empty())
    {
        bindVertices(state.vbo, nullptr);
        for (const Range& r : ranges)
        {
            glDrawArrays(GL_TRIANGLES, r.first, r.count);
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
        GLuint  buf = 0;
        GLbyte* ofs = nullptr;
        GL_Upload(GL_ARRAY_BUFFER, up.data(), up.size() * sizeof(Vertex), &buf, &ofs);
        bindVertices(buf, ofs);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(up.size()));
        ++calls;
    }
    if (probe)
    {
#ifdef __ANDROID__
        GL_EndQueryFunc(GL_ANY_SAMPLES_PASSED);
#else
        GL_EndQueryFunc(GL_SAMPLES_PASSED);
#endif
        GLuint r = 0;
        GL_GetQueryObjectuivFunc(state.query, GL_QUERY_RESULT, &r);
        state.probeSamples += r;
        if (--state.probeViews == 0)
        {
            state.probeDone = true;
        }
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // (what GLS_BLEND_ALPHA expects)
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
        case SourceKind::Sky:
            return "sky";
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
        "vr_amb_shafts_info: level %d: %d sky shafts, %d torch glows, %d spot cones, %d lava pieces, %d lamps; "
        "%u vertices (%.2f MB), built in %.2f ms; hash %016llx\n",
        level(),
        s.sky,
        s.torches,
        s.spots,
        s.lava,
        s.lamps,
        static_cast<unsigned>(s.vertices),
        static_cast<double>(s.vertices * sizeof(Vertex)) / (1024.0 * 1024.0),
        s.buildMs,
        static_cast<unsigned long long>(s.hash));
    Con_Printf("  sun (%s): way (%.2f %.2f %.2f); %d sky openings facing away from it (no shaft)\n",
               s.sunFrom,
               static_cast<double>(s.sun.x),
               static_cast<double>(s.sun.y),
               static_cast<double>(s.sun.z),
               s.unlitWindows);
    const sunvol::Stats& v = sunvol::stats();
    Con_Printf(
        "  sun volume: %dx%dx%d cells of %.0f/%.0f u, %.2f MB, %d lit (%d sky, %d air; %d sky leaves), baked in %.1f ms, hash %016llx; strongest shaft (%.0f %.0f "
        "%.0f), %.0f u of light\n",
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
        static_cast<unsigned long long>(v.hash),
        static_cast<double>(v.best.x),
        static_cast<double>(v.best.y),
        static_cast<double>(v.best.z),
        static_cast<double>(v.bestLength));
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
    if (!ZA_STRCMP(kind, "sun"))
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
    const char* kind  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "sky";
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
    state.probeSamples = 0;
    state.probeDone    = false;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_amb_shafts_test [map]: the shafts placed, the same when made again, drawn (samples on the GPU) beside a sky shaft,
// dust motes lit in it; a torch's glow and its ash; your torch's beam full of motes; both Off: nothing drawn, nothing kept.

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
    Cbuf_AddText(va("map %s\n", state.testMap));
}

void testStartProbe()
{
    state.probeViews   = 2;
    state.probeSamples = 0;
    state.probeDone    = false;
}

} // namespace

void testFrame()
{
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
                "%s: %s: %d sky shafts, %d torch glows, %d spot cones, %d lava pieces, %u vertices, built in %.2f ms, "
                "hash %016llx\n",
                TEST_NAME,
                state.testMap,
                s.sky,
                s.torches,
                s.spots,
                s.lava,
                static_cast<unsigned>(s.vertices),
                s.buildMs,
                static_cast<unsigned long long>(s.hash));
            testCheck(s.sky > 0, "no sky shaft placed");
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
                testCheck(v.hash == sunHash, "the sun volume differs when baked again");
                testCheck(sunBakeMs < 200.0, "the sun volume's bake took over 200 ms");
                testCheck(v.hasBest && sunvol::sample(v.best) > 0.25f, "the sun volume's strongest shaft is not lit");
            }
            {
                // ambshafts2: every sky shaft goes the map's one sun way (none crosses another).
                int   sky = 0, off = 0;
                float least = 1.f;
                for (const Source& src : state.sources)
                {
                    if (src.kind == SourceKind::Sky)
                    {
                        const float d = glm::dot(src.volume.axis, state.stats.sun);
                        least         = za::min(least, d);
                        off += d < 0.9999f ? 1 : 0;
                        ++sky;
                    }
                }
                Con_Printf(
                    "%s: sun (%s) way (%.2f %.2f %.2f): %d sky shafts, %d not along it (least cos %.5f), %d openings "
                    "facing away\n",
                    TEST_NAME,
                    state.stats.sunFrom,
                    static_cast<double>(state.stats.sun.x),
                    static_cast<double>(state.stats.sun.y),
                    static_cast<double>(state.stats.sun.z),
                    sky,
                    off,
                    static_cast<double>(least),
                    state.stats.unlitWindows);
                testCheck(off == 0, "a sky shaft not along the map's sun");
                testCheck(state.stats.sun.z <= -SUN_LEAST_DOWN + 0.001f, "the sun's way not downward enough");
            }
            testCheck(gotoSource("sky", 0), "no sky shaft to go to");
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
            Con_Printf("%s: beside sky shaft 0: %d drawn, %llu samples, %d volumes, %d motes (%d draws), CPU %.3f ms\n",
                       TEST_NAME,
                       state.stats.drawnSources,
                       static_cast<unsigned long long>(state.probeSamples),
                       static_cast<int>(state.frameVolumes.size()),
                       motes::lastDrawn(),
                       motes::lastDraws(),
                       state.stats.cpuMs);
            testCheck(state.stats.drawnSources > 0 || state.stats.volumeDrawn > 0, "no shaft drawn beside a sky shaft");
            testCheck(state.probeSamples > 0, "the shafts reached no pixel");
            testCheck(!state.frameVolumes.empty(), "no lit volume beside a sky shaft");
            testCheck(motes::lastDrawn() > 0, "no dust motes in the sky shaft");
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
            testCheck(state.vbo == 0 && state.sources.empty(), "Off keeps its buffer");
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
    if (state.query)
    {
        GL_DeleteQueriesFunc(1, &state.query);
        state.query = 0;
    }
    motes::shutdown();
}

void drawTranslucent()
{
    if (!anyOn() || !cl.worldmodel)
    {
        if (state.builtModel || state.vbo)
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
        return;
    }
    ensureBuilt();
    frameUpdate();
    if (level() > 0)
    {
        drawShafts();
    }
    else
    {
        state.stats.drawCalls    = 0;
        state.stats.drawnSources = 0;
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
        q_snprintf(o, 160, "Placed: %d sky, %d torches, %d spots, %d lava, %d lamps", s.sky, s.torches, s.spots, s.lava, s.lamps);
    }
    else if (line == 1)
    {
        q_snprintf(o,
                   160,
                   "Drawn: %d shafts, %d glows, %d calls; %d lit volumes",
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
