// ad_mon_dprince.cpp -- the game code of QuakeC's ad/ad_mon_dprince.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dprince.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dprince.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dprince_standA1 = 14593;
constexpr int ad_dprince_standA2 = 14594;
constexpr int ad_dprince_standA3 = 14595;
constexpr int ad_dprince_standA4 = 14596;
constexpr int ad_dprince_standA5 = 14597;
constexpr int ad_dprince_standA6 = 14598;
constexpr int ad_dprince_standA7 = 14599;
constexpr int ad_dprince_standA8 = 14600;
constexpr int ad_dprince_standA9 = 14601;
constexpr int ad_dprince_standA10 = 14602;
constexpr int ad_dprince_standA11 = 14603;
constexpr int ad_dprince_standA12 = 14604;
constexpr int ad_dprince_standB1 = 14605;
constexpr int ad_dprince_standB2 = 14606;
constexpr int ad_dprince_standB3 = 14607;
constexpr int ad_dprince_standB4 = 14608;
constexpr int ad_dprince_standB5 = 14609;
constexpr int ad_dprince_standB6 = 14610;
constexpr int ad_dprince_standB7 = 14611;
constexpr int ad_dprince_standB8 = 14612;
constexpr int ad_dprince_standB9 = 14613;
constexpr int ad_dprince_standB10 = 14614;
constexpr int ad_dprince_standB11 = 14615;
constexpr int ad_dprince_standB12 = 14616;
constexpr int ad_dprince_standB13 = 14617;
constexpr int ad_dprince_standB14 = 14618;
constexpr int ad_dprince_standB15 = 14619;
constexpr int ad_dprince_standB16 = 14620;
constexpr int ad_dprince_standB17 = 14621;
constexpr int ad_dprince_standB18 = 14622;
constexpr int ad_dprince_standB19 = 14623;
constexpr int ad_dprince_standB20 = 14624;
constexpr int ad_dprince_standB21 = 14625;
constexpr int ad_dprince_standB22 = 14626;
constexpr int ad_dprince_standB23 = 14627;
constexpr int ad_dprince_standB24 = 14628;
constexpr int ad_dprince_standC1 = 14629;
constexpr int ad_dprince_standC2 = 14630;
constexpr int ad_dprince_standC3 = 14631;
constexpr int ad_dprince_standC4 = 14632;
constexpr int ad_dprince_standC5 = 14633;
constexpr int ad_dprince_standC6 = 14634;
constexpr int ad_dprince_standC7 = 14635;
constexpr int ad_dprince_standC8 = 14636;
constexpr int ad_dprince_standC9 = 14637;
constexpr int ad_dprince_standC10 = 14638;
constexpr int ad_dprince_standC11 = 14639;
constexpr int ad_dprince_standC12 = 14640;
constexpr int ad_dprince_standC13 = 14641;
constexpr int ad_dprince_standC14 = 14642;
constexpr int ad_dprince_standC15 = 14643;
constexpr int ad_dprince_standC16 = 14644;
constexpr int ad_dprince_standC17 = 14645;
constexpr int ad_dprince_standC18 = 14646;
constexpr int ad_dprince_standC19 = 14647;
constexpr int ad_dprince_standC20 = 14648;
constexpr int ad_dprince_standC21 = 14649;
constexpr int ad_dprince_standC22 = 14650;
constexpr int ad_dprince_standC23 = 14651;
constexpr int ad_dprince_standC24 = 14652;
constexpr int ad_dprince_standD1 = 14653;
constexpr int ad_dprince_standD2 = 14654;
constexpr int ad_dprince_standD3 = 14655;
constexpr int ad_dprince_standD4 = 14656;
constexpr int ad_dprince_standD5 = 14657;
constexpr int ad_dprince_standD6 = 14658;
constexpr int ad_dprince_standD7 = 14659;
constexpr int ad_dprince_standD8 = 14660;
constexpr int ad_dprince_standD9 = 14661;
constexpr int ad_dprince_standD10 = 14662;
constexpr int ad_dprince_standD11 = 14663;
constexpr int ad_dprince_standD12 = 14664;
constexpr int ad_dprince_standD13 = 14665;
constexpr int ad_dprince_standD14 = 14666;
constexpr int ad_dprince_standD15 = 14667;
constexpr int ad_dprince_standD16 = 14668;
constexpr int ad_dprince_standD17 = 14669;
constexpr int ad_dprince_standD18 = 14670;
constexpr int ad_dprince_standD19 = 14671;
constexpr int ad_dprince_standD20 = 14672;
constexpr int ad_dprince_stand1 = 14673;
constexpr int ad_dprince_stand2 = 14674;
constexpr int ad_dprince_stand3 = 14675;
constexpr int ad_dprince_stand4 = 14676;
constexpr int ad_dprince_stand5 = 14677;
constexpr int ad_dprince_stand6 = 14678;
constexpr int ad_dprince_stand7 = 14679;
constexpr int ad_dprince_stand8 = 14680;
constexpr int ad_dprince_stand9 = 14681;
constexpr int ad_dprince_stand10 = 14682;
constexpr int ad_dprince_stand11 = 14683;
constexpr int ad_dprince_stand12 = 14684;
constexpr int ad_dprince_walk1 = 14685;
constexpr int ad_dprince_walk2 = 14686;
constexpr int ad_dprince_walk3 = 14687;
constexpr int ad_dprince_walk4 = 14688;
constexpr int ad_dprince_walk5 = 14689;
constexpr int ad_dprince_walk6 = 14690;
constexpr int ad_dprince_walk7 = 14691;
constexpr int ad_dprince_walk8 = 14692;
constexpr int ad_dprince_walk9 = 14693;
constexpr int ad_dprince_walk10 = 14694;
constexpr int ad_dprince_walk11 = 14695;
constexpr int ad_dprince_walk12 = 14696;
constexpr int ad_dprince_walk13 = 14697;
constexpr int ad_dprince_walk14 = 14698;
constexpr int ad_dprince_run1 = 14699;
constexpr int ad_dprince_run2 = 14700;
constexpr int ad_dprince_run3 = 14701;
constexpr int ad_dprince_run4 = 14702;
constexpr int ad_dprince_run5 = 14703;
constexpr int ad_dprince_run6 = 14704;
constexpr int ad_dprince_char_a1 = 14705;
constexpr int ad_dprince_char_a2 = 14706;
constexpr int ad_dprince_char_a3 = 14707;
constexpr int ad_dprince_char_a4 = 14708;
constexpr int ad_dprince_char_a5 = 14709;
constexpr int ad_dprince_char_a6 = 14710;
constexpr int ad_dprince_char_a7 = 14711;
constexpr int ad_dprince_char_a8 = 14712;
constexpr int ad_dprince_char_a9 = 14713;
constexpr int ad_dprince_char_a10 = 14714;
constexpr int ad_dprince_char_a11 = 14715;
constexpr int ad_dprince_char_a12 = 14716;
constexpr int ad_dprince_char_b1 = 14717;
constexpr int ad_dprince_char_b2 = 14718;
constexpr int ad_dprince_char_b3 = 14719;
constexpr int ad_dprince_char_b4 = 14720;
constexpr int ad_dprince_char_b5 = 14721;
constexpr int ad_dprince_char_b6 = 14722;
constexpr int ad_dprince_slice1 = 14723;
constexpr int ad_dprince_slice2 = 14724;
constexpr int ad_dprince_slice3 = 14725;
constexpr int ad_dprince_slice4 = 14726;
constexpr int ad_dprince_slice5 = 14727;
constexpr int ad_dprince_slice6 = 14728;
constexpr int ad_dprince_slice7 = 14729;
constexpr int ad_dprince_slice8 = 14730;
constexpr int ad_dprince_slice9 = 14731;
constexpr int ad_dprince_slice10 = 14732;
constexpr int ad_dprince_slice11 = 14733;
constexpr int ad_dprince_smash1 = 14734;
constexpr int ad_dprince_smash2 = 14735;
constexpr int ad_dprince_smash3 = 14736;
constexpr int ad_dprince_smash4 = 14737;
constexpr int ad_dprince_smash5 = 14738;
constexpr int ad_dprince_smash6 = 14739;
constexpr int ad_dprince_smash7 = 14740;
constexpr int ad_dprince_smash8 = 14741;
constexpr int ad_dprince_smash9 = 14742;
constexpr int ad_dprince_smash10 = 14743;
constexpr int ad_dprince_smash11 = 14744;
constexpr int ad_dprince_watk1 = 14745;
constexpr int ad_dprince_watk2 = 14746;
constexpr int ad_dprince_watk3 = 14747;
constexpr int ad_dprince_watk4 = 14748;
constexpr int ad_dprince_watk5 = 14749;
constexpr int ad_dprince_watk6 = 14750;
constexpr int ad_dprince_watk7 = 14751;
constexpr int ad_dprince_watk8 = 14752;
constexpr int ad_dprince_watk9 = 14753;
constexpr int ad_dprince_watk10 = 14754;
constexpr int ad_dprince_watk11 = 14755;
constexpr int ad_dprince_watk12 = 14756;
constexpr int ad_dprince_watk13 = 14757;
constexpr int ad_dprince_watk14 = 14758;
constexpr int ad_dprince_watk15 = 14759;
constexpr int ad_dprince_watk16 = 14760;
constexpr int ad_dprince_watk17 = 14761;
constexpr int ad_dprince_watk18 = 14762;
constexpr int ad_dprince_watk19 = 14763;
constexpr int ad_dprince_watk20 = 14764;
constexpr int ad_dprince_watk21 = 14765;
constexpr int ad_dprince_watk22 = 14766;
constexpr int ad_dprince_melee = 14767;
constexpr int ad_dprince_rocket = 14768;
constexpr int ad_dprince_hazard = 14769;
constexpr int ad_dprince_magicframe = 14770;
constexpr int ad_dprince_range = 14771;
constexpr int ad_dprince_painA1 = 14772;
constexpr int ad_dprince_painA2 = 14773;
constexpr int ad_dprince_painA3 = 14774;
constexpr int ad_dprince_painA4 = 14775;
constexpr int ad_dprince_painA5 = 14776;
constexpr int ad_dprince_painD1 = 14777;
constexpr int ad_dprince_painD2 = 14778;
constexpr int ad_dprince_painD3 = 14779;
constexpr int ad_dprince_painD4 = 14780;
constexpr int ad_dprince_painD5 = 14781;
constexpr int ad_dprince_painD6 = 14782;
constexpr int ad_dprince_painD7 = 14783;
constexpr int ad_dprince_painD8 = 14784;
constexpr int ad_dprince_painD9 = 14785;
constexpr int ad_dprince_painD10 = 14786;
constexpr int ad_dprince_painD11 = 14787;
constexpr int ad_dprince_pain = 14788;
constexpr int ad_dprince_die1 = 14789;
constexpr int ad_dprince_die2 = 14790;
constexpr int ad_dprince_die3 = 14791;
constexpr int ad_dprince_die4 = 14792;
constexpr int ad_dprince_die5 = 14793;
constexpr int ad_dprince_die6 = 14794;
constexpr int ad_dprince_die7 = 14795;
constexpr int ad_dprince_die8 = 14796;
constexpr int ad_dprince_die9 = 14797;
constexpr int ad_dprince_die10 = 14798;
constexpr int ad_dprince_die11 = 14799;
constexpr int ad_dprince_die12 = 14800;
constexpr int ad_dprince_dieb1 = 14801;
constexpr int ad_dprince_dieb2 = 14802;
constexpr int ad_dprince_dieb3 = 14803;
constexpr int ad_dprince_dieb4 = 14804;
constexpr int ad_dprince_dieb5 = 14805;
constexpr int ad_dprince_dieb6 = 14806;
constexpr int ad_dprince_dieb7 = 14807;
constexpr int ad_dprince_dieb8 = 14808;
constexpr int ad_dprince_dieb9 = 14809;
constexpr int ad_dprince_dieb10 = 14810;
constexpr int ad_dprince_dieb11 = 14811;
constexpr int ad_dprince_dieb12 = 14812;
constexpr int ad_dprince_dieb13 = 14813;
constexpr int ad_dprince_dieb14 = 14814;
constexpr int ad_dprince_dieb15 = 14815;
constexpr int ad_dprince_dieb16 = 14816;
constexpr int ad_dprince_dieb17 = 14817;
constexpr int ad_dprince_dieb18 = 14818;
constexpr int ad_dprince_dieb19 = 14819;
constexpr int ad_dprince_dieb20 = 14820;
constexpr int ad_dprince_die = 14821;
constexpr int ad_dprince_sword_sound = 14822;
constexpr int ad_monster_dprince = 14823;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dprince_miss_wav {67629}; // "dknight/dprince_miss.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dprince_mdl {68985}; // "progs/h_dprince.mdl"
constexpr game::StrImm progs_mon_dprince_mdl {68984}; // "progs/mon_dprince.mdl"
constexpr game::StrImm progs_w_dprincesword_mdl {68986}; // "progs/w_dprincesword.mdl"
constexpr game::StrImm was_annihilated_by_a_dark_prince {68990}; // " was annihilated by a Dark Prince\n"
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_dprince.qc:186
static void ad_dprince_stand12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dprince_stand12 =[ $stand12, ad_dprince_stand1 ] {
	// self.ad_idlebusy = ad_FALSE;
	self.set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		self.set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		self.set (&qfields::lefty, self->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP ();
			if (!(self->lefty == self->lip))
				break;
			self.set (&qfields::lefty, qbi::rint (qbi::random () * 4.0f));
		}
		// self.lip = self.lefty;
		self.set (&qfields::lip, self->lefty);
		// if (self.lip < 1) self.think = ad_dprince_standD1;   // Scratch chin
		if (self->lip < 1.0f)
		{
			self.set (&qfields::think, G->ad_dprince_standD1);
			// };
			return;
		}
		// else if (self.lip < 2) self.think = ad_dprince_standC1; // Look at weapon
		if (self->lip < 2.0f)
		{
			self.set (&qfields::think, G->ad_dprince_standC1);
			// };
			return;
		}
		// else if (self.lip < 3) self.think = ad_dprince_standA1; // Shoulder hunch
		if (self->lip < 3.0f)
		{
			self.set (&qfields::think, G->ad_dprince_standA1);
			// };
			return;
		}
		// else self.think = ad_dprince_standB1;      // Look around
		self.set (&qfields::think, G->ad_dprince_standB1);
	}
	// };
}

