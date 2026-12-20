// vr_textweaks.cpp -- any map texture's look baked into its texels (textweaks); see vr_textweaks.hpp.

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "client.h"
#include "sys.h"
#include "host.h"
#include "zone.h"
#include "strl_fn.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "cvars/vr_cvars_misc_t.hpp"
#include "vr_svstatus.hpp"
#include "vr_ambient.hpp"
#include "vr_api_render.h"
#include "vr_debris.hpp"
#include "image.h"
#include "vr_engine_render.hpp"
#include "vr_files.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_profile.hpp"
#include "vr_rubble.hpp"
#include "vr_textweaks.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include <stdlib.h>

namespace qvr::textweaks
{
namespace
{

constexpr int    maxTextures = 4096;  // (a session's: every map's and item box's)
constexpr double bakeSeconds = 0.006; // a frame's share of the bake, at least one texture
constexpr int    imagesKept  = 12;
constexpr int    imageFrames = 600; // an image file's texels kept since it was last baked

struct Texture
{
    char  name[nameSize]{};
    Look  look{};
    float mean{-1.f};                    // its texels' mean grey, met at its bake (< 0: never baked with a look)
    bool  colours{false}, relief{false}; // ... to bake again
    bool  copies{false};                 // ... what is made from its texels to be made again (remakeCopies)
};

// The textures by number (its index + 1), appended in place: a worker that colours the grass may read a look while the
// main thread adds a texture (never moved, the count published after it).
struct Table
{
    za::Array<Texture, maxTextures> textures{};
    za::Atomic<int>                 count{0};
    za::Atomic<int>                 looks{0};                // textures with a look of their own (0: nothing to apply)
    za::U32                         generation{0}, saved{0}; // `saved`: the generation last written or read
    za::U32                         settled{0};              // ... and baked (settledGeneration)
    za::U32                         copied{0};               // ... and the copies made again
    bool                            loaded{false}, unsaved{false}, full{false};
    bool                            pending{false}; // some are to be baked again
    char                            path[MAX_OSPATH]{};
};
Table table; // seat-shared: the world's textures

// The image files decoded while their textures are edited: a slider dragged bakes one again and again.
struct Image
{
    za::String file;
    int        w{0}, h{0}, used{0};
    enum srcformat fmt
    {
    };
    za::Vector<unsigned char> texels;
};
za::Vector<Image> images; // seat-shared: the texture manager's sources

// paletteOf's, the last few looks'.
struct Palette
{
    Transform look{};
    float     bright{1.f};
    za::U8    map[256]{};
};
constexpr za::SizeT palettesKept = 16;
za::Vector<Palette> palettes; // seat-shared: the world's textures

constexpr const char* fileHead =
    "// quakevr/data/texture_tweaks.txt -- map textures' looks changed by hand (textweaks; Quake/vr/vr_textweaks.hpp).\n"
    "// Written by the Texture Tweaks window (vr_texstudio) and vr_textweak; read as the game starts (and by\n"
    "// vr_textweaks_reload) and baked into each texture as it is loaded. One line a texture (its animation's +0/-0 prefix\n"
    "// left out), only what is set, each 1 as made:\n"
    "//   <texture> [brightness <x>] [contrast <x>] [saturation <x>] [relief <x>] [puddles <x>]\n";

[[nodiscard]] bool near1(const float v)
{
    return za::fabs(v - 1.f) < 1e-4f;
}

[[nodiscard]] float hundredths(const float v, const float hi)
{
    return za::round(za::clamp(v, 0.f, hi) * 100.f) / 100.f;
}

[[nodiscard]] Texture& at(const int id)
{
    return table.textures[static_cast<za::SizeT>(id - 1)];
}

// A name as kept: the key's first 16 letters (a miptex's field may have no end).
void keep(const char* texture, char out[nameSize])
{
    char whole[nameSize + 2]{};
    for (int i = 0; i < nameSize + 1 && texture[i]; ++i)
    {
        whole[i] = texture[i];
    }
    q_strlcpy(out, keyOf(whole), nameSize);
}

[[nodiscard]] int find(const char* texture)
{
    char name[nameSize];
    keep(texture, name);
    const int n = table.count.loadAcquire();
    for (int i = 1; i <= n; ++i)
    {
        if (!q_strcasecmp(at(i).name, name))
        {
            return i;
        }
    }
    return 0;
}

// `texture`'s number, given one if it has none (0: the table is full).
[[nodiscard]] int numberOf(const char* texture)
{
    if (const int id = find(texture))
    {
        return id;
    }
    const int n = table.count.loadAcquire();
    if (n >= maxTextures)
    {
        if (!table.full)
        {
            Con_Printf("\x02textweaks: %d textures met this session: no look for any more (%s)\n", maxTextures, texture);
        }
        table.full = true;
        return 0;
    }
    Texture& t = at(n + 1);
    t          = Texture{};
    keep(texture, t.name);
    table.count.storeRelease(n + 1);
    return n + 1;
}

void ensureLoaded()
{
    if (!table.loaded)
    {
        load();
    }
}

// A texture's look changed: what of it is to be baked again.
void change(Texture& t, const Look& look)
{
    const Look was = t.look;
    if (same(was, look))
    {
        return;
    }
    t.look    = look;
    t.colours = t.colours || was.bright != look.bright || was.contrast != look.contrast || was.sat != look.sat;
    t.relief  = t.relief || was.relief != look.relief;
    t.copies  = t.copies || t.colours;
    table.looks.fetchAddAcqRel(static_cast<int>(isDefault(was)) - static_cast<int>(isDefault(look)));
    table.pending = true;
    ++table.generation;
}

// The looks saved or read while no map is loaded need no settling: its textures are baked as they load.
void savedNow()
{
    table.saved = table.generation;
    if (!cl.worldmodel)
    {
        table.settled = table.saved;
    }
}

// The models whose skins copy a map texture's texels (1: made again now, 2: when next asked for).
int copiesTexels(const char* model, void*)
{
    if (const char* texture = rubble::textureOf(model))
    {
        const int id = find(texture);
        return id && at(id).copies ? 1 : 0; // (one not on this map: no file made for it, so only let go)
    }
    geomoddoors::frac::Recipe r;
    if (geomoddoors::frac::parse(model, r)) // (any of its textures may be the one: all of this map's)
    {
        const auto hostStatus = qvr::svstatus::local();
        return r.seed == geomoddoors::frac::seedFor(hostStatus.active ? hostStatus.mapName : cl.mapname, r.sub) ? 1 : 2;
    }
    return 0;
}

// Looks changed, saved and baked: what the game keeps made from those textures' texels is made again (the grass asks
// settledGeneration itself).
void remakeCopies()
{
    const int n    = table.count.loadAcquire();
    bool      some = false;
    for (int i = 1; i <= n; ++i)
    {
        some = some || at(i).copies;
    }
    if (!some)
    {
        return;
    }
    QVR_PROFILE("texture tweaks' copies made again");
    rubble::forgetColours();
    debris::forgetColours();
    ambient::glowLooks();
    const int made = Mod_ReloadAliasModels(copiesTexels, nullptr);
    Con_DPrintf("textweaks: %d rubble and door piece models made again\n", made);
    for (int i = 1; i <= n; ++i)
    {
        at(i).copies = false;
    }
}

[[nodiscard]] bool parseKey(const char* key, const float v, Look& l)
{
    float* const value = !q_strcasecmp(key, "brightness")   ? &l.bright
                         : !q_strcasecmp(key, "contrast")   ? &l.contrast
                         : !q_strcasecmp(key, "saturation") ? &l.sat
                         : !q_strcasecmp(key, "relief")     ? &l.relief
                         : !q_strcasecmp(key, "puddles")    ? &l.puddles
                                                            : nullptr;
    if (value)
    {
        *value = v;
    }
    return value != nullptr;
}

[[nodiscard]] float grey(const float r, const float g, const float b)
{
    return 0.299f * r + 0.587f * g + 0.114f * b;
}

[[nodiscard]] Transform transform(const Look& l, const float mean)
{
    return Transform{l.sat, l.bright * l.contrast, l.bright * (1.f - l.contrast) * mean};
}

[[nodiscard]] za::U8 byteOf(const float v)
{
    return static_cast<za::U8>(za::clamp(v, 0.f, 255.f) + 0.5f);
}

void print(const char* texture)
{
    const Look l = lookOf(texture);
    Con_Printf("vr_textweak: %s brightness %.2f, contrast %.2f, saturation %.2f, relief %.2f, puddles %.2f\n",
               keyOf(texture),
               static_cast<double>(l.bright),
               static_cast<double>(l.contrast),
               static_cast<double>(l.sat),
               static_cast<double>(l.relief),
               static_cast<double>(l.puddles));
}

// vr_textweak <texture> [brightness x] [contrast x] [saturation x] [relief x] [puddles x] | reset: a texture's look set
// (on the one it has) and the file written; nothing more: printed.
void tweak_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_textweak <texture> [brightness x] [contrast x] [saturation x] [relief x] [puddles x] | reset\n");
        return;
    }
    const char* texture = Cmd_Argv(1);
    if (Cmd_Argc() == 2)
    {
        print(texture);
        return;
    }
    Look l = lookOf(texture);
    if (Cmd_Argc() == 3 && !q_strcasecmp(Cmd_Argv(2), "reset"))
    {
        l = Look{};
    }
    for (int i = 2; i + 1 < Cmd_Argc(); i += 2)
    {
        if (!parseKey(Cmd_Argv(i), static_cast<float>(atof(Cmd_Argv(i + 1))), l))
        {
            Con_Printf("vr_textweak: \"%s\": brightness, contrast, saturation, relief or puddles\n", Cmd_Argv(i));
            return;
        }
    }
    set(texture, l);
    if (!save())
    {
        Con_Printf("vr_textweak: %s NOT written\n", fileName());
    }
    print(texture);
}

