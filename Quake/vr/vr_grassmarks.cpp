// vr_grassmarks.cpp -- the grass's texture marks file and the grout masks (vr_grassmarks.hpp; grassgrout).

#include "vr_grassmarks.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include "q_stdinc.h"

#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "q_defs.h"
#include "strl_fn.h"
#include "zone.h"

#include "cvars/vr_cvars_grass.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_engine_render.hpp"
#include "vr_files.hpp"
#include "vr_pbr.hpp"

namespace qvr::grass
{
namespace
{

struct MarkEntry
{
    char        name[32]{};
    TextureMark mark{};
};

struct MarksState
{
    za::Vector<MarkEntry> entries;
    bool                  loaded{false};
    za::U32               generation{1};
    char                  pathText[MAX_OSPATH]{};
};
// seat-shared: the marks are the game's, not a seat's.
MarksState marks;

// A mask's working arrays (kept: no allocation per texture once grown).
struct MaskScratch
{
    za::Vector<float>  lum;
    za::Vector<float>  across;
    za::Vector<float>  strength[2];
    za::Vector<za::U8> dir[2];
    za::Vector<int>    run;
    za::Vector<za::U8> longDir[2];
    za::Vector<za::U8> kept[2];
};
// seat-shared: scratch for one mask at a time.
MaskScratch scratch;

constexpr const char* KIND_NAMES[] = {"auto", "grass", "grout", "never"};

// Along a line its strength is averaged over this many texels each side (a speck is not a line).
constexpr int ALONG_SMOOTH = 3;
// A line texel's strength (darker than the texels a step or two across it, in the texture's own brightness spread) is
// mapped to a height: 0.5 + LINE_HEIGHT_SCALE x strength, so the default band 0.3 takes lines 0.8 spreads deep.
constexpr float LINE_HEIGHT_SCALE = 0.25f;
// A crossing's reach (texels) along its lines: the weeds' crossing bias.
constexpr int CROSS_REACH = 2;

[[nodiscard]] char lowerAscii(const char c)
{
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

[[nodiscard]] bool sameName(const char* a, const char* b)
{
    for (;; ++a, ++b)
    {
        if (lowerAscii(*a) != lowerAscii(*b))
        {
            return false;
        }
        if (!*a)
        {
            return true;
        }
    }
}

[[nodiscard]] bool containsWord(const char* haystack, const char* needle)
{
    for (const char* p = haystack; *p; ++p)
    {
        za::SizeT i = 0;
        while (needle[i] && p[i] && lowerAscii(p[i]) == needle[i])
        {
            ++i;
        }
        if (!needle[i])
        {
            return true;
        }
    }
    return false;
}

constexpr const char* MARKS_HEAD =
    "# grass_textures.txt: textures marked for the grass (Quake VR; Quake/vr/vr_grassmarks.cpp, docs/vr-port/ROUND26.md\n"
    "# \"grassgrout\"). Written by Debug > Grass > Texture Marks (the texture you aim at); read at each map's start,\n"
    "# over the name rules. One line a texture:\n"
    "#   <texture> <grass | grout | never | auto> [band <0..1>] [low <0..1>] [density <times>] [height <times>]\n"
    "# grass: turf on its up-facing faces (only texels in its height band, low..band, when it has one); grout: small weeds in its grout\n"
    "# lines (the texels in the band: its relief's lowest, else its thin dark lines); never: nothing; auto: the name rules,\n"
    "# then the grout grid's score (vr_grass_grout_auto). band: 0 the deepest .. 1 the surface (default: the grout's\n"
    "# vr_grass_grout_band, grass 1).\n";

void loadMarks()
{
    marks.entries.clear();
    marks.loaded = true;
    ++marks.generation;
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(marksName(), nullptr));
    if (!data)
    {
        Con_DPrintf("grass: no %s (no texture marks)\n", marksName());
        return;
    }
    int lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        za::String   name;
        za::String   kind;
        if (!words.next(name) || name.cStr()[0] == '#' || !words.next(kind))
        {
            return;
        }
        MarkEntry e{};
        q_strlcpy(e.name, name.cStr(), sizeof(e.name));
        bool known = false;
        for (int k = 0; k < 4; ++k)
        {
            if (sameName(kind.cStr(), KIND_NAMES[k]))
            {
                e.mark.kind = static_cast<Mark>(k);
                known       = true;
            }
        }
        if (!known)
        {
            Con_Warning("%s:%d: %s is not grass, grout, never or auto\n", marksName(), lineNo, kind.cStr());
            return;
        }
        za::String key;
        float      value = 0.f;
        while (words.next(key) && words.next(value))
        {
            if (sameName(key.cStr(), "band"))
            {
                e.mark.band = za::clamp(value, 0.f, 1.f);
            }
            else if (sameName(key.cStr(), "low"))
            {
                e.mark.low = za::clamp(value, 0.f, 1.f);
            }
            else if (sameName(key.cStr(), "density"))
            {
                e.mark.density = za::clamp(value, 0.f, 8.f);
            }
            else if (sameName(key.cStr(), "height"))
            {
                e.mark.height = za::clamp(value, 0.1f, 4.f);
            }
        }
        marks.entries.pushBack(e);
    });
    free(data);
    Con_DPrintf("grass: %d texture marks from %s\n", static_cast<int>(marks.entries.size()), marksName());
}

