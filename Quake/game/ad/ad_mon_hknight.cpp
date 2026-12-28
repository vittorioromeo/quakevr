// ad_mon_hknight.cpp -- the game code of QuakeC's ad/ad_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hknight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_hknight.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int ad_finaldest_x = 3068;
constexpr int ad_finaldest_y = 3069;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hknight_stand1 = 11704;
constexpr int ad_hknight_stand2 = 11705;
constexpr int ad_hknight_stand3 = 11706;
constexpr int ad_hknight_stand4 = 11707;
constexpr int ad_hknight_stand5 = 11708;
constexpr int ad_hknight_stand6 = 11709;
constexpr int ad_hknight_stand7 = 11710;
constexpr int ad_hknight_stand8 = 11711;
constexpr int ad_hknight_stand9 = 11712;
constexpr int ad_hknight_walk1 = 11713;
constexpr int ad_hknight_walk2 = 11714;
constexpr int ad_hknight_walk3 = 11715;
constexpr int ad_hknight_walk4 = 11716;
constexpr int ad_hknight_walk5 = 11717;
constexpr int ad_hknight_walk6 = 11718;
constexpr int ad_hknight_walk7 = 11719;
constexpr int ad_hknight_walk8 = 11720;
constexpr int ad_hknight_walk9 = 11721;
constexpr int ad_hknight_walk10 = 11722;
constexpr int ad_hknight_walk11 = 11723;
constexpr int ad_hknight_walk12 = 11724;
constexpr int ad_hknight_walk13 = 11725;
constexpr int ad_hknight_walk14 = 11726;
constexpr int ad_hknight_walk15 = 11727;
constexpr int ad_hknight_walk16 = 11728;
constexpr int ad_hknight_walk17 = 11729;
constexpr int ad_hknight_walk18 = 11730;
constexpr int ad_hknight_walk19 = 11731;
constexpr int ad_hknight_walk20 = 11732;
constexpr int ad_CheckForCharge = 11733;
constexpr int ad_hknight_run1 = 11734;
constexpr int ad_hknight_run2 = 11735;
constexpr int ad_hknight_run3 = 11736;
constexpr int ad_hknight_run4 = 11737;
constexpr int ad_hknight_run5 = 11738;
constexpr int ad_hknight_run6 = 11739;
constexpr int ad_hknight_run7 = 11740;
constexpr int ad_hknight_run8 = 11741;
constexpr int ad_hknight_char_a1 = 11742;
constexpr int ad_hknight_char_a2 = 11743;
constexpr int ad_hknight_char_a3 = 11744;
constexpr int ad_hknight_char_a4 = 11745;
constexpr int ad_hknight_char_a5 = 11746;
constexpr int ad_hknight_char_a6 = 11747;
constexpr int ad_hknight_char_a7 = 11748;
constexpr int ad_hknight_char_a8 = 11749;
constexpr int ad_hknight_char_a9 = 11750;
constexpr int ad_hknight_char_a10 = 11751;
constexpr int ad_hknight_char_a11 = 11752;
constexpr int ad_hknight_char_a12 = 11753;
constexpr int ad_hknight_char_a13 = 11754;
constexpr int ad_hknight_char_a14 = 11755;
constexpr int ad_hknight_char_a15 = 11756;
constexpr int ad_hknight_char_a16 = 11757;
constexpr int ad_CheckContinueCharge = 11758;
constexpr int ad_hknight_char_b1 = 11759;
constexpr int ad_hknight_char_b2 = 11760;
constexpr int ad_hknight_char_b3 = 11761;
constexpr int ad_hknight_char_b4 = 11762;
constexpr int ad_hknight_char_b5 = 11763;
constexpr int ad_hknight_char_b6 = 11764;
constexpr int ad_hknight_slice1 = 11765;
constexpr int ad_hknight_slice2 = 11766;
constexpr int ad_hknight_slice3 = 11767;
constexpr int ad_hknight_slice4 = 11768;
constexpr int ad_hknight_slice5 = 11769;
constexpr int ad_hknight_slice6 = 11770;
constexpr int ad_hknight_slice7 = 11771;
constexpr int ad_hknight_slice8 = 11772;
constexpr int ad_hknight_slice9 = 11773;
constexpr int ad_hknight_slice10 = 11774;
constexpr int ad_hknight_smash1 = 11775;
constexpr int ad_hknight_smash2 = 11776;
constexpr int ad_hknight_smash3 = 11777;
constexpr int ad_hknight_smash4 = 11778;
constexpr int ad_hknight_smash5 = 11779;
constexpr int ad_hknight_smash6 = 11780;
constexpr int ad_hknight_smash7 = 11781;
constexpr int ad_hknight_smash8 = 11782;
constexpr int ad_hknight_smash9 = 11783;
constexpr int ad_hknight_smash10 = 11784;
constexpr int ad_hknight_smash11 = 11785;
constexpr int ad_hknight_watk1 = 11786;
constexpr int ad_hknight_watk2 = 11787;
constexpr int ad_hknight_watk3 = 11788;
constexpr int ad_hknight_watk4 = 11789;
constexpr int ad_hknight_watk5 = 11790;
constexpr int ad_hknight_watk6 = 11791;
constexpr int ad_hknight_watk7 = 11792;
constexpr int ad_hknight_watk8 = 11793;
constexpr int ad_hknight_watk9 = 11794;
constexpr int ad_hknight_watk10 = 11795;
constexpr int ad_hknight_watk11 = 11796;
constexpr int ad_hknight_watk12 = 11797;
constexpr int ad_hknight_watk13 = 11798;
constexpr int ad_hknight_watk14 = 11799;
constexpr int ad_hknight_watk15 = 11800;
constexpr int ad_hknight_watk16 = 11801;
constexpr int ad_hknight_watk17 = 11802;
constexpr int ad_hknight_watk18 = 11803;
constexpr int ad_hknight_watk19 = 11804;
constexpr int ad_hknight_watk20 = 11805;
constexpr int ad_hknight_watk21 = 11806;
constexpr int ad_hknight_watk22 = 11807;
constexpr int ad_hknight_melee = 11808;
constexpr int ad_hknight_shot = 11809;
constexpr int ad_hknight_magica1 = 11810;
constexpr int ad_hknight_magica2 = 11811;
constexpr int ad_hknight_magica3 = 11812;
constexpr int ad_hknight_magica4 = 11813;
constexpr int ad_hknight_magica5 = 11814;
constexpr int ad_hknight_magica6 = 11815;
constexpr int ad_hknight_magica7 = 11816;
constexpr int ad_hknight_magica8 = 11817;
constexpr int ad_hknight_magica9 = 11818;
constexpr int ad_hknight_magica10 = 11819;
constexpr int ad_hknight_magica11 = 11820;
constexpr int ad_hknight_magica12 = 11821;
constexpr int ad_hknight_magica13 = 11822;
constexpr int ad_hknight_magica14 = 11823;
constexpr int ad_hknight_magicb1 = 11824;
constexpr int ad_hknight_magicb2 = 11825;
constexpr int ad_hknight_magicb3 = 11826;
constexpr int ad_hknight_magicb4 = 11827;
constexpr int ad_hknight_magicb5 = 11828;
constexpr int ad_hknight_magicb6 = 11829;
constexpr int ad_hknight_magicb7 = 11830;
constexpr int ad_hknight_magicb8 = 11831;
constexpr int ad_hknight_magicb9 = 11832;
constexpr int ad_hknight_magicb10 = 11833;
constexpr int ad_hknight_magicb11 = 11834;
constexpr int ad_hknight_magicb12 = 11835;
constexpr int ad_hknight_magicb13 = 11836;
constexpr int ad_hknight_magicc1 = 11837;
constexpr int ad_hknight_magicc2 = 11838;
constexpr int ad_hknight_magicc3 = 11839;
constexpr int ad_hknight_magicc4 = 11840;
constexpr int ad_hknight_magicc5 = 11841;
constexpr int ad_hknight_magicc6 = 11842;
constexpr int ad_hknight_magicc7 = 11843;
constexpr int ad_hknight_magicc8 = 11844;
constexpr int ad_hknight_magicc9 = 11845;
constexpr int ad_hknight_magicc10 = 11846;
constexpr int ad_hknight_magicc11 = 11847;
constexpr int ad_hknight_create_attachment = 11848;
constexpr int ad_hknight_remove_attachment = 11849;
constexpr int ad_hknight_pointfire = 11850;
constexpr int ad_hknight_pointsetup = 11851;
constexpr int ad_hknight_pain1 = 11852;
constexpr int ad_hknight_pain2 = 11853;
constexpr int ad_hknight_pain3 = 11854;
constexpr int ad_hknight_pain4 = 11855;
constexpr int ad_hknight_pain5 = 11856;
constexpr int ad_hknight_pain = 11857;
constexpr int ad_hknight_die1 = 11858;
constexpr int ad_hknight_die2 = 11859;
constexpr int ad_hknight_die3 = 11860;
constexpr int ad_hknight_die4 = 11861;
constexpr int ad_hknight_die5 = 11862;
constexpr int ad_hknight_die6 = 11863;
constexpr int ad_hknight_die7 = 11864;
constexpr int ad_hknight_die8 = 11865;
constexpr int ad_hknight_die9 = 11866;
constexpr int ad_hknight_die10 = 11867;
constexpr int ad_hknight_die11 = 11868;
constexpr int ad_hknight_die12 = 11869;
constexpr int ad_hknight_dieb1 = 11870;
constexpr int ad_hknight_dieb2 = 11871;
constexpr int ad_hknight_dieb3 = 11872;
constexpr int ad_hknight_dieb4 = 11873;
constexpr int ad_hknight_dieb5 = 11874;
constexpr int ad_hknight_dieb6 = 11875;
constexpr int ad_hknight_dieb7 = 11876;
constexpr int ad_hknight_dieb8 = 11877;
constexpr int ad_hknight_dieb9 = 11878;
constexpr int ad_hknight_die = 11879;
constexpr int ad_hknight_sword_sound = 11880;
constexpr int ad_hknight_aistates = 11881;
constexpr int ad_hknight_wakeup = 11882;
constexpr int ad_hknight_pointwakeup = 11883;
constexpr int ad_hknight_pointpain = 11884;
constexpr int ad_hknight_pointuse = 11885;
constexpr int ad_monster_hell_knight = 11886;
constexpr int ad_monster_hell_pointknight = 11887;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm pointing_knight_invalid_target_nl {68715}; // "......... Pointing knight invalid target!\n"
constexpr game::StrImm pointing_knight_needs_target_nl {68736}; // "......... Pointing knight needs target!\n"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_mon_hknight_glow_mdl {68725}; // "progs/mon_hknight_glow.mdl"
constexpr game::StrImm progs_mon_hknight_mdl {68581}; // "progs/mon_hknight.mdl"
constexpr game::StrImm progs_w_hknightsword_mdl {68718}; // "progs/w_hknightsword.mdl"
constexpr game::StrImm statue_comidle_wav {68721}; // "statue/comidle.wav"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_hurt_wav {68723}; // "statue/hurt.wav"
constexpr game::StrImm statue_idle1_wav {68719}; // "statue/idle1.wav"
constexpr game::StrImm statue_idle2_wav {68720}; // "statue/idle2.wav"
constexpr game::StrImm statue_sight_wav {68722}; // "statue/sight.wav"
constexpr game::StrImm was_slain_by_a_hell_knight {68724}; // " was slain by a Hell Knight\n"
constexpr game::StrImm was_smashed_by_a_stone_hell {68735}; // " was smashed by a Stone Hell Knight\n"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hknight.qc:105
void ad_CheckForCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckForCharge);
	float t0;
	// ad_enemy_vis = ad_visible(self.enemy);
	G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_movespeed < 0) return;
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		return;
	}
	// if (self.ad_tetherlock) return;
	if (E (G->self)->ad_tetherlock != 0.0f)
	{
		return;
	}
	// if ( fabs(self.origin_z - self.enemy.origin_z) > ad_MONAI_CHARGEZAXIS) return;
	if (qbi::fabs (E (G->self)->origin.z - E (E (G->self)->enemy)->origin.z) > G->VR_MELEE_JUMP_)
	{
		return;
	}
	// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) return;
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_SUB_AttackFinished (2);
	qc::ad_SUB_AttackFinished (game::self (), 2.0f);
	// if (self.ad_th_charge) self.ad_th_charge();
	if (E (G->self)->ad_th_charge)
	{
		QCALLD (E (G->self)->ad_th_charge);
		// };
		return;
	}
	// else self.ad_th_run();
	QCALLD (E (G->self)->ad_th_run);
	// };
}

