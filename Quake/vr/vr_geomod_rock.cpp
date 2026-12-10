// vr_geomod_rock.cpp -- the carved world's bedrock texture (vr_geomod.hpp, "The bedrock's look"): one dark rock for
// every bedrock face on every map (geomodC, his words 2026-12-10: "force the 'bedrock' to use a specific rocky darkened
// texture"), made at load -- no id asset. Tileable noise: Worley cells (blocks of stone, each its own tone) with cracks
// sunk between them, over value-noise fBm (the grain); a dark grey-brown, put in the Quake palette (no fullbright
// colour), mipmapped, with the normal map the world's textures get from their heights (the cracks deepest). Laid as the
// world lays a texture (a texel a unit, Quake's default axes): its 128 repeat every 128 units, unstretched on a cut.
// The reinforced core's (geomodprotect: coreTexture) are made the same way: concrete with rebar (concreteColour), or
// riveted blue-grey steel plates (steelColour), as vr_geomod_protect_look picks.

#include "q_types.h"
#include "q_stdinc.h"
#include "common.h"
#include "mathlib.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "strl_fn.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_api_render.h"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"

namespace qvr::geomod
{
namespace
{

constexpr int         rockSize       = 128; // texels a side (a texel a unit on the faces)
constexpr int         rockCells      = 4;   // blocks across it (Worley's grid)
constexpr const char* rockGlName     = "qvrgeomod:bedrock";
constexpr const char* steelGlName    = "qvrgeomod:core";     // (geomodprotect)
constexpr const char* concreteGlName = "qvrgeomod:concrete"; // (geomodprotect)

struct Rock
{
    za::Vector<za::U8> storage; // texture_t, then its texels (as Mod_LoadTextures lays them out: vr_ladders.cpp's)
};
Rock rock;     // seat-shared: the renderer's texture (one for every seat)
Rock steel;    // seat-shared: the reinforced core's steel (geomodprotect), the same
Rock concrete; // seat-shared: its concrete and rebar, the same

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

// Value noise over the texture (u, v in 0..1) with `cells` lattice cells a side, wrapped: it tiles.
[[nodiscard]] double valueNoise(double u, double v, int cells, za::U32 seed)
{
    const double x = u * cells, y = v * cells;
    const int    x0 = static_cast<int>(za::floor(x)), y0 = static_cast<int>(za::floor(y));
    const double fx = x - x0, fy = y - y0;
    const double sx = fx * fx * (3.0 - 2.0 * fx), sy = fy * fy * (3.0 - 2.0 * fy);
    const auto   at = [&](int i, int j) { return rockRand(wrapCell(i, cells), wrapCell(j, cells), seed); };
    const double a  = at(x0, y0) + (at(x0 + 1, y0) - at(x0, y0)) * sx;
    const double b  = at(x0, y0 + 1) + (at(x0 + 1, y0 + 1) - at(x0, y0 + 1)) * sx;
    return a + (b - a) * sy;
}

// Worley over the texture (wrapped): the nearest and second-nearest feature points' distances (in cells), and the
// nearest's cell (its stone's tone).
void worley(double u, double v, double& f1, double& f2, za::U32& id)
{
    const double x = u * rockCells, y = v * rockCells;
    const int    cx = static_cast<int>(za::floor(x)), cy = static_cast<int>(za::floor(y));
    f1 = f2 = 1e9;
    id      = 0;
    for (int j = -1; j <= 1; ++j)
    {
        for (int i = -1; i <= 1; ++i)
        {
            const int    gx = wrapCell(cx + i, rockCells), gy = wrapCell(cy + j, rockCells);
            const double px = cx + i + 0.15 + 0.7 * rockRand(gx, gy, 11u);
            const double py = cy + j + 0.15 + 0.7 * rockRand(gx, gy, 23u);
            const double d  = za::sqrt((px - x) * (px - x) + (py - y) * (py - y));
            if (d < f1)
            {
                f2 = f1;
                f1 = d;
                id = static_cast<za::U32>(gy * rockCells + gx);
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

// The reinforced core's colour at texel (x, y) (geomodprotect): riveted steel plates, blue-grey -- two rows of plates
// 64 by 64 a side, the second row's offset by half a plate; dark seams, each plate's edge bevelled (lit from the top
// left), a line of rivets round it, brushed streaks along it, its own tone, a little rust in the seams and round the
// rivets. Tiles at 128.
void steelColour(int x, int y, double rgb[3])
{
    constexpr int plate = 64;
    const int     row   = y / plate;
    const int     px = ((x + (row % 2) * plate / 2) % rockSize) % plate, py = y % plate;
    const int     id = row * 4 + ((x + (row % 2) * plate / 2) % rockSize) / plate;
    const double  e  = za::min(za::min(px, plate - 1 - px), za::min(py, plate - 1 - py));
    const double  u = (x + 0.5) / rockSize, v = (y + 0.5) / rockSize;
    const double  streak = rockFbm(wrap01(u * 0.125 + 0.37 * id), v, 16, 128, 404u) - 0.5;
    const double  grime  = rockFbm(u, v, 4, 32, 505u);
    double        lum    = 0.64 + (rockRand(id, 0, 61u) - 0.5) * 0.10 + 0.10 * streak;
    // The bevel: lighter on the plate's top and left edges, darker on its bottom and right.
    if (e < 3.0)
    {
        const bool lit = (px < 3 && px <= py) || (py < 3 && py < px);
        lum += lit ? 0.16 : -0.16;
    }
    // The rivets: every 14 texels along a line 6 in from the edge; a dome lit from the top left.
    double rivet = 0.0;
    for (int k = 0; k < 5; ++k)
    {
        const double along   = 4.0 + k * 14.0;
        const double c[4][2] = {{along, 6.0}, {along, plate - 7.0}, {6.0, along}, {plate - 7.0, along}};
        for (const auto& p : c)
        {
            const double dx = px - p[0], dy = py - p[1], d = za::sqrt(dx * dx + dy * dy);
            if (d < 2.4)
            {
                rivet = za::max(rivet, 1.0 - d / 2.4);
                lum   = 0.62 + 0.25 * (-(dx + dy) / 3.4) * (1.0 - d / 2.4) + 0.12 * (1.0 - d / 2.4);
            }
            else if (d < 3.4)
            {
                lum -= 0.10 * (3.4 - d); // (its shadow ring)
            }
        }
    }
    if (e < 1.0)
    {
        lum = 0.12; // (the seam)
    }
    lum = za::clamp(lum, 0.05, 0.9);
    // Rust: in the seams and round the rivets, where the grime is.
    const double rust = za::clamp((grime - 0.55) / 0.2, 0.0, 1.0) * (e < 5.0 || rivet > 0.0 ? 0.8 : 0.25);
    rgb[0]            = lum * (138.0 + 40.0 * rust);
    rgb[1]            = lum * (158.0 - 30.0 * rust);
    rgb[2]            = lum * (184.0 - 80.0 * rust);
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

constexpr int rockRows[4]     = {0, 1, 7, 10};               // greys and browns: no hue speckle
constexpr int steelRows[8]    = {0, 1, 2, 5, 7, 10, 11, 13}; // greys, blue-greys, browns (the rust)
constexpr int concreteRows[6] = {0, 1, 5, 7, 10, 11};        // greys, browns and orange-browns (the rust)

// The built-in `r` (made at its first use: makeTexture's) as the texture manager's `glName`.
[[nodiscard]] texture_t* builtin(Rock&       r,
                                 const char* name,
                                 const char* glName,
                                 void (*colour)(int, int, double[3]),
                                 const int* rows,
                                 int        rowCount)
{
    if (r.storage.empty())
    {
        makeTexture(r, name, colour, rows, rowCount);
    }
    texture_t*   tx  = reinterpret_cast<texture_t*>(r.storage.data());
    gltexture_t* glt = TexMgr_FindTexture(nullptr, glName);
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
    if (!q_strcasecmp(name, rockName))
    {
        return builtin(rock, rockName, rockGlName, rockColour, rockRows, 4);
    }
    if (!q_strcasecmp(name, concreteCoreName))
    {
        return builtin(concrete, concreteCoreName, concreteGlName, concreteColour, concreteRows, 6);
    }
    if (!q_strcasecmp(name, steelCoreName))
    {
        return builtin(steel, steelCoreName, steelGlName, steelColour, steelRows, 8);
    }
    return nullptr;
}

const char* coreTexture()
{
    return vr_geomod_protect_look.value >= 0.5f ? steelCoreName : concreteCoreName;
}

bool isCoreTexture(const char* name)
{
    return name && (!q_strcasecmp(name, concreteCoreName) || !q_strcasecmp(name, steelCoreName));
}

} // namespace qvr::geomod
