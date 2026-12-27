// vr_foveated.cpp -- see vr_foveated.hpp.

#include "vr_foveated.hpp"
#include <stdlib.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "cvar.h"
#include "qvk_programs.h"
#include "console.h"
#include "vr_device.hpp"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_mock.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include "vr_eyecheck.hpp"
#include "vr_dynres.hpp"
#include "host.h"
#include "tunables/vr_tunables_misc_f.hpp"
#include "vr_glutil.hpp"
#include "vr_profile.hpp"
#include "vr_upscale.hpp"
#include "vr_main.hpp"
#include "vr_testkit.hpp"
#include "vr_api_render.h"
#include "vr_api_fs.h"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
namespace qvr::foveated
{
namespace
{
struct Eye
{
    int           width{}, height{}, samples{}, layer{};
    upscale::Lens lens{};
    float         inner{}, outer{};
    glm::vec2     centre{};
    qvk_image     texture{};
    qvk_rect      part{}; // direct rendering uses the runtime image's tile grid
    bool          dispatched{};
};

struct RateCache
{
    Eye                       eye[2]{};
    qvk_image                 single[2]{}, both{};
    za::Vector<unsigned char> texels;
    bool                      eased{}; // vr_xr_foveation_dynamic: a level less now
    double                    roomSince{}, easeAfter{};
};
mem::Device<RateCache> rates;

int tileX()
{
    return za::max(qvk_device()->rate_width, 1);
}
int tileY()
{
    return za::max(qvk_device()->rate_height, 1);
}
// The full-rate centre of the eye's width x height image (pixels; row 0 the bottom): where the gaze meets it
// (vr_foveated_gaze, while the eye tracker tracks it; `gazed` true), the middle of its tile so the rates are remade
// only when it moves a tile; else (no tracker, a blink, a gaze off the image) the lens centre.
glm::vec2 fovealCentre(int eye, const upscale::Lens& lens, int width, int height, bool& gazed, const qvk_rect* part = nullptr)
{
    gazed                = false;
    const FrameState& fs = frameState();
    if (vr_foveated_gaze.value == 0.f || !fs.gaze.valid)
    {
        return lens.centre;
    }
    const glm::vec3 d = glm::inverse(fs.eyes[eye & 1].pose.orientation) * (fs.gaze.orientation * glm::vec3{0.f, 0.f, -1.f});
    if (d.z > -0.2f) // (over 78 degrees off the eye's axis)
    {
        return lens.centre;
    }
    // Check the gaze against the local view before mapping to the target's
    // tile grid. A direct view starts at the top of the runtime image.
    const glm::vec2 slope{d.x / -d.z, d.y / -d.z};
    const glm::vec2 p = lens.centre + slope * lens.pixelsPerTangent;
    if (!(p.x >= 0.f && p.y >= 0.f && p.x < static_cast<float>(part ? part->w : width) &&
          p.y < static_cast<float>(part ? part->h : height)))
    {
        return lens.centre;
    }
    gazed       = true;
    const int x = static_cast<int>(p.x) + (part ? part->x : 0);
    const int y = part ? height - part->y - 1 - static_cast<int>(p.y) : static_cast<int>(p.y);
    return {(static_cast<float>(x / tileX()) + 0.5f) * static_cast<float>(tileX()),
            (static_cast<float>(y / tileY()) + 0.5f) * static_cast<float>(tileY())};
}

// Each tw x th tile's rate (index into the palette) in a width x height image, from its point nearest `centre`: full
// rate within `inner` degrees of the view through `centre`, 2x2 to `outer`, 4x4 beyond. `pixels`: each rate's pixels.
// At the lens centre, the angle from the view axis (its tangent's length); elsewhere (the gaze's), the angle between
// the two directions.
void computeRates(int                  width,
                  int                  height,
                  int                  tw,
                  int                  th,
                  const upscale::Lens& lens,
                  glm::vec2            centre,
                  float                inner,
                  float                outer,
                  unsigned char*       texels,
                  double               pixels[3])
{
    const int       tilesX   = (width + tw - 1) / tw;
    const int       tilesY   = (height + th - 1) / th;
    const float     tanInner = za::tan(glm::radians(inner));
    const float     tanOuter = za::tan(glm::radians(outer));
    const float     cosInner = za::cos(glm::radians(inner));
    const float     cosOuter = za::cos(glm::radians(outer));
    const bool      atLens   = centre == lens.centre;
    const glm::vec3 axis     = glm::normalize(glm::vec3{(centre - lens.centre) / lens.pixelsPerTangent, 1.f});
    for (int ty = 0; ty < tilesY; ty++)
    {
        for (int tx = 0; tx < tilesX; tx++)
        {
            const float     x0 = static_cast<float>(tx * tw), y0 = static_cast<float>(ty * th);
            const float     x1 = za::min(x0 + tw, static_cast<float>(width));
            const float     y1 = za::min(y0 + th, static_cast<float>(height));
            const glm::vec2 nearest{za::clamp(centre.x, x0, x1), za::clamp(centre.y, y0, y1)};
            unsigned char   rate = 0;
            if (atLens)
            {
                const float t = glm::length((nearest - lens.centre) / lens.pixelsPerTangent);
                rate          = t < tanInner ? 0 : t < tanOuter ? 1 : 2;
            }
            else
            {
                const float c = glm::dot(axis,
                                         glm::normalize(glm::vec3{(nearest - lens.centre) / lens.pixelsPerTangent, 1.f}));
                rate = c > cosInner ? 0 : c > cosOuter ? 1 : 2;
            }
            // The square fragment sizes 1x1, 2x2 and 4x4 have Vulkan encodings 0, 5 and 10.
            texels[static_cast<za::SizeT>(ty) * tilesX + tx] = static_cast<unsigned char>(rate * 5);
        }
    }
    // Only the debug overlay and the tests need a histogram. Include partial tiles at the far edges.
    if (!pixels)
    {
        return;
    }
    pixels[0] = pixels[1] = pixels[2] = 0.0;
    for (int ty = 0; ty < tilesY; ty++)
    {
        for (int tx = 0; tx < tilesX; tx++)
        {
            const int rate = texels[static_cast<za::SizeT>(ty) * tilesX + tx] / 5;
            pixels[rate] += static_cast<double>(za::min(tw, width - tx * tw)) * za::min(th, height - ty * th);
        }
    }
}

// The wanted foveation: 0 none. The PC's vr_foveated; on a headset by itself Quest Foveation's level (vr_xr_foveation),
// with or without the runtime's own map: 1 low to 3 high, 4 high with its centre lower, 5 performance.
[[nodiscard]] int level()
{
    if (!VR_Android())
    {
        return static_cast<int>(vr_foveated.value);
    }
    const int l = static_cast<int>(eyecheck::foveation());
    if (!rates.eased || l <= 1)
    {
        return l;
    }
    return l == performanceLevel ? 3 : l - 1;
}

// vr_xr_foveation_dynamic: a level less while the GPU has room, as the runtime does with its own map: once dynamic
// resolution has been at its full scale for two seconds; back as soon as it drops, and then not again for ten.
void ease()
{
    if (!VR_Android() || vr_xr_foveation_dynamic.value == 0.f || vr_dynres.value == 0.f)
    {
        rates.eased     = false;
        rates.roomSince = realtime;
        return;
    }
    if (dynres::scale() < dynres::allocationScale() - 0.01f)
    {
        rates.easeAfter = rates.eased ? realtime + 10.0 : rates.easeAfter;
        rates.eased     = false;
        rates.roomSince = realtime;
    }
    else if (realtime - rates.roomSince > 2.0 && realtime > rates.easeAfter)
    {
        rates.eased = true;
    }
}

// Angles from the view axis in degrees, first at full rate, then at 2x2. Beyond that use 4x4.
struct Zones
{
    float inner, outer;
};

[[nodiscard]] Zones presetZones(bool headset, int wanted)
{
    constexpr Zones pc[] = {{45.f, 60.f}, {35.f, 50.f}, {25.f, 40.f}};
    // Low, Medium, High, High (Top) and Performance. Keep the same outer edge as High.
    constexpr Zones quest[performanceLevel] = {{45.f, 60.f}, {40.f, 55.f}, {35.f, 50.f}, {35.f, 50.f}, {30.f, 50.f}};
    return headset ? quest[za::clamp(wanted, 1, performanceLevel) - 1] : pc[za::clamp(wanted, 1, 3) - 1];
}

void radii(float& inner, float& outer)
{
    const Zones zones = presetZones(VR_Android(), level());
    inner             = vr_foveated_inner.value > 0.f ? vr_foveated_inner.value : zones.inner;
    outer             = vr_foveated_outer.value > 0.f ? vr_foveated_outer.value : zones.outer;
    inner             = za::clamp(inner, 5.f, 89.f);
    outer             = za::clamp(outer, inner, 89.f);
}

// A headset's zones moved up (vr_xr_foveation_offset, degrees) and, high (top), down: the top of the view reduced more.
// As a tangent.
[[nodiscard]] float zonesUp()
{
    if (!VR_Android())
    {
        return 0.f;
    }
    constexpr float highTop = -11.f;
    return za::tan(glm::radians((level() == 4 ? highTop : 0.f) + za::clamp(vr_xr_foveation_offset.value, -30.f, 30.f)));
}

[[nodiscard]] bool sameLens(const upscale::Lens& a, const upscale::Lens& b)
{
    return a.centre == b.centre && a.pixelsPerTangent == b.pixelsPerTangent;
}

// Regenerate the map when the gaze moves to a different tile. A fixed centre can reuse one map.
void dispatchRates(qvk_image texture, int layer, int width, int height, const upscale::Lens& lens, glm::vec2 centre, float inner, float outer)
{
    const int       tw = tileX(), th = tileY();
    const glm::vec3 axis = glm::normalize(glm::vec3{(centre - lens.centre) / lens.pixelsPerTangent, 1.f});
    const qvk_block_gaze_rates
        block{.SizeTile    = {width, height, tw, th},
              .Lens        = {lens.centre.x, lens.centre.y, lens.pixelsPerTangent.x, lens.pixelsPerTangent.y},
              .CentreRadii = {centre.x, centre.y, za::cos(glm::radians(inner)), za::cos(glm::radians(outer))},
              .Axis        = {axis.x, axis.y, axis.z},
              .EyeLayer    = layer};
    const qvk_bind_image    output{.slot = 0, .image = texture};
    const qvk_dispatch_desc d{.program   = QVK_GAZE_RATES,
                              .block     = &block,
                              .blocksize = sizeof(block),
                              .images    = &output,
                              .numimages = 1,
                              .x         = static_cast<za::U32>((width + 8 * tw - 1) / (8 * tw)),
                              .y         = static_cast<za::U32>((height + 8 * th - 1) / (8 * th)),
                              .z         = 1};
    qvk_dispatch(qvk_stream_cmd(QVK_BEFORE), &d);
}

// One write at a new size or new gaze tile. The fixed centre costs no per-frame upload.
void fill(qvk_image texture, int layer, int eye, int width, int height, int samples, bool renewed, const qvk_rect* part = nullptr)
{
    auto& img  = rates.eye[eye];
    auto  lens = part ? upscale::lens(eye, part->w, part->h) : upscale::lens(eye, width, height);
    float inner{}, outer{};
    radii(inner, outer);
    bool gazed{};
    auto centre = fovealCentre(eye, lens, width, height, gazed, part);
    if (part)
    {
        lens.centre = {static_cast<float>(part->x) + lens.centre.x, static_cast<float>(height - part->y) - lens.centre.y};
        if (!gazed)
        {
            centre = lens.centre;
        }
    }
    if (!gazed)
    {
        centre.y += zonesUp() * lens.pixelsPerTangent.y * (part ? -1.f : 1.f); // (flipped: up is towards row 0)
    }
    const qvk_rect area  = part ? *part : qvk_rect{};
    const bool samePart  = img.part.x == area.x && img.part.y == area.y && img.part.w == area.w && img.part.h == area.h;
    const bool sameSetup = samePart && !renewed && img.texture.id == texture.id && img.width == width &&
                           img.height == height && img.samples == samples && sameLens(img.lens, lens) &&
                           img.inner == inner && img.outer == outer;
    if (sameSetup && img.centre == centre)
    {
        return;
    }
    const bool report = vr_foveated_debug.value != 0.f && !sameSetup;
    img               = {width, height, samples, layer, lens, inner, outer, centre, texture, area};
    if (gazed && (qvk_image_info(texture)->use & QVK_STORED) && !report && centre != lens.centre)
    {
        dispatchRates(texture, layer, width, height, lens, centre, inner, outer);
        img.dispatched = true;
        return;
    }
    const int  tw = tileX(), th = tileY();
    const int  nx = (width + tw - 1) / tw, ny = (height + th - 1) / th;
    const auto count  = static_cast<za::SizeT>(nx) * ny;
    auto&      texels = rates.texels;
    texels.resize(count);
    double pixels[3];
    computeRates(width, height, tw, th, lens, centre, inner, outer, texels.data(), report ? pixels : nullptr);
    qvk_image_write(texture, 0, layer, {0, 0, nx, ny}, texels.data(), nx);
    if (report)
    {
        if (!(qvk_device()->rate4 & samples))
        {
            Con_Printf("VR: device clamps the outer ring at %dx MSAA\n", samples);
        }
        const double pct = 100.0 / (static_cast<double>(width) * height);
        Con_Printf("VR: foveated %c eye %dx%d, %dx%d tiles, full rate within %.0f deg, 2x2 to %.0f: 1x1 %.0f%%, 2x2 %.0f%%, 4x4 %.0f%% of the pixels; %.0f%% requested shading\n",
                   eye ? 'R' : 'L',
                   width,
                   height,
                   tw,
                   th,
                   inner,
                   outer,
                   pixels[0] * pct,
                   pixels[1] * pct,
                   pixels[2] * pct,
                   (pixels[0] + pixels[1] / 4.0 + pixels[2] / 16.0) * pct);
    }
}
} // namespace

bool supported()
{
    const auto& d = *qvk_device();
    return d.rate_image && d.rate2 != 0;
}

bool layered(int samples)
{
    return !supported() || level() < 1 || !(qvk_device()->rate2 & samples) || qvk_device()->layered_rate;
}

static qvk_image buildRates(
    int             eye,
    int             views,
    int             width,
    int             height,
    int             allocatedWidth,
    int             allocatedHeight,
    int             samples,
    const qvk_rect* part)
{
    if (level() < 1 || !supported() || !(qvk_device()->rate2 & samples) || width <= 0 || height <= 0)
    {
        return {};
    }
    QVR_PROFILE("foveation");
    const int            tw = tileX(), th = tileY();
    auto&                image = views == 2 ? rates.both : rates.single[eye];
    const bool           gpu   = qvk_device()->rate_storage;
    const qvk_image_desc desc{.name   = "eye shading rate",
                              .format = QVK_R8UI,
                              .kind   = gpu || views == 2 ? QVK_2D_ARRAY : QVK_2D,
                              .width  = (allocatedWidth + tw - 1) / tw,
                              .height = (allocatedHeight + th - 1) / th,
                              .layers = views,
                              .use    = QVK_RATE | (gpu ? QVK_STORED : 0u)};
    const bool           renewed = qvk_image_ensure(&image, &desc);
    for (int layer = 0; layer < views; ++layer)
    {
        fill(image, layer, eye + layer, width, height, samples, renewed, part);
    }
    return image;
}

qvk_image rateImage(int eye, int views, int width, int height, int allocatedWidth, int allocatedHeight, int samples)
{
    if (eye == 0)
    {
        ease();
    }
    return buildRates(eye, views, width, height, allocatedWidth, allocatedHeight, samples, nullptr);
}

qvk_image rateImageFlipped(int eye, int views, const qvk_rect& part, int width, int height, int samples)
{
    if (eye == 0)
    {
        ease();
    }
    if (part.w <= 0 || part.h <= 0)
    {
        return {};
    }
    return buildRates(eye, views, width, height, width, height, samples, &part);
}

void release()
{
    qvk_image_destroy(&rates.both);
    for (auto& i : rates.single)
    {
        qvk_image_destroy(&i);
    }
    for (auto& eye : rates.eye)
    {
        eye = {};
    }
}

DensityZones runtimeZones(int level, float offsetDegrees)
{
    // Modelled on Meta's level pictures and qfov4's Quest 3 traces (min density 0.25 at every level; Low and Medium
    // reduce the edges and corners, High from about two thirds out): full within sqrt(2 + area) / gain of the centre,
    // half (2x1) to sqrt(4 + area) / gain, a quarter (2x2) beyond. High (Top, questfovmusic): High's pattern with its
    // centre lower (Meta's picture: the top reduced more), as the shift: about 45 degrees to the drawn part's edge.
    constexpr float gains[]       = {0.f, 1.3f, 1.6f, 2.f, 2.f};
    constexpr float highTopShift  = -0.25f;
    constexpr float degreesToEdge = 45.f;
    DensityZones    z;
    const int       l = za::clamp(runtimeLevel(level), 0, 4);
    z.gain            = gains[l];
    z.focalY          = (l == 4 ? highTopShift : 0.f) + za::clamp(offsetDegrees, -30.f, 30.f) / degreesToEdge;
    return z;
}

void drawDebug(qvk_cmd* c, int eye, int width, int height, int sceneWidth, int sceneHeight, const DensityZones& quest)
{
    if (vr_foveated_debug.value == 0.f)
    {
        return;
    }
    const auto& img      = rates.eye[eye];
    const bool  direct   = img.part.h > 0;
    const bool  fits     = direct ? img.part.w == width && img.part.h == height
                                  : img.width == sceneWidth && img.height == sceneHeight;
    const bool  hasRates = level() >= 1 && img.texture.id && fits;
    const auto  lens     = upscale::lens(eye, width, height);
    const bool  ring     = vr_upscale.value >= 1.f && upscale::radiusTangent() > 0.f;
    if (!hasRates && !ring && quest.gain <= 0.f)
    {
        return;
    }
    const qvk_view_of part{.layer = img.layer, .layers = 1};
    const qvk_block_foveated_debug
        b{.Map = {static_cast<float>(sceneWidth) / width, static_cast<float>(sceneHeight) / height, 1.f / tileX(), 1.f / tileY()},
          .Lens      = {lens.centre.x, lens.centre.y, 1.f / lens.pixelsPerTangent.x, 1.f / lens.pixelsPerTangent.y},
          .Quest     = {quest.focalX, quest.focalY, quest.gain, quest.area},
          .Ring      = {ring ? upscale::radiusTangent() : 0.f, 1.5f / lens.pixelsPerTangent.x},
          .SceneSize = {static_cast<float>(sceneWidth), static_cast<float>(sceneHeight)},
          .HasRates  = hasRates ? (direct ? 2 : 1) : 0,
          .Rates_    = hasRates ? qvk_sample_part(img.texture, QVK_NEAREST, &part) : 0u};
    constexpr qvk_state state{.program = QVK_FOVEATED_DEBUG, .vertex = QVK_V_NONE, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE};
    gfx::fullscreen(c, state, b);
}
const char* gazeStatus()
{
    if (level() == 0)
    {
        return "Foveation: off";
    }
    if (!supported() && qvk_device()->name[0] && !qvk_device()->tiler)
    {
        return "Foveation: fragment shading rate unavailable";
    }
    const Backend* const be = backend();
    if (!be)
    {
        return "Foveation centre: shown in VR";
    }
    if (vr_foveated_gaze.value == 0.f)
    {
        return "Foveation centre: the lens centre (eye tracking off)";
    }
    switch (be->eyeTracking())
    {
        case EyeTracking::NotOffered:
            return "Foveation centre: the lens centre (no eye tracking in this headset)";
        case EyeTracking::NotAsked:
            return "Foveation centre: the lens centre (eye tracking from the next VR start)";
        case EyeTracking::NoTracker:
            return "Foveation centre: the lens centre (no eye tracker shared with the PC)";
        case EyeTracking::Ready:
            break;
    }
    return frameState().gaze.valid ? "Foveation centre: your eyes (eye tracking)"
                                   : "Foveation centre: the lens centre (your eyes not tracked now)";
}

void gazeTest_f()
{
    constexpr const char* name = "vr_foveated_gaze_test";
    testkit::Tally        tally;
    // A 1600x1600 eye of 90 degrees (800 pixels a tangent), 16x16 tiles, full rate within 25 degrees, 2x2 to 40.
    constexpr int size = 1600, tile = 16, tiles = size / tile;
    upscale::Lens lens;
    lens.centre           = {800.f, 800.f};
    lens.pixelsPerTangent = {800.f, 800.f};
    za::Vector<unsigned char> texels(static_cast<za::SizeT>(tiles) * tiles);
    double                    pixels[3];
    auto                      rateAt = [&](float x, float y)
    { return texels[static_cast<za::SizeT>(y / tile) * tiles + static_cast<za::SizeT>(x / tile)] / 5; };
    const float tan30 = za::tan(glm::radians(30.f)) * 800.f;

    const Zones performance = presetZones(true, performanceLevel);
    computeRates(size, size, tile, tile, lens, lens.centre, performance.inner, performance.outer, texels.data(), pixels);
    tally.check(rateAt(800.f + tan30, 800.f) == 0 && rateAt(1400.f, 800.f) == 1 && rateAt(1584.f, 1584.f) == 2,
                name,
                "Performance keeps the central 30 degrees sharp and reduces the outer two zones");
    const auto fallback = runtimeZones(performanceLevel, 0.f);
    const auto high     = runtimeZones(3, 0.f);
    tally.check(fallback.gain == high.gain && fallback.focalY == high.focalY && runtimeLevel(performanceLevel) == 3,
                name,
                "Performance falls back to High on a runtime density map");

    // At the lens centre (no gaze): the rates as ever, from the view axis.
    computeRates(size, size, tile, tile, lens, lens.centre, 25.f, 40.f, texels.data(), pixels);
    tally.check(rateAt(800.f, 800.f) == 0, name, "lens centre: full rate in the middle");
    tally.check(rateAt(800.f + tan30, 800.f) == 1, name, "lens centre: 2x2 at 30 degrees");
    tally.check(rateAt(1.f, 1.f) == 2, name, "lens centre: 4x4 in the corner");
    const double centred = pixels[0];

    // The gaze 30 degrees right: full rate there, 2x2 in the middle (30 degrees off), 4x4 30 degrees left (60 off).
    computeRates(size, size, tile, tile, lens, {800.f + tan30, 800.f}, 25.f, 40.f, texels.data(), pixels);
    tally.check(rateAt(800.f + tan30, 800.f) == 0, name, "gaze right: full rate at the gaze");
    tally.check(rateAt(800.f, 800.f) == 1, name, "gaze right: 2x2 in the middle");
    tally.check(rateAt(800.f - tan30, 800.f) == 2, name, "gaze right: 4x4 opposite");
    tally.check(rateAt(800.f + tan30, 800.f + tan30) == 1 || rateAt(800.f + tan30, 800.f + tan30) == 0,
                name,
                "gaze right: not 4x4 just above it");
    Con_Printf("%s: full-rate pixels %.0f%% at the lens centre, %.0f%% with the gaze 30 degrees right\n",
               name,
               100.0 * centred / (size * size),
               100.0 * pixels[0] / (size * size));

    // The live gaze (the mock's vr_mock_gaze "right up"): the centre where it meets the eye's image, within a tile.
    if (vr_mock_gaze.string[0])
    {
        char*               end   = nullptr;
        const float         right = strtof(vr_mock_gaze.string, &end);
        const float         up    = end ? strtof(end, nullptr) : 0.f;
        const upscale::Lens live  = upscale::lens(0, size, size);
        // The mock pitches first, then yaws. Yaw shortens the forward component by cos(right).
        const float     yawCos = za::cos(glm::radians(right));
        const float     depth  = yawCos * za::cos(glm::radians(up));
        const glm::vec2 slope{za::tan(glm::radians(right)), depth >= 0.2f ? za::tan(glm::radians(up)) / yawCos : 0.f};
        const glm::vec2 want    = live.centre + slope * live.pixelsPerTangent;
        const bool      inView  = depth >= 0.2f && want.x >= 0.f && want.x < size && want.y >= 0.f && want.y < size;
        const float     was     = vr_foveated_gaze.value;
        bool            gazed   = false;
        const Backend* const be = backend();
        const bool           tracker = be && be->eyeTracking() == EyeTracking::Ready;
        Cvar_SetValueQuick(&vr_foveated_gaze, 0.f);
        const glm::vec2 off = fovealCentre(0, live, size, size, gazed);
        tally.check(!gazed && off == live.centre, name, "vr_foveated_gaze 0: the lens centre");
        Cvar_SetValueQuick(&vr_foveated_gaze, 1.f);
        const glm::vec2 on = fovealCentre(0, live, size, size, gazed);
        const qvk_rect  part{3, 5, size, size};
        bool            flippedGaze{};
        const auto      flipped = fovealCentre(0, live, size + 8, size + 16, flippedGaze, &part);
        tally.check(flippedGaze == gazed, name, "direct gaze uses the visible eye bounds");
        Cvar_SetValueQuick(&vr_foveated_gaze, was);
        Con_Printf("%s: mock gaze %s: centre %.0f %.0f (want %.0f %.0f; the lens's %.0f %.0f)\n",
                   name,
                   vr_mock_gaze.string,
                   on.x,
                   on.y,
                   want.x,
                   want.y,
                   live.centre.x,
                   live.centre.y);
        Con_Printf("%s: eye tracker %d, status \"%s\"\n", name, tracker ? 1 : 0, gazeStatus());
        if (tracker && !inView)
        {
            tally.check(!gazed && on == live.centre, name, "mock gaze outside the view uses the lens centre");
        }
        else if (tracker)
        {
            tally.check(gazed && za::abs(on.x - want.x) <= static_cast<float>(tileX()) &&
                            za::abs(on.y - want.y) <= static_cast<float>(tileY()),
                        name,
                        "mock gaze: the centre follows it");
            tally.check(flippedGaze && za::abs(flipped.x - (3.f + want.x)) <= static_cast<float>(tileX()) &&
                            za::abs(flipped.y - (size + 11.f - want.y)) <= static_cast<float>(tileY()),
                        name,
                        "direct gaze follows the flipped, offset viewport");
            tally.check(ZA_STRSTR(gazeStatus(), "your eyes") != nullptr, name, "the menu line says the eyes");
        }
        else
        {
            // (vr_mock_eye_tracking 0: the runtime offers none; the same frame's foveation, nothing restarted.)
            tally.check(!gazed && on == live.centre, name, "no eye tracker: the lens centre, the gaze ignored");
            tally.check(ZA_STRSTR(gazeStatus(), "no eye tracking") != nullptr, name, "the menu line says the lens centre");
        }
    }
    // Only the explicit test reads back the maps. A single-pass frame shares one image between eyes.
    if (vr_mock_gaze.string[0] && level() > 0 && supported() && qvk_device()->rate_storage)
    {
        int compared = 0, dispatched = 0;
        for (int eye = 0; eye < 2; ++eye)
        {
            const Eye& map = rates.eye[eye];
            if (!map.texture.id || !(qvk_image_info(map.texture)->use & QVK_STORED))
            {
                continue;
            }
            ++compared;
            dispatched += map.dispatched;
            const int                 nx = (map.width + tileX() - 1) / tileX();
            const int                 ny = (map.height + tileY() - 1) / tileY();
            za::Vector<unsigned char> expected(static_cast<za::SizeT>(nx) * ny);
            za::Vector<unsigned char> actual(expected.size());
            computeRates(map.width, map.height, tileX(), tileY(), map.lens, map.centre, map.inner, map.outer, expected.data(), nullptr);
            const bool read = qvk_read(map.texture, 0, map.layer, {0, 0, nx, ny}, QVK_R8UI, actual.data());
            const bool same = read && ZA_MEMCMP(actual.data(), expected.data(), expected.size()) == 0;
            if (read && !same)
            {
                int i = 0;
                while (actual[i] == expected[i])
                {
                    ++i;
                }
                Con_Printf("%s: eye %d tile %d %d gave %d, expected %d\n", name, eye, i % nx, i / nx, actual[i], expected[i]);
            }
            tally.check(same, name, "the submitted eye map matches the CPU tile classifier");
            if (vr_foveated_debug.value == 0.f && vr_foveated_gaze.value != 0.f)
            {
                bool        gazed{};
                const auto* part   = map.part.h > 0 ? &map.part : nullptr;
                const auto  lens   = part ? upscale::lens(eye, part->w, part->h) : map.lens;
                const auto  centre = fovealCentre(eye, lens, map.width, map.height, gazed, part);
                if (gazed && centre != map.lens.centre)
                {
                    tally.check(map.dispatched && centre == map.centre, name, "the GPU drew the tracked gaze map");
                }
            }
        }
        tally.check(compared == 2, name, "read the submitted maps for both eyes");
        Con_Printf("%s: %d maps checked, %d generated on the GPU\n", name, compared, dispatched);
    }
    tally.verdict(name);
}

} // namespace qvr::foveated
