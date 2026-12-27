#include "vr_clientworld.hpp"
#include "console.h"
#include "vr_host_status.h"
// Shared descriptions, value rules and save metadata. The server owns
// run transitions, pending load state and calls into the live game.
#include "vr_run_choices.hpp"
#include "vr_process.hpp"
#include "vr_game_settings.h"
#include "vr_api_content.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include <cstdio>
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
#include "vr_gameplaypresets.hpp"
#include "vr_gorepresets.hpp"
#include "vr_presets.hpp"
namespace qvr::runsetup
{

[[nodiscard]] int cvarInt(const cvar_t& c)
{
    return static_cast<int>(c.value + (c.value < 0.f ? -0.5f : 0.5f));
}
[[nodiscard]] int clampValue(const Mutator& m, int value)
{
    const int n = m.optionCount();
    return value < 0 ? 0 : value >= n ? n - 1 : value;
}

namespace
{
struct SummaryText
{
    char text[256]{};
};
mem::Process<SummaryText> description;
void                      appendPart(const char* part)
{
    if (description.text[0])
    {
        q_strlcat(description.text, " / ", sizeof(description.text));
    }
    q_strlcat(description.text, part, sizeof(description.text));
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
constexpr cvar_t* armedRows[]   = {&vr_agrunt_repl, &vr_agknight, &vr_agdknight};
constexpr cvar_t* smartAiRows[] = {&vr_ai_enhanced};

[[nodiscard]] const char* switchValue(int value)
{
    return value == 2 ? "1" : "0";
}

template <int n>
void setGameplayRows(cvar_t* const (&vars)[n], int value)
{
    if (value <= 0)
    {
        return; // (as the Style left them)
    }
    gameplaypresets::kind().keepMine();
    for (cvar_t* const var : vars)
    {
        Cvar_SetQuick(var, switchValue(value));
    }
}

void applyArmed(int value, Phase)
{
    setGameplayRows(armedRows, value);
}

void applySmartAi(int value, Phase)
{
    setGameplayRows(smartAiRows, value);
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

} // namespace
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

static_assert(sizeof(registry) / sizeof(registry[0]) == registryCount);

const char* chosenValue(presetcore::Kind& kind, const presetcore::Row& row)
{
    const bool gameplay = &kind == &gameplaypresets::kind();
    if (gameplay)
    {
        for (const cvar_t* const var : armedRows)
        {
            if (var == row.var && vr_run_armed.value > 0.f)
            {
                return switchValue(cvarInt(vr_run_armed));
            }
        }
        for (const cvar_t* const var : smartAiRows)
        {
            if (var == row.var && vr_run_smartai.value > 0.f)
            {
                return switchValue(cvarInt(vr_run_smartai));
            }
        }
    }
    const int level = cvarInt(gameplay ? vr_run_style : vr_run_gore); // (0 My Settings, else the preset's level + 1)
    if (level > 0)
    {
        return kind.target(row, level - 1);
    }
    const char* const mine = kind.mineValue(row);
    return mine ? mine : row.var->default_string ? row.var->default_string : "0";
}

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

// The rows as packed, in this order (never changed: both ends' builds read it; a new row goes at the end, 1 bit left).
struct PackedRow
{
    const char* id;
    int         bits;
};
constexpr PackedRow packedRows[] =
    {{"skill", 2},
     {"style", 2},
     {"gore", 2},
     {"armed", 2},
     {"smartai", 2},
     {"startgun", 2},
     {"startmelee", 2},
     {"meleeonly", 1},
     {"glasscannon", 1},
     {"pickups", 2},
     {"ironman", 1},
     {"enemycount", 2},
     {"enemyrandom", 2},
     {"rangedknights", 1},
     {"wildweapons", 1},
     {"armoredfoes", 1},
     {"allelites", 1},
     {"promote", 2}};
constexpr int packedSent = 1 << 30; // (set in every packed number)

int packValues(int (*value)(int))
{
    int packed = packedSent, shift = 0;
    for (const PackedRow& r : packedRows)
    {
        if (const int i = find(r.id); i >= 0)
        {
            packed |= (value(i) & ((1 << r.bits) - 1)) << shift;
        }
        shift += r.bits;
    }
    return packed;
}

int packedValue(int packed, int i)
{
    int shift = 0;
    for (const PackedRow& r : packedRows)
    {
        if ((packed & packedSent) && i >= 0 && i < registryCount && !ZA_STRCMP(r.id, registry[i].id))
        {
            return clampValue(registry[i], (packed >> shift) & ((1 << r.bits) - 1));
        }
        shift += r.bits;
    }
    return -1;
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

// The summary of these values (one a row, the registry's order; -1: not known, left out).
static const char* summaryOf(const int* values)
{
    description.text[0] = 0;
    auto value          = [values](int i) { return values[i] < 0 ? -1 : clampValue(registry[i], values[i]); };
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
    return description.text;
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

} // namespace qvr::runsetup
extern "C" int VR_RunIronman()
{
    return qvr::runsetup::ironman();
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
