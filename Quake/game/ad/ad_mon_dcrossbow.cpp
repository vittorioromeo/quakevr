// ad_mon_dcrossbow.cpp -- the game code of QuakeC's ad/ad_mon_dcrossbow.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dcrossbow.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_track = 3412;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ADKnightBoltSpeed = 13204;
constexpr int ad_dcrossbow_standA1 = 13205;
constexpr int ad_dcrossbow_standA2 = 13206;
constexpr int ad_dcrossbow_standA3 = 13207;
constexpr int ad_dcrossbow_standA4 = 13208;
constexpr int ad_dcrossbow_standA5 = 13209;
constexpr int ad_dcrossbow_standA6 = 13210;
constexpr int ad_dcrossbow_standA7 = 13211;
constexpr int ad_dcrossbow_standA8 = 13212;
constexpr int ad_dcrossbow_standA9 = 13213;
constexpr int ad_dcrossbow_standA10 = 13214;
constexpr int ad_dcrossbow_standA11 = 13215;
constexpr int ad_dcrossbow_standA12 = 13216;
constexpr int ad_dcrossbow_standA13 = 13217;
constexpr int ad_dcrossbow_standA14 = 13218;
constexpr int ad_dcrossbow_standA15 = 13219;
constexpr int ad_dcrossbow_standA16 = 13220;
constexpr int ad_dcrossbow_standA17 = 13221;
constexpr int ad_dcrossbow_standA18 = 13222;
constexpr int ad_dcrossbow_standA19 = 13223;
constexpr int ad_dcrossbow_standA20 = 13224;
constexpr int ad_dcrossbow_standA21 = 13225;
constexpr int ad_dcrossbow_standA22 = 13226;
constexpr int ad_dcrossbow_standB1 = 13227;
constexpr int ad_dcrossbow_standB2 = 13228;
constexpr int ad_dcrossbow_standB3 = 13229;
constexpr int ad_dcrossbow_standB4 = 13230;
constexpr int ad_dcrossbow_standB5 = 13231;
constexpr int ad_dcrossbow_standB6 = 13232;
constexpr int ad_dcrossbow_standB7 = 13233;
constexpr int ad_dcrossbow_standB8 = 13234;
constexpr int ad_dcrossbow_standB9 = 13235;
constexpr int ad_dcrossbow_standB10 = 13236;
constexpr int ad_dcrossbow_standB11 = 13237;
constexpr int ad_dcrossbow_standB12 = 13238;
constexpr int ad_dcrossbow_standB13 = 13239;
constexpr int ad_dcrossbow_standB14 = 13240;
constexpr int ad_dcrossbow_standB15 = 13241;
constexpr int ad_dcrossbow_standB16 = 13242;
constexpr int ad_dcrossbow_standB17 = 13243;
constexpr int ad_dcrossbow_standB18 = 13244;
constexpr int ad_dcrossbow_standB19 = 13245;
constexpr int ad_dcrossbow_standB20 = 13246;
constexpr int ad_dcrossbow_standC1 = 13247;
constexpr int ad_dcrossbow_standC2 = 13248;
constexpr int ad_dcrossbow_standC3 = 13249;
constexpr int ad_dcrossbow_standC4 = 13250;
constexpr int ad_dcrossbow_standC5 = 13251;
constexpr int ad_dcrossbow_standC6 = 13252;
constexpr int ad_dcrossbow_standC7 = 13253;
constexpr int ad_dcrossbow_standC8 = 13254;
constexpr int ad_dcrossbow_standC9 = 13255;
constexpr int ad_dcrossbow_standC10 = 13256;
constexpr int ad_dcrossbow_standC11 = 13257;
constexpr int ad_dcrossbow_standC12 = 13258;
constexpr int ad_dcrossbow_standC13 = 13259;
constexpr int ad_dcrossbow_standC14 = 13260;
constexpr int ad_dcrossbow_standC15 = 13261;
constexpr int ad_dcrossbow_standC16 = 13262;
constexpr int ad_dcrossbow_standC17 = 13263;
constexpr int ad_dcrossbow_standC18 = 13264;
constexpr int ad_dcrossbow_standC19 = 13265;
constexpr int ad_dcrossbow_standD1 = 13266;
constexpr int ad_dcrossbow_standD2 = 13267;
constexpr int ad_dcrossbow_standD3 = 13268;
constexpr int ad_dcrossbow_standD4 = 13269;
constexpr int ad_dcrossbow_standD5 = 13270;
constexpr int ad_dcrossbow_standD6 = 13271;
constexpr int ad_dcrossbow_standD7 = 13272;
constexpr int ad_dcrossbow_standD8 = 13273;
constexpr int ad_dcrossbow_standD9 = 13274;
constexpr int ad_dcrossbow_standD10 = 13275;
constexpr int ad_dcrossbow_standD11 = 13276;
constexpr int ad_dcrossbow_standD12 = 13277;
constexpr int ad_dcrossbow_standD13 = 13278;
constexpr int ad_dcrossbow_standD14 = 13279;
constexpr int ad_dcrossbow_standD15 = 13280;
constexpr int ad_dcrossbow_standD16 = 13281;
constexpr int ad_dcrossbow_standD17 = 13282;
constexpr int ad_dcrossbow_standD18 = 13283;
constexpr int ad_dcrossbow_standD19 = 13284;
constexpr int ad_dcrossbow_standD20 = 13285;
constexpr int ad_dcrossbow_standD21 = 13286;
constexpr int ad_dcrossbow_standD22 = 13287;
constexpr int ad_dcrossbow_standD23 = 13288;
constexpr int ad_dcrossbow_standD24 = 13289;
constexpr int ad_dcrossbow_standD25 = 13290;
constexpr int ad_dcrossbow_standD26 = 13291;
constexpr int ad_dcrossbow_standD27 = 13292;
constexpr int ad_dcrossbow_standD28 = 13293;
constexpr int ad_dcrossbow_standD29 = 13294;
constexpr int ad_dcrossbow_standD30 = 13295;
constexpr int ad_dcrossbow_standE1 = 13296;
constexpr int ad_dcrossbow_standE2 = 13297;
constexpr int ad_dcrossbow_standE3 = 13298;
constexpr int ad_dcrossbow_standE4 = 13299;
constexpr int ad_dcrossbow_standE5 = 13300;
constexpr int ad_dcrossbow_standE6 = 13301;
constexpr int ad_dcrossbow_standE7 = 13302;
constexpr int ad_dcrossbow_standE8 = 13303;
constexpr int ad_dcrossbow_standE9 = 13304;
constexpr int ad_dcrossbow_standE10 = 13305;
constexpr int ad_dcrossbow_standE11 = 13306;
constexpr int ad_dcrossbow_standE12 = 13307;
constexpr int ad_dcrossbow_standE13 = 13308;
constexpr int ad_dcrossbow_standE14 = 13309;
constexpr int ad_dcrossbow_standE15 = 13310;
constexpr int ad_dcrossbow_standE16 = 13311;
constexpr int ad_dcrossbow_standE17 = 13312;
constexpr int ad_dcrossbow_standE18 = 13313;
constexpr int ad_dcrossbow_standE19 = 13314;
constexpr int ad_dcrossbow_standE20 = 13315;
constexpr int ad_dcrossbow_standE21 = 13316;
constexpr int ad_dcrossbow_standF1 = 13317;
constexpr int ad_dcrossbow_standF2 = 13318;
constexpr int ad_dcrossbow_standF3 = 13319;
constexpr int ad_dcrossbow_standF4 = 13320;
constexpr int ad_dcrossbow_standF5 = 13321;
constexpr int ad_dcrossbow_standF6 = 13322;
constexpr int ad_dcrossbow_standF7 = 13323;
constexpr int ad_dcrossbow_standF8 = 13324;
constexpr int ad_dcrossbow_standF9 = 13325;
constexpr int ad_dcrossbow_standF10 = 13326;
constexpr int ad_dcrossbow_standF11 = 13327;
constexpr int ad_dcrossbow_stand1 = 13328;
constexpr int ad_dcrossbow_stand2 = 13329;
constexpr int ad_dcrossbow_stand3 = 13330;
constexpr int ad_dcrossbow_stand4 = 13331;
constexpr int ad_dcrossbow_stand5 = 13332;
constexpr int ad_dcrossbow_stand6 = 13333;
constexpr int ad_dcrossbow_stand7 = 13334;
constexpr int ad_dcrossbow_stand8 = 13335;
constexpr int ad_dcrossbow_stand9 = 13336;
constexpr int ad_dcrossbow_stand10 = 13337;
constexpr int ad_dcrossbow_walk1 = 13338;
constexpr int ad_dcrossbow_walk2 = 13339;
constexpr int ad_dcrossbow_walk3 = 13340;
constexpr int ad_dcrossbow_walk4 = 13341;
constexpr int ad_dcrossbow_walk5 = 13342;
constexpr int ad_dcrossbow_walk6 = 13343;
constexpr int ad_dcrossbow_walk7 = 13344;
constexpr int ad_dcrossbow_walk8 = 13345;
constexpr int ad_dcrossbow_walk9 = 13346;
constexpr int ad_dcrossbow_walk10 = 13347;
constexpr int ad_dcrossbow_walk11 = 13348;
constexpr int ad_dcrossbow_walk12 = 13349;
constexpr int ad_dcrossbow_walk13 = 13350;
constexpr int ad_dcrossbow_walk14 = 13351;
constexpr int ad_dcrossbow_run1 = 13352;
constexpr int ad_dcrossbow_run2 = 13353;
constexpr int ad_dcrossbow_run3 = 13354;
constexpr int ad_dcrossbow_run4 = 13355;
constexpr int ad_dcrossbow_run5 = 13356;
constexpr int ad_dcrossbow_run6 = 13357;
constexpr int ad_dcrossbow_stop1 = 13358;
constexpr int ad_dcrossbow_stop2 = 13359;
constexpr int ad_dcrossbow_stop3 = 13360;
constexpr int ad_dcrossbow_stop4 = 13361;
constexpr int ad_dcrossbow_stop5 = 13362;
constexpr int ad_dcrossbow_stop6 = 13363;
constexpr int ad_dcrossbow_stop7 = 13364;
constexpr int ad_dcrossbow_shot = 13365;
constexpr int ad_dcrossbow_fire1 = 13366;
constexpr int ad_dcrossbow_fire2 = 13367;
constexpr int ad_dcrossbow_fire3 = 13368;
constexpr int ad_dcrossbow_fire5 = 13369;
constexpr int ad_dcrossbow_fire7 = 13370;
constexpr int ad_dcrossbow_fire9 = 13371;
constexpr int ad_dcrossbow_fire11 = 13372;
constexpr int ad_dcrossbow_fire12 = 13373;
constexpr int ad_dcrossbow_fire13 = 13374;
constexpr int ad_dcrossbow_fire14 = 13375;
constexpr int ad_dcrossbow_fire15 = 13376;
constexpr int ad_dcrossbow_fire16 = 13377;
constexpr int ad_dcrossbow_fire18 = 13378;
constexpr int ad_dcrossbow_fire20 = 13379;
constexpr int ad_dcrossbow_fire22 = 13380;
constexpr int ad_dcrossbow_fire24 = 13381;
constexpr int ad_dcrossbow_fire26 = 13382;
constexpr int ad_dcrossbow_fire28 = 13383;
constexpr int ad_dcrossbow_fire30 = 13384;
constexpr int ad_dcrossbow_checkattack = 13385;
constexpr int ad_dcrossbow_slide1 = 13386;
constexpr int ad_dcrossbow_slide2 = 13387;
constexpr int ad_dcrossbow_slide3 = 13388;
constexpr int ad_dcrossbow_slide4 = 13389;
constexpr int ad_dcrossbow_slide5 = 13390;
constexpr int ad_dcrossbow_slide6 = 13391;
constexpr int ad_dcrossbow_slide7 = 13392;
constexpr int ad_dcrossbow_slide8 = 13393;
constexpr int ad_dcrossbow_slideup1 = 13394;
constexpr int ad_dcrossbow_slideup2 = 13395;
constexpr int ad_dcrossbow_slideup3 = 13396;
constexpr int ad_dcrossbow_slideup4 = 13397;
constexpr int ad_dcrossbow_slideup5 = 13398;
constexpr int ad_dcrossbow_slideup6 = 13399;
constexpr int ad_dcrossbow_slideup7 = 13400;
constexpr int ad_dcrossbow_checkslide = 13401;
constexpr int ad_dcrossbow_hold1 = 13402;
constexpr int ad_dcrossbow_hold2 = 13403;
constexpr int ad_dcrossbow_hold3 = 13404;
constexpr int ad_dcrossbow_hold4 = 13405;
constexpr int ad_dcrossbow_hold5 = 13406;
constexpr int ad_dcrossbow_hold6 = 13407;
constexpr int ad_dcrossbow_ready1 = 13408;
constexpr int ad_dcrossbow_ready2 = 13409;
constexpr int ad_dcrossbow_ready3 = 13410;
constexpr int ad_dcrossbow_ready4 = 13411;
constexpr int ad_dcrossbow_ready5 = 13412;
constexpr int ad_dcrossbow_ready6 = 13413;
constexpr int ad_dcrossbow_ready7 = 13414;
constexpr int ad_dcrossbow_slice1 = 13415;
constexpr int ad_dcrossbow_slice2 = 13416;
constexpr int ad_dcrossbow_slice3 = 13417;
constexpr int ad_dcrossbow_slice4 = 13418;
constexpr int ad_dcrossbow_slice5 = 13419;
constexpr int ad_dcrossbow_slice6 = 13420;
constexpr int ad_dcrossbow_slice7 = 13421;
constexpr int ad_dcrossbow_slice8 = 13422;
constexpr int ad_dcrossbow_slice9 = 13423;
constexpr int ad_dcrossbow_slice10 = 13424;
constexpr int ad_dcrossbow_slice11 = 13425;
constexpr int ad_dcrossbow_smash1 = 13426;
constexpr int ad_dcrossbow_smash2 = 13427;
constexpr int ad_dcrossbow_smash3 = 13428;
constexpr int ad_dcrossbow_smash4 = 13429;
constexpr int ad_dcrossbow_smash5 = 13430;
constexpr int ad_dcrossbow_smash6 = 13431;
constexpr int ad_dcrossbow_smash7 = 13432;
constexpr int ad_dcrossbow_smash8 = 13433;
constexpr int ad_dcrossbow_smash9 = 13434;
constexpr int ad_dcrossbow_smash10 = 13435;
constexpr int ad_dcrossbow_smash11 = 13436;
constexpr int ad_dcrossbow_melee = 13437;
constexpr int ad_dcrossbow_checkmelee = 13438;
constexpr int ad_dcrossbow_painA1 = 13439;
constexpr int ad_dcrossbow_painA2 = 13440;
constexpr int ad_dcrossbow_painA3 = 13441;
constexpr int ad_dcrossbow_painA4 = 13442;
constexpr int ad_dcrossbow_painA5 = 13443;
constexpr int ad_dcrossbow_painD1 = 13444;
constexpr int ad_dcrossbow_painD2 = 13445;
constexpr int ad_dcrossbow_painD3 = 13446;
constexpr int ad_dcrossbow_painD4 = 13447;
constexpr int ad_dcrossbow_painD5 = 13448;
constexpr int ad_dcrossbow_painD6 = 13449;
constexpr int ad_dcrossbow_painD7 = 13450;
constexpr int ad_dcrossbow_painD8 = 13451;
constexpr int ad_dcrossbow_painD9 = 13452;
constexpr int ad_dcrossbow_painD10 = 13453;
constexpr int ad_dcrossbow_painD11 = 13454;
constexpr int ad_dcrossbow_pain = 13455;
constexpr int ad_dcrossbow_die1 = 13456;
constexpr int ad_dcrossbow_die2 = 13457;
constexpr int ad_dcrossbow_die3 = 13458;
constexpr int ad_dcrossbow_die4 = 13459;
constexpr int ad_dcrossbow_die5 = 13460;
constexpr int ad_dcrossbow_die6 = 13461;
constexpr int ad_dcrossbow_die7 = 13462;
constexpr int ad_dcrossbow_die8 = 13463;
constexpr int ad_dcrossbow_die9 = 13464;
constexpr int ad_dcrossbow_die10 = 13465;
constexpr int ad_dcrossbow_die11 = 13466;
constexpr int ad_dcrossbow_dieb1 = 13467;
constexpr int ad_dcrossbow_dieb2 = 13468;
constexpr int ad_dcrossbow_dieb3 = 13469;
constexpr int ad_dcrossbow_dieb4 = 13470;
constexpr int ad_dcrossbow_dieb5 = 13471;
constexpr int ad_dcrossbow_dieb6 = 13472;
constexpr int ad_dcrossbow_dieb7 = 13473;
constexpr int ad_dcrossbow_dieb8 = 13474;
constexpr int ad_dcrossbow_dieb9 = 13475;
constexpr int ad_dcrossbow_dieb10 = 13476;
constexpr int ad_dcrossbow_dieb11 = 13477;
constexpr int ad_dcrossbow_dieb12 = 13478;
constexpr int ad_dcrossbow_dieb13 = 13479;
constexpr int ad_dcrossbow_dieb14 = 13480;
constexpr int ad_dcrossbow_dieb15 = 13481;
constexpr int ad_dcrossbow_dieb16 = 13482;
constexpr int ad_dcrossbow_dieb17 = 13483;
constexpr int ad_dcrossbow_dieb18 = 13484;
constexpr int ad_dcrossbow_dieb19 = 13485;
constexpr int ad_dcrossbow_dieb20 = 13486;
constexpr int ad_dcrossbow_die = 13487;
constexpr int ad_dcrossbow_crossbow_sound = 13488;
constexpr int ad_monster_dcrossbow = 13489;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dknight_dcross_idle_wav {68894}; // "dknight/dcross_idle.wav"
constexpr game::StrImm dknight_dcross_idlecom_wav {68895}; // "dknight/dcross_idlecom.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dcrossbow_mdl {68892}; // "progs/h_dcrossbow.mdl"
constexpr game::StrImm progs_mon_dcrossbow_mdl {68891}; // "progs/mon_dcrossbow.mdl"
constexpr game::StrImm progs_w_dcrossbow_mdl {68893}; // "progs/w_dcrossbow.mdl"
constexpr game::StrImm was_skewered_by_a_crossbow_knight {68902}; // " was skewered by a Crossbow Knight\n"
constexpr game::StrImm weapons_bolt_hit1_wav {67636}; // "weapons/bolt_hit1.wav"
constexpr game::StrImm weapons_bolt_hit2_wav {67642}; // "weapons/bolt_hit2.wav"
constexpr game::StrImm weapons_bolt_hit3_wav {67643}; // "weapons/bolt_hit3.wav"
constexpr game::StrImm weapons_bolt_hit4_wav {67637}; // "weapons/bolt_hit4.wav"
constexpr game::StrImm weapons_crossbow_fire_wav {68889}; // "weapons/crossbow_fire.wav"
constexpr game::StrImm weapons_crossbow_hit1_wav {68896}; // "weapons/crossbow_hit1.wav"
constexpr game::StrImm weapons_crossbow_rdy_wav {68897}; // "weapons/crossbow_rdy.wav"
constexpr game::StrImm weapons_crossbow_swipe_wav {68890}; // "weapons/crossbow_swipe.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_dcrossbow.qc:96
float VR_ADKnightBoltSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADKnightBoltSpeed);
	float t0;
	// return (ad_SPEED_DCROSS + (ad_skill*ad_SPEED_BOLTSKILL)) * cvar_hget(cvarh_vr_adknight_bolt_scale);
	t0 = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_adknight_bolt_scale);
	return t0;
}

