// Convert the creator's panel settings to a value-only request. The
// server rechecks availability using the same rules and its own game data.
#include "vr_toolgun_local.hpp"
#include "vr_ladders.hpp"
#include "vr_rope_placement.hpp"
#include "vr_ad.hpp"
#include "vr_adweapons.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_toolgun.hpp"
#include "strl_fn.h"
#include "common.h"
#include "console.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"

namespace qvr::ad
{
bool spawnInPlay(bool rulesOnly)
{
    const bool  rules      = qvr::vr_ad_rules.value != 0.f;
    const bool  everywhere = vr_ad_everywhere.value != 0.f;
    const float upgrades   = vr_ad_upgrades.value;
    // (the upgrades: QC AD_UpgradeScope, "With AD Content" any map while Additional Content is Everywhere)
    const bool scope = rulesOnly ? (upgrades == 2.f || (upgrades == 1.f && (rules || everywhere))) : (rules || everywhere);
    return qvr::vr_ad_mounted.value != 0.f && scope;
}

} // namespace qvr::ad

namespace qvr::toolgun::local
{
// AD's backpacks: the toolgun makes them in any map (his decision; vr_ad.cpp VR_AD_ToolgunSpawnsOutside), a map's own
// only in AD's maps.
[[nodiscard]] constexpr bool adBackpack(const char* classname)
{
    const char* const prefix = "ad_item_backpack";
    for (int i = 0; prefix[i]; i++)
    {
        if (classname[i] != prefix[i])
        {
            return false;
        }
    }
    return true;
}

// Whether a model's file is on the search path: a variant's name ("<file>#melee", "#gun<n>", "#vr", "#rag": made by
// the engine from the file when loaded, not a file of its own) looks for its file (the DoE Phantom Sword's
// "progs/sword.mdl#melee" was greyed with Rogue's data mounted).
[[nodiscard]] bool modelFileExists(const char* model)
{
    const char* tag = ZA_STRCHR(model, '#');
    if (!tag)
    {
        return COM_FileExists(model, nullptr);
    }
    char            file[MAX_QPATH];
    const za::SizeT n = static_cast<za::SizeT>(tag - model);
    if (n >= sizeof(file))
    {
        return false;
    }
    ZA_MEMCPY(file, model, n);
    file[n] = '\0';
    return COM_FileExists(file, nullptr);
}

// Whether an entry can be made now: AD's while AD's data is in play (ad::spawnAvailable), an expansion's while its
// model is there, AD's lights in any game while AD's data is mounted (vr_ad.cpp toolgunAnywhereClasses: its model and
// crackle read from AD's folder). Each is made by the spawn tool where it says yes: vr_toolgun_spawn_test every.
[[nodiscard]] bool entryAvailable(const Spawnable& s, const FileAsk exists)
{
    // Upgrade props have local art or a stand-in. Scope still governs map replacements.
    if (s.adOnly && s.rulesOnly && s.model && adweapons::isMade(s.model))
        return true;
    if ((s.adOnly && adBackpack(s.classname)) || s.needs == 2) // (any map, AD's data permitting)
    {
        return (vr_ad_rules.value != 0.f || vr_ad_mounted.value != 0.f) && exists(s.model);
    }
    // A soldier's gun ("<monster model>#gun<skin>": vr_adguns.cpp) is made from its monster's file. An upgraded weapon
    // ("<AD view model>#vr") always loads: AD's v_plasma.mdl is skipped in AD's folder (an official pak's name), and
    // was found as ours until our Thunderbolt's plasma model became v_light_plasma.mdl (2026-11-08).
    const bool ownFile = s.adOnly && s.model && s.model[0] && !adweapons::isMade(s.model);
    if (s.adOnly && (!ad::spawnInPlay(s.rulesOnly) || (ownFile && !exists(s.model))))
    {
        return false;
    } // AD support
    if (s.needs == 3)
    {
        return vr_campaign.value == 5.f;
    } // (QC MG3_Campaign)
    return s.needs == 0 || (exists(s.model) && (!s.probe || exists(s.probe)));
}
[[nodiscard]] bool entryAvailable(const Spawnable& s)
{
    return entryAvailable(s, modelFileExists);
}

// Why entryAvailable says no (for the console: vr_toolgun_spawnlist, a selection refused), "" when it is available.
[[nodiscard]] const char* unavailableWhy(const Spawnable& s)
{
    if (entryAvailable(s))
    {
        return "";
    }
    if (s.adOnly)
    {
        return "Arcane Dimensions' data not in play here (vr_ad_mounted, its rules, Additional Content)";
    }
    if (s.needs == 2)
    {
        return "Arcane Dimensions not installed (its data not mounted: vr_ad_mounted)";
    }
    if (s.needs == 3)
    {
        return "only in Dawn of the Machine's campaign";
    }
    const char* missing = !modelFileExists(s.model) ? s.model : s.probe ? s.probe : s.model;
    return va("%s is not on the search path (its pack's data missing or not mounted: vr_pack_status)", missing);
}

[[nodiscard]] ArmourChoice armourNow()
{
    ArmourChoice ac;
    ac.armour      = vr_toolgun_armed_armor.value;
    ac.pieces      = vr_toolgun_armed_pieces.value;
    ac.infected    = vr_toolgun_armed_infected.value;
    ac.elite       = vr_toolgun_armed_elite.value;
    ac.beastArmour = vr_toolgun_beast_armor.value;
    ac.beastPieces = vr_toolgun_beast_pieces.value;
    ac.altAmmo     = vr_toolgun_armed_altammo.value != 0.f;
    return ac;
}

// Whether the choice is an item (the Items tab's, or a picked item_): its model uses pickup placement.
[[nodiscard]] bool itemChoice(const Selection& sel)
{
    return sel.valid && (sel.entry >= 0 ? sel.entry < spawnableTotal && !ZA_STRCMP(spawnables[sel.entry].section, "Items")
                                        : !ZA_STRNCMP(sel.classname, "item_", 5));
}
void buildChoice(int i, Selection& sel)
{
    if (i < 0 || i >= spawnableTotal)
    {
        sel = {};
        return;
    }
    const Spawnable& s = spawnables[i];
    if (!entryAvailable(s))
    {
        Con_Printf("toolgun: %s unavailable: %s\n", s.label, unavailableWhy(s));
        sel = {};
        return;
    }
    sel       = {};
    sel.valid = true;
    sel.entry = i;
    q_strlcpy(sel.label, s.label, sizeof(sel.label));
    q_strlcpy(sel.classname, s.classname, sizeof(sel.classname));
    q_strlcpy(sel.model, s.model ? s.model : "", sizeof(sel.model));
    q_strlcpy(sel.key, s.key ? s.key : "", sizeof(sel.key));
    sel.value       = s.value;
    sel.lift        = s.lift;
    sel.skin        = s.skin;
    sel.frame       = s.frame;
    sel.setModel    = s.setModel;
    sel.wall        = s.wall;
    sel.wallOff     = s.wallOff;
    sel.weaponFlags = s.weaponFlags;
    sel.twoPoint    = s.twoPoint;
}

// The Spawn action for the choice `sel` at `origin` turned to `angles` (toolsync: the seat's choice and the Armed
// Humanoid and Monsters pages' armour carried whole: the server reads none of the seat's state).
[[nodiscard]] toolact::Action spawnAction(const Selection& sel, const glm::vec3& origin, const glm::vec3& angles)
{
    toolact::Action a;
    a.op                  = toolact::Op::Spawn;
    a.num                 = sel.entry;
    a.kind                = sel.kind;
    a.a                   = origin;
    a.b                   = angles;
    a.c                   = origin;
    a.value               = sel.value;
    a.value2              = sel.value2;
    a.weaponFlags         = sel.weaponFlags;
    a.flags               = (sel.setModel ? toolact::spawnSetModel : 0) | (sel.armed ? toolact::spawnArmed : 0) |
                            (vr_toolgun_permanent.value != 0.f ? toolact::spawnPermanent : 0);
    const ArmourChoice ac = armourNow();
    a.armour[0]           = ac.armour;
    a.armour[1]           = ac.pieces;
    a.armour[2]           = ac.infected;
    a.armour[3]           = sel.armed ? ac.elite : vr_toolgun_monster_elite.value;
    a.armour[4]           = ac.beastArmour;
    a.armour[5]           = ac.beastPieces;
    a.flags |= ac.altAmmo ? toolact::spawnAltAmmo : 0;
    q_strlcpy(a.classname, sel.classname, sizeof(a.classname));
    q_strlcpy(a.model, sel.model, sizeof(a.model));
    q_strlcpy(a.key, sel.key, sizeof(a.key));
    q_strlcpy(a.key2, sel.key2, sizeof(a.key2));
    // (toolsync3) A ladder or a rope: the creator's spawn panel's settings with it (a remote player's are his own).
    static_assert(ladders::paramCount <= toolact::settingsCount && climbrope::spawnSettingsCount <= toolact::settingsCount,
                  "a Spawn action carries a ladder's or a rope's settings whole");
    if (ladders::isClass(sel.classname))
    {
        ladders::toNumbers(ladders::fromCvars(), a.settings);
        a.flags |= toolact::spawnSettings;
    }
    else if (climbrope::isRopeClass(sel.classname))
    {
        climbrope::spawnSettingsToNumbers(climbrope::spawnSettingsFromCvars(), a.settings);
        a.flags |= toolact::spawnSettings;
    }
    return a;
}

} // namespace qvr::toolgun::local

