// vr_geomodtex.cpp -- each texture's destruction marks (texmarksmat); see vr_geomodtex.hpp.

#include "q_stdinc.h"
#include "q_types.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "strl_fn.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_blastkinds.hpp"
#include "vr_diskcache.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomodtex.hpp"
#include "vr_screenguess.hpp"
#include "vr_asset_cache.hpp"

#include <stdio.h>
#include <stdlib.h>

namespace qvr::geomodtex
{
namespace
{

constexpr int maxEntries = 1024; // (lampverdicts: his lamp review's marks are some 270)

struct Entry
{
    char  name[16]{}; // the texture's name, its animation prefix skipped
    Marks marks{};
};

// The marks: appended in place (a carve's worker may read them: an entry is never moved, the count published after
// it), written sorted. Seat-shared.
struct Table
{
    za::Array<Entry, maxEntries> entries{};
    za::Atomic<int>              count{0};
    bool                         saved{true};
    char                         pathText[MAX_OSPATH]{};
    unsigned                     generation{0}; // (bumped at each change: generation())
    // shootlights5: the painted lamps (main thread; lamp_paint.txt)
    struct Paint
    {
        char               name[16]{};
        int                w{0}, h{0};
        za::Vector<za::U8> mask;
    };
    za::Vector<Paint> paints;
    char              paintPath[MAX_OSPATH]{};
    // screens: the computer screens (main thread; screens.txt)
    struct Screens
    {
        char                   name[16]{};
        int                    w{0}, h{0};
        unsigned long long     picture{0};   // (0: any)
        bool                   guess{false}; // (the first guess's: areas empty)
        za::Vector<ScreenArea> areas;
    };
    za::Vector<Screens> screens;
    struct Guessed // a picture's first guess, found once
    {
        unsigned long long     picture{0};
        za::Vector<ScreenArea> areas;
    };
    za::Vector<Guessed> guessed;
    char                screensPath[MAX_OSPATH]{};
};
// Allocated once on the main thread at load. Worker lookups never trigger file access.
struct MarksFile
{
    za::UniquePtr<Table> data;
    const char*          testPaint{nullptr}; // a test's lamp_paint.txt (usePaintFile)
    auto                 members()
    {
        return mem::list(data, testPaint);
    }
};
mem::AssetCache<MarksFile> marksTable{"texture destruction marks", mem::MapChange};

constexpr const char* fileHead =
    "// quakevr/data/geomod_textures.txt -- each texture's destruction marks (texmarksmat; Quake/vr/vr_geomodtex.hpp).\n"
    "// Written by the Texture Tweaks window (vr_texstudio) and vr_geomod_tex; read at each map's load (and\n"
    "// vr_geomod_tex_reload). One line a texture (its animation's +0/-0 prefix left out), only what is set:\n"
    "//   <texture> [material <unknown|metal|stone|brick|rock|wood|dirt>] [size <x>] [resist <x>] [debris <x>] [weight <x>]\n"
    "//             [lightshoot <0|1>] [lighthealth <x>] [lightcut <0-255>] [lightgrow <0-2>] [lightstrength <x>]\n"
    "// material: what it breaks as instead of what its name reads as (its crater's size, its inside, a door's weight);\n"
    "// size: its craters' radius, times; resist: the damage a crater takes, times (a weak blast may carve nothing);\n"
    "// debris: its craters' rubble, times; weight: a blown-off door of it, times. Each on top of its material's.\n"
    "// lightshoot: whether its lamps (its glowing parts) are shot out (none: a glowing texture, not animated, is);\n"
    "// lighthealth: their health, times (shootlights, vr_shootlights.hpp); lightcut: what counts as lamp (0: its\n"
    "// fullbright texels; 1-255: also those at least this bright); lightgrow: each lamp grown by 0-2 texels (its rim);\n"
    "// lightstrength: the light its lamps give, times (their lights relit). Painted lamps: lamp_paint.txt.\n";

[[nodiscard]] const char* baseName(const char* texture)
{
    return (texture[0] == '+' || texture[0] == '-') && texture[1] ? texture + 2 : texture;
}

[[nodiscard]] int findEntry(const char* texture)
{
    const auto& table = *marksTable.data;
    const char* name  = baseName(texture);
    const int   n     = table.count.loadAcquire();
    for (int i = 0; i < n; ++i)
    {
        if (!q_strcasecmp(table.entries[static_cast<za::SizeT>(i)].name, name))
        {
            return i;
        }
    }
    return -1;
}

[[nodiscard]] bool near1(const float v)
{
    return za::fabs(v - 1.f) < 1e-4f;
}

[[nodiscard]] bool isDefault(const Marks& m)
{
    return m.material < 0 && near1(m.size) && near1(m.resist) && near1(m.debris) && near1(m.weight) &&
           m.lightShoot < 0 && near1(m.lightHealth) && m.lightCut < 0 && m.lightGrow < 0 && near1(m.lightStrength);
}

// Two decimals, as written (the kept marks read back the same).
[[nodiscard]] float hundredths(const float v, const float lo, const float hi)
{
    return za::round(za::clamp(v, lo, hi) * 100.f) / 100.f;
}

[[nodiscard]] Marks clamped(const Marks& m)
{
    Marks o;
    o.material      = m.material >= 0 && m.material < static_cast<int>(blastcarve::Material::Count) ? m.material : -1;
    o.size          = hundredths(m.size, 0.f, 4.f);
    o.resist        = hundredths(m.resist, 0.05f, 20.f);
    o.debris        = hundredths(m.debris, 0.f, 8.f);
    o.weight        = hundredths(m.weight, 0.05f, 20.f);
    o.lightShoot    = m.lightShoot < 0 ? -1 : (m.lightShoot ? 1 : 0);
    o.lightHealth   = hundredths(m.lightHealth, 0.05f, 20.f);
    o.lightCut      = m.lightCut < 0 ? -1 : za::min(m.lightCut, 255);
    o.lightGrow     = m.lightGrow < 0 ? -1 : za::min(m.lightGrow, 2);
    o.lightStrength = hundredths(m.lightStrength, 0.f, 4.f);
    return o;
}

[[nodiscard]] int materialNamed(const char* word)
{
    for (int m = 0; m < static_cast<int>(blastcarve::Material::Count); ++m)
    {
        if (!q_strcasecmp(word, blastcarve::materialName(static_cast<blastcarve::Material>(m))))
        {
            return m;
        }
    }
    return q_strcasecmp(word, "plain") ? -2 : 0; // (-2: no such material; "plain": the menu's name for unknown)
}

// `key value` into `m`; false: not a key.
[[nodiscard]] bool parseKey(const char* key, const char* value, Marks& m)
{
    if (!q_strcasecmp(key, "material"))
    {
        const int k = q_strcasecmp(value, "auto") ? materialNamed(value) : -1;
        if (k < -1)
        {
            return false;
        }
        m.material = k;
        return true;
    }
    const float v = static_cast<float>(atof(value));
    if (!q_strcasecmp(key, "size"))
    {
        m.size = v;
    }
    else if (!q_strcasecmp(key, "resist"))
    {
        m.resist = v;
    }
    else if (!q_strcasecmp(key, "debris"))
    {
        m.debris = v;
    }
    else if (!q_strcasecmp(key, "weight"))
    {
        m.weight = v;
    }
    else if (!q_strcasecmp(key, "lightshoot"))
    {
        m.lightShoot = q_strcasecmp(value, "auto") ? (v != 0.f ? 1 : 0) : -1;
    }
    else if (!q_strcasecmp(key, "lighthealth"))
    {
        m.lightHealth = v;
    }
    else if (!q_strcasecmp(key, "lightcut"))
    {
        m.lightCut = q_strcasecmp(value, "auto") ? static_cast<int>(v) : -1;
    }
    else if (!q_strcasecmp(key, "lightgrow"))
    {
        m.lightGrow = q_strcasecmp(value, "auto") ? static_cast<int>(v) : -1;
    }
    else if (!q_strcasecmp(key, "lightstrength"))
    {
        m.lightStrength = v;
    }
    else
    {
        return false;
    }
    return true;
}

bool save()
{
    auto&           table = *marksTable.data;
    za::Vector<int> order;
    const int       n = table.count.loadAcquire();
    for (int i = 0; i < n; ++i)
    {
        if (!isDefault(table.entries[static_cast<za::SizeT>(i)].marks))
        {
            order.pushBack(i);
        }
    }
    za::insertionSort(order.begin(),
                      order.end(),
                      [&table](const int a, const int b)
    {
        return q_strcasecmp(table.entries[static_cast<za::SizeT>(a)].name, table.entries[static_cast<za::SizeT>(b)].name) <
               0;
    });
    za::String out{fileHead};
    char       line[192];
    for (const int i : order)
    {
        const Entry& e   = table.entries[static_cast<za::SizeT>(i)];
        int          k   = q_snprintf(line, sizeof(line), "%s", e.name);
        const auto   add = [&](const char* key, const float v)
        {
            if (!near1(v))
            {
                k += q_snprintf(line + k, sizeof(line) - static_cast<za::SizeT>(k), " %s %.2f", key, static_cast<double>(v));
            }
        };
        if (e.marks.material >= 0)
        {
            k += q_snprintf(line + k,
                            sizeof(line) - static_cast<za::SizeT>(k),
                            " material %s",
                            blastcarve::materialName(static_cast<blastcarve::Material>(e.marks.material)));
        }
        add("size", e.marks.size);
        add("resist", e.marks.resist);
        add("debris", e.marks.debris);
        add("weight", e.marks.weight);
        if (e.marks.lightShoot >= 0)
        {
            k += q_snprintf(line + k, sizeof(line) - static_cast<za::SizeT>(k), " lightshoot %d", e.marks.lightShoot);
        }
        add("lighthealth", e.marks.lightHealth);
        if (e.marks.lightCut >= 0)
        {
            k += q_snprintf(line + k, sizeof(line) - static_cast<za::SizeT>(k), " lightcut %d", e.marks.lightCut);
        }
        if (e.marks.lightGrow >= 0)
        {
            k += q_snprintf(line + k, sizeof(line) - static_cast<za::SizeT>(k), " lightgrow %d", e.marks.lightGrow);
        }
        add("lightstrength", e.marks.lightStrength);
        out += line;
        out += "\n";
    }
    // (LF only, as committed: his edits from play diff line by line against the shipped file)
    return files::writeBytes(files::quakevrWritePath(fileName(), table.pathText, sizeof(table.pathText)),
                             out.cStr(),
                             out.size());
}

// shootlights5: the painted lamps' file read (load's)
void loadPaint(Table& table)
{
    table.paints.clear();
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(paintFileName(), nullptr));
    if (!data)
    {
        return;
    }
    int lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        za::String   name, w, h, runs;
        if (!words.next(name) || name.cStr()[0] == '#' || (name.cStr()[0] == '/' && name.cStr()[1] == '/'))
        {
            return;
        }
        Table::Paint p;
        q_strlcpy(p.name, baseName(name.cStr()), sizeof(p.name));
        p.w = words.next(w) ? atoi(w.cStr()) : 0;
        p.h = words.next(h) ? atoi(h.cStr()) : 0;
        if (p.w <= 0 || p.h <= 0 || p.w > 1024 || p.h > 1024 || !words.next(runs))
        {
            Con_Printf("\x02%s:%d: %s: not a painted texture\n", paintFileName(), lineNo, name.cStr());
            return;
        }
        const za::SizeT n = static_cast<za::SizeT>(p.w) * static_cast<za::SizeT>(p.h);
        p.mask.assign(n, 0);
        za::SizeT   at = 0;
        za::U8      on = 0;
        const char* c  = runs.cStr();
        while (*c && at <= n)
        {
            const za::SizeT len = static_cast<za::SizeT>(za::max(atoi(c), 0));
            for (za::SizeT k = 0; k < len && at < n; ++k)
            {
                p.mask[at++] = on;
            }
            on ^= 1;
            while (*c && *c != ',')
            {
                ++c;
            }
            c += *c == ',' ? 1 : 0;
        }
        table.paints.pushBack(ZA_MOVE(p));
    });
    free(data);
}

