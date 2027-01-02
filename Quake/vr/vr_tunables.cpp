// vr_tunables.cpp -- the tuning constants (vr_tunables.inc; vr_cvars.hpp, "Tuning constants"): their stand-in cvars
// for the QC, and live tuning in a development build.
//
// Live tuning (every build but a release, QVR_RELEASE): each constant is a variable of its own, read where it is used
// as name.value / name.string (one load). It is set by:
// - the console: `tune <name> <value>` (`tune <name>`: its value, default, range and help; `tune <part>`: the names
//   holding it; `tune`: the ones changed), `tune_reset [name]` (all without one); tab completes the names;
// - the Debug > Tunables page (vr_menu_tunables.inc): its rows (vr_tunables.inc) set the stand-in cvars, and a set
//   of an unregistered cvar comes here (Cvar_SetQuick: VR_TunableSetVar);
// - tunables.cfg in the game folder: the ones off their defaults (`tune <name> "<value>"` lines), read once after the
//   config (vr_migrate_config), written with the config (Host_WriteConfiguration: at quit, the menu's Save Default; not
//   by a copy that never writes its config). A console notice says how many it set;
// - a sparse config's line for a setting that became a constant (tunablesTakeConfigLines): kept as if tuned, one
// console
//   line each.
// The values become the shipped defaults by Misc/quakevr/tune_promote.py (a tunables.cfg's values into vr_tunables.inc,
// on a worker's tree); the game never writes a source file. A release stops on any not promoted (make_release.ps1).
//
// A release build reads each constant's default, folded in at compile time; none of this is in it (the stand-ins stay,
// constant: the QC reads them by name the same way in both builds).

#include "vr_process.hpp"
#include "cvar_type.h"
#include <stdio.h>
#include <stdlib.h>
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_tunables.hpp"
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "vr_tunables_api.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_config.h"
#include "Zancle/Base/Macros.hpp"
#include "vr_configsave.hpp"
#include "vr_scenario_view.hpp"
#include "vr_testbatch.hpp"

namespace qvr
{

namespace
{
constexpr const char* tunableNames[tunableCount] = {
#define QVR_TUNABLE(name, def) #name,
#include "tunables/vr_tunables_defaults.inc"
#undef QVR_TUNABLE
};

// As q_strcasecmp compares: A to Z as a to z (FNV-1a).
[[nodiscard]] constexpr za::U32 nameHash(const char* name)
{
    za::U32 hash = 2166136261u;
    for (; *name; ++name)
    {
        const char c = *name >= 'A' && *name <= 'Z' ? static_cast<char>(*name + ('a' - 'A')) : *name;
        hash         = (hash ^ static_cast<unsigned char>(c)) * 16777619u;
    }
    return hash ^ (hash >> 16);
}

// The names by their hash (open addressing, at most half full), made by the compiler: a slot's number + 1, 0 empty.
// The game code reads constants by name as it runs (AD's guns, one made up of the gun's name: VR_ADGun_Value), and each
// read compared the name with every one of them.
struct TunableNames
{
    static constexpr za::U32 slots = 16384;
    static_assert(tunableCount <= static_cast<int>(slots / 2));

    za::U16 at[slots]{};

    consteval TunableNames()
    {
        for (int id = 0; id < tunableCount; ++id)
        {
            za::U32 slot = nameHash(tunableNames[id]) % slots;
            while (at[slot])
            {
                slot = (slot + 1) % slots;
            }
            at[slot] = static_cast<za::U16>(id + 1);
        }
    }
};
constexpr TunableNames namesTable;

// The constant's number (its place in vr_tunables.inc), -1: none.
[[nodiscard]] int tunableNamed(const char* name)
{
    constexpr za::U32 slots = TunableNames::slots;
    for (za::U32 slot = nameHash(name) % slots; namesTable.at[slot]; slot = (slot + 1) % slots)
    {
        const int id = namesTable.at[slot] - 1;
        if (!q_strcasecmp(tunableNames[id], name))
        {
            return id;
        }
    }
    return -1;
}
} // namespace

#ifdef QVR_RELEASE

namespace
{

const cvar_t tunableStandIns[] = {
    #define QVR_TUNABLE(name, def) {#name, def, CVAR_NONE, tunableValue(def), def},
    #include "tunables/vr_tunables_defaults.inc"
    #undef QVR_TUNABLE
};

// The generated area headers (tunables/, gen_tunable_areas.py) give each constant vr_tunables.inc's default.
constexpr bool sameText(const char* a, const char* b)
{
    for (; *a == *b; ++a, ++b)
    {
        if (*a == '\0')
        {
            return true;
        }
    }
    return false;
}
    #define QVR_TUNABLE(id, def) static_assert(sameText(id.string, def) && sameText(id.name, #id));
    #include "tunables/vr_tunables_defaults.inc"
    #undef QVR_TUNABLE

} // namespace

const cvar_t* tunableFind(const char* name)
{
    const int id = tunableNamed(name);
    return id >= 0 ? &tunableStandIns[id] : nullptr;
}

void tunablesInit()
{
}

void tunablesLoad()
{
}

void tunableTakeConfigLine(const char* name, const char* value)
{
    (void)name;
    (void)value;
}

cvar_t* settingByName(const char* name)
{
    return Cvar_FindVar(name); // (a release's constants are constants)
}

} // namespace qvr

