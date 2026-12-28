// ad_mon_dfury.cpp -- the game code of QuakeC's ad/ad_mon_dfury.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dfury.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dfury.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dfury_standB1 = 13621;
constexpr int ad_dfury_standB2 = 13622;
constexpr int ad_dfury_standB3 = 13623;
constexpr int ad_dfury_standB4 = 13624;
constexpr int ad_dfury_standB5 = 13625;
constexpr int ad_dfury_standB6 = 13626;
constexpr int ad_dfury_standB7 = 13627;
constexpr int ad_dfury_standB8 = 13628;
constexpr int ad_dfury_standB9 = 13629;
constexpr int ad_dfury_standB10 = 13630;
constexpr int ad_dfury_standB11 = 13631;
constexpr int ad_dfury_standB12 = 13632;
constexpr int ad_dfury_standC1 = 13633;
constexpr int ad_dfury_standC2 = 13634;
constexpr int ad_dfury_standC3 = 13635;
constexpr int ad_dfury_standC4 = 13636;
constexpr int ad_dfury_standC5 = 13637;
constexpr int ad_dfury_standC6 = 13638;
constexpr int ad_dfury_standC7 = 13639;
constexpr int ad_dfury_standC8 = 13640;
constexpr int ad_dfury_standC9 = 13641;
constexpr int ad_dfury_standC10 = 13642;
constexpr int ad_dfury_standC11 = 13643;
constexpr int ad_dfury_standC12 = 13644;
constexpr int ad_dfury_standC13 = 13645;
constexpr int ad_dfury_standC14 = 13646;
constexpr int ad_dfury_standC15 = 13647;
constexpr int ad_dfury_standC16 = 13648;
constexpr int ad_dfury_standC17 = 13649;
constexpr int ad_dfury_standC18 = 13650;
constexpr int ad_dfury_standC19 = 13651;
constexpr int ad_dfury_standC20 = 13652;
constexpr int ad_dfury_standRL1 = 13653;
constexpr int ad_dfury_standRL2 = 13654;
constexpr int ad_dfury_standRL3 = 13655;
constexpr int ad_dfury_standRL4 = 13656;
constexpr int ad_dfury_standRL5 = 13657;
constexpr int ad_dfury_standRL6 = 13658;
constexpr int ad_dfury_standRL7 = 13659;
constexpr int ad_dfury_standR1 = 13660;
constexpr int ad_dfury_standR2 = 13661;
constexpr int ad_dfury_standR3 = 13662;
constexpr int ad_dfury_standR4 = 13663;
constexpr int ad_dfury_standR5 = 13664;
constexpr int ad_dfury_standR6 = 13665;
constexpr int ad_dfury_standR7 = 13666;
constexpr int ad_dfury_standR8 = 13667;
constexpr int ad_dfury_standR9 = 13668;
constexpr int ad_dfury_standR10 = 13669;
constexpr int ad_dfury_standR11 = 13670;
constexpr int ad_dfury_standR12 = 13671;
constexpr int ad_dfury_standLR1 = 13672;
constexpr int ad_dfury_standLR2 = 13673;
constexpr int ad_dfury_standLR3 = 13674;
constexpr int ad_dfury_standLR4 = 13675;
constexpr int ad_dfury_standLR5 = 13676;
constexpr int ad_dfury_standLR6 = 13677;
constexpr int ad_dfury_standLR7 = 13678;
constexpr int ad_dfury_standL1 = 13679;
constexpr int ad_dfury_standL2 = 13680;
constexpr int ad_dfury_standL3 = 13681;
constexpr int ad_dfury_standL4 = 13682;
constexpr int ad_dfury_standL5 = 13683;
constexpr int ad_dfury_standL6 = 13684;
constexpr int ad_dfury_standL7 = 13685;
constexpr int ad_dfury_standL8 = 13686;
constexpr int ad_dfury_standL9 = 13687;
constexpr int ad_dfury_standL10 = 13688;
constexpr int ad_dfury_standL11 = 13689;
constexpr int ad_dfury_standL12 = 13690;
constexpr int ad_dfury_walk1 = 13691;
constexpr int ad_dfury_walk2 = 13692;
constexpr int ad_dfury_walk3 = 13693;
constexpr int ad_dfury_walk4 = 13694;
constexpr int ad_dfury_walk5 = 13695;
constexpr int ad_dfury_walk6 = 13696;
constexpr int ad_dfury_walk7 = 13697;
constexpr int ad_dfury_walk8 = 13698;
constexpr int ad_dfury_walk9 = 13699;
constexpr int ad_dfury_walk10 = 13700;
constexpr int ad_dfury_walk11 = 13701;
constexpr int ad_dfury_walk12 = 13702;
constexpr int ad_dfury_walk13 = 13703;
constexpr int ad_dfury_walk14 = 13704;
constexpr int ad_dfury_run1 = 13705;
constexpr int ad_dfury_run2 = 13706;
constexpr int ad_dfury_run3 = 13707;
constexpr int ad_dfury_run4 = 13708;
constexpr int ad_dfury_run5 = 13709;
constexpr int ad_dfury_run6 = 13710;
constexpr int ad_dfury_slice1 = 13711;
constexpr int ad_dfury_slice2 = 13712;
constexpr int ad_dfury_slice3 = 13713;
constexpr int ad_dfury_slice4 = 13714;
constexpr int ad_dfury_slice5 = 13715;
constexpr int ad_dfury_slice6 = 13716;
constexpr int ad_dfury_slice7 = 13717;
constexpr int ad_dfury_slice8 = 13718;
constexpr int ad_dfury_slice9 = 13719;
constexpr int ad_dfury_slice10 = 13720;
constexpr int ad_dfury_slice11 = 13721;
constexpr int ad_dfury_smash1 = 13722;
constexpr int ad_dfury_smash2 = 13723;
constexpr int ad_dfury_smash3 = 13724;
constexpr int ad_dfury_smash4 = 13725;
constexpr int ad_dfury_smash5 = 13726;
constexpr int ad_dfury_smash6 = 13727;
constexpr int ad_dfury_smash7 = 13728;
constexpr int ad_dfury_smash8 = 13729;
constexpr int ad_dfury_smash9 = 13730;
constexpr int ad_dfury_smash10 = 13731;
constexpr int ad_dfury_smash11 = 13732;
constexpr int ad_dfury_rswing1 = 13733;
constexpr int ad_dfury_rswing3 = 13734;
constexpr int ad_dfury_rswing4 = 13735;
constexpr int ad_dfury_rswing5 = 13736;
constexpr int ad_dfury_rswing6 = 13737;
constexpr int ad_dfury_rswing7 = 13738;
constexpr int ad_dfury_rswing8 = 13739;
constexpr int ad_dfury_lswing1 = 13740;
constexpr int ad_dfury_lswing3 = 13741;
constexpr int ad_dfury_lswing4 = 13742;
constexpr int ad_dfury_lswing5 = 13743;
constexpr int ad_dfury_lswing6 = 13744;
constexpr int ad_dfury_lswing7 = 13745;
constexpr int ad_dfury_lswing8 = 13746;
constexpr int ad_dfury_JumpTouch = 13747;
constexpr int ad_dfury_lunge1 = 13748;
constexpr int ad_dfury_lunge2 = 13749;
constexpr int ad_dfury_lunge3 = 13750;
constexpr int ad_dfury_lunge4 = 13751;
constexpr int ad_dfury_lunge5 = 13752;
constexpr int ad_dfury_lunge6 = 13753;
constexpr int ad_dfury_lunge7 = 13754;
constexpr int ad_dfury_lunge8 = 13755;
constexpr int ad_dfury_lunge9 = 13756;
constexpr int ad_dfury_lunge10 = 13757;
constexpr int ad_dfury_lunge11 = 13758;
constexpr int ad_dfury_lunge12 = 13759;
constexpr int ad_dfury_lunge13 = 13760;
constexpr int ad_dfury_lunge14 = 13761;
constexpr int ad_dfury_lunge15 = 13762;
constexpr int ad_dfury_watk1 = 13763;
constexpr int ad_dfury_watk3 = 13764;
constexpr int ad_dfury_watk4 = 13765;
constexpr int ad_dfury_watk5 = 13766;
constexpr int ad_dfury_watk6 = 13767;
constexpr int ad_dfury_watk7 = 13768;
constexpr int ad_dfury_watk8 = 13769;
constexpr int ad_dfury_watk9 = 13770;
constexpr int ad_dfury_watk10 = 13771;
constexpr int ad_dfury_watk11 = 13772;
constexpr int ad_dfury_watk12 = 13773;
constexpr int ad_dfury_watk13 = 13774;
constexpr int ad_dfury_watk14 = 13775;
constexpr int ad_dfury_watk15 = 13776;
constexpr int ad_dfury_watk16 = 13777;
constexpr int ad_dfury_watk17 = 13778;
constexpr int ad_dfury_watk18 = 13779;
constexpr int ad_dfury_watk19 = 13780;
constexpr int ad_dfury_watk20 = 13781;
constexpr int ad_dfury_watk21 = 13782;
constexpr int ad_dfury_watk22 = 13783;
constexpr int ad_dfury_melee = 13784;
constexpr int ad_dfury_magica_shot = 13785;
constexpr int ad_dfury_magicb_shot = 13786;
constexpr int ad_dfury_attachment_finish = 13787;
constexpr int ad_dfury_attachment_setup = 13788;
constexpr int ad_dfury_attachment_update = 13789;
constexpr int ad_dfury_magica1 = 13790;
constexpr int ad_dfury_magica2 = 13791;
constexpr int ad_dfury_magica3 = 13792;
constexpr int ad_dfury_magica4 = 13793;
constexpr int ad_dfury_magica5 = 13794;
constexpr int ad_dfury_magica6 = 13795;
constexpr int ad_dfury_magica7 = 13796;
constexpr int ad_dfury_magica8 = 13797;
constexpr int ad_dfury_magica9 = 13798;
constexpr int ad_dfury_magica10 = 13799;
constexpr int ad_dfury_magica11 = 13800;
constexpr int ad_dfury_magica12 = 13801;
constexpr int ad_dfury_magica13 = 13802;
constexpr int ad_dfury_magica14 = 13803;
constexpr int ad_dfury_magica15 = 13804;
constexpr int ad_dfury_magicb1 = 13805;
constexpr int ad_dfury_magicb2 = 13806;
constexpr int ad_dfury_magicb3 = 13807;
constexpr int ad_dfury_magicb4 = 13808;
constexpr int ad_dfury_magicb5 = 13809;
constexpr int ad_dfury_magicb6 = 13810;
constexpr int ad_dfury_magicb7 = 13811;
constexpr int ad_dfury_magicb8 = 13812;
constexpr int ad_dfury_magicb9 = 13813;
constexpr int ad_dfury_magicb10 = 13814;
constexpr int ad_dfury_magicb11 = 13815;
constexpr int ad_dfury_magicb12 = 13816;
constexpr int ad_dfury_magicb13 = 13817;
constexpr int ad_dfury_magic = 13818;
constexpr int ad_dfury_painA1 = 13819;
constexpr int ad_dfury_painA2 = 13820;
constexpr int ad_dfury_painA3 = 13821;
constexpr int ad_dfury_painA4 = 13822;
constexpr int ad_dfury_painA5 = 13823;
constexpr int ad_dfury_painD1 = 13824;
constexpr int ad_dfury_painD2 = 13825;
constexpr int ad_dfury_painD3 = 13826;
constexpr int ad_dfury_painD4 = 13827;
constexpr int ad_dfury_painD5 = 13828;
constexpr int ad_dfury_painD6 = 13829;
constexpr int ad_dfury_painD7 = 13830;
constexpr int ad_dfury_painD8 = 13831;
constexpr int ad_dfury_painD9 = 13832;
constexpr int ad_dfury_painD10 = 13833;
constexpr int ad_dfury_painD11 = 13834;
constexpr int ad_dfury_pain = 13835;
constexpr int ad_dfury_die1 = 13836;
constexpr int ad_dfury_die2 = 13837;
constexpr int ad_dfury_die3 = 13838;
constexpr int ad_dfury_die4 = 13839;
constexpr int ad_dfury_die5 = 13840;
constexpr int ad_dfury_die6 = 13841;
constexpr int ad_dfury_die7 = 13842;
constexpr int ad_dfury_die8 = 13843;
constexpr int ad_dfury_die9 = 13844;
constexpr int ad_dfury_die10 = 13845;
constexpr int ad_dfury_die11 = 13846;
constexpr int ad_dfury_die12 = 13847;
constexpr int ad_dfury_die13 = 13848;
constexpr int ad_dfury_die14 = 13849;
constexpr int ad_dfury_die15 = 13850;
constexpr int ad_dfury_die16 = 13851;
constexpr int ad_dfury_dieb1 = 13852;
constexpr int ad_dfury_dieb2 = 13853;
constexpr int ad_dfury_dieb3 = 13854;
constexpr int ad_dfury_dieb4 = 13855;
constexpr int ad_dfury_dieb5 = 13856;
constexpr int ad_dfury_dieb6 = 13857;
constexpr int ad_dfury_dieb7 = 13858;
constexpr int ad_dfury_dieb8 = 13859;
constexpr int ad_dfury_dieb9 = 13860;
constexpr int ad_dfury_dieb10 = 13861;
constexpr int ad_dfury_dieb11 = 13862;
constexpr int ad_dfury_dieb12 = 13863;
constexpr int ad_dfury_dieb13 = 13864;
constexpr int ad_dfury_dieb14 = 13865;
constexpr int ad_dfury_die = 13866;
constexpr int ad_dfury_sword_sound = 13867;
constexpr int ad_dfury_grunt_sound = 13868;
constexpr int ad_monster_dfury = 13869;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dfury_grunt1_wav {68933}; // "dknight/dfury_grunt1.wav"
constexpr game::StrImm dknight_dfury_grunt2_wav {68934}; // "dknight/dfury_grunt2.wav"
constexpr game::StrImm dknight_dfury_grunt3_wav {68930}; // "dknight/dfury_grunt3.wav"
constexpr game::StrImm dknight_dfury_grunt4_wav {68931}; // "dknight/dfury_grunt4.wav"
constexpr game::StrImm dknight_dfury_leap_wav {68932}; // "dknight/dfury_leap.wav"
constexpr game::StrImm dknight_dfury_sight_wav {68940}; // "dknight/dfury_sight.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dfury_mdl {68936}; // "progs/h_dfury.mdl"
constexpr game::StrImm progs_mon_dfury_glow_mdl {68937}; // "progs/mon_dfury_glow.mdl"
constexpr game::StrImm progs_mon_dfury_mdl {68935}; // "progs/mon_dfury.mdl"
constexpr game::StrImm progs_w_dfurysword1_mdl {68938}; // "progs/w_dfurysword1.mdl"
constexpr game::StrImm progs_w_dfurysword2_mdl {68939}; // "progs/w_dfurysword2.mdl"
constexpr game::StrImm was_sliced_by_a_fury_knight {68947}; // " was sliced by a Fury Knight\n"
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

