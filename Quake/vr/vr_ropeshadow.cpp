// vr_ropeshadow.cpp -- see vr_ropeshadow.hpp.

#include "vr_ropeshadow.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "glquake.h"
#include "host.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_rope.hpp"
#include "vr_climbrope.hpp"
#include "vr_engine_render.hpp"
#include "vr_gfx.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"

namespace qvr::ropeshadow
{
namespace
{

// A ring of a rope's shadow tube: its middle (w its radius) and two unit axes across it.
struct Ring
{
    glm::vec4 mid;
    glm::vec4 across;
    glm::vec4 other;
};
static_assert(sizeof(Ring) == 48);

constexpr int   SIDES       = 6;    // round each ring (a hexagon: a rope's shadow is a few texels across)
constexpr float CHAIN_SCALE = 0.3f; // a chain's tube radius, times its thickness (its links 0.55 wide, light between)
constexpr float ROPE_SCALE  = 0.5f; // a rope's or pole's (its drawn radius)
constexpr int   QUERIES     = 64;   // tiles a frame whose rope texels the test counts (more: uncounted)

// Six vertices a quad, SIDES quads round each pair of consecutive rings: the tube's own (vr_gfx_gl.cpp tube), depth
// only. A run of ropes is one draw: each rope's rings are closed by a ring of no radius at either end, so the joins
// between two ropes are lines (no pixels) and each end a cap.
constexpr const char* vertexShader = R"(#version 430
layout(location = 0) uniform mat4 MVP;
layout(location = 1) uniform int Sides;
struct Ring
{
    vec4 mid;
    vec4 across;
    vec4 other;
};
layout(std430, binding = 0) readonly buffer Rings
{
    Ring rings[];
};
const ivec2 corners[6] = ivec2[6](ivec2(0, 0), ivec2(1, 0), ivec2(1, 1), ivec2(0, 0), ivec2(1, 1), ivec2(0, 1));
void main()
{
    int quad = gl_VertexID / 6;
    ivec2 c = corners[gl_VertexID % 6];
    Ring g = rings[quad / Sides + c.x];
    float th = 6.2831853 * float(quad % Sides + c.y) / float(Sides);
    vec3 pos = g.mid.xyz + (cos(th) * g.across.xyz + sin(th) * g.other.xyz) * g.mid.w;
    gl_Position = MVP * vec4(pos, 1.0);
}
)";

struct Program
{
    GLuint id{0};
    bool   failed{false};
};
Program program; // seat-shared: the one GL context's

// A rope of the pass: its rings first .. first + count in the pass's buffer, its box (with its radius).
struct Prepared
{
    int       first{0};
    int       count{0};
    glm::vec3 lo{0.f}, hi{0.f};
};

// The pass's ropes (beginPass), their rings uploaded once for its tiles.
struct Pass
{
    za::Vector<climbrope::ShadowRope> ropes;
    za::Vector<glm::vec3>             curve;
    za::Vector<Ring>                  rings;
    za::Vector<Prepared>              prepared;
    GLuint                            buffer{0};
    GLbyte*                           offset{nullptr};
    bool                              ready{false};
};
Pass pass; // seat-shared: one shadow pass at a time

// The last frame's numbers (vr_rope_shadow_info, the test, the bench).
struct Stats
{
    int             frame{-1};
    int             lights{0}, ropeLights{0}; // shadowed dynamic lights; those getting the ropes
    int             ropes{0}, rings{0};       // made into tubes for the pass (near a light that gets them)
    int             tiles{0}, flashTiles{0};  // tiles the ropes were drawn into (the flashlight's of them)
    int             ropeDraws{0};             // ropes drawn, summed over the tiles
    int             testDraws{0};             // ... into the test light's tiles (vr_rope_shadow_test)
    int             flashLights{0};           // your flashlight's spot among the shadowed lights
    int             draws{0};                 // glDrawArrays calls
    double          cpuMs{0.0};
    za::Vector<int> keys;       // the shadowed lights' keys
    int             queried{0}; // tiles counted (the test's queries begun)
    int             flashQueried{0};
    GLuint          queries[QUERIES]{};
    bool            queryFlash[QUERIES]{};
};
Stats stats; // seat-shared

void resetStats()
{
    GLuint queries[QUERIES];
    for (int i = 0; i < QUERIES; ++i)
    {
        queries[i] = stats.queries[i];
    }
    za::Vector<int> keys;
    keys.swap(stats.keys);
    keys.clear();
    stats = Stats{};
    stats.keys.swap(keys);
    for (int i = 0; i < QUERIES; ++i)
    {
        stats.queries[i] = queries[i];
    }
    stats.frame = host_framecount;
}

// The test (vr_rope_shadow_test): set while it runs.
enum class Step
{
    Off,
    Load,
    OffMode,   // Off: nothing drawn for the test light by the chain
    FlashMode, // Flashlight, the torch off: nothing for the test light
    AllChain,  // All Lights: the chain drawn into the test light's tiles, in front of the world
    AllRope,   // ... the rope
    AllFar,    // ... a light reaching no rope: none
    Torch,     // Flashlight, the torch on: the chain in the flashlight's tile
    Done,
};
constexpr const char* TEST     = "vr_rope_shadow_test";
constexpr int         TEST_KEY = -31100;  // the test light's key (the VR code's negative keys, none of its kinds')
constexpr int         GIVE_UP  = 72 * 30; // frames: the safety give-up
struct Test
{
    Step           step{Step::Off};
    int            frames{0}; // in this step
    int            total{0};
    testkit::Tally tally;
    za::String     map;
    glm::vec3      chainMid{0.f}, ropeMid{0.f}, eye{0.f};
    bool           haveRope{false};
    bool           torchToggled{false};
    // the last frame's samples, read in frame()
    int texelTiles{0}, flashTexelTiles{0};
};
Test test; // seat-shared

// The bench (vr_rope_shadow_bench).
struct Bench
{
    int    step{0}; // 0 off, 1 warm (off), 2 measure (off), 3 warm (on), 4 measure (on)
    int    frames{0};
    int    want{600};
    int    mode{2};
    double last{0.0};
    double offMs{0.0}, onMs{0.0};
    double ropes{0.0}, rings{0.0}, tiles{0.0}, cpuMs{0.0};
};
Bench         bench; // seat-shared
constexpr int BENCH_WARM = 60;

int forcedMode()
{
    if (test.step != Step::Off)
    {
        switch (test.step)
        {
            case Step::OffMode:
                return 0;
            case Step::FlashMode:
            case Step::Torch:
                return 1;
            default:
                return 2;
        }
    }
    if (bench.step == 1 || bench.step == 2)
    {
        return 0;
    }
    if (bench.step == 3 || bench.step == 4)
    {
        return bench.mode;
    }
    return -1;
}

[[nodiscard]] bool ensureProgram()
{
    if (!program.id && !program.failed)
    {
        program.id     = gfx::glProgram(vertexShader, nullptr, "vr rope shadow");
        program.failed = !program.id;
    }
    return program.id != 0;
}

// Whether the box lo..hi may be in a shadow tile's view (`vp`: w the distance along the axis, the tile -w..w across):
// false when its 8 corners are all past one side, or all behind the light (vr_grass.cpp boxInView's).
[[nodiscard]] bool boxInView(const glm::mat4& vp, const glm::vec3& lo, const glm::vec3& hi)
{
    unsigned all = 0x1fu;
    for (int c = 0; c < 8; ++c)
    {
        const glm::vec4 p   = vp * glm::vec4{(c & 1) ? hi.x : lo.x, (c & 2) ? hi.y : lo.y, (c & 4) ? hi.z : lo.z, 1.f};
        const unsigned  out = (p.x < -p.w ? 1u : 0u) | (p.x > p.w ? 2u : 0u) | (p.y < -p.w ? 4u : 0u) |
                              (p.y > p.w ? 8u : 0u) | (p.w <= 0.f ? 16u : 0u);
        all &= out;
        if (all == 0u)
        {
            return true;
        }
    }
    return all == 0u;
}

[[nodiscard]] bool boxReaches(const glm::vec3& lo, const glm::vec3& hi, const glm::vec3& center, float reach)
{
    const glm::vec3 d = glm::clamp(center, lo, hi) - center;
    return glm::dot(d, d) <= reach * reach;
}

// A unit vector across `along`.
[[nodiscard]] glm::vec3 acrossOf(const glm::vec3& along)
{
    const glm::vec3 axis = za::abs(along.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    return glm::normalize(glm::cross(along, axis));
}

// Rope `r`'s rings onto the pass's: a ring of no radius, the curve's, a ring of no radius. Its axes carried along
// the curve (no twist).
void addRope(const za::Vector<glm::vec3>& curve, float radius)
{
    const za::SizeT n = curve.size();
    if (n < 2)
    {
        return;
    }
    Prepared& p = pass.prepared.emplaceBack();
    p.first     = static_cast<int>(pass.rings.size());
    p.lo        = glm::vec3{1e9f};
    p.hi        = glm::vec3{-1e9f};
    glm::vec3 across{0.f};
    for (za::SizeT i = 0; i < n; ++i)
    {
        glm::vec3   along  = curve[za::min(i + 1, n - 1)] - curve[i > 0 ? i - 1 : 0];
        const float length = glm::length(along);
        along              = length > 1e-4f ? along / length : glm::vec3{0.f, 0.f, 1.f};
        if (i == 0)
        {
            across = acrossOf(along);
        }
        else
        {
            across -= along * glm::dot(across, along);
            const float l = glm::length(across);
            across        = l > 1e-3f ? across / l : acrossOf(along);
        }
        const glm::vec3 other = glm::cross(along, across);
        Ring            ring{glm::vec4{curve[i], radius}, glm::vec4{across, 0.f}, glm::vec4{other, 0.f}};
        if (i == 0)
        {
            Ring cap  = ring;
            cap.mid.w = 0.f;
            pass.rings.pushBack(cap);
        }
        pass.rings.pushBack(ring);
        if (i + 1 == n)
        {
            ring.mid.w = 0.f;
            pass.rings.pushBack(ring);
        }
        p.lo = glm::min(p.lo, curve[i]);
        p.hi = glm::max(p.hi, curve[i]);
    }
    p.lo -= glm::vec3{radius};
    p.hi += glm::vec3{radius};
    p.count = static_cast<int>(pass.rings.size()) - p.first;
}

} // namespace

int mode()
{
    const int forced = forcedMode();
    return forced >= 0 ? forced : za::clamp(static_cast<int>(vr_rope_shadows.value), 0, 2);
}

void warm()
{
    if (vr_rope_shadows.value != 0.f)
    {
        (void)ensureProgram();
    }
}

bool beginPass(const Light* lights, int count)
{
    const double start = Sys_DoubleTime();
    if (stats.frame != host_framecount)
    {
        resetStats();
    }
    pass.ready = false;
    pass.prepared.clear();
    pass.rings.clear();
    bool any = false;
    for (int i = 0; i < count; ++i)
    {
        stats.lights++;
        stats.keys.pushBack(lights[i].key);
        stats.flashLights += lights[i].flashlight ? 1 : 0;
        if (lights[i].ropes)
        {
            stats.ropeLights++;
            any = true;
        }
    }
    if (!any || !ensureProgram())
    {
        return false;
    }
    QVR_PROFILE("rope shadows prepare");
    climbrope::shadowRopes(pass.ropes);
    for (const climbrope::ShadowRope& r : pass.ropes)
    {
        const za::Vector<glm::vec3>& pts    = *r.points;
        const float                  radius = r.thickness * (r.chain ? CHAIN_SCALE : ROPE_SCALE);
        glm::vec3                    lo{1e9f}, hi{-1e9f};
        for (const glm::vec3& v : pts)
        {
            lo = glm::min(lo, v);
            hi = glm::max(hi, v);
        }
        lo -= glm::vec3{radius + 2.f}; // (the curve swings a little past its points)
        hi += glm::vec3{radius + 2.f};
        bool reached = false;
        for (int i = 0; i < count && !reached; ++i)
        {
            reached = lights[i].ropes && boxReaches(lo, hi, lights[i].origin, lights[i].radius);
        }
        if (!reached)
        {
            continue;
        }
        climbrope::smoothCurve(pts, pass.curve);
        addRope(pass.curve, radius);
        stats.ropes++;
    }
    stats.rings += static_cast<int>(pass.rings.size());
    if (!pass.rings.empty())
    {
        GL_Upload(GL_SHADER_STORAGE_BUFFER, pass.rings.data(), pass.rings.size() * sizeof(Ring), &pass.buffer, &pass.offset);
        pass.ready = true;
    }
    stats.cpuMs += (Sys_DoubleTime() - start) * 1000.0;
    return pass.ready;
}

void drawTile(const float* viewProj, const glm::vec3& center, float reach, int key, bool flashlight)
{
    if (!pass.ready || pass.prepared.empty())
    {
        return;
    }
    QVR_GPU_PROFILE("rope shadows");
    glm::mat4 vp;
    for (int c = 0; c < 4; ++c)
    {
        for (int r = 0; r < 4; ++r)
        {
            vp[c][r] = viewProj[c * 4 + r];
        }
    }
    // Runs of consecutive ropes in the tile: a draw each.
    int        runFirst = -1, runEnd = -1, drawn = 0;
    const bool counting = test.step != Step::Off && stats.queried < QUERIES && (key == TEST_KEY || flashlight);
    bool       begun    = false;
    const auto flush    = [&]()
    {
        if (runFirst < 0)
        {
            return;
        }
        if (!begun)
        {
            begun = true;
            GL_UseProgram(program.id);
            GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_NONE | GLS_ATTRIBS(0));
            GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, viewProj);
            GL_Uniform1iFunc(1, SIDES);
            GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                               0,
                               pass.buffer,
                               reinterpret_cast<GLintptr>(pass.offset),
                               static_cast<GLsizeiptr>(pass.rings.size() * sizeof(Ring)));
            if (counting)
            {
                if (!stats.queries[0])
                {
                    GL_GenQueriesFunc(QUERIES, stats.queries);
                }
                stats.queryFlash[stats.queried] = flashlight;
                GL_BeginQueryFunc(GL_ANY_SAMPLES_PASSED, stats.queries[stats.queried]);
            }
        }
        glDrawArrays(GL_TRIANGLES, runFirst * SIDES * 6, (runEnd - runFirst - 1) * SIDES * 6);
        stats.draws++;
        runFirst = -1;
    };
    // Binding 0 borrowed (the scene's lights): put back after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    for (const Prepared& p : pass.prepared)
    {
        if (!boxReaches(p.lo, p.hi, center, reach) || !boxInView(vp, p.lo, p.hi))
        {
            flush();
            continue;
        }
        if (runFirst < 0)
        {
            runFirst = p.first;
        }
        runEnd = p.first + p.count;
        drawn++;
    }
    flush();
    if (begun)
    {
        if (counting)
        {
            GL_EndQueryFunc(GL_ANY_SAMPLES_PASSED);
            stats.queried++;
            stats.flashQueried += flashlight ? 1 : 0;
        }
        if (saved && savedBuffer)
        {
            GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
        }
        stats.tiles++;
        stats.flashTiles += flashlight ? 1 : 0;
        stats.ropeDraws += drawn;
        stats.testDraws += key == TEST_KEY ? drawn : 0;
    }
}

