// vr_poselineup.hpp -- the Pose Line-up (Debug > Pose Line-up; vr_pose_lineup <kind>): one armed humanoid kind, frozen in
// a straight line on vrragtriggers, one per weapon category (the Rig Studio's pose categories: fists, one- and
// two-handed melee, the chainsaw, a pistol, a rifle, a shoulder launcher, a sprayer, the laser cannon, the Widowmaker, a
// pole weapon, a pair of melee weapons, a pair of guns), the Pose Studio switched on, so every hold of a kind is
// tweaked in a row in the headset. Kinds and categories come from the armed monsters' table and the weapons' pose
// category (QC VR_AGPC_Class), so a new kind or category appears by itself.

#pragma once

namespace qvr::poselineup
{

void init(); // vr_pose_lineup [<kind>], vr_pose_lineup_text <kind> (prints the scene)

// The Debug > Pose Line-up page's rows: the kinds of the running game ("" when no game runs) and the console command
// each row runs (stable text).
[[nodiscard]] int         kindCount();
[[nodiscard]] const char* kindLabel(int k);
[[nodiscard]] const char* kindCommand(int k);

} // namespace qvr::poselineup
