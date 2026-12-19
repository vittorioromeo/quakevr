#include "q_types.h"
#include "vr_alloccount.h"
// vr_normalmaps.cpp -- the normal maps Quake VR makes for the world's textures and the models' skins (vr_normalmaps;
// gl_texmgr.c's TexMgr_LoadNormalMap makes them textures): from a texture's shading or a skin's colours, with the heights
// parallax mapping walks (vr_parallax), an authored map's heights, and a skin's islands; and coverage-preserving mipmaps
// for alpha-tested textures (vr_alpha_coverage). Engine-style code, kept out of gl_texmgr.c (docs/vr-port/IRONWAIL_DIFF.md);
// the texture manager calls VR_NormalMapMipSize, VR_MakeNormalMap, VR_AlphaCoverage and VR_AlphaCoverageMip.

#include "vr_diskcache.hpp"
#include "q_defs.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "console.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tanh.hpp"
#include "image.h"
#include "vr_engine_render.hpp"
#include "vr_jobs.hpp"
#include "vr_tracy.h"

#include "cvars/vr_cvars_misc_l.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_runtime.h"
#include "vr_api_render.h"

#include <limits.h>
#include <stdlib.h>

#define NORMALMAP_MAXSIZE \
    256 // made ones: the bumps a dynamic light shows need no more (and a 512 texture's would take 1.4 MB)
#define NORMALMAP_TEXELS 2   // made ones: at most 2 texels a unit (a replacement's finer grain is noise as bumps)
#define NORMALMAP_DEPTH  4.f // units deep a texture's shading from black to white is, at vr_normalmap_strength 1
#define NORMALMAP_MEAN \
    0.35f // the brightness of a texture NORMALMAP_DEPTH is for (relative: dark ones twice as deep at most)
#define HEIGHT_LOW      0.02f // made heights (vr_parallax): the share of a texture's texels at the deepest,
#define HEIGHT_HIGH     0.98f // and below the surface's top
#define HEIGHT_MINRANGE 0.2f  // a flatter texture's shading isn't stretched to the whole depth (its grain would)
#define HEIGHT_RIM \
    2 // made heights of a skin with islands (VR_SetHeightMask): texels over which they rise to the top at an island's edge
static const byte*  heightmask; // VR_SetHeightMask
static int          heightmask_width, heightmask_height;
static const float* heightmask_corners; // VR_SetHeightMaskLazy: made from these when first needed
static int          heightmask_numtris;
static byte* (*heightmask_make)(const float* corners, int numtris, int w, int h);
static byte* heightmask_made; // (malloc'd)
static void  TexMgr_EnsureHeightMask(void);

// The islands a made normal map reads (TexMgr_DilateIslands, TexMgr_ShadingToHeights, TexMgr_SkinToNormals): the
// current ones (the globals above, main thread), or a skin job's own copy (VR_SkinNormalsPost: any thread).
struct MaskView
{
    const byte* mask;
    int         width, height;
};
static MaskView TexMgr_CurrentMask(void)
{
    return {heightmask, heightmask_width, heightmask_height};
}

// What TexMgr_SkinToNormals worked out, printed by the main thread (developer 1) where it was made or committed.
struct SkinNormalStats
{
    float  relief, k, noise;
    double ms, colourMs, formMs;
    int    width, height;
    bool   made;
};
static void TexMgr_PrintSkinStats(const SkinNormalStats& st)
{
    if (!st.made)
        return;
    Con_DPrintf("skin normal map %d x %d: relief 90%% %.2f times %.2f (noise %.4f)\n",
                st.width,
                st.height,
                st.relief,
                st.k,
                st.noise);
    Con_DPrintf(
        "skin normal map %d x %d made in %.1f ms (colours %.1f edges, forms and heights %.1f)"
        "\n",
        st.width,
        st.height,
        st.ms,
        st.colourMs,
        st.formMs);
}

// The made normal maps' passes over their texels shared out on the game's pool, rows (or columns) in chunks: each
// texel written by one chunk only, from what the pass before left, so the same numbers as on one thread (a skin's are
// 3-4 ms each on one: every new model's skins at a map's first load, until the cache has them). Small images stay on
// the calling thread (the split would cost more than it saves).
static qvr::jobs::Site normalmapSite{"normal maps made"};

template <typename F>
static void TexMgr_ForRows(int count, int texels, F&& f)
{
    qvr::jobs::parallelFor(normalmapSite,
                           (za::SizeT)q_max(count, 0),
                           8,
                           [&f](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; i++)
            f((int)i);
    },
                           texels >= 64 * 64);
}


/*
================
TexMgr_ShadingToNormals -- a texture's shading made a normal map (DarkPlaces' r_shadow_bumpscale_basetexture):
its luminance taken for height, bumps from its Sobel gradient; `scale` is how deep a step from black to white is, in
texels, for a texture of average brightness (NORMALMAP_MEAN; darker ones deeper). The texture tiles: the edges wrap
round. Tangent space: x along the texture's s, y up its rows (green up). With `heights`, alpha is the height parallax
mapping walks (TexMgr_ShadingToHeights), `texelsperunit` how fine the texture is in the world; else 255.
================
*/
static void TexMgr_ShadingToHeights(
    const MaskView& hm,
    const float*    lum,
    float*          h,
    int             width,
    int             height,
    float           texelsperunit,
    float*          scratch = NULL);

/*
================
TexMgr_DilateIslands -- a skin's luminance outside its islands (VR_SetHeightMask) replaced by the islands'
own, grown out a texel at a time (DILATE_TEXELS), so that the bumps and heights made from it have no edge at a seam:
the skin's background (often black) or another part of it beside an island would make a ridge along the model's
seams, which the bumps on the model's own light (vr_normalmap_models) would show as bright and dark lines.
================
*/
#define DILATE_TEXELS 4

// `scratch`: 3 w h floats of the caller's (any thread), or NULL: the hunk's (the main thread).
static void TexMgr_DilateIslands(const MaskView& hm, float* lum, int width, int height, float* scratch = NULL)
{
    int    x, y, pass, mark = scratch ? 0 : Hunk_LowMark();
    byte*  in   = scratch ? (byte*)scratch : (byte*)Hunk_Alloc(width * height);
    byte*  next = scratch ? (byte*)(scratch + width * height) : (byte*)Hunk_Alloc(width * height);
    float* src  = scratch ? scratch + 2 * width * height : (float*)Hunk_Alloc(width * height * sizeof(float));

    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            in[y * width + x] = hm.mask[(y * hm.height / height) * hm.width + x * hm.width / width] != 0;
    for (pass = 0; pass < DILATE_TEXELS * q_max(1, width / hm.width); pass++)
    {
        ZA_MEMCPY(src, lum, width * height * sizeof(float));
        ZA_MEMCPY(next, in, width * height);
        TexMgr_ForRows(height,
                       width * height,
                       [&](int y)
        {
            for (int x = 0; x < width; x++)
            {
                int   dx, dy, count = 0;
                float sum = 0.f;
                if (in[y * width + x])
                    continue;
                for (dy = -1; dy <= 1; dy++)
                    for (dx = -1; dx <= 1; dx++)
                    {
                        int i = ((y + dy + height) % height) * width + (x + dx + width) % width;
                        if (in[i])
                        {
                            sum += src[i];
                            count++;
                        }
                    }
                if (count)
                {
                    lum[y * width + x]  = sum / count;
                    next[y * width + x] = 1;
                }
            }
        });
        ZA_MEMCPY(in, next, width * height);
    }
    if (!scratch)
        Hunk_FreeToLowMark(mark);
}

