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
void supsham_setchildframe (game::Ent self, float);
void supsham_removechild (game::Ent self);
float supsham_z_offset (game::Ent self);
void supsham_plasma (glm::vec3, glm::vec3, float, float);
void supsham_blast1 (glm::vec3);
void supsham_blast2 (glm::vec3);
float supsham_attack_check (game::Ent self);
void SupShamClaw (float);
void supsham_melee (game::Ent self);
void SupCastLightning ();
void supsham_makechild (game::Ent self, float);
void supsham_pain (game::Ent, game::Ent, float);
void supsham_cleanup (game::Ent);
void supsham_die (game::Ent self);
void monster_super_shambler_precache ();
void monster_super_shambler (game::Ent self);
} // namespace qc
