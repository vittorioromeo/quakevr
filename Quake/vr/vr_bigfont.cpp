#include "q_types.h"
#include "vr_alloccount.h"
// vr_bigfont.cpp -- the main menu's lettering as a font: menu.c's M_Main_Draw draws its rows as text in it, so that
// the VR Calibration row has the same letters as Quake's Single Player, Multiplayer, Options... (a picture,
// gfx/mainmenu.lmp, that has no such row).
//
// There is no such font in Quake: the letters are cut from id's menu pictures (gfx/mainmenu.lmp, sp_menu.lmp,
// mp_menu.lmp) in the player's own pak, when the main menu is first drawn after the game directory is set. Where each
// one is, with a hash of each piece, is vr_bigfont_glyphs.inc (Misc/quakevr/make_bigfont.py writes it from Quake
// 1.06's pak; no pixels are shipped). A piece whose hash differs (a mod's own picture, another release's) leaves its
// letter out, and a row with a letter missing is drawn as before (the picture). V, R, C and b, which the pictures do
// not have, are made of others (v, r, G and p: the script says how). The letters go side by side into one texture,
// drawn a letter at a time (Draw_SubPic).
//
// The menus' other rows of the same lettering (Easy, Normal...) have letters these pictures do not give (E, h...), and
// a mod's art may have any: those pictures are restyled whole, as one letter
// (VR_BigFont_DrawPicture), and stay where they were drawn, whoever made them.

#include "vr_bigfont.hpp"
#include "cvars/vr_cvars_menu.hpp"
#include "vr_fontstyle.hpp"
#include "q_defs.h"
#include "q_limits.h"
#include "common.h"
#include "console.h"
#include "wad.h"
#include "draw.h"
#include "vr_engine_draw.hpp"

#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_api_client.h"

#include <stdlib.h>

namespace
{

// A strip of rows of one picture that has one row of the menu's lettering: its first row, its rows, and how far down
// the cell its rows go (the small capitals' bottom on the cell's row 15 in every strip).
struct Band
{
    int pic, top, rows, dy;
};

// A letter is made by copying pieces of strips into its cell (and clearing what a neighbour's pixels left in it).
struct Op
{
    enum Kind : za::U8
    {
        Copy,
        Clear
    };
    Kind    kind;
    int     band, x0, x1, y0, y1; // Copy: the strip's columns x0..x1 and rows y0..y1; Clear: the cell's
    int     dx, dy;               // Copy: to column dx, down by the strip's dy and this
    bool    flip;                 // Copy: the rows upside down
    za::U32 hash;                 // Copy: FNV-1a of the piece (its rows in order)
};

struct GlyphDef
{
    const char* text; // one letter, or two that overlap in the pictures ("ay")
    int         width, advance, firstOp, opCount;
};

#include "vr_bigfont_glyphs.inc"

constexpr const char* picNames[]{"gfx/mainmenu.lmp", "gfx/sp_menu.lmp", "gfx/mp_menu.lmp"};
constexpr int         glyphCount = static_cast<int>(za::getArraySize(glyphDefs));
constexpr int         pad        = 2; // transparent columns round each letter in the texture (its filtering)

struct Picture
{
    int         width{0}, height{0};
    const byte* pixels{nullptr};

