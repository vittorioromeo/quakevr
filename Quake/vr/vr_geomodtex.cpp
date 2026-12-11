// vr_geomodtex.cpp -- each texture's destruction marks (texmarksmat); see vr_geomodtex.hpp.

#include "q_stdinc.h"
#include "q_types.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "strl_fn.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_blastkinds.hpp"
#include "vr_files.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_grass.hpp"
#include "vr_geomodtex.hpp"

#include <stdlib.h>

namespace qvr::geomodtex
{
namespace
{

constexpr int maxEntries = 512;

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
    bool                         loaded{false};
    bool                         saved{true};
    char                         pathText[MAX_OSPATH]{};
};
Table table; // seat-shared: the textures' marks are the world's (one file, read by the carves)

// Debug > Grass > Texture Marks' Destruction rows: the texture they show and the values they showed (a row set
// otherwise is a change).
constexpr int rowCount = 5;
struct Rows
{
    bool  wanted{false}; // the page was shown
    char  name[16]{};
    float shown[rowCount]{};
};
Rows rows; // seat-shared: a Debug page's rows (the grass's aim is too)

constexpr const char* fileHead =
    "// quakevr/data/geomod_textures.txt -- each texture's destruction marks (texmarksmat; Quake/vr/vr_geomodtex.hpp).\n"
    "// Written by Debug > Grass > Texture Marks (the texture you aim at: its Destruction rows) and vr_geomod_tex; read at\n"
    "// each map's load (and vr_geomod_tex_reload). One line a texture (its animation's +0/-0 prefix left out), only what\n"
    "// is set:\n"
    "//   <texture> [material <unknown|metal|stone|brick|rock|wood|dirt>] [size <x>] [resist <x>] [debris <x>] [weight <x>]\n"
    "// material: what it breaks as instead of what its name reads as (its crater's size, its inside, a door's weight);\n"
    "// size: its craters' radius, times; resist: the damage a crater takes, times (a weak blast may carve nothing);\n"
    "// debris: its craters' rubble, times; weight: a blown-off door of it, times. Each on top of its material's.\n";

[[nodiscard]] const char* baseName(const char* texture)
{
    return (texture[0] == '+' || texture[0] == '-') && texture[1] ? texture + 2 : texture;
}

[[nodiscard]] int findEntry(const char* texture)
{
    const char* name = baseName(texture);
    const int   n    = table.count.loadAcquire();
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
    return m.material < 0 && near1(m.size) && near1(m.resist) && near1(m.debris) && near1(m.weight);
}

// Two decimals, as written (the kept marks read back the same).
[[nodiscard]] float hundredths(const float v, const float lo, const float hi)
{
    return za::round(za::clamp(v, lo, hi) * 100.f) / 100.f;
}

[[nodiscard]] Marks clamped(const Marks& m)
{
    Marks o;
    o.material = m.material >= 0 && m.material < static_cast<int>(blastcarve::Material::Count) ? m.material : -1;
    o.size     = hundredths(m.size, 0.f, 4.f);
    o.resist   = hundredths(m.resist, 0.05f, 20.f);
    o.debris   = hundredths(m.debris, 0.f, 8.f);
    o.weight   = hundredths(m.weight, 0.05f, 20.f);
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
    else
    {
        return false;
    }
    return true;
}

bool save()
{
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
                      [](const int a, const int b)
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
        out += line;
        out += "\n";
    }
    // (LF only, as committed: his edits from play diff line by line against the shipped file)
    return files::writeBytes(files::quakevrWritePath(fileName(), table.pathText, sizeof(table.pathText)),
                             out.cStr(),
                             out.size());
}

void ensureLoaded()
{
    if (!table.loaded)
    {
        load();
    }
}

// The rows set to the texture's marks, and remembered as shown.
void rowsLoad()
{
    const Marks m = marksOf(rows.name);
    rows.shown[0] = static_cast<float>(m.material);
    rows.shown[1] = m.size;
    rows.shown[2] = m.resist;
    rows.shown[3] = m.debris;
    rows.shown[4] = m.weight;
    Cvar_SetValueQuick(&vr_geomod_tex_material, rows.shown[0]);
    Cvar_SetValueQuick(&vr_geomod_tex_size, rows.shown[1]);
    Cvar_SetValueQuick(&vr_geomod_tex_resist, rows.shown[2]);
    Cvar_SetValueQuick(&vr_geomod_tex_debris, rows.shown[3]);
    Cvar_SetValueQuick(&vr_geomod_tex_weight, rows.shown[4]);
}

void print(const char* texture)
{
    const Marks m = marksOf(texture);
    Con_Printf("vr_geomod_tex: %s material %s (%s), size %.2f, resist %.2f, debris %.2f, weight %.2f\n",
               baseName(texture),
               blastcarve::materialName(blastcarve::materialOf(texture)),
               m.material >= 0 ? "its mark" : "its name",
               static_cast<double>(m.size),
               static_cast<double>(m.resist),
               static_cast<double>(m.debris),
               static_cast<double>(m.weight));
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
    rows.name[0] = '\0'; // (the page's rows read it again)
    print(texture);
}