// `hm`: the islands (none for the world's textures); `scratch`: SHADING_SCRATCH w h floats of the caller's (any thread:
// a world texture's normal map made on a job, VR_SkinNormalsPost), or NULL: the hunk's (the main thread).
#define SHADING_SCRATCH 5
static void TexMgr_ShadingToNormals(
    const MaskView& hm,
    byte*           data,
    int             width,
    int             height,
    float           scale,
    qboolean        heights,
    float           texelsperunit,
    float*          scratch = NULL)
{
    int    x, y, mark;
    float *lum, *h = NULL, mean = 0.f;

    if (width < 1 || height < 1)
        return;
    mark = scratch ? 0 : Hunk_LowMark();
    lum  = scratch ? scratch : (float*)Hunk_Alloc(width * height * sizeof(float));
    for (x = 0; x < width * height; x++)
    {
        lum[x] = (data[x * 4 + 0] * 0.299f + data[x * 4 + 1] * 0.587f + data[x * 4 + 2] * 0.114f) * (1.f / 255.f);
        mean += lum[x];
    }
    if (hm.mask)
        TexMgr_DilateIslands(hm, lum, width, height, scratch ? scratch + 2 * width * height : NULL);
    if (heights)
    {
        h = scratch ? scratch + width * height : (float*)Hunk_Alloc(width * height * sizeof(float));
        TexMgr_ShadingToHeights(hm, lum, h, width, height, texelsperunit, scratch ? scratch + 2 * width * height : NULL);
    }
    // Shading relative to the texture's own brightness: Quake's dark textures as bumpy as bright ones.
    mean /= (float)(width * height);
    scale *= CLAMP(0.75f, NORMALMAP_MEAN / q_max(mean, 1e-3f), 2.f);

    for (y = 0; y < height; y++)
    {
        const float* up   = lum + ((y + height - 1) % height) * width;
        const float* mid  = lum + y * width;
        const float* down = lum + ((y + 1) % height) * width;
        for (x = 0; x < width; x++)
        {
            int   l = (x + width - 1) % width, r = (x + 1) % width;
            float gx = (up[r] + 2.f * mid[r] + down[r]) - (up[l] + 2.f * mid[l] + down[l]); // 8 x d(height)/ds
            float gy = (down[l] + 2.f * down[x] + down[r]) - (up[l] + 2.f * up[x] + up[r]); // 8 x d(height)/dt, rows down
            float n[3], len;
            byte* out = data + (y * width + x) * 4;
            n[0]      = -gx * (scale / 8.f);
            n[1]      = gy * (scale / 8.f); // green up: against the rows
            n[2]      = 1.f;
            len       = 1.f / ZA_MATH_SQRTF(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
            out[0]    = (byte)CLAMP(0, (int)((n[0] * len * 0.5f + 0.5f) * 255.f + 0.5f), 255);
            out[1]    = (byte)CLAMP(0, (int)((n[1] * len * 0.5f + 0.5f) * 255.f + 0.5f), 255);
            out[2]    = (byte)CLAMP(0, (int)((n[2] * len * 0.5f + 0.5f) * 255.f + 0.5f), 255);
            out[3]    = h ? (byte)CLAMP(0, (int)(h[y * width + x] * 255.f + 0.5f), 255) : 255;
        }
    }
    if (!scratch)
        Hunk_FreeToLowMark(mark);
}

/*
================
TexMgr_ShadingToHeights -- the heights parallax mapping (vr_parallax) walks, from a texture's luminance `lum`:
darker is deeper, as with the bumps. Blurred a little first (1 2 1 across and down, twice on a texture finer than a
texel a unit: about a unit either side), so that its grain doesn't make spikes; then stretched to the texture's own
range, HEIGHT_LOW of its texels at the bottom and 1 - HEIGHT_HIGH at the top, the surface (1). A flat texture's range
is taken as HEIGHT_MINRANGE at least: shallower. The texture tiles: the edges wrap round.
================
*/
// `scratch`: w h floats of the caller's (any thread), or NULL: the hunk's (the main thread).
static void TexMgr_ShadingToHeights(const MaskView& hm, const float* lum, float* h, int width, int height, float texelsperunit, float* scratch)
{
    int    i, pass, passes, mark, count = width * height;
    int    histogram[256], seen;
    float *tmp, lo, hi, range;

    mark = scratch ? 0 : Hunk_LowMark();
    tmp  = scratch ? scratch : (float*)Hunk_Alloc(count * sizeof(float));
    ZA_MEMCPY(h, lum, count * sizeof(float));
    passes = texelsperunit > 1.5f ? 2 : 1;
    for (pass = 0; pass < passes; pass++)
    {
        TexMgr_ForRows(height,
                       count,
                       [&](int y)
        {
            for (int x = 0; x < width; x++)
            {
                const float* row   = h + y * width;
                tmp[y * width + x] = (row[(x + width - 1) % width] + 2.f * row[x] + row[(x + 1) % width]) * 0.25f;
            }
        });
        TexMgr_ForRows(height,
                       count,
                       [&](int y)
        {
            const float* up   = tmp + ((y + height - 1) % height) * width;
            const float* mid  = tmp + y * width;
            const float* down = tmp + ((y + 1) % height) * width;
            for (int x = 0; x < width; x++)
                h[y * width + x] = (up[x] + 2.f * mid[x] + down[x]) * 0.25f;
        });
    }

    ZA_MEMSET(histogram, 0, sizeof(histogram));
    for (i = 0; i < count; i++)
        histogram[CLAMP(0, (int)(h[i] * 255.f + 0.5f), 255)]++;
    for (i = 0, seen = 0; i < 255 && seen + histogram[i] <= (int)(count * HEIGHT_LOW); i++)
        seen += histogram[i];
    lo = i / 255.f;
    for (i = 255, seen = 0; i > 0 && seen + histogram[i] <= (int)(count * (1.f - HEIGHT_HIGH)); i--)
        seen += histogram[i];
    hi    = i / 255.f;
    range = q_max(hi - lo, HEIGHT_MINRANGE);
    for (i = 0; i < count; i++)
        h[i] = 1.f - CLAMP(0.f, (hi - h[i]) / range, 1.f);
    // a skin's islands (VR_SetHeightMask): up to the top over HEIGHT_RIM texels at their edges, so that the rays
    // parallax mapping walks stop there instead of reading the skin's other parts past a seam
    if (hm.mask)
        TexMgr_ForRows(height,
                       count,
                       [&](int y)
        {
            for (int x = 0; x < width; x++)
            {
                int   mx = x * hm.width / width, my = y * hm.height / height;
                float d          = hm.mask[my * hm.width + mx] * (width / (float)hm.width); // in these texels
                h[y * width + x] = 1.f - (1.f - h[y * width + x]) * CLAMP(0.f, (d - 0.5f) / HEIGHT_RIM, 1.f);
            }
        });
    if (!scratch)
        Hunk_FreeToLowMark(mark);
}

/*
================
TexMgr_SkinToNormals -- a model skin's colours made a normal map (NORMALMAP_SKIN; round 21). Brightness taken
for height (TexMgr_ShadingToNormals) made every speck of an 8-bit skin's dithering a bump and every change of paint a
ramp, and showed little: instead
- edges: the brightness's slope at the finest scale (a 1 2 1 blur) where it is coherent (a line or an edge, by the
  structure tensor), not speckle, and over the skin's own noise level (its median slope);
- forms: the slopes of the brightness blurred over about 1.4, 3.5 and 5.5 texels, so that plate edges, folds and
  muscles read as broad shapes;
- paint: at every scale, a slope where the colour changes more than the brightness (blood on skin, a band of another
  hue) counts less (by the brightness's share of the whole change);
- materials, from the colour: metal (greys and blue-greys) keeps crisp edges and little form, flesh (warm, moderately
  saturated) broad forms and soft edges, blood (saturated red) almost nothing, the rest (cloth, leather) between;
- the tilt is compressed (tanh), so that strong edges make bevels of up to about 45 degrees, not walls.
Within a skin's islands (VR_SetHeightMask) every blur is normalised by the islands' coverage, so that nothing
outside an island (the background, another part) reaches in across a seam. `scale`: the tilt from a slope of 1 in
brightness a texel, then scaled to the skin's own relief (SKIN_P90). With `heights`, alpha is
TexMgr_ShadingToHeights' (as before).
================
*/
#define SKIN_FINE  1.2f  // the edges' weight
#define SKIN_FORMS 3     // the blurred scales for the forms
#define SKIN_COLOR 0.6f  // how much a change of colour counts against one of brightness (paint, not shape)
#define SKIN_BEVEL 1.2f  // the tilt the compression tends to (tanh)
#define SKIN_DEPTH 14.f  // the tilt of a slope of 1 in brightness a texel (at vr_normalmap_strength 1), before SKIN_P90
#define SKIN_P90   0.85f // a skin's 90th percentile of tilt (before the compression): its relief relative to its own

static float TexMgr_Smoothstep(float a, float b, float x)
{
    float t = CLAMP(0.f, (x - a) / (b - a), 1.f);
    return t * t * (3.f - 2.f * t);
}

// A box blur of radius r across and down (clamped at the edges), in place; `n` channels interleaved (at most 4).
// Running sums: across along each row, down with a sum per column (row by row, in memory order). `scratch`: w h n + w n
// floats of the caller's (any thread), or NULL: the hunk's (the main thread).
static void TexMgr_BoxBlur(float* a, int n, int w, int h, int r, float* scratch)
{
    int    stride = w * n, mark = scratch ? 0 : Hunk_LowMark();
    float  inv  = 1.f / (2 * r + 1);
    float* copy = scratch ? scratch : (float*)Hunk_Alloc(w * h * n * sizeof(float));
    float* sums = scratch ? scratch + w * h * n : (float*)Hunk_Alloc(stride * sizeof(float));

    TexMgr_ForRows(h,
                   w * h,
                   [&](int y)
    {
        float *row = a + y * stride, *out = copy + y * stride, sum[4];
        int    x, c, i;
        for (c = 0; c < n; c++)
            for (sum[c] = 0.f, i = -r; i <= r; i++)
                sum[c] += row[CLAMP(0, i, w - 1) * n + c];
        for (x = 0; x < w; x++)
        {
            const float *add = row + q_min(x + r + 1, w - 1) * n, *sub = row + q_max(x - r, 0) * n;
            for (c = 0; c < n; c++)
            {
                out[x * n + c] = sum[c] * inv;
                sum[c] += add[c] - sub[c];
            }
        }
    });
    // down: each column's running sum on its own (columns in runs of 64 floats)
    TexMgr_ForRows((stride + 63) / 64,
                   w * h,
                   [&](int run)
    {
        const int x0 = run * 64, x1 = q_min(x0 + 64, stride);
        int       x, y, i;
        for (x = x0; x < x1; x++)
            sums[x] = 0.f;
        for (i = -r; i <= r; i++)
        {
            const float* row = copy + CLAMP(0, i, h - 1) * stride;
            for (x = x0; x < x1; x++)
                sums[x] += row[x];
        }
        for (y = 0; y < h; y++)
        {
            const float *add = copy + q_min(y + r + 1, h - 1) * stride, *sub = copy + q_max(y - r, 0) * stride;
            float*       out = a + y * stride;
            for (x = x0; x < x1; x++)
            {
                out[x] = sums[x] * inv;
                sums[x] += add[x] - sub[x];
            }
        }
    });
    if (!scratch)
        Hunk_FreeToLowMark(mark);
}

// `out` (3 channels): `in` blurred over the islands only (a convolution normalised by `wgt`, the islands' coverage):
// three box passes of radius r (a Gaussian of sigma sqrt(r (r + 1))), or with r 0 a 1 2 1 pass (sigma 0.7). `scratch`:
// w h 8 + w 4 floats of the caller's (any thread), or NULL: the hunk's (the main thread).
static void TexMgr_BlurIslands(float* out, const float* in, const float* wgt, int w, int h, int r, float* scratch)
{
    int    pass, count = w * h, mark = scratch ? 0 : Hunk_LowMark();
    float* acc = scratch ? scratch : (float*)Hunk_Alloc(count * 4 * sizeof(float));

    TexMgr_ForRows(h,
                   count,
                   [&](int y)
    {
        for (int i = y * w; i < (y + 1) * w; i++)
        {
            acc[i * 4 + 0] = in[i * 3 + 0] * wgt[i];
            acc[i * 4 + 1] = in[i * 3 + 1] * wgt[i];
            acc[i * 4 + 2] = in[i * 3 + 2] * wgt[i];
            acc[i * 4 + 3] = wgt[i];
        }
    });
    if (r <= 0)
    {
        float* copy = scratch ? scratch + count * 4 : (float*)Hunk_Alloc(count * 4 * sizeof(float));
        for (pass = 0; pass < 2; pass++)
        {
            ZA_MEMCPY(copy, acc, count * 4 * sizeof(float));
            TexMgr_ForRows(h,
                           count,
                           [&](int y)
            {
                for (int x = 0; x < w; x++)
                {
                    int m = y * w + x;
                    int a = pass ? CLAMP(0, y - 1, h - 1) * w + x : y * w + CLAMP(0, x - 1, w - 1);
                    int b = pass ? CLAMP(0, y + 1, h - 1) * w + x : y * w + CLAMP(0, x + 1, w - 1);
                    for (int c = 0; c < 4; c++)
                        acc[m * 4 + c] = 0.25f * copy[a * 4 + c] + 0.5f * copy[m * 4 + c] + 0.25f * copy[b * 4 + c];
                }
            });
        }
    }
    else
        for (pass = 0; pass < 3; pass++)
            TexMgr_BoxBlur(acc, 4, w, h, r, scratch ? scratch + count * 4 : NULL);
    TexMgr_ForRows(h,
                   count,
                   [&](int y)
    {
        for (int i = y * w; i < (y + 1) * w; i++)
        {
            float k        = 1.f / q_max(acc[i * 4 + 3], 1e-6f);
            out[i * 3 + 0] = acc[i * 4 + 0] * k;
            out[i * 3 + 1] = acc[i * 4 + 1] * k;
            out[i * 3 + 2] = acc[i * 4 + 2] * k;
        }
    });
    if (!scratch)
        Hunk_FreeToLowMark(mark);
}

// The slopes of the three channels of `img` at x, y (central differences, clamped at the edges), per texel.
static void TexMgr_Slopes(const float* img, int w, int h, int x, int y, float d[6])
{
    const float *l = img + (y * w + q_max(x - 1, 0)) * 3, *r = img + (y * w + q_min(x + 1, w - 1)) * 3;
    const float *u = img + (q_max(y - 1, 0) * w + x) * 3, *b = img + (q_min(y + 1, h - 1) * w + x) * 3;
    int          c;
    for (c = 0; c < 3; c++)
    {
        d[c * 2 + 0] = 0.5f * (r[c] - l[c]);
        d[c * 2 + 1] = 0.5f * (b[c] - u[c]);
    }
}

// Any thread (VR_SkinNormalsPost's jobs): reads only `data`, `hm` and constants, its buffers its own (the heap, not the
// hunk); what it worked out goes to `st` (printed by the caller on the main thread).
static void TexMgr_SkinToNormals(
    const MaskView&  hm,
    byte*            data,
    int              width,
    int              height,
    float            scale,
    qboolean         heights,
    float            texelsperunit,
    SkinNormalStats& st)
{
    static constexpr int   radius[SKIN_FORMS]     = {1, 3, 5}; // sigma 1.4, 3.5, 5.5 texels (of the model's skin)
    static constexpr float formweight[SKIN_FORMS] = {0.8f, 0.9f, 0.7f};
    int                    i, s, count = width * height, below;
    float *                col, *wgt, *gx, *gy, *jt, *lum, *h = NULL, *fine, *forms;
    short*                 bins;
    float                  noise;
    double                 start = Sys_DoubleTime(), tformed, tfine;

    st = SkinNormalStats{};
    if (width < 3 || height < 3)
        return;
    // (the hunk's before 2026-11-07: the same values, every buffer written before it is read but gx, gy: zeroed)
    float* buffers = (float*)VR_HeapMalloc(
        (za::SizeT)count * (3 + 3 + 1 + 1 + 1 + 1 + 1) * sizeof(float) + (za::SizeT)count * sizeof(short));
    float* zeroed = (float*)VR_HeapCalloc((za::SizeT)count * 2, sizeof(float));
    if (!buffers || !zeroed) // (no Sys_Error off the main thread: the skin's normal map left its colours)
    {
        VR_HeapFree(buffers);
        VR_HeapFree(zeroed);
        return;
    }
    col   = buffers;
    jt    = col + (za::SizeT)count * 3;
    wgt   = jt + (za::SizeT)count * 3;
    fine  = wgt + count;
    forms = fine + count;
    lum   = forms + count;
    h     = heights ? lum + count : NULL;
    bins  = (short*)(lum + (za::SizeT)count * 2); // the edges' slopes' histogram bins (-1: off the islands)
    gx    = zeroed;
    gy    = zeroed + count;

    // brightness and two colour differences; the islands' coverage; the materials' weights for edges and forms
    TexMgr_ForRows(height,
                   count,
                   [&](int row)
    {
        for (int i = row * width; i < (row + 1) * width; i++)
        {
            float r = data[i * 4 + 0] * (1.f / 255.f), g = data[i * 4 + 1] * (1.f / 255.f),
                  b  = data[i * 4 + 2] * (1.f / 255.f);
            float mx = q_max(r, q_max(g, b)), mn = q_min(r, q_min(g, b)), sat = (mx - mn) / q_max(mx, 1e-3f);
            float grey, metal, blood, flesh, other;
            int   tx = i % width, ty = i / width;

            col[i * 3 + 0] = lum[i] = r * 0.299f + g * 0.587f + b * 0.114f;
            col[i * 3 + 1]          = r - g;
            col[i * 3 + 2]          = (r + g) * 0.5f - b;
            wgt[i] = !hm.mask || hm.mask[(ty * hm.height / height) * hm.width + tx * hm.width / width] ? 1.f : 1e-3f;

            grey = r > b + 0.02f ? 1.f - TexMgr_Smoothstep(0.06f, 0.14f, sat) : 1.f - TexMgr_Smoothstep(0.22f, 0.4f, sat);
            metal = grey * TexMgr_Smoothstep(0.03f, 0.12f, mx);
            blood = r > g ? TexMgr_Smoothstep(0.5f, 0.75f, sat) * TexMgr_Smoothstep(0.08f, 0.25f, r - q_max(g, b)) : 0.f;
            flesh    = r >= g && g >= b * 0.9f
                           ? (1.f - metal) * (1.f - blood) * TexMgr_Smoothstep(0.12f, 0.25f, sat) *
                                 (1.f - TexMgr_Smoothstep(0.5f, 0.7f, sat)) * TexMgr_Smoothstep(0.25f, 0.45f, mx)
                           : 0.f;
            other    = CLAMP(0.f, 1.f - metal - blood - flesh, 1.f);
            fine[i]  = metal * 1.f + flesh * 0.35f + blood * 0.15f + other * 0.7f;
            forms[i] = metal * 0.5f + flesh * 1.f + blood * 0.3f + other * 0.7f;
        }
    });

    // The edges (fine) and the three forms worked out at once on the pool, each from col and wgt into its own buffers
    // (heap, not the hunk: other threads), their slopes then added to gx, gy in the order one thread adds them (fine,
    // then the forms by size): the same sums. Larger images (more than 512 x 512: replacement skins, buffers of 200
    // bytes a texel) take the steps in turn on this thread's buffers, adding as they go.
    const qboolean together = count <= 512 * 512;
    const int      sets = together ? 1 + SKIN_FORMS : 1, blurfloats = count * 8 + width * 4;
    // the heights (from lum alone) a step of their own too, in buffers of their own (3 + 1 w h floats)
    float* heightscratch = heights ? (float*)VR_HeapMalloc((za::SizeT)count * 4 * sizeof(float)) : NULL;
    float* extra         = (float*)VR_HeapMalloc(
        (za::SizeT)sets * (count * 3 + blurfloats + (together ? count * 2 : 0)) * sizeof(float));
    float *setblurred[1 + SKIN_FORMS], *setscratch[1 + SKIN_FORMS], *setx[1 + SKIN_FORMS], *sety[1 + SKIN_FORMS];
    for (s = 0; s < 1 + SKIN_FORMS; s++)
    {
        float* base   = extra + (za::SizeT)(together ? s : 0) * (count * 3 + blurfloats + (together ? count * 2 : 0));
        setblurred[s] = base;
        setscratch[s] = base + count * 3;
        setx[s]       = together ? base + count * 3 + blurfloats : gx; // (in turn: added straight to gx, gy)
        sety[s]       = together ? setx[s] + count : gy;
    }
    tfine = Sys_DoubleTime();
    qvr::jobs::parallelFor(normalmapSite,
                           2 + SKIN_FORMS,
                           1,
                           [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT step = begin; step < end; step++)
        {
            if (step == 1 + SKIN_FORMS)
            {
                if (heights)
                {
                    if (hm.mask)
                        TexMgr_DilateIslands(hm, lum, width, height, heightscratch);
                    TexMgr_ShadingToHeights(hm, lum, h, width, height, texelsperunit, heightscratch + 3 * count);
                }
                continue;
            }
            float *const blur = setblurred[step], *const scratch = setscratch[step], *const ox = setx[step], *const oy = sety[step];
            const bool add = ox == gx;
            if (step == 0)
            {
                // edges: the slopes of the 1 2 1 blur, kept where coherent (the structure tensor, over about 1.4
                // texels) and over the noise (the median slope within the islands)
                int   fhist[256], fseen, fbelow, fi;
                float fnoise;
                TexMgr_BlurIslands(blur, col, wgt, width, height, 0, scratch);
                TexMgr_ForRows(height,
                               count,
                               [&](int row)
                {
                    float sd[6];
                    for (int sx = 0; sx < width; sx++)
                    {
                        int si = row * width + sx;
                        TexMgr_Slopes(blur, width, height, sx, row, sd);
                        jt[si * 3 + 0] = sd[0] * sd[0];
                        jt[si * 3 + 1] = sd[1] * sd[1];
                        jt[si * 3 + 2] = sd[0] * sd[1];
                        bins[si] = wgt[si] >= 1.f
                                       ? (short)CLAMP(0, (int)(ZA_MATH_SQRTF(sd[0] * sd[0] + sd[1] * sd[1]) * 1024.f), 255)
                                       : -1;
                    }
                });
                ZA_MEMSET(fhist, 0, sizeof(fhist));
                for (fi = 0, fseen = 0; fi < count; fi++)
                    if (bins[fi] >= 0)
                    {
                        fhist[bins[fi]]++;
                        fseen++;
                    }
                for (fi = 0; fi < 3; fi++)
                    TexMgr_BoxBlur(jt, 3, width, height, 1, scratch);
                for (fi = 0, fbelow = 0; fi < 255 && fbelow + fhist[fi] < fseen / 2; fi++)
                    fbelow += fhist[fi];
                fnoise = (fi + 0.5f) / 1024.f;
                noise  = fnoise;
                TexMgr_ForRows(height,
                               count,
                               [&](int y)
                {
                    float d[6];
                    for (int x = 0; x < width; x++)
                    {
                        float gl, gc, jxx, jyy, jxy, tr, coh, keep;
                        int   i = y * width + x;
                        TexMgr_Slopes(blur, width, height, x, y, d);
                        gl   = d[0] * d[0] + d[1] * d[1];
                        gc   = d[2] * d[2] + d[3] * d[3] + d[4] * d[4] + d[5] * d[5];
                        jxx  = jt[i * 3 + 0];
                        jyy  = jt[i * 3 + 1];
                        jxy  = jt[i * 3 + 2];
                        tr   = jxx + jyy;
                        coh  = tr > 1e-12f ? ((jxx - jyy) * (jxx - jyy) + 4.f * jxy * jxy) / (tr * tr)
                                           : 0.f; // ((l1 - l2) / (l1 + l2))^2
                        keep = TexMgr_Smoothstep(fnoise * 0.8f, fnoise * 2.5f, ZA_MATH_SQRTF(gl)) *
                               (0.35f + 0.65f * coh) * gl / (gl + SKIN_COLOR * gc + 1e-9f) * fine[i] * SKIN_FINE;
                        if (add)
                        {
                            ox[i] += d[0] * keep;
                            oy[i] += d[1] * keep;
                        }
                        else
                        {
                            ox[i] = d[0] * keep;
                            oy[i] = d[1] * keep;
                        }
                    }
                });
                continue;
            }
            // forms: the slopes of broader blurs (a blurred step's slope falls as 1 / sigma: made up for by its square root)
            const int fs = (int)step - 1;
            // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): step is 1..SKIN_FORMS here
            int r = radius[fs] * q_max(1, (int)(texelsperunit + 0.5f)); // an image finer than the skin: as wide on the model
            float k = formweight[fs] * ZA_MATH_SQRTF(ZA_MATH_SQRTF(r * (r + 1.f)));
            TexMgr_BlurIslands(blur, col, wgt, width, height, r, scratch);
            TexMgr_ForRows(height,
                           count,
                           [&](int y)
            {
                float d[6];
                for (int x = 0; x < width; x++)
                {
                    float gl, gc;
                    int   i = y * width + x;
                    TexMgr_Slopes(blur, width, height, x, y, d);
                    gl = d[0] * d[0] + d[1] * d[1];
                    gc = d[2] * d[2] + d[3] * d[3] + d[4] * d[4] + d[5] * d[5];
                    gl = k * forms[i] * gl / (gl + SKIN_COLOR * gc + 1e-9f);
                    if (add)
                    {
                        ox[i] += d[0] * gl;
                        oy[i] += d[1] * gl;
                    }
                    else
                    {
                        ox[i] = d[0] * gl;
                        oy[i] = d[1] * gl;
                    }
                }
            });
        }
    },
                           together);
    if (together)
        TexMgr_ForRows(height,
                       count,
                       [&](int y)
        {
            for (int i = y * width; i < (y + 1) * width; i++)
                for (int step = 0; step < 1 + SKIN_FORMS; step++)
                {
                    gx[i] += setx[step][i];
                    gy[i] += sety[step][i];
                }
        });
    VR_HeapFree(extra);
    if (heightscratch)
        VR_HeapFree(heightscratch);

    tformed = Sys_DoubleTime();
    // relative to the skin's own relief: its 90th percentile of tilt made SKIN_P90 (within a factor of 3 either way),
    // so that a dark or a soft skin gets as much shape as a contrasty one
    {
        int   tilts[256] = {0}, all = 0, p90;
        float k;
        for (i = 0; i < count; i++)
            if (wgt[i] >= 1.f)
            {
                tilts[CLAMP(0, (int)(ZA_MATH_SQRTF(gx[i] * gx[i] + gy[i] * gy[i]) * scale * 64.f), 255)]++;
                all++;
            }
        for (p90 = 0, below = 0; p90 < 255 && below + tilts[p90] < all * 9 / 10; p90++)
            below += tilts[p90];
        k         = CLAMP(1.f / 3.f, SKIN_P90 / ((p90 + 0.5f) / 64.f), 3.f);
        st.relief = (p90 + 0.5f) / 64.f;
        st.k      = k;
        st.noise  = noise;
        scale *= k;
    }
    TexMgr_ForRows(height,
                   count,
                   [&](int row)
    {
        for (int i = row * width; i < (row + 1) * width; i++)
        {
            float n[2], t, len;
            byte* out = data + i * 4;
            n[0]      = -gx[i] * scale;
            n[1]      = gy[i] * scale; // green up: against the rows
            t         = ZA_MATH_SQRTF(n[0] * n[0] + n[1] * n[1]);
            if (t > 1e-6f)
            {
                float c = ZA_MATH_TANHF(t / SKIN_BEVEL) * SKIN_BEVEL / t;
                n[0] *= c;
                n[1] *= c;
            }
            len    = 1.f / ZA_MATH_SQRTF(n[0] * n[0] + n[1] * n[1] + 1.f);
            out[0] = (byte)CLAMP(0, (int)((n[0] * len * 0.5f + 0.5f) * 255.f + 0.5f), 255);
            out[1] = (byte)CLAMP(0, (int)((n[1] * len * 0.5f + 0.5f) * 255.f + 0.5f), 255);
            out[2] = (byte)CLAMP(0, (int)((len * 0.5f + 0.5f) * 255.f + 0.5f), 255);
            out[3] = h ? (byte)CLAMP(0, (int)(h[i] * 255.f + 0.5f), 255) : 255;
        }
    });
    VR_HeapFree(buffers);
    VR_HeapFree(zeroed);
    st.width    = width;
    st.height   = height;
    st.ms       = (Sys_DoubleTime() - start) * 1000.0;
    st.colourMs = (tfine - start) * 1000.0;
    st.formMs   = (tformed - tfine) * 1000.0;
    st.made     = true;
}