// ad/ad_mon_dcrossbow.qc:248
static void ad_dcrossbow_stand10_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_stand10 =[ $stand10, ad_dcrossbow_stand1 ] {
	// self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
		// self.lefty = self.lip;
		game::self ().set (&qfields::lefty, E (G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*6);}
		for (;;)
		{
			QCPP_LOOP ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			F (OFS_RETURN) = qbi::rint (qbi::random () * 6.0f);
			game::self ().set (&qfields::lefty, F (OFS_RETURN));
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// if (self.lip < 1) self.think = ad_dcrossbow_standE1;  // Scratch back
		if (E (G->self)->lip < 1.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standE1);
			// else if (self.lip < 2) self.think = ad_dcrossbow_standD1; // Look at weapon
		}
		else if (E (G->self)->lip < 2.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standD1);
			// else if (self.lip < 3) self.think = ad_dcrossbow_standC1; // Ready, steady, hold!
		}
		else if (E (G->self)->lip < 3.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standC1);
			// else if (self.lip < 4) self.think = ad_dcrossbow_standF1; // Dust off crossbow
		}
		else if (E (G->self)->lip < 4.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standF1);
			// else if (self.lip < 5) self.think = ad_dcrossbow_standA1; // Look around
		}
		else if (E (G->self)->lip < 5.0f)
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standA1);
			// else self.think = ad_dcrossbow_standB1;          // Hold crossbow up
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dcrossbow_standB1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dcrossbow.qc:267
static void ad_dcrossbow_walk1_act (Ent)
{
	// void() ad_dcrossbow_walk1 =[ $walk1,  ad_dcrossbow_walk2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_dcrossbow.qc:286
static void ad_dcrossbow_run1_act (Ent)
{
	// void() ad_dcrossbow_run1 =[ $run1, ad_dcrossbow_run2 ] { ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (16);};
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dcrossbow.qc:307
void ad_dcrossbow_shot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_shot);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_dcrossbow_shot, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dcrossbow_shot, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/crossbow_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_crossbow_fire_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = VR_ADKnightBoltSpeed();
	self.set (&qfields::ad_attack_speed, qc::VR_ADKnightBoltSpeed ());
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// if (self.spawnflags & ad_MON_DCROSSTRACK) ad_dir = normalize(self.ad_attack_track - ad_org);
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
		// else ad_dir = normalize(self.enemy.origin - ad_org);
	}
	else
	{
		ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_BOLT1, self.ad_attack_speed);
	}
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_BOLT1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dcrossbow.qc:351
static void ad_dcrossbow_fire15_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_fire15 =[ $tfire15, ad_dcrossbow_fire16] {
	// sound (self, ad_CHAN_WEAPON, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->TRUE_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (552387, 5, qct::sound);
}