    [[nodiscard]] byte at(int x, int y) const
    {
        return pixels[y * width + x];
    }
};

// The letters as cut (the main thread: the menu's drawing).
struct Font
{
    bool                       built{false};
    za::Vector<byte>           atlas; // cellRows rows, the letters side by side (reloads of the texture read it)
    int                        atlasWidth{0};
    za::Array<int, glyphCount> column{}; // each letter's first column in it; -1: left out (a piece's hash differed)
    za::Vector<byte>           pic;      // the texture's qpic_t (Draw_ReplacePic), kept from game to game
    za::Array<bool, za::getArraySize(picNames)> picFound{};
    qvr::fontstyle::Strip styled;               // the letters upscaled, outlined (vr_fontstyle.cpp; Menu > Fonts)
    int                   styledGeneration{-1}; // the style it was made for (-1: none yet)
};
Font font;

// The whole pictures of rows restyled (the menu's drawing: VR_BigFont_DrawPicture).
constexpr const char* rowPictureNames[]{"gfx/skillmenu.lmp",
                                        "gfx/sp_menu.lmp",
                                        "gfx/sp_maps.lmp",
                                        "gfx/mp_menu.lmp",
                                        "gfx/netmen3.lmp",
                                        "gfx/netmen4.lmp",
                                        "gfx/dim_ipx.lmp",
                                        "gfx/dim_tcp.lmp"};

struct RowPicture
{
    qvr::fontstyle::Strip styled;
    int                   generation{-1}; // the style it was made for (-1: none yet)
    bool                  made{false};    // false: the file was not a picture (drawn as Quake's)
};
za::Array<RowPicture, za::getArraySize(rowPictureNames)> rowPictures;

// A .lmp's width, height and pixels (`file` as read; none if it is not one).
[[nodiscard]] Picture pictureOf(const byte* file, int size)
{
    if (file && size >= 8)
    {
        int w, h;
        ZA_MEMCPY(&w, file, 4);
        ZA_MEMCPY(&h, file + 4, 4);
        w = LittleLong(w);
        h = LittleLong(h);
        if (w > 0 && h > 0 && w <= 4096 && h <= 4096 && 8 + w * h <= size)
        {
            return {w, h, file + 8};
        }
    }
    return {};
}

[[nodiscard]] za::U32 pieceHash(const Picture& p, const Band& b, const Op& op)
{
    za::U32 h = 2166136261u;
    for (int y = op.y0; y < op.y1; y++)
    {
        for (int x = op.x0; x < op.x1; x++)
        {
            h = (h ^ p.at(x, b.top + y)) * 16777619u;
        }
    }
    return h;
}

[[nodiscard]] bool piecesMatch(const GlyphDef& g, const za::Array<Picture, za::getArraySize(picNames)>& pics)
{
    for (int i = g.firstOp; i < g.firstOp + g.opCount; i++)
    {
        const Op& op = ops[i];
        if (op.kind != Op::Copy)
        {
            continue;
        }
        const Band&    b = bands[op.band];
        const Picture& p = pics[b.pic];
        if (!p.pixels || op.x1 > p.width || b.top + op.y1 > p.height || pieceHash(p, b, op) != op.hash)
        {
            return false;
        }
    }
    return true;
}

void paint(const GlyphDef& g, int column, const za::Array<Picture, za::getArraySize(picNames)>& pics)
{
    byte* const cell = font.atlas.data() + column;
    const auto  put  = [&](int x, int y, byte v)
    {
        if (x >= 0 && x < g.width && y >= 0 && y < cellRows)
        {
            cell[y * font.atlasWidth + x] = v;
        }
    };
    for (int i = g.firstOp; i < g.firstOp + g.opCount; i++)
    {
        const Op& op = ops[i];
        if (op.kind == Op::Clear)
        {
            for (int y = op.y0; y < op.y1; y++)
            {
                for (int x = op.x0; x < op.x1; x++)
                {
                    put(x, y, 255);
                }
            }
            continue;
        }
        const Band&    b = bands[op.band];
        const Picture& p = pics[b.pic];
        for (int y = op.y0; y < op.y1; y++)
        {
            const int sy = op.flip ? op.y0 + op.y1 - 1 - y : y;
            for (int x = op.x0; x < op.x1; x++)
            {
                if (const byte v = p.at(x, b.top + sy); v != 255)
                {
                    put(x - op.x0 + op.dx, y + b.dy + op.dy, v);
                }
            }
        }
    }
}

void build()
{
    font.built            = true;
    font.styledGeneration = -1;
    za::fill(font.column, -1);

    za::Array<byte*, za::getArraySize(picNames)>   files{};
    za::Array<Picture, za::getArraySize(picNames)> pics{};
    for (za::SizeT i = 0; i < za::getArraySize(picNames); i++)
    {
        files[i]         = COM_LoadMallocFile(picNames[i], nullptr);
        pics[i]          = pictureOf(files[i], com_filesize);
        font.picFound[i] = pics[i].pixels != nullptr;
    }

    int width = pad;
    for (int g = 0; g < glyphCount; g++)
    {
        if (piecesMatch(glyphDefs[g], pics))
        {
            font.column[g] = width;
            width += glyphDefs[g].width + pad;
        }
    }
    font.atlasWidth = width;
    font.atlas.clear();
    font.atlas.resize(static_cast<za::SizeT>(width) * cellRows, 255);
    for (int g = 0; g < glyphCount; g++)
    {
        if (font.column[g] >= 0)
        {
            paint(glyphDefs[g], font.column[g], pics);
        }
    }
    for (byte* f : files)
    {
        VR_HeapFree(f);
    }

    if (width > pad)
    {
        if (font.pic.empty())
        {
            font.pic.resize(Draw_PicBytes(), 0);
        }
        Draw_ReplacePic(reinterpret_cast<qpic_t*>(font.pic.data()), "vr_bigfont", width, cellRows, font.atlas.data());
    }
}

// The letter at the start of `text` (the longest there is), and its length; -1 if none.
[[nodiscard]] int glyphAt(za::StringView text, int& length)
{
    int best = -1;
    length   = 0;
    for (int g = 0; g < glyphCount; g++)
    {
        const za::StringView t = glyphDefs[g].text;
        if (font.column[g] >= 0 && static_cast<int>(t.size()) > length && text.startsWith(t))
        {
            best   = g;
            length = static_cast<int>(t.size());
        }
    }
    return best;
}

void ensureBuilt()
{
    if (!font.built)
    {
        build();
    }
}

// The letters restyled (vr_fontstyle.cpp), made again as the style changes; null: drawn as cut.
[[nodiscard]] const qvr::fontstyle::Strip* styled()
{
    if (!qvr::fontstyle::active() || font.atlasWidth <= pad)
    {
        return nullptr;
    }
    if (font.styledGeneration != qvr::fontstyle::generation(qvr::fontstyle::Surface::Menu))
    {
        za::Array<int, glyphCount> widths{};
        for (int g = 0; g < glyphCount; g++)
        {
            widths[static_cast<za::SizeT>(g)] = glyphDefs[g].width;
        }
        qvr::fontstyle::restyleStrip(font.atlas.data(),
                                     font.atlasWidth,
                                     cellRows,
                                     font.column.data(),
                                     widths.data(),
                                     glyphCount,
                                     "vr_bigfont_styled",
                                     font.styled);
        font.styledGeneration = qvr::fontstyle::generation(qvr::fontstyle::Surface::Menu);
    }
    return &font.styled;
}

// The picture `name` restyled, made again as the style changes; null: drawn as Quake's (not one of the row pictures,
// no style, or vr_menu_bigfont 0: as the main menu's rows).
[[nodiscard]] const qvr::fontstyle::Strip* styledRowPicture(const char* name)
{
    if (!qvr::vr_menu_bigfont.value || !qvr::fontstyle::active())
    {
        return nullptr;
    }
    for (za::SizeT i = 0; i < za::getArraySize(rowPictureNames); i++)
    {
        if (ZA_STRCMP(name, rowPictureNames[i]) != 0)
        {
            continue;
        }
        RowPicture& r          = rowPictures[i];
        const int   generation = qvr::fontstyle::generation(qvr::fontstyle::Surface::Menu);
        if (r.generation != generation)
        {
            r.generation       = generation;
            byte* const   file = COM_LoadMallocFile(name, nullptr);
            const Picture p    = pictureOf(file, com_filesize);
            r.made             = p.pixels != nullptr;
            if (r.made)
            {
                const int x = 0;
                char      textureName[MAX_QPATH];
                q_snprintf(textureName, sizeof(textureName), "vr_styled_%s", name);
                qvr::fontstyle::restyleStrip(p.pixels, p.width, p.height, &x, &p.width, 1, textureName, r.styled);
            }
            VR_HeapFree(file);
        }
        return r.made ? &r.styled : nullptr;
    }
    return nullptr;
}

} // namespace