namespace
{

// ----------------------------------------------------------------------------
// vr_rope_shadow_info

void info_f()
{
    Con_Printf(
        "vr_rope_shadow_info: mode %d (vr_rope_shadows %g); frame %d: %d shadowed lights, %d get the ropes; %d "
        "ropes made (%d rings), drawn into %d tiles (%d the flashlight's), %d ropes drawn, %d draws; CPU %.3f ms\n",
        mode(),
        static_cast<double>(vr_rope_shadows.value),
        stats.frame,
        stats.lights,
        stats.ropeLights,
        stats.ropes,
        stats.rings,
        stats.tiles,
        stats.flashTiles,
        stats.ropeDraws,
        stats.draws,
        stats.cpuMs);
}

// ----------------------------------------------------------------------------
// vr_rope_shadow_test [map]

void placeLight(const glm::vec3& at, float radius)
{
    dlight_t* dl  = CL_AllocDlight(TEST_KEY);
    dl->origin[0] = at.x;
    dl->origin[1] = at.y;
    dl->origin[2] = at.z;
    dl->radius    = radius;
    dl->die       = static_cast<float>(cl.time + 100000.0);
    dl->decay     = 0.f;
    dl->minlight  = 0.f;
    dl->color[0]  = 2.f;
    dl->color[1]  = 1.6f;
    dl->color[2]  = 1.f;
}

void removeLight()
{
    for (dlight_t& d : cl_dlights)
    {
        if (d.key == TEST_KEY)
        {
            d.die    = 0.f;
            d.radius = 0.f;
        }
    }
}

[[nodiscard]] bool lightShadowed(int key)
{
    if (stats.frame != host_framecount)
    {
        return false;
    }
    for (const int k : stats.keys)
    {
        if (k == key)
        {
            return true;
        }
    }
    return false;
}

// The test light beside a rope's middle, `side` units towards your eyes (level with it).
[[nodiscard]] glm::vec3 besideOf(const glm::vec3& mid, const glm::vec3& eye, float side)
{
    glm::vec3   d = glm::vec3{eye.x - mid.x, eye.y - mid.y, 0.f};
    const float l = glm::length(d);
    d             = l > 1e-3f ? d / l : glm::vec3{0.f, -1.f, 0.f};
    return mid + d * side;
}

void next(Step step)
{
    test.step   = step;
    test.frames = 0;
}

void finish()
{
    removeLight();
    if (test.torchToggled)
    {
        Cbuf_AddText("vr_flashlight_toggle; vr_flashlight_home\n");
    }
    test.tally.verdict(TEST);
    test.step = Step::Off;
}

// The middles of the chain and the rope nearest `eye`.
void pickTargets()
{
    za::Vector<climbrope::ShadowRope> ropes;
    climbrope::shadowRopes(ropes);
    float bestChain = 1e9f, bestRope = 1e9f;
    for (const climbrope::ShadowRope& r : ropes)
    {
        const za::Vector<glm::vec3>& p = *r.points;
        if (p.size() < 2)
        {
            continue;
        }
        const glm::vec3 mid = p[p.size() / 2];
        const float     d   = glm::distance(mid, test.eye);
        if (r.chain && d < bestChain)
        {
            bestChain     = d;
            test.chainMid = mid;
        }
        if (!r.chain && d < bestRope)
        {
            bestRope      = d;
            test.ropeMid  = mid;
            test.haveRope = true;
        }
    }
}

// The nearest any rope's points come to `p`.
[[nodiscard]] float ropeDistance(const glm::vec3& p)
{
    za::Vector<climbrope::ShadowRope> ropes;
    climbrope::shadowRopes(ropes);
    float best = 1e9f;
    for (const climbrope::ShadowRope& r : ropes)
    {
        for (const glm::vec3& v : *r.points)
        {
            best = za::min(best, glm::distance(v, p));
        }
    }
    return best;
}

[[nodiscard]] bool haveKinds()
{
    za::Vector<climbrope::ShadowRope> ropes;
    climbrope::shadowRopes(ropes);
    bool chain = false, rope = false;
    for (const climbrope::ShadowRope& r : ropes)
    {
        (r.chain ? chain : rope) = true;
    }
    return chain && rope;
}

// The last frame's counted tiles: how many had a rope texel nearer the light than the world behind it.
void readQueries()
{
    test.texelTiles      = 0;
    test.flashTexelTiles = 0;
    for (int q = 0; q < stats.queried; ++q)
    {
        GLuint any = 0;
        GL_GetQueryObjectuivFunc(stats.queries[q], GL_QUERY_RESULT, &any);
        test.texelTiles += (any && !stats.queryFlash[q]) ? 1 : 0;
        test.flashTexelTiles += (any && stats.queryFlash[q]) ? 1 : 0;
    }
}

[[nodiscard]] bool frameOk()
{
    return stats.frame == host_framecount;
}

void testFrame()
{
    Test& t = test;
    t.frames++;
    t.total++;
    if (t.total > GIVE_UP)
    {
        t.tally.check(false,
                      TEST,
                      va("timed out (step %d; the last pass: %d flashlight lights, %d of its tiles with ropes)",
                         static_cast<int>(t.step),
                         stats.flashLights,
                         stats.flashTiles));
        finish();
        return;
    }
    const bool fresh = frameOk();
    if (fresh)
    {
        readQueries();
    }
    switch (t.step)
    {
        case Step::Load:
            if (cls.signon == SIGNONS && cl.worldmodel && t.frames > 2 && haveKinds())
            {
                t.eye = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
                pickTargets();
                Con_Printf("rope_shadow: chain's middle %.0f %.0f %.0f, rope's %.0f %.0f %.0f\n",
                           static_cast<double>(t.chainMid.x),
                           static_cast<double>(t.chainMid.y),
                           static_cast<double>(t.chainMid.z),
                           static_cast<double>(t.ropeMid.x),
                           static_cast<double>(t.ropeMid.y),
                           static_cast<double>(t.ropeMid.z));
                placeLight(besideOf(t.chainMid, t.eye, 40.f), 300.f);
                next(Step::OffMode);
            }
            break;
        case Step::OffMode:
        case Step::FlashMode:
            if (lightShadowed(TEST_KEY))
            {
                const bool off = t.step == Step::OffMode;
                t.tally.check(stats.ropeDraws == 0 && stats.ropes == 0,
                              TEST,
                              va("%s: no rope drawn for the test light (%d drawn, %d made)",
                                 off ? "Off" : "Flashlight, the torch off",
                                 stats.ropeDraws,
                                 stats.ropes));
                Con_Printf("rope_shadow: %s: %d ropes made, %d drawn\n", off ? "Off" : "Flashlight", stats.ropes, stats.ropeDraws);
                next(off ? Step::FlashMode : Step::AllChain);
            }
            break;
        case Step::AllChain:
        case Step::AllRope:
            if (lightShadowed(TEST_KEY) && t.frames > 1) // (a frame for this step's mode to be the pass's)
            {
                const bool  chain = t.step == Step::AllChain;
                const char* what  = chain ? "chain" : "rope";
                t.tally.check(stats.testDraws > 0, TEST, va("All Lights: the %s drawn into the test light's tiles", what));
                t.tally.check(t.texelTiles > 0,
                              TEST,
                              va("All Lights: the %s's texels in front of the world (a shadow) in a tile", what));
                Con_Printf(
                    "rope_shadow: All Lights by the %s: %d ropes made (%d rings), %d tiles, %d ropes drawn, %d draws; "
                    "%d of %d counted tiles with rope texels before the world; CPU %.3f ms\n",
                    what,
                    stats.ropes,
                    stats.rings,
                    stats.tiles,
                    stats.ropeDraws,
                    stats.draws,
                    t.texelTiles,
                    stats.queried,
                    stats.cpuMs);
                if (chain && t.haveRope)
                {
                    placeLight(besideOf(t.ropeMid, t.eye, 40.f), 300.f);
                    next(Step::AllRope);
                }
                else
                {
                    placeLight(t.eye, 48.f);
                    next(Step::AllFar);
                }
            }
            break;
        case Step::AllFar:
            if (lightShadowed(TEST_KEY) && t.frames > 1)
            {
                const float d = ropeDistance(t.eye);
                if (d > 48.f + 16.f)
                {
                    t.tally.check(stats.testDraws == 0, TEST, va("a light reaching no rope draws none (%d)", stats.testDraws));
                    Con_Printf("rope_shadow: a light of radius 48 %.0f units from the nearest rope: %d drawn\n",
                               static_cast<double>(d),
                               stats.testDraws);
                }
                else
                {
                    Con_Printf("rope_shadow: skipped the far light: a rope %.0f units from the eye\n",
                               static_cast<double>(d));
                }
                removeLight();
                Cbuf_AddText("vr_flashlight_clip_head right; vr_flashlight_toggle\n");
                t.torchToggled = true;
                next(Step::Torch);
            }
            break;
        case Step::Torch:
            if (fresh && stats.flashTiles > 0 && t.frames > 1)
            {
                t.tally.check(t.flashTexelTiles > 0, TEST, "Flashlight: the chain's texels in front of the world in its tile");
                Con_Printf(
                    "rope_shadow: Flashlight: %d ropes made, %d flashlight tiles, %d ropes drawn; %d counted with rope "
                    "texels\n",
                    stats.ropes,
                    stats.flashTiles,
                    stats.ropeDraws,
                    t.flashTexelTiles);
                finish();
            }
            break;
        default:
            break;
    }
}

// vr_rope_shadow_light [side 24] [radius 300] (Debug > Ropes: a test aid): a lasting light `side` units to the right of
// the rope point nearest the middle of your view (within 1000 units) and `up` [0] over it, so the rope's shadow falls
// magnified on what is behind it; 0 removes it (the test light's key: vr_rope_shadow_test removes it too).
void light_f()
{
    const float side = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 24.f;
    if (Cmd_Argc() > 1 && side == 0.f)
    {
        removeLight();
        Con_Printf("vr_rope_shadow_light: removed\n");
        return;
    }
    const float radius = Cmd_Argc() > 2 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(2))), 32.f, 1000.f) : 300.f;
    vec3_t      fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up); // (the drawn view: the head in VR)
    const glm::vec3                   eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3                   f{fwd[0], fwd[1], fwd[2]};
    za::Vector<climbrope::ShadowRope> ropes;
    climbrope::shadowRopes(ropes);
    float     best = 1e9f;
    glm::vec3 at{0.f};
    for (const climbrope::ShadowRope& r : ropes)
    {
        const za::Vector<glm::vec3>& pts = *r.points;
        for (za::SizeT k = 0; k + 1 < pts.size() * 8; ++k) // (8 points a piece: its points may be far apart)
        {
            const za::SizeT i = k / 8;
            const glm::vec3 p = i + 1 < pts.size() ? glm::mix(pts[i], pts[i + 1], static_cast<float>(k % 8) / 8.f) : pts[i];
            const float t = glm::dot(p - eye, f);
            const float d = glm::distance(p, eye + f * t);
            if (t > 16.f && t < 1000.f && d / t < best)
            {
                best = d / t;
                at   = p;
            }
        }
    }
    if (best > 1e8f)
    {
        Con_Printf("vr_rope_shadow_light: no rope ahead\n");
        return;
    }
    const float rise = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 0.f;
    // (and 32 units nearer you: the shadow falls back onto what is behind the rope, not along it sideways)
    const glm::vec3 light = at + glm::vec3{right[0], right[1], right[2]} * side + glm::vec3{0.f, 0.f, rise} - f * 32.f;
    placeLight(light, radius);
    Con_Printf("vr_rope_shadow_light: radius %.0f at %.0f %.0f %.0f, %.0f units right of the rope at %.0f %.0f %.0f\n",
               static_cast<double>(radius),
               static_cast<double>(light.x),
               static_cast<double>(light.y),
               static_cast<double>(light.z),
               static_cast<double>(side),
               static_cast<double>(at.x),
               static_cast<double>(at.y),
               static_cast<double>(at.z));
}

