#pragma once

// vr_meleeaudit.hpp -- the melee audit's logger (docs/vr-port/MELEE_AUDIT_1211.md; Debug > Tests): measures, changes
// nothing. vr_meleeaudit_log 1: each client frame, one "MA|" line per living armed humanoid (knights and death knights
// are, by vr_agknight / vr_agdknight): the game time, its act (2 a swing, 6 a thrust...), when it began, its swing
// kind, its blow dealt yet, its held weapon's drawn hand and tip, and the gap between that blade and the player's box
// (units; <= 0 touching). Misc/quakevr/meleeaudit/swings.py turns the lines into the per-kind timing table.

#include <glm/vec3.hpp>

namespace qvr::meleeaudit
{
// Armed humanoid `edictNum`'s held weapon as drawn (the trail's and the log's): its hilt end and its tip (world);
// false: none held or drawn. The Rig Studio's swing trail (Swing Keys) reads it too.
bool blade(int edictNum, glm::vec3& hilt, glm::vec3& tip, glm::vec3* hand = nullptr);
void init();
void frame(); // vr_main's client frame: the lines (nothing while vr_meleeaudit_log is 0)
} // namespace qvr::meleeaudit
