// ad_mon_hknight.cpp -- the game code of QuakeC's ad/ad_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int targetname = 91;
constexpr int ad_finaldest_x = 3068;
constexpr int ad_finaldest_y = 3069;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_knight_statue = 12049;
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
	G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	if (E (G->self)->ad_movespeed < 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_tetherlock != 0.0f)
	{
		return;
	}
	if (qbi::fabs (E (G->self)->origin.z - E (E (G->self)->enemy)->origin.z) > qk::ad_MONAI_CHARGEZAXIS)
	{
		return;
	}
	if (qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEKNIGHT, 0.0f) != 0.0f)
	{
		return;
	}
	qc::ad_SUB_AttackFinished (game::self (), 2.0f);
	if (E (G->self)->ad_th_charge)
	{
		QCALLD (E (G->self)->ad_th_charge);
		return;
	}
	QCALLD (E (G->self)->ad_th_run);
}

// ad/ad_mon_hknight.qc:143
static void ad_hknight_char_a6_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_char_a6 =[ $char_a6, ad_hknight_char_a7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:147
static void ad_hknight_char_a10_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_char_a10=[ $char_a10, ad_hknight_char_a11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:159
void ad_CheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckContinueCharge);
	if (G->time > E (G->self)->ad_attack_finished)
	{
		qc::ad_SUB_AttackFinished (game::self (), 3.0f);
		QCALLD (E (G->self)->ad_th_run);
		// done charging
		return;
	}
}

// ad/ad_mon_hknight.qc:171
static void ad_hknight_char_b4_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_char_b4 =[ $char_b4, ad_hknight_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(22); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 22.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:182
static void ad_hknight_slice7_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_slice7 =[ $slice7, ad_hknight_slice8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(8); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:196
static void ad_hknight_smash9_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_smash9 =[ $smash9, ad_hknight_smash10 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(3); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:211
static void ad_hknight_watk11_act (Ent)
{
	QCPP_VM ();
	// void() ad_hknight_watk11 =[ $w_attack11, ad_hknight_watk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_hknight.qc:232
void ad_hknight_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_melee);
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (game::Fn (fnum::ad_hknight_slice1), self);
		return;
	}
	if (self->ad_meleeattack == 2.0f)
	{
		game::playFrame (game::Fn (fnum::ad_hknight_smash1), self);
		return;
	}
	game::playFrame (game::Fn (fnum::ad_hknight_watk1), self);
	self.set (&qfields::ad_meleeattack, 0.0f);
}

// ad/ad_mon_hknight.qc:245
void ad_hknight_shot (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_shot);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::hknight_attack1_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_HKSPIKE + (G->ad_skill * qk::ad_SPEED_HKSKILL));
	glm::vec3 ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	bi::makevectors (ad_offang);
	glm::vec3 ad_org = ((self->origin + self->mins) + (self->size * 0.5f)) + (G->v_forward * 20.0f);
	glm::vec3 ad_dir = qbi::normalize (G->v_forward);
	ad_dir.z = (0.0f - ad_dir.z) + ((qbi::random () - 0.5f) * 0.100000001f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_HKN, self->ad_attack_speed);
}

// ad/ad_mon_hknight.qc:273
static void ad_hknight_magica7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hknight_magica7 =[ $magica7, ad_hknight_magica8 ] {
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_hknight_magica7), qk::VR_AIM_WIDE) != 0.0f)
	{
		return;
	}
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:292
static void ad_hknight_magicb7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hknight_magicb7 =[ $magicb7, ad_hknight_magicb8 ] {
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_hknight_magicb7), qk::VR_AIM_WIDE) != 0.0f)
	{
		return;
	}
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:309
static void ad_hknight_magicc6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hknight_magicc6 =[ $magicc6, ad_hknight_magicc7 ] {
	// AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	if (qc::VR_AimCone_Wait (self, game::Fn (fnum::ad_hknight_magicc6), qk::VR_AIM_WIDE) != 0.0f)
	{
		return;
	}
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_hknight.qc:322
void ad_hknight_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment.set (&qfields::mdl, self->ad_weaponglow);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	}
}

