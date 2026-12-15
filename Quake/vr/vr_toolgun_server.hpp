#pragma once

#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif

#include <glm/vec3.hpp>
struct edict_s;
namespace qvr::toolgun
{
void forget(int num);
// Entity `num` (a ladder's rail or rung: the ladder) moved to `to` turned to `yaw` and let go of frozen, as the physgun
// moves one and lets go (its dragEnd: a permanent one's entry follows it); false if there is no such entity. Tests.
bool physgunMove(int num, const glm::vec3& to, float yaw);
// Server VM current. Returns zero for no hold.
[[nodiscard]] int serverHeld(int slot);
// The spawn list's entry `i` made standing at `feet` (units) turned to `yaw` (degrees), as the spawn tool makes it (the
// ragdoll tool's subject: vr_ragtool.cpp); null if it is not available or could not be made. `permanent`: also kept in
// the map's companion file, as the spawn tool keeps it with its Permanent switch on (vr_permanent.cpp; its test's).
// `asMap`: made as a map makes it, not as the tool does: a Grunt, Enforcer or Knight its armed replacement by the
// settings (vr_agrunt_repl, vr_agknight), as before toolsync (a scene's `spawn`, vr_scenario.cpp); a caller's
// progs::ToolSpawn still holds it plain.
edict_s* spawnEntryAt(int i, const glm::vec3& feet, float yaw, bool permanent = false, bool asMap = false);
// The Armed Humanoid page's armour (vr_toolgun_armed_armor, _pieces) on armed monster `e` just made, as the spawn tool
// puts it on its armed spawns (None strips the skill's roll too): the checklist scenes' armour (vr_scenario.cpp).
void armArmedSpawn(edict_s* e);
// sysaudit2: client slot `slot` left the server (VR_ClientReset): what his physgun held let go of (else a prop he held
// stayed pinned in the air, and a ragdoll on his spring).
void clientDropped(int slot);
} // namespace qvr::toolgun