// screens: the list's order: by name, size and picture (the * line first); below 0: `a` before `b`.
[[nodiscard]] int screenOrder(const Table::Screens& a, const Table::Screens& b)
{
    if (const int byName = q_strcasecmp(a.name, b.name))
    {
        return byName;
    }
    if (a.w != b.w || a.h != b.h)
    {
        return a.w != b.w ? a.w - b.w : a.h - b.h;
    }
    return a.picture == b.picture ? 0 : (a.picture < b.picture ? -1 : 1);
}

[[nodiscard]] bool sameKind(const Table::Screens& s, const char* texture, const int w, const int h)
{
    return s.w == w && s.h == h && !q_strcasecmp(s.name, baseName(texture));
}

// ... its line of `picture`; its place, or none (screens.size()).
[[nodiscard]] za::SizeT findScreens(const Table& table, const char* texture, const int w, const int h, const unsigned long long picture)
{
    za::SizeT i = 0;
    while (i < table.screens.size() && (table.screens[i].picture != picture || !sameKind(table.screens[i], texture, w, h)))
    {
        ++i;
    }
    return i;
}

// ... `s` put in its place (a line of the same picture: false, not put in).
bool insertScreens(Table& table, Table::Screens&& s)
{
    za::SizeT i = table.screens.size();
    if (findScreens(table, s.name, s.w, s.h, s.picture) != i)
    {
        return false;
    }
    table.screens.pushBack(ZA_MOVE(s));
    while (i > 0 && screenOrder(table.screens[i - 1], table.screens[i]) > 0)
    {
        Table::Screens t     = ZA_MOVE(table.screens[i - 1]);
        table.screens[i - 1] = ZA_MOVE(table.screens[i]);
        table.screens[i]     = ZA_MOVE(t);
        --i;
    }
    return true;
}