extern "C" int VR_TunableSetVar(cvar_t* var, const char* value)
{
    (void)var;
    (void)value;
    return 0;
}

extern "C" int VR_TunablesWrite(void)
{
    return 1; // (no tunables.cfg in a release)
}

extern "C" int VR_TunableCommand(void)
{
    return 0; // (a release's constants are constants: no console name)
}

extern "C" int VR_IsTunable(const char* name)
{
    (void)name;
    return 0;
}

extern "C" int VR_TunableSetByName(const char* name, const char* value)
{
    (void)name;
    (void)value;
    return 0; // (constants)
}

extern "C" void VR_TunableTabList(const char* partial)
{
    (void)partial;
}

#else // development build: live tuning

    // The values now: the defaults, or what tune set.
    #define QVR_TUNABLE(name, def) Tunable name = {#name, def, tunableValue(def)};
    #include "tunables/vr_tunables_defaults.inc"
    #undef QVR_TUNABLE

Tunable* const tunables[tunableCount] = {
    #define QVR_TUNABLE(name, def) &name,
    #include "tunables/vr_tunables_defaults.inc"
    #undef QVR_TUNABLE
};

namespace
{

constexpr const char* tunableDefaults[tunableCount] = {
    #define QVR_TUNABLE(name, def) def,
    #include "tunables/vr_tunables_defaults.inc"
    #undef QVR_TUNABLE
};

// The QC's (and the Tunables page's) view of each: its string and value kept the constant's (tunableSet).
cvar_t tunableStandIns[tunableCount] = {
    #define QVR_TUNABLE(name, def) {#name, def, CVAR_NONE, tunableValue(def), def},
    #include "tunables/vr_tunables_defaults.inc"
    #undef QVR_TUNABLE
};

