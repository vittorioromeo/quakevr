// vr_geomod_rock.cpp -- the carved world's bedrock texture (vr_geomod.hpp, "The bedrock's look"): one dark rock for
// every bedrock face on every map (geomodC, his words 2026-12-10: "force the 'bedrock' to use a specific rocky darkened
// texture"), made at load -- no id asset. Tileable noise: Worley cells (blocks of stone, each its own tone) with cracks
// sunk between them, over value-noise fBm (the grain); a dark grey-brown, put in the Quake palette (no fullbright
// colour), mipmapped, with the normal map the world's textures get from their heights (the cracks deepest). Laid as the
// world lays a texture (a texel a unit, Quake's default axes): its 128 repeat every 128 units, unstretched on a cut.
// The reinforced core's (geomodprotect: coreName) is made the same way: concrete with rebar (concreteColour). So are
// the walls' insides (geomodinsides: insideNames, by the wall's material through quakevr/data/geomod_insides.txt --
// insideTexture, loadInsides): steel plates, timber, stone, brick, concrete, soil (the *Inside functions). carvetex:
// each built-in's look is tuned live by the world shader's call (looks, VR_GeomodCallLook: its brightness, contrast,
// saturation, relief and size on the faces -- vr_geomod_look_<inside>_*), not by making its texture again.

#include "q_types.h"
#include "q_stdinc.h"
#include "common.h"
#include "mathlib.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "image.h"
#include "strl_fn.h"
#include "console.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/StringView.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_api_render.h"
#include "vr_blastkinds.hpp"
#include "vr_brushes.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"

#include <stdlib.h>