/*
================
TexMgr_AuthoredHeights -- an authored normal map's heights (its alpha: 255 the surface, lower deeper; DarkPlaces'
convention and bake_normals.py's) as parallax mapping walks them (vr_parallax_authored): none if its alpha is all
255 (a map without alpha, or flat: marked NORMALMAP_FLAT, so no rays are walked on it); else, on a skin with islands
(VR_SetHeightMask), up to the top over HEIGHT_RIM texels at their edges as the made heights are, so that the rays
stop at a seam instead of reading the skin's other parts past it
================
*/
static void TexMgr_AuthoredHeights(gltexture_t* glt, byte* data, int* kind)
{
    int x, i, n = glt->width * glt->height;

    *kind &= ~NORMALMAP_FLAT;
    for (i = 0; i < n && data[i * 4 + 3] == 255; i++)
        ;
    if (i == n)
    {
        *kind |= NORMALMAP_FLAT;
        return;
    }
    TexMgr_EnsureHeightMask(); // (only now: most authored maps are flat, VR_SetHeightMaskLazy)
    if (!heightmask)
        return;
    // Each texel as before (the same sums), its rows shared out on the pool (TexMgr_ForRows: 60 ms of every start's
    // calibration room, the body's and the hands' 1024 x 1024 maps, on one thread), the mask's column of each x
    // worked out once; a texel at the top (255) stays there, as the sum gives.
    {
        const int   width = (int)glt->width, height = (int)glt->height;
        const float scale   = glt->width / (float)heightmask_width; // the mask's texels in these
        int*        columns = (int*)VR_HeapMalloc(sizeof(int) * (za::SizeT)width);
        for (x = 0; x < width; x++)
            columns[x] = x * heightmask_width / width;
        TexMgr_ForRows(height,
                       width * height,
                       [&](int row)
        {
            const byte* mask = heightmask + (row * heightmask_height / height) * heightmask_width;
            byte*       a    = data + (za::SizeT)row * width * 4 + 3;
            for (int col = 0; col < width; col++, a += 4)
            {
                if (*a == 255)
                    continue;
                float d = mask[columns[col]] * scale; // in these texels
                *a      = (byte)(255 - (int)((255 - *a) * CLAMP(0.f, (d - 0.5f) / HEIGHT_RIM, 1.f) + 0.5f));
            }
        });
        VR_HeapFree(columns);
    }
}

