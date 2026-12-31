#pragma once

// vr_agarmor.hpp -- armour for the armed humanoids, P0 (the spike; archive/ROUND22.md, "Armour for armed humanoids, P0"): shells
// made from the monster's own mesh on its authored rig (vr_rig2.hpp), drawn with the bones it is drawn with.
//
// The shells: Mod_LoadModel of "<model>#armor" (VR_SyntheticModel) makes a skeletal model of the .mdl's rest pose's
// triangles of each piece (the cuirass: the spine's and chest's skin weights; the helmet: the head's, above the brow),
// clipped where their weight crosses 0.5, subdivided, smoothed (Taubin; the edge along itself), never inside the body
// where it was: that surface is where its plates go (platesOf; archive/ROUND24.md, "The armour's look"): rows of separate bevelled
// slabs, each riding the weights under its middle. Textures: quakevr/progs/vragarmor.mdl's skins and their full-colour
// .png (0 green, 1 yellow, 2 red; made by Misc/quakevr/make_agarmor.py). Every piece's bones are its own slots of the model's
// bone list, so a piece is hidden by collapsing its slots (the body's `hidden` bones' way): one draw per armoured body.
//
// Drawn: every body drawn on its authored rig ("<model>#rig2", live, a ragdoll or the Rig Studio's subject) of a model
// with armour (P0: the grunt) gets an extra entity this frame (relink) whose bones are its source's as drawn (bonePoses:
// IK, its stretch, hit reactions, ragdolls, a hidden head alike). Who wears what: vr_agarmor (debug; 0 none, 1 green,
// 2 yellow, 3 red, 4 one of each by entity number), vr_agarmor_pieces (1 cuirass, 2 helmet), vr_agarmor_set per entity.
// Nothing is drawn while vr_agarmor is 0 and no entity was set.

#include "q_defs.h"
#include "common.h"
#include "edict.h"
#include "render.h"
#include "gl_model.h"

