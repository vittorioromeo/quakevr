// decls/ad_mon_bossidchthon.h -- the game functions of ad/ad_mon_bossidchthon.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_idchthon_tracking ();
void ad_idchthon_missile (glm::vec3);
void ad_idchthon_face (game::Ent);
void ad_idchthon_awake (game::Ent);
void ad_lightning_fire ();
void ad_lightning_use ();
void ad_monster_boss (game::Ent);
void ad_event_lightning (game::Ent);
void ad_teleporttrain_target (game::Ent);
void ad_teleporttrain_next (game::Ent);
void ad_misc_teleporttrain (game::Ent);
} // namespace qc
namespace qct
{
void ad_idchthon_tracking ();
void ad_idchthon_missile ();
void ad_idchthon_face ();
void ad_idchthon_awake ();
void ad_lightning_fire ();
void ad_lightning_use ();
void ad_monster_boss ();
void ad_event_lightning ();
void ad_teleporttrain_target ();
void ad_teleporttrain_next ();
void ad_misc_teleporttrain ();
} // namespace qct
