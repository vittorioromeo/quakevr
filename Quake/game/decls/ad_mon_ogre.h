// decls/ad_mon_ogre.h -- the game functions of ad/ad_mon_ogre.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_chainsaw (float, float);
void ad_ogre_melee (game::Ent);
void ad_OgreFireNails (game::Ent);
void ad_ogre_pain (game::Ent, game::Ent, game::Ent, float);
void ad_ogre_die ();
void ad_ogre_fishwakeup ();
void ad_monster_ogre_precache (game::Ent);
void ad_monster_ogre ();
void ad_monster_ogre_marksman ();
void ad_monster_ogre_flak ();
} // namespace qc
namespace qct
{
void ad_chainsaw ();
void ad_ogre_melee ();
void ad_OgreFireNails ();
void ad_ogre_pain ();
void ad_ogre_die ();
void ad_ogre_fishwakeup ();
void ad_monster_ogre_precache ();
void ad_monster_ogre ();
void ad_monster_ogre_marksman ();
void ad_monster_ogre_flak ();
} // namespace qct