// ad/ad_mon_dfury.qc:110
static void ad_dfury_standB8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_standB8 =[ $standB8, ad_dfury_standB9 ] {ad_ai_stand();self.nextthink = self.nextthink + random()*0.2;};
	float t0, t1;
	qc::ad_ai_stand ();
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_dfury.qc:111
static void ad_dfury_standB9_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_standB9 =[ $standB9, ad_dfury_standB10 ] {ad_ai_stand();self.nextthink = self.nextthink + random()*0.2;};
	float t0, t1;
	qc::ad_ai_stand ();
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_dfury.qc:112
static void ad_dfury_standB10_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_standB10 =[ $standB10, ad_dfury_standB11 ] {ad_ai_stand();self.nextthink = self.nextthink + random()*0.2;};
	float t0, t1;
	qc::ad_ai_stand ();
	t0 = E (G->self)->nextthink;
	t1 = qbi::random () * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_dfury.qc:148
static void ad_dfury_standR1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_standR1 =[ $standR1, ad_dfury_standR2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// if (random() < ad_MON_IDLE_ANIMATION && self.ad_weaponswitch < time)
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_ && E (G->self)->ad_weaponswitch < G->time)
	{
		// self.think = ad_dfury_standRL1; // Switch weapon stance
		game::self ().set (&qfields::think, G->ad_dfury_standRL1);
	}
	// ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dfury.qc:175
static void ad_dfury_standL1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_standL1 =[ $standL1, ad_dfury_standL2 ] {ad_monster_idle_sound();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION && self.ad_weaponswitch < time) {
	F (OFS_RETURN) = qbi::random ();
	t0 = QI (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_);
	if (t0)
	{
		t1 = E (G->self)->ad_weaponswitch < G->time;
	}
	if (QF (t0) && t1)
	{
		// self.ad_weaponswitch = time + 1 + random()*3;
		t0 = QI (G->time + 1.0f);
		t1 = qbi::random () * 3.0f;
		t0 = QI (QF (t0) + t1);
		game::self ().set (&qfields::ad_weaponswitch, QF (t0));
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		game::self ().set (&qfields::lefty, E (G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			F (OFS_RETURN) = qbi::rint (qbi::random () * 4.0f);
			game::self ().set (&qfields::lefty, F (OFS_RETURN));
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// if (self.lip < 2) self.think = ad_dfury_standC1;  // Look at weapon
		if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dfury_standC1);
			// else if (self.lip == 2) self.think = ad_dfury_standB1; // Look around
		}
		else if (E (G->self)->lip == 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dfury_standB1);
			// else self.think = ad_dfury_standLR1;     // Switch weapon stance
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dfury_standLR1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dfury.qc:255
static void ad_dfury_smash8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_smash8 =[ $smash9, ad_dfury_smash9 ] {ad_ai_charge(2);self.ad_meleecontact = ad_TRUE; ad_ai_meleesmash(40);};
	qc::ad_ai_charge (game::self (), 2.0f);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (40.0f);
}

// ad/ad_mon_dfury.qc:264
static void ad_dfury_rswing3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_rswing3 =[ $rswing3, ad_dfury_rswing4 ] {ad_dfury_grunt_sound(ad_DFURY_SOUND_LRFURY);ad_ai_charge(5);};
	qc::ad_dfury_grunt_sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dfury.qc:265
static void ad_dfury_rswing4_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_rswing4 =[ $rswing4, ad_dfury_rswing5 ] {ad_ai_charge(8);ad_ai_melee();ad_monster_footstep(ad_FALSE);};
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dfury.qc:269
static void ad_dfury_rswing8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_rswing8 =[ $rswing8, ad_dfury_run1 ] {ad_ai_charge(1);
	float t0, t1;
	qc::ad_ai_charge (self, 1.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE) && self.enemy.health > 0) self.think = ad_dfury_lswing3;
	t0 = qc::ad_ai_checkmelee (self, G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_dfury_lswing3);
	}
	// };
}

