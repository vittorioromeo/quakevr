// vr_runsetup.cpp -- the run setup's registry, its run-scoped values, the saved games' `// qvr_run` line and the
// console (vr_runsetup.hpp; docs/vr-port/MUTATORS.md). The screen is the menu's: vr_menu_runsetup.inc.

#include "vr_runsetup.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_i.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_run.hpp"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_clientworld.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_engine_server.hpp"
#include "vr_gameplaypresets.hpp"
#include "vr_gorepresets.hpp"
#include "vr_presets.hpp"
#include "vr_progs.hpp"
#include "vr_scenario.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"

#include <cstdio>
#include <cstdlib>

namespace qvr::runsetup
{

namespace
{

constexpr int startGunNothing = 3; // (the Starting gun's "Nothing")

[[nodiscard]] int cvarInt(const cvar_t& c)
{
    return static_cast<int>(c.value + (c.value < 0.f ? -0.5f : 0.5f));
}

// ----------------------------------------------------------------------------
// What the choices do beyond their cvar
// ----------------------------------------------------------------------------

void applySkill(int value, Phase phase)
{
    if (phase == Phase::Start)
    {
        Cvar_SetValueQuick(&skill, static_cast<float>(value));
    }
}

// Bloody Nightmare is out of the menus (his call, 2026-11-15: runsetup3): only the game's own way in (Dawn of the
// Machine's hub relay, Chthon on skill 3: QC vr_mg3_*). An old config's Bloody Nightmare pick, Run Setup's old toggle
// (vr_runpick_bn 1) or Difficulty's old fifth choice (vr_maps_skill 4), becomes Nightmare.
void oldBloodyPick(cvar_t* var)
{
    if (var->value != 0.f)
    {
        Cvar_SetQuick(var, "0");
        Cvar_SetValueQuick(&vr_maps_skill, 3.f);
    }
}
void oldBloodySkill(cvar_t* var)
{
    if (var->value > 3.f)
    {
        Cvar_SetQuick(var, "3");
    }
}

// Style: the Gameplay preset (0 My Settings; else its level + 1). Not applied when the settings match it already.
void applyStyle(int value, Phase)
{
    presetcore::Kind& k = gameplaypresets::kind();
    if (value <= 0)
    {
        if (k.hasMine())
        {
            (void)k.restoreMine();
        }
    }
    else if (k.matchingLevel() != value - 1)
    {
        k.apply(value - 1);
    }
    gameplaypresets::syncClassic();
}

void applyGore(int value, Phase)
{
    if (value <= 0)
    {
        if (gorepresets::kind().hasMine())
        {
            (void)gorepresets::restoreMine();
        }
    }
    else if (gorepresets::matching() != value)
    {
        gorepresets::apply(value);
    }
}

// Armed Humanoids, Smarter AI: rows of the Gameplay preset set over the Style (My Settings kept first).
void setGameplayRows(cvar_t* const* vars, int n, int value)
{
    if (value <= 0)
    {
        return; // (as the Style left them)
    }
    gameplaypresets::kind().keepMine();
    for (int i = 0; i < n; i++)
    {
        Cvar_SetQuick(vars[i], value == 2 ? "1" : "0");
    }
}

void applyArmed(int value, Phase)
{
    cvar_t* const vars[] = {&vr_agrunt_repl, &vr_agknight, &vr_agdknight};
    setGameplayRows(vars, 3, value);
}

void applySmartAi(int value, Phase)
{
    cvar_t* const vars[] = {&vr_ai_enhanced};
    setGameplayRows(vars, 1, value);
}

// Melee Only holds the Starting gun at nothing.
int startGunForced()
{
    return vr_runpick_meleeonly.value != 0.f ? startGunNothing : -1;
}

// Armed Humanoids on as the screen's picks stand: On, or As Style with a Style that has them (Unleashed: the settings'
// defaults; My Settings: yours as they are now; Classic and Light: off).
bool armedPicked()
{
    const int armed = cvarInt(vr_runpick_armed);
    if (armed != 0)
    {
        return armed == 2;
    }
    const int style = cvarInt(vr_runpick_style);
    if (style == 0)
    {
        return vr_agrunt_repl.value != 0.f || vr_agknight.value != 0.f || vr_agdknight.value != 0.f;
    }
    return style == 3;
}

// Ranged Knights, Wild Weaponry, Armored Foes: held Off while Armed Humanoids is off (they change armed humanoids only).
int armedOnlyForced()
{
    return armedPicked() ? -1 : 0;
}

// ----------------------------------------------------------------------------
// The registry: one line a choice, in the screen's order (the presets before the rows they set over).
// ----------------------------------------------------------------------------

// Adding a mutator (docs/vr-port/MUTATORS.md, "Adding a mutator"): its two cvars in vr_cvars.inc and one line here; a
// mutator the QC reads needs nothing else on the engine's side (the screen, the save line, the summary, `vr_run` and
// the hub's end of a run all go through this table). The Starting melee weapon's row as the screen shows it: Axe,
// Dagger, Spear, Nothing, with Nothing last as the Starting gun's is (flatpunch, his words 2026-11-28). Only the
// screen's order: the values stay (Nothing 2, Spear 3), so saved picks and saves keep theirs.
constexpr int startMeleeOrder[] = {0, 1, 3, 2};

// clang-format off
const Mutator registry[] = {
    {.id = "skill", .label = "Difficulty", .section = Section::Difficulty,
        .options = {"Easy", "Normal", "Hard", "Nightmare"},
        .tags = {"Easy", "Normal", "Hard", "Nightmare"},
        .def = 1, .oldSave = -1,
        .help = "Quake's skill: Easy, Normal, Hard, Nightmare.",
        .pick = &vr_maps_skill, .active = &skill, .apply = applySkill},
    // A saved game's Bloody Nightmare (an older save's `bn=1`): its summary says so (summary()). No row and no pick:
    // never started from the menus (the game's own way in: Dawn of the Machine's hub relay, Chthon on skill 3).
    {.id = "bn", .label = "Bloody Nightmare", .section = Section::Difficulty,
        .options = {"Off", "On"}, .tags = {"", "Bloody Nightmare"}, // (in the difficulty's place: summary())
        .help = "Dawn of the Machine's hidden difficulty: Nightmare, harder monsters, each level begun with the axe and shotgun only.",
        .pick = &vr_runpick_bn, .active = &vr_run_bn, .ownRow = false},
    {.id = "style", .label = "Style", .section = Section::Presets,
        .options = {"My Settings", "Classic", "Light", "Unleashed"}, .tags = {"My Settings", "Classic", "Light", "Unleashed"},
        .def = 3, .oldSave = -1,
        .help = "The Gameplay preset: Classic (Quake as it was), Light (Quake's rules, VR's comforts), Unleashed (the mod). "
                "My Settings: yours, as kept at the first preset.",
        .pick = &vr_runpick_style, .active = &vr_run_style, .apply = applyStyle},
    {.id = "gore", .label = "Gore", .section = Section::Presets,
        .options = {"My Settings", "Full", "Minimal", "Off"}, .tags = {"", "Gore Full", "Gore Minimal", "Gore Off"},
        .oldSave = -1, .help = "The Gore preset: Full, Minimal, Off; My Settings: yours.",
        .pick = &vr_runpick_gore, .active = &vr_run_gore, .apply = applyGore},
    {.id = "armed", .label = "Armed Humanoids",
        .options = {"As Style", "Off", "On"}, .tags = {"", "No armed humanoids", "Armed humanoids"}, .oldSave = -1,
        .help = "Grunts, enforcers, knights and death knights as armed humanoids holding real weapons. As Style: the Style's.",
        .pick = &vr_runpick_armed, .active = &vr_run_armed, .apply = applyArmed},
    {.id = "smartai", .label = "Smarter AI",
        .options = {"As Style", "Off", "On"}, .tags = {"", "Quake's AI", "Smarter AI"}, .oldSave = -1,
        .help = "The stealth AI: monsters see and hear as people do, search, follow your trail. As Style: the Style's.",
        .pick = &vr_runpick_smartai, .active = &vr_run_smartai, .apply = applySmartAi},
    {.id = "startgun", .label = "Starting gun", // (its summary part with the melee weapon's: summary())
        .options = {"Shotgun", "Nail Pistol", "Heavy Revolver", "Nothing"},
        .help = "The gun a new game starts with, in its hip holster: the shotgun, the nail pistol, the heavy revolver, or none.",
        .pick = &vr_runpick_startgun, .active = &vr_run_startgun, .forced = startGunForced, .heldBy = "Melee Only (no guns)"},
    {.id = "startmelee", .label = "Starting melee weapon",
        .options = {"Axe", "Dagger", "Nothing", "Spear"}, .order = startMeleeOrder,
        .help = "The melee weapon a new game starts with: the axe, the dagger, the spear, or none (bare fists: punch and grab).",
        .pick = &vr_runpick_startmelee, .active = &vr_run_startmelee},
    {.id = "meleeonly", .label = "Melee Only (no guns)", .options = {"Off", "On"}, .tags = {"", "Melee only"},
        .help = "Guns are not picked up and do not fire; no starting gun (the melee weapon as chosen). Blades, axes, the chainsaw, fists.",
        .pick = &vr_runpick_meleeonly, .active = &vr_run_meleeonly},
    {.id = "glasscannon", .label = "Glass Cannon (2x DMG)", .options = {"Off", "On"}, .tags = {"", "Glass cannon"},
        .help = "You and the monsters take double damage.", .pick = &vr_runpick_glasscannon, .active = &vr_run_glasscannon},
    {.id = "pickups", .label = "Randomized Pickups",
        .options = {"Off", "Balanced", "Anything Goes"}, .tags = {"", "Random pickups", "Wild pickups"},
        .help = "The level's pickups swapped as it loads. Balanced: ammo for ammo of a gun you hold or one nearby, health for health, "
                "armour and weapons for ones close in value. Anything Goes: anything. Keys, runes and triggered items stay.",
        .pick = &vr_runpick_pickups, .active = &vr_run_pickups},
    {.id = "ironman", .label = "Ironman (no saves)", .options = {"Off", "On"}, .tags = {"", "Ironman"},
        .help = "No saving: save, quicksave and autosave are off. A death sends you back to the start of the level, with what you "
                "entered it with.",
        .pick = &vr_runpick_ironman, .active = &vr_run_ironman},
    {.id = "enemycount", .label = "Enemy Count", .options = {"1x", "2x", "3x"}, .tags = {"", "2x enemies", "3x enemies"},
        .help = "Each monster of a map comes with one or two more of its kind beside it. The map's own still open its doors.",
        .pick = &vr_runpick_enemycount, .active = &vr_run_enemycount},
    {.id = "enemyrandom", .label = "Randomized Enemies",
        .options = {"Off", "Balanced", "Anything Goes"}, .tags = {"", "Random enemies", "Any enemies"},
        .help = "Monsters swapped as a map loads. Balanced: one as tough that moves as it does and fits its spot (Arcane "
                "Dimensions' too when mounted). Anything Goes: any that fits.",
        .pick = &vr_runpick_enemyrandom, .active = &vr_run_enemyrandom},
    {.id = "rangedknights", .label = "Knights Use Guns", .options = {"Off", "On"}, .tags = {"", "Ranged knights"},
        .help = "Knights and death knights may hold guns and take them up: mostly their swords (two now and then), crossbows "
                "with Arcane Dimensions, rarely a chainsaw, more rarely another gun. Needs Armed Humanoids.",
        .pick = &vr_runpick_rangedknights, .active = &vr_run_rangedknights, .forced = armedOnlyForced,
        .heldBy = "Armed Humanoids off"},
    {.id = "wildweapons", .label = "Randomized Enemy Guns", .options = {"Off", "On"}, .tags = {"", "Wild weaponry"},
        .help = "Armed humanoids may hold any weapon from the first map on, whether you have found it or not (the first grunt "
                "may hold a rocket launcher). Needs Armed Humanoids.",
        .pick = &vr_runpick_wildweapons, .active = &vr_run_wildweapons, .forced = armedOnlyForced,
        .heldBy = "Armed Humanoids off"},
    {.id = "armoredfoes", .label = "Foes Wear More Armour", .options = {"Off", "On"}, .tags = {"", "Armored foes"},
        .help = "Armed humanoids spawn in armour far more often (the difficulty's armour types and pieces). Needs Armed "
                "Humanoids.",
        .pick = &vr_runpick_armoredfoes, .active = &vr_run_armoredfoes, .forced = armedOnlyForced,
        .heldBy = "Armed Humanoids off"},
    // (not held by Armed Humanoids: Arena Mode shows it and always has them; without them it has nothing to change)
    {.id = "allelites", .label = "Every Foe an Elite", .options = {"Off", "On"}, .tags = {"", "All elites"},
        .help = "Every armed humanoid spawns an elite: much quicker to fire, react and close in, more accurate, tougher, "
                "glowing gold. In the campaigns and in Arena Mode. Needs Armed Humanoids.",
        .pick = &vr_runpick_allelites, .active = &vr_run_allelites},
    // (runpreset2, his words 2026-12-11; not held by Armed Humanoids: without them a promoted grunt is Quake's own
    // enforcer or knight, nothing to keep)
    {.id = "promote", .label = "Promote Humanoids", .options = {"Off", "Rare", "Common", "Extreme"},
        .tags = {"", "Rare promotions", "Common promotions", "Extreme promotions"},
        .help = "A map's grunt may become an enforcer, a knight or a death knight, an enforcer a knight or a death knight, "
                "a knight a death knight: a roll a step, likelier on harder difficulties. Armed humanoids keep the gun "
                "they spawned with.",
        .pick = &vr_runpick_promote, .active = &vr_run_promote},
};
// clang-format on

constexpr int registryCount = static_cast<int>(sizeof(registry) / sizeof(registry[0]));

// The loading save's line (readSaveLines -> onLoadGame), the line written (saveLine), the summary's text.
struct RunsetupState
{
    int  pending[registryCount]{};
    bool pendingHave[registryCount]{};
    int  pendingSeed{0};         // the run's seed (vr_run_seed: `seed=`)
    bool pendingHaveSeed{false}; // ... the line has one (a save from before it was: a new one drawn)
    bool haveLine{false};
    bool reading{false}; // readSaveLines ran for the save being loaded
    char line[1024]{};   // (about 12 characters a choice: room for many more; saveLine checks it fits)
    char summary[256]{};
    bool runSet{false};                 // the run's values set since the last map began (start, endRun, vr_run, a load)
    bool started{false};                // ... by a Start whose map comes at once (startWith): see keepStartValues
    bool startMap{false};               // ... and the `map` it began is this one (newGame): the next spawn's
    int  presetSets{0};                 // the presets' settings the last spawn found changed since its Start, set again
    za::Vector<za::String> startValues; // the presets' settings as the Start left them (keepStartValues)
    int                    spawns{0};   // maps begun (beforeMapLoad), a new game's or a save's
    int spawnedWith[registryCount]{};   // the run's values the last one spawned with (vr_runlaunch_test)
};
RunsetupState runsetupState;

// The tutorial's game (newGame): the skill to put back when it is left.
struct Tutorial
{
    bool on{false};
    int  skill{0};
};
Tutorial tutorial; // seat-shared: the one game's run setup, as `state`

// A new run seed (1..0xFFFF, exact in QC's floats): sv_random_seed's when a test fixes it, else the clock's (not
// rand()'s: the C library's sequence starts the same each launch).
[[nodiscard]] int newSeed()
{
    const int fixed = static_cast<int>(Cvar_VariableValue("sv_random_seed"));
    return fixed != 0 ? (fixed & 0xFFFF) + 1 : static_cast<int>(srvrandom::freshSeed(0xFFFFu));
}

[[nodiscard]] int clampValue(const Mutator& m, int value)
{
    const int n = m.optionCount();
    return value < 0 ? 0 : value >= n ? n - 1 : value;
}

// The QC check `name` (the server's VM) run with up to three float parameters: true when it answers non-zero (false
// when the progs have no such function).
[[nodiscard]] bool qcCheck(const char* name, float a = 0.f, float b = 0.f, float c = 0.f)
{
    const progs::ServerVm vm;
    dfunction_t*          fn = VR_ED_FindFunction(name);
    return fn && progs::qcFloat(static_cast<func_t>(fn - qcvm->functions), a, b, c) != 0.f;
}

void setActive(int i, int value)
{
    const Mutator& m = registry[i];
    Cvar_SetValueQuick(m.active, static_cast<float>(clampValue(m, value)));
}

void applyActive(int i, Phase phase)
{
    if (registry[i].apply)
    {
        registry[i].apply(activeValue(i), phase);
    }
}

void appendPart(const char* part)
{
    if (runsetupState.summary[0])
    {
        q_strlcat(runsetupState.summary, " / ", sizeof(runsetupState.summary));
    }
    q_strlcat(runsetupState.summary, part, sizeof(runsetupState.summary));
}

// vr_run: the run's choices; vr_run <id> <value>: one set (and applied, as a run's start would); vr_run start: the
// picks made the run's (the screen's Start without a map).
void runCmd()
{
    if (Cmd_Argc() >= 2 && !ZA_STRCMP(Cmd_Argv(1), "start"))
    {
        start(false);
        Con_Printf("vr_run: started: %s\n", summary(false));
        return;
    }
    if (Cmd_Argc() >= 3)
    {
        const int i = find(Cmd_Argv(1));
        if (i < 0)
        {
            Con_Printf("vr_run: no choice \"%s\"\n", Cmd_Argv(1));
            return;
        }
        setActive(i, atoi(Cmd_Argv(2)));
        applyActive(i, Phase::Start);
        runsetupState.runSet = true; // (the next `map` keeps it: newGame)
    }
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        const int      a = activeValue(i);
        const int      f = forcedValue(i);
        Con_Printf("  %-12s %d %-14s (screen: %s%s)\n", m.id, a, m.options[a], m.options[pickValue(i)], f >= 0 ? ", held" : "");
    }
    Con_Printf("vr_run: %s\n", summary(false));
}

// vr_runsetup_test: the registry (its cvars named after its ids, defaults as the screen's), a run's start (the picks,
// a held row), the save line written and read back (a run's choices, the presets' values), an old save's defaults and
// the hub's end of a run. Presets' My Settings in the test files; every setting it changed set back.
// vr_run_check <startgun> <startmelee> <glasscannon> <meleeonly> <gore>: the running game is that run (its vr_run_* cvars, the
// Gore preset its value sets, QC VR_Run_TestCheck: the player's loadout, a hit's damage, guns refused); vr_run_check
// verdict: "runmutators: N passed, M failed" (the mutators' end-to-end test: a run's start, changelevel, save and load).
testkit::Tally checkTally;

void checkCmd()
{
    constexpr const char* name = "runmutators";
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "verdict"))
    {
        checkTally.verdict(name);
        checkTally = testkit::Tally{};
        return;
    }
    if (Cmd_Argc() < 6)
    {
        Con_Printf("vr_run_check <startgun> <startmelee> <glasscannon> <meleeonly> <gore> | verdict\n");
        return;
    }
    const int   sg    = atoi(Cmd_Argv(1));
    const int   sm    = atoi(Cmd_Argv(2));
    const int   g     = atoi(Cmd_Argv(3));
    const int   m     = atoi(Cmd_Argv(4));
    const int   gore  = atoi(Cmd_Argv(5));
    const int   w     = sg * 10 + sm; // (the QC's one number: gun, melee)
    const char* what  = va("%s: run %d %d %d %d %d", sv.name, sg, sm, g, m, gore);
    const bool  cvars = activeValue(find("startgun")) == sg && activeValue(find("startmelee")) == sm &&
                        activeValue(find("glasscannon")) == g && activeValue(find("meleeonly")) == m &&
                        activeValue(find("gore")) == gore;
    checkTally.check(cvars, name, va("%s: the run's cvars (%s)", what, summary(false)));
    checkTally.check(gore == 0 || gorepresets::matching() == gore, name, va("%s: the Gore preset's values", what));
    const bool qc = sv.active &&
                    qcCheck("VR_Run_TestCheck", static_cast<float>(w), static_cast<float>(g), static_cast<float>(m));
    checkTally.check(qc, name, va("%s: the game (loadout, damage, guns)", what));
    if (cvars && qc)
    {
        Con_Printf("runmutators: PASS %s\n", what);
    }
}