    // The rows' cycles' choices, then the rows (vr_tunables.inc).
    #define QVR_TUNABLE_GROUP(label)
    #define QVR_TUNABLE_SLIDER(name, label, min, max, step, format, hardMin, hardMax, help)
    #define QVR_TUNABLE_TEXT(name, label, help)
    #define QVR_TUNABLE_CYCLE(name, label, help, ...) constexpr TunableChoice tunableChoices_##name[] = {__VA_ARGS__};
    #define QVR_TUNABLE(name, def, kind, ...)         QVR_TUNABLE_##kind(name, __VA_ARGS__)
    #include "vr_tunables.inc"
    #undef QVR_TUNABLE
    #undef QVR_TUNABLE_GROUP
    #undef QVR_TUNABLE_SLIDER
    #undef QVR_TUNABLE_TEXT
    #undef QVR_TUNABLE_CYCLE

constexpr TunableRow tunableRowTable[] = {
    #define QVR_TUNABLE_GROUP(label) \
        {TunableRow::Group, -1, label, 0.f, 0.f, 0.f, nullptr, 0.f, 0.f, nullptr, nullptr, 0},
    #define QVR_TUNABLE_SLIDER(name, label, min, max, step, format, hardMin, hardMax, help) \
        {TunableRow::Slider, tunableId_##name, label, min, max, step, format, hardMin, hardMax, help, nullptr, 0},
    #define QVR_TUNABLE_TEXT(name, label, help) \
        {TunableRow::Text, tunableId_##name, label, 0.f, 0.f, 0.f, nullptr, 0.f, 0.f, help, nullptr, 0},
    #define QVR_TUNABLE_CYCLE(name, label, help, ...) \
        {TunableRow::Cycle,                           \
         tunableId_##name,                            \
         label,                                       \
         0.f,                                         \
         0.f,                                         \
         0.f,                                         \
         nullptr,                                     \
         0.f,                                         \
         0.f,                                         \
         help,                                        \
         tunableChoices_##name,                       \
         static_cast<int>(sizeof(tunableChoices_##name) / sizeof(tunableChoices_##name[0]))},
    #define QVR_TUNABLE(name, def, kind, ...) QVR_TUNABLE_##kind(name, __VA_ARGS__)
    #include "vr_tunables.inc"
    #undef QVR_TUNABLE
    #undef QVR_TUNABLE_GROUP
    #undef QVR_TUNABLE_SLIDER
    #undef QVR_TUNABLE_TEXT
    #undef QVR_TUNABLE_CYCLE
};
constexpr int tunableRowCount = static_cast<int>(sizeof(tunableRowTable) / sizeof(tunableRowTable[0]));

// One row a constant, in vr_tunables.inc's order (a constant added there needs its row).
[[nodiscard]] constexpr bool rowsMatchTunables()
{
    int next = 0;
    for (const TunableRow& r : tunableRowTable)
    {
        if (r.kind != TunableRow::Group)
        {
            if (r.id != next)
            {
                return false;
            }
            ++next;
        }
    }
    return next == tunableCount;
}
static_assert(rowsMatchTunables(), "Each tuning constant needs one row in TunableId order");

// Each constant's row and the group (page) above it, by TunableId.
struct RowIndex
{
    int row[tunableCount];
    int group[tunableCount];
};
[[nodiscard]] constexpr RowIndex rowIndexOf()
{
    RowIndex index{};
    int      group = -1;
    for (int i = 0; i < tunableRowCount; i++)
    {
        const TunableRow& r = tunableRowTable[i];
        if (r.kind == TunableRow::Group)
        {
            group = i;
            continue;
        }
        index.row[r.id]   = i;
        index.group[r.id] = group;
    }
    return index;
}
constexpr RowIndex rowIndex = rowIndexOf();

// A constant's value set off its default (Z_Strdup'd; nullptr: its default).
struct TuningFile
{
    char* overrides[tunableCount]{};
    int   overrideCount = 0;
    int   loadedCount   = -1;    // how many tunables.cfg set at start (-1: not read)
    bool  fileLoaded    = false; // tunables.cfg read (until then it is not written: it would lose what is in it)
    bool  fileDirty     = false; // a constant set since it was read or written
};
constinit qvr::mem::Process<TuningFile> configFile;

cvar_t vr_tunables_show_changed = {"vr_tunables_show_changed", "0", CVAR_NONE}; // the Tunables page: changed ones only

[[nodiscard]] bool numeric(const char* s)
{
    char* end = nullptr;
    strtod(s, &end);
    return end != s && *end == '\0';
}

[[nodiscard]] bool sameAsDefault(int id, const char* value)
{
    const char* def = tunableDefaults[id];
    return !ZA_STRCMP(value, def) || (numeric(value) && numeric(def) && Q_atof(value) == Q_atof(def));
}

[[nodiscard]] za::String filePath()
{
    return za::String{va("%s/tunables.cfg", com_gamedir)};
}

void describe(int id)
{
    const TunableRow& r = tunableRow(id);
    Con_Printf("%s = \"%s\"%s (default \"%s\")\n",
               tunables[id]->name,
               tunables[id]->string,
               tunableChanged(id) ? " [changed]" : "",
               tunableDefaults[id]);
    if (r.kind == TunableRow::Slider)
    {
        Con_Printf("  %s: %g to %g, step %g (as far as %g to %g)\n", r.label, r.min, r.max, r.step, r.hardMin, r.hardMax);
    }
    else if (r.kind == TunableRow::Cycle)
    {
        Con_Printf("  %s:", r.label);
        for (int c = 0; c < r.choiceCount; c++)
        {
            Con_Printf(" %g %s%s", r.choices[c].value, r.choices[c].label, c + 1 < r.choiceCount ? "," : "");
        }
        Con_Printf("\n");
    }
    else
    {
        Con_Printf("  %s (a text: tune %s \"...\")\n", r.label, tunables[id]->name);
    }
    Con_Printf("  %s%s%s\n", tunableGroup(id), r.help && r.help[0] ? ": " : "", r.help ? r.help : "");
}

void listChanged()
{
    for (int id = 0; id < tunableCount; id++)
    {
        if (configFile.overrides[id])
        {
            Con_Printf("  %s = \"%s\" (default \"%s\")\n", tunables[id]->name, tunables[id]->string, tunableDefaults[id]);
        }
    }
}

void tune_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "tune <name> [value]: a tuning constant's value, range and help, or set it (live; kept in "
            "tunables.cfg). tune <part of a name>: the names holding it. tune_reset [name]: back to the default "
            "(all without a name). Debug > Tunables: the same as sliders.\n");
        Con_Printf("%d of %d tuning constants set off their defaults%s\n",
                   configFile.overrideCount,
                   static_cast<int>(tunableCount),
                   configFile.overrideCount ? ":" : "");
        listChanged();
        return;
    }
    const int id = tunableIndex(Cmd_Argv(1));
    if (id < 0)
    {
        int found = 0;
        for (int i = 0; i < tunableCount; i++)
        {
            if (q_strcasestr(tunables[i]->name, Cmd_Argv(1)))
            {
                if (found < 60)
                {
                    Con_Printf("  %s = \"%s\"%s\n",
                               tunables[i]->name,
                               tunables[i]->string,
                               configFile.overrides[i] ? " [changed]" : "");
                }
                found++;
            }
        }
        if (!found)
        {
            Con_Printf("tune: no tuning constant \"%s\" (tune with a part of a name lists the names holding it)\n",
                       Cmd_Argv(1));
        }
        else if (found > 60)
        {
            Con_Printf("  ... %d more\n", found - 60);
        }
        return;
    }
    if (Cmd_Argc() == 2)
    {
        describe(id);
        return;
    }
    za::String value{Cmd_Argv(2)};
    for (int a = 3; a < Cmd_Argc(); a++)
    {
        value += ' ';
        value += Cmd_Argv(a);
    }
    tunableSet(id, value.cStr());
    Con_Printf("%s = \"%s\"%s\n", tunables[id]->name, tunables[id]->string, configFile.overrides[id] ? "" : " (its default)");
}

void tuneReset_f()
{
    if (Cmd_Argc() < 2)
    {
        const int was = configFile.overrideCount;
        tunablesResetAll();
        Con_Printf("tune_reset: %d tuning constant%s back to %s default\n", was, was == 1 ? "" : "s", was == 1 ? "its" : "their");
        return;
    }
    const int id = tunableIndex(Cmd_Argv(1));
    if (id < 0)
    {
        Con_Printf("tune_reset: no tuning constant \"%s\"\n", Cmd_Argv(1));
        return;
    }
    tunableReset(id);
    Con_Printf("%s = \"%s\" (its default)\n", tunables[id]->name, tunables[id]->string);
}

// vr_tunables_test <step> (Misc/quakevr/tunables_test.sh): live tuning's round trip, every reader checked. Steps:
// set (a number by tune, one by a Tunables page row's Cvar_SetQuick, a text), write (tunables.cfg as at quit),
// checkfile (its lines), reload (the values back to their defaults in memory, the file read again), checkloaded (as
// set: a new start), reset (tune_reset: all back), checkreset, oldconfig (none set: the baseline config's stale lines,
// older than sparse configs, not taken), configline (a sparse config's line for a constant taken, then tunables.cfg
// read, and both still to be written at quit), done (the verdict line).
constinit mem::Process<testkit::Tally> testTally;

void testCheck(bool ok, const char* what)
{
    testTally.check(ok, "tunables_test", what);
}

// Every reader of a number: C++ (the name), the QC's cvar() (Cvar_VariableValue/String) and bi::setting (the
// stand-in tunableFind gives), the Tunables page's row (the stand-in).
void testReaders(const char* name, float cxx, float want)
{
    const cvar_t* standIn = tunableFind(name);
    testCheck(cxx == want, va("%s: C++ reads %g (want %g)", name, cxx, want));
    testCheck(Cvar_VariableValue(name) == want, va("%s: QC cvar() reads %g", name, Cvar_VariableValue(name)));
    testCheck(standIn && standIn->value == want, va("%s: its stand-in reads %g", name, standIn ? standIn->value : -1.f));
}

void testExpectSet(bool set)
{
    testReaders("vr_throw_gain_lo", vr_throw_gain_lo.value, set ? 2.25f : 1.5f);
    testReaders("vr_throw_gain_hi", vr_throw_gain_hi.value, set ? 7.5f : 6.f);
    const char* tint = set ? "1 0.5 0.25" : "0.85 0.95 1.15";
    testCheck(!ZA_STRCMP(vr_bullettime_fx_tint.string, tint),
              va("vr_bullettime_fx_tint: C++ reads \"%s\"", vr_bullettime_fx_tint.string));
    testCheck(!ZA_STRCMP(Cvar_VariableString("vr_bullettime_fx_tint"), tint),
              va("vr_bullettime_fx_tint: QC cvar_string() reads \"%s\"", Cvar_VariableString("vr_bullettime_fx_tint")));
    testCheck(configFile.overrideCount == (set ? 3 : 0), va("%d changed", configFile.overrideCount));
}

void tunablesTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "set"))
    {
        tunablesResetAll();
        testExpectSet(false);
        Cmd_ExecuteString("tune vr_throw_gain_lo 2.25", src_command);
        Cvar_SetValueQuick(tunableStandIn(tunableId_vr_throw_gain_hi), 7.5f); // as a Tunables page slider sets it
        Cmd_ExecuteString("tune vr_bullettime_fx_tint 1 0.5 0.25", src_command);
        testExpectSet(true);
        Cmd_ExecuteString("tune vr_throw_gain_lo 1.50", src_command); // its default, written another way: not changed
        testCheck(!tunableChanged(tunableId_vr_throw_gain_lo) && configFile.overrideCount == 2,
                  "set to its default: not changed");
        Cmd_ExecuteString("tune vr_throw_gain_lo 2.25", src_command);
    }
    else if (!ZA_STRCMP(step, "write"))
    {
        configFile.fileDirty = true;
        VR_TunablesWrite();
    }
    else if (!ZA_STRCMP(step, "checkfile"))
    {
        long  len  = 0;
        char* text = reinterpret_cast<char*>(COM_LoadMallocFile_TextMode_OSPath(filePath().cStr(), &len));
        testCheck(text && ZA_STRSTR(text, "tune vr_throw_gain_lo \"2.25\"\n") &&
                      ZA_STRSTR(text, "tune vr_throw_gain_hi \"7.5\"\n") &&
                      ZA_STRSTR(text, "tune vr_bullettime_fx_tint \"1 0.5 0.25\"\n") &&
                      !ZA_STRSTR(text, "vr_throw_peak_span"),
                  "tunables.cfg holds the three changed, nothing else");
        free(text);
    }
    else if (!ZA_STRCMP(step, "reload"))
    {
        const bool was = configFile.fileDirty;
        tunablesResetAll();
        testExpectSet(false);
        configFile.fileLoaded = false;
        tunablesLoad();
        testExpectSet(true);
        configFile.fileDirty = was;
    }
    else if (!ZA_STRCMP(step, "checkloaded"))
    {
        testCheck(configFile.loadedCount == 3, va("tunables.cfg set %d at start (and said so)", configFile.loadedCount));
        testExpectSet(true);
    }
    else if (!ZA_STRCMP(step, "checkset"))
    {
        testExpectSet(true);
    }
    else if (!ZA_STRCMP(step, "reset"))
    {
        Cmd_ExecuteString("tune_reset vr_throw_gain_lo", src_command);
        testCheck(!tunableChanged(tunableId_vr_throw_gain_lo) && vr_throw_gain_lo.value == 1.5f, "tune_reset <name>");
        Cmd_ExecuteString("tune_reset", src_command);
        testExpectSet(false);
    }
    else if (!ZA_STRCMP(step, "oldconfig"))
    {
        testCheck(configFile.overrideCount == 0,
                  va("an old full config sets no constant (%d set)", configFile.overrideCount));
    }
    else if (!ZA_STRCMP(step, "configline"))
    {
        // tunables.cfg with one constant, then the start's order: the config's lines, then that file.
        tunablesResetAll();
        tunableSet(tunableId_vr_throw_gain_hi, "7.5");
        configFile.fileLoaded = true;
        VR_TunablesWrite();
        tunablesResetAll();
        configFile.fileDirty = false; // (as at a start)
        const za::String path{va("%s/tunables_test_config.tmp", com_gamedir)};
        if (FILE* f = Sys_fopen(path.cStr(), "w"))
        {
            fprintf(f, "bind \"x\" \"impulse 1\"\nvr_throw_gain_lo \"2.25\"\nvr_throw_gain_hi \"6\"\nvr_cfg_version \"219\"\n");
            fclose(f);
        }
        const float version = vr_cfg_version.value;
        tunablesTakeConfigLines(path.cStr());
        Sys_remove(path.cStr());
        testCheck(vr_throw_gain_lo.value == 2.25f && configFile.overrideCount == 1,
                  va("the config's value taken (%g, %d set)", vr_throw_gain_lo.value, configFile.overrideCount));
        testCheck(vr_cfg_version.value == version, "a setting's line left alone");
        configFile.fileLoaded = false;
        tunablesLoad();
        testCheck(vr_throw_gain_lo.value == 2.25f && vr_throw_gain_hi.value == 7.5f && configFile.overrideCount == 2 &&
                      configFile.fileDirty,
                  va("kept beside tunables.cfg's, still to be written (%d set, dirty %d)",
                     configFile.overrideCount,
                     configFile.fileDirty));
    }
    else if (!ZA_STRCMP(step, "done"))
    {
        testTally.verdict("tunables_test");
        testTally = testkit::Tally{};
    }
    else
    {
        Con_Printf("vr_tunables_test set|write|checkfile|reload|checkloaded|checkset|reset|oldconfig|configline|done\n");
    }
}

