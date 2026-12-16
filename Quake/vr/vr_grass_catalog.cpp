// Shared texture-name overrides. Grout mask pixels and relief images stay on the client.
#include "vr_alloccount.h"
#include "vr_grassmarks.hpp"
#include "vr_process.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "strl_fn.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_files.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/String/String.hpp"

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
mem::Process<MarksState> marks;

constexpr const char* KIND_NAMES[] = {"auto", "grass", "grout", "never"};

[[nodiscard]] bool sameName(const char* a, const char* b)
{
    return q_strcasecmp(a, b) == 0;
}

constexpr const char* MARKS_HEAD =
    "# grass_textures.txt: textures marked for the grass (Quake VR; Quake/vr/vr_grass_catalog.cpp, docs/vr-port/archive/ROUND26.md\n"
    "# \"grassgrout\"). Written by the Texture Tweaks window (vr_texstudio) and vr_grass_mark; read at each map's start,\n"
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
    VR_HeapFree(data);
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

} // namespace

const char* markKindName(const Mark kind)
{
    return KIND_NAMES[static_cast<int>(kind) & 3];
}

const char* marksName()
{
    return vr_grass_marks_file.string && vr_grass_marks_file.string[0] ? vr_grass_marks_file.string : "grass_textures.txt";
}

const char* marksWritePath()
{
    return files::quakevrWritePath(marksName(), marks.pathText, sizeof(marks.pathText));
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
    q_strlwr(e.name);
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
        if (q_strcasestr(texName, ex))
        {
            return ex;
        }
    }
    return nullptr;
}

} // namespace qvr::grass
