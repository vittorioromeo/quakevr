// decls/ad_mon_xmas.h -- the game functions of ad/ad_mon_xmas_elf.cpp ... ad/ad_mon_xmas_snowman.cpp (4 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_elf_shot (game::Ent, float);
void ad_elf_melee ();
void ad_Elf_JumpTouch ();
void ad_elf_pain (game::Ent, game::Ent, game::Ent, float);
void ad_elf_die ();
void ad_monster_xmas_elf ();
void ad_raind_melee ();
void ad_raind_attack (game::Ent, glm::vec3);
void ad_raind_pain (game::Ent, game::Ent, game::Ent, float);
void ad_raind_explode ();
void ad_raind_die ();
void ad_raind_deadbody ();
void ad_monster_xmas_raindeer ();
void ad_SnowmMelee ();
void ad_SnowmFireNails (game::Ent);
void ad_snowm_pain (game::Ent, game::Ent, game::Ent, float);
void ad_snowm_explode ();
void ad_snowm_die ();
void ad_monster_xmas_snowman ();
void ad_santa_trigger ();
void ad_santa_seated (game::Ent);
void ad_SantaMelee ();
void ad_Santa_FireSnow (game::Ent);
void ad_santa_snowstart (game::Ent);
void ad_santa_pain (game::Ent, game::Ent, game::Ent, float);
void ad_santa_die ();
void ad_monster_xmas_santa ();
} // namespace qc
namespace qct
{
void ad_elf_shot ();
void ad_elf_melee ();
void ad_Elf_JumpTouch ();
void ad_elf_pain ();
void ad_elf_die ();
void ad_monster_xmas_elf ();
void ad_raind_melee ();
void ad_raind_attack ();
void ad_raind_pain ();
void ad_raind_explode ();
void ad_raind_die ();
void ad_raind_deadbody ();
void ad_monster_xmas_raindeer ();
void ad_SnowmMelee ();
void ad_SnowmFireNails ();
void ad_snowm_pain ();
void ad_snowm_explode ();
void ad_snowm_die ();
void ad_monster_xmas_snowman ();
void ad_santa_trigger ();
void ad_santa_seated ();
void ad_SantaMelee ();
void ad_Santa_FireSnow ();
void ad_santa_snowstart ();
void ad_santa_pain ();
void ad_santa_die ();
void ad_monster_xmas_santa ();
} // namespace qct