/*
================
VR_SetHeightMask -- a skin's islands, for the heights of the normal maps made next (until set to NULL):
per texel of a width x height skin, how many texels it lies inside the triangles (0 outside, HEIGHT_RIM + 1 or more
well inside); the heights rise to the top at their edges (TexMgr_ShadingToHeights). A normal map reloaded later
(vid_restart) is made without it.
================
*/
extern "C" void VR_SetHeightMask(const byte* mask, int width, int height)
{
    heightmask         = mask && width > 0 && height > 0 ? mask : NULL;
    heightmask_width   = width;
    heightmask_height  = height;
    heightmask_corners = NULL;
    VR_HeapFree(heightmask_made);
    heightmask_made = NULL;
}

/*
================
VR_SetHeightMaskLazy -- as VR_SetHeightMask, the islands made by `make` (malloc'd) from the triangles'
`corners` on the skin (`numtris` x 3 x (x, y) texels) only when a normal map is made (not read from the cache, nor
shared: 0.8 ms a model, 60 ms of the first load). The corners must live until VR_SetHeightMask (NULL, 0, 0).
`make` may run on any thread (a skin job's, VR_SkinNormalsPost): it reads only its arguments (no hunk, no globals).
================
*/
extern "C" void VR_SetHeightMaskLazy(const float* corners,
                                     int          numtris,
                                     int          width,
                                     int          height,
                                     byte* (*make)(const float* corners, int numtris, int w, int h))
{
    VR_SetHeightMask(NULL, 0, 0);
    if (!corners || !make || width <= 0 || height <= 0)
        return;
    heightmask_corners = corners;
    heightmask_numtris = numtris;
    heightmask_make    = make;
    heightmask_width   = width;
    heightmask_height  = height;
}

