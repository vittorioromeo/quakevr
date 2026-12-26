#pragma once

// vr_glutil.hpp -- the offscreen targets every effect draws into (the effects' own, the panels' canvases, the in-world
// screens and boards), a pass into one, and the full-screen draw. See vr_glutil.cpp.

#include "q_defs.h"
#include "vk/qvk.h"
#include "vr_glutil_gl.hpp" // (for the files not yet ported: goes with the last of them)

#include "Zancle/String/String.hpp"

namespace qvr::gfx
{

// How a RenderTarget's image is made: one level, bilinear, clamped to its edges; or with mipmaps, trilinear.
struct RenderTargetFormat
{
    qvk_format  format{QVK_RGBA8};
    qvk_sampler sampler{QVK_LINEAR}; // (a shadow map's: with QVK_SHADOW)
    bool mipmaps{false}; // a whole mipmap chain (filtered trilinearly; rebuilt by its user: end2D, Shade::Screen's glow)
    bool stored{false};  // written by dispatches too (imageStore)
};

// An image drawn into, made for a size.
struct RenderTarget
{
    qvk_image image{};
    qvk_tex   tex{0}; // the image with its sampler, what a shader reads it by
    int       width{0};
    int       height{0};
    int       levels{1}; // its mipmap levels (RenderTargetFormat::mipmaps: more than 1)
    unsigned  fbo{0};    // (always 0: what the files not yet ported bind)

    // Made for width x height (kept when it already is, with as many levels and in the format), black and transparent at
    // first, `name` (a literal) the image's label and what it counts as (targetsMadeByName). False, and left as it was,
    // when the device has no images of that size (the caller warns). In any other case it can be drawn into and read.
    [[nodiscard]] bool ensure(int w, int h, const RenderTargetFormat& format, const char* name);
    void               destroy();
};

// A pass into level 0 of `target` in `stream`, for gfx:: and all else that draws into the open pass; R_EndPass ends it.
// `clear`: rgba, or a depth target's depth; nullptr when every pixel will be drawn (what was there is lost). Null when
// it can't begin (said): R_EndPass takes that too.
[[nodiscard]] qvk_cmd* beginTarget(const RenderTarget& target, qvk_stream stream, const char* name, const float* clear = nullptr);

// The full-screen triangle with `state`'s program and its whole block.
template <typename Block>
void fullscreen(qvk_cmd* c, const qvk_state& state, const Block& block, qvk_rect scissor = {})
{
    const qvk_draw_desc draw{.state = &state, .block = &block, .blocksize = sizeof(Block), .scissor = scissor, .count = 3};
    qvk_draw(c, &draw);
}

// How many times RenderTargets were (re)made so far (vr_memstats: steady in play, not a frame), and by name, as
// "name:count" words.
extern int               targetsMade;
[[nodiscard]] za::String targetsMadeByName();
void                     renderTargetTest(); // vr_rendertarget_test

} // namespace qvr::gfx