void tuneComplete(const char* partial)
{
    for (int id = 0; id < tunableCount; id++)
    {
        Con_OfferCompletion(tunables[id]->name, partial, configFile.overrides[id] ? "changed" : "tunable");
    }
}

} // namespace

const cvar_t* tunableFind(const char* name)
{
    const int id = tunableIndex(name);
    return id >= 0 ? &tunableStandIns[id] : nullptr;
}

cvar_t* settingByName(const char* name)
{
    if (cvar_t* var = Cvar_FindVar(name))
    {
        return var;
    }
    const int id = tunableIndex(name);
    return id >= 0 ? &tunableStandIns[id] : nullptr;
}

int tunableIndex(const char* name)
{
    return tunableNamed(name);
}

const char* tunableDefault(int id)
{
    return tunableDefaults[id];
}

bool tunableChanged(int id)
{
    return configFile.overrides[id] != nullptr;
}

int tunablesChanged()
{
    return configFile.overrideCount;
}

const TunableRow& tunableRow(int id)
{
    return tunableRowTable[rowIndex.row[id]];
}

const char* tunableGroup(int id)
{
    return rowIndex.group[id] >= 0 ? tunableRowTable[rowIndex.group[id]].label : "Other";
}

const TunableRow* tunableRows(int* count)
{
    *count = tunableRowCount;
    return tunableRowTable;
}

