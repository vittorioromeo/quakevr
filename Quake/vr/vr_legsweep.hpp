// vr_legsweep.hpp -- the leg sweep (Combat > Knockdowns > Leg Sweep; docs/vr-port/archive/ROUND22.md, "Leg sweep"): a
// staff-like thing in a hand (a long gun, a crowbar, a sword's hilt, a plank) swept level and fast through a humanoid's
// lower legs knocks it down as a judo foot sweep does: its feet slide along the sweep, the rest of it topples over the
// other way (forward or backward of its own facing, whichever way the sweep goes past it). What counts as staff-like
// comes from the thing's own drawn shape (its length along its long axis and its slenderness) and the part that meets
// the legs (a blade's edge never sweeps).

#pragma once

struct edict_s;

namespace qvr::legsweep
{

void init();                     // vr_legsweep_table
void serverFrame(bool worldRan); // VR_ServerFrameEnd, before foegrab::serverFrame: the hands' things against the humanoids'
                                 // legs (paused, !worldRan: the hands' tracks forgotten: no sweep, none from the pause's move)

// Whether a sweep that is fast enough leaves `m` standing, by chance (its monster group's Knockdown Chance and Leg
// Sweep below 1: the Mini Bosses, the armed ogres; no roll at 1).
[[nodiscard]] bool keepsFeet(edict_s* m);

} // namespace qvr::legsweep
