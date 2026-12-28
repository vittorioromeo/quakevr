// decls/orig_mon.h -- the game functions of orig_mon_oldone.cpp ... orig_mon_wizard.cpp (4 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void finale_1 (game::Ent);
void finale_2 (game::Ent);
void finale_3 ();
void finale_4 (game::Ent);
void nopain (game::Ent, game::Ent, float);
void monster_oldone (game::Ent);
void shalrath_pain (game::Ent, game::Ent, float);
void shalrath_die (game::Ent);
void ShalMissile (game::Ent);
void ShalHome (game::Ent);
void ShalMissileTouch ();
void monster_shalrath (game::Ent);
void Tar_JumpTouch ();
void tbaby_checknew ();
void tbaby_mitosis (game::Ent, game::Ent, float);
void monster_tarbaby (game::Ent);
float WizardCheckAttack ();
void WizardAttackFinished (game::Ent);
void Wiz_FastFire ();
void Wiz_StartFast (game::Ent);
void Wiz_idlesound (game::Ent);
void wiz_die (game::Ent);
void Wiz_Pain (game::Ent, game::Ent, float);
void Wiz_Missile ();
void monster_wizard_precache ();
void monster_wizard (game::Ent);
} // namespace qc
namespace qct
{
void finale_1 ();
void finale_2 ();
void finale_3 ();
void finale_4 ();
void nopain ();
void monster_oldone ();
void shalrath_pain ();
void shalrath_die ();
void ShalMissile ();
void ShalHome ();
void ShalMissileTouch ();
void monster_shalrath ();
void Tar_JumpTouch ();
void tbaby_checknew ();
void tbaby_mitosis ();
void monster_tarbaby ();
void WizardCheckAttack ();
void WizardAttackFinished ();
void Wiz_FastFire ();
void Wiz_StartFast ();
void Wiz_idlesound ();
void wiz_die ();
void Wiz_Pain ();
void Wiz_Missile ();
void monster_wizard_precache ();
void monster_wizard ();
} // namespace qct