cvar_t* tunableStandIn(int id)
{
    return &tunableStandIns[id];
}

void tunableSet(int id, const char* value)
{
    if (sameAsDefault(id, value))
    {
        if (!configFile.overrides[id])
        {
            return;
        }
        Z_Free(configFile.overrides[id]);
        configFile.overrides[id] = nullptr;
        configFile.overrideCount--;
        tunables[id]->string = tunableDefaults[id];
        tunables[id]->value  = tunableValue(tunableDefaults[id]);
    }
    else
    {
        if (configFile.overrides[id] && !ZA_STRCMP(configFile.overrides[id], value))
        {
            return;
        }
        char* now = Z_Strdup(value);
        if (configFile.overrides[id])
        {
            Z_Free(configFile.overrides[id]);
        }
        else
        {
            configFile.overrideCount++;
        }
        configFile.overrides[id] = now;
        tunables[id]->string     = now;
        tunables[id]->value      = Q_atof(now);
    }
    tunableStandIns[id].string = tunables[id]->string;
    tunableStandIns[id].value  = tunables[id]->value;
    configFile.fileDirty       = true;
    cvar_changes++; // (a map's menu panels draw again, vr_worldui.cpp: a tunable is no cvar, but a panel's text reads some)
}

void tunableReset(int id)
{
    tunableSet(id, tunableDefaults[id]);
}