// screens: the computer screens' list read (load's)
void readScreens(Table& table, const char* file, const za::StringView text)
{
    int lineNo = 0;
    files::forLines(text,
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        za::String   name, w, h, picture, area;
        if (!words.next(name) || name.cStr()[0] == '#' || (name.cStr()[0] == '/' && name.cStr()[1] == '/'))
        {
            return;
        }
        Table::Screens s;
        q_strlcpy(s.name, baseName(name.cStr()), sizeof(s.name));
        s.w       = words.next(w) ? atoi(w.cStr()) : 0;
        s.h       = words.next(h) ? atoi(h.cStr()) : 0;
        bool good = s.w > 0 && s.h > 0 && s.w <= 1024 && s.h <= 1024 && words.next(picture);
        s.picture = good && picture.cStr()[0] != '*' ? strtoull(picture.cStr(), nullptr, 16) : 0;
        bool none = false;
        while (good && words.next(area))
        {
            if (s.areas.empty() && (!strcmp(area.cStr(), "none") || !strcmp(area.cStr(), "guess")))
            {
                none    = true;
                s.guess = area.cStr()[0] == 'g';
                break;
            }
            ScreenArea a;
            good = sscanf(area.cStr(), "%d,%d,%d,%d,%d", &a.x0, &a.y0, &a.x1, &a.y1, &a.corner) >= 4 && a.x0 >= 0 &&
                   a.y0 >= 0 && a.x1 > a.x0 && a.y1 > a.y0 && a.x1 <= s.w && a.y1 <= s.h && a.corner >= 0;
            s.areas.pushBack(a);
        }
        if (!good || (s.areas.empty() && !none))
        {
            Con_Printf("\x02%s:%d: %s: not a texture's screens\n", file, lineNo, name.cStr());
            return;
        }
        if (!insertScreens(table, ZA_MOVE(s)))
        {
            Con_Printf("\x02%s:%d: %s: twice\n", file, lineNo, name.cStr());
        }
    });
}