// QC function `name` (the server's VM, current) run with self `ent`, other `oth` (the world when null) and one float
// parameter: its float return (0 when the progs have no such function). The caller's self and other are kept.
float qcOnEdict(const char* name, edict_t* ent, edict_t* oth, float a)
{
    dfunction_t* fn = VR_ED_FindFunction(name);
    if (!fn)
    {
        return 0.f;
    }
    const int oldSelf       = pr_global_struct->self;
    const int oldOther      = pr_global_struct->other;
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(ent);
    pr_global_struct->other = oth ? EDICT_TO_PROG(oth) : 0; // (0: the world)
    G_FLOAT(OFS_PARM0)      = a;
    PR_ExecuteProgram(static_cast<func_t>(fn - qcvm->functions));
    const float r           = G_FLOAT(OFS_RETURN);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    return r;
}

// vr_run_enemies_check <enemycount> <enemyrandom>: the running map as that run spawned it (the run's cvars; QC
// VR_Run_EnemiesCheck: copies beside their originals and of their kind, swaps of the kinds the choice allows, the
// map's death-counting triggers still able to complete, the kill count); vr_run_enemies_check verdict: "runenemies: N
// passed, M failed" (the enemy mutators' test: a run's start, changelevel, save and load, a new run).
// A map's trigger chains (QC VR_Run_EnemiesChains) as its first check with both off found them: later checks of the
// same map with the mutators on must find the same.
struct EnemiesCheck
{
    testkit::Tally tally;
    struct Base
    {
        char  map[64];
        float chains;
    };
    Base bases[16]{};
    int  baseCount{0};
};
EnemiesCheck enemiesCheck;

