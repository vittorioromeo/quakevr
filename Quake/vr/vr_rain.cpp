// vr_rain.cpp -- the rain's drops and splashes (vr_rain.hpp); shaders/ambient/rain.vert.

#include "vr_framestep.hpp"
#include "vr_rain.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include "client.h"
#include "host.h"
#include "cmd.h"
#include "console.h"
#include "glquake.h"

#include "tunables/vr_tunables_rain.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_api_render.h"
#include "vr_geom.hpp"
#include "qvk_programs.h"
#include "vr_profile.hpp"
#include "vr_rainmap.hpp"
#include "vr_rainsound.hpp"
#include "vr_trace_client.hpp"
#include "vr_water.hpp"
#include "vr_weather.hpp"
#include "vr_wind.hpp"

namespace qvr::rain
{
namespace
{

// The two boxes round the eye: half their side, their height, the drops in them at rain 1 (times vr_rain_density).
struct Layer
{
    float   radius, height;
    int     drops;
    za::U32 seed;
};
constexpr Layer LAYERS[2]            = {{256.f, 384.f, 900, 17u}, {800.f, 640.f, 2200, 9001u}};
constexpr float SPLASH_RADIUS        = 320.f;
constexpr int   SPLASHES             = 420;   // at rain 1
constexpr float SPLASH_TIME          = 0.24f; // s: a splash, start to end
constexpr int   SPECKS               = 4;     // pixels a splash throws up
constexpr float FALL                 = 620.f; // units/s at speed 1
constexpr int   CLASSES              = 4;     // the drops' speeds
constexpr float CLASS_SPEED[CLASSES] = {0.88f, 0.97f, 1.05f, 1.14f};
constexpr int   LIGHTS               = 6;
constexpr int   MOST_DROPS           = 24000;
// (the Quest's graphics: half the drops and splashes)
#ifdef __ANDROID__
constexpr float PLATFORM_SHARE = 0.5f;
#else
constexpr float PLATFORM_SHARE = 1.f;
#endif

struct RainState
{
    int       drops{0}, splashes{0};
    qvk_query timer{};
    double    askedAt{-10.0};
    float     inside[MAX_SPLITSEATS]{}; // each seat's eye: 0 in the open .. 1 under a roof (softly)
    double    gpuMs{0.0};
    float     ripplesOwed{0.f};
    za::U32   rippleSeed{1u};
};
RainState rainState; // seat-shared: the last view's counts

// The numbers of one layer's fall at the clock's time: for each speed, how far it has fallen in whole boxes and the
// rest (a share of a box): in doubles, so the drops don't jitter after hours on a map.
struct Phase
{
    glm::vec4 part{0.f}, whole{0.f};
};

[[nodiscard]] Phase phaseOf(const Layer& l, const float speed)
{
    Phase p;
    for (int k = 0; k < CLASSES; ++k)
    {
        const double boxes = cl.time * static_cast<double>(FALL * speed * CLASS_SPEED[k] / l.height);
        const double whole = za::floor(boxes);
        p.part[k]          = static_cast<float>(boxes - whole);
        p.whole[k]         = static_cast<float>(static_cast<za::I64>(whole) & 0xffff);
    }
    return p;
}

// The sway of the gusts now (units): every drop's, bounded, so a drop's column stays its own within it.
struct Sway
{
    glm::vec2 offset{0.f}, slant{0.f};
};
[[nodiscard]] Sway swayOf(const weather::Weather& w)
{
    if (w.gust <= 0.f)
    {
        return {};
    }
    const double t = cl.time;
    const float  s = 0.6f * static_cast<float>(za::sin(t * 0.83)) + 0.4f * static_cast<float>(za::sin(t * 1.97 + 1.3));
    glm::vec2    dir = rainmap::slope();
    const float  n   = glm::length(dir);
    dir              = n > 1e-4f ? dir / n : glm::vec2{0.82f, 0.57f};
    // The streak follows the derivative of the displacement, in units across per unit down at base speed.
    const float     v         = 0.6f * 0.83f * static_cast<float>(za::cos(t * 0.83)) +
                                0.4f * 1.97f * static_cast<float>(za::cos(t * 1.97 + 1.3));
    const glm::vec2 amplitude = dir * (w.gust * za::clamp(vr_rain_gust.value, 0.f, 200.f));
    return {amplitude * s, amplitude * (v / (FALL * w.speed))};
}

// The gust on the drops, one for every eye (gusts::air): how much further across they go for each unit down, and how
// far the gusts so far have carried them (within a box as wide as `box`). They really go that way: a drop leaves the
// rain map's column for the next, and is asked for where it is each frame, so the map stays the one it is.
struct Blown
{
    glm::vec2 slant{0.f}, carried{0.f};
};
[[nodiscard]] Blown blownNow(const weather::Weather& w, const float box)
{
    Blown b;
    if (!gusts::gusty())
    {
        return b;
    }
    const float slant = za::clamp(vr_wind_rain.value, 0.f, 3.f);
    b.slant           = gusts::air().gust * slant;
    // (a drop falls at about FALL: the middle of the speeds)
    const glm::dvec2 far = gusts::air().carried * static_cast<double>(slant * FALL * w.speed);
    b.carried            = glm::vec2{far - glm::floor(far / static_cast<double>(box)) * static_cast<double>(box)};
    return b;
}

[[nodiscard]] int dropsOf(const Layer& l, const weather::Weather& w)
{
    return za::clamp(static_cast<int>(
                         static_cast<float>(l.drops) * w.rain * PLATFORM_SHARE * za::max(0.f, vr_rain_density.value)),
                     0,
                     MOST_DROPS);
}

// The shader's hash and placement on the CPU (the test's).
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

void store(float (&dst)[4], const glm::vec4& src)
{
    dst[0] = src.x;
    dst[1] = src.y;
    dst[2] = src.z;
    dst[3] = src.w;
}

int setLights(qvk_block_rain& block, const glm::vec3& eye)
{
    static_assert(sizeof(block.Dl) == LIGHTS * 3 * sizeof(glm::vec4));
    int n = 0;
    for (int i = 0; i < MAX_DLIGHTS && n < LIGHTS; ++i)
    {
        const dlight_t& dl = cl_dlights[i];
        if (dl.die < cl.time || dl.radius <= 1.f)
        {
            continue;
        }
        const glm::vec3 p = geom::vec(dl.origin);
        if (glm::length(p - eye) > LAYERS[1].radius + dl.radius)
        {
            continue;
        }
        gpulight_t gpu{};
        VR_DlightShadow(i, &gpu);
        store(block.Dl[n * 3], {p, dl.radius});
        store(block.Dl[n * 3 + 1], {geom::vec(dl.color), 0.f});
        store(block.Dl[n * 3 + 2], {gpu.spot[0], gpu.spot[1], gpu.spot[2], gpu.spot[3]});
        ++n;
    }
    return n;
}

void info_f()
{
    rainmap::finish();
    const glm::vec3 eye = geom::vec(r_refdef.vieworg);
    const Count     c   = count(eye);
    rainmap::Fall   f;
    const bool      fall = rainmap::fallAt(eye, f);
    Con_Printf("vr_rain_info: %d drops shown, %d under a roof; %d splashes; here: %s",
               c.shown,
               c.wrong,
               rainState.splashes,
               !fall                       ? "no rain in this column"
               : rainmap::rainsAt(eye)     ? "in the rain"
               : rainmap::underBoughs(eye) ? "under a bough"
                                           : "sheltered");
    if (fall)
    {
        Con_Printf(" (it falls from %.0f to %.0f%s; you %.0f)",
                   static_cast<double>(f.top),
                   static_cast<double>(f.bottom),
                   f.liquid ? ", a liquid" : "",
                   static_cast<double>(eye.z));
    }
    const rainsound::Now& heard = rainsound::now();
    Con_Printf("\nvr_rain_info: heard: %d files loaded, %d voices; open %.2f, a %s roof %.2f, near %.2f\n",
               heard.files,
               heard.voices,
               static_cast<double>(heard.open),
               heard.woodRoof ? "wooden" : "stone",
               static_cast<double>(heard.roof),
               static_cast<double>(heard.nearby));
}

} // namespace

int lastDrops()
{
    return rainState.drops;
}

int lastSplashes()
{
    return rainState.splashes;
}

void idle()
{
    rainState.drops = rainState.splashes = 0;
}

// Only while the Weather Studio asks. Leave a pending query alone until its frame is done.
[[nodiscard]] bool markBegin(qvk_cmd* cmd)
{
    if (realtime < rainState.askedAt || realtime - rainState.askedAt > 1.0)
    {
        return false;
    }
    if (rainState.timer.id)
    {
        uint64_t result[4]{};
        if (!qvk_query_done(rainState.timer, result))
        {
            return false;
        }
        const double ms = static_cast<double>(result[0]) * 1e-6;
        rainState.gpuMs = rainState.gpuMs == 0.0 ? ms : rainState.gpuMs + (ms - rainState.gpuMs) * 0.1;
    }
    rainState.timer = qvk_query_begin(cmd, QVK_Q_TIME, "rain");
    return rainState.timer.id != 0;
}

void release()
{
    rainState = RainState{};
}

void ripples(const weather::Weather& w)
{
    const float rate = za::clamp(vr_rain_ripples.value, 0.f, 60.f) * za::min(w.rain, 3.f) * PLATFORM_SHARE;
    if (rate <= 0.f)
    {
        return;
    }
    const glm::vec3 eye   = geom::vec(r_refdef.vieworg);
    rainState.ripplesOwed = za::min(rainState.ripplesOwed + rate * static_cast<float>(host_frametime), 2.f);
    for (; rainState.ripplesOwed >= 1.f; rainState.ripplesOwed -= 1.f)
    {
        // (evenly over the ground ahead and round you; a drop that lands on no liquid makes none)
        const glm::vec4 r   = rand4(rainState.rippleSeed++);
        const float     a   = r.x * 6.2831853f;
        const float     out = 24.f + 200.f * za::sqrt(r.y);
        const glm::vec3 at  = eye + geom::vec(vpn) * 90.f + glm::vec3{za::cos(a) * out, za::sin(a) * out, 0.f};
        rainmap::Fall   f;
        if (rainmap::fallAt({at.x, at.y, eye.z}, f) && f.liquid && f.bottom < eye.z)
        {
            const glm::vec2 on = glm::vec2{at} + rainmap::slope() * (eye.z - f.bottom);
            water::addRipple({on, f.bottom}, za::clamp(vr_rain_ripple_strength.value, 0.f, 10.f) * (0.6f + 0.8f * r.z), 0.6f);
        }
    }
}

void roof(const SeatStep& own)
{
    const glm::vec3 eye    = own.ctx().eye();
    float&          inside = rainState.inside[own.ctx().index()];
    const float     step   = own.seconds(0.1) * 3.f;
    inside = za::clamp(inside + (rainmap::rainsAt(eye) || rainmap::underBoughs(eye) ? -step : step), 0.f, 1.f);
}

void draw(qvk_cmd* cmd, const weather::Weather& w)
{
    idle();
    const glm::vec3         eye = geom::vec(r_framedata.eyepos);
    const rainmap::Binding& map = rainmap::textures();
    if (!map.cells || worldtrace::isLiquid(worldtrace::clientLiquidContents(eye)))
    {
        return;
    }
    QVR_GPU_PROFILE("rain");
    const bool timed = markBegin(cmd);
    static constexpr qvk_state
        state{.program = QVK_RAIN, .vertex = QVK_V_NONE, .blend = QVK_BLEND_PREMUL, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST};
    static_assert(sizeof(qvk_block_rain) == sizeof(qvk_block_rain_splash));
    qvk_block_rain block{};
    qvk_draw_desc  d{.state = &state, .block = &block, .blocksize = sizeof(block), .count = 6};
    block.RainLight_      = map.light;
    const glm::vec2 slope = rainmap::slope();
    const Sway      sway  = swayOf(w);
    const float     most  = za::clamp(za::floor(vr_rain_pixels.value * za::max(1.f, w.size) + 0.5f), 1.f, 16.f);
    store(block.Fall,
          {slope.x,
           slope.y,
           za::clamp(vr_rain_length.value * w.length, 0.5f, 200.f),
           za::clamp(vr_rain_size.value * w.size, 0.005f, 4.f)});
    store(block.Map, map.map);
    store(block.MapDim, map.dims);
    store(block.Look,
          {za::max(0.f, vr_rain_bright.value), za::max(0.f, vr_rain_dark.value), za::clamp(vr_rain_alpha.value, 0.f, 1.f), most});
    store(block.Tint, {0.78f, 0.88f, 1.f, static_cast<float>(setLights(block, eye))});
    const float plainer = 1.f + rainState.inside[CL_SeatIndex()] * (za::clamp(vr_rain_inside.value, 1.f, 16.f) - 1.f);
    const float nearAt  = za::clamp(vr_rain_near.value, 4.f, 256.f);
    for (const Layer& l : LAYERS)
    {
        const int n = dropsOf(l, w);
        if (n <= 0)
        {
            continue;
        }
        const Phase p = phaseOf(l, w.speed);
        store(block.Box, {l.radius, l.height, nearAt, static_cast<float>(l.seed)});
        store(block.Part, p.part);
        store(block.Whole, p.whole);
        const Blown     blown  = blownNow(w, 2.f * l.radius);
        const glm::vec2 offset = sway.offset + blown.carried;
        store(block.Mode, {offset.x, offset.y, 0.f, plainer});
        // All drops move sideways together, but the faster ones fall farther in the same time.
        for (int k = 0; k < CLASSES; ++k)
        {
            const glm::vec2 drift = (blown.slant + sway.slant) / CLASS_SPEED[k];
            block.GustX[k]        = drift.x;
            block.GustY[k]        = drift.y;
        }
        d.instances = static_cast<za::U32>(n);
        qvk_draw(cmd, &d);
        rainState.drops += n;
    }
    const int splashes = za::clamp(static_cast<int>(static_cast<float>(SPLASHES) * w.rain * w.splash * PLATFORM_SHARE *
                                                    za::max(0.f, vr_rain_splash.value)),
                                   0,
                                   MOST_DROPS);
    if (splashes > 0)
    {
        const double turns = cl.time / static_cast<double>(SPLASH_TIME);
        const double whole = za::floor(turns);
        store(block.Box, {SPLASH_RADIUS, LAYERS[0].height, nearAt, 4242.f});
        store(block.Part, {static_cast<float>(turns - whole), 0.f, 0.f, 0.f});
        store(block.Whole, {static_cast<float>(static_cast<za::I64>(whole) & 0xffff), 0.f, 0.f, 0.f});
        store(block.Mode, {0.f, 0.f, 0.f, plainer});
        static constexpr qvk_state splash{.program = QVK_RAIN_SPLASH,
                                          .vertex  = QVK_V_NONE,
                                          .blend   = QVK_BLEND_PREMUL,
                                          .cull    = QVK_CULL_NONE,
                                          .z       = QVK_Z_TEST};
        d.state     = &splash;
        d.count     = 6 * SPECKS;
        d.instances = static_cast<za::U32>(splashes);
        qvk_draw(cmd, &d);
        rainState.splashes = splashes;
    }
    if (timed)
    {
        qvk_query_end(cmd, rainState.timer);
    }
}

double gpuMs()
{
    rainState.askedAt = realtime;
    return rainState.gpuMs;
}

Count count(const glm::vec3& eye)
{
    Count                   out;
    const weather::Weather& w = weather::now();
    if (!weather::raining() || !rainmap::ready())
    {
        return out;
    }
    const glm::vec2 slope = rainmap::slope();
    const Sway      sway  = swayOf(w);
    const float     len   = za::clamp(vr_rain_length.value * w.length, 0.5f, 200.f);
    for (const Layer& l : LAYERS)
    {
        const Phase p     = phaseOf(l, w.speed);
        const Blown blown = blownNow(w, 2.f * l.radius);
        for (int i = 0; i < dropsOf(l, w); ++i)
        {
            const za::U32   id      = static_cast<za::U32>(i) * 2654435761u + l.seed;
            const glm::vec4 r       = rand4(id);
            const int       speedOf = i & 3;
            const float     lo      = eye.z - l.height * 0.4f;
            const float     z0      = (r.x - p.part[speedOf]) * l.height;
            const float     m       = za::floor((lo - z0) / l.height) + 1.f;
            const float     z       = z0 + m * l.height;
            const za::U32 cyc = static_cast<za::U32>(static_cast<int>(m) + static_cast<int>(p.whole[speedOf])) & 0xffffu;
            const glm::vec4 r2 = rand4(id ^ (cyc * 40503u + 77u));
            const float     B  = 2.f * l.radius;
            glm::vec2       xy = glm::vec2{r2.x, r2.y} * B - slope * z + sway.offset + blown.carried;
            xy                 = glm::vec2{eye.x + gmod(xy.x - eye.x + l.radius, B) - l.radius,
                                           eye.y + gmod(xy.y - eye.y + l.radius, B) - l.radius};
            rainmap::Fall f;
            if (!rainmap::fallAt(glm::vec3{xy, z}, f))
            {
                continue;
            }
            const float bottom = za::max(z, f.bottom), top = za::min(z + len * (0.75f + 0.5f * r2.z), f.top);
            if (top - bottom < 0.5f)
            {
                continue;
            }
            // (a gust's slant: both its ends in the rain, as the shader's)
            const glm::vec2 drift = (blown.slant + sway.slant) / CLASS_SPEED[speedOf];
            const glm::vec2 slant = slope + drift;
            const glm::vec3 low{xy - slant * (bottom - z), bottom}, high{xy - slant * (top - z), top};
            rainmap::Fall   end;
            if (drift != glm::vec2{0.f} && (!rainmap::fallAt(high, end) || top < end.bottom ||
                                            !rainmap::fallAt(low, end) || bottom < end.bottom - 1.f))
            {
                continue;
            }
            ++out.shown;
            out.lowest = za::min(out.lowest, bottom - f.bottom);
            // The world itself asked: the sky straight up along the fall, nothing in between. Blocked there, but open
            // in the middle of its cell: by a roof's edge or in a gap (a cell is all rained on or all dry).
            // (its lower end, up along the map's slant: one column; a blown one's may be up to 1 in that cell's rising ground)
            const float     lift = 0.3f + (drift != glm::vec2{0.f} ? za::max(0.f, end.bottom - bottom) : 0.f);
            const glm::vec3 at   = low + glm::vec3{-slope * lift, lift};
            const float     up   = f.top - 2.f - at.z;
            const auto      dry  = [&](const float dx, const float dy)
            {
                const glm::vec3 from = at + glm::vec3{dx, dy, 0.f};
                return worldtrace::line(from, from + glm::vec3{-slope * up, up}) < 1.f;
            };
            if (up > 0.f && dry(0.f, 0.f))
            {
                const glm::vec3 to = rainmap::cellMiddle(at) - at; // (where the map asked)
                // (half a unit round it too: a column that grazes a wall's plane)
                const bool deep = dry(to.x, to.y) && dry(to.x + 0.5f, to.y) && dry(to.x - 0.5f, to.y) &&
                                  dry(to.x, to.y + 0.5f) && dry(to.x, to.y - 0.5f);
                if (deep && out.wrong == 0)
                {
                    const glm::vec3 from = at + glm::vec3{to.x, to.y, 0.f};
                    out.wrongAt          = from;
                    out.wrongClear       = up * worldtrace::line(from, from + glm::vec3{-slope * up, up});
                    out.wrongTop         = f.top;
                    out.wrongBottom      = f.bottom;
                }
                ++(deep ? out.wrong : out.edge);
            }
        }
    }
    return out;
}

void registerCommands()
{
    Cmd_AddCommand("vr_rain_info", info_f);
}

} // namespace qvr::rain