void ensureLoaded()
{
    if (!marks.loaded)
    {
        loadMarks();
    }
}

bool saveMarks()
{
    za::String out{MARKS_HEAD};
    char       line[160];
    for (const MarkEntry& e : marks.entries)
    {
        int n = q_snprintf(line, sizeof(line), "%s %s", e.name, KIND_NAMES[static_cast<int>(e.mark.kind)]);
        if (e.mark.band >= 0.f)
        {
            n += q_snprintf(line + n, sizeof(line) - static_cast<za::SizeT>(n), " band %.2f", e.mark.band);
        }
        if (e.mark.low > 0.f)
        {
            n += q_snprintf(line + n, sizeof(line) - static_cast<za::SizeT>(n), " low %.2f", e.mark.low);
        }
        if (e.mark.density != 1.f)
        {
            n += q_snprintf(line + n, sizeof(line) - static_cast<za::SizeT>(n), " density %.2f", e.mark.density);
        }
        if (e.mark.height != 1.f)
        {
            n += q_snprintf(line + n, sizeof(line) - static_cast<za::SizeT>(n), " height %.2f", e.mark.height);
        }
        out += line;
        out += "\n";
    }
    // (LF only, as committed: his edits from play diff line by line against the shipped file, ship_task's patch)
    return files::writeBytes(marksWritePath(), out.cStr(), out.size());
}

// Each texel's run length along x (rows) or y (columns) of set texels, wrapping round the texture.
void runLengths(const za::Vector<za::U8>& m, const int w, const int h, const bool alongX, za::Vector<int>& out)
{
    out.resize(static_cast<za::SizeT>(w * h));
    const int lines  = alongX ? h : w;
    const int length = alongX ? w : h;
    auto      at     = [&](const int line, const int i) -> za::SizeT
    { return static_cast<za::SizeT>(alongX ? line * w + i : i * w + line); };
    for (int l = 0; l < lines; ++l)
    {
        int start = -1;
        for (int i = 0; i < length; ++i)
        {
            if (!m[at(l, i)])
            {
                start = i;
                break;
            }
        }
        if (start < 0)
        {
            for (int i = 0; i < length; ++i)
            {
                out[at(l, i)] = length;
            }
            continue;
        }
        int x = 0;
        while (x < length)
        {
            const int i = (start + x) % length;
            if (!m[at(l, i)])
            {
                out[at(l, i)] = 0;
                ++x;
                continue;
            }
            int run = 0;
            while (x + run < length && m[at(l, (start + x + run) % length)])
            {
                ++run;
            }
            for (int k = 0; k < run; ++k)
            {
                out[at(l, (start + x + k) % length)] = run;
            }
            x += run;
        }
    }
}