void enemiesChains(int c, int r, const char* what)
{
    float chains = 0.f;
    {
        const progs::ServerVm vm;
        dfunction_t*          fn = VR_ED_FindFunction("VR_Run_EnemiesChains");
        if (!fn)
        {
            return;
        }
        chains = progs::qcFloat(static_cast<func_t>(fn - qcvm->functions)); // (a count, not a check: qcCheck's no use)
    }
    EnemiesCheck& s = enemiesCheck;
    for (int i = 0; i < s.baseCount; i++)
    {
        if (!ZA_STRCMP(s.bases[i].map, sv.name))
        {
            s.tally.check(chains == s.bases[i].chains,
                          "runenemies",
                          va("%s: the map's trigger chains as without the mutators (%.0f, %.0f)",
                             what,
                             chains,
                             s.bases[i].chains));
            return;
        }
    }
    if (c == 0 && r == 0 && s.baseCount < 16)
    {
        q_strlcpy(s.bases[s.baseCount].map, sv.name, sizeof(s.bases[0].map));
        s.bases[s.baseCount++].chains = chains;
    }
}

void enemiesCheckCmd()
{
    constexpr const char* name         = "runenemies";
    testkit::Tally&       enemiesTally = enemiesCheck.tally;
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "verdict"))
    {
        enemiesTally.verdict(name);
        enemiesCheck = EnemiesCheck{};
        return;
    }
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_run_enemies_check <enemycount> <enemyrandom> | verdict\n");
        return;
    }
    const int c = atoi(Cmd_Argv(1));
    const int r = atoi(Cmd_Argv(2));
    char      what[96];
    q_snprintf(what, sizeof(what), "%s: enemies %d %d", sv.name, c, r); // (not va's: the QC check's prints reuse those)
    const bool cvars = activeValue(find("enemycount")) == c && activeValue(find("enemyrandom")) == r;
    enemiesTally.check(cvars, name, va("%s: the run's cvars (%s)", what, summary(false)));
    const bool qc = sv.active && qcCheck("VR_Run_EnemiesCheck", static_cast<float>(c), static_cast<float>(r));
    enemiesTally.check(qc, name, va("%s: the map's monsters", what));
    enemiesTally.check(sv.active && qcCheck("VR_MonsterKinds_AllClassified"),
                       name,
                       va("%s: every monster spawn function a kind or never swapped (vr_monster_kinds.qc)", what));
    if (sv.active)
    {
        enemiesChains(c, r, what);
    }
    if (cvars && qc)
    {
        Con_Printf("runenemies: PASS %s\n", what);
    }
}

// vr_run_armed_check <rangedknights> <wildweapons> <armoredfoes>: the running game as that run arms its humanoids (the
// run's cvars; QC VR_Run_ArmedCheck: the rolls' shares over many spawns as the choices say, the map's own knights and
// armed humanoids as rolled); vr_run_armed_check verdict: "runarmed: N passed, M failed".
testkit::Tally armedTally;

// vr_run_elites_check <allelites>: the running map's armed humanoids as that run spawns them (QC VR_Run_ElitesCheck:
// every one an elite with All Elites, none without (vr_elite_spawn 0); the hook's rules for the arena's and the tools'
// spawns); vr_run_elites_check verdict: "runelites: N passed, M failed".
testkit::Tally elitesTally; // seat-shared: a test's tally

void elitesCheckCmd()
{
    constexpr const char* name = "runelites";
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "verdict"))
    {
        elitesTally.verdict(name);
        elitesTally = testkit::Tally{};
        return;
    }
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_run_elites_check <allelites> | verdict\n");
        return;
    }
    const int ae = atoi(Cmd_Argv(1));
    char      what[96];
    q_snprintf(what, sizeof(what), "%s: all elites %d", sv.name, ae);
    elitesTally.check(activeValue(find("allelites")) == ae, name, va("%s: the run's cvar (%s)", what, summary(false)));
    elitesTally.check(sv.active && qcCheck("VR_Run_ElitesCheck", static_cast<float>(ae)),
                      name,
                      va("%s: the map's armed humanoids, the hook's rules", what));
}

