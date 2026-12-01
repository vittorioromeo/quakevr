// ad_mon_dknight.cpp -- the game code of QuakeC's ad/ad_mon_dknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dknight.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_hknight.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dknight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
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
constexpr int ad_dk_stand = 14224;
constexpr int ad_dknight_standA1 = 14225;
constexpr int ad_dknight_standA2 = 14226;
constexpr int ad_dknight_standA3 = 14227;
constexpr int ad_dknight_standA4 = 14228;
constexpr int ad_dknight_standA5 = 14229;
constexpr int ad_dknight_standA6 = 14230;
constexpr int ad_dknight_standA7 = 14231;
constexpr int ad_dknight_standA8 = 14232;
constexpr int ad_dknight_standA9 = 14233;
constexpr int ad_dknight_standA10 = 14234;
constexpr int ad_dknight_standA11 = 14235;
constexpr int ad_dknight_standA12 = 14236;
constexpr int ad_dknight_standB1 = 14237;
constexpr int ad_dknight_standB2 = 14238;
constexpr int ad_dknight_standB3 = 14239;
constexpr int ad_dknight_standB4 = 14240;
constexpr int ad_dknight_standB5 = 14241;
constexpr int ad_dknight_standB6 = 14242;
constexpr int ad_dknight_standB7 = 14243;
constexpr int ad_dknight_standB8 = 14244;
constexpr int ad_dknight_standB9 = 14245;
constexpr int ad_dknight_standB10 = 14246;
constexpr int ad_dknight_standB11 = 14247;
constexpr int ad_dknight_standB12 = 14248;
constexpr int ad_dknight_standB13 = 14249;
constexpr int ad_dknight_standB14 = 14250;
constexpr int ad_dknight_standB15 = 14251;
constexpr int ad_dknight_standB16 = 14252;
constexpr int ad_dknight_standB17 = 14253;
constexpr int ad_dknight_standB18 = 14254;
constexpr int ad_dknight_standB19 = 14255;
constexpr int ad_dknight_standB20 = 14256;
constexpr int ad_dknight_standB21 = 14257;
constexpr int ad_dknight_standB22 = 14258;
constexpr int ad_dknight_standB23 = 14259;
constexpr int ad_dknight_standB24 = 14260;
constexpr int ad_dknight_standC1 = 14261;
constexpr int ad_dknight_standC2 = 14262;
constexpr int ad_dknight_standC3 = 14263;
constexpr int ad_dknight_standC4 = 14264;
constexpr int ad_dknight_standC5 = 14265;
constexpr int ad_dknight_standC6 = 14266;
constexpr int ad_dknight_standC7 = 14267;
constexpr int ad_dknight_standC8 = 14268;
constexpr int ad_dknight_standC9 = 14269;
constexpr int ad_dknight_standC10 = 14270;
constexpr int ad_dknight_standC11 = 14271;
constexpr int ad_dknight_standC12 = 14272;
constexpr int ad_dknight_standC13 = 14273;
constexpr int ad_dknight_standC14 = 14274;
constexpr int ad_dknight_standC15 = 14275;
constexpr int ad_dknight_standC16 = 14276;
constexpr int ad_dknight_standC17 = 14277;
constexpr int ad_dknight_standC18 = 14278;
constexpr int ad_dknight_standC19 = 14279;
constexpr int ad_dknight_standC20 = 14280;
constexpr int ad_dknight_standC21 = 14281;
constexpr int ad_dknight_standC22 = 14282;
constexpr int ad_dknight_standC23 = 14283;
constexpr int ad_dknight_standC24 = 14284;
constexpr int ad_dknight_standD1 = 14285;
constexpr int ad_dknight_standD2 = 14286;
constexpr int ad_dknight_standD3 = 14287;
constexpr int ad_dknight_standD4 = 14288;
constexpr int ad_dknight_standD5 = 14289;
constexpr int ad_dknight_standD6 = 14290;
constexpr int ad_dknight_standD7 = 14291;
constexpr int ad_dknight_standD8 = 14292;
constexpr int ad_dknight_standD9 = 14293;
constexpr int ad_dknight_standD10 = 14294;
constexpr int ad_dknight_standD11 = 14295;
constexpr int ad_dknight_standD12 = 14296;
constexpr int ad_dknight_standD13 = 14297;
constexpr int ad_dknight_standD14 = 14298;
constexpr int ad_dknight_standD15 = 14299;
constexpr int ad_dknight_standD16 = 14300;
constexpr int ad_dknight_standD17 = 14301;
constexpr int ad_dknight_standD18 = 14302;
constexpr int ad_dknight_standD19 = 14303;
constexpr int ad_dknight_standD20 = 14304;
constexpr int ad_dknight_stand1 = 14305;
constexpr int ad_dknight_stand2 = 14306;
constexpr int ad_dknight_stand3 = 14307;
constexpr int ad_dknight_stand4 = 14308;
constexpr int ad_dknight_stand5 = 14309;
constexpr int ad_dknight_stand6 = 14310;
constexpr int ad_dknight_stand7 = 14311;
constexpr int ad_dknight_stand8 = 14312;
constexpr int ad_dknight_stand9 = 14313;
constexpr int ad_dknight_stand10 = 14314;
constexpr int ad_dknight_stand11 = 14315;
constexpr int ad_dknight_stand12 = 14316;
constexpr int ad_dk_walk = 14317;
constexpr int ad_dknight_walk1 = 14318;
constexpr int ad_dknight_walk2 = 14319;
constexpr int ad_dknight_walk3 = 14320;
constexpr int ad_dknight_walk4 = 14321;
constexpr int ad_dknight_walk5 = 14322;
constexpr int ad_dknight_walk6 = 14323;
constexpr int ad_dknight_walk7 = 14324;
constexpr int ad_dknight_walk8 = 14325;
constexpr int ad_dknight_walk9 = 14326;
constexpr int ad_dknight_walk10 = 14327;
constexpr int ad_dknight_walk11 = 14328;
constexpr int ad_dknight_walk12 = 14329;
constexpr int ad_dknight_walk13 = 14330;
constexpr int ad_dknight_walk14 = 14331;
constexpr int ad_dknight_run1 = 14332;
constexpr int ad_dknight_run2 = 14333;
constexpr int ad_dknight_run3 = 14334;
constexpr int ad_dknight_run4 = 14335;
constexpr int ad_dknight_run5 = 14336;
constexpr int ad_dknight_run6 = 14337;
constexpr int ad_dknight_char_a1 = 14338;
constexpr int ad_dknight_char_a2 = 14339;
constexpr int ad_dknight_char_a3 = 14340;
constexpr int ad_dknight_char_a4 = 14341;
constexpr int ad_dknight_char_a5 = 14342;
constexpr int ad_dknight_char_a6 = 14343;
constexpr int ad_dknight_char_a7 = 14344;
constexpr int ad_dknight_char_a8 = 14345;
constexpr int ad_dknight_char_a9 = 14346;
constexpr int ad_dknight_char_a10 = 14347;
constexpr int ad_dknight_char_a11 = 14348;
constexpr int ad_dknight_char_a12 = 14349;
constexpr int ad_dknight_char_b1 = 14350;
constexpr int ad_dknight_char_b2 = 14351;
constexpr int ad_dknight_char_b3 = 14352;
constexpr int ad_dknight_char_b4 = 14353;
constexpr int ad_dknight_char_b5 = 14354;
constexpr int ad_dknight_char_b6 = 14355;
constexpr int ad_dknight_slice1 = 14356;
constexpr int ad_dknight_slice2 = 14357;
constexpr int ad_dknight_slice3 = 14358;
constexpr int ad_dknight_slice4 = 14359;
constexpr int ad_dknight_slice5 = 14360;
constexpr int ad_dknight_slice6 = 14361;
constexpr int ad_dknight_slice7 = 14362;
constexpr int ad_dknight_slice8 = 14363;
constexpr int ad_dknight_slice9 = 14364;
constexpr int ad_dknight_slice10 = 14365;
constexpr int ad_dknight_slice11 = 14366;
constexpr int ad_dknight_smash1 = 14367;
constexpr int ad_dknight_smash2 = 14368;
constexpr int ad_dknight_smash3 = 14369;
constexpr int ad_dknight_smash4 = 14370;
constexpr int ad_dknight_smash5 = 14371;
constexpr int ad_dknight_smash6 = 14372;
constexpr int ad_dknight_smash7 = 14373;
constexpr int ad_dknight_smash8 = 14374;
constexpr int ad_dknight_smash9 = 14375;
constexpr int ad_dknight_smash10 = 14376;
constexpr int ad_dknight_smash11 = 14377;
constexpr int ad_dknight_watk1 = 14378;
constexpr int ad_dknight_watk2 = 14379;
constexpr int ad_dknight_watk3 = 14380;
constexpr int ad_dknight_watk4 = 14381;
constexpr int ad_dknight_watk5 = 14382;
constexpr int ad_dknight_watk6 = 14383;
constexpr int ad_dknight_watk7 = 14384;
constexpr int ad_dknight_watk8 = 14385;
constexpr int ad_dknight_watk9 = 14386;
constexpr int ad_dknight_watk10 = 14387;
constexpr int ad_dknight_watk11 = 14388;
constexpr int ad_dknight_watk12 = 14389;
constexpr int ad_dknight_watk13 = 14390;
constexpr int ad_dknight_watk14 = 14391;
constexpr int ad_dknight_watk15 = 14392;
constexpr int ad_dknight_watk16 = 14393;
constexpr int ad_dknight_watk17 = 14394;
constexpr int ad_dknight_watk18 = 14395;
constexpr int ad_dknight_watk19 = 14396;
constexpr int ad_dknight_watk20 = 14397;
constexpr int ad_dknight_watk21 = 14398;
constexpr int ad_dknight_watk22 = 14399;
constexpr int ad_dknight_melee = 14400;
constexpr int ad_dknight_magicc1 = 14401;
constexpr int ad_dknight_magicc2 = 14402;
constexpr int ad_dknight_magicc3 = 14403;
constexpr int ad_dknight_magicc4 = 14404;
constexpr int ad_dknight_magicc5 = 14405;
constexpr int ad_dknight_magicc6 = 14406;
constexpr int ad_dknight_magicc7 = 14407;
constexpr int ad_dknight_magicc8 = 14408;
constexpr int ad_dknight_magicc9 = 14409;
constexpr int ad_dknight_magicc10 = 14410;
constexpr int ad_dknight_magicc11 = 14411;
constexpr int ad_dknight_painA1 = 14412;
constexpr int ad_dknight_painA2 = 14413;
constexpr int ad_dknight_painA3 = 14414;
constexpr int ad_dknight_painA4 = 14415;
constexpr int ad_dknight_painA5 = 14416;
constexpr int ad_dknight_painD1 = 14417;
constexpr int ad_dknight_painD2 = 14418;
constexpr int ad_dknight_painD3 = 14419;
constexpr int ad_dknight_painD4 = 14420;
constexpr int ad_dknight_painD5 = 14421;
constexpr int ad_dknight_painD6 = 14422;
constexpr int ad_dknight_painD7 = 14423;
constexpr int ad_dknight_painD8 = 14424;
constexpr int ad_dknight_painD9 = 14425;
constexpr int ad_dknight_painD10 = 14426;
constexpr int ad_dknight_painD11 = 14427;
constexpr int ad_dknight_pain = 14428;
constexpr int ad_dknight_die1 = 14429;
constexpr int ad_dknight_die2 = 14430;
constexpr int ad_dknight_die3 = 14431;
constexpr int ad_dknight_die4 = 14432;
constexpr int ad_dknight_die5 = 14433;
constexpr int ad_dknight_die6 = 14434;
constexpr int ad_dknight_die7 = 14435;
constexpr int ad_dknight_die8 = 14436;
constexpr int ad_dknight_die9 = 14437;
constexpr int ad_dknight_die10 = 14438;
constexpr int ad_dknight_die11 = 14439;
constexpr int ad_dknight_die12 = 14440;
constexpr int ad_dknight_dieb1 = 14441;
constexpr int ad_dknight_dieb2 = 14442;
constexpr int ad_dknight_dieb3 = 14443;
constexpr int ad_dknight_dieb4 = 14444;
constexpr int ad_dknight_dieb5 = 14445;
constexpr int ad_dknight_dieb6 = 14446;
constexpr int ad_dknight_dieb7 = 14447;
constexpr int ad_dknight_dieb8 = 14448;
constexpr int ad_dknight_dieb9 = 14449;
constexpr int ad_dknight_dieb10 = 14450;
constexpr int ad_dknight_dieb11 = 14451;
constexpr int ad_dknight_dieb12 = 14452;
constexpr int ad_dknight_dieb13 = 14453;
constexpr int ad_dknight_dieb14 = 14454;
constexpr int ad_dknight_dieb15 = 14455;
constexpr int ad_dknight_dieb16 = 14456;
constexpr int ad_dknight_dieb17 = 14457;
constexpr int ad_dknight_dieb18 = 14458;
constexpr int ad_dknight_dieb19 = 14459;
constexpr int ad_dknight_dieb20 = 14460;
constexpr int ad_dknight_die = 14461;
constexpr int ad_dknight_ghostnull = 14462;
constexpr int ad_dknight_ghost_glow = 14463;
constexpr int ad_dknight_ghost_particle = 14464;
constexpr int ad_dknight_ghost_use = 14465;
constexpr int ad_dknight_ghost_fade = 14466;
constexpr int ad_dknight_ghost_off = 14467;
constexpr int ad_dknight_ghost_on = 14468;
constexpr int ad_dknight_sword_sound = 14469;
constexpr int ad_monster_dknight = 14470;
constexpr int ad_monster_dknightghost = 14471;
constexpr int ad_monster_death_knight = 14472;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_ghost_idle1_wav {68974}; // "dknight/ghost_idle1.wav"
constexpr game::StrImm dknight_ghost_idle2_wav {68975}; // "dknight/ghost_idle2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dknight_mdl {58022}; // "progs/h_dknight.mdl"
constexpr game::StrImm progs_mon_dknight_glow_mdl {68973}; // "progs/mon_dknight_glow.mdl"
constexpr game::StrImm progs_mon_dknight_mdl {68453}; // "progs/mon_dknight.mdl"
constexpr game::StrImm progs_w_dknightsword_mdl {68454}; // "progs/w_dknightsword.mdl"
constexpr game::StrImm was_cleaved_by_a_death_knight {68972}; // " was cleaved by a Death Knight\n"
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