void loadScreens(Table& table)
{
    const char* file = screensFileName();
    table.screens.clear();
    table.guessed.clear();
    if (char* data = reinterpret_cast<char*>(COM_LoadMallocFile(file, nullptr)))
    {
        readScreens(table, file, za::StringView{data});
        free(data);
    }
}

[[nodiscard]] bool saveScreens(Table& table)
{
    za::String out{
        "// quakevr/data/screens.txt -- the computer screens shot out, each whole (Quake/vr/vr_geomodtex.hpp screensOf).\n"
        "// This list is the one source. Two things write it: the Texture Tweaks window (vr_texstudio: Destruction > Paint\n"
        "// Lamps and Screens), and Misc/quakevr/apply_screen_verdicts.py, which adds a review page's answers and leaves the\n"
        "// lines already here as they are. By hand is fine too (comments are not kept). A line a picture:\n"
        "//   <texture, no +0/-0> <width> <height> <picture> <x0,y0,x1,y1[,corner]>... | none | guess\n"
        "// picture: its texels' 64-bit FNV-1a, or * for any picture of that name and size without a line of its own. Each\n"
        "// area one screen from bezel to bezel: x1, y1 not included, its corners cut by that many texels. none: no screen,\n"
        "// whatever the * line says. guess: the game finds the glass itself; look at it in the window, then keep or move it.\n"};
    char word[64];
    for (const Table::Screens& s : table.screens)
    {
        out += s.name;
        q_snprintf(word, sizeof(word), " %d %d ", s.w, s.h);
        out += word;
        q_snprintf(word, sizeof(word), s.picture ? "%016llx" : "*", s.picture);
        out += word;
        for (const ScreenArea& a : s.areas)
        {
            q_snprintf(word, sizeof(word), a.corner ? " %d,%d,%d,%d,%d" : " %d,%d,%d,%d", a.x0, a.y0, a.x1, a.y1, a.corner);
            out += word;
        }
        out += s.guess ? " guess\n" : (s.areas.empty() ? " none\n" : "\n");
    }
    return files::writeBytes(files::quakevrWritePath(screensFileName(), table.screensPath, sizeof(table.screensPath)),
                             out.cStr(),
                             out.size());
}