void tunablesResetAll()
{
    for (int id = 0; id < tunableCount; id++)
    {
        tunableReset(id);
    }
}

void tunablesInit()
{
    // (a constant's compile-time value is Q_atof of its default, as its cvar's was; a difference is a bug here)
    for (int id = 0; id < tunableCount; id++)
    {
        if (tunables[id]->value != Q_atof(tunableDefaults[id]))
        {
            Con_Printf("VR: tuning constant %s: %.9g, not %.9g\n",
                       tunables[id]->name,
                       tunables[id]->value,
                       Q_atof(tunableDefaults[id]));
        }
    }
    if (cmd_function_t* cmd = Cmd_AddCommand("tune", tune_f))
    {
        cmd->completion = tuneComplete;
    }
    if (cmd_function_t* cmd = Cmd_AddCommand("tune_reset", tuneReset_f))
    {
        cmd->completion = tuneComplete;
    }
    Cmd_AddCommand("vr_tunables_test", tunablesTest_f);
    Cvar_RegisterVariable(&vr_tunables_show_changed);
}

cvar_t& tunablesShowChangedCvar()
{
    return vr_tunables_show_changed;
}

// tunables.cfg, read once after the config (vr_migrate_config): its constants set as it says. A name no longer a
// constant (renamed, made a setting again, removed) is reported and left out.
void tunablesLoad()
{
    if (configFile.fileLoaded)
    {
        return;
    }
    configFile.fileLoaded = true;
    bool takenFromConfig  = configFile.fileDirty; // (tunableTakeConfigLine, just before: still to be written)
    const za::String path = filePath();
    long             len  = 0;
    char*            text = reinterpret_cast<char*>(COM_LoadMallocFile_TextMode_OSPath(path.cStr(), &len));
    if (!text)
    {
        return;
    }
    const char* data = text;
    int         set  = 0;
    while ((data = COM_Parse(data)) != nullptr)
    {
        if (ZA_STRCMP(com_token, "tune") != 0)
        {
            continue;
        }
        if (!(data = COM_Parse(data)))
        {
            break;
        }
        char name[128];
        q_strlcpy(name, com_token, sizeof(name));
        if (!(data = COM_Parse(data)))
        {
            break;
        }
        const int id = tunableIndex(name);
        if (id < 0)
        {
            // Former tunables such as Stand Your Ground are now saved settings. Retire that line
            // on the next save so it cannot overwrite subsequent menu edits on every launch.
            if (cvar_t* const var = Cvar_FindVar(name))
            {
                Cvar_Set(var->name, com_token);
                if (var->flags & CVAR_ARCHIVE)
                    takenFromConfig = true;
                continue;
            }
            Con_Printf("\x02tunables.cfg: %s is no longer a tuning constant (left out)\n", name);
            continue;
        }
        tunableSet(id, com_token);
        set++;
    }
    free(text);
    configFile.fileDirty = takenFromConfig;
    if (configFile.overrideCount)
    {
        Con_Printf(
            "\x02%d tuning constant%s set off %s default by tunables.cfg (tune lists them; tune_reset puts them "
            "back)\n",
            configFile.overrideCount,
            configFile.overrideCount == 1 ? "" : "s",
            configFile.overrideCount == 1 ? "its" : "their");
    }
    configFile.loadedCount = set;
}

