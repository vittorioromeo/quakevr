// vr_carvedtext.cpp -- see vr_carvedtext.hpp.

#include "vr_carvedtext.hpp"

#include "q_defs.h"
#include "common.h"
#include "client.h"
#include "console.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "render.h"

#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_asset_cache.hpp"
#include "vr_ctrlicons.hpp"
#include "vr_mem.hpp"
#include "vr_modellight.hpp"
#include "vr_portals.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_trace_client.hpp"
#include "vr_worldtext.hpp"
#include "tunables/vr_tunables_misc_c.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <stddef.h>
#include <string.h>

extern "C" byte char_texture_data[256 * 10 * 10]; // gl_draw.c: conchars, 16 x 16 cells of 10 x 10 (8 x 8 and a border)

namespace qvr::carvedtext
{
namespace
{

// The letters' picture (makeFont): characters 32 to 127 of the console font, each font pixel `grain` texels square,
// with `margin` clear pixels round its 8 x 8. Distances in it reach `spread` pixels.
constexpr int pixels = 8, grain = 6, margin = 2, spread = 2;
constexpr int cellSize  = (pixels + 2 * margin) * grain;
constexpr int firstChar = 32, charCount = 96, columns = 16;
constexpr int pictureWidth = columns * cellSize, pictureHeight = charCount / columns * cellSize;

constexpr const char* continueToken = "{continue}"; // a text that is the newest save's description (describeSave)

// The line. A capital fills rows 1 to 6 of a font pixel's 8; a row is 9 of them down. Across, in texels: between two
// letters a pixel and a half (their own widths: the font's cells would leave holes beside an I), and what a space adds.
constexpr int   capTall = 6, capTop = 1, lineStep = 9;
constexpr int   letterGap = grain * 3 / 2, wordGap = grain * 7 / 2;
constexpr float drawReach = 1800.f;
constexpr int   maxLights = 8; // CutLights
constexpr int   mapLights = 5; // of them the map's at most, the rest for the moving ones

// How wood is cut (vr_carvedtext_glsl.h's Cut and Paint).
constexpr float floorDepth = 8.f;  // texels (a capital is capTall * grain of them)
constexpr float brink      = 0.5f; // its rounding, texels
constexpr float around     = 45.f; // the light from all round, beside what a map light at 100 gives

// How it is burnt (hubgate; vr_carved_burn picks one, the pictures' way to compare). What the wood is multiplied by:
// `wood` the stroke's scorched wood, `grain` how strongly the grain shows in it, `vary` how far one letter's tone is
// from another's; `burnt` the black of the rim, `rim` texels wide inside the letter's edge (`heart` 1: along the
// stroke's middle instead); `stain` the band outside it, `band` texels. `thin`: the stroke's edges that far in.
// The cut's edges at its brink, so that it reads as deep from any side: the upper left one in shadow, the lower right
// one lit, where the char is worn to the wood: `lit`, `edge` texels wide.
struct Burn
{
    glm::vec3 wood;
    float     grain, vary;
    glm::vec3 burnt;
    float     rim, heart;
    glm::vec3 stain;
    float     band, thin;
    glm::vec3 lit;
    float     edge;
    float     slope; // the groove's walls: down so many times as far as across
};
// clang-format off
constexpr Burn burns[] = {
    // the first letters' (hubtext): flat black, the dark band outside
    {{0.15f, 0.12f, 0.105f}, 0.f, 0.f, {0.15f, 0.12f, 0.105f}, 0.f, 0.f, {0.50f, 0.41f, 0.34f}, 3.5f, 0.f, {0.64f, 0.525f, 0.42f}, 2.f, 3.f},
    // Burnt Rim: scorched wood, black along the inside of its edge
    {{0.46f, 0.31f, 0.215f}, 0.85f, 0.55f, {0.13f, 0.098f, 0.08f}, 1.35f, 0.f, {0.64f, 0.54f, 0.45f}, 0.6f, 0.1f, {0.64f, 0.49f, 0.37f}, 1.f, 3.1f},
    // Burnt Heart: black along the stroke's middle, scorched wood up to its edges
    {{0.46f, 0.31f, 0.215f}, 0.85f, 0.55f, {0.12f, 0.09f, 0.075f}, 1.5f, 1.f, {0.66f, 0.56f, 0.47f}, 0.6f, 0.f, {0.64f, 0.49f, 0.37f}, 1.f, 3.f},
    // Scorched Wood: one even, very dark brown with the grain in it
    {{0.29f, 0.197f, 0.14f}, 1.f, 0.7f, {0.29f, 0.197f, 0.14f}, 0.f, 0.f, {0.60f, 0.50f, 0.42f}, 0.8f, 0.f, {0.58f, 0.455f, 0.35f}, 1.f, 3.f},
};
// clang-format on

struct Corner
{
    glm::vec3 pos;
    glm::vec2 line;              // texels, from the row's left end and the top of its letters' cells
    glm::vec3 own, before, next; // a letter's and its neighbours' places: where its cell's pixels begin in the picture,
                                 // and along the row
};

struct Ubo
{
    glm::vec4 right, up, facing, cut, paint, rim, edge, burnt, burn;
    glm::vec4 lights[maxLights];
};

// A text's map lights, found once where it stands (a trace each).
struct Lit
{
    glm::vec3 pos{0.f}, facing{0.f};
    unsigned  generation{0};
    int       count{0};
    glm::vec4 lights[mapLights]{};
};

struct CarvedScratch
{
    za::Vector<Corner> corners;
    za::Vector<Lit>    lit; // by the text's handle
    za::String         plain;
    auto               members()
    {
        return qvr::mem::list(corners, lit, plain);
    }
};
mem::Scratch<CarvedScratch> scratch{"carved text"}; // seat-shared: the map's texts, the same for every seat

// A character's columns in use (none: a space).
struct Ink
{
    int left{0}, width{0}; // font pixels
};

struct Font
{
    gltexture_t*        texture{nullptr};
    za::Vector<za::U32> texels; // (a reload of the texture reads them)
    za::Vector<Ink>     ink;
    auto                members()
    {
        return qvr::mem::list(texture, texels, ink);
    }
};
mem::AssetCache<Font> font{"carved letters"};

// The console font as the player's game has it (gl_draw.c's copy of gfx.wad's conchars), a character's pixel: how
// bright it is, -1 a clear one.
[[nodiscard]] int brightness(int c, int x, int y)
{
    const byte v = char_texture_data[((c >> 4) * 10 + 1 + y) * 160 + (c & 15) * 10 + 1 + x];
    if (v == 0)
    {
        return -1;
    }
    const byte* const rgb = reinterpret_cast<const byte*>(&d_8to24table_conchars[v]);
    return za::max(rgb[0], za::max(rgb[1], rgb[2]));
}

// The picture from it: how far inside (over 128) or outside its letter a place is, along the nearer axis (an even
// border round square steps has square corners). The letters' own drop shadow, far darker than they, is left out: the
// groove has a real one.
void makeFont()
{
    int brightest = 0;
    for (int c = firstChar + 1; c < firstChar + charCount - 1; c++)
    {
        for (int i = 0; i < pixels * pixels; i++)
        {
            brightest = za::max(brightest, brightness(c, i % pixels, i / pixels));
        }
    }

    font.ink.clear();
    font.ink.resize(charCount);
    font.texels.clear();
    font.texels.resize(static_cast<za::SizeT>(pictureWidth) * pictureHeight, 0u);
    constexpr int side = pixels + 2 * margin;
    for (int n = 0; n < charCount; n++)
    {
        bool       solid[side][side]{};
        int        left = pixels, right = -1;
        const auto take = [&](int darkest)
        {
            for (int i = 0; i < pixels * pixels; i++)
            {
                const int x = i % pixels, y = i / pixels;
                if (brightness(firstChar + n, x, y) > darkest)
                {
                    solid[margin + y][margin + x] = true;
                    left                          = za::min(left, x);
                    right                         = za::max(right, x);
                }
            }
        };
        take(brightest * 9 / 20);
        if (right < 0)
        {
            take(-1); // (a font of another kind, this one all dark: as it is)
        }
        if (right >= 0)
        {
            font.ink[static_cast<za::SizeT>(n)] = {left, right - left + 1};
        }

        const int cellX = n % columns * cellSize, cellY = n / columns * cellSize;
        for (int ty = 0; ty < cellSize; ty++)
        {
            for (int tx = 0; tx < cellSize; tx++)
            {
                const float px = (static_cast<float>(tx) + 0.5f) / grain, py = (static_cast<float>(ty) + 0.5f) / grain;
                const int   cx = tx / grain, cy = ty / grain;
                const bool  in   = solid[cy][cx];
                float       edge = spread;
                for (int y = cy - spread; y <= cy + spread; y++)
                {
                    for (int x = cx - spread; x <= cx + spread; x++)
                    {
                        const bool there = x >= 0 && y >= 0 && x < side && y < side && solid[y][x];
                        if (there == in)
                        {
                            continue;
                        }
                        const float fx = static_cast<float>(x), fy = static_cast<float>(y);
                        const float dx = za::max(0.f, za::max(fx - px, px - fx - 1.f));
                        const float dy = za::max(0.f, za::max(fy - py, py - fy - 1.f));
                        edge           = za::min(edge, za::max(dx, dy));
                    }
                }
                const za::U32 r = static_cast<za::U32>(128.5f + (in ? edge : -edge) * (127.f / spread));
                font.texels[static_cast<za::SizeT>(cellY + ty) * pictureWidth + cellX + tx] = r * 0x010101u | 0xff000000u;
            }
        }
    }
    font.texture = TexMgr_LoadImage(nullptr,
                                    "vr_carved_letters",
                                    pictureWidth,
                                    pictureHeight,
                                    SRC_RGBA,
                                    reinterpret_cast<byte*>(font.texels.data()),
                                    "",
                                    reinterpret_cast<src_offset_t>(font.texels.data()),
                                    TEXPREF_MIPMAP | TEXPREF_LINEAR | TEXPREF_CLAMP | TEXPREF_PERSIST |
                                        TEXPREF_NOPICMIP | TEXPREF_UNCOMPRESSED);
}

[[nodiscard]] int indexOf(char raw)
{
    const int n = (raw & 0x7f) - firstChar; // (a bronze letter: the same)
    return n < 0 ? 0 : n;
}

// How far a character moves the pen, in texels.
[[nodiscard]] int advanceOf(char raw)
{
    const int width = font.ink[static_cast<za::SizeT>(indexOf(raw))].width;
    return width > 0 ? width * grain + letterGap : wordGap;
}

// The text's letters as squares on its surface, side by side (a space too: its neighbours' outlines reach into it).
// Returns texels a unit (0: nothing to cut).
[[nodiscard]] float layout(const char*                 text,
                           const worldtext::WorldText& wt,
                           const glm::vec3&            right,
                           const glm::vec3&            up,
                           za::Vector<Corner>&         corners)
{
    corners.clear();
    int widest = 0, width = 0, lines = 1;
    for (const char* c = text; *c; c++)
    {
        if (*c == '\n')
        {
            lines++;
            width = 0;
            continue;
        }
        width += advanceOf(*c);
        widest = za::max(widest, width);
    }
    widest -= letterGap;
    if (widest <= 0)
    {
        return 0.f;
    }
    const float tall = static_cast<float>((lines * lineStep - (lineStep - capTall)) * grain);
    float       unit = 8.f * wt.scale / static_cast<float>(capTall * grain); // units a texel
    if (wt.box.x > 0.f && wt.box.y > 0.f)
    {
        unit = za::min(unit, za::min(wt.box.x / static_cast<float>(widest), wt.box.y / tall));
    }
    const float half = (wt.box.x > 0.f ? wt.box.x : static_cast<float>(widest) * unit) * 0.5f;
    float       top  = (tall * 0.5f + static_cast<float>(capTop * grain)) * unit; // of the row's cells

    constexpr float reach = margin * grain, halfGap = letterGap * 0.5f, rowHalfGap = (lineStep - pixels) * grain * 0.5f;
    const auto      place = [](char raw, int pen)
    {
        const int n = indexOf(raw);
        return glm::vec3{static_cast<float>(n % columns * cellSize + margin * grain),
                         static_cast<float>(n / columns * cellSize + margin * grain),
                         static_cast<float>(pen - font.ink[static_cast<za::SizeT>(n)].left * grain)};
    };
    bool first = true;
    for (const char* row = text; row; top -= static_cast<float>(lineStep * grain) * unit)
    {
        const char* end = row;
        width           = -letterGap;
        for (; *end && *end != '\n'; end++)
        {
            width += advanceOf(*end);
        }
        const bool  last = !*end;
        const float wide = static_cast<float>(width) * unit;
        const float x0   = wt.hAlign == worldtext::HAlign::Left    ? -half
                           : wt.hAlign == worldtext::HAlign::Right ? half - wide
                                                                   : -wide * 0.5f;
        // (half the gap beside a letter is its own, all the outline's reach at the text's ends)
        const float y0  = first ? -reach : -rowHalfGap;
        const float y1  = static_cast<float>(pixels * grain) + (last ? reach : rowHalfGap);
        int         pen = 0;
        for (const char* c = row; c < end; c++)
        {
            const int       step   = advanceOf(*c);
            const float     a      = static_cast<float>(pen) - (c == row ? reach : halfGap);
            const float     b      = static_cast<float>(pen + step) - (c + 1 == end ? letterGap - reach : halfGap);
            const glm::vec3 own    = place(*c, pen);
            const glm::vec3 before = c == row ? place(' ', pen) : place(c[-1], pen - advanceOf(c[-1]));
            const glm::vec3 next   = c + 1 == end ? place(' ', pen) : place(c[1], pen + step);
            const auto      corner = [&](float x, float y) -> Corner
            { return {wt.pos + right * (x0 + x * unit) + up * (top - y * unit), {x, y}, own, before, next}; };
            const Corner q[4] = {corner(a, y1), corner(b, y1), corner(b, y0), corner(a, y0)};
            for (const int i : {0, 1, 2, 0, 2, 3})
            {
                corners.pushBack(q[i]);
            }
            pen += step;
        }
        first = false;
        row   = last ? nullptr : end + 1;
    }
    return 1.f / unit;
}

// The map's strongest lights that see the middle of the text at `pos`, and how strong each is there (Quake's linear
// falloff).
void findLights(Lit& lit)
{
    lit.count = 0;
    for (const modellight::MapLight& l : modellight::mapLights())
    {
        const glm::vec3 d      = l.pos - lit.pos;
        const float     dist   = glm::length(d);
        const float     weight = l.value - dist * l.scale;
        if (weight <= 4.f || dist < 1.f || glm::dot(d, lit.facing) < 0.02f * dist ||
            (lit.count == mapLights && weight <= lit.lights[mapLights - 1].w))
        {
            continue;
        }
        if (worldtrace::world(lit.pos + lit.facing * 2.f, l.pos, false).fraction < 0.97f)
        {
            continue;
        }
        int i = lit.count < mapLights ? lit.count++ : mapLights - 1;
        for (; i > 0 && lit.lights[i - 1].w < weight; i--)
        {
            lit.lights[i] = lit.lights[i - 1];
        }
        lit.lights[i] = {l.pos, weight};
    }
}

// The moving lights that reach it (shots, explosions, the flashlight in its cone), after the map's.
[[nodiscard]] int addDlights(Ubo& ubo, int count, const glm::vec3& pos, const glm::vec3& facing)
{
    for (int i = 0; i < MAX_DLIGHTS && count < maxLights; i++)
    {
        const dlight_t& dl = cl_dlights[i];
        if (dl.die < cl.time || dl.radius <= 1.f)
        {
            continue;
        }
        const glm::vec3 p{dl.origin[0], dl.origin[1], dl.origin[2]};
        const glm::vec3 d    = p - pos;
        const float     dist = glm::length(d);
        if (dist >= dl.radius || glm::dot(d, facing) <= 0.f)
        {
            continue;
        }
        gpulight_t gpu{};
        VR_DlightShadow(i, &gpu);
        const glm::vec3 axis{gpu.spot[0], gpu.spot[1], gpu.spot[2]};
        const float     cone   = 1.f - glm::smoothstep(0.f, 1.f, gpu.spot[3] + glm::dot(axis, d / za::max(dist, 1.f)));
        const float     weight = (dl.radius - dist) * cone * za::max(dl.color[0], za::max(dl.color[1], dl.color[2]));
        if (weight > 4.f)
        {
            ubo.lights[count++] = {p, weight};
        }
    }
    return count;
}

// The save Continue loads (this client's: the hub's lectern), its map and campaign and how long ago, as it is now.
void describeSave(za::String& out)
{
    if (!VR_ContinueAvailable())
    {
        out = "No saved game yet";
        return;
    }
    char title[96], detail[96];
    VR_ContinueDescribe(title, sizeof(title), detail, sizeof(detail));
    if (char* const map = strrchr(title, '('); map && map > title)
    {
        map[-1] = '\n'; // ("The Slipgate Complex (e1m1)": the map's name on a line of its own)
    }
    out = title;
    out += '\n';
    out += detail;
}

void drawText(za::SizeT index, const worldtext::WorldText& wt, const glm::vec3& eye)
{
    vec3_t a{wt.angles.x, wt.angles.y, wt.angles.z}, f, r, u;
    AngleVectors(a, f, r, u);
    const glm::vec3 right{r[0], r[1], r[2]}, up{u[0], u[1], u[2]};
    const glm::vec3 facing = glm::cross(right, up);
    const glm::vec3 to     = eye - wt.pos;
    if (glm::dot(to, facing) <= 0.f || glm::dot(to, to) > drawReach * drawReach)
    {
        return; // (cut into one side only)
    }
    const glm::vec2 half  = wt.box * 0.5f + 8.f;
    const glm::vec3 reach = glm::abs(right) * half.x + glm::abs(up) * half.y + 1.f;
    vec3_t          mins{wt.pos.x - reach.x, wt.pos.y - reach.y, wt.pos.z - reach.z};
    vec3_t          maxs{wt.pos.x + reach.x, wt.pos.y + reach.y, wt.pos.z + reach.z};
    if (wt.box.x > 0.f && R_CullBox(mins, maxs))
    {
        return;
    }

    if (wt.text == continueToken)
    {
        describeSave(scratch.plain);
    }
    else
    {
        ctrlicons::plain(wt.text, scratch.plain); // (no icons are cut: a control's name)
    }
    const float texels = layout(scratch.plain.cStr(), wt, right, up, scratch.corners);
    if (scratch.corners.empty())
    {
        return;
    }

    if (index >= scratch.lit.size())
    {
        scratch.lit.resize(index + 1);
    }
    Lit& lit = scratch.lit[index];
    if (lit.generation != worldtext::clientGeneration() || lit.pos != wt.pos || lit.facing != facing)
    {
        lit.pos        = wt.pos;
        lit.facing     = facing;
        lit.generation = worldtext::clientGeneration();
        findLights(lit);
    }

    const Burn&
        burn = burns[za::clamp(static_cast<int>(vr_carved_burn.value), 0, static_cast<int>(sizeof(burns) / sizeof(burns[0])) - 1)];
    Ubo        ubo{};
    const bool dim = wt.dim || wt.greyed;
    ubo.right      = {right, texels};
    ubo.up         = {up, dim ? 0.55f : 1.f};
    ubo.facing     = {facing, 0.f};
    // A greyed one (a button that can't be used): worn shallow, nearly the surface's own colour.
    ubo.paint = {dim ? glm::mix(glm::vec3{0.8f}, burn.wood, 0.25f) : burn.wood, around};
    ubo.rim   = {dim ? glm::mix(glm::vec3{1.f}, burn.stain, 0.3f) : burn.stain, burn.band};
    ubo.burnt = {dim ? glm::mix(glm::vec3{0.75f}, burn.burnt, 0.25f) : burn.burnt, burn.heart};
    ubo.burn  = {burn.thin, burn.rim, burn.grain, burn.vary};
    for (int i = 0; i < lit.count; i++)
    {
        ubo.lights[i] = lit.lights[i];
    }
    ubo.edge = {burn.lit, burn.edge};
    ubo.cut  = {burn.slope, floorDepth, brink, static_cast<float>(addDlights(ubo, lit.count, wt.pos, facing))};

    GLuint  uboBuf = 0, buf = 0;
    GLbyte *uboOfs = nullptr, *ofs = nullptr;
    GL_Upload(GL_UNIFORM_BUFFER, &ubo, sizeof(ubo), &uboBuf, &uboOfs);
    GL_BindBufferRange(GL_UNIFORM_BUFFER, 2, uboBuf, reinterpret_cast<GLintptr>(uboOfs), sizeof(ubo));
    GL_Upload(GL_ARRAY_BUFFER, scratch.corners.data(), scratch.corners.size() * sizeof(Corner), &buf, &ofs);
    GL_BindBuffer(GL_ARRAY_BUFFER, buf);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, pos));
    GL_VertexAttribPointerFunc(1, 2, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, line));
    GL_VertexAttribPointerFunc(2, 3, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, own));
    GL_VertexAttribPointerFunc(3, 3, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, before));
    GL_VertexAttribPointerFunc(4, 3, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, next));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(scratch.corners.size()));
}

} // namespace

void fontChanged()
{
    if (font.texture)
    {
        TexMgr_FreeTexture(font.texture);
        font.texture = nullptr;
    }
}

void draw()
{
    const za::Vector<worldtext::WorldText>& texts = worldtext::clientTexts();
    bool                                    any   = false;
    for (const worldtext::WorldText& wt : texts)
    {
        any = any || (wt.look != worldtext::Look::Screen && !wt.text.empty());
    }
    if (!any || !glprogs.carvedtext)
    {
        return;
    }
    if (!font.texture)
    {
        makeFont();
    }
    QVR_GPU_PROFILE("carved text");
    const glm::vec3 eye = portals::cameraOrigin();
    GL_UseProgram(glprogs.carvedtext);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(5));
    glBlendFunc(GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA); // (gfx::Blend::Modulate's)
    GL_Bind(GL_TEXTURE0, font.texture);
    for (za::SizeT i = 0; i < texts.size(); i++)
    {
        if (texts[i].look != worldtext::Look::Screen && !texts[i].text.empty())
        {
            drawText(i, texts[i], eye);
        }
    }
    GL_BindBuffer(GL_ARRAY_BUFFER, 0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // what GLS_BLEND_ALPHA expects
}

} // namespace qvr::carvedtext