// The runs of `mine` (along x or y, wrapping) that touch a line of `other` (the other way: on the run, a texel past
// either end, or one across) kept in `out`; a dash touching no line across it (a tile's bevel, a crack, a speck run)
// dropped: a grid's lines meet. A line all the way round is kept.
void keepJoined(const za::Vector<za::U8>& mine,
                const za::Vector<za::U8>& other,
                const int                 w,
                const int                 h,
                const bool                alongX,
                za::Vector<za::U8>&       out)
{
    out              = mine;
    const int lines  = alongX ? h : w;
    const int length = alongX ? w : h;
    auto      at     = [&](const int line, const int i) -> za::SizeT
    {
        const int l = (line % lines + lines) % lines;
        const int k = (i % length + length) % length;
        return static_cast<za::SizeT>(alongX ? l * w + k : k * w + l);
    };
    for (int l = 0; l < lines; ++l)
    {
        int start = -1;
        for (int i = 0; i < length; ++i)
        {
            if (!mine[at(l, i)])
            {
                start = i;
                break;
            }
        }
        if (start < 0)
        {
            continue;
        }
        int x = 0;
        while (x < length)
        {
            if (!mine[at(l, start + x)])
            {
                ++x;
                continue;
            }
            int run = 0;
            while (x + run < length && mine[at(l, start + x + run)])
            {
                ++run;
            }
            bool touches = false;
            for (int k = -1; k <= run && !touches; ++k)
            {
                for (int across = -1; across <= 1 && !touches; ++across)
                {
                    touches = other[at(l + across, start + x + k)] != 0;
                }
            }
            for (int k = 0; k < run && !touches; ++k)
            {
                out[at(l, start + x + k)] = 0;
            }
            x += run;
        }
    }
}

// The relief companion's heights at the texture's size (each texel the lowest of the companion's under it), stretched
// over their 5th..95th percentiles to 0..255; false if the texture has none.
bool reliefHeights(const texture_t* tx, za::Vector<za::U8>& out)
{
    const int w = static_cast<int>(tx->width);
    const int h = static_cast<int>(tx->height);
    char      hex[65];
    pbr::contentHash(reinterpret_cast<const unsigned char*>(tx + 1), true, w, h, hex);
    char path[MAX_QPATH];
    q_snprintf(path, sizeof(path), "textures/pbr/%.32s_norm", hex);
    const int mark = Hunk_LowMark();
    int       cw = 0, ch = 0;
    enum srcformat fmt
    {
    };
    const byte* rgba = Image_LoadImage(path, &cw, &ch, &fmt);
    if (!rgba || fmt != SRC_RGBA || cw < w || ch < h)
    {
        Hunk_FreeToLowMark(mark);
        return false;
    }
    out.resize(static_cast<za::SizeT>(w * h));
    int hist[256]{};
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int lowest = 255;
            for (int cy = y * ch / h; cy < (y + 1) * ch / h; ++cy)
            {
                for (int cx = x * cw / w; cx < (x + 1) * cw / w; ++cx)
                {
                    lowest = za::min(lowest, static_cast<int>(rgba[(static_cast<za::SizeT>(cy) * cw + cx) * 4 + 3]));
                }
            }
            out[static_cast<za::SizeT>(y * w + x)] = static_cast<za::U8>(lowest);
            ++hist[lowest];
        }
    }
    Hunk_FreeToLowMark(mark);
    const int n  = w * h;
    int       lo = 0, hi = 255, seen = 0;
    for (int v = 0; v < 256; ++v)
    {
        seen += hist[v];
        if (seen <= n / 20)
        {
            lo = v;
        }
        if (seen < n - n / 20)
        {
            hi = v + 1;
        }
    }
    if (hi - lo < 4)
    {
        return false; // (flat: no relief to read)
    }
    for (za::U8& v : out)
    {
        v = static_cast<za::U8>(za::clamp((static_cast<int>(v) - lo) * 255 / (hi - lo), 0, 255));
    }
    return true;
}

} // namespace

const char* markKindName(const Mark kind)
{
    return KIND_NAMES[static_cast<int>(kind) & 3];
}

const char* marksName()
{
    return vr_grass_marks_file.string && vr_grass_marks_file.string[0] ? vr_grass_marks_file.string : "grass_textures.txt";
}