// ad/ad_mon_hknight.qc:338
void ad_hknight_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_hknight.qc:347
void ad_hknight_pointfire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointfire);
	glm::vec3 ad_hkp_end;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->t_width < G->time)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 0.75f, qk::ATTN_IDLE);
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	game::self ().set (&qfields::frame, E (G->self)->frame + E (G->self)->ad_pos3.z);
	if (E (G->self)->frame < E (G->self)->ad_pos3.x)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_pos3.y);
	}
	if (E (G->self)->frame > E (G->self)->ad_pos3.y)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_pos3.x);
	}
	game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (E (G->self)->ad_movetarget)->origin - E (G->self)->origin));
	bi::ChangeYaw ();
	bi::makevectors (E (G->self)->angles);
	glm::vec3 ad_hkp_start = ((G->v_forward * E (G->self)->pos1.x) + (G->v_right * E (G->self)->pos1.y)) +
	                         (G->v_up * E (G->self)->pos1.z);
	glm::vec3 ad_hkp_rand = G->v_forward * (E (G->self)->pos2.x * qbi::random ());
	ad_hkp_rand = ad_hkp_rand + (G->v_right * (E (G->self)->pos2.y * qbi::random ()));
	ad_hkp_rand = ad_hkp_rand + (G->v_up * (E (G->self)->pos2.z * qbi::random ()));
	ad_hkp_start = (ad_hkp_start + E (G->self)->origin) + ad_hkp_rand;
	if (E (G->self)->t_length > 0.0f)
	{
		ad_hkp_end = qc::ad_vecrand (0.0f, E (G->self)->t_length, 1.0f);
		ad_hkp_end = ad_hkp_end + E (E (G->self)->ad_movetarget)->origin;
	}
	else
	{
		ad_hkp_end = E (E (G->self)->ad_movetarget)->origin;
	}
	if (E (G->self)->ad_attachment)
	{
		bi::setorigin (E (G->self)->ad_attachment, E (G->self)->origin);
		Ent (E (G->self)->ad_attachment).set (&qfields::frame, E (G->self)->frame);
		Ent (E (G->self)->ad_attachment).set (&qfields::angles, E (G->self)->angles);
		float t6 = E (G->self)->ad_attachment.bits ();
		Ent (QI (t6)).set (&qfields::alpha, E (E (G->self)->ad_attachment)->alpha + qbi::random ());
		if (E (E (G->self)->ad_attachment)->alpha > 1.0f)
		{
			Ent (E (G->self)->ad_attachment).set (&qfields::alpha, 0.00999999978f);
		}
		game::self ().set (&qfields::lip, E (E (G->self)->ad_attachment)->skin + 1.0f);
		if (E (G->self)->lip > 3.0f)
		{
			game::self ().set (&qfields::lip, 0.0f);
		}
		Ent (E (G->self)->ad_attachment).set (&qfields::skin, E (G->self)->lip);
		qc::ad_particle_explode (game::self (), ad_hkp_start, 2.0f, 1.0f, qk::ad_PARTICLE_BURST_BLUE, qk::ad_PARTICLE_BURST_LOSTUP);
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.x);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.y);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_start.z);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.x);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.y);
	qc::WriteCoord (to::everyoneLossy (), ad_hkp_end.z);
	if (E (G->self)->dmg > 0.0f)
	{
		qc::ad_LightningDamage (ad_hkp_start, ad_hkp_end, G->self, E (G->self)->dmg);
	}
	game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_hknight.qc:425