// ad/ad_mon_hknight.qc:143
static void ad_hknight_char_a6_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_char_a6 =[ $char_a6, ad_hknight_char_a7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:147
static void ad_hknight_char_a10_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_char_a10=[ $char_a10, ad_hknight_char_a11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:159
void ad_CheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckContinueCharge);
	// if (time > self.ad_attack_finished) {
	if (G->time > E (G->self)->ad_attack_finished)
	{
		// ad_SUB_AttackFinished (3);
		qc::ad_SUB_AttackFinished (game::self (), 3.0f);
		// self.ad_th_run();
		QCALLD (E (G->self)->ad_th_run);
		// return;  // done charging
		return;
	}
	// };
}

// ad/ad_mon_hknight.qc:171
static void ad_hknight_char_b4_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_char_b4 =[ $char_b4, ad_hknight_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(22); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 22.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:182
static void ad_hknight_slice7_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_slice7 =[ $slice7, ad_hknight_slice8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:196
static void ad_hknight_smash9_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_smash9 =[ $smash9, ad_hknight_smash10 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:211
static void ad_hknight_watk11_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_watk11 =[ $w_attack11, ad_hknight_watk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:232
void ad_hknight_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_melee);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_hknight_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (G->ad_hknight_slice1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_hknight_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		game::playFrame (G->ad_hknight_smash1, self);
		// };
		return;
	}
	// ad_hknight_watk1 ();
	game::playFrame (G->ad_hknight_watk1, self);
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_hknight.qc:245
void ad_hknight_shot (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_shot);
	int t2, t3;
	glm::vec3 ad_offang, ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_HKSPIKE + ( ad_skill * ad_SPEED_HKSKILL);
	self.set (&qfields::ad_attack_speed, G->MAX_CHARMER_DISTANCE_ + (G->ad_skill * G->MG3_BASE_HEALTH_));
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	// ad_offang_y = ad_offang_y + ad_offset * 6;
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + self.mins + self.size*0.5 + v_forward * 20;
	v0 = self->origin + self->mins;
	v0 = v0 + (self->size * 0.5f);
	ad_org = v0 + (G->v_forward * 20.0f);
	// ad_dir = normalize (v_forward);
	ad_dir = qbi::normalize (G->v_forward);
	// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1;
	t2 = QI (0.0f - ad_dir.z);
	t3 = QI (qbi::random () - 0.5f);
	ad_dir.z = QF (t2) + (QF (t3) * 0.100000001f);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_HKN, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_HKN, self->ad_attack_speed);
	// };
}

// ad/ad_mon_hknight.qc:273
static void ad_hknight_magica7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hknight_magica7 =[ $magica7, ad_hknight_magica8 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_hknight_magica7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_hknight_magica7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:292
static void ad_hknight_magicb7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hknight_magicb7 =[ $magicb7, ad_hknight_magicb8 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_hknight_magicb7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_hknight_magicb7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:309
static void ad_hknight_magicc6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hknight_magicc6 =[ $magicc6, ad_hknight_magicc7 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_hknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_hknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:322
void ad_hknight_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = self.ad_weaponglow;
		self->ad_attachment.set (&qfields::mdl, self->ad_weaponglow);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
	}
	// };
}

// ad/ad_mon_hknight.qc:338
void ad_hknight_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_mon_hknight.qc:347
void ad_hknight_pointfire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointfire);
	float t6;
	int t7;
	glm::vec3 ad_hkp_start, ad_hkp_rand, ad_hkp_end, v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.t_width < time) {
	if (E (G->self)->t_width < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 0.75, ad_ATTN_IDLE);
		qc::sound (G->self, G->TRUE_, qstr::weapons_lhit_wav, 0.75f, G->VR_ATT_DAGGER_);
		// self.t_width = time + 0.6;
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	// self.frame = self.frame + self.ad_pos3_z;
	t6 = E (G->self)->frame + E (G->self)->ad_pos3.z;
	game::self ().set (&qfields::frame, t6);
	// if (self.frame < self.ad_pos3_x) self.frame = self.ad_pos3_y;
	if (E (G->self)->frame < E (G->self)->ad_pos3.x)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_pos3.y);
	}
	// if (self.frame > self.ad_pos3_y) self.frame = self.ad_pos3_x;
	if (E (G->self)->frame > E (G->self)->ad_pos3.y)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_pos3.x);
	}
	// self.ideal_yaw = vectoyaw(self.ad_movetarget.origin - self.origin);
	game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->ad_movetarget)->origin - E (G->self)->origin));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_hkp_start = v_forward*self.pos1_x + v_right*self.pos1_y + v_up*self.pos1_z;
	v0 = G->v_forward * E (G->self)->pos1.x;
	v0 = v0 + (G->v_right * E (G->self)->pos1.y);
	ad_hkp_start = v0 + (G->v_up * E (G->self)->pos1.z);
	// ad_hkp_rand = v_forward * (self.pos2_x * random());
	t6 = E (G->self)->pos2.x;
	t6 = t6 * qbi::random ();
	ad_hkp_rand = G->v_forward * t6;
	// ad_hkp_rand = ad_hkp_rand + v_right * (self.pos2_y * random());
	t6 = E (G->self)->pos2.y;
	t6 = t6 * qbi::random ();
	ad_hkp_rand = ad_hkp_rand + (G->v_right * t6);
	// ad_hkp_rand = ad_hkp_rand + v_up * (self.pos2_z * random());
	t6 = E (G->self)->pos2.z;
	t6 = t6 * qbi::random ();
	ad_hkp_rand = ad_hkp_rand + (G->v_up * t6);
	// ad_hkp_start = ad_hkp_start + self.origin + ad_hkp_rand;
	ad_hkp_start = (ad_hkp_start + E (G->self)->origin) + ad_hkp_rand;
	// if (self.t_length > 0) {
	if (E (G->self)->t_length > 0.0f)
	{
		// ad_hkp_end = ad_vecrand(0,self.t_length,1);
		ad_hkp_end = qc::ad_vecrand (0.0f, E (G->self)->t_length, 1.0f);
		// ad_hkp_end = ad_hkp_end + self.ad_movetarget.origin;
		ad_hkp_end = ad_hkp_end + E (E (G->self)->ad_movetarget)->origin;
		// else ad_hkp_end = self.ad_movetarget.origin;
	}
	else
	{
		ad_hkp_end = E (E (G->self)->ad_movetarget)->origin;
		// if (self.ad_attachment) {
	}
	if (E (G->self)->ad_attachment)
	{
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (E (G->self)->ad_attachment, E (G->self)->origin);
		// self.ad_attachment.frame = self.frame;
		Ent (E (G->self)->ad_attachment).set (&qfields::frame, E (G->self)->frame);
		// self.ad_attachment.angles = self.angles;
		Ent (E (G->self)->ad_attachment).set (&qfields::angles, E (G->self)->angles);
		// self.ad_attachment.alpha = self.ad_attachment.alpha + random();
		t6 = E (G->self)->ad_attachment.bits ();
		t7 = QI (E (E (G->self)->ad_attachment)->alpha);
		t7 = QI (QF (t7) + qbi::random ());
		Ent (QI (t6)).set (&qfields::alpha, QF (t7));
		// if (self.ad_attachment.alpha > 1) self.ad_attachment.alpha = 0.01;
		if (E (E (G->self)->ad_attachment)->alpha > 1.0f)
		{
			Ent (E (G->self)->ad_attachment).set (&qfields::alpha, 0.00999999978f);
		}
		// self.lip = self.ad_attachment.skin + 1;
		game::self ().set (&qfields::lip, E (E (G->self)->ad_attachment)->skin + 1.0f);
		// if (self.lip > 3) self.lip = 0;
		if (E (G->self)->lip > 3.0f)
		{
			game::self ().set (&qfields::lip, 0.0f);
		}
		// self.ad_attachment.skin = self.lip;
		Ent (E (G->self)->ad_attachment).set (&qfields::skin, E (G->self)->lip);
		// ad_particle_explode(ad_hkp_start, 2, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode (game::self (), ad_hkp_start, 2.0f, 1.0f, G->FL_CLIENT_, G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_x);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_y);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_start_z);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.z);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_x);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_y);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_hkp_end_z);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.z);
	// if (self.dmg > 0)
	if (E (G->self)->dmg > 0.0f)
	{
		// ad_LightningDamage (ad_hkp_start, ad_hkp_end, self, self.dmg);
		qc::ad_LightningDamage (ad_hkp_start, ad_hkp_end, G->self, E (G->self)->dmg);
	}
	// self.think = self.ad_th_run;
	game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_hknight.qc:425
void ad_hknight_pointsetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointsetup);
	int t0;
	// self.ad_movetarget = find(world, targetname, self.target);
	game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
	// if (!self.ad_movetarget) {
	if (!E (G->self)->ad_movetarget)
	{
		// dprint("\b[HKNIGHT]\b Pointing knight invalid target!\n");
		bi::dprint (qstr::pointing_knight_invalid_target_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.ad_finaldest_x = self.ad_pain_flinch;
	QSETF (G->self, fld::ad_finaldest_x, 540413, E (G->self)->ad_pain_flinch);
	// self.ad_finaldest_y = self.ad_pain_timeout;
	QSETF (G->self, fld::ad_finaldest_y, 540416, E (G->self)->ad_pain_timeout);
	// self.ad_pain_flinch = self.ad_pain_timeout = 0;
	game::self ().set (&qfields::ad_pain_timeout, 0.0f);
	game::self ().set (&qfields::ad_pain_flinch, 0.0f);
	// self.ad_pain_finished = self.ad_pain_ignore = 0;
	game::self ().set (&qfields::ad_pain_ignore, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	// self.ad_infightextra = self.ad_noinfighting = 0;
	game::self ().set (&qfields::ad_noinfighting, 0.0f);
	game::self ().set (&qfields::ad_infightextra, 0.0f);
	// self.flags = self.flags - (self.flags & ad_FL_MONSTER);
	t0 = QI (E (G->self)->flags - (float)((int)E (G->self)->flags & (int)G->FL_MONSTER_));
	game::self ().set (&qfields::flags, QF (t0));
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// ad_hknight_create_attachment();
	qc::ad_hknight_create_attachment (game::self ());
	// self.ad_th_run();
	QCALLD (E (G->self)->ad_th_run);
	// };
}

// ad/ad_mon_hknight.qc:461
void ad_hknight_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_hknight_pain1 ();
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_hknight_pain1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_hknight_pain1 ();
			game::playFrame (G->ad_hknight_pain1);
		}
		// };
	}
}