// vr_geomod_tex_reload: the file read again (edited by hand).
void reload_f()
{
    load();
    Con_Printf("vr_geomod_tex_reload: %d textures from %s\n", count(), fileName());
}

// vr_geomod_tex_reset [texture]: the texture's (the aimed one's) marks removed.
void reset_f()
{
    const char* texture = Cmd_Argc() > 1 ? Cmd_Argv(1) : grass::aimedTexture();
    if (!texture)
    {
        Con_Printf("vr_geomod_tex_reset: no texture aimed at (Debug > Grass > Texture Marks, the menu closed)\n");
        return;
    }
    (void)set(texture, Marks{});
    rows.name[0] = '\0';
    Con_Printf("vr_geomod_tex_reset: %s back to its material's\n", baseName(texture));
}

} // namespace

Marks marksOf(const char* texture)
{
    if (!texture || !texture[0])
    {
        return Marks{};
    }
    const int i = findEntry(texture);
    return i >= 0 ? table.entries[static_cast<za::SizeT>(i)].marks : Marks{};
}

bool set(const char* texture, const Marks& m)
{
    ensureLoaded();
    if (!texture || !texture[0])
    {
        return false;
    }
    const Marks c = clamped(m);
    const int   i = findEntry(texture);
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
    table.loaded = true;
    table.saved  = true;
    rows.name[0] = '\0';
    table.count.storeRelease(0);
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(fileName(), nullptr));
    if (!data)
    {
        Con_DPrintf("geomodtex: no %s (no texture's destruction marks)\n", fileName());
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
}

int count()
{
    ensureLoaded();
    int       n = 0;
    const int c = table.count.loadAcquire();
    for (int i = 0; i < c; ++i)
    {
        n += isDefault(table.entries[static_cast<za::SizeT>(i)].marks) ? 0 : 1;
    }
    return n;
}

const char* fileName()
{
    return vr_geomod_tex_file.string && vr_geomod_tex_file.string[0] ? vr_geomod_tex_file.string : "data/geomod_textures.txt";
}

bool saved()
{
    return table.saved;
}

void rowsFrame()
{
    if (!rows.wanted)
    {
        return;
    }
    grass::aimFrame();
    const char* aimed = grass::aimedTexture();
    if (!aimed)
    {
        return;
    }
    ensureLoaded();
    if (q_strcasecmp(rows.name, baseName(aimed)) != 0)
    {
        q_strlcpy(rows.name, baseName(aimed), sizeof(rows.name));
        rowsLoad();
        return;
    }
    const float now[rowCount] = {vr_geomod_tex_material.value,
                                 vr_geomod_tex_size.value,
                                 vr_geomod_tex_resist.value,
                                 vr_geomod_tex_debris.value,
                                 vr_geomod_tex_weight.value};
    bool        changed       = false;
    for (int i = 0; i < rowCount; ++i)
    {
        changed = changed || za::fabs(now[i] - rows.shown[i]) > 1e-4f;
    }
    if (!changed)
    {
        return;
    }
    Marks m;
    m.material = static_cast<int>(za::round(now[0]));
    m.size     = now[1];
    m.resist   = now[2];
    m.debris   = now[3];
    m.weight   = now[4];
    (void)set(rows.name, m);
    Con_DPrintf("geomodtex: %s marked: material %d, size %.2f, resist %.2f, debris %.2f, weight %.2f%s\n",
                rows.name,
                m.material,
                static_cast<double>(m.size),
                static_cast<double>(m.resist),
                static_cast<double>(m.debris),
                static_cast<double>(m.weight),
                table.saved ? "" : " (NOT written)");
    rowsLoad(); // (the values as kept: clamped)
}

const char* pageLine(const int line)
{
    rows.wanted         = true;
    const char* texture = grass::aimedTexture();
    if (!texture)
    {
        return line == 0 ? "Aim at a wall to see how it breaks." : "";
    }
    ensureLoaded();
    const Marks                m   = marksOf(texture);
    const blastcarve::Material mat = blastcarve::materialOf(texture);
    // (the page's lines are narrow: about 40 characters)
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
    if (line == 2)
    {
        const char* inside = geomod::insideTexture(texture);
        const bool  own    = !inside || !q_strcasecmp(inside, texture);
        return va("Inside %s, rubble x%.2f, door x%.2f",
                  own ? "its own" : (!q_strncasecmp(inside, "qvrin", 5) ? inside + 5 : inside), // (a built-in's: its word)
                  static_cast<double>(vr_geomod_rubble_amount.value * m.debris),
                  static_cast<double>(geomoddoors::textureDensity(texture)));
    }
    return va("%s: %d textures%s", fileName(), count(), table.saved ? "" : " (NOT written)");
}

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_tex", tex_f);           // a texture's destruction marks set (or printed)
    Cmd_AddCommand("vr_geomod_tex_reload", reload_f); // the file read again
    Cmd_AddCommand("vr_geomod_tex_reset", reset_f);   // the aimed (or named) texture's marks removed
}

} // namespace qvr::geomodtex