// vr_run_promote_check <promote>: the running map as that run promoted its humanoids (QC VR_Run_PromoteCheck: none
// with it off; some with it on, each its map kind's step up the ladder, an armed one holding the gun its old kind rolls
// at its place, the others as spawned); the same map with the same choice and seed promotes the same ones (its hash
// against the first check's). vr_run_promote_check verdict: "runpromote: N passed, M failed" (runpreset2).
struct PromoteCheck
{
    testkit::Tally tally;
    struct Base
    {
        char  map[64];
        int   setting; // (with Randomized Enemies' and Enemy Count's values: another swap, other humanoids)
        float hash;
    };
    Base bases[8]{};
    int  baseCount{0};
};
PromoteCheck promoteCheck; // seat-shared: a test's tally

void promoteCheckCmd()
{
    constexpr const char* name = "runpromote";
    PromoteCheck&         s    = promoteCheck;
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "verdict"))
    {
        s.tally.verdict(name);
        s = PromoteCheck{};
        return;
    }
    // (no argument: the run's own choice, the Debug menu's row)
    const int p = Cmd_Argc() >= 2 ? atoi(Cmd_Argv(1)) : activeValue(find("promote"));
    char      what[96];
    q_snprintf(what, sizeof(what), "%s: promote %d", sv.name, p);
    s.tally.check(activeValue(find("promote")) == p, name, va("%s: the run's cvar (%s)", what, summary(false)));
    const int key  = p + 10 * activeValue(find("enemyrandom")) + 100 * activeValue(find("enemycount"));
    float     hash = -1.f;
    if (sv.active)
    {
        const progs::ServerVm vm;
        if (dfunction_t* fn = VR_ED_FindFunction("VR_Run_PromoteCheck"))
        {
            hash = progs::qcFloat(static_cast<func_t>(fn - qcvm->functions), static_cast<float>(p));
        }
    }
    s.tally.check(hash >= 0.f, name, va("%s: the map's humanoids as promoted (hash %.0f)", what, hash));
    for (int i = 0; i < s.baseCount && hash >= 0.f; i++)
    {
        if (!ZA_STRCMP(s.bases[i].map, sv.name) && s.bases[i].setting == key)
        {
            s.tally.check(hash == s.bases[i].hash,
                          name,
                          va("%s: the same promotions as its first check (%.0f, %.0f)", what, hash, s.bases[i].hash));
            return;
        }
    }
    if (hash >= 0.f && s.baseCount < 8)
    {
        q_strlcpy(s.bases[s.baseCount].map, sv.name, sizeof(s.bases[0].map));
        s.bases[s.baseCount].setting = key;
        s.bases[s.baseCount++].hash  = hash;
    }
}

void armedCheckCmd()
{
    constexpr const char* name = "runarmed";
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "verdict"))
    {
        armedTally.verdict(name);
        armedTally = testkit::Tally{};
        return;
    }
    if (Cmd_Argc() < 4)
    {
        Con_Printf("vr_run_armed_check <rangedknights> <wildweapons> <armoredfoes> | verdict\n");
        return;
    }
    const int rk = atoi(Cmd_Argv(1));
    const int ww = atoi(Cmd_Argv(2));
    const int af = atoi(Cmd_Argv(3));
    char      what[96];
    q_snprintf(what, sizeof(what), "%s: armed %d %d %d", sv.name, rk, ww, af); // (not va's: the QC check's prints reuse those)
    const bool cvars = activeValue(find("rangedknights")) == rk && activeValue(find("wildweapons")) == ww &&
                       activeValue(find("armoredfoes")) == af;
    armedTally.check(cvars, name, va("%s: the run's cvars (%s)", what, summary(false)));
    bool qc = sv.active;
    for (int part = 1; part <= 4 && sv.active; part++) // (one call a part: thousands of rolls in one are a runaway loop)
    {
        qc = qcCheck(va("VR_Run_ArmedCheck%d", part), static_cast<float>(rk), static_cast<float>(ww), static_cast<float>(af)) &&
             qc;
    }
    armedTally.check(qc, name, va("%s: the rolls and the map's armed humanoids", what));
    if (cvars && qc)
    {
        Con_Printf("runarmed: PASS %s\n", what);
    }
}

