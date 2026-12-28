// ad_mon_hogreham.cpp -- the game code of QuakeC's ad/ad_mon_hogreham.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogre.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogreham.h"
#include "decls/vr.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hogreham_stand1 = 16248;
constexpr int ad_hogreham_stand2 = 16249;
constexpr int ad_hogreham_stand3 = 16250;
constexpr int ad_hogreham_stand4 = 16251;
constexpr int ad_hogreham_stand5 = 16252;
constexpr int ad_hogreham_stand6 = 16253;
constexpr int ad_hogreham_stand7 = 16254;
constexpr int ad_hogreham_stand8 = 16255;
constexpr int ad_hogreham_walk1 = 16256;
constexpr int ad_hogreham_walk2 = 16257;
constexpr int ad_hogreham_walk3 = 16258;
constexpr int ad_hogreham_walk4 = 16259;
constexpr int ad_hogreham_walk5 = 16260;
constexpr int ad_hogreham_walk6 = 16261;
constexpr int ad_hogreham_walk7 = 16262;
constexpr int ad_hogreham_walk8 = 16263;
constexpr int ad_hogreham_walk9 = 16264;
constexpr int ad_hogreham_walk10 = 16265;
constexpr int ad_hogreham_walk11 = 16266;
constexpr int ad_hogreham_walk12 = 16267;
constexpr int ad_hogreham_run1 = 16268;
constexpr int ad_hogreham_run2 = 16269;
constexpr int ad_hogreham_run3 = 16270;
constexpr int ad_hogreham_run4 = 16271;
constexpr int ad_hogreham_run5 = 16272;
constexpr int ad_hogreham_run6 = 16273;
constexpr int ad_hogreham_run7 = 16274;
constexpr int ad_hogreham_run8 = 16275;
constexpr int ad_hogreham_swing1 = 16276;
constexpr int ad_hogreham_swing2 = 16277;
constexpr int ad_hogreham_swing3 = 16278;
constexpr int ad_hogreham_swing4 = 16279;
constexpr int ad_hogreham_swing5 = 16280;
constexpr int ad_hogreham_swing6 = 16281;
constexpr int ad_hogreham_swing7 = 16282;
constexpr int ad_hogreham_swing8 = 16283;
constexpr int ad_hogreham_swing9 = 16284;
constexpr int ad_hogreham_swing10 = 16285;
constexpr int ad_hogreham_swing11 = 16286;
constexpr int ad_hogreham_swing12 = 16287;
constexpr int ad_hogreham_swing13 = 16288;
constexpr int ad_hogreham_swing14 = 16289;
constexpr int ad_hogreham_smash1 = 16290;
constexpr int ad_hogreham_smash2 = 16291;
constexpr int ad_hogreham_smash3 = 16292;
constexpr int ad_hogreham_smash4 = 16293;
constexpr int ad_hogreham_smash5 = 16294;
constexpr int ad_hogreham_smash6 = 16295;
constexpr int ad_hogreham_smash7 = 16296;
constexpr int ad_hogreham_smash8 = 16297;
constexpr int ad_hogreham_smash9 = 16298;
constexpr int ad_hogreham_smash10 = 16299;
constexpr int ad_hogreham_smash11 = 16300;
constexpr int ad_hogreham_smash12 = 16301;
constexpr int ad_hogreham_smash13 = 16302;
constexpr int ad_hogreham_smash14 = 16303;
constexpr int ad_hogreham_slam1 = 16304;
constexpr int ad_hogreham_slam2 = 16305;
constexpr int ad_hogreham_slam3 = 16306;
constexpr int ad_hogreham_slam4 = 16307;
constexpr int ad_hogreham_slam5 = 16308;
constexpr int ad_hogreham_slam6 = 16309;
constexpr int ad_hogreham_slam7 = 16310;
constexpr int ad_hogreham_slam8 = 16311;
constexpr int ad_hogreham_slam9 = 16312;
constexpr int ad_hogreham_slam10 = 16313;
constexpr int ad_hogreham_slam11 = 16314;
constexpr int ad_hogreham_slam12 = 16315;
constexpr int ad_hogreham_slam13 = 16316;
constexpr int ad_hogreham_slam14 = 16317;
constexpr int ad_hogreham_slam15 = 16318;
constexpr int ad_hogreham_slam16 = 16319;
constexpr int ad_hogreham_slam17 = 16320;
constexpr int ad_hogreham_melee = 16321;
constexpr int ad_hogreham_shoot1 = 16322;
constexpr int ad_hogreham_shoot2 = 16323;
constexpr int ad_hogreham_shoot3 = 16324;
constexpr int ad_hogreham_shoot4 = 16325;
constexpr int ad_hogreham_shoot5 = 16326;
constexpr int ad_hogreham_shoot6 = 16327;
constexpr int ad_hogreham_shoot7 = 16328;
constexpr int ad_hogreham_painA1 = 16329;
constexpr int ad_hogreham_painA2 = 16330;
constexpr int ad_hogreham_painA3 = 16331;
constexpr int ad_hogreham_painA4 = 16332;
constexpr int ad_hogreham_painA5 = 16333;
constexpr int ad_hogreham_painB1 = 16334;
constexpr int ad_hogreham_painB2 = 16335;
constexpr int ad_hogreham_painB3 = 16336;
constexpr int ad_hogreham_painB4 = 16337;
constexpr int ad_hogreham_painB5 = 16338;
constexpr int ad_hogreham_painB6 = 16339;
constexpr int ad_hogreham_painB7 = 16340;
constexpr int ad_hogreham_painB8 = 16341;
constexpr int ad_hogreham_painB9 = 16342;
constexpr int ad_hogreham_painB10 = 16343;
constexpr int ad_hogreham_painB11 = 16344;
constexpr int ad_hogreham_painB12 = 16345;
constexpr int ad_hogreham_painB13 = 16346;
constexpr int ad_hogreham_painC1 = 16347;
constexpr int ad_hogreham_painC2 = 16348;
constexpr int ad_hogreham_painC3 = 16349;
constexpr int ad_hogreham_painC4 = 16350;
constexpr int ad_hogreham_painC5 = 16351;
constexpr int ad_hogreham_painC6 = 16352;
constexpr int ad_hogreham_painC7 = 16353;
constexpr int ad_hogreham_painC8 = 16354;
constexpr int ad_hogreham_painC9 = 16355;
constexpr int ad_hogreham_painC10 = 16356;
constexpr int ad_hogreham_painC11 = 16357;
constexpr int ad_hogreham_painC12 = 16358;
constexpr int ad_hogreham_painC13 = 16359;
constexpr int ad_hogreham_painC14 = 16360;
constexpr int ad_hogreham_painC15 = 16361;
constexpr int ad_hogreham_painC16 = 16362;
constexpr int ad_hogreham_painC17 = 16363;
constexpr int ad_hogreham_pain = 16364;
constexpr int ad_hogreham_dieA1 = 16365;
constexpr int ad_hogreham_dieA2 = 16366;
constexpr int ad_hogreham_dieA3 = 16367;
constexpr int ad_hogreham_dieA4 = 16368;
constexpr int ad_hogreham_dieA5 = 16369;
constexpr int ad_hogreham_dieA6 = 16370;
constexpr int ad_hogreham_dieA7 = 16371;
constexpr int ad_hogreham_dieA8 = 16372;
constexpr int ad_hogreham_dieA9 = 16373;
constexpr int ad_hogreham_dieA10 = 16374;
constexpr int ad_hogreham_dieB1 = 16375;
constexpr int ad_hogreham_dieB2 = 16376;
constexpr int ad_hogreham_dieB3 = 16377;
constexpr int ad_hogreham_dieB4 = 16378;
constexpr int ad_hogreham_dieB5 = 16379;
constexpr int ad_hogreham_dieB6 = 16380;
constexpr int ad_hogreham_dieB7 = 16381;
constexpr int ad_hogreham_dieB8 = 16382;
constexpr int ad_hogreham_dieB9 = 16383;
constexpr int ad_hogreham_dieB10 = 16384;
constexpr int ad_hogreham_dieB11 = 16385;
constexpr int ad_hogreham_dieB12 = 16386;
constexpr int ad_hogreham_dieB13 = 16387;
constexpr int ad_hogreham_dieB14 = 16388;
constexpr int ad_hogreham_die = 16389;
constexpr int ad_hogreham_sound = 16390;
constexpr int ad_hogreham_wakeup1a = 16391;
constexpr int ad_hogreham_wakeup2a = 16392;
constexpr int ad_hogreham_wakeup3a = 16393;
constexpr int ad_hogreham_wakeup4a = 16394;
constexpr int ad_hogreham_wakeup5a = 16395;
constexpr int ad_hogreham_wakeup6a = 16396;
constexpr int ad_hogreham_wakeup7a = 16397;
constexpr int ad_hogreham_wakeup8a = 16398;
constexpr int ad_hogreham_wakeup9a = 16399;
constexpr int ad_monster_hogreham = 16400;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ham_hit_wav {69224}; // "ogre/ham_hit.wav"
constexpr game::StrImm ogre_ham_swipe_wav {69226}; // "ogre/ham_swipe.wav"
constexpr game::StrImm ogre_ham_wave_wav {69225}; // "ogre/ham_wave.wav"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_hogreham_mdl {69228}; // "progs/h_hogreham.mdl"
constexpr game::StrImm progs_mon_hogreham_mdl {69227}; // "progs/mon_hogreham.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm progs_w_ogreham_mdl {69229}; // "progs/w_ogreham.mdl"
constexpr game::StrImm was_pulverized_by_a_hammer_ogre {69230}; // " was pulverized by a Hammer Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hogreham.qc:114
static void ad_hogreham_swing6_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogreham_swing6 =[ $swing6, ad_hogreham_swing7 ] {ad_ai_forward(14);
	qc::ad_ai_forward (game::self (), 14.0f);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	game::self ().set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_hogreham.qc:137
static void ad_hogreham_smash10_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogreham_smash10 =[ $smash10, ad_hogreham_smash11 ] {ad_ai_face();
	glm::vec3 v0;
	qc::ad_ai_face (game::self ());
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	game::self ().set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// makevectors (self.angles);    // Put impact infront of ogre
	bi::makevectors (E (G->self)->angles);
	// self.finalangle = self.origin + (v_forward * 56) + (-v_up * 22);
	v0 = E (G->self)->origin + (G->v_forward * 56.0f);
	game::self ().set (&qfields::finalangle, v0 + ((glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 22.0f));
	// ad_particle_explode(self.finalangle, 24, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode (game::self (), E (G->self)->finalangle, 24.0f, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, "ogre/ham_hit.wav", 1, ad_ATTN_IDLE);
	qc::sound (G->self, G->TRUE_, qstr::ogre_ham_hit_wav, 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_hogreham.qc:165
static void ad_hogreham_slam9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hogreham_slam9 =[ $slam9,  ad_hogreham_slam10 ] {ad_ai_charge(6);
	bool t0;
	qc::ad_ai_charge (self, 6.0f);
	// if (random() < 0.2) sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_sight_sound, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else ad_hogreham_sound(4);
	qc::ad_hogreham_sound (self, 4.0f);
	// };
}

// ad/ad_mon_hogreham.qc:173
static void ad_hogreham_slam13_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogreham_slam13 =[ $slam13, ad_hogreham_slam14 ] {
	// ad_ai_chargenoturn(4); self.ad_meleehitsound = "ogre/ham_wave.wav";
	qc::ad_ai_chargenoturn (game::self (), 4.0f);
	game::self ().set (&qfields::ad_meleehitsound, qstr::ogre_ham_wave_wav);
	// ad_ai_shockwave(ad_MONAI_HAMMERIMPACT, ad_MONAI_HAMMERDAMAGE, ad_MONAI_HAMMERRADIUS, ad_MONAI_HAMMERFORWARD, ad_MONAI_HAMMERUP);
	qc::ad_ai_shockwave (G->ad_MONAI_HAMMERIMPACT,
	                     G->IID_LAVA_NAILGUN_,
	                     G->FL_ONGROUND_,
	                     G->VR_GRENSHOT_KNOCK_MIN_,
	                     G->VR_SHOVE_FRICTION_);
	// };
}

// ad/ad_mon_hogreham.qc:180
static void ad_hogreham_slam17_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hogreham_slam17 =[ $slam17, ad_hogreham_run1 ] {
	int t0;
	// if (self.enemy.health > 1) {
	if (E (self->enemy)->health > 1.0f)
	{
		// if (ad_visxray(self.enemy, self.view_ofs, self.enemy.view_ofs, ad_FALSE)) {
		t0 = QI (qc::ad_visxray (self, self->enemy, self->view_ofs, E (self->enemy)->view_ofs, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_hogreham.qc:193
void ad_hogreham_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_melee);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// if (self.spawnflags & ad_MON_HOGRE_METAL) ad_hogreham_slam1();
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		game::playFrame (G->ad_hogreham_slam1, self);
		// };
		return;
	}
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.5) ad_hogreham_smash1();
	if (self->lip < 0.5f)
	{
		game::playFrame (G->ad_hogreham_smash1, self);
		// };
		return;
	}
	// else ad_hogreham_swing1();
	game::playFrame (G->ad_hogreham_swing1, self);
	// };
}

// ad/ad_mon_hogreham.qc:207
static void ad_hogreham_shoot1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hogreham_shoot1 =[ $shoot1,  ad_hogreham_shoot2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogreham.qc:210
static void ad_hogreham_shoot2_act (Ent self)
{
	// void() ad_hogreham_shoot2 =[ $shoot2,  ad_hogreham_shoot3 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogreham.qc:212
static void ad_hogreham_shoot3_act (Ent self)
{
	// void() ad_hogreham_shoot3 =[ $shoot3,  ad_hogreham_shoot4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogreham.qc:269
void ad_hogreham_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_pain);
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
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.65) ad_hogreham_painA1 ();
			if (self->lip < 0.649999976f)
			{
				game::playFrame (G->ad_hogreham_painA1);
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogreham_painB1 ();
				game::playFrame (G->ad_hogreham_painB1);
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogreham_painC1 ();
				game::playFrame (G->ad_hogreham_painC1);
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_pain_finished = time + 1.3;
				self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
				// ad_hogre_painC1 (); // Fall to ground
				game::playFrame (G->ad_hogre_painC1);
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.7;
			self.set (&qfields::ad_pain_finished, G->time + 1.70000005f);
			// ad_hogre_painB1 (); // Stagger backwards
			game::playFrame (G->ad_hogre_painB1);
		}
		// };
	}
}

// ad/ad_mon_hogreham.qc:310
static void ad_hogreham_dieA3_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogreham_dieA3 =[ $deathA3, ad_hogreham_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogreham.qc:324
static void ad_hogreham_dieB4_act (Ent self)
{
	// void() ad_hogreham_dieB4 =[ $deathB4, ad_hogreham_dieB5 ] {ad_ai_back(1);
	qc::ad_ai_back (self, 1.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	self.set (&qfields::solid, 0.0f);
	if (!QI (self->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogreham.qc:338
void ad_hogreham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.5) ad_hogreham_dieA1();
		if (E (G->self)->lip < 0.5f)
		{
			game::playFrame (G->ad_hogreham_dieA1);
			// };
			return;
		}
		// else ad_hogreham_dieB1();
		game::playFrame (G->ad_hogreham_dieB1);
	}
	// };
}

// ad/ad_mon_hogreham.qc:352
void ad_hogreham_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_sound);
	// if (ad_soundtype == 1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 1.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_soundtype == 2) sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 2.0f)
	{
		qc::sound (self, G->TRUE_, qstr::ogre_ogsawatk_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 3) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
	if (ad_soundtype == 3.0f)
	{
		qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_WOOD), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_VOICE, "ogre/ham_swipe.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 4.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ham_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_hogreham.qc:385
void ad_monster_hogreham ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogreham);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	if (qc::VR_HUM_Replace (armed::ogreHammer) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapon (vr_agogre: vr_humrepl.cpp)
	}
	// self.mdl = "progs/mon_hogreham.mdl";  // New Ogre Model
	self.set (&qfields::mdl, qstr::progs_mon_hogreham_mdl);
	// self.ad_headmdl = "progs/h_hogreham.mdl";  // Large head
	self.set (&qfields::ad_headmdl, qstr::progs_h_hogreham_mdl);
	// self.ad_gib1mdl = "progs/w_ogreham.mdl";  // Ogre Hammer (3 skins)
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_ogreham_mdl);
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_ogfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_ogfoot2_mdl);
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, qstr::progs_w_ogregl_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGSHOCK));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, qstr::ogre_ogidle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::ogre_ogidle2_wav);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, qstr::ogre_ogdth_wav);
	// precache_sound (self.ad_death_sound);  // Death sound
	bi::precache_sound (self->ad_death_sound);
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
	// precache_sound (self.ad_pain_sound);  // Pain
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound ("ogre/ham_swipe.wav"); // hammer swipe
	bi::precache_sound (qstr::ogre_ham_swipe_wav);
	// precache_sound ("ogre/ham_hit.wav"); // hammer hit ground
	bi::precache_sound (qstr::ogre_ham_hit_wav);
	// precache_sound ("ogre/ham_wave.wav"); // hammer shockwave
	bi::precache_sound (qstr::ogre_ham_wave_wav);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// precache_sound (self.ad_meleehitsound); // hammer hit
	bi::precache_sound (self->ad_meleehitsound);
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, qstr::ogre_ogwake_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = 300;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 300.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.ad_gib1skin = 1;
		self.set (&qfields::ad_gib1skin, 1.0f);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
		// else {
		// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	}
	else
	{
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
		}
		// self.ad_gib4mdl = "";
	}
	self.set (&qfields::ad_gib4mdl, qstr::empty);
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 100;
	self.set (&qfields::ad_pain_flinch, 100.0f);
	// self.ad_pain_timeout = 2;  // High pain resistance
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_pain_longanim = ad_FALSE;
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Hammer range
	self.set (&qfields::ad_meleerange, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_movespeed = 0;      // Cannot be turret
	self.set (&qfields::ad_movespeed, 0.0f);
	// self.ad_deathstring = " was pulverized by a Hammer Ogre\n";
	self.set (&qfields::ad_deathstring, qstr::was_pulverized_by_a_hammer_ogre);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreHamCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreHamCheckAttack);
	// self.ad_th_stand = ad_hogreham_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogreham_stand1);
	// self.ad_th_walk = ad_hogreham_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogreham_walk1);
	// self.ad_th_run = ad_hogreham_run1;
	self.set (&qfields::ad_th_run, G->ad_hogreham_run1);
	// self.ad_th_die = ad_hogreham_die;
	self.set (&qfields::ad_th_die, G->ad_hogreham_die);
	// self.ad_th_melee = ad_hogreham_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogreham_melee);
	// self.ad_th_missile = ad_hogreham_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogreham_shoot1);
	// self.ad_th_pain = ad_hogreham_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogreham_pain);
	// self.ad_th_wakeup = ad_hogreham_wakeup1a;
	self.set (&qfields::ad_th_wakeup, G->ad_hogreham_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 4;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 4.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREHAM; // new style hunter ogre
	self.set (&qfields::ad_classtype, G->ad_CT_MONHOGREHAM);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_hogreham[] = {
	// ad/ad_mon_hogreham.qc:73
	{fnum::ad_hogreham_stand1, 0, fnum::ad_hogreham_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_hogreham_stand2, 1, fnum::ad_hogreham_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_hogreham_stand3, 2, fnum::ad_hogreham_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_hogreham_stand4, 3, fnum::ad_hogreham_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_hogreham_stand5, 4, fnum::ad_hogreham_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_hogreham_stand6, 5, fnum::ad_hogreham_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_hogreham_stand7, 6, fnum::ad_hogreham_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_hogreham_stand8, 7, fnum::ad_hogreham_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8

	// ad/ad_mon_hogreham.qc:83
	{fnum::ad_hogreham_walk1, 8, fnum::ad_hogreham_walk2, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_hogreham_walk2, 9, fnum::ad_hogreham_walk3, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk2
	{fnum::ad_hogreham_walk3, 10, fnum::ad_hogreham_walk4, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_hogreham_walk4, 11, fnum::ad_hogreham_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_hogreham_walk5, 12, fnum::ad_hogreham_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_hogreham_walk6, 13, fnum::ad_hogreham_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk6
	{fnum::ad_hogreham_walk7, 14, fnum::ad_hogreham_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk7
	{fnum::ad_hogreham_walk8, 15, fnum::ad_hogreham_walk9, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk8
	{fnum::ad_hogreham_walk9, 16, fnum::ad_hogreham_walk10, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk9
	{fnum::ad_hogreham_walk10, 17, fnum::ad_hogreham_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_hogreham_walk11, 18, fnum::ad_hogreham_walk12, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk11
	{fnum::ad_hogreham_walk12, 19, fnum::ad_hogreham_walk1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk12

	// ad/ad_mon_hogreham.qc:97
	{fnum::ad_hogreham_run1, 20, fnum::ad_hogreham_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (8.0f); }}, // $run1
	{fnum::ad_hogreham_run2, 21, fnum::ad_hogreham_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (13.0f); }}, // $run2
	{fnum::ad_hogreham_run3, 22, fnum::ad_hogreham_run4, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run3
	{fnum::ad_hogreham_run4, 23, fnum::ad_hogreham_run5, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run4
	{fnum::ad_hogreham_run5, 24, fnum::ad_hogreham_run6, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run5
	{fnum::ad_hogreham_run6, 25, fnum::ad_hogreham_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (16.0f); }}, // $run6
	{fnum::ad_hogreham_run7, 26, fnum::ad_hogreham_run8, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run7
	{fnum::ad_hogreham_run8, 27, fnum::ad_hogreham_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run8

	// ad/ad_mon_hogreham.qc:109
	{fnum::ad_hogreham_swing1, 28, fnum::ad_hogreham_swing2, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $swing1
	{fnum::ad_hogreham_swing2, 29, fnum::ad_hogreham_swing3, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); qc::ad_hogreham_sound (self, 4.0f); }}, // $swing2
	{fnum::ad_hogreham_swing3, 30, fnum::ad_hogreham_swing4, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $swing3
	{fnum::ad_hogreham_swing4, 31, fnum::ad_hogreham_swing5, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $swing4
	{fnum::ad_hogreham_swing5, 32, fnum::ad_hogreham_swing6, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $swing5
	{fnum::ad_hogreham_swing6, 33, fnum::ad_hogreham_swing7, ad_hogreham_swing6_act}, // $swing6
	{fnum::ad_hogreham_swing7, 34, fnum::ad_hogreham_swing8, [] (Ent self) { QCPP_VM (); qc::ad_ai_forward (self, 7.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $swing7
	{fnum::ad_hogreham_swing8, 35, fnum::ad_hogreham_swing9, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $swing8
	{fnum::ad_hogreham_swing9, 36, fnum::ad_hogreham_swing10, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $swing9
	{fnum::ad_hogreham_swing10, 37, fnum::ad_hogreham_swing11, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $swing10
	{fnum::ad_hogreham_swing11, 38, fnum::ad_hogreham_swing12, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $swing11
	{fnum::ad_hogreham_swing12, 39, fnum::ad_hogreham_swing13, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $swing12
	{fnum::ad_hogreham_swing13, 40, fnum::ad_hogreham_swing14, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing13
	{fnum::ad_hogreham_swing14, 41, fnum::ad_hogreham_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing14

	// ad/ad_mon_hogreham.qc:128
	{fnum::ad_hogreham_smash1, 42, fnum::ad_hogreham_smash2, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $smash1
	{fnum::ad_hogreham_smash2, 43, fnum::ad_hogreham_smash3, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); qc::ad_hogreham_sound (self, 4.0f); }}, // $smash2
	{fnum::ad_hogreham_smash3, 44, fnum::ad_hogreham_smash4, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $smash3
	{fnum::ad_hogreham_smash4, 45, fnum::ad_hogreham_smash5, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $smash4
	{fnum::ad_hogreham_smash5, 46, fnum::ad_hogreham_smash6, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $smash5
	{fnum::ad_hogreham_smash6, 47, fnum::ad_hogreham_smash7, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash6
	{fnum::ad_hogreham_smash7, 48, fnum::ad_hogreham_smash8, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash7
	{fnum::ad_hogreham_smash8, 49, fnum::ad_hogreham_smash9, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $smash8
	{fnum::ad_hogreham_smash9, 50, fnum::ad_hogreham_smash10, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash9
	{fnum::ad_hogreham_smash10, 51, fnum::ad_hogreham_smash11, ad_hogreham_smash10_act}, // $smash10
	{fnum::ad_hogreham_smash11, 52, fnum::ad_hogreham_smash12}, // $smash11
	{fnum::ad_hogreham_smash12, 53, fnum::ad_hogreham_smash13}, // $smash12
	{fnum::ad_hogreham_smash13, 54, fnum::ad_hogreham_smash14, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash13
	{fnum::ad_hogreham_smash14, 55, fnum::ad_hogreham_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash14

	// ad/ad_mon_hogreham.qc:157
	{fnum::ad_hogreham_slam1, 56, fnum::ad_hogreham_slam2, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $slam1
	{fnum::ad_hogreham_slam2, 57, fnum::ad_hogreham_slam3, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $slam2
	{fnum::ad_hogreham_slam3, 58, fnum::ad_hogreham_slam4, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $slam3
	{fnum::ad_hogreham_slam4, 59, fnum::ad_hogreham_slam5, [] (Ent self) { qc::ad_ai_charge (self, 2.0f); }}, // $slam4
	{fnum::ad_hogreham_slam5, 60, fnum::ad_hogreham_slam6, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $slam5
	{fnum::ad_hogreham_slam6, 61, fnum::ad_hogreham_slam7, [] (Ent self) { qc::ad_ai_charge (self, 3.0f); }}, // $slam6
	{fnum::ad_hogreham_slam7, 62, fnum::ad_hogreham_slam8, [] (Ent self) { qc::ad_ai_face (self); }}, // $slam7
	{fnum::ad_hogreham_slam8, 63, fnum::ad_hogreham_slam9, [] (Ent self) { qc::ad_ai_face (self); }}, // $slam8
	{fnum::ad_hogreham_slam9, 64, fnum::ad_hogreham_slam10, ad_hogreham_slam9_act}, // $slam9
	{fnum::ad_hogreham_slam10, 65, fnum::ad_hogreham_slam11, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $slam10
	{fnum::ad_hogreham_slam11, 66, fnum::ad_hogreham_slam12, [] (Ent self) { qc::ad_ai_charge (self, 8.0f); }}, // $slam11
	{fnum::ad_hogreham_slam12, 67, fnum::ad_hogreham_slam13, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $slam12
	{fnum::ad_hogreham_slam13, 68, fnum::ad_hogreham_slam14, ad_hogreham_slam13_act}, // $slam13
	{fnum::ad_hogreham_slam14, 69, fnum::ad_hogreham_slam15, [] (Ent self) { qc::ad_ai_chargenoturn (self, 3.0f); }}, // $slam14
	{fnum::ad_hogreham_slam15, 70, fnum::ad_hogreham_slam16}, // $slam15
	{fnum::ad_hogreham_slam16, 71, fnum::ad_hogreham_slam17}, // $slam16
	{fnum::ad_hogreham_slam17, 72, fnum::ad_hogreham_run1, ad_hogreham_slam17_act}, // $slam17

	// ad/ad_mon_hogreham.qc:207
	{fnum::ad_hogreham_shoot1, 81, fnum::ad_hogreham_shoot2, ad_hogreham_shoot1_act}, // $shoot1
	{fnum::ad_hogreham_shoot2, 82, fnum::ad_hogreham_shoot3, ad_hogreham_shoot2_act}, // $shoot2
	{fnum::ad_hogreham_shoot3, 83, fnum::ad_hogreham_shoot4, ad_hogreham_shoot3_act}, // $shoot3
	{fnum::ad_hogreham_shoot4, 84, fnum::ad_hogreham_shoot5, [] (Ent self) { qc::ad_ai_face (self); qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin); }}, // $shoot4
	{fnum::ad_hogreham_shoot5, 85, fnum::ad_hogreham_shoot6, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot5
	{fnum::ad_hogreham_shoot6, 86, fnum::ad_hogreham_shoot7, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot6
	{fnum::ad_hogreham_shoot7, 87, fnum::ad_hogreham_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot7

	// ad/ad_mon_hogreham.qc:223
	{fnum::ad_hogreham_painA1, 94, fnum::ad_hogreham_painA2}, // $painA1
	{fnum::ad_hogreham_painA2, 95, fnum::ad_hogreham_painA3}, // $painA2
	{fnum::ad_hogreham_painA3, 96, fnum::ad_hogreham_painA4}, // $painA3
	{fnum::ad_hogreham_painA4, 97, fnum::ad_hogreham_painA5}, // $painA4
	{fnum::ad_hogreham_painA5, 98, fnum::ad_hogreham_run1}, // $painA5

	// ad/ad_mon_hogreham.qc:232
	{fnum::ad_hogreham_painB1, 99, fnum::ad_hogreham_painB2, [] (Ent self) { qc::ad_ai_pain (self, 7.0f); }}, // $painB1
	{fnum::ad_hogreham_painB2, 100, fnum::ad_hogreham_painB3, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $painB2
	{fnum::ad_hogreham_painB3, 101, fnum::ad_hogreham_painB4}, // $painB3
	{fnum::ad_hogreham_painB4, 102, fnum::ad_hogreham_painB5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painB4
	{fnum::ad_hogreham_painB5, 103, fnum::ad_hogreham_painB6}, // $painB5
	{fnum::ad_hogreham_painB6, 104, fnum::ad_hogreham_painB7, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB6
	{fnum::ad_hogreham_painB7, 105, fnum::ad_hogreham_painB8, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB7
	{fnum::ad_hogreham_painB8, 106, fnum::ad_hogreham_painB9, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB8
	{fnum::ad_hogreham_painB9, 107, fnum::ad_hogreham_painB10, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB9
	{fnum::ad_hogreham_painB10, 108, fnum::ad_hogreham_painB11, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB10
	{fnum::ad_hogreham_painB11, 109, fnum::ad_hogreham_painB12, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB11
	{fnum::ad_hogreham_painB12, 110, fnum::ad_hogreham_painB13, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB12
	{fnum::ad_hogreham_painB13, 111, fnum::ad_hogreham_run1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_forward (self, 2.0f); }}, // $painB13

	// ad/ad_mon_hogreham.qc:249
	{fnum::ad_hogreham_painC1, 112, fnum::ad_hogreham_painC2, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $painC1
	{fnum::ad_hogreham_painC2, 113, fnum::ad_hogreham_painC3, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painC2
	{fnum::ad_hogreham_painC3, 114, fnum::ad_hogreham_painC4}, // $painC3
	{fnum::ad_hogreham_painC4, 115, fnum::ad_hogreham_painC5}, // $painC4
	{fnum::ad_hogreham_painC5, 116, fnum::ad_hogreham_painC6, [] (Ent self) { qc::ad_hogreham_sound (self, 3.0f); }}, // $painC5; Ogre hits floor
	{fnum::ad_hogreham_painC6, 117, fnum::ad_hogreham_painC7}, // $painC6
	{fnum::ad_hogreham_painC7, 118, fnum::ad_hogreham_painC8}, // $painC7
	{fnum::ad_hogreham_painC8, 119, fnum::ad_hogreham_painC9}, // $painC8
	{fnum::ad_hogreham_painC9, 120, fnum::ad_hogreham_painC10}, // $painC9
	{fnum::ad_hogreham_painC10, 121, fnum::ad_hogreham_painC11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painC10
	{fnum::ad_hogreham_painC11, 122, fnum::ad_hogreham_painC12}, // $painC11
	{fnum::ad_hogreham_painC12, 123, fnum::ad_hogreham_painC13}, // $painC12
	{fnum::ad_hogreham_painC13, 124, fnum::ad_hogreham_painC14, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_forward (self, 3.0f); }}, // $painC13
	{fnum::ad_hogreham_painC14, 125, fnum::ad_hogreham_painC15, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC14
	{fnum::ad_hogreham_painC15, 126, fnum::ad_hogreham_painC16, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC15
	{fnum::ad_hogreham_painC16, 127, fnum::ad_hogreham_painC17, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $painC16
	{fnum::ad_hogreham_painC17, 128, fnum::ad_hogreham_run1, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC17

	// ad/ad_mon_hogreham.qc:308
	{fnum::ad_hogreham_dieA1, 137, fnum::ad_hogreham_dieA2, [] (Ent self) { qc::ad_ai_forward (self, 14.0f); }}, // $deathA1
	{fnum::ad_hogreham_dieA2, 138, fnum::ad_hogreham_dieA3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 14.0f); }}, // $deathA2
	{fnum::ad_hogreham_dieA3, 139, fnum::ad_hogreham_dieA4, ad_hogreham_dieA3_act}, // $deathA3
	{fnum::ad_hogreham_dieA4, 140, fnum::ad_hogreham_dieA5, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA4
	{fnum::ad_hogreham_dieA5, 141, fnum::ad_hogreham_dieA6, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA5
	{fnum::ad_hogreham_dieA6, 142, fnum::ad_hogreham_dieA7, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA6
	{fnum::ad_hogreham_dieA7, 143, fnum::ad_hogreham_dieA8, [] (Ent self) { qc::ad_hogreham_sound (self, 3.0f); }}, // $deathA7; Hammer hits floor
	{fnum::ad_hogreham_dieA8, 144, fnum::ad_hogreham_dieA9}, // $deathA8
	{fnum::ad_hogreham_dieA9, 145, fnum::ad_hogreham_dieA10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathA9
	{fnum::ad_hogreham_dieA10, 146, fnum::ad_hogreham_dieA10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathA10

	// ad/ad_mon_hogreham.qc:321
	{fnum::ad_hogreham_dieB1, 147, fnum::ad_hogreham_dieB2, [] (Ent self) { qc::ad_ai_back (self, 4.0f); }}, // $deathB1
	{fnum::ad_hogreham_dieB2, 148, fnum::ad_hogreham_dieB3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_back (game::self (), 10.0f); }}, // $deathB2
	{fnum::ad_hogreham_dieB3, 149, fnum::ad_hogreham_dieB4, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_back (game::self (), 3.0f); }}, // $deathB3
	{fnum::ad_hogreham_dieB4, 150, fnum::ad_hogreham_dieB5, ad_hogreham_dieB4_act}, // $deathB4
	{fnum::ad_hogreham_dieB5, 151, fnum::ad_hogreham_dieB6}, // $deathB5
	{fnum::ad_hogreham_dieB6, 152, fnum::ad_hogreham_dieB7}, // $deathB6
	{fnum::ad_hogreham_dieB7, 153, fnum::ad_hogreham_dieB8, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB7
	{fnum::ad_hogreham_dieB8, 154, fnum::ad_hogreham_dieB9, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB8
	{fnum::ad_hogreham_dieB9, 155, fnum::ad_hogreham_dieB10, [] (Ent self) { qc::ad_hogreham_sound (self, 3.0f); }}, // $deathB9; Hammer hits floor
	{fnum::ad_hogreham_dieB10, 156, fnum::ad_hogreham_dieB11}, // $deathB10
	{fnum::ad_hogreham_dieB11, 157, fnum::ad_hogreham_dieB12}, // $deathB11
	{fnum::ad_hogreham_dieB12, 158, fnum::ad_hogreham_dieB13}, // $deathB12
	{fnum::ad_hogreham_dieB13, 159, fnum::ad_hogreham_dieB14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB13
	{fnum::ad_hogreham_dieB14, 160, fnum::ad_hogreham_dieB14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB14

	// ad/ad_mon_hogreham.qc:364
	{fnum::ad_hogreham_wakeup1a, 48, fnum::ad_hogreham_wakeup2a, [] (Ent self) { qc::ad_monster_sightsound (self); }}, // $smash7

	// ad/ad_mon_hogreham.qc:365
	{fnum::ad_hogreham_wakeup2a, 47, fnum::ad_hogreham_wakeup3a}, // $smash6

	// ad/ad_mon_hogreham.qc:366
	{fnum::ad_hogreham_wakeup3a, 49, fnum::ad_hogreham_wakeup4a}, // $smash8

	// ad/ad_mon_hogreham.qc:367
	{fnum::ad_hogreham_wakeup4a, 50, fnum::ad_hogreham_wakeup5a}, // $smash9

	// ad/ad_mon_hogreham.qc:368
	{fnum::ad_hogreham_wakeup5a, 51, fnum::ad_hogreham_wakeup6a}, // $smash10

	// ad/ad_mon_hogreham.qc:369
	{fnum::ad_hogreham_wakeup6a, 52, fnum::ad_hogreham_wakeup7a}, // $smash11

	// ad/ad_mon_hogreham.qc:370
	{fnum::ad_hogreham_wakeup7a, 53, fnum::ad_hogreham_wakeup8a}, // $smash12

	// ad/ad_mon_hogreham.qc:371
	{fnum::ad_hogreham_wakeup8a, 54, fnum::ad_hogreham_wakeup9a}, // $smash13

	// ad/ad_mon_hogreham.qc:372
	{fnum::ad_hogreham_wakeup9a, 55, fnum::ad_hogreham_run1}, // $smash14
};
// clang-format on
extern const game::FrameTable ad_mon_hogreham_frames {frames_ad_mon_hogreham, (int)Q_COUNTOF (frames_ad_mon_hogreham)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogreham_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hogreham_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hogreham_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_die ();
	QCPP_DONEG ();
}
void ad_hogreham_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogreham_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_monster_hogreham ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hogreham ();
	QCPP_DONEG ();
}
} // namespace qct