// ad/ad_mon_dknight.qc:87
void ad_dk_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dk_stand);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if (self.movetype != ad_MOVETYPE_NONE) self.movetype = ad_MOVETYPE_NONE;
		if (E (G->self)->movetype != G->cVR_OffHand)
		{
			game::self ().set (&qfields::movetype, 0.0f);
		}
		// ad_dknight_ghost_particle();
		qc::ad_dknight_ghost_particle (game::self ());
		// ad_dknight_ghost_glow();
		qc::ad_dknight_ghost_glow (game::self ());
		// };
		return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dknight.qc:97
void ad_dknight_standA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA1);
	// void() ad_dknight_standA1 =[ $standA1, ad_dknight_standA2 ] {ad_dk_stand();};
	game::self ().state (12.0f, G->ad_dknight_standA2);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:98
void ad_dknight_standA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA2);
	// void() ad_dknight_standA2 =[ $standA2, ad_dknight_standA3 ] {ad_dk_stand();};
	game::self ().state (13.0f, G->ad_dknight_standA3);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:99
void ad_dknight_standA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA3);
	// void() ad_dknight_standA3 =[ $standA3, ad_dknight_standA4 ] {ad_dk_stand();};
	game::self ().state (14.0f, G->ad_dknight_standA4);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:100
void ad_dknight_standA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA4);
	// void() ad_dknight_standA4 =[ $standA4, ad_dknight_standA5 ] {ad_dk_stand();};
	game::self ().state (15.0f, G->ad_dknight_standA5);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:101
void ad_dknight_standA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA5);
	// void() ad_dknight_standA5 =[ $standA5, ad_dknight_standA6 ] {ad_dk_stand();};
	game::self ().state (16.0f, G->ad_dknight_standA6);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:102
void ad_dknight_standA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA6);
	// void() ad_dknight_standA6 =[ $standA6, ad_dknight_standA7 ] {ad_dk_stand();};
	game::self ().state (17.0f, G->ad_dknight_standA7);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:103
void ad_dknight_standA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA7);
	// void() ad_dknight_standA7 =[ $standA7, ad_dknight_standA8 ] {ad_dk_stand();};
	game::self ().state (18.0f, G->ad_dknight_standA8);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:104
void ad_dknight_standA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA8);
	// void() ad_dknight_standA8 =[ $standA8, ad_dknight_standA9 ] {ad_dk_stand();};
	game::self ().state (19.0f, G->ad_dknight_standA9);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:105
void ad_dknight_standA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA9);
	// void() ad_dknight_standA9 =[ $standA9, ad_dknight_standA10] {ad_dk_stand();};
	game::self ().state (20.0f, G->ad_dknight_standA10);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:106
void ad_dknight_standA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA10);
	// void() ad_dknight_standA10=[ $standA10, ad_dknight_standA11] {ad_dk_stand();};
	game::self ().state (21.0f, G->ad_dknight_standA11);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:107
void ad_dknight_standA11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA11);
	// void() ad_dknight_standA11=[ $standA11, ad_dknight_standA12] {ad_dk_stand();};
	game::self ().state (22.0f, G->ad_dknight_standA12);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:108
void ad_dknight_standA12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standA12);
	// void() ad_dknight_standA12=[ $standA12, ad_dknight_stand1 ] {ad_dk_stand();};
	game::self ().state (23.0f, G->ad_dknight_stand1);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:111
void ad_dknight_standB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB1);
	// void() ad_dknight_standB1 =[ $standB1, ad_dknight_standB2 ] {ad_dk_stand();};
	game::self ().state (24.0f, G->ad_dknight_standB2);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:112
void ad_dknight_standB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB2);
	// void() ad_dknight_standB2 =[ $standB2, ad_dknight_standB3 ] {ad_dk_stand();};
	game::self ().state (25.0f, G->ad_dknight_standB3);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:113
void ad_dknight_standB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB3);
	// void() ad_dknight_standB3 =[ $standB3, ad_dknight_standB4 ] {ad_dk_stand();};
	game::self ().state (26.0f, G->ad_dknight_standB4);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:114
void ad_dknight_standB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB4);
	// void() ad_dknight_standB4 =[ $standB4, ad_dknight_standB5 ] {ad_dk_stand();};
	game::self ().state (27.0f, G->ad_dknight_standB5);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:115
void ad_dknight_standB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB5);
	// void() ad_dknight_standB5 =[ $standB5, ad_dknight_standB6 ] {ad_dk_stand();};
	game::self ().state (28.0f, G->ad_dknight_standB6);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:116
void ad_dknight_standB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB6);
	// void() ad_dknight_standB6 =[ $standB6, ad_dknight_standB7 ] {ad_dk_stand();};
	game::self ().state (29.0f, G->ad_dknight_standB7);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:117
void ad_dknight_standB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB7);
	// void() ad_dknight_standB7 =[ $standB7, ad_dknight_standB8 ] {ad_dk_stand();};
	game::self ().state (30.0f, G->ad_dknight_standB8);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:118
void ad_dknight_standB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB8);
	// void() ad_dknight_standB8 =[ $standB8, ad_dknight_standB9 ] {ad_dk_stand();};
	game::self ().state (31.0f, G->ad_dknight_standB9);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:119
void ad_dknight_standB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB9);
	// void() ad_dknight_standB9 =[ $standB9, ad_dknight_standB10] {ad_dk_stand();};
	game::self ().state (32.0f, G->ad_dknight_standB10);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:120
void ad_dknight_standB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB10);
	// void() ad_dknight_standB10=[ $standB10, ad_dknight_standB11] {ad_dk_stand();};
	game::self ().state (33.0f, G->ad_dknight_standB11);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:121
void ad_dknight_standB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB11);
	// void() ad_dknight_standB11=[ $standB11, ad_dknight_standB12] {ad_dk_stand();};
	game::self ().state (34.0f, G->ad_dknight_standB12);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:122
void ad_dknight_standB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB12);
	// void() ad_dknight_standB12=[ $standB12, ad_dknight_standB13] {ad_dk_stand();};
	game::self ().state (35.0f, G->ad_dknight_standB13);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:123
void ad_dknight_standB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB13);
	// void() ad_dknight_standB13=[ $standB13, ad_dknight_standB14] {ad_dk_stand();};
	game::self ().state (36.0f, G->ad_dknight_standB14);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:124
void ad_dknight_standB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB14);
	// void() ad_dknight_standB14=[ $standB14, ad_dknight_standB15] {ad_dk_stand();};
	game::self ().state (37.0f, G->ad_dknight_standB15);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:125
void ad_dknight_standB15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB15);
	// void() ad_dknight_standB15=[ $standB15, ad_dknight_standB16] {ad_dk_stand();};
	game::self ().state (38.0f, G->ad_dknight_standB16);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:126
void ad_dknight_standB16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB16);
	// void() ad_dknight_standB16=[ $standB16, ad_dknight_standB17] {ad_dk_stand();};
	game::self ().state (39.0f, G->ad_dknight_standB17);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:127
void ad_dknight_standB17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB17);
	// void() ad_dknight_standB17=[ $standB17, ad_dknight_standB18] {ad_dk_stand();};
	game::self ().state (40.0f, G->ad_dknight_standB18);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:128
void ad_dknight_standB18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB18);
	// void() ad_dknight_standB18=[ $standB18, ad_dknight_standB19] {ad_dk_stand();};
	game::self ().state (41.0f, G->ad_dknight_standB19);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:129
void ad_dknight_standB19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB19);
	// void() ad_dknight_standB19=[ $standB19, ad_dknight_standB20] {ad_dk_stand();};
	game::self ().state (42.0f, G->ad_dknight_standB20);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:130
void ad_dknight_standB20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB20);
	// void() ad_dknight_standB20=[ $standB20, ad_dknight_standB21] {ad_dk_stand();};
	game::self ().state (43.0f, G->ad_dknight_standB21);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:131
void ad_dknight_standB21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB21);
	// void() ad_dknight_standB21=[ $standB21, ad_dknight_standB22] {ad_dk_stand();};
	game::self ().state (44.0f, G->ad_dknight_standB22);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:132
void ad_dknight_standB22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB22);
	// void() ad_dknight_standB22=[ $standB22, ad_dknight_standB23] {ad_dk_stand();};
	game::self ().state (45.0f, G->ad_dknight_standB23);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:133
void ad_dknight_standB23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB23);
	// void() ad_dknight_standB23=[ $standB23, ad_dknight_standB24] {ad_dk_stand();};
	game::self ().state (46.0f, G->ad_dknight_standB24);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:134
void ad_dknight_standB24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standB24);
	// void() ad_dknight_standB24=[ $standB24, ad_dknight_stand1 ] {ad_dk_stand();};
	game::self ().state (47.0f, G->ad_dknight_stand1);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:137
void ad_dknight_standC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC1);
	// void() ad_dknight_standC1 =[ $standC1, ad_dknight_standC2 ] {ad_dk_stand();};
	game::self ().state (48.0f, G->ad_dknight_standC2);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:138
void ad_dknight_standC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC2);
	// void() ad_dknight_standC2 =[ $standC2, ad_dknight_standC3 ] {ad_dk_stand();};
	game::self ().state (49.0f, G->ad_dknight_standC3);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:139
void ad_dknight_standC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC3);
	// void() ad_dknight_standC3 =[ $standC3, ad_dknight_standC4 ] {ad_dk_stand();};
	game::self ().state (50.0f, G->ad_dknight_standC4);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:140
void ad_dknight_standC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC4);
	// void() ad_dknight_standC4 =[ $standC4, ad_dknight_standC5 ] {ad_dk_stand();};
	game::self ().state (51.0f, G->ad_dknight_standC5);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:141
void ad_dknight_standC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC5);
	// void() ad_dknight_standC5 =[ $standC5, ad_dknight_standC6 ] {ad_dk_stand();};
	game::self ().state (52.0f, G->ad_dknight_standC6);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:142
void ad_dknight_standC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC6);
	// void() ad_dknight_standC6 =[ $standC6, ad_dknight_standC7 ] {ad_dk_stand();};
	game::self ().state (53.0f, G->ad_dknight_standC7);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:143
void ad_dknight_standC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC7);
	// void() ad_dknight_standC7 =[ $standC7, ad_dknight_standC8 ] {ad_dk_stand();};
	game::self ().state (54.0f, G->ad_dknight_standC8);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:144
void ad_dknight_standC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC8);
	// void() ad_dknight_standC8 =[ $standC8, ad_dknight_standC9 ] {ad_dk_stand();};
	game::self ().state (55.0f, G->ad_dknight_standC9);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:145
void ad_dknight_standC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC9);
	// void() ad_dknight_standC9 =[ $standC9, ad_dknight_standC10] {ad_dk_stand();};
	game::self ().state (56.0f, G->ad_dknight_standC10);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:146
void ad_dknight_standC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC10);
	// void() ad_dknight_standC10=[ $standC10, ad_dknight_standC11] {ad_dk_stand();};
	game::self ().state (57.0f, G->ad_dknight_standC11);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:147
void ad_dknight_standC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC11);
	// void() ad_dknight_standC11=[ $standC11, ad_dknight_standC12] {ad_dk_stand();};
	game::self ().state (58.0f, G->ad_dknight_standC12);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:148
void ad_dknight_standC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC12);
	// void() ad_dknight_standC12=[ $standC12, ad_dknight_standC13] {ad_dk_stand();};
	game::self ().state (59.0f, G->ad_dknight_standC13);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:149
void ad_dknight_standC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC13);
	// void() ad_dknight_standC13=[ $standC13, ad_dknight_standC14] {ad_dk_stand();};
	game::self ().state (60.0f, G->ad_dknight_standC14);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:150
void ad_dknight_standC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC14);
	// void() ad_dknight_standC14=[ $standC14, ad_dknight_standC15] {ad_dk_stand();};
	game::self ().state (61.0f, G->ad_dknight_standC15);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:151
void ad_dknight_standC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC15);
	// void() ad_dknight_standC15=[ $standC15, ad_dknight_standC16] {ad_dk_stand();};
	game::self ().state (62.0f, G->ad_dknight_standC16);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:152
void ad_dknight_standC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC16);
	// void() ad_dknight_standC16=[ $standC16, ad_dknight_standC17] {ad_dk_stand();};
	game::self ().state (63.0f, G->ad_dknight_standC17);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:153
