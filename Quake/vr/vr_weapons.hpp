// vr_weapons.hpp -- per-weapon settings (vr_wofs_<key>_NN cvars) and per-model transforms.

#pragma once

#include "cvar_type.h"
#include <glm/vec3.hpp>
#include "q_defs.h"
#include "cvar.h"
#include "gl_model.h"

#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::weapons
{

inline constexpr int numSlots = 61; // (60 the drill; 37 the nail pistol, 38 the flare gun, 39 the heavy revolver, 40 its lava look
                                    // (nplava): AD support's melee weapons from 41, the four monster swords 47-50, the
                                    // flail 51, the dagger 52; Dwell support's Rotary Shotgun 53, Crystal Lance 54,
                                    // Rifle 55, the Crystal Lance as a lance 56, the Rotary Shotgun as a gauntlet 57;
                                    // the spear 58; the AD rocket soldier's launcher 59; the AD grenade soldier's launcher 60)

enum class Key : int
{
#define QVR_WEAPON_KEY(e, k) e,
#include "vr_weapons.inc"
#undef QVR_WEAPON_KEY
    Count
};

// Reads quakevr/data/weapons.txt into the table (every slot's values: the defaults; design review 3, archive/ROUND23.md
// "Weapons as data"). No cvars: each value has a stand-in cvar_t named vr_wofs_<key>_NN (NN = slot + 1) that the menus
// bind and the config, the console and the QC reach by that name (VR_CvarStandIn, VR_StandInSet; vr_cvars.cpp).
void registerCvars();
// The stand-in named `name` (vr_wofs_<key>_NN, any case), or null; `var` (a stand-in) set to `value` (false: not one);
// every stand-in (the config's writer and its tracking: vr_cvars.cpp). (A named value, vr_weaponvalues.inc: also by its
// old cvar name.)
[[nodiscard]] cvar_t*          findStandIn(const char* name);
bool                           setStandIn(cvar_t* var, const char* value);
[[nodiscard]] za::Span<cvar_t> standIns();
[[nodiscard]] int              slotsUsed(); // the slots holding a model's settings (vr_limits)

// Slot whose vr_wofs_id_NN names `model`, or -1.
[[nodiscard]] int slotForModel(const qmodel_t* model);
// The skin a held or holstered weapon `model` is drawn with, `clip` its rounds (-1 unknown): the flare gun's barrels
// fired (QC vr_flaregun.qc VR_FlareGun_Skin: 0 loaded, 1 the top fired, 2 both); 0 for the rest.
[[nodiscard]] int drawnSkin(const qmodel_t* model, int clip);
// The same, or for a part drawn on a gun (a magazine, its well, the auto pump's parts, the open super shotgun's parts:
// "progs/<prefix>_on_<gun>.mdl"), the gun's.
[[nodiscard]] int slotForPart(const qmodel_t* model);
// The slot whose ID is the model named `name` (-1: none), and a key by its name in the cvars ("w_mass"; Key::Count:
// none): the QC's weaponvalue builtin (vr_builtins.cpp).
[[nodiscard]] int         slotForName(const char* name);
[[nodiscard]] Key         keyByName(const char* name);
[[nodiscard]] const char* keyName(Key key); // ("muzzle_x": weapons.txt's and the stand-ins' name)

// The slot holding progs/hand.mdl: the empty hand, whose settings also place and scale the
// hand and finger models.
[[nodiscard]] int fistSlot();

// A weapon model with Weapon Offsets of its own (not the hand's): a hand holds it at its origin (the offsets bring its
// handle there), and it is drawn the same way lying in the world, so its handle is its origin wherever it is (a thrown
// or dropped weapon: the force grab pulls it by the handle).
[[nodiscard]] bool heldAtOrigin(const qmodel_t* model);

#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
// The weapon model a hand holds (0 off hand, 1 main hand), from the VR stats, and its slot.
[[nodiscard]] qmodel_t* heldModel(int hand);
[[nodiscard]] int       heldSlot(int hand);

#endif

[[nodiscard]] float value(int slot, Key key);

// How many hands the weapon of `slot` takes (weapons.txt's `hands` and `melee` keys, vr_weapons.inc; archive notes:
// docs/vr-port/archive/ROUND26.md, "syshands"): the one answer the headset's two-hand grip (vr_twohand.cpp), flat play
// (vr_flatplay.cpp oneHandOnly, meleeIn) and, through the same keys, the game code (vr_weaponutil.cpp VR_WeaponHands:
// a stuck blade's two-hand join, the armed grunts' pairing) read. Two-Handed: Not Allowed (`2h_mode` 2, the Weapon
// Offsets menu's) counts as OneOnly. No slot: Any, not melee.
enum class Hands : int
{
    Any         = 0, // one hand, a second may help; never one of a grunt's pair (the flare gun, the spear)
    OneOnly     = 1, // one hand, a second never joins (the empty hand)
    TwoRequired = 2, // both hands on it, never paired (the rocket launcher, the hammers, the chainsaw)
    Pairable    = 3, // one hand, a second may help, and a grunt may carry two (guns with guns, blades with blades)
};
struct HandsInfo
{
    Hands hands = Hands::Any;
    bool  melee = false; // a blade or a blunt weapon (swung: flat play's melee stance, a grunt pairs it with another)
};
[[nodiscard]] HandsInfo hands(int slot);

// A first start (no saved config): its settings are the defaults, of this version (no migration to run on them).
void markCurrent();

// The recoil settings before vr_wofs_version 74 (multipliers; archive/ROUND23.md, "Recoil in cm, degrees and seconds"):
// a slot's switch, Strength, Kick Back and Muzzle Rise (times the global vr_recoil_kick cm and vr_recoil_rise degrees),
// Return Time (s, the whole kick) and Recovery (times its way back from the peak).
struct OldRecoil
{
    float on{0.f};
    float strength{1.f};
    float kick{1.f};
    float rise{1.f};
    float time{0.15f};
    float recovery{1.f};
};
struct OldRecoilGlobals
{
    float kickCm{1.5f};
    float riseDeg{4.f};
};
// The same recoil in today's units: cm back, degrees up, seconds from the peak back to rest (takeRecoilUnits74).
struct NewRecoil
{
    float kickCm{0.f};
    float riseDeg{0.f};
    float returnTime{0.115f};
};
[[nodiscard]] NewRecoil convertRecoil(const OldRecoil& old, const OldRecoilGlobals& globals);
// A shot's kick (vr_weaponfx.cpp envelope): up in min(35 ms, 3/7 of its Return Time), then back to rest over its Return
// Time. Its seconds in all.
[[nodiscard]] inline float recoilKickSeconds(float returnTime)
{
    const float up = returnTime * (3.f / 7.f);
    return returnTime + (up < 0.035f ? up : 0.035f);
}
// How hard a recoil feels in the hand (vr_gunsfx.cpp's haptic punch): the mean of its kick back and rise in the units
// of a recoil's "strength 1" before vr_wofs_version 74 (1.5 cm, 4 degrees).
[[nodiscard]] inline float recoilFeel(float kickCm, float riseDeg)
{
    return 0.5f * ((kickCm > 0.f ? kickCm : 0.f) / 1.5f + (riseDeg > 0.f ? riseDeg : 0.f) / 4.f);
}
[[nodiscard]] OldRecoil oldRecoilDefault(int slot); // a slot's shipped values before 74
// The old values this start's config held (its lines over the old defaults) and whether this start converted them (a
// config from before 74): for vr_recoil_test.
[[nodiscard]] bool recoilMigrated(int slot, OldRecoil& old, OldRecoilGlobals& globals);
// An old config's line for a retired recoil cvar (vr_wofs_fx_recoil*_NN, vr_recoil_kick, vr_recoil_rise;
// VR_RetiredCvar): its value kept for the conversion. False: not one of them.
[[nodiscard]] bool retiredRecoilLine(const char* name, const char* value);
// An old config's line for the one two-handed recoil slider (vr_recoil_two_hand, vr_wofs_fx_recoil_2h_NN; until
// 2026-10-31; VR_RetiredCvar): its value set on each of the four that split it (kick back, muzzle rise, return time,
// haptic punch: vr_recoil_2h_*, Key::Recoil2h*). False: not one of them.
[[nodiscard]] bool retiredTwoHandLine(const char* name, const char* value);
// A config saved before 222 carries lines for the store keys nothing read and that are now out of the store
// (vr_wofs_<key>_NN of 2h_fxd_mh_ox/oy/oz, length, 2h_blade, fgr_open, fgr_thumb/index/middle/ring/pinky, fgr_x/y/z,
// 2h_fgr_open, 2h_fgr_thumb, and 2h_dispmd, 2h_fxd_ox/oy/oz, gunoff_x/y/z): VR_RetiredCvar drops each quietly, its
// value setting nothing. False: not one of them; the key's part is matched whole, so a line for a key that only starts
// with one of these (vr_wofs_fgr_thumb_across_NN, vr_wofs_fgr_bias_thumb_NN) is not taken for a removed one.
[[nodiscard]] bool removedKeyLine(const char* name);

// For the Weapon Offsets and Weapon Weights menu pages: a slot's cvar for a key, its settings back to their defaults,
// and its settings printed as vr_weapons.inc lines (to make them the shipped defaults). Each page resets and prints its
// own (Part): Weapon Weights the weight's keys (weightKey), Weapon Offsets the others.
enum class Part
{
    All,
    Offsets,
    Weights,
};
[[nodiscard]] bool weightKey(Key key); // Mass, Balance, Length (Span), the spring's multipliers, the damage multipliers
[[nodiscard]] cvar_t* cvar(int slot, Key key);
// The anchor keys (*_av: vr_anchor.hpp's text), and a slot's anchor text ("" for a bad slot or a key that is not one,
// which binds to the model's first vertex): what the drawing reads.
[[nodiscard]] bool        anchorKey(Key key);
[[nodiscard]] const char* anchor(int slot, Key key);
void                      resetSlotToDefaults(int slot, Part part = Part::All);

// Forgets the models' slots found (a game directory change reuses their slots; a model reload, a new map).
void resetCaches();
// Counts the changes to any weapon setting (vr_wofs_*) and resetCaches: what was made from them (Box3D's weapons'
// drawn boxes) is looked at again only when it changed.
[[nodiscard]] unsigned  settingsGeneration();
void                    printSlot(int slot, Part part = Part::All);
[[nodiscard]] glm::vec3 vec(int slot, Key x, Key y, Key z);

// Extra transform of an alias model, in the model's own space: Ironwail's
//   T(scale_origin) * S(scale)
// becomes
//   S(k) * T(offset) * T(scale_origin) * S(scale) * S(scale2)
// (only when connected to a Quake VR server) which reproduces the old engine's in-place aliashdr_t rescaling
// (hdr->scale = scale * s * k, hdr->scale_origin = (scale_origin + offset) * k) without touching the model cache.
struct ModelTransform
{
    bool      active{false};
    float     k{1.f};
    glm::vec3 offset{0.f};
    glm::vec3 scale{1.f};
};

[[nodiscard]] ModelTransform slotTransform(int slot);
[[nodiscard]] ModelTransform modelTransform(const qmodel_t* model);

// The weapon and hand models' scale (ModelTransform::k) relative to the defaults the offsets were
// tuned at (vr_world_scale 1.25, vr_gunmodelscale 0.7): offsets between the models (fingers, the
// hand on a weapon, muzzles, foregrips) scale with it, so they stay attached at any world scale.
[[nodiscard]] float offsetScale();

// Round 21, third pass: the overlap sliders (GripOverlap, a hotspot's) are shares of this many centimetres, the depth
// the fingers and palm may sink into a weapon; their default (today's snug fit, 0.3 cm).
inline constexpr float maxOverlapCm   = 1.f;
inline constexpr float defaultOverlap = 0.3f;

// The weapon's hotspots (round 21): where the other hand may hold it. A grip's point p is drawn at
//   R_EntityMatrix(weapon) * [mirror] * S(k) * T(Offset + (0, 0, vr_gunmodely)) * p
// (the weapon's model space, as its vertices are drawn, before its Scale).
inline constexpr int maxHotspots = 4;
enum class HotspotType : int
{
    None = 0,
    Grip = 1, // a point the other hand holds (a foregrip, a pump, a magazine): it aims the weapon with the holding hand
    Blade = 2, // the half-sword grip along the blade
    Cup   = 3  // a two-handed pistol grip: the other hand under and round the holding hand's grip; no two-handed aim
};
enum class HotspotStyle : int
{
    Wrap     = 0, // the fingers and the thumb wrap round it
    ThumbTop = 1  // the thumb along the top
};
struct Hotspot
{
    HotspotType  type{HotspotType::None};
    glm::vec3    pos{0.f};    // a grip's point; a blade's: x the share of the way from the hand to the tip
    float        bias{0.f};   // units off the distance it is picked by
    glm::vec3    angles{0.f}; // the helping hand's turn there (pitch, yaw, roll: degrees)
    HotspotStyle style{HotspotStyle::Wrap};
    // Round 21, third pass: how far the hand holding it may sink into the weapon (0..1: 0 none, 1 maxOverlapCm), and
    // that hand's drawn pose moved (x y z) and turned (pitch yaw roll) once it holds it: visual only.
    float     overlap{defaultOverlap};
    glm::vec3 visualPos{0.f};
    glm::vec3 visualAngles{0.f};
    // The fingers set by hand there (no solve): each finger's curl (thumb, index, middle, ring, little: 0 open .. 1
    // closed) and the thumb across the palm (0 .. 1).
    bool  manual{false};
    float curl[5]{0.f, 0.f, 0.f, 0.f, 0.f};
    float thumbAcross{0.f};
    // How sticky it is once held: times how far the helping hand may go off it, out of line and past the muzzle before
    // it lets go (sticky grips, with vr_2h_sticky*: vr_twohand.cpp). 1: as every grip.
    float sticky{1.f};
    // A Cup that aims (Two-Handed Aim): ahead of the holding hand, the two hands aim the weapon by the line between
    // them as at a Grip (vr_view_weapon.cpp, vr_twohand.cpp); false, a cup: the holding hand alone aims it.
    bool cupAim{false};
    // A Grip the hand holds without following the weapon's firing animation (frame 0 assumed): a barrel that spins
    // beside it would turn the hand.
    bool still{false};
};
// field: 0 type, 1..3 x y z, 4 bias, 5..7 pitch yaw roll, 8 style, 9 overlap, 10..12 visual x y z, 13..15 visual pitch
// yaw roll, 16 manual, 17..21 the fingers' curls, 22 the thumb across, 23 the stickiness (times), 24 a cup's two-handed aim, 25 still (ignores the animation)
inline constexpr int hotspotFields = 26;
[[nodiscard]] Key    hotspotKey(int index, int field);
[[nodiscard]] bool   isGripType(HotspotType type); // a point the other hand holds: Grip or Cup
// A Blade hotspot's zone along the line from the holding hand to the weapon's tip (shares of the way): from
// max(0.3, X - 0.3) to its Y, where it ends (0: 1.05, just past the tip; the crowbar's ends short of its hook).
[[nodiscard]] float   bladeFrom(const Hotspot& h);
[[nodiscard]] float   bladeTo(const Hotspot& h);
[[nodiscard]] Hotspot hotspot(int slot, int index);
void                  setHotspot(int slot, int index, const Hotspot& h);

// The slot whose own value of `key` `slot` uses (itself, or what it inherits it from).
[[nodiscard]] int ownerSlot(int slot, Key key);

// One rule for reads and writes (weaponslots, 2026-12-12; his drill's hotspots went to the chainsaw's slot while the
// drill read its own): an edit of `slot`'s `key` lands where `slot` reads it. EVERY editing path goes through these
// (the menus' rows, the hotspot at the hand, the posing mode, the sight alignment, the resets and prints, the studio);
// cvar() is the slot's own stand-in (the table's: migrations, the listings, the ID). editCvar: the stand-in `slot`
// reads `key` from now (ownerSlot's; null for a bad slot). edit: `write(var)` sets it; a value written as its own
// default gives way to the parent's again, and is then written there (where the slot reads it now). setValue: a number
// so. ownership: a stamp of where an inheriting slot reads each key (0: it inherits nothing), for a page showing
// editCvar rows to build itself again when one moved. vr_wofs_test proves it over every weapon, key and path.
[[nodiscard]] cvar_t* editCvar(int slot, Key key);
template <typename Write>
void edit(int slot, Key key, Write&& write)
{
    for (int tries = 0; tries < 3; tries++)
    {
        cvar_t* const var = editCvar(slot, key);
        if (!var)
        {
            return;
        }
        write(*var);
        if (editCvar(slot, key) == var)
        {
            return;
        }
    }
}
void                   setValue(int slot, Key key, float value);
[[nodiscard]] unsigned ownership(int slot);
// The slots sharing `slot`'s value of `key` with it (they read the same stand-in): `slot`'s family (its parent, its
// parent's other looks, its own looks), for the pages' "shared with" line and the test.
[[nodiscard]] bool sharesWith(int slot, int other);

// Round 21, second pass: the slot whose settings `slot` inherits (InheritFrom; -1 none), whether a key is inherited
// (all but the model's name, InheritFrom and the models' vertex indices), and every inherited value made the slot's
// own, inheriting no more.
[[nodiscard]] int  inheritsFrom(int slot);
[[nodiscard]] bool inheritable(Key key);
// Whether `slot` can take `key` from the slot it inherits: an inheritable key, or any but its ID and parent when it
// draws a gun variant of its parent's model (vr_gunvariants.inc: one model per gun).
[[nodiscard]] bool inherits(int slot, Key key);
void               stopInheriting(int slot);

// vr_wofs_dump [slot ...] (slots as vr_weapons.inc numbers them, from 0): every key's value the game uses for each slot
// listed, with the slot it comes from where inherited; with none, the slots that inherit and from which (Debug menu).
void dump_f();
// vr_wofs_check, vr_wofs_test (vr_weapons_test.cpp; Debug menu): no weapon with a model of its own inherits; every edit
// of every weapon's settings, by each editing path, lands where that weapon reads it and on no other weapon.
void check_f();
void test_f();

// The direction a weapon's shots go (its projectiles and beams too): the hand's aim `aimRot` (Quake angles) turned by
// the slot's Shot Pitch (up) and Shot Yaw (left), in the aim's own frame, the yaw mirrored for a weapon held `mirrored`
// (the off hand). `aimRot` itself for no slot or the empty hand, or with both 0. Nothing drawn moves with it.
[[nodiscard]] glm::vec3 shotAngles(const glm::vec3& aimRot, int slot, bool mirrored);

// Every weapon's Pitch is tuned with the drawn model turned up by `gunModelPitchBase` (most guns' Pitch is about -7 to
// undo it): the models are always drawn with that. (Gun Model Pitch, vr_gunmodelpitch, turned the gun, hand and aim
// past it; moved into Hand Pitch at configVersion 203 and retired: vr_cvars.cpp.)
inline constexpr float gunModelPitchBase = 7.f;

// The weapon as it sits in a holster, per kind of holster (the HipHolster*, UpperHolster*, ShoulderHolster* keys): moved
// (units: x off the body, y outwards, z up) and turned about its grip (pitch, yaw, roll: degrees), in the holster's frame
// after the holster's own turn; the view mirrors y, yaw and roll for the left holsters. field 0..5: x y z pitch yaw roll.
enum class HolsterKind : int
{
    Hip      = 0,
    Upper    = 1,
    Shoulder = 2
};
inline constexpr int holsterKinds    = 3;
inline constexpr int holsteredFields = 6;
struct HolsteredPose
{
    glm::vec3 offset{0.f};
    glm::vec3 angles{0.f}; // pitch, yaw, roll
};
[[nodiscard]] Key           holsteredKey(HolsterKind kind, int field);
[[nodiscard]] HolsteredPose holsteredPose(int slot, HolsterKind kind); // zero for no slot


} // namespace qvr::weapons