namespace qvr::geomod
{
namespace
{

constexpr int rockSize  = 128; // texels a side (a texel a unit on the faces)
constexpr int rockCells = 4;   // blocks across it (Worley's grid)

struct Rock
{
    za::Vector<za::U8> storage;    // texture_t, then its texels (as Mod_LoadTextures lays them out: vr_ladders.cpp's)
    za::Vector<za::U8> relief;     // its own normal map's texels, RGBA (makeRelief; none: made from its shading)
    float              mean = 0.f; // its texels' mean luminance, 0..1 (carvetex: what its contrast turns about)
};

[[nodiscard]] za::U32 rockHash(int x, int y, za::U32 seed)
{
    za::U32 h = static_cast<za::U32>(x) * 0x8da6b343u ^ static_cast<za::U32>(y) * 0xd8163841u ^ seed * 0xcb1ab31fu;
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    h ^= h >> 15;
    return h;
}

// 0..1, a lattice point's (wrapped by the caller).
[[nodiscard]] double rockRand(int x, int y, za::U32 seed)
{
    return static_cast<double>(rockHash(x, y, seed) & 0xffffffu) / static_cast<double>(0xffffffu);
}

[[nodiscard]] int wrapCell(int i, int cells)
{
    return ((i % cells) + cells) % cells;
}

// Value noise over the texture (u, v in 0..1) with `cellsU` x `cellsV` lattice cells, wrapped: it tiles (stretched
// when the counts differ: grain, brushed streaks).
[[nodiscard]] double valueNoise2(double u, double v, int cellsU, int cellsV, za::U32 seed)
{
    const double x = u * cellsU, y = v * cellsV;
    const int    x0 = static_cast<int>(za::floor(x)), y0 = static_cast<int>(za::floor(y));
    const double fx = x - x0, fy = y - y0;
    const double sx = fx * fx * (3.0 - 2.0 * fx), sy = fy * fy * (3.0 - 2.0 * fy);
    const auto   at = [&](int i, int j) { return rockRand(wrapCell(i, cellsU), wrapCell(j, cellsV), seed); };
    const double a  = at(x0, y0) + (at(x0 + 1, y0) - at(x0, y0)) * sx;
    const double b  = at(x0, y0 + 1) + (at(x0 + 1, y0 + 1) - at(x0, y0 + 1)) * sx;
    return a + (b - a) * sy;
}

// Value noise with `cells` lattice cells a side.
[[nodiscard]] double valueNoise(double u, double v, int cells, za::U32 seed)
{
    return valueNoise2(u, v, cells, cells, seed);
}

// Worley over the texture (wrapped), `cells` a side: the nearest and second-nearest feature points' distances (in
// cells), the nearest's cell (its stone's tone) and, in `off`, the texel's offset from it (cells; may be null).
void worley(double   u,
            double   v,
            double&  f1,
            double&  f2,
            za::U32& id,
            int      cells = rockCells,
            za::U32  seedX = 11u,
            za::U32  seedY = 23u,
            double*  off   = nullptr)
{
    const double x = u * cells, y = v * cells;
    const int    cx = static_cast<int>(za::floor(x)), cy = static_cast<int>(za::floor(y));
    f1 = f2 = 1e9;
    id      = 0;
    for (int j = -1; j <= 1; ++j)
    {
        for (int i = -1; i <= 1; ++i)
        {
            const int    gx = wrapCell(cx + i, cells), gy = wrapCell(cy + j, cells);
            const double px = cx + i + 0.15 + 0.7 * rockRand(gx, gy, seedX);
            const double py = cy + j + 0.15 + 0.7 * rockRand(gx, gy, seedY);
            const double d  = za::sqrt((px - x) * (px - x) + (py - y) * (py - y));
            if (d < f1)
            {
                f2 = f1;
                f1 = d;
                id = static_cast<za::U32>(gy * cells + gx);
                if (off)
                {
                    off[0] = x - px;
                    off[1] = y - py;
                }
            }
            else if (d < f2)
            {
                f2 = d;
            }
        }
    }
}

// Value-noise fBm (octaves of `first`..`last` cells, each 0.55 of the last), 0..1.
[[nodiscard]] double rockFbm(double u, double v, int first, int last, za::U32 seed)
{
    double sum = 0.0, amp = 0.5, total = 0.0;
    for (int cells = first; cells <= last; cells *= 2)
    {
        sum += valueNoise(u, v, cells, static_cast<za::U32>(cells) + seed) * amp;
        total += amp;
        amp *= 0.55;
    }
    return sum / total;
}

[[nodiscard]] double wrap01(double x)
{
    return x - za::floor(x);
}

// The rock's colour at texel (x, y), 0..255 each: craggy blocks (Worley cells, their outlines warped by noise, each its
// own tone, lighter toward the middle) with dark cracks between them and thin fractures across them (ridged noise),
// over the grain (fBm) and a speckle.
void rockColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double grain = rockFbm(u, v, 4, 64, 0u);
    const double wu    = u + 0.14 * (rockFbm(u, v, 4, 16, 101u) - 0.5);
    const double wv    = v + 0.14 * (rockFbm(u, v, 4, 16, 202u) - 0.5);
    double       f1 = 0.0, f2 = 0.0;
    za::U32      id = 0;
    worley(wrap01(wu), wrap01(wv), f1, f2, id);
    const double edge     = (f2 - f1) * (static_cast<double>(rockSize) / rockCells); // texels to the blocks' border
    const double crack    = 1.0 - za::clamp((edge - 0.5) / 2.5, 0.0, 1.0);
    const double bevel    = za::clamp(edge / 14.0, 0.0, 1.0);
    const double ridge    = 1.0 - za::fabs(2.0 * rockFbm(u, v, 8, 64, 303u) - 1.0);
    const double fracture = za::clamp((ridge - 0.86) / 0.1, 0.0, 1.0);
    const double tone     = (rockRand(static_cast<int>(id), 0, 37u) - 0.5) * 0.14;
    const double speck    = (rockRand(x, y, 51u) - 0.5) * 0.07;
    double       lum      = 0.38 + 0.60 * (grain - 0.5) + tone + speck + 0.14 * bevel;
    lum *= (1.0 - 0.7 * crack) * (1.0 - 0.45 * fracture);
    lum = za::clamp(lum, 0.04, 0.8);
    // A dark grey-brown.
    rgb[0] = lum * 168.0;
    rgb[1] = lum * 156.0;
    rgb[2] = lum * 140.0;
}

// A rebar's shade (geomodprotect): a round ribbed bar at `t` across it (-1..1, -1 toward the light), `along` texels
// along it, lit from the top left: dark on its far side, a highlight, the ribs slanted round it.
[[nodiscard]] double barShade(double t, double along)
{
    const double nz  = za::sqrt(za::max(0.0, 1.0 - t * t));
    const double lit = za::max(0.0, 0.78 * nz - 0.62 * t);
    double       l   = 0.26 + 0.66 * lit + (lit > 0.9 ? 0.22 : 0.0);
    if (wrap01((along + t * 1.6) / 5.0) < 0.24)
    {
        l *= 0.68; // (a rib's shadow side)
    }
    return l;
}

// Signed texels from texel `i` to the nearest of the bars every 16 from `first` (-8..7); `bar` which (0..7).
[[nodiscard]] int nearestBar(int i, int first, int& bar)
{
    const int local = ((i - first) % 16 + 16) % 16;
    const int d     = local < 8 ? local : local - 16;
    bar             = (((i - d - first) % rockSize + rockSize) % rockSize) / 16;
    return d;
}

// The reinforced core's colour at texel (x, y) (geomodprotect, his words 2026-12-10: "a reinforced concrete-like
// texture with visible rebar"): grey poured concrete -- a soft mottle, fine grain, aggregate stones and pores, two
// form-tie holes with rust stains run down from them -- cut open over a mesh of rusty ribbed rebar every 16 texels
// (vertical bars at x 4 + 16k, horizontal ones over them at y 10 + 16k: a crater's back shows a few cells), each
// lying in its own rough groove with its shadow on the side away from the light (the top left), tied with wire where
// they cross, rust run down the concrete under the horizontal ones; one vertical bar broken (its lower stub bent aside)
// and one horizontal bar broken. Tiles at 128. Lighter and greyer than the bedrock's rock, and the bars read at any
// distance.
void concreteColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double mottle = rockFbm(u, v, 4, 32, 811u);
    const double grain  = rockFbm(u, v, 32, 128, 812u);
    double       lum    = 0.44 + 0.16 * (mottle - 0.5) + 0.12 * (grain - 0.5);
    double       rust   = 0.0; // 0..1: the concrete stained toward rust
    // Aggregate: a stone or none in each 8-texel cell, its own tone, its top left edge lit.
    const int cx = x / 8, cy = y / 8;
    for (int j = -1; j <= 1; ++j)
    {
        for (int i = -1; i <= 1; ++i)
        {
            const int gx = wrapCell(cx + i, rockSize / 8), gy = wrapCell(cy + j, rockSize / 8);
            if (rockRand(gx, gy, 814u) > 0.55)
            {
                continue;
            }
            const double sx = (cx + i) * 8.0 + 1.0 + 6.0 * rockRand(gx, gy, 815u);
            const double sy = (cy + j) * 8.0 + 1.0 + 6.0 * rockRand(gx, gy, 816u);
            const double r  = 0.9 + 1.5 * rockRand(gx, gy, 817u);
            const double dx = x + 0.5 - sx, dy = y + 0.5 - sy;
            if (dx * dx + dy * dy < r * r)
            {
                lum += (rockRand(gx, gy, 818u) - 0.5) * 0.2 - 0.05 * (dx + dy) / r;
            }
        }
    }
    if ((rockHash(x, y, 819u) & 0xffu) < 5u)
    {
        lum -= 0.2; // (a pore)
    }
    // The form-tie holes: a cone sunk in (its lower right wall lit), a smoothed patch round it, a stain run down.
    constexpr int ties[2][2] = {{28, 18}, {92, 82}};
    for (const auto& c : ties)
    {
        const double dx = x + 0.5 - c[0], dy = y + 0.5 - c[1], d = za::sqrt(dx * dx + dy * dy);
        if (d < 3.2)
        {
            lum = 0.14 + 0.12 * za::clamp((dx + dy) / 4.5, -1.0, 1.0);
        }
        else if (d < 5.5)
        {
            lum += 0.05;
        }
        const double wob = 2.4 * (valueNoise(u, v, 16, 820u) - 0.5);
        if (dy > 3.0 && dy < 28.0 && za::fabs(dx + wob) < 1.4 + dy * 0.05)
        {
            const double f = 1.0 - dy / 28.0;
            lum -= 0.10 * f;
            rust = za::max(rust, 0.65 * f);
        }
    }
    // The bars. The vertical one at 68 is broken from y 47 to 53, its lower stub bent toward +x; the horizontal one
    // at 106 is broken from x 89 to 95.
    int              vb = 0, hb = 0;
    const int        dvx = nearestBar(x, 4, vb), dhy = nearestBar(y, 10, hb);
    constexpr double w    = 2.4; // (half a bar's width)
    const bool       vGap = vb == 4 && y >= 47 && y <= 53, hGap = hb == 6 && x >= 89 && x <= 95;
    const double     bend = vb == 4 && y > 53 && y < 58 ? (58 - y) * 0.7 : 0.0;
    const double     tv = (dvx - bend) / w, th = dhy / w;
    // Rust run down the concrete under each horizontal bar, in streaks.
    const double streak = valueNoise(u, 0.5, 64, 822u);
    if (dhy > 0 && dhy < 8 && streak > 0.5 && !hGap)
    {
        rust = za::max(rust, (1.0 - dhy / 8.0) * (streak - 0.5) / 0.5 * 1.4);
    }
    // The groove each bar lies in (rough edged), its far side in the bar's shadow.
    const double rough = w + 1.0 + 1.5 * grain;
    if (za::fabs(static_cast<double>(dvx)) < rough || za::fabs(static_cast<double>(dhy)) < rough)
    {
        lum *= 0.66;
        rust = za::max(rust, 0.3);
        if ((dvx > w - 1.0 && dvx < w + 2.0) || (dhy > w - 1.0 && dhy < w + 2.0))
        {
            lum *= 0.62;
        }
    }
    lum = za::clamp(lum, 0.05, 0.95);
    // The concrete: a warm grey, toward rust where stained.
    rust   = za::clamp(rust, 0.0, 1.0);
    rgb[0] = lum * (224.0 - 40.0 * rust);
    rgb[1] = lum * (220.0 - 95.0 * rust);
    rgb[2] = lum * (212.0 - 135.0 * rust);
    // The bar's own colour: rust, darker mill scale in patches.
    const double n   = rockFbm(u, v, 8, 64, 823u);
    const auto   bar = [&](double shade)
    {
        const bool scale = n < 0.3;
        rgb[0]           = shade * (scale ? 104.0 : 210.0 * (0.8 + 0.3 * n));
        rgb[1]           = shade * (scale ? 72.0 : 108.0 * (0.8 + 0.3 * n));
        rgb[2]           = shade * (scale ? 54.0 : 52.0 * (0.8 + 0.3 * n));
    };
    const bool onV = za::fabs(tv) <= 1.0 && !vGap, onH = za::fabs(th) <= 1.0 && !hGap;
    if (onV)
    {
        // (under a horizontal bar's lower edge: its shadow on this one)
        bar(barShade(tv, y) * (dhy > w && dhy < w + 2.0 && !hGap ? 0.55 : 1.0));
    }
    if (onH)
    {
        bar(barShade(th, x));
    }
    if (onV && onH && (dvx == dhy || dvx == -dhy))
    {
        rgb[0] = rgb[1] = rgb[2] = 34.0; // (the tie wire round the crossing)
    }
}

// ---- The walls' insides (geomodinsides, his words 2026-12-11: "a dedicated texture for the wall's insides ... on a
// per-material basis"): what a cut through a wall shows, by the wall's material (insideTexture). Each tiles at 128, a
// texel a unit as the world's, lit from the top left like the rock and the core. Each makes its colour and its height
// together (`h`: 0 the deepest, 1 the top), so that its relief is its shapes' (makeRelief: the normal map and the
// parallax heights), not its paint's. insidesgrunge (his words 2026-12-11: "darker, grungier, with stronger reliefs
// (bumps/parallax)"): darker paint, dirt and soot settled in the hollows, rust, char, damp and salt stains, chipped and
// worn edges, and the shapes several units deep.