static void TexMgr_EnsureHeightMask(void)
{
    if (heightmask_corners && !heightmask_made)
    {
        double t0       = Sys_DoubleTime();
        heightmask_made = heightmask_make(heightmask_corners, heightmask_numtris, heightmask_width, heightmask_height);
        heightmask      = heightmask_made;
        VR_TimeAdd("        islands", Sys_DoubleTime() - t0); // load timing (vr_startup_times)
    }
}

// VR_SkinIslands -- the islands set (VR_SetHeightMask; made now if lazy), or NULL: vr_skinrelief.cpp's
extern "C" const byte* VR_SkinIslands(int* width, int* height)
{
    TexMgr_EnsureHeightMask();
    *width  = heightmask_width;
    *height = heightmask_height;
    return heightmask;
}

/*
================
TexMgr_NormalCacheBuild, TexMgr_SkinNormalsKey -- the normal maps made from skins kept on disk (vr_texcache.cpp).
The build: NORMALCACHE_VERSION, BUMPED whenever a change could make another normal map from the same inputs: the maker
here (TexMgr_SkinToNormals and its constants) or the islands' mask (vr_modelload.cpp, Mod_SkinIslandsMalloc). Until
2026-10-16 it was this file's compile time: every new build made every skin's normal map again in its first session
(PROFILE_20261016 B6). vr_normalmap_cache 2 makes them anyway and compares (a forgotten bump shows as differing).
The key: a hash (64 bits: FNV-1a, the texels and the mask by wideHash since v2) of all that TexMgr_SkinToNormals reads:
the texels, their size, the heights or not, the texels per unit, and the islands' mask.
================
*/
#define NORMALCACHE_VERSION 2 // (2: the keys' wideHash, 2026-10-30)

static za::String TexMgr_MakeNormalCacheBuild(void)
{
    char stamp[32];
    char build[24];
    q_snprintf(stamp, sizeof(stamp), "skin normals v%d", NORMALCACHE_VERSION);
    q_snprintf(build, sizeof(build), "%016llx", qvr::diskcache::fnv(qvr::diskcache::fnvStart, stamp, ZA_STRLEN(stamp)));
    return build;
}
static const za::String normalcache_build = TexMgr_MakeNormalCacheBuild(); // (made before main, read-only)

static const char* TexMgr_NormalCacheBuild(void)
{
    return normalcache_build.cStr();
}

// What a skin's islands come from: the lazy corners (VR_SetHeightMaskLazy), else a mask given (or none).
struct MaskSource
{
    const float* corners;
    int          numtris;
    const byte*  mask;
    int          width, height;
};

// Any thread: reads only its arguments.
static unsigned long long TexMgr_SkinNormalsKeyOf(
    const MaskSource& ms,
    const byte*       data,
    int               width,
    int               height,
    qboolean          heights,
    float             texelsperunit)
{
    unsigned long long h      = qvr::diskcache::fnvStart;
    const qboolean     masked = ms.mask || ms.corners;
    int                params[6] =
        {width, height, heights ? 1 : 0, masked ? ms.width : 0, masked ? ms.height : 0, ms.corners ? ms.numtris : -1};
    h = qvr::diskcache::fnv(h, params, sizeof(params));
    h = qvr::diskcache::fnv(h, &texelsperunit, sizeof(texelsperunit));
    h = qvr::diskcache::wideHash(h, data, (za::SizeT)width * height * 4);
    if (ms.corners) // the islands are made from these (VR_SetHeightMaskLazy)
        h = qvr::diskcache::wideHash(h, ms.corners, (za::SizeT)ms.numtris * 6 * sizeof(float));
    else if (ms.mask)
        h = qvr::diskcache::wideHash(h, ms.mask, (za::SizeT)ms.width * ms.height);
    return h;
}

static MaskSource TexMgr_CurrentMaskSource(void)
{
    MaskSource ms = {heightmask_corners,
                     heightmask_numtris,
                     heightmask_corners ? NULL : heightmask,
                     heightmask_width,
                     heightmask_height};
    return ms;
}

static unsigned long long TexMgr_SkinNormalsKey(const byte* data, int width, int height, qboolean heights, float texelsperunit)
{
    return TexMgr_SkinNormalsKeyOf(TexMgr_CurrentMaskSource(), data, width, height, heights, texelsperunit);
}

#define ALPHATEST_CUTOFF 170 // the shaders' alpha test (0.666): 8-bit alphas from 170 pass

