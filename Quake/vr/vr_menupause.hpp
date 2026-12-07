#pragma once

// vr_menupause.hpp -- vr_menupause_test (vr_menupause.cpp; archive/ROUND26.md "menupause"): the single player game paused by
// the menu holds the player's own animations (vr_gametime stands: timescale::gamePaused): flat-screen play's axe swing
// and swimming strokes stand while the menu is open and go on once it closes. Verdict "menupause_test: N passed, M
// failed".

namespace qvr::menupause
{

void init();  // the command: vr_menupause_test
void frame(); // vr_main's client frame: a running test's step (nothing otherwise)

} // namespace qvr::menupause