// ad/ad_mon_dfury.qc:276
static void ad_dfury_lswing3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_lswing3 =[ $lswing3, ad_dfury_lswing4 ] {ad_dfury_grunt_sound(ad_DFURY_SOUND_OPTIONAL);ad_ai_charge(5);};
	qc::ad_dfury_grunt_sound (self, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dfury.qc:277
static void ad_dfury_lswing4_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_lswing4 =[ $lswing4, ad_dfury_lswing5 ] {ad_ai_charge(8);ad_ai_melee();ad_monster_footstep(ad_FALSE);};
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dfury.qc:281
static void ad_dfury_lswing8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_lswing8 =[ $lswing8, ad_dfury_run1 ] {ad_ai_charge(1);
	float t0, t1;
	qc::ad_ai_charge (self, 1.0f);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE) && self.enemy.health > 0) self.think = ad_dfury_rswing3;
	t0 = qc::ad_ai_checkmelee (self, G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_dfury_rswing3);
	}
	// };
}

// ad/ad_mon_dfury.qc:288
void ad_dfury_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(30);   // Damage any breakables
	qc::ad_ai_jumpbreakable (30.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage (G->other, G->self) != 0.0f;
	if (QI (t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 20 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 20.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_dfury.qc:320
static void ad_dfury_lunge1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_lunge1 =[ $lunge1, ad_dfury_lunge2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPFURYTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// ad_dfury_grunt_sound(ad_DFURY_SOUND_JUMP);
	qc::ad_dfury_grunt_sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_mon_dfury.qc:326
static void ad_dfury_lunge4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_lunge4 =[ $lunge4, ad_dfury_lunge5 ] {
	float t0;
	glm::vec3 v0;
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPFURYTIME;
	self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_dfury_JumpTouch;
	self.set (&qfields::touch, G->ad_dfury_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dfury.qc:339
static void ad_dfury_lunge8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_lunge8 =[ $lunge8, ad_dfury_lunge8 ] {
	float t0, t1;
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360;  //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_dfury_lunge4;   // Keep jumping
		self.set (&qfields::think, G->ad_dfury_lunge4);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dfury.qc:354
static void ad_dfury_lunge13_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_lunge13 =[ $lunge13, ad_dfury_lunge14 ] {ad_ai_charge(1);ad_ai_melee();ad_monster_footstep(ad_FALSE);};
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dfury.qc:356
static void ad_dfury_lunge15_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_lunge15 =[ $lunge15, ad_dfury_run1 ] {ad_ai_resetangles();
	float t0, t1;
	qc::ad_ai_resetangles (self);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE) && self.enemy.health > 0) self.think = ad_dfury_rswing3;
	t0 = qc::ad_ai_checkmelee (self, G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::think, G->ad_dfury_rswing3);
	}
	// };
}

// ad/ad_mon_dfury.qc:378
static void ad_dfury_watk14_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_watk14=[ $w_attack14,ad_dfury_watk15] {ad_ai_charge(18);ad_dfury_grunt_sound(ad_DFURY_SOUND_OPTIONAL);};
	qc::ad_ai_charge (self, 18.0f);
	qc::ad_dfury_grunt_sound (self, G->QVR_HS_RIGHT_HIP_HOLSTER_);
}

// ad/ad_mon_dfury.qc:381
static void ad_dfury_watk17_act (Ent)
{
	QCPP_VM ();
	// void() ad_dfury_watk17=[ $w_attack17,ad_dfury_watk18] {ad_ai_charge(19); ad_monster_footstep(ad_FALSE); ad_ai_melee();};
	qc::ad_ai_charge (game::self (), 19.0f);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dfury.qc:386
static void ad_dfury_watk22_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dfury_watk22=[ $w_attack22,ad_dfury_run1 ] {ad_ai_charge(21);
	int t0;
	qc::ad_ai_charge (self, 21.0f);
	// if (self.enemy.health > 0) {
	if (E (self->enemy)->health > 0.0f)
	{
		// if (ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE)) self.think = ad_dfury_rswing3;
		t0 = QI (qc::ad_ai_checkmelee (self, G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_dfury_rswing3);
			// };
			return;
		}
		// else if (ad_ai_checkmelee(ad_MONAI_JUMPFURYNEAR,ad_FALSE)) self.think = ad_dfury_slice1;
		t0 = QI (qc::ad_ai_checkmelee (self, G->MIN_CHARMER_DISTANCE_, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_dfury_slice1);
			// };
			return;
		}
		// else if (random() < 0.3) self.think = ad_dfury_magic;
		t0 = QI (qbi::random () < 0.300000012f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_dfury_magic);
		}
		// };
	}
}

// ad/ad_mon_dfury.qc:398
void ad_dfury_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_melee);
	// if (self.enemy.flags & ad_FL_MONSTER) ad_dfury_smash1();
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::playFrame (G->ad_dfury_smash1, self);
		// };
		return;
	}
	// self.lip = self.ad_meleeattack;
	self.set (&qfields::lip, self->ad_meleeattack);
	// while (self.lip == self.ad_meleeattack) { self.lip = rint(random()*2); }
	for (;;)
	{
		frame.loop ();
		if (!(self->lip == self->ad_meleeattack))
			break;
		self.set (&qfields::lip, qbi::rint (qbi::random () * 2.0f));
	}
	// self.ad_meleeattack = self.lip;
	self.set (&qfields::ad_meleeattack, self->lip);
	// if (self.ad_meleeattack == 0) ad_dfury_lswing1();   // Quick left
	if (self->ad_meleeattack == 0.0f)
	{
		game::playFrame (G->ad_dfury_lswing1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 1) ad_dfury_rswing1(); // Quick right
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (G->ad_dfury_rswing1, self);
		// };
		return;
	}
	// else ad_dfury_smash1();        // Overhead smash
	game::playFrame (G->ad_dfury_smash1, self);
	// };
}