namespace qvr::bigfont
{

void onGameDirChanged()
{
    font.built = false; // (the texture stays until the next build replaces it)
    for (RowPicture& r : rowPictures)
    {
        r.generation = -1;
    }
}

void prepare()
{
    ensureBuilt();
    (void)styled();
    for (int i = 1; i <= 6; i++) // (M_DrawQuakeCursor's)
    {
        const char* const name = va("gfx/menudot%i.lmp", i);
        if (COM_FileExists(name, nullptr))
        {
            (void)Draw_CachePic(name);
        }
    }
}

void report_f()
{
    ensureBuilt();
    for (za::SizeT i = 0; i < za::getArraySize(picNames); i++)
    {
        Con_Printf("%s: %s\n", picNames[i], font.picFound[i] ? "read" : "not found");
    }
    int cut = 0;
    Con_Printf("letters left out (a piece of the picture differs):");
    for (int g = 0; g < glyphCount; g++)
    {
        if (font.column[g] >= 0)
        {
            cut++;
        }
        else
        {
            Con_Printf(" %s", glyphDefs[g].text);
        }
    }
    Con_Printf("%s\nvr_bigfont: %d of %d letters cut, texture %d x %d\n",
               cut == glyphCount ? " none" : "",
               cut,
               glyphCount,
               font.atlasWidth,
               cellRows);
}

} // namespace qvr::bigfont