void reload_f()
{
    load();
    Con_Printf("vr_textweaks_reload: %d textures' looks from %s\n", count(), fileName());
}

} // namespace

bool isDefault(const Look& l)
{
    return near1(l.bright) && near1(l.contrast) && near1(l.sat) && near1(l.relief) && near1(l.puddles);
}

bool same(const Look& a, const Look& b)
{
    return a.bright == b.bright && a.contrast == b.contrast && a.sat == b.sat && a.relief == b.relief &&
           a.puddles == b.puddles;
}

Look clamped(const Look& l)
{
    return Look{hundredths(l.bright, maxColour),
                hundredths(l.contrast, maxColour),
                hundredths(l.sat, maxColour),
                hundredths(l.relief, maxRelief),
                hundredths(l.puddles, maxPuddles)};
}

const char* keyOf(const char* texture)
{
    return (texture[0] == '+' || texture[0] == '-') && texture[1] && texture[2] ? texture + 2 : texture;
}

Look lookOf(const char* texture)
{
    ensureLoaded();
    const int id = texture && texture[0] ? find(texture) : 0;
    return id ? at(id).look : Look{};
}

void set(const char* texture, const Look& look)
{
    ensureLoaded();
    if (!texture || !texture[0])
    {
        return;
    }
    const Look l  = clamped(look);
    const int  id = isDefault(l) ? find(texture) : numberOf(texture);
    if (id && !same(at(id).look, l))
    {
        change(at(id), l);
        table.unsaved = true;
    }
}