void ad_dknight_standC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC17);
	// void() ad_dknight_standC17=[ $standC17, ad_dknight_standC18] {ad_dk_stand();};
	game::self ().state (64.0f, G->ad_dknight_standC18);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:154
void ad_dknight_standC18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC18);
	// void() ad_dknight_standC18=[ $standC18, ad_dknight_standC19] {ad_dk_stand();};
	game::self ().state (65.0f, G->ad_dknight_standC19);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:155
void ad_dknight_standC19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC19);
	// void() ad_dknight_standC19=[ $standC19, ad_dknight_standC20] {ad_dk_stand();};
	game::self ().state (66.0f, G->ad_dknight_standC20);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:156
void ad_dknight_standC20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC20);
	// void() ad_dknight_standC20=[ $standC20, ad_dknight_standC21] {ad_dk_stand();};
	game::self ().state (67.0f, G->ad_dknight_standC21);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:157
void ad_dknight_standC21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC21);
	// void() ad_dknight_standC21=[ $standC21, ad_dknight_standC22] {ad_dk_stand();};
	game::self ().state (68.0f, G->ad_dknight_standC22);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:158
void ad_dknight_standC22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC22);
	// void() ad_dknight_standC22=[ $standC22, ad_dknight_standC23] {ad_dk_stand();};
	game::self ().state (69.0f, G->ad_dknight_standC23);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:159
void ad_dknight_standC23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC23);
	// void() ad_dknight_standC23=[ $standC23, ad_dknight_standC24] {ad_dk_stand();};
	game::self ().state (70.0f, G->ad_dknight_standC24);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:160
void ad_dknight_standC24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standC24);
	// void() ad_dknight_standC24=[ $standC24, ad_dknight_stand1 ] {ad_dk_stand();};
	game::self ().state (71.0f, G->ad_dknight_stand1);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:163
void ad_dknight_standD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD1);
	// void() ad_dknight_standD1 =[ $standD1, ad_dknight_standD2 ] {ad_dk_stand();};
	game::self ().state (72.0f, G->ad_dknight_standD2);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:164
void ad_dknight_standD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD2);
	// void() ad_dknight_standD2 =[ $standD2, ad_dknight_standD3 ] {ad_dk_stand();};
	game::self ().state (73.0f, G->ad_dknight_standD3);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:165
void ad_dknight_standD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD3);
	// void() ad_dknight_standD3 =[ $standD3, ad_dknight_standD4 ] {ad_dk_stand();};
	game::self ().state (74.0f, G->ad_dknight_standD4);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:166
void ad_dknight_standD4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD4);
	// void() ad_dknight_standD4 =[ $standD4, ad_dknight_standD5 ] {ad_dk_stand();};
	game::self ().state (75.0f, G->ad_dknight_standD5);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:167
void ad_dknight_standD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD5);
	// void() ad_dknight_standD5 =[ $standD5, ad_dknight_standD6 ] {ad_dk_stand();};
	game::self ().state (76.0f, G->ad_dknight_standD6);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:168
void ad_dknight_standD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD6);
	// void() ad_dknight_standD6 =[ $standD6, ad_dknight_standD7 ] {ad_dk_stand();};
	game::self ().state (77.0f, G->ad_dknight_standD7);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:169
void ad_dknight_standD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD7);
	// void() ad_dknight_standD7 =[ $standD7, ad_dknight_standD8 ] {ad_dk_stand();};
	game::self ().state (78.0f, G->ad_dknight_standD8);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:170
void ad_dknight_standD8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD8);
	// void() ad_dknight_standD8 =[ $standD8, ad_dknight_standD9 ] {ad_dk_stand();};
	game::self ().state (79.0f, G->ad_dknight_standD9);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:171
void ad_dknight_standD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD9);
	// void() ad_dknight_standD9 =[ $standD9, ad_dknight_standD10] {ad_dk_stand();};
	game::self ().state (80.0f, G->ad_dknight_standD10);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:172
void ad_dknight_standD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD10);
	// void() ad_dknight_standD10=[ $standD10, ad_dknight_standD11] {ad_dk_stand();};
	game::self ().state (81.0f, G->ad_dknight_standD11);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:173
void ad_dknight_standD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD11);
	// void() ad_dknight_standD11=[ $standD11, ad_dknight_standD12] {ad_dk_stand();};
	game::self ().state (82.0f, G->ad_dknight_standD12);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:174
void ad_dknight_standD12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD12);
	// void() ad_dknight_standD12=[ $standD12, ad_dknight_standD13] {ad_dk_stand();};
	game::self ().state (83.0f, G->ad_dknight_standD13);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:175
void ad_dknight_standD13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD13);
	// void() ad_dknight_standD13=[ $standD13, ad_dknight_standD14] {ad_dk_stand();};
	game::self ().state (84.0f, G->ad_dknight_standD14);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:176
void ad_dknight_standD14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD14);
	// void() ad_dknight_standD14=[ $standD14, ad_dknight_standD15] {ad_dk_stand();};
	game::self ().state (85.0f, G->ad_dknight_standD15);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:177
void ad_dknight_standD15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD15);
	// void() ad_dknight_standD15=[ $standD15, ad_dknight_standD16] {ad_dk_stand();};
	game::self ().state (86.0f, G->ad_dknight_standD16);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:178
void ad_dknight_standD16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD16);
	// void() ad_dknight_standD16=[ $standD16, ad_dknight_standD17] {ad_dk_stand();};
	game::self ().state (87.0f, G->ad_dknight_standD17);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:179
void ad_dknight_standD17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD17);
	// void() ad_dknight_standD17=[ $standD17, ad_dknight_standD18] {ad_dk_stand();};
	game::self ().state (88.0f, G->ad_dknight_standD18);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:180
void ad_dknight_standD18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD18);
	// void() ad_dknight_standD18=[ $standD18, ad_dknight_standD19] {ad_dk_stand();};
	game::self ().state (89.0f, G->ad_dknight_standD19);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:181
void ad_dknight_standD19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD19);
	// void() ad_dknight_standD19=[ $standD19, ad_dknight_standD20] {ad_dk_stand();};
	game::self ().state (90.0f, G->ad_dknight_standD20);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:182
void ad_dknight_standD20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_standD20);
	// void() ad_dknight_standD20=[ $standD20, ad_dknight_stand1 ] {ad_dk_stand();};
	game::self ().state (91.0f, G->ad_dknight_stand1);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:185
void ad_dknight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand1);
	// void() ad_dknight_stand1 =[ $stand1, ad_dknight_stand2 ] {ad_monster_idle_sound();ad_dk_stand();};
	game::self ().state (0.0f, G->ad_dknight_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:186
void ad_dknight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand2);
	// void() ad_dknight_stand2 =[ $stand2, ad_dknight_stand3 ] {ad_dk_stand();};
	game::self ().state (1.0f, G->ad_dknight_stand3);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:187
void ad_dknight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand3);
	// void() ad_dknight_stand3 =[ $stand3, ad_dknight_stand4 ] {ad_dk_stand();};
	game::self ().state (2.0f, G->ad_dknight_stand4);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:188
void ad_dknight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand4);
	// void() ad_dknight_stand4 =[ $stand4, ad_dknight_stand5 ] {ad_dk_stand();};
	game::self ().state (3.0f, G->ad_dknight_stand5);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:189
void ad_dknight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand5);
	// void() ad_dknight_stand5 =[ $stand5, ad_dknight_stand6 ] {ad_dk_stand();};
	game::self ().state (4.0f, G->ad_dknight_stand6);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:190
void ad_dknight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand6);
	// void() ad_dknight_stand6 =[ $stand6, ad_dknight_stand7 ] {ad_dk_stand();};
	game::self ().state (5.0f, G->ad_dknight_stand7);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:191
void ad_dknight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand7);
	// void() ad_dknight_stand7 =[ $stand7, ad_dknight_stand8 ] {ad_dk_stand();};
	game::self ().state (6.0f, G->ad_dknight_stand8);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:192
void ad_dknight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand8);
	// void() ad_dknight_stand8 =[ $stand8, ad_dknight_stand9 ] {ad_dk_stand();};
	game::self ().state (7.0f, G->ad_dknight_stand9);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:193
void ad_dknight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand9);
	// void() ad_dknight_stand9 =[ $stand9, ad_dknight_stand10 ] {ad_dk_stand();};
	game::self ().state (8.0f, G->ad_dknight_stand10);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:194
void ad_dknight_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand10);
	// void() ad_dknight_stand10 =[ $stand10, ad_dknight_stand11 ] {ad_dk_stand();};
	game::self ().state (9.0f, G->ad_dknight_stand11);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:195
void ad_dknight_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand11);
	// void() ad_dknight_stand11 =[ $stand11, ad_dknight_stand12 ] {ad_dk_stand();};
	game::self ().state (10.0f, G->ad_dknight_stand12);
	qc::ad_dk_stand ();
}

// ad/ad_mon_dknight.qc:196
void ad_dknight_stand12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_stand12);
	// void() ad_dknight_stand12 =[ $stand12, ad_dknight_stand1 ] {
	self.state (11.0f, G->ad_dknight_stand1);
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
			frame.loop ();
			if (!(self->lefty == self->lip))
				break;
			self.set (&qfields::lefty, qbi::rint (qbi::random () * 4.0f));
		}
		// self.lip = self.lefty;
		self.set (&qfields::lip, self->lefty);
		// if (self.lip < 1) self.think = ad_dknight_standD1;   // Scratch chin
		if (self->lip < 1.0f)
		{
			self.set (&qfields::think, G->ad_dknight_standD1);
			// };
			return;
		}
		// else if (self.lip < 2) self.think = ad_dknight_standC1; // Look at weapon
		if (self->lip < 2.0f)
		{
			self.set (&qfields::think, G->ad_dknight_standC1);
			// };
			return;
		}
		// else if (self.lip < 3) self.think = ad_dknight_standA1; // Shoulder hunch
		if (self->lip < 3.0f)
		{
			self.set (&qfields::think, G->ad_dknight_standA1);
			// };
			return;
		}
		// else self.think = ad_dknight_standB1;      // Look around
		self.set (&qfields::think, G->ad_dknight_standB1);
	}
	// };
}

// ad/ad_mon_dknight.qc:212
void ad_dk_walk (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dk_walk);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if (self.movetype != ad_MOVETYPE_STEP) self.movetype = ad_MOVETYPE_STEP;
		if (E (G->self)->movetype != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// ad_movetogoal (ad_dist);
		qc::ad_movetogoal (game::self (), ad_dist);
		// ad_dknight_ghost_particle();
		qc::ad_dknight_ghost_particle (game::self ());
		// ad_dknight_ghost_glow();
		qc::ad_dknight_ghost_glow (game::self ());
		// self.ad_enemydist = ad_range_distance(self.goalentity, ad_FALSE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->goalentity.bits ())), G->cVR_OffHand);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < 64) {
		if (!(E (G->self)->ad_enemydist < 64.0f))
		{
			return;
		}
		// if (self.goalentity.target != "") {
		if (QI (QCPP_SNE (E (E (G->self)->goalentity)->target, qstr::empty)))
		{
			// self.ad_movetarget = find(world, targetname, self.goalentity.target);
			game::self ().set (&qfields::ad_movetarget,
			                   bi::find (G->world, fld::targetname, E (E (G->self)->goalentity)->target));
			// if (self.ad_movetarget) {
			if (E (G->self)->ad_movetarget)
			{
				// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
				if (E (E (G->self)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.goalentity = self.ad_movetarget;
					game::self ().set (&qfields::goalentity, E (G->self)->ad_movetarget);
					// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
					game::self ().set (&qfields::ideal_yaw,
					                   bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
					// return;
					return;
				}
				// self.ad_th_stand();
			}
		}
		QCALLD (E (G->self)->ad_th_stand);
		// if (self.goalentity.ad_corner_event)
		if (!E (E (G->self)->goalentity)->ad_corner_event.id ())
		{
			return;
		}
		// ad_trigger_strs(self.goalentity.ad_corner_event, self);
		qc::ad_trigger_strs (Str (QI (E (E (G->self)->goalentity)->ad_corner_event.bits ())), G->self);
		// };
		return;
	}
	// else ad_ai_walk(ad_dist);
	qc::ad_ai_walk (ad_dist);
	// };
}

// ad/ad_mon_dknight.qc:247
void ad_dknight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk1);
	// void() ad_dknight_walk1 =[ $walk1,  ad_dknight_walk2 ] {self.ad_idlebusy = ad_FALSE;
	game::self ().state (92.0f, G->ad_dknight_walk2);
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// ad_monster_idle_sound(); ad_dk_walk(2);};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_dk_walk (2.0f);
}

// ad/ad_mon_dknight.qc:249
void ad_dknight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk2);
	// void() ad_dknight_walk2 =[ $walk2,  ad_dknight_walk3 ] {ad_monster_footstep(ad_FALSE);ad_dk_walk(5);};
	game::self ().state (93.0f, G->ad_dknight_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_dk_walk (5.0f);
}

// ad/ad_mon_dknight.qc:250
void ad_dknight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk3);
	// void() ad_dknight_walk3 =[ $walk3,  ad_dknight_walk4 ] {ad_dk_walk(5);};
	game::self ().state (94.0f, G->ad_dknight_walk4);
	qc::ad_dk_walk (5.0f);
}