// The first guess of picture `picture`, its w x h texels at `px`: found once.
[[nodiscard]] const za::Vector<ScreenArea>& guessOf(
    Table&                   table,
    const unsigned long long picture,
    const int                w,
    const int                h,
    const za::U8*            px)
{
    for (const Table::Guessed& g : table.guessed)
    {
        if (g.picture == picture)
        {
            return g.areas;
        }
    }
    table.guessed.pushBack(Table::Guessed{picture, {}});
    screenguess::find(w, h, px, table.guessed.back().areas);
    return table.guessed.back().areas;
}

[[nodiscard]] bool savePaint(Table& table)
{
    za::String out{
        "// quakevr/data/lamp_paint.txt -- the lamps painted by hand in the Texture Tweaks window (vr_texstudio:\n"
        "// Destruction > Paint Lamps; shootlights5, Quake/vr/vr_geomodtex.hpp). A line a texture:\n"
        "//   <texture> <width> <height> <runs: the texels row by row as counts, unlit first>\n"};
    char num[16];
    for (const Table::Paint& p : table.paints)
    {
        q_snprintf(num, sizeof(num), " %d %d ", p.w, p.h);
        out += p.name;
        out += num;
        za::U8    on    = 0;
        za::SizeT run   = 0;
        bool      first = true;
        for (za::SizeT i = 0; i <= p.mask.size(); ++i)
        {
            if (i < p.mask.size() && (p.mask[i] ? 1 : 0) == on)
            {
                ++run;
                continue;
            }
            q_snprintf(num, sizeof(num), "%s%d", first ? "" : ",", static_cast<int>(run));
            out += num;
            first = false;
            on ^= 1;
            run = 1;
        }
        out += "\n";
    }
    return files::writeBytes(files::quakevrWritePath(paintFileName(), table.paintPath, sizeof(table.paintPath)),
                             out.cStr(),
                             out.size());
}

void ensureLoaded()
{
    if (!marksTable.data)
    {
        load();
    }
}