namespace qvr::toolgun
{
using namespace local;
// AD support: the panel and Debug menus use the same catalog and availability checks.
bool spawnableAvailable(int i)
{
    return i >= 0 && i < spawnableTotal && entryAvailable(spawnables[i]);
}
bool spawnableAvailable(int i, const za::FunctionRef<bool(const char* model)> exists)
{
    return i >= 0 && i < spawnableTotal && entryAvailable(spawnables[i], exists);
}
bool modelOnDisk(const char* model)
{
    return modelFileExists(model);
}
unsigned searchPathsStamp()
{
    unsigned   stamp = 2166136261u; // (FNV-1a over the folders' and the paks' names, in their order)
    const auto add   = [&](const char* name)
    {
        for (; *name; name++)
        {
            stamp = (stamp ^ static_cast<unsigned char>(*name)) * 16777619u;
        }
        stamp = (stamp ^ 0xffu) * 16777619u;
    };
    for (const searchpath_t* s = com_searchpaths; s; s = s->next)
    {
        add(s->filename);
        add(s->pack ? s->pack->filename : "");
    }
    return stamp;
}
const char* spawnableUnavailableWhy(int i)
{
    return i >= 0 && i < spawnableTotal ? unavailableWhy(spawnables[i]) : "";
}
} // namespace qvr::toolgun