// ad/ad_mon_dknight.qc:251
void ad_dknight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk4);
	// void() ad_dknight_walk4 =[ $walk4,  ad_dknight_walk5 ] {ad_dk_walk(4);};
	game::self ().state (95.0f, G->ad_dknight_walk5);
	qc::ad_dk_walk (4.0f);
}

// ad/ad_mon_dknight.qc:252
void ad_dknight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk5);
	// void() ad_dknight_walk5 =[ $walk5,  ad_dknight_walk6 ] {ad_dk_walk(4);};
	game::self ().state (96.0f, G->ad_dknight_walk6);
	qc::ad_dk_walk (4.0f);
}

// ad/ad_mon_dknight.qc:253
void ad_dknight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk6);
	// void() ad_dknight_walk6 =[ $walk6,  ad_dknight_walk7 ] {ad_dk_walk(2);};
	game::self ().state (97.0f, G->ad_dknight_walk7);
	qc::ad_dk_walk (2.0f);
}

// ad/ad_mon_dknight.qc:254
void ad_dknight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk7);
	// void() ad_dknight_walk7 =[ $walk7,  ad_dknight_walk8 ] {ad_dk_walk(2);};
	game::self ().state (98.0f, G->ad_dknight_walk8);
	qc::ad_dk_walk (2.0f);
}

// ad/ad_mon_dknight.qc:255
void ad_dknight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk8);
	// void() ad_dknight_walk8 =[ $walk8,  ad_dknight_walk9 ] {ad_monster_footstep(ad_FALSE); ad_dk_walk(3);};
	game::self ().state (99.0f, G->ad_dknight_walk9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_dk_walk (3.0f);
}

// ad/ad_mon_dknight.qc:256
void ad_dknight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk9);
	// void() ad_dknight_walk9 =[ $walk9,  ad_dknight_walk10 ] {ad_dk_walk(3);};
	game::self ().state (100.0f, G->ad_dknight_walk10);
	qc::ad_dk_walk (3.0f);
}

// ad/ad_mon_dknight.qc:257
void ad_dknight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk10);
	// void() ad_dknight_walk10 =[ $walk10, ad_dknight_walk11 ] {ad_dk_walk(4);};
	game::self ().state (101.0f, G->ad_dknight_walk11);
	qc::ad_dk_walk (4.0f);
}

// ad/ad_mon_dknight.qc:258
void ad_dknight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk11);
	// void() ad_dknight_walk11 =[ $walk11, ad_dknight_walk12 ] {ad_dk_walk(3);};
	game::self ().state (102.0f, G->ad_dknight_walk12);
	qc::ad_dk_walk (3.0f);
}

// ad/ad_mon_dknight.qc:259
void ad_dknight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk12);
	// void() ad_dknight_walk12 =[ $walk12, ad_dknight_walk13 ] {ad_dk_walk(4);};
	game::self ().state (103.0f, G->ad_dknight_walk13);
	qc::ad_dk_walk (4.0f);
}

// ad/ad_mon_dknight.qc:260
void ad_dknight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk13);
	// void() ad_dknight_walk13 =[ $walk13, ad_dknight_walk14 ] {ad_dk_walk(6);};
	game::self ().state (104.0f, G->ad_dknight_walk14);
	qc::ad_dk_walk (6.0f);
}

// ad/ad_mon_dknight.qc:261
void ad_dknight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_walk14);
	// void() ad_dknight_walk14 =[ $walk14, ad_dknight_walk1 ] {ad_dk_walk(2);};
	game::self ().state (105.0f, G->ad_dknight_walk1);
	qc::ad_dk_walk (2.0f);
}

// ad/ad_mon_dknight.qc:264
void ad_dknight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_run1);
	// void() ad_dknight_run1 =[ $run1, ad_dknight_run2 ] {ad_monster_idle_sound();
	game::self ().state (106.0f, G->ad_dknight_run2);
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_dknight.qc:266
void ad_dknight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_run2);
	// void() ad_dknight_run2 =[ $run2, ad_dknight_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (107.0f, G->ad_dknight_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dknight.qc:267
void ad_dknight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_run3);
	// void() ad_dknight_run3 =[ $run3, ad_dknight_run4 ] {ad_ai_run(16);};
	game::self ().state (108.0f, G->ad_dknight_run4);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dknight.qc:268
void ad_dknight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_run4);
	// void() ad_dknight_run4 =[ $run4, ad_dknight_run5 ] {ad_ai_run(14);};
	game::self ().state (109.0f, G->ad_dknight_run5);
	qc::ad_ai_run (14.0f);
}

// ad/ad_mon_dknight.qc:269
void ad_dknight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_run5);
	// void() ad_dknight_run5 =[ $run5, ad_dknight_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	game::self ().state (110.0f, G->ad_dknight_run6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (25.0f);
}

// ad/ad_mon_dknight.qc:270
void ad_dknight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_run6);
	// void() ad_dknight_run6 =[ $run6, ad_dknight_run1 ] {ad_ai_run(13);};
	game::self ().state (111.0f, G->ad_dknight_run1);
	qc::ad_ai_run (13.0f);
}

// ad/ad_mon_dknight.qc:278
void ad_dknight_char_a1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a1);
	// void() ad_dknight_char_a1 =[ $char_a1, ad_dknight_char_a2 ] {ad_ai_charge(20); ad_dknight_sword_sound();};
	self.state (194.0f, G->ad_dknight_char_a2);
	qc::ad_ai_charge (self, 20.0f);
	qc::ad_dknight_sword_sound (self);
}

// ad/ad_mon_dknight.qc:279
void ad_dknight_char_a2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a2);
	// void() ad_dknight_char_a2 =[ $char_a2, ad_dknight_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);ad_ai_melee(); };
	game::self ().state (195.0f, G->ad_dknight_char_a3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 25.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:280
void ad_dknight_char_a3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a3);
	// void() ad_dknight_char_a3 =[ $char_a3, ad_dknight_char_a4 ] {ad_ai_charge(18);ad_ai_melee(); };
	game::self ().state (196.0f, G->ad_dknight_char_a4);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:281
void ad_dknight_char_a4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a4);
	// void() ad_dknight_char_a4 =[ $char_a4, ad_dknight_char_a5 ] {ad_ai_charge(16);};
	self.state (197.0f, G->ad_dknight_char_a5);
	qc::ad_ai_charge (self, 16.0f);
}

// ad/ad_mon_dknight.qc:282
void ad_dknight_char_a5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a5);
	// void() ad_dknight_char_a5 =[ $char_a5, ad_dknight_char_a6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(14);};
	self.state (198.0f, G->ad_dknight_char_a6);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 14.0f);
}

// ad/ad_mon_dknight.qc:283
void ad_dknight_char_a6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a6);
	// void() ad_dknight_char_a6 =[ $char_a6, ad_dknight_char_a7 ] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (199.0f, G->ad_dknight_char_a7);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:284
void ad_dknight_char_a7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a7);
	// void() ad_dknight_char_a7 =[ $char_a7, ad_dknight_char_a8 ] {ad_ai_charge(21); ad_ai_melee(); ad_dknight_sword_sound();};
	game::self ().state (200.0f, G->ad_dknight_char_a8);
	qc::ad_ai_charge (game::self (), 21.0f);
	qc::ad_ai_melee ();
	qc::ad_dknight_sword_sound (game::self ());
}

// ad/ad_mon_dknight.qc:285
void ad_dknight_char_a8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a8);
	// void() ad_dknight_char_a8 =[ $char_a8, ad_dknight_char_a9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13); ad_ai_melee();};
	game::self ().state (201.0f, G->ad_dknight_char_a9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 13.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:286
void ad_dknight_char_a9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a9);
	// void() ad_dknight_char_a9 =[ $char_a9, ad_dknight_char_a10 ] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (202.0f, G->ad_dknight_char_a10);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:287
void ad_dknight_char_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a10);
	// void() ad_dknight_char_a10=[ $char_a10, ad_dknight_char_a11 ] {ad_ai_charge(20); ad_ai_melee();};
	game::self ().state (203.0f, G->ad_dknight_char_a11);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:288
void ad_dknight_char_a11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a11);
	// void() ad_dknight_char_a11=[ $char_a11, ad_dknight_char_a12 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18);};
	self.state (204.0f, G->ad_dknight_char_a12);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 18.0f);
}

// ad/ad_mon_dknight.qc:289
void ad_dknight_char_a12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_a12);
	// void() ad_dknight_char_a12=[ $char_a12, ad_dknight_run1 ] {ad_ai_charge(16);};
	self.state (205.0f, G->ad_dknight_run1);
	qc::ad_ai_charge (self, 16.0f);
}

// ad/ad_mon_dknight.qc:294
void ad_dknight_char_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_b1);
	// void() ad_dknight_char_b1 =[ $char_b1, ad_dknight_char_b2 ] {
	game::self ().state (206.0f, G->ad_dknight_char_b2);
	// ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee(); ad_dknight_sword_sound();};
	qc::ad_CheckContinueCharge ();
	qc::ad_ai_charge (game::self (), 23.0f);
	qc::ad_ai_melee ();
	qc::ad_dknight_sword_sound (game::self ());
}

// ad/ad_mon_dknight.qc:296
void ad_dknight_char_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_b2);
	// void() ad_dknight_char_b2 =[ $char_b2, ad_dknight_char_b3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(17); ad_ai_melee();};
	game::self ().state (207.0f, G->ad_dknight_char_b3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 17.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:297
void ad_dknight_char_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_b3);
	// void() ad_dknight_char_b3 =[ $char_b3, ad_dknight_char_b4 ] {ad_ai_charge(12); ad_ai_melee();};
	game::self ().state (208.0f, G->ad_dknight_char_b4);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:298
void ad_dknight_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_b4);
	// void() ad_dknight_char_b4 =[ $char_b4, ad_dknight_char_b5 ] {ad_ai_charge(22); ad_ai_melee();};
	game::self ().state (209.0f, G->ad_dknight_char_b5);
	qc::ad_ai_charge (game::self (), 22.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:299
void ad_dknight_char_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_b5);
	// void() ad_dknight_char_b5 =[ $char_b5, ad_dknight_char_b6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18); ad_ai_melee();};
	game::self ().state (210.0f, G->ad_dknight_char_b6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:300
void ad_dknight_char_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_char_b6);
	// void() ad_dknight_char_b6 =[ $char_b6, ad_dknight_char_b1 ] {ad_ai_charge(8); ad_ai_melee();};
	game::self ().state (211.0f, G->ad_dknight_char_b1);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:307
void ad_dknight_slice1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice1);
	// void() ad_dknight_slice1 =[ $slice2, ad_dknight_slice2 ] {ad_ai_charge(9);};
	self.state (113.0f, G->ad_dknight_slice2);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_dknight.qc:308
void ad_dknight_slice2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice2);
	// void() ad_dknight_slice2 =[ $slice4, ad_dknight_slice3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(6);};
	self.state (115.0f, G->ad_dknight_slice3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_dknight.qc:309
void ad_dknight_slice3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice3);
	// void() ad_dknight_slice3 =[ $slice5, ad_dknight_slice4 ] {ad_ai_charge(13);};
	self.state (116.0f, G->ad_dknight_slice4);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_dknight.qc:310
void ad_dknight_slice4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice4);
	// void() ad_dknight_slice4 =[ $slice6, ad_dknight_slice5 ] {ad_ai_charge(4); ad_dknight_sword_sound();};
	self.state (117.0f, G->ad_dknight_slice5);
	qc::ad_ai_charge (self, 4.0f);
	qc::ad_dknight_sword_sound (self);
}

// ad/ad_mon_dknight.qc:311
void ad_dknight_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice5);
	// void() ad_dknight_slice5 =[ $slice7, ad_dknight_slice6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(7); ad_ai_melee();};
	game::self ().state (118.0f, G->ad_dknight_slice6);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:312
void ad_dknight_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice6);
	// void() ad_dknight_slice6 =[ $slice8, ad_dknight_slice7 ] {ad_ai_charge(15); ad_ai_melee();};
	game::self ().state (119.0f, G->ad_dknight_slice7);
	qc::ad_ai_charge (game::self (), 15.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:313
void ad_dknight_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice7);
	// void() ad_dknight_slice7 =[ $slice9, ad_dknight_slice8 ] {ad_ai_charge(8); ad_ai_melee();};
	game::self ().state (120.0f, G->ad_dknight_slice8);
	qc::ad_ai_charge (game::self (), 8.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:314
void ad_dknight_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice8);
	// void() ad_dknight_slice8 =[ $slice10, ad_dknight_slice9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (121.0f, G->ad_dknight_slice9);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:315
void ad_dknight_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice9);
	// void() ad_dknight_slice9 =[ $slice11, ad_dknight_slice10 ] {ad_ai_melee();};
	game::self ().state (122.0f, G->ad_dknight_slice10);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:316
void ad_dknight_slice10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice10);
	// void() ad_dknight_slice10 =[ $slice13, ad_dknight_slice11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	self.state (124.0f, G->ad_dknight_slice11);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dknight.qc:317