void ad_hknight_pointsetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointsetup);
	game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
	if (!E (G->self)->ad_movetarget)
	{
		bi::dprint (qstr::pointing_knight_invalid_target_nl);
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	QSETF (G->self, fld::ad_finaldest_x, 540413, E (G->self)->ad_pain_flinch);
	QSETF (G->self, fld::ad_finaldest_y, 540416, E (G->self)->ad_pain_timeout);
	game::self ().set (&qfields::ad_pain_timeout, 0.0f);
	game::self ().set (&qfields::ad_pain_flinch, 0.0f);
	game::self ().set (&qfields::ad_pain_ignore, 0.0f);
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	game::self ().set (&qfields::ad_noinfighting, 0.0f);
	game::self ().set (&qfields::ad_infightextra, 0.0f);
	game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_MONSTER));
	game::self ().set (&qfields::enemy, G->world);
	qc::ad_hknight_create_attachment (game::self ());
	QCALLD (E (G->self)->ad_th_run);
}

// ad/ad_mon_hknight.qc:461
void ad_hknight_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (game::Fn (fnum::ad_hknight_pain1));
			return;
		}
		if (self->ad_pain_check == 2.0f)
		{
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			self.set (&qfields::ad_axhitme, 0.0f);
			game::playFrame (game::Fn (fnum::ad_hknight_pain1));
		}
	}
}

// ad/ad_mon_hknight.qc:481
static void ad_hknight_die3_act (Ent)
{
	// void() ad_hknight_die3 =[ $death3, ad_hknight_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_hknight.qc:507
void ad_hknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_die);
	qc::ad_monster_death_precheck ();
	qc::ad_hknight_remove_attachment (game::self ());
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		// Forward - standard
		if (qbi::random () > 0.5f)
		{
			game::playFrame (game::Fn (fnum::ad_hknight_die1));
			return;
		}
		// Backward - standard
		game::playFrame (game::Fn (fnum::ad_hknight_dieb1));
	}
}

// ad/ad_mon_hknight.qc:523
void ad_hknight_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_sword_sound);
	self.set (&qfields::lip, qbi::random ());
	if (self->lip < 0.25f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1a_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (self->lip < 0.5f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2a_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (self->lip < 0.75f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1b_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2b_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_hknight.qc:535
void ad_hknight_aistates (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_aistates);
	// Idling on feet
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_hknight_stand1));
	// Walking
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_hknight_walk1));
	// Running
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_hknight_run1));
	// Sword attack
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_hknight_melee));
	// Fire spikes
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_hknight_magicc1));
	// Run + melee
	self.set (&qfields::ad_th_charge, game::Fn (fnum::ad_hknight_char_a1));
	// Stumble and pain
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_hknight_pain));
	// Face meets floor
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_hknight_die));
}

// ad/ad_mon_hknight.qc:548
void ad_hknight_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_wakeup);
	// Check for sudden death!
	if (self->health < 0.0f)
	{
		return;
	}
	// no re-trigger
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Can receive damage
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// Restore AI state functions
	qc::ad_hknight_aistates (self);
	// Check for targets
	qc::ad_monster_targets (self);
}