/*
================
TexMgr_AlphaCoverageMip -- coverage-preserving mipmaps (Castano; vr_alpha_coverage): a mip level of an
alpha-tested texture (`in`, `count` texels) copied into `out` with its alpha scaled so that the share of its texels
that pass the alpha test is the top level's, `coverage`. The box filter averages thin bars and wires into alphas
under the cutoff: fences and grates thin out and vanish with distance, and crawl as they come and go. The scale is
the cutoff over the alpha that as many texels reach (the middle of the range of alphas that give that count).
================
*/
extern "C" void VR_AlphaCoverageMip(const byte* in, byte* out, int count, float coverage)
{
    int hist[256], i, t, above = 0, target = (int)(coverage * count + 0.5f), err = INT_MAX, hi = ALPHATEST_CUTOFF,
                         lo = ALPHATEST_CUTOFF, hiabove = -1;

    ZA_MEMSET(hist, 0, sizeof(hist));
    for (i = 0; i < count; i++)
        hist[in[i * 4 + 3]]++;
    for (t = 255; t >= 1; t--) // above: the texels whose alpha is t or more
    {
        above += hist[t];
        if (abs(above - target) < err)
        {
            err = abs(above - target);
            hi = lo = t;
            hiabove = above;
        }
        else if (above == hiabove)
            lo = t;
    }
    t = (hi + lo + 1) / 2;
    for (i = 0; i < count; i++)
    {
        out[i * 4 + 0] = in[i * 4 + 0];
        out[i * 4 + 1] = in[i * 4 + 1];
        out[i * 4 + 2] = in[i * 4 + 2];
        out[i * 4 + 3] = (byte)q_min(255, (in[i * 4 + 3] * ALPHATEST_CUTOFF + t / 2) / t);
    }
}

/*
================
VR_NormalMapMipSize -- a normal map made from a texture's shading (NORMALMAP_SHADING): at most NORMALMAP_MAXSIZE, and
NORMALMAP_TEXELS a unit of the world (`worldwidth`: the texture's width there)
================
*/
extern "C" void VR_NormalMapMipSize(int worldwidth, int* mipwidth, int* mipheight)
{
    int most = NORMALMAP_TEXELS * q_max(1, worldwidth);
    while (*mipwidth > most && *mipwidth > 1 && *mipheight > 1 && !(*mipwidth & 1) && !(*mipheight & 1))
    {
        *mipwidth >>= 1;
        *mipheight >>= 1;
    }
    while (*mipwidth > NORMALMAP_MAXSIZE && !(*mipwidth & 1))
        *mipwidth >>= 1;
    while (*mipheight > NORMALMAP_MAXSIZE && !(*mipheight & 1))
        *mipheight >>= 1;
}

/*
================
VR_SkinNormalsPost, VR_SkinNormalsJoin, VR_SkinNormalsForget -- a skin's normal map made from its colours (or read
from the disk cache) on a job while the load goes on (loadjobs, 2026-11-07). Until then the main
thread made each skin's in turn, splitting each one's passes on the pool and waiting for them (0.5-0.7 s of a map's
first load waiting, plus 0.13-0.26 s of cache reads on a later one).

TexMgr_LoadImage32 hands VR_SkinNormalsPost the skin's texels, mipped down to the normal map's size, and returns
without uploading; the job's result is uploaded at the join (TexMgr_CommitNormalMap) and only then becomes its skin's
normal map (TexMgr_NormalMap gives the flat one until then: whatever draws meanwhile draws as without normal maps).
- Inputs, copied at the post and the job's alone until its join: the texels and their size, heights or not, the
  texels per unit, the islands' source (the triangles' corners and the maker, or a mask given: copies), the cache's
  mode and its folder (cvars read here, on the main thread).
- Outputs (the same struct, read by the main thread only after the job's Future is waited for): the normal map's
  texels, the cache key and what its read found, the maker's stats.
- The job touches nothing else: no hunk, cvar, console, GL, file cache or model table (TexMgr_SkinNormalsKeyOf,
  qvr::diskcache::readRgbaAt, the maker and TexMgr_SkinToNormals read only their arguments; the pool's parallelFor
  nests). The cache's counts and its write, the prints and the upload are the main thread's, at the join, in the
  order the skins were posted: the same texels, the same textures.
- Joins (main thread): each post commits the oldest ones already done (no wait); SCR_UpdateScreen before anything is
drawn, TexMgr_ReloadImages(Named), imagedump and imagehash (VR_LoadJobsJoin); a texture freed (VR_SkinNormalsForget: its
entries waited for and dropped); the game's shutdown (VR_SkinNormalsDrop).
================
*/
struct SkinNormalJob
{
    za::Vector<byte>  data; // in: the skin's texels (RGBA); out: its normal map's
    int               width = 0, height = 0;
    bool              skin = true; // a skin's (TexMgr_SkinToNormals), else a world texture's (TexMgr_ShadingToNormals)
    qboolean          heights       = false;
    float             texelsperunit = 0.f;
    bool              hascorners    = false; // the islands made from these by `make` (VR_SetHeightMaskLazy) ...
    za::Vector<float> corners;
    int               numtris                                      = 0;
    byte* (*make)(const float* corners, int numtris, int w, int h) = nullptr;
    za::Vector<byte> mask; // ... or this mask given (VR_SetHeightMask), or none
    int              maskwidth = 0, maskheight = 0;
    int              cache = 0; // VR_NormalCacheMode
    za::String       folder;    // the cache's folder for this build
    // out
    unsigned long long key         = 0;
    int                read        = 0; // readRgbaAt's: 1 read, 2 none, 3 amiss (0: not looked)
    double             readSeconds = 0.0;
    int                same        = -1; // vr_normalmap_cache 2: made, and the same as the file (1) or not (0)
    SkinNormalStats    st{};
    double             ms = 0.0;
};

struct PendingSkinNormal
{
    gltexture_t*                 glt  = nullptr; // the normal map (made, not uploaded)
    gltexture_t*                 base = nullptr; // its skin (VR_SkinNormalsSetBase)
    za::UniquePtr<SkinNormalJob> job;
    qvr::jobs::Future<void>      done;
    bool inPlay = false; // posted with the map up (a rubble's skin, a limb's), not by a load (VR_LoadJobsJoinFrame)
};
static za::Vector<PendingSkinNormal> pendingSkinNormals; // main thread only (the jobs see only their own struct)

// The job (any thread): as VR_MakeNormalMap's skin branch, on its own struct.
static void TexMgr_SkinNormalsRun(SkinNormalJob& j)
{
    const double     t0 = Sys_DoubleTime();
    const MaskSource ms = {j.hascorners ? j.corners.data() : NULL,
                           j.numtris,
                           j.mask.empty() ? NULL : j.mask.data(),
                           j.maskwidth,
                           j.maskheight};
    const za::SizeT  n  = (za::SizeT)j.width * j.height * 4;
    za::Vector<byte> cached;
    int              hit = 0;
    if (j.cache)
    {
        j.key = TexMgr_SkinNormalsKeyOf(ms, j.data.data(), j.width, j.height, j.heights, j.texelsperunit);
        cached.resize(n);
        j.read = qvr::diskcache::readRgbaAt(j.folder, j.key, cached.data(), j.width, j.height, j.readSeconds);
        hit    = j.read == 1;
    }
    if (hit && j.cache == 1)
        ZA_MEMCPY(j.data.data(), cached.data(), n);
    else
    {
        byte*    made = NULL;
        MaskView mv   = {ms.mask, j.maskwidth, j.maskheight};
        if (ms.corners)
        {
            made    = j.make(ms.corners, j.numtris, j.maskwidth, j.maskheight);
            mv.mask = made;
        }
        if (j.skin)
            TexMgr_SkinToNormals(mv, j.data.data(), j.width, j.height, SKIN_DEPTH * j.texelsperunit, j.heights, j.texelsperunit, j.st);
        else
        {
            za::Vector<float> scratch;
            scratch.resize((za::SizeT)SHADING_SCRATCH * j.width * j.height);
            TexMgr_ShadingToNormals(mv,
                                    j.data.data(),
                                    j.width,
                                    j.height,
                                    NORMALMAP_DEPTH * j.texelsperunit,
                                    j.heights,
                                    j.texelsperunit,
                                    scratch.data());
        }
        if (hit) // vr_normalmap_cache 2: made anyway, and compared
            j.same = ZA_MEMCMP(j.data.data(), cached.data(), n) == 0;
        VR_HeapFree(made);
    }
    j.ms = (Sys_DoubleTime() - t0) * 1000.0;
}

static void TexMgr_SkinNormalsCommit(PendingSkinNormal& p);

// The oldest ones done already, while they are: committed now, in the order posted (no waiting).
// (each taken out of the list before its commit: a print there may redraw the screen, whose join empties the list)
static void VR_SkinNormalsCommitDone()
{
    while (!pendingSkinNormals.empty() && pendingSkinNormals.front().done.ready())
    {
        QVR_TRACY_SCOPE(tracyCommit, "skin normal map committed (done)"); // (Tracy builds only)
        PendingSkinNormal done = ZA_MOVE(pendingSkinNormals.front());
        pendingSkinNormals.erase(pendingSkinNormals.begin());
        TexMgr_SkinNormalsCommit(done);
    }
}