#include <glm/fwd.hpp>

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::agarmor
{

// Each piece its own bit of a mask (vr_agarmor_pieces, QC's .vr_ar_mask): 1 the cuirass, 2 the helmet, 4/8 the
// pauldrons (upper arms, left/right), 16/32 the bracers (forearms), 64/128 the thighs, 256/512 the shins. QC's
// vr_agarmor.qc has the same numbers.
enum Piece : int
{
    Cuirass   = 0,
    Helmet    = 1,
    PauldronL = 2,
    PauldronR = 3,
    BracerL   = 4,
    BracerR   = 5,
    ThighL    = 6,
    ThighR    = 7,
    ShinL     = 8,
    ShinR     = 9,
    NumPieces = 10,
};
inline constexpr int allPieces = (1 << NumPieces) - 1;
// A worn mask's bits past the ten slots: a beast's parts that break on their own (vr_beastarmour.cpp: the ogre's shins
// by side, the scrag's plate 8 back half and each of his tail's four segments; archive/ROUND26.md, "armourhits",
// "scragtail"). QC's VR_AR_SLOTS; the server's word and QVR_SVC_ARMOR's shorts carry all of them (15 bits: a short's
// positive range; humanoids never set them). QC keeps the wear's two levels in two fields (.vr_ar_wear, .vr_ar_wear2):
// 30 bits in one float would not be exact.
inline constexpr int NumMaskBits = 15;
inline constexpr int allMaskBits = (1 << NumMaskBits) - 1;
inline constexpr int exactPieces = 1 << NumMaskBits; // (give's pieces: these exactly, a beast's cuirass not grown to its cuirass group; QC VR_AR_EXACT)

// ---- The server's (P1: vr_agarmor.qc keeps each humanoid's type and pieces in .vr_ar_type and .vr_ar_mask) ----
// VR_ServerFrameEnd: each entity's armour (its fields) sent to the clients when it changed (QVR_SVC_ARMOR, reliable).
void serverFrame();
// VR_WriteClientSpawnState: every armoured entity's armour (after a clear), for a client coming in (a load, a new map).
void serverWriteAll(struct sizebuf_s* msg);
// The piece a hit at `at` on `ent` strikes (the bone of its vertex nearest, as drawn: box3d::boneAt); -1 none (no plate
// there: a hand, a foot, the pelvis), -2 no rig.
[[nodiscard]] int pieceAt(struct edict_s* ent, const float* at);
// The unbroken plate a shot that met `ent`'s model at `at` going along `dir` crossed first: on its line from before the
// body up to where it crosses the skin, each plate posed as drawn (its triangles); -1 none (it struck bare skin), -2 no
// shell. The one query for every shot (QC VR_AgArmor_Shot: PositionalDamage's point and direction).
[[nodiscard]] int shotPiece(struct edict_s* ent, const float* at, const float* dir);
// vr_agarmor_debug: every armoured body's unbroken plates drawn as shotPiece poses them (the view, each frame).
void debugDraw();
// The bones of `ent`'s rig piece `piece` rides (bits by its rig's index, as box3d::limbInfo's: the helmet the head, the
// cuirass the spine and the chest, a limb's plate its bone); 0 none (no rig). A cut taking one of them dislodges it.
[[nodiscard]] za::U32 pieceBones(struct edict_s* ent, int piece);
// Where piece `piece` of `ent` is now as a model of its own ("<model>#plate<piece>", derivedFile): `what` 0 its origin,
// 1 its angles (an alias model's). Players use the server avatar's body segments. Monsters use
// hitmodel's poses or their rest pose at the entity.
// 6, 7: half 0 / 1 of its split's middle (halfModel's model's origin; its angles 1's); '0 0 0' none. 8 (a beast's
// piece): {its scale as drawn, its box's diagonal as drawn, 0} (vr_beastarmour.cpp).
void plateWhere(struct edict_s* ent, int piece, int what, float* out);
// A broken plate's half (vr_agarmor_split; QC limbmodel(e, QVR_ARMOR_HALF - (2 * piece + half))): the model of half
// `half` (0, 1) of piece `piece` of `ent` (a player: vrbody.mdl's, its plates' debris) split along its kind's line
// (vr_agarmor_split_<kind>): "<model>#plate<piece>h<half>s<axis>" (derivedFile), a name kept for good; "" none (the
// helmet, no shell, too few plates to share).
[[nodiscard]] const char* halfModel(struct edict_s* ent, int piece, int half);
// The worn backpack (QC vr_wornpack.qc; box3d's wornPack): progs/backpack.mdl on `ent`'s back as its body is drawn now
// (its chest bone: drawnpose::bone, the authored rig's pose or its ragdoll's part as drawn; `drawn` false, or not drawn
// lately: the chest's frame as hitmodel's frame poses it, else its rest pose where it stands), behind its back's surface at
// its upper chest, its kind's vr_worn_backpack_<kind>_scale large, moved and turned by its _x/_y/_z/_pitch/_yaw/_roll. `origin`
// the pack model's, `axes` its forward, left, up; `mid`, `half` its box (half sizes along those axes). False: not a wearer.
// The enforcer wears its own pack (progs/vrenfpack.mdl, cut out of its model: enfpack) where the model had it.
[[nodiscard]] bool packWhere(struct edict_s* ent,
                             glm::vec3&      origin,
                             glm::mat3&      axes,
                             glm::vec3&      mid,
                             glm::vec3&      half,
                             bool            drawn = true);
// ... in its rest pose (the model's rest space, units): `restOrigin`, `restAxes` the pack model's place and turn there,
// `mid`, `half` its box in its own space (packModelBox). The bone it rides: packBone (the rig's "chest"; -1 none).
[[nodiscard]] bool packRest(struct edict_s* ent, glm::vec3& restOrigin, glm::mat3& restAxes, glm::vec3& mid, glm::vec3& half);
[[nodiscard]] int packBone(struct edict_s* ent);
// The pack model's box in its own space at `ent`'s kind's size (vr_worn_backpack_<kind>_scale), or progs/backpack.mdl's
// at `size`: its middle and half sizes (units). packEntityBox: the box of the pack entity `pack` by its model (the
// enforcer's own or backpack.mdl) at `size`.
void packModelBox(edict_t* ent, glm::vec3& mid, glm::vec3& half);
void packEntityBox(edict_t* pack, float size, glm::vec3& mid, glm::vec3& half);
// The weight of `ent`'s worn pack on its ragdoll (kg): vr_worn_backpack_mass, the enforcer's and the ogre's their own
// (vr_worn_backpack_enforcer_mass, _ogre_mass).
[[nodiscard]] float packMass(edict_t* ent);
// Mod_LoadModel (VR_DerivedModelFile): "<model>#plate<piece>"'s .mdl file (VR_HeapMalloc'd), or null.
[[nodiscard]] unsigned char* derivedFile(const char* name, unsigned int* path_id);
// Mod_LoadModel, before a model made by derivedFile is read (VR_SharedSkinsSource): the model whose skins its own are,
// byte for byte (progs/vragarmor.mdl, loaded now), whose textures it takes instead of uploading its own; else null.
[[nodiscard]] struct qmodel_s* skinSource(const char* name);

// ---- The client's ----
// QVR_SVC_ARMOR: [short entity, -1 all cleared][byte type][short pieces][short at 2/3 or under][short at 1/3 or under].
void parseEvent();
// The client's word on entity `num` (the tests: ragdollbone's QVR_ARMOR_CLIENT): `what` 0 its type, 1 its pieces, 2 its
// wear's pieces at two thirds or under (QC .vr_ar_wear), 3 at a third or under (.vr_ar_wear2); -1 none heard.
[[nodiscard]] int clientState(int num, int what);

// Mod_LoadModel's "<model>#armor" (vr_ragdoll.cpp VR_SyntheticModel). False: not one (or no rig, no armour for it).
[[nodiscard]] bool makeModel(qmodel_t* mod);
// VR_Rig2Swap, after the authored rig's swaps: an armour entity added for each armoured body drawn on it.
void prepare(); // VR_NewMap: prebuild #armor and #bridge models for precached authored-rig monsters
void relink();
// VR_AliasBonePoses: an armour entity's bones (its source's as drawn, a hidden piece's collapsed). 0: not one.
// `serial` (optional): the matrices' pose serial (questopt5-10: from its source's, VR_AliasBonePosesSerial; 0: none).
[[nodiscard]] int bonePoses(const struct entity_s* e, const float** matrices, za::U32* serial = nullptr);
// A view passed `e` over before it was posed: a joints' leather's bones aren't made with the others' then
// (bridgesAhead; another view that draws it has them made).
void passedOver(const struct entity_s* e);
// The body an armour entity (or a joints' leather entity) is drawn on (nullptr: not one).
[[nodiscard]] const struct entity_s* sourceOf(const struct entity_s* e);
// VR_Rig2Swap, before the authored rig's swaps: vr_agarmor_bend's pose on every armoured body (debug; the leather's look).
void benchPose();
// ---- The player's plates (vr_player_plates; archive/ROUND24.md, "The player's armour plates") ----
// The same generator on the player's body (progs/vrbody*: its own bones taken for a rig, the plates skinned on them, so
// they follow its IK); a look alone (QC vr_playerplates.qc keeps .vr_pp_type and .vr_pp_mask by .armorvalue, sent as
// above; the view's Entities::plate draw them and morph new ones in). The armour model over `body` ("<body>#armor",
// made when first asked; null: no shell).
[[nodiscard]] qmodel_t* playerArmorModel(qmodel_t* body);
// That model's bone slots: each one's bone (the body model's bone order) and piece. False: no shell yet.
[[nodiscard]] bool playerSlots(const qmodel_t* body, int& numSlots, const int*& slotBone, const int*& slotPiece);
// Joint leather for local and replicated bodies. With no destination, query the number of matrices.
[[nodiscard]] qmodel_t* playerBridgeModel(qmodel_t* body);
int                  playerBridgePosesInto(const qmodel_t* body, int pieces, const float* bones, int have, float* out);
inline constexpr int playerPlatesMostBones = 128; // the armour model's bones at most (vr_agarmor_internal's maxSlots)
inline constexpr int playerBridgeMostBones = 4 * 9 * 7; // the joints' leather's (bridgeMostVerts)

// Entity `num`'s armour: type 0 none, 1 green, 2 yellow, 3 red; `pieces` a mask of Piece bits; -1: vr_agarmor's again.
void setWorn(int owner, int num, int type, int pieces);
// A live game's monster `num` given armour `type` (0 none) on `pieces`, each pool full (QC VR_AgArmor_SetCmd; the server's
// word, as vr_agarmor_set and the Rig Studio's Armour menu set it). False: not a live monster (or no QC for it).
bool give(int owner, int num, int type, int pieces);
// Server mutation only. The caller supplies the player requesting the change.
bool giveFor(edict_s* player, int num, int type, int pieces);
// Its unbroken pieces now (QC .vr_ar_mask; 0 none, no armour or not a live entity).
[[nodiscard]] int entityPieces(int num);

// ---- The hand tweaks (quakevr/data/armour.txt: vr_armourdata.hpp) and the Armour Studio (vr_armourstudio.hpp) ----
// The tweaks changed: each shell made so far whose tweaks are not what it was made with made again, and the armour
// models with it (made again when next drawn).
void overridesChanged();
void invalidateModels(); // local model cache after shell changes
// The studio's subject (entity `ent`, 0 none): its body drawn `bodyAlpha` see-through (1 as it is), its pieces `pieces` (a
// mask of Piece bits, 0 none) outlined as vr_agarmor_debug draws them (their sleeves alone if `sleeve`, else their plates).
void studioView(int owner, int ent, float bodyAlpha, int pieces, bool sleeve, int part = -1, bool alone = false);
// The studio's picked piece as drawn now (the first of its pieces: a both-sides limb part's left one; none for a sleeve):
// its middle (world), and the map from its tweaks' space to the world's (armour.txt's offset `o` moves it by parent * o;
// its rotate is the tweaks' turn in that space). The Armour Studio's handle (vr_armourstudio_gizmo.cpp) is put by it.
[[nodiscard]] bool studioPartFrame(glm::vec3& centre, glm::mat3& parent);

void init(); // the commands (vr_agarmor_info, _check, _rebuild, _set)

// splitsync: the pieces seat `seat`'s last relink drew on entity `num` (0 none; -1 that seat drew nothing lately);
// `model` (if given) the wearer's model as drawn ("" none).
[[nodiscard]] int drawnPieces(int seat, int num, const char** model = nullptr);
// armfloat: the pieces seat `seat`'s last relink drew on entity `num` while it has a ragdoll published but with bones
// not its ragdoll's (a live or last pose: the plates standing where it died, the body lying). 0: none such.
[[nodiscard]] int drawnOffRagdoll(int seat, int num);
// armfloat2: plate (or joints' leather) draws in seat `seat`'s pass of an entity its own relink did not make this frame
// (another seat's, or a slot past its count: drawn unposed, the suit standing in its rest pose where the body's entity
// is). Counted since the game started; a test reads its growth.
[[nodiscard]] int strayDraws(int seat);
// ... and what it drew on `num`: 1 a ragdoll published, 2 posed by its ragdoll, 4 any plate drawn.
[[nodiscard]] int drawnFlags(int seat, int num);

} // namespace qvr::agarmor
