#include "vr_map_resources.hpp"
#include "vr_process.hpp"
#include "vr_asset_cache.hpp"
// vr_weapons.cpp -- see vr_weapons.hpp.

#include "cvar_type.h"
#include <stdio.h>
#include <stdlib.h>
#include "vr_modelmetadata.hpp"
#include "vr_weapons.hpp"
#include "vr_grip_mode.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "vr_adguns.hpp"
#include "vr_gunvariants.hpp"
#include "vr_anchor_text.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/Strchr.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "gl_model.h"
#include "vr_cvars.hpp"
#include "vr_weaponvalues.hpp"
#include "vr_slottable.hpp"
#include "vr_hand_angles.hpp"
#include "vr_attach.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_zancle.hpp"
#include "vr_api_core.h"
#include "vr_api_runtime.h" // (VR_OnMainThread)

namespace qvr
{
cvar_t weaponStandIns[weaponSlotCount * weaponKeyCount]{}; // (the weapon table's: vr_cvars.hpp)
} // namespace qvr

namespace qvr::weapons
{
namespace
{

constexpr int numKeys = static_cast<int>(Key::Count);

constexpr const char* keyNames[numKeys] = {
#define QVR_WEAPON_KEY(e, k) k,
#include "vr_weapons.inc"
#undef QVR_WEAPON_KEY
};

// AD support: the AD weapons that inherited another slot's settings until 48, and from which.
struct Uninherited
{
    int slot;
    int from;
};
constexpr Uninherited uninherited[]  = {{27, 21}, {28, 21}, {29, 21}, {30, 21}, {31, 21}, {33, 0}, {34, 2}, {35, 7}};
constexpr int         numUninherited = sizeof(uninherited) / sizeof(uninherited[0]);

// Every slot's values, from quakevr/data/weapons.txt (loadTable), with the player's changes over them (the config's
// vr_wofs_<key>_NN lines): stand-ins named vr_wofs_<key>_NN, not cvars (vr_slottable.hpp DataTable); the named values
// (vr_weaponvalues.inc) by their old cvar names. Their storage is qvr::weaponStandIns (vr_cvars.hpp: those names are
// references into it).
static_assert(numSlots == weaponSlotCount && numKeys == weaponKeyCount);
struct WeaponSettings
{
    DataTable<Key, numSlots, numKeys> slots{weaponStandIns};

    za::Array<OldRecoil, numSlots> oldRecoil{}; // this start's (oldRecoilDefaults, then the config's lines)
    OldRecoilGlobals               oldRecoilGlobals;
    bool                           recoilConverted = false; // this start converted them (a config from before 74)

    // The vr_wofs_version the config had before migrate() ran (a step that undoes an older one's mistake asks it).
    float migratedFrom = 0.f;

    // Counts the changes to the settings (settingsGeneration).
    unsigned generation = 1;

    int fistCache = -2;

    // Each slot's hotspots as read at a generation (hotspot; the main thread's).
    struct HotspotMemo
    {
        unsigned                        generation = 0;
        za::Array<Hotspot, maxHotspots> points{};
    };
    za::Array<HotspotMemo, numSlots> hotspots{};

    // slotForName's and keyByName's last answers (main thread), by the name's hash: the armed monsters ask ~10 times
    // each a frame. A slot's holds for the settings' generation it was found in.
    struct FoundSlot
    {
        char     name[64]{};
        unsigned generation = 0;
        int      slot       = -1;
    };
    za::Array<FoundSlot, 64> foundSlots{};
    za::Array<Key, 256>      foundKeys{}; // (checked by the key's own name)

    // The inherited slots' defaults before 48 (weapons.txt's, but vr_weapons_before48.inc's where they changed in 48):
    // a config's value that is still one of these was a placeholder that gave way to the parent's.
    za::Array<const char*, numUninherited * numKeys> oldDefaults{};
};
mem::Process<WeaponSettings> config;

// The named values (vr_weaponvalues.inc): slot, key and old cvar name.
struct NamedValue
{
    int         slot;
    Key         key;
    const char* name;
};
constexpr NamedValue namedValues[] = {
#define QVR_WEAPON_VALUE(name, slot, key) {slot, Key::key, #name},
#include "vr_weaponvalues.inc"
#undef QVR_WEAPON_VALUE
};

[[nodiscard]] cvar_t& cvarAt(int slot, Key key)
{
    return config.slots.at(slot, key);
}

[[nodiscard]] unsigned nameHash(const char* name) // (FNV-1a)
{
    unsigned hash = 2166136261u;
    for (; *name; ++name)
    {
        hash = (hash ^ static_cast<unsigned char>(*name)) * 16777619u;
    }
    return hash;
}

// The recoil settings before vr_wofs_version 74 (OldRecoil; archive/ROUND23.md, "Recoil in cm, degrees and seconds"): each
// slot's shipped values then (the rest: OldRecoil's), an old config's lines over them (retiredRecoilLine), the steps
// before 74 taking theirs on them as they did on the cvars, and takeRecoilUnits74 converting them to the new keys.
struct OldRecoilDefault
{
    int       slot{};
    OldRecoil values;
};
constexpr OldRecoilDefault oldRecoilDefaults[] =
    {{1, {1, 1, 3.85f, 1.4f, 0.35f, 1}},
     {2, {1, 1, 5.3f, 0.95f, 0.3f, 1}},
     // clang-format off
    {3, {1, 0.65f, 0.5f, 0.5f, 0.15f, 1}}, {4, {1, 0.785f, 0.76f, 0.835f, 0.15f, 1}}, {5, {1, 1, 5.3f, 3, 0.35f, 1}},
    {6, {1, 1, 5.2f, 1.35f, 0.3f, 1}}, {7, {1, 1, 0.4f, 0.25f, 0.1f, 1}}, {9, {1, 0.71f, 0.835f, 0.735f, 0.15f, 1}},
    {10, {1, 1, 5.3f, 3, 0.35f, 1}}, {11, {1, 0.65f, 0.5f, 0.5f, 0.15f, 1}}, {12, {1, 0.785f, 0.76f, 0.835f, 0.15f, 1}},
    {13, {1, 1, 5.3f, 3, 0.35f, 1}}, {14, {1, 1, 5.2f, 1.35f, 0.3f, 1}}, {15, {1, 1, 0.4f, 0.25f, 0.1f, 1}},
    {21, {1, 1, 1, 1, 0.12f, 1}}, {22, {1, 0.5f, 1, 1, 0.15f, 1}}, {26, {0, 1, 1, 1, 0.12f, 1}},
    {27, {1, 1, 1, 1, 0.12f, 1}}, {28, {1, 1, 1, 1, 0.12f, 1}}, {29, {1, 1, 1, 1, 0.12f, 1}},
    {30, {1, 1, 1, 1, 0.12f, 1}}, {31, {1, 1, 1, 1, 0.12f, 1}}, {32, {1, 1.2f, 1, 1, 0.325f, 1}},
    {34, {1, 1.405f, 1, 1, 0.15f, 1}}, {35, {1, 0.6f, 1, 1, 0.12f, 1}}, {36, {1, 0.6f, 1, 1, 0.1f, 1}},
    {37, {1, 1, 1, 1, 0.15f, 1}}, {38, {1, 1.6f, 1, 1, 0.16f, 1}}};
// clang-format on

// The retired per-slot names (vr_wofs_<name>_NN) and the value each held.
struct OldRecoilName
{
    const char* name;
    float OldRecoil::* field;
};
constexpr OldRecoilName oldRecoilNames[] = {{"fx_recoil", &OldRecoil::on},
                                            {"fx_recoil_str", &OldRecoil::strength},
                                            {"fx_recoil_kick", &OldRecoil::kick},
                                            {"fx_recoil_rise", &OldRecoil::rise},
                                            {"fx_recoil_time", &OldRecoil::time},
                                            {"fx_recoil_rec", &OldRecoil::recovery}};

// A step before 74 on an old recoil value: where the config still holds `before`, the slot's old shipped value.
void takeOldRecoil(int slot, float OldRecoil::* field, float before)
{
    if (ZA_MATH_FABSF(config.oldRecoil[slot].*field - before) < 1e-4f)
    {
        config.oldRecoil[slot].*field = oldRecoilDefault(slot).*field;
    }
}

// Whether `slot`'s value of `key` gives way to its parent's: the slot inherits it and its value is its default, unless
// that default is the slot's own. A slot weapons.txt itself makes inherit (a look of its parent's mesh: the variants,
// vr_wofs_check) owns what its block lists ("only a difference of its own here": weaponslots, 2026-12-12; before, marks
// in vr_weapons.inc, QVR_WEAPON_OWN, and every other listed value a placeholder that gave way). A slot the player makes
// inherit (the page's Inherit From) owns only what he changed: every default of it gives way (ROUND21's design).
[[nodiscard]] bool takesParents(int slot, Key key, int from)
{
    if (from < 0)
    {
        return false;
    }
    const cvar_t& own = cvarAt(slot, key);
    if (ZA_STRCMP(own.string, own.default_string) != 0)
    {
        return false;
    }
    const cvar_t& parent = cvarAt(slot, Key::InheritFrom);
    return !config.slots.listed(slot, key) || ZA_STRCMP(parent.string, parent.default_string) != 0;
}

// Model -> its drawn transform (modelTransform), with what it was made from besides the model.
struct TransformMemo
{
    unsigned       generation{0};
    float          inputs[7]{};
    ModelTransform t;
};
struct WeaponModels
{
    // Per-model lookups invalidated when an ID changes.
    ankerl::unordered_dense::map<const qmodel_t*, int> slotCache;
    // A part drawn on its gun (slotForPart) with no slot of its own -> its gun's slot, likewise.
    ankerl::unordered_dense::map<const qmodel_t*, int>           partSlotCache;
    ankerl::unordered_dense::map<const qmodel_t*, TransformMemo> transformCache;

