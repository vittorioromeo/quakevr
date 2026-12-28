// decls/ad_mon_spider.h -- the game functions of ad/ad_mon_spider.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_spider_runpause ();
void ad_spider_checkpause (float);
void ad_spider_spitacid (game::Ent, float);
void ad_spider_melee ();
void ad_Spider_JumpTouch ();
void ad_spider_droptouch (game::Ent);
void ad_spider_wakeup (game::Ent);
void ad_spider_growangle (game::Ent);
void ad_spider_grow (game::Ent);
void ad_spider_pain (game::Ent, game::Ent, game::Ent, float);
void ad_spider_die ();
void ad_monster_spider ();
void ad_monster_wraithminion ();
void ad_setup_spider ();
void ad_minion_spider (glm::vec3, game::Ent);
} // namespace qc
namespace qct
{
void ad_spider_runpause ();
void ad_spider_checkpause ();
void ad_spider_spitacid ();
void ad_spider_melee ();
void ad_Spider_JumpTouch ();
void ad_spider_droptouch ();
void ad_spider_wakeup ();
void ad_spider_growangle ();
void ad_spider_grow ();
void ad_spider_pain ();
void ad_spider_die ();
void ad_monster_spider ();
void ad_monster_wraithminion ();
void ad_setup_spider ();
void ad_minion_spider ();
} // namespace qct
