#pragma once

// vr_meleeaudit.hpp -- the melee audit's logger (docs/vr-port/MELEE_AUDIT_1211.md; Debug > Tests): measures, changes
// nothing. vr_meleeaudit_log 1: each client frame, one "MA|" line per living armed humanoid (knights and death knights
// are, by vr_agknight / vr_agdknight): the game time, its act (2 a swing, 6 a thrust...), when it began, its swing
// kind, its blow dealt yet, its held weapon's drawn hand and tip, and the gap between that blade and the player's box
// (units; <= 0 touching). Misc/quakevr/meleeaudit/swings.py turns the lines into the per-kind timing table.

namespace qvr::meleeaudit
{
void init();
void frame(); // vr_main's client frame: the lines (nothing while vr_meleeaudit_log is 0)
} // namespace qvr::meleeaudit
