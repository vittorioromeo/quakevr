// vr_geomod_rock.cpp -- the carved world's bedrock texture (vr_geomod.hpp, "The bedrock's look"): one dark rock for
// every bedrock face on every map (geomodC, his words 2026-12-10: "force the 'bedrock' to use a specific rocky darkened
// texture"), made at load -- no id asset. Tileable noise: Worley cells (blocks of stone, each its own tone) with cracks
// sunk between them, over value-noise fBm (the grain); a dark grey-brown, put in the Quake palette (no fullbright
// colour), mipmapped, with the normal map the world's textures get from their heights (the cracks deepest). Laid as the
// world lays a texture (a texel a unit, Quake's default axes): its 128 repeat every 128 units, unstretched on a cut.
// The reinforced core's (geomodprotect: coreName) is made the same way: concrete with rebar (concreteColour). So are
// the walls' insides (geomodinsides: insideNames, by the wall's material through quakevr/data/geomod_insides.txt --
// insideTexture, loadInsides): steel plates, timber, stone, brick, concrete (the *InsideColour functions).

#include "q_types.h"
#include "q_stdinc.h"
#include "common.h"
#include "mathlib.h"
#include "gl_model.h"
#include "gl_texmgr.h"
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
    za::Vector<za::U8> storage; // texture_t, then its texels (as Mod_LoadTextures lays them out: vr_ladders.cpp's)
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
// texel a unit as the world's, lit from the top left like the rock and the core.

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

// Metal: dark brushed steel plates (64 x 32, staggered rows, each its own tone and a sheen across it) behind bevelled
// seams, a row of rivets along each plate's top and bottom, slanted scratches and small gouges where it tore.
void metalInsideColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const int    row = y / 32, xs = (x + (row % 2 ? 16 : 0)) % rockSize, col = xs / 64, px = xs % 64, py = y % 32;
    const double tone = 0.80 + 0.40 * rockRand(col, row, 5u);
    const double sheen = ((px - 32) * (rockRand(col, row, 7u) - 0.5) + (py - 16) * (rockRand(col, row, 9u) - 0.5)) / 24.0;
    double val = 56.0 * tone * (1.0 + 0.35 * sheen);
    val += (valueNoise2(u, v, 4, 128, 31u) - 0.5) * 30.0 + (valueNoise2(u, v, 16, 64, 37u) - 0.5) * 14.0; // brushed
    val += (rockFbm(u, v, 4, 16, 41u) - 0.5) * 30.0;                                                      // stains
    // Scratches: two slants (v - u and v + 2u: whole turns, so they tile), each only in patches.
    constexpr int slants[2] = {-1, 2};
    for (int k = 0; k < 2; ++k)
    {
        const za::U32 seed = 53u + static_cast<za::U32>(k) * 6u;
        const double  r    = ridged(valueNoise2(u, wrap01(v + slants[k] * u), 3, 24, seed));
        if (r > 0.965 && valueNoise2(u, v, 4, 4, seed + 1u) > 0.45)
        {
            val += 40.0 * (r - 0.965) / 0.035;
        }
    }
    val -= 45.0 * smooth(0.70, 0.76, rockFbm(u, v, 16, 64, 61u)); // gouges
    const int d = za::min(za::min(px, 63 - px), za::min(py, 31 - py));
    if (d < 1)
    {
        val = 22.0; // the seam
    }
    else if (d < 2)
    {
        val += py == 1 || px == 1 ? 34.0 : -26.0; // the plate's bevel: lit on its top and left
    }
    for (const int ry : {4, 27})
    {
        for (int rx = 4; rx < 64; rx += 8)
        {
            const double dx = px - rx, dy = py - ry, dd = za::sqrt(dx * dx + dy * dy);
            if (dd < 1.8)
            {
                val = 80.0 * tone - 40.0 * (dx + dy) / 2.6; // a rivet's dome
            }
            else if (dd < 2.8 && dx + dy > 0.0)
            {
                val -= 30.0; // its shadow
            }
        }
    }
    val    = za::clamp(val, 8.0, 170.0);
    rgb[0] = val * 0.96; // (a cold steel)
    rgb[1] = val * 0.98;
    rgb[2] = val * 1.07;
}

// Wood: raw torn timber -- lighter than a weathered plank's face -- its fibres along u (wavy growth lines, latewood
// darker), long dark splits between them with a lit splinter's lip beside each.
void woodInsideColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double warp = (valueNoise2(u, v, 2, 4, 71u) - 0.5) * 0.08 + (valueNoise2(u, v, 4, 8, 73u) - 0.5) * 0.03;
    const double w    = wrap01(v + warp);
    const double ring = 0.5 + 0.5 * za::cos(2.0 * za::piDouble * w * 18.0); // 18 growth lines a tile
    const double late = smooth(0.72, 0.95, ring);
    const double fib = valueNoise2(u, w, 3, 96, 79u) - 0.5, fib2 = valueNoise2(u, w, 8, 128, 83u) - 0.5;
    const double tone = 1.0 + (rockFbm(u, v, 2, 8, 89u) - 0.5) * 0.35;
    rgb[0]            = 132.0 * tone;
    rgb[1]            = 94.0 * tone;
    rgb[2]            = 56.0 * tone;
    scaled(rgb, 1.0 - 0.32 * late + 0.30 * fib + 0.18 * fib2);
    const double s    = ridged(valueNoise2(u, w, 3, 40, 97u));
    const bool   gate = valueNoise2(u, v, 8, 4, 101u) > 0.45;
    if (gate && s > 0.95)
    {
        const double f = smooth(0.95, 0.99, s);
        rgb[0] *= 1.0 - 0.70 * f; // a split
        rgb[1] *= 1.0 - 0.73 * f;
        rgb[2] *= 1.0 - 0.75 * f;
    }
    else if (gate && s > 0.90)
    {
        scaled(rgb, 1.11); // the splinter's lit lip
    }
}