bool save()
{
    ensureLoaded();
    za::Vector<int> order;
    const int       n = table.count.loadAcquire();
    for (int i = 1; i <= n; ++i)
    {
        if (!isDefault(at(i).look))
        {
            order.pushBack(i);
        }
    }
    za::insertionSort(order.begin(), order.end(), [](const int a, const int b) {
        return q_strcasecmp(at(a).name, at(b).name) < 0;
    });
    za::String out{fileHead};
    for (const int i : order)
    {
        const Texture& t = at(i);
        out += t.name;
        const auto add = [&](const char* key, const float v)
        {
            if (!near1(v))
            {
                out += va(" %s %.2f", key, static_cast<double>(v));
            }
        };
        add("brightness", t.look.bright);
        add("contrast", t.look.contrast);
        add("saturation", t.look.sat);
        add("relief", t.look.relief);
        add("puddles", t.look.puddles);
        out += "\n";
    }
    // (LF only, as committed: his edits from play diff line by line against the shipped file)
    const bool ok = files::writeBytes(files::quakevrWritePath(fileName(), table.path, sizeof(table.path)),
                                      out.cStr(),
                                      out.size());
    table.unsaved = !ok;
    savedNow();
    return ok;
}

void load()
{
    table.loaded            = true;
    table.unsaved           = false;
    const int        before = table.count.loadAcquire();
    za::Vector<Look> looks;
    looks.resize(static_cast<za::SizeT>(maxTextures), Look{}); // (by number: a texture without a line is as made)
    if (char* data = reinterpret_cast<char*>(COM_LoadMallocFile(fileName(), nullptr)))
    {
        int lineNo = 0;
        files::forLines(za::StringView{data},
                        [&](const za::StringView line)
        {
            ++lineNo;
            files::Words words{line};
            za::String   name, key;
            if (!words.next(name) || name.cStr()[0] == '#' || (name.cStr()[0] == '/' && name.cStr()[1] == '/'))
            {
                return;
            }
            Look  l;
            float v = 1.f;
            while (words.next(key) && words.next(v))
            {
                if (!parseKey(key.cStr(), v, l))
                {
                    Con_Printf("\x02%s:%d: \"%s\": not a look's number\n", fileName(), lineNo, key.cStr());
                }
            }
            if (const int id = numberOf(name.cStr()))
            {
                looks[static_cast<za::SizeT>(id - 1)] = clamped(l);
            }
        });
        free(data);
    }
    else
    {
        Con_DPrintf("textweaks: no %s (every texture as made)\n", fileName());
    }
    const int n = table.count.loadAcquire();
    for (int i = 1; i <= n; ++i)
    {
        change(at(i), looks[static_cast<za::SizeT>(i - 1)]);
        if (i > before) // (met first here: no texture of it is loaded)
        {
            at(i).colours = at(i).relief = at(i).copies = false;
        }
    }
    savedNow();
    Con_DPrintf("textweaks: %d textures' looks from %s\n", count(), fileName());
}