void ad_dknight_slice11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_slice11);
	// void() ad_dknight_slice11 =[ $slice14, ad_dknight_run1 ] {ad_ai_charge(3);};
	self.state (125.0f, G->ad_dknight_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dknight.qc:324
void ad_dknight_smash1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash1);
	// void() ad_dknight_smash1 =[ $smash2, ad_dknight_smash2 ] {ad_ai_charge(1);};
	self.state (128.0f, G->ad_dknight_smash2);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dknight.qc:325
void ad_dknight_smash2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash2);
	// void() ad_dknight_smash2 =[ $smash3, ad_dknight_smash3 ] {ad_ai_charge(13);};
	self.state (129.0f, G->ad_dknight_smash3);
	qc::ad_ai_charge (self, 13.0f);
}

// ad/ad_mon_dknight.qc:326
void ad_dknight_smash3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash3);
	// void() ad_dknight_smash3 =[ $smash4, ad_dknight_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(9);};
	self.state (130.0f, G->ad_dknight_smash4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 9.0f);
}

// ad/ad_mon_dknight.qc:327
void ad_dknight_smash4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash4);
	// void() ad_dknight_smash4 =[ $smash5, ad_dknight_smash5 ] {ad_ai_charge(11);ad_dknight_sword_sound();};
	self.state (131.0f, G->ad_dknight_smash5);
	qc::ad_ai_charge (self, 11.0f);
	qc::ad_dknight_sword_sound (self);
}

// ad/ad_mon_dknight.qc:328
void ad_dknight_smash5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash5);
	// void() ad_dknight_smash5 =[ $smash6, ad_dknight_smash6 ] {ad_ai_charge(10);};
	self.state (132.0f, G->ad_dknight_smash6);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dknight.qc:329
void ad_dknight_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash6);
	// void() ad_dknight_smash6 =[ $smash7, ad_dknight_smash7 ] {ad_ai_charge(7); ad_ai_melee();};
	game::self ().state (133.0f, G->ad_dknight_smash7);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:330
void ad_dknight_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash7);
	// void() ad_dknight_smash7 =[ $smash8, ad_dknight_smash8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(12); ad_ai_melee();};
	game::self ().state (134.0f, G->ad_dknight_smash8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:331
void ad_dknight_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash8);
	// void() ad_dknight_smash8 =[ $smash9, ad_dknight_smash9 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (135.0f, G->ad_dknight_smash9);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:332
void ad_dknight_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash9);
	// void() ad_dknight_smash9 =[ $smash10, ad_dknight_smash10 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (136.0f, G->ad_dknight_smash10);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:333
void ad_dknight_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash10);
	// void() ad_dknight_smash10 =[ $smash12, ad_dknight_smash11 ] {ad_ai_charge(0);ad_ai_melee();};
	game::self ().state (138.0f, G->ad_dknight_smash11);
	qc::ad_ai_charge (game::self (), 0.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:334
void ad_dknight_smash11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_smash11);
	// void() ad_dknight_smash11 =[ $smash13, ad_dknight_run1 ] {ad_ai_charge(0);};
	self.state (139.0f, G->ad_dknight_run1);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dknight.qc:340
void ad_dknight_watk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk1);
	// void() ad_dknight_watk1 =[ $w_attack1, ad_dknight_watk2 ] {ad_ai_charge(2);};
	self.state (142.0f, G->ad_dknight_watk2);
	qc::ad_ai_charge (self, 2.0f);
}

// ad/ad_mon_dknight.qc:341
void ad_dknight_watk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk2);
	// void() ad_dknight_watk2 =[ $w_attack2, ad_dknight_watk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	self.state (143.0f, G->ad_dknight_watk3);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dknight.qc:342
void ad_dknight_watk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk3);
	// void() ad_dknight_watk3 =[ $w_attack3, ad_dknight_watk4 ] {ad_ai_charge(0);};
	self.state (144.0f, G->ad_dknight_watk4);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dknight.qc:343
void ad_dknight_watk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk4);
	// void() ad_dknight_watk4 =[ $w_attack4, ad_dknight_watk5 ] {ad_ai_charge(0); ad_dknight_sword_sound();};
	self.state (145.0f, G->ad_dknight_watk5);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dknight_sword_sound (self);
}

// ad/ad_mon_dknight.qc:344
void ad_dknight_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk5);
	// void() ad_dknight_watk5 =[ $w_attack5, ad_dknight_watk6 ] {ad_ai_melee();};
	game::self ().state (146.0f, G->ad_dknight_watk6);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:345
void ad_dknight_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk6);
	// void() ad_dknight_watk6 =[ $w_attack6, ad_dknight_watk7 ] {ad_ai_melee();};
	game::self ().state (147.0f, G->ad_dknight_watk7);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:346
void ad_dknight_watk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk7);
	// void() ad_dknight_watk7 =[ $w_attack7, ad_dknight_watk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1);};
	self.state (148.0f, G->ad_dknight_watk8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dknight.qc:347
void ad_dknight_watk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk8);
	// void() ad_dknight_watk8 =[ $w_attack8, ad_dknight_watk9 ] {ad_ai_charge(4);};
	self.state (149.0f, G->ad_dknight_watk9);
	qc::ad_ai_charge (self, 4.0f);
}

// ad/ad_mon_dknight.qc:348
void ad_dknight_watk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk9);
	// void() ad_dknight_watk9 =[ $w_attack9, ad_dknight_watk10 ] {ad_ai_charge(5);};
	self.state (150.0f, G->ad_dknight_watk10);
	qc::ad_ai_charge (self, 5.0f);
}

// ad/ad_mon_dknight.qc:349
void ad_dknight_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk10);
	// void() ad_dknight_watk10 =[ $w_attack10, ad_dknight_watk11 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (151.0f, G->ad_dknight_watk11);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:350
void ad_dknight_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk11);
	// void() ad_dknight_watk11 =[ $w_attack11, ad_dknight_watk12 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (152.0f, G->ad_dknight_watk12);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:351
void ad_dknight_watk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk12);
	// void() ad_dknight_watk12 =[ $w_attack12, ad_dknight_watk13 ] {ad_ai_charge(2); ad_ai_melee();};
	game::self ().state (153.0f, G->ad_dknight_watk13);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:352
void ad_dknight_watk13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk13);
	// void() ad_dknight_watk13 =[ $w_attack13, ad_dknight_watk14 ] {ad_ai_charge(0);};
	self.state (154.0f, G->ad_dknight_watk14);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dknight.qc:353
void ad_dknight_watk14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk14);
	// void() ad_dknight_watk14 =[ $w_attack14, ad_dknight_watk15 ] {ad_ai_charge(0);};
	self.state (155.0f, G->ad_dknight_watk15);
	qc::ad_ai_charge (self, 0.0f);
}

// ad/ad_mon_dknight.qc:354
void ad_dknight_watk15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk15);
	// void() ad_dknight_watk15 =[ $w_attack15, ad_dknight_watk16 ] {ad_ai_charge(0); ad_dknight_sword_sound();};
	self.state (156.0f, G->ad_dknight_watk16);
	qc::ad_ai_charge (self, 0.0f);
	qc::ad_dknight_sword_sound (self);
}

// ad/ad_mon_dknight.qc:355
void ad_dknight_watk16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk16);
	// void() ad_dknight_watk16 =[ $w_attack16, ad_dknight_watk17 ] {ad_ai_charge(1);};
	self.state (157.0f, G->ad_dknight_watk17);
	qc::ad_ai_charge (self, 1.0f);
}

// ad/ad_mon_dknight.qc:356
void ad_dknight_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk17);
	// void() ad_dknight_watk17 =[ $w_attack17, ad_dknight_watk18 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	game::self ().state (158.0f, G->ad_dknight_watk18);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:357
void ad_dknight_watk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk18);
	// void() ad_dknight_watk18 =[ $w_attack18, ad_dknight_watk19 ] {ad_ai_charge(3); ad_ai_melee();};
	game::self ().state (159.0f, G->ad_dknight_watk19);
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:358
void ad_dknight_watk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk19);
	// void() ad_dknight_watk19 =[ $w_attack19, ad_dknight_watk20 ] {ad_ai_charge(4); ad_ai_melee();};
	game::self ().state (160.0f, G->ad_dknight_watk20);
	qc::ad_ai_charge (game::self (), 4.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:359
void ad_dknight_watk20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk20);
	// void() ad_dknight_watk20 =[ $w_attack20, ad_dknight_watk21 ] {ad_ai_charge(6);};
	self.state (161.0f, G->ad_dknight_watk21);
	qc::ad_ai_charge (self, 6.0f);
}

// ad/ad_mon_dknight.qc:360
void ad_dknight_watk21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk21);
	// void() ad_dknight_watk21 =[ $w_attack21, ad_dknight_watk22 ] {ad_ai_charge(7);};
	self.state (162.0f, G->ad_dknight_watk22);
	qc::ad_ai_charge (self, 7.0f);
}

// ad/ad_mon_dknight.qc:361
void ad_dknight_watk22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_watk22);
	// void() ad_dknight_watk22 =[ $w_attack22, ad_dknight_run1 ] {ad_ai_charge(3);};
	self.state (163.0f, G->ad_dknight_run1);
	qc::ad_ai_charge (self, 3.0f);
}

// ad/ad_mon_dknight.qc:371
void ad_dknight_melee (Ent self)
{
	const FnFrame frame (fnum::ad_dknight_melee);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dknight_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		qc::ad_dknight_slice1 (self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_dknight_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		qc::ad_dknight_smash1 (self);
		// };
		return;
	}
	// ad_dknight_watk1 ();
	qc::ad_dknight_watk1 (self);
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_dknight.qc:386
void ad_dknight_magicc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc1);
	// void() ad_dknight_magicc1 =[ $magicc2, ad_dknight_magicc2 ] {ad_ai_face();};
	self.state (165.0f, G->ad_dknight_magicc2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dknight.qc:387
void ad_dknight_magicc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc2);
	// void() ad_dknight_magicc2 =[ $magicc3, ad_dknight_magicc3 ] {ad_ai_face();};
	self.state (166.0f, G->ad_dknight_magicc3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dknight.qc:388
void ad_dknight_magicc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc3);
	// void() ad_dknight_magicc3 =[ $magicc4, ad_dknight_magicc4 ] {ad_ai_face();};
	self.state (167.0f, G->ad_dknight_magicc4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dknight.qc:389
void ad_dknight_magicc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc4);
	// void() ad_dknight_magicc4 =[ $magicc5, ad_dknight_magicc5 ] {ad_ai_face();};
	self.state (168.0f, G->ad_dknight_magicc5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dknight.qc:390
void ad_dknight_magicc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc5);
	// void() ad_dknight_magicc5 =[ $magicc6, ad_dknight_magicc6 ] {ad_ai_face();};
	self.state (169.0f, G->ad_dknight_magicc6);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dknight.qc:391
void ad_dknight_magicc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc6);
	bool t0;
	// void() ad_dknight_magicc6 =[ $magicc7, ad_dknight_magicc7 ] {
	self.state (170.0f, G->ad_dknight_magicc7);
	// if (VR_AimCone_Wait(ad_dknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
}

// ad/ad_mon_dknight.qc:394
void ad_dknight_magicc7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc7);
	// void() ad_dknight_magicc7 =[ $magicc8, ad_dknight_magicc8 ] {ad_hknight_shot(-1);};
	self.state (171.0f, G->ad_dknight_magicc8);
	qc::ad_hknight_shot (self, -1.0f);
}

// ad/ad_mon_dknight.qc:395
void ad_dknight_magicc8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc8);
	// void() ad_dknight_magicc8 =[ $magicc9, ad_dknight_magicc9 ] {ad_hknight_shot(0);};
	self.state (172.0f, G->ad_dknight_magicc9);
	qc::ad_hknight_shot (self, 0.0f);
}

// ad/ad_mon_dknight.qc:396
void ad_dknight_magicc9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc9);
	// void() ad_dknight_magicc9 =[ $magicc11, ad_dknight_magicc10] {ad_hknight_shot(1);};
	self.state (174.0f, G->ad_dknight_magicc10);
	qc::ad_hknight_shot (self, 1.0f);
}

// ad/ad_mon_dknight.qc:397
void ad_dknight_magicc10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc10);
	// void() ad_dknight_magicc10 =[ $magicc12, ad_dknight_magicc11] {ad_hknight_shot(2);};
	self.state (175.0f, G->ad_dknight_magicc11);
	qc::ad_hknight_shot (self, 2.0f);
}

// ad/ad_mon_dknight.qc:398
void ad_dknight_magicc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_magicc11);
	// void() ad_dknight_magicc11 =[ $magicc13, ad_dknight_run1] {ad_hknight_shot(3);};
	self.state (176.0f, G->ad_dknight_run1);
	qc::ad_hknight_shot (self, 3.0f);
}

// ad/ad_mon_dknight.qc:401
void ad_dknight_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painA1);
	// void() ad_dknight_painA1 =[ $painA1,  ad_dknight_painA2 ] {};
	game::self ().state (178.0f, G->ad_dknight_painA2);
}

// ad/ad_mon_dknight.qc:402
void ad_dknight_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painA2);
	// void() ad_dknight_painA2 =[ $painA2,  ad_dknight_painA3 ] {};
	game::self ().state (179.0f, G->ad_dknight_painA3);
}

// ad/ad_mon_dknight.qc:403
void ad_dknight_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painA3);
	// void() ad_dknight_painA3 =[ $painA3,  ad_dknight_painA4 ] {};
	game::self ().state (180.0f, G->ad_dknight_painA4);
}

