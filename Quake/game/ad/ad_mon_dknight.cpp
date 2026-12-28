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

// ad/ad_mon_dknight.qc:196
static void ad_dknight_stand12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dknight_stand12 =[ $stand12, ad_dknight_stand1 ] {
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
static void ad_dknight_walk1_act (Ent)
{
	// void() ad_dknight_walk1 =[ $walk1,  ad_dknight_walk2 ] {self.ad_idlebusy = ad_FALSE;
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	// ad_monster_idle_sound(); ad_dk_walk(2);};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_dk_walk (2.0f);
}

// ad/ad_mon_dknight.qc:264
static void ad_dknight_run1_act (Ent)
{
	// void() ad_dknight_run1 =[ $run1, ad_dknight_run2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (20); ad_CheckForCharge(); };
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_run (20.0f);
	qc::ad_CheckForCharge ();
}

// ad/ad_mon_dknight.qc:279
static void ad_dknight_char_a2_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_char_a2 =[ $char_a2, ad_dknight_char_a3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(25);ad_ai_melee(); };
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 25.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:285
static void ad_dknight_char_a8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_char_a8 =[ $char_a8, ad_dknight_char_a9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(13); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 13.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:294
static void ad_dknight_char_b1_act (Ent)
{
	// void() ad_dknight_char_b1 =[ $char_b1, ad_dknight_char_b2 ] {
	// ad_CheckContinueCharge (); ad_ai_charge(23); ad_ai_melee(); ad_dknight_sword_sound();};
	qc::ad_CheckContinueCharge ();
	qc::ad_ai_charge (game::self (), 23.0f);
	qc::ad_ai_melee ();
	qc::ad_dknight_sword_sound (game::self ());
}

// ad/ad_mon_dknight.qc:296
static void ad_dknight_char_b2_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_char_b2 =[ $char_b2, ad_dknight_char_b3 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(17); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 17.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:299
static void ad_dknight_char_b5_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_char_b5 =[ $char_b5, ad_dknight_char_b6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(18); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 18.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:311
static void ad_dknight_slice5_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_slice5 =[ $slice7, ad_dknight_slice6 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(7); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 7.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:314
static void ad_dknight_slice8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_slice8 =[ $slice10, ad_dknight_slice9 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(2); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 2.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:330
static void ad_dknight_smash7_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_smash7 =[ $smash8, ad_dknight_smash8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(12); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 12.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:356
static void ad_dknight_watk17_act (Ent)
{
	QCPP_VM ();
	// void() ad_dknight_watk17 =[ $w_attack17, ad_dknight_watk18 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_charge (game::self (), 1.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dknight.qc:371
void ad_dknight_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dknight_melee);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dknight_slice1 ();
	if (self->ad_meleeattack == 1.0f)
	{
		game::playFrame (G->ad_dknight_slice1, self);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 2) ad_dknight_smash1 ();
	if (self->ad_meleeattack == 2.0f)
	{
		game::playFrame (G->ad_dknight_smash1, self);
		// };
		return;
	}
	// ad_dknight_watk1 ();
	game::playFrame (G->ad_dknight_watk1, self);
	// self.ad_meleeattack = 0;
	self.set (&qfields::ad_meleeattack, 0.0f);
	// };
}

// ad/ad_mon_dknight.qc:391
static void ad_dknight_magicc6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dknight_magicc6 =[ $magicc7, ad_dknight_magicc7 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_dknight_magicc6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_hknight_shot(-2);};
	qc::ad_hknight_shot (self, -2.0f);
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
				game::playFrame (G->ad_dknight_painA1);
				// else {
				return;
			}
			// ad_dknight_painD1 ();    // Cool stumble, hand over mouth
			game::playFrame (G->ad_dknight_painD1);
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
			game::playFrame (G->ad_dknight_painD1);
		}
		// };
	}
}

// ad/ad_mon_dknight.qc:451
static void ad_dknight_die3_act (Ent)
{
	// void() ad_dknight_die3 =[ $death3, ad_dknight_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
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
			game::playFrame (G->ad_dknight_die1);
			// };
			return;
		}
		// else ad_dknight_dieb1 ();
		game::playFrame (G->ad_dknight_dieb1);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dknight[] = {
	// ad/ad_mon_dknight.qc:97
	{fnum::ad_dknight_standA1, 12, fnum::ad_dknight_standA2, [] (Ent) { qc::ad_dk_stand (); }}, // $standA1
	{fnum::ad_dknight_standA2, 13, fnum::ad_dknight_standA3, [] (Ent) { qc::ad_dk_stand (); }}, // $standA2
	{fnum::ad_dknight_standA3, 14, fnum::ad_dknight_standA4, [] (Ent) { qc::ad_dk_stand (); }}, // $standA3
	{fnum::ad_dknight_standA4, 15, fnum::ad_dknight_standA5, [] (Ent) { qc::ad_dk_stand (); }}, // $standA4
	{fnum::ad_dknight_standA5, 16, fnum::ad_dknight_standA6, [] (Ent) { qc::ad_dk_stand (); }}, // $standA5
	{fnum::ad_dknight_standA6, 17, fnum::ad_dknight_standA7, [] (Ent) { qc::ad_dk_stand (); }}, // $standA6
	{fnum::ad_dknight_standA7, 18, fnum::ad_dknight_standA8, [] (Ent) { qc::ad_dk_stand (); }}, // $standA7
	{fnum::ad_dknight_standA8, 19, fnum::ad_dknight_standA9, [] (Ent) { qc::ad_dk_stand (); }}, // $standA8
	{fnum::ad_dknight_standA9, 20, fnum::ad_dknight_standA10, [] (Ent) { qc::ad_dk_stand (); }}, // $standA9
	{fnum::ad_dknight_standA10, 21, fnum::ad_dknight_standA11, [] (Ent) { qc::ad_dk_stand (); }}, // $standA10
	{fnum::ad_dknight_standA11, 22, fnum::ad_dknight_standA12, [] (Ent) { qc::ad_dk_stand (); }}, // $standA11
	{fnum::ad_dknight_standA12, 23, fnum::ad_dknight_stand1, [] (Ent) { qc::ad_dk_stand (); }}, // $standA12

	// ad/ad_mon_dknight.qc:111
	{fnum::ad_dknight_standB1, 24, fnum::ad_dknight_standB2, [] (Ent) { qc::ad_dk_stand (); }}, // $standB1
	{fnum::ad_dknight_standB2, 25, fnum::ad_dknight_standB3, [] (Ent) { qc::ad_dk_stand (); }}, // $standB2
	{fnum::ad_dknight_standB3, 26, fnum::ad_dknight_standB4, [] (Ent) { qc::ad_dk_stand (); }}, // $standB3
	{fnum::ad_dknight_standB4, 27, fnum::ad_dknight_standB5, [] (Ent) { qc::ad_dk_stand (); }}, // $standB4
	{fnum::ad_dknight_standB5, 28, fnum::ad_dknight_standB6, [] (Ent) { qc::ad_dk_stand (); }}, // $standB5
	{fnum::ad_dknight_standB6, 29, fnum::ad_dknight_standB7, [] (Ent) { qc::ad_dk_stand (); }}, // $standB6
	{fnum::ad_dknight_standB7, 30, fnum::ad_dknight_standB8, [] (Ent) { qc::ad_dk_stand (); }}, // $standB7
	{fnum::ad_dknight_standB8, 31, fnum::ad_dknight_standB9, [] (Ent) { qc::ad_dk_stand (); }}, // $standB8
	{fnum::ad_dknight_standB9, 32, fnum::ad_dknight_standB10, [] (Ent) { qc::ad_dk_stand (); }}, // $standB9
	{fnum::ad_dknight_standB10, 33, fnum::ad_dknight_standB11, [] (Ent) { qc::ad_dk_stand (); }}, // $standB10
	{fnum::ad_dknight_standB11, 34, fnum::ad_dknight_standB12, [] (Ent) { qc::ad_dk_stand (); }}, // $standB11
	{fnum::ad_dknight_standB12, 35, fnum::ad_dknight_standB13, [] (Ent) { qc::ad_dk_stand (); }}, // $standB12
	{fnum::ad_dknight_standB13, 36, fnum::ad_dknight_standB14, [] (Ent) { qc::ad_dk_stand (); }}, // $standB13
	{fnum::ad_dknight_standB14, 37, fnum::ad_dknight_standB15, [] (Ent) { qc::ad_dk_stand (); }}, // $standB14
	{fnum::ad_dknight_standB15, 38, fnum::ad_dknight_standB16, [] (Ent) { qc::ad_dk_stand (); }}, // $standB15
	{fnum::ad_dknight_standB16, 39, fnum::ad_dknight_standB17, [] (Ent) { qc::ad_dk_stand (); }}, // $standB16
	{fnum::ad_dknight_standB17, 40, fnum::ad_dknight_standB18, [] (Ent) { qc::ad_dk_stand (); }}, // $standB17
	{fnum::ad_dknight_standB18, 41, fnum::ad_dknight_standB19, [] (Ent) { qc::ad_dk_stand (); }}, // $standB18
	{fnum::ad_dknight_standB19, 42, fnum::ad_dknight_standB20, [] (Ent) { qc::ad_dk_stand (); }}, // $standB19
	{fnum::ad_dknight_standB20, 43, fnum::ad_dknight_standB21, [] (Ent) { qc::ad_dk_stand (); }}, // $standB20
	{fnum::ad_dknight_standB21, 44, fnum::ad_dknight_standB22, [] (Ent) { qc::ad_dk_stand (); }}, // $standB21
	{fnum::ad_dknight_standB22, 45, fnum::ad_dknight_standB23, [] (Ent) { qc::ad_dk_stand (); }}, // $standB22
	{fnum::ad_dknight_standB23, 46, fnum::ad_dknight_standB24, [] (Ent) { qc::ad_dk_stand (); }}, // $standB23
	{fnum::ad_dknight_standB24, 47, fnum::ad_dknight_stand1, [] (Ent) { qc::ad_dk_stand (); }}, // $standB24

	// ad/ad_mon_dknight.qc:137
	{fnum::ad_dknight_standC1, 48, fnum::ad_dknight_standC2, [] (Ent) { qc::ad_dk_stand (); }}, // $standC1
	{fnum::ad_dknight_standC2, 49, fnum::ad_dknight_standC3, [] (Ent) { qc::ad_dk_stand (); }}, // $standC2
	{fnum::ad_dknight_standC3, 50, fnum::ad_dknight_standC4, [] (Ent) { qc::ad_dk_stand (); }}, // $standC3
	{fnum::ad_dknight_standC4, 51, fnum::ad_dknight_standC5, [] (Ent) { qc::ad_dk_stand (); }}, // $standC4
	{fnum::ad_dknight_standC5, 52, fnum::ad_dknight_standC6, [] (Ent) { qc::ad_dk_stand (); }}, // $standC5
	{fnum::ad_dknight_standC6, 53, fnum::ad_dknight_standC7, [] (Ent) { qc::ad_dk_stand (); }}, // $standC6
	{fnum::ad_dknight_standC7, 54, fnum::ad_dknight_standC8, [] (Ent) { qc::ad_dk_stand (); }}, // $standC7
	{fnum::ad_dknight_standC8, 55, fnum::ad_dknight_standC9, [] (Ent) { qc::ad_dk_stand (); }}, // $standC8
	{fnum::ad_dknight_standC9, 56, fnum::ad_dknight_standC10, [] (Ent) { qc::ad_dk_stand (); }}, // $standC9
	{fnum::ad_dknight_standC10, 57, fnum::ad_dknight_standC11, [] (Ent) { qc::ad_dk_stand (); }}, // $standC10
	{fnum::ad_dknight_standC11, 58, fnum::ad_dknight_standC12, [] (Ent) { qc::ad_dk_stand (); }}, // $standC11
	{fnum::ad_dknight_standC12, 59, fnum::ad_dknight_standC13, [] (Ent) { qc::ad_dk_stand (); }}, // $standC12
	{fnum::ad_dknight_standC13, 60, fnum::ad_dknight_standC14, [] (Ent) { qc::ad_dk_stand (); }}, // $standC13
	{fnum::ad_dknight_standC14, 61, fnum::ad_dknight_standC15, [] (Ent) { qc::ad_dk_stand (); }}, // $standC14
	{fnum::ad_dknight_standC15, 62, fnum::ad_dknight_standC16, [] (Ent) { qc::ad_dk_stand (); }}, // $standC15
	{fnum::ad_dknight_standC16, 63, fnum::ad_dknight_standC17, [] (Ent) { qc::ad_dk_stand (); }}, // $standC16
	{fnum::ad_dknight_standC17, 64, fnum::ad_dknight_standC18, [] (Ent) { qc::ad_dk_stand (); }}, // $standC17
	{fnum::ad_dknight_standC18, 65, fnum::ad_dknight_standC19, [] (Ent) { qc::ad_dk_stand (); }}, // $standC18
	{fnum::ad_dknight_standC19, 66, fnum::ad_dknight_standC20, [] (Ent) { qc::ad_dk_stand (); }}, // $standC19
	{fnum::ad_dknight_standC20, 67, fnum::ad_dknight_standC21, [] (Ent) { qc::ad_dk_stand (); }}, // $standC20
	{fnum::ad_dknight_standC21, 68, fnum::ad_dknight_standC22, [] (Ent) { qc::ad_dk_stand (); }}, // $standC21
	{fnum::ad_dknight_standC22, 69, fnum::ad_dknight_standC23, [] (Ent) { qc::ad_dk_stand (); }}, // $standC22
	{fnum::ad_dknight_standC23, 70, fnum::ad_dknight_standC24, [] (Ent) { qc::ad_dk_stand (); }}, // $standC23
	{fnum::ad_dknight_standC24, 71, fnum::ad_dknight_stand1, [] (Ent) { qc::ad_dk_stand (); }}, // $standC24

	// ad/ad_mon_dknight.qc:163
	{fnum::ad_dknight_standD1, 72, fnum::ad_dknight_standD2, [] (Ent) { qc::ad_dk_stand (); }}, // $standD1
	{fnum::ad_dknight_standD2, 73, fnum::ad_dknight_standD3, [] (Ent) { qc::ad_dk_stand (); }}, // $standD2
	{fnum::ad_dknight_standD3, 74, fnum::ad_dknight_standD4, [] (Ent) { qc::ad_dk_stand (); }}, // $standD3
	{fnum::ad_dknight_standD4, 75, fnum::ad_dknight_standD5, [] (Ent) { qc::ad_dk_stand (); }}, // $standD4
	{fnum::ad_dknight_standD5, 76, fnum::ad_dknight_standD6, [] (Ent) { qc::ad_dk_stand (); }}, // $standD5
	{fnum::ad_dknight_standD6, 77, fnum::ad_dknight_standD7, [] (Ent) { qc::ad_dk_stand (); }}, // $standD6
	{fnum::ad_dknight_standD7, 78, fnum::ad_dknight_standD8, [] (Ent) { qc::ad_dk_stand (); }}, // $standD7
	{fnum::ad_dknight_standD8, 79, fnum::ad_dknight_standD9, [] (Ent) { qc::ad_dk_stand (); }}, // $standD8
	{fnum::ad_dknight_standD9, 80, fnum::ad_dknight_standD10, [] (Ent) { qc::ad_dk_stand (); }}, // $standD9
	{fnum::ad_dknight_standD10, 81, fnum::ad_dknight_standD11, [] (Ent) { qc::ad_dk_stand (); }}, // $standD10
	{fnum::ad_dknight_standD11, 82, fnum::ad_dknight_standD12, [] (Ent) { qc::ad_dk_stand (); }}, // $standD11
	{fnum::ad_dknight_standD12, 83, fnum::ad_dknight_standD13, [] (Ent) { qc::ad_dk_stand (); }}, // $standD12
	{fnum::ad_dknight_standD13, 84, fnum::ad_dknight_standD14, [] (Ent) { qc::ad_dk_stand (); }}, // $standD13
	{fnum::ad_dknight_standD14, 85, fnum::ad_dknight_standD15, [] (Ent) { qc::ad_dk_stand (); }}, // $standD14
	{fnum::ad_dknight_standD15, 86, fnum::ad_dknight_standD16, [] (Ent) { qc::ad_dk_stand (); }}, // $standD15
	{fnum::ad_dknight_standD16, 87, fnum::ad_dknight_standD17, [] (Ent) { qc::ad_dk_stand (); }}, // $standD16
	{fnum::ad_dknight_standD17, 88, fnum::ad_dknight_standD18, [] (Ent) { qc::ad_dk_stand (); }}, // $standD17
	{fnum::ad_dknight_standD18, 89, fnum::ad_dknight_standD19, [] (Ent) { qc::ad_dk_stand (); }}, // $standD18
	{fnum::ad_dknight_standD19, 90, fnum::ad_dknight_standD20, [] (Ent) { qc::ad_dk_stand (); }}, // $standD19
	{fnum::ad_dknight_standD20, 91, fnum::ad_dknight_stand1, [] (Ent) { qc::ad_dk_stand (); }}, // $standD20

	// ad/ad_mon_dknight.qc:185
	{fnum::ad_dknight_stand1, 0, fnum::ad_dknight_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_dk_stand (); }}, // $stand1
	{fnum::ad_dknight_stand2, 1, fnum::ad_dknight_stand3, [] (Ent) { qc::ad_dk_stand (); }}, // $stand2
	{fnum::ad_dknight_stand3, 2, fnum::ad_dknight_stand4, [] (Ent) { qc::ad_dk_stand (); }}, // $stand3
	{fnum::ad_dknight_stand4, 3, fnum::ad_dknight_stand5, [] (Ent) { qc::ad_dk_stand (); }}, // $stand4
	{fnum::ad_dknight_stand5, 4, fnum::ad_dknight_stand6, [] (Ent) { qc::ad_dk_stand (); }}, // $stand5
	{fnum::ad_dknight_stand6, 5, fnum::ad_dknight_stand7, [] (Ent) { qc::ad_dk_stand (); }}, // $stand6
	{fnum::ad_dknight_stand7, 6, fnum::ad_dknight_stand8, [] (Ent) { qc::ad_dk_stand (); }}, // $stand7
	{fnum::ad_dknight_stand8, 7, fnum::ad_dknight_stand9, [] (Ent) { qc::ad_dk_stand (); }}, // $stand8
	{fnum::ad_dknight_stand9, 8, fnum::ad_dknight_stand10, [] (Ent) { qc::ad_dk_stand (); }}, // $stand9
	{fnum::ad_dknight_stand10, 9, fnum::ad_dknight_stand11, [] (Ent) { qc::ad_dk_stand (); }}, // $stand10
	{fnum::ad_dknight_stand11, 10, fnum::ad_dknight_stand12, [] (Ent) { qc::ad_dk_stand (); }}, // $stand11
	{fnum::ad_dknight_stand12, 11, fnum::ad_dknight_stand1, ad_dknight_stand12_act}, // $stand12

	// ad/ad_mon_dknight.qc:247
	{fnum::ad_dknight_walk1, 92, fnum::ad_dknight_walk2, ad_dknight_walk1_act}, // $walk1
	{fnum::ad_dknight_walk2, 93, fnum::ad_dknight_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_dk_walk (5.0f); }}, // $walk2
	{fnum::ad_dknight_walk3, 94, fnum::ad_dknight_walk4, [] (Ent) { qc::ad_dk_walk (5.0f); }}, // $walk3
	{fnum::ad_dknight_walk4, 95, fnum::ad_dknight_walk5, [] (Ent) { qc::ad_dk_walk (4.0f); }}, // $walk4
	{fnum::ad_dknight_walk5, 96, fnum::ad_dknight_walk6, [] (Ent) { qc::ad_dk_walk (4.0f); }}, // $walk5
	{fnum::ad_dknight_walk6, 97, fnum::ad_dknight_walk7, [] (Ent) { qc::ad_dk_walk (2.0f); }}, // $walk6
	{fnum::ad_dknight_walk7, 98, fnum::ad_dknight_walk8, [] (Ent) { qc::ad_dk_walk (2.0f); }}, // $walk7
	{fnum::ad_dknight_walk8, 99, fnum::ad_dknight_walk9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_dk_walk (3.0f); }}, // $walk8
	{fnum::ad_dknight_walk9, 100, fnum::ad_dknight_walk10, [] (Ent) { qc::ad_dk_walk (3.0f); }}, // $walk9
	{fnum::ad_dknight_walk10, 101, fnum::ad_dknight_walk11, [] (Ent) { qc::ad_dk_walk (4.0f); }}, // $walk10
	{fnum::ad_dknight_walk11, 102, fnum::ad_dknight_walk12, [] (Ent) { qc::ad_dk_walk (3.0f); }}, // $walk11
	{fnum::ad_dknight_walk12, 103, fnum::ad_dknight_walk13, [] (Ent) { qc::ad_dk_walk (4.0f); }}, // $walk12
	{fnum::ad_dknight_walk13, 104, fnum::ad_dknight_walk14, [] (Ent) { qc::ad_dk_walk (6.0f); }}, // $walk13
	{fnum::ad_dknight_walk14, 105, fnum::ad_dknight_walk1, [] (Ent) { qc::ad_dk_walk (2.0f); }}, // $walk14

	// ad/ad_mon_dknight.qc:264
	{fnum::ad_dknight_run1, 106, fnum::ad_dknight_run2, ad_dknight_run1_act}, // $run1
	{fnum::ad_dknight_run2, 107, fnum::ad_dknight_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_dknight_run3, 108, fnum::ad_dknight_run4, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run3
	{fnum::ad_dknight_run4, 109, fnum::ad_dknight_run5, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run4
	{fnum::ad_dknight_run5, 110, fnum::ad_dknight_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (25.0f); }}, // $run5
	{fnum::ad_dknight_run6, 111, fnum::ad_dknight_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run6

	// ad/ad_mon_dknight.qc:278
	{fnum::ad_dknight_char_a1, 194, fnum::ad_dknight_char_a2, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_dknight_sword_sound (self); }}, // $char_a1
	{fnum::ad_dknight_char_a2, 195, fnum::ad_dknight_char_a3, ad_dknight_char_a2_act}, // $char_a2
	{fnum::ad_dknight_char_a3, 196, fnum::ad_dknight_char_a4, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); qc::ad_ai_melee (); }}, // $char_a3
	{fnum::ad_dknight_char_a4, 197, fnum::ad_dknight_char_a5, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); }}, // $char_a4
	{fnum::ad_dknight_char_a5, 198, fnum::ad_dknight_char_a6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 14.0f); }}, // $char_a5
	{fnum::ad_dknight_char_a6, 199, fnum::ad_dknight_char_a7, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a6
	{fnum::ad_dknight_char_a7, 200, fnum::ad_dknight_char_a8, [] (Ent self) { qc::ad_ai_charge (self, 21.0f); qc::ad_ai_melee (); qc::ad_dknight_sword_sound (game::self ()); }}, // $char_a7
	{fnum::ad_dknight_char_a8, 201, fnum::ad_dknight_char_a9, ad_dknight_char_a8_act}, // $char_a8
	{fnum::ad_dknight_char_a9, 202, fnum::ad_dknight_char_a10, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a9
	{fnum::ad_dknight_char_a10, 203, fnum::ad_dknight_char_a11, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_a10
	{fnum::ad_dknight_char_a11, 204, fnum::ad_dknight_char_a12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 18.0f); }}, // $char_a11
	{fnum::ad_dknight_char_a12, 205, fnum::ad_dknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 16.0f); }}, // $char_a12

	// ad/ad_mon_dknight.qc:294
	{fnum::ad_dknight_char_b1, 206, fnum::ad_dknight_char_b2, ad_dknight_char_b1_act}, // $char_b1
	{fnum::ad_dknight_char_b2, 207, fnum::ad_dknight_char_b3, ad_dknight_char_b2_act}, // $char_b2
	{fnum::ad_dknight_char_b3, 208, fnum::ad_dknight_char_b4, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); qc::ad_ai_melee (); }}, // $char_b3
	{fnum::ad_dknight_char_b4, 209, fnum::ad_dknight_char_b5, [] (Ent self) { qc::ad_ai_charge (self, 22.0f); qc::ad_ai_melee (); }}, // $char_b4
	{fnum::ad_dknight_char_b5, 210, fnum::ad_dknight_char_b6, ad_dknight_char_b5_act}, // $char_b5
	{fnum::ad_dknight_char_b6, 211, fnum::ad_dknight_char_b1, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_ai_melee (); }}, // $char_b6

	// ad/ad_mon_dknight.qc:307
	{fnum::ad_dknight_slice1, 113, fnum::ad_dknight_slice2, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $slice2
	{fnum::ad_dknight_slice2, 115, fnum::ad_dknight_slice3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 6.0f); }}, // $slice4
	{fnum::ad_dknight_slice3, 116, fnum::ad_dknight_slice4, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $slice5
	{fnum::ad_dknight_slice4, 117, fnum::ad_dknight_slice5, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_dknight_sword_sound (self); }}, // $slice6
	{fnum::ad_dknight_slice5, 118, fnum::ad_dknight_slice6, ad_dknight_slice5_act}, // $slice7
	{fnum::ad_dknight_slice6, 119, fnum::ad_dknight_slice7, [] (Ent self) { qc::ad_ai_charge (self, 15.0f); qc::ad_ai_melee (); }}, // $slice8
	{fnum::ad_dknight_slice7, 120, fnum::ad_dknight_slice8, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_ai_melee (); }}, // $slice9
	{fnum::ad_dknight_slice8, 121, fnum::ad_dknight_slice9, ad_dknight_slice8_act}, // $slice10
	{fnum::ad_dknight_slice9, 122, fnum::ad_dknight_slice10, [] (Ent) { qc::ad_ai_melee (); }}, // $slice11
	{fnum::ad_dknight_slice10, 124, fnum::ad_dknight_slice11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 0.0f); }}, // $slice13
	{fnum::ad_dknight_slice11, 125, fnum::ad_dknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $slice14

	// ad/ad_mon_dknight.qc:324
	{fnum::ad_dknight_smash1, 128, fnum::ad_dknight_smash2, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $smash2
	{fnum::ad_dknight_smash2, 129, fnum::ad_dknight_smash3, [] (Ent self) { qc::ad_ai_charge (self, 13.0f); }}, // $smash3
	{fnum::ad_dknight_smash3, 130, fnum::ad_dknight_smash4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 9.0f); }}, // $smash4
	{fnum::ad_dknight_smash4, 131, fnum::ad_dknight_smash5, [] (Ent self) { qc::ad_ai_charge (self, 11.0f); qc::ad_dknight_sword_sound (self); }}, // $smash5
	{fnum::ad_dknight_smash5, 132, fnum::ad_dknight_smash6, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $smash6
	{fnum::ad_dknight_smash6, 133, fnum::ad_dknight_smash7, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); qc::ad_ai_melee (); }}, // $smash7
	{fnum::ad_dknight_smash7, 134, fnum::ad_dknight_smash8, ad_dknight_smash7_act}, // $smash8
	{fnum::ad_dknight_smash8, 135, fnum::ad_dknight_smash9, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $smash9
	{fnum::ad_dknight_smash9, 136, fnum::ad_dknight_smash10, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $smash10
	{fnum::ad_dknight_smash10, 138, fnum::ad_dknight_smash11, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_ai_melee (); }}, // $smash12
	{fnum::ad_dknight_smash11, 139, fnum::ad_dknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash13

	// ad/ad_mon_dknight.qc:340
	{fnum::ad_dknight_watk1, 142, fnum::ad_dknight_watk2, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $w_attack1
	{fnum::ad_dknight_watk2, 143, fnum::ad_dknight_watk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 0.0f); }}, // $w_attack2
	{fnum::ad_dknight_watk3, 144, fnum::ad_dknight_watk4, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack3
	{fnum::ad_dknight_watk4, 145, fnum::ad_dknight_watk5, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dknight_sword_sound (self); }}, // $w_attack4
	{fnum::ad_dknight_watk5, 146, fnum::ad_dknight_watk6, [] (Ent) { qc::ad_ai_melee (); }}, // $w_attack5
	{fnum::ad_dknight_watk6, 147, fnum::ad_dknight_watk7, [] (Ent) { qc::ad_ai_melee (); }}, // $w_attack6
	{fnum::ad_dknight_watk7, 148, fnum::ad_dknight_watk8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 1.0f); }}, // $w_attack7
	{fnum::ad_dknight_watk8, 149, fnum::ad_dknight_watk9, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $w_attack8
	{fnum::ad_dknight_watk9, 150, fnum::ad_dknight_watk10, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $w_attack9
	{fnum::ad_dknight_watk10, 151, fnum::ad_dknight_watk11, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack10
	{fnum::ad_dknight_watk11, 152, fnum::ad_dknight_watk12, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $w_attack11
	{fnum::ad_dknight_watk12, 153, fnum::ad_dknight_watk13, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); qc::ad_ai_melee (); }}, // $w_attack12
	{fnum::ad_dknight_watk13, 154, fnum::ad_dknight_watk14, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack13
	{fnum::ad_dknight_watk14, 155, fnum::ad_dknight_watk15, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $w_attack14
	{fnum::ad_dknight_watk15, 156, fnum::ad_dknight_watk16, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); qc::ad_dknight_sword_sound (self); }}, // $w_attack15
	{fnum::ad_dknight_watk16, 157, fnum::ad_dknight_watk17, [] (Ent self) { qc::ad_ai_charge (self, 1.0f); }}, // $w_attack16
	{fnum::ad_dknight_watk17, 158, fnum::ad_dknight_watk18, ad_dknight_watk17_act}, // $w_attack17
	{fnum::ad_dknight_watk18, 159, fnum::ad_dknight_watk19, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); qc::ad_ai_melee (); }}, // $w_attack18
	{fnum::ad_dknight_watk19, 160, fnum::ad_dknight_watk20, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); qc::ad_ai_melee (); }}, // $w_attack19
	{fnum::ad_dknight_watk20, 161, fnum::ad_dknight_watk21, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $w_attack20
	{fnum::ad_dknight_watk21, 162, fnum::ad_dknight_watk22, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $w_attack21
	{fnum::ad_dknight_watk22, 163, fnum::ad_dknight_run1, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $w_attack22

	// ad/ad_mon_dknight.qc:386
	{fnum::ad_dknight_magicc1, 165, fnum::ad_dknight_magicc2, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc2
	{fnum::ad_dknight_magicc2, 166, fnum::ad_dknight_magicc3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc3
	{fnum::ad_dknight_magicc3, 167, fnum::ad_dknight_magicc4, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc4
	{fnum::ad_dknight_magicc4, 168, fnum::ad_dknight_magicc5, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc5
	{fnum::ad_dknight_magicc5, 169, fnum::ad_dknight_magicc6, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicc6
	{fnum::ad_dknight_magicc6, 170, fnum::ad_dknight_magicc7, ad_dknight_magicc6_act}, // $magicc7
	{fnum::ad_dknight_magicc7, 171, fnum::ad_dknight_magicc8, [] (Ent self) { qc::ad_hknight_shot (self, -1.0f); }}, // $magicc8
	{fnum::ad_dknight_magicc8, 172, fnum::ad_dknight_magicc9, [] (Ent self) { qc::ad_hknight_shot (self, 0.0f); }}, // $magicc9
	{fnum::ad_dknight_magicc9, 174, fnum::ad_dknight_magicc10, [] (Ent self) { qc::ad_hknight_shot (self, 1.0f); }}, // $magicc11
	{fnum::ad_dknight_magicc10, 175, fnum::ad_dknight_magicc11, [] (Ent self) { qc::ad_hknight_shot (self, 2.0f); }}, // $magicc12
	{fnum::ad_dknight_magicc11, 176, fnum::ad_dknight_run1, [] (Ent self) { qc::ad_hknight_shot (self, 3.0f); }}, // $magicc13

	// ad/ad_mon_dknight.qc:401
	{fnum::ad_dknight_painA1, 178, fnum::ad_dknight_painA2}, // $painA1
	{fnum::ad_dknight_painA2, 179, fnum::ad_dknight_painA3}, // $painA2
	{fnum::ad_dknight_painA3, 180, fnum::ad_dknight_painA4}, // $painA3
	{fnum::ad_dknight_painA4, 181, fnum::ad_dknight_painA5}, // $painA4
	{fnum::ad_dknight_painA5, 182, fnum::ad_dknight_run1}, // $painA5

	// ad/ad_mon_dknight.qc:408
	{fnum::ad_dknight_painD1, 183, fnum::ad_dknight_painD2}, // $painD1
	{fnum::ad_dknight_painD2, 184, fnum::ad_dknight_painD3}, // $painD2
	{fnum::ad_dknight_painD3, 185, fnum::ad_dknight_painD4}, // $painD3
	{fnum::ad_dknight_painD4, 186, fnum::ad_dknight_painD5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD4
	{fnum::ad_dknight_painD5, 187, fnum::ad_dknight_painD6}, // $painD5
	{fnum::ad_dknight_painD6, 188, fnum::ad_dknight_painD7}, // $painD6
	{fnum::ad_dknight_painD7, 189, fnum::ad_dknight_painD8}, // $painD7
	{fnum::ad_dknight_painD8, 190, fnum::ad_dknight_painD9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painD8
	{fnum::ad_dknight_painD9, 191, fnum::ad_dknight_painD10}, // $painD9
	{fnum::ad_dknight_painD10, 192, fnum::ad_dknight_painD11}, // $painD10
	{fnum::ad_dknight_painD11, 193, fnum::ad_dknight_run1}, // $painD11

	// ad/ad_mon_dknight.qc:449
	{fnum::ad_dknight_die1, 212, fnum::ad_dknight_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dknight_die2, 213, fnum::ad_dknight_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dknight_die3, 214, fnum::ad_dknight_die4, ad_dknight_die3_act}, // $death3
	{fnum::ad_dknight_die4, 215, fnum::ad_dknight_die5}, // $death4
	{fnum::ad_dknight_die5, 216, fnum::ad_dknight_die6}, // $death5
	{fnum::ad_dknight_die6, 217, fnum::ad_dknight_die7, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_); }}, // $death6
	{fnum::ad_dknight_die7, 218, fnum::ad_dknight_die8}, // $death7
	{fnum::ad_dknight_die8, 219, fnum::ad_dknight_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death8
	{fnum::ad_dknight_die9, 220, fnum::ad_dknight_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dknight_die10, 221, fnum::ad_dknight_die11}, // $death10
	{fnum::ad_dknight_die11, 222, fnum::ad_dknight_die12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death11
	{fnum::ad_dknight_die12, 223, fnum::ad_dknight_die12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death12

	// ad/ad_mon_dknight.qc:465
	{fnum::ad_dknight_dieb1, 224, fnum::ad_dknight_dieb2}, // $deathb1
	{fnum::ad_dknight_dieb2, 225, fnum::ad_dknight_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dknight_dieb3, 226, fnum::ad_dknight_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dknight_dieb4, 227, fnum::ad_dknight_dieb5}, // $deathb4
	{fnum::ad_dknight_dieb5, 228, fnum::ad_dknight_dieb6}, // $deathb5
	{fnum::ad_dknight_dieb6, 229, fnum::ad_dknight_dieb7}, // $deathb6
	{fnum::ad_dknight_dieb7, 230, fnum::ad_dknight_dieb8}, // $deathb7
	{fnum::ad_dknight_dieb8, 231, fnum::ad_dknight_dieb9}, // $deathb8
	{fnum::ad_dknight_dieb9, 232, fnum::ad_dknight_dieb10, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALB), 1.0f, G->TRUE_); }}, // $deathb9
	{fnum::ad_dknight_dieb10, 233, fnum::ad_dknight_dieb11}, // $deathb10
	{fnum::ad_dknight_dieb11, 234, fnum::ad_dknight_dieb12}, // $deathb11
	{fnum::ad_dknight_dieb12, 235, fnum::ad_dknight_dieb13}, // $deathb12
	{fnum::ad_dknight_dieb13, 236, fnum::ad_dknight_dieb14}, // $deathb13
	{fnum::ad_dknight_dieb14, 237, fnum::ad_dknight_dieb15}, // $deathb14
	{fnum::ad_dknight_dieb15, 238, fnum::ad_dknight_dieb16}, // $deathb15
	{fnum::ad_dknight_dieb16, 239, fnum::ad_dknight_dieb17}, // $deathb16
	{fnum::ad_dknight_dieb17, 240, fnum::ad_dknight_dieb18}, // $deathb17
	{fnum::ad_dknight_dieb18, 241, fnum::ad_dknight_dieb19}, // $deathb18
	{fnum::ad_dknight_dieb19, 242, fnum::ad_dknight_dieb20, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb19
	{fnum::ad_dknight_dieb20, 243, fnum::ad_dknight_dieb20, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb20
};
// clang-format on
extern const game::FrameTable ad_mon_dknight_frames {frames_ad_mon_dknight, (int)Q_COUNTOF (frames_ad_mon_dknight)};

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
void ad_dk_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_dk_walk (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_dknight_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_melee (game::self ());
	QCPP_DONEG ();
}
void ad_dknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dknight_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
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