// Stone: the broken core of a stone wall -- angular fragments (Worley cells, warped), each its own tone and lit across
// its own slant, dark fractures between them and through them, chips.
void stoneInsideColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double wu = u + 0.10 * (rockFbm(u, v, 4, 16, 111u) - 0.5), wv = v + 0.10 * (rockFbm(u, v, 4, 16, 113u) - 0.5);
    double       f1 = 0.0, f2 = 0.0, off[2] = {0.0, 0.0};
    za::U32      id = 0;
    worley(wrap01(wu), wrap01(wv), f1, f2, id, 5, 117u, 129u, off);
    const int    cell  = static_cast<int>(id);
    const double tone  = 0.72 + 0.45 * rockRand(cell, 0, 121u);
    const double ang   = 2.0 * za::piDouble * rockRand(cell, 1, 123u);
    const double slope = za::clamp(0.5 + 0.8 * (za::cos(ang) * off[0] + za::sin(ang) * off[1]), 0.0, 1.0);
    double       val   = 86.0 * tone * (0.80 + 0.40 * rockFbm(u, v, 8, 64, 119u)) * (0.80 + 0.40 * slope);
    const double edge  = f2 - f1;
    if (edge < 0.06)
    {
        val *= 0.30 + 0.70 * smooth(0.0, 0.06, edge); // between fragments
    }
    if (ridged(valueNoise(wrap01(wu), wrap01(wv), 10, 127u)) > 0.97)
    {
        val *= 0.6; // a fracture through one
    }
    const double sp = rockRand(x, y, 131u);
    val *= sp > 0.97 ? 0.7 : sp < 0.02 ? 1.15 : 1.0;
    rgb[0] = val * 1.02;
    rgb[1] = val * 0.99;
    rgb[2] = val * 0.93;
}

// Brick: the broken core of a brick wall -- courses of fired clay (32 x 16, running bond, each its own tone) in ragged
// mortar joints, their broken edges in shadow, corners broken off to the hollow behind, pits and cracks.
void brickInsideColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const int    course = y / 16, xs = (x + (course % 2 ? 16 : 0)) % rockSize, bi = xs / 32, bx = xs % 32, by = y % 16;
    const double tone  = 0.80 + 0.38 * rockRand(bi, course, 137u);
    const double grain = rockFbm(u, v, 8, 64, 139u);
    const double jag   = (valueNoise(u, v, 32, 149u) - 0.5) * 2.2; // a broken joint's ragged edge
    const double d     = za::min(za::min(bx, 31 - bx), za::min(by, 15 - by)) + jag;
    if (d < 1.6)
    {
        const double m = 0.75 + 0.5 * grain; // the mortar
        rgb[0]         = 86.0 * m;
        rgb[1]         = 80.0 * m;
        rgb[2]         = 70.0 * m;
        return;
    }
    if (rockRand(bi, course, 141u) < 0.3) // a corner broken off: the hollow behind it
    {
        const double cx = rockRand(bi, course, 143u) < 0.5 ? 0.0 : 31.0, cy = rockRand(bi, course, 145u) < 0.5 ? 0.0 : 15.0;
        const double r = 6.0 + 6.0 * rockRand(bi, course, 147u) + jag * 1.5;
        if (za::sqrt((bx - cx) * (bx - cx) + (by - cy) * (by - cy) * 1.96) < r)
        {
            const double m = 0.45 + 0.3 * grain;
            rgb[0]         = 95.0 * m;
            rgb[1]         = 80.0 * m;
            rgb[2]         = 66.0 * m;
            return;
        }
    }
    rgb[0] = 114.0 * tone;
    rgb[1] = 62.0 * tone;
    rgb[2] = 44.0 * tone;
    scaled(rgb, 0.78 + 0.44 * grain);
    if (d < 2.6)
    {
        scaled(rgb, 0.72); // the brick's broken edge in shadow
    }
    scaled(rgb, 1.0 - 0.5 * smooth(0.68, 0.76, rockFbm(u, v, 16, 64, 151u))); // pits
    if (ridged(valueNoise(u, v, 12, 157u)) > 0.965)
    {
        scaled(rgb, 0.45); // a crack
    }
}