// ad/ad_mon_dknight.qc:404
void ad_dknight_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painA4);
	// void() ad_dknight_painA4 =[ $painA4,  ad_dknight_painA5 ] {};
	game::self ().state (181.0f, G->ad_dknight_painA5);
}

// ad/ad_mon_dknight.qc:405
void ad_dknight_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painA5);
	// void() ad_dknight_painA5 =[ $painA5,  ad_dknight_run1 ] {};
	game::self ().state (182.0f, G->ad_dknight_run1);
}

// ad/ad_mon_dknight.qc:408
void ad_dknight_painD1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD1);
	// void() ad_dknight_painD1 =[ $painD1,  ad_dknight_painD2 ] {};
	game::self ().state (183.0f, G->ad_dknight_painD2);
}

// ad/ad_mon_dknight.qc:409
void ad_dknight_painD2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD2);
	// void() ad_dknight_painD2 =[ $painD2,  ad_dknight_painD3 ] {};
	game::self ().state (184.0f, G->ad_dknight_painD3);
}

// ad/ad_mon_dknight.qc:410
void ad_dknight_painD3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD3);
	// void() ad_dknight_painD3 =[ $painD3,  ad_dknight_painD4 ] {};
	game::self ().state (185.0f, G->ad_dknight_painD4);
}

// ad/ad_mon_dknight.qc:411
void ad_dknight_painD4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD4);
	// void() ad_dknight_painD4 =[ $painD4,  ad_dknight_painD5 ] {ad_monster_footstep(ad_FALSE); };
	self.state (186.0f, G->ad_dknight_painD5);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dknight.qc:412
void ad_dknight_painD5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD5);
	// void() ad_dknight_painD5 =[ $painD5,  ad_dknight_painD6 ] {};
	game::self ().state (187.0f, G->ad_dknight_painD6);
}

// ad/ad_mon_dknight.qc:413
void ad_dknight_painD6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD6);
	// void() ad_dknight_painD6 =[ $painD6,  ad_dknight_painD7 ] {};
	game::self ().state (188.0f, G->ad_dknight_painD7);
}

// ad/ad_mon_dknight.qc:414
void ad_dknight_painD7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD7);
	// void() ad_dknight_painD7 =[ $painD7,  ad_dknight_painD8 ] {};
	game::self ().state (189.0f, G->ad_dknight_painD8);
}

// ad/ad_mon_dknight.qc:415
void ad_dknight_painD8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD8);
	// void() ad_dknight_painD8 =[ $painD8,  ad_dknight_painD9 ] {ad_monster_footstep(ad_FALSE); };
	self.state (190.0f, G->ad_dknight_painD9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dknight.qc:416
void ad_dknight_painD9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD9);
	// void() ad_dknight_painD9 =[ $painD9,  ad_dknight_painD10 ] {};
	game::self ().state (191.0f, G->ad_dknight_painD10);
}

// ad/ad_mon_dknight.qc:417
void ad_dknight_painD10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD10);
	// void() ad_dknight_painD10 =[ $painD10,  ad_dknight_painD11 ] {};
	game::self ().state (192.0f, G->ad_dknight_painD11);
}

// ad/ad_mon_dknight.qc:418
void ad_dknight_painD11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_painD11);
	// void() ad_dknight_painD11 =[ $painD11,  ad_dknight_run1 ] {};
	game::self ().state (193.0f, G->ad_dknight_run1);
}

// ad/ad_mon_dknight.qc:422
void ad_dknight_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_pain);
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
			// if (random() < 0.85) ad_dknight_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				qc::ad_dknight_painA1 ();
				// else {
				return;
			}
			// ad_dknight_painD1 ();    // Cool stumble, hand over mouth
			qc::ad_dknight_painD1 ();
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
			// ad_dknight_painD1 ();
			qc::ad_dknight_painD1 ();
		}
		// };
	}
}

// ad/ad_mon_dknight.qc:449
void ad_dknight_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die1);
	// void() ad_dknight_die1 =[ $death1, ad_dknight_die2 ] {ad_ai_forward(10);};
	self.state (212.0f, G->ad_dknight_die2);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dknight.qc:450
void ad_dknight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die2);
	// void() ad_dknight_die2 =[ $death2, ad_dknight_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	game::self ().state (213.0f, G->ad_dknight_die3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 8.0f);
}

// ad/ad_mon_dknight.qc:451
void ad_dknight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die3);
	// void() ad_dknight_die3 =[ $death3, ad_dknight_die4 ] {ad_monster_check_gib();
	game::self ().state (214.0f, G->ad_dknight_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dknight.qc:453
void ad_dknight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die4);
	// void() ad_dknight_die4 =[ $death4, ad_dknight_die5 ] {};
	game::self ().state (215.0f, G->ad_dknight_die5);
}

// ad/ad_mon_dknight.qc:454
void ad_dknight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die5);
	// void() ad_dknight_die5 =[ $death5, ad_dknight_die6 ] {};
	game::self ().state (216.0f, G->ad_dknight_die6);
}

// ad/ad_mon_dknight.qc:455
void ad_dknight_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die6);
	// void() ad_dknight_die6 =[ $death6, ad_dknight_die7 ] {
	self.state (217.0f, G->ad_dknight_die7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
}

// ad/ad_mon_dknight.qc:457
void ad_dknight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die7);
	// void() ad_dknight_die7 =[ $death7, ad_dknight_die8 ] {};
	game::self ().state (218.0f, G->ad_dknight_die8);
}

// ad/ad_mon_dknight.qc:458
void ad_dknight_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die8);
	// void() ad_dknight_die8 =[ $death8, ad_dknight_die9 ] {ad_ai_forward(10);};
	self.state (219.0f, G->ad_dknight_die9);
	qc::ad_ai_forward (self, 10.0f);
}

// ad/ad_mon_dknight.qc:459
void ad_dknight_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die9);
	// void() ad_dknight_die9 =[ $death9, ad_dknight_die10 ] {ad_ai_forward(11);};
	self.state (220.0f, G->ad_dknight_die10);
	qc::ad_ai_forward (self, 11.0f);
}

// ad/ad_mon_dknight.qc:460
void ad_dknight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die10);
	// void() ad_dknight_die10 =[ $death10, ad_dknight_die11 ] {};
	game::self ().state (221.0f, G->ad_dknight_die11);
}

// ad/ad_mon_dknight.qc:461
void ad_dknight_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die11);
	// void() ad_dknight_die11 =[ $death11, ad_dknight_die12 ] {ad_monster_death_postcheck();};
	self.state (222.0f, G->ad_dknight_die12);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dknight.qc:462
void ad_dknight_die12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die12);
	// void() ad_dknight_die12 =[ $death12, ad_dknight_die12 ] {ad_monster_deadbody_check();};
	self.state (223.0f, G->ad_dknight_die12);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dknight.qc:465
void ad_dknight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb1);
	// void() ad_dknight_dieb1 =[ $deathb1, ad_dknight_dieb2 ] {};
	game::self ().state (224.0f, G->ad_dknight_dieb2);
}

// ad/ad_mon_dknight.qc:466
void ad_dknight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb2);
	// void() ad_dknight_dieb2 =[ $deathb2, ad_dknight_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (225.0f, G->ad_dknight_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dknight.qc:467
void ad_dknight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb3);
	// void() ad_dknight_dieb3 =[ $deathb3, ad_dknight_dieb4 ] {ad_monster_check_gib();
	game::self ().state (226.0f, G->ad_dknight_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dknight.qc:469
void ad_dknight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb4);
	// void() ad_dknight_dieb4 =[ $deathb4, ad_dknight_dieb5 ] {};
	game::self ().state (227.0f, G->ad_dknight_dieb5);
}

// ad/ad_mon_dknight.qc:470
void ad_dknight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb5);
	// void() ad_dknight_dieb5 =[ $deathb5, ad_dknight_dieb6 ] {};
	game::self ().state (228.0f, G->ad_dknight_dieb6);
}

// ad/ad_mon_dknight.qc:471
void ad_dknight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb6);
	// void() ad_dknight_dieb6 =[ $deathb6, ad_dknight_dieb7 ] {};
	game::self ().state (229.0f, G->ad_dknight_dieb7);
}

// ad/ad_mon_dknight.qc:472
void ad_dknight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb7);
	// void() ad_dknight_dieb7 =[ $deathb7, ad_dknight_dieb8 ] {};
	game::self ().state (230.0f, G->ad_dknight_dieb8);
}

// ad/ad_mon_dknight.qc:473
void ad_dknight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb8);
	// void() ad_dknight_dieb8 =[ $deathb8, ad_dknight_dieb9 ] {};
	game::self ().state (231.0f, G->ad_dknight_dieb9);
}

// ad/ad_mon_dknight.qc:474
void ad_dknight_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb9);
	// void() ad_dknight_dieb9 =[ $deathb9, ad_dknight_dieb10 ] {
	self.state (232.0f, G->ad_dknight_dieb10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_);
}

// ad/ad_mon_dknight.qc:476
void ad_dknight_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb10);
	// void() ad_dknight_dieb10 =[ $deathb10, ad_dknight_dieb11 ] {};
	game::self ().state (233.0f, G->ad_dknight_dieb11);
}

// ad/ad_mon_dknight.qc:477
void ad_dknight_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb11);
	// void() ad_dknight_dieb11 =[ $deathb11, ad_dknight_dieb12 ] {};
	game::self ().state (234.0f, G->ad_dknight_dieb12);
}

// ad/ad_mon_dknight.qc:478
void ad_dknight_dieb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb12);
	// void() ad_dknight_dieb12 =[ $deathb12, ad_dknight_dieb13 ] {};
	game::self ().state (235.0f, G->ad_dknight_dieb13);
}

// ad/ad_mon_dknight.qc:479
void ad_dknight_dieb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb13);
	// void() ad_dknight_dieb13 =[ $deathb13, ad_dknight_dieb14 ] {};
	game::self ().state (236.0f, G->ad_dknight_dieb14);
}

// ad/ad_mon_dknight.qc:480
void ad_dknight_dieb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb14);
	// void() ad_dknight_dieb14 =[ $deathb14, ad_dknight_dieb15 ] {};
	game::self ().state (237.0f, G->ad_dknight_dieb15);
}

// ad/ad_mon_dknight.qc:481
void ad_dknight_dieb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb15);
	// void() ad_dknight_dieb15 =[ $deathb15, ad_dknight_dieb16 ] {};
	game::self ().state (238.0f, G->ad_dknight_dieb16);
}

// ad/ad_mon_dknight.qc:482
void ad_dknight_dieb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb16);
	// void() ad_dknight_dieb16 =[ $deathb16, ad_dknight_dieb17 ] {};
	game::self ().state (239.0f, G->ad_dknight_dieb17);
}

// ad/ad_mon_dknight.qc:483
void ad_dknight_dieb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb17);
	// void() ad_dknight_dieb17 =[ $deathb17, ad_dknight_dieb18 ] {};
	game::self ().state (240.0f, G->ad_dknight_dieb18);
}

// ad/ad_mon_dknight.qc:484
void ad_dknight_dieb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb18);
	// void() ad_dknight_dieb18 =[ $deathb18, ad_dknight_dieb19 ] {};
	game::self ().state (241.0f, G->ad_dknight_dieb19);
}

// ad/ad_mon_dknight.qc:485
void ad_dknight_dieb19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb19);
	// void() ad_dknight_dieb19 =[ $deathb19, ad_dknight_dieb20 ] {ad_monster_death_postcheck();};
	self.state (242.0f, G->ad_dknight_dieb20);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dknight.qc:486
void ad_dknight_dieb20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_dieb20);
	// void() ad_dknight_dieb20 =[ $deathb20, ad_dknight_dieb20 ] {ad_monster_deadbody_check();};
	self.state (243.0f, G->ad_dknight_dieb20);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dknight.qc:490
void ad_dknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dknight_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dknight_die1 (game::self ());
			// };
			return;
		}
		// else ad_dknight_dieb1 ();
		qc::ad_dknight_dieb1 ();
	}
	// };
}

// ad/ad_mon_dknight.qc:506
void ad_dknight_ghostnull ()
{
	const FnFrame frame (fnum::ad_dknight_ghostnull);
	// void() ad_dknight_ghostnull = {};
}

// ad/ad_mon_dknight.qc:509
void ad_dknight_ghost_glow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_ghost_glow);
	int t0;
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.frame = self.frame;
		self->ad_attachment.set (&qfields::frame, self->frame);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// if (random() < 0.5) self.ad_attachment.alpha = 0.02;
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			self->ad_attachment.set (&qfields::alpha, 0.0199999996f);
			// else self.ad_attachment.alpha = 0.05;
		}
		else
		{
			self->ad_attachment.set (&qfields::alpha, 0.0500000007f);
			// self.ad_attachment.angles = self.angles;
		}
		self->ad_attachment.set (&qfields::angles, self->angles);
		// self.ad_attachment.velocity = self.velocity;
		self->ad_attachment.set (&qfields::velocity, self->velocity);
	}
	// };
}

