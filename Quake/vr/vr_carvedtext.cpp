// vr_carvedtext.cpp -- see vr_carvedtext.hpp.

#include "vr_carvedtext.hpp"

#include "q_defs.h"
#include "common.h"
#include "client.h"
#include "console.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "image.h"
#include "render.h"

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

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <stddef.h>

namespace qvr::carvedtext
{
namespace
{

// One letter of the picture (vr_carvedtext_glyphs.inc).
struct Glyph
{
    char  c;
    int   x, y, width;
    float origin;  // its cell's left edge from the pen (texels)
    float advance; // the pen's move on
};
#include "vr_carvedtext_glyphs.inc"

constexpr float smallCaps  = 0.8f;  // a small letter's size: a small capital
constexpr float digitSize  = 0.94f; // (a capital's would stand out among small ones)
constexpr float spaceWidth = 0.36f; // of a capital's height
constexpr float lineStep   = 1.42f; // likewise
constexpr float drawReach  = 1800.f;
constexpr int   maxLights  = 8; // CutLights
constexpr int   mapLights  = 5; // of them the map's at most, the rest for the moving ones

// How a look is cut (vr_carvedtext_glsl.h's Cut and Paint).
struct Material
{
    float     slope;  // the groove's walls: units down a unit across
    float     floor;  // its floor's depth at most, in texels (a capital is capHeight of them)
    float     round;  // the brink's rounding, in texels
    float     around; // the light from all round, beside what a map light at 100 gives
    glm::vec3 paint;  // what the inside is multiplied by
};

[[nodiscard]] const Material& material(worldtext::Look look)
{
    // clang-format off
    static constexpr Material wood{1.15f, 7.f, 1.2f, 45.f, {0.22f, 0.17f, 0.15f}};       // cut deep, burnt dark
    static constexpr Material woodGilt{1.15f, 7.f, 1.2f, 45.f, {2.6f, 2.05f, 1.2f}};     // ... worn gold leaf in it
    static constexpr Material iron{0.9f, 3.2f, 0.8f, 45.f, {2.5f, 2.45f, 2.3f}};         // a burin's shallow line, bright steel
    static constexpr Material ironDark{0.9f, 3.2f, 0.8f, 45.f, {0.25f, 0.24f, 0.24f}};   // ... blackened
    // clang-format on
    switch (look)
    {
        case worldtext::Look::WoodGilt:
            return woodGilt;
        case worldtext::Look::Iron:
            return iron;
        case worldtext::Look::IronDark:
            return ironDark;
        default:
            return wood;
    }
}

struct Corner
{
    glm::vec3 pos;
    glm::vec2 texel;
    glm::vec4 cell;
};

struct Ubo
{
    glm::vec4 right, up, facing, cut, paint;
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

struct Letters
{
    gltexture_t* texture{nullptr};
    bool         tried{false};
    auto         members()
    {
        return qvr::mem::list(texture, tried);
    }
};
mem::AssetCache<Letters> letters{"carved letters"};

[[nodiscard]] gltexture_t* lettersTexture()
{
    if (!letters.tried)
    {
        letters.tried       = true;
        const int      mark = Hunk_LowMark();
        int            w = 0, h = 0;
        enum srcformat fmt;
        byte*          data = Image_LoadImage("gfx/vr/carved_letters", &w, &h, &fmt);
        if (data && w == atlasWidth && h == atlasHeight)
        {
            letters.texture = TexMgr_LoadImage(nullptr,
                                               "vr_carved_letters",
                                               w,
                                               h,
                                               fmt,
                                               data,
                                               "",
                                               reinterpret_cast<src_offset_t>(data),
                                               TEXPREF_MIPMAP | TEXPREF_LINEAR | TEXPREF_CLAMP | TEXPREF_PERSIST |
                                                   TEXPREF_NOPICMIP | TEXPREF_UNCOMPRESSED);
        }
        else
        {
            Con_Warning("VR: gfx/vr/carved_letters.png %s: the carved signs stay blank\n",
                        data ? "has another size" : "is missing");
        }
        Hunk_FreeToLowMark(mark);
    }
    return letters.texture;
}

[[nodiscard]] const Glyph* glyphOf(char c)
{
    for (const Glyph& g : glyphs)
    {
        if (g.c == c)
        {
            return &g;
        }
    }
    return nullptr;
}

// `raw` as it is cut: its capital and its size beside one.
[[nodiscard]] char cutAs(char raw, float& size)
{
    const char c = static_cast<char>(raw & 0x7f);
    size         = c >= 'a' && c <= 'z' ? smallCaps : c >= '0' && c <= '9' ? digitSize : 1.f;
    return c >= 'a' && c <= 'z' ? static_cast<char>(c - 'a' + 'A') : c;
}

// How far a character moves the pen, in capitals' heights.
[[nodiscard]] float advanceOf(char raw)
{
    float        size;
    const Glyph* g = glyphOf(cutAs(raw, size));
    return g ? g->advance / capHeight * size : spaceWidth;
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

// The text's letters as squares on its surface. Returns texels a unit (0: nothing to cut).
[[nodiscard]] float layout(const char*                 text,
                           const worldtext::WorldText& wt,
                           const glm::vec3&            right,
                           const glm::vec3&            up,
                           za::Vector<Corner>&         corners)
{
    corners.clear();
    float widest = 0.f, width = 0.f;
    int   lines = 1;
    for (const char* c = text; *c; c++)
    {
        if (*c == '\n')
        {
            lines++;
            width = 0.f;
            continue;
        }
        width += advanceOf(*c);
        widest = za::max(widest, width);
    }
    if (widest <= 0.f)
    {
        return 0.f;
    }
    const float tall = static_cast<float>(lines) * lineStep - (lineStep - 1.f);
    float       cap  = 8.f * wt.scale;
    if (wt.box.x > 0.f && wt.box.y > 0.f)
    {
        cap = za::min(cap, za::min(wt.box.x / widest, wt.box.y / tall));
    }
    const float unit = cap / capHeight; // units a texel of a capital's
    float       line = tall * cap * 0.5f - cap;
    for (const char* row = text; row; line -= cap * lineStep)
    {
        const char* end = row;
        width           = 0.f;
        for (; *end && *end != '\n'; end++)
        {
            width += advanceOf(*end);
        }
        const float half = wt.box.x > 0.f ? wt.box.x * 0.5f : widest * cap * 0.5f;
        float       pen  = wt.hAlign == worldtext::HAlign::Left    ? -half
                           : wt.hAlign == worldtext::HAlign::Right ? half - width * cap
                                                                   : -width * cap * 0.5f;
        for (const char* c = row; c < end; c++)
        {
            float        size;
            const Glyph* g = glyphOf(cutAs(*c, size));
            if (g)
            {
                const float     u  = unit * size;
                const float     x0 = pen + g->origin * u, x1 = x0 + static_cast<float>(g->width) * u;
                const float     y1 = line + lineAt * u, y0 = y1 - static_cast<float>(cellHeight) * u;
                const float     tx = static_cast<float>(g->x), ty = static_cast<float>(g->y);
                const float     tw = static_cast<float>(g->width), th = static_cast<float>(cellHeight);
                const glm::vec4 cell{tx + 0.5f, ty + 0.5f, tx + tw - 0.5f, ty + th - 0.5f};
                const Corner    q[4] = {{wt.pos + right * x0 + up * y0, {tx, ty + th}, cell},
                                        {wt.pos + right * x1 + up * y0, {tx + tw, ty + th}, cell},
                                        {wt.pos + right * x1 + up * y1, {tx + tw, ty}, cell},
                                        {wt.pos + right * x0 + up * y1, {tx, ty}, cell}};
                for (const int i : {0, 1, 2, 0, 2, 3})
                {
                    corners.pushBack(q[i]);
                }
            }
            pen += advanceOf(*c) * cap;
        }
        row = *end ? end + 1 : nullptr;
    }
    return 1.f / unit;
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

    ctrlicons::plain(wt.text, scratch.plain); // (no icons are cut: a control's name)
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

    const Material& m = material(wt.look);
    Ubo             ubo{};
    ubo.right  = {right, texels};
    ubo.up     = {up, wt.dim ? 0.55f : 1.f};
    ubo.facing = {facing, 0.f};
    // A greyed one (a button that can't be used): worn shallow, nearly the surface's own colour.
    ubo.paint = {wt.dim ? glm::mix(glm::vec3{0.8f}, glm::min(m.paint, glm::vec3{1.2f}), 0.25f) : m.paint, m.around};
    for (int i = 0; i < lit.count; i++)
    {
        ubo.lights[i] = lit.lights[i];
    }
    ubo.cut = {m.slope, m.floor, m.round, static_cast<float>(addDlights(ubo, lit.count, wt.pos, facing))};

    GLuint  uboBuf = 0, buf = 0;
    GLbyte *uboOfs = nullptr, *ofs = nullptr;
    GL_Upload(GL_UNIFORM_BUFFER, &ubo, sizeof(ubo), &uboBuf, &uboOfs);
    GL_BindBufferRange(GL_UNIFORM_BUFFER, 2, uboBuf, reinterpret_cast<GLintptr>(uboOfs), sizeof(ubo));
    GL_Upload(GL_ARRAY_BUFFER, scratch.corners.data(), scratch.corners.size() * sizeof(Corner), &buf, &ofs);
    GL_BindBuffer(GL_ARRAY_BUFFER, buf);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, pos));
    GL_VertexAttribPointerFunc(1, 2, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, texel));
    GL_VertexAttribPointerFunc(2, 4, GL_FLOAT, GL_FALSE, sizeof(Corner), ofs + offsetof(Corner, cell));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(scratch.corners.size()));
}

} // namespace

void draw()
{
    const za::Vector<worldtext::WorldText>& texts = worldtext::clientTexts();
    bool                                    any   = false;
    for (const worldtext::WorldText& wt : texts)
    {
        any = any || (wt.look != worldtext::Look::Screen && !wt.text.empty());
    }
    if (!any || !glprogs.carvedtext || !lettersTexture())
    {
        return;
    }
    QVR_GPU_PROFILE("carved text");
    const glm::vec3 eye = portals::cameraOrigin();
    GL_UseProgram(glprogs.carvedtext);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(3));
    glBlendFunc(GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA); // (gfx::Blend::Modulate's)
    GL_Bind(GL_TEXTURE0, letters.texture);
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
