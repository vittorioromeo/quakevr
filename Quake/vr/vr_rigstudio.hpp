// vr_rigstudio.hpp -- the Rig Studio (docs/vr-port/RIGSTUDIO.md; `vr_rigstudio`, Debug > Tools): a flat-screen editor,
// in the game, for the rigged humanoids' skeletons, skin weights, poses and animations, with Dear ImGui (vr_imgui.hpp).
// It loads a room (vr_rigstudio_map), stands a frozen armed humanoid (or any monster with a rig) in it and edits its
// model's data (vr_rigdata.hpp): the rest pose's bones and limits, the vertices' weights, named poses, override tracks
// on its own animations and new keyed sequences, saved to quakevr/rigs and quakevr/anims and drawn by the game at once
// (vr_rigseq.hpp). Its camera is Blender's (the middle mouse orbits, Shift pans, the wheel zooms, F frames, the numpad
// snaps). Closed, none of it runs: ImGui is made only when it first opens.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "render.h"
#include "vr_rigpose.hpp"
#include "vr_posestudio.hpp"

struct edict_s; // (progs.h: edict_t)
namespace qvr::rig2
{
struct Rig;
}

namespace qvr::rigstudio
{

void init();     // its commands (and the data's: vr_rigdata_*, vr_rigseq_*)
void shutdown(); // VR_ClientShutdown: closed, ImGui let go

[[nodiscard]] bool active();

// VR_BeginFrame (after the input events): the studio's frame (ImGui's, its windows, the camera, the edits).
void clientFrame();
// VR_ServerFrameEnd: its scene (the room's load, the subject made, held where it stands).
void serverFrame();
// VR_OnSpawnServerBeforeLoad: a map loading (the subject gone with its edicts: staged again in the new map).
void beforeLoad();
// Before a save is written: the Compare grid's and a scan's humanoids gone (never in a save; rigposes).
void beforeSave();
// VR_OnLoadGame: a saved game loaded: the studio's stand-ins a save held are removed (rigposes).
void afterLoad();
// QC's hold query (weapondrawnpose 19) for entity `ent` (its kind and weapon class as QC tells them): the studio's
// hold on its subject (x the pose, y its phase, z Play's count, as posestudio::qcHold) into `out`. False: not the
// subject (the Pose Studio's answer stands).
[[nodiscard]] bool qcHold(int ent, int kind, int klass, glm::vec3& out);
// QC's weapondrawnpose(e, -1, 19) (VR_AGK_Hold): for entity `ent`, x the speed of a strike played by count (1), y the
// strike timeline's time into the held act (s, at 1x), z 1 while that timeline drives it (the studio's subject held in
// a strike or the Cast; 0 for anything else: QC's own play by count, as before).
[[nodiscard]] glm::vec3 strikeQuery(int ent);

// R_SetupAliasFrame's end (VR_AnimSmoothPinned): the subject drawn at the timeline's frames. False: not the subject.
bool pinned(const entity_t* e, const void* aliashdr, short* pose1, short* pose2, float* blend);

// relinkSkinned (vr_hitreact.cpp): the subject's arms as solved (its IK targets, grips and weapons, shown).
[[nodiscard]] bool wantsNotes();
// (rigsolve4) Use grip N's trial (vr_hitreact_skin.cpp, agarms::Targets::trials): the grip offset the pose key held by
// the studio's humanoid `ent` has on its weapon's (`slot`) two-handed hotspot `nth` (the first: the key's own; another:
// the one kept for it, zero if none). False: not a humanoid of the studio holding a key.
bool trialGrip(int ent, int slot, int nth, glm::vec3& pos, glm::vec3& turn);
void note(const posestudio::Note& n);
// relinkArms (vr_hitreact.cpp), for the subject drawn on the authored rig (Range of Motion: its model swapped
// to "<model>#rig2"): where its weapon `prop` in hand `side` (0 right, 1 left) goes (model space, `out`): on that rig's
// hand (the right on its `weapon` bone, the left on `weapon_l` or `hand_l`), the hand's rest grip frame
// (agarms::ragdollGrip) carried by the bone, the weapon at its grip offset `offset` (the Grip Editor's) from it.
// False: not the subject, or no rig or grip for that hand.
bool authoredWeapon(int ent, int side, int prop, const rigpose::Rigid& offset, rigpose::Rigid& out);

// VR_AliasPostTransform's end: alias entity `e` drawn with `matrix` (its model's vertices -> the world, column-major as
// R_EntityMatrix's): the subject's held weapons' kept (the aim lines read the barrel from the weapon as drawn).
void drawnMatrix(const entity_t* e, const float* matrix);

// vr_animsmooth.cpp's bone rows (kickInstance): the subject's bones as drawn (`posed` rest -> the frame, `kick` laid on
// after: nullptr none), kept for the overlays while Pose Keys draws the game's own pose (rigqol: his 11-30 words).
[[nodiscard]] bool wantsDrawn(const entity_t* e);
void               drawn(const entity_t* e, int numBones, const rigpose::Rigid* posed, const rigpose::Rigid* kick);

// VR_FlatAdsFov: the studio's ortho view's fov (else `basefov`).
[[nodiscard]] float fov(float basefov);

// The VR Pose Studio's Aim page (posepar2, docs/vr-port/POSE_PARITY.md): Align to Target on its subject, the flat
// studio's own solver (vr_rigstudio_aimline.cpp). vrAimSubject: each frame the page aims, the subject's note and the
// aim target (world; its weapons' drawn matrices kept from then on); vrAimError: weapon `hand`'s barrel off the target
// (degrees: yaw + left, pitch + up; false: not drawn); vrAlignStart: key `code` turned (Also Move: placed too) until
// the barrels point at the target (the caller keeps its own undo); vrAlignFrame: its steps (each frame); vrAlignResult:
// the last VR run's errors, true when it ended under 0.1 degrees.
void                      vrAimSubject(const posestudio::Note& n, const glm::vec3& aim);
[[nodiscard]] bool        vrAimError(int hand, float& yaw, float& pitch);
bool                      vrAlignStart(int code, bool alsoMove);
void                      vrAlignFrame();
[[nodiscard]] bool        vrAlignBusy();
void                      vrAlignCancel();
[[nodiscard]] const char* vrAlignStatus();
bool                      vrAlignResult(float& errR, float& errL);

// The Problems window's measure (rigqol) of note `n`'s key as it stands (the VR Pose Studio's Helpers page): its
// issues' bits (0: none) and their text ("hand out of reach 1.2 u, ...") in `out`.
unsigned keyProblems(const posestudio::Note& n, char* out, int size);

// The Problems and Compare windows' tools for the VR Pose Studio's Compare and Problems pages (posepar3): the weapons
// toolgun kind `tk` holds in class `klass` (false: none); one Auto-Fix round on note `n`'s key `code` shown in `pose`
// (false: nothing to move); the issues Auto-Fix moves a key for (keyProblems' bits: a hand out of reach, in the body).
bool vrWeaponsFor(int tk, int klass, int& code, int& code2);
bool vrAutoFixStep(const posestudio::Note& n, int code, int pose);
// Range of Motion's Sweep (the VR Pose Studio's Motion page): joint `b`'s angles `t` seconds into its sweep (each
// axis rest -> min -> max -> rest, then round the swing's edge); false: the sweep is over.
bool                      romSweepAngles(const ::qvr::rig2::Rig& rig, int b, float t, glm::vec3& out);
inline constexpr unsigned autoFixIssues       = 3u;
inline constexpr int      problemSettleFrames = 24; // frames a held key is given before it is measured

// The VR Pose Studio's bone pages (posepar4, vr_posebones.cpp: Timeline, Sequence, Bones, Bone, Display, Weights): the
// flat studio's document (vr_rigstudio_internal.hpp's `st`: the model's rig data, the timeline, the selection, the
// clipboards) bound to the VR subject while the flat studio is closed. vrBind: entity `ent`'s model taken (its data
// from the files the first time, then kept with its edits; false: no rig, or the flat studio open); vrFrame: the
// timeline played, the pose evaluated and drawn on it (rigseq::setStudio); vrUnbind: the game's own pose drawn again.
// vrUndoDepth: the document's undo steps (the VR studio's undo takes them back in its own order).
bool               vrBind(int ent);
[[nodiscard]] bool vrBound();
void               vrFrame();
void               vrUnbind();
[[nodiscard]] int  vrUndoDepth();
void               vrUndoTo(int depth); // undone (or redone) to that depth
// The bayonet kept on armed humanoid `e`'s one gun each frame (Subject > Bayonet; mode 0 as spawned, 1 on where one
// fits, 2 off): the flat studio's subject's, and the VR Pose Studio's Subject page's.
void keepBayonet(::edict_s* e, int mode);

} // namespace qvr::rigstudio
