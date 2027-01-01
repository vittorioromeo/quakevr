// vr_limbmodel.hpp -- limb gore's limb models (archive/ROUND21.md, "Limb gore"): a monster's limb cut off, as a model
// of its own, made as it loads from the player's own copy of the monster's .mdl (nothing of id's written anywhere).
//
// "<monster model>#limb<bone>" (progs/soldier.mdl#limb4): the triangles whose three corners are on the bones a cut at
// <bone> takes off (ragdoll::limbBones: the bone and every bone on it), in the ragdoll rig's rest pose (the .mdl's
// first frame), centred on ragdoll::limbMiddle; each cut (its own, and where a part of it went before) capped in blood:
// each triangle that crossed the cut with two corners on the limb gives a cap triangle from those two to that cap's
// middle, its texels a square of blood reds (one for each joint) appended under each skin. All limb models of a monster
// draw with one set of textures: "<monster model>#limbs"'s (wholeSuffix). Flags EF_GIB (a blood trail; a zombie's
// EF_ZOMGIB). One pose; a jointed limb's as many frames of it as it has bones: the entity's .frame says which bone is
// at its origin (vr_box3d_limb.cpp).

#pragma once

#include "q_types.h"
#include "q_defs.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_ragdoll_fwd.hpp"

namespace qvr::limbmodel
{

inline constexpr const char* suffix = "#limb";

// "<base>#limbs": the whole monster with the flesh of every joint's cut under its skins, never drawn nor precached: the
// owner of the textures that the monster's limb models draw with (VR_SharedSkinsSource loads it with the first of them).
inline constexpr const char* wholeSuffix = "#limbs";

// "<base>#limb<bone>" into `out` ("<base>#limb<bone>m<bones>" when `bones`, bits, is not all a cut at <bone> takes: a
// limb whose own end was cut off before, the hand gone from the forearm); false if it doesn't fit.
bool name(const char* base, int bone, za::U32 bones, char* out, za::SizeT size);

// The same name kept for good (a QC string, a precache's): the same pointer for the same name.
[[nodiscard]] const char* keptName(const char* base, int bone, za::U32 bones);

// Whether "<base>#limb<bone>" (of `bones`, 0 all) can be made: `base` has a ragdoll rig (loaded now if need be) and
// `bone` is a limb joint of it (ragdoll::limbJoint) with vertices of its own. Cheap after the first call (the rig is kept).
[[nodiscard]] bool available(const char* base, int bone, za::U32 bones = 0);

// What a limb's model was made of: its monster's rig, the joint cut and the bones it took (bits), and each of its
// vertices' on the monster's model (-1: the middle of its own cut's cap). False: not a limb's name, or it can't be made.
struct Piece
{
    const ragdoll::Rig* rig{nullptr};
    int                 bone{-1};
    za::U32             bones{0};
    za::Vector<int>     source;
};
[[nodiscard]] bool pieceOf(const char* name, Piece& out);

// Mod_LoadModel (VR_DerivedModelFile): the .mdl file of a limb model named so (allocated with VR_HeapMalloc), or null
// if `name` isn't one or it can't be made.
[[nodiscard]] byte* derivedFile(const char* name, unsigned int* path_id);

// vr_limb_models [<model>]: the limbs of a monster's model (the nearest dead or living monster's, else the grunt's),
// each one's triangles, cap and size, made now.
void info_f();
// SV_SpawnServer, the map's entities spawned (VR_OnSpawnServerSpawned): the whole limbs of every kind of monster the
// map has, made and precached now (vr_limbs_prebuild), not at the first cut (its frame: ~5 ms).
void prebuild();
// VR_ServerFrameEnd: a kind of monster first spawned after the map's load (vr_physics_spawn, the firing range's
// dispensers, AD's and MG3's spawners, monsters that appear later): its limbs built on the pool, then precached one a
// frame, not all at its first cut (vr_limbs_prebuild on).
void spawnFrame();
// VR_OnSpawnServerSpawned, before prebuild: spawnFrame's kinds and limbs of the last map forgotten.
void newMap();

} // namespace qvr::limbmodel