[[nodiscard]] double smooth(double e0, double e1, double x)
{
    const double t = za::clamp((x - e0) / (e1 - e0), 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

// 1 on a noise's middle value, 0 at its ends: thin lines where the noise crosses its middle.
[[nodiscard]] double ridged(double n)
{
    return 1.0 - za::fabs(2.0 * n - 1.0);
}

void scaled(double rgb[3], double k)
{
    rgb[0] *= k;
    rgb[1] *= k;
    rgb[2] *= k;
}

// `rgb` toward `to` by `t` (0..1).
void mixed(double rgb[3], const double to[3], double t)
{
    t = za::clamp(t, 0.0, 1.0);
    for (int k = 0; k < 3; ++k)
    {
        rgb[k] += (to[k] - rgb[k]) * t;
    }
}

// Large blotches over an inside, 0..1 (fBm between `lo` and `hi`): where dirt, soot, rust or damp lie.
[[nodiscard]] double blotch(double u, double v, za::U32 seed, double lo, double hi)
{
    return smooth(lo, hi, rockFbm(u, v, 2, 32, seed));
}

// Stains run down the face (its rows go down a wall: Quake's axes), 0..1: thin streaks, in patches.
[[nodiscard]] double runs(double u, double v, za::U32 seed)
{
    return smooth(0.60, 0.85, valueNoise2(u, v, 40, 4, seed)) * smooth(0.40, 0.65, valueNoise(u, v, 4, seed + 1u)) *
           (0.4 + 0.6 * valueNoise2(u, v, 40, 8, seed + 2u));
}

// The grime every inside wears: `rgb` toward a dark sooty brown by `dirt`, darkened by `soot`, both more in the
// hollows (`h` low: dust and smoke settle where the light doesn't reach).
void grimed(double rgb[3], double dirt, double soot, double h)
{
    const double hollow   = 1.0 - smooth(0.2, 0.7, h);
    const double l        = (rgb[0] + rgb[1] + rgb[2]) / 3.0;
    const double brown[3] = {l * 0.80, l * 0.62, l * 0.44};
    mixed(rgb, brown, dirt + 0.5 * hollow);
    scaled(rgb, (1.0 - 0.6 * za::clamp(soot, 0.0, 1.0)) * (1.0 - 0.4 * hollow));
}

// Metal: dark brushed steel plates (64 x 32, staggered rows, each its own tone, bowed and dented) behind deep seams
// with bevelled lips worn bare, a row of rivets along each plate's top and bottom (a few gone: their holes), scratches,
// gouges torn in, rust in pitted blotches and run down from the seams and rivets, oily soot.
void metalInside(int x, int y, double rgb[3], double& h)
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const int    row = y / 32, xs = (x + (row % 2 ? 16 : 0)) % rockSize, col = xs / 64, px = xs % 64, py = y % 32;
    const double tone = 0.70 + 0.45 * rockRand(col, row, 5u);
    const double sheen = ((px - 32) * (rockRand(col, row, 7u) - 0.5) + (py - 16) * (rockRand(col, row, 9u) - 0.5)) / 24.0;
    double val = 50.0 * tone * (1.0 + 0.25 * sheen);
    val += (valueNoise2(u, v, 4, 128, 31u) - 0.5) * 22.0 + (valueNoise2(u, v, 16, 64, 37u) - 0.5) * 10.0; // brushed
    h          = 0.74 + 0.14 * (rockFbm(u, v, 4, 16, 41u) - 0.5);                                         // bowed
    double  f1 = 0.0, f2 = 0.0;
    za::U32 id = 0;
    worley(u, v, f1, f2, id, 6, 221u, 223u);
    const double dentR = rockRand(static_cast<int>(id), 0, 225u) < 0.45
                             ? 0.2 + 0.2 * rockRand(static_cast<int>(id), 1, 227u)
                             : 0.0;
    if (f1 < dentR) // a dent where something hit it
    {
        const double t = 1.0 - (f1 / dentR) * (f1 / dentR);
        h -= 0.22 * t;
        val *= 1.0 - 0.2 * t;
    }
    // Scratches: two slants (v - u and v + 2u: whole turns, so they tile), each only in patches.
    constexpr int slants[2] = {-1, 2};
    for (int k = 0; k < 2; ++k)
    {
        const za::U32 seed = 53u + static_cast<za::U32>(k) * 6u;
        const double  r    = ridged(valueNoise2(u, wrap01(v + slants[k] * u), 3, 24, seed));
        if (r > 0.965 && valueNoise2(u, v, 4, 4, seed + 1u) > 0.45)
        {
            val += 26.0 * (r - 0.965) / 0.035;
            h -= 0.05;
        }
    }
    const double gouge = smooth(0.68, 0.75, rockFbm(u, v, 16, 64, 61u)); // torn in, rough bottomed
    h -= gouge * (0.36 + 0.08 * rockRand(x, y, 63u));
    val -= 16.0 * gouge;
    double rust = smooth(0.52, 0.68, rockFbm(u, v, 4, 32, 231u)); // pitted blotches
    h -= 0.10 * rust * rockRand(x, y, 233u);
    if (py > 1)
    {
        rust = za::max(rust, runs(u, v, 243u) * (1.0 - py / 32.0)); // run down from the seam above
    }
    const int d = za::min(za::min(px, 63 - px), za::min(py, 31 - py));
    if (d < 1)
    {
        h   = 0.0; // the seam: a gap to the plate behind
        val = 9.0;
        rust *= 0.5;
    }
    else if (d < 2)
    {
        h = za::min(h, 0.42); // the bevel: lit on its top and left
        val += py == 1 || px == 1 ? 16.0 : -18.0;
    }
    else if (d < 4 && valueNoise(u, v, 32, 237u) > 0.58)
    {
        val += 20.0; // a lip worn to the bare steel
        h -= 0.05;
        rust *= 0.3;
    }
    const double wob = 1.6 * (valueNoise(u, v, 16, 245u) - 0.5);
    for (const int ry : {4, 27})
    {
        for (int rx = 4; rx < 64; rx += 8)
        {
            const double dx = px - rx, dy = py - ry, dd = za::sqrt(dx * dx + dy * dy);
            const int    which = col * 64 + rx + row * 1000 + ry;
            const bool   gone  = rockRand(which, 0, 239u) < 0.12;
            if (dd < 1.9)
            {
                if (gone)
                {
                    h   = 0.12; // the hole it left
                    val = 10.0;
                }
                else
                {
                    h   = 0.74 + 0.26 * za::sqrt(1.0 - (dd / 1.9) * (dd / 1.9)); // its dome
                    val = 72.0 * tone - 36.0 * (dx + dy) / 2.6;
                }
            }
            else if (dd < 2.9 && dx + dy > 0.0)
            {
                val -= 26.0; // its shadow
            }
            if (!gone && dy > 1.5 && dy < 18.0 && rockRand(which, 1, 241u) < 0.55 && za::fabs(dx + wob) < 0.8 + dy * 0.05)
            {
                rust = za::max(rust, 0.9 * (1.0 - dy / 18.0)); // rust run down from it
            }
        }
    }
    val                   = za::clamp(val, 6.0, 130.0);
    rgb[0]                = val * 1.0; // (a dull grey steel, grimed)
    rgb[1]                = val * 0.98;
    rgb[2]                = val * 0.96;
    const double rl       = za::max(val, 30.0) * (0.75 + 0.5 * rockFbm(u, v, 16, 64, 247u));
    const double rustC[3] = {rl * 1.18, rl * 0.74, rl * 0.44}; // an orange-brown, its own grain
    mixed(rgb, rustC, rust);
    grimed(rgb, 0.55 * blotch(u, v, 249u, 0.45, 0.7), 0.55 * blotch(u, v, 251u, 0.55, 0.75), h);
    h = za::clamp(h, 0.0, 1.0);
}

// Wood: raw torn timber, darkened with age -- its fibres along u (wavy growth lines, the latewood darker and harder:
// standing proud), long splits deep between them with a splinter's lip torn up beside each; charred in patches (the
// char cracked in small blocks), damp stains run down.
void woodInside(int x, int y, double rgb[3], double& h)
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double warp = (valueNoise2(u, v, 2, 4, 71u) - 0.5) * 0.08 + (valueNoise2(u, v, 4, 8, 73u) - 0.5) * 0.03;
    const double w    = wrap01(v + warp);
    const double ring = 0.5 + 0.5 * za::cos(2.0 * za::piDouble * w * 18.0); // 18 growth lines a tile
    const double late = smooth(0.72, 0.95, ring);
    const double fib = valueNoise2(u, w, 3, 96, 79u) - 0.5, fib2 = valueNoise2(u, w, 8, 128, 83u) - 0.5;
    const double tone = 1.0 + (rockFbm(u, v, 2, 8, 89u) - 0.5) * 0.4;
    rgb[0]            = 94.0 * tone;
    rgb[1]            = 64.0 * tone;
    rgb[2]            = 38.0 * tone;
    scaled(rgb, 1.0 - 0.36 * late + 0.30 * fib + 0.18 * fib2);
    h                 = 0.66 + 0.12 * late + 0.20 * fib + 0.10 * fib2 + 0.12 * (rockFbm(u, v, 2, 8, 91u) - 0.5);
    const double s    = ridged(valueNoise2(u, w, 3, 40, 97u));
    const bool   gate = valueNoise2(u, v, 8, 4, 101u) > 0.42;
    if (gate && s > 0.95)
    {
        const double f = smooth(0.95, 0.99, s);
        rgb[0] *= 1.0 - 0.78 * f; // a split
        rgb[1] *= 1.0 - 0.80 * f;
        rgb[2] *= 1.0 - 0.82 * f;
        h -= 0.62 * f;
    }
    else if (gate && s > 0.89)
    {
        scaled(rgb, 1.08); // the splinter's lip, torn up
        h += 0.14;
    }
    const double charred = blotch(u, v, 253u, 0.60, 0.65);
    if (charred > 0.0)
    {
        double  c1 = 0.0, c2 = 0.0;
        za::U32 cid = 0;
        worley(u, v, c1, c2, cid, 16, 255u, 257u);
        const double crack   = 1.0 - smooth(0.0, 0.09, c2 - c1); // the char's cracks (alligatored)
        const double coal[3] = {20.0 * (1.0 - 0.5 * crack), 15.0 * (1.0 - 0.5 * crack), 11.0 * (1.0 - 0.5 * crack)};
        mixed(rgb, coal, charred);
        h -= 0.28 * charred * crack;
    }
    grimed(rgb, 0.6 * runs(u, v, 259u), 0.35 * blotch(u, v, 261u, 0.5, 0.72), h);
    h = za::clamp(h, 0.0, 1.0);
}