void print(const char* texture)
{
    const Marks m = marksOf(texture);
    Con_Printf("vr_geomod_tex: %s material %s (%s), size %.2f, resist %.2f, debris %.2f, weight %.2f, inside %s\n",
               baseName(texture),
               blastcarve::materialName(blastcarve::materialOf(texture, m)),
               m.material >= 0 ? "its mark" : "its name",
               static_cast<double>(m.size),
               static_cast<double>(m.resist),
               static_cast<double>(m.debris),
               static_cast<double>(m.weight),
               geomod::insideTexture(texture));
}

// vr_geomod_tex <texture> [material <name|auto>] [size x] [resist x] [debris x] [weight x]: a texture marked from the
// console (on its marks now; none: they are printed).
void tex_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_geomod_tex <texture> [material <unknown|metal|stone|brick|rock|wood|dirt|auto>] [size x] [resist x] "
            "[debris x] [weight x]\n");
        return;
    }
    const char* texture = Cmd_Argv(1);
    if (Cmd_Argc() == 2)
    {
        print(texture);
        return;
    }
    Marks m = marksOf(texture);
    for (int i = 2; i + 1 < Cmd_Argc(); i += 2)
    {
        if (!parseKey(Cmd_Argv(i), Cmd_Argv(i + 1), m))
        {
            Con_Printf("vr_geomod_tex: \"%s %s\": not a mark\n", Cmd_Argv(i), Cmd_Argv(i + 1));
            return;
        }
    }
    if (!set(texture, m))
    {
        Con_Printf("vr_geomod_tex: %s NOT written\n", fileName());
    }
    print(texture);
}

// vr_geomod_tex_reload: the file read again (edited by hand).
void reload_f()
{
    load();
    Con_Printf("vr_geomod_tex_reload: %d textures from %s\n", count(), fileName());
}

// vr_geomod_tex_reset <texture>: its marks removed.
void reset_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_geomod_tex_reset <texture>: its destruction marks removed\n");
        return;
    }
    (void)set(Cmd_Argv(1), Marks{});
    Con_Printf("vr_geomod_tex_reset: %s back to its material's\n", baseName(Cmd_Argv(1)));
}

} // namespace

Marks marksOf(const char* texture)
{
    if (!marksTable.data || !texture || !texture[0])
    {
        return Marks{};
    }
    const int i = findEntry(texture);
    return i >= 0 ? marksTable.data->entries[static_cast<za::SizeT>(i)].marks : Marks{};
}

unsigned generation()
{
    return marksTable.data ? marksTable.data->generation : 0u;
}

bool set(const char* texture, const Marks& m)
{
    ensureLoaded();
    auto& table = *marksTable.data;
    if (!texture || !texture[0])
    {
        return false;
    }
    const Marks c = clamped(m);
    const int   i = findEntry(texture);
    table.generation++;
    if (i >= 0)
    {
        table.entries[static_cast<za::SizeT>(i)].marks = c; // (a default one kept, not written: never moved)
    }
    else if (isDefault(c))
    {
        return table.saved = true;
    }
    else
    {
        const int n = table.count.loadAcquire();
        if (n >= maxEntries)
        {
            Con_Printf("\x02geomodtex: %d textures marked already: %s not kept\n", maxEntries, texture);
            return table.saved = false;
        }
        Entry& e = table.entries[static_cast<za::SizeT>(n)];
        q_strlcpy(e.name, baseName(texture), sizeof(e.name));
        e.marks = c;
        table.count.storeRelease(n + 1);
    }
    return table.saved = save();
}