// ad/ad_mon_hknight.qc:481
static void ad_hknight_die3_act (Ent)
{
	// void() ad_hknight_die3 =[ $death3, ad_hknight_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_hknight.qc:507
void ad_hknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_hknight_remove_attachment();
	qc::ad_hknight_remove_attachment (game::self ());
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_hknight_die1 (); // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_hknight_die1);
			// };
			return;
		}
		// else ad_hknight_dieb1 ();     // Backward - standard
		game::playFrame (G->ad_hknight_dieb1);
	}
	// };
}

// ad/ad_mon_hknight.qc:523
void ad_hknight_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_sword_sound);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_hknight.qc:535
void ad_hknight_aistates (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_aistates);
	// self.ad_th_stand = ad_hknight_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_hknight_stand1);
	// self.ad_th_walk = ad_hknight_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_hknight_walk1);
	// self.ad_th_run = ad_hknight_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_hknight_run1);
	// self.ad_th_melee = ad_hknight_melee;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_hknight_melee);
	// self.ad_th_missile = ad_hknight_magicc1; // Fire spikes
	self.set (&qfields::ad_th_missile, G->ad_hknight_magicc1);
	// self.ad_th_charge = ad_hknight_char_a1; // Run + melee
	self.set (&qfields::ad_th_charge, G->ad_hknight_char_a1);
	// self.ad_th_pain = ad_hknight_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_hknight_pain);
	// self.ad_th_die = ad_hknight_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_hknight_die);
	// };
}