// ad/ad_mon_dfury.qc:418
void ad_dfury_magica_shot (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magica_shot);
	float ad_shotcount, t3;
	int t2;
	glm::vec3 ad_soffset, ad_dir, ad_offang, v0;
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
	// if (random() < 0.5) ad_shotcount = 2;
	t2 = QI (qbi::random () < 0.5f);
	if (t2)
	{
		ad_shotcount = 2.0f;
		// else ad_shotcount = 3;
	}
	else
	{
		ad_shotcount = 3.0f;
		// ad_offang = vectoangles (self.enemy.origin - self.origin);
	}
	ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
	// ad_offang_y = ad_offang_y + ad_offset * 6;  // Arc offset
	ad_offang.y = ad_offang.y + (ad_offset * 6.0f);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// while (ad_shotcount > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_shotcount > 0.0f))
			break;
		// ad_soffset = v_forward * 20 + v_up * random() * 20;
		v0 = G->v_forward * 20.0f;
		F (OFS_RETURN) = qbi::random ();
		ad_soffset = v0 + ((G->v_up * F (OFS_RETURN)) * 20.0f);
		// if (!ad_visxray(self.enemy, ad_soffset, '0 0 0', ad_TRUE)) ad_soffset = ad_soffset + '0 0 24';
		t2 = QI (qc::ad_visxray (self, self->enemy, ad_soffset, glm::vec3 (0.0f, 0.0f, 0.0f), G->TRUE_));
		if (!t2)
		{
			ad_soffset = ad_soffset + glm::vec3 (0.0f, 0.0f, 24.0f);
		}
		// ad_soffset = self.origin + ad_soffset;
		ad_soffset = self->origin + ad_soffset;
		// ad_dir = normalize (v_forward);
		ad_dir = qbi::normalize (G->v_forward);
		// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1; // Slight wiggle up/down
		t2 = QI (0.0f - ad_dir.z);
		t3 = qbi::random () - 0.5f;
		ad_dir.z = QF (t2) + (t3 * 0.100000001f);
		// self.ad_attack_speed = ad_SPEED_DFURYSPIKE + (ad_skill * ad_SPEED_DFURYSKILL) + random()*10;
		t2 = QI (G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
		t3 = qbi::random () * 10.0f;
		t2 = QI (QF (t2) + t3);
		self.set (&qfields::ad_attack_speed, QF (t2));
		// ad_launch_projectile (ad_soffset, ad_dir, ad_CT_PROJ_FURY2, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_soffset, ad_dir, G->ad_CT_PROJ_FURY2, self->ad_attack_speed);
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_dfury.qc:460
void ad_dfury_magicb_shot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magicb_shot);
	float ad_offset, ad_shotcount, t3;
	int t2;
	glm::vec3 ad_soffset, ad_dir, ad_offang, ad_avel, v0;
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
	// ad_offset = -4; ad_shotcount = 3;
	ad_offset = -4.0f;
	ad_shotcount = 3.0f;
	// while (ad_shotcount > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_shotcount > 0.0f))
			break;
		// ad_offang = vectoangles (self.enemy.origin - self.origin);
		ad_offang = bi::vectoangles (E (self->enemy)->origin - self->origin);
		// ad_offang_y = ad_offang_y + ad_offset;
		ad_offang.y = ad_offang.y + ad_offset;
		// makevectors (ad_offang);
		bi::makevectors (ad_offang);
		// ad_soffset = v_forward * 20 + v_up * (5 + random() * 10);
		v0 = G->v_forward * 20.0f;
		t2 = QI (qbi::random () * 10.0f);
		ad_soffset = v0 + (G->v_up * (5.0f + QF (t2)));
		// if (!ad_visxray(self.enemy, ad_soffset, '0 0 0', ad_TRUE)) ad_soffset = ad_soffset + '0 0 24';
		t2 = QI (qc::ad_visxray (self, self->enemy, ad_soffset, glm::vec3 (0.0f, 0.0f, 0.0f), G->TRUE_));
		if (!t2)
		{
			ad_soffset = ad_soffset + glm::vec3 (0.0f, 0.0f, 24.0f);
		}
		// ad_soffset = self.origin + ad_soffset;
		ad_soffset = self->origin + ad_soffset;
		// ad_dir = normalize (v_forward);
		ad_dir = qbi::normalize (G->v_forward);
		// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1; // Slight wiggle up/down
		t2 = QI (0.0f - ad_dir.z);
		t3 = qbi::random () - 0.5f;
		ad_dir.z = QF (t2) + (t3 * 0.100000001f);
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
		// self.ad_attack_speed = ad_SPEED_DFURYSPIKE + (ad_skill * ad_SPEED_DFURYSKILL) + random()*10;
		t2 = QI (G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
		t3 = qbi::random () * 10.0f;
		t2 = QI (QF (t2) + t3);
		self.set (&qfields::ad_attack_speed, QF (t2));
		// ad_Launch_Missile (ad_soffset, ad_dir, ad_avel, ad_CT_PROJ_FURY1, self.ad_attack_speed );
		qc::ad_Launch_Missile (self, ad_soffset, ad_dir, ad_avel, G->ad_CT_PROJ_FURY1, self->ad_attack_speed);
		// ad_offset = ad_offset + 4;
		ad_offset = ad_offset + 4.0f;
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_dfury.qc:500
void ad_dfury_attachment_finish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_attachment_finish);
	// if (self.state) {
	if (self->state != 0.0f)
	{
		// self.state = ad_FALSE;
		self.set (&qfields::state, 0.0f);
		// self.alpha = 0.1;
		self.set (&qfields::alpha, 0.100000001f);
		// setmodel(self, "");
		bi::setmodel (self, qstr::empty);
	}
	// };
}

// ad/ad_mon_dfury.qc:510
void ad_dfury_attachment_setup (Ent self, float ad_skincolor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_attachment_setup);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.ad_attachment && !self.ad_attachment.state) {
	t0 = self->ad_attachment.ofs ();
	if (t0)
	{
		t1 = QI (!E (self->ad_attachment)->state);
	}
	if (QF (t0) && QF (t1))
	{
		// self.ad_attachment.state = ad_TRUE;
		self->ad_attachment.set (&qfields::state, G->TRUE_);
		// setmodel(self.ad_attachment, self.ad_weaponglow);
		bi::setmodel (self->ad_attachment, self->ad_weaponglow);
		// self.ad_attachment.alpha = 0.1;
		self->ad_attachment.set (&qfields::alpha, 0.100000001f);
		// self.ad_attachment.skin = ad_skincolor;
		self->ad_attachment.set (&qfields::skin, ad_skincolor);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// self.ad_attachment.angles = self.angles;
		self->ad_attachment.set (&qfields::angles, self->angles);
		// self.ad_attachment.nextthink = time + 0.15;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.150000006f);
		// self.ad_attachment.think = ad_dfury_attachment_finish;
		self->ad_attachment.set (&qfields::think, G->ad_dfury_attachment_finish);
	}
	// };
}

// ad/ad_mon_dfury.qc:525
void ad_dfury_attachment_update (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_attachment_update);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.ad_attachment && self.ad_attachment.state) {
	t0 = self->ad_attachment.ofs ();
	if (t0)
	{
		t1 = QI (E (self->ad_attachment)->state);
	}
	if (QF (t0) && QF (t1))
	{
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// self.ad_attachment.angles = self.angles;
		self->ad_attachment.set (&qfields::angles, self->angles);
		// self.ad_attachment.frame = self.frame;
		self->ad_attachment.set (&qfields::frame, self->frame);
		// self.ad_attachment.alpha = 0.3 + random()*0.7;
		t0 = self->ad_attachment.ofs ();
		t1 = QI (qbi::random () * 0.699999988f);
		Ent (t0).set (&qfields::alpha, 0.300000012f + QF (t1));
		// self.ad_attachment.nextthink = time + 0.15;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.150000006f);
		// self.ad_attachment.think = ad_dfury_attachment_finish;
		self->ad_attachment.set (&qfields::think, G->ad_dfury_attachment_finish);
	}
	// };
}

// ad/ad_mon_dfury.qc:577
void ad_dfury_magic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_magic);
	int t0;
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished (self, 2.0f + qbi::random ());
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->cVR_OffHand));
	// if (self.ad_enemydist < ad_MONAI_JUMPFURYNEAR) ad_dfury_magica1();
	if (self->ad_enemydist < G->MIN_CHARMER_DISTANCE_)
	{
		game::playFrame (G->ad_dfury_magica1, self);
		// };
		return;
	}
	// if (random() < 0.2) ad_dfury_magica1();
	t0 = QI (qbi::random () < 0.200000003f);
	if (t0)
	{
		game::playFrame (G->ad_dfury_magica1, self);
		// };
		return;
	}
	// else ad_dfury_magicb1();
	game::playFrame (G->ad_dfury_magicb1, self);
	// };
}

// ad/ad_mon_dfury.qc:609
void ad_dfury_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (random() < 0.9) ad_dfury_painA1 ();  // classic, body recoil
			t0 = qbi::random () < 0.899999976f;
			if (QI (t0))
			{
				game::playFrame (G->ad_dfury_painA1);
				// else {
				return;
			}
			// ad_dfury_painD1 ();      // Cool stumble
			game::playFrame (G->ad_dfury_painD1);
			// self.ad_pain_finished = time + 2;   // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_dfury_painD1 ();
			game::playFrame (G->ad_dfury_painD1);
		}
		// };
	}
}

// ad/ad_mon_dfury.qc:674
void ad_dfury_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "hknight/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::hknight_death1_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dfury_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dfury_die1);
			// };
			return;
		}
		// else ad_dfury_dieb1 ();
		game::playFrame (G->ad_dfury_dieb1);
	}
	// };
}

// ad/ad_mon_dfury.qc:688
void ad_dfury_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_sword_sound);
	// self.ad_weaponstate = random();
	self.set (&qfields::ad_weaponstate, qbi::random ());
	// if (self.ad_weaponstate < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dfury.qc:698
void ad_dfury_grunt_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dfury_grunt_sound);
	float t0;
	// if (ad_soundtype == ad_DFURY_SOUND_PULLAPART)
	if (ad_soundtype == G->TRUE_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt3_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == ad_DFURY_SOUND_OVERSMASH)
	if (ad_soundtype == G->VR_ATT_DAGGER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt4_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == ad_DFURY_SOUND_JUMP)
	if (ad_soundtype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// sound (self, ad_CHAN_WEAPON, "dknight/dfury_leap.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_leap_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (ad_soundtype == ad_DFURY_SOUND_OPTIONAL && random() < 0.8) return;
	if (ad_soundtype == G->QVR_HS_RIGHT_HIP_HOLSTER_ && qbi::random () < 0.800000012f)
	{
		return;
	}
	// self.ad_weaponstate = random();
	self.set (&qfields::ad_weaponstate, qbi::random ());
	// self.ad_weaponswitch = 0.6 + random()*0.4;
	t0 = qbi::random () * 0.400000006f;
	self.set (&qfields::ad_weaponswitch, 0.600000024f + t0);
	// if (self.ad_weaponstate < 0.25) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt1.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt1_wav, self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.5) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt2.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt2_wav, self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_weaponstate < 0.75) sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt3.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	if (self->ad_weaponstate < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt3_wav, self->ad_weaponswitch, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "dknight/dfury_grunt4.wav", self.ad_weaponswitch, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::dknight_dfury_grunt4_wav, self->ad_weaponswitch, G->TRUE_);
	// };
}

