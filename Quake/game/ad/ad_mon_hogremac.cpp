// ad_mon_hogremac.cpp -- the game code of QuakeC's ad/ad_mon_hogremac.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogremac.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogremac.h"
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
constexpr int ad_hogremac_stand1 = 16401;
constexpr int ad_hogremac_stand2 = 16402;
constexpr int ad_hogremac_stand3 = 16403;
constexpr int ad_hogremac_stand4 = 16404;
constexpr int ad_hogremac_stand5 = 16405;
constexpr int ad_hogremac_stand6 = 16406;
constexpr int ad_hogremac_stand7 = 16407;
constexpr int ad_hogremac_stand8 = 16408;
constexpr int ad_hogremac_walkB1 = 16409;
constexpr int ad_hogremac_walkB2 = 16410;
constexpr int ad_hogremac_walkB3 = 16411;
constexpr int ad_hogremac_walkB4 = 16412;
constexpr int ad_hogremac_walkB5 = 16413;
constexpr int ad_hogremac_walkB6 = 16414;
constexpr int ad_hogremac_walkB7 = 16415;
constexpr int ad_hogremac_walkB8 = 16416;
constexpr int ad_hogremac_walkB9 = 16417;
constexpr int ad_hogremac_walkB10 = 16418;
constexpr int ad_hogremac_walkB11 = 16419;
constexpr int ad_hogremac_walkB12 = 16420;
constexpr int ad_hogremac_walk1 = 16421;
constexpr int ad_hogremac_walk2 = 16422;
constexpr int ad_hogremac_walk3 = 16423;
constexpr int ad_hogremac_walk4 = 16424;
constexpr int ad_hogremac_walk5 = 16425;
constexpr int ad_hogremac_walk6 = 16426;
constexpr int ad_hogremac_walk7 = 16427;
constexpr int ad_hogremac_walk8 = 16428;
constexpr int ad_hogremac_walk9 = 16429;
constexpr int ad_hogremac_walk10 = 16430;
constexpr int ad_hogremac_walk11 = 16431;
constexpr int ad_hogremac_walk12 = 16432;
constexpr int ad_hogremac_run1 = 16433;
constexpr int ad_hogremac_run2 = 16434;
constexpr int ad_hogremac_run3 = 16435;
constexpr int ad_hogremac_run4 = 16436;
constexpr int ad_hogremac_run5 = 16437;
constexpr int ad_hogremac_run6 = 16438;
constexpr int ad_hogremac_run7 = 16439;
constexpr int ad_hogremac_run8 = 16440;
constexpr int ad_hogremac_swing1 = 16441;
constexpr int ad_hogremac_swing2 = 16442;
constexpr int ad_hogremac_swing3 = 16443;
constexpr int ad_hogremac_swing4 = 16444;
constexpr int ad_hogremac_swing5 = 16445;
constexpr int ad_hogremac_swing6 = 16446;
constexpr int ad_hogremac_swing7 = 16447;
constexpr int ad_hogremac_swing8 = 16448;
constexpr int ad_hogremac_swing9 = 16449;
constexpr int ad_hogremac_swing10 = 16450;
constexpr int ad_hogremac_swing11 = 16451;
constexpr int ad_hogremac_swing12 = 16452;
constexpr int ad_hogremac_swing13 = 16453;
constexpr int ad_hogremac_swing14 = 16454;
constexpr int ad_hogremac_smash1 = 16455;
constexpr int ad_hogremac_smash2 = 16456;
constexpr int ad_hogremac_smash3 = 16457;
constexpr int ad_hogremac_smash4 = 16458;
constexpr int ad_hogremac_smash5 = 16459;
constexpr int ad_hogremac_smash6 = 16460;
constexpr int ad_hogremac_smash7 = 16461;
constexpr int ad_hogremac_smash8 = 16462;
constexpr int ad_hogremac_smash9 = 16463;
constexpr int ad_hogremac_smash10 = 16464;
constexpr int ad_hogremac_smash11 = 16465;
constexpr int ad_hogremac_smash12 = 16466;
constexpr int ad_hogremac_smash13 = 16467;
constexpr int ad_hogremac_smash14 = 16468;
constexpr int ad_hogremac_melee = 16469;
constexpr int ad_hogremac_shoot1 = 16470;
constexpr int ad_hogremac_shoot2 = 16471;
constexpr int ad_hogremac_shoot3 = 16472;
constexpr int ad_hogremac_shoot4 = 16473;
constexpr int ad_hogremac_shoot5 = 16474;
constexpr int ad_hogremac_shoot6 = 16475;
constexpr int ad_hogremac_shoot7 = 16476;
constexpr int ad_hogremac_painA1 = 16477;
constexpr int ad_hogremac_painA2 = 16478;
constexpr int ad_hogremac_painA3 = 16479;
constexpr int ad_hogremac_painA4 = 16480;
constexpr int ad_hogremac_painA5 = 16481;
constexpr int ad_hogremac_painB1 = 16482;
constexpr int ad_hogremac_painB2 = 16483;
constexpr int ad_hogremac_painB3 = 16484;
constexpr int ad_hogremac_painB4 = 16485;
constexpr int ad_hogremac_painB5 = 16486;
constexpr int ad_hogremac_painB6 = 16487;
constexpr int ad_hogremac_painB7 = 16488;
constexpr int ad_hogremac_painB8 = 16489;
constexpr int ad_hogremac_painB9 = 16490;
constexpr int ad_hogremac_painB10 = 16491;
constexpr int ad_hogremac_painB11 = 16492;
constexpr int ad_hogremac_painB12 = 16493;
constexpr int ad_hogremac_painB13 = 16494;
constexpr int ad_hogremac_painC1 = 16495;
constexpr int ad_hogremac_painC2 = 16496;
constexpr int ad_hogremac_painC3 = 16497;
constexpr int ad_hogremac_painC4 = 16498;
constexpr int ad_hogremac_painC5 = 16499;
constexpr int ad_hogremac_painC6 = 16500;
constexpr int ad_hogremac_painC7 = 16501;
constexpr int ad_hogremac_painC8 = 16502;
constexpr int ad_hogremac_painC9 = 16503;
constexpr int ad_hogremac_painC10 = 16504;
constexpr int ad_hogremac_painC11 = 16505;
constexpr int ad_hogremac_painC12 = 16506;
constexpr int ad_hogremac_painC13 = 16507;
constexpr int ad_hogremac_painC14 = 16508;
constexpr int ad_hogremac_painC15 = 16509;
constexpr int ad_hogremac_painC16 = 16510;
constexpr int ad_hogremac_painC17 = 16511;
constexpr int ad_hogremac_pain = 16512;
constexpr int ad_hogremac_dieA1 = 16513;
constexpr int ad_hogremac_dieA2 = 16514;
constexpr int ad_hogremac_dieA3 = 16515;
constexpr int ad_hogremac_dieA4 = 16516;
constexpr int ad_hogremac_dieA5 = 16517;
constexpr int ad_hogremac_dieA6 = 16518;
constexpr int ad_hogremac_dieA7 = 16519;
constexpr int ad_hogremac_dieA8 = 16520;
constexpr int ad_hogremac_dieA9 = 16521;
constexpr int ad_hogremac_dieA10 = 16522;
constexpr int ad_hogremac_dieB1 = 16523;
constexpr int ad_hogremac_dieB2 = 16524;
constexpr int ad_hogremac_dieB3 = 16525;
constexpr int ad_hogremac_dieB4 = 16526;
constexpr int ad_hogremac_dieB5 = 16527;
constexpr int ad_hogremac_dieB6 = 16528;
constexpr int ad_hogremac_dieB7 = 16529;
constexpr int ad_hogremac_dieB8 = 16530;
constexpr int ad_hogremac_dieB9 = 16531;
constexpr int ad_hogremac_dieB10 = 16532;
constexpr int ad_hogremac_dieB11 = 16533;
constexpr int ad_hogremac_dieB12 = 16534;
constexpr int ad_hogremac_dieB13 = 16535;
constexpr int ad_hogremac_dieB14 = 16536;
constexpr int ad_hogremac_die = 16537;
constexpr int ad_hogremac_sound = 16538;
constexpr int ad_hogremac_wakeup1a = 16539;
constexpr int ad_hogremac_wakeup2a = 16540;
constexpr int ad_hogremac_wakeup3a = 16541;
constexpr int ad_hogremac_wakeup4a = 16542;
constexpr int ad_hogremac_wakeup5a = 16543;
constexpr int ad_hogremac_wakeup6a = 16544;
constexpr int ad_hogremac_wakeup7a = 16545;
constexpr int ad_hogremac_wakeup8a = 16546;
constexpr int ad_hogremac_wakeup9a = 16547;
constexpr int ad_monster_hogremac = 16548;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ogre_ham_hit_wav {69224}; // "ogre/ham_hit.wav"
constexpr game::StrImm ogre_ham_swipe_wav {69226}; // "ogre/ham_swipe.wav"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm progs_gib_ogfoot1_mdl {68742}; // "progs/gib_ogfoot1.mdl"
constexpr game::StrImm progs_gib_ogfoot2_mdl {68743}; // "progs/gib_ogfoot2.mdl"
constexpr game::StrImm progs_h_hogre_mdl {69222}; // "progs/h_hogre.mdl"
constexpr game::StrImm progs_mon_hogremac_mdl {69231}; // "progs/mon_hogremac.mdl"
constexpr game::StrImm progs_w_ogregl_mdl {68744}; // "progs/w_ogregl.mdl"
constexpr game::StrImm progs_w_ogremac_mdl {69232}; // "progs/w_ogremac.mdl"
constexpr game::StrImm was_smashed_by_a_mace_ogre {69233}; // " was smashed by a Mace Ogre\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_hogremac.qc:94
static void ad_hogremac_walkB8_act (Ent)
{
	// void() ad_hogremac_walkB8 =[ $walkB8, ad_hogremac_walkB9 ] {ad_ai_walk(7);
	bool t0;
	qc::ad_ai_walk (7.0f);
	// if (random() < 0.1) ad_hogremac_sound(1);};
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::ad_hogremac_sound (game::self (), 1.0f);
	}
}