bool unsaved()
{
    return table.unsaved;
}

int count()
{
    ensureLoaded();
    return table.looks.loadAcquire();
}

const char* fileName()
{
    return vr_textweaks_file.string && vr_textweaks_file.string[0] ? vr_textweaks_file.string : "data/texture_tweaks.txt";
}

za::U32 settledGeneration()
{
    return table.settled;
}

const char* knownName(const int i)
{
    return i >= 0 && i < table.count.loadAcquire() ? at(i + 1).name : "";
}

void testFrame(); // vr_textweaks_test.cpp

void frame()
{
    if (!images.empty() && !table.pending)
    {
        int used = 0; // (nothing baked for a while: the files' texels let go)
        for (const Image& i : images)
        {
            used = za::max(used, i.used);
        }
        if (host_framecount - used > imageFrames)
        {
            images.clear();
        }
    }
    testFrame();
    if (!cl.worldmodel) // (a sky's source went with it)
    {
        return;
    }
    if (!baking())
    {
        table.settled = table.saved;
        if (table.copied != table.settled)
        {
            table.copied = table.settled;
            remakeCopies();
        }
        return;
    }
    QVR_PROFILE("texture tweaks baked");
    const double start = Sys_DoubleTime();
    const int    n     = table.count.loadAcquire();
    for (int i = 1; i <= n; ++i)
    {
        Texture& t = at(i);
        if (!t.colours && !t.relief)
        {
            continue;
        }
        const bool colours = t.colours, relief = t.relief;
        t.colours = t.relief = false;
        TexMgr_RebakeTweak(i, colours, relief);
        if (Sys_DoubleTime() - start > bakeSeconds)
        {
            return;
        }
    }
    table.pending = false;
}