// ad/ad_mon_dcrossbow.qc:366
void ad_dcrossbow_checkattack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_checkattack);
	float ad_boltspeed, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.enemy.health < 1) ad_dcrossbow_stop1();
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::playFrame (G->ad_dcrossbow_stop1);
		// };
		return;
	}
	// if (ad_visible(self.enemy)) {
	t0 = qc::ad_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;
		game::self ().set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide (game::self (),
		                             Ent (QI (E (G->self)->enemy.bits ())),
		                             E (G->self)->ad_attack_offset,
		                             glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			return;
		}
		// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) self.ad_th_melee();
		t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_melee);
			// else {
			return;
		}
		// ad_boltspeed = VR_ADKnightBoltSpeed();
		ad_boltspeed = qc::VR_ADKnightBoltSpeed ();
		// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, self.ad_attack_offset, self.enemy, ad_boltspeed);
		QSETV (OFS_RETURN,
		       qc::ad_SUB_Tracking (game::self (),
		                            E (G->self)->ad_attack_track,
		                            E (G->self)->ad_attack_offset,
		                            Ent (QI (E (G->self)->enemy.bits ())),
		                            ad_boltspeed));
		QSETV3 (G->self, fld::ad_attack_track, 552449, QV (OFS_RETURN));
		// self.ad_attack_chance = self.ad_attack_chance + 0.2;
		game::self ().set (&qfields::ad_attack_chance, E (G->self)->ad_attack_chance + 0.200000003f);
		// if (random() < self.ad_attack_chance) ad_dcrossbow_fire1();
		F (OFS_RETURN) = qbi::random ();
		if (!(F (OFS_RETURN) < E (G->self)->ad_attack_chance))
		{
			return;
		}
		game::playFrame (G->ad_dcrossbow_fire1);
		// };
		return;
	}
	// if (self.ad_weaponswitch < time+0.1) ad_dcrossbow_stop1();
	if (E (G->self)->ad_weaponswitch < (G->time + 0.100000001f))
	{
		game::playFrame (G->ad_dcrossbow_stop1);
		// };
		return;
	}
	// if (self.ad_attack_state == ad_AS_MISSILE) self.think = ad_dcrossbow_slide1;
	if (E (G->self)->ad_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		game::self ().set (&qfields::think, G->ad_dcrossbow_slide1);
	}
	// };
}

// ad/ad_mon_dcrossbow.qc:406
static void ad_dcrossbow_slide1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slide1 =[ $tslide1, ad_dcrossbow_slide2 ] {ad_ai_run_slide(4);
	glm::vec3 v0;
	qc::ad_ai_run_slide (game::self (), 4.0f);
	// self.ad_attack_state = ad_AS_SLIDING;   // Update type of attack
	game::self ().set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// self.ad_attack_chance = 0.5;    // higher chance to attack because moving
	game::self ().set (&qfields::ad_attack_chance, 0.5f);
	// self.ad_attack_track = self.enemy.origin; // reset enemy origin ready for tracking
	v0 = E (E (G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_attack_track, v0);
	// ad_dcrossbow_checkattack();    // Start tracking the player
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:414
static void ad_dcrossbow_slide4_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slide4 =[ $tslide4, ad_dcrossbow_slide5 ] {ad_ai_run_slide(2);ad_dcrossbow_checkattack();ad_monster_footstep(ad_FALSE);};
	qc::ad_ai_run_slide (game::self (), 2.0f);
	qc::ad_dcrossbow_checkattack ();
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
}

// ad/ad_mon_dcrossbow.qc:418
static void ad_dcrossbow_slide8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slide8 =[ $tslide8, ad_dcrossbow_slide1 ] {ad_ai_run_slide(2);
	float t0;
	qc::ad_ai_run_slide (game::self (), 2.0f);
	// if (!ad_visblocked_wide(self.enemy, '0 0 28', '0 0 0')) self.think = ad_dcrossbow_hold1;
	t0 = qc::ad_visblocked_wide (game::self (),
	                             Ent (QI (E (G->self)->enemy.bits ())),
	                             glm::vec3 (0.0f, 0.0f, 28.0f),
	                             glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_dcrossbow_hold1);
		// };
		return;
	}
	// else ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:425
static void ad_dcrossbow_slideup1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slideup1 =[ $tready1, ad_dcrossbow_slideup2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Crossbow animation state
	self.set (&qfields::ad_weaponstate, G->TRUE_);
	// self.lefty = rint(random());  // Randomize strafe direction
	self.set (&qfields::lefty, qbi::rint (qbi::random ()));
	// };
}

// ad/ad_mon_dcrossbow.qc:434
static void ad_dcrossbow_slideup7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_slideup7 =[ $tready7, ad_dcrossbow_slide1 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;   // Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
	// self.ad_weaponstate = ad_CROSS_UP;  // Crossbow animation in correct state for slide/hold
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_dcrossbow.qc:441
void ad_dcrossbow_checkslide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_checkslide);
	// if (self.ad_weaponstate == ad_CROSS_DOWN) ad_dcrossbow_slideup1();
	if (E (G->self)->ad_weaponstate == G->TRUE_)
	{
		game::playFrame (G->ad_dcrossbow_slideup1);
		// };
		return;
	}
	// else ad_dcrossbow_slide1();
	game::playFrame (G->ad_dcrossbow_slide1);
	// };
}

// ad/ad_mon_dcrossbow.qc:449
static void ad_dcrossbow_hold1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_hold1 =[ $thold1, ad_dcrossbow_hold2 ] {ad_ai_face();
	glm::vec3 v0;
	qc::ad_ai_face (game::self ());
	// self.ad_attack_state = ad_AS_MISSILE;   // Update type of attack
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.ad_attack_chance < 0) self.ad_attack_chance = 0.5;
	if (E (G->self)->ad_attack_chance < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_chance, 0.5f);
		// else self.ad_attack_chance = 0;   // Initial chance of attack is low
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// self.ad_attack_track = self.enemy.origin; // reset enemy origin ready for tracking
	}
	v0 = E (E (G->self)->enemy)->origin;
	game::self ().set (&qfields::ad_attack_track, v0);
	// ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:461
static void ad_dcrossbow_hold6_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_hold6 =[ $thold6, ad_dcrossbow_hold1 ] {
	float t0;
	// if (random() < 0.5) self.think = ad_dcrossbow_slide1;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_dcrossbow_slide1);
		// };
		return;
	}
	// else ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack ();
	// };
}

// ad/ad_mon_dcrossbow.qc:468
static void ad_dcrossbow_ready1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_ready1 =[ $tready1, ad_dcrossbow_ready2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Crossbow animation state
	self.set (&qfields::ad_weaponstate, G->TRUE_);
	// self.lefty = rint(random());  // Randomize strafe direction
	self.set (&qfields::lefty, qbi::rint (qbi::random ()));
	// };
}

// ad/ad_mon_dcrossbow.qc:477
static void ad_dcrossbow_ready7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_ready7 =[ $tready7, ad_dcrossbow_hold1 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT; // Don't exit straight away
	self.set (&qfields::ad_weaponswitch, G->time + G->TRUE_);
	// self.ad_weaponstate = ad_CROSS_UP;    // Crossbow animation in correct state for slide/hold
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_dcrossbow.qc:507
static void ad_dcrossbow_smash7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dcrossbow_smash7 =[ $smash8, ad_dcrossbow_smash8 ] {ad_monster_footstep(ad_FALSE);self.ad_meleecontact=ad_TRUE;ad_ai_meleesmash(15);};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (15.0f);
}

