// vr_monsterdata.inc -- the monsters' per-class values (design review 3, step 3; archive/ROUND23.md, "Monsters as data"):
// QVR_MONSTER_VALUE(name, classname, key), each a value of quakevr/data/monsters.txt's `monster <classname>` block (its
// default there; the player's change in the config by `name`). `name` is its old cvar's: the C++ reads it as a cvar_t
// by that name (a stand-in, vr_monsterdata.cpp: not in the cvar list), and the menus, the config, the console and the
// QC's cvar handles reach it by that name. A new value: its line here and its key in its classname's block.
// Written by Misc/quakevr/monsters_data.py convert from vr_cvars.inc's rows.

// Monster Hitbox (Movement > Monster Hitbox; vr_hull.cpp monsterClasses, HULLS.md "Monsters"): a class's width
// against walls: -1 its own box's (QC setsize; the default), 0 Quake's hull, or 16 up.
QVR_MONSTER_VALUE(vr_mhull_army, monster_army, hull)
QVR_MONSTER_VALUE(vr_mhull_dog, monster_dog, hull)
QVR_MONSTER_VALUE(vr_mhull_ogre, monster_ogre, hull)
QVR_MONSTER_VALUE(vr_mhull_knight, monster_knight, hull)
QVR_MONSTER_VALUE(vr_mhull_hknight, monster_hell_knight, hull)
QVR_MONSTER_VALUE(vr_mhull_zombie, monster_zombie, hull)
QVR_MONSTER_VALUE(vr_mhull_wizard, monster_wizard, hull)
QVR_MONSTER_VALUE(vr_mhull_demon, monster_demon1, hull)
QVR_MONSTER_VALUE(vr_mhull_shambler, monster_shambler, hull)
QVR_MONSTER_VALUE(vr_mhull_shalrath, monster_shalrath, hull)
QVR_MONSTER_VALUE(vr_mhull_enforcer, monster_enforcer, hull)
QVR_MONSTER_VALUE(vr_mhull_fish, monster_fish, hull)
QVR_MONSTER_VALUE(vr_mhull_tarbaby, monster_tarbaby, hull)

// Small gibs per enemy (Gore > Small Gibs > Per Enemy; QC vr_smallgibs.qc VR_SmallGib_Mult): a monster's small gibs
// (smallgibs) and brain chunks (smallgibs_brains), times these. 1 as now, 0 none, 2 twice as many (a hit's, a
// gibbing's, and a head's bursts).
QVR_MONSTER_VALUE(vr_smallgibs_mult_grunt, monster_army, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_enforcer, monster_enforcer, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_dog, monster_dog, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_fiend, monster_demon1, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_ogre, monster_ogre, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_knight, monster_knight, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_hellknight, monster_hell_knight, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_vore, monster_shalrath, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_shambler, monster_shambler, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_scrag, monster_wizard, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_fish, monster_fish, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_gremlin, monster_gremlin, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_scourge, monster_scourge, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_eel, monster_eel, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_zombie, monster_zombie, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_mult_mummy, monster_mummy, smallgibs)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_grunt, monster_army, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_enforcer, monster_enforcer, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_dog, monster_dog, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_fiend, monster_demon1, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_ogre, monster_ogre, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_knight, monster_knight, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_hellknight, monster_hell_knight, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_vore, monster_shalrath, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_shambler, monster_shambler, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_scrag, monster_wizard, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_fish, monster_fish, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_gremlin, monster_gremlin, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_scourge, monster_scourge, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_eel, monster_eel, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_zombie, monster_zombie, smallgibs_brains)
QVR_MONSTER_VALUE(vr_smallgibs_brains_mult_mummy, monster_mummy, smallgibs_brains)

// A ragdoll's mass per monster class (Ragdoll Settings > Mass; vr_ragdoll_settings.cpp ragdollClasses):
// kg, -1 (Global) is vr_ragdoll_mass (the author, 2026-10-03: archive/ROUND21.md, "Ragdoll masses per monster").
QVR_MONSTER_VALUE(vr_ragdoll_army_mass, monster_army, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_knight_mass, monster_knight, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_ogre_mass, monster_ogre, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_enforcer_mass, monster_enforcer, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_hknight_mass, monster_hell_knight, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_dog_mass, monster_dog, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_wizard_mass, monster_wizard, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_zombie_mass, monster_zombie, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_demon_mass, monster_demon1, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_shambler_mass, monster_shambler, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_gremlin_mass, monster_gremlin, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_mummy_mass, monster_mummy, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_vore_mass, monster_shalrath, ragdoll_mass)
QVR_MONSTER_VALUE(vr_ragdoll_centroid_mass, monster_scourge, ragdoll_mass)

// A monster's lunges (QC vr_dirparry.qc VR_DRP_Lunge, by the name vr_mlunge_<classname>_<key>): runs of its frames in
// which a blow reads as a vertical line coming at you. A new one: these lines, its keys in its block.
QVR_MONSTER_VALUE(vr_mlunge_monster_dog_a_from, monster_dog, lunge_a_from)
QVR_MONSTER_VALUE(vr_mlunge_monster_dog_a_to, monster_dog, lunge_a_to)
QVR_MONSTER_VALUE(vr_mlunge_monster_dog_b_from, monster_dog, lunge_b_from)
QVR_MONSTER_VALUE(vr_mlunge_monster_dog_b_to, monster_dog, lunge_b_to)
QVR_MONSTER_VALUE(vr_mlunge_monster_demon1_a_from, monster_demon1, lunge_a_from)
QVR_MONSTER_VALUE(vr_mlunge_monster_demon1_a_to, monster_demon1, lunge_a_to)