extern "C" int VR_BigFont_CanDraw(const char* text)
{
    if (!qvr::vr_menu_bigfont.value)
    {
        return 0;
    }
    ensureBuilt();
    if (font.pic.empty())
    {
        return 0;
    }
    za::StringView s{text};
    while (!s.empty())
    {
        int length = 1;
        if (s[0] != ' ' && glyphAt(s, length) < 0)
        {
            return 0;
        }
        s.removePrefix(length);
    }
    return 1;
}

namespace
{

// `text` from (x, y) at `scale` times the size, drawn or only measured; its width.
[[nodiscard]] float layOut(int x, int y, float scale, const char* text, bool draw)
{
    ensureBuilt();
    if (font.pic.empty())
    {
        return 0.f;
    }
    qpic_t* const                      pic   = reinterpret_cast<qpic_t*>(font.pic.data());
    const float                        w     = static_cast<float>(font.atlasWidth);
    const qvr::fontstyle::Strip* const style = draw ? styled() : nullptr;
    qpic_t* const  stylePic = style ? reinterpret_cast<qpic_t*>(const_cast<za::U8*>(style->pic.data())) : nullptr;
    float          at       = static_cast<float>(x);
    za::StringView s{text};
    while (!s.empty())
    {
        int length = 1;
        if (s[0] == ' ')
        {
            at += spaceWidth * scale;
        }
        else if (const int g = glyphAt(s, length); g >= 0)
        {
            const GlyphDef& d = glyphDefs[g];
            if (draw && style)
            {
                // the restyled letter: its margin round the same place
                const float m = static_cast<float>(style->margin) * scale, sw = static_cast<float>(style->width);
                Draw_SubPic(at - m,
                            static_cast<float>(y) - m,
                            d.width * scale + 2.f * m,
                            cellRows * scale + 2.f * m,
                            stylePic,
                            static_cast<float>(style->column[static_cast<za::SizeT>(g)]) / sw,
                            0.f,
                            static_cast<float>(d.width + 2 * style->margin) / sw,
                            1.f,
                            nullptr,
                            1.f);
            }
            else if (draw)
            {
                Draw_SubPic(at,
                            static_cast<float>(y),
                            d.width * scale,
                            cellRows * scale,
                            pic,
                            static_cast<float>(font.column[g]) / w,
                            0.f,
                            static_cast<float>(d.width) / w,
                            1.f,
                            nullptr,
                            1.f);
            }
            at += d.advance * scale;
        }
        s.removePrefix(length > 0 ? length : 1); // (no glyph matched: length 0; skip the character, never loop forever)
    }
    return at - static_cast<float>(x);
}

} // namespace

extern "C" float VR_BigFont_DrawScaled(int x, int y, float scale, const char* text)
{
    return layOut(x, y, scale, text, true);
}

extern "C" float VR_BigFont_WidthScaled(float scale, const char* text)
{
    return layOut(0, 0, scale, text, false);
}

extern "C" int VR_BigFont_Draw(int x, int y, const char* text)
{
    return static_cast<int>(VR_BigFont_DrawScaled(x, y, 1.f, text));
}

extern "C" int VR_BigFont_DrawPicture(int x, int y, const char* name)
{
    const qvr::fontstyle::Strip* const style = styledRowPicture(name);
    if (!style)
    {
        return 0;
    }
    const float m = static_cast<float>(style->margin);
    Draw_SubPic(static_cast<float>(x) - m,
                static_cast<float>(y) - m,
                static_cast<float>(style->width),
                static_cast<float>(style->height),
                reinterpret_cast<qpic_t*>(const_cast<za::U8*>(style->pic.data())),
                0.f,
                0.f,
                1.f,
                1.f,
                nullptr,
                1.f);
    return 1;
}