// ad/ad_mon_dcrossbow.qc:508
static void ad_dcrossbow_smash8_act (Ent)
{
	// void() ad_dcrossbow_smash8 =[ $smash9, ad_dcrossbow_smash9 ] {ad_ai_charge(3);ad_ai_melee();self.ad_meleecontact=ad_FALSE;};
	qc::ad_ai_charge (game::self (), 3.0f);
	qc::ad_ai_melee ();
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_dcrossbow.qc:515
void ad_dcrossbow_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_melee);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dcrossbow_slice1();
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (G->ad_dcrossbow_slice1, self);
		// };
		return;
	}
	// else { ad_dcrossbow_smash1(); self.ad_meleeattack = 0; }
	game::playFrame (G->ad_dcrossbow_smash1, self);
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_dcrossbow.qc:524
void ad_dcrossbow_checkmelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_checkmelee);
	float t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.enemy.health < 1) ad_ai_run(0);
	if (E (E (G->self)->enemy)->health < 1.0f)
	{
		qc::ad_ai_run (0.0f);
		// };
		return;
	}
	// if (!ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	if (!QI (t0))
	{
		// self.ad_attack_chance = -1; // Start with higher percentage
		game::self ().set (&qfields::ad_attack_chance, -1.0f);
		// ad_dcrossbow_ready1();   // Raise up crossbow ready
		game::playFrame (G->ad_dcrossbow_ready1);
		// };
		return;
	}
	// else ad_dcrossbow_melee();
	qc::ad_dcrossbow_melee (game::self ());
	// };
}

// ad/ad_mon_dcrossbow.qc:561
void ad_dcrossbow_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_pain);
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
			// if (random() < 0.85) ad_dcrossbow_painA1 (); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_dcrossbow_painA1, self);
				// else {
				return;
			}
			// ad_dcrossbow_painD1 ();   // Cool stumble, hand over mouth
			game::playFrame (G->ad_dcrossbow_painD1, self);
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
			// ad_dcrossbow_painD1 ();
			game::playFrame (G->ad_dcrossbow_painD1, self);
		}
		// };
	}
}

// ad/ad_mon_dcrossbow.qc:588
static void ad_dcrossbow_die3_act (Ent)
{
	// void() ad_dcrossbow_die3 =[ $death3, ad_dcrossbow_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dcrossbow.qc:594
static void ad_dcrossbow_die8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dcrossbow_die8 =[ $death8, ad_dcrossbow_die9 ] {ad_ai_forward(10);
	qc::ad_ai_forward (self, 10.0f);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
}

// ad/ad_mon_dcrossbow.qc:624
void ad_dcrossbow_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "knight/kdeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::knight_kdeath_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dcrossbow_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dcrossbow_die1);
			// };
			return;
		}
		// else ad_dcrossbow_dieb1 ();
		game::playFrame (G->ad_dcrossbow_dieb1);
	}
	// };
}

// ad/ad_mon_dcrossbow.qc:641
void ad_dcrossbow_crossbow_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dcrossbow_crossbow_sound);
	// sound (self, ad_CHAN_WEAPON, "weapons/crossbow_swipe.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_crossbow_swipe_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_dcrossbow.qc:649