// Stone: the broken core of a stone wall -- angular fragments (Worley cells, warped), each its own tone, each a face
// slanted its own way and rough, deep cracks between them and fractures through them, chips; dirt in the cracks, soot,
// rusty mineral stains run down, damp grey-green patches.
void stoneInside(int x, int y, double rgb[3], double& h)
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double wu = u + 0.10 * (rockFbm(u, v, 4, 16, 111u) - 0.5), wv = v + 0.10 * (rockFbm(u, v, 4, 16, 113u) - 0.5);
    double       f1 = 0.0, f2 = 0.0, off[2] = {0.0, 0.0};
    za::U32      id = 0;
    worley(wrap01(wu), wrap01(wv), f1, f2, id, 5, 117u, 129u, off);
    const int    cell  = static_cast<int>(id);
    const double tone  = 0.66 + 0.45 * rockRand(cell, 0, 121u);
    const double ang   = 2.0 * za::piDouble * rockRand(cell, 1, 123u);
    const double plane = za::cos(ang) * off[0] + za::sin(ang) * off[1]; // along its slant, in cells
    const double slope = za::clamp(0.5 + 0.8 * plane, 0.0, 1.0);
    const double rough = rockFbm(u, v, 8, 64, 119u);
    double       val   = 62.0 * tone * (0.75 + 0.5 * rough) * (0.80 + 0.40 * slope);
    h                  = 0.66 + 0.45 * plane + 0.22 * (rough - 0.5);
    const double edge  = f2 - f1;
    if (edge < 0.08)
    {
        const double t = smooth(0.0, 0.08, edge); // between fragments: deep
        val *= 0.25 + 0.75 * t;
        h *= t;
    }
    if (ridged(valueNoise(wrap01(wu), wrap01(wv), 10, 127u)) > 0.97)
    {
        val *= 0.55; // a fracture through one
        h -= 0.25;
    }
    const double chip = smooth(0.70, 0.76, rockFbm(u, v, 16, 64, 133u));
    h -= 0.22 * chip;
    val *= 1.0 + 0.12 * chip; // (fresh broken: a little lighter)
    const double sp = rockRand(x, y, 131u);
    val *= sp > 0.97 ? 0.7 : sp < 0.02 ? 1.12 : 1.0;
    rgb[0]                = val * 1.02;
    rgb[1]                = val * 0.99;
    rgb[2]                = val * 0.93;
    const double l        = val;
    const double damp[3]  = {l * 0.72, l * 0.86, l * 0.76}; // grey-green
    const double stain[3] = {l * 1.12, l * 0.86, l * 0.60}; // rusty
    mixed(rgb, damp, 0.6 * blotch(u, v, 135u, 0.55, 0.72));
    mixed(rgb, stain, 0.5 * runs(u, v, 137u));
    grimed(rgb, 0.4 * blotch(u, v, 139u, 0.45, 0.7), 0.6 * blotch(u, v, 141u, 0.56, 0.74), h);
    h = za::clamp(h, 0.0, 1.0);
}

// Brick: the broken core of a brick wall -- courses of fired clay (32 x 16, running bond, each its own tone) standing
// out of deep ragged mortar joints, their edges broken and rounded, corners broken off to the hollow behind, chips
// (fresh clay), pits and cracks; soot-blackened patches, salt bloom along the joints.
void brickInside(int x, int y, double rgb[3], double& h)
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const int    course = y / 16, xs = (x + (course % 2 ? 16 : 0)) % rockSize, bi = xs / 32, bx = xs % 32, by = y % 16;
    const double tone  = 0.75 + 0.40 * rockRand(bi, course, 137u);
    const double grain = rockFbm(u, v, 8, 64, 139u);
    const double jag   = (valueNoise(u, v, 32, 149u) - 0.5) * 2.2; // a broken joint's ragged edge
    const double d     = za::min(za::min(bx, 31 - bx), za::min(by, 15 - by)) + jag;
    const double soot  = 0.75 * blotch(u, v, 155u, 0.5, 0.7);
    const double salt  = blotch(u, v, 159u, 0.55, 0.7);
    if (d < 1.6)
    {
        const double m        = 0.70 + 0.5 * grain; // the mortar, deep
        rgb[0]                = 66.0 * m;
        rgb[1]                = 60.0 * m;
        rgb[2]                = 52.0 * m;
        h                     = 0.10 + 0.16 * grain;
        const double white[3] = {104.0, 100.0, 92.0};
        mixed(rgb, white, 0.5 * salt);
        grimed(rgb, 0.3, soot, h);
        return;
    }
    if (rockRand(bi, course, 141u) < 0.3) // a corner broken off: the hollow behind it
    {
        const double cx = rockRand(bi, course, 143u) < 0.5 ? 0.0 : 31.0, cy = rockRand(bi, course, 145u) < 0.5 ? 0.0 : 15.0;
        const double r = 6.0 + 6.0 * rockRand(bi, course, 147u) + jag * 1.5;
        if (za::sqrt((bx - cx) * (bx - cx) + (by - cy) * (by - cy) * 1.96) < r)
        {
            const double m = 0.40 + 0.3 * grain;
            rgb[0]         = 78.0 * m;
            rgb[1]         = 62.0 * m;
            rgb[2]         = 50.0 * m;
            h              = 0.04 + 0.10 * grain;
            grimed(rgb, 0.4, soot, h);
            return;
        }
    }
    rgb[0] = 86.0 * tone;
    rgb[1] = 45.0 * tone;
    rgb[2] = 32.0 * tone;
    scaled(rgb, 0.74 + 0.5 * grain);
    h = 0.84 + 0.14 * (grain - 0.5) + 0.06 * (rockRand(bi, course, 151u) - 0.5);
    if (d < 3.6)
    {
        const double t = 1.0 - (d - 1.6) / 2.0; // its edge broken and rounded off
        h -= 0.32 * t;
        scaled(rgb, 1.0 - 0.3 * t);
        const double white[3] = {110.0, 104.0, 96.0};
        mixed(rgb, white, 0.35 * salt * t);
    }
    const double chip = smooth(0.66, 0.72, rockFbm(u, v, 8, 32, 153u)) * (d < 7.0 ? 1.0 : 0.0);
    h -= 0.28 * chip;
    scaled(rgb, 1.0 + 0.18 * chip); // (fresh clay)
    const double pit = smooth(0.68, 0.76, rockFbm(u, v, 16, 64, 151u));
    h -= 0.3 * pit;
    scaled(rgb, 1.0 - 0.5 * pit);
    if (ridged(valueNoise(u, v, 12, 157u)) > 0.965)
    {
        scaled(rgb, 0.45); // a crack
        h -= 0.4;
    }
    grimed(rgb, 0.3 * blotch(u, v, 161u, 0.45, 0.7), soot, h);
    h = za::clamp(h, 0.0, 1.0);
}