// ad/ad_mon_dprince.qc:202
static void ad_dprince_walk1_act (Ent)
{
	// void() ad_dprince_walk1 =[ $walk1,  ad_dprince_walk2 ] {
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dprince.qc:221
static void ad_dprince_run1_act (Ent)
{
	// void() ad_dprince_run1 =[ $run1, ad_dprince_run2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_dprince.qc:236
static void ad_dprince_char_a2_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_char_a2 =[ $char_a2, ad_dprince_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);ad_ai_melee(); };
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 25.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:242
static void ad_dprince_char_a8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_char_a8 =[ $char_a8, ad_dprince_char_a9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 13.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:251
static void ad_dprince_char_b1_act (Ent)
{
	// void() ad_dprince_char_b1 =[ $char_b1, ad_dprince_char_b2 ] {
	// ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee(); ad_dprince_sword_sound();};
	qc::ad_CheckContinueCharge ();
	qc::ad_ai_charge (game::self (), 23.0f);
	qc::ad_ai_melee ();
	qc::ad_dprince_sword_sound (game::self ());
}

// ad/ad_mon_dprince.qc:253
static void ad_dprince_char_b2_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_char_b2 =[ $char_b2, ad_dprince_char_b3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(17); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 17.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:256
static void ad_dprince_char_b5_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_char_b5 =[ $char_b5, ad_dprince_char_b6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:268
static void ad_dprince_slice5_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_slice5 =[ $slice7, ad_dprince_slice6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(7); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:271
static void ad_dprince_slice8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_slice8 =[ $slice10, ad_dprince_slice9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:286
static void ad_dprince_smash6_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_smash6 =[ $smash7, ad_dprince_smash7 ] {ad_ai_charge(7); self.ad_meleecontact = ad_TRUE; ad_ai_meleesmash(40);};
	qc::ad_ai_charge (game::self (), 7.0f);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (40.0f);
}

// ad/ad_mon_dprince.qc:287
static void ad_dprince_smash7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_smash7 =[ $smash8, ad_dprince_smash8 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(12);ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:288
static void ad_dprince_smash8_act (Ent)
{
	// void() ad_dprince_smash8 =[ $smash9, ad_dprince_smash9 ] {ad_ai_charge(2);self.ad_meleecontact = ad_FALSE;ad_ai_melee();};
	qc::ad_ai_charge (game::self (), 2.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:313
static void ad_dprince_watk17_act (Ent)
{
	QCPP_VM ();
	// void() ad_dprince_watk17 =[ $w_attack17,ad_dprince_watk18 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dprince.qc:328
void ad_dprince_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_melee);
	// if (self.enemy.flags & ad_FL_MONSTER) ad_dprince_smash1();
	if ((float)((int)E (self->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::playFrame (G->ad_dprince_smash1, self);
		// };
		return;
	}
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dprince_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (G->ad_dprince_slice1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_dprince_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		game::playFrame (G->ad_dprince_smash1, self);
		// };
		return;
	}
	// ad_dprince_watk1 ();
	game::playFrame (G->ad_dprince_watk1, self);
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_dprince.qc:349
void ad_dprince_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_rocket);
	glm::vec3 ad_org, ad_dir, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "hknight/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_DPRINCEBOLT + (ad_skill * ad_SPEED_DPRINCESKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
	// ad_avel = ad_avel = ad_vecrand(100,200,ad_FALSE);
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand));
	ad_avel = QV (OFS_RETURN);
	ad_avel = QV (OFS_RETURN);
	// ad_Launch_Missile(ad_org, ad_dir, ad_avel, ad_CT_PROJ_DPRINCE1, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DPRINCE1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dprince.qc:374
void ad_dprince_hazard (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_hazard);
	float ad_targetang, ad_haz_loop;
	int t3;
	glm::vec3 ad_org, ad_torg, ad_dir, ad_ang, ad_avel, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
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
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// if (ad_skill <= ad_SKILL_NORMAL) ad_haz_loop = 1;
	if (G->ad_skill <= G->TRUE_)
	{
		ad_haz_loop = 1.0f;
		// else ad_haz_loop = 2;
	}
	else
	{
		ad_haz_loop = 2.0f;
		// while(ad_haz_loop > 0) {
	}
	for (;;)
	{
		frame.loop ();
		if (!(ad_haz_loop > 0.0f))
			break;
		// ad_haz_loop = ad_haz_loop - 1;
		ad_haz_loop = ad_haz_loop - 1.0f;
		// ad_torg = self.enemy.origin;
		ad_torg = E (self->enemy)->origin;
		// if (ad_haz_loop > 0) {
		if (ad_haz_loop > 0.0f)
		{
			// ad_torg_x = ad_torg_x + (ad_crandom() * 128);
			t3 = QI (qc::ad_crandom () * 128.0f);
			ad_torg.x = ad_torg.x + QF (t3);
			// ad_torg_y = ad_torg_y + (ad_crandom() * 128);
			t3 = QI (qc::ad_crandom () * 128.0f);
			ad_torg.y = ad_torg.y + QF (t3);
		}
		// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_DPRINCE);
		ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_ang = vectoangles(ad_torg - ad_org);
		ad_ang = bi::vectoangles (ad_torg - ad_org);
		// ad_ang_x = -ad_targetang;
		ad_ang.x = 0.0f - ad_targetang;
		// makevectors (ad_ang);
		bi::makevectors (ad_ang);
		// ad_dir = ( (v_forward * (0.75 + random()*0.25)) + (v_right * (ad_offset*0.1)) ) * ad_SPEED_DPRINCE;
		t3 = QI (qbi::random () * 0.25f);
		v0 = G->v_forward * (0.75f + QF (t3));
		ad_dir = (v0 + (G->v_right * (ad_offset * 0.100000001f))) * G->VR_TRAILER_CLEAN_RADIUS_;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
		// ad_Launch_Hazard(ad_org, ad_dir, ad_avel, ad_CT_PROJ_DPRINCE2);
		qc::ad_Launch_Hazard (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_DPRINCE2);
	}
	// }
	// };
}

// ad/ad_mon_dprince.qc:415
void ad_dprince_magicframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_magicframe);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 561637);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_dprince_magicframe;
	game::self ().set (&qfields::think, G->ad_dprince_magicframe);
	// if (self.ad_weaponstate == 2) {
	if (E (G->self)->ad_weaponstate == 2.0f)
	{
		// if (self.ad_walkframe == 0) self.ad_attack_track = self.enemy.origin;
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			v0 = E (E (G->self)->enemy)->origin;
			game::self ().set (&qfields::ad_attack_track, v0);
			// else ad_ai_trackenemy();
		}
		else
		{
			qc::ad_ai_trackenemy (game::self ());
			// if (self.ad_walkframe == 4 && ad_skill >= ad_SKILL_NORMAL) ad_dprince_rocket();
		}
		if ((E (G->self)->ad_walkframe == 4.0f) && (G->ad_skill >= G->TRUE_))
		{
			qc::ad_dprince_rocket (game::self ());
			// else if (self.ad_walkframe == 6) ad_dprince_rocket();
		}
		else if (E (G->self)->ad_walkframe == 6.0f)
		{
			qc::ad_dprince_rocket (game::self ());
			// else if (self.ad_walkframe == 8 && ad_skill >= ad_SKILL_HARD) ad_dprince_rocket();
		}
		else if ((E (G->self)->ad_walkframe == 8.0f) && (G->ad_skill >= G->VR_ATT_DAGGER_))
		{
			qc::ad_dprince_rocket (game::self ());
		}
		// else {
		// if (self.ad_walkframe <= 5) ad_ai_face();
	}
	else
	{
		if (E (G->self)->ad_walkframe <= 5.0f)
		{
			qc::ad_ai_face (game::self ());
		}
		// if (self.ad_walkframe == 0)
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_DPRINCE);
			F (OFS_RETURN) = qc::ad_SUB_Elevation (game::self (),
			                                       G->IID_LAVA_NAILGUN_,
			                                       E (G->self)->origin,
			                                       E (E (G->self)->enemy)->origin,
			                                       G->VR_TRAILER_CLEAN_RADIUS_);
			game::self ().set (&qfields::ad_attack_elev, F (OFS_RETURN));
			// else if (self.ad_walkframe > 0 && self.ad_walkframe < 5)
		}
		else
		{
			t0 = E (G->self)->ad_walkframe > 0.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe < 5.0f);
			}
			if (t0 && QF (t1))
			{
				// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_DPRINCE);
				F (OFS_RETURN) = qc::ad_SUB_Elevation (game::self (),
				                                       E (G->self)->ad_attack_elev,
				                                       E (G->self)->origin,
				                                       E (E (G->self)->enemy)->origin,
				                                       G->VR_TRAILER_CLEAN_RADIUS_);
				game::self ().set (&qfields::ad_attack_elev, F (OFS_RETURN));
			}
			// if (self.ad_walkframe == 5) ad_dprince_hazard(-2);
		}
		switch (qcpp_case (E (G->self)->ad_walkframe))
		{
			case 5:
				qc::ad_dprince_hazard (game::self (), -2.0f);
				// else if (self.ad_walkframe == 6) ad_dprince_hazard(-1);
				break;
			case 6:
				qc::ad_dprince_hazard (game::self (), -1.0f);
				// else if (self.ad_walkframe == 7) ad_dprince_hazard(0);
				break;
			case 7:
				qc::ad_dprince_hazard (game::self (), 0.0f);
				// else if (self.ad_walkframe == 8) ad_dprince_hazard(1);
				break;
			case 8:
				qc::ad_dprince_hazard (game::self (), 1.0f);
				// else if (self.ad_walkframe == 9) ad_dprince_hazard(2);
				break;
			case 9:
				qc::ad_dprince_hazard (game::self (), 2.0f);
				// else if (self.ad_walkframe == 10) ad_dprince_hazard(3);
				break;
			case 10:
				qc::ad_dprince_hazard (game::self (), 3.0f);
				break;
		}
		// self.frame = $magicc2 + self.ad_walkframe;
	}
	game::self ().set (&qfields::frame, 165.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 10) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 10.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_dprince.qc:461