// ad/ad_mon_hogremac.qc:110
static void ad_hogremac_walk9_act (Ent)
{
	// void() ad_hogremac_walk9 =[ $walk9,  ad_hogremac_walk10] {ad_ai_walk(4);
	bool t0;
	qc::ad_ai_walk (4.0f);
	// if (random() < 0.1) ad_hogremac_sound(1);};
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		qc::ad_hogremac_sound (game::self (), 1.0f);
	}
}

// ad/ad_mon_hogremac.qc:114
static void ad_hogremac_walk12_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogremac_walk12 =[ $walk12, ad_hogremac_walk1 ] {ad_monster_footstep(ad_FALSE);
	float t0;
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// if (random() < 0.05) self.think = ad_hogremac_walkB1;
	t0 = qbi::random () < 0.0500000007f;
	if (QI (t0))
	{
		game::self ().set (&qfields::think, G->ad_hogremac_walkB1);
	}
	// ad_ai_walk(4);};
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_hogremac.qc:136
static void ad_hogremac_swing6_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogremac_swing6 =[ $swing6, ad_hogremac_swing7 ] {ad_ai_forward(7);
	qc::ad_ai_forward (game::self (), 7.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;};
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (20.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
}

// ad/ad_mon_hogremac.qc:157
static void ad_hogremac_smash10_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogremac_smash10=[ $smash10, ad_hogremac_smash11 ] {ad_ai_face();
	glm::vec3 v0;
	qc::ad_ai_face (game::self ());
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

// ad/ad_mon_hogremac.qc:171
void ad_hogremac_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_melee);
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.5) ad_hogremac_smash1();
	if (self->lip < 0.5f)
	{
		game::playFrame (G->ad_hogremac_smash1, self);
		// };
		return;
	}
	// else ad_hogremac_swing1();
	game::playFrame (G->ad_hogremac_swing1, self);
	// };
}