// ad/ad_mon_hknight.qc:563
void ad_hknight_pointwakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointwakeup);
	const Ent self = game::self ();
	if (self->health < 0.0f)
	{
		return;
	}
	float t0 = self->ad_reset_health;
	self.set (&qfields::max_health, t0);
	self.set (&qfields::health, t0);
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, self->enemy);
		// Trigger once
		self.set (&qfields::ad_target2, qstr::empty);
	}
	self.set (&qfields::ad_pain_flinch, self->ad_finaldest.x);
	self.set (&qfields::ad_pain_timeout, self->ad_finaldest.y);
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
	{
		self.set (&qfields::ad_resist_nails, 0.200000003f);
	}
	// Remove glowing sword
	qc::ad_hknight_remove_attachment (self);
	// Restore AI state functions
	qc::ad_hknight_aistates (self);
	if (self->enemy)
	{
		// Sword sounds!
		qc::ad_monster_sightsound (self);
		// Setup goals and targets
		qc::ad_FoundHuntTarget (self, 1.0f);
		// Move to running
		self.set (&qfields::think, self->ad_th_run);
		// Stand around
	}
	else
	{
		self.set (&qfields::think, self->ad_th_stand);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_hknight.qc:599
void ad_hknight_pointpain (Ent, Ent ad_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointpain);
	const Ent self = game::self ();
	self.set (&qfields::ad_pain_finished, 0.0f);
	if (!QI ((float)((int)E (ad_attacker)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	self.set (&qfields::enemy, ad_attacker);
	qc::ad_hknight_pointwakeup ();
}

// ad/ad_mon_hknight.qc:610
void ad_hknight_pointuse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hknight_pointuse);
	const Ent self = game::self ();
	if (self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	if ((float)((int)E (G->ad_activator)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
	}
	else
	{
		self.set (&qfields::enemy, G->world);
	}
	qc::ad_hknight_pointwakeup ();
}

// ad/ad_mon_hknight.qc:629
void ad_monster_hell_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_knight);
	if (qc::ad_monster_checkrandomizer () == 1.0f)
	{
		return;
	}
	if (qc::ad_monster_checkspawn (game::self ()) == 1.0f)
	{
		return;
	}
	// Original ID Knight + extra skins
	game::self ().set (&qfields::mdl, qstr::progs_mon_hknight_mdl);
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_hellkn_mdl);
	// Unique sword
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_hknightsword_mdl);
	// left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	bi::precache_model (E (G->self)->mdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	bi::precache_model (Str (G->ad_MODEL_PROJ_HKN));
	bi::precache_model (E (G->self)->ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	game::self ().set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_METALA);
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	if (qbi::random () < 0.5f)
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	bi::precache_sound (qstr::hknight_attack1_wav);
	bi::precache_sound (qstr::hknight_hit_wav);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
	{
		game::self ().set (&qfields::ad_idle_sound, qstr::statue_idle1_wav);
		game::self ().set (&qfields::ad_idle_sound2, qstr::statue_idle2_wav);
		game::self ().set (&qfields::ad_idle_soundcom, qstr::statue_comidle_wav);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		bi::precache_sound (E (G->self)->ad_idle_sound2);
		bi::precache_sound (E (G->self)->ad_idle_soundcom);
		game::self ().set (&qfields::ad_sight_sound, qstr::statue_sight_wav);
		game::self ().set (&qfields::ad_pain_sound, qstr::statue_hurt_wav);
		game::self ().set (&qfields::ad_death_sound, qstr::statue_death_wav);
		// Stoney sword
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
		// Cache gib models
		qc::ad_precache_stonegibs ();
		// Stoney gibs!
		game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_STONE);
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	else
	{
		game::self ().set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
		bi::precache_sound (E (G->self)->ad_idle_sound);
		game::self ().set (&qfields::ad_sight_sound, qstr::hknight_sight1_wav);
		game::self ().set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
		game::self ().set (&qfields::ad_death_sound, qstr::hknight_death1_wav);
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			// precache gibs
			qc::ad_precache_poisongibs ();
			// Poisonous blood trails
			game::self ().set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
			bi::precache_model (Str (G->ad_MODEL_PROJ_HKNGRN));
		}
	}
	bi::precache_sound (E (G->self)->ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_death_sound);
	bi::precache_sound (qstr::weapons_sword1a_wav);
	bi::precache_sound (qstr::weapons_sword1b_wav);
	bi::precache_sound (qstr::weapons_sword2a_wav);
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// No interaction with world
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, qk::ad_HP_MONHELLK);
	}
	// Not easy to gib
	game::self ().set (&qfields::ad_gibhealth, -40.0f);
	// Still in one piece
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// Medium pain threshold
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	// Higher than a knight
	game::self ().set (&qfields::ad_pain_timeout, 1.5f);
	// Heavy player
	game::self ().set (&qfields::ad_steptype, qk::ad_FS_TYPEHEAVY);
	// randomize last melee attack
	game::self ().set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 3.0f));
	// Face meets floor
	game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_hknight_die));
	game::self ().set (&qfields::ad_deathstring, qstr::was_slain_by_a_hell_knight);
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_POINT_KNIGHT) != 0.0f)
	{
		game::self ().set (&qfields::ad_weaponglow, qstr::progs_mon_hknight_glow_mdl);
		// Glowing magical swords
		bi::precache_model (E (G->self)->ad_weaponglow);
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
		{
			// Stone hates metal!
			game::self ().set (&qfields::ad_classgroup, qk::ad_CG_STONE);
			// Stone skin
			game::self ().set (&qfields::ad_exactskin, 1.0f);
			game::self ().set (&qfields::skin, 1.0f);
			// Higher resistance
			game::self ().set (&qfields::ad_pain_flinch, 60.0f);
			// resistant to shadow axe
			game::self ().set (&qfields::ad_pain_longanim, 0.0f);
			// high pain threshold
			game::self ().set (&qfields::ad_pain_timeout, 2.0f);
			// Immune to slime/lava
			game::self ().set (&qfields::ad_no_liquiddmg, 1.0f);
		}
		// Find target before shoot
		game::self ().set (&qfields::ad_th_stand, game::Fn (fnum::ad_hknight_pointsetup));
		// Keep Looping
		game::self ().set (&qfields::ad_th_run, game::Fn (fnum::ad_hknight_pointfire));
		// Release from pointing
		game::self ().set (&qfields::ad_th_pain, game::Fn (fnum::ad_hknight_pointpain));
		// Special trigger event
		game::self ().set (&qfields::ad_think1, game::Fn (fnum::ad_hknight_pointuse));
		// Save for later
		game::self ().set (&qfields::ad_reset_health, E (G->self)->health);
		// Should be impossible to kill
		game::self ().set (&qfields::health, qk::ad_MEGADEATH);
		// Random target factor
		if (E (G->self)->t_length < 0.0f)
		{
			game::self ().set (&qfields::t_length, 5.0f);
		}
		// Contact damage
		if (E (G->self)->dmg < 0.0f)
		{
			game::self ().set (&qfields::dmg, 5.0f);
		}
		if (qc::ad_CheckZeroVector (E (G->self)->pos1) != 0.0f)
		{
			game::self ().set (&qfields::pos1, glm::vec3 (20.0f, 0.0f, 24.0f));
		}
		if (qc::ad_CheckZeroVector (E (G->self)->pos2) != 0.0f)
		{
			game::self ().set (&qfields::pos2, glm::vec3 (30.0f, 0.0f, 2.0f));
		}
		if (qc::ad_CheckZeroVector (E (G->self)->ad_pos3) != 0.0f)
		{
			game::self ().set (&qfields::ad_pos3, glm::vec3 (98.0f, 103.0f, 1.0f));
		}
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_STATUE) != 0.0f)
	{
		// Stone hates metal!
		game::self ().set (&qfields::ad_classgroup, qk::ad_CG_STONE);
		// Cannot be poisonous and stone!
		game::self ().set (&qfields::ad_poisonous, 0.0f);
		// Tough skin for nails
		game::self ().set (&qfields::ad_resist_nails, 0.5f);
		// Reflect nail projectiles
		game::self ().set (&qfields::ad_reflectnails, 1.0f);
		// Stone skin
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
		// Higher resistance
		game::self ().set (&qfields::ad_pain_flinch, 60.0f);
		// resistant to shadow axe
		game::self ().set (&qfields::ad_pain_longanim, 0.0f);
		// high pain threshold
		game::self ().set (&qfields::ad_pain_timeout, 2.0f);
		// Immune to slime/lava
		game::self ().set (&qfields::ad_no_liquiddmg, 1.0f);
		game::self ().set (&qfields::ad_deathstring, qstr::was_smashed_by_a_stone_hell);
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_NOTFROZEN) != 0.0f)
		{
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::ad_MON_STATUE);
			// setup AI state functions
			qc::ad_hknight_aistates (game::self ());
			// Start as a statue
		}
		else
		{
			game::self ().set (&qfields::ad_spawnstatue, 1.0f);
			// Stone idle sound
			game::self ().set (&qfields::ad_th_stand, game::Fn (fnum::ad_knight_statue));
			// Wakeup function when triggered
			game::self ().set (&qfields::ad_think1, game::Fn (fnum::ad_hknight_wakeup));
			if (!QI (E (G->self)->pos1.x))
			{
				// self.pos1_x = $w_attack1;  // Default pose (attacking)
				QSETF (G->self, fld::pos1, 540987, 133.0f);
				// self.pos1_y = $w_attack15;
				QSETF (G->self, fld::pos1_y, 540989, 147.0f);
			}
			if (E (G->self)->frame > 0.0f)
			{
				float t0 = E (G->self)->frame;
				QSETF (G->self, fld::pos1_y, 540995, t0);
				QSETF (G->self, fld::pos1, 540997, t0);
			}
			QSETF (G->self, fld::pos1_z, 541003, qbi::fabs (E (G->self)->pos1.y - E (G->self)->pos1.x));
			// Setup frame / pose
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
			// can be chopped with shadow axe
		}
	}
	else
	{
		game::self ().set (&qfields::ad_pain_longanim, 1.0f);
		// Classic tincan!
		game::self ().set (&qfields::ad_classgroup, qk::ad_CG_DKNIGHT);
		// setup AI state functions
		qc::ad_hknight_aistates (game::self ());
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_MONHELLK);
	game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// ad/ad_mon_hknight.qc:836