void ad_dprince_range ()
{
	const FnFrame frame (fnum::ad_dprince_range);
	// void() ad_dprince_range = { self.ad_walkframe = 0; ad_dprince_magicframe();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_dprince_magicframe ();
}

// ad/ad_mon_dprince.qc:485
void ad_dprince_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_pain);
	float t0;
	// if (self.spawnflags & ad_MON_GHOST_ONLY) return;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		return;
	}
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
			// if (random() < 0.85) ad_dprince_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_dprince_painA1);
				// else {
				return;
			}
			// ad_dprince_painD1 ();    // Cool stumble, hand over mouth
			game::playFrame (G->ad_dprince_painD1);
			// self.ad_pain_finished = time + 2; // long animation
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
			// ad_dprince_painD1 ();
			game::playFrame (G->ad_dprince_painD1);
		}
		// };
	}
}

// ad/ad_mon_dprince.qc:514
static void ad_dprince_die3_act (Ent)
{
	// void() ad_dprince_die3 =[ $death3, ad_dprince_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dprince.qc:553
void ad_dprince_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dprince_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dprince_die1);
			// };
			return;
		}
		// else ad_dprince_dieb1 ();
		game::playFrame (G->ad_dprince_dieb1);
	}
	// };
}

// ad/ad_mon_dprince.qc:567
void ad_dprince_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dprince_sword_sound);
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