void testCmd()
{
    testkit::Tally        t;
    constexpr const char* name = "runsetup";
    gameplaypresets::kind().useTestFile(true);
    gorepresets::kind().useTestFile(true);
    gameplaypresets::kind().keepMine(); // (the test files: the settings as they are now, set back at the end)
    gorepresets::kind().keepMine();
    float picks[registryCount];
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        picks[i]         = m.pick->value;
        if (m.active != &skill)
        {
            t.check(!ZA_STRCMP(m.active->name, va("vr_run_%s", m.id)) && !ZA_STRCMP(m.pick->name, va("vr_runpick_%s", m.id)),
                    name,
                    va("%s: its cvars named after it", m.id));
            t.check(atoi(m.pick->default_string) == m.def, name, va("%s: the pick's default is the registry's", m.id));
        }
        t.check(m.def >= 0 && m.def < m.optionCount() && m.help && m.help[0], name, va("%s: a default, a help", m.id));
        if (m.order)
        {
            int seen = 0; // (each value once: a bit for each)
            for (int o = 0; o < m.optionCount(); o++)
            {
                seen |= m.order[o] >= 0 && m.order[o] < m.optionCount() ? 1 << m.order[o] : 0;
            }
            t.check(seen == (1 << m.optionCount()) - 1, name, va("%s: its screen order shows every value once", m.id));
        }
    }
    // (flatpunch, his words 2026-11-28: the melee weapon's Nothing after the Spear, as the gun's is last; the values kept.)
    {
        const Mutator& sm = registry[find("startmelee")];
        t.check(sm.order && !ZA_STRCMP(sm.options[sm.order[2]], "Spear") && !ZA_STRCMP(sm.options[sm.order[3]], "Nothing") &&
                    !ZA_STRCMP(sm.options[2], "Nothing") && !ZA_STRCMP(sm.options[3], "Spear"),
                name,
                "Starting melee weapon shown Axe, Dagger, Spear, Nothing; saved values kept (Nothing 2, Spear 3)");
    }

    // A run: Classic, Minimal gore, armed on over it, the revolver, glass cannon.
    Cvar_Set("vr_runpick_style", "1");
    Cvar_Set("vr_runpick_gore", "2");
    Cvar_Set("vr_runpick_armed", "2");
    Cvar_Set("vr_runpick_smartai", "0");
    Cvar_Set("vr_runpick_startgun", "2");
    Cvar_Set("vr_runpick_startmelee", "1");
    Cvar_Set("vr_runpick_meleeonly", "0");
    Cvar_Set("vr_runpick_glasscannon", "1");
    Cvar_Set("vr_runpick_pickups", "2");
    Cvar_Set("vr_runpick_ironman", "1");
    Cvar_Set("vr_runpick_rangedknights", "1");
    Cvar_Set("vr_runpick_wildweapons", "1");
    Cvar_Set("vr_runpick_armoredfoes", "1");
    start(false);
    t.check(vr_run_rangedknights.value == 1.f && vr_run_wildweapons.value == 1.f && vr_run_armoredfoes.value == 1.f,
            name,
            "start: Ranged Knights, Wild Weaponry, Armored Foes (Armed Humanoids on)");
    t.check(vr_run_pickups.value == 2.f && vr_run_ironman.value == 1.f && ironman() && vr_run_seed.value >= 1.f,
            name,
            "start: Randomized Pickups (anything goes), Ironman, the run's seed");
    t.check(gameplaypresets::kind().matchingLevel() == -1 && vr_agrunt_repl.value == 1.f &&
                vr_ai_enhanced.value == 0.f && vr_nav.value == 0.f,
            name,
            "start: Classic with armed humanoids on over it");
    t.check(gorepresets::matching() == gorepresets::choiceMinimal, name, "start: Gore Minimal");
    t.check(vr_run_startgun.value == 2.f && vr_run_startmelee.value == 1.f && vr_run_glasscannon.value == 1.f &&
                vr_run_meleeonly.value == 0.f,
            name,
            "start: the mutators' cvars from the picks");
    char saved[1024];
    q_strlcpy(saved, saveLine(), sizeof(saved));
    {
        // Room for the line with every choice at its longest value and a 5-digit seed (a cut line would lose the last
        // choices and the seed): the registry's ids, at most 2 digits a value.
        za::SizeT longest = ZA_STRLEN("// qvr_run seed=65535\n");
        for (int i = 0; i < registryCount; i++)
        {
            longest += ZA_STRLEN(registry[i].id) + 4; // " id=vv"
        }
        t.check(longest < sizeof(runsetupState.line) && ZA_STRSTR(saved, " seed=") && saved[ZA_STRLEN(saved) - 1] == '\n',
                name,
                va("the save line fits (%d of %d characters at the longest)",
                   static_cast<int>(longest),
                   static_cast<int>(sizeof(runsetupState.line))));
    }
    t.check(ZA_STRSTR(saved, "style=1") && ZA_STRSTR(saved, "gore=2") && ZA_STRSTR(saved, "startgun=2") &&
                ZA_STRSTR(saved, "startmelee=1") && ZA_STRSTR(saved, "glasscannon=1") &&
                ZA_STRSTR(saved, "pickups=2") && ZA_STRSTR(saved, "ironman=1") && ZA_STRSTR(saved, "rangedknights=1") &&
                ZA_STRSTR(saved, "wildweapons=1") && ZA_STRSTR(saved, "armoredfoes=1"),
            name,
            "the save line holds the run");

    // Armed Humanoids off holds the three armed-only rows Off (Off, or As Style with Classic or Light); on frees them.
    {
        const int  ids[] = {find("rangedknights"), find("wildweapons"), find("armoredfoes")};
        const auto held  = [&](bool want)
        {
            bool ok = true;
            for (const int i : ids)
            {
                ok = ok && (want ? forcedValue(i) == 0 && pickValue(i) == 0 : forcedValue(i) == -1 && pickValue(i) == 1);
            }
            return ok;
        };
        t.check(held(false), name, "armed-only rows free while Armed Humanoids is On");
        Cvar_Set("vr_runpick_armed", "1");
        t.check(held(true), name, "Armed Humanoids Off: Ranged Knights, Wild Weaponry, Armored Foes held Off");
        Cvar_Set("vr_runpick_armed", "0");
        t.check(held(true), name, "As Style with Classic: held Off");
        Cvar_Set("vr_runpick_style", "3");
        t.check(held(false), name, "As Style with Unleashed: free");
        Cvar_Set("vr_runpick_style", "2");
        t.check(held(true), name, "As Style with Light: held Off");
        Cvar_Set("vr_runpick_armed", "1");
        start(false);
        t.check(vr_run_rangedknights.value == 0.f && vr_run_wildweapons.value == 0.f && vr_run_armoredfoes.value == 0.f,
                name,
                "a run with Armed Humanoids Off starts them Off (the picks kept)");
        t.check(vr_runpick_rangedknights.value == 1.f, name, "the held pick itself is kept for next time");
        Cvar_Set("vr_runpick_style", "1");
        Cvar_Set("vr_runpick_armed", "2");
    }
    Con_Printf("runsetup: %s", saved);

    // Melee Only holds the Starting gun at nothing (the melee weapon is still the pick).
    Cvar_Set("vr_runpick_meleeonly", "1");
    t.check(forcedValue(find("startgun")) == startGunNothing && pickValue(find("startgun")) == startGunNothing &&
                forcedValue(find("startmelee")) == -1 && pickValue(find("startmelee")) == 1,
            name,
            "Melee Only holds the Starting gun at nothing, the melee weapon free");
    const int key = pageKey();
    Cvar_Set("vr_runpick_meleeonly", "0");
    t.check(pageKey() != key && forcedValue(find("startgun")) == -1, name, "let go: the screen's key changes");

    // Another run: Unleashed, gore as mine, no mutators.
    Cvar_Set("vr_runpick_style", "3");
    Cvar_Set("vr_runpick_gore", "1");
    Cvar_Set("vr_runpick_armed", "0");
    Cvar_Set("vr_runpick_startgun", "0");
    Cvar_Set("vr_runpick_startmelee", "0");
    Cvar_Set("vr_runpick_glasscannon", "0");
    Cvar_Set("vr_runpick_pickups", "0");
    Cvar_Set("vr_runpick_ironman", "0");
    Cvar_Set("vr_runpick_rangedknights", "0");
    Cvar_Set("vr_runpick_wildweapons", "0");
    Cvar_Set("vr_runpick_armoredfoes", "0");
    start(false);
    t.check(gameplaypresets::kind().matchingLevel() == gameplaypresets::levelUnleashed &&
                vr_run_glasscannon.value == 0.f && vr_run_pickups.value == 0.f && !ironman() &&
                vr_run_rangedknights.value == 0.f && vr_run_armoredfoes.value == 0.f,
            name,
            "run B: Unleashed, no glass cannon, pickups as the map's, saving allowed");

    // The first run's save loaded: its choices and the presets' values back.
    char text[1100];
    q_snprintf(text, sizeof(text), "header\n%s// qvr_sound x\n", saved);
    readSaveLines(text);
    onLoadGame();
    t.check(vr_run_style.value == 1.f && vr_run_startgun.value == 2.f && vr_run_startmelee.value == 1.f &&
                vr_run_glasscannon.value == 1.f && vr_run_pickups.value == 2.f && vr_run_ironman.value == 1.f &&
                vr_run_rangedknights.value == 1.f && vr_run_wildweapons.value == 1.f && vr_run_armoredfoes.value == 1.f,
            name,
            "load A: the run's choices back");
    t.check(vr_agrunt_repl.value == 1.f && vr_nav.value == 0.f && gorepresets::matching() == gorepresets::choiceMinimal,
            name,
            "load A: the presets' values back (Classic + armed, Gore Minimal)");

    // An old save (no line): the mutators' defaults, the presets as they are.
    readSaveLines("header\n// qvr_save 3 progs 0 build x\n");
    onLoadGame();
    t.check(vr_run_startgun.value == 0.f && vr_run_startmelee.value == 0.f && vr_run_glasscannon.value == 0.f &&
                vr_run_style.value == 0.f && vr_run_pickups.value == 0.f && vr_run_ironman.value == 0.f &&
                gorepresets::matching() == gorepresets::choiceMinimal,
            name,
            "an old save: mutators at their defaults, presets left as they are");

    // A save from before the gun and the melee weapon were two choices: startweapon 1 (revolver), 2 (axe alone), 3
    // (unarmed) become gun, melee.
    constexpr int oldWant[][2] = {{2, 0}, {3, 0}, {3, 2}};
    for (int v = 1; v <= 3; v++)
    {
        readSaveLines(va("header\n// qvr_run style=0 startweapon=%d\n", v));
        onLoadGame();
        t.check(vr_run_startgun.value == static_cast<float>(oldWant[v - 1][0]) &&
                    vr_run_startmelee.value == static_cast<float>(oldWant[v - 1][1]),
                name,
                va("an old save's startweapon=%d becomes gun %d, melee %d", v, oldWant[v - 1][0], oldWant[v - 1][1]));
    }

    // Bloody Nightmare out of the menus (runsetup3): Difficulty's four choices, no row and no pick of its own; an old
    // config's Bloody Nightmare (vr_maps_skill 4, vr_runpick_bn 1) becomes Nightmare; Nightmare started is only skill 3
    // (vr_mg3_bn_start untouched); a save with bn=1 (the game's own way in) still loads it and says so in its summary.
    {
        const int skillPick = cvarInt(vr_maps_skill);
        const int bn        = find("bn");
        const int sk        = find("skill");
        t.check(registry[sk].optionCount() == 4 && !registry[bn].ownRow && !registry[bn].forced && !registry[bn].apply,
                name,
                "Difficulty: Easy..Nightmare only; the bn row no row, no rule, nothing applied");
        Cvar_Set("vr_maps_skill", "4");
        t.check(cvarInt(vr_maps_skill) == 3, name, "an old config's vr_maps_skill 4 (Bloody Nightmare): Nightmare");
        Cvar_Set("vr_maps_skill", "1");
        Cvar_Set("vr_runpick_bn", "1");
        t.check(cvarInt(vr_maps_skill) == 3 && vr_runpick_bn.value == 0.f,
                name,
                "an old config's vr_runpick_bn 1: Nightmare, the old pick cleared");
        Cvar_Set("vr_mg3_bn_start", "0");
        start(false);
        t.check(pickValue(bn) == 0 && skill.value == 3.f && vr_run_bn.value == 0.f && vr_mg3_bn_start.value == 0.f &&
                    ZA_STRSTR(saveLine(), " bn=0 ") != nullptr,
                name,
                "Nightmare started: skill 3, no Bloody Nightmare (vr_run_bn 0, vr_mg3_bn_start 0, bn=0)");
        readSaveLines("x\n// qvr_run skill=3 bn=1 style=3\n");
        onLoadGame();
        char sum[256];
        q_strlcpy(sum, summary(false), sizeof(sum));
        t.check(vr_run_bn.value == 1.f && !ZA_STRNCMP(sum, "Bloody Nightmare", 16) && !ZA_STRSTR(sum + 16, "Nightmare"),
                name,
                va("a save with bn=1 loaded: vr_run_bn 1, summary \"%s\"", sum));
        t.check(ZA_STRSTR(saveSummary("x\n// qvr_run skill=3 bn=1 style=3\n", 3), "Bloody Nightmare") != nullptr,
                name,
                "a save's (an older one's) skill=3 bn=1: Bloody Nightmare in its summary");
        Cvar_Set("vr_maps_skill", "2");
        start(false);
        t.check(skill.value == 2.f && vr_run_bn.value == 0.f, name, "the next start (Hard): Bloody Nightmare gone");
        Cvar_SetValueQuick(&vr_maps_skill, static_cast<float>(skillPick));
    }

    // Arena Mode (arenacamp): its five rows the picks', the rest fixed; the picks untouched; the next Start the picks'.
    {
        Cvar_Set("vr_runpick_style", "1");
        Cvar_Set("vr_runpick_gore", "2");
        Cvar_Set("vr_runpick_armed", "1");
        Cvar_Set("vr_runpick_smartai", "1");
        Cvar_Set("vr_runpick_rangedknights", "1");
        Cvar_Set("vr_runpick_pickups", "2");
        Cvar_Set("vr_runpick_enemycount", "2");
        Cvar_Set("vr_runpick_meleeonly", "1");
        Cvar_Set("vr_runpick_glasscannon", "1");
        Cvar_Set("vr_runpick_ironman", "1");
        Cvar_Set("vr_maps_skill", "2");
        float before[registryCount];
        for (int i = 0; i < registryCount; i++)
        {
            before[i] = registry[i].pick->value;
        }
        int shownRows = 0;
        for (int i = 0; i < registryCount; i++)
        {
            shownRows += arenaShows(i) ? 1 : 0;
        }
        t.check(shownRows == 5 && arenaShows(find("skill")) && arenaShows(find("gore")) && !arenaShows(find("ironman")) &&
                    arenaShows(find("glasscannon")) && arenaShows(find("meleeonly")) && arenaShows(find("allelites")),
                name,
                "Arena Mode: its screen's six choices");
        startArena();
        t.check(skill.value == 2.f && vr_run_gore.value == 2.f && vr_run_ironman.value == 0.f &&
                    vr_run_glasscannon.value == 1.f && vr_run_meleeonly.value == 1.f,
                name,
                "Arena Mode: Difficulty, Gore, Glass Cannon, Melee Only as picked, Ironman forced off");
        t.check(vr_run_style.value == 3.f && vr_run_armed.value == 2.f && vr_run_smartai.value == 2.f &&
                    vr_run_rangedknights.value == 0.f && vr_run_pickups.value == 0.f && vr_run_enemycount.value == 0.f &&
                    vr_run_startgun.value == static_cast<float>(startGunNothing) && vr_run_startmelee.value == 0.f,
                name,
                va("Arena Mode: Unleashed, armed and smarter AI on, the rest off (%s)", summary(false)));
        t.check(vr_agrunt_repl.value != 0.f && vr_ai_enhanced.value != 0.f, name, "Arena Mode: their settings on");
        bool kept = true;
        for (int i = 0; i < registryCount; i++)
        {
            kept = kept && registry[i].pick->value == before[i];
        }
        t.check(kept, name, "Arena Mode: the picks untouched");
        start(false);
        t.check(vr_run_style.value == 1.f && vr_run_armed.value == 1.f && vr_run_smartai.value == 1.f &&
                    vr_run_pickups.value == 2.f && vr_run_enemycount.value == 2.f && vr_agrunt_repl.value == 0.f,
                name,
                va("the next run's Start: the picks again (%s)", summary(false)));
        Cvar_Set("vr_runpick_meleeonly", "0");
        Cvar_Set("vr_runpick_ironman", "0");
    }

    // The hub ends a run: the mutators back to their defaults.
    Cvar_Set("vr_run_meleeonly", "1");
    Cvar_Set("vr_run_ironman", "1");
    endRun();
    t.check(vr_run_meleeonly.value == 0.f && vr_run_ironman.value == 0.f, name, "the hub ends the run: mutators off");

    // Everything set back.
    for (int i = 0; i < registryCount; i++)
    {
        Cvar_SetValueQuick(registry[i].pick, picks[i]);
    }
    (void)gameplaypresets::kind().restoreMine();
    (void)gorepresets::restoreMine();
    gameplaypresets::kind().useTestFile(false);
    gorepresets::kind().useTestFile(false);
    gameplaypresets::syncClassic();
    t.verdict(name);
}

} // namespace

