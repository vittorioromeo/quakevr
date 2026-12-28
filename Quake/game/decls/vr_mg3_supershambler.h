// decls/vr_mg3_supershambler.h -- the game functions of vr_mg3_supershambler.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float VR_IsShambler (game::Ent);
float MG3_SuperShambler_Available ();
void supsham_setchildframe (game::Ent, float);
void supsham_removechild (game::Ent);
float supsham_z_offset (game::Ent);
void supsham_plasma (glm::vec3, glm::vec3, float, float);
void supsham_blast1 (glm::vec3);
void supsham_blast2 (glm::vec3);
float supsham_attack_check (game::Ent);
void SupShamClaw (float);
void supsham_melee (game::Ent);
void SupCastLightning ();
void supsham_makechild (game::Ent, float);
void supsham_pain (game::Ent, game::Ent, float);
void supsham_cleanup (game::Ent);
void supsham_die (game::Ent);
void monster_super_shambler_precache ();
void monster_super_shambler (game::Ent);
} // namespace qc
namespace qct
{
void VR_IsShambler ();
void MG3_SuperShambler_Available ();
void supsham_setchildframe ();
void supsham_removechild ();
void supsham_z_offset ();
void supsham_plasma ();
void supsham_blast1 ();
void supsham_blast2 ();
void supsham_attack_check ();
void SupShamClaw ();
void supsham_melee ();
void SupCastLightning ();
void supsham_makechild ();
void supsham_pain ();
void supsham_cleanup ();
void supsham_die ();
void monster_super_shambler_precache ();
void monster_super_shambler ();
} // namespace qct