// ad/ad_mon_dknight.qc:521
void ad_dknight_ghost_particle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_ghost_particle);
	float t0;
	int t1;
	// self.alpha = 0.5 + (0.1*random());
	t0 = 0.100000001f * qbi::random ();
	self.set (&qfields::alpha, 0.5f + t0);
	// self.pos1 = '0 0 0';
	self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.pos1_x = ad_crandom()*16;
	t0 = qc::ad_crandom () * 16.0f;
	QSETF (self, fld::pos1, 559322, t0);
	// self.pos1_y = ad_crandom()*16;
	t0 = qc::ad_crandom () * 16.0f;
	QSETF (self, fld::pos1_y, 559326, t0);
	// self.pos1_z = ad_crandom()*24;
	t0 = qc::ad_crandom () * 24.0f;
	QSETF (self, fld::pos1_z, 559330, t0);
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// ad_particle_explode(self.origin+self.pos1, 2, 1, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_LOSTUP);
		qc::ad_particle_explode (self, self->origin + self->pos1, 2.0f, 1.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// if (self.ad_idletimer < time) {
	if (self->ad_idletimer < G->time)
	{
		// self.ad_idletimer = time + 7 + (random() * 3);
		t0 = G->time + 7.0f;
		t1 = QI (qbi::random () * 3.0f);
		t0 = t0 + QF (t1);
		self.set (&qfields::ad_idletimer, t0);
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// if (self.lefty) sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
		if (self->lefty != 0.0f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_idle_sound, 1.0f, G->TRUE_);
			// };
			return;
		}
		// else sound (self, ad_CHAN_VOICE, self.ad_idle_sound2, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_idle_sound2, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_dknight.qc:539
void ad_dknight_ghost_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_ghost_use);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.ad_estate == ad_ESTATE_ON && self.ad_target2 != "") {
	t0 = E (G->self)->ad_estate == G->TRUE_;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// self.target = self.ad_target2;
		game::self ().set (&qfields::target, E (G->self)->ad_target2);
		// self.ad_target2 = "";
		game::self ().set (&qfields::ad_target2, qstr::empty);
		// self.ad_estate = ad_ESTATE_OFF;
		game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	}
	// self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}

// ad/ad_mon_dknight.qc:552
void ad_dknight_ghost_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_ghost_fade);
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.alpha = self.alpha - ad_FADEMODEL_TIME;
	self.set (&qfields::alpha, self->alpha - G->ad_FADEMODEL_TIME);
	// if (self.alpha <= 0) setmodel (self, "");
	if (self->alpha <= 0.0f)
	{
		bi::setmodel (self, qstr::empty);
		// };
		return;
	}
	// else self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
}

// ad/ad_mon_dknight.qc:560
void ad_dknight_ghost_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_ghost_off);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// ad_particle_explode(self.origin+'0 0 -20', 75, 2, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode (self,
	                         self->origin + glm::vec3 (0.0f, 0.0f, -20.0f),
	                         75.0f,
	                         2.0f,
	                         G->FL_MONSTER_,
	                         G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// self.flags = self.effects = 0;  // Always reset
	self.set (&qfields::effects, 0.0f);
	self.set (&qfields::flags, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	self.set (&qfields::takedamage, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Stationary
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;    // no world interaction
	self.set (&qfields::solid, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);  // No size, no impact
	bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0'; // Reset velocity
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE; // Stationary
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;   // no world interaction
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// setmodel(self.ad_attachment,"");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.velocity = '0 0 0';
		self->ad_attachment.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// self.think = ad_dknight_ghost_fade;
	self.set (&qfields::think, G->ad_dknight_ghost_fade);
	// self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// }
}

// ad/ad_mon_dknight.qc:584
void ad_dknight_ghost_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_ghost_on);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E (G->self)->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_ON;
	game::self ().set (&qfields::ad_estate, G->TRUE_);
	// ad_particle_explode(self.origin, 30, 2, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode (game::self (),
	                         E (G->self)->origin,
	                         30.0f,
	                         2.0f,
	                         G->QVR_VRBITS0_OFFHAND_RELOADING_,
	                         G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.flags = self.effects = 0;  // Always reset
	game::self ().set (&qfields::effects, 0.0f);
	game::self ().set (&qfields::flags, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Regular walking
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;    // no world interaction
	game::self ().set (&qfields::solid, 0.0f);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (G->self, E (G->self)->mdl);
	// if (self.ad_exactskin) self.skin = self.ad_exactskin;
	if (E (G->self)->ad_exactskin != 0.0f)
	{
		game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	}
	// if (ad_CheckZeroVector(self.ad_bbmins)) ad_monster_bbox();
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f;
	if (QI (t0))
	{
		qc::ad_monster_bbox (game::self ());
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	// self.velocity = self.avelocity = '0 0 0'; // Reset velocity
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (!self.ad_attachment) self.ad_attachment = spawn();
	if (!E (G->self)->ad_attachment)
	{
		game::self ().set (&qfields::ad_attachment, bi::spawn ());
	}
	// self.ad_attachment.movetype = ad_MOVETYPE_NOCLIP; // No movement
	Ent (E (G->self)->ad_attachment).set (&qfields::movetype, G->FL_CLIENT_);
	// self.ad_attachment.solid = ad_SOLID_NOT;   // no world interaction
	Ent (E (G->self)->ad_attachment).set (&qfields::solid, 0.0f);
	// setmodel(self.ad_attachment, self.ad_headmdl);
	bi::setmodel (E (G->self)->ad_attachment, E (G->self)->ad_headmdl);
	// setsize(self.ad_attachment,ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (E (G->self)->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(self.ad_attachment, self.origin);
	bi::setorigin (E (G->self)->ad_attachment, E (G->self)->origin);
	// if (self.target != "") {
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		// self.ad_movetarget = find(world, targetname, self.target);
		game::self ().set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (G->self)->target));
		// if (self.ad_movetarget) {
		if (E (G->self)->ad_movetarget)
		{
			// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
			if (E (E (G->self)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.goalentity = self.ad_movetarget;
				game::self ().set (&qfields::goalentity, E (G->self)->ad_movetarget);
				// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
				game::self ().set (&qfields::ideal_yaw,
				                   bi::vectoyaw (E (E (G->self)->goalentity)->origin - E (G->self)->origin));
				// self.ad_th_walk();
				QCALLD (E (G->self)->ad_th_walk);
				// return;
				return;
			}
			// self.ad_movetarget = self.goalentity = world;
		}
	}
	game::self ().set (&qfields::goalentity, G->world);
	game::self ().set (&qfields::ad_movetarget, G->world);
	// self.ad_th_stand();
	QCALLD (E (G->self)->ad_th_stand);
	// }
}

// ad/ad_mon_dknight.qc:627
void ad_dknight_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_sword_sound);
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

// ad/ad_mon_dknight.qc:639
void ad_monster_dknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dknight);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dknight.mdl";   // New Hell Knight
	self.set (&qfields::mdl, qstr::progs_mon_dknight_mdl);
	// self.ad_headmdl = "progs/h_dknight.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_dknight_mdl);
	// self.ad_gib1mdl = "progs/w_dknightsword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_dknightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_HKN);
	bi::precache_model (Str (G->ad_MODEL_PROJ_HKN));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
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
	// self.ad_idle_sound = "hknight/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::hknight_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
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
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_HKNGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_HKNGRN));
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
	// if (self.health < 1) self.health = 250;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 250.0f);
	}
	// self.ad_gibhealth = -40;
	self.set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;
	self.set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_pain_timeout = 1.5;   // Higher than a knight
	self.set (&qfields::ad_pain_timeout, 1.5f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_deathstring = " was cleaved by a Death Knight\n";
	self.set (&qfields::ad_deathstring, qstr::was_cleaved_by_a_death_knight);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_meleeattack = rint(random()*3);
	self.set (&qfields::ad_meleeattack, qbi::rint (qbi::random () * 3.0f));
	// self.ad_classtype = ad_CT_MONDKNIGHT;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDKNIGHT);
	// self.ad_classgroup = ad_CG_DKNIGHT;
	self.set (&qfields::ad_classgroup, G->ad_CG_DKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_GHOST_ONLY) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.ad_headmdl = "progs/mon_dknight_glow.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_mon_dknight_glow_mdl);
		// precache_model (self.ad_headmdl);
		bi::precache_model (self->ad_headmdl);
		// self.ad_idle_sound = "dknight/ghost_idle1.wav";
		self.set (&qfields::ad_idle_sound, qstr::dknight_ghost_idle1_wav);
		// self.ad_idle_sound2 = "dknight/ghost_idle2.wav";
		self.set (&qfields::ad_idle_sound2, qstr::dknight_ghost_idle2_wav);
		// precache_sound (self.ad_idle_sound);
		bi::precache_sound (self->ad_idle_sound);
		// precache_sound (self.ad_idle_sound2);
		bi::precache_sound (self->ad_idle_sound2);
		// self.ad_steptype = ad_FS_FLYING;
		self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
		// self.ad_exactskin = 2;
		self.set (&qfields::ad_exactskin, 2.0f);
		// self.alpha = 0.1;
		self.set (&qfields::alpha, 0.100000001f);
		// self.ad_nomonstercount = ad_TRUE;
		self.set (&qfields::ad_nomonstercount, G->TRUE_);
		// self.ad_gibhealth = ad_MON_NEVERGIB;
		self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
		// self.health = ad_LARGE_TIMER;
		self.set (&qfields::health, G->ad_LARGE_TIMER);
		// self.yaw_speed = 20;
		self.set (&qfields::yaw_speed, 20.0f);
		// self.ad_th_stand = ad_dknight_stand1;
		self.set (&qfields::ad_th_stand, G->ad_dknight_stand1);
		// self.ad_th_walk = ad_dknight_walk1;
		self.set (&qfields::ad_th_walk, G->ad_dknight_walk1);
		// self.ad_th_run = ad_dknight_walk1;
		self.set (&qfields::ad_th_run, G->ad_dknight_walk1);
		// if (self.targetname != "") self.use = ad_entity_state_use;
		if (QI (QCPP_SNE (self->targetname, qstr::empty)))
		{
			self.set (&qfields::use, G->ad_entity_state_use);
		}
		// self.ad_estate_on = ad_dknight_ghost_on;
		self.set (&qfields::ad_estate_on, G->ad_dknight_ghost_on);
		// self.ad_estate_off = ad_dknight_ghost_off;
		self.set (&qfields::ad_estate_off, G->ad_dknight_ghost_off);
		// self.ad_estate_use = ad_dknight_ghost_use;
		self.set (&qfields::ad_estate_use, G->ad_dknight_ghost_use);
		// self.ad_estate = ad_ESTATE_OFF;
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// self.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
		self.set (&qfields::takedamage, 0.0f);
		// self.movetype = ad_MOVETYPE_NONE;  // Stationary
		self.set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_NOT;    // no world interaction
		self.set (&qfields::solid, 0.0f);
		// setmodel (self, "");    // invisible
		bi::setmodel (G->self, qstr::empty);
		// };
		return;
	}
	// self.ad_th_stand = ad_dknight_stand1;
	self.set (&qfields::ad_th_stand, G->ad_dknight_stand1);
	// self.ad_th_walk = ad_dknight_walk1;
	self.set (&qfields::ad_th_walk, G->ad_dknight_walk1);
	// self.ad_th_run = ad_dknight_run1;
	self.set (&qfields::ad_th_run, G->ad_dknight_run1);
	// self.ad_th_melee = ad_dknight_melee;
	self.set (&qfields::ad_th_melee, G->ad_dknight_melee);
	// self.ad_th_charge = ad_dknight_char_a1;
	self.set (&qfields::ad_th_charge, G->ad_dknight_char_a1);
	// self.ad_th_missile = ad_dknight_magicc1;
	self.set (&qfields::ad_th_missile, G->ad_dknight_magicc1);
	// self.ad_th_pain = ad_dknight_pain;
	self.set (&qfields::ad_th_pain, G->ad_dknight_pain);
	// self.ad_th_die = ad_dknight_die;
	self.set (&qfields::ad_th_die, G->ad_dknight_die);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_dknight.qc:769
void ad_monster_dknightghost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dknightghost);
	const Ent self = game::self ();
	// self.spawnflags = ad_MON_GHOST_ONLY;
	self.set (&qfields::spawnflags, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// ad_monster_dknight();
	qc::ad_monster_dknight ();
	// };
}