// ad/ad_mon_hogremac.qc:235
static void ad_hogremac_shoot1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_hogremac_shoot1 =[ $shoot1,  ad_hogremac_shoot2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogremac.qc:238
static void ad_hogremac_shoot2_act (Ent self)
{
	// void() ad_hogremac_shoot2 =[ $shoot2,  ad_hogremac_shoot3 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogremac.qc:240
static void ad_hogremac_shoot3_act (Ent self)
{
	// void() ad_hogremac_shoot3 =[ $shoot3,  ad_hogremac_shoot4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_hogremac.qc:297
void ad_hogremac_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_pain);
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
			// if (self.lip < 0.65) ad_hogremac_painA1 ();
			if (self->lip < 0.649999976f)
			{
				game::playFrame (G->ad_hogremac_painA1);
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogremac_painB1 ();
				game::playFrame (G->ad_hogremac_painB1);
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogremac_painC1 ();
				game::playFrame (G->ad_hogremac_painC1);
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
				// ad_hogremac_painC1 (); // Fall to ground
				game::playFrame (G->ad_hogremac_painC1);
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.7;
			self.set (&qfields::ad_pain_finished, G->time + 1.70000005f);
			// ad_hogremac_painB1 (); // Stagger backwards
			game::playFrame (G->ad_hogremac_painB1);
		}
		// };
	}
}