// ad/ad_mon_dfury.qc:720
void ad_monster_dfury ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dfury);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dfury.mdl";    // New death knight model
	self.set (&qfields::mdl, qstr::progs_mon_dfury_mdl);
	// self.ad_headmdl = "progs/h_dfury.mdl";    // Matching head
	self.set (&qfields::ad_headmdl, qstr::progs_h_dfury_mdl);
	// self.ad_weaponglow = "progs/mon_dfury_glow.mdl"; // Weapon glow effect
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_dfury_glow_mdl);
	// self.ad_gib1mdl = "progs/w_dfurysword1.mdl";  // Unique sword L
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_dfurysword1_mdl);
	// self.ad_gib2mdl = "progs/w_dfurysword2.mdl";  // Unique sword R
	self.set (&qfields::ad_gib2mdl, qstr::progs_w_dfurysword2_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_weaponglow);  // Glowing magical swords
	bi::precache_model (self->ad_weaponglow);
	// precache_model (ad_MODEL_PROJ_FURY1); // Vore spike ball with smoke trail
	bi::precache_model (Str (G->ad_MODEL_PROJ_FURY1));
	// precache_model (ad_MODEL_PROJ_FURY2); // Wizard spit with smoke trail
	bi::precache_model (Str (G->ad_MODEL_PROJ_FURY2));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib3skin = 2;
	self.set (&qfields::ad_gib3skin, 2.0f);
	// self.ad_gib1sound = self.ad_gib2sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib2sound, G->IID_ANTIGRAV_);
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/death1.wav");
	bi::precache_sound (qstr::hknight_death1_wav);
	// self.ad_pain_sound = "hknight/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// self.ad_sight_sound = "dknight/dfury_sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::dknight_dfury_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY2;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY2));
	// precache_sound (self.ad_meleehitsound);
	bi::precache_sound (self->ad_meleehitsound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// precache_sound ("dknight/dfury_grunt1.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt1_wav);
	// precache_sound ("dknight/dfury_grunt2.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt2_wav);
	// precache_sound ("dknight/dfury_grunt3.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt3_wav);
	// precache_sound ("dknight/dfury_grunt4.wav");
	bi::precache_sound (qstr::dknight_dfury_grunt4_wav);
	// precache_sound ("dknight/dfury_leap.wav");
	bi::precache_sound (qstr::dknight_dfury_leap_wav);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_SHALGRN); // Green voreball
		bi::precache_model (Str (G->ad_MODEL_PROJ_SHALGRN));
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 400;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 400.0f);
	}
	// self.ad_gibhealth = -50;
	self.set (&qfields::ad_gibhealth, -50.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 80;
	self.set (&qfields::ad_pain_flinch, 80.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 2;    // High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // 2x infighting dmg
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	self.set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_meleeoffset = '24 0 16';  // Jump attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 16.0f));
	// self.ad_attack_offset = '20 0 10';  // Average of both attacks
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was sliced by a Fury Knight\n";
	self.set (&qfields::ad_deathstring, qstr::was_sliced_by_a_fury_knight);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 250';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (500.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPFURYNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 556301, G->MIN_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPFURYFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 556307, G->VR_BUZZ_FLING_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DFuryCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DFuryCheckAttack);
	// self.ad_th_stand = ad_dfury_standL1;
	self.set (&qfields::ad_th_stand, G->ad_dfury_standL1);
	// self.ad_th_walk = ad_dfury_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dfury_walk1);
	// self.ad_th_run = ad_dfury_run1;
	self.set (&qfields::ad_th_run, G->ad_dfury_run1);
	// self.ad_th_melee = ad_dfury_melee;
	self.set (&qfields::ad_th_melee, G->ad_dfury_melee);
	// self.ad_th_missile = ad_dfury_magic;
	self.set (&qfields::ad_th_missile, G->ad_dfury_magic);
	// self.ad_th_pain = ad_dfury_pain;
	self.set (&qfields::ad_th_pain, G->ad_dfury_pain);
	// self.ad_th_die = ad_dfury_die;
	self.set (&qfields::ad_th_die, G->ad_dfury_die);
	// self.ad_th_jump = ad_dfury_lunge1;
	self.set (&qfields::ad_th_jump, G->ad_dfury_lunge1);
	// self.ad_th_jumpexit = ad_dfury_lunge9;
	self.set (&qfields::ad_th_jumpexit, G->ad_dfury_lunge9);
	// self.ad_th_charge = ad_dfury_watk1;
	self.set (&qfields::ad_th_charge, G->ad_dfury_watk1);
	// self.ad_th_slide = ad_dfury_slice1;
	self.set (&qfields::ad_th_slide, G->ad_dfury_slice1);
	// self.ad_meleeattack = rint(random()*5);
	self.set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 5.0f));
	// self.ad_weaponswitch = time + 5;
	self.set (&qfields::ad_weaponswitch, G->time + 5.0f);
	// self.ad_classtype = ad_CT_MONDFURY;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDFURY);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.ad_attachment = spawn();
	self.set (&qfields::ad_attachment, bi::spawn ());
	// self.ad_attachment.owner = self;
	self->ad_attachment.set (&qfields::owner, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
	self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	self->ad_attachment.set (&qfields::movetype, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	self->ad_attachment.set (&qfields::solid, 0.0f);
	// setorigin(self.ad_attachment, self.origin);
	bi::setorigin (self->ad_attachment, self->origin);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dfury[] = {
	// ad/ad_mon_dfury.qc:103
	{fnum::ad_dfury_standB1, 38, fnum::ad_dfury_standB2, [] (Ent) { qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_dfury_standB2, 39, fnum::ad_dfury_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_dfury_standB3, 40, fnum::ad_dfury_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_dfury_standB4, 41, fnum::ad_dfury_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_dfury_standB5, 42, fnum::ad_dfury_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_dfury_standB6, 43, fnum::ad_dfury_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_dfury_standB7, 44, fnum::ad_dfury_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_dfury_standB8, 45, fnum::ad_dfury_standB9, ad_dfury_standB8_act}, // $standB8
	{fnum::ad_dfury_standB9, 46, fnum::ad_dfury_standB10, ad_dfury_standB9_act}, // $standB9
	{fnum::ad_dfury_standB10, 47, fnum::ad_dfury_standB11, ad_dfury_standB10_act}, // $standB10
	{fnum::ad_dfury_standB11, 48, fnum::ad_dfury_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_dfury_standB12, 49, fnum::ad_dfury_standL1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12

	// ad/ad_mon_dfury.qc:117
	{fnum::ad_dfury_standC1, 50, fnum::ad_dfury_standC2, [] (Ent) { qc::ad_ai_stand (); }}, // $standC1
	{fnum::ad_dfury_standC2, 51, fnum::ad_dfury_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $standC2
	{fnum::ad_dfury_standC3, 52, fnum::ad_dfury_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $standC3
	{fnum::ad_dfury_standC4, 53, fnum::ad_dfury_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $standC4
	{fnum::ad_dfury_standC5, 54, fnum::ad_dfury_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $standC5
	{fnum::ad_dfury_standC6, 55, fnum::ad_dfury_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $standC6
	{fnum::ad_dfury_standC7, 56, fnum::ad_dfury_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $standC7
	{fnum::ad_dfury_standC8, 57, fnum::ad_dfury_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $standC8
	{fnum::ad_dfury_standC9, 58, fnum::ad_dfury_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $standC9
	{fnum::ad_dfury_standC10, 59, fnum::ad_dfury_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $standC10
	{fnum::ad_dfury_standC11, 60, fnum::ad_dfury_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $standC11
	{fnum::ad_dfury_standC12, 61, fnum::ad_dfury_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $standC12
	{fnum::ad_dfury_standC13, 62, fnum::ad_dfury_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $standC13
	{fnum::ad_dfury_standC14, 63, fnum::ad_dfury_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $standC14
	{fnum::ad_dfury_standC15, 64, fnum::ad_dfury_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $standC15
	{fnum::ad_dfury_standC16, 65, fnum::ad_dfury_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $standC16
	{fnum::ad_dfury_standC17, 66, fnum::ad_dfury_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $standC17
	{fnum::ad_dfury_standC18, 67, fnum::ad_dfury_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $standC18
	{fnum::ad_dfury_standC19, 68, fnum::ad_dfury_standC20, [] (Ent) { qc::ad_ai_stand (); }}, // $standC19
	{fnum::ad_dfury_standC20, 69, fnum::ad_dfury_standL1, [] (Ent) { qc::ad_ai_stand (); }}, // $standC20

	// ad/ad_mon_dfury.qc:139
	{fnum::ad_dfury_standRL1, 31, fnum::ad_dfury_standRL2, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL1
	{fnum::ad_dfury_standRL2, 32, fnum::ad_dfury_standRL3, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL2
	{fnum::ad_dfury_standRL3, 33, fnum::ad_dfury_standRL4, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL3
	{fnum::ad_dfury_standRL4, 34, fnum::ad_dfury_standRL5, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL4
	{fnum::ad_dfury_standRL5, 35, fnum::ad_dfury_standRL6, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL5
	{fnum::ad_dfury_standRL6, 36, fnum::ad_dfury_standRL7, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL6
	{fnum::ad_dfury_standRL7, 37, fnum::ad_dfury_standL1, [] (Ent) { qc::ad_ai_stand (); }}, // $standRL7

	// ad/ad_mon_dfury.qc:148
	{fnum::ad_dfury_standR1, 19, fnum::ad_dfury_standR2, ad_dfury_standR1_act}, // $standR1
	{fnum::ad_dfury_standR2, 20, fnum::ad_dfury_standR3, [] (Ent) { qc::ad_ai_stand (); }}, // $standR2
	{fnum::ad_dfury_standR3, 21, fnum::ad_dfury_standR4, [] (Ent) { qc::ad_ai_stand (); }}, // $standR3
	{fnum::ad_dfury_standR4, 22, fnum::ad_dfury_standR5, [] (Ent) { qc::ad_ai_stand (); }}, // $standR4
	{fnum::ad_dfury_standR5, 23, fnum::ad_dfury_standR6, [] (Ent) { qc::ad_ai_stand (); }}, // $standR5
	{fnum::ad_dfury_standR6, 24, fnum::ad_dfury_standR7, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $standR6
	{fnum::ad_dfury_standR7, 25, fnum::ad_dfury_standR8, [] (Ent) { qc::ad_ai_stand (); }}, // $standR7
	{fnum::ad_dfury_standR8, 26, fnum::ad_dfury_standR9, [] (Ent) { qc::ad_ai_stand (); }}, // $standR8
	{fnum::ad_dfury_standR9, 27, fnum::ad_dfury_standR10, [] (Ent) { qc::ad_ai_stand (); }}, // $standR9
	{fnum::ad_dfury_standR10, 28, fnum::ad_dfury_standR11, [] (Ent) { qc::ad_ai_stand (); }}, // $standR10
	{fnum::ad_dfury_standR11, 29, fnum::ad_dfury_standR12, [] (Ent) { qc::ad_ai_stand (); }}, // $standR11
	{fnum::ad_dfury_standR12, 30, fnum::ad_dfury_standR1, [] (Ent) { qc::ad_ai_stand (); }}, // $standR12

	// ad/ad_mon_dfury.qc:166
	{fnum::ad_dfury_standLR1, 12, fnum::ad_dfury_standLR2, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR1
	{fnum::ad_dfury_standLR2, 13, fnum::ad_dfury_standLR3, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR2
	{fnum::ad_dfury_standLR3, 14, fnum::ad_dfury_standLR4, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR3
	{fnum::ad_dfury_standLR4, 15, fnum::ad_dfury_standLR5, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR4
	{fnum::ad_dfury_standLR5, 16, fnum::ad_dfury_standLR6, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR5
	{fnum::ad_dfury_standLR6, 17, fnum::ad_dfury_standLR7, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR6
	{fnum::ad_dfury_standLR7, 18, fnum::ad_dfury_standR1, [] (Ent) { qc::ad_ai_stand (); }}, // $standLR7

	// ad/ad_mon_dfury.qc:175
	{fnum::ad_dfury_standL1, 0, fnum::ad_dfury_standL2, ad_dfury_standL1_act}, // $standL1
	{fnum::ad_dfury_standL2, 1, fnum::ad_dfury_standL3, [] (Ent) { qc::ad_ai_stand (); }}, // $standL2
	{fnum::ad_dfury_standL3, 2, fnum::ad_dfury_standL4, [] (Ent) { qc::ad_ai_stand (); }}, // $standL3
	{fnum::ad_dfury_standL4, 3, fnum::ad_dfury_standL5, [] (Ent) { qc::ad_ai_stand (); }}, // $standL4
	{fnum::ad_dfury_standL5, 4, fnum::ad_dfury_standL6, [] (Ent) { qc::ad_ai_stand (); }}, // $standL5
	{fnum::ad_dfury_standL6, 5, fnum::ad_dfury_standL7, [] (Ent) { qc::ad_ai_stand (); }}, // $standL6
	{fnum::ad_dfury_standL7, 6, fnum::ad_dfury_standL8, [] (Ent) { qc::ad_ai_stand (); }}, // $standL7
	{fnum::ad_dfury_standL8, 7, fnum::ad_dfury_standL9, [] (Ent) { qc::ad_ai_stand (); }}, // $standL8
	{fnum::ad_dfury_standL9, 8, fnum::ad_dfury_standL10, [] (Ent) { qc::ad_ai_stand (); }}, // $standL9
	{fnum::ad_dfury_standL10, 9, fnum::ad_dfury_standL11, [] (Ent) { qc::ad_ai_stand (); }}, // $standL10
	{fnum::ad_dfury_standL11, 10, fnum::ad_dfury_standL12, [] (Ent) { qc::ad_ai_stand (); }}, // $standL11
	{fnum::ad_dfury_standL12, 11, fnum::ad_dfury_standL1, [] (Ent) { qc::ad_ai_stand (); }}, // $standL12

	// ad/ad_mon_dfury.qc:206
	{fnum::ad_dfury_walk1, 70, fnum::ad_dfury_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); game::self ().set (&qfields::ad_idlebusy, 0.0f); qc::ad_ai_walk (2.0f); }}, // $walk1
	{fnum::ad_dfury_walk2, 71, fnum::ad_dfury_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dfury_walk3, 72, fnum::ad_dfury_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dfury_walk4, 73, fnum::ad_dfury_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dfury_walk5, 74, fnum::ad_dfury_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dfury_walk6, 75, fnum::ad_dfury_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dfury_walk7, 76, fnum::ad_dfury_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dfury_walk8, 77, fnum::ad_dfury_walk9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_dfury_walk9, 78, fnum::ad_dfury_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dfury_walk10, 79, fnum::ad_dfury_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dfury_walk11, 80, fnum::ad_dfury_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dfury_walk12, 81, fnum::ad_dfury_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dfury_walk13, 82, fnum::ad_dfury_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dfury_walk14, 83, fnum::ad_dfury_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dfury.qc:224
	{fnum::ad_dfury_run1, 84, fnum::ad_dfury_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); game::self ().set (&qfields::ad_idlebusy, 0.0f); qc::ad_ai_run (22.0f); }}, // $run1
	{fnum::ad_dfury_run2, 85, fnum::ad_dfury_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (27.0f); }}, // $run2
	{fnum::ad_dfury_run3, 86, fnum::ad_dfury_run4, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run3
	{fnum::ad_dfury_run4, 87, fnum::ad_dfury_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run4
	{fnum::ad_dfury_run5, 88, fnum::ad_dfury_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (27.0f); }}, // $run5
	{fnum::ad_dfury_run6, 89, fnum::ad_dfury_run1, [] (Ent) { qc::ad_ai_run (15.0f); }}, // $run6

	// ad/ad_mon_dfury.qc:234
	{fnum::ad_dfury_slice1, 112, fnum::ad_dfury_slice2, [] (Ent self) { QCPP_VM (); qc::ad_dfury_grunt_sound (self, G->TRUE_); qc::ad_ai_charge (self, 9.0f); }}, // $slice2
	{fnum::ad_dfury_slice2, 113, fnum::ad_dfury_slice3, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); qc::ad_dfury_sword_sound (self); }}, // $slice3
	{fnum::ad_dfury_slice3, 114, fnum::ad_dfury_slice4, [] (Ent self) { qc::ad_ai_charge (self, 17.0f); }}, // $slice4
	{fnum::ad_dfury_slice4, 115, fnum::ad_dfury_slice5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 4.0f); }}, // $slice5
	{fnum::ad_dfury_slice5, 116, fnum::ad_dfury_slice6, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); qc::ad_dfury_sword_sound (game::self ()); qc::ad_ai_melee (); }}, // $slice6
	{fnum::ad_dfury_slice6, 117, fnum::ad_dfury_slice7, [] (Ent self) { qc::ad_ai_charge (self, 19.0f); qc::ad_ai_melee (); }}, // $slice7
	{fnum::ad_dfury_slice7, 118, fnum::ad_dfury_slice8, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_ai_melee (); }}, // $slice8
	{fnum::ad_dfury_slice8, 119, fnum::ad_dfury_slice9, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); qc::ad_ai_melee (); }}, // $slice9
	{fnum::ad_dfury_slice9, 121, fnum::ad_dfury_slice10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_melee (); }}, // $slice11
	{fnum::ad_dfury_slice10, 123, fnum::ad_dfury_slice11, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $slice13
	{fnum::ad_dfury_slice11, 124, fnum::ad_dfury_run1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 7.0f); }}, // $slice14

	// ad/ad_mon_dfury.qc:248
	{fnum::ad_dfury_smash1, 181, fnum::ad_dfury_smash2, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash2
	{fnum::ad_dfury_smash2, 182, fnum::ad_dfury_smash3, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $smash3
	{fnum::ad_dfury_smash3, 183, fnum::ad_dfury_smash4, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 9.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $smash4
	{fnum::ad_dfury_smash4, 184, fnum::ad_dfury_smash5, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); }}, // $smash5
	{fnum::ad_dfury_smash5, 185, fnum::ad_dfury_smash6, [] (Ent self) { QCPP_VM (); qc::ad_dfury_grunt_sound (self, G->VR_ATT_DAGGER_); qc::ad_ai_charge (self, 10.0f); }}, // $smash6
	{fnum::ad_dfury_smash6, 186, fnum::ad_dfury_smash7, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); qc::ad_dfury_sword_sound (self); }}, // $smash7
	{fnum::ad_dfury_smash7, 187, fnum::ad_dfury_smash8, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 12.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $smash8
	{fnum::ad_dfury_smash8, 188, fnum::ad_dfury_smash9, ad_dfury_smash8_act}, // $smash9
	{fnum::ad_dfury_smash9, 189, fnum::ad_dfury_smash10, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); game::self ().set (&qfields::ad_meleecontact, 0.0f); }}, // $smash10
	{fnum::ad_dfury_smash10, 191, fnum::ad_dfury_smash11, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash12
	{fnum::ad_dfury_smash11, 192, fnum::ad_dfury_run1, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash13

	// ad/ad_mon_dfury.qc:263
	{fnum::ad_dfury_rswing1, 165, fnum::ad_dfury_rswing3, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $rswing2
	{fnum::ad_dfury_rswing3, 166, fnum::ad_dfury_rswing4, ad_dfury_rswing3_act}, // $rswing3
	{fnum::ad_dfury_rswing4, 167, fnum::ad_dfury_rswing5, ad_dfury_rswing4_act}, // $rswing4
	{fnum::ad_dfury_rswing5, 168, fnum::ad_dfury_rswing6, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); qc::ad_ai_melee (); }}, // $rswing5
	{fnum::ad_dfury_rswing6, 169, fnum::ad_dfury_rswing7, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); qc::ad_ai_melee (); qc::ad_dfury_sword_sound (game::self ()); }}, // $rswing6
	{fnum::ad_dfury_rswing7, 170, fnum::ad_dfury_rswing8, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 2.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $rswing7
	{fnum::ad_dfury_rswing8, 171, fnum::ad_dfury_run1, ad_dfury_rswing8_act}, // $rswing8

	// ad/ad_mon_dfury.qc:275
	{fnum::ad_dfury_lswing1, 173, fnum::ad_dfury_lswing3, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $lswing2
	{fnum::ad_dfury_lswing3, 174, fnum::ad_dfury_lswing4, ad_dfury_lswing3_act}, // $lswing3
	{fnum::ad_dfury_lswing4, 175, fnum::ad_dfury_lswing5, ad_dfury_lswing4_act}, // $lswing4
	{fnum::ad_dfury_lswing5, 176, fnum::ad_dfury_lswing6, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); qc::ad_ai_melee (); }}, // $lswing5
	{fnum::ad_dfury_lswing6, 177, fnum::ad_dfury_lswing7, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); qc::ad_ai_melee (); qc::ad_dfury_sword_sound (game::self ()); }}, // $lswing6
	{fnum::ad_dfury_lswing7, 178, fnum::ad_dfury_lswing8, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 2.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $lswing7
	{fnum::ad_dfury_lswing8, 179, fnum::ad_dfury_run1, ad_dfury_lswing8_act}, // $lswing8

	// ad/ad_mon_dfury.qc:320
	{fnum::ad_dfury_lunge1, 125, fnum::ad_dfury_lunge2, ad_dfury_lunge1_act}, // $lunge1
	{fnum::ad_dfury_lunge2, 126, fnum::ad_dfury_lunge3, [] (Ent self) { qc::ad_ai_face (self); }}, // $lunge2
	{fnum::ad_dfury_lunge3, 127, fnum::ad_dfury_lunge4, [] (Ent self) { qc::ad_ai_face (self); }}, // $lunge3
	{fnum::ad_dfury_lunge4, 128, fnum::ad_dfury_lunge5, ad_dfury_lunge4_act}, // $lunge4
	{fnum::ad_dfury_lunge5, 129, fnum::ad_dfury_lunge6}, // $lunge5
	{fnum::ad_dfury_lunge6, 130, fnum::ad_dfury_lunge7}, // $lunge6
	{fnum::ad_dfury_lunge7, 131, fnum::ad_dfury_lunge8}, // $lunge7
	{fnum::ad_dfury_lunge8, 132, fnum::ad_dfury_lunge8, ad_dfury_lunge8_act}, // $lunge8
	{fnum::ad_dfury_lunge9, 133, fnum::ad_dfury_lunge10, [] (Ent) { qc::ad_ai_melee (); }}, // $lunge9
	{fnum::ad_dfury_lunge10, 134, fnum::ad_dfury_lunge11, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); qc::ad_ai_melee (); }}, // $lunge10
	{fnum::ad_dfury_lunge11, 135, fnum::ad_dfury_lunge12, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); qc::ad_dfury_sword_sound (game::self ()); }}, // $lunge11
	{fnum::ad_dfury_lunge12, 136, fnum::ad_dfury_lunge13, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); qc::ad_ai_melee (); }}, // $lunge12
	{fnum::ad_dfury_lunge13, 137, fnum::ad_dfury_lunge14, ad_dfury_lunge13_act}, // $lunge13
	{fnum::ad_dfury_lunge14, 138, fnum::ad_dfury_lunge15, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $lunge14
	{fnum::ad_dfury_lunge15, 139, fnum::ad_dfury_run1, ad_dfury_lunge15_act}, // $lunge15

	// ad/ad_mon_dfury.qc:366
	{fnum::ad_dfury_watk1, 141, fnum::ad_dfury_watk3, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 18.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $w_attack2
	{fnum::ad_dfury_watk3, 142, fnum::ad_dfury_watk4, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); }}, // $w_attack3
	{fnum::ad_dfury_watk4, 143, fnum::ad_dfury_watk5, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); }}, // $w_attack4
	{fnum::ad_dfury_watk5, 144, fnum::ad_dfury_watk6, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 18.0f); qc::ad_dfury_grunt_sound (self, G->AID_LAVA_NAILS_); }}, // $w_attack5
	{fnum::ad_dfury_watk6, 145, fnum::ad_dfury_watk7, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); }}, // $w_attack6
	{fnum::ad_dfury_watk7, 146, fnum::ad_dfury_watk8, [] (Ent self) { QCPP_VM (); qc::ad_ai_charge (self, 19.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $w_attack7
	{fnum::ad_dfury_watk8, 147, fnum::ad_dfury_watk9, [] (Ent self) { qc::ad_ai_charge (self, 22.0f); qc::ad_dfury_sword_sound (game::self ()); qc::ad_ai_melee (); }}, // $w_attack8
	{fnum::ad_dfury_watk9, 148, fnum::ad_dfury_watk10, [] (Ent self) { qc::ad_ai_charge (self, 23.0f); qc::ad_ai_melee (); }}, // $w_attack9
	{fnum::ad_dfury_watk10, 149, fnum::ad_dfury_watk11, [] (Ent self) { qc::ad_ai_charge (self, 21.0f); qc::ad_ai_melee (); }}, // $w_attack10
	{fnum::ad_dfury_watk11, 150, fnum::ad_dfury_watk12, [] (Ent self) { qc::ad_ai_charge (self, 19.0f); }}, // $w_attack11
	{fnum::ad_dfury_watk12, 151, fnum::ad_dfury_watk13, [] (Ent self) { qc::ad_ai_charge (self, 19.0f); }}, // $w_attack12
	{fnum::ad_dfury_watk13, 152, fnum::ad_dfury_watk14, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); }}, // $w_attack13
	{fnum::ad_dfury_watk14, 153, fnum::ad_dfury_watk15, ad_dfury_watk14_act}, // $w_attack14
	{fnum::ad_dfury_watk15, 154, fnum::ad_dfury_watk16, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); }}, // $w_attack15
	{fnum::ad_dfury_watk16, 155, fnum::ad_dfury_watk17, [] (Ent self) { qc::ad_ai_charge (self, 19.0f); qc::ad_dfury_sword_sound (game::self ()); qc::ad_ai_melee (); }}, // $w_attack16
	{fnum::ad_dfury_watk17, 156, fnum::ad_dfury_watk18, ad_dfury_watk17_act}, // $w_attack17
	{fnum::ad_dfury_watk18, 157, fnum::ad_dfury_watk19, [] (Ent self) { qc::ad_ai_charge (self, 21.0f); qc::ad_ai_melee (); }}, // $w_attack18
	{fnum::ad_dfury_watk19, 158, fnum::ad_dfury_watk20, [] (Ent self) { qc::ad_ai_charge (self, 22.0f); }}, // $w_attack19
	{fnum::ad_dfury_watk20, 159, fnum::ad_dfury_watk21, [] (Ent self) { qc::ad_ai_charge (self, 24.0f); }}, // $w_attack20
	{fnum::ad_dfury_watk21, 160, fnum::ad_dfury_watk22, [] (Ent self) { qc::ad_ai_charge (self, 25.0f); }}, // $w_attack21
	{fnum::ad_dfury_watk22, 161, fnum::ad_dfury_run1, ad_dfury_watk22_act}, // $w_attack22

	// ad/ad_mon_dfury.qc:539
	{fnum::ad_dfury_magica1, 196, fnum::ad_dfury_magica2, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); self.set (&qfields::ad_pain_finished, G->time + 2.0f); }}, // $magica2
	{fnum::ad_dfury_magica2, 197, fnum::ad_dfury_magica3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica3
	{fnum::ad_dfury_magica3, 198, fnum::ad_dfury_magica4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica4
	{fnum::ad_dfury_magica4, 199, fnum::ad_dfury_magica5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica5
	{fnum::ad_dfury_magica5, 200, fnum::ad_dfury_magica6, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_dfury_attachment_setup (self, 0.0f); }}, // $magica6
	{fnum::ad_dfury_magica6, 201, fnum::ad_dfury_magica7, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_dfury_attachment_update (self); }}, // $magica7
	{fnum::ad_dfury_magica7, 202, fnum::ad_dfury_magica8, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_dfury_attachment_update (self); }}, // $magica8
	{fnum::ad_dfury_magica8, 203, fnum::ad_dfury_magica9, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_dfury_attachment_update (self); }}, // $magica9
	{fnum::ad_dfury_magica9, 204, fnum::ad_dfury_magica10, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_dfury_attachment_update (self); }}, // $magica10
	{fnum::ad_dfury_magica10, 205, fnum::ad_dfury_magica11, [] (Ent self) { qc::ad_dfury_attachment_update (self); qc::ad_dfury_magica_shot (self, -3.0f); }}, // $magica11
	{fnum::ad_dfury_magica11, 206, fnum::ad_dfury_magica12, [] (Ent self) { qc::ad_dfury_attachment_update (self); qc::ad_dfury_magica_shot (self, -1.0f); }}, // $magica12
	{fnum::ad_dfury_magica12, 207, fnum::ad_dfury_magica13, [] (Ent self) { qc::ad_dfury_attachment_update (self); qc::ad_dfury_magica_shot (self, 0.0f); }}, // $magica13
	{fnum::ad_dfury_magica13, 208, fnum::ad_dfury_magica14, [] (Ent self) { qc::ad_dfury_attachment_update (self); qc::ad_dfury_magica_shot (self, 1.0f); }}, // $magica14
	{fnum::ad_dfury_magica14, 209, fnum::ad_dfury_magica15, [] (Ent self) { qc::ad_dfury_attachment_update (self); qc::ad_dfury_magica_shot (self, 2.0f); }}, // $magica15
	{fnum::ad_dfury_magica15, 210, fnum::ad_dfury_run1}, // $magica16

	// ad/ad_mon_dfury.qc:558
	{fnum::ad_dfury_magicb1, 211, fnum::ad_dfury_magicb2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_pain_finished, G->time + 2.0f); }}, // $magicb1
	{fnum::ad_dfury_magicb2, 212, fnum::ad_dfury_magicb3, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_setup (self, 1.0f); }}, // $magicb2
	{fnum::ad_dfury_magicb3, 213, fnum::ad_dfury_magicb4, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); }}, // $magicb3
	{fnum::ad_dfury_magicb4, 214, fnum::ad_dfury_magicb5, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); }}, // $magicb4
	{fnum::ad_dfury_magicb5, 215, fnum::ad_dfury_magicb6, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); }}, // $magicb5
	{fnum::ad_dfury_magicb6, 216, fnum::ad_dfury_magicb7, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); }}, // $magicb6
	{fnum::ad_dfury_magicb7, 217, fnum::ad_dfury_magicb8, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); }}, // $magicb7
	{fnum::ad_dfury_magicb8, 218, fnum::ad_dfury_magicb9, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); }}, // $magicb8
	{fnum::ad_dfury_magicb9, 219, fnum::ad_dfury_magicb10, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dfury_attachment_update (self); qc::ad_dfury_magicb_shot (self); }}, // $magicb9
	{fnum::ad_dfury_magicb10, 220, fnum::ad_dfury_magicb11, [] (Ent self) { qc::ad_dfury_attachment_update (self); }}, // $magicb10
	{fnum::ad_dfury_magicb11, 221, fnum::ad_dfury_magicb12}, // $magicb11
	{fnum::ad_dfury_magicb12, 222, fnum::ad_dfury_magicb13}, // $magicb12
	{fnum::ad_dfury_magicb13, 207, fnum::ad_dfury_run1}, // $magica13

	// ad/ad_mon_dfury.qc:588
	{fnum::ad_dfury_painA1, 90, fnum::ad_dfury_painA2}, // $painA1
	{fnum::ad_dfury_painA2, 91, fnum::ad_dfury_painA3}, // $painA2
	{fnum::ad_dfury_painA3, 92, fnum::ad_dfury_painA4}, // $painA3
	{fnum::ad_dfury_painA4, 93, fnum::ad_dfury_painA5}, // $painA4
	{fnum::ad_dfury_painA5, 94, fnum::ad_dfury_run1}, // $painA5

	// ad/ad_mon_dfury.qc:595
	{fnum::ad_dfury_painD1, 95, fnum::ad_dfury_painD2}, // $painD1
	{fnum::ad_dfury_painD2, 96, fnum::ad_dfury_painD3}, // $painD2
	{fnum::ad_dfury_painD3, 97, fnum::ad_dfury_painD4}, // $painD3
	{fnum::ad_dfury_painD4, 98, fnum::ad_dfury_painD5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD4
	{fnum::ad_dfury_painD5, 99, fnum::ad_dfury_painD6}, // $painD5
	{fnum::ad_dfury_painD6, 100, fnum::ad_dfury_painD7}, // $painD6
	{fnum::ad_dfury_painD7, 101, fnum::ad_dfury_painD8}, // $painD7
	{fnum::ad_dfury_painD8, 102, fnum::ad_dfury_painD9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD8
	{fnum::ad_dfury_painD9, 103, fnum::ad_dfury_painD10}, // $painD9
	{fnum::ad_dfury_painD10, 104, fnum::ad_dfury_painD11}, // $painD10
	{fnum::ad_dfury_painD11, 105, fnum::ad_dfury_run1}, // $painD11

	// ad/ad_mon_dfury.qc:634
	{fnum::ad_dfury_die1, 225, fnum::ad_dfury_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death2
	{fnum::ad_dfury_die2, 226, fnum::ad_dfury_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death3
	{fnum::ad_dfury_die3, 227, fnum::ad_dfury_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); qc::ad_ai_forward (game::self (), 7.0f); }}, // $death4
	{fnum::ad_dfury_die4, 228, fnum::ad_dfury_die5}, // $death5
	{fnum::ad_dfury_die5, 229, fnum::ad_dfury_die6}, // $death6
	{fnum::ad_dfury_die6, 230, fnum::ad_dfury_die7, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_); }}, // $death7
	{fnum::ad_dfury_die7, 231, fnum::ad_dfury_die8}, // $death8
	{fnum::ad_dfury_die8, 232, fnum::ad_dfury_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death9
	{fnum::ad_dfury_die9, 233, fnum::ad_dfury_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death10
	{fnum::ad_dfury_die10, 234, fnum::ad_dfury_die11}, // $death11
	{fnum::ad_dfury_die11, 235, fnum::ad_dfury_die12}, // $death12
	{fnum::ad_dfury_die12, 236, fnum::ad_dfury_die13}, // $death13
	{fnum::ad_dfury_die13, 237, fnum::ad_dfury_die14}, // $death14
	{fnum::ad_dfury_die14, 238, fnum::ad_dfury_die15, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_); }}, // $death15
	{fnum::ad_dfury_die15, 239, fnum::ad_dfury_die16, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death16
	{fnum::ad_dfury_die16, 240, fnum::ad_dfury_die16, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death17

	// ad/ad_mon_dfury.qc:655
	{fnum::ad_dfury_dieb1, 241, fnum::ad_dfury_dieb2}, // $deathb1
	{fnum::ad_dfury_dieb2, 242, fnum::ad_dfury_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dfury_dieb3, 243, fnum::ad_dfury_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dfury_dieb4, 244, fnum::ad_dfury_dieb5}, // $deathb4
	{fnum::ad_dfury_dieb5, 245, fnum::ad_dfury_dieb6}, // $deathb5
	{fnum::ad_dfury_dieb6, 246, fnum::ad_dfury_dieb7, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_); }}, // $deathb6
	{fnum::ad_dfury_dieb7, 247, fnum::ad_dfury_dieb8}, // $deathb7
	{fnum::ad_dfury_dieb8, 248, fnum::ad_dfury_dieb9}, // $deathb8
	{fnum::ad_dfury_dieb9, 249, fnum::ad_dfury_dieb10}, // $deathb9
	{fnum::ad_dfury_dieb10, 250, fnum::ad_dfury_dieb11}, // $deathb10
	{fnum::ad_dfury_dieb11, 251, fnum::ad_dfury_dieb12}, // $deathb11
	{fnum::ad_dfury_dieb12, 252, fnum::ad_dfury_dieb13}, // $deathb12
	{fnum::ad_dfury_dieb13, 253, fnum::ad_dfury_dieb14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb13
	{fnum::ad_dfury_dieb14, 254, fnum::ad_dfury_dieb14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb14
};
// clang-format on
extern const game::FrameTable ad_mon_dfury_frames {frames_ad_mon_dfury, (int)Q_COUNTOF (frames_ad_mon_dfury)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dfury_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_JumpTouch ();
	QCPP_DONEG ();
}
void ad_dfury_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dfury_magica_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_magica_shot (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dfury_magicb_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_magicb_shot (game::self ());
	QCPP_DONEG ();
}
void ad_dfury_attachment_finish ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_attachment_finish (game::self ());
	QCPP_DONEG ();
}
void ad_dfury_attachment_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_attachment_setup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dfury_attachment_update ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_attachment_update (game::self ());
	QCPP_DONEG ();
}
void ad_dfury_magic ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_magic (game::self ());
	QCPP_DONEG ();
}
void ad_dfury_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dfury_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_die ();
	QCPP_DONEG ();
}
void ad_dfury_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_dfury_grunt_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dfury_grunt_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_monster_dfury ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dfury ();
	QCPP_DONEG ();
}
} // namespace qct