// Where a file of quakevr/ is written: quakevr/ in the last base folder that has one (as vr_humlook.cpp's).
const char* marksWritePath()
{
    for (int i = com_numbasedirs - 1; i >= 0; i--)
    {
        char dir[MAX_OSPATH];
        q_snprintf(dir, sizeof(dir), "%s/quakevr", com_basedirs[i]);
        if (files::isDirectory(dir) || i == 0)
        {
            q_snprintf(marks.pathText, sizeof(marks.pathText), "%s/%s", dir, marksName());
            return marks.pathText;
        }
    }
    q_snprintf(marks.pathText, sizeof(marks.pathText), "quakevr/%s", marksName());
    return marks.pathText;
}

const TextureMark* findMark(const char* texName)
{
    ensureLoaded();
    if (!texName)
    {
        return nullptr;
    }
    for (const MarkEntry& e : marks.entries)
    {
        if (sameName(e.name, texName))
        {
            return &e.mark;
        }
    }
    return nullptr;
}

bool setMark(const char* texName, const TextureMark& mark)
{
    ensureLoaded();
    if (!texName || !texName[0])
    {
        return false;
    }
    const bool plain = mark.kind == Mark::Auto && mark.band < 0.f && mark.low <= 0.f && mark.density == 1.f &&
                       mark.height == 1.f;
    for (za::SizeT i = 0; i < marks.entries.size(); ++i)
    {
        if (sameName(marks.entries[i].name, texName))
        {
            if (plain)
            {
                marks.entries.erase(marks.entries.data() + i);
            }
            else
            {
                marks.entries[i].mark = mark;
            }
            ++marks.generation;
            return saveMarks();
        }
    }
    if (plain)
    {
        return true;
    }
    MarkEntry e{};
    q_strlcpy(e.name, texName, sizeof(e.name));
    for (char* c = e.name; *c; ++c)
    {
        *c = lowerAscii(*c);
    }
    e.mark = mark;
    marks.entries.pushBack(e);
    ++marks.generation;
    return saveMarks();
}

void reloadMarks()
{
    loadMarks();
}

za::U32 marksGeneration()
{
    ensureLoaded();
    return marks.generation;
}

int markCount()
{
    ensureLoaded();
    return static_cast<int>(marks.entries.size());
}

const char* markNameAt(const int i)
{
    ensureLoaded();
    return i >= 0 && i < static_cast<int>(marks.entries.size()) ? marks.entries[static_cast<za::SizeT>(i)].name : "";
}

const char* groutExcludedWord(const char* texName)
{
    if (!texName || !texName[0] || texName[0] == '*' || texName[0] == '{' || texName[0] == '+')
    {
        return "special";
    }
    static constexpr const char* kExclude[] = {
        "metal", "met",    "tech",  "comp", "door",   "window", "grate", "crate", "box",   "plat",  "button",
        "tele",  "light",  "lamp",  "slip", "trig",   "clip",   "sky",   "water", "lava",  "slime", "key",
        "exit",  "switch", "cop",   "sign", "carpet", "rug",    "wood",  "flesh", "skull", "bone",  "blood",
        "rune",  "sfloor", "grass", "moss", "swamp",  "ground", "grnd",  "dirt",  "mud",   "rock",  "vine",
        "pipe",  "wire",   "glass", "trim", "step",   "stair",  "twall",
    };
    for (const char* ex : kExclude)
    {
        if (containsWord(texName, ex))
        {
            return ex;
        }
    }
    return nullptr;
}