// Concrete (and plaster): grey cement with a soft mottle, aggregate stones (some Worley cells: rounded, lit in the
// middle, each its own grey-brown, a shadow round its socket), sand and pores. No rebar: that is the protected core's.
void concreteInsideColour(int x, int y, double rgb[3])
{
    const double u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double val = 90.0 + (rockFbm(u, v, 4, 32, 161u) - 0.5) * 40.0;
    rgb[0]           = val;
    rgb[1]           = val * 0.98;
    rgb[2]           = val * 0.94;
    double  f1 = 0.0, f2 = 0.0;
    za::U32 id = 0;
    worley(u, v, f1, f2, id, 16, 163u, 175u);
    const int    cell = static_cast<int>(id);
    const double size = rockRand(cell, 2, 169u) < 0.45 ? 0.12 + 0.26 * rockRand(cell, 0, 167u) : 0.0;
    if (f1 < size)
    {
        const double t = (0.55 + 0.6 * rockRand(cell, 3, 171u)) * (1.0 - 0.35 * f1 / size);
        const double h = rockRand(cell, 1, 173u);
        rgb[0]         = 96.0 * t;
        rgb[1]         = (91.0 - 6.0 * h) * t;
        rgb[2]         = (85.0 - 13.0 * h) * t;
    }
    else if (size > 0.0 && f1 < size + 0.06)
    {
        scaled(rgb, 0.82); // its socket's shadow
    }
    const double sp = rockRand(x, y, 179u);
    scaled(rgb, sp > 0.985 ? 0.45 : sp > 0.9 ? 1.08 : 1.0); // pores, sand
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

// A built-in texture made: `name`, each texel colour(x, y) put in the palette's `rows`.
void makeTexture(Rock& r, const char* name, void (*colour)(int, int, double[3]), const int* rows, int rowCount)
{
    r.storage.resize(sizeof(texture_t) + rockSize * rockSize);
    texture_t* tx = reinterpret_cast<texture_t*>(r.storage.data());
    *tx           = texture_t{};
    q_strlcpy(tx->name, name, sizeof(tx->name));
    tx->width   = rockSize;
    tx->height  = rockSize;
    tx->type    = TEXTYPE_DEFAULT;
    za::U8* out = reinterpret_cast<za::U8*>(tx + 1);
    for (int y = 0; y < rockSize; ++y)
    {
        for (int x = 0; x < rockSize; ++x)
        {
            double rgb[3];
            colour(x, y, rgb);
            out[y * rockSize + x] = nearestIndex(rgb, rows, rowCount);
        }
    }
}

constexpr int rockRows[4]     = {0, 1, 7, 10};        // greys and browns: no hue speckle
constexpr int concreteRows[6] = {0, 1, 5, 7, 10, 11}; // greys, browns and orange-browns (the rust)
constexpr int metalRows[2]    = {0, 2};               // greys and blue-greys: steel
constexpr int woodRows[4]     = {1, 5, 7, 10};        // browns and tans
constexpr int stoneRows[3]    = {0, 1, 10};           // greys and grey-browns
constexpr int brickRows[5]    = {0, 1, 6, 7, 10};     // brick reds and browns, the mortar's greys
constexpr int cementRows[3]   = {0, 1, 10};           // greys and grey-browns

// A built-in texture: its name (the faces'), the texture manager's, how it is made.
struct Builtin
{
    const char* name;
    const char* glName;
    void (*colour)(int, int, double[3]);
    const int* rows;
    int        rowCount;
};
// clang-format off
constexpr Builtin builtins[builtinTextureMax] = {
    {rockName,       "qvrgeomod:bedrock",    rockColour,           rockRows,     4},
    {coreName,       "qvrgeomod:concrete",   concreteColour,       concreteRows, 6}, // (geomodprotect)
    {insideNames[0], "qvrgeomod:inmetal",    metalInsideColour,    metalRows,    2}, // (geomodinsides)
    {insideNames[1], "qvrgeomod:inwood",     woodInsideColour,     woodRows,     4},
    {insideNames[2], "qvrgeomod:instone",    stoneInsideColour,    stoneRows,    3},
    {insideNames[3], "qvrgeomod:inbrick",    brickInsideColour,    brickRows,    5},
    {insideNames[4], "qvrgeomod:inconcrete", concreteInsideColour, cementRows,   3},
};
// clang-format on
Rock made[builtinTextureMax]; // seat-shared: the renderer's textures (one for every seat)

// The built-in `r` (made at its first use: makeTexture's) as the texture manager's `b.glName`.
[[nodiscard]] texture_t* builtin(Rock& r, const Builtin& b)
{
    if (r.storage.empty())
    {
        makeTexture(r, b.name, b.colour, b.rows, b.rowCount);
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
        VR_LoadNormalMap(glt, nullptr, nullptr, texels, SRC_INDEXED, rockSize, NORMALMAP_HEIGHTS);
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
constexpr const char* insideWords[insideCount] = {"metal", "wood", "stone", "brick", "concrete"};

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
                "\x02%s: \"%s\": not an inside (metal wood stone brick concrete rock wall) nor a texture of "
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
    // texmarksmat: a texture marked with a material (Texture Marks) takes that material's inside, past the name rules.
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
            (void)builtin(made[i], builtins[i]);
        }
    }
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