int count()
{
    return registryCount;
}

const Mutator& at(int i)
{
    return registry[i < 0 ? 0 : i >= registryCount ? registryCount - 1 : i];
}

int find(const char* id)
{
    for (int i = 0; i < registryCount; i++)
    {
        if (!q_strcasecmp(registry[i].id, id))
        {
            return i;
        }
    }
    return -1;
}

int forcedValue(int i)
{
    const Mutator& m = at(i);
    if (!m.forced || !m.isShown())
    {
        return -1;
    }
    return m.forced();
}

int pickValue(int i)
{
    const Mutator& m = at(i);
    const int      f = forcedValue(i);
    if (f >= 0)
    {
        return f;
    }
    if (!m.isShown())
    {
        return m.def;
    }
    return clampValue(m, cvarInt(*m.pick));
}

int activeValue(int i)
{
    const Mutator& m = at(i);
    return clampValue(m, cvarInt(*m.active));
}

// Arena Mode's screen (archive/ROUND25.md, "arenacamp"): the player's own picks for these; every other choice fixed by
// arenaValue (his call 2026-11-15: "anything else would disrupt the arena mode balance/mechanics").
constexpr const char* arenaRows[] = {"skill", "gore", "glasscannon", "meleeonly", "allelites"}; // (no Ironman: the arena never saves)

bool arenaShows(int i)
{
    for (const char* id : arenaRows)
    {
        if (!q_strcasecmp(at(i).id, id))
        {
            return true;
        }
    }
    return false;
}

int arenaValue(int i)
{
    const Mutator& m = at(i);
    if (arenaShows(i))
    {
        return pickValue(i);
    }
    if (!ZA_STRCMP(m.id, "ironman"))
    {
        return 0; // (forced off in the arena; his pick untouched)
    }
    if (!ZA_STRCMP(m.id, "style"))
    {
        return 3; // Unleashed
    }
    if (!ZA_STRCMP(m.id, "armed") || !ZA_STRCMP(m.id, "smartai"))
    {
        return 2; // On
    }
    if (m.forced == startGunForced)
    {
        const int held = startGunForced(); // (Melee Only, the screen's: no starting gun)
        return held >= 0 ? held : m.def;
    }
    return m.def; // (Ranged Knights off: the arena's waves bring gun knights in themselves; the rest off)
}

namespace
{
// Every setting the Style, Gore, Armed Humanoids and Smarter AI rows set: the Gameplay and Gore presets' rows.
template <typename F>
void forEachPresetVar(F&& f)
{
    presetcore::Kind* const kinds[] = {&gameplaypresets::kind(), &gorepresets::kind()};
    for (presetcore::Kind* k : kinds)
    {
        for (int r = 0; r < k->table().rowCount; r++)
        {
            f(k->table().rows[r].var);
        }
    }
}

// presetlate (his flat report 2026-11-15: the Style took effect on the second start only): the presets' settings as
// a Start left them, the map it begins spawns with exactly those (beforeMapLoad: whatever ran in between, set again).
void keepStartValues()
{
    runsetupState.startValues.clear();
    forEachPresetVar([](cvar_t* v) { runsetupState.startValues.pushBack(za::String{v->string}); });
}

// The presets' settings changed since the Start set back (each printed); how many.
int restoreStartValues()
{
    int       i    = 0;
    int       n    = 0;
    const int kept = static_cast<int>(runsetupState.startValues.size());
    forEachPresetVar([&](cvar_t* v)
    {
        if (i < kept && ZA_STRCMP(v->string, runsetupState.startValues[i].cStr()) != 0)
        {
            Con_Printf("Run setup: %s is \"%s\", the run's Start set \"%s\": set again before %s spawns\n",
                       v->name,
                       v->string,
                       runsetupState.startValues[i].cStr(),
                       sv.name);
            Cvar_SetQuick(v, runsetupState.startValues[i].cStr());
            n++;
        }
        i++;
    });
    if (n > 0)
    {
        gorepresets::sync();
        gameplaypresets::syncClassic();
    }
    return n;
}

// The run starts with `value(i)` for each row (all read before any is set: a rule reads the picks).
void startWith(int (*value)(int), bool mapNow)
{
    scenario::endBeforeRun(); // (a test scene's settings put back first, never over the run's: presetlate)
    tutorial.on = false;      // (a Start after the tutorial: its own skill and values)
    int values[registryCount];
    for (int i = 0; i < registryCount; i++)
    {
        values[i] = value(i);
    }
    for (int i = 0; i < registryCount; i++)
    {
        setActive(i, values[i]);
    }
    for (int i = 0; i < registryCount; i++)
    {
        applyActive(i, Phase::Start);
    }
    // The run's seed (Randomized Pickups, and the maps' content: a map's layout the same all through the run), a new
    // one every run even with the same choices. In the saved games (`seed=`): a loaded run's next maps roll as its did.
    Cvar_SetValueQuick(&vr_run_seed, static_cast<float>(newSeed()));
    Cvar_Set("vr_run_hubgo", "0");
    runsetupState.runSet   = true;
    runsetupState.started  = mapNow;
    runsetupState.startMap = false;
    keepStartValues();
    Con_Printf("Run setup: %s\n", summary(false));
}
} // namespace