// ad/ad_mon_dknight.qc:777
void ad_monster_death_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_knight);
	// ad_monster_dknight();
	qc::ad_monster_dknight ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dk_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_dk_stand ();
	QCPP_DONEG ();
}
void ad_dknight_standA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA1 ();
	QCPP_DONEG ();
}
void ad_dknight_standA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA2 ();
	QCPP_DONEG ();
}
void ad_dknight_standA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA3 ();
	QCPP_DONEG ();
}
void ad_dknight_standA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA4 ();
	QCPP_DONEG ();
}
void ad_dknight_standA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA5 ();
	QCPP_DONEG ();
}
void ad_dknight_standA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA6 ();
	QCPP_DONEG ();
}
void ad_dknight_standA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA7 ();
	QCPP_DONEG ();
}
void ad_dknight_standA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA8 ();
	QCPP_DONEG ();
}
void ad_dknight_standA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA9 ();
	QCPP_DONEG ();
}
void ad_dknight_standA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA10 ();
	QCPP_DONEG ();
}
void ad_dknight_standA11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA11 ();
	QCPP_DONEG ();
}
void ad_dknight_standA12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standA12 ();
	QCPP_DONEG ();
}
void ad_dknight_standB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB1 ();
	QCPP_DONEG ();
}
void ad_dknight_standB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB2 ();
	QCPP_DONEG ();
}
void ad_dknight_standB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB3 ();
	QCPP_DONEG ();
}
void ad_dknight_standB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB4 ();
	QCPP_DONEG ();
}
void ad_dknight_standB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB5 ();
	QCPP_DONEG ();
}
void ad_dknight_standB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB6 ();
	QCPP_DONEG ();
}
void ad_dknight_standB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB7 ();
	QCPP_DONEG ();
}
void ad_dknight_standB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB8 ();
	QCPP_DONEG ();
}
void ad_dknight_standB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB9 ();
	QCPP_DONEG ();
}
void ad_dknight_standB10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB10 ();
	QCPP_DONEG ();
}
void ad_dknight_standB11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB11 ();
	QCPP_DONEG ();
}
void ad_dknight_standB12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB12 ();
	QCPP_DONEG ();
}
void ad_dknight_standB13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB13 ();
	QCPP_DONEG ();
}
void ad_dknight_standB14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB14 ();
	QCPP_DONEG ();
}
void ad_dknight_standB15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB15 ();
	QCPP_DONEG ();
}
void ad_dknight_standB16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB16 ();
	QCPP_DONEG ();
}
void ad_dknight_standB17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB17 ();
	QCPP_DONEG ();
}
void ad_dknight_standB18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB18 ();
	QCPP_DONEG ();
}
void ad_dknight_standB19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB19 ();
	QCPP_DONEG ();
}
void ad_dknight_standB20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB20 ();
	QCPP_DONEG ();
}
void ad_dknight_standB21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB21 ();
	QCPP_DONEG ();
}
void ad_dknight_standB22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB22 ();
	QCPP_DONEG ();
}
void ad_dknight_standB23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB23 ();
	QCPP_DONEG ();
}
void ad_dknight_standB24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standB24 ();
	QCPP_DONEG ();
}
void ad_dknight_standC1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC1 ();
	QCPP_DONEG ();
}
void ad_dknight_standC2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC2 ();
	QCPP_DONEG ();
}
void ad_dknight_standC3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC3 ();
	QCPP_DONEG ();
}
void ad_dknight_standC4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC4 ();
	QCPP_DONEG ();
}
void ad_dknight_standC5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC5 ();
	QCPP_DONEG ();
}
void ad_dknight_standC6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC6 ();
	QCPP_DONEG ();
}
void ad_dknight_standC7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC7 ();
	QCPP_DONEG ();
}
void ad_dknight_standC8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC8 ();
	QCPP_DONEG ();
}
void ad_dknight_standC9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC9 ();
	QCPP_DONEG ();
}
void ad_dknight_standC10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC10 ();
	QCPP_DONEG ();
}
void ad_dknight_standC11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC11 ();
	QCPP_DONEG ();
}
void ad_dknight_standC12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC12 ();
	QCPP_DONEG ();
}
void ad_dknight_standC13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC13 ();
	QCPP_DONEG ();
}
void ad_dknight_standC14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC14 ();
	QCPP_DONEG ();
}
void ad_dknight_standC15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC15 ();
	QCPP_DONEG ();
}
void ad_dknight_standC16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC16 ();
	QCPP_DONEG ();
}
void ad_dknight_standC17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC17 ();
	QCPP_DONEG ();
}
void ad_dknight_standC18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC18 ();
	QCPP_DONEG ();
}
void ad_dknight_standC19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC19 ();
	QCPP_DONEG ();
}
void ad_dknight_standC20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC20 ();
	QCPP_DONEG ();
}
void ad_dknight_standC21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC21 ();
	QCPP_DONEG ();
}
void ad_dknight_standC22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC22 ();
	QCPP_DONEG ();
}
void ad_dknight_standC23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC23 ();
	QCPP_DONEG ();
}
void ad_dknight_standC24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standC24 ();
	QCPP_DONEG ();
}
void ad_dknight_standD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD1 ();
	QCPP_DONEG ();
}
void ad_dknight_standD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD2 ();
	QCPP_DONEG ();
}
void ad_dknight_standD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD3 ();
	QCPP_DONEG ();
}
void ad_dknight_standD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD4 ();
	QCPP_DONEG ();
}
void ad_dknight_standD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD5 ();
	QCPP_DONEG ();
}
void ad_dknight_standD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD6 ();
	QCPP_DONEG ();
}
void ad_dknight_standD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD7 ();
	QCPP_DONEG ();
}
void ad_dknight_standD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD8 ();
	QCPP_DONEG ();
}
void ad_dknight_standD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD9 ();
	QCPP_DONEG ();
}
void ad_dknight_standD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD10 ();
	QCPP_DONEG ();
}
void ad_dknight_standD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD11 ();
	QCPP_DONEG ();
}
void ad_dknight_standD12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD12 ();
	QCPP_DONEG ();
}
void ad_dknight_standD13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD13 ();
	QCPP_DONEG ();
}
void ad_dknight_standD14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD14 ();
	QCPP_DONEG ();
}
void ad_dknight_standD15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD15 ();
	QCPP_DONEG ();
}
void ad_dknight_standD16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD16 ();
	QCPP_DONEG ();
}
void ad_dknight_standD17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD17 ();
	QCPP_DONEG ();
}
void ad_dknight_standD18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD18 ();
	QCPP_DONEG ();
}
void ad_dknight_standD19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD19 ();
	QCPP_DONEG ();
}
void ad_dknight_standD20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_standD20 ();
	QCPP_DONEG ();
}
void ad_dknight_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand1 ();
	QCPP_DONEG ();
}
void ad_dknight_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand2 ();
	QCPP_DONEG ();
}
void ad_dknight_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand3 ();
	QCPP_DONEG ();
}
void ad_dknight_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand4 ();
	QCPP_DONEG ();
}
void ad_dknight_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand5 ();
	QCPP_DONEG ();
}
void ad_dknight_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand6 ();
	QCPP_DONEG ();
}
void ad_dknight_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand7 ();
	QCPP_DONEG ();
}
void ad_dknight_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand8 ();
	QCPP_DONEG ();
}
void ad_dknight_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand9 ();
	QCPP_DONEG ();
}
void ad_dknight_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand10 ();
	QCPP_DONEG ();
}
void ad_dknight_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand11 ();
	QCPP_DONEG ();
}
void ad_dknight_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_stand12 (game::self ());
	QCPP_DONEG ();
}
void ad_dk_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_dk_walk (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dknight_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk1 ();
	QCPP_DONEG ();
}
void ad_dknight_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk2 ();
	QCPP_DONEG ();
}
void ad_dknight_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk3 ();
	QCPP_DONEG ();
}
void ad_dknight_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk4 ();
	QCPP_DONEG ();
}
void ad_dknight_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk5 ();
	QCPP_DONEG ();
}
void ad_dknight_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk6 ();
	QCPP_DONEG ();
}
void ad_dknight_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk7 ();
	QCPP_DONEG ();
}
void ad_dknight_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk8 ();
	QCPP_DONEG ();
}
void ad_dknight_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk9 ();
	QCPP_DONEG ();
}
void ad_dknight_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk10 ();
	QCPP_DONEG ();
}
void ad_dknight_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk11 ();
	QCPP_DONEG ();
}
void ad_dknight_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk12 ();
	QCPP_DONEG ();
}
void ad_dknight_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk13 ();
	QCPP_DONEG ();
}
void ad_dknight_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_walk14 ();
	QCPP_DONEG ();
}
void ad_dknight_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_run1 ();
	QCPP_DONEG ();
}
void ad_dknight_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_run2 ();
	QCPP_DONEG ();
}
void ad_dknight_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_run3 ();
	QCPP_DONEG ();
}
void ad_dknight_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_run4 ();
	QCPP_DONEG ();
}
void ad_dknight_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_run5 ();
	QCPP_DONEG ();
}
void ad_dknight_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_run6 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a1 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_char_a2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a2 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a3 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a4 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_char_a5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a5 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_char_a6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a6 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a7 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a8 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a9 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a10 ();
	QCPP_DONEG ();
}
void ad_dknight_char_a11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a11 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_char_a12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_a12 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_char_b1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_b1 ();
	QCPP_DONEG ();
}
void ad_dknight_char_b2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_b2 ();
	QCPP_DONEG ();
}
void ad_dknight_char_b3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_b3 ();
	QCPP_DONEG ();
}
void ad_dknight_char_b4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_b4 ();
	QCPP_DONEG ();
}
void ad_dknight_char_b5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_b5 ();
	QCPP_DONEG ();
}
void ad_dknight_char_b6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_char_b6 ();
	QCPP_DONEG ();
}
void ad_dknight_slice1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice1 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_slice2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice2 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_slice3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice3 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_slice4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice4 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_slice5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice5 ();
	QCPP_DONEG ();
}
void ad_dknight_slice6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice6 ();
	QCPP_DONEG ();
}
void ad_dknight_slice7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice7 ();
	QCPP_DONEG ();
}
void ad_dknight_slice8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice8 ();
	QCPP_DONEG ();
}
void ad_dknight_slice9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice9 ();
	QCPP_DONEG ();
}
void ad_dknight_slice10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice10 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_slice11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_slice11 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_smash1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash1 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_smash2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash2 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_smash3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash3 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_smash4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash4 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_smash5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash5 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_smash6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash6 ();
	QCPP_DONEG ();
}
void ad_dknight_smash7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash7 ();
	QCPP_DONEG ();
}
void ad_dknight_smash8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash8 ();
	QCPP_DONEG ();
}
void ad_dknight_smash9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash9 ();
	QCPP_DONEG ();
}
void ad_dknight_smash10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash10 ();
	QCPP_DONEG ();
}
void ad_dknight_smash11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_smash11 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk1 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk2 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk3 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk4 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk5 ();
	QCPP_DONEG ();
}
void ad_dknight_watk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk6 ();
	QCPP_DONEG ();
}
void ad_dknight_watk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk7 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk8 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk9 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk10 ();
	QCPP_DONEG ();
}
void ad_dknight_watk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk11 ();
	QCPP_DONEG ();
}
void ad_dknight_watk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk12 ();
	QCPP_DONEG ();
}
void ad_dknight_watk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk13 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk14 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk15 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk16 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk17 ();
	QCPP_DONEG ();
}
void ad_dknight_watk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk18 ();
	QCPP_DONEG ();
}
void ad_dknight_watk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk19 ();
	QCPP_DONEG ();
}
void ad_dknight_watk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk20 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk21 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_watk22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_watk22 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc1 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc2 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc3 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc4 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc5 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc6 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc7 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc8 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc9 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc10 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_magicc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_magicc11 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painA1 ();
	QCPP_DONEG ();
}
void ad_dknight_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painA2 ();
	QCPP_DONEG ();
}
void ad_dknight_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painA3 ();
	QCPP_DONEG ();
}
void ad_dknight_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painA4 ();
	QCPP_DONEG ();
}
void ad_dknight_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painA5 ();
	QCPP_DONEG ();
}
void ad_dknight_painD1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD1 ();
	QCPP_DONEG ();
}
void ad_dknight_painD2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD2 ();
	QCPP_DONEG ();
}
void ad_dknight_painD3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD3 ();
	QCPP_DONEG ();
}
void ad_dknight_painD4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD4 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_painD5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD5 ();
	QCPP_DONEG ();
}
void ad_dknight_painD6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD6 ();
	QCPP_DONEG ();
}
void ad_dknight_painD7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD7 ();
	QCPP_DONEG ();
}
void ad_dknight_painD8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD8 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_painD9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD9 ();
	QCPP_DONEG ();
}
void ad_dknight_painD10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD10 ();
	QCPP_DONEG ();
}
void ad_dknight_painD11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_painD11 ();
	QCPP_DONEG ();
}
void ad_dknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dknight_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die1 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die2 ();
	QCPP_DONEG ();
}
void ad_dknight_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die3 ();
	QCPP_DONEG ();
}
void ad_dknight_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die4 ();
	QCPP_DONEG ();
}
void ad_dknight_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die5 ();
	QCPP_DONEG ();
}
void ad_dknight_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die6 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die7 ();
	QCPP_DONEG ();
}
void ad_dknight_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die10 ();
	QCPP_DONEG ();
}
void ad_dknight_die11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die11 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_die12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die12 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb1 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb2 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb3 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb4 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb5 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb6 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb7 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb8 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb10 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb11 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb12 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb13 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb14 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb15 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb16 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb17 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb18 ();
	QCPP_DONEG ();
}
void ad_dknight_dieb19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb19 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_dieb20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_dieb20 (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_die ();
	QCPP_DONEG ();
}
void ad_dknight_ghostnull ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghostnull ();
	QCPP_DONEG ();
}
void ad_dknight_ghost_glow ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghost_glow (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_ghost_particle ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghost_particle (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_ghost_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghost_use ();
	QCPP_DONEG ();
}
void ad_dknight_ghost_fade ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghost_fade (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_ghost_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghost_off (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_ghost_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_ghost_on ();
	QCPP_DONEG ();
}
void ad_dknight_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dknight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dknight ();
	QCPP_DONEG ();
}
void ad_monster_dknightghost ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dknightghost ();
	QCPP_DONEG ();
}
void ad_monster_death_knight ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_death_knight ();
	QCPP_DONEG ();
}
} // namespace qct