    auto members()
    {
        return mem::list(slotCache, partSlotCache, transformCache);
    }
};
mem::AssetCache<WeaponModels> models{"weapon models", mem::MapChange};

void onIdChanged(cvar_t* /* var */)
{
    models.slotCache.clear();
    models.partSlotCache.clear();
    config.fistCache = -2;
    models.transformCache.clear();
    config.generation++;
}

// Any setting's change: what was made from the settings is looked at again (an ID's: the slots found again too).
void onChanged(cvar_t* var);

// Whether a slot's ID names the model `name`: the same name, or (AD support) an AD soldier's gun's base name, whatever
// its skin: one gun, one slot.
[[nodiscard]] bool namesModel(const char* id, const char* name)
{
    if (!ZA_STRCMP(id, name))
        return true;
    // Our burst rifle's variants: "<base>#adv<digits>" names each variant listed ("#adv" alone: all of them).
    if (const char* v = ZA_STRSTR(name, adguns::variantSuffix))
    {
        const char*     own = ZA_STRSTR(id, adguns::variantSuffix);
        const za::SizeT n   = static_cast<za::SizeT>(v - name) + ZA_STRLEN(adguns::variantSuffix);
        if (!own || static_cast<za::SizeT>(own - id) + ZA_STRLEN(adguns::variantSuffix) != n || ZA_STRNCMP(id, name, n) != 0)
        {
            return false;
        }
        const char  digit  = name[n];
        const char* listed = id + n;
        return digit >= '0' && digit <= '9' && name[n + 1] == 0 && (!listed[0] || ZA_STRCHR(listed, digit) != nullptr);
    }
    const char* gun = ZA_STRSTR(name, adguns::suffix);
    if (!gun)
    {
        return false;
    }
    const za::SizeT n = static_cast<za::SizeT>(gun - name) + ZA_STRLEN(adguns::suffix);
    return ZA_STRLEN(id) == n && !ZA_STRNCMP(id, name, n);
}

} // namespace

void resetCaches()
{
    onIdChanged(nullptr);
}

unsigned settingsGeneration()
{
    return config.generation;
}

namespace
{

[[nodiscard]] bool isHandPart(const modelmeta::ModelMetadata& info)
{
    // The jointed hand (vr_handrig.cpp): the fist slot's scale.
    return info.is(modelmeta::Id::HandRig) || info.is(modelmeta::Id::HandRigF);
}

// Configs archived every slot's settings until configVersion 218 (sparse since: a slot's line only when changed from
// its default, so a changed default needs no step from now on; a step only transforms values: CODE_STYLE.md, "Settings
// and the config"), so a slot whose defaults changed kept a config's old values: vr_wofs_version says which of these
// changes a config has seen (vr_props_version is the held objects'). The changes before 1.0.0 (versions 1-40) were
// dropped with the configs older than 1.0.0 (vr_cvars.cpp resetOldConfig resets those). 41: the anchors (round 22:
// points on the models' surfaces, not vertex indices; vr_anchor.hpp): each of the config's indices to its slot's
// default, that vertex's point (convertAnchors). 42: the toolgun's muzzle (slot 26) on its lens's front middle
// (`15.4 0.0064 5.7941`, make_toolgun.py's point; the old one, a corner of the lens's back, was about 1 cm off), where
// the config still held the old point. 43: slots 27-31 (AD support: Arcane Dimensions' soldiers' guns, vr_adguns.cpp;
// unused placeholders before). 44: slot 33 (the AD crossbow) on its model turned to face +x (vr_adguns.cpp
// turnedModels): the sideways model's offsets would turn it wrong; his pose converted is its default. 45: slots 27-31
// again (the AD guns now our burst rifle's variants, vr_adgunart.cpp: their IDs and anchors). 46: the AD hunter ogres'
// hammer and mace (slots 44-45) head-heavy (their centre of mass 35 and 30 cm ahead of the grip, was 15), where the
// config still held 15. 47: AD's Widowmaker and Plasma Gun (slots 34-35, vr_adweapons.cpp) remade: the Widowmaker's
// anchors, front handle hotspot and weight, the Plasma Gun's button off and its kick and flash: both slots to their
// defaults (their own values were the placeholders that inherit, and the old models' anchors). 48: no AD weapon
// inherits (round 22, adnoinherit): slots 27-31, 33-35 own what they inherited (their defaults the parents',
// vr_weapons.inc QVR_WEAPON_UNINHERITED; a config's inherited values made theirs, so a Shadow Axe tuned on the axe's
// slot keeps it); the plain axe back to its size before adweapons2 (where the config holds the Shadow Axe's size
// adweapons2 put there); the AD crossbow (slot 32) his. 49: the AD melee weapons' tips (slots 40-44) on their models
// made anew (vr_admelee.cpp: the fury's sword and the hammer turned half round), where the config still held the old
// tip. 50: the Widowmaker's grips his (slot 34: hotspot 1 a cup round the rear handle, hotspot 2 off;
// takeWidowmakerGrips). 51: the Widowmaker's muzzle (slot 34) on its top barrel's front (its barrels turn as a
// Gatling's, vr_adweapons.cpp; it was their middle, 44 0 6.8), where the config still held the old one, and its muzzle
// offsets none where it held the super shotgun's (takeWidowmakerMuzzle). 52: the AD fury's sword's, hunter ogre's
// hammer's and mace's (slots 40, 44, 45) poses and grips his (takeAdMeleeTuning). 53: his Widowmaker's kick and flash
// (slot 34) and AD swords' poses and grips (slots 40-43; takeAdTuning53). A first start (no saved config) takes this
// version as it is: its settings are these defaults (markCurrent). 55: the Widowmaker's (slot 34) weight and balance
// point and its readout's place (his config of 2026-10-19): taken where the config still holds the old defaults (mass
// 6, balance 22, readout y -0.85, z 0.4). 56: the shotgun's (slot 1) first hotspot 9.66, -0.67 (his config of
// 2026-10-19; was 9.6656, -0.7315). 57: the justice knight's and judicator's swords (indices 48-49) his
// (takeMonsterSwords57). 58: the flail's handle smaller (index 50; takeFlailHandle58). 59: his blade shapes (the
// shotgun's, the AD fury's sword's, the AD mace's: indices 1, 40, 45; the sword's tip) and the axe's head box corners
// where the config still holds the zeros of before they shipped (takeBladeShapes59). 60: the shotgun's (slot 1) blade
// tip his as its own Blade Tip (shipped): a config whose Muzzle offset still holds the tip he dragged there (-0.2229
// 0.2441 0.4977, which also moved its shots) gets the shipped muzzle back (takeShotgunTip60). 63: the Widowmaker's
// (slot 34) ammo readout and button on its hand-made model's receiver top (z 11.4, was 10;
// Misc/quakevr/models_src/widowmaker), where the config still holds the old anchors (takeWidowmakerArt63). 65: the
// Widowmaker's (slot 34) tracer colour (54 had put it on the plasma gun's, 35: undone) and stock pitch his
// (takeWidowmaker65). 66: the AD death guard's sword (slot 43) the death knight's (41) values as its own, inheriting
// none (takeGuardSword66). 67: the flare gun's slot (37) at its defaults (takeFlareGun67). 68: the heavy revolver's
// slot (38) at its defaults (takeRevolver68). 69: his config of 2026-10-26: the Widowmaker's (slot 34) readout place
// and the nail pistol's (36) cup hotspot (takeHis69). 70: the Widowmaker's (slot 34) cup, hotspot 1, aims by both hands
// (Two-Handed Aim, hs1_aim2h: his notes 2026-10-26) where the config holds the old 0 (takeWidowmakerCupAim70). 71: the
// heavy revolver's (slot 38) longer barrel: its muzzle, length, balance and mass (takeRevolverBarrel71). 72: his flare
// gun and heavy revolver (slots 37, 38): grip poses, cup hotspots, the revolver's Two-Handed (takeHis72). 73: Quake's
// guns' programmatic recoil, where a full config still holds the old "off" (takeRecoil73). 74: the recoil in cm,
// degrees and seconds, the old multipliers converted (takeRecoilUnits74). 75: the Thunderbolt's plasma model's new
// name, v_light_plasma.mdl, for a config's old slot ID (takeLightPlasma75). 76: the grenade launcher's ammo screen
// housings (slots 5, 13): the glass leans with the plate (takeGlHousing76). 77: the multi-rocket model's ammo screen
// housing (slot 14): the glass at the rocket launcher's lean (takeMultiRocketHousing77). 78: the lava super nailgun's
// ammo screen housing (slot 12): the glass in the wedge, slot 4's place (takeLavaSngHousing78). 79: one model per gun
// (vr_gunvariants.inc): the gun variants' slots (11, 12, 14, 15) only his differences, the rest their gun's; a config's
// values still those they shipped with to the new defaults (takeGunVariants79). 80: the dagger as a bayonet mounted in
// its frame (blade forward, guard across): a config's own att2 mounts converted, the blade kept, its guard level
// (takeDaggerFrame80). 81: every attachment hangs from the gun's mount (mountoffs: mnt_* the mount on the gun,
// att1_*/att2_* from it past the global vr_attach_<kind>_* offsets): a config's own values converted, a moved mount
// taking its bayonet and dagger along (takeMountOffsets81). 82: the nail pistol's lava look in slot 39, its ammo button
// shown on its inner side (takeNailPistolLava82). 83: the rocket soldier's launcher its own slot (58), its own model;
// slot 27 the grenade and plasma soldiers' guns alone (takeRocketSlot83). 84: the grenade soldier's launcher its own
// slot (59), its own model; slot 27 the plasma soldier's gun alone (takeGrenadeSlot84). 85: the rocket launcher's deep
// magazine moved its model's points, slot 58's anchors and bayonet mount with them (takeRocketMagazine85).
// 86: the grenade launcher's longer, thinner barrel, slot 59's muzzle and bayonet mount with it (takeGrenadeBarrel86).
constexpr int settingsVersion = 87;

// The AD melee weapons' tips (slots 40-44) before 49.
constexpr const char* oldAdMeleeTips[] = {"41.5783 -0.0077 82.5216",
                                          "35.5648 -0.2178 93.7809",
                                          "34.8005 -0.1473 91.7639",
                                          "35.565 -0.2178 93.7812",
                                          "18.6015 -0.0368 92.3618"};

[[nodiscard]] constexpr int uninheritedIndex(int slot)
{
    for (int i = 0; i < numUninherited; i++)
    {
        if (uninherited[i].slot == slot)
        {
            return i;
        }
    }
    return -1;
}

// Their defaults that were their own then (vr_weapons.inc QVR_WEAPON_OWN until 48): never the parent's.
struct SlotKey
{
    int slot;
    Key key;
};
constexpr SlotKey ownBefore48[] =
    {{34, Key::Hotspot1Type},
     {34, Key::Hotspot1X},
     {34, Key::Hotspot1Y},
     {34, Key::Hotspot1Z},
     // clang-format off
    {34, Key::Hotspot1Pitch}, {34, Key::Hotspot1Yaw}, {34, Key::Hotspot1Roll}, {34, Key::Mass}, {34, Key::Balance},
    {34, Key::Span}, {35, Key::WpnButtonMode},
    {35, Key::Flash}, {35, Key::FlashSize}};
// clang-format on

[[nodiscard]] bool ownBefore(int slot, Key key)
{
    for (const SlotKey& sk : ownBefore48)
    {
        if (sk.slot == slot && sk.key == key)
        {
            return true;
        }
    }
    return false;
}

// A slot's keys whose default changed, with the default before: a config still holding that one takes the new.
struct OldValue
{
    int   slot;
    Key   key;
    float value;
};
constexpr OldValue changedIn48[] = {
    // The plain axe: the Shadow Axe's size adweapons2 had put on its slot.
    {0, Key::Scale, 0.36f},
    {0, Key::OffsetY, 0.84f},
    {0, Key::OffsetZ, -0.6f},
    // The AD crossbow: the defaults before his tweaks.
    // clang-format off
    {32, Key::Pitch, 3.801594f}, {32, Key::Roll, 3.026701f}, {32, Key::Yaw, -7.244246f}, {32, Key::ShotPitch, 7.f},
    {32, Key::ShotYaw, 0.f}, {32, Key::Mass, 6.f}, {32, Key::Balance, 25.f},
    {32, Key::Flash, 1.f}, {32, Key::StockPitch, 0.f}, {32, Key::TorchForward, 0.f}};
// clang-format on

// A reload key (the named values' keys, vr_weaponvalues.inc: each gun's load point, magazine, well and magazine grip).
// As when they were cvars of their own, the slot's whole-slot steps leave them: no reset of the slot (a migration step,
// the menu's reset), no inheriting.
[[nodiscard]] bool reloadKey(Key key)
{
    return key >= Key::ReloadPortX && key <= Key::ReloadHoldCurlPinky;
}

void resetSlot(int slot)
{
    for (int key = 0; key < numKeys; key++)
    {
        if (reloadKey(static_cast<Key>(key)))
        {
            continue;
        }
        cvar_t& var = cvarAt(slot, static_cast<Key>(key));
        Cvar_SetQuick(&var, var.default_string);
    }
    config.oldRecoil[slot] = oldRecoilDefault(slot); // (the recoil keys before 74: a step before it resetting the slot)
}

// Every anchor of the config that is not a point (vr_wofs_version < 41: a vertex index in the old strip order of the
// slot's model) to the slot's default, which is that vertex's point (the defaults were converted exactly: the same place
// in every pose). A player's own index (no menu sets one; it named a vertex of 1.0's model files) gets the default too.
void convertAnchors()
{
    int converted = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        for (int k = 0; k < static_cast<int>(Key::Count); k++)
        {
            const Key key = static_cast<Key>(k);
            if (!anchorKey(key))
            {
                continue;
            }
            cvar_t& var = cvarAt(slot, key);
            if (!anchor::isAnchor(var.string))
            {
                Cvar_SetQuick(&var, var.default_string);
                converted++;
            }
        }
    }
    Con_DPrintf("Weapon settings: %d anchor indices replaced by their points\n", converted);
}

// The toolgun's muzzle on its lens's middle (42): where the config still held the old point.
void takeToolgunMuzzle()
{
    cvar_t& var = cvarAt(26, Key::MuzzleAnchor);
    if (!ZA_STRCMP(var.string, "15.0245 -0.6162 5.3987"))
    {
        Cvar_SetQuick(&var, var.default_string);
    }
}

// AD support: the AD soldiers' guns (43; unused placeholders before; 45: made from our burst rifle, vr_adgunart.cpp).
void takeAdGuns()
{
    for (int slot = 27; slot <= 31; slot++)
    {
        resetSlot(slot);
    }
}

// AD support: the AD crossbow's slot (44) to its defaults, on the model turned to face +x.
void takeAdCrossbow()
{
    resetSlot(32);
}

// AD support: the hammer's and the mace's balance (46), where the config holds the old default.
void takeAdHeavyBalance()
{
    for (int slot = 44; slot <= 45; slot++)
    {
        cvar_t& var = cvarAt(slot, Key::Balance);
        if (var.value == 15.f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// AD support: the Widowmaker's and the Plasma Gun's slots (47) to their defaults, on the remade models.
void takeAdUpgrades()
{
    resetSlot(34);
    resetSlot(35);
}

// AD support (48): the AD weapons inherit no more. A slot still inheriting its old parent takes each value it took from
// it (the parent's, where its own was the old placeholder default), then inherits nothing; one the player made stop
// inheriting, or inherit another, keeps its values. Then the plain axe's and the crossbow's changed defaults, where the
// config holds the old ones. (The parents first: the Shadow Axe takes the axe's slot's size before the axe gets back its own.)
void takeUninherited()
{
    for (int i = 0; i < numUninherited; i++)
    {
        const Uninherited& u       = uninherited[i];
        cvar_t&            inherit = cvarAt(u.slot, Key::InheritFrom);
        if (static_cast<int>(inherit.value) - 1 != u.from)
        {
            continue;
        }
        int taken = 0;
        for (int k = 0; k < numKeys; k++)
        {
            const Key   key = static_cast<Key>(k);
            cvar_t&     var = cvarAt(u.slot, key);
            const char* old = config.oldDefaults[i * numKeys + k];
            if (!inheritable(key) || ownBefore(u.slot, key) || !old || ZA_STRCMP(var.string, old) != 0)
            {
                continue;
            }
            Cvar_SetQuick(&var, cvarAt(ownerSlot(u.from, key), key).string);
            taken++;
        }
        // The old recoil keys of then (on, strength, time; retired at 74: oldRecoil), but the plasma gun's, its own.
        for (float OldRecoil::* field : {&OldRecoil::on, &OldRecoil::strength, &OldRecoil::time})
        {
            if (u.slot != 35 && config.oldRecoil[u.slot].*field == OldRecoil{}.*field)
            {
                config.oldRecoil[u.slot].*field = config.oldRecoil[u.from].*field;
                taken++;
            }
        }
        Cvar_SetQuick(&inherit, inherit.default_string);
        Con_DPrintf("Weapon settings: slot %d took %d values it inherited from slot %d\n", u.slot, taken, u.from);
    }
    for (const OldValue& o : changedIn48)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-5f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
    takeOldRecoil(32, &OldRecoil::strength, 0.5f); // (the crossbow's, as changedIn48's)
    takeOldRecoil(32, &OldRecoil::time, 0.15f);
}

// AD support: the AD melee weapons' tips (49) on their models made anew, where the config holds the old tip.
void takeAdMeleeTips()
{
    for (int slot = 40; slot <= 44; slot++)
    {
        cvar_t& var = cvarAt(slot, Key::MuzzleAnchor);
        if (!ZA_STRCMP(var.string, oldAdMeleeTips[slot - 40]))
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// AD support: the Widowmaker's grips (50): his hotspot 1 (a cup round the rear handle) and hotspot 2 off, where the
// config still holds the defaults before (hotspot 1 the front handle's grip; hotspot 2 the super shotgun's cup, or the
// super shotgun's own hotspot 2 that 48 gave it). Hotspot 1 as a whole: only a config holding all of the old one.
constexpr OldValue widowmakerGrip1Before50[] =
    {{34, Key::Hotspot1Type, 1.f},
     {34, Key::Hotspot1X, 6.78f},
     {34, Key::Hotspot1Y, -2.4406f},
     {34, Key::Hotspot1Z, -0.6209f},
     {34, Key::Hotspot1Pitch, 7.f},
     {34, Key::Hotspot1Yaw, 0.f},
     {34, Key::Hotspot1Roll, 0.f}};

void takeWidowmakerGrips()
{
    bool old1 = true;
    for (const OldValue& o : widowmakerGrip1Before50)
    {
        old1 = old1 && ZA_MATH_FABSF(cvarAt(o.slot, o.key).value - o.value) < 1e-4f;
    }
    if (old1)
    {
        for (const OldValue& o : widowmakerGrip1Before50)
        {
            cvar_t& var = cvarAt(o.slot, o.key);
            Cvar_SetQuick(&var, var.default_string);
        }
    }
    cvar_t& hs2 = cvarAt(34, Key::Hotspot2Type);
    if (hs2.value == 3.f || hs2.value == cvarAt(2, Key::Hotspot2Type).value)
    {
        Cvar_SetQuick(&hs2, hs2.default_string);
    }
}

// AD support: the author's fury's sword, hunter ogre's hammer and mace (52; his config of 2026-10-19): their poses,
// grips, thumbs and fit, each value where the config still holds the default before.
constexpr OldValue adMeleeBefore52[] =
    {{40, Key::Hotspot1Pitch, 0.f},
     {40, Key::Hotspot1Roll, 0.f},
     // clang-format off
    {40, Key::Hotspot1X, -3.2833f}, {40, Key::Hotspot1Y, 1.598f}, {40, Key::Hotspot1Yaw, 0.f}, {40, Key::Hotspot1Z, -8.6794f},
    {40, Key::Hotspot2Type, 2.f}, {40, Key::Hotspot2X, 0.7f}, {40, Key::Pitch, 0.f}, {40, Key::Roll, 0.f},
    {40, Key::OffsetX, 2.004f}, {40, Key::OffsetY, 2.253f}, {40, Key::Yaw, 0.79998f}, {40, Key::OffsetZ, 8.628f},
    {44, Key::FingerThumbBias, 0.f}, {44, Key::FingerThumbX, 0.f}, {44, Key::FingerThumbY, 0.f}, {44, Key::FingerThumbZ, 0.f},
    {44, Key::Hotspot1Overlap, 0.3f}, {44, Key::Hotspot1Pitch, 0.f}, {44, Key::Hotspot1Roll, 0.f},
    {44, Key::Hotspot1X, -5.1633f}, {44, Key::Hotspot1Y, 1.684f}, {44, Key::Hotspot1Yaw, 0.f}, {44, Key::Hotspot1Z, -13.6382f},
    {44, Key::Hotspot2Type, 2.f}, {44, Key::GripOverlap, 0.3f}, {44, Key::Pitch, 0.f}, {44, Key::Roll, 0.f},
    {44, Key::OffsetX, 2.004f}, {44, Key::OffsetY, 2.253f}, {44, Key::Yaw, 0.79998f}, {44, Key::OffsetZ, 8.628f},
    {45, Key::FingerThumbBias, 0.f}, {45, Key::FingerThumbY, 0.f}, {45, Key::Hotspot1Overlap, 0.3f},
    {45, Key::Hotspot1Pitch, 0.f}, {45, Key::Hotspot1Roll, 0.f}, {45, Key::Hotspot1X, -5.1633f}, {45, Key::Hotspot1Y, 1.684f},
    {45, Key::Hotspot1Yaw, 0.f}, {45, Key::Hotspot1Z, -13.6382f}, {45, Key::Hotspot2Type, 2.f}, {45, Key::GripOverlap, 0.3f},
    {45, Key::Pitch, 0.f}, {45, Key::Roll, 0.f}, {45, Key::OffsetX, 2.004f}, {45, Key::OffsetY, 2.253f},
    {45, Key::Yaw, 0.79998f}, {45, Key::OffsetZ, 8.628f}};
// clang-format on

void takeAdMeleeTuning()
{
    int taken = 0;
    for (const OldValue& o : adMeleeBefore52)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    Con_DPrintf("Weapon settings: the AD melee weapons took %d of the author's values\n", taken);
}

// AD support: the Widowmaker's muzzle on its top barrel's front (51), where the config holds the barrels' middle, and no
// muzzle offset where it holds the super shotgun's (0.5 0.35 -0.7, inherited until 48: they put the shot 0.6 off it).
constexpr OldValue widowmakerMuzzleOffsetsBefore51[] =
    {{34, Key::MuzzleOffsetX, 0.499997f}, {34, Key::MuzzleOffsetY, 0.35f}, {34, Key::MuzzleOffsetZ, -0.7f}};

void takeWidowmakerMuzzle()
{
    cvar_t& var = cvarAt(34, Key::MuzzleAnchor);
    if (!ZA_STRCMP(var.string, "44 0 6.8"))
    {
        Cvar_SetQuick(&var, var.default_string);
    }
    bool old = true;
    for (const OldValue& o : widowmakerMuzzleOffsetsBefore51)
    {
        old = old && ZA_MATH_FABSF(cvarAt(o.slot, o.key).value - o.value) < 1e-4f;
    }
    for (const OldValue& o : widowmakerMuzzleOffsetsBefore51)
    {
        if (old)
        {
            cvar_t& offset = cvarAt(o.slot, o.key);
            Cvar_SetQuick(&offset, offset.default_string);
        }
    }
}

// AD support: his tuning of 2026-10-19 (53): the Widowmaker's kick and muzzle flash (slot 34: on, the kick 1.405), and
// the AD swords' poses and grips (slots 40-43: the fury's, the death knight's, the zombie knight's and the death
// guard's; the death guard's sword the death knight's, which it inherited in his config), each value where the config
// still holds the default before.
constexpr OldValue adTuningBefore53[] =
    {{34, Key::Flash, 0.f},
     // clang-format off
    {40, Key::FingerIndexBias, 0.f}, {40, Key::FingerThumbBias, 0.f}, {40, Key::GripOverlap, 0.3f}, {40, Key::Pitch, 14.712841f},
    {40, Key::Roll, -1.272115f}, {40, Key::OffsetX, 4.76676f}, {40, Key::OffsetY, 0.988259f}, {40, Key::Yaw, -2.909016f},
    {40, Key::OffsetZ, 5.517184f}, {41, Key::Hotspot1Pitch, 0.f}, {41, Key::Hotspot1Roll, 0.f}, {41, Key::Hotspot1X, -2.8225f},
    {41, Key::Hotspot1Y, 1.5769f}, {41, Key::Hotspot1Yaw, 0.f}, {41, Key::Hotspot1Z, -7.464f}, {41, Key::Pitch, 0.f},
    {41, Key::Roll, 0.f}, {41, Key::OffsetX, 2.004f}, {41, Key::OffsetY, 2.253f}, {41, Key::Yaw, 0.79998f},
    {41, Key::OffsetZ, 8.628f}, {42, Key::Hotspot1Pitch, 0.f}, {42, Key::Hotspot1Roll, 0.f}, {42, Key::Hotspot1X, -2.3617f},
    {42, Key::Hotspot1Y, 1.5558f}, {42, Key::Hotspot1Yaw, 0.f}, {42, Key::Hotspot1Z, -6.2485f}, {42, Key::Hotspot2X, 0.7f},
    {42, Key::Pitch, 0.f}, {42, Key::Roll, 0.f}, {42, Key::OffsetX, 2.004f}, {42, Key::OffsetY, 2.253f},
    {42, Key::Yaw, 0.79998f}, {42, Key::OffsetZ, 8.628f}, {43, Key::Hotspot1Pitch, 0.f}, {43, Key::Hotspot1Roll, 0.f},
    {43, Key::Hotspot1X, -2.8225f}, {43, Key::Hotspot1Y, 1.5769f}, {43, Key::Hotspot1Yaw, 0.f}, {43, Key::Hotspot1Z, -7.464f},
    {43, Key::Pitch, 0.f}, {43, Key::Roll, 0.f}, {43, Key::OffsetX, 2.004f}, {43, Key::OffsetY, 2.253f},
    {43, Key::Yaw, 0.79998f}, {43, Key::OffsetZ, 8.628f}};
// clang-format on

void takeAdTuning53()
{
    int taken = 0;
    for (const OldValue& o : adTuningBefore53)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    takeOldRecoil(34, &OldRecoil::on, 0.f); // (its recoil on, at 1.405: retired keys since 74)
    takeOldRecoil(34, &OldRecoil::strength, 1.f);
    Con_DPrintf("Weapon settings: the Widowmaker and the AD swords took %d of the author's values\n", taken);
}

// 54: the tracer in its own colour on the Widowmaker (his config of 2026-10-19; vr_wofs_fx_tr_owncol_35, index 34): taken
// where the config still holds the old default, 0. (Until 65 this step took index 35, the plasma gun: takeWidowmaker65.)
void takeTracerOwnColour54()
{
    cvar_t& var = cvarAt(34, Key::TracerOwnColour);
    if (ZA_MATH_FABSF(var.value) < 1e-4f)
    {
        Cvar_SetQuick(&var, var.default_string);
    }
}

void takeWidowmakerTuning55()
{
    constexpr OldValue old[] =
        {{34, Key::Mass, 6.f}, {34, Key::Balance, 22.f}, {34, Key::WpnTextY, -0.85f}, {34, Key::WpnTextZ, 0.4f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

void takeShotgunHotspot56()
{
    constexpr OldValue old[] = {{1, Key::Hotspot1X, 9.6656f}, {1, Key::Hotspot1Y, -0.7315f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// 57: his monster swords (his config of 2026-10-23, vrfiringrange_2026-10-23_17-40-11): the justice knight's sword
// (Weapon Offsets slot 49, index 48) its grip, weight and balance point; the judicator's (slot 50, index 49) its
// weight, balance point and spring sag, its second hand's grip at the handle (hotspot 2 X 0). Taken where the config
// still holds the swords4 defaults.
void takeMonsterSwords57()
{
    constexpr OldValue old[] =
        {{48, Key::Hotspot1X, -5.713772f},
         {48, Key::Hotspot1Y, 0.203918f},
         // clang-format off
        {48, Key::Hotspot1Z, -8.120815f}, {48, Key::Hotspot1Pitch, 6.122126f}, {48, Key::Hotspot1Roll, 3.97255f},
        {48, Key::Hotspot1Yaw, 13.860517f}, {48, Key::Mass, 6.f}, {48, Key::Balance, 18.f}, {49, Key::Hotspot2X, 0.7f},
        {49, Key::Mass, 8.f}, {49, Key::Balance, 22.f}, {49, Key::SpringSag, 1.f}};
    // clang-format on
    int taken = 0;
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    Con_DPrintf("Weapon settings: the monster swords took %d of the author's values\n", taken);
}

// 58: the death sergeant's flail's handle drawn smaller (Weapon Offsets slot 51, index 50; the author's note
// vrfiringrange_2026-10-23_17-33-56): Scale 0.34 -> 0.255, its offsets moved so that the grip stays in the hand (a
// slot's Scale scales the model about its box's corner: swords4's rule). Taken where the config holds the old values.
void takeFlailHandle58()
{
    constexpr OldValue old[] =
        {{50, Key::Scale, 0.34f}, {50, Key::OffsetX, 1.79f}, {50, Key::OffsetY, 3.886f}, {50, Key::OffsetZ, 4.70f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// 59: his blade shapes (his config of 2026-10-24, edited with Edit Blade Shape; archive/ROUND22.md, "His blade shapes
// and fist line as defaults"; the rows from Misc/quakevr/blade_defaults.py): each key taken where the config still
// holds its old default. And the axe's head box corners (index 0; the Head Box On seed, shipped without a migration
// while the config kept 0 for each): taken where all six are still 0.
void takeBladeShapes59()
{
    constexpr OldValue old[] =
        {{1, Key::BladeWidth, 1.f},
         {40, Key::BladeNear, -1.f},
         {40, Key::BladeWidth, 1.f},
         {40, Key::BladeSpine, 0.f},
         // clang-format off
        {40, Key::BladeSpine1Off, 0.f}, {40, Key::BladeSpine1Side, 0.f}, {40, Key::BladeSpine2Off, 0.f},
        {40, Key::BladeSpine2Side, 0.f}, {40, Key::BladeSpine3Off, 0.f}, {40, Key::BladeSpine3Side, 0.f},
        {40, Key::BladeSpine4Off, 0.f}, {40, Key::BladeSpine4Side, 0.f}, {40, Key::BladeSpine5Off, 0.f},
        {40, Key::BladeSpine5Side, 0.f}, {40, Key::MuzzleOffsetX, 0.f}, {40, Key::MuzzleOffsetY, 0.f},
        {40, Key::MuzzleOffsetZ, 0.f}, {45, Key::BladeNear, -1.f}, {45, Key::BladeWidth, 1.f}, {45, Key::BladeHead, 0.f},
        {45, Key::BladeHeadLoX, 0.f}, {45, Key::BladeHeadLoY, 0.f}, {45, Key::BladeHeadLoZ, 0.f},
        {45, Key::BladeHeadHiX, 0.f}, {45, Key::BladeHeadHiY, 0.f}, {45, Key::BladeHeadHiZ, 0.f}};
    // clang-format on
    int taken = 0;
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    constexpr Key axeBox[] =
        {Key::BladeHeadLoX, Key::BladeHeadLoY, Key::BladeHeadLoZ, Key::BladeHeadHiX, Key::BladeHeadHiY, Key::BladeHeadHiZ};
    bool zero = true;
    for (const Key key : axeBox)
    {
        zero = zero && ZA_MATH_FABSF(cvarAt(0, key).value) < 1e-4f;
    }
    if (zero)
    {
        for (const Key key : axeBox)
        {
            cvar_t& var = cvarAt(0, key);
            Cvar_SetQuick(&var, var.default_string);
        }
    }
    Con_DPrintf("Weapon settings: the blade shapes took %d of the author's values%s\n",
                taken,
                zero ? ", the axe its head box" : "");
}

// 60: his shotgun bash tip, dragged in Edit Blade Shape before a gun's tip had keys of its own, moved its Muzzle offset
// (where its shots start). It ships as Blade Tip (vr_weapons.inc, the same line in the hand's frame); a config still
// holding his muzzle gets the shipped one back, so the line is his once and the shots start where they did.
void takeShotgunTip60()
{
    constexpr OldValue his[] = {{1, Key::MuzzleOffsetX, -0.2229f},
                                {1, Key::MuzzleOffsetY, 0.2441f},
                                {1, Key::MuzzleOffsetZ, 0.4977f}};
    bool               all   = true;
    for (const OldValue& o : his)
    {
        all = all && ZA_MATH_FABSF(cvarAt(o.slot, o.key).value - o.value) < 1e-4f;
    }
    if (all)
    {
        for (const OldValue& o : his)
        {
            cvar_t& var = cvarAt(o.slot, o.key);
            Cvar_SetQuick(&var, var.default_string);
        }
        Con_DPrintf("Weapon settings: the shotgun's muzzle back to its own, its bash tip its Blade Tip\n");
    }
}

// The nail pistol's slot (61; unused before: a config archived its keys at the empty slot's defaults).
void takeNailPistol61()
{
    resetSlot(36);
}

// 62: the nail pistol's grip, sights and holsters (vr_weapons.inc, slot 36): a config still holding a key at 61's
// default takes the new one; a key tuned since stays.
void takeNailPistolGrip62()
{
    constexpr OldValue old[] =
        {{36, Key::OffsetY, 0.f},
         {36, Key::OffsetZ, 0.f},
         {36, Key::Pitch, 0.f},
         // clang-format off
        {36, Key::ShotPitch, 0.f}, {36, Key::HipHolsterX, 0.2f}, {36, Key::HipHolsterY, 1.6f}, {36, Key::HipHolsterZ, -1.7f},
        {36, Key::HipHolsterYaw, 2.f}, {36, Key::UpperHolsterX, 2.5f}, {36, Key::UpperHolsterY, 3.f},
        {36, Key::UpperHolsterZ, -4.f}, {36, Key::UpperHolsterYaw, 25.f}, {36, Key::UpperHolsterRoll, 15.f}};
    // clang-format on
    int taken = 0;
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    Con_DPrintf("Weapon settings: the nail pistol took %d of its new grip, sight and holster values\n", taken);
}

// 64: the nail pistol's grip is his tuned one (vr_weapons.inc, slot 36: Pitch -6.85, Offset X -0.18, Y 0.57, Z -1.05):
// a config still holding a key at 62's default takes the new one; a key set otherwise stays.
void takeNailPistolHis64()
{
    constexpr OldValue old[] =
        {{36, Key::Pitch, -7.f}, {36, Key::OffsetX, 0.f}, {36, Key::OffsetY, 0.6f}, {36, Key::OffsetZ, -1.2f}};
    int taken = 0;
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    Con_DPrintf("Weapon settings: the nail pistol took %d of his grip values\n", taken);
}

// 63: the Widowmaker's readout and button anchors on its hand-made model's receiver top (vr_weapons.inc slot 34: 11.4
// tall there; the model made from AD's 10.4): a config still holding the old anchors takes the new ones.
void takeWidowmakerArt63()
{
    for (const Key key : {Key::WpnTextAnchor, Key::WpnButtonAnchor})
    {
        cvar_t& var = cvarAt(34, key);
        if (!ZA_STRCMP(var.string, "12 0.85 10"))
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// 65: the Widowmaker (index 34) its tracer in its own colour, as 54 meant, and his stock pitch 5.95 (his config of
// 2026-10-25), each taken where the config still holds the old default, 0. And a config that ran the old 54 (saved at 54
// or later) has the plasma gun's (index 35) own colour at the 1 that 54 shipped there by mistake: back to 0 (its default
// again). A 1 there is only the mistake's: before 54 its default was 0, and 54 took only a 0, so a 1 a player set before
// 54 is the same 1 (it does nothing: the plasma gun fires no hitscan). A config older than 54 runs the fixed 54 instead.
void takeWidowmaker65()
{
    int taken = 0;
    for (const Key key : {Key::TracerOwnColour, Key::StockPitch})
    {
        cvar_t& var = cvarAt(34, key);
        if (ZA_MATH_FABSF(var.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    cvar_t&    plasma = cvarAt(35, Key::TracerOwnColour);
    const bool undone = config.migratedFrom >= 54.f && ZA_MATH_FABSF(plasma.value - 1.f) < 1e-4f;
    if (undone)
    {
        Cvar_SetQuick(&plasma, plasma.default_string);
    }
    Con_DPrintf("Weapon settings: the Widowmaker took %d of his values%s\n",
                taken,
                undone ? ", the plasma gun its tracer colour back" : "");
}

// 66: the AD death guard's sword (slot 43) has the death knight's sword's (slot 41) values as its own defaults
// (approved 2026-10-25): of them only its Heft differed (0.3, now 0.35). A config whose slot 43 inherits slot 41 (the
// author's did: Inherit From 42 in the menu) takes, for each value still at its default, what it showed (the death
// knight's sword's, as that config has it), then inherits nothing: it looks as before. Any other config's Heft still at
// 0.3 takes the new default.
void takeGuardSword66()
{
    constexpr int guard = 43, knight = 41;
    cvar_t&       inherit = cvarAt(guard, Key::InheritFrom);
    cvar_t&       heft    = cvarAt(guard, Key::Heft);
    if (static_cast<int>(inherit.value) - 1 != knight)
    {
        if (!ZA_STRCMP(heft.string, "0.3"))
        {
            Cvar_SetQuick(&heft, heft.default_string);
        }
        return;
    }
    int taken = 0;
    for (int k = 0; k < numKeys; k++)
    {
        const Key   key = static_cast<Key>(k);
        cvar_t&     var = cvarAt(guard, key);
        const char* old = key == Key::Heft ? "0.3" : var.default_string; // (the defaults before 66)
        if (!inheritable(key) || ZA_STRCMP(var.string, old) != 0)
        {
            continue; // its own value: it showed that
        }
        const cvar_t& shown = cvarAt(ownerSlot(knight, key), key);
        if (ZA_STRCMP(var.string, shown.string) != 0)
        {
            Cvar_SetQuick(&var, shown.string);
            taken++;
        }
    }
    Cvar_SetQuick(&inherit, inherit.default_string);
    Con_DPrintf("Weapon settings: the death guard's sword took %d values from the death knight's, inherits no more\n",
                taken);
}

// The flare gun's slot (67; unused before: a config archived its keys at the empty slot's defaults).
void takeFlareGun67()
{
    resetSlot(37);
}

// The heavy revolver's slot (68; unused before: a config archived its keys at the empty slot's defaults).
void takeRevolver68()
{
    resetSlot(38);
}

// 69: his config of 2026-10-26 (approved): the Widowmaker's (index 34) readout pitch, x and z (66.5, -4.6, 0.375 ->
// 38.8, -6.59, -0.245), each taken where the config still holds the old one; the nail pistol's (index 36) hotspot 1 a
// cup, all of its keys taken where its type is still None (0): an off hotspot's other keys do nothing, so they are not
// a player's choice, and a hotspot a player set up stays his.
void takeHis69()
{
    constexpr OldValue old[] = {{34, Key::WpnTextPitch, 66.5f}, {34, Key::WpnTextX, -4.6f}, {34, Key::WpnTextZ, 0.375f}};
    int taken = 0;
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    const bool cup = ZA_MATH_FABSF(cvarAt(36, Key::Hotspot1Type).value) < 1e-4f;
    if (cup)
    {
        for (const Key key :
             {Key::Hotspot1Type,
              Key::Hotspot1X,
              Key::Hotspot1Y,
              Key::Hotspot1Z,
              Key::Hotspot1Pitch,
              Key::Hotspot1Yaw,
              Key::Hotspot1Roll,
              Key::Hotspot1Overlap})
        {
            cvar_t& var = cvarAt(36, key);
            Cvar_SetQuick(&var, var.default_string);
        }
    }
    Con_DPrintf("Weapon settings: the Widowmaker's readout took %d of his values%s\n",
                taken,
                cup ? ", the nail pistol his cup grip" : "");
}

// The Widowmaker's cup aiming by both hands (70; the key is new: a config before it holds nothing, or the 0 every slot
// had while the key was being made).
void takeWidowmakerCupAim70()
{
    cvar_t& var = cvarAt(34, Key::Hotspot1CupAim);
    if (!ZA_STRCMP(var.string, "0"))
    {
        Cvar_SetQuick(&var, var.default_string);
    }
}

// 71: the heavy revolver's (index 38) barrel 1.5 times as long (Misc/quakevr/models_src/revolver): its muzzle at the
// new bore's mouth, its length, balance and mass with it, each taken where the config still holds the old default.
void takeRevolverBarrel71()
{
    cvar_t& muzzle = cvarAt(38, Key::MuzzleAnchor);
    if (!ZA_STRCMP(muzzle.string, "16.964 0 7.058"))
    {
        Cvar_SetQuick(&muzzle, muzzle.default_string);
    }
    constexpr OldValue old[] = {{38, Key::Span, 29.f}, {38, Key::Balance, 10.f}, {38, Key::Mass, 1.4f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// 72: his config of 2026-10-27 (NOTES.md vrragtriggers_2026-10-27_02-01-22: "make all of them the new defaults"): the
// flare gun's and the heavy revolver's (indices 37, 38) grip poses (Pitch, Roll, Yaw, Offset X..Z) and the revolver's
// Two-Handed (Allowed, No Stock), each taken where the config still holds the old default; their hotspot 1 a cup, all
// of its keys taken where its type is still None (0), as takeHis69's.
void takeHis72()
{
    constexpr OldValue old[] =
        {{37, Key::Pitch, -6.85f},
         {37, Key::Roll, 0.f},
         {37, Key::Yaw, 0.f},
         // clang-format off
        {37, Key::OffsetX, -0.25f}, {37, Key::OffsetY, 0.57f}, {37, Key::OffsetZ, 0.3f}, {38, Key::Pitch, -6.85f},
        {38, Key::Roll, 0.f}, {38, Key::Yaw, 0.f}, {38, Key::OffsetX, -0.18f}, {38, Key::OffsetY, 0.57f},
        {38, Key::OffsetZ, -1.05f}, {38, Key::TwoHMode, 0.f}};
    // clang-format on
    int taken = 0;
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    int cups = 0;
    for (const int slot : {37, 38})
    {
        if (ZA_MATH_FABSF(cvarAt(slot, Key::Hotspot1Type).value) >= 1e-4f)
        {
            continue; // (a hotspot a player set up stays his)
        }
        for (const Key key :
             {Key::Hotspot1Type,
              Key::Hotspot1X,
              Key::Hotspot1Y,
              Key::Hotspot1Z,
              Key::Hotspot1Pitch,
              Key::Hotspot1Yaw,
              Key::Hotspot1Roll,
              Key::Hotspot1Overlap})
        {
            cvar_t& var = cvarAt(slot, key);
            Cvar_SetQuick(&var, var.default_string);
        }
        cups++;
    }
    Con_DPrintf("Weapon settings: the flare gun and the revolver took %d of his values, %d cup grips\n", taken, cups);
}

// 73: Quake's and the mission packs' guns (slots 1-7, 9-15) recoil by the programmatic recoil, their models' own kick taken
// out (vr_kickcancel.cpp). A full config (written before configVersion 218: every slot's line, the author's of
// 2026-10-29 too) holds the old defaults as if chosen, which would leave those guns with no kick at all: where a slot's
// Recoil is still the old 0, it and its Strength, Kick Back, Muzzle Rise and Time still at their old defaults (1, 1, 1,
// 0.15 s) take the new ones. A slot whose recoil was turned on (his nailguns' and laser cannon's) is left as it is. (A
// sparse config has no such line: it already has the new defaults, and nothing here matches.)
void takeRecoil73()
{
    constexpr int slotsTaken[] = {1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 13, 14, 15};
    int           taken        = 0;
    for (const int slot : slotsTaken)
    {
        if (ZA_MATH_FABSF(config.oldRecoil[slot].on) >= 1e-4f)
        {
            continue; // (turned on already: the player's)
        }
        config.oldRecoil[slot].on = oldRecoilDefault(slot).on;
        takeOldRecoil(slot, &OldRecoil::strength, 1.f);
        takeOldRecoil(slot, &OldRecoil::kick, 1.f);
        takeOldRecoil(slot, &OldRecoil::rise, 1.f);
        takeOldRecoil(slot, &OldRecoil::time, 0.15f);
        taken++;
    }
    Con_DPrintf("Weapon settings: %d guns took the programmatic recoil (their models' kick taken out)\n", taken);
}

// Slot `slot`'s `key` to `value`: its default where it is that (within float rounding). 1 where it is not.
int setConverted(int slot, Key key, float value)
{
    cvar_t&     var = cvarAt(slot, key);
    const float def = Q_atof(var.default_string);
    if (ZA_MATH_FABSF(value - def) <= 1e-5f * za::max(1.f, ZA_MATH_FABSF(def)))
    {
        Cvar_SetQuick(&var, var.default_string);
        return 0;
    }
    Cvar_SetValueQuick(&var, value); // (never an exponent: Q_atof read 3e-06 as 3)
    return 1;
}

// 74: the recoil in cm, degrees and seconds (archive/ROUND23.md, "Recoil in cm, degrees and seconds"; the author's
// approval of 2026-10-30): each slot's old values (oldRecoil: its lines over the old defaults, the global
// vr_recoil_kick and vr_recoil_rise his config held, or 1.5 and 4) converted, the drawn kick the same (convertRecoil).
// Its Haptic Punch, which read the old multipliers (Strength times the mean of Kick Back and Muzzle Rise) and reads the
// new values in the old units (weapons::recoilFeel) now, scaled to keep the spike as hard, where the spike was not and
// is not at full anyway; a gun whose recoil was off has none to read (the toolgun's punch goes).
void takeRecoilUnits74()
{
    int changed = 0, punched = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        const OldRecoil& o = config.oldRecoil[slot];
        const NewRecoil  n = convertRecoil(o, config.oldRecoilGlobals);
        // A slot whose recoil was the shipped one of then takes today's defaults (his of 2026-10-30 since then), as a
        // setting left alone does: its keys and Haptic Punch stay as they are.
        const NewRecoil then = convertRecoil(oldRecoilDefault(slot), OldRecoilGlobals{});
        const auto near = [](float a, float b) { return ZA_MATH_FABSF(a - b) <= 1e-5f * za::max(1.f, ZA_MATH_FABSF(b)); };
        if (near(n.kickCm, then.kickCm) && near(n.riseDeg, then.riseDeg) && near(n.returnTime, then.returnTime))
        {
            continue;
        }
        changed += setConverted(slot, Key::RecoilKick, n.kickCm) + setConverted(slot, Key::RecoilRise, n.riseDeg) +
                   setConverted(slot, Key::RecoilReturn, n.returnTime);
        const float before = za::max(o.strength, 0.f) * 0.5f * (za::max(o.kick, 0.f) + za::max(o.rise, 0.f));
        const float now    = recoilFeel(n.kickCm, n.riseDeg);
        cvar_t&     punch  = cvarAt(slot, Key::HapticPunch);
        const float full   = 0.85f * za::max(punch.value, 0.f);
        if (before > 0.f && now > 0.f && ZA_MATH_FABSF(now - before) > 1e-4f * before &&
            full * za::sqrt(za::min(before, now)) < 1.f)
        {
            punched += setConverted(slot, Key::HapticPunch, punch.value * za::sqrt(before / now));
        }
    }
    config.recoilConverted = true;
    Con_DPrintf(
        "Weapon settings: the recoil in cm, degrees and seconds (%d values not the defaults, %d haptic punches "
        "kept)\n",
        changed,
        punched);
}

// 75: the Thunderbolt's plasma model renamed (progs/v_plasma.mdl, Rogue's and AD's name, is v_light_plasma.mdl): a
// slot whose ID a config still holds as the old name names the new one (its values, vr_wofs_*_16, are its slot's).
void takeLightPlasma75()
{
    for (int slot = 0; slot < numSlots; slot++)
    {
        cvar_t& id = cvarAt(slot, Key::ID);
        if (!q_strcasecmp(id.string, "progs/v_plasma.mdl"))
        {
            Cvar_SetQuick(&id, "progs/v_light_plasma.mdl");
            Con_DPrintf("Weapon settings: slot %d's model is progs/v_light_plasma.mdl (was progs/v_plasma.mdl)\n", slot);
        }
    }
}

// 76: the grenade launcher's and its multi-grenade model's ammo screen housings (make_screen_housing_gl.py): the glass
// leans with the bezel's plate; a config still holding the old lean takes the new one.
void takeGlHousing76()
{
    constexpr OldValue old[] = {{5, Key::WpnTextPitch, 28.4f}, {13, Key::WpnTextPitch, 28.4f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-3f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// 77: the multi-rocket model's ammo screen housing (make_screen_housing_rocket.py on v_multi2): its glass at the
// rocket launcher's lean (slot 6's 40, his); a config still holding the old 28 takes it.
void takeMultiRocketHousing77()
{
    cvar_t& var = cvarAt(14, Key::WpnTextPitch);
    if (ZA_MATH_FABSF(var.value - 28.f) < 1e-3f)
    {
        Cvar_SetQuick(&var, var.default_string);
    }
}

// 78: the super nailgun's lava-nail model's ammo screen housing (make_screen_housing_nail2.py on v_lava2, slot 12): its
// glass in the wedge as the super nailgun's (slot 4's place and tilt); a config still holding the old upright glass
// takes it.
void takeLavaSngHousing78()
{
    constexpr OldValue old[] = {{12, Key::WpnTextPitch, 0.f}, {12, Key::WpnTextX, -4.2f}, {12, Key::WpnTextZ, 3.f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-3f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// Whether two settings' texts are the same value: the same numbers (a vector's each within 1e-3), or the same text.
[[nodiscard]] bool sameSetting(const char* a, const char* b)
{
    for (;;)
    {
        char*       ea = nullptr;
        char*       eb = nullptr;
        const float fa = strtof(a, &ea);
        const float fb = strtof(b, &eb);
        if (ea == a || eb == b)
        {
            return ea == a && eb == b && !ZA_STRCMP(a, b);
        }
        if (ZA_MATH_FABSF(fa - fb) >= 1e-3f)
        {
            return false;
        }
        a = ea;
        b = eb;
        if (!*a || !*b)
        {
            return !*a && !*b;
        }
    }
}

// 79: one model per gun (vr_gunvariants.inc): the variants' slots (11, 12, 14, 15) keep only his differences, every
// other value their gun's. A config (an old full one) still holding a value they shipped with gets today's default.
struct Before79
{
    int         slot;
    Key         key;
    const char* value;
};
constexpr Before79 before79[] = {
#define QVR_WEAPON_BEFORE79(slot, key, value) {slot, Key::key, value},
#include "vr_weapons_before79.inc"
#undef QVR_WEAPON_BEFORE79
};
void takeGunVariants79()
{
    int taken = 0;
    for (const Before79& o : before79)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_STRCMP(var.string, var.default_string) != 0 && sameSetting(var.string, o.value))
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    Con_DPrintf("Weapon settings: the gun variants' slots took their gun's values for %d shipped values\n", taken);
}

// 80: the dagger as a bayonet (att2_*) mounted in its frame (attach::KindInfo: blade forward, guard across;
// flatbayonet): a config's own dagger mount (any of its place and turn not today's default; the rest the old defaults:
// his of 2026-11-27 on the shotguns, slots 1 and 2) converted to the frame, the blade where it was and its guard level
// (attach::convertOldMount).
void takeDaggerFrame80()
{
    constexpr Key keys[6] = {Key::Att2X, Key::Att2Y, Key::Att2Z, Key::Att2Pitch, Key::Att2Yaw, Key::Att2Roll};
    struct Old
    {
        int   slot;
        float v[6];
    };
    constexpr Old olds[] = {{1, {26.56f, 0.f, -2.5f, -70.f, 0.f, 180.f}}, {2, {20.19f, 0.f, 0.95f, -68.5f, 0.f, 180.f}}};
    const int   daggerSlot = 51; // (progs/v_dagger.mdl: its Scale is the drawn dagger's)
    const float own        = cvarAt(daggerSlot, Key::Scale).value > 0.f ? cvarAt(daggerSlot, Key::Scale).value : 1.f;
    int         taken      = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        bool own6[6]{};
        bool any = false;
        for (int i = 0; i < 6; i++)
        {
            const cvar_t& var = cvarAt(slot, keys[i]);
            own6[i]           = !sameSetting(var.string, var.default_string);
            any               = any || own6[i];
        }
        if (!any)
        {
            continue;
        }
        float v[6];
        for (int i = 0; i < 6; i++)
        {
            v[i] = cvarAt(slot, keys[i]).value;
            for (const Old& o : olds)
            {
                v[i] = o.slot == slot && !own6[i] ? o.v[i] : v[i];
            }
        }
        glm::vec3 pos{v[0], v[1], v[2]};
        glm::vec3 angles{v[3], v[4], v[5]};
        // (its old scale, the gun's: today's att2_scale is from the mount, mnt_size its default part: mountoffs, 81)
        const cvar_t& scaleVar = cvarAt(slot, Key::Att2Scale);
        float         scale    = scaleVar.value > 0.f ? scaleVar.value : 1.f;
        if (sameSetting(scaleVar.string, scaleVar.default_string))
        {
            const float size = static_cast<float>(Q_atof(cvarAt(slot, Key::MntSize).default_string));
            scale *= size > 0.f ? size : 1.f;
        }
        attach::convertOldMount(attach::Dagger, pos, angles, scale * own);
        const float out[6] = {pos.x, pos.y, pos.z, angles.x, angles.y, angles.z};
        for (int i = 0; i < 6; i++)
        {
            Cvar_SetValueQuick(&cvarAt(slot, keys[i]), za::floor(out[i] * 1000.f + 0.5f) / 1000.f);
        }
        taken++;
    }
    Con_DPrintf("Weapon settings: %d dagger bayonet mounts turned into the dagger's frame\n", taken);
}

// 81 (mountoffs): a config's own attachment values (att1_*, att2_*, mnt_*: any not today's default) converted to the
// mount hierarchy (attach::convertToMountOffsets). The ones it doesn't have are the old defaults, read back from
// today's: the old att1 place is today's mount (the shipped mnt_* were all 0 then), the old att2 today's mount, global
// offset and att2 composed, the old mnt_* 0 (size 1).
void takeMountOffsets81()
{
    constexpr int n = 7;
    constexpr Key a1Keys[n] = {Key::Att1X, Key::Att1Y, Key::Att1Z, Key::Att1Pitch, Key::Att1Yaw, Key::Att1Roll, Key::Att1Scale};
    constexpr Key a2Keys[n] = {Key::Att2X, Key::Att2Y, Key::Att2Z, Key::Att2Pitch, Key::Att2Yaw, Key::Att2Roll, Key::Att2Scale};
    constexpr Key mKeys[n] = {Key::MntX, Key::MntY, Key::MntZ, Key::MntPitch, Key::MntYaw, Key::MntRoll, Key::MntSize};
    const auto    toArray  = [](const attach::MountValues& v, float (&out)[n])
    {
        const float a[n] = {v.pos.x, v.pos.y, v.pos.z, v.angles.x, v.angles.y, v.angles.z, v.scale};
        for (int i = 0; i < n; i++)
        {
            out[i] = a[i];
        }
    };
    const auto fromArray = [](const float (&a)[n])
    { return attach::MountValues{glm::vec3{a[0], a[1], a[2]}, glm::vec3{a[3], a[4], a[5]}, a[6]}; };
    const auto defaults = [&fromArray](int slot, const Key(&keys)[n])
    {
        float a[n];
        for (int i = 0; i < n; i++)
        {
            a[i] = static_cast<float>(Q_atof(cvarAt(slot, keys[i]).default_string));
        }
        return fromArray(a);
    };
    const auto own = [](int slot, Key key)
    {
        const cvar_t& var = cvarAt(slot, key);
        return !sameSetting(var.string, var.default_string);
    };
    int taken = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        bool any = false;
        for (int i = 0; i < n; i++)
        {
            any = any || own(slot, a1Keys[i]) || own(slot, a2Keys[i]) || own(slot, mKeys[i]);
        }
        if (!any)
        {
            continue;
        }
        // The old defaults (today's, composed back), then the config's own values over them.
        const attach::MountValues mountDef = defaults(slot, mKeys);
        float                     a1[n], a2[n], m[n];
        toArray(mountDef, a1);
        attach::MountValues a2Def = defaults(slot, a2Keys);
        attach::composeMountDefaults(mountDef, a2Def);
        toArray(a2Def, a2);
        toArray(attach::MountValues{}, m);
        for (int i = 0; i < n; i++)
        {
            a1[i] = own(slot, a1Keys[i]) ? cvarAt(slot, a1Keys[i]).value : a1[i];
            a2[i] = own(slot, a2Keys[i]) ? cvarAt(slot, a2Keys[i]).value : a2[i];
            m[i]  = own(slot, mKeys[i]) ? cvarAt(slot, mKeys[i]).value : m[i];
        }
        attach::MountValues v1 = fromArray(a1), v2 = fromArray(a2), vm = fromArray(m);
        attach::convertToMountOffsets(v1, v2, vm);
        toArray(v1, a1);
        toArray(v2, a2);
        toArray(vm, m);
        const auto put = [](cvar_t& var, float v)
        {
            if (za::fabs(v - static_cast<float>(Q_atof(var.default_string))) < 5e-4f)
            {
                Cvar_SetQuick(&var, var.default_string);
            }
            else
            {
                Cvar_SetValueQuick(&var, za::floor(v * 10000.f + 0.5f) / 10000.f);
            }
        };
        for (int i = 0; i < n; i++)
        {
            put(cvarAt(slot, a1Keys[i]), a1[i]);
            put(cvarAt(slot, a2Keys[i]), a2[i]);
            put(cvarAt(slot, mKeys[i]), m[i]);
        }
        taken++;
    }
    Con_DPrintf("Weapon settings: %d weapons' attachment values hung from their mounts\n", taken);
}

// 82 (nplava): the nail pistol's lava look takes slot 39 (unused before: a config archived its keys at the empty slot's
// defaults), and its ammo button shows (slot 36: wpnbtnmode 1, on its inner side) where a config still holds the old
// placeholder (mode 0, the anchor "-1.4 1.2 4.6", roll 0); a value set otherwise stays.
void takeNailPistolLava82()
{
    resetSlot(39);
    int taken = 0;
    for (const Key key : {Key::WpnButtonMode, Key::WpnButtonRoll})
    {
        cvar_t& var = cvarAt(36, key);
        if (ZA_MATH_FABSF(var.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
            taken++;
        }
    }
    cvar_t& anchor = cvarAt(36, Key::WpnButtonAnchor);
    if (!ZA_STRCMP(anchor.string, "-1.4 1.2 4.6"))
    {
        Cvar_SetQuick(&anchor, anchor.default_string);
        taken++;
    }
    Con_DPrintf("Weapon settings: the nail pistol's lava look in slot 39, %d of its button's values taken\n", taken);
}

// 83 (rocketmodel): the rocket soldier's launcher (#adv0) is a model of its own (make_rocketlauncher.py) in a slot of
// its own (58, new: its defaults); slot 27, shared with it before, keeps the grenade and plasma soldiers' guns, its
// tuning theirs. A config whose slot 27 still names all three takes the new ID (else slot 27 would claim the launcher).
void takeRocketSlot83()
{
    cvar_t& id = cvarAt(27, Key::ID);
    if (!ZA_STRCMP(id.string, "progs/v_gruntgun.mdl#adv012"))
    {
        Cvar_SetQuick(&id, id.default_string);
    }
    resetSlot(58);
}

// 84 (grenademodel): the grenade soldier's launcher (#adv1) likewise (make_adgrenade.py) in a slot of its own (59, new:
// its defaults, its muzzle and bayonet mount its model's); slot 27 keeps the plasma soldier's gun alone, its tuning.
void takeGrenadeSlot84()
{
    cvar_t& id = cvarAt(27, Key::ID);
    if (!ZA_STRCMP(id.string, "progs/v_gruntgun.mdl#adv12") || !ZA_STRCMP(id.string, "progs/v_gruntgun.mdl#adv012"))
    {
        Cvar_SetQuick(&id, id.default_string);
    }
    resetSlot(59);
}

// 85 (rocketmag): the rocket launcher's magazine a deep box beside its tube, past the AD rifles' packing corner: its
// model is packed from a corner moved out to it and every point moved by rocketMagMoveY (make_rocketlauncher.py: drawn
// at slot 58's Scale every point stays where it was). Slot 58's anchors and its bayonet's mount (model points) move
// with it, a config's own values kept relative to the model (a value at its new default is already moved).
constexpr float rocketMagMoveY = 3.4002f;

void takeRocketMagazine85()
{
    constexpr Key anchors[] = {Key::HandAnchor, Key::TwoHHandAnchor, Key::MuzzleAnchor, Key::WpnButtonAnchor, Key::WpnTextAnchor};
    for (const Key key : anchors)
    {
        cvar_t& var = cvarAt(58, key);
        float   x = 0.f, y = 0.f, z = 0.f;
        if (ZA_STRCMP(var.string, var.default_string) && sscanf(var.string, "%f %f %f", &x, &y, &z) == 3)
        {
            char text[96];
            q_snprintf(text,
                       sizeof(text),
                       "%.6g %.6g %.6g",
                       static_cast<double>(x),
                       static_cast<double>(y + rocketMagMoveY),
                       static_cast<double>(z));
            Cvar_SetQuick(&var, text);
        }
    }
    cvar_t& mntY = cvarAt(58, Key::MntY);
    if (ZA_STRCMP(mntY.string, mntY.default_string))
    {
        Cvar_SetValueQuick(&mntY, za::floor((mntY.value + rocketMagMoveY) * 10000.f + 0.5f) / 10000.f);
    }
    Con_DPrintf("Weapon settings: slot 58's anchors and mount moved with the rocket launcher's magazine\n");
}

// 86 (grenademodel2): his polish gave the grenade launcher a longer, thinner barrel, its muzzle 2.7 further out: slot
// 59's muzzle anchor and bayonet mount follow it where the config still holds the old ones.
void takeGrenadeBarrel86()
{
    cvar_t& muzzle = cvarAt(59, Key::MuzzleAnchor);
    if (!ZA_STRCMP(muzzle.string, "24.02 0.0 8.08") || !ZA_STRCMP(muzzle.string, "24.02 0 8.08"))
    {
        Cvar_SetQuick(&muzzle, muzzle.default_string);
    }
    constexpr OldValue old[] = {{59, Key::MntX, 23.72f}, {59, Key::MntZ, 1.71f}};
    for (const OldValue& o : old)
    {
        cvar_t& var = cvarAt(o.slot, o.key);
        if (ZA_MATH_FABSF(var.value - o.value) < 1e-4f)
        {
            Cvar_SetQuick(&var, var.default_string);
        }
    }
}

// 87 (weaponslots, 2026-12-12; his note: the drill's hotspots would not move): a weapon whose model is truly another
// one inherits nothing (the multi-grenade launcher, slot 13, was slot 5's child; the drill, slot 60, the chainsaw's,
// slot 20: each has every value in its own block now, the ones it resolved to). A config's change of the parent's value
// that the child took then is made the child's (it looks as it did), unless the config made it inherit otherwise.
// First his own stray lines: on 2026-12-12 he posed the DRILL's two grips and the pages wrote them into the chainsaw's
// slot (the drill read its own: nothing moved). A config holding exactly that grip (hotspot 1's six numbers) gets the
// chainsaw's shipped grips back (those lines, and the rest of that session's where still as he left them). The pose
// is not made the drill's: on its model the point is 6.4 cm ahead of the handlebar (vr_drill_test measure: 4.74
// model units off its axis; ROUND28 "weaponslots" has the six numbers), so the drill keeps its shipped grips for
// him to pose again. Any other chainsaw value of a player's stays.
void takeOwnModels87()
{
    constexpr OldValue hisGrip[] = {{20, Key::Hotspot1X, 12.242126f},
                                    {20, Key::Hotspot1Y, -6.795532f},
                                    {20, Key::Hotspot1Z, -2.476658f},
                                    {20, Key::Hotspot1Pitch, -29.800751f},
                                    {20, Key::Hotspot1Yaw, 10.942871f},
                                    {20, Key::Hotspot1Roll, 86.210022f}};
    constexpr OldValue hisRest[] =
        {{20, Key::Hotspot1Bias, 0.f},
         {20, Key::Hotspot1Overlap, 0.3f},
         {20, Key::Hotspot1Sticky, 1.f},
         {20, Key::Hotspot2Type, 0.f},
         {20, Key::Hotspot2X, 10.204374f},
         {20, Key::Hotspot2Y, -2.919006f},
         {20, Key::Hotspot2Z, -3.518797f},
         {20, Key::Hotspot2Pitch, -2.398903f},
         {20, Key::Hotspot2Yaw, 2.925683f},
         {20, Key::Hotspot2Roll, 0.986183f}};
    const auto differs = [](const OldValue& o) { return ZA_MATH_FABSF(cvarAt(o.slot, o.key).value - o.value) >= 1e-5f; };
    int        dropped = 0;
    const auto drop    = [&](const auto& list)
    {
        for (const OldValue& o : list)
        {
            if (cvar_t& var = cvarAt(o.slot, o.key); !differs(o) && ZA_STRCMP(var.string, var.default_string) != 0)
            {
                Cvar_SetQuick(&var, var.default_string);
                dropped++;
            }
        }
    };
    if (!za::anyOf(hisGrip, hisGrip + sizeof(hisGrip) / sizeof(hisGrip[0]), differs))
    {
        drop(hisGrip);
        drop(hisRest);
    }

    // What each kept as its own while it inherited (vr_weapons.inc's QVR_WEAPON_OWN then): never the parent's.
    constexpr SlotKey ownThen[] =
        {// clang-format off
        {13, Key::Ammo},
        {60, Key::OffsetX}, {60, Key::OffsetY}, {60, Key::OffsetZ},
        {60, Key::Hotspot1X}, {60, Key::Hotspot1Y}, {60, Key::Hotspot1Z},
        {60, Key::Hotspot2X}, {60, Key::Hotspot2Y}, {60, Key::Hotspot2Z},
        {60, Key::Hotspot2Pitch}, {60, Key::Hotspot2Yaw}, {60, Key::Hotspot2Roll},
        {60, Key::Mass}, {60, Key::Balance}, {60, Key::Span}, {60, Key::Heft}};
    // clang-format on
    constexpr Uninherited split[] = {{13, 5}, {60, 20}};
    int                   taken   = 0;
    for (const Uninherited& u : split)
    {
        if (static_cast<int>(cvarAt(u.slot, Key::InheritFrom).value) != 0) // (the config's own choice of a parent)
        {
            continue;
        }
        for (int k = 0; k < numKeys; k++)
        {
            const Key     key    = static_cast<Key>(k);
            cvar_t&       var    = cvarAt(u.slot, key);
            const cvar_t& parent = cvarAt(u.from, key);
            if (inheritable(key) && !ZA_STRCMP(var.string, var.default_string) &&
                ZA_STRCMP(parent.string, parent.default_string) != 0 &&
                !za::anyOf(ownThen, ownThen + sizeof(ownThen) / sizeof(ownThen[0]), [&](const SlotKey& o) {
                return o.slot == u.slot && o.key == key;
            }))
            {
                Cvar_SetQuick(&var, parent.string);
                taken++;
            }
        }
    }
    Con_DPrintf(
        "Weapon settings: the drill and the multi-grenade launcher inherit no more (%d of the config's values "
        "made theirs; %d stray chainsaw grip lines dropped)\n",
        taken,
        dropped);
}

// The changes since 1.0.0 (vr_wofs_version 40): each runs once, for a config saved before its version.
struct Step
{
    int version;
    void (*run)();
};
constexpr Step steps[] = {
    {41, convertAnchors},
    {42, takeToolgunMuzzle},
    {43, takeAdGuns},
    {44, takeAdCrossbow},
    {45, takeAdGuns}, // (the AD guns made from our burst rifle: their slots' IDs and anchors)
    {46, takeAdHeavyBalance},
    {47, takeAdUpgrades},
    {48, takeUninherited},
    {49, takeAdMeleeTips},
    {50, takeWidowmakerGrips},
    {51, takeWidowmakerMuzzle},
    {52, takeAdMeleeTuning},
    {53, takeAdTuning53},
    {54, takeTracerOwnColour54},
    {55, takeWidowmakerTuning55},
    {56, takeShotgunHotspot56},
    {57, takeMonsterSwords57},
    {58, takeFlailHandle58},
    {59, takeBladeShapes59},
    {60, takeShotgunTip60},
    {61, takeNailPistol61},
    {62, takeNailPistolGrip62},
    {63, takeWidowmakerArt63},
    {64, takeNailPistolHis64},
    {65, takeWidowmaker65},
    {66, takeGuardSword66},
    {67, takeFlareGun67},
    {68, takeRevolver68},
    {69, takeHis69},
    {70, takeWidowmakerCupAim70},
    {71, takeRevolverBarrel71},
    {72, takeHis72},
    {73, takeRecoil73},
    {74, takeRecoilUnits74},
    {75, takeLightPlasma75},
    {76, takeGlHousing76},
    {77, takeMultiRocketHousing77},
    {78, takeLavaSngHousing78},
    {79, takeGunVariants79},
    {80, takeDaggerFrame80},
    {81, takeMountOffsets81},
    {82, takeNailPistolLava82},
    {83, takeRocketSlot83},
    {84, takeGrenadeSlot84},
    {85, takeRocketMagazine85},
    {86, takeGrenadeBarrel86},
    {87, takeOwnModels87},
};
static_assert(steps[sizeof(steps) / sizeof(steps[0]) - 1].version == settingsVersion);

// The configs are read before anything asks for a slot.
void migrate()
{
    if (vr_wofs_version.value >= settingsVersion)
    {
        return;
    }
    config.migratedFrom = vr_wofs_version.value;
    for (const Step& step : steps)
    {
        if (vr_wofs_version.value < static_cast<float>(step.version))
        {
            step.run();
        }
    }
    Cvar_SetValueQuick(&vr_wofs_version, settingsVersion);
}

// ModelTransform::k: the weapon and hand models' scale.
[[nodiscard]] float modelScale()
{
    // The first Quake VR releases used a 0.75 world scale; weapon settings are relative to it.
    return (vr_world_scale.value / 0.75f) * vr_gunmodelscale.value;
}

} // namespace

void registerCvars()
{
    // Every slot's values from quakevr/data/weapons.txt (the defaults; the config's lines go over them).
    const DataFileSpec spec{"data/weapons.txt", "weapon", "vr_weapons.inc", numSlots, keyNames};
    if (!config.slots.load(spec, "vr_wofs_", onChanged))
    {
        Con_Printf("\x02No %s in the game folder: every weapon's settings are 0 (reinstall the game)\n", spec.path);
    }
    // The named values go by their old cvar names (the config's lines, the menus' rows, the QC's handles); their
    // vr_wofs_<key>_NN names still find them.
    for (const NamedValue& v : namedValues)
    {
        config.slots.rename(v.slot, v.key, v.name);
    }
    config.generation++; // (the values as loaded: DataTable::define calls no callback)
    for (int slot = 0; slot < numSlots; slot++)
    {
        config.oldRecoil[slot] = oldRecoilDefault(slot); // (the old recoil values at their old defaults)
    }

    // The AD weapons' defaults before vr_wofs_version 48 (takeUninherited): today's, but those 48 changed.
    for (int i = 0; i < numUninherited; i++)
    {
        for (int key = 0; key < numKeys; key++)
        {
            config.oldDefaults[i * numKeys + key] = cvarAt(uninherited[i].slot, static_cast<Key>(key)).default_string;
        }
    }
#define QVR_WEAPON_BEFORE48(slot, key, value) \
    config.oldDefaults[uninheritedIndex(slot) * numKeys + static_cast<int>(Key::key)] = value;
#include "vr_weapons_before48.inc"
#undef QVR_WEAPON_BEFORE48
}

cvar_t* findStandIn(const char* name)
{
    // (vr_wofs_<key>_NN, or a named value's old name: vr_reload_port_nail_x, ...)
    return q_strncasecmp(name, "vr_", 3) == 0 ? config.slots.find(name) : nullptr;
}

bool setStandIn(cvar_t* var, const char* value)
{
    return config.slots.set(var, value);
}

za::Span<cvar_t> standIns()
{
    return {config.slots.begin(), static_cast<za::SizeT>(config.slots.end() - config.slots.begin())};
}

int slotsUsed()
{
    int n = 0;
    for (int slot = 0; slot < numSlots; slot++)
    {
        const char* id = cvarAt(slot, Key::ID).string;
        n += id[0] && ZA_STRCMP(id, "-1") != 0;
    }
    return n;
}

cvar_t* cvar(int slot, Key key)
{
    return slot >= 0 && slot < numSlots ? &cvarAt(slot, key) : nullptr;
}

bool anchorKey(Key key)
{
    return key == Key::HandAnchor || key == Key::MuzzleAnchor || key == Key::TwoHHandAnchor ||
           key == Key::WpnButtonAnchor || key == Key::WpnTextAnchor;
}

const char* anchor(int slot, Key key)
{
    const cvar_t* var = anchorKey(key) ? cvar(slot >= 0 && slot < numSlots ? ownerSlot(slot, key) : slot, key) : nullptr;
    return var ? var->string : "";
}

void markCurrent()
{
    Cvar_SetValueQuick(&vr_wofs_version, settingsVersion);
}

// The old drawn kick: strength times its curve (up in min(35 ms, 0.3 Time), back over the rest of Time times Recovery)
// times Kick Back's and Muzzle Rise's cm and degrees. The same kick: the cm and degrees at strength 1 and the time from
// the peak (whose kick up, min(35 ms, 3/7 of it), is the old one's where Recovery is 1, or the Time over 0.117 s).
NewRecoil convertRecoil(const OldRecoil& old, const OldRecoilGlobals& globals)
{
    const float on       = old.on != 0.f ? 1.f : 0.f;
    const float strength = za::max(old.strength, 0.f) * on;
    const float time     = za::max(old.time, 0.02f);
    return {globals.kickCm * za::max(old.kick, 0.f) * strength,
            globals.riseDeg * za::max(old.rise, 0.f) * strength,
            (time - za::min(0.035f, 0.3f * time)) * za::max(old.recovery, 0.05f)};
}

OldRecoil oldRecoilDefault(int slot)
{
    for (const OldRecoilDefault& d : oldRecoilDefaults)
    {
        if (d.slot == slot)
        {
            return d.values;
        }
    }
    return OldRecoil{};
}

bool recoilMigrated(int slot, OldRecoil& old, OldRecoilGlobals& globals)
{
    if (slot < 0 || slot >= numSlots)
    {
        return false;
    }
    old     = config.oldRecoil[slot];
    globals = config.oldRecoilGlobals;
    return config.recoilConverted;
}

bool retiredTwoHandLine(const char* name, const char* value)
{
    // vr_recoil_two_hand: Weapon Effects' sliders.
    if (!q_strcasecmp(name, "vr_recoil_two_hand"))
    {
        if (value)
        {
            for (cvar_t* c : {&vr_recoil_2h_kick, &vr_recoil_2h_rise, &vr_recoil_2h_time, &vr_recoil_2h_haptic})
            {
                Cvar_SetQuick(c, value);
            }
        }
        return true;
    }
    // vr_wofs_fx_recoil_2h_NN: the slot's own.
    constexpr const char* prefix = "vr_wofs_fx_recoil_2h_";
    const za::SizeT       len = ZA_STRLEN(name), prefixLen = ZA_STRLEN(prefix);
    if (len != prefixLen + 2 || q_strncasecmp(name, prefix, prefixLen) != 0)
    {
        return false;
    }
    const int slot = atoi(name + prefixLen) - 1;
    if (value && slot >= 0 && slot < numSlots)
    {
        for (const Key key : {Key::Recoil2hKick, Key::Recoil2hRise, Key::Recoil2hTime, Key::Recoil2hHaptic})
        {
            Cvar_SetQuick(&cvarAt(slot, key), value);
        }
    }
    return true;
}

bool retiredRecoilLine(const char* name, const char* value)
{
    const float v = value ? Q_atof(value) : 0.f;
    if (!q_strcasecmp(name, "vr_recoil_kick") || !q_strcasecmp(name, "vr_recoil_rise"))
    {
        if (value)
        {
            (name[10] == 'k' || name[10] == 'K' ? config.oldRecoilGlobals.kickCm : config.oldRecoilGlobals.riseDeg) = v;
        }
        return true;
    }
    // vr_wofs_<name>_NN
    constexpr za::SizeT prefix = 8; // "vr_wofs_"
    const za::SizeT     len    = ZA_STRLEN(name);
    if (len < prefix + 4 || q_strncasecmp(name, "vr_wofs_fx_recoil", 17) != 0 || name[len - 3] != '_')
    {
        return false;
    }
    const int slot = atoi(name + len - 2) - 1;
    for (const OldRecoilName& n : oldRecoilNames)
    {
        if (ZA_STRLEN(n.name) == len - prefix - 3 && !q_strncasecmp(name + prefix, n.name, len - prefix - 3))
        {
            if (value && slot >= 0 && slot < numSlots)
            {
                config.oldRecoil[slot].*n.field = v;
            }
            return true;
        }
    }
    return false;
}

bool weightKey(Key key)
{
    switch (key)
    {
        case Key::Mass:
        case Key::Balance:
        case Key::Span:
        case Key::SpringStiffness:
        case Key::SpringDamping:
        case Key::SpringStrength:
        case Key::SpringSag:
        case Key::SpringSwing:
        case Key::SpringTwoHanded:
        case Key::SpringSnap:
        case Key::SpringRoll:
        case Key::MeleeDamage:
        case Key::ThrowDamage:
        case Key::SpinAlign:
        case Key::ThrowMinSpeed:
        case Key::ThrowCurve:
        case Key::MeleeMinSpeed:
        case Key::MeleeCurve:
        case Key::Heft:
        case Key::Droop:
        case Key::HeavyRecoil:
            return true;
        default:
            return false;
    }
}

namespace
{
[[nodiscard]] bool inPart(Key key, Part part)
{
    return !reloadKey(key) &&
           (part == Part::All || (part == Part::Weights) == weightKey(key)); // (reload keys: their own pages)
}
} // namespace

void resetSlotToDefaults(int slot, Part part)
{
    if (slot < 0 || slot >= numSlots)
    {
        return;
    }
    if (part == Part::All)
    {
        resetSlot(slot); // (its own values, its model and its parent)
    }
    // Each value back to its default where the slot reads it (edit: an inheriting weapon's own value first, then the
    // one it shares, its parent's): the weapon is as shipped after it.
    for (int k = 0; k < numKeys; k++)
    {
        const Key key = static_cast<Key>(k);
        if (inPart(key, part) && key != Key::ID && key != Key::InheritFrom)
        {
            edit(slot, key, [](cvar_t& var) { Cvar_SetQuick(&var, var.default_string); });
        }
    }
}

// The slot's settings that differ from the shipped defaults, as vr_weapons.inc lines.
Key hotspotKey(int index, int field)
{
    if (field < 5)
    {
        return static_cast<Key>(static_cast<int>(Key::Hotspot1Type) + 5 * index + field);
    }
    if (field < 9)
    {
        return static_cast<Key>(static_cast<int>(Key::Hotspot1Pitch) + 4 * index + (field - 5));
    }
    if (field < 16)
    {
        return static_cast<Key>(static_cast<int>(Key::Hotspot1Overlap) + 7 * index + (field - 9));
    }
    if (field < 23)
    {
        return static_cast<Key>(static_cast<int>(Key::Hotspot1Manual) + 7 * index + (field - 16));
    }
    if (field < 24)
    {
        return static_cast<Key>(static_cast<int>(Key::Hotspot1Sticky) + index);
    }
    if (field < 25)
    {
        return static_cast<Key>(static_cast<int>(Key::Hotspot1CupAim) + index);
    }
    return static_cast<Key>(static_cast<int>(Key::Hotspot1Still) + index);
}

float bladeFrom(const Hotspot& h)
{
    return za::max(0.3f, h.pos.x - 0.3f);
}

float bladeTo(const Hotspot& h)
{
    return h.pos.y > 0.f ? za::max(bladeFrom(h), h.pos.y) : 1.05f;
}

bool isGripType(HotspotType type)
{
    return type == HotspotType::Grip || type == HotspotType::Cup;
}

namespace
{
[[nodiscard]] Hotspot readHotspot(int slot, int index)
{
    Hotspot   h;
    const int type = static_cast<int>(value(slot, hotspotKey(index, 0)));
    h.type         = type == 1   ? HotspotType::Grip
                     : type == 2 ? HotspotType::Blade
                     : type == 3 ? HotspotType::Cup
                                 : HotspotType::None;
    h.pos          = vec(slot, hotspotKey(index, 1), hotspotKey(index, 2), hotspotKey(index, 3));
    h.bias         = value(slot, hotspotKey(index, 4));
    h.angles       = vec(slot, hotspotKey(index, 5), hotspotKey(index, 6), hotspotKey(index, 7));
    h.style        = value(slot, hotspotKey(index, 8)) >= 0.5f ? HotspotStyle::ThumbTop : HotspotStyle::Wrap;
    h.overlap      = value(slot, hotspotKey(index, 9));
    h.visualPos    = vec(slot, hotspotKey(index, 10), hotspotKey(index, 11), hotspotKey(index, 12));
    h.visualAngles = vec(slot, hotspotKey(index, 13), hotspotKey(index, 14), hotspotKey(index, 15));
    h.manual       = value(slot, hotspotKey(index, 16)) >= 0.5f;
    for (int f = 0; f < 5; f++)
    {
        h.curl[f] = value(slot, hotspotKey(index, 17 + f));
    }
    h.thumbAcross = value(slot, hotspotKey(index, 22));
    h.sticky      = value(slot, hotspotKey(index, 23));
    h.cupAim      = value(slot, hotspotKey(index, 24)) >= 0.5f;
    h.still       = value(slot, hotspotKey(index, 25)) >= 0.5f;
    return h;
}
} // namespace

// (Read again once any slot's setting has changed: an inherited value is its parent's.)
Hotspot hotspot(int slot, int index)
{
    if (slot < 0 || slot >= numSlots || index < 0 || index >= maxHotspots)
    {
        return {};
    }
    if (!VR_OnMainThread())
    {
        return readHotspot(slot, index);
    }
    WeaponSettings::HotspotMemo& memo = config.hotspots[slot];
    if (memo.generation != config.generation)
    {
        for (int i = 0; i < maxHotspots; i++)
        {
            memo.points[i] = readHotspot(slot, i);
        }
        memo.generation = config.generation;
    }
    return memo.points[index];
}

void setHotspot(int slot, int index, const Hotspot& h)
{
    if (slot < 0 || slot >= numSlots || index < 0 || index >= maxHotspots)
    {
        return;
    }
    setValue(slot, hotspotKey(index, 0), static_cast<float>(static_cast<int>(h.type)));
    for (int k = 0; k < 3; k++)
    {
        setValue(slot, hotspotKey(index, 1 + k), h.pos[k]);
    }
    setValue(slot, hotspotKey(index, 4), h.bias);
    for (int k = 0; k < 3; k++)
    {
        setValue(slot, hotspotKey(index, 5 + k), h.angles[k]);
    }
    setValue(slot, hotspotKey(index, 8), static_cast<float>(static_cast<int>(h.style)));
    setValue(slot, hotspotKey(index, 9), h.overlap);
    for (int k = 0; k < 3; k++)
    {
        setValue(slot, hotspotKey(index, 10 + k), h.visualPos[k]);
        setValue(slot, hotspotKey(index, 13 + k), h.visualAngles[k]);
    }
    setValue(slot, hotspotKey(index, 16), h.manual ? 1.f : 0.f);
    for (int f = 0; f < 5; f++)
    {
        setValue(slot, hotspotKey(index, 17 + f), h.curl[f]);
    }
    setValue(slot, hotspotKey(index, 22), h.thumbAcross);
    setValue(slot, hotspotKey(index, 23), h.sticky);
    setValue(slot, hotspotKey(index, 24), h.cupAim ? 1.f : 0.f);
    setValue(slot, hotspotKey(index, 25), h.still ? 1.f : 0.f);
}

bool inherits(int slot, Key key)
{
    if (inheritable(key))
    {
        return true;
    }
    // One model per gun (vr_gunvariants.inc): a slot drawing a variant of its parent's model (the same triangles in
    // another skin) can take every key but its ID and its parent: its anchors, hand places, barrel mask and reload
    // settings are the base's too unless it has its own (a difference kept as the variant's).
    const int from = inheritsFrom(slot);
    if (from < 0 || key == Key::ID || key == Key::InheritFrom)
    {
        return false;
    }
    const char* base = gunvariants::base(cvarAt(slot, Key::ID).string);
    return base && !ZA_STRCMP(base, cvarAt(from, Key::ID).string);
}

int ownerSlot(int slot, Key key)
{
    for (int depth = 0; depth < 4 && slot >= 0 && inherits(slot, key); depth++)
    {
        const int from = inheritsFrom(slot);
        if (!takesParents(slot, key, from))
        {
            break;
        }
        slot = from;
    }
    return slot;
}

cvar_t* editCvar(int slot, Key key)
{
    return slot >= 0 && slot < numSlots ? &cvarAt(ownerSlot(slot, key), key) : nullptr;
}

void setValue(int slot, Key key, float value)
{
    edit(slot, key, [&](cvar_t& var) { Cvar_SetValueQuick(&var, value); });
}

unsigned ownership(int slot)
{
    if (inheritsFrom(slot) < 0)
    {
        return 0;
    }
    unsigned stamp = 2166136261u; // (FNV-1a over each key's owner)
    for (int key = 0; key < numKeys; key++)
    {
        stamp = (stamp ^ static_cast<unsigned>(ownerSlot(slot, static_cast<Key>(key)) + 1)) * 16777619u;
    }
    return stamp | 1u;
}

namespace
{
// The slot at the top of `slot`'s chain of parents (itself: it inherits nothing).
[[nodiscard]] int familyRoot(int slot)
{
    for (int depth = 0; depth < 4; depth++)
    {
        const int from = inheritsFrom(slot);
        if (from < 0)
        {
            break;
        }
        slot = from;
    }
    return slot;
}
} // namespace

bool sharesWith(int slot, int other)
{
    return slot >= 0 && other >= 0 && slot < numSlots && other < numSlots && familyRoot(slot) == familyRoot(other);
}

bool removedKeyLine(const char* name)
{
    // 2026-11-04 (the migration to 222): 16 keys nothing reads (round 21's retired ones: the fingers' openness and
    // offsets, the whole hand's and the helping hand's, the blade's second grip, the length, the fixed main-hand
    // offset) are out of the store. A config saved while they were registered still carries their lines
    // (vr_wofs_<key>_NN): VR_RetiredCvar drops them quietly (its 2026-10-30 vr_wofs_zb_* precedent), and its count of
    // them is the config test's. The name is matched whole and the slot read off its last three characters, so a key
    // that only starts with one of these (vr_wofs_fgr_thumb_across_NN, vr_wofs_fgr_bias_thumb_NN) is not taken for a
    // removed one; the removed keys' own lines set nothing, so no value is kept. The same day, his call: the seven only
    // vr_hotspots_check still read (2h_dispmd, 2h_fxd_ox/oy/oz, gunoff_x/y/z) went with that check.
    constexpr const char* removed[] =
        {"2h_fxd_mh_ox",
         "2h_fxd_mh_oy",
         "2h_fxd_mh_oz",
         "2h_blade",
         "2h_fgr_open",
         "2h_fgr_thumb",
         "fgr_index",
         "fgr_middle",
         "fgr_open",
         "fgr_pinky",
         "fgr_ring",
         "fgr_thumb",
         "fgr_x",
         "fgr_y",
         "fgr_z",
         "length",
         "2h_dispmd",
         "2h_fxd_ox",
         "2h_fxd_oy",
         "2h_fxd_oz",
         "gunoff_x",
         "gunoff_y",
         "gunoff_z",
         // 2026-11-05: the flatscreen ironsight is solved from the sight line (vr_flatsight.cpp).
         "flat_ads_fwd",
         "flat_ads_up",
         "flat_ads_out"};
    constexpr za::SizeT prefix = 8; // "vr_wofs_"
    const za::SizeT     len    = ZA_STRLEN(name);
    if (len < prefix + 4 || q_strncasecmp(name, "vr_wofs_", prefix) != 0 || name[len - 3] != '_' ||
        name[len - 2] < '0' || name[len - 2] > '9' || name[len - 1] < '0' || name[len - 1] > '9')
    {
        return false;
    }
    const za::SizeT keyLen = len - prefix - 3;
    for (const char* key : removed)
    {
        if (ZA_STRLEN(key) == keyLen && !q_strncasecmp(name + prefix, key, keyLen))
        {
            return true;
        }
    }
    return false;
}

glm::vec3 shotAngles(const glm::vec3& aimRot, int slot, bool mirrored)
{
    if (slot < 0 || slot >= numSlots || slot == fistSlot())
    {
        return aimRot;
    }
    float pitch = value(slot, Key::ShotPitch);
    float yaw   = value(slot, Key::ShotYaw) * (mirrored ? -1.f : 1.f);
    pitch       = ZA_ISFINITE(pitch) ? pitch : 0.f;
    yaw         = ZA_ISFINITE(yaw) ? yaw : 0.f;
    if (pitch == 0.f && yaw == 0.f)
    {
        return aimRot;
    }
    // In the aim's frame (x forward, y left, z up): pitched up by `pitch`, then turned left by `yaw` about the aim's up.
    const float     p = glm::radians(pitch), y = glm::radians(yaw);
    const glm::vec3 localFwd{za::cos(p) * za::cos(y), za::cos(p) * za::sin(y), za::sin(p)};
    const glm::vec3 localUp{-za::sin(p) * za::cos(y), -za::sin(p) * za::sin(y), za::cos(p)};
    glm::vec3       f, r, u;
    hands::angleVectors(aimRot, f, r, u);
    const auto toWorld = [&](const glm::vec3& l) { return f * l.x - r * l.y + u * l.z; };
    return hands::anglesFromVectors(glm::normalize(toWorld(localFwd)), glm::normalize(toWorld(localUp)));
}

Key holsteredKey(HolsterKind kind, int field)
{
    static_assert(static_cast<int>(Key::ShoulderHolsterRoll) ==
                  static_cast<int>(Key::HipHolsterX) + holsterKinds * holsteredFields - 1);
    return static_cast<Key>(static_cast<int>(Key::HipHolsterX) + holsteredFields * static_cast<int>(kind) + field);
}

HolsteredPose holsteredPose(int slot, HolsterKind kind)
{
    if (slot < 0)
    {
        return {};
    }
    return {vec(slot, holsteredKey(kind, 0), holsteredKey(kind, 1), holsteredKey(kind, 2)),
            vec(slot, holsteredKey(kind, 3), holsteredKey(kind, 4), holsteredKey(kind, 5))};
}

void printSlot(int slot, Part part)
{
    if (slot < 0 || slot >= numSlots)
    {
        return;
    }
    Con_Printf(
        "// %s (vr_wofs_*_%02d): the settings changed from quakevr/data/weapons.txt, as lines of its block \"weapon "
        "%d\"\n",
        cvarAt(slot, Key::ID).string,
        slot + 1,
        slot);
    // (Each value where the slot reads it: an inheriting weapon's shared ones are its parent's block's lines.)
    for (int key = 0; key < numKeys; key++)
    {
        const int     owner = ownerSlot(slot, static_cast<Key>(key));
        const cvar_t& var   = cvarAt(owner, static_cast<Key>(key));
        if (inPart(static_cast<Key>(key), part) && ZA_STRCMP(var.string, var.default_string) != 0)
        {
            Con_Printf("    %s \"%s\" // was \"%s\"%s\n",
                       keyNames[key],
                       var.string,
                       var.default_string,
                       owner != slot ? va(" (shared: a line of \"weapon %d\")", owner) : "");
        }
    }
}

int slotForPart(const qmodel_t* model)
{
    int slot = slotForModel(model);
    if (slot >= 0 || !model)
    {
        return slot;
    }
    if (const auto it = models.partSlotCache.find(model); it != models.partSlotCache.end())
    {
        return it->second;
    }
    // A part drawn on its gun, made in the gun's model space (make_mags.py's magazine and well; the shotgun's auto
    // pump's parts, vr_view.cpp setupPumps; the super shotgun's two, open: make_ssg_open.py): the gun's slot.
    for (const char* prefix :
         {"progs/vr_mag_on_",
          "progs/vr_magwell_on_",
          "progs/vr_pump_on_",
          "progs/vr_pumpbody_on_",
          "progs/vr_ssg_frame_on_",
          "progs/vr_ssg_barrels_on_"})
    {
        const za::SizeT length = ZA_STRLEN(prefix);
        if (!ZA_STRNCMP(model->name, prefix, length))
        {
            char gun[MAX_QPATH];
            q_snprintf(gun, sizeof(gun), "progs/%s", model->name + length);
            slot = slotForName(gun);
            break; // (the prefixes don't overlap)
        }
    }
    // The heavy revolver's parts (vr_view.cpp setupRevolverParts: each in its own frame, drawn on the gun): its slot.
    if (slot < 0 && !ZA_STRNCMP(model->name, "progs/v_revolver_", ZA_STRLEN("progs/v_revolver_")))
    {
        slot = slotForName("progs/v_revolver.mdl");
    }
    models.partSlotCache.emplace(model, slot);
    return slot;
}

int drawnSkin(const qmodel_t* model, int clip)
{
    if (clip < 0 || !model || !modelmeta::is(model, modelmeta::Id::VFlareGun))
    {
        return 0;
    }
    return za::max(0, za::min(2, 2 - clip));
}

int slotForModel(const qmodel_t* model)
{
    if (!model)
    {
        return -1;
    }

    migrate();
    if (const auto it = models.slotCache.find(model); it != models.slotCache.end())
    {
        return it->second;
    }

    int found = -1;
    for (int slot = 0; slot < numSlots; slot++)
    {
        if (namesModel(cvarAt(slot, Key::ID).string, model->name))
        {
            found = slot;
            break;
        }
    }

    models.slotCache.emplace(model, found);
    return found;
}

int slotForName(const char* name)
{
    if (!name || !name[0])
    {
        return -1;
    }
    migrate();
    const auto find = [&]
    {
        for (int slot = 0; slot < numSlots; slot++)
        {
            if (namesModel(cvarAt(slot, Key::ID).string, name))
            {
                return slot;
            }
        }
        return -1;
    };
    if (!VR_OnMainThread())
    {
        return find();
    }
    WeaponSettings::FoundSlot& found = config.foundSlots[nameHash(name) % config.foundSlots.size()];
    if (found.generation == config.generation && !ZA_STRCMP(found.name, name))
    {
        return found.slot;
    }
    const int slot = find();
    if (ZA_STRLEN(name) < sizeof(found.name))
    {
        q_strlcpy(found.name, name, sizeof(found.name));
        found.generation = config.generation;
        found.slot       = slot;
    }
    return slot;
}

Key keyByName(const char* name)
{
    const bool main  = VR_OnMainThread() != 0;
    Key&       found = config.foundKeys[nameHash(name) % config.foundKeys.size()];
    if (main && !ZA_STRCMP(keyNames[static_cast<int>(found)], name))
    {
        return found;
    }
    for (int key = 0; key < numKeys; key++)
    {
        if (!ZA_STRCMP(keyNames[key], name))
        {
            if (main)
            {
                found = static_cast<Key>(key);
            }
            return static_cast<Key>(key);
        }
    }
    return Key::Count;
}

const char* keyName(Key key)
{
    const int k = static_cast<int>(key);
    return k >= 0 && k < numKeys ? keyNames[k] : "";
}

int fistSlot()
{
    if (config.fistCache != -2)
    {
        return config.fistCache;
    }

    config.fistCache = -1;
    for (int slot = 0; slot < numSlots; slot++)
    {
        if (modelmeta::identifyPath(cvarAt(slot, Key::ID).string) == modelmeta::Id::Hand)
        {
            config.fistCache = slot;
            break;
        }
    }
    return config.fistCache;
}

bool heldAtOrigin(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const int slot = slotForModel(model);
    return slot >= 0 && slot != fistSlot();
}

bool inheritable(Key key)
{
    switch (key)
    {
        case Key::ID:
        case Key::InheritFrom:
        case Key::HandAnchor:
        case Key::MuzzleAnchor:
        case Key::TwoHHandAnchor:
        case Key::WpnTextAnchor:
        case Key::WpnButtonAnchor:
        case Key::GunfxBarrelMask:
            return false; // (its own model's triangles)
        // The hand's place on the weapon is read from the model this slot draws (vr_view.cpp's holster grip zone): a
        // child takes its own.
        case Key::HandOffsetX:
        case Key::HandOffsetY:
        case Key::HandOffsetZ:
            return false; // (the model's own hand's place)
        default:
            return !reloadKey(key); // (a reload key: each gun's own, never a parent's)
    }
}

int inheritsFrom(int slot)
{
    if (slot < 0 || slot >= numSlots)
    {
        return -1;
    }
    const int from = static_cast<int>(cvarAt(slot, Key::InheritFrom).value) - 1;
    return from >= 0 && from < numSlots && from != slot && cvarAt(from, Key::ID).string[0] &&
                   ZA_STRCMP(cvarAt(from, Key::ID).string, "-1") != 0
               ? from
               : -1;
}

float value(int slot, Key key)
{
    if (slot < 0 || slot >= numSlots) // (a slot from the network past the table: mpfix C1)
    {
        return 0.f;
    }
    // Inherited (a chain of at most a few: no loops) where this slot's own is its default and that default is not
    // marked its own (QVR_WEAPON_OWN: an inheriting slot's own defaults were ignored before, its parent's taken).
    return cvarAt(ownerSlot(slot, key), key).value;
}

HandsInfo hands(int slot)
{
    HandsInfo out;
    if (slot < 0 || slot >= numSlots)
    {
        return out;
    }
    const int h = static_cast<int>(value(slot, Key::Hands));
    out.hands   = h >= static_cast<int>(Hands::Any) && h <= static_cast<int>(Hands::Pairable)
                      ? static_cast<Hands>(h)
                      : Hands::Any;
    if (static_cast<int>(value(slot, Key::TwoHMode)) == 2) // (Two-Handed: Not Allowed; vr_twohand.cpp WPN_2H_FORBIDDEN)
    {
        out.hands = Hands::OneOnly;
    }
    out.melee = value(slot, Key::Melee) != 0.f;
    return out;
}

void stopInheriting(int slot)
{
    if (inheritsFrom(slot) < 0)
    {
        return;
    }
    // Every inherited value made this slot's own, then no parent.
    float values[numKeys];
    for (int key = 0; key < numKeys; key++)
    {
        values[key] = value(slot, static_cast<Key>(key));
    }
    for (int key = 0; key < numKeys; key++)
    {
        const Key k = static_cast<Key>(key);
        if (!takesParents(slot, k, inheritsFrom(slot)))
        {
            continue;
        }
        if (inheritable(k))
        {
            Cvar_SetValueQuick(&cvarAt(slot, k), values[key]);
        }
        else if (inherits(slot, k)) // (a gun variant's anchors and the like: their text, a vector or a mask)
        {
            Cvar_SetQuick(&cvarAt(slot, k), cvarAt(ownerSlot(slot, k), k).string);
        }
    }
    Cvar_SetValueQuick(&cvarAt(slot, Key::InheritFrom), 0.f);
}

void dump_f()
{
    migrate(); // the config's settings as the game takes them
    if (Cmd_Argc() < 2)
    {
        int n = 0;
        for (int slot = 0; slot < numSlots; slot++)
        {
            const int from = inheritsFrom(slot);
            if (from >= 0)
            {
                Con_Printf("wofs slot %d (%s) inherits slot %d (%s)\n",
                           slot,
                           cvarAt(slot, Key::ID).string,
                           from,
                           cvarAt(from, Key::ID).string);
                n++;
            }
        }
        Con_Printf("wofs: %d slots inherit (vr_wofs_dump <slot> ... prints a slot's values)\n", n);
        return;
    }
    for (int arg = 1; arg < Cmd_Argc(); arg++)
    {
        const int slot = Q_atoi(Cmd_Argv(arg));
        if (slot < 0 || slot >= numSlots)
        {
            continue;
        }
        for (int k = 0; k < numKeys; k++)
        {
            const Key key   = static_cast<Key>(k);
            const int owner = ownerSlot(slot, key);
            if (owner == slot)
            {
                Con_Printf("wofs %d %s \"%s\"\n", slot, keyNames[k], cvarAt(slot, key).string);
            }
            else
            {
                Con_Printf("wofs %d %s \"%s\" <-%d (own \"%s\")\n",
                           slot,
                           keyNames[k],
                           cvarAt(owner, key).string,
                           owner,
                           cvarAt(slot, key).string);
            }
        }
    }
}

glm::vec3 vec(int slot, Key x, Key y, Key z)
{
    return {value(slot, x), value(slot, y), value(slot, z)};
}

float offsetScale()
{
    return (vr_world_scale.value / 1.25f) * (vr_gunmodelscale.value / 0.7f);
}

namespace
{

void onChanged(cvar_t* var)
{
    config.generation++;
    if (config.slots.keyOf(var) == static_cast<int>(Key::ID))
    {
        onIdChanged(var);
    }
}

[[nodiscard]] ModelTransform makeModelTransform(const qmodel_t* model)
{
    ModelTransform t;

    const auto& info = modelmeta::get(model);
    if (info.is(modelmeta::Id::Legholster))
    {
        t.k      = modelScale();
        t.active = true;
        t.scale  = glm::vec3{vr_leg_holster_model_scale.value};
        t.offset = {vr_leg_holster_model_x_offset.value,
                    vr_leg_holster_model_y_offset.value,
                    vr_leg_holster_model_z_offset.value};
        return t;
    }

    // (A part drawn on its gun: the gun's own Scale and offsets: slotForPart.)
    const int slot = isHandPart(info) ? fistSlot() : slotForPart(model);
    return slotTransform(slot);
}

} // namespace

ModelTransform slotTransform(int slot)
{
    ModelTransform t;
    if (slot < 0 || !mapresources::vrModels())
        return t;
    t.k      = modelScale();
    t.active = true;
    t.scale  = glm::vec3{value(slot, Key::Scale)};
    t.offset = vec(slot, Key::OffsetX, Key::OffsetY, Key::OffsetZ) + glm::vec3{0.f, 0.f, vr_gunmodely.value};
    return t;
}

ModelTransform modelTransform(const qmodel_t* model)
{
    const bool quakevr = mapresources::vrModels();
    if (!model || model->type != mod_alias || !quakevr)
    {
        return ModelTransform{};
    }
    // Made once per model (the name's slot, its settings), again when a setting it is made from changes.
    const float inputs[7] = {vr_world_scale.value,
                             vr_gunmodelscale.value,
                             vr_gunmodely.value,
                             vr_leg_holster_model_scale.value,
                             vr_leg_holster_model_x_offset.value,
                             vr_leg_holster_model_y_offset.value,
                             vr_leg_holster_model_z_offset.value};
    if (const auto it = models.transformCache.find(model);
        it != models.transformCache.end() && it->second.generation == config.generation &&
        ZA_MEMCMP(it->second.inputs, inputs, sizeof(inputs)) == 0)
    {
        return it->second.t;
    }
    const ModelTransform t    = makeModelTransform(model); // (may find the slots again: the cache emptied)
    TransformMemo&       memo = models.transformCache[model];
    memo.generation           = config.generation;
    ZA_MEMCPY(memo.inputs, inputs, sizeof(inputs));
    memo.t = t;
    return t;
}

} // namespace qvr::weapons

namespace qvr::twohand
{
// The free grip's mode for the weapon of `slot`: its own Other Hand Anywhere, else vr_weapon_anygrip_mode. A weapon the
// other hand may not aim (Two-Handed: Not Allowed) is only supported.
[[nodiscard]] bool twoHandsForbidden(int slot)
{
    // (syshands: weapons.txt's hands key, One Hand Only; Two-Handed: Not Allowed counts as it.)
    return slot >= 0 && weapons::hands(slot).hands == weapons::Hands::OneOnly;
}

[[nodiscard]] int freeModeFor(int slot)
{
    if (slot < 0 || twoHandsForbidden(slot))
    {
        return FREE_SUPPORT;
    }
    const float own  = weapons::value(slot, weapons::Key::AnyGripMode);
    const int   mode = static_cast<int>(own >= 0.f ? own : vr_weapon_anygrip_mode.value);
    if (mode == FREE_POLE && own >= 0.f)
    {
        return FREE_POLE; // (a weapon's own only: the global setting has no pole)
    }
    return mode < FREE_FOREGRIP || mode > FREE_RIGID ? FREE_FOREGRIP : mode;
}

bool poleWeapon(int slot)
{
    return slot >= 0 && freeModeFor(slot) == FREE_POLE;
}

} // namespace qvr::twohand
