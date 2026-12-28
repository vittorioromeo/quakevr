// decls/copper_cu_m_ogre.h -- the game functions of copper/cu_m_ogre.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_OgreGrenadeExplode ();
void cu_OgreGrenadeTouch ();
glm::vec3 cu_OgreAimGrenade (glm::vec3, float);
void cu_OgreFireGrenade (game::Ent);
void cu_ogre_dropammo (game::Ent);
void cu_chainsaw (float);
float cu_OgreCheckAttack (game::Ent);
void cu_ogre_pain (game::Ent, game::Ent, float);
void cu_ogre_die (game::Ent);
void cu_ogre_melee ();
void cu_monster_ogre_spawn ();
void cu_monster_ogre_spawner ();
void cu_monster_ogre ();
void cu_monster_ogre_marksman ();
} // namespace qc
namespace qct
{
void cu_OgreGrenadeExplode ();
void cu_OgreGrenadeTouch ();
void cu_OgreAimGrenade ();
void cu_OgreFireGrenade ();
void cu_ogre_dropammo ();
void cu_chainsaw ();
void cu_OgreCheckAttack ();
void cu_ogre_pain ();
void cu_ogre_die ();
void cu_ogre_melee ();
void cu_monster_ogre_spawn ();
void cu_monster_ogre_spawner ();
void cu_monster_ogre ();
void cu_monster_ogre_marksman ();
} // namespace qct
