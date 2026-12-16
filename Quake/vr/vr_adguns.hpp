// vr_adguns.hpp -- AD support: Arcane Dimensions' armed soldiers' guns as weapons (QC vr_ad_enemyguns.qc,
// WID_ADROCKET..WID_ADFUMIGATOR), each a model of its own made as it loads from the player's own copy of AD's monster
// model (nothing of AD's written anywhere), as limb models are (vr_limbmodel.hpp).
//
// "<monster model>#gun<skin>" (progs/mon_soldier.mdl#gun4): the gun's triangles (the vertices vr_monstermods.cpp hides
// in the soldier's deaths) as its firing frame has them, laid as Quake VR's enemy guns are (make_enemyguns.py): the
// barrel along +x, up +z, the hand's place at the origin, scaled to a weapon's length; packed from the corner of the
// Quake VR gun whose weapon settings it inherited (vr_weapons.inc slots 27-31 until vr_wofs_version 45: now the
// variants'). Its one skin the monster's <skin> (the soldier of that kind's). One frame, no effects.
//
// "<AD weapon model>#gun0" (progs/w_dcrossbow.mdl#gun0, the crossbow knight's crossbow): one of AD's own weapon models
// authored sideways, whole and unscaled, turned a quarter about z to face +x as our guns do (vr_adguns.cpp
// turnedModels), so its weapon slot's offsets turn it about the same axes as every other gun's.

#pragma once