void ad_monster_hell_pointknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hell_pointknight);
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_MON_POINT_KNIGHT));
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_NOTFROZEN));
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SPAWN_ANGRY));
	// Never poisonous
	game::self ().set (&qfields::ad_poisonous, 0.0f);
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		bi::dprint (qstr::pointing_knight_needs_target_nl);
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	qc::ad_monster_hell_knight ();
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
	{fnum::ad_hknight_walk2, 10, fnum::ad_hknight_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_hknight_walk3, 11, fnum::ad_hknight_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_hknight_walk4, 12, fnum::ad_hknight_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_hknight_walk5, 13, fnum::ad_hknight_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_hknight_walk6, 14, fnum::ad_hknight_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_hknight_walk7, 15, fnum::ad_hknight_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_hknight_walk8, 16, fnum::ad_hknight_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_hknight_walk9, 17, fnum::ad_hknight_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_hknight_walk10, 18, fnum::ad_hknight_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_hknight_walk11, 19, fnum::ad_hknight_walk12, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (3.0f); }}, // $walk11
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
	{fnum::ad_hknight_run2, 30, fnum::ad_hknight_run3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_hknight_run3, 31, fnum::ad_hknight_run4, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run3
	{fnum::ad_hknight_run4, 32, fnum::ad_hknight_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run4
	{fnum::ad_hknight_run5, 33, fnum::ad_hknight_run6, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run5
	{fnum::ad_hknight_run6, 34, fnum::ad_hknight_run7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (25.0f); }}, // $run6
	{fnum::ad_hknight_run7, 35, fnum::ad_hknight_run8, [] (Ent) { qc::ad_ai_run (21.0f); }}, // $run7
	{fnum::ad_hknight_run8, 36, fnum::ad_hknight_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run8

	// ad/ad_mon_hknight.qc:138
	{fnum::ad_hknight_char_a1, 63, fnum::ad_hknight_char_a2, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); }}, // $char_a1
	{fnum::ad_hknight_char_a2, 64, fnum::ad_hknight_char_a3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_charge (self, 25.0f); }}, // $char_a2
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
	{fnum::ad_hknight_char_a14, 76, fnum::ad_hknight_char_a15, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_charge (self, 25.0f); }}, // $char_a14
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
	{fnum::ad_hknight_slice3, 114, fnum::ad_hknight_slice4, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_charge (self, 13.0f); }}, // $slice3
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
	{fnum::ad_hknight_smash4, 125, fnum::ad_hknight_smash5, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_charge (self, 11.0f); }}, // $smash4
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
	{fnum::ad_hknight_watk22, 154, fnum::ad_hknight_run1, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_charge (self, 3.0f); }}, // $w_attack22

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