bool baking()
{
    return table.pending;
}

// ---- What the game makes from a texture's own texels -----------------------------------------------------------------

glm::vec3 apply(const Transform& t, const glm::vec3& colour)
{
    const glm::vec3 g{grey(colour.r, colour.g, colour.b)};
    return glm::clamp((g + (colour - g) * t.sat) * t.scale + t.offset, glm::vec3{0.f}, glm::vec3{1.f});
}

bool transformOf(const texture_s* tx, Transform& out)
{
    if (table.looks.loadAcquire() == 0 || !tx)
    {
        return false;
    }
    const int id = TexMgr_TweakOf(tx->gltexture);
    if (!id)
    {
        return false;
    }
    const Texture& t = at(id);
    if (near1(t.look.bright) && near1(t.look.contrast) && near1(t.look.sat))
    {
        return false;
    }
    out = transform(t.look, za::max(t.mean, 0.f));
    return true;
}

bool paletteOf(const texture_s* tx, za::U8 out[256])
{
    Transform t;
    if (!transformOf(tx, t))
    {
        return false;
    }
    // (a door's pieces ask for the same few textures' again and again as they are made)
    const Look& look = at(TexMgr_TweakOf(tx->gltexture)).look;
    for (const Palette& p : palettes)
    {
        if (p.bright == look.bright && p.look.sat == t.sat && p.look.scale == t.scale && p.look.offset == t.offset)
        {
            ZA_MEMCPY(out, p.map, sizeof(p.map));
            return true;
        }
    }
    constexpr int firstBright = 224, transparent = 255;
    glm::vec3     colours[256];
    for (int i = 0; i < 256; ++i)
    {
        const unsigned c = d_8to24table[i];
        colours[i]       = glm::vec3{static_cast<float>(c & 255u),
                                     static_cast<float>((c >> 8) & 255u),
                                     static_cast<float>((c >> 16) & 255u)} /
                           255.f;
    }
    // (the contrast taken back out for a fullbright: BakeKind)
    const Transform glow{look.sat, look.bright, 0.f};
    for (int i = 0; i < transparent; ++i)
    {
        const bool      bright = i >= firstBright;
        const glm::vec3 want   = apply(bright ? glow : t, colours[i]);
        float           best   = 1e9f;
        for (int k = bright ? firstBright : 0; k < (bright ? transparent : firstBright); ++k)
        {
            const glm::vec3 d    = colours[k] - want;
            const float     dist = glm::dot(d, d);
            if (dist < best)
            {
                best   = dist;
                out[i] = static_cast<za::U8>(k);
            }
        }
    }
    out[transparent] = transparent;
    if (palettes.size() >= palettesKept)
    {
        palettes.erase(palettes.begin());
    }
    Palette& made = palettes.emplaceBack();
    made.look     = t;
    made.bright   = look.bright;
    ZA_MEMCPY(made.map, out, sizeof(made.map));
    return true;
}

// ---- Families --------------------------------------------------------------------------------------------------------