// ad/ad_mon_dprince.qc:579
void ad_monster_dprince ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dprince);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dprince.mdl";   // New Hell Knight
	self.set (&qfields::mdl, qstr::progs_mon_dprince_mdl);
	// self.ad_headmdl = "progs/h_dprince.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_dprince_mdl);
	// self.ad_gib1mdl = "progs/w_dprincesword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_dprincesword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib2mdl, qstr::empty);
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, qstr::empty);
	}
	// if (self.spawnflags & ad_MON_DPRINCE_FIRE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_exactskin = 1;      // Red armour
		self.set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = 1;      // Red sword
		self.set (&qfields::ad_gib1skin, 1.0f);
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_RED;
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj1 = ad_MODEL_PROJ_DPRINCE1R; // Steering rocket
		self.set (&qfields::ad_attack_proj1, game::Str (G->ad_MODEL_PROJ_DPRINCE1R));
		// self.ad_attack_proj2 = ad_MODEL_PROJ_DPRINCE2R; // Red hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_DPRINCE2R));
		// else {
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_BLUE;
	}
	else
	{
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_attack_proj1 = ad_MODEL_PROJ_DPRINCE1B; // Steering rocket
		self.set (&qfields::ad_attack_proj1, game::Str (G->ad_MODEL_PROJ_DPRINCE1B));
		// self.ad_attack_proj2 = ad_MODEL_PROJ_DPRINCE2B; // Blue hazard plasma
		self.set (&qfields::ad_attack_proj2, game::Str (G->ad_MODEL_PROJ_DPRINCE2B));
		// precache_model (self.ad_attack_proj1);
	}
	bi::precache_model (self->ad_attack_proj1);
	// precache_model (self.ad_attack_proj2);
	bi::precache_model (self->ad_attack_proj2);
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// precache_sound ("dknight/dprince_miss.wav");
	bi::precache_sound (qstr::dknight_dprince_miss_wav);
	// self.ad_sight_sound = "hknight/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::hknight_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "hknight/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
	// self.ad_death_sound = "hknight/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::hknight_death1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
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
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 4; // High infighting damage
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 4.0f);
	}
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy feet
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	self.set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '20 0 8';  // Middle of body (id location)
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 8.0f));
	// self.ad_attack_count = 6;    // Default floor projectiles
	self.set (&qfields::ad_attack_count, 6.0f);
	// self.ad_deathstring = " was annihilated by a Dark Prince\n";
	self.set (&qfields::ad_deathstring, qstr::was_annihilated_by_a_dark_prince);
	// self.ad_resist_shells = self.ad_resist_nails = self.ad_resist_rockets = 0;
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_cells = 0.75;
	self.set (&qfields::ad_resist_cells, 0.75f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_th_checkattack = ad_DPrinceCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DPrinceCheckAttack);
	// self.ad_th_stand = ad_dprince_stand1;
	self.set (&qfields::ad_th_stand, G->ad_dprince_stand1);
	// self.ad_th_walk = ad_dprince_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dprince_walk1);
	// self.ad_th_run = ad_dprince_run1;
	self.set (&qfields::ad_th_run, G->ad_dprince_run1);
	// self.ad_th_melee = ad_dprince_melee;
	self.set (&qfields::ad_th_melee, G->ad_dprince_melee);
	// self.ad_th_charge = ad_dprince_char_a1;
	self.set (&qfields::ad_th_charge, G->ad_dprince_char_a1);
	// self.ad_th_missile = ad_dprince_range;
	self.set (&qfields::ad_th_missile, G->ad_dprince_range);
	// self.ad_th_pain = ad_dprince_pain;
	self.set (&qfields::ad_th_pain, G->ad_dprince_pain);
	// self.ad_th_die = ad_dprince_die;
	self.set (&qfields::ad_th_die, G->ad_dprince_die);
	// self.ad_meleeattack = rint(random()*3);
	self.set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 3.0f));
	// self.ad_classtype = ad_CT_MONDPRINCE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDPRINCE);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dprince[] = {
	// ad/ad_mon_dprince.qc:87
	{fnum::ad_dprince_standA1, 12, fnum::ad_dprince_standA2, [] (Ent) { qc::ad_ai_stand (); }}, // $standA1
	{fnum::ad_dprince_standA2, 13, fnum::ad_dprince_standA3, [] (Ent) { qc::ad_ai_stand (); }}, // $standA2
	{fnum::ad_dprince_standA3, 14, fnum::ad_dprince_standA4, [] (Ent) { qc::ad_ai_stand (); }}, // $standA3
	{fnum::ad_dprince_standA4, 15, fnum::ad_dprince_standA5, [] (Ent) { qc::ad_ai_stand (); }}, // $standA4
	{fnum::ad_dprince_standA5, 16, fnum::ad_dprince_standA6, [] (Ent) { qc::ad_ai_stand (); }}, // $standA5
	{fnum::ad_dprince_standA6, 17, fnum::ad_dprince_standA7, [] (Ent) { qc::ad_ai_stand (); }}, // $standA6
	{fnum::ad_dprince_standA7, 18, fnum::ad_dprince_standA8, [] (Ent) { qc::ad_ai_stand (); }}, // $standA7
	{fnum::ad_dprince_standA8, 19, fnum::ad_dprince_standA9, [] (Ent) { qc::ad_ai_stand (); }}, // $standA8
	{fnum::ad_dprince_standA9, 20, fnum::ad_dprince_standA10, [] (Ent) { qc::ad_ai_stand (); }}, // $standA9
	{fnum::ad_dprince_standA10, 21, fnum::ad_dprince_standA11, [] (Ent) { qc::ad_ai_stand (); }}, // $standA10
	{fnum::ad_dprince_standA11, 22, fnum::ad_dprince_standA12, [] (Ent) { qc::ad_ai_stand (); }}, // $standA11
	{fnum::ad_dprince_standA12, 23, fnum::ad_dprince_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standA12

	// ad/ad_mon_dprince.qc:101
	{fnum::ad_dprince_standB1, 24, fnum::ad_dprince_standB2, [] (Ent) { qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_dprince_standB2, 25, fnum::ad_dprince_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_dprince_standB3, 26, fnum::ad_dprince_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_dprince_standB4, 27, fnum::ad_dprince_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_dprince_standB5, 28, fnum::ad_dprince_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_dprince_standB6, 29, fnum::ad_dprince_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_dprince_standB7, 30, fnum::ad_dprince_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_dprince_standB8, 31, fnum::ad_dprince_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $standB8
	{fnum::ad_dprince_standB9, 32, fnum::ad_dprince_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $standB9
	{fnum::ad_dprince_standB10, 33, fnum::ad_dprince_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $standB10
	{fnum::ad_dprince_standB11, 34, fnum::ad_dprince_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_dprince_standB12, 35, fnum::ad_dprince_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12
	{fnum::ad_dprince_standB13, 36, fnum::ad_dprince_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $standB13
	{fnum::ad_dprince_standB14, 37, fnum::ad_dprince_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $standB14
	{fnum::ad_dprince_standB15, 38, fnum::ad_dprince_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $standB15
	{fnum::ad_dprince_standB16, 39, fnum::ad_dprince_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $standB16
	{fnum::ad_dprince_standB17, 40, fnum::ad_dprince_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $standB17
	{fnum::ad_dprince_standB18, 41, fnum::ad_dprince_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $standB18
	{fnum::ad_dprince_standB19, 42, fnum::ad_dprince_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $standB19
	{fnum::ad_dprince_standB20, 43, fnum::ad_dprince_standB21, [] (Ent) { qc::ad_ai_stand (); }}, // $standB20
	{fnum::ad_dprince_standB21, 44, fnum::ad_dprince_standB22, [] (Ent) { qc::ad_ai_stand (); }}, // $standB21
	{fnum::ad_dprince_standB22, 45, fnum::ad_dprince_standB23, [] (Ent) { qc::ad_ai_stand (); }}, // $standB22
	{fnum::ad_dprince_standB23, 46, fnum::ad_dprince_standB24, [] (Ent) { qc::ad_ai_stand (); }}, // $standB23
	{fnum::ad_dprince_standB24, 47, fnum::ad_dprince_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB24

	// ad/ad_mon_dprince.qc:127
	{fnum::ad_dprince_standC1, 48, fnum::ad_dprince_standC2, [] (Ent) { qc::ad_ai_stand (); }}, // $standC1
	{fnum::ad_dprince_standC2, 49, fnum::ad_dprince_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $standC2
	{fnum::ad_dprince_standC3, 50, fnum::ad_dprince_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $standC3
	{fnum::ad_dprince_standC4, 51, fnum::ad_dprince_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $standC4
	{fnum::ad_dprince_standC5, 52, fnum::ad_dprince_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $standC5
	{fnum::ad_dprince_standC6, 53, fnum::ad_dprince_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $standC6
	{fnum::ad_dprince_standC7, 54, fnum::ad_dprince_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $standC7
	{fnum::ad_dprince_standC8, 55, fnum::ad_dprince_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $standC8
	{fnum::ad_dprince_standC9, 56, fnum::ad_dprince_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $standC9
	{fnum::ad_dprince_standC10, 57, fnum::ad_dprince_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $standC10
	{fnum::ad_dprince_standC11, 58, fnum::ad_dprince_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $standC11
	{fnum::ad_dprince_standC12, 59, fnum::ad_dprince_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $standC12
	{fnum::ad_dprince_standC13, 60, fnum::ad_dprince_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $standC13
	{fnum::ad_dprince_standC14, 61, fnum::ad_dprince_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $standC14
	{fnum::ad_dprince_standC15, 62, fnum::ad_dprince_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $standC15
	{fnum::ad_dprince_standC16, 63, fnum::ad_dprince_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $standC16
	{fnum::ad_dprince_standC17, 64, fnum::ad_dprince_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $standC17
	{fnum::ad_dprince_standC18, 65, fnum::ad_dprince_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $standC18
	{fnum::ad_dprince_standC19, 66, fnum::ad_dprince_standC20, [] (Ent) { qc::ad_ai_stand (); }}, // $standC19
	{fnum::ad_dprince_standC20, 67, fnum::ad_dprince_standC21, [] (Ent) { qc::ad_ai_stand (); }}, // $standC20
	{fnum::ad_dprince_standC21, 68, fnum::ad_dprince_standC22, [] (Ent) { qc::ad_ai_stand (); }}, // $standC21
	{fnum::ad_dprince_standC22, 69, fnum::ad_dprince_standC23, [] (Ent) { qc::ad_ai_stand (); }}, // $standC22
	{fnum::ad_dprince_standC23, 70, fnum::ad_dprince_standC24, [] (Ent) { qc::ad_ai_stand (); }}, // $standC23
	{fnum::ad_dprince_standC24, 71, fnum::ad_dprince_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standC24

	// ad/ad_mon_dprince.qc:153
	{fnum::ad_dprince_standD1, 72, fnum::ad_dprince_standD2, [] (Ent) { qc::ad_ai_stand (); }}, // $standD1
	{fnum::ad_dprince_standD2, 73, fnum::ad_dprince_standD3, [] (Ent) { qc::ad_ai_stand (); }}, // $standD2
	{fnum::ad_dprince_standD3, 74, fnum::ad_dprince_standD4, [] (Ent) { qc::ad_ai_stand (); }}, // $standD3
	{fnum::ad_dprince_standD4, 75, fnum::ad_dprince_standD5, [] (Ent) { qc::ad_ai_stand (); }}, // $standD4
	{fnum::ad_dprince_standD5, 76, fnum::ad_dprince_standD6, [] (Ent) { qc::ad_ai_stand (); }}, // $standD5
	{fnum::ad_dprince_standD6, 77, fnum::ad_dprince_standD7, [] (Ent) { qc::ad_ai_stand (); }}, // $standD6
	{fnum::ad_dprince_standD7, 78, fnum::ad_dprince_standD8, [] (Ent) { qc::ad_ai_stand (); }}, // $standD7
	{fnum::ad_dprince_standD8, 79, fnum::ad_dprince_standD9, [] (Ent) { qc::ad_ai_stand (); }}, // $standD8
	{fnum::ad_dprince_standD9, 80, fnum::ad_dprince_standD10, [] (Ent) { qc::ad_ai_stand (); }}, // $standD9
	{fnum::ad_dprince_standD10, 81, fnum::ad_dprince_standD11, [] (Ent) { qc::ad_ai_stand (); }}, // $standD10
	{fnum::ad_dprince_standD11, 82, fnum::ad_dprince_standD12, [] (Ent) { qc::ad_ai_stand (); }}, // $standD11
	{fnum::ad_dprince_standD12, 83, fnum::ad_dprince_standD13, [] (Ent) { qc::ad_ai_stand (); }}, // $standD12
	{fnum::ad_dprince_standD13, 84, fnum::ad_dprince_standD14, [] (Ent) { qc::ad_ai_stand (); }}, // $standD13
	{fnum::ad_dprince_standD14, 85, fnum::ad_dprince_standD15, [] (Ent) { qc::ad_ai_stand (); }}, // $standD14
	{fnum::ad_dprince_standD15, 86, fnum::ad_dprince_standD16, [] (Ent) { qc::ad_ai_stand (); }}, // $standD15
	{fnum::ad_dprince_standD16, 87, fnum::ad_dprince_standD17, [] (Ent) { qc::ad_ai_stand (); }}, // $standD16
	{fnum::ad_dprince_standD17, 88, fnum::ad_dprince_standD18, [] (Ent) { qc::ad_ai_stand (); }}, // $standD17
	{fnum::ad_dprince_standD18, 89, fnum::ad_dprince_standD19, [] (Ent) { qc::ad_ai_stand (); }}, // $standD18
	{fnum::ad_dprince_standD19, 90, fnum::ad_dprince_standD20, [] (Ent) { qc::ad_ai_stand (); }}, // $standD19
	{fnum::ad_dprince_standD20, 91, fnum::ad_dprince_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standD20

	// ad/ad_mon_dprince.qc:175
	{fnum::ad_dprince_stand1, 0, fnum::ad_dprince_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dprince_stand2, 1, fnum::ad_dprince_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dprince_stand3, 2, fnum::ad_dprince_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dprince_stand4, 3, fnum::ad_dprince_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dprince_stand5, 4, fnum::ad_dprince_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dprince_stand6, 5, fnum::ad_dprince_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dprince_stand7, 6, fnum::ad_dprince_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dprince_stand8, 7, fnum::ad_dprince_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dprince_stand9, 8, fnum::ad_dprince_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_dprince_stand10, 9, fnum::ad_dprince_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_dprince_stand11, 10, fnum::ad_dprince_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_dprince_stand12, 11, fnum::ad_dprince_stand1, ad_dprince_stand12_act}, // $stand12

	// ad/ad_mon_dprince.qc:202
	{fnum::ad_dprince_walk1, 92, fnum::ad_dprince_walk2, ad_dprince_walk1_act}, // $walk1
	{fnum::ad_dprince_walk2, 93, fnum::ad_dprince_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dprince_walk3, 94, fnum::ad_dprince_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dprince_walk4, 95, fnum::ad_dprince_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dprince_walk5, 96, fnum::ad_dprince_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dprince_walk6, 97, fnum::ad_dprince_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dprince_walk7, 98, fnum::ad_dprince_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dprince_walk8, 99, fnum::ad_dprince_walk9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_dprince_walk9, 100, fnum::ad_dprince_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dprince_walk10, 101, fnum::ad_dprince_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dprince_walk11, 102, fnum::ad_dprince_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dprince_walk12, 103, fnum::ad_dprince_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dprince_walk13, 104, fnum::ad_dprince_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dprince_walk14, 105, fnum::ad_dprince_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dprince.qc:221
	{fnum::ad_dprince_run1, 106, fnum::ad_dprince_run2, ad_dprince_run1_act}, // $run1
	{fnum::ad_dprince_run2, 107, fnum::ad_dprince_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_dprince_run3, 108, fnum::ad_dprince_run4, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run3
	{fnum::ad_dprince_run4, 109, fnum::ad_dprince_run5, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run4
	{fnum::ad_dprince_run5, 110, fnum::ad_dprince_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run5
	{fnum::ad_dprince_run6, 111, fnum::ad_dprince_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run6

	// ad/ad_mon_dprince.qc:235
	{fnum::ad_dprince_char_a1, 194, fnum::ad_dprince_char_a2, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_dprince_sword_sound (self); }}, // $char_a1
	{fnum::ad_dprince_char_a2, 195, fnum::ad_dprince_char_a3, ad_dprince_char_a2_act}, // $char_a2
	{fnum::ad_dprince_char_a3, 196, fnum::ad_dprince_char_a4, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); qc::ad_ai_melee (); }}, // $char_a3
	{fnum::ad_dprince_char_a4, 197, fnum::ad_dprince_char_a5, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); }}, // $char_a4
	{fnum::ad_dprince_char_a5, 198, fnum::ad_dprince_char_a6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 14.0f); }}, // $char_a5
	{fnum::ad_dprince_char_a6, 199, fnum::ad_dprince_char_a7, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a6
	{fnum::ad_dprince_char_a7, 200, fnum::ad_dprince_char_a8, [] (Ent self) { qc::ad_ai_charge (self, 21.0f); qc::ad_ai_melee (); qc::ad_dprince_sword_sound (game::self ()); }}, // $char_a7
	{fnum::ad_dprince_char_a8, 201, fnum::ad_dprince_char_a9, ad_dprince_char_a8_act}, // $char_a8
	{fnum::ad_dprince_char_a9, 202, fnum::ad_dprince_char_a10, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a9
	{fnum::ad_dprince_char_a10, 203, fnum::ad_dprince_char_a11, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a10
	{fnum::ad_dprince_char_a11, 204, fnum::ad_dprince_char_a12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 18.0f); }}, // $char_a11
	{fnum::ad_dprince_char_a12, 205, fnum::ad_dprince_run1, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); }}, // $char_a12

	// ad/ad_mon_dprince.qc:251
	{fnum::ad_dprince_char_b1, 206, fnum::ad_dprince_char_b2, ad_dprince_char_b1_act}, // $char_b1
	{fnum::ad_dprince_char_b2, 207, fnum::ad_dprince_char_b3, ad_dprince_char_b2_act}, // $char_b2
	{fnum::ad_dprince_char_b3, 208, fnum::ad_dprince_char_b4, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_ai_melee (); }}, // $char_b3
	{fnum::ad_dprince_char_b4, 209, fnum::ad_dprince_char_b5, [] (Ent self) { qc::ad_ai_charge (self, 22.0f); qc::ad_ai_melee (); }}, // $char_b4
	{fnum::ad_dprince_char_b5, 210, fnum::ad_dprince_char_b6, ad_dprince_char_b5_act}, // $char_b5
	{fnum::ad_dprince_char_b6, 211, fnum::ad_dprince_char_b1, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_ai_melee (); }}, // $char_b6

	// ad/ad_mon_dprince.qc:264
	{fnum::ad_dprince_slice1, 113, fnum::ad_dprince_slice2, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $slice2
	{fnum::ad_dprince_slice2, 115, fnum::ad_dprince_slice3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 6.0f); }}, // $slice4
	{fnum::ad_dprince_slice3, 116, fnum::ad_dprince_slice4, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $slice5
	{fnum::ad_dprince_slice4, 117, fnum::ad_dprince_slice5, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_dprince_sword_sound (self); }}, // $slice6
	{fnum::ad_dprince_slice5, 118, fnum::ad_dprince_slice6, ad_dprince_slice5_act}, // $slice7
	{fnum::ad_dprince_slice6, 119, fnum::ad_dprince_slice7, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); qc::ad_ai_melee (); }}, // $slice8
	{fnum::ad_dprince_slice7, 120, fnum::ad_dprince_slice8, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_ai_melee (); }}, // $slice9
	{fnum::ad_dprince_slice8, 121, fnum::ad_dprince_slice9, ad_dprince_slice8_act}, // $slice10
	{fnum::ad_dprince_slice9, 122, fnum::ad_dprince_slice10, [] (Ent) { qc::ad_ai_melee (); }}, // $slice11
	{fnum::ad_dprince_slice10, 124, fnum::ad_dprince_slice11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 0.0f); }}, // $slice13
	{fnum::ad_dprince_slice11, 125, fnum::ad_dprince_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $slice14

	// ad/ad_mon_dprince.qc:281
	{fnum::ad_dprince_smash1, 128, fnum::ad_dprince_smash2, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash2
	{fnum::ad_dprince_smash2, 129, fnum::ad_dprince_smash3, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $smash3
	{fnum::ad_dprince_smash3, 130, fnum::ad_dprince_smash4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 9.0f); }}, // $smash4
	{fnum::ad_dprince_smash4, 131, fnum::ad_dprince_smash5, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); qc::ad_dprince_sword_sound (self); }}, // $smash5
	{fnum::ad_dprince_smash5, 132, fnum::ad_dprince_smash6, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $smash6
	{fnum::ad_dprince_smash6, 133, fnum::ad_dprince_smash7, ad_dprince_smash6_act}, // $smash7
	{fnum::ad_dprince_smash7, 134, fnum::ad_dprince_smash8, ad_dprince_smash7_act}, // $smash8
	{fnum::ad_dprince_smash8, 135, fnum::ad_dprince_smash9, ad_dprince_smash8_act}, // $smash9
	{fnum::ad_dprince_smash9, 136, fnum::ad_dprince_smash10, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $smash10
	{fnum::ad_dprince_smash10, 138, fnum::ad_dprince_smash11, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_ai_melee (); }}, // $smash12
	{fnum::ad_dprince_smash11, 139, fnum::ad_dprince_run1, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash13

	// ad/ad_mon_dprince.qc:297
	{fnum::ad_dprince_watk1, 142, fnum::ad_dprince_watk2, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $w_attack1
	{fnum::ad_dprince_watk2, 143, fnum::ad_dprince_watk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 0.0f); }}, // $w_attack2
	{fnum::ad_dprince_watk3, 144, fnum::ad_dprince_watk4, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack3
	{fnum::ad_dprince_watk4, 145, fnum::ad_dprince_watk5, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dprince_sword_sound (self); }}, // $w_attack4
	{fnum::ad_dprince_watk5, 146, fnum::ad_dprince_watk6, [] (Ent) { qc::ad_ai_melee (); }}, // $w_attack5
	{fnum::ad_dprince_watk6, 147, fnum::ad_dprince_watk7, [] (Ent) { qc::ad_ai_melee (); }}, // $w_attack6
	{fnum::ad_dprince_watk7, 148, fnum::ad_dprince_watk8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 1.0f); }}, // $w_attack7
	{fnum::ad_dprince_watk8, 149, fnum::ad_dprince_watk9, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack8
	{fnum::ad_dprince_watk9, 150, fnum::ad_dprince_watk10, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $w_attack9
	{fnum::ad_dprince_watk10, 151, fnum::ad_dprince_watk11, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack10
	{fnum::ad_dprince_watk11, 152, fnum::ad_dprince_watk12, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $w_attack11
	{fnum::ad_dprince_watk12, 153, fnum::ad_dprince_watk13, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $w_attack12
	{fnum::ad_dprince_watk13, 154, fnum::ad_dprince_watk14, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack13
	{fnum::ad_dprince_watk14, 155, fnum::ad_dprince_watk15, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack14
	{fnum::ad_dprince_watk15, 156, fnum::ad_dprince_watk16, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dprince_sword_sound (self); }}, // $w_attack15
	{fnum::ad_dprince_watk16, 157, fnum::ad_dprince_watk17, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack16
	{fnum::ad_dprince_watk17, 158, fnum::ad_dprince_watk18, ad_dprince_watk17_act}, // $w_attack17
	{fnum::ad_dprince_watk18, 159, fnum::ad_dprince_watk19, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack18
	{fnum::ad_dprince_watk19, 160, fnum::ad_dprince_watk20, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); }}, // $w_attack19
	{fnum::ad_dprince_watk20, 161, fnum::ad_dprince_watk21, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $w_attack20
	{fnum::ad_dprince_watk21, 162, fnum::ad_dprince_watk22, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $w_attack21
	{fnum::ad_dprince_watk22, 163, fnum::ad_dprince_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $w_attack22

	// ad/ad_mon_dprince.qc:464
	{fnum::ad_dprince_painA1, 178, fnum::ad_dprince_painA2}, // $painA1
	{fnum::ad_dprince_painA2, 179, fnum::ad_dprince_painA3}, // $painA2
	{fnum::ad_dprince_painA3, 180, fnum::ad_dprince_painA4}, // $painA3
	{fnum::ad_dprince_painA4, 181, fnum::ad_dprince_painA5}, // $painA4
	{fnum::ad_dprince_painA5, 182, fnum::ad_dprince_run1}, // $painA5

	// ad/ad_mon_dprince.qc:471
	{fnum::ad_dprince_painD1, 183, fnum::ad_dprince_painD2}, // $painD1
	{fnum::ad_dprince_painD2, 184, fnum::ad_dprince_painD3}, // $painD2
	{fnum::ad_dprince_painD3, 185, fnum::ad_dprince_painD4}, // $painD3
	{fnum::ad_dprince_painD4, 186, fnum::ad_dprince_painD5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD4
	{fnum::ad_dprince_painD5, 187, fnum::ad_dprince_painD6}, // $painD5
	{fnum::ad_dprince_painD6, 188, fnum::ad_dprince_painD7}, // $painD6
	{fnum::ad_dprince_painD7, 189, fnum::ad_dprince_painD8}, // $painD7
	{fnum::ad_dprince_painD8, 190, fnum::ad_dprince_painD9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD8
	{fnum::ad_dprince_painD9, 191, fnum::ad_dprince_painD10}, // $painD9
	{fnum::ad_dprince_painD10, 192, fnum::ad_dprince_painD11}, // $painD10
	{fnum::ad_dprince_painD11, 193, fnum::ad_dprince_run1}, // $painD11

	// ad/ad_mon_dprince.qc:512
	{fnum::ad_dprince_die1, 212, fnum::ad_dprince_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dprince_die2, 213, fnum::ad_dprince_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dprince_die3, 214, fnum::ad_dprince_die4, ad_dprince_die3_act}, // $death3
	{fnum::ad_dprince_die4, 215, fnum::ad_dprince_die5}, // $death4
	{fnum::ad_dprince_die5, 216, fnum::ad_dprince_die6}, // $death5
	{fnum::ad_dprince_die6, 217, fnum::ad_dprince_die7, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_); }}, // $death6
	{fnum::ad_dprince_die7, 218, fnum::ad_dprince_die8}, // $death7
	{fnum::ad_dprince_die8, 219, fnum::ad_dprince_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death8
	{fnum::ad_dprince_die9, 220, fnum::ad_dprince_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dprince_die10, 221, fnum::ad_dprince_die11}, // $death10
	{fnum::ad_dprince_die11, 222, fnum::ad_dprince_die12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death11
	{fnum::ad_dprince_die12, 223, fnum::ad_dprince_die12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death12

	// ad/ad_mon_dprince.qc:528
	{fnum::ad_dprince_dieb1, 224, fnum::ad_dprince_dieb2}, // $deathb1
	{fnum::ad_dprince_dieb2, 225, fnum::ad_dprince_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dprince_dieb3, 226, fnum::ad_dprince_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dprince_dieb4, 227, fnum::ad_dprince_dieb5}, // $deathb4
	{fnum::ad_dprince_dieb5, 228, fnum::ad_dprince_dieb6}, // $deathb5
	{fnum::ad_dprince_dieb6, 229, fnum::ad_dprince_dieb7}, // $deathb6
	{fnum::ad_dprince_dieb7, 230, fnum::ad_dprince_dieb8}, // $deathb7
	{fnum::ad_dprince_dieb8, 231, fnum::ad_dprince_dieb9}, // $deathb8
	{fnum::ad_dprince_dieb9, 232, fnum::ad_dprince_dieb10, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, game::Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_); }}, // $deathb9
	{fnum::ad_dprince_dieb10, 233, fnum::ad_dprince_dieb11}, // $deathb10
	{fnum::ad_dprince_dieb11, 234, fnum::ad_dprince_dieb12}, // $deathb11
	{fnum::ad_dprince_dieb12, 235, fnum::ad_dprince_dieb13}, // $deathb12
	{fnum::ad_dprince_dieb13, 236, fnum::ad_dprince_dieb14}, // $deathb13
	{fnum::ad_dprince_dieb14, 237, fnum::ad_dprince_dieb15}, // $deathb14
	{fnum::ad_dprince_dieb15, 238, fnum::ad_dprince_dieb16}, // $deathb15
	{fnum::ad_dprince_dieb16, 239, fnum::ad_dprince_dieb17}, // $deathb16
	{fnum::ad_dprince_dieb17, 240, fnum::ad_dprince_dieb18}, // $deathb17
	{fnum::ad_dprince_dieb18, 241, fnum::ad_dprince_dieb19}, // $deathb18
	{fnum::ad_dprince_dieb19, 242, fnum::ad_dprince_dieb20, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb19
	{fnum::ad_dprince_dieb20, 243, fnum::ad_dprince_dieb20, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb20
};
// clang-format on
extern const game::FrameTable ad_mon_dprince_frames {frames_ad_mon_dprince, (int)Q_COUNTOF (frames_ad_mon_dprince)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dprince_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_rocket (game::self ());
	QCPP_DONEG ();
}
void ad_dprince_hazard ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_hazard (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dprince_magicframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_magicframe ();
	QCPP_DONEG ();
}
void ad_dprince_range ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_range ();
	QCPP_DONEG ();
}
void ad_dprince_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dprince_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_die ();
	QCPP_DONEG ();
}
void ad_dprince_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dprince_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dprince ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dprince ();
	QCPP_DONEG ();
}
} // namespace qct
