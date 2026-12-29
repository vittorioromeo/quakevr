// vr_bloom.cpp -- see vr_bloom.hpp.

#include "vr_bloom.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "q_defs.h"
#include "vr_seat.hpp"
#include "cvar.h"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_glutil.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace qvr::bloom
{
namespace
{

// The chain: down[0] the bright pass at a quarter of the scene, down[1..2] an eighth and a sixteenth;
// up back up to an eighth, then the glow at a quarter, each the level below it spread out plus its own
// down level; mean: how much of the view glows, one texel (archive/ROUND22.md, "Cheaper bloom": a
// thirty-second level once, its weight now the sixteenth's).
constexpr int levels = 3;

struct Chain
{
    qvk_image down[levels]{};
    qvk_image up{};
    qvk_image mean{};
};

enum ChainOf // each keeps its size
{
    Eyes,
    Spectator, // the window's spectator camera (vr_window.cpp)
    ChainCount
};

struct Images
{
    Chain chains[ChainCount];
    // What the chains end in. An eye drawn alone has its own: the mirror may show either once both are drawn.
    qvk_image eyes[2]{};
    qvk_image spectator{};
    struct Flat
    {
        Chain     chain{};
        qvk_image glow{};
        uint64_t  used{};
    } flat[seat::maxSeats];
};

Images images; // seat-shared: images, drawn anew each view

// How much each level adds: the quarter a tight halo, the smaller ones a wide soft glow (the sixteenth 1 + 0.4: the
// thirty-second's that was).
constexpr float levelWeight[levels] = {0.5f, 0.8f, 1.4f};

constexpr const char* downNames[levels] = {"bloom bright", "bloom down 1", "bloom down 2"};

// The blur the last level takes for the eyes' one tap (VR_PostDraw), its side weight. The four
// taps' kernel (a texel's centre weighs 1/2 wherever the pixel lies in it, its neighbours the rest by distance) is
// matched closest, in squares, by a [0.2, 0.6, 0.2] blur followed by the bilinear tap.
constexpr float oneTapSoft = 0.2f;

[[nodiscard]] constexpr qvk_state fullscreenState(int program)
{
    return {.program = static_cast<uint16_t>(program), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
}

// Down to a quarter: 16 texels by four bilinear taps, keeping what is over the threshold.
constexpr qvk_state brightState = fullscreenState(QVK_BLOOM_BRIGHT);
// Half the size, dual-filter style (Bjorge, "Bandwidth-efficient rendering", SIGGRAPH 2015).
constexpr qvk_state downState = fullscreenState(QVK_BLOOM_DOWN);
// Twice the size, progressively (Jimenez, "Next generation post processing in Call of Duty: Advanced Warfare",
// SIGGRAPH 2014).
constexpr qvk_state upState = fullscreenState(QVK_BLOOM_UP);
// How much of the view glows: the brightest channel of the smallest level, averaged over an 8 x 8 grid of its drawn part.
constexpr qvk_state meanState = fullscreenState(QVK_BLOOM_MEAN);

// A level's image and its drawn part: the bottom left w x h of it (all of it but under dynamic resolution, whose eyes'
// targets, and so the chain, are allocated at its ceiling: stereo::ViewSize).
struct Level
{
    qvk_image image{};
    int       width = 0, height = 0;
    int       w = 0, h = 0;
};

// The drawn part's texels' centres in the level's uv (lo xy, hi xy): a tap clamped to them reads what clamp-to-edge
// read of the whole image when they were one.
void drawnPart(float out[4], const Level& l)
{
    const float tw = static_cast<float>(l.width), th = static_cast<float>(l.height);
    out[0] = 0.5f / tw;
    out[1] = 0.5f / th;
    out[2] = (static_cast<float>(l.w) - 0.5f) / tw;
    out[3] = (static_cast<float>(l.h) - 0.5f) / th;
}

[[nodiscard]] Level ensure(qvk_image& image, int width, int height, int layers, const char* name)
{
    const qvk_image_desc d{.name   = name,
                           .format = QVK_RG11B10F,
                           .kind   = QVK_2D_ARRAY,
                           .width  = width,
                           .height = height,
                           .layers = layers,
                           .use    = QVK_DRAWN | QVK_COPIED};
    qvk_image_ensure(&image, &d);
    return {image, width, height, width, height};
}

void destroy(qvk_image& image)
{
    if (image.id)
    {
        qvk_image_destroy(&image);
    }
}

void destroy(Chain& chain)
{
    for (qvk_image& image : chain.down)
    {
        destroy(image);
    }
    destroy(chain.up);
    destroy(chain.mean);
}

// The picture that glows: the bottom left w x h of an image of `layers` layers (the eyes in the pass).
struct Source
{
    qvk_tex         scene = 0; // (read bilinearly: the bright pass's four taps are the 4x4 block's)
    int             width = 0, height = 0;
    int             w = 0, h = 0;
    int             layers = 1;
    qvk_stream      stream = QVK_VIEWS;
    const r_view_t* view   = nullptr;
};

// `state`'s triangle over the drawn part of `to`, which nothing of an earlier frame is read from.
template <typename Block>
void pass(const Source& source, const Level& to, const char* name, const qvk_state& state, const Block& block)
{
    const qvk_pass p{.name  = name,
                     .color = {{.image = to.image, .load = QVK_DISCARD}},
                     .views = static_cast<uint8_t>(source.layers),
                     .area  = {0, 0, to.w, to.h}};
    const qvk_view none{};
    qvk_cmd* const c = R_BeginPass(source.stream, &p, 1, source.view);
    qvk_set_view(c, &none);
    gfx::fullscreen(c, state, block);
    R_EndPass(c);
}

// The chain's passes, with `strength`, into `glow` (a quarter of the scene's size, its drawn part a quarter of the
// scene's). False: too small to glow. The chain is made for the scene image's whole size (not made again as dynamic
// resolution's drawn part changes) and draws the drawn part's.
[[nodiscard]] bool run(Chain& chain, qvk_image& glow, const Source& source, float strength)
{
    if (strength <= 0.f || source.w < 128 || source.h < 128)
    {
        return false;
    }
    Level      down[levels], up[levels - 1];
    const auto drawn = [&source](Level level, int l)
    {
        level.w = za::max(1, source.w >> (2 + l));
        level.h = za::max(1, source.h >> (2 + l));
        return level;
    };
    for (int l = 0; l < levels; l++)
    {
        const int w = za::max(1, source.width >> (2 + l));
        const int h = za::max(1, source.height >> (2 + l));
        down[l]     = drawn(ensure(chain.down[l], w, h, source.layers, "vr bloom down"), l);
        if (l < levels - 1)
        {
            up[l] = drawn(ensure(l == 0 ? glow : chain.up, w, h, source.layers, "vr bloom up"), l);
        }
    }
    const Level  mean     = ensure(chain.mean, 1, 1, source.layers, "vr bloom mean");
    const Level& smallest = down[levels - 1];
    const float  spread   = za::clamp(vr_bloom_radius.value, 0.25f, 4.f);

    // (the scene's texels by their own size: its taps stay within the drawn part's quarters)
    pass(source,
         down[0],
         downNames[0],
         brightState,
         qvk_block_bloom_bright{.Params  = {za::clamp(vr_bloom_threshold.value, 0.f, 0.99f),
                                            0.f,
                                            1.f / source.width,
                                            1.f / source.height},
                                .Weights = {za::max(0.f, vr_bloom_white.value), za::max(0.f, vr_bloom_color.value)},
                                .Scene_  = source.scene});
    for (int l = 1; l < levels; l++)
    {
        const Level&         from = down[l - 1];
        qvk_block_bloom_down b{.Params  = {spread, 0.f, 1.f / from.width, 1.f / from.height},
                               .Source_ = qvk_sample(from.image, QVK_LINEAR)};
        drawnPart(b.Drawn, from);
        pass(source, down[l], downNames[l], downState, b);
    }
    pass(source,
         mean,
         "bloom mean",
         meanState,
         qvk_block_bloom_mean{.Params  = {static_cast<float>(smallest.w) / static_cast<float>(smallest.width),
                                          static_cast<float>(smallest.h) / static_cast<float>(smallest.height),
                                          0.f,
                                          0.f},
                              .Source_ = qvk_sample(smallest.image, QVK_LINEAR)});

    // The smallest level has no up level of its own: it comes in by its weight in the first up pass.
    for (int l = levels - 2; l >= 0; l--)
    {
        const bool   first   = l == levels - 2;
        const Level& smaller = first ? smallest : up[l + 1];
        const Level& own     = up[l];
        // Own's uv to Smaller's: own allocated / own drawn * smaller drawn / smaller allocated (1 when both are whole)
        const auto scale = [](int ownAllocated, int ownDrawn, int smallerDrawn, int smallerAllocated)
        {
            return static_cast<float>(
                (static_cast<double>(ownAllocated) * smallerDrawn) / (static_cast<double>(ownDrawn) * smallerAllocated));
        };
        qvk_block_bloom_up
            b{.Params = {spread, levelWeight[l], 1.f / smaller.width, 1.f / smaller.height},
              .Extra = {first ? levelWeight[levels - 1] : 1.f, l == 0 ? strength : 0.f, za::max(0.f, vr_bloom_adapt.value)},
              .SmallerScale = {scale(own.width, own.w, smaller.w, smaller.width),
                               scale(own.height, own.h, smaller.h, smaller.height)},
              .Soft         = l == 0 ? oneTapSoft : 0.f,
              .Smaller_     = qvk_sample(smaller.image, QVK_LINEAR),
              .Own_         = qvk_sample(down[l].image, QVK_LINEAR),
              .Mean_        = qvk_sample(mean.image, QVK_NEAREST)};
        drawnPart(b.SmallerDrawn, smaller);
        drawnPart(b.OwnDrawn, down[l]);
        pass(source, own, l == 0 ? "bloom up 0" : "bloom up 1", upState, b);
    }
    return true;
}

} // namespace

void make(r_view_t& v)
{
    v.bloom          = {};
    const bool watch = v.kind == R_VIEW_SPECTATOR;
    if ((!watch && v.kind != R_VIEW_EYE) || v.direct)
    {
        return;
    }
    QVR_GPU_PROFILE("bloom");
    qvk_image&                  glow = watch ? images.spectator : images.eyes[v.eyes == 2 ? 0 : v.eye & 1];
    const qvk_image_desc* const d    = qvk_image_info(v.composite);
    const Source                source{.scene  = qvk_sample(v.composite, QVK_LINEAR),
                                       .width  = d->width,
                                       .height = d->height,
                                       .w      = v.width,
                                       .h      = v.height,
                                       .layers = v.eyes,
                                       .stream = v.stream,
                                       .view   = &v};
    if (run(images.chains[watch ? Spectator : Eyes], glow, source, vr_bloom.value))
    {
        v.bloom = glow;
    }
}

glm::vec4 map(qvk_image glow, int width, int height)
{
    const qvk_image_desc* const d = qvk_image_info(glow);
    return stereo::viewUvMap(za::max(1, width >> 2), za::max(1, height >> 2), d->width, d->height);
}

qvk_image makeFlat(int seatIndex, qvk_tex scene, int width, int height, float strength)
{
    QVR_GPU_PROFILE("flat bloom");
    auto&        flat = images.flat[seatIndex];
    const Source source{.scene = scene, .width = width, .height = height, .w = width, .h = height};
    if (!run(flat.chain, flat.glow, source, strength))
        return {};
    flat.used = qvk_frame_number();
    return flat.glow;
}

void trimFlat(unsigned idle)
{
    for (auto& flat : images.flat)
    {
        if (flat.glow.id && flat.used + idle < qvk_frame_number())
        {
            destroy(flat.chain);
            destroy(flat.glow);
        }
    }
}

void releaseTargets()
{
    destroy(images.chains[Eyes]);
    destroy(images.chains[Spectator]);
    destroy(images.eyes[0]);
    destroy(images.eyes[1]);
    destroy(images.spectator);
}

} // namespace qvr::bloom

extern "C" void VR_Bloom_Between(r_view_t* v)
{
    if (!qvr::stereo::bloomAfterFinish(*v))
    {
        qvr::bloom::make(*v);
    }
}