void ad_monster_dcrossbow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dcrossbow);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_CROSSBOW)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->FL_CLIENT_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.mdl = "progs/mon_dcrossbow.mdl";   // crossbow guy
	game::self ().set (&qfields::mdl, qstr::progs_mon_dcrossbow_mdl);
	// self.ad_headmdl = "progs/h_dcrossbow.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dcrossbow_mdl);
	// self.ad_gib1mdl = "progs/w_dcrossbow.mdl";   // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_dcrossbow_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_BOLT1);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT1));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	game::self ().set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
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
	// self.ad_idle_sound = "dknight/dcross_idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::dknight_dcross_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_idle_soundcom = "dknight/dcross_idlecom.wav";
	game::self ().set (&qfields::ad_idle_soundcom, qstr::dknight_dcross_idlecom_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (E (G->self)->ad_idle_soundcom);
	// self.ad_pain_sound = "knight/khurt.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound ("knight/kdeath.wav");
	bi::precache_sound (qstr::knight_kdeath_wav);
	// precache_sound ("weapons/bolt_hit1.wav");
	bi::precache_sound (qstr::weapons_bolt_hit1_wav);
	// precache_sound ("weapons/bolt_hit2.wav");
	bi::precache_sound (qstr::weapons_bolt_hit2_wav);
	// precache_sound ("weapons/bolt_hit3.wav");
	bi::precache_sound (qstr::weapons_bolt_hit3_wav);
	// precache_sound ("weapons/bolt_hit4.wav");
	bi::precache_sound (qstr::weapons_bolt_hit4_wav);
	// precache_sound ("weapons/crossbow_fire.wav");
	bi::precache_sound (qstr::weapons_crossbow_fire_wav);
	// precache_sound ("weapons/crossbow_swipe.wav");
	bi::precache_sound (qstr::weapons_crossbow_swipe_wav);
	// self.ad_meleehitsound = "weapons/crossbow_hit1.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::weapons_crossbow_hit1_wav);
	// precache_sound (self.ad_meleehitsound);
	bi::precache_sound (E (G->self)->ad_meleehitsound);
	// self.ad_sight_sound = "weapons/crossbow_rdy.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::weapons_crossbow_rdy_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_BOLT2); // Green poison bolt
		bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT2));
		// self.skin = self.ad_exactskin = 1;  // Greener Green+++ Skin!?!
		game::self ().set (&qfields::ad_exactskin, 1.0f);
		game::self ().set (&qfields::skin, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 75.0f);
	}
	// self.ad_gibhealth = -25;    // Can be gib from a rocket/grenade
	game::self ().set (&qfields::ad_gibhealth, -25.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;
	game::self ().set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_longanim = ad_TRUE;
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Maintain crossbow state
	game::self ().set (&qfields::ad_weaponstate, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	game::self ().set (&qfields::ad_meleerange, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '20 12 28'; // Where to fire bolt from
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 12.0f, 28.0f));
	// self.ad_deathstring = " was skewered by a Crossbow Knight\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_skewered_by_a_crossbow_knight);
	// if (self.spawnflags & ad_MON_DCROSSSNIPER)
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_enemymaxdist = ad_TRUE;
		game::self ().set (&qfields::ad_enemymaxdist, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DCrossCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DCrossCheckAttack);
	// self.ad_th_stand = ad_dcrossbow_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_dcrossbow_stand1);
	// self.ad_th_walk = ad_dcrossbow_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_dcrossbow_walk1);
	// self.ad_th_run = ad_dcrossbow_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_dcrossbow_run1);
	// self.ad_th_melee = ad_dcrossbow_melee;
	game::self ().set (&qfields::ad_th_melee, G->ad_dcrossbow_melee);
	// self.ad_th_missile = ad_dcrossbow_ready1;
	game::self ().set (&qfields::ad_th_missile, G->ad_dcrossbow_ready1);
	// self.ad_th_slide = ad_dcrossbow_checkslide;
	game::self ().set (&qfields::ad_th_slide, G->ad_dcrossbow_checkslide);
	// self.ad_th_pain = ad_dcrossbow_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_dcrossbow_pain);
	// self.ad_th_die = ad_dcrossbow_die;
	game::self ().set (&qfields::ad_th_die, G->ad_dcrossbow_die);
	// self.ad_classtype = ad_CT_MONDCROSS;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDCROSS);
	// self.ad_classgroup = ad_CG_KNIGHT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_KNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dcrossbow[] = {
	// ad/ad_mon_dcrossbow.qc:104
	{fnum::ad_dcrossbow_standA1, 10, fnum::ad_dcrossbow_standA2, [] (Ent) { qc::ad_ai_stand (); }}, // $standA1
	{fnum::ad_dcrossbow_standA2, 11, fnum::ad_dcrossbow_standA3, [] (Ent) { qc::ad_ai_stand (); }}, // $standA2
	{fnum::ad_dcrossbow_standA3, 12, fnum::ad_dcrossbow_standA4, [] (Ent) { qc::ad_ai_stand (); }}, // $standA3
	{fnum::ad_dcrossbow_standA4, 13, fnum::ad_dcrossbow_standA5, [] (Ent) { qc::ad_ai_stand (); }}, // $standA4
	{fnum::ad_dcrossbow_standA5, 14, fnum::ad_dcrossbow_standA6, [] (Ent) { qc::ad_ai_stand (); }}, // $standA5
	{fnum::ad_dcrossbow_standA6, 15, fnum::ad_dcrossbow_standA7, [] (Ent) { qc::ad_ai_stand (); }}, // $standA6
	{fnum::ad_dcrossbow_standA7, 16, fnum::ad_dcrossbow_standA8, [] (Ent) { qc::ad_ai_stand (); }}, // $standA7
	{fnum::ad_dcrossbow_standA8, 17, fnum::ad_dcrossbow_standA9, [] (Ent) { qc::ad_ai_stand (); }}, // $standA8
	{fnum::ad_dcrossbow_standA9, 18, fnum::ad_dcrossbow_standA10, [] (Ent) { qc::ad_ai_stand (); }}, // $standA9
	{fnum::ad_dcrossbow_standA10, 19, fnum::ad_dcrossbow_standA11, [] (Ent) { qc::ad_ai_stand (); }}, // $standA10
	{fnum::ad_dcrossbow_standA11, 20, fnum::ad_dcrossbow_standA12, [] (Ent) { qc::ad_ai_stand (); }}, // $standA11
	{fnum::ad_dcrossbow_standA12, 21, fnum::ad_dcrossbow_standA13, [] (Ent) { qc::ad_ai_stand (); }}, // $standA12
	{fnum::ad_dcrossbow_standA13, 22, fnum::ad_dcrossbow_standA14, [] (Ent) { qc::ad_ai_stand (); }}, // $standA13
	{fnum::ad_dcrossbow_standA14, 23, fnum::ad_dcrossbow_standA15, [] (Ent) { qc::ad_ai_stand (); }}, // $standA14
	{fnum::ad_dcrossbow_standA15, 24, fnum::ad_dcrossbow_standA16, [] (Ent) { qc::ad_ai_stand (); }}, // $standA15
	{fnum::ad_dcrossbow_standA16, 25, fnum::ad_dcrossbow_standA17, [] (Ent) { qc::ad_ai_stand (); }}, // $standA16
	{fnum::ad_dcrossbow_standA17, 26, fnum::ad_dcrossbow_standA18, [] (Ent) { qc::ad_ai_stand (); }}, // $standA17
	{fnum::ad_dcrossbow_standA18, 27, fnum::ad_dcrossbow_standA19, [] (Ent) { qc::ad_ai_stand (); }}, // $standA18
	{fnum::ad_dcrossbow_standA19, 28, fnum::ad_dcrossbow_standA20, [] (Ent) { qc::ad_ai_stand (); }}, // $standA19
	{fnum::ad_dcrossbow_standA20, 29, fnum::ad_dcrossbow_standA21, [] (Ent) { qc::ad_ai_stand (); }}, // $standA20
	{fnum::ad_dcrossbow_standA21, 30, fnum::ad_dcrossbow_standA22, [] (Ent) { qc::ad_ai_stand (); }}, // $standA21
	{fnum::ad_dcrossbow_standA22, 31, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standA22

	// ad/ad_mon_dcrossbow.qc:128
	{fnum::ad_dcrossbow_standB1, 32, fnum::ad_dcrossbow_standB2, [] (Ent) { qc::ad_ai_stand (); }}, // $standB1
	{fnum::ad_dcrossbow_standB2, 33, fnum::ad_dcrossbow_standB3, [] (Ent) { qc::ad_ai_stand (); }}, // $standB2
	{fnum::ad_dcrossbow_standB3, 34, fnum::ad_dcrossbow_standB4, [] (Ent) { qc::ad_ai_stand (); }}, // $standB3
	{fnum::ad_dcrossbow_standB4, 35, fnum::ad_dcrossbow_standB5, [] (Ent) { qc::ad_ai_stand (); }}, // $standB4
	{fnum::ad_dcrossbow_standB5, 36, fnum::ad_dcrossbow_standB6, [] (Ent) { qc::ad_ai_stand (); }}, // $standB5
	{fnum::ad_dcrossbow_standB6, 37, fnum::ad_dcrossbow_standB7, [] (Ent) { qc::ad_ai_stand (); }}, // $standB6
	{fnum::ad_dcrossbow_standB7, 38, fnum::ad_dcrossbow_standB8, [] (Ent) { qc::ad_ai_stand (); }}, // $standB7
	{fnum::ad_dcrossbow_standB8, 39, fnum::ad_dcrossbow_standB9, [] (Ent) { qc::ad_ai_stand (); }}, // $standB8
	{fnum::ad_dcrossbow_standB9, 40, fnum::ad_dcrossbow_standB10, [] (Ent) { qc::ad_ai_stand (); }}, // $standB9
	{fnum::ad_dcrossbow_standB10, 41, fnum::ad_dcrossbow_standB11, [] (Ent) { qc::ad_ai_stand (); }}, // $standB10
	{fnum::ad_dcrossbow_standB11, 42, fnum::ad_dcrossbow_standB12, [] (Ent) { qc::ad_ai_stand (); }}, // $standB11
	{fnum::ad_dcrossbow_standB12, 43, fnum::ad_dcrossbow_standB13, [] (Ent) { qc::ad_ai_stand (); }}, // $standB12
	{fnum::ad_dcrossbow_standB13, 44, fnum::ad_dcrossbow_standB14, [] (Ent) { qc::ad_ai_stand (); }}, // $standB13
	{fnum::ad_dcrossbow_standB14, 45, fnum::ad_dcrossbow_standB15, [] (Ent) { qc::ad_ai_stand (); }}, // $standB14
	{fnum::ad_dcrossbow_standB15, 46, fnum::ad_dcrossbow_standB16, [] (Ent) { qc::ad_ai_stand (); }}, // $standB15
	{fnum::ad_dcrossbow_standB16, 47, fnum::ad_dcrossbow_standB17, [] (Ent) { qc::ad_ai_stand (); }}, // $standB16
	{fnum::ad_dcrossbow_standB17, 48, fnum::ad_dcrossbow_standB18, [] (Ent) { qc::ad_ai_stand (); }}, // $standB17
	{fnum::ad_dcrossbow_standB18, 49, fnum::ad_dcrossbow_standB19, [] (Ent) { qc::ad_ai_stand (); }}, // $standB18
	{fnum::ad_dcrossbow_standB19, 50, fnum::ad_dcrossbow_standB20, [] (Ent) { qc::ad_ai_stand (); }}, // $standB19
	{fnum::ad_dcrossbow_standB20, 51, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standB20

	// ad/ad_mon_dcrossbow.qc:150
	{fnum::ad_dcrossbow_standC1, 161, fnum::ad_dcrossbow_standC2, [] (Ent) { qc::ad_ai_stand (); }}, // $tready1
	{fnum::ad_dcrossbow_standC2, 162, fnum::ad_dcrossbow_standC3, [] (Ent) { qc::ad_ai_stand (); }}, // $tready2
	{fnum::ad_dcrossbow_standC3, 163, fnum::ad_dcrossbow_standC4, [] (Ent) { qc::ad_ai_stand (); }}, // $tready3
	{fnum::ad_dcrossbow_standC4, 164, fnum::ad_dcrossbow_standC5, [] (Ent) { qc::ad_ai_stand (); }}, // $tready4
	{fnum::ad_dcrossbow_standC5, 165, fnum::ad_dcrossbow_standC6, [] (Ent) { qc::ad_ai_stand (); }}, // $tready5
	{fnum::ad_dcrossbow_standC6, 166, fnum::ad_dcrossbow_standC7, [] (Ent) { qc::ad_ai_stand (); }}, // $tready6
	{fnum::ad_dcrossbow_standC7, 167, fnum::ad_dcrossbow_standC8, [] (Ent) { qc::ad_ai_stand (); }}, // $tready7
	{fnum::ad_dcrossbow_standC8, 168, fnum::ad_dcrossbow_standC9, [] (Ent) { qc::ad_ai_stand (); }}, // $thold1
	{fnum::ad_dcrossbow_standC9, 169, fnum::ad_dcrossbow_standC10, [] (Ent) { qc::ad_ai_stand (); }}, // $thold2
	{fnum::ad_dcrossbow_standC10, 170, fnum::ad_dcrossbow_standC11, [] (Ent) { qc::ad_ai_stand (); }}, // $thold3
	{fnum::ad_dcrossbow_standC11, 171, fnum::ad_dcrossbow_standC12, [] (Ent) { qc::ad_ai_stand (); }}, // $thold4
	{fnum::ad_dcrossbow_standC12, 172, fnum::ad_dcrossbow_standC13, [] (Ent) { qc::ad_ai_stand (); }}, // $thold5
	{fnum::ad_dcrossbow_standC13, 173, fnum::ad_dcrossbow_standC14, [] (Ent) { qc::ad_ai_stand (); }}, // $thold6
	{fnum::ad_dcrossbow_standC14, 193, fnum::ad_dcrossbow_standC15, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop1
	{fnum::ad_dcrossbow_standC15, 194, fnum::ad_dcrossbow_standC16, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop2
	{fnum::ad_dcrossbow_standC16, 195, fnum::ad_dcrossbow_standC17, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop3
	{fnum::ad_dcrossbow_standC17, 196, fnum::ad_dcrossbow_standC18, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop4
	{fnum::ad_dcrossbow_standC18, 197, fnum::ad_dcrossbow_standC19, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop5
	{fnum::ad_dcrossbow_standC19, 198, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $tstop6

	// ad/ad_mon_dcrossbow.qc:171
	{fnum::ad_dcrossbow_standD1, 52, fnum::ad_dcrossbow_standD2, [] (Ent) { qc::ad_ai_stand (); }}, // $standD1
	{fnum::ad_dcrossbow_standD2, 53, fnum::ad_dcrossbow_standD3, [] (Ent) { qc::ad_ai_stand (); }}, // $standD2
	{fnum::ad_dcrossbow_standD3, 54, fnum::ad_dcrossbow_standD4, [] (Ent) { qc::ad_ai_stand (); }}, // $standD3
	{fnum::ad_dcrossbow_standD4, 55, fnum::ad_dcrossbow_standD5, [] (Ent) { qc::ad_ai_stand (); }}, // $standD4
	{fnum::ad_dcrossbow_standD5, 56, fnum::ad_dcrossbow_standD6, [] (Ent) { qc::ad_ai_stand (); }}, // $standD5
	{fnum::ad_dcrossbow_standD6, 57, fnum::ad_dcrossbow_standD7, [] (Ent) { qc::ad_ai_stand (); }}, // $standD6
	{fnum::ad_dcrossbow_standD7, 58, fnum::ad_dcrossbow_standD8, [] (Ent) { qc::ad_ai_stand (); }}, // $standD7
	{fnum::ad_dcrossbow_standD8, 59, fnum::ad_dcrossbow_standD9, [] (Ent) { qc::ad_ai_stand (); }}, // $standD8
	{fnum::ad_dcrossbow_standD9, 60, fnum::ad_dcrossbow_standD10, [] (Ent) { qc::ad_ai_stand (); }}, // $standD9
	{fnum::ad_dcrossbow_standD10, 61, fnum::ad_dcrossbow_standD11, [] (Ent) { qc::ad_ai_stand (); }}, // $standD10
	{fnum::ad_dcrossbow_standD11, 62, fnum::ad_dcrossbow_standD12, [] (Ent) { qc::ad_ai_stand (); }}, // $standD11
	{fnum::ad_dcrossbow_standD12, 63, fnum::ad_dcrossbow_standD13, [] (Ent) { qc::ad_ai_stand (); }}, // $standD12
	{fnum::ad_dcrossbow_standD13, 64, fnum::ad_dcrossbow_standD14, [] (Ent) { qc::ad_ai_stand (); }}, // $standD13
	{fnum::ad_dcrossbow_standD14, 65, fnum::ad_dcrossbow_standD15, [] (Ent) { qc::ad_ai_stand (); }}, // $standD14
	{fnum::ad_dcrossbow_standD15, 66, fnum::ad_dcrossbow_standD16, [] (Ent) { qc::ad_ai_stand (); }}, // $standD15
	{fnum::ad_dcrossbow_standD16, 67, fnum::ad_dcrossbow_standD17, [] (Ent) { qc::ad_ai_stand (); }}, // $standD16
	{fnum::ad_dcrossbow_standD17, 68, fnum::ad_dcrossbow_standD18, [] (Ent) { qc::ad_ai_stand (); }}, // $standD17
	{fnum::ad_dcrossbow_standD18, 69, fnum::ad_dcrossbow_standD19, [] (Ent) { qc::ad_ai_stand (); }}, // $standD18
	{fnum::ad_dcrossbow_standD19, 70, fnum::ad_dcrossbow_standD20, [] (Ent) { qc::ad_ai_stand (); }}, // $standD19
	{fnum::ad_dcrossbow_standD20, 71, fnum::ad_dcrossbow_standD21, [] (Ent) { qc::ad_ai_stand (); }}, // $standD20
	{fnum::ad_dcrossbow_standD21, 72, fnum::ad_dcrossbow_standD22, [] (Ent) { qc::ad_ai_stand (); }}, // $standD21
	{fnum::ad_dcrossbow_standD22, 73, fnum::ad_dcrossbow_standD23, [] (Ent) { qc::ad_ai_stand (); }}, // $standD22
	{fnum::ad_dcrossbow_standD23, 74, fnum::ad_dcrossbow_standD24, [] (Ent) { qc::ad_ai_stand (); }}, // $standD23
	{fnum::ad_dcrossbow_standD24, 75, fnum::ad_dcrossbow_standD25, [] (Ent) { qc::ad_ai_stand (); }}, // $standD24
	{fnum::ad_dcrossbow_standD25, 76, fnum::ad_dcrossbow_standD26, [] (Ent) { qc::ad_ai_stand (); }}, // $standD25
	{fnum::ad_dcrossbow_standD26, 77, fnum::ad_dcrossbow_standD27, [] (Ent) { qc::ad_ai_stand (); }}, // $standD26
	{fnum::ad_dcrossbow_standD27, 78, fnum::ad_dcrossbow_standD28, [] (Ent) { qc::ad_ai_stand (); }}, // $standD27
	{fnum::ad_dcrossbow_standD28, 79, fnum::ad_dcrossbow_standD29, [] (Ent) { qc::ad_ai_stand (); }}, // $standD28
	{fnum::ad_dcrossbow_standD29, 80, fnum::ad_dcrossbow_standD30, [] (Ent) { qc::ad_ai_stand (); }}, // $standD29
	{fnum::ad_dcrossbow_standD30, 81, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standD30

	// ad/ad_mon_dcrossbow.qc:203
	{fnum::ad_dcrossbow_standE1, 82, fnum::ad_dcrossbow_standE2, [] (Ent) { qc::ad_ai_stand (); }}, // $standE1
	{fnum::ad_dcrossbow_standE2, 83, fnum::ad_dcrossbow_standE3, [] (Ent) { qc::ad_ai_stand (); }}, // $standE2
	{fnum::ad_dcrossbow_standE3, 84, fnum::ad_dcrossbow_standE4, [] (Ent) { qc::ad_ai_stand (); }}, // $standE3
	{fnum::ad_dcrossbow_standE4, 85, fnum::ad_dcrossbow_standE5, [] (Ent) { qc::ad_ai_stand (); }}, // $standE4
	{fnum::ad_dcrossbow_standE5, 86, fnum::ad_dcrossbow_standE6, [] (Ent) { qc::ad_ai_stand (); }}, // $standE5
	{fnum::ad_dcrossbow_standE6, 87, fnum::ad_dcrossbow_standE7, [] (Ent) { qc::ad_ai_stand (); }}, // $standE6
	{fnum::ad_dcrossbow_standE7, 88, fnum::ad_dcrossbow_standE8, [] (Ent) { qc::ad_ai_stand (); }}, // $standE7
	{fnum::ad_dcrossbow_standE8, 89, fnum::ad_dcrossbow_standE9, [] (Ent) { qc::ad_ai_stand (); }}, // $standE8
	{fnum::ad_dcrossbow_standE9, 90, fnum::ad_dcrossbow_standE10, [] (Ent) { qc::ad_ai_stand (); }}, // $standE9
	{fnum::ad_dcrossbow_standE10, 91, fnum::ad_dcrossbow_standE11, [] (Ent) { qc::ad_ai_stand (); }}, // $standE10
	{fnum::ad_dcrossbow_standE11, 92, fnum::ad_dcrossbow_standE12, [] (Ent) { qc::ad_ai_stand (); }}, // $standE11
	{fnum::ad_dcrossbow_standE12, 93, fnum::ad_dcrossbow_standE13, [] (Ent) { qc::ad_ai_stand (); }}, // $standE12
	{fnum::ad_dcrossbow_standE13, 94, fnum::ad_dcrossbow_standE14, [] (Ent) { qc::ad_ai_stand (); }}, // $standE13
	{fnum::ad_dcrossbow_standE14, 95, fnum::ad_dcrossbow_standE15, [] (Ent) { qc::ad_ai_stand (); }}, // $standE14
	{fnum::ad_dcrossbow_standE15, 96, fnum::ad_dcrossbow_standE16, [] (Ent) { qc::ad_ai_stand (); }}, // $standE15
	{fnum::ad_dcrossbow_standE16, 97, fnum::ad_dcrossbow_standE17, [] (Ent) { qc::ad_ai_stand (); }}, // $standE16
	{fnum::ad_dcrossbow_standE17, 98, fnum::ad_dcrossbow_standE18, [] (Ent) { qc::ad_ai_stand (); }}, // $standE17
	{fnum::ad_dcrossbow_standE18, 99, fnum::ad_dcrossbow_standE19, [] (Ent) { qc::ad_ai_stand (); }}, // $standE18
	{fnum::ad_dcrossbow_standE19, 100, fnum::ad_dcrossbow_standE20, [] (Ent) { qc::ad_ai_stand (); }}, // $standE19
	{fnum::ad_dcrossbow_standE20, 101, fnum::ad_dcrossbow_standE21, [] (Ent) { qc::ad_ai_stand (); }}, // $standE20
	{fnum::ad_dcrossbow_standE21, 102, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standE21

	// ad/ad_mon_dcrossbow.qc:226
	{fnum::ad_dcrossbow_standF1, 103, fnum::ad_dcrossbow_standF2, [] (Ent) { qc::ad_ai_stand (); }}, // $standF1
	{fnum::ad_dcrossbow_standF2, 104, fnum::ad_dcrossbow_standF3, [] (Ent) { qc::ad_ai_stand (); }}, // $standF2
	{fnum::ad_dcrossbow_standF3, 105, fnum::ad_dcrossbow_standF4, [] (Ent) { qc::ad_ai_stand (); }}, // $standF3
	{fnum::ad_dcrossbow_standF4, 106, fnum::ad_dcrossbow_standF5, [] (Ent) { qc::ad_ai_stand (); }}, // $standF4
	{fnum::ad_dcrossbow_standF5, 107, fnum::ad_dcrossbow_standF6, [] (Ent) { qc::ad_ai_stand (); }}, // $standF5
	{fnum::ad_dcrossbow_standF6, 108, fnum::ad_dcrossbow_standF7, [] (Ent) { qc::ad_ai_stand (); }}, // $standF6
	{fnum::ad_dcrossbow_standF7, 109, fnum::ad_dcrossbow_standF8, [] (Ent) { qc::ad_ai_stand (); }}, // $standF7
	{fnum::ad_dcrossbow_standF8, 110, fnum::ad_dcrossbow_standF9, [] (Ent) { qc::ad_ai_stand (); }}, // $standF8
	{fnum::ad_dcrossbow_standF9, 111, fnum::ad_dcrossbow_standF10, [] (Ent) { qc::ad_ai_stand (); }}, // $standF9
	{fnum::ad_dcrossbow_standF10, 112, fnum::ad_dcrossbow_standF11, [] (Ent) { qc::ad_ai_stand (); }}, // $standF10
	{fnum::ad_dcrossbow_standF11, 113, fnum::ad_dcrossbow_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $standF11

	// ad/ad_mon_dcrossbow.qc:239
	{fnum::ad_dcrossbow_stand1, 0, fnum::ad_dcrossbow_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dcrossbow_stand2, 1, fnum::ad_dcrossbow_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dcrossbow_stand3, 2, fnum::ad_dcrossbow_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dcrossbow_stand4, 3, fnum::ad_dcrossbow_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dcrossbow_stand5, 4, fnum::ad_dcrossbow_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dcrossbow_stand6, 5, fnum::ad_dcrossbow_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dcrossbow_stand7, 6, fnum::ad_dcrossbow_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dcrossbow_stand8, 7, fnum::ad_dcrossbow_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dcrossbow_stand9, 8, fnum::ad_dcrossbow_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_dcrossbow_stand10, 9, fnum::ad_dcrossbow_stand1, ad_dcrossbow_stand10_act}, // $stand10

	// ad/ad_mon_dcrossbow.qc:267
	{fnum::ad_dcrossbow_walk1, 114, fnum::ad_dcrossbow_walk2, ad_dcrossbow_walk1_act}, // $walk1
	{fnum::ad_dcrossbow_walk2, 115, fnum::ad_dcrossbow_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dcrossbow_walk3, 116, fnum::ad_dcrossbow_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dcrossbow_walk4, 117, fnum::ad_dcrossbow_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dcrossbow_walk5, 118, fnum::ad_dcrossbow_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dcrossbow_walk6, 119, fnum::ad_dcrossbow_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dcrossbow_walk7, 120, fnum::ad_dcrossbow_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dcrossbow_walk8, 121, fnum::ad_dcrossbow_walk9, [] (Ent) { QCPP_VM (); qc::ad_ai_walk (3.0f); qc::ad_monster_footstep (game::self (), G->cVR_OffHand); }}, // $walk8
	{fnum::ad_dcrossbow_walk9, 122, fnum::ad_dcrossbow_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dcrossbow_walk10, 123, fnum::ad_dcrossbow_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dcrossbow_walk11, 124, fnum::ad_dcrossbow_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dcrossbow_walk12, 125, fnum::ad_dcrossbow_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dcrossbow_walk13, 126, fnum::ad_dcrossbow_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dcrossbow_walk14, 127, fnum::ad_dcrossbow_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dcrossbow.qc:286
	{fnum::ad_dcrossbow_run1, 128, fnum::ad_dcrossbow_run2, ad_dcrossbow_run1_act}, // $run1
	{fnum::ad_dcrossbow_run2, 129, fnum::ad_dcrossbow_run3, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run2
	{fnum::ad_dcrossbow_run3, 130, fnum::ad_dcrossbow_run4, [] (Ent) { qc::ad_ai_run (7.0f); }}, // $run3
	{fnum::ad_dcrossbow_run4, 131, fnum::ad_dcrossbow_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run4
	{fnum::ad_dcrossbow_run5, 132, fnum::ad_dcrossbow_run6, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run5
	{fnum::ad_dcrossbow_run6, 133, fnum::ad_dcrossbow_run1, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $run6

	// ad/ad_mon_dcrossbow.qc:297
	{fnum::ad_dcrossbow_stop1, 193, fnum::ad_dcrossbow_stop2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_); }}, // $tstop1
	{fnum::ad_dcrossbow_stop2, 194, fnum::ad_dcrossbow_stop3}, // $tstop2
	{fnum::ad_dcrossbow_stop3, 195, fnum::ad_dcrossbow_stop4}, // $tstop3
	{fnum::ad_dcrossbow_stop4, 196, fnum::ad_dcrossbow_stop5}, // $tstop4
	{fnum::ad_dcrossbow_stop5, 197, fnum::ad_dcrossbow_stop6}, // $tstop5
	{fnum::ad_dcrossbow_stop6, 198, fnum::ad_dcrossbow_stop7}, // $tstop6
	{fnum::ad_dcrossbow_stop7, 199, fnum::ad_dcrossbow_run1, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_weaponstate, G->TRUE_); }}, // $tstop7

	// ad/ad_mon_dcrossbow.qc:341
	{fnum::ad_dcrossbow_fire1, 174, fnum::ad_dcrossbow_fire2, [] (Ent self) { qc::ad_dcrossbow_shot (self); }}, // $tfire1
	{fnum::ad_dcrossbow_fire2, 175, fnum::ad_dcrossbow_fire3, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire2
	{fnum::ad_dcrossbow_fire3, 176, fnum::ad_dcrossbow_fire5, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire3
	{fnum::ad_dcrossbow_fire5, 177, fnum::ad_dcrossbow_fire7}, // $tfire5
	{fnum::ad_dcrossbow_fire7, 178, fnum::ad_dcrossbow_fire9}, // $tfire7
	{fnum::ad_dcrossbow_fire9, 179, fnum::ad_dcrossbow_fire11}, // $tfire9
	{fnum::ad_dcrossbow_fire11, 180, fnum::ad_dcrossbow_fire12}, // $tfire11
	{fnum::ad_dcrossbow_fire12, 181, fnum::ad_dcrossbow_fire13}, // $tfire12
	{fnum::ad_dcrossbow_fire13, 182, fnum::ad_dcrossbow_fire14}, // $tfire13
	{fnum::ad_dcrossbow_fire14, 183, fnum::ad_dcrossbow_fire15}, // $tfire14
	{fnum::ad_dcrossbow_fire15, 184, fnum::ad_dcrossbow_fire16, ad_dcrossbow_fire15_act}, // $tfire15
	{fnum::ad_dcrossbow_fire16, 185, fnum::ad_dcrossbow_fire18}, // $tfire16
	{fnum::ad_dcrossbow_fire18, 186, fnum::ad_dcrossbow_fire20}, // $tfire18
	{fnum::ad_dcrossbow_fire20, 187, fnum::ad_dcrossbow_fire22}, // $tfire20
	{fnum::ad_dcrossbow_fire22, 188, fnum::ad_dcrossbow_fire24}, // $tfire22
	{fnum::ad_dcrossbow_fire24, 189, fnum::ad_dcrossbow_fire26}, // $tfire24
	{fnum::ad_dcrossbow_fire26, 190, fnum::ad_dcrossbow_fire28, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire26
	{fnum::ad_dcrossbow_fire28, 191, fnum::ad_dcrossbow_fire30, [] (Ent self) { qc::ad_ai_face (self); }}, // $tfire28
	// Don't exit straight away
	{fnum::ad_dcrossbow_fire30, 192, fnum::ad_dcrossbow_hold1, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); self.set (&qfields::ad_weaponswitch, G->time + G->TRUE_); }}, // $tfire30

	// ad/ad_mon_dcrossbow.qc:406
	{fnum::ad_dcrossbow_slide1, 201, fnum::ad_dcrossbow_slide2, ad_dcrossbow_slide1_act}, // $tslide1
	{fnum::ad_dcrossbow_slide2, 202, fnum::ad_dcrossbow_slide3, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide2
	{fnum::ad_dcrossbow_slide3, 203, fnum::ad_dcrossbow_slide4, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide3
	{fnum::ad_dcrossbow_slide4, 204, fnum::ad_dcrossbow_slide5, ad_dcrossbow_slide4_act}, // $tslide4
	{fnum::ad_dcrossbow_slide5, 205, fnum::ad_dcrossbow_slide6, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide5
	{fnum::ad_dcrossbow_slide6, 206, fnum::ad_dcrossbow_slide7, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide6
	{fnum::ad_dcrossbow_slide7, 207, fnum::ad_dcrossbow_slide8, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); qc::ad_dcrossbow_checkattack (); }}, // $tslide7
	{fnum::ad_dcrossbow_slide8, 208, fnum::ad_dcrossbow_slide1, ad_dcrossbow_slide8_act}, // $tslide8

	// ad/ad_mon_dcrossbow.qc:425
	{fnum::ad_dcrossbow_slideup1, 161, fnum::ad_dcrossbow_slideup2, ad_dcrossbow_slideup1_act}, // $tready1
	{fnum::ad_dcrossbow_slideup2, 162, fnum::ad_dcrossbow_slideup3}, // $tready2
	{fnum::ad_dcrossbow_slideup3, 163, fnum::ad_dcrossbow_slideup4, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready3
	{fnum::ad_dcrossbow_slideup4, 164, fnum::ad_dcrossbow_slideup5}, // $tready4
	{fnum::ad_dcrossbow_slideup5, 165, fnum::ad_dcrossbow_slideup6, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready5
	{fnum::ad_dcrossbow_slideup6, 166, fnum::ad_dcrossbow_slideup7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $tready6
	{fnum::ad_dcrossbow_slideup7, 167, fnum::ad_dcrossbow_slide1, ad_dcrossbow_slideup7_act}, // $tready7

	// ad/ad_mon_dcrossbow.qc:449
	{fnum::ad_dcrossbow_hold1, 168, fnum::ad_dcrossbow_hold2, ad_dcrossbow_hold1_act}, // $thold1
	{fnum::ad_dcrossbow_hold2, 169, fnum::ad_dcrossbow_hold3, [] (Ent) { qc::ad_dcrossbow_checkattack (); }}, // $thold2
	{fnum::ad_dcrossbow_hold3, 170, fnum::ad_dcrossbow_hold4, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dcrossbow_checkattack (); }}, // $thold3
	{fnum::ad_dcrossbow_hold4, 171, fnum::ad_dcrossbow_hold5, [] (Ent) { qc::ad_dcrossbow_checkattack (); }}, // $thold4
	{fnum::ad_dcrossbow_hold5, 172, fnum::ad_dcrossbow_hold6, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dcrossbow_checkattack (); }}, // $thold5
	{fnum::ad_dcrossbow_hold6, 173, fnum::ad_dcrossbow_hold1, ad_dcrossbow_hold6_act}, // $thold6

	// ad/ad_mon_dcrossbow.qc:468
	{fnum::ad_dcrossbow_ready1, 161, fnum::ad_dcrossbow_ready2, ad_dcrossbow_ready1_act}, // $tready1
	{fnum::ad_dcrossbow_ready2, 162, fnum::ad_dcrossbow_ready3}, // $tready2
	{fnum::ad_dcrossbow_ready3, 163, fnum::ad_dcrossbow_ready4, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready3
	{fnum::ad_dcrossbow_ready4, 164, fnum::ad_dcrossbow_ready5}, // $tready4
	{fnum::ad_dcrossbow_ready5, 165, fnum::ad_dcrossbow_ready6, [] (Ent self) { qc::ad_ai_face (self); }}, // $tready5
	{fnum::ad_dcrossbow_ready6, 166, fnum::ad_dcrossbow_ready7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $tready6
	{fnum::ad_dcrossbow_ready7, 167, fnum::ad_dcrossbow_hold1, ad_dcrossbow_ready7_act}, // $tready7

	// ad/ad_mon_dcrossbow.qc:487
	{fnum::ad_dcrossbow_slice1, 135, fnum::ad_dcrossbow_slice2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_weaponstate, G->TRUE_); qc::ad_ai_face (self); }}, // $slice2
	{fnum::ad_dcrossbow_slice2, 136, fnum::ad_dcrossbow_slice3, [] (Ent self) { qc::ad_ai_face (self); qc::ad_dcrossbow_crossbow_sound (self); }}, // $slice3
	{fnum::ad_dcrossbow_slice3, 137, fnum::ad_dcrossbow_slice4, [] (Ent self) { qc::ad_ai_face (self); }}, // $slice4
	{fnum::ad_dcrossbow_slice4, 138, fnum::ad_dcrossbow_slice5, [] (Ent) { qc::ad_ai_melee (); }}, // $slice5
	{fnum::ad_dcrossbow_slice5, 139, fnum::ad_dcrossbow_slice6, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_meleecontact, G->TRUE_); qc::ad_ai_meleesmash (15.0f); }}, // $slice6
	{fnum::ad_dcrossbow_slice6, 140, fnum::ad_dcrossbow_slice7, [] (Ent) { qc::ad_ai_melee (); game::self ().set (&qfields::ad_meleecontact, 0.0f); }}, // $slice7
	{fnum::ad_dcrossbow_slice7, 141, fnum::ad_dcrossbow_slice8}, // $slice8
	{fnum::ad_dcrossbow_slice8, 142, fnum::ad_dcrossbow_slice9}, // $slice9
	{fnum::ad_dcrossbow_slice9, 143, fnum::ad_dcrossbow_slice10}, // $slice10
	{fnum::ad_dcrossbow_slice10, 144, fnum::ad_dcrossbow_slice11, [] (Ent self) { qc::ad_ai_face (self); }}, // $slice11
	{fnum::ad_dcrossbow_slice11, 145, fnum::ad_dcrossbow_slice1, [] (Ent) { qc::ad_dcrossbow_checkmelee (); }}, // $slice12

	// ad/ad_mon_dcrossbow.qc:501
	{fnum::ad_dcrossbow_smash1, 147, fnum::ad_dcrossbow_smash2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_weaponstate, G->TRUE_); qc::ad_ai_charge (self, 1.0f); }}, // $smash2
	{fnum::ad_dcrossbow_smash2, 148, fnum::ad_dcrossbow_smash3, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $smash3
	{fnum::ad_dcrossbow_smash3, 149, fnum::ad_dcrossbow_smash4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 4.0f); }}, // $smash4
	{fnum::ad_dcrossbow_smash4, 150, fnum::ad_dcrossbow_smash5, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash5
	{fnum::ad_dcrossbow_smash5, 151, fnum::ad_dcrossbow_smash6, [] (Ent self) { qc::ad_dcrossbow_crossbow_sound (self); qc::ad_ai_charge (self, 3.0f); }}, // $smash6
	{fnum::ad_dcrossbow_smash6, 152, fnum::ad_dcrossbow_smash7, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); }}, // $smash7
	{fnum::ad_dcrossbow_smash7, 153, fnum::ad_dcrossbow_smash8, ad_dcrossbow_smash7_act}, // $smash8
	{fnum::ad_dcrossbow_smash8, 154, fnum::ad_dcrossbow_smash9, ad_dcrossbow_smash8_act}, // $smash9
	{fnum::ad_dcrossbow_smash9, 155, fnum::ad_dcrossbow_smash10, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash10
	{fnum::ad_dcrossbow_smash10, 157, fnum::ad_dcrossbow_smash11, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash12
	{fnum::ad_dcrossbow_smash11, 158, fnum::ad_dcrossbow_smash1, [] (Ent) { qc::ad_dcrossbow_checkmelee (); }}, // $smash13

	// ad/ad_mon_dcrossbow.qc:542
	{fnum::ad_dcrossbow_painA1, 209, fnum::ad_dcrossbow_painA2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_weaponstate, G->TRUE_); }}, // $painA1
	{fnum::ad_dcrossbow_painA2, 210, fnum::ad_dcrossbow_painA3}, // $painA2
	{fnum::ad_dcrossbow_painA3, 211, fnum::ad_dcrossbow_painA4}, // $painA3
	{fnum::ad_dcrossbow_painA4, 212, fnum::ad_dcrossbow_painA5}, // $painA4
	{fnum::ad_dcrossbow_painA5, 213, fnum::ad_dcrossbow_run1}, // $painA5

	// ad/ad_mon_dcrossbow.qc:548
	{fnum::ad_dcrossbow_painD1, 214, fnum::ad_dcrossbow_painD2, [] (Ent self) { QCPP_VM (); self.set (&qfields::ad_weaponstate, G->TRUE_); }}, // $painD1
	{fnum::ad_dcrossbow_painD2, 215, fnum::ad_dcrossbow_painD3}, // $painD2
	{fnum::ad_dcrossbow_painD3, 216, fnum::ad_dcrossbow_painD4}, // $painD3
	{fnum::ad_dcrossbow_painD4, 217, fnum::ad_dcrossbow_painD5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD4
	{fnum::ad_dcrossbow_painD5, 218, fnum::ad_dcrossbow_painD6}, // $painD5
	{fnum::ad_dcrossbow_painD6, 219, fnum::ad_dcrossbow_painD7}, // $painD6
	{fnum::ad_dcrossbow_painD7, 220, fnum::ad_dcrossbow_painD8}, // $painD7
	{fnum::ad_dcrossbow_painD8, 221, fnum::ad_dcrossbow_painD9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD8
	{fnum::ad_dcrossbow_painD9, 222, fnum::ad_dcrossbow_painD10}, // $painD9
	{fnum::ad_dcrossbow_painD10, 223, fnum::ad_dcrossbow_painD11}, // $painD10
	{fnum::ad_dcrossbow_painD11, 224, fnum::ad_dcrossbow_run1}, // $painD11

	// ad/ad_mon_dcrossbow.qc:586
	{fnum::ad_dcrossbow_die1, 225, fnum::ad_dcrossbow_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dcrossbow_die2, 226, fnum::ad_dcrossbow_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dcrossbow_die3, 227, fnum::ad_dcrossbow_die4, ad_dcrossbow_die3_act}, // $death3
	{fnum::ad_dcrossbow_die4, 228, fnum::ad_dcrossbow_die5}, // $death4
	{fnum::ad_dcrossbow_die5, 229, fnum::ad_dcrossbow_die6}, // $death5
	{fnum::ad_dcrossbow_die6, 230, fnum::ad_dcrossbow_die7}, // $death6
	{fnum::ad_dcrossbow_die7, 231, fnum::ad_dcrossbow_die8}, // $death7
	{fnum::ad_dcrossbow_die8, 232, fnum::ad_dcrossbow_die9, ad_dcrossbow_die8_act}, // $death8
	{fnum::ad_dcrossbow_die9, 233, fnum::ad_dcrossbow_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dcrossbow_die10, 234, fnum::ad_dcrossbow_die11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death10
	{fnum::ad_dcrossbow_die11, 235, fnum::ad_dcrossbow_die11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death11

	// ad/ad_mon_dcrossbow.qc:600
	{fnum::ad_dcrossbow_dieb1, 236, fnum::ad_dcrossbow_dieb2}, // $deathb1
	{fnum::ad_dcrossbow_dieb2, 237, fnum::ad_dcrossbow_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dcrossbow_dieb3, 238, fnum::ad_dcrossbow_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dcrossbow_dieb4, 239, fnum::ad_dcrossbow_dieb5}, // $deathb4
	{fnum::ad_dcrossbow_dieb5, 240, fnum::ad_dcrossbow_dieb6}, // $deathb5
	{fnum::ad_dcrossbow_dieb6, 241, fnum::ad_dcrossbow_dieb7}, // $deathb6
	{fnum::ad_dcrossbow_dieb7, 242, fnum::ad_dcrossbow_dieb8, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_); }}, // $deathb7
	{fnum::ad_dcrossbow_dieb8, 243, fnum::ad_dcrossbow_dieb9}, // $deathb8
	{fnum::ad_dcrossbow_dieb9, 244, fnum::ad_dcrossbow_dieb10}, // $deathb9
	{fnum::ad_dcrossbow_dieb10, 245, fnum::ad_dcrossbow_dieb11}, // $deathb10
	{fnum::ad_dcrossbow_dieb11, 246, fnum::ad_dcrossbow_dieb12}, // $deathb11
	{fnum::ad_dcrossbow_dieb12, 247, fnum::ad_dcrossbow_dieb13}, // $deathb12
	{fnum::ad_dcrossbow_dieb13, 248, fnum::ad_dcrossbow_dieb14}, // $deathb13
	{fnum::ad_dcrossbow_dieb14, 249, fnum::ad_dcrossbow_dieb15}, // $deathb14
	{fnum::ad_dcrossbow_dieb15, 250, fnum::ad_dcrossbow_dieb16}, // $deathb15
	{fnum::ad_dcrossbow_dieb16, 251, fnum::ad_dcrossbow_dieb17}, // $deathb16
	{fnum::ad_dcrossbow_dieb17, 252, fnum::ad_dcrossbow_dieb18}, // $deathb17
	{fnum::ad_dcrossbow_dieb18, 253, fnum::ad_dcrossbow_dieb19}, // $deathb18
	{fnum::ad_dcrossbow_dieb19, 254, fnum::ad_dcrossbow_dieb20, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb19
	{fnum::ad_dcrossbow_dieb20, 255, fnum::ad_dcrossbow_dieb20, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb20
};
// clang-format on
extern const game::FrameTable ad_mon_dcrossbow_frames {frames_ad_mon_dcrossbow, (int)Q_COUNTOF (frames_ad_mon_dcrossbow)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ADKnightBoltSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADKnightBoltSpeed ();
}
void ad_dcrossbow_shot ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_shot (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_checkattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_checkattack ();
	QCPP_DONEG ();
}
void ad_dcrossbow_checkslide ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_checkslide ();
	QCPP_DONEG ();
}
void ad_dcrossbow_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dcrossbow_checkmelee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_checkmelee ();
	QCPP_DONEG ();
}
void ad_dcrossbow_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dcrossbow_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_die ();
	QCPP_DONEG ();
}
void ad_dcrossbow_crossbow_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dcrossbow_crossbow_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_dcrossbow ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dcrossbow ();
	QCPP_DONEG ();
}
} // namespace qct
