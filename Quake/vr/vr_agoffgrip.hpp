// vr_agoffgrip.hpp -- which two-handed hotspot an armed humanoid's off hand holds (riggrip, archive/ROUND28.md "riggrip";
// RIGSTUDIO.md "Off-Hand Grip"). A weapon may have several (a Grip with a zone or a Cup each: view::secondGripAt, in the
// hotspots' order); Auto is the first, as before. The pick is per humanoid kind (agpose's) and weapon (beside the Weapon
// Holds); a stance pose may have its own. A pose key's grip offset (agpose GripPos, GripTurn) is measured from the
// hotspot it was tuned on, the first: on another hotspot the key's own is left alone and that hotspot's, kept here per
// key and weapon (none: zero, the hand on the hotspot), is used. All of it in vr_agrunt_offgrips (empty: Auto all over).
//
// The game decides it once a humanoid a frame (vr_builtins_held.inc: agposekey takes the grip offsets from here,
// agposesend tells the clients the hotspot in the off-hand block's 128), so every client, a save and both studios draw
// the same.

#pragma once

#include "Zancle/String/String.hpp"

#include <glm/vec3.hpp>

namespace qvr::agoffgrip
{

// The weapon's pick for kind `kind` and Weapon Offsets slot `slot`: 0 Auto, else the nth two-handed hotspot.
[[nodiscard]] int pick(int kind, int slot);
void              setPick(int kind, int slot, int nth);
// A pose's own pick (the override; `code` any key of the pose: overrideCode's is kept): false none. Set with `nth` -1
// to drop it; 0 says Auto for that pose.
[[nodiscard]] bool posePick(int code, int slot, int& nth);
void               setPosePick(int code, int slot, int nth);
// The pose whose override counts for key `code`, as the game adds its keys (QC VR_AGK_Keys: the first key added
// decides): Carry's while carried or running, the Ready / Aim's once fully raised and in a strike, the Pickup's and the
// Cast's own.
[[nodiscard]] int overrideCode(int code);
// The hotspot in effect (1..count; 1 is Auto's) for kind `kind` holding slot `slot` in the pose of `code` (-1: the
// weapon's pick only), of the `count` the weapon has. `missing`: a pick the weapon no longer has (Auto used).
[[nodiscard]] int inEffect(int kind, int slot, int code, int count, bool* missing);

// Key `code`'s grip offset on hotspot `nth` (2..) of slot `slot` (false: none kept, both zero), and it kept (zero: dropped).
bool keyGrip(int code, int slot, int nth, glm::vec3& pos, glm::vec3& turn);
void setKeyGrip(int code, int slot, int nth, const glm::vec3& pos, const glm::vec3& turn);

// The studio's subject (the flat Rig Studio's, the VR Pose Studio's): kind `kind` holding slot `slot` (`count`
// two-handed hotspots) in class `klass`; slot -1: none. While set, agpose::get and agpose::set (the studios' reads and
// edits) take a key of that kind and class in the space of the hotspot in effect: studioAlt says whether that is not
// the first (then `slot`, `nth`).
void               setStudio(int kind, int klass, int slot, int count);
[[nodiscard]] bool studioAlt(int code, int& slot, int& nth);

// Rows for Print (the cvar's text as the shipped default would be written); how many entries.
int dumpText(za::String& out);

void registerCommands();

} // namespace qvr::agoffgrip
