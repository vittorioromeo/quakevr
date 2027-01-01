# Official expansion QuakeC source provenance

Upstream: [id Software's Quake rerelease QuakeC](https://github.com/id-Software/quake-rerelease-qc).
Snapshot: `634eefab09a77eb7b5f5ca7078ba3d8784a91142`, downloaded with the author's approval on 2026-10-05.

The upstream repository declares GPLv2, the license of this repository ([LICENSE.txt](../../LICENSE.txt)). Its own copy
of the text (`QC/COPYING-rerelease.txt`) left the tree with the QuakeC and is in git history (before `ed5a18af4d`).
Retain the original copyright and license headers in adapted files; individual headers permit GPLv2 or later. The
manifests credit MachineGames 2021/2026.

The game code was converted from QuakeC to C++ on 2026-11-29. The list below names the C++ files; "same header" speaks
of the QuakeC files they were converted from. Native port changes are recorded in the task commits and expansion
implementation notes.

This source license covers the QuakeC code. Commercial PAKs, maps, models, sounds and localization tables
come from the player's owned Quake installation and are not included in the VR distribution.

Implementation status and validation are tracked in [EXPANSIONS.md](archive/EXPANSIONS.md), with player setup in
[INSTALL.md](../INSTALL.md).

The native Machine Horde implementation in Quake/game/vr_mg_horde.cpp adapts the approved quakec_mg1/horde.qc source,
retaining its original license header. Narrow Hunger, healing, death, key spending, item and intermission hooks adapt
the same snapshot's MG1 game code to the existing native VR inventory and monster constructors. Tests and the
contemporary seven-arena rotation are VR-port additions documented in archive/EXPANSIONS.md.

Dawn of the Machine (MG3) native port: Quake/game/vr_mg3_upgrades.cpp adapts the snapshot's quakec_mg3/mg3_upgrades.qc
(capacity upgrades), retaining its original license header; the capacity constants in Quake/game/vr_mg3_defs.cpp come
from quakec_mg3/defs.qc and client.qc. Upstream's parm10..15 state moved to parm51..56 (VR's hands own parm10..16).
Quake/game/vr_mg3_triggers.cpp adapts the map triggers of quakec_mg3/mg3_triggers.qc and triggers.qc (same header).
Quake/game/vr_mg3_items.cpp adapts quakec_mg3/mg3_items.qc and the lava suit of items.qc/client.qc (same header).
Quake/game/vr_mg3_weapons.cpp adapts quakec_mg3/mg3_weapons.qc (HIP_FireMjolnir: the Super Axe's blow, zombie and
finishing multipliers, second-hit lightning burst) and mg3_items.qc/mg3_triggers.qc (weapon_mjolnir's silent-teleport
pickup), retaining the original license header. Quake/game/vr_mg3_orb.cpp adapts quakec_mg3/monsters/mg3_orb.qc, its
ai.qc branches and boss_final.qc's pain_lightning (same header; its RANGE_FAR call of wiz_run1 is orb_run1 here).
Quake/game/vr_mg3_ghost.cpp, Quake/game/vr_mg3_sacrifice.cpp and Quake/game/vr_mg3_slime.cpp adapt mg3_player_ghost.qc,
mg3_sacrifice.qc with mg3_sacrifice_triggers.qc, and tarbaby.qc's slime (same header). Quake/game/vr_mg3_lavaman.cpp and
the .mg3_lavaman branches of Quake/game/rogue_lavaman.cpp adapt mg3_lavaman.qc and combat.qc's lava man rule (same
header). Quake/game/vr_mg3_supershambler.cpp adapts mg3_super_shambler.qc (same header). Quake/game/vr_mg3_bn.cpp adapts
the stock monsters' Dawn of the Machine and Bloody Nightmare changes (soldier, enforcer, hknight, wizard, shambler,
shalrath, ogre, zombie, combat.qc's pain rest; same header). Quake/game/vr_mg3_shub.cpp adapts
monsters/mg3_oldone_new.qc with combat.qc's boss_immune and weapons.qc's grenade on Shub (same header).
Quake/game/vr_mg3_shub_zombie.cpp adapts monsters/mg3_shub_zombie.qc and mg3_oldone_new.qc's func_breakable (same
header). Quake/game/vr_mg3_chthon.cpp adapts quakec_mg3/monsters/boss_final.qc (monster_boss_final, its teleport points
and trigger_boss_teleport), mg3_oldone_new.qc's get_org directions and ThrowGibVec for the finale's gibs, combat.qc's
killable-Chthon rule and weapons.qc's GrenadeTouch branch; Quake/game/triggers.cpp adapts triggers.qc's trigger_teleport
spawnflag 8 (teleport_activate) and Quake/game/vr_liquids.cpp ai.qc's SPAWNFLAG_NO_CONTENTS_DAMAGE (same header). Plan
and task list: [MG3.md](MG3.md).