#include "q_types.h"
#include <glm/vec3.hpp>
#include "q_defs.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::adguns
{

inline constexpr const char* suffix = "#gun";

struct Built
{
    za::Vector<byte> file;
    int              verts{0}, tris{0};
    glm::vec3        lo{0.f}, hi{0.f}; // its box (model units: the hand's place at 0 0 0)
    glm::vec3        muzzle{0.f};      // the middle of its front end (vr_weapons.inc's MuzzleAnchor)
    bool cornerKept{false}; // packed from the settings' corner (else a vertex past it moved it: placement off)
};

// The gun of `base` (one of AD's soldiers' models, the release measured) in skin `skin`, from its file's bytes.
bool build(const char* base, int skin, const byte* src, za::SizeT size, Built& out, const char*& why);

// Mod_LoadModel (VR_DerivedModelFile): the .mdl file of a gun model named so (allocated with VR_HeapMalloc), or null.
[[nodiscard]] byte* derivedFile(const char* name, unsigned int* path_id);


// vr_adgun_models: each gun made now, its triangles, box and muzzle (the weapon settings' anchors).
void info_f();

// The guns as variants of our burst rifle (vr_adgunart.cpp; archive/ROUND22.md, "AD guns as burst rifle variants"):
// "progs/v_gruntgun.mdl#adv<n>", n the gun (WID_ADROCKET's order: 0 rocket, 1 grenade, 2 plasma, 3 defender,
// 4 the eliminator's (gone: an older save's "#adv4" is the centurion's, variantOf), 5 centurion, 6 pyro, 7 fumigator).
// Made as they load from Quake VR's v_gruntgun.mdl (its frame, grip and scale_origin, so slot 21's weapon settings hold
// them all) with each gun's own add-ons (a launch tube at the muzzle and an exhaust, the grenade launcher's muzzle from
// our v_rock.mdl and a grenade magazine, cathode tubes and coils, a pump and a shell carrier, a nozzle and a fuel
// canister) and its own skin (the rifle's recoloured, its add-ons' and decals painted: rockets, lightning, hazard
// stripes, flames, poison). Nothing written anywhere. The QC (VR_ADGun_Model) names these; the older
// "<monster model>#gun<skin>" guns above still load (saved games).
inline constexpr const char* variantSuffix = "#adv";
inline constexpr int         variantCount  = 8;
enum Variant : int
{
    Rocket,
    Grenade,
    Plasma,
    Defender,
    EliminatorLegacy, // (Vittorio, 2026-10-18: the same gun as the centurion's as the player's; its slot kept, read as Centurion)
    Centurion,
    Pyro,
    Fumigator
};

// The variant a model name is (-1: not one; the eliminator's old "#adv4" the centurion's).
[[nodiscard]] int variantOf(const char* name);

// Own standalone .mdl path for a variant that has its own authored model (Rocket, Grenade, Plasma, Defender, Centurion, Pyro, Fumigator), or null.
[[nodiscard]] const char* ownModelFile(const char* name);

// Mod_LoadModel: a variant's .mdl file (VR_HeapMalloc), or null (not a variant's name). Without its sources' files: the
// burst rifle's own file.
[[nodiscard]] byte* variantFile(const char* name, unsigned int* path_id);

// A fuelled variant's (the pyro's, the fumigator's) hose inlet in its model (a pipe under the receiver between the grip
// and the stock) and the way the hose leaves it (model space: down and back). False for the others.
[[nodiscard]] bool hoseInlet(int variant, glm::vec3& at, glm::vec3& dir);

// The pyro's pilot light's tip in its model (vr_adtank.cpp: its small flame's particles); false for the others.
[[nodiscard]] bool pilotLight(int variant, glm::vec3& at);

// A variant's firing feel (Vittorio, 2026-10-18: each fires as what it is): slot 21's recoil and muzzle flash (every
// variant's weapon settings) scaled (vr_weaponfx.cpp), the flash's model (null: the shared one; the plasma guns' a copy
// of it in their colour), its light's colour and reach (vr_client.cpp VR_TuneDlight), and what leaves the gun with a
// shot (vr_weaponfx.cpp): `burst` particles at the muzzle in `colour`, and for the rocket a back-blast out of its exhaust
// (`exhaust`, `exhaustDir`: model space).
struct FireFeel
{
    enum Burst : int
    {
        None,
        Rocket,
        Grenade,
        Electric,
        Shotgun
    };
    float       recoil{1.f}, recoilTime{1.f};
    float       flash{1.f}, flashTime{1.f};
    const char* flashModel{nullptr};
    glm::vec3   light{1.f, 0.85f, 0.6f};
    float       lightRadius{1.f};
    Burst       burst{None};
    glm::vec3   colour{1.f};
    bool        backBlast{false};
    glm::vec3   exhaust{0.f}, exhaustDir{-1.f, 0.f, 0.f};
};
[[nodiscard]] const FireFeel& fireFeel(int variant);

// The plasma guns' muzzle flashes: "progs/vr_muzzleflash.mdl#adf<n>" (n the variant): our flash's model with its skin
// in that gun's colour (its fullbright colours), made as it loads; null for any other name.
inline constexpr const char* flashSuffix = "#adf";
[[nodiscard]] byte*          flashFile(const char* name, unsigned int* path_id);

// vr_adgun_variants: each variant made now (triangles, vertices, its box, whether the settings' corner held, the time).
void variants_f();

// Shared loose, player and enemy tanks (vr_adtank.hpp): "progs/vr_fueltank.mdl#6"
// (the pyro's, red) and "#7" (the fumigator's, green), made as it loads: the back tank's bottle (vr_adtank.cpp) as an
// alias model, upright along +z round its middle (the origin), its hose's outlet under it. 12 sides, 3 rects of skin.
inline constexpr float       tankRadiusM = 0.06f, tankHeightM = 0.27f, tankNeckM = 0.03f;
inline constexpr const char* tankSuffix = "vr_fueltank.mdl#";
[[nodiscard]] int            tankVariantOf(const char* name); // Pyro, Fumigator; -1 not a tank's
[[nodiscard]] byte*          tankFile(const char* name, unsigned int* path_id);
// The tank model's outlet (model units: the end of the neck under it), for the world hose.
[[nodiscard]] glm::vec3 tankOutlet();

} // namespace qvr::adguns

namespace qvr::adcrossbow
{
// The frames vr_adguns.cpp adds to the turned crossbow (1 released, 2 the snap past it), named so.
inline constexpr int         addedFrames             = 2;
inline constexpr const char* frameNames[addedFrames] = {"xbow_loose", "xbow_snap"};

} // namespace qvr::adcrossbow