void test_f()
{
    if (test.step != Step::Off)
    {
        Con_Printf("%s: already running\n", TEST);
        return;
    }
    test      = Test{};
    test.map  = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "vrropesdemo"};
    test.step = Step::Load;
    Cbuf_AddText(va("map %s\n", Cmd_Quote(test.map.cStr())));
}

// ----------------------------------------------------------------------------
// vr_rope_shadow_bench [frames] [mode]

void benchFrame()
{
    Bench& b = bench;
    if (b.step == 0)
    {
        return;
    }
    const double now = Sys_DoubleTime();
    const double ms  = (now - b.last) * 1000.0;
    b.last           = now;
    ++b.frames;
    if (b.step == 2 || b.step == 4)
    {
        (b.step == 2 ? b.offMs : b.onMs) += ms;
        if (b.step == 4 && frameOk())
        {
            b.ropes += stats.ropes;
            b.rings += stats.rings;
            b.tiles += stats.tiles;
            b.cpuMs += stats.cpuMs;
        }
    }
    const int length = (b.step == 1 || b.step == 3) ? BENCH_WARM : b.want;
    if (b.frames < length)
    {
        return;
    }
    b.frames = 0;
    if (++b.step == 5)
    {
        const double off = b.offMs / b.want, on = b.onMs / b.want;
        Con_Printf(
            "vr_rope_shadow_bench: done: a frame %.3f ms with Rope Shadows off, %.3f ms %s (%+.3f); a frame %.1f "
            "ropes made (%.0f rings), %.1f tiles, prepare CPU %.4f ms\n",
            off,
            on,
            b.mode >= 2 ? "All Lights" : "Flashlight",
            on - off,
            b.ropes / b.want,
            b.rings / b.want,
            b.tiles / b.want,
            b.cpuMs / b.want);
        b.step = 0;
    }
}

void bench_f()
{
    if (bench.step != 0)
    {
        Con_Printf("vr_rope_shadow_bench: already running\n");
        return;
    }
    bench      = Bench{};
    bench.want = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 30, 20000) : 600;
    bench.mode = Cmd_Argc() > 2 ? za::clamp(Q_atoi(Cmd_Argv(2)), 1, 2) : 2;
    bench.step = 1;
    bench.last = Sys_DoubleTime();
    Con_Printf("vr_rope_shadow_bench: %d frames off, then %d on (a real clock run: -RealTime)\n", bench.want, bench.want);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_rope_shadow_info", info_f);
    Cmd_AddCommand("vr_rope_shadow_test", test_f);   // vr_rope_shadow_test [map] (ropeshadow)
    Cmd_AddCommand("vr_rope_shadow_bench", bench_f); // vr_rope_shadow_bench [frames] [mode] (ropeshadow)
    Cmd_AddCommand("vr_rope_shadow_light", light_f); // vr_rope_shadow_light [side] [radius] | 0 (ropeshadow)
}

void frame()
{
    if (test.step != Step::Off)
    {
        testFrame();
    }
    benchFrame();
}

} // namespace qvr::ropeshadow