// Concrete (and plaster): grey cement with a soft mottle, aggregate stones standing out of it (some Worley cells:
// rounded, each its own grey-brown, a groove round its socket), sand, pores, spalled patches, hairline cracks; rust
// and water stains run down, damp and soot. No rebar: that is the protected core's.
void concreteInside(int x, int y, double rgb[3], double& h)
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double mottle = rockFbm(u, v, 4, 32, 161u);
    const double val    = 62.0 + (mottle - 0.5) * 30.0;
    rgb[0]              = val;
    rgb[1]              = val * 0.98;
    rgb[2]              = val * 0.93;
    h                   = 0.72 + 0.12 * (mottle - 0.5) + 0.05 * (rockRand(x, y, 177u) - 0.5);
    double  f1 = 0.0, f2 = 0.0;
    za::U32 id = 0;
    worley(u, v, f1, f2, id, 16, 163u, 175u);
    const int    cell = static_cast<int>(id);
    const double size = rockRand(cell, 2, 169u) < 0.45 ? 0.12 + 0.26 * rockRand(cell, 0, 167u) : 0.0;
    if (f1 < size)
    {
        const double t  = (0.62 + 0.45 * rockRand(cell, 3, 171u)) * (1.0 - 0.35 * f1 / size);
        const double hu = rockRand(cell, 1, 173u);
        rgb[0]          = 76.0 * t;
        rgb[1]          = (72.0 - 6.0 * hu) * t;
        rgb[2]          = (67.0 - 13.0 * hu) * t;
        h               = 0.74 + 0.20 * za::sqrt(1.0 - (f1 / size) * (f1 / size)); // standing out
    }
    else if (size > 0.0 && f1 < size + 0.06)
    {
        scaled(rgb, 0.93); // its socket's groove
        h -= 0.10;
    }
    const double spall = blotch(u, v, 181u, 0.62, 0.70);
    h -= spall * (0.22 + 0.10 * (rockFbm(u, v, 16, 64, 183u) - 0.5));
    scaled(rgb, 1.0 + 0.10 * spall);
    if (ridged(valueNoise(u, v, 6, 185u)) > 0.978)
    {
        scaled(rgb, 0.5); // a hairline crack
        h -= 0.45;
    }
    const double sp = rockRand(x, y, 179u);
    if (sp > 0.985)
    {
        scaled(rgb, 0.4); // a pore
        h = 0.15;
    }
    else if (sp > 0.9)
    {
        scaled(rgb, 1.08); // sand
    }
    const double l       = (rgb[0] + rgb[1] + rgb[2]) / 3.0;
    const double rust[3] = {l * 1.25, l * 0.80, l * 0.48};
    const double damp[3] = {l * 0.70, l * 0.80, l * 0.74};
    mixed(rgb, rust, 0.45 * runs(u, v, 187u));
    mixed(rgb, damp, 0.3 * blotch(u, v, 189u, 0.55, 0.72));
    grimed(rgb, 0.4 * blotch(u, v, 191u, 0.45, 0.7), 0.6 * blotch(u, v, 193u, 0.56, 0.74), h);
    h = za::clamp(h, 0.0, 1.0);
}

// Dirt (carvetex, his words 2026-12-12: "looks more like rocks than dirt, and way too bright"): the soil under the
// ground -- dark earth brown, a fine crumbly grain over broad swells, soft rounded clods (small warped Worley lumps,
// each its own tone), damp darker patches, a few small pebbles in their sockets, pale root hairs, grit and pores. No
// blocks and no cracks: nothing a rock has.
void dirtInside(int x, int y, double rgb[3], double& h)
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double swell = rockFbm(u, v, 4, 16, 211u);
    const double crumb = rockFbm(u, v, 16, 128, 213u);
    const double wu = u + 0.05 * (rockFbm(u, v, 8, 32, 215u) - 0.5), wv = v + 0.05 * (rockFbm(u, v, 8, 32, 217u) - 0.5);
    double       f1 = 0.0, f2 = 0.0;
    za::U32      id = 0;
    worley(wrap01(wu), wrap01(wv), f1, f2, id, 16, 219u, 221u);
    const double clod   = 1.0 - smooth(0.0, 0.75, f1); // a lump's rounded top
    const double tone   = 0.86 + 0.28 * rockRand(static_cast<int>(id), 0, 223u);
    const double warm   = rockRand(static_cast<int>(id), 1, 245u); // (some clods redder: the palette's row 7)
    const double val    = 38.0 * tone * (0.80 + 0.40 * crumb) * (0.85 + 0.30 * swell) * (0.80 + 0.28 * clod);
    rgb[0]              = val * 1.18; // (a dark umber: the palette's row 10, its dark half)
    rgb[1]              = val * (0.92 - 0.12 * warm);
    rgb[2]              = val * (0.70 - 0.22 * warm);
    h                   = 0.30 + 0.34 * swell + 0.26 * clod + 0.16 * (crumb - 0.5);
    const double damp   = blotch(u, v, 225u, 0.50, 0.68);
    const double wet[3] = {val * 0.66, val * 0.56, val * 0.44};
    mixed(rgb, wet, 0.7 * damp);
    // A pebble in some cells, standing out of its socket.
    double  p1 = 0.0, p2 = 0.0;
    za::U32 pid = 0;
    worley(u, v, p1, p2, pid, 12, 227u, 229u);
    const int    pc   = static_cast<int>(pid);
    const double size = rockRand(pc, 2, 231u) < 0.14 ? 0.10 + 0.14 * rockRand(pc, 0, 233u) : 0.0;
    if (p1 < size)
    {
        const double t = (0.8 + 0.5 * rockRand(pc, 3, 235u)) * (1.0 - 0.4 * p1 / size);
        rgb[0]         = 70.0 * t;
        rgb[1]         = 64.0 * t;
        rgb[2]         = 56.0 * t;
        h              = za::max(h, 0.6) + 0.3 * za::sqrt(1.0 - (p1 / size) * (p1 / size));
    }
    else
    {
        if (size > 0.0 && p1 < size + 0.05)
        {
            scaled(rgb, 0.8); // its socket
            h -= 0.08;
        }
        // Root hairs: thin pale threads, in patches.
        const double thread = ridged(valueNoise2(wrap01(u + 0.08 * (valueNoise(u, v, 8, 237u) - 0.5)), v, 6, 24, 239u));
        if (thread > 0.975 && valueNoise(u, v, 4, 241u) > 0.55)
        {
            const double root[3] = {92.0, 74.0, 50.0};
            mixed(rgb, root, 0.6);
            h += 0.08;
        }
        const double sp = rockRand(x, y, 243u);
        if (sp > 0.98)
        {
            scaled(rgb, 1.18); // a grain of sand
        }
        else if (sp < 0.04)
        {
            scaled(rgb, 0.72); // a pore
            h -= 0.1;
        }
    }
    h = za::clamp(h, 0.0, 1.0);
}

