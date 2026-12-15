// vr_meleeshow.hpp -- Show Melee Blades (vr_debug_melee_blades; Debug > Views): what each hand's blows strike with, live.
//
// QC sends, only while the view is on (vr_melee.qc VR_Melee_Show, from VR_Melee_Sweep; the builtin meleeshow), each
// hand's sweep this server frame: its blow line (the hand to the tip: VR_Melee_Line's, and the near end behind the
// hand), the lines the sweep tested (VR_Melee_Ribs: each striking point's way from the pose before to this one, the
// whole blade's) and a hammer's or mace's head box (admeleehead); and each blow that landed (the
// contact, its damage: VR_Melee_Landed, T_Damage_VRMelee). The view (vr_view.cpp) draws them: the blow line white idle,
// yellow while it moves as a blow (QC VR_Melee_ShowFast: VR_Melee_Decide would land one with its tip now: fast enough,
// the arm driving it, no wiggle), red with a blow just landed; the swept
// surface of the last few frames fading out in the same colours; a red dot where a blow landed, its damage above it.
// Off: nothing is sent or kept, and draw returns at once.

#pragma once

#include <glm/vec3.hpp>

namespace qvr::meleeshow
{

// From QC's builtin meleeshow(hand, what, a, b, v) (vr_builtins.cpp): what 0 begins the hand's frame (a the hand, b the
// tip, v 1 fast enough to strike); 1 its near end (a); 2 a swept line (a to b, v its thickness); 3 a head's box (a, b:
// admeleehead's low and high corners, shares of the line); 4 the head's line (a the hand, b the tip); 5 the head's
// model +y (a); 6 a blow landed (a where; v its damage, -1 not known: a wall, or the contact before the damage).
void add(int seatIndex, int hand, int what, const glm::vec3& a, const glm::vec3& b, float v);

// Show Melee Arcs (vr_enemy_melee_arc_show): an armed humanoid's swinging weapon (edict number `ent`) this server
// frame, from QC's builtin meleeshowfoe (vr_meleerules.qc VR_MeleeArc_ShowSwings): the same `what` as add's (0 begins
// its frame: a the grip, b the tip, v 1 in its blow's swing-through; 1 the butt; 6 its blow landed at a). Drawn as the
// player's sweeps are (draw), for as long. Off: nothing kept.
void addFoe(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v);

// The frames draw drew any armed humanoid's swing (the tests: meleeshowfoe's return; vr_enemy_melee_arc_status).
[[nodiscard]] int foeDrawnFrames();
// ... and the trail's segments it drew (the swept surface between two of a swing's frames; vr_enemy_melee_arc_status).
[[nodiscard]] int foeDrawnSegments();

// Multiplayer (mparcs): a remote client whose vr_enemy_melee_arc_show is on asks the server for the swings ("vr_meleearcs_want
// 1", from draw); the server sends each frame's addFoe records to those clients (QVR_SVC_MELEEARC: VR_WriteMeleeArcs in
// SV_SendClientDatagram), and the client keeps them as addFoe keeps them on the host. A listen host draws the server's own.
void init(); // the "vr_meleearcs_want" client command
// The server: a remote client draws the swings (QC sends them while this or the host's vr_enemy_melee_arc_show is on).
[[nodiscard]] bool remoteWanted();
// The server frame's start (VR_ServerFrameBegin): the last frame's records for the remote clients forgotten.
void serverFrameBegin();
// The client: QVR_SVC_MELEEARC's body.
void parseFoes();

// Hand `hand`'s (QC's: 1 main, 0 off) blow line as QC last sent it (within half a second): its near end, grip and tip.
// The blade shape editor's (vr_bladeedit.cpp) near end where the weapon has none of its own (the kind's).
[[nodiscard]] bool lastLine(int hand, glm::vec3& nearEnd, glm::vec3& grip, glm::vec3& tip);

// The same frame's first striking point (where its blade proper starts: an axe's head, a sword's blade past the guard):
// the editor's Blade Start where the weapon has none of its own. False if not sent.
[[nodiscard]] bool lastStrikeFrom(int hand, glm::vec3& at);

// Draws the hands' last frames (the view's, facing `eye`) while vr_debug_melee_blades is on, and the armed humanoids'
// swings while vr_enemy_melee_arc_show is on; nothing when both are off.
void draw(const glm::vec3& eye);

} // namespace qvr::meleeshow