// A config's line for a name that is a constant now (tunablesTakeConfigLines; before tunablesLoad, so a tunables.cfg
// line for it, set later than the config's, wins): the value kept, as if tuned.
void tunableTakeConfigLine(const char* name, const char* value)
{
    const int id = tunableIndex(name);
    if (id < 0 || sameAsDefault(id, value))
    {
        return;
    }
    tunableSet(id, value);
    Con_Printf("\x02%s is a tuning constant now: the config's \"%s\" is kept in tunables.cfg (tune lists it)\n",
               tunables[id]->name,
               value);
}

} // namespace qvr

// With the config (Host_WriteConfiguration: at quit, and the menu's Save Default): the constants off their defaults, if
// any was set since; none: the file goes. 0 when the write failed (the file kept as it was), else 1.
// An automated test run (QVR_TEST_BACKGROUND: the kit's run.ps1, the multiplayer harness, the shell tests) never writes
// it: a test's `tune` lines are its own, and a run in a player's game folder would leave them in his file, from where
// they were promoted to the defaults (testdebt5: ledgebreak_test.sh's hang 30 s). QVR_TEST_WRITE_TUNABLES=1: a test of
// the file itself (tunables_test.sh, savecfg_test.sh) writes it as a game does.
extern "C" int VR_TunablesWrite(void)
{
    using namespace qvr;
    if (!configFile.fileLoaded || !configFile.fileDirty)
    {
        return 1;
    }
    const char* const writeAnyway = getenv("QVR_TEST_WRITE_TUNABLES"); // (set and not empty)
    if (getenv("QVR_TEST_BACKGROUND") && !(writeAnyway && *writeAnyway))
    {
        Con_Printf("tunables.cfg not written: a test run (%d tuning constant%s off its default)\n",
                   configFile.overrideCount,
                   configFile.overrideCount == 1 ? "" : "s");
        return 1;
    }
    // The text built here, written at once or on a Save Default's job (vr_configsave.cpp); written as clean from now (a
    // constant set before the job is done marks it again), dirty again if the write fails.
    configsave::File file;
    file.path   = filePath();
    file.name   = "tunables.cfg";
    file.report = [](const configsave::File& f)
    {
        switch (f.outcome)
        {
            case configsave::Outcome::Written:
                Con_Printf("Wrote tunables.cfg (%d tuning constant%s)\n", f.count, f.count == 1 ? "" : "s");
                break;
            case configsave::Outcome::Removed:
                Con_Printf("Removed tunables.cfg (no tuning constant off its default)\n");
                break;
            case configsave::Outcome::Absent:
                break;
            case configsave::Outcome::NotOpened:
                configFile.fileDirty = true;
                Con_Printf(
                    "\x02"
                    "Couldn't write tunables.cfg\n");
                break;
            case configsave::Outcome::NotWritten:
                configFile.fileDirty = true;
                Con_Printf(
                    "\x02"
                    "Couldn't write tunables.cfg (the disk full?): the file was kept as it was\n");
                break;
        }
    };
    // A scenario can be running (or loading) at quit or Save Default. Its cvar
    // snapshot also holds tunables, whose overrides are written separately
    // from ironwail.cfg. Substitute the player's values only in this write.
    const char* const* values = configFile.overrides;
    za::Vector<const char*> before;
    if (const auto* scene = scenario::runner(); scene && !scene->previous->empty())
    {
        before.reserve(tunableCount);
        for (const char* value : configFile.overrides)
            before.pushBack(value);
        for (const auto& saved : scene->previous->saved())
        {
            const int id = tunableNamed(saved.var->name);
            if (id >= 0 && saved.var == &tunableStandIns[id])
                before[id] = sameAsDefault(id, saved.value.cStr()) ? nullptr : saved.value.cStr();
        }
        values = before.data();
    }
    for (int id = 0; id < tunableCount; id++)
    {
        if (!values[id])
            continue;
        if (file.count == 0)
        {
            file.text =
                "// tunables.cfg -- Quake VR's tuning constants set off their defaults (tune; Debug > Tunables), "
                "written at quit\n// and read at start after the config. Misc/quakevr/tune_promote.py makes them "
                "the shipped defaults.\n";
        }
        file.text += "tune ";
        file.text += tunables[id]->name;
        file.text += " \"";
        file.text += values[id];
        file.text += "\"\n";
        ++file.count;
    }
    file.remove = file.count == 0;
    configFile.fileDirty = false;
    return configsave::write(ZA_MOVE(file)) ? 1 : 0;
}

