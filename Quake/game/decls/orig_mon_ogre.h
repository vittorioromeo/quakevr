// decls/orig_mon_ogre.h -- the game functions of orig_mon_ogre.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void OgreGrenadeExplode ();
void OgreGrenadeTouch ();
void OgreGrenadeAim (game::Ent, game::Ent, glm::vec3 from);
void OgreFireGrenade (game::Ent);
void chainsaw (float);
void ogre_pain (game::Ent, game::Ent, float);
void OgreDrop ();
void ogre_die ();
void ogre_melee (game::Ent self);
void monster_ogre_precache ();
void monster_ogre_real (game::Ent self);
void monster_ogre (game::Ent self);
} // namespace qc
namespace qct
{
void OgreGrenadeAim ();
} // namespace qct