extern "C" int VR_SkinNormalsPost(gltexture_t* glt, const byte* data, int kind, int worldwidth)
{
    // (a skin's, or a world texture's made from its shading; not an external pack's, whose green VR_MakeNormalMap turns)
    if (NORMALMAP_TYPE(kind) != NORMALMAP_SHADING || (kind & NORMALMAP_EXT) || !glt || !data)
        return 0;
    VR_SkinNormalsCommitDone(); // (their texels not held until the first frame: a map's first load posts 550 of them)
    QVR_TRACY_SCOPE(tracyPost, "skin normal map posted");
    auto             job = za::makeUnique<SkinNormalJob>();
    SkinNormalJob&   j   = *job;
    const MaskSource ms  = TexMgr_CurrentMaskSource();
    j.width              = glt->width;
    j.height             = glt->height;
    j.data.resize((za::SizeT)j.width * j.height * 4);
    ZA_MEMCPY(j.data.data(), data, j.data.size());
    j.skin          = (kind & NORMALMAP_SKIN) != 0;
    j.heights       = (kind & NORMALMAP_HEIGHTS) != 0;
    j.texelsperunit = glt->width / (float)q_max(1, worldwidth);
    j.maskwidth     = ms.width;
    j.maskheight    = ms.height;
    if (ms.corners)
    {
        j.hascorners = true;
        j.numtris    = ms.numtris;
        j.make       = heightmask_make;
        j.corners.resize((za::SizeT)q_max(ms.numtris, 0) * 6);
        if (!j.corners.empty())
            ZA_MEMCPY(j.corners.data(), ms.corners, j.corners.size() * sizeof(float));
    }
    else if (ms.mask)
    {
        j.mask.resize((za::SizeT)ms.width * ms.height);
        ZA_MEMCPY(j.mask.data(), ms.mask, j.mask.size());
    }
    j.cache = j.skin ? VR_NormalCacheMode() : 0; // (a world texture's takes a few hundredths of a skin's: not kept)
    if (j.cache)
        j.folder = qvr::diskcache::folderOf(qvr::diskcache::Product::NormalMaps, TexMgr_NormalCacheBuild());
    PendingSkinNormal p;
    p.glt              = glt;
    p.inPlay           = SCR_InPlay() != 0;
    SkinNormalJob* raw = job.get();
    p.job              = ZA_MOVE(job);
    p.done             = qvr::jobs::async([raw] { TexMgr_SkinNormalsRun(*raw); });
    pendingSkinNormals.pushBack(ZA_MOVE(p));
    return 1;
}

// The skin whose normal map was just posted (TexMgr_LoadNormalMap, after TexMgr_LoadImage32 posted it).
extern "C" void VR_SkinNormalsSetBase(gltexture_t* glt, gltexture_t* base)
{
    if (!pendingSkinNormals.empty() && pendingSkinNormals.back().glt == glt)
        pendingSkinNormals.back().base = base;
}

static void TexMgr_SkinNormalsCommit(PendingSkinNormal& p)
{
    {
        QVR_TRACY_SCOPE(tracyWait, "skin normal map waited for"); // (Tracy builds only)
        p.done.wait();
    }
    SkinNormalJob& j = *p.job;
    if (j.cache)
        qvr::diskcache::noteRgbaRead(qvr::diskcache::Product::NormalMaps, j.read, j.data.size(), j.readSeconds, "(a skin)");
    if (!j.skin)
        VR_TimeAdd("normal maps made from textures (on jobs)", j.ms / 1000.0);
    else if (j.read == 1 && j.cache == 1)
        VR_TimeAdd("normal maps of skins read from the cache (on jobs)", j.ms / 1000.0);
    else
    {
        TexMgr_PrintSkinStats(j.st);
        if (j.same >= 0)
            VR_NormalCacheChecked(j.same, p.glt->name);
        else if (j.cache)
            VR_NormalCacheStore(TexMgr_NormalCacheBuild(), j.key, j.data.data(), j.width, j.height);
        VR_TimeAdd("normal maps made from skins (on jobs)", j.ms / 1000.0);
    }
    TexMgr_CommitNormalMap(p.glt, p.base, j.data.data());
}

extern "C" void VR_SkinNormalsJoin(void)
{
    if (pendingSkinNormals.empty())
        return;
    QVR_TRACY_SCOPE(tracyScope, "skin normal maps joined and uploaded");
    const double                  t0 = Sys_DoubleTime();
    za::Vector<PendingSkinNormal> all;
    all.swap(pendingSkinNormals);
    for (PendingSkinNormal& p : all)
        TexMgr_SkinNormalsCommit(p);
    VR_TimeAdd("skin normal maps joined and uploaded (main)", Sys_DoubleTime() - t0);
}

extern "C" void VR_SkinNormalsForget(gltexture_t* glt)
{
    for (za::SizeT i = 0; i < pendingSkinNormals.size();)
    {
        PendingSkinNormal& p = pendingSkinNormals[i];
        if (p.glt == glt || p.base == glt)
        {
            p.done.wait();
            pendingSkinNormals.erase(pendingSkinNormals.begin() + i);
        }
        else
            i++;
    }
}

// Whether `base` has a normal map still on a job (its normal map is set only at the join: VR_LoadNormalMap's "already
// has one" guard asks this too, so a skin asked for twice before its join gets one texture and one job).
static bool VR_SkinNormalsPending(const gltexture_t* base)
{
    for (const PendingSkinNormal& p : pendingSkinNormals)
        if (p.base == base)
            return true;
    return false;
}

extern "C" void VR_SkinNormalsDrop(void)
{
    pendingSkinNormals.clear(); // (each Future waits for its job)
}

extern "C" void VR_LoadJobsJoin(void)
{
    VR_SkinNormalsJoin();
}

// SCR_UpdateScreen's join, before anything is drawn (geomodquest2): a load's posts all waited for (a map's first frame
// has its normal maps); with only posts made in play left (a crater's rubble skin, a cut limb's), those done are
// committed and the rest left on their jobs, drawn flat a frame or a few until done. Waited for, they were the job
// pool's whole queue ahead of them (a crater's light, its Box3D mesh): 140-350 ms frames on the Quest.
extern "C" void VR_LoadJobsJoinFrame(void)
{
    for (const PendingSkinNormal& p : pendingSkinNormals)
    {
        if (!p.inPlay)
        {
            VR_SkinNormalsJoin();
            return;
        }
    }
    VR_SkinNormalsCommitDone();
}

extern "C" void VR_HeightSpread(const byte* data, const int n, unsigned out[4])
{
    unsigned counts[256]{};
    for (int i = 0; i < n; i++)
        counts[data[i * 4 + 3]]++;
    out[0] = out[1] = out[2] = out[3] = 0;
    int      h                        = 0;
    unsigned sum                      = counts[0];
    for (int k = 0; k < 16; k++)
    {
        const unsigned want = static_cast<unsigned>(static_cast<unsigned long long>(n - 1) * k / 15);
        while (sum <= want && h < 255)
            sum += counts[++h];
        out[k >> 2] |= static_cast<unsigned>(h) << ((k & 3) * 8);
    }
}