// The palette's nearest colour among its rows `rows` (no fullbright: every row below 14).
[[nodiscard]] za::U8 nearestIndex(const double rgb[3], const int* rows, int count)
{
    int    best  = 0;
    double bestD = 1e30;
    for (int k = 0; k < count * 16; ++k)
    {
        const int      i  = rows[k / 16] * 16 + k % 16;
        const unsigned c  = d_8to24table[i];
        const double   dr = static_cast<double>(c & 0xff) - rgb[0];
        const double   dg = static_cast<double>((c >> 8) & 0xff) - rgb[1];
        const double   db = static_cast<double>((c >> 16) & 0xff) - rgb[2];
        const double   d  = 3.0 * dr * dr + 4.0 * dg * dg + 2.0 * db * db;
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return static_cast<za::U8>(best);
}

// A built-in's own relief (insidesgrunge): its heights `h` (0..1 a texel, rockSize a side) made the normal map's
// texels into r.relief (RGBA: the normal, x along s and y up the rows as TexMgr_ShadingToNormals makes them; the height
// in alpha, 255 the top), `depth` units from 0 to 1 (the bumps; the parallax walks vr_parallax_depth as on every world
// texture). Sobel, wrapped: it tiles.
void makeRelief(Rock& r, const double* h, double depth)
{
    r.relief.resize(rockSize * rockSize * 4);
    const auto at = [&](int x, int y) { return h[wrapCell(y, rockSize) * rockSize + wrapCell(x, rockSize)] * depth; };
    for (int y = 0; y < rockSize; ++y)
    {
        for (int x = 0; x < rockSize; ++x)
        {
            const double gx  = (at(x + 1, y - 1) + 2.0 * at(x + 1, y) + at(x + 1, y + 1) - at(x - 1, y - 1) -
                                2.0 * at(x - 1, y) - at(x - 1, y + 1)) /
                               8.0;
            const double gy  = (at(x - 1, y + 1) + 2.0 * at(x, y + 1) + at(x + 1, y + 1) - at(x - 1, y - 1) -
                                2.0 * at(x, y - 1) - at(x + 1, y - 1)) /
                               8.0;
            const double len = za::sqrt(gx * gx + gy * gy + 1.0);
            za::U8*      out = r.relief.data() + (y * rockSize + x) * 4;
            out[0]           = static_cast<za::U8>(za::clamp((-gx / len * 0.5 + 0.5) * 255.0 + 0.5, 0.0, 255.0));
            out[1]           = static_cast<za::U8>(za::clamp((gy / len * 0.5 + 0.5) * 255.0 + 0.5, 0.0, 255.0));
            out[2]           = static_cast<za::U8>(za::clamp((1.0 / len * 0.5 + 0.5) * 255.0 + 0.5, 0.0, 255.0));
            out[3]           = static_cast<za::U8>(za::clamp(h[y * rockSize + x] * 255.0 + 0.5, 0.0, 255.0));
        }
    }
}

// A built-in texture: its name (the faces'), the texture manager's, how it is made: `colour` (its relief made from its
// shading, as a map texture's) or `texel` (its colour and height: its own relief, `depth` units deep), in the palette's
// `rows`.
struct Builtin
{
    const char* name;
    const char* glName;
    void (*colour)(int, int, double[3]);
    void (*texel)(int, int, double[3], double&);
    double     depth;
    const int* rows;
    int        rowCount;
};

// A built-in texture made: `b.name`, each texel's colour put in the palette's `b.rows`; its relief if it has heights.
void makeTexture(Rock& r, const Builtin& b)
{
    r.storage.resize(sizeof(texture_t) + rockSize * rockSize);
    texture_t* tx = reinterpret_cast<texture_t*>(r.storage.data());
    *tx           = texture_t{};
    q_strlcpy(tx->name, b.name, sizeof(tx->name));
    tx->width              = rockSize;
    tx->height             = rockSize;
    tx->type               = TEXTYPE_DEFAULT;
    za::U8*            out = reinterpret_cast<za::U8*>(tx + 1);
    za::Vector<double> heights;
    heights.resize(b.texel ? rockSize * rockSize : 0);
    double lum = 0.0;
    for (int y = 0; y < rockSize; ++y)
    {
        for (int x = 0; x < rockSize; ++x)
        {
            double rgb[3];
            if (b.texel)
            {
                b.texel(x, y, rgb, heights[y * rockSize + x]);
            }
            else
            {
                b.colour(x, y, rgb);
            }
            const za::U8 index    = nearestIndex(rgb, b.rows, b.rowCount);
            out[y * rockSize + x] = index;
            const unsigned c      = d_8to24table[index];
            lum += 0.299 * (c & 0xff) + 0.587 * ((c >> 8) & 0xff) + 0.114 * ((c >> 16) & 0xff);
        }
    }
    r.mean = static_cast<float>(lum / (255.0 * rockSize * rockSize));
    if (b.texel)
    {
        makeRelief(r, heights.data(), b.depth);
    }
}

constexpr int rockRows[4]     = {0, 1, 7, 10};        // greys and browns: no hue speckle
constexpr int concreteRows[6] = {0, 1, 5, 7, 10, 11}; // greys, browns and orange-browns (the rust)
constexpr int metalRows[3]    = {0, 1, 5};            // greys: steel; browns and orange-browns: rust and grime
constexpr int woodRows[4]     = {1, 5, 7, 10};        // browns and tans
constexpr int stoneRows[4]    = {0, 1, 10, 11};       // greys and grey-browns, grey-greens (damp)
constexpr int brickRows[5]    = {0, 1, 6, 7, 10};     // brick reds and browns, the mortar's greys
constexpr int cementRows[5]   = {0, 1, 5, 10, 11};    // greys and grey-browns, orange-browns (rust), grey-greens (damp)
constexpr int dirtRows[2]     = {7, 10};              // umber and warm browns (the soil), grey-browns (the pebbles)

// clang-format off
constexpr Builtin builtins[builtinTextureMax] = {
    {rockName,       "qvrgeomod:bedrock",    rockColour,     nullptr,        0.0, rockRows,     4},
    {coreName,       "qvrgeomod:concrete",   concreteColour, nullptr,        0.0, concreteRows, 6}, // (geomodprotect)
    {insideNames[0], "qvrgeomod:inmetal",    nullptr,        metalInside,    4.0, metalRows,    3}, // (geomodinsides)
    {insideNames[1], "qvrgeomod:inwood",     nullptr,        woodInside,     4.0, woodRows,     4},
    {insideNames[2], "qvrgeomod:instone",    nullptr,        stoneInside,    7.0, stoneRows,    4},
    {insideNames[3], "qvrgeomod:inbrick",    nullptr,        brickInside,    6.0, brickRows,    5},
    {insideNames[4], "qvrgeomod:inconcrete", nullptr,        concreteInside, 4.0, cementRows,   5},
    {insideNames[5], "qvrgeomod:indirt",     nullptr,        dirtInside,     5.0, dirtRows,     2}, // (carvetex)
};

// carvetex: a built-in's look, tuned live (Debug > Tunables, "Carve Look"; none: as made). Read at each draw's call
// (VR_GeomodCallLook), in the builtins' order.
struct Look
{
    const Tunable* bright;   // its colours, times
    const Tunable* contrast; // ... spread about its mean, times
    const Tunable* sat;      // ... their saturation, times
    const Tunable* relief;   // its bumps' strength and its parallax depth, times
    const Tunable* scale;    // its size on the faces (1: a texel a unit)
};
constexpr Look looks[builtinTextureMax] = {
    {&vr_geomod_look_rock_bright,     &vr_geomod_look_rock_contrast,     &vr_geomod_look_rock_sat,     &vr_geomod_look_rock_relief,     &vr_geomod_look_rock_scale},
    {}, // (the reinforced core: as made)
    {&vr_geomod_look_metal_bright,    &vr_geomod_look_metal_contrast,    &vr_geomod_look_metal_sat,    &vr_geomod_look_metal_relief,    &vr_geomod_look_metal_scale},
    {&vr_geomod_look_wood_bright,     &vr_geomod_look_wood_contrast,     &vr_geomod_look_wood_sat,     &vr_geomod_look_wood_relief,     &vr_geomod_look_wood_scale},
    {&vr_geomod_look_stone_bright,    &vr_geomod_look_stone_contrast,    &vr_geomod_look_stone_sat,    &vr_geomod_look_stone_relief,    &vr_geomod_look_stone_scale},
    {&vr_geomod_look_brick_bright,    &vr_geomod_look_brick_contrast,    &vr_geomod_look_brick_sat,    &vr_geomod_look_brick_relief,    &vr_geomod_look_brick_scale},
    {&vr_geomod_look_concrete_bright, &vr_geomod_look_concrete_contrast, &vr_geomod_look_concrete_sat, &vr_geomod_look_concrete_relief, &vr_geomod_look_concrete_scale},
    {&vr_geomod_look_dirt_bright,     &vr_geomod_look_dirt_contrast,     &vr_geomod_look_dirt_sat,     &vr_geomod_look_dirt_relief,     &vr_geomod_look_dirt_scale},
};
// clang-format on
Rock made[builtinTextureMax]; // seat-shared: the renderer's textures (one for every seat)

// The built-in `r`'s normal map: its own relief, or one made from its shading (none while normal maps are off: a
// later map load gives it one, prepareRock).
void builtinNormalMap(Rock& r, gltexture_t* glt)
{
    if (!r.relief.empty())
    {
        VR_LoadMadeReliefMap(glt, r.relief.data(), rockSize);
    }
    else
    {
        byte* texels = r.storage.data() + sizeof(texture_t);
        VR_LoadNormalMap(glt, nullptr, nullptr, texels, SRC_INDEXED, rockSize, NORMALMAP_HEIGHTS);
    }
}

// The built-in `r` (made at its first use: makeTexture's) as the texture manager's `b.glName`.
[[nodiscard]] texture_t* builtin(Rock& r, const Builtin& b)
{
    if (r.storage.empty())
    {
        makeTexture(r, b);
    }
    texture_t*   tx     = reinterpret_cast<texture_t*>(r.storage.data());
    const char*  glName = b.glName;
    gltexture_t* glt    = TexMgr_FindTexture(nullptr, glName);
    if (!glt)
    {
        byte* texels = reinterpret_cast<byte*>(tx + 1);
        glt          = TexMgr_LoadImage(nullptr,
                                        glName,
                                        rockSize,
                                        rockSize,
                                        SRC_INDEXED,
                                        texels,
                                        "",
                                        reinterpret_cast<src_offset_t>(texels),
                                        TEXPREF_MIPMAP | TEXPREF_BINDLESS);
        builtinNormalMap(r, glt);
    }
    tx->gltexture = glt;
    return glt ? tx : nullptr;
}

} // namespace