void stemOf(const char* texture, const Related how, char out[nameSize])
{
    const auto digit = [](const char c) { return c >= '0' && c <= '9'; };
    char       name[nameSize];
    keep(texture, name);
    const char* from = name;
    while (*from == '*' || *from == '{' || *from == '!' || *from == '#')
    {
        ++from;
    }
    q_strlcpy(out, from, nameSize);
    q_strlwr(out);
    int n      = static_cast<int>(strlen(out));
    int keepTo = n;
    if (how == Related::Word)
    {
        for (keepTo = 0; keepTo < n && !digit(out[keepTo]) && out[keepTo] != '_'; ++keepTo)
        {
        }
    }
    else
    {
        // (the last '_' with a number after it: "city2_1", "wizwood1_8b"; else the number it ends with: "tlight11")
        int bar = n - 1;
        while (bar > 0 && out[bar] != '_')
        {
            --bar;
        }
        if (bar > 0 && digit(out[bar + 1]))
        {
            keepTo = bar;
        }
        else
        {
            while (keepTo > 0 && digit(out[keepTo - 1]))
            {
                --keepTo;
            }
        }
    }
    if (keepTo > 0)
    {
        out[keepTo] = '\0';
    }
}

bool related(const char* a, const char* b, const Related how)
{
    char sa[nameSize], sb[nameSize];
    stemOf(a, how, sa);
    stemOf(b, how, sb);
    return !strcmp(sa, sb);
}

// ---- The bake ---------------------------------------------------------------------------------------------------------

float meanOf(const za::U8* rgba, const int n)
{
    double sum    = 0.0;
    int    opaque = 0;
    for (int i = 0; i < n; ++i)
    {
        const za::U8* p = rgba + 4 * i;
        if (p[3] != 0)
        {
            sum += static_cast<double>(grey(p[0], p[1], p[2]));
            ++opaque;
        }
    }
    return opaque ? static_cast<float>(sum / (255.0 * opaque)) : 0.f;
}

void bakeColours(za::U8* rgba, const int n, const Look& look, const float mean, const BakeKind& kind)
{
    const Transform t    = transform(look, mean);
    const float     plus = t.offset * 255.f;
    for (int i = 0; i < n; ++i)
    {
        za::U8*    p      = rgba + 4 * i;
        const bool bright = kind.glow || (kind.lightMask && p[3] == 0);
        if (kind.keepBlack && (p[0] | p[1] | p[2]) == 0)
        {
            continue;
        }
        const float g      = grey(p[0], p[1], p[2]);
        const float scale  = bright ? look.bright : t.scale;
        const float offset = bright ? 0.f : plus;
        for (int c = 0; c < 3; ++c)
        {
            p[c] = byteOf((g + (static_cast<float>(p[c]) - g) * t.sat) * scale + offset);
        }
    }
}

void bakeRelief(za::U8* rgba, const int n, const float relief, const bool heights)
{
    za::U8 depths[256]; // the alpha under the new strength
    for (int a = 0; a < 256; ++a)
    {
        const float d = 1.f - static_cast<float>(a) / 255.f;
        depths[a]     = byteOf(255.f * (1.f - (relief <= 1.f ? d * relief : 1.f - za::pow(1.f - d, relief))));
    }
    for (int i = 0; i < n; ++i)
    {
        za::U8*     p  = rgba + 4 * i;
        const float x  = (static_cast<float>(p[0]) - 128.f) / 127.f;
        const float y  = (static_cast<float>(p[1]) - 128.f) / 127.f;
        const float z2 = za::max(1.f - x * x - y * y, 1e-3f);
        const float k  = relief / za::sqrt((x * x + y * y) * relief * relief + z2);
        p[0]           = byteOf(128.f + x * k * 127.f);
        p[1]           = byteOf(128.f + y * k * 127.f);
        p[2]           = byteOf(128.f + za::sqrt(z2) * k / za::max(relief, 1e-3f) * 127.f);
        if (heights)
        {
            p[3] = depths[p[3]];
        }
    }
}

