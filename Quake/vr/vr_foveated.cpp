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
glm::vec2 fovealCentre(int eye, const upscale::Lens& lens, int width, int height, bool& gazed)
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
    const glm::vec2 p = lens.centre + glm::vec2{d.x / -d.z, d.y / -d.z} * lens.pixelsPerTangent;
    if (p.x < 0.f || p.y < 0.f || p.x >= static_cast<float>(width) || p.y >= static_cast<float>(height))
    {
        return lens.centre;
    }
    gazed = true;
    return {(static_cast<float>(static_cast<int>(p.x) / tileX()) + 0.5f) * static_cast<float>(tileX()),
            (static_cast<float>(static_cast<int>(p.y) / tileY()) + 0.5f) * static_cast<float>(tileY())};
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
    pixels[0] = pixels[1] = pixels[2] = 0.0;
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
            texels[static_cast<za::SizeT>(ty) * tilesX + tx] = rate;
            pixels[rate] += static_cast<double>(x1 - x0) * (y1 - y0);
        }
    }
}

// The wanted foveation: 0 none. The PC's vr_foveated; on a headset by itself Quest Foveation's level (vr_xr_foveation),
// with or without the runtime's own map: 1 low to 3 high, 4 high with its centre lower.
[[nodiscard]] int level()
{
    if (!VR_Android())
    {
        return static_cast<int>(vr_foveated.value);
    }
    const int l = static_cast<int>(eyecheck::foveation());
    return l > 1 && rates.eased ? l - 1 : l;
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

// The angles (degrees from the view axis) within which the shading is full rate, and 2x2; 4x4 beyond.
void radii(float& inner, float& outer)
{
    // conservative, balanced, aggressive; the headset's low, medium, high, high (top)
    constexpr float presets[3][2] = {{45.f, 60.f}, {35.f, 50.f}, {25.f, 40.f}};
    constexpr float quest[4][2]   = {{45.f, 60.f}, {40.f, 55.f}, {35.f, 50.f}, {35.f, 50.f}};
    const float (&zones)[2] = VR_Android() ? quest[za::clamp(level(), 1, 4) - 1] : presets[za::clamp(level(), 1, 3) - 1];
    inner = vr_foveated_inner.value > 0.f ? vr_foveated_inner.value : zones[0];
    outer = vr_foveated_outer.value > 0.f ? vr_foveated_outer.value : zones[1];
    inner = za::clamp(inner, 5.f, 89.f);
    outer = za::clamp(outer, inner, 89.f);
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
    return za::tan(glm::radians((level() >= 4 ? highTop : 0.f) + za::clamp(vr_xr_foveation_offset.value, -30.f, 30.f)));
}

[[nodiscard]] bool sameLens(const upscale::Lens& a, const upscale::Lens& b)
{
    return a.centre == b.centre && a.pixelsPerTangent == b.pixelsPerTangent;
}

// One write at a new size or new gaze tile. The fixed centre costs no per-frame upload.
void fill(qvk_image texture, int layer, int eye, int width, int height, int samples, bool renewed, const qvk_rect* part = nullptr)
{
    auto& img  = rates.eye[eye];
    auto  lens = part ? upscale::lens(eye, part->w, part->h) : upscale::lens(eye, width, height);
    if (part) // (the image's first row is the top)
    {
        lens.centre = {static_cast<float>(part->x) + lens.centre.x, static_cast<float>(height - part->y) - lens.centre.y};
    }
    float inner{}, outer{};
    radii(inner, outer);
    bool gazed{};
    auto centre = part ? lens.centre : fovealCentre(eye, lens, width, height, gazed);
    if (!gazed)
    {
        centre.y += zonesUp() * lens.pixelsPerTangent.y * (part ? -1.f : 1.f); // (flipped: up is towards row 0)
    }
    const bool sameSetup = !renewed && img.texture.id == texture.id && img.width == width && img.height == height &&
                           img.samples == samples && sameLens(img.lens, lens) && img.inner == inner && img.outer == outer;
    if (sameSetup && img.centre == centre)
    {
        return;
    }
    const int  tw = tileX(), th = tileY();
    const int  nx = (width + tw - 1) / tw, ny = (height + th - 1) / th;
    const auto count  = static_cast<za::SizeT>(nx) * ny;
    auto&      texels = rates.texels;
    texels.resize(count);
    double pixels[3];
    computeRates(width, height, tw, th, lens, centre, inner, outer, texels.data(), pixels);
    // Keep the requested rings visible in the overlay. Vulkan clamps the final
    // combined rate for each pipeline's sample count (Rasterization, Fragment
    // Shading Rates). The square encodings are 0, 5 and 10.
    for (za::SizeT t = 0; t < count; ++t)
    {
        texels[t] *= 5;
    }
    qvk_image_write(texture, 0, layer, {0, 0, nx, ny}, texels.data(), nx);
    img = {width, height, samples, layer, lens, inner, outer, centre, texture};
    if (vr_foveated_debug.value != 0.f && !sameSetup)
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

qvk_image rateImage(int eye, int views, int width, int height, int allocatedWidth, int allocatedHeight, int samples)
{
    if (level() < 1 || !supported() || !(qvk_device()->rate2 & samples) || width <= 0 || height <= 0)
    {
        return {};
    }
    QVR_PROFILE("foveation");
    const int            tw = tileX(), th = tileY();
    auto&                image = views == 2 ? rates.both : rates.single[eye];
    const qvk_image_desc desc{.name   = "eye shading rate",
                              .format = QVK_R8UI,
                              .kind   = views == 2 ? QVK_2D_ARRAY : QVK_2D,
                              .width  = (allocatedWidth + tw - 1) / tw,
                              .height = (allocatedHeight + th - 1) / th,
                              .layers = views,
                              .use    = QVK_RATE};
    const bool           renewed = qvk_image_ensure(&image, &desc);
    for (int layer = 0; layer < views; ++layer)
    {
        fill(image, layer, eye + layer, width, height, samples, renewed);
    }
    return image;
}

qvk_image rateImageFlipped(int eye, int views, const qvk_rect& part, int width, int height, int samples)
{
    if (eye == 0)
    {
        ease();
    }
    if (level() < 1 || !supported() || !(qvk_device()->rate2 & samples) || part.w <= 0 || part.h <= 0)
    {
        return {};
    }
    QVR_PROFILE("foveation");
    auto&                image = views == 2 ? rates.both : rates.single[eye];
    const qvk_image_desc desc{.name   = "eye shading rate",
                              .format = QVK_R8UI,
                              .kind   = views == 2 ? QVK_2D_ARRAY : QVK_2D,
                              .width  = (width + tileX() - 1) / tileX(),
                              .height = (height + tileY() - 1) / tileY(),
                              .layers = views,
                              .use    = QVK_RATE};
    const bool           renewed = qvk_image_ensure(&image, &desc);
    for (int layer = 0; layer < views; ++layer)
    {
        fill(image, layer, eye + layer, width, height, samples, renewed, &part);
    }
    return image;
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
    const int       l = za::clamp(level, 0, 4);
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
    const bool  hasRates = level() >= 1 && img.texture.id && img.width == sceneWidth && img.height == sceneHeight;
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
          .HasRates  = hasRates ? 1 : 0,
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
    { return texels[static_cast<za::SizeT>(y / tile) * tiles + static_cast<za::SizeT>(x / tile)]; };
    const float tan30 = za::tan(glm::radians(30.f)) * 800.f;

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
        const glm::vec2 want = live.centre +
                               glm::vec2{za::tan(glm::radians(right)), za::tan(glm::radians(up))} * live.pixelsPerTangent;
        const float          was     = vr_foveated_gaze.value;
        bool                 gazed   = false;
        const Backend* const be      = backend();
        const bool           tracker = be && be->eyeTracking() == EyeTracking::Ready;
        Cvar_SetValueQuick(&vr_foveated_gaze, 0.f);
        const glm::vec2 off = fovealCentre(0, live, size, size, gazed);
        tally.check(!gazed && off == live.centre, name, "vr_foveated_gaze 0: the lens centre");
        Cvar_SetValueQuick(&vr_foveated_gaze, 1.f);
        const glm::vec2 on = fovealCentre(0, live, size, size, gazed);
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
        if (tracker)
        {
            tally.check(gazed && za::abs(on.x - want.x) <= static_cast<float>(tileX()) &&
                            za::abs(on.y - want.y) <= static_cast<float>(tileY()),
                        name,
                        "mock gaze: the centre follows it");
            tally.check(ZA_STRSTR(gazeStatus(), "your eyes") != nullptr, name, "the menu line says the eyes");
        }
        else
        {
            // (vr_mock_eye_tracking 0: the runtime offers none; the same frame's foveation, nothing restarted.)
            tally.check(!gazed && on == live.centre, name, "no eye tracker: the lens centre, the gaze ignored");
            tally.check(ZA_STRSTR(gazeStatus(), "no eye tracking") != nullptr, name, "the menu line says the lens centre");
        }
    }
    tally.verdict(name);
}

} // namespace qvr::foveated