const char* bedrockTexture()
{
    const char* wanted = vr_geomod_bedrock_texture.string;
    if (wanted && wanted[0])
    {
        for (int i = 0; i < brushes::textureCount(); ++i)
        {
            const texture_t* t = brushes::textureAt(i);
            if (t && !q_strcasecmp(t->name, wanted) && brushes::usableTexture(t))
            {
                return t->name;
            }
        }
    }
    return rockName;
}

texture_t* rockTexture(const char* name)
{
    if (!name)
    {
        return nullptr;
    }
    for (int i = 0; i < builtinTextureMax; ++i)
    {
        if (!q_strcasecmp(name, builtins[i].name))
        {
            return builtin(made[i], builtins[i]);
        }
    }
    return nullptr;
}

namespace
{

// geomodinsides: quakevr/data/geomod_insides.txt's rules in its order (loadInsides), the first a wall matches wins.
struct InsideRule
{
    char glob[32]{};   // a `texture` rule's glob of the wall's texture name ("": a `material` rule)
    int  material{-1}; // a `material` rule's blastcarve::Material
    char look[16]{};   // the inside's texture ("": the wall's own)
};
za::Vector<InsideRule> insideRules; // seat-shared: read at map load (prepareRock), read by the carves (any thread)

constexpr const char* insidesPath              = "data/geomod_insides.txt";
constexpr const char* insideWords[insideCount] = {"metal", "wood", "stone", "brick", "concrete", "dirt"};

// An inside's texture by its word in the file: one of insideWords, `rock` (the bedrock's), `wall` (the wall's own:
// ""), or a texture of the map's by its name. False: none of these.
[[nodiscard]] bool insideLook(const char* word, char (&out)[16])
{
    out[0] = '\0';
    if (!q_strcasecmp(word, "wall"))
    {
        return true;
    }
    if (!q_strcasecmp(word, "rock"))
    {
        q_strlcpy(out, bedrockTexture(), sizeof(out));
        return true;
    }
    for (int k = 0; k < insideCount; ++k)
    {
        if (!q_strcasecmp(word, insideWords[k]))
        {
            q_strlcpy(out, insideNames[k], sizeof(out));
            return true;
        }
    }
    for (int i = 0; i < brushes::textureCount(); ++i)
    {
        const texture_t* t = brushes::textureAt(i);
        if (t && !q_strcasecmp(t->name, word) && brushes::usableTexture(t))
        {
            q_strlcpy(out, t->name, sizeof(out));
            return true;
        }
    }
    return false;
}

void loadInsides()
{
    insideRules.clear();
    const char* force = vr_geomod_insides_force.string; // (a test aid: every wall's inside the one named, first)
    if (force && force[0])
    {
        InsideRule r;
        q_strlcpy(r.glob, "*", sizeof(r.glob));
        if (insideLook(force, r.look))
        {
            insideRules.pushBack(r);
        }
    }
    byte* file = COM_LoadMallocFile(insidesPath, nullptr);
    if (!file)
    {
        Con_DPrintf("geomod: no %s (every cut face the wall's texture)\n", insidesPath);
        return;
    }
    const char* data = reinterpret_cast<const char*>(file);
    while ((data = COM_Parse(data)) != nullptr)
    {
        InsideRule r;
        const bool byTexture = !q_strcasecmp(com_token, "texture");
        if (!byTexture && q_strcasecmp(com_token, "material") != 0)
        {
            Con_Printf("\x02%s: \"%s\": expected \"texture <glob> <inside>\" or \"material <name> <inside>\"\n",
                       insidesPath,
                       com_token);
            break;
        }
        if ((data = COM_Parse(data)) == nullptr)
        {
            break;
        }
        if (byTexture)
        {
            q_strlcpy(r.glob, com_token, sizeof(r.glob));
        }
        for (int m = 0; !byTexture && m < static_cast<int>(blastcarve::Material::Count); ++m)
        {
            if (!q_strcasecmp(com_token, blastcarve::materialName(static_cast<blastcarve::Material>(m))))
            {
                r.material = m;
            }
        }
        const bool known = byTexture || r.material >= 0;
        if (!known)
        {
            Con_Printf("\x02%s: no material \"%s\" (unknown metal stone brick rock wood dirt)\n", insidesPath, com_token);
        }
        if ((data = COM_Parse(data)) == nullptr)
        {
            break;
        }
        if (!insideLook(com_token, r.look))
        {
            Con_Printf(
                "\x02%s: \"%s\": not an inside (metal wood stone brick concrete dirt rock wall) nor a texture of "
                "this map's\n",
                insidesPath,
                com_token);
        }
        else if (known)
        {
            insideRules.pushBack(r);
        }
    }
    free(file);
}

} // namespace