// ad/ad_mon_hknight.qc:548
void ad_hknight_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_wakeup);
	// if (self.health < 0) return;  // Check for sudden death!
	if (self->health < 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_spawnstatue = ad_FALSE;   // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates (self);
	// ad_monster_targets();     // Check for targets
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_hknight.qc:563
void ad_hknight_pointwakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointwakeup);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.health = self.max_health = self.ad_reset_health;
	t0 = self->ad_reset_health;
	self.set (&qfields::max_health, t0);
	self.set (&qfields::health, t0);
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		// ad_trigger_strs(self.ad_target2, self.enemy);
		qc::ad_trigger_strs (self->ad_target2, self->enemy);
		// self.ad_target2 = "";  // Trigger once
		self.set (&qfields::ad_target2, qstr::empty);
	}
	// self.ad_pain_flinch = self.ad_finaldest_x;
	self.set (&qfields::ad_pain_flinch, self->ad_finaldest.x);
	// self.ad_pain_timeout = self.ad_finaldest_y;
	self.set (&qfields::ad_pain_timeout, self->ad_finaldest.y);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.flags = self.flags | ad_FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// if (self.spawnflags & ad_MON_STATUE) self.ad_resist_nails = 0.2;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::ad_resist_nails, 0.200000003f);
	}
	// ad_hknight_remove_attachment();  // Remove glowing sword
	qc::ad_hknight_remove_attachment (self);
	// ad_hknight_aistates();     // Restore AI state functions
	qc::ad_hknight_aistates (self);
	// if (self.enemy) {
	if (self->enemy)
	{
		// ad_monster_sightsound();   // Sword sounds!
		qc::ad_monster_sightsound (self);
		// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and targets
		qc::ad_FoundHuntTarget (self, G->TRUE_);
		// self.think = self.ad_th_run;  // Move to running
		self.set (&qfields::think, self->ad_th_run);
		// else self.think = self.ad_th_stand; // Stand around
	}
	else
	{
		self.set (&qfields::think, self->ad_th_stand);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_hknight.qc:599
void ad_hknight_pointpain (Ent, Ent ad_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointpain);
	const Ent self = game::self ();
	// self.ad_pain_finished = 0;
	self.set (&qfields::ad_pain_finished, 0.0f);
	// if (!(ad_attacker.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_attacker)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// self.enemy = ad_attacker;
	self.set (&qfields::enemy, ad_attacker);
	// ad_hknight_pointwakeup();
	qc::ad_hknight_pointwakeup ();
	// };
}

// ad/ad_mon_hknight.qc:610
void ad_hknight_pointuse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointuse);
	const Ent self = game::self ();
	// if (self.enemy) return;
	if (self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_activator.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E (G->ad_activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return;
	}
	// if (ad_activator.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E (G->ad_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	self.set (&qfields::use, G->ad_SUB_Null);
	// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	if ((float)((int)E (G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
		// else self.enemy = world;
	}
	else
	{
		self.set (&qfields::enemy, G->world);
		// ad_hknight_pointwakeup();
	}
	qc::ad_hknight_pointwakeup ();
	// };
}