void start(bool mapNow)
{
    startWith(pickValue, mapNow);
}

void startArena()
{
    startWith(arenaValue, true); // (the picks untouched: the next run's Start sets its own again)
}

// The tutorial (vrtutorial) plays on Easy with the basic run setup (every mutator at its default: no elites, no
// modifiers), whatever the Run Setup's picks and the last skill are: the picks themselves are never touched, and the
// mutators and the skill are put back when another map begins (beforeMapLoad).
bool isTutorial(const char* map)
{
    return map && (!q_strcasecmp(map, "vrtutorial") || !q_strcasecmp(map, "vrtutorial.bsp"));
}

void setMutatorsTo(bool basic)
{
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        if (!m.apply)
        {
            setActive(i, basic ? m.def : pickValue(i));
        }
    }
}

void newGame(const char* map)
{
    if (isTutorial(map))
    {
        if (!tutorial.on)
        {
            tutorial.skill = cvarInt(skill);
        }
        tutorial.on = true;
        setMutatorsTo(true);
        Cvar_SetValueQuick(&skill, 0.f);
        Con_Printf("Run setup: the tutorial: Easy, the basic run setup (the picks untouched)\n");
        return;
    }
    if (tutorial.on)
    {
        // A `map` out of the tutorial: his skill back before the server reads it (the mutators: set below; a
        // changelevel out of it: beforeMapLoad).
        tutorial.on = false;
        if (!runsetupState.runSet)
        {
            Cvar_SetValueQuick(&skill, static_cast<float>(tutorial.skill));
        }
        Con_Printf("Run setup: left the tutorial: skill %d, the Run Setup's picks back\n", tutorial.skill);
    }
    // Begun by the Run Setup's Start (or the hub's end of a run, `vr_run <id> <value>`): as set.
    if (runsetupState.runSet)
    {
        runsetupState.startMap = runsetupState.started; // (a Start's own `map`: its map spawns with the Start's presets)
        runsetupState.started = false;
        return;
    }
    // (A mutator's vr_run_<id> set by hand since the last map began, a scenario's `cvar vr_run_meleeonly 1`, a test's:
    // runSet too, by its callback (init).)
    // Else (the Firing Range and Tutorial buttons, the debug menu's maps, `map` typed): never the last run's mutators
    // (his flat report 2026-11-13: they were); the screen's, as its Start would set them. Not the rows that write
    // settings (the difficulty, the presets, Armed Humanoids, Smarter AI): those only by the screen's Start.
    scenario::endBeforeRun(); // (a test scene running: its settings put back before the mutators are set)
    int values[registryCount];
    for (int i = 0; i < registryCount; i++)
    {
        values[i] = pickValue(i);
    }
    for (int i = 0; i < registryCount; i++)
    {
        if (!registry[i].apply)
        {
            setActive(i, values[i]);
        }
    }
    Cvar_SetValueQuick(&vr_run_seed, static_cast<float>(newSeed()));
    Con_Printf("Run setup: a new game without the Run Setup's Start: its mutators: %s\n", summary(false));
}

void beforeMapLoad(bool loadingSave)
{
    if (tutorial.on && !isTutorial(sv.name))
    {
        // Left the tutorial: the picks' mutators and the skill as they were (a loaded save has its own skill).
        tutorial.on = false;
        if (!runsetupState.runSet)
        {
            setMutatorsTo(false); // (a Start's own values, set since, stay)
        }
        if (!loadingSave && !runsetupState.runSet)
        {
            Cvar_SetValueQuick(&skill, static_cast<float>(tutorial.skill));
        }
        Con_Printf("Run setup: left the tutorial: skill %d, the Run Setup's picks back\n", tutorial.skill);
    }
    if (!loadingSave && vr_run_seed.value <= 0.f)
    {
        Cvar_SetValueQuick(&vr_run_seed, static_cast<float>(newSeed()));
    }
    runsetupState.presetSets = !loadingSave && runsetupState.startMap ? restoreStartValues() : 0;
    runsetupState.started    = false;
    runsetupState.startMap   = false;
    runsetupState.runSet     = false;
    runsetupState.spawns++;
    for (int i = 0; i < registryCount; i++)
    {
        runsetupState.spawnedWith[i] = activeValue(i);
    }
    Con_DPrintf("Run setup: %s spawns with: %s\n", sv.name, summary(false));
}

bool qcTest(const char* name, float a, float b, float c)
{
    return qcCheck(name, a, b, c);
}

int mapSpawns()
{
    return runsetupState.spawns;
}

int spawnedWith(int i)
{
    return i >= 0 && i < registryCount ? runsetupState.spawnedWith[i] : -1;
}

int spawnPresetSets()
{
    return runsetupState.presetSets;
}

void endRun()
{
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        if (m.section == Section::Mutators && !m.apply)
        {
            setActive(i, m.def);
        }
    }
    runsetupState.runSet = true; // (the hub's map: no run, not the screen's mutators)
}

// The summary of these values (one a row, the registry's order; -1: not known, left out).
const char* summaryOf(const int* values)
{
    runsetupState.summary[0] = 0;
    auto value               = [values](int i) { return values[i] < 0 ? -1 : clampValue(registry[i], values[i]); };
    // Each shown row's tag in the registry's order; two exceptions: Bloody Nightmare stands in the difficulty's place,
    // and the starting gun and melee weapon are one part ("Revolver and dagger start").
    const int  bn       = find("bn");
    const bool bloody   = value(bn) > 0;
    const int  startGun = find("startgun");
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        if (!m.isShown() || (bloody && m.active == &skill) || value(i) < 0)
        {
            continue;
        }
        if (i == startGun)
        {
            constexpr const char* guns[]   = {"Shotgun", "Nail pistol", "Revolver", "No gun"};
            constexpr const char* melees[] = {"axe", "dagger", "no melee", "spear"};
            const int             sg       = value(i);
            const int             sm       = q_max(value(find("startmelee")), 0);
            if (sg != 0 || sm != 0)
            {
                // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): sg >= 0 (value < 0 skipped), sm 0..3
                appendPart(va("%s and %s start", guns[sg], melees[sm]));
            }
            continue;
        }
        const char* tag = m.tags[value(i)];
        if (tag && tag[0])
        {
            appendPart(tag);
        }
    }
    return runsetupState.summary;
}

const char* summary(bool picks, bool withSkill)
{
    int values[registryCount];
    for (int i = 0; i < registryCount; i++)
    {
        values[i] = picks ? pickValue(i) : activeValue(i);
        if (!withSkill && registry[i].active == &skill)
        {
            values[i] = -1; // (left out: summaryOf skips it)
        }
    }
    return summaryOf(values);
}

const char* saveLine()
{
    q_strlcpy(runsetupState.line, "// qvr_run", sizeof(runsetupState.line));
    for (int i = 0; i < registryCount; i++)
    {
        q_strlcat(runsetupState.line, va(" %s=%d", registry[i].id, activeValue(i)), sizeof(runsetupState.line));
    }
    q_strlcat(runsetupState.line, va(" seed=%d", static_cast<int>(vr_run_seed.value)), sizeof(runsetupState.line));
    if (q_strlcat(runsetupState.line, "\n", sizeof(runsetupState.line)) >= sizeof(runsetupState.line))
    {
        // (never cut short: a cut line loses the last choices and the seed; vr_runsetup_test checks it fits)
        Con_Printf("Run setup: the save line is longer than %d characters: State::line needs more room\n",
                   static_cast<int>(sizeof(runsetupState.line)));
    }
    return runsetupState.line;
}

