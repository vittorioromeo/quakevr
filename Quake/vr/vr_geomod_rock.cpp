// vr_geomod_rock.cpp -- the carved world's bedrock texture (vr_geomod.hpp, "The bedrock's look"): one dark rock for
// every bedrock face on every map (geomodC, his words 2026-12-10: "force the 'bedrock' to use a specific rocky darkened
// texture"), made at load -- no id asset. Tileable noise: Worley cells (blocks of stone, each its own tone) with cracks
// sunk between them, over value-noise fBm (the grain); a dark grey-brown, put in the Quake palette (no fullbright
// colour), mipmapped, with the normal map the world's textures get from their heights (the cracks deepest). Laid as the
// world lays a texture (a texel a unit, Quake's default axes): its 128 repeat every 128 units, unstretched on a cut.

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
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_api_render.h"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"

namespace qvr::geomod
{
namespace
{

constexpr int         rockSize   = 128; // texels a side (a texel a unit on the faces)
constexpr int         rockCells  = 4;   // blocks across it (Worley's grid)
constexpr const char* rockGlName = "qvrgeomod:bedrock";

struct Rock
{
    za::Vector<za::U8> storage; // texture_t, then its texels (as Mod_LoadTextures lays them out: vr_ladders.cpp's)
};
Rock rock; // seat-shared: the renderer's texture (one for every seat)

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

// The palette's nearest colour among its greys and browns (rows 0, 1, 7 and 10: no hue speckle, no fullbright).
[[nodiscard]] za::U8 nearestIndex(const double rgb[3])
{
    constexpr int rows[4] = {0, 1, 7, 10};
    int           best    = 0;
    double        bestD   = 1e30;
    for (int k = 0; k < 64; ++k)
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

void makeRock()
{
    rock.storage.resize(sizeof(texture_t) + rockSize * rockSize);
    texture_t* tx = reinterpret_cast<texture_t*>(rock.storage.data());
    *tx           = texture_t{};
    q_strlcpy(tx->name, rockName, sizeof(tx->name));
    tx->width   = rockSize;
    tx->height  = rockSize;
    tx->type    = TEXTYPE_DEFAULT;
    za::U8* out = reinterpret_cast<za::U8*>(tx + 1);
    for (int y = 0; y < rockSize; ++y)
    {
        for (int x = 0; x < rockSize; ++x)
        {
            double rgb[3];
            rockColour(x, y, rgb);
            out[y * rockSize + x] = nearestIndex(rgb);
        }
    }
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
    if (!name || q_strcasecmp(name, rockName))
    {
        return nullptr;
    }
    if (rock.storage.empty())
    {
        makeRock();
    }
    texture_t*   tx  = reinterpret_cast<texture_t*>(rock.storage.data());
    gltexture_t* glt = TexMgr_FindTexture(nullptr, rockGlName);
    if (!glt)
    {
        byte* texels = reinterpret_cast<byte*>(tx + 1);
        glt          = TexMgr_LoadImage(nullptr,
                                        rockGlName,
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

} // namespace qvr::geomod
