// vr_shells.hpp -- spent shell casings: client-side debris thrown out of the local player's
// weapons -- the shotgun's port as it cycles a round, the super shotgun's breech as it is
// reloaded (on a flick reload thrown forward as the spin turns the barrels down, to fall in front
// of the player; never at the face) -- falling at real gravity, bouncing off the world with a
// quiet tink, rolling and settling on the floor, then fading out (vr_shells, vr_shells_life,
// vr_shells_sound). The QC says when (ejectcasings(), QVR_SVC_EJECT); where from and which way
// come from the weapon model the client draws in that hand. A pool of at most 64, drawn as
// alias entities (progs/vr_shell.mdl, Misc/quakevr/make_shell.py); resting ones cost nothing.

#pragma once

#include "q_defs.h"
#include "render.h"
#include "vr_view.hpp"

namespace qvr
{
class SeatCtx;
class SeatCtx;
class SeatCtx;
class SeatCtx;
class SeatCtx;
class SeatCtx;
class SeatCtx;
class SeatStep;
class WorldStep;
} // namespace qvr

namespace qvr::shells
{

// QVR_SVC_EJECT: casings out of a hand's weapon, now or after a delay.
void parseEject(const SeatCtx& ctx);
// QVR_SVC_EJECTOTHER: another player's casings out of his copy's weapon (syncfix2: mpavatar::drawnWeapon).
void parseEjectOther(const SeatCtx& ctx);

// A drawn frame, from the view set-up. Each seat's: its weapons' ejection ports followed (their speed goes into the
// casings) and what is due thrown out; then all the casings moved; then drawn into each seat's scene.
void step(const SeatStep& own, const view::ViewEntity (&weapons)[2]);
void step(const WorldStep& now);
void draw();

// A map's load (VR_NewMap): the casings' model and sounds loaded, not at the first shot.
void prepare();

// `e` is one of the casings (flatscreen play's model FOV: VR_FlatModelFovEntity).
[[nodiscard]] bool isCasing(const entity_t* e);

// Removes them all (a new map, a disconnect).
void clear();

// vr_shells_eject [hand] [count] [flick]: casings out of a hand's weapon, as the QC would (tuning).
void registerCommands();

// Casings in the world (vr_memstats).
[[nodiscard]] int liveCount();

// propguns2: casings thrown out of guns not in a hand (a revolver prop's ejector) since the game started (test 88).
[[nodiscard]] int gunCasingsThrown();

} // namespace qvr::shells