// A save's `// qvr_run` line read into `values` and `have` (one a row), its seed into `seed` and `haveSeed`; false when
// the save has none (all left unset).
bool parseRunLine(const char* text, int* values, bool* have, int& seed, bool& haveSeed)
{
    for (int i = 0; i < registryCount; i++)
    {
        have[i] = false;
    }
    seed          = 0;
    haveSeed      = false;
    const char* p = text ? ZA_STRSTR(text, "\n// qvr_run ") : nullptr;
    if (!p)
    {
        return false;
    }
    p += 12;
    while (*p && *p != '\n' && *p != '\r')
    {
        char key[32];
        int  value = 0;
        int  used  = 0;
        if (sscanf(p, " %31[^= \r\n]=%d%n", key, &value, &used) != 2 || used <= 0)
        {
            break;
        }
        p += used;
        if (!ZA_STRCMP(key, "seed"))
        {
            seed     = value;
            haveSeed = true;
            continue;
        }
        if (!ZA_STRCMP(key, "startweapon")) // (a save from before the gun and the melee weapon were two choices)
        {
            // 0 shotgun, 1 revolver, 2 axe alone, 3 unarmed -> gun, melee
            constexpr int oldGun[]   = {0, 2, 3, 3};
            constexpr int oldMelee[] = {0, 0, 0, 2};
            const int     v          = value < 0 || value > 3 ? 0 : value;
            const int     gi         = find("startgun");
            const int     mi         = find("startmelee");
            values[gi]               = oldGun[v];
            have[gi]                 = true;
            values[mi]               = oldMelee[v];
            have[mi]                 = true;
            continue;
        }
        const int i = find(key);
        if (i >= 0)
        {
            values[i] = value;
            have[i]   = true;
        }
    }
    return true;
}

void readSaveLines(const char* text)
{
    runsetupState.reading  = true;
    runsetupState.haveLine = parseRunLine(text,
                                          runsetupState.pending,
                                          runsetupState.pendingHave,
                                          runsetupState.pendingSeed,
                                          runsetupState.pendingHaveSeed);
}

const char* saveSummary(const char* text, int saveSkill)
{
    int  values[registryCount];
    bool have[registryCount];
    int  seed     = 0;
    bool haveSeed = false;
    parseRunLine(text, values, have, seed, haveSeed);
    // A row the line doesn't have: what its load would set (onLoadGame: the old-save value; the difficulty the save's
    // own skill), else not known (left out: My Settings, As Style, as they were).
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        if (!have[i])
        {
            values[i] = m.active == &skill ? saveSkill : m.oldSave >= 0 ? m.oldSave : -1;
        }
    }
    return summaryOf(values);
}

void onLoadGame()
{
    if (!runsetupState.reading)
    {
        return;
    }
    runsetupState.reading = false;
    scenario::endBeforeRun(); // (a test scene running: its settings put back before the save's run is set)
    if (!runsetupState.haveLine)
    {
        Con_Printf(
            "Run setup: this saved game has no run choices (saved before they were): the mutators at their "
            "defaults, the presets as they are\n");
    }
    // The saved run's seed: its next maps' pickups, crates and barrels, enemy swaps as that run's, not the run played
    // before the load. A save from before the seed was saved: a new one (sv_random_seed's when a test fixes it).
    Cvar_SetValueQuick(&vr_run_seed,
                       static_cast<float>(runsetupState.pendingHaveSeed ? runsetupState.pendingSeed : newSeed()));
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        if (runsetupState.pendingHave[i])
        {
            setActive(i, runsetupState.pending[i]);
            applyActive(i, Phase::Load);
        }
        else if (m.oldSave >= 0)
        {
            setActive(i, m.oldSave);
            applyActive(i, Phase::Load);
        }
        else if (m.active != &skill)
        {
            setActive(i, 0); // (My Settings, As Style: left as they are)
        }
    }
    Con_Printf("Run setup: the saved game's run: %s\n", summary(false));
}

int ironman()
{
    return vr_run_ironman.value != 0.f;
}

int pageKey()
{
    int key = 0;
    for (int i = 0; i < registryCount; i++)
    {
        const Mutator& m = registry[i];
        key              = key * 3 + (forcedValue(i) >= 0 ? 1 : 0) + (!m.isShown() ? 2 : 0);
    }
    return key;
}

void init()
{
    Cmd_AddCommand("vr_run", runCmd);
    Cmd_AddCommand("vr_runsetup_test", testCmd);
    Cmd_AddCommand("vr_run_check", checkCmd);
    Cmd_AddCommand("vr_run_enemies_check", enemiesCheckCmd);
    Cmd_AddCommand("vr_run_armed_check", armedCheckCmd);
    Cmd_AddCommand("vr_run_elites_check", elitesCheckCmd);
    Cmd_AddCommand("vr_run_promote_check", promoteCheckCmd);
    // A mutator's vr_run_<id> changed (the Start, a load, `vr_run`, a scenario's or a test's own): the next `map`
    // keeps the run as it is (newGame).
    for (int i = 0; i < registryCount; i++)
    {
        if (!registry[i].apply)
        {
            Cvar_SetCallback(registry[i].active, [](cvar_t*) { runsetupState.runSet = true; });
        }
    }
    Cvar_SetCallback(&vr_runpick_bn, oldBloodyPick);
    Cvar_SetCallback(&vr_maps_skill, oldBloodySkill);
    oldBloodyPick(&vr_runpick_bn); // (a config read before this)
    oldBloodySkill(&vr_maps_skill);
}

} // namespace qvr::runsetup

// Host_Map_f: a new game (runsetup::newGame: the run's choices, never the last run's).
extern "C" void VR_RunNewGame(const char* map)
{
    qvr::runsetup::newGame(map);
}

// Ironman (vr_run_ironman): saving refused (host_cmd.c's save: every save, quick and auto too), the autosaves not tried
// (host.c), the menus' Save greyed (menu.c, vr_menuui.cpp); a death restarts the level (QC vr_run_ironman.qc).
extern "C" int VR_RunIronman()
{
    return qvr::runsetup::ironman();
}

// Arena Mode (the Survival Arena, vrarena): no saving of any kind (his call 2026-11-15; loading stays allowed).
extern "C" int VR_ArenaNoSave()
{
    return sv.active && !q_strcasecmp(sv.name, "vrarena") ? 1 : 0;
}

extern "C" int VR_RunIronmanRefusesSave()
{
    if (VR_ArenaNoSave())
    {
        Con_Printf("No saving in Arena Mode\n");
        qvr::clientworld::loadError("No saving in Arena Mode");
        return 1;
    }
    if (!qvr::runsetup::ironman())
    {
        return 0;
    }
    Con_Printf("Ironman: no saving (a death sends you back to the start of the level)\n");
    qvr::clientworld::loadError("Ironman: no saving");
    Cvar_SetValueQuick(&qvr::vr_ironman_refused, qvr::vr_ironman_refused.value + 1.f);
    return 1;
}

// ED_LoadFromFile (pr_edict.c), a map's entity about to spawn: QC VR_Run_MonsterSpawning (self: it, its keys parsed)
// swaps a monster's classname (Randomized Enemies), promotes a humanoid (Promote Humanoids) and answers how many copies
// of it to spawn (Enemy Count, 0..2). Nothing asked while all three are off, in deathmatch, or for anything but a
// monster_.
extern "C" int VR_Run_MonsterSpawning(edict_t* ent)
{
    if ((qvr::vr_run_enemycount.value == 0.f && qvr::vr_run_enemyrandom.value == 0.f && qvr::vr_run_promote.value == 0.f) ||
        deathmatch.value != 0.f || ZA_STRNCMP(PR_GetString(ent->v.classname), "monster_", 8) != 0)
    {
        return 0;
    }
    const int n = static_cast<int>(qvr::runsetup::qcOnEdict("VR_Run_MonsterSpawning", ent, nullptr, 0.f));
    return n < 0 ? 0 : n > 2 ? 2 : n;
}

// ... a swapped-in kind whose spawn function left nothing (removed itself, no model): QC VR_Run_KindRefused refuses it
// on the map and puts the monster count back; ED_LoadFromFile spawns the monster's keys again.
extern "C" void VR_Run_MonsterRefused(edict_t* ent)
{
    qvr::runsetup::qcOnEdict("VR_Run_KindRefused", ent, nullptr, 0.f);
}

// ... once the whole map has spawned, its copy k (1..), its keys parsed again: QC VR_Run_MonsterCopy (self the copy,
// other its monster) places it beside its monster; 0: no room (not spawned).
extern "C" int VR_Run_MonsterCopy(edict_t* copy, edict_t* orig, int k)
{
    return qvr::runsetup::qcOnEdict("VR_Run_MonsterCopy", copy, orig, static_cast<float>(k)) != 0.f ? 1 : 0;
}

// ... and spawned (its spawn function run, its own box set): QC VR_Run_MonsterCopied tests that box where it stands
// (in solid: logged and counted for vr_run_enemies_check).
extern "C" void VR_Run_MonsterCopied(edict_t* copy, edict_t* orig)
{
    qvr::runsetup::qcOnEdict("VR_Run_MonsterCopied", copy, orig, 0.f);
}