void registerTestCommand(); // vr_textweaks_test.cpp

void registerCommands()
{
    Cmd_AddCommand("vr_textweak", tweak_f);          // a texture's look set (or printed)
    Cmd_AddCommand("vr_textweaks_reload", reload_f); // the file read again
    registerTestCommand();
}

} // namespace qvr::textweaks

using namespace qvr;

extern "C" int VR_TexTweakId(const char* texture)
{
    if (!texture || !texture[0])
    {
        return 0;
    }
    textweaks::ensureLoaded();
    return textweaks::numberOf(texture);
}

extern "C" void VR_TexTweakColours(int id, unsigned char* rgba, int texels, unsigned flags, const char* name)
{
    textweaks::Texture&   t = textweaks::at(id);
    const textweaks::Look l = t.look;
    if (textweaks::near1(l.bright) && textweaks::near1(l.contrast) && textweaks::near1(l.sat))
    {
        return;
    }
    const za::StringView file{name};
    textweaks::BakeKind  kind;
    kind.lightMask   = (flags & TEXPREF_ALPHABRIGHT) != 0;
    kind.glow        = (flags & TEXPREF_FULLBRIGHT) != 0 || file.endsWith("_glow") || file.endsWith("_luma");
    kind.keepBlack   = (flags & TEXPREF_NOBRIGHT) != 0;
    const float mean = kind.glow ? 0.f : textweaks::meanOf(rgba, texels);
    if (!kind.glow)
    {
        t.mean = mean;
    }
    textweaks::bakeColours(rgba, texels, l, mean, kind);
}

extern "C" float VR_TexTweakRelief(int id)
{
    return id ? textweaks::at(id).look.relief : 1.f;
}

extern "C" float VR_TexTweakPuddles(int id)
{
    return id ? textweaks::at(id).look.puddles : 1.f;
}

extern "C" void VR_TexTweakReliefBake(int id, unsigned char* rgba, int texels, qboolean heights)
{
    const float relief = VR_TexTweakRelief(id);
    if (!textweaks::near1(relief))
    {
        textweaks::bakeRelief(rgba, texels, relief, heights != 0);
    }
}

extern "C" unsigned char* VR_TexTweakImage(const char* file, int* width, int* height, enum srcformat* fmt)
{
    using namespace textweaks;
    Image* kept = nullptr;
    for (Image& i : images)
    {
        kept = i.file == za::StringView{file} ? &i : kept;
    }
    if (!kept)
    {
        int            w = 0, h = 0;
        enum srcformat f    = SRC_RGBA;
        const int      mark = Hunk_LowMark();
        const byte*    data = Image_LoadImage(file, &w, &h, &f);
        if (!data || w <= 0 || h <= 0)
        {
            Hunk_FreeToLowMark(mark);
            return nullptr;
        }
        if (images.size() >= static_cast<za::SizeT>(imagesKept)) // (the one baked longest ago goes)
        {
            za::SizeT oldest = 0;
            for (za::SizeT i = 1; i < images.size(); ++i)
            {
                oldest = images[i].used < images[oldest].used ? i : oldest;
            }
            images.erase(images.begin() + oldest);
        }
        Image& made = images.emplaceBack();
        made.file   = za::String{file};
        made.w      = w;
        made.h      = h;
        made.fmt    = f;
        made.texels.resize(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h) * (f == SRC_RGBA ? 4u : 1u));
        ZA_MEMCPY(made.texels.data(), data, made.texels.size());
        Hunk_FreeToLowMark(mark);
        kept = &made;
    }
    kept->used = host_framecount;
    *width     = kept->w;
    *height    = kept->h;
    *fmt       = kept->fmt;
    void* out  = Hunk_Alloc(static_cast<int>(kept->texels.size()));
    ZA_MEMCPY(out, kept->texels.data(), kept->texels.size());
    return static_cast<unsigned char*>(out);
}
