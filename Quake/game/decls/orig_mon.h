// decls/orig_mon.h -- the game functions of orig_mon_oldone.cpp ... orig_mon_wizard.cpp (4 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void finale_1 (game::Ent self);
void finale_2 (game::Ent self);
void finale_3 ();
void finale_4 (game::Ent self);
void nopain (game::Ent self, game::Ent, float);
void monster_oldone (game::Ent self);
void shalrath_pain (game::Ent self, game::Ent, float);
void shalrath_die (game::Ent self);
void ShalMissile (game::Ent self);
void ShalHome (game::Ent self);
void ShalMissileTouch ();
void monster_shalrath (game::Ent self);
void Tar_JumpTouch ();
void tbaby_checknew ();
void tbaby_mitosis (game::Ent self, game::Ent, float);
void monster_tarbaby (game::Ent self);
float WizardCheckAttack ();
void WizardAttackFinished (game::Ent self);
void Wiz_FastFire ();
void Wiz_StartFast (game::Ent self);
void Wiz_idlesound (game::Ent self);
void wiz_die (game::Ent self);
void Wiz_Pain (game::Ent self, game::Ent, float);
void Wiz_Missile ();
void monster_wizard_precache ();
void monster_wizard (game::Ent self);
} // namespace qc
