// decls/ad_mon_voreling.h -- the game functions of ad/ad_mon_voreling.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_voreling_runpause ();
void ad_voreling_checkpause (float);
void ad_voreling_spitacid (game::Ent, float);
void ad_voreling_melee ();
void ad_Voreling_JumpTouch ();
void ad_voreling_droptouch (game::Ent);
void ad_voreling_wakeup (game::Ent);
void ad_voreling_growangle (game::Ent);
void ad_voreling_grow (game::Ent);
void ad_voreling_pain (game::Ent, game::Ent, game::Ent, float);
void ad_voreling_die ();
void ad_monster_voreling ();
void ad_monster_shalrathminion ();
void ad_setup_voreling ();
void ad_minion_voreling (glm::vec3, game::Ent);
} // namespace qc
namespace qct
{
void ad_voreling_runpause ();
void ad_voreling_checkpause ();
void ad_voreling_spitacid ();
void ad_voreling_melee ();
void ad_Voreling_JumpTouch ();
void ad_voreling_droptouch ();
void ad_voreling_wakeup ();
void ad_voreling_growangle ();
void ad_voreling_grow ();
void ad_voreling_pain ();
void ad_voreling_die ();
void ad_monster_voreling ();
void ad_monster_shalrathminion ();
void ad_setup_voreling ();
void ad_minion_voreling ();
} // namespace qct