void makeGroutMask(const texture_s* tex, const float band, GroutMask& out)
{
    const texture_t* tx = tex;
    out                 = GroutMask{};
    out.band            = band;
    if (!tx || tx->width == 0 || tx->height == 0 || tx->width > 1024 || tx->height > 1024 || !tx->gltexture)
    {
        return;
    }
    const int       w = static_cast<int>(tx->width);
    const int       h = static_cast<int>(tx->height);
    const za::SizeT n = static_cast<za::SizeT>(w * h);
    out.w             = w;
    out.h             = h;
    out.height.resize(n);
    out.line.resize(n, 0);
    for (int d = 0; d < 2; ++d)
    {
        scratch.dir[d].resize(n);
        scratch.longDir[d].resize(n);
    }
    const za::U8 bandByte = static_cast<za::U8>(za::clamp(band, 0.f, 1.f) * 255.f + 0.5f);

    out.relief = reliefHeights(tx, out.height);
    if (out.relief)
    {
        for (za::SizeT i = 0; i < n; ++i)
        {
            scratch.dir[0][i] = scratch.dir[1][i] = out.height[i] <= bandByte ? 1 : 0;
        }
    }
    else
    {
        // The texture's own pixels: a grout line is darker than the texels one or two steps across it (each way: rows
        // for a horizontal line, columns for a vertical one), averaged ALONG_SMOOTH texels along it, in the texture's
        // brightness spread.
        const byte* pixels = reinterpret_cast<const byte*>(tx + 1);
        scratch.lum.resize(n);
        float sum = 0.f, sum2 = 0.f;
        for (za::SizeT i = 0; i < n; ++i)
        {
            const za::U32 c = d_8to24table[pixels[i]];
            const float   l = (static_cast<float>(c & 0xffu) * 0.299f + static_cast<float>((c >> 8) & 0xffu) * 0.587f +
                               static_cast<float>((c >> 16) & 0xffu) * 0.114f) *
                              (1.f / 255.f);
            scratch.lum[i]  = l;
            sum += l;
            sum2 += l * l;
        }
        const float mean   = sum / static_cast<float>(n);
        const float spread = za::max(za::sqrt(za::max(sum2 / static_cast<float>(n) - mean * mean, 0.f)), 0.02f);
        auto        lumAt  = [&](const int x, const int y)
        { return scratch.lum[static_cast<za::SizeT>(((y % h + h) % h) * w + (x % w + w) % w)]; };
        scratch.across.resize(n);
        for (int d = 0; d < 2; ++d) // 0: horizontal lines (across: up and down), 1: vertical lines
        {
            const int ax = d == 0 ? 0 : 1;
            const int ay = d == 0 ? 1 : 0;
            for (int y = 0; y < h; ++y)
            {
                for (int x = 0; x < w; ++x)
                {
                    const float l  = lumAt(x, y);
                    const float c1 = l - 0.5f * (lumAt(x - ax, y - ay) + lumAt(x + ax, y + ay));
                    const float c2 = l - 0.5f * (lumAt(x - 2 * ax, y - 2 * ay) + lumAt(x + 2 * ax, y + 2 * ay));
                    scratch.across[static_cast<za::SizeT>(y * w + x)] = za::min(c1, c2);
                }
            }
            scratch.strength[d].resize(n);
            for (int y = 0; y < h; ++y)
            {
                for (int x = 0; x < w; ++x)
                {
                    float s = 0.f;
                    for (int k = -ALONG_SMOOTH; k <= ALONG_SMOOTH; ++k)
                    {
                        const int sx = ((x + k * ay) % w + w) % w; // (along the line: x for horizontal ones)
                        const int sy = ((y + k * ax) % h + h) % h;
                        s += scratch.across[static_cast<za::SizeT>(sy * w + sx)];
                    }
                    scratch.strength[d][static_cast<za::SizeT>(y * w + x)] = s / static_cast<float>(2 * ALONG_SMOOTH + 1) / spread;
                }
            }
        }
        for (za::SizeT i = 0; i < n; ++i)
        {
            const float  hh   = za::clamp(0.5f + LINE_HEIGHT_SCALE * scratch.strength[0][i], 0.f, 1.f);
            const float  hv   = za::clamp(0.5f + LINE_HEIGHT_SCALE * scratch.strength[1][i], 0.f, 1.f);
            const za::U8 bh   = static_cast<za::U8>(hh * 255.f + 0.5f);
            const za::U8 bv   = static_cast<za::U8>(hv * 255.f + 0.5f);
            out.height[i]     = za::min(bh, bv);
            scratch.dir[0][i] = bh <= bandByte ? 1 : 0;
            scratch.dir[1][i] = bv <= bandByte ? 1 : 0;
        }
    }

    // Lines: runs at least minRun long (rows for horizontal, columns for vertical); the score: how much of the dark
    // texels such lines explain, with a line across most of the texture and lines both ways.
    const int minRun = za::max(5, za::min(w, h) / 8);
    za::U32   dark = 0, explained = 0, longH = 0, longV = 0;
    for (int d = 0; d < 2; ++d)
    {
        runLengths(scratch.dir[d], w, h, d == 0, scratch.run);
        for (za::SizeT i = 0; i < n; ++i)
        {
            scratch.longDir[d][i] = scratch.dir[d][i] && scratch.run[i] >= minRun ? 1 : 0;
            (d == 0 ? longH : longV) += scratch.longDir[d][i];
        }
    }
    float rowCover = 0.f, colCover = 0.f;
    for (int y = 0; y < h; ++y)
    {
        int c = 0;
        for (int x = 0; x < w; ++x)
        {
            const za::SizeT i = static_cast<za::SizeT>(y * w + x);
            c += (scratch.dir[0][i] | scratch.dir[1][i]) ? 1 : 0;
        }
        rowCover = za::max(rowCover, static_cast<float>(c) / static_cast<float>(w));
    }
    for (int x = 0; x < w; ++x)
    {
        int c = 0;
        for (int y = 0; y < h; ++y)
        {
            const za::SizeT i = static_cast<za::SizeT>(y * w + x);
            c += (scratch.dir[0][i] | scratch.dir[1][i]) ? 1 : 0;
        }
        colCover = za::max(colCover, static_cast<float>(c) / static_cast<float>(h));
    }
    for (za::SizeT i = 0; i < n; ++i)
    {
        const bool isDark = scratch.dir[0][i] || scratch.dir[1][i];
        const bool isLine = scratch.longDir[0][i] || scratch.longDir[1][i];
        dark += isDark ? 1u : 0u;
        explained += isLine ? 1u : 0u;
    }
    // The weeds' lines (grassgrout3): only lines meeting lines the other way, a grid's; the floating dashes (a tile's
    // bevel, a crack, a smear past a line's end) dropped. (The score above counts them all, as calibrated on id1.)
    keepJoined(scratch.longDir[0], scratch.longDir[1], w, h, true, scratch.kept[0]);
    keepJoined(scratch.longDir[1], scratch.longDir[0], w, h, false, scratch.kept[1]);
    za::U32 joined = 0;
    for (int d = 0; d < 2; ++d)
    {
        scratch.longDir[d] = scratch.kept[d];
    }
    for (za::SizeT i = 0; i < n; ++i)
    {
        const bool isLine = scratch.longDir[0][i] || scratch.longDir[1][i];
        joined += isLine ? 1u : 0u;
        out.line[i] = isLine ? 1 : 0;
    }
    // Near a crossing (a texel on lines both ways), within CROSS_REACH along its lines: 2.
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            const za::SizeT i = static_cast<za::SizeT>(y * w + x);
            if (!(scratch.longDir[0][i] && scratch.longDir[1][i]))
            {
                continue;
            }
            for (int dy = -CROSS_REACH; dy <= CROSS_REACH; ++dy)
            {
                for (int dx = -CROSS_REACH; dx <= CROSS_REACH; ++dx)
                {
                    const za::SizeT j = static_cast<za::SizeT>(((y + dy + h) % h) * w + (x + dx + w) % w);
                    if (out.line[j])
                    {
                        out.line[j] = 2;
                    }
                }
            }
        }
    }
    const float total   = static_cast<float>(n);
    out.share           = static_cast<float>(joined) / total;
    const float darkShr = static_cast<float>(dark) / total;
    const bool  full    = za::max(rowCover, colCover) >= 0.6f;
    const bool  both    = static_cast<float>(longH) > 0.02f * total && static_cast<float>(longV) > 0.02f * total;
    float       score   = dark > 0 ? static_cast<float>(explained) / static_cast<float>(dark) : 0.f;
    score *= (full ? 1.f : 0.5f) * (both ? 1.f : 0.6f);
    if (darkShr < 0.03f || darkShr > 0.4f)
    {
        score *= 0.3f;
    }
    // (most of its lines floating dashes, not a grid: less of one)
    if (explained > 0)
    {
        score *= za::min(1.f, 2.f * static_cast<float>(joined) / static_cast<float>(explained));
    }
    out.score = score;
    out.valid = true;
}

} // namespace qvr::grass