/*
================
VR_MakeNormalMap -- a normal map's texels (`data`, RGBA, glt's size once mipmapped down) made: the world's normal maps
(NORMALMAP_HEIGHTS) carry the heights parallax mapping walks (vr_parallax) in alpha: made ones from the shading,
authored ones their own alpha (DarkPlaces' convention; 255, flat, if they have none: NORMALMAP_FLAT set in the kind
returned). A skin's (NORMALMAP_SKIN) are kept on disk (vr_texcache.cpp: 3-4 ms a skin; the world's textures' take a
few hundredths of that).
================
*/
extern "C" int VR_MakeNormalMap(gltexture_t* glt, byte* data, int kind, int worldwidth)
{
    const int      normalmap = NORMALMAP_TYPE(kind);
    const qboolean heights   = (kind & NORMALMAP_HEIGHTS) != 0;
    if (kind & NORMALMAP_EXT) // an external pack's: its green as ours (vr/vr_extmaps.cpp)
        VR_ExtMapsGreen(data, glt->width, glt->height, glt->name);
    if (heights && normalmap == NORMALMAP_AUTHORED) // an authored map's heights (its alpha, as baked)
        TexMgr_AuthoredHeights(glt, data, &kind);
    if (normalmap == NORMALMAP_SHADING)
    {
        float  texelsperunit = glt->width / (float)q_max(1, worldwidth);
        double t0            = Sys_DoubleTime(); // load timing (vr_startup_times)
        if (kind & NORMALMAP_SKIN)               // a skin's colours (not a *_bump's heights)
        {
            int cache = VR_NormalCacheMode(), n = glt->width * glt->height * 4, hit = 0, cmark = Hunk_LowMark();
            unsigned long long key = cache ? TexMgr_SkinNormalsKey(data, glt->width, glt->height, heights, texelsperunit)
                                           : 0;
            byte* cached = cache ? (byte*)Hunk_Alloc(n) : NULL;
            hit          = cache && VR_NormalCacheLoad(TexMgr_NormalCacheBuild(), key, cached, glt->width, glt->height);
            if (hit && cache == 1)
                ZA_MEMCPY(data, cached, n);
            else
            {
                SkinNormalStats st{};
                TexMgr_EnsureHeightMask();
                TexMgr_SkinToNormals(TexMgr_CurrentMask(),
                                     data,
                                     glt->width,
                                     glt->height,
                                     SKIN_DEPTH * texelsperunit,
                                     heights,
                                     texelsperunit,
                                     st);
                TexMgr_PrintSkinStats(st);
                if (hit) // vr_normalmap_cache 2: made anyway, and compared
                    VR_NormalCacheChecked(ZA_MEMCMP(data, cached, n) == 0, glt->name);
                else if (cache)
                    VR_NormalCacheStore(TexMgr_NormalCacheBuild(), key, data, glt->width, glt->height);
            }
            Hunk_FreeToLowMark(cmark);
            VR_TimeAdd(hit && cache == 1 ? "normal maps of skins read from the cache" : "normal maps made from skins",
                       Sys_DoubleTime() - t0);
        }
        else
        {
            TexMgr_EnsureHeightMask();
            TexMgr_ShadingToNormals(TexMgr_CurrentMask(),
                                    data,
                                    glt->width,
                                    glt->height,
                                    NORMALMAP_DEPTH * texelsperunit,
                                    heights,
                                    texelsperunit);
            VR_TimeAdd("normal maps made from textures", Sys_DoubleTime() - t0);
        }
    }
    return kind;
}

/*
================
VR_AlphaCoverage -- the share of an alpha-tested texture's texels (`count`, RGBA) that pass the alpha test
================
*/
extern "C" float VR_AlphaCoverage(const byte* data, int count)
{
    int i, pass = 0;
    for (i = 0; i < count; i++)
        pass += data[i * 4 + 3] >= ALPHATEST_CUTOFF;
    return pass / (float)count;
}

/*
=================
VR_LoadNormalMap -- the normal map dynamic lights light a world texture or a skin with (vr_normalmaps): an
authored <image>_norm, or a <image>_bump height map, beside a replacement image; else one made from the texture's
own shading (`data`, as loaded). `shared`: another image whose authored maps serve if `image` has none (a model's
skin 0: all its skins lie on the same texture coordinates). `worldwidth` is the texture's width in the world. File-authored
world maps always keep height alpha. `flags`: NORMALMAP_HEIGHTS keeps the heights of procedural maps and skins;
NORMALMAP_SKIN
makes it from a model skin's colours (TexMgr_SkinToNormals). Authored ones are marked NORMALMAP_FILE.
=================
*/
extern "C" void VR_LoadNormalMap(
    gltexture_t*   glt,
    const char*    image,
    const char*    shared,
    byte*          data,
    enum srcformat format,
    int            worldwidth,
    int            flags)
{
    // File-authored world relief is independent of the diffuse's nearest/linear filtering.
    // The caller's height flag still controls procedural shading and model skins below.
    int heights = (flags & NORMALMAP_SKIN) ? flags & NORMALMAP_HEIGHTS : NORMALMAP_HEIGHTS, n;
    static constexpr struct
    {
        const char* suffix;
        int         kind;
    } authored[] = {
        {"_norm", NORMALMAP_AUTHORED},
        {"_bump", NORMALMAP_SHADING},
    };
    char           filename[MAX_OSPATH];
    int            i, mark, fwidth, fheight;
    enum srcformat fmt;
    byte*          img;

    if (!glt || !data || !VR_NormalMaps() || TexMgr_NormalMap(glt) != TexMgr_NormalMap(NULL) || VR_SkinNormalsPending(glt))
        return;
    if (VR_PBRNormal(glt, image, shared, data, format, worldwidth, flags))
        return;
    for (n = 0; n < 2; n++)
        for (i = 0; (n ? shared : image) && i < (int)countof(authored); i++)
        {
            double t0 = Sys_DoubleTime();
            mark      = Hunk_LowMark();
            q_snprintf(filename, sizeof(filename), "%s%s", n ? shared : image, authored[i].suffix);
            if (TexMgr_ShareNormalMap(glt, filename, authored[i].kind | NORMALMAP_FILE | heights)) // made for another skin
            {
                if (flags & NORMALMAP_SKIN)
                    VR_TimeAdd("    authored ones shared", Sys_DoubleTime() - t0);
                Hunk_FreeToLowMark(mark);
                return;
            }
            img = Image_LoadImage(filename, &fwidth, &fheight, &fmt);
            if (flags & NORMALMAP_SKIN) // load timing (vr_startup_times: a model's, under "their normal maps")
                VR_TimeAdd(img ? "    authored files read and decoded" : "    authored files looked for, none",
                           Sys_DoubleTime() - t0);
            if (img)
            {
                const double t1 = Sys_DoubleTime();
                TexMgr_LoadNormalMap(glt,
                                     filename,
                                     fwidth,
                                     fheight,
                                     fmt,
                                     img,
                                     filename,
                                     0,
                                     authored[i].kind | NORMALMAP_FILE | heights,
                                     worldwidth);
                if (flags & NORMALMAP_SKIN)
                    VR_TimeAdd("    authored ones prepared and uploaded", Sys_DoubleTime() - t1);
                Con_DPrintf(
                    "normal map %s (%d x %d, %.1f ms)"
                    "\n",
                    filename,
                    fwidth,
                    fheight,
                    (Sys_DoubleTime() - t0) * 1000.0); // what it cost
            }
            Hunk_FreeToLowMark(mark);
            if (img)
                return;
        }
    const double t0 = Sys_DoubleTime();
    if (flags &
        NORMALMAP_RELIEF) // a weapon made from another model's file: its relief made from its skin (vr_skinrelief.cpp)
        TexMgr_LoadNormalMap(glt,
                             NULL,
                             glt->source_width,
                             glt->source_height,
                             format,
                             data,
                             glt->source_file,
                             glt->source_offset,
                             NORMALMAP_AUTHORED | NORMALMAP_FILE | NORMALMAP_HEIGHTS | NORMALMAP_RELIEF,
                             worldwidth);
    else
        TexMgr_LoadNormalMap(glt,
                             NULL,
                             glt->source_width,
                             glt->source_height,
                             format,
                             data,
                             glt->source_file,
                             glt->source_offset,
                             NORMALMAP_SHADING | (flags & (NORMALMAP_HEIGHTS | NORMALMAP_SKIN)),
                             worldwidth);
    if (flags & NORMALMAP_SKIN)
        VR_TimeAdd((flags & NORMALMAP_RELIEF) ? "    weapons' relief maps (vr_skinrelief)" : "    made ones posted",
                   Sys_DoubleTime() - t0);
}

/*
=================
VR_LoadMadeReliefMap -- a built-in world texture's normal map made by its maker from its own heights (geomodinsides'
wall insides, vr_geomod_rock.cpp: the shapes the colours are painted from, deeper than their shading would make):
`rgba` its normal (x along s, y up the rows) and its height in alpha (255 the surface, as an authored _norm's), drawn
as the world's made maps are (vr_normalmap_strength, vr_parallax_depth: not NORMALMAP_FILE). Reloaded from `rgba`,
which its maker keeps.
=================
*/
extern "C" void VR_LoadMadeReliefMap(gltexture_t* glt, byte* rgba, int worldwidth)
{
    if (!glt || !rgba || !VR_NormalMaps() || TexMgr_NormalMap(glt) != TexMgr_NormalMap(NULL))
        return;
    const int size = static_cast<int>(glt->source_width * glt->source_height * 4);
    const int mark = Hunk_LowMark();
    byte*     copy = static_cast<byte*>(Hunk_Alloc(size)); // (the upload mipmaps it in place: `rgba` stays whole)
    ZA_MEMCPY(copy, rgba, size);
    TexMgr_LoadNormalMap(glt,
                         NULL,
                         glt->source_width,
                         glt->source_height,
                         SRC_RGBA,
                         copy,
                         "",
                         reinterpret_cast<src_offset_t>(rgba),
                         NORMALMAP_AUTHORED | NORMALMAP_HEIGHTS,
                         worldwidth);
    Hunk_FreeToLowMark(mark);
}

/*
=================
VR_NormalMapSource --a world texture's RGBA image kept whole for its normal map (on the hunk: the upload mipmaps it in
place), when normal maps are made; else the image itself
=================
*/
extern "C" byte* VR_NormalMapSource(byte* data, enum srcformat fmt, int width, int height)
{
    byte* pristine;
    if (!VR_NormalMaps() || fmt != SRC_RGBA)
        return data;
    pristine = (byte*)Hunk_Alloc(width * height * 4);
    ZA_MEMCPY(pristine, data, width * height * 4);
    return pristine;
}