// ad/ad_mon_hogremac.qc:340
static void ad_hogremac_dieA3_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogremac_dieA3 =[ $deathA3, ad_hogremac_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_forward (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogremac.qc:355
static void ad_hogremac_dieB3_act (Ent)
{
	QCPP_VM ();
	// void() ad_hogremac_dieB3 =[ $deathB3, ad_hogremac_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_hogremac.qc:371
void ad_hogremac_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (self.lip < 0.5) ad_hogremac_dieA1();
		if (E (G->self)->lip < 0.5f)
		{
			game::playFrame (G->ad_hogremac_dieA1);
			// };
			return;
		}
		// else ad_hogremac_dieB1();
		game::playFrame (G->ad_hogremac_dieB1);
	}
	// };
}

// ad/ad_mon_hogremac.qc:384
void ad_hogremac_sound (Ent self, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogremac_sound);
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

// ad/ad_mon_hogremac.qc:417
void ad_monster_hogremac ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogremac);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	if (qc::VR_HUM_Replace (armed::ogreMace) != 0.0f)
	{
		return; // AD support: an armed ogre with its weapon (vr_agogre: vr_humrepl.cpp)
	}
	// self.mdl = "progs/mon_hogremac.mdl";  // New Ogre Model
	self.set (&qfields::mdl, qstr::progs_mon_hogremac_mdl);
	// self.ad_headmdl = "progs/h_hogre.mdl";   // Large Head
	self.set (&qfields::ad_headmdl, qstr::progs_h_hogre_mdl);
	// self.ad_gib1mdl = "progs/w_ogremac.mdl";  // Heavy Mace
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_ogremac_mdl);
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
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, qstr::empty);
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
	// precache_sound ("ogre/ham_swipe.wav"); // mace swipe
	bi::precache_sound (qstr::ogre_ham_swipe_wav);
	// precache_sound ("ogre/ham_hit.wav"); // mace hit ground
	bi::precache_sound (qstr::ogre_ham_hit_wav);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// precache_sound (self.ad_meleehitsound); // mace hit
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
	// if (self.health < 1) self.health = 200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
	}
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
	// self.ad_pain_flinch = 30;
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Blunt mace attack
	self.set (&qfields::ad_meleerange, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_deathstring = " was smashed by a Mace Ogre\n";
	self.set (&qfields::ad_deathstring, qstr::was_smashed_by_a_mace_ogre);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_hogremac_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogremac_stand1);
	// self.ad_th_walk = ad_hogremac_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogremac_walk1);
	// self.ad_th_run = ad_hogremac_run1;
	self.set (&qfields::ad_th_run, G->ad_hogremac_run1);
	// self.ad_th_die = ad_hogremac_die;
	self.set (&qfields::ad_th_die, G->ad_hogremac_die);
	// self.ad_th_melee = ad_hogremac_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogremac_melee);
	// self.ad_th_missile = ad_hogremac_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogremac_shoot1);
	// self.ad_th_pain = ad_hogremac_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogremac_pain);
	// self.ad_th_wakeup = ad_hogremac_wakeup1a;
	self.set (&qfields::ad_th_wakeup, G->ad_hogremac_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREMAC; // new style hunter ogre
	self.set (&qfields::ad_classtype, G->VR_RT_GIVEUP_);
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
static constexpr game::Frame frames_ad_mon_hogremac[] = {
	// ad/ad_mon_hogremac.qc:77
	{fnum::ad_hogremac_stand1, 0, fnum::ad_hogremac_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_hogremac_stand2, 1, fnum::ad_hogremac_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_hogremac_stand3, 2, fnum::ad_hogremac_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_hogremac_stand4, 3, fnum::ad_hogremac_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_hogremac_stand5, 4, fnum::ad_hogremac_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_hogremac_stand6, 5, fnum::ad_hogremac_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_hogremac_stand7, 6, fnum::ad_hogremac_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_hogremac_stand8, 7, fnum::ad_hogremac_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8

	// ad/ad_mon_hogremac.qc:87
	{fnum::ad_hogremac_walkB1, 20, fnum::ad_hogremac_walkB2, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walkB1
	{fnum::ad_hogremac_walkB2, 21, fnum::ad_hogremac_walkB3, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walkB2
	{fnum::ad_hogremac_walkB3, 22, fnum::ad_hogremac_walkB4, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (6.0f); }}, // $walkB3
	{fnum::ad_hogremac_walkB4, 23, fnum::ad_hogremac_walkB5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walkB4
	{fnum::ad_hogremac_walkB5, 24, fnum::ad_hogremac_walkB6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (0.0f); }}, // $walkB5
	{fnum::ad_hogremac_walkB6, 25, fnum::ad_hogremac_walkB7, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walkB6
	{fnum::ad_hogremac_walkB7, 26, fnum::ad_hogremac_walkB8, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walkB7
	{fnum::ad_hogremac_walkB8, 27, fnum::ad_hogremac_walkB9, ad_hogremac_walkB8_act}, // $walkB8
	{fnum::ad_hogremac_walkB9, 28, fnum::ad_hogremac_walkB10, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walkB9
	{fnum::ad_hogremac_walkB10, 29, fnum::ad_hogremac_walkB11, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walkB10
	{fnum::ad_hogremac_walkB11, 30, fnum::ad_hogremac_walkB12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (0.0f); }}, // $walkB11
	{fnum::ad_hogremac_walkB12, 31, fnum::ad_hogremac_walk1, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walkB12

	// ad/ad_mon_hogremac.qc:102
	{fnum::ad_hogremac_walk1, 8, fnum::ad_hogremac_walk2, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_hogremac_walk2, 9, fnum::ad_hogremac_walk3, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk2
	{fnum::ad_hogremac_walk3, 10, fnum::ad_hogremac_walk4, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_hogremac_walk4, 11, fnum::ad_hogremac_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_hogremac_walk5, 12, fnum::ad_hogremac_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_hogremac_walk6, 13, fnum::ad_hogremac_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk6
	{fnum::ad_hogremac_walk7, 14, fnum::ad_hogremac_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk7
	{fnum::ad_hogremac_walk8, 15, fnum::ad_hogremac_walk9, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk8
	{fnum::ad_hogremac_walk9, 16, fnum::ad_hogremac_walk10, ad_hogremac_walk9_act}, // $walk9
	{fnum::ad_hogremac_walk10, 17, fnum::ad_hogremac_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_hogremac_walk11, 18, fnum::ad_hogremac_walk12, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_hogremac_walk12, 19, fnum::ad_hogremac_walk1, ad_hogremac_walk12_act}, // $walk12

	// ad/ad_mon_hogremac.qc:119
	{fnum::ad_hogremac_run1, 32, fnum::ad_hogremac_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (8.0f); }}, // $run1
	{fnum::ad_hogremac_run2, 33, fnum::ad_hogremac_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (13.0f); }}, // $run2
	{fnum::ad_hogremac_run3, 34, fnum::ad_hogremac_run4, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run3
	{fnum::ad_hogremac_run4, 35, fnum::ad_hogremac_run5, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run4
	{fnum::ad_hogremac_run5, 36, fnum::ad_hogremac_run6, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run5
	{fnum::ad_hogremac_run6, 37, fnum::ad_hogremac_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (16.0f); }}, // $run6
	{fnum::ad_hogremac_run7, 38, fnum::ad_hogremac_run8, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run7
	{fnum::ad_hogremac_run8, 39, fnum::ad_hogremac_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run8

	// ad/ad_mon_hogremac.qc:131
	{fnum::ad_hogremac_swing1, 40, fnum::ad_hogremac_swing2, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $swing1
	{fnum::ad_hogremac_swing2, 41, fnum::ad_hogremac_swing3, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); qc::ad_hogremac_sound (self, 4.0f); }}, // $swing2
	{fnum::ad_hogremac_swing3, 42, fnum::ad_hogremac_swing4, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $swing3
	{fnum::ad_hogremac_swing4, 43, fnum::ad_hogremac_swing5, [] (Ent self) { qc::ad_ai_charge (self, 6.0f); }}, // $swing4
	{fnum::ad_hogremac_swing5, 44, fnum::ad_hogremac_swing6, [] (Ent self) { qc::ad_ai_charge (self, 7.0f); }}, // $swing5
	{fnum::ad_hogremac_swing6, 45, fnum::ad_hogremac_swing7, ad_hogremac_swing6_act}, // $swing6
	{fnum::ad_hogremac_swing7, 46, fnum::ad_hogremac_swing8, [] (Ent self) { QCPP_VM (); qc::ad_ai_forward (self, 4.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $swing7
	{fnum::ad_hogremac_swing8, 47, fnum::ad_hogremac_swing9, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $swing8
	{fnum::ad_hogremac_swing9, 48, fnum::ad_hogremac_swing10, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $swing9
	{fnum::ad_hogremac_swing10, 49, fnum::ad_hogremac_swing11, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $swing10
	{fnum::ad_hogremac_swing11, 50, fnum::ad_hogremac_swing12, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $swing11
	{fnum::ad_hogremac_swing12, 51, fnum::ad_hogremac_swing13, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $swing12
	{fnum::ad_hogremac_swing13, 52, fnum::ad_hogremac_swing14, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing13
	{fnum::ad_hogremac_swing14, 53, fnum::ad_hogremac_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $swing14

	// ad/ad_mon_hogremac.qc:148
	{fnum::ad_hogremac_smash1, 54, fnum::ad_hogremac_smash2, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $smash1
	{fnum::ad_hogremac_smash2, 55, fnum::ad_hogremac_smash3, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); qc::ad_hogreham_sound (self, 1.0f); }}, // $smash2
	{fnum::ad_hogremac_smash3, 56, fnum::ad_hogremac_smash4, [] (Ent self) { qc::ad_ai_charge (self, 9.0f); }}, // $smash3
	{fnum::ad_hogremac_smash4, 57, fnum::ad_hogremac_smash5, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $smash4
	{fnum::ad_hogremac_smash5, 58, fnum::ad_hogremac_smash6, [] (Ent self) { qc::ad_ai_charge (self, 12.0f); }}, // $smash5
	{fnum::ad_hogremac_smash6, 59, fnum::ad_hogremac_smash7, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $smash6
	{fnum::ad_hogremac_smash7, 60, fnum::ad_hogremac_smash8, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $smash7
	{fnum::ad_hogremac_smash8, 61, fnum::ad_hogremac_smash9, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $smash8
	{fnum::ad_hogremac_smash9, 62, fnum::ad_hogremac_smash10, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash9
	{fnum::ad_hogremac_smash10, 63, fnum::ad_hogremac_smash11, ad_hogremac_smash10_act}, // $smash10
	{fnum::ad_hogremac_smash11, 64, fnum::ad_hogremac_smash12}, // $smash11
	{fnum::ad_hogremac_smash12, 65, fnum::ad_hogremac_smash13}, // $smash12
	{fnum::ad_hogremac_smash13, 66, fnum::ad_hogremac_smash14, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash13
	{fnum::ad_hogremac_smash14, 67, fnum::ad_hogremac_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $smash14

	// ad/ad_mon_hogremac.qc:235
	{fnum::ad_hogremac_shoot1, 76, fnum::ad_hogremac_shoot2, ad_hogremac_shoot1_act}, // $shoot1
	{fnum::ad_hogremac_shoot2, 77, fnum::ad_hogremac_shoot3, ad_hogremac_shoot2_act}, // $shoot2
	{fnum::ad_hogremac_shoot3, 78, fnum::ad_hogremac_shoot4, ad_hogremac_shoot3_act}, // $shoot3
	{fnum::ad_hogremac_shoot4, 79, fnum::ad_hogremac_shoot5, [] (Ent self) { qc::ad_ai_face (self); qc::ad_MonsterFireGrenade (self, self->origin, E (self->enemy)->origin); }}, // $shoot4
	{fnum::ad_hogremac_shoot5, 80, fnum::ad_hogremac_shoot6, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot5
	{fnum::ad_hogremac_shoot6, 81, fnum::ad_hogremac_shoot7, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot6
	{fnum::ad_hogremac_shoot7, 82, fnum::ad_hogremac_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot7

	// ad/ad_mon_hogremac.qc:251
	{fnum::ad_hogremac_painA1, 89, fnum::ad_hogremac_painA2}, // $painA1
	{fnum::ad_hogremac_painA2, 90, fnum::ad_hogremac_painA3}, // $painA2
	{fnum::ad_hogremac_painA3, 91, fnum::ad_hogremac_painA4}, // $painA3
	{fnum::ad_hogremac_painA4, 92, fnum::ad_hogremac_painA5}, // $painA4
	{fnum::ad_hogremac_painA5, 93, fnum::ad_hogremac_run1}, // $painA5

	// ad/ad_mon_hogremac.qc:260
	{fnum::ad_hogremac_painB1, 94, fnum::ad_hogremac_painB2, [] (Ent self) { qc::ad_ai_pain (self, 7.0f); }}, // $painB1
	{fnum::ad_hogremac_painB2, 95, fnum::ad_hogremac_painB3, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $painB2
	{fnum::ad_hogremac_painB3, 96, fnum::ad_hogremac_painB4}, // $painB3
	{fnum::ad_hogremac_painB4, 97, fnum::ad_hogremac_painB5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painB4
	{fnum::ad_hogremac_painB5, 98, fnum::ad_hogremac_painB6}, // $painB5
	{fnum::ad_hogremac_painB6, 99, fnum::ad_hogremac_painB7, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB6
	{fnum::ad_hogremac_painB7, 100, fnum::ad_hogremac_painB8, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB7
	{fnum::ad_hogremac_painB8, 101, fnum::ad_hogremac_painB9, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB8
	{fnum::ad_hogremac_painB9, 102, fnum::ad_hogremac_painB10, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB9
	{fnum::ad_hogremac_painB10, 103, fnum::ad_hogremac_painB11, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB10
	{fnum::ad_hogremac_painB11, 104, fnum::ad_hogremac_painB12, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB11
	{fnum::ad_hogremac_painB12, 105, fnum::ad_hogremac_painB13, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $painB12
	{fnum::ad_hogremac_painB13, 106, fnum::ad_hogremac_run1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_forward (self, 2.0f); }}, // $painB13

	// ad/ad_mon_hogremac.qc:277
	{fnum::ad_hogremac_painC1, 107, fnum::ad_hogremac_painC2, [] (Ent self) { qc::ad_ai_pain (self, 5.0f); }}, // $painC1
	{fnum::ad_hogremac_painC2, 108, fnum::ad_hogremac_painC3, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painC2
	{fnum::ad_hogremac_painC3, 109, fnum::ad_hogremac_painC4}, // $painC3
	{fnum::ad_hogremac_painC4, 110, fnum::ad_hogremac_painC5}, // $painC4
	{fnum::ad_hogremac_painC5, 111, fnum::ad_hogremac_painC6, [] (Ent self) { qc::ad_hogremac_sound (self, 3.0f); }}, // $painC5; Ogre hits floor
	{fnum::ad_hogremac_painC6, 112, fnum::ad_hogremac_painC7}, // $painC6
	{fnum::ad_hogremac_painC7, 113, fnum::ad_hogremac_painC8}, // $painC7
	{fnum::ad_hogremac_painC8, 114, fnum::ad_hogremac_painC9}, // $painC8
	{fnum::ad_hogremac_painC9, 115, fnum::ad_hogremac_painC10}, // $painC9
	{fnum::ad_hogremac_painC10, 116, fnum::ad_hogremac_painC11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painC10
	{fnum::ad_hogremac_painC11, 117, fnum::ad_hogremac_painC12}, // $painC11
	{fnum::ad_hogremac_painC12, 118, fnum::ad_hogremac_painC13}, // $painC12
	{fnum::ad_hogremac_painC13, 119, fnum::ad_hogremac_painC14, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_forward (self, 3.0f); }}, // $painC13
	{fnum::ad_hogremac_painC14, 120, fnum::ad_hogremac_painC15, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC14
	{fnum::ad_hogremac_painC15, 121, fnum::ad_hogremac_painC16, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC15
	{fnum::ad_hogremac_painC16, 122, fnum::ad_hogremac_painC17, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $painC16
	{fnum::ad_hogremac_painC17, 123, fnum::ad_hogremac_run1, [] (Ent self) { qc::ad_ai_forward (self, 4.0f); }}, // $painC17

	// ad/ad_mon_hogremac.qc:338
	{fnum::ad_hogremac_dieA1, 132, fnum::ad_hogremac_dieA2, [] (Ent self) { qc::ad_ai_forward (self, 14.0f); }}, // $deathA1
	{fnum::ad_hogremac_dieA2, 133, fnum::ad_hogremac_dieA3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 14.0f); }}, // $deathA2
	{fnum::ad_hogremac_dieA3, 134, fnum::ad_hogremac_dieA4, ad_hogremac_dieA3_act}, // $deathA3
	{fnum::ad_hogremac_dieA4, 135, fnum::ad_hogremac_dieA5, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA4
	{fnum::ad_hogremac_dieA5, 136, fnum::ad_hogremac_dieA6, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA5
	{fnum::ad_hogremac_dieA6, 137, fnum::ad_hogremac_dieA7, [] (Ent self) { qc::ad_ai_forward (self, 1.0f); }}, // $deathA6
	{fnum::ad_hogremac_dieA7, 138, fnum::ad_hogremac_dieA8}, // $deathA7
	{fnum::ad_hogremac_dieA8, 139, fnum::ad_hogremac_dieA9, [] (Ent self) { qc::ad_hogremac_sound (self, 3.0f); }}, // $deathA8; Chainsaw hits floor
	{fnum::ad_hogremac_dieA9, 140, fnum::ad_hogremac_dieA10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathA9
	{fnum::ad_hogremac_dieA10, 141, fnum::ad_hogremac_dieA10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathA10

	// ad/ad_mon_hogremac.qc:353
	{fnum::ad_hogremac_dieB1, 142, fnum::ad_hogremac_dieB2, [] (Ent self) { qc::ad_ai_back (self, 4.0f); }}, // $deathB1
	{fnum::ad_hogremac_dieB2, 143, fnum::ad_hogremac_dieB3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_back (game::self (), 10.0f); }}, // $deathB2
	{fnum::ad_hogremac_dieB3, 144, fnum::ad_hogremac_dieB4, ad_hogremac_dieB3_act}, // $deathB3
	{fnum::ad_hogremac_dieB4, 145, fnum::ad_hogremac_dieB5, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB4
	{fnum::ad_hogremac_dieB5, 146, fnum::ad_hogremac_dieB6}, // $deathB5
	{fnum::ad_hogremac_dieB6, 147, fnum::ad_hogremac_dieB7}, // $deathB6
	{fnum::ad_hogremac_dieB7, 148, fnum::ad_hogremac_dieB8, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB7
	{fnum::ad_hogremac_dieB8, 149, fnum::ad_hogremac_dieB9, [] (Ent self) { qc::ad_ai_back (self, 1.0f); }}, // $deathB8
	{fnum::ad_hogremac_dieB9, 150, fnum::ad_hogremac_dieB10, [] (Ent self) { qc::ad_hogremac_sound (self, 3.0f); }}, // $deathB9; Chainsaw hits floor
	{fnum::ad_hogremac_dieB10, 151, fnum::ad_hogremac_dieB11}, // $deathB10
	{fnum::ad_hogremac_dieB11, 152, fnum::ad_hogremac_dieB12}, // $deathB11
	{fnum::ad_hogremac_dieB12, 153, fnum::ad_hogremac_dieB13}, // $deathB12
	{fnum::ad_hogremac_dieB13, 154, fnum::ad_hogremac_dieB14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB13
	{fnum::ad_hogremac_dieB14, 155, fnum::ad_hogremac_dieB14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB14

	// ad/ad_mon_hogremac.qc:396
	{fnum::ad_hogremac_wakeup1a, 60, fnum::ad_hogremac_wakeup2a, [] (Ent self) { qc::ad_monster_sightsound (self); }}, // $smash7

	// ad/ad_mon_hogremac.qc:397
	{fnum::ad_hogremac_wakeup2a, 59, fnum::ad_hogremac_wakeup3a}, // $smash6

	// ad/ad_mon_hogremac.qc:398
	{fnum::ad_hogremac_wakeup3a, 61, fnum::ad_hogremac_wakeup4a}, // $smash8

	// ad/ad_mon_hogremac.qc:399
	{fnum::ad_hogremac_wakeup4a, 62, fnum::ad_hogremac_wakeup5a}, // $smash9

	// ad/ad_mon_hogremac.qc:400
	{fnum::ad_hogremac_wakeup5a, 63, fnum::ad_hogremac_wakeup6a}, // $smash10

	// ad/ad_mon_hogremac.qc:401
	{fnum::ad_hogremac_wakeup6a, 64, fnum::ad_hogremac_wakeup7a}, // $smash11

	// ad/ad_mon_hogremac.qc:402
	{fnum::ad_hogremac_wakeup7a, 65, fnum::ad_hogremac_wakeup8a}, // $smash12

	// ad/ad_mon_hogremac.qc:403
	{fnum::ad_hogremac_wakeup8a, 66, fnum::ad_hogremac_wakeup9a}, // $smash13

	// ad/ad_mon_hogremac.qc:404
	{fnum::ad_hogremac_wakeup9a, 67, fnum::ad_hogremac_run1}, // $smash14
};
// clang-format on
extern const game::FrameTable ad_mon_hogremac_frames {frames_ad_mon_hogremac, (int)Q_COUNTOF (frames_ad_mon_hogremac)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogremac_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_melee (game::self ());
	QCPP_DONEG ();
}
void ad_hogremac_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_hogremac_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_die ();
	QCPP_DONEG ();
}
void ad_hogremac_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_hogremac_sound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_monster_hogremac ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_hogremac ();
	QCPP_DONEG ();
}
} // namespace qct
