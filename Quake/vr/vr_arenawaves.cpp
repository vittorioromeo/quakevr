// vr_arenawaves.cpp -- the Survival Arena's wave presets: see vr_arenawaves.hpp.

#include "vr_arena_presets.hpp"

#include "cvars/vr_cvars_arena.hpp"
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"

#include <stdio.h>

namespace qvr::arenawaves
{
namespace
{

constexpr int fieldTexts = 16; // (what one QC entry look-up holds at once: VR_ARENA_PresetEntry's)

// arenawavesfield's fields (plain numbers in Quake/game/vr_arena.cpp: keep in step).
enum Field
{
    FieldKind,
    FieldMain,
    FieldOff,
    FieldArmour,
    FieldPieces,
    FieldCount,
    FieldDelay,
    FieldInfected,
    FieldBoss,
    FieldBad
};

struct RunState
{
    bool       running{false};
    Preset     preset; // the preset QC's director reads (arenawavesload made it)
    za::String name;

    char text[fieldTexts][64]{}; // arenawavesfield's answers (a ring: PR_SetEngineString keeps the pointers)
    int  nextText{0};
};
RunState run;

[[nodiscard]] const char* fieldText(const char* s)
{
    char* t      = run.text[run.nextText];
    run.nextText = (run.nextText + 1) % fieldTexts;
    q_strlcpy(t, s, sizeof(run.text[0]));
    return t;
}

[[nodiscard]] const char* fieldOf(int wave, int entry, int field)
{
    if (wave == -2)
    {
        return mapListed(sv.name) ? "1" : "0";
    }
    if (wave == -1)
    {
        return va("%d", static_cast<int>(run.preset.after));
    }
    if (!run.running || wave < 0 || wave >= static_cast<int>(run.preset.waves.size()))
    {
        return "";
    }
    const Wave& w = run.preset.waves[static_cast<za::SizeT>(wave)];
    if (entry < 0)
    {
        return va("%d", field == 1 ? w.pool : static_cast<int>(w.entries.size()));
    }
    if (entry >= static_cast<int>(w.entries.size()))
    {
        return "";
    }
    const Entry& e = w.entries[static_cast<za::SizeT>(entry)];
    switch (field)
    {
        case FieldKind:
            return e.kind;
        case FieldMain:
            return e.mainHand;
        case FieldOff:
            return e.off;
        case FieldArmour:
            return va("%d", armourCode(e.armour));
        case FieldPieces:
            return va("%d", piecesMask(e.pieces));
        case FieldCount:
            return va("%d", e.count);
        case FieldDelay:
            return va("%g", e.delay);
        case FieldInfected:
            return e.infected;
        case FieldBoss:
            return va("%d", e.boss);
        case FieldBad:
            return badReason(e);
        default:
            return "";
    }
}

// ---- Commands ------------------------------------------------------------------------------------------------------

// vr_arena_play <preset | default> [wave] [map]: the preset (a saved one) plays from that wave in this arena map, or in
// `map` (the first arena map when this one isn't an arena): Debug > Tools > Arena Wave Editor's Play, from the console.
void play_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_arena_play <preset | default> [wave] [map]\n");
        return;
    }
    if (!ZA_STRCMP(Cmd_Argv(1), "default"))
    {
        playOff();
        Con_Printf("arena preset: back to what's assigned\n");
        return;
    }
    Preset     p;
    za::String why;
    const bool ok = load(Cmd_Argv(1), p, why);
    Con_Printf("%s", why.cStr());
    if (!ok)
    {
        return;
    }
    const char* map = Cmd_Argc() > 3 ? Cmd_Argv(3)
                      : (sv.active && (vr_arena.value != 0.f || mapListed(sv.name) || isArenaMap(sv.name)))
                          ? sv.name
                          : defaultArenaMap();
    play(map, Cmd_Argv(1), p, Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0);
}

// vr_arena_preset_list: the saved presets and what's assigned where.
void list_f()
{
    listPresets();
    Con_Printf("arena preset: running %s\n", run.running ? run.name.cStr() : "Default");
}

} // namespace
void registerCommands()
{
    Cmd_AddCommand("vr_arena_play", play_f);
    Cmd_AddCommand("vr_arena_preset_list", list_f);
    registerPresetCommands();
}

// ---- QC's ----------------------------------------------------------------------------------------------------------

void pfLoad()
{
    const int skill     = za::clamp(static_cast<int>(G_FLOAT(OFS_PARM0)), 0, skillCount - 1);
    run.running         = selectForMap(sv.name, skill, run.preset, run.name);
    G_FLOAT(OFS_RETURN) = run.running ? static_cast<float>(run.preset.waves.size()) : 0.f;
}

void pfIsArenaMap()
{
    G_FLOAT(OFS_RETURN) = isArenaMap(G_STRING(OFS_PARM0)) ? 1.f : 0.f;
}

void pfField()
{
    const int wave    = static_cast<int>(G_FLOAT(OFS_PARM0));
    const int entry   = static_cast<int>(G_FLOAT(OFS_PARM1));
    const int field   = static_cast<int>(G_FLOAT(OFS_PARM2));
    G_INT(OFS_RETURN) = PR_SetEngineString(fieldText(fieldOf(wave, entry, field)));
}

void pfReport()
{
    const char* s = G_STRING(OFS_PARM0);
    Con_Printf("%s", s);
    appendReport(s);
}

} // namespace qvr::arenawaves
