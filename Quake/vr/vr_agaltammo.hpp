// vr_agaltammo.hpp -- altammo: the toolgun's Alt Ammo for the armed humanoid it spawns (QC-side
// Quake/game/vr_armedgrunt_altammo.cpp reads it as the spawn arms it; docs/vr-port/archive/ROUND26.md "altammo").
#pragma once

namespace qvr::agaltammo
{
// While the toolgun's spawn makes an armed humanoid (vr_toolgun_pick.inc spawnChoice): 1 its weapons loaded with their
// alternative ammo where they have one, 0 never (no roll); -1 (else, always): the skill's or the arena wave's chance.
extern int toolgunForce;
} // namespace qvr::agaltammo