const char* insideTexture(const char* wall)
{
    if (!wall || !wall[0] || vr_geomod_insides.value == 0.f)
    {
        return wall;
    }
    for (const Builtin& b : builtins)
    {
        if (!q_strcasecmp(wall, b.name))
        {
            return wall; // (an inside's own, the bedrock's, the core's: cut again, the same)
        }
    }
    // texmarksmat: a texture marked with a material (vr_geomodtex.hpp) takes that material's inside, past the name rules.
    const bool marked   = geomodtex::marksOf(wall).material >= 0;
    const int  material = static_cast<int>(blastcarve::materialOf(wall));
    for (const InsideRule& r : insideRules)
    {
        if (r.glob[0] ? !marked && files::globMatch(za::StringView{r.glob}, za::StringView{wall}) : r.material == material)
        {
            return r.look[0] ? r.look : wall;
        }
    }
    return wall;
}

void prepareRock()
{
    geomodtex::load(); // (the textures' destruction marks: every map, as the insides)
    loadInsides();     // (every map: the file edited between maps takes)
    if (vr_geomod.value == 0.f)
    {
        return; // (carving turned on later: each made at its first piece, as before)
    }
    for (int i = 0; i < builtinTextureMax; ++i)
    {
        bool used = i < 2; // (the bedrock and the core: always)
        for (const InsideRule& r : insideRules)
        {
            used = used || !q_strcasecmp(r.look, builtins[i].name);
        }
        if (used)
        {
            const texture_t* tx = builtin(made[i], builtins[i]);
            if (tx && tx->gltexture)
            {
                builtinNormalMap(made[i], tx->gltexture); // (normal maps turned on since it was made)
            }
        }
    }
}

bool dumpBuiltins(const char* path)
{
    // Each row a built-in: its colours, lit by its relief from the top left and grazing from the right, its heights.
    constexpr int      cols = 4, w = rockSize * cols, hgt = rockSize * builtinTextureMax;
    za::Vector<za::U8> img;
    img.resize(w * hgt * 3);
    for (int i = 0; i < builtinTextureMax; ++i)
    {
        Rock& r = made[i];
        if (r.storage.empty())
        {
            makeTexture(r, builtins[i]);
        }
        const za::U8* texels = r.storage.data() + sizeof(texture_t);
        for (int y = 0; y < rockSize; ++y)
        {
            for (int x = 0; x < rockSize; ++x)
            {
                const unsigned c      = d_8to24table[texels[y * rockSize + x]];
                const double   rgb[3] = {static_cast<double>(c & 0xff),
                                         static_cast<double>((c >> 8) & 0xff),
                                         static_cast<double>((c >> 16) & 0xff)};
                double         n[3] = {0.0, 0.0, 1.0}, ht = 1.0;
                if (!r.relief.empty())
                {
                    const za::U8* p = r.relief.data() + (y * rockSize + x) * 4;
                    for (int k = 0; k < 3; ++k)
                    {
                        n[k] = p[k] / 127.5 - 1.0;
                    }
                    ht = p[3] / 255.0;
                }
                constexpr double lights[2][3] = {{-0.45, 0.45, 0.77}, {0.85, 0.0, 0.53}}; // (x along s, y up)
                for (int col = 0; col < cols; ++col)
                {
                    za::U8* o = img.data() + ((i * rockSize + y) * w + col * rockSize + x) * 3;
                    for (int k = 0; k < 3; ++k)
                    {
                        double v = rgb[k];
                        if (col == 1 || col == 2)
                        {
                            const double* l = lights[col - 1];
                            v *= 0.3 + 0.9 * za::max(0.0, n[0] * l[0] + n[1] * l[1] + n[2] * l[2]);
                        }
                        else if (col == 3)
                        {
                            v = ht * 255.0;
                        }
                        o[k] = static_cast<za::U8>(za::clamp(v, 0.0, 255.0));
                    }
                }
            }
        }
    }
    return Image_WritePNGPath(path, img.data(), w, hgt, 24, true); // (top row first)
}

int madeRockTextures(texture_t* out[builtinTextureMax])
{
    int n = 0;
    for (Rock& r : made)
    {
        texture_t* tx = r.storage.empty() ? nullptr : reinterpret_cast<texture_t*>(r.storage.data());
        if (tx && tx->gltexture)
        {
            out[n++] = tx;
        }
    }
    return n;
}

} // namespace qvr::geomod

namespace qvr::geomod
{
namespace
{

static_assert(builtinTextureMax == QVR_GEOMOD_LOOKS, "the frame data's CarveLook has a row a built-in");

// The built-in `i`'s tuned look as the world shader reads it (the frame data's CarveLook row): x its saturation, y
// and z its colours' scale and offset (the contrast about its mean, then the brightness, as one multiply-add), w its
// texture coordinates' scale (1 over its size). 1 1 0 1 (`plain`): as made (no rows, or not made yet).
struct LookRow
{
    float v[4];
    bool  plain;
};

[[nodiscard]] LookRow lookRow(const int i)
{
    const Rock& r = made[i];
    const Look& l = looks[i];
    if (!l.bright || r.storage.empty())
    {
        return {{1.f, 1.f, 0.f, 1.f}, true};
    }
    const float bright   = za::clamp(l.bright->value, 0.f, 8.f);
    const float contrast = za::clamp(l.contrast->value, 0.f, 8.f);
    LookRow     out{{za::clamp(l.sat->value, 0.f, 8.f),
                     bright * contrast,
                     bright * (1.f - contrast) * r.mean,
                     1.f / za::clamp(l.scale->value, 0.125f, 8.f)},
                    false};
    out.plain = out.v[0] == 1.f && out.v[1] == 1.f && out.v[2] == 0.f && out.v[3] == 1.f;
    return out;
}

} // namespace
} // namespace qvr::geomod

// carvetex -- R_BModelCallCache (r_world.c), once a texture a draw: a built-in's tuned look for the world shader's
// call. Returns the call's flag bits naming its look's row in the frame data (QVR_CF_LOOK: 1 + the built-in's
// index, from bit 8; 0 when its look is as made: the shader skips it); its relief goes on `extmat`'s generated
// normal and height strengths (x, w). Any other texture: 0, `extmat` as it is. (questr29b: the look was a vec4 in
// every call and a flat varying on every world vertex; now only a carved inside's fragments read it.)
extern "C" unsigned VR_GeomodCallLook(const texture_t* t, float extmat[4])
{
    using namespace qvr::geomod;
    if (!t)
    {
        return 0u;
    }
    for (int i = 0; i < builtinTextureMax; ++i)
    {
        const Rock& r = made[i];
        const Look& l = looks[i];
        if (!l.bright || r.storage.empty() || t != reinterpret_cast<const texture_t*>(r.storage.data()))
        {
            continue;
        }
        const float relief = za::clamp(l.relief->value, 0.f, 16.f);
        extmat[0] *= relief;
        extmat[3] *= relief;
        return lookRow(i).plain ? 0u : static_cast<unsigned>(i + 1) << 8;
    }
    return 0u;
}

// R_SetupView: every built-in's look for the frame data (CarveLook), read by the calls VR_GeomodCallLook flagged.
extern "C" void VR_GeomodLooksFrame(float out[QVR_GEOMOD_LOOKS][4])
{
    using namespace qvr::geomod;
    for (int i = 0; i < builtinTextureMax; ++i)
    {
        const LookRow row = lookRow(i);
        out[i][0]         = row.v[0];
        out[i][1]         = row.v[1];
        out[i][2]         = row.v[2];
        out[i][3]         = row.v[3];
    }
}