void load()
{
    if (!marksTable.data)
        marksTable.data = za::makeUnique<Table>();
    auto& table = *marksTable.data;
    table.saved = true;
    table.count.storeRelease(0);
    table.generation++;
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(fileName(), nullptr));
    if (!data)
    {
        Con_DPrintf("geomodtex: no %s (no texture's destruction marks)\n", fileName());
        loadPaint(table);
        loadScreens(table);
        return;
    }
    int n = 0, lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        za::String   name;
        if (!words.next(name) || name.cStr()[0] == '#' || (name.cStr()[0] == '/' && name.cStr()[1] == '/'))
        {
            return;
        }
        Marks      m;
        za::String key, value;
        while (words.next(key) && words.next(value))
        {
            if (!parseKey(key.cStr(), value.cStr(), m))
            {
                Con_Printf("\x02%s:%d: \"%s %s\": not a mark\n", fileName(), lineNo, key.cStr(), value.cStr());
            }
        }
        if (n >= maxEntries || findEntry(name.cStr()) >= 0)
        {
            Con_Printf("\x02%s:%d: %s: %s\n", fileName(), lineNo, name.cStr(), n >= maxEntries ? "too many" : "twice");
            return;
        }
        Entry& e = table.entries[static_cast<za::SizeT>(n)];
        q_strlcpy(e.name, baseName(name.cStr()), sizeof(e.name));
        e.marks = clamped(m);
        table.count.storeRelease(++n);
    });
    free(data);
    Con_DPrintf("geomodtex: %d textures' destruction marks from %s\n", n, fileName());
    loadPaint(table);
    loadScreens(table);
}

int count()
{
    ensureLoaded();
    const auto& table = *marksTable.data;
    int         n     = 0;
    const int   c     = table.count.loadAcquire();
    for (int i = 0; i < c; ++i)
    {
        n += isDefault(table.entries[static_cast<za::SizeT>(i)].marks) ? 0 : 1;
    }
    return n;
}

bool paintOf(const char* texture, int& w, int& h, za::Vector<za::U8>& out)
{
    ensureLoaded();
    if (!texture || !texture[0])
    {
        return false;
    }
    for (const Table::Paint& p : marksTable.data->paints)
    {
        if (!q_strcasecmp(p.name, baseName(texture)))
        {
            w   = p.w;
            h   = p.h;
            out = p.mask;
            return true;
        }
    }
    return false;
}

bool setPaint(const char* texture, const int w, const int h, const za::Vector<za::U8>& mask)
{
    ensureLoaded();
    auto&       table = *marksTable.data;
    const char* name  = baseName(texture);
    bool        any   = false;
    for (const za::U8 m : mask)
    {
        any = any || m;
    }
    const bool fits = w > 0 && h > 0 && mask.size() == static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h);
    za::SizeT  i    = 0;
    while (i < table.paints.size() && q_strcasecmp(table.paints[i].name, name))
    {
        ++i;
    }
    if (!any || !fits)
    {
        if (i == table.paints.size())
        {
            return true;
        }
        table.paints.erase(table.paints.begin() + static_cast<za::PtrDiffT>(i));
    }
    else
    {
        if (i == table.paints.size())
        {
            table.paints.pushBack(Table::Paint{});
            q_strlcpy(table.paints.back().name, name, sizeof(table.paints.back().name));
            // (sorted by name, as the marks: a hand edit diffs line by line)
            while (i > 0 && q_strcasecmp(table.paints[i - 1].name, name) > 0)
            {
                Table::Paint t      = ZA_MOVE(table.paints[i - 1]);
                table.paints[i - 1] = ZA_MOVE(table.paints[i]);
                table.paints[i]     = ZA_MOVE(t);
                --i;
            }
        }
        table.paints[i].w    = w;
        table.paints[i].h    = h;
        table.paints[i].mask = mask;
    }
    table.generation++;
    return savePaint(table);
}

bool screensOf(const char* texture, const int w, const int h, const za::U8* px, za::Vector<ScreenArea>& out)
{
    ensureLoaded();
    auto&              table   = *marksTable.data;
    unsigned long long picture = 0; // (asked for only where a line names one, or guesses)
    const auto         number  = [&]
    {
        picture = picture ? picture : pictureOf(w, h, px);
        return picture;
    };
    const Table::Screens* found = nullptr; // (its own picture's line, else the * one)
    for (const Table::Screens& s : table.screens)
    {
        if (sameKind(s, texture, w, h) && (s.picture ? s.picture == number() : !found))
        {
            found = &s;
        }
    }
    if (!found)
    {
        return false;
    }
    out = found->guess ? guessOf(table, number(), w, h, px) : found->areas;
    return !out.empty();
}

unsigned long long pictureOf(const int w, const int h, const za::U8* px)
{
    const unsigned long long n = diskcache::fnv(diskcache::fnvStart, px, static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h));
    return n ? n : 1ull; // (0: any)
}