// Cvar_SetQuick of a cvar never registered: a tuning constant's stand-in (a Tunables page row) sets the constant.
extern "C" int VR_TunableSetVar(cvar_t* var, const char* value)
{
    using namespace qvr;
    if (var < tunableStandIns || var >= tunableStandIns + tunableCount)
    {
        return 0;
    }
    tunableSet(static_cast<int>(var - tunableStandIns), value);
    return 1;
}

// A bare tunable name typed in the console ("vr_x 0.2" sets, "vr_x" shows), after cvars and commands missed it.
extern "C" int VR_TunableCommand(void)
{
    using namespace qvr;
    if (tunableIndex(Cmd_Argv(0)) < 0)
    {
        return 0;
    }
    const char* rest = Cmd_Argc() > 1 ? Cmd_Args() : "";
    Cmd_ExecuteString(va("tune %s %s", Cmd_Argv(0), rest), src_command);
    return 1;
}

extern "C" int VR_IsTunable(const char* name)
{
    return qvr::tunableIndex(name) >= 0;
}

// The game code's tune_set (the way a test sets a tuning constant: cvar_set never reaches one).
extern "C" int VR_TunableSetByName(const char* name, const char* value)
{
    const int id = qvr::tunableIndex(name);
    if (id < 0)
    {
        Con_Printf("tune_set: %s is not a tuning constant\n", name);
        return 0;
    }
    qvr::tunableSet(id, value);
    return 1;
}

// BuildTabList: the tunables among the cvars and commands.
extern "C" void VR_TunableTabList(const char* partial)
{
    using namespace qvr;
    for (int id = 0; id < tunableCount; id++)
    {
        if (q_strcasestr(tunables[id]->name, partial))
        {
            Con_OfferCompletion(tunables[id]->name, partial, configFile.overrides[id] ? "changed" : "tunable");
        }
    }
}

#endif