// ad/ad_mon_hknight.qc:629
void ad_monster_hell_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_knight);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_hknight.mdl";   // Original ID Knight + extra skins
	game::self ().set (&qfields::mdl, qstr::progs_mon_hknight_mdl);
	// self.ad_headmdl = "progs/h_hellkn.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_hellkn_mdl);
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_hknightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_HKN);
	bi::precache_model (Str (G->ad_MODEL_PROJ_HKN));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	game::self ().set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// if (self.spawnflags & ad_MON_STATUE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "statue/idle1.wav";
		game::self ().set (&qfields::ad_idle_sound, qstr::statue_idle1_wav);
		// self.ad_idle_sound2 = "statue/idle2.wav";
		game::self ().set (&qfields::ad_idle_sound2, qstr::statue_idle2_wav);
		// self.ad_idle_soundcom = "statue/comidle.wav";
		game::self ().set (&qfields::ad_idle_soundcom, qstr::statue_comidle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// precache_sound (self.ad_idle_sound2);
		bi::precache_sound (E (G->self)->ad_idle_sound2);
		// precache_sound (self.ad_idle_soundcom);
		bi::precache_sound (E (G->self)->ad_idle_soundcom);
		// self.ad_sight_sound = "statue/sight.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::statue_sight_wav);
		// self.ad_pain_sound = "statue/hurt.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::statue_hurt_wav);
		// self.ad_death_sound = "statue/death.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::statue_death_wav);
		// self.ad_gib1skin = 1;     // Stoney sword
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
		// ad_precache_stonegibs();    // Cache gib models
		qc::ad_precache_stonegibs ();
		// self.ad_gibtype = ad_GIBTYPE_STONE;  // Stoney gibs!
		game::self ().set (&qfields::ad_gibtype, G->TRUE_);
		// self.ad_gib2mdl = self.ad_gib3mdl = ad_string_null;
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
		// else {
		// self.ad_idle_sound = "hknight/idle.wav";
	}
	else
	{
		game::self ().set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		// self.ad_sight_sound = "hknight/sight1.wav";
		game::self ().set (&qfields::ad_sight_sound, qstr::hknight_sight1_wav);
		// self.ad_pain_sound = "hknight/pain1.wav";
		game::self ().set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
		// self.ad_death_sound = "hknight/death1.wav";
		game::self ().set (&qfields::ad_death_sound, qstr::hknight_death1_wav);
		// if (self.ad_poisonous) {
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			// ad_precache_poisongibs();   // precache gibs
			qc::ad_precache_poisongibs ();
			// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
			game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
			// precache_model (ad_MODEL_PROJ_HKNGRN);
			bi::precache_model (Str (G->ad_MODEL_PROJ_HKNGRN));
		}
		// precache_sound (self.ad_sight_sound);
	}
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = ad_HP_MONHELLK;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_THROW_MISSILE_SPEED_);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	game::self ().set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_timeout = 1.5;    // Higher than a knight
	game::self ().set (&qfields::ad_pain_timeout, 1.5f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;   // Heavy player
	game::self ().set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_meleeattack = rint(random()*3); // randomize last melee attack
	F (OFS_RETURN) = qbi::rint (qbi::random () * 3.0f);
	game::self ().set (&qfields::ad_meleeattack, F (OFS_RETURN));
	// self.ad_th_die = ad_hknight_die;    // Face meets floor
	game::self ().set (&qfields::ad_th_die, G->ad_hknight_die);
	// self.ad_deathstring = " was slain by a Hell Knight\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_slain_by_a_hell_knight);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MON_POINT_KNIGHT) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.ad_weaponglow = "progs/mon_hknight_glow.mdl";
		game::self ().set (&qfields::ad_weaponglow, qstr::progs_mon_hknight_glow_mdl);
		// precache_model (self.ad_weaponglow); // Glowing magical swords
		bi::precache_model (E (G->self)->ad_weaponglow);
		// if (self.spawnflags & ad_MON_STATUE) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
			game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
			// self.skin = self.ad_exactskin = 1; // Stone skin
			game::self ().set (&qfields::ad_exactskin, 1.0f);
			game::self ().set (&qfields::skin, 1.0f);
			// self.ad_pain_flinch = 60;   // Higher resistance
			game::self ().set (&qfields::ad_pain_flinch, 60.0f);
			// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
			game::self ().set (&qfields::ad_pain_longanim, 0.0f);
			// self.ad_pain_timeout = 2;   // high pain threshold
			game::self ().set (&qfields::ad_pain_timeout, 2.0f);
			// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
			game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		}
		// self.ad_th_stand = ad_hknight_pointsetup; // Find target before shoot
		game::self ().set (&qfields::ad_th_stand, G->ad_hknight_pointsetup);
		// self.ad_th_run = ad_hknight_pointfire; // Keep Looping
		game::self ().set (&qfields::ad_th_run, G->ad_hknight_pointfire);
		// self.ad_th_pain = ad_hknight_pointpain; // Release from pointing
		game::self ().set (&qfields::ad_th_pain, G->ad_hknight_pointpain);
		// self.ad_think1 = ad_hknight_pointuse;  // Special trigger event
		game::self ().set (&qfields::ad_think1, G->ad_hknight_pointuse);
		// self.ad_reset_health = self.health; // Save for later
		game::self ().set (&qfields::ad_reset_health, E (G->self)->health);
		// self.health = ad_MEGADEATH;   // Should be impossible to kill
		game::self ().set (&qfields::health, G->ad_MEGADEATH);
		// if (self.t_length < 0) self.t_length = 5; // Random target factor
		if (E (G->self)->t_length < 0.0f)
		{
			game::self ().set (&qfields::t_length, 5.0f);
		}
		// if (self.dmg < 0) self.dmg = 5;    // Contact damage
		if (E (G->self)->dmg < 0.0f)
		{
			game::self ().set (&qfields::dmg, 5.0f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '20 0 24';
		t0 = qc::ad_CheckZeroVector (E (G->self)->pos1) != 0.0f;
		if (QI (t0))
		{
			game::self ().set (&qfields::pos1, glm::vec3 (20.0f, 0.0f, 24.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '30 0 2';
		t0 = qc::ad_CheckZeroVector (E (G->self)->pos2) != 0.0f;
		if (QI (t0))
		{
			game::self ().set (&qfields::pos2, glm::vec3 (30.0f, 0.0f, 2.0f));
		}
		// if (ad_CheckZeroVector(self.ad_pos3)) self.ad_pos3 = '98 103 1';
		t0 = qc::ad_CheckZeroVector (E (G->self)->ad_pos3) != 0.0f;
		if (QI (t0))
		{
			game::self ().set (&qfields::ad_pos3, glm::vec3 (98.0f, 103.0f, 1.0f));
		}
		// else if (self.spawnflags & ad_MON_STATUE) {
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classgroup = ad_CG_STONE;  // Stone hates metal!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_STONE);
		// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous and stone!
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// self.ad_resist_nails = 0.5;  // Tough skin for nails
		game::self ().set (&qfields::ad_resist_nails, 0.5f);
		// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
		game::self ().set (&qfields::ad_reflectnails, G->TRUE_);
		// self.skin = self.ad_exactskin = 1; // Stone skin
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
		// self.ad_pain_flinch = 60;   // Higher resistance
		game::self ().set (&qfields::ad_pain_flinch, 60.0f);
		// self.ad_pain_longanim = ad_FALSE;  // resistant to shadow axe
		game::self ().set (&qfields::ad_pain_longanim, 0.0f);
		// self.ad_pain_timeout = 2;   // high pain threshold
		game::self ().set (&qfields::ad_pain_timeout, 2.0f);
		// self.ad_no_liquiddmg = ad_TRUE;  // Immune to slime/lava
		game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
		// self.ad_deathstring = " was smashed by a Stone Hell Knight\n";
		game::self ().set (&qfields::ad_deathstring, qstr::was_smashed_by_a_stone_hell);
		// if (self.spawnflags & ad_MON_NOTFROZEN) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.spawnflags = self.spawnflags - ad_MON_STATUE;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->VR_ATT_DAGGER_);
			// ad_hknight_aistates();   // setup AI state functions
			qc::ad_hknight_aistates (game::self ());
			// else {
			// self.ad_spawnstatue = ad_TRUE;  // Start as a statue
		}
		else
		{
			game::self ().set (&qfields::ad_spawnstatue, G->TRUE_);
			// self.ad_th_stand = ad_knight_statue; // Stone idle sound
			game::self ().set (&qfields::ad_th_stand, G->ad_knight_statue);
			// self.ad_think1 = ad_hknight_wakeup; // Wakeup function when triggered
			game::self ().set (&qfields::ad_think1, G->ad_hknight_wakeup);
			// if (!self.pos1_x) {
			if (!QI (E (G->self)->pos1.x))
			{
				// self.pos1_x = $w_attack1;  // Default pose (attacking)
				QSETF (G->self, fld::pos1, 540987, 133.0f);
				// self.pos1_y = $w_attack15;
				QSETF (G->self, fld::pos1_y, 540989, 147.0f);
			}
			// if (self.frame > 0) {
			if (E (G->self)->frame > 0.0f)
			{
				// self.pos1_x = self.pos1_y = self.frame;
				t0 = E (G->self)->frame;
				QSETF (G->self, fld::pos1_y, 540995, t0);
				QSETF (G->self, fld::pos1, 540997, t0);
			}
			// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
			F (OFS_RETURN) = qbi::fabs (E (G->self)->pos1.y - E (G->self)->pos1.x);
			QSETF (G->self, fld::pos1_z, 541003, F (OFS_RETURN));
			// self.frame = self.pos1_x;  // Setup frame / pose
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
			// else {
			// self.ad_pain_longanim = ad_TRUE;  // can be chopped with shadow axe
		}
	}
	else
	{
		game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
		// self.ad_classgroup = ad_CG_DKNIGHT; // Classic tincan!
		game::self ().set (&qfields::ad_classgroup, G->ad_CG_DKNIGHT);
		// ad_hknight_aistates();    // setup AI state functions
		qc::ad_hknight_aistates (game::self ());
		// self.ad_classtype = ad_CT_MONHELLK;
	}
	game::self ().set (&qfields::ad_classtype, G->VR_ESHOVE_DECEL_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_hknight.qc:836
void ad_monster_hell_pointknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_pointknight);
	float t0;
	// self.spawnflags = self.spawnflags | ad_MON_POINT_KNIGHT;
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_NOTFROZEN);
	t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPAWN_ANGRY);
	t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	game::self ().set (&qfields::spawnflags, t0);
	// self.ad_poisonous = ad_FALSE;   // Never poisonous
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	// if (self.target == "") {
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		// dprint("\b[HKNIGHT]\b Pointing knight needs target!\n");
		bi::dprint (qstr::pointing_knight_needs_target_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// else ad_monster_hell_knight();
	qc::ad_monster_hell_knight ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_hknight[] = {
	// ad/ad_mon_hknight.qc:71
	{fnum::ad_hknight_stand1, 0, fnum::ad_hknight_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_hknight_stand2, 1, fnum::ad_hknight_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_hknight_stand3, 2, fnum::ad_hknight_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_hknight_stand4, 3, fnum::ad_hknight_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_hknight_stand5, 4, fnum::ad_hknight_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_hknight_stand6, 5, fnum::ad_hknight_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_hknight_stand7, 6, fnum::ad_hknight_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_hknight_stand8, 7, fnum::ad_hknight_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_hknight_stand9, 8, fnum::ad_hknight_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9

	// ad/ad_mon_hknight.qc:82
	{fnum::ad_hknight_walk1, 9, fnum::ad_hknight_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (2.0f); }}, // $walk1
	{fnum::ad_hknight_walk2, 10, fnum::ad_hknight_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_hknight_walk3, 11, fnum::ad_hknight_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_hknight_walk4, 12, fnum::ad_hknight_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_hknight_walk5, 13, fnum::ad_hknight_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_hknight_walk6, 14, fnum::ad_hknight_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_hknight_walk7, 15, fnum::ad_hknight_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_hknight_walk8, 16, fnum::ad_hknight_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_hknight_walk9, 17, fnum::ad_hknight_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_hknight_walk10, 18, fnum::ad_hknight_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_hknight_walk11, 19, fnum::ad_hknight_walk12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_hknight_walk12, 20, fnum::ad_hknight_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_hknight_walk13, 21, fnum::ad_hknight_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_hknight_walk14, 22, fnum::ad_hknight_walk15, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14
	{fnum::ad_hknight_walk15, 23, fnum::ad_hknight_walk16, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk15
	{fnum::ad_hknight_walk16, 24, fnum::ad_hknight_walk17, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk16
	{fnum::ad_hknight_walk17, 25, fnum::ad_hknight_walk18, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk17
	{fnum::ad_hknight_walk18, 26, fnum::ad_hknight_walk19, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk18
	{fnum::ad_hknight_walk19, 27, fnum::ad_hknight_walk20, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk19
	{fnum::ad_hknight_walk20, 28, fnum::ad_hknight_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk20

	// ad/ad_mon_hknight.qc:127
	{fnum::ad_hknight_run1, 29, fnum::ad_hknight_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (20.0f); qc::ad_CheckForCharge (); }}, // $run1
	{fnum::ad_hknight_run2, 30, fnum::ad_hknight_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_hknight_run3, 31, fnum::ad_hknight_run4, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run3
	{fnum::ad_hknight_run4, 32, fnum::ad_hknight_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run4
	{fnum::ad_hknight_run5, 33, fnum::ad_hknight_run6, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run5
	{fnum::ad_hknight_run6, 34, fnum::ad_hknight_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run6
	{fnum::ad_hknight_run7, 35, fnum::ad_hknight_run8, [] (Ent) { qc::ad_ai_run (21.0f); }}, // $run7
	{fnum::ad_hknight_run8, 36, fnum::ad_hknight_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run8

	// ad/ad_mon_hknight.qc:138
	{fnum::ad_hknight_char_a1, 63, fnum::ad_hknight_char_a2, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); }}, // $char_a1
	{fnum::ad_hknight_char_a2, 64, fnum::ad_hknight_char_a3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 25.0f); }}, // $char_a2
	{fnum::ad_hknight_char_a3, 65, fnum::ad_hknight_char_a4, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); }}, // $char_a3
	{fnum::ad_hknight_char_a4, 66, fnum::ad_hknight_char_a5, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); qc::ad_hknight_sword_sound (self); }}, // $char_a4
	{fnum::ad_hknight_char_a5, 67, fnum::ad_hknight_char_a6, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $char_a5
	{fnum::ad_hknight_char_a6, 68, fnum::ad_hknight_char_a7, ad_hknight_char_a6_act}, // $char_a6
	{fnum::ad_hknight_char_a7, 69, fnum::ad_hknight_char_a8, [] (Ent self) { qc::ad_ai_charge (self, 21.0f); qc::ad_ai_melee (); }}, // $char_a7
	{fnum::ad_hknight_char_a8, 70, fnum::ad_hknight_char_a9, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); qc::ad_ai_melee (); }}, // $char_a8
	{fnum::ad_hknight_char_a9, 71, fnum::ad_hknight_char_a10, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a9
	{fnum::ad_hknight_char_a10, 72, fnum::ad_hknight_char_a11, ad_hknight_char_a10_act}, // $char_a10
	{fnum::ad_hknight_char_a11, 73, fnum::ad_hknight_char_a12, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); qc::ad_ai_melee (); }}, // $char_a11
	{fnum::ad_hknight_char_a12, 74, fnum::ad_hknight_char_a13, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); }}, // $char_a12
	{fnum::ad_hknight_char_a13, 75, fnum::ad_hknight_char_a14, [] (Ent self) { qc::ad_ai_charge (self, 14.0f); }}, // $char_a13
	{fnum::ad_hknight_char_a14, 76, fnum::ad_hknight_char_a15, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 25.0f); }}, // $char_a14
	{fnum::ad_hknight_char_a15, 77, fnum::ad_hknight_char_a16, [] (Ent self) { qc::ad_ai_charge (self, 21.0f); }}, // $char_a15
	{fnum::ad_hknight_char_a16, 78, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $char_a16

	// ad/ad_mon_hknight.qc:167
	{fnum::ad_hknight_char_b1, 106, fnum::ad_hknight_char_b2, [] (Ent) { qc::ad_CheckContinueCharge (); qc::ad_ai_charge (game::self (), 23.0f); qc::ad_ai_melee (); }}, // $char_b1
	{fnum::ad_hknight_char_b2, 107, fnum::ad_hknight_char_b3, [] (Ent self) { qc::ad_hknight_sword_sound (self); qc::ad_ai_charge (game::self (), 17.0f); qc::ad_ai_melee (); }}, // $char_b2
	{fnum::ad_hknight_char_b3, 108, fnum::ad_hknight_char_b4, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_ai_melee (); }}, // $char_b3
	{fnum::ad_hknight_char_b4, 109, fnum::ad_hknight_char_b5, ad_hknight_char_b4_act}, // $char_b4
	{fnum::ad_hknight_char_b5, 110, fnum::ad_hknight_char_b6, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); qc::ad_ai_melee (); }}, // $char_b5
	{fnum::ad_hknight_char_b6, 111, fnum::ad_hknight_char_b1, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_ai_melee (); }}, // $char_b6

	// ad/ad_mon_hknight.qc:176
	{fnum::ad_hknight_slice1, 112, fnum::ad_hknight_slice2, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $slice1
	{fnum::ad_hknight_slice2, 113, fnum::ad_hknight_slice3, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $slice2
	{fnum::ad_hknight_slice3, 114, fnum::ad_hknight_slice4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 13.0f); }}, // $slice3
	{fnum::ad_hknight_slice4, 115, fnum::ad_hknight_slice5, [] (Ent self) { qc::ad_hknight_sword_sound (self); qc::ad_ai_charge (self, 4.0f); }}, // $slice4
	{fnum::ad_hknight_slice5, 116, fnum::ad_hknight_slice6, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); qc::ad_ai_melee (); }}, // $slice5
	{fnum::ad_hknight_slice6, 117, fnum::ad_hknight_slice7, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); qc::ad_ai_melee (); }}, // $slice6
	{fnum::ad_hknight_slice7, 118, fnum::ad_hknight_slice8, ad_hknight_slice7_act}, // $slice7
	{fnum::ad_hknight_slice8, 119, fnum::ad_hknight_slice9, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $slice8
	{fnum::ad_hknight_slice9, 120, fnum::ad_hknight_slice10, [] (Ent) { qc::ad_ai_melee (); }}, // $slice9
	{fnum::ad_hknight_slice10, 121, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $slice10

	// ad/ad_mon_hknight.qc:188
	{fnum::ad_hknight_smash1, 122, fnum::ad_hknight_smash2, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash1
	{fnum::ad_hknight_smash2, 123, fnum::ad_hknight_smash3, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $smash2
	{fnum::ad_hknight_smash3, 124, fnum::ad_hknight_smash4, [] (Ent self) { qc::ad_hknight_sword_sound (self); qc::ad_ai_charge (self, 9.0f); }}, // $smash3
	{fnum::ad_hknight_smash4, 125, fnum::ad_hknight_smash5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 11.0f); }}, // $smash4
	{fnum::ad_hknight_smash5, 126, fnum::ad_hknight_smash6, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); qc::ad_ai_melee (); }}, // $smash5
	{fnum::ad_hknight_smash6, 127, fnum::ad_hknight_smash7, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); qc::ad_ai_melee (); }}, // $smash6
	{fnum::ad_hknight_smash7, 128, fnum::ad_hknight_smash8, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_ai_melee (); }}, // $smash7
	{fnum::ad_hknight_smash8, 129, fnum::ad_hknight_smash9, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $smash8
	{fnum::ad_hknight_smash9, 130, fnum::ad_hknight_smash10, ad_hknight_smash9_act}, // $smash9
	{fnum::ad_hknight_smash10, 131, fnum::ad_hknight_smash11, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash10
	{fnum::ad_hknight_smash11, 132, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash11

	// ad/ad_mon_hknight.qc:201
	{fnum::ad_hknight_watk1, 133, fnum::ad_hknight_watk2, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $w_attack1
	{fnum::ad_hknight_watk2, 134, fnum::ad_hknight_watk3, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack2
	{fnum::ad_hknight_watk3, 135, fnum::ad_hknight_watk4, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack3
	{fnum::ad_hknight_watk4, 136, fnum::ad_hknight_watk5, [] (Ent self) { qc::ad_hknight_sword_sound (self); qc::ad_ai_melee (); }}, // $w_attack4
	{fnum::ad_hknight_watk5, 137, fnum::ad_hknight_watk6, [] (Ent) { qc::ad_ai_melee (); }}, // $w_attack5
	{fnum::ad_hknight_watk6, 138, fnum::ad_hknight_watk7, [] (Ent) { qc::ad_ai_melee (); }}, // $w_attack6
	{fnum::ad_hknight_watk7, 139, fnum::ad_hknight_watk8, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack7
	{fnum::ad_hknight_watk8, 140, fnum::ad_hknight_watk9, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack8
	{fnum::ad_hknight_watk9, 141, fnum::ad_hknight_watk10, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $w_attack9
	{fnum::ad_hknight_watk10, 142, fnum::ad_hknight_watk11, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack10
	{fnum::ad_hknight_watk11, 143, fnum::ad_hknight_watk12, ad_hknight_watk11_act}, // $w_attack11
	{fnum::ad_hknight_watk12, 144, fnum::ad_hknight_watk13, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $w_attack12
	{fnum::ad_hknight_watk13, 145, fnum::ad_hknight_watk14, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack13
	{fnum::ad_hknight_watk14, 146, fnum::ad_hknight_watk15, [] (Ent self) { qc::ad_hknight_sword_sound (self); qc::ad_ai_charge (self, 0.0f); }}, // $w_attack14
	{fnum::ad_hknight_watk15, 147, fnum::ad_hknight_watk16, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack15
	{fnum::ad_hknight_watk16, 148, fnum::ad_hknight_watk17, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack16
	{fnum::ad_hknight_watk17, 149, fnum::ad_hknight_watk18, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); qc::ad_ai_melee (); }}, // $w_attack17
	{fnum::ad_hknight_watk18, 150, fnum::ad_hknight_watk19, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack18
	{fnum::ad_hknight_watk19, 151, fnum::ad_hknight_watk20, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); }}, // $w_attack19
	{fnum::ad_hknight_watk20, 152, fnum::ad_hknight_watk21, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $w_attack20
	{fnum::ad_hknight_watk21, 153, fnum::ad_hknight_watk22, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $w_attack21
	{fnum::ad_hknight_watk22, 154, fnum::ad_hknight_run1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 3.0f); }}, // $w_attack22

	// ad/ad_mon_hknight.qc:267
	{fnum::ad_hknight_magica1, 79, fnum::ad_hknight_magica2, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica1
	{fnum::ad_hknight_magica2, 80, fnum::ad_hknight_magica3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica2
	{fnum::ad_hknight_magica3, 81, fnum::ad_hknight_magica4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica3
	{fnum::ad_hknight_magica4, 82, fnum::ad_hknight_magica5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica4
	{fnum::ad_hknight_magica5, 83, fnum::ad_hknight_magica6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica5
	{fnum::ad_hknight_magica6, 84, fnum::ad_hknight_magica7, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica6
	{fnum::ad_hknight_magica7, 85, fnum::ad_hknight_magica8, ad_hknight_magica7_act}, // $magica7
	{fnum::ad_hknight_magica8, 86, fnum::ad_hknight_magica9, [] (Ent self) { qc::ad_hknight_shot (self, -1.0f); }}, // $magica8
	{fnum::ad_hknight_magica9, 87, fnum::ad_hknight_magica10, [] (Ent self) { qc::ad_hknight_shot (self, 0.0f); }}, // $magica9
	{fnum::ad_hknight_magica10, 88, fnum::ad_hknight_magica11, [] (Ent self) { qc::ad_hknight_shot (self, 1.0f); }}, // $magica10
	{fnum::ad_hknight_magica11, 89, fnum::ad_hknight_magica12, [] (Ent self) { qc::ad_hknight_shot (self, 2.0f); }}, // $magica11
	{fnum::ad_hknight_magica12, 90, fnum::ad_hknight_magica13, [] (Ent self) { qc::ad_hknight_shot (self, 3.0f); }}, // $magica12
	{fnum::ad_hknight_magica13, 91, fnum::ad_hknight_magica14, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica13
	{fnum::ad_hknight_magica14, 92, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica14

	// ad/ad_mon_hknight.qc:286
	{fnum::ad_hknight_magicb1, 93, fnum::ad_hknight_magicb2, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb1
	{fnum::ad_hknight_magicb2, 94, fnum::ad_hknight_magicb3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb2
	{fnum::ad_hknight_magicb3, 95, fnum::ad_hknight_magicb4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb3
	{fnum::ad_hknight_magicb4, 96, fnum::ad_hknight_magicb5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb4
	{fnum::ad_hknight_magicb5, 97, fnum::ad_hknight_magicb6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb5
	{fnum::ad_hknight_magicb6, 98, fnum::ad_hknight_magicb7, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb6
	{fnum::ad_hknight_magicb7, 99, fnum::ad_hknight_magicb8, ad_hknight_magicb7_act}, // $magicb7
	{fnum::ad_hknight_magicb8, 100, fnum::ad_hknight_magicb9, [] (Ent self) { qc::ad_hknight_shot (self, -1.0f); }}, // $magicb8
	{fnum::ad_hknight_magicb9, 101, fnum::ad_hknight_magicb10, [] (Ent self) { qc::ad_hknight_shot (self, 0.0f); }}, // $magicb9
	{fnum::ad_hknight_magicb10, 102, fnum::ad_hknight_magicb11, [] (Ent self) { qc::ad_hknight_shot (self, 1.0f); }}, // $magicb10
	{fnum::ad_hknight_magicb11, 103, fnum::ad_hknight_magicb12, [] (Ent self) { qc::ad_hknight_shot (self, 2.0f); }}, // $magicb11
	{fnum::ad_hknight_magicb12, 104, fnum::ad_hknight_magicb13, [] (Ent self) { qc::ad_hknight_shot (self, 3.0f); }}, // $magicb12
	{fnum::ad_hknight_magicb13, 105, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb13

	// ad/ad_mon_hknight.qc:304
	{fnum::ad_hknight_magicc1, 155, fnum::ad_hknight_magicc2, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc1
	{fnum::ad_hknight_magicc2, 156, fnum::ad_hknight_magicc3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc2
	{fnum::ad_hknight_magicc3, 157, fnum::ad_hknight_magicc4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc3
	{fnum::ad_hknight_magicc4, 158, fnum::ad_hknight_magicc5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc4
	{fnum::ad_hknight_magicc5, 159, fnum::ad_hknight_magicc6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc5
	{fnum::ad_hknight_magicc6, 160, fnum::ad_hknight_magicc7, ad_hknight_magicc6_act}, // $magicc6
	{fnum::ad_hknight_magicc7, 161, fnum::ad_hknight_magicc8, [] (Ent self) { qc::ad_hknight_shot (self, -1.0f); }}, // $magicc7
	{fnum::ad_hknight_magicc8, 162, fnum::ad_hknight_magicc9, [] (Ent self) { qc::ad_hknight_shot (self, 0.0f); }}, // $magicc8
	{fnum::ad_hknight_magicc9, 163, fnum::ad_hknight_magicc10, [] (Ent self) { qc::ad_hknight_shot (self, 1.0f); }}, // $magicc9
	{fnum::ad_hknight_magicc10, 164, fnum::ad_hknight_magicc11, [] (Ent self) { qc::ad_hknight_shot (self, 2.0f); }}, // $magicc10
	{fnum::ad_hknight_magicc11, 165, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_hknight_shot (self, 3.0f); }}, // $magicc11

	// ad/ad_mon_hknight.qc:453
	{fnum::ad_hknight_pain1, 37, fnum::ad_hknight_pain2}, // $pain1
	{fnum::ad_hknight_pain2, 38, fnum::ad_hknight_pain3}, // $pain2
	{fnum::ad_hknight_pain3, 39, fnum::ad_hknight_pain4}, // $pain3
	{fnum::ad_hknight_pain4, 40, fnum::ad_hknight_pain5}, // $pain4
	{fnum::ad_hknight_pain5, 41, fnum::ad_hknight_run1}, // $pain5

	// ad/ad_mon_hknight.qc:479
	{fnum::ad_hknight_die1, 42, fnum::ad_hknight_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_hknight_die2, 43, fnum::ad_hknight_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_hknight_die3, 44, fnum::ad_hknight_die4, ad_hknight_die3_act}, // $death3
	{fnum::ad_hknight_die4, 45, fnum::ad_hknight_die5}, // $death4
	{fnum::ad_hknight_die5, 46, fnum::ad_hknight_die6}, // $death5
	{fnum::ad_hknight_die6, 47, fnum::ad_hknight_die7}, // $death6
	{fnum::ad_hknight_die7, 48, fnum::ad_hknight_die8}, // $death7
	{fnum::ad_hknight_die8, 49, fnum::ad_hknight_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death8
	{fnum::ad_hknight_die9, 50, fnum::ad_hknight_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_hknight_die10, 51, fnum::ad_hknight_die11}, // $death10
	{fnum::ad_hknight_die11, 52, fnum::ad_hknight_die12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death11
	{fnum::ad_hknight_die12, 53, fnum::ad_hknight_die12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death12

	// ad/ad_mon_hknight.qc:494
	{fnum::ad_hknight_dieb1, 54, fnum::ad_hknight_dieb2}, // $deathb1
	{fnum::ad_hknight_dieb2, 55, fnum::ad_hknight_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_hknight_dieb3, 56, fnum::ad_hknight_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_hknight_dieb4, 57, fnum::ad_hknight_dieb5}, // $deathb4
	{fnum::ad_hknight_dieb5, 58, fnum::ad_hknight_dieb6}, // $deathb5
	{fnum::ad_hknight_dieb6, 59, fnum::ad_hknight_dieb7}, // $deathb6
	{fnum::ad_hknight_dieb7, 60, fnum::ad_hknight_dieb8}, // $deathb7
	{fnum::ad_hknight_dieb8, 61, fnum::ad_hknight_dieb9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb8
	{fnum::ad_hknight_dieb9, 62, fnum::ad_hknight_dieb9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb9
};
// clang-format on
extern const game::FrameTable ad_mon_hknight_frames {frames_ad_mon_hknight, (int)Q_COUNTOF (frames_ad_mon_hknight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_CheckForCharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckForCharge ();
	QCPP_DONEG ();
}
void ad_CheckContinueCharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckContinueCharge ();
	QCPP_DONEG ();
}
void ad_hknight_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_shot (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_hknight_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_pointfire ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointfire ();
	QCPP_DONEG ();
}
void ad_hknight_pointsetup ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointsetup ();
	QCPP_DONEG ();
}
void ad_hknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hknight_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_die ();
	QCPP_DONEG ();
}
void ad_hknight_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_aistates ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_aistates (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_hknight_pointwakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointwakeup ();
	QCPP_DONEG ();
}
void ad_hknight_pointpain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointpain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hknight_pointuse ()
{
	float* const qg = qcvm->globals;
	qc::ad_hknight_pointuse ();
	QCPP_DONEG ();
}
void ad_monster_hell_knight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hell_knight ();
	QCPP_DONEG ();
}
void ad_monster_hell_pointknight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hell_pointknight ();
	QCPP_DONEG ();
}
} // namespace qct