ScreenLine screenLine(const char* texture, const int w, const int h, const unsigned long long picture)
{
    ensureLoaded();
    const auto&     table = *marksTable.data;
    const za::SizeT i     = findScreens(table, texture, w, h, picture);
    return i < table.screens.size() ? ScreenLine{true, table.screens[i].guess, table.screens[i].areas} : ScreenLine{};
}

bool screenPictures(const char* texture, const int w, const int h)
{
    ensureLoaded();
    for (const Table::Screens& s : marksTable.data->screens)
    {
        if (s.picture && sameKind(s, texture, w, h))
        {
            return true;
        }
    }
    return false;
}

bool setScreenLine(const char* texture, const int w, const int h, const unsigned long long picture, const ScreenLine& line)
{
    ensureLoaded();
    auto&           table = *marksTable.data;
    const za::SizeT i     = findScreens(table, texture, w, h, picture);
    if (i < table.screens.size())
    {
        table.screens.erase(table.screens.begin() + static_cast<za::PtrDiffT>(i));
    }
    else if (!line.has)
    {
        return true;
    }
    if (line.has)
    {
        Table::Screens s;
        q_strlcpy(s.name, baseName(texture), sizeof(s.name));
        q_strlwr(s.name);
        s.w       = w;
        s.h       = h;
        s.picture = picture;
        s.guess   = line.guess;
        s.areas   = line.guess ? za::Vector<ScreenArea>{} : line.areas;
        (void)insertScreens(table, ZA_MOVE(s));
    }
    table.generation++;
    return saveScreens(table);
}

const char* screensFileName()
{
    return strstr(fileName(), "_test.") ? "data/screens_test.txt" : "data/screens.txt";
}

const char* paintFileName()
{
    return marksTable.testPaint ? marksTable.testPaint : "data/lamp_paint.txt";
}

void usePaintFile(const char* file)
{
    marksTable.testPaint = file;
}

const char* fileName()
{
    return vr_geomod_tex_file.string && vr_geomod_tex_file.string[0] ? vr_geomod_tex_file.string : "data/geomod_textures.txt";
}

const char* statusLine(const char* texture, const int line)
{
    ensureLoaded();
    const Marks                m   = marksOf(texture);
    const blastcarve::Material mat = blastcarve::materialOf(texture, m);
    if (line == 0)
    {
        char why[32];
        q_snprintf(why, sizeof(why), "marked; name: %s", blastcarve::materialName(blastcarve::namedMaterial(texture)));
        return va("Breaks as %s (%s)", blastcarve::materialName(mat), m.material >= 0 ? why : "its name");
    }
    if (line == 1)
    {
        if (vr_blastmat.value == 0.f)
        {
            return "Crater x1.00 (Materials Matter off)";
        }
        // (the same blast's crater: its material's, times its size, over its resistance)
        const float scale = blastcarve::materialScale(mat);
        return va("Crater x%.2f = %s %.2f x %.2f / %.2f",
                  static_cast<double>(scale * m.size / za::clamp(m.resist, 0.05f, 20.f)),
                  blastcarve::materialName(mat),
                  static_cast<double>(scale),
                  static_cast<double>(m.size),
                  static_cast<double>(m.resist));
    }
    const char* inside = geomod::insideTexture(texture);
    const bool  own    = !inside || !q_strcasecmp(inside, texture);
    return va("Inside %s, rubble x%.2f, door x%.2f",
              own ? "its own" : (!q_strncasecmp(inside, "qvrin", 5) ? inside + 5 : inside), // (a built-in's: its word)
              static_cast<double>(vr_geomod_rubble_amount.value * m.debris),
              static_cast<double>(geomoddoors::textureDensity(texture)));
}

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_tex", tex_f);           // a texture's destruction marks set (or printed)
    Cmd_AddCommand("vr_geomod_tex_reload", reload_f); // the file read again
    Cmd_AddCommand("vr_geomod_tex_reset", reset_f);   // a texture's marks removed
}

} // namespace qvr::geomodtex
