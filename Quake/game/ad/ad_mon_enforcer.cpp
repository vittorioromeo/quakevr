// ad_mon_enforcer.cpp -- the game code of QuakeC's ad/ad_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_enforcer.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_enforcer.h"
#include "game_fields.h"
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
constexpr int ad_enf_stand1 = 12233;
constexpr int ad_enf_stand2 = 12234;
constexpr int ad_enf_stand3 = 12235;
constexpr int ad_enf_stand4 = 12236;
constexpr int ad_enf_stand5 = 12237;
constexpr int ad_enf_stand6 = 12238;
constexpr int ad_enf_stand7 = 12239;
constexpr int ad_enf_walk1 = 12240;
constexpr int ad_enf_walk2 = 12241;
constexpr int ad_enf_walk3 = 12242;
constexpr int ad_enf_walk4 = 12243;
constexpr int ad_enf_walk5 = 12244;
constexpr int ad_enf_walk6 = 12245;
constexpr int ad_enf_walk7 = 12246;
constexpr int ad_enf_walk8 = 12247;
constexpr int ad_enf_walk9 = 12248;
constexpr int ad_enf_walk10 = 12249;
constexpr int ad_enf_walk11 = 12250;
constexpr int ad_enf_walk12 = 12251;
constexpr int ad_enf_walk13 = 12252;
constexpr int ad_enf_walk14 = 12253;
constexpr int ad_enf_walk15 = 12254;
constexpr int ad_enf_walk16 = 12255;
constexpr int ad_enf_run1 = 12256;
constexpr int ad_enf_run2 = 12257;
constexpr int ad_enf_run3 = 12258;
constexpr int ad_enf_run4 = 12259;
constexpr int ad_enf_run5 = 12260;
constexpr int ad_enf_run6 = 12261;
constexpr int ad_enf_run7 = 12262;
constexpr int ad_enf_run8 = 12263;
constexpr int ad_enforcer_fire = 12264;
constexpr int ad_enf_atk1 = 12265;
constexpr int ad_enf_atk2 = 12266;
constexpr int ad_enf_atk3 = 12267;
constexpr int ad_enf_atk4 = 12268;
constexpr int ad_enf_atk5 = 12269;
constexpr int ad_enf_atk6 = 12270;
constexpr int ad_enf_atk7 = 12271;
constexpr int ad_enf_atk8 = 12272;
constexpr int ad_enf_atk9 = 12273;
constexpr int ad_enf_atk10 = 12274;
constexpr int ad_enf_atk11 = 12275;
constexpr int ad_enf_atk12 = 12276;
constexpr int ad_enf_atk13 = 12277;
constexpr int ad_enf_atk14 = 12278;
constexpr int ad_defender_ssg = 12279;
constexpr int ad_def_atkssg1 = 12280;
constexpr int ad_def_atkssg2 = 12281;
constexpr int ad_def_atkssg3 = 12282;
constexpr int ad_def_atkssg4 = 12283;
constexpr int ad_def_atkssg5 = 12284;
constexpr int ad_def_atkssg6 = 12285;
constexpr int ad_def_atkssg7 = 12286;
constexpr int ad_def_atkssg8 = 12287;
constexpr int ad_def_atkssg9 = 12288;
constexpr int ad_def_atkssg10 = 12289;
constexpr int ad_def_atkgl1 = 12290;
constexpr int ad_def_atkgl2 = 12291;
constexpr int ad_def_atkgl3 = 12292;
constexpr int ad_def_atkgl4 = 12293;
constexpr int ad_def_atkgl5 = 12294;
constexpr int ad_def_atkgl6 = 12295;
constexpr int ad_def_atkgl7 = 12296;
constexpr int ad_def_atkgl8 = 12297;
constexpr int ad_def_atkgl9 = 12298;
constexpr int ad_def_atkgl10 = 12299;
constexpr int ad_eliminator_fire = 12300;
constexpr int ad_elim_atk1 = 12301;
constexpr int ad_elim_atk2 = 12302;
constexpr int ad_elim_atk3 = 12303;
constexpr int ad_elim_atk4 = 12304;
constexpr int ad_elim_atk5 = 12305;
constexpr int ad_elim_atk6 = 12306;
constexpr int ad_elim_atk7 = 12307;
constexpr int ad_elim_atk8 = 12308;
constexpr int ad_elim_atk9 = 12309;
constexpr int ad_elim_atk10 = 12310;
constexpr int ad_elim_atk11 = 12311;
constexpr int ad_elim_atk12 = 12312;
constexpr int ad_elim_atk13 = 12313;
constexpr int ad_elim_atk14 = 12314;
constexpr int ad_enf_paina1 = 12315;
constexpr int ad_enf_paina2 = 12316;
constexpr int ad_enf_paina3 = 12317;
constexpr int ad_enf_paina4 = 12318;
constexpr int ad_enf_painb1 = 12319;
constexpr int ad_enf_painb2 = 12320;
constexpr int ad_enf_painb3 = 12321;
constexpr int ad_enf_painb4 = 12322;
constexpr int ad_enf_painb5 = 12323;
constexpr int ad_enf_painc1 = 12324;
constexpr int ad_enf_painc2 = 12325;
constexpr int ad_enf_painc3 = 12326;
constexpr int ad_enf_painc4 = 12327;
constexpr int ad_enf_painc5 = 12328;
constexpr int ad_enf_painc6 = 12329;
constexpr int ad_enf_painc7 = 12330;
constexpr int ad_enf_painc8 = 12331;
constexpr int ad_enf_paind1 = 12332;
constexpr int ad_enf_paind2 = 12333;
constexpr int ad_enf_paind3 = 12334;
constexpr int ad_enf_paind4 = 12335;
constexpr int ad_enf_paind5 = 12336;
constexpr int ad_enf_paind6 = 12337;
constexpr int ad_enf_paind7 = 12338;
constexpr int ad_enf_paind8 = 12339;
constexpr int ad_enf_paind9 = 12340;
constexpr int ad_enf_paind10 = 12341;
constexpr int ad_enf_paind11 = 12342;
constexpr int ad_enf_paind12 = 12343;
constexpr int ad_enf_paind13 = 12344;
constexpr int ad_enf_paind14 = 12345;
constexpr int ad_enf_paind15 = 12346;
constexpr int ad_enf_paind16 = 12347;
constexpr int ad_enf_paind17 = 12348;
constexpr int ad_enf_paind18 = 12349;
constexpr int ad_enf_paind19 = 12350;
constexpr int ad_enf_pain = 12351;
constexpr int ad_enf_die1 = 12352;
constexpr int ad_enf_die2 = 12353;
constexpr int ad_enf_die3 = 12354;
constexpr int ad_enf_die4 = 12355;
constexpr int ad_enf_die5 = 12356;
constexpr int ad_enf_die6 = 12357;
constexpr int ad_enf_die7 = 12358;
constexpr int ad_enf_die8 = 12359;
constexpr int ad_enf_die9 = 12360;
constexpr int ad_enf_die10 = 12361;
constexpr int ad_enf_die11 = 12362;
constexpr int ad_enf_die12 = 12363;
constexpr int ad_enf_die13 = 12364;
constexpr int ad_enf_die14 = 12365;
constexpr int ad_enf_fdie1 = 12366;
constexpr int ad_enf_fdie2 = 12367;
constexpr int ad_enf_fdie3 = 12368;
constexpr int ad_enf_fdie4 = 12369;
constexpr int ad_enf_fdie5 = 12370;
constexpr int ad_enf_fdie6 = 12371;
constexpr int ad_enf_fdie7 = 12372;
constexpr int ad_enf_fdie8 = 12373;
constexpr int ad_enf_fdie9 = 12374;
constexpr int ad_enf_fdie10 = 12375;
constexpr int ad_enf_fdie11 = 12376;
constexpr int ad_enf_die = 12377;
constexpr int ad_monster_base_enforcer = 12378;
constexpr int ad_monster_enforcer = 12379;
constexpr int ad_monster_defender = 12380;
constexpr int ad_monster_eliminator = 12381;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_def_idle1_wav {68767}; // "enforcer/def_idle1.wav"
constexpr game::StrImm enforcer_def_idle2_wav {68768}; // "enforcer/def_idle2.wav"
constexpr game::StrImm enforcer_def_sight1_wav {68769}; // "enforcer/def_sight1.wav"
constexpr game::StrImm enforcer_def_ssg_fire_wav {68757}; // "enforcer/def_ssg_fire.wav"
constexpr game::StrImm enforcer_def_ssg_load_wav {68758}; // "enforcer/def_ssg_load.wav"
constexpr game::StrImm enforcer_elim_idle1_wav {68771}; // "enforcer/elim_idle1.wav"
constexpr game::StrImm enforcer_elim_idle2_wav {68772}; // "enforcer/elim_idle2.wav"
constexpr game::StrImm enforcer_elim_pg_load_wav {68759}; // "enforcer/elim_pg_load.wav"
constexpr game::StrImm enforcer_elim_sight1_wav {68773}; // "enforcer/elim_sight1.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm progs_h_enforcer_mdl {68762}; // "progs/h_enforcer.mdl"
constexpr game::StrImm progs_mon_enforcer_mdl {68761}; // "progs/mon_enforcer.mdl"
constexpr game::StrImm progs_w_enforcergun_mdl {68763}; // "progs/w_enforcergun.mdl"
constexpr game::StrImm was_assasinated_by_a_eliminator_nl {68774}; // " was assasinated by a Eliminator\n"
constexpr game::StrImm was_blasted_by_an_enforcer_nl {56598}; // " was blasted by an Enforcer\n"
constexpr game::StrImm was_destroyed_by_a_defender_nl {68770}; // " was destroyed by a Defender\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_enforcer.qc:80
void ad_enforcer_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enforcer_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_enforcer_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_enforcer_fire, G->TRUE_) != 0.0f;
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
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize (E (self->enemy)->origin - self->origin);
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, ad_SPEED_LASER);
	qc::ad_launch_projectile (self, ad_org, ad_vec, G->ad_CT_PROJ_LASER, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_enforcer.qc:118
void ad_defender_ssg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_defender_ssg);
	float t0;
	// if (VR_AimCone_Wait(ad_defender_ssg, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_defender_ssg, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::enforcer_def_ssg_fire_wav, 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		// ad_FireBullets (ad_QUANTITY_DEFENDER, ad_SPREAD_DEF);
		qc::ad_FireBullets (G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_DEFENDER, ad_SPREAD_DEF, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells (game::self (), G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(2);
	qc::ad_Launch_ShellCasing (game::self (), 2.0f);
	// };
}

// ad/ad_mon_enforcer.qc:152
static void ad_def_atkgl3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_def_atkgl3 =[ $attack3, ad_def_atkgl4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_enforcer.qc:155
static void ad_def_atkgl4_act (Ent self)
{
	// void() ad_def_atkgl4 =[ $attack4, ad_def_atkgl5 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_enforcer.qc:157
static void ad_def_atkgl5_act (Ent self)
{
	// void() ad_def_atkgl5 =[ $attack5, ad_def_atkgl6 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_enforcer.qc:159
static void ad_def_atkgl6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_def_atkgl6 =[ $attack6, ad_def_atkgl7 ] {
	float t0;
	glm::vec3 v0;
	// if (VR_AimCone_Wait(ad_def_atkgl6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_def_atkgl6, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	self.set (&qfields::pos1, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade (self, self->pos1, E (self->enemy)->origin);
	// };
}

// ad/ad_mon_enforcer.qc:176
void ad_eliminator_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eliminator_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_eliminator_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_eliminator_fire, G->TRUE_) != 0.0f;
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
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize (E (self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONELIMATOR, ad_SPEED_PLASMA);
	qc::ad_launch_plasma (self, ad_org, ad_vec, G->ad_CT_MONELIMATOR, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_enforcer.qc:257
void ad_enf_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.2) ad_enf_paina1 ();
			if (self->lip < 0.200000003f)
			{
				game::playFrame (G->ad_enf_paina1);
				// else if (self.lip < 0.4) ad_enf_painb1 ();
				return;
			}
			if (self->lip < 0.400000006f)
			{
				game::playFrame (G->ad_enf_painb1);
				// else if (self.lip < 0.7) ad_enf_painc1 ();
				return;
			}
			if (self->lip < 0.699999988f)
			{
				game::playFrame (G->ad_enf_painc1);
				// else {
				return;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_enf_paind1 ();
			game::playFrame (G->ad_enf_paind1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.9;
			self.set (&qfields::ad_pain_finished, G->time + 1.89999998f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_enf_paind1 ();
			game::playFrame (G->ad_enf_paind1);
		}
		// };
	}
}

// ad/ad_mon_enforcer.qc:290
static void ad_enf_die3_act (Ent)
{
	QCPP_VM ();
	// void() ad_enf_die3 =[ $death3, ad_enf_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_enforcer.qc:307
static void ad_enf_fdie3_act (Ent)
{
	QCPP_VM ();
	// void() ad_enf_fdie3 =[ $fdeath3, ad_enf_fdie4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_enforcer.qc:320
void ad_enf_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::enforcer_death1_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_enf_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_enf_die1);
			// };
			return;
		}
		// else ad_enf_fdie1 ();
		game::playFrame (G->ad_enf_fdie1);
	}
	// };
}

// ad/ad_mon_enforcer.qc:336
void ad_monster_base_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_base_enforcer);
	const Ent self = game::self ();
	// self.mdl = "progs/mon_enforcer.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_enforcer_mdl);
	// self.ad_headmdl = "progs/h_enforcer.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_enforcer_mdl);
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_enforcergun_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// self.ad_pain_sound = "enforcer/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::enforcer_pain1_wav);
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::enforcer_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// self.ad_gibhealth = -35;
	self.set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // low pain threshold
	self.set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Long pain animation for axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy player
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '28 8.5 16'; // End of Gun
	self.set (&qfields::ad_attack_offset, glm::vec3 (28.0f, 8.5f, 16.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ (self->ad_deathstring, qstr::empty))
	{
		// self.ad_deathstring = " was blasted by an Enforcer\n";
		self.set (&qfields::ad_deathstring, qstr::was_blasted_by_an_enforcer_nl);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.ad_classtype == ad_CT_MONELIMATOR) self.ad_resist_cells = 0.5;
	if (self->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		self.set (&qfields::ad_resist_cells, 0.5f);
		// else if (self.ad_classtype == ad_CT_MONDEFENDER) self.ad_resist_rockets = 0.5;
	}
	else if (self->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		self.set (&qfields::ad_resist_rockets, 0.5f);
	}
	// self.ad_th_stand = ad_enf_stand1;
	self.set (&qfields::ad_th_stand, G->ad_enf_stand1);
	// self.ad_th_walk = ad_enf_walk1;
	self.set (&qfields::ad_th_walk, G->ad_enf_walk1);
	// self.ad_th_run = ad_enf_run1;
	self.set (&qfields::ad_th_run, G->ad_enf_run1);
	// self.ad_th_pain = ad_enf_pain;
	self.set (&qfields::ad_th_pain, G->ad_enf_pain);
	// self.ad_th_die = ad_enf_die;
	self.set (&qfields::ad_th_die, G->ad_enf_die);
	// self.ad_classgroup = ad_CG_ENFORCER;
	self.set (&qfields::ad_classgroup, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_enforcer.qc:382
void ad_monster_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_enforcer);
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
	// self.ad_classtype = ad_CT_MONENFORCER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONENFORCER);
	// precache_model (ad_MODEL_PROJ_LASER); // Originally - progs/laser.mdl
	bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_LASERGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASERGRN));
	}
	// if (self.health < 1) self.health = ad_HP_MONENFORCER;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_TD_FROM_);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E (G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (E (G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 3.0f);
	}
	// self.ad_exactskin = rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	game::self ().set (&qfields::ad_exactskin, qbi::rint (t0 + -0.5f));
	// self.ad_gib1skin = 0;
	game::self ().set (&qfields::ad_gib1skin, 0.0f);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// self.ad_sight_count = 4;
	game::self ().set (&qfields::ad_sight_count, 4.0f);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_sight1_wav);
	// self.ad_sight_sound2 = "enforcer/sight2.wav";
	game::self ().set (&qfields::ad_sight_sound2, qstr::enforcer_sight2_wav);
	// self.ad_sight_sound3 = "enforcer/sight3.wav";
	game::self ().set (&qfields::ad_sight_sound3, qstr::enforcer_sight3_wav);
	// self.ad_sight_sound4 = "enforcer/sight4.wav";
	game::self ().set (&qfields::ad_sight_sound4, qstr::enforcer_sight4_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound (self.ad_sight_sound2);
	bi::precache_sound (E (G->self)->ad_sight_sound2);
	// precache_sound (self.ad_sight_sound3);
	bi::precache_sound (E (G->self)->ad_sight_sound3);
	// precache_sound (self.ad_sight_sound4);
	bi::precache_sound (E (G->self)->ad_sight_sound4);
	// precache_sound (ad_SOUND_LASER_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
	// precache_sound (ad_SOUND_LASER_HIT);
	bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	// self.ad_th_missile = ad_enf_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_enf_atk1);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer ();
	// }
}

// ad/ad_mon_enforcer.qc:427
void ad_monster_defender ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_defender);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DEFENDER)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONDEFENDER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDEFENDER);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// if (self.health < 1) self.health = 100;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 100.0f);
	}
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (E (G->self)->ammo_shells < 0.0f)
	{
		game::self ().set (&qfields::ammo_shells, 0.0f);
		// else if (self.ammo_shells == 0) self.ammo_shells = 5;
	}
	else if (E (G->self)->ammo_shells == 0.0f)
	{
		game::self ().set (&qfields::ammo_shells, 5.0f);
	}
	// self.ad_exactskin = 3 + rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	t0 = 3.0f + qbi::rint (t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, t0);
	// self.ad_gib1skin = 1;
	game::self ().set (&qfields::ad_gib1skin, 1.0f);
	// self.ad_idle_sound = "enforcer/def_idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_def_idle1_wav);
	// self.ad_idle_sound2 = "enforcer/def_idle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, qstr::enforcer_def_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (E (G->self)->ad_idle_sound2);
	// self.ad_sight_sound = "enforcer/def_sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_def_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("enforcer/def_ssg_load.wav");
	bi::precache_sound (qstr::enforcer_def_ssg_load_wav);
	// precache_sound ("enforcer/def_ssg_fire.wav");
	bi::precache_sound (qstr::enforcer_def_ssg_fire_wav);
	// self.ad_th_missile = ad_def_atkgl1;
	game::self ().set (&qfields::ad_th_missile, G->ad_def_atkgl1);
	// self.ad_th_melee = ad_def_atkssg1;
	game::self ().set (&qfields::ad_th_melee, G->ad_def_atkssg1);
	// self.ad_th_checkattack = ad_DefenderCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DefenderCheckAttack);
	// self.ad_bouncegrenade = ad_TRUE;
	game::self ().set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_deathstring = " was destroyed by a Defender\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_destroyed_by_a_defender_nl);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer ();
	// };
}

// ad/ad_mon_enforcer.qc:471
void ad_monster_eliminator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eliminator);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ELIMINATOR)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->AID_LAVA_NAILS_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONELIMATOR;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONELIMATOR);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	}
	// if (self.health < 1) self.health = 120;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 120.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E (G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 5;
	}
	else if (E (G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 5.0f);
	}
	// self.ad_exactskin = 6 + rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	t0 = 6.0f + qbi::rint (t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, t0);
	// self.ad_gib1skin = 2;
	game::self ().set (&qfields::ad_gib1skin, 2.0f);
	// self.ad_idle_sound = "enforcer/elim_idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::enforcer_elim_idle1_wav);
	// self.ad_idle_sound2 = "enforcer/elim_idle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, qstr::enforcer_elim_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (E (G->self)->ad_idle_sound2);
	// self.ad_sight_sound = "enforcer/elim_sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::enforcer_elim_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// precache_sound ("enforcer/elim_pg_load.wav");
	bi::precache_sound (qstr::enforcer_elim_pg_load_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// self.ad_th_missile = ad_elim_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_elim_atk1);
	// self.ad_th_checkattack = ad_EliminatorCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_EliminatorCheckAttack);
	// self.ad_deathstring = " was assasinated by a Eliminator\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_assasinated_by_a_eliminator_nl);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_enforcer[] = {
	// ad/ad_mon_enforcer.qc:40
	{fnum::ad_enf_stand1, 0, fnum::ad_enf_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_enf_stand2, 1, fnum::ad_enf_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_enf_stand3, 2, fnum::ad_enf_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_enf_stand4, 3, fnum::ad_enf_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_enf_stand5, 4, fnum::ad_enf_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_enf_stand6, 5, fnum::ad_enf_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_enf_stand7, 6, fnum::ad_enf_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7

	// ad/ad_mon_enforcer.qc:49
	{fnum::ad_enf_walk1, 7, fnum::ad_enf_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (2.0f); }}, // $walk1
	{fnum::ad_enf_walk2, 8, fnum::ad_enf_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk2
	{fnum::ad_enf_walk3, 9, fnum::ad_enf_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk3
	{fnum::ad_enf_walk4, 10, fnum::ad_enf_walk5, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk4
	{fnum::ad_enf_walk5, 11, fnum::ad_enf_walk6, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk5
	{fnum::ad_enf_walk6, 12, fnum::ad_enf_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_enf_walk7, 13, fnum::ad_enf_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_enf_walk8, 14, fnum::ad_enf_walk9, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk8
	{fnum::ad_enf_walk9, 15, fnum::ad_enf_walk10, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk9
	{fnum::ad_enf_walk10, 16, fnum::ad_enf_walk11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_enf_walk11, 17, fnum::ad_enf_walk12, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk11
	{fnum::ad_enf_walk12, 18, fnum::ad_enf_walk13, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk12
	{fnum::ad_enf_walk13, 19, fnum::ad_enf_walk14, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk13
	{fnum::ad_enf_walk14, 20, fnum::ad_enf_walk15, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk14
	{fnum::ad_enf_walk15, 21, fnum::ad_enf_walk16, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk15
	{fnum::ad_enf_walk16, 22, fnum::ad_enf_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk16

	// ad/ad_mon_enforcer.qc:67
	{fnum::ad_enf_run1, 23, fnum::ad_enf_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (18.0f); }}, // $run1
	{fnum::ad_enf_run2, 24, fnum::ad_enf_run3, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run2
	{fnum::ad_enf_run3, 25, fnum::ad_enf_run4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (7.0f); }}, // $run3
	{fnum::ad_enf_run4, 26, fnum::ad_enf_run5, [] (Ent) { qc::ad_ai_run (12.0f); }}, // $run4
	{fnum::ad_enf_run5, 27, fnum::ad_enf_run6, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run5
	{fnum::ad_enf_run6, 28, fnum::ad_enf_run7, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run6
	{fnum::ad_enf_run7, 29, fnum::ad_enf_run8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (7.0f); }}, // $run7
	{fnum::ad_enf_run8, 30, fnum::ad_enf_run1, [] (Ent) { qc::ad_ai_run (11.0f); }}, // $run8

	// ad/ad_mon_enforcer.qc:99
	{fnum::ad_enf_atk1, 31, fnum::ad_enf_atk2}, // $attack1
	{fnum::ad_enf_atk2, 32, fnum::ad_enf_atk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_enf_atk3, 33, fnum::ad_enf_atk4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_enf_atk4, 34, fnum::ad_enf_atk5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack4
	{fnum::ad_enf_atk5, 35, fnum::ad_enf_atk6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_enf_atk6, 36, fnum::ad_enf_atk7, [] (Ent self) { qc::ad_enforcer_fire (self); }}, // $attack6
	{fnum::ad_enf_atk7, 37, fnum::ad_enf_atk8}, // $attack7
	{fnum::ad_enf_atk8, 38, fnum::ad_enf_atk9}, // $attack8
	{fnum::ad_enf_atk9, 35, fnum::ad_enf_atk10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_enf_atk10, 36, fnum::ad_enf_atk11, [] (Ent self) { qc::ad_ai_face (self); qc::ad_enforcer_fire (self); }}, // $attack6
	{fnum::ad_enf_atk11, 37, fnum::ad_enf_atk12}, // $attack7
	{fnum::ad_enf_atk12, 38, fnum::ad_enf_atk13}, // $attack8
	{fnum::ad_enf_atk13, 39, fnum::ad_enf_atk14, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack9
	{fnum::ad_enf_atk14, 40, fnum::ad_enf_run1, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_SUB_CheckRefire (self, G->ad_enf_atk1); }}, // $attack10

	// ad/ad_mon_enforcer.qc:137
	{fnum::ad_def_atkssg1, 31, fnum::ad_def_atkssg2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, qstr::enforcer_def_ssg_load_wav, 1.0f, G->TRUE_); }}, // $attack1
	{fnum::ad_def_atkssg2, 32, fnum::ad_def_atkssg3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_def_atkssg3, 33, fnum::ad_def_atkssg4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_def_atkssg4, 34, fnum::ad_def_atkssg5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack4
	{fnum::ad_def_atkssg5, 35, fnum::ad_def_atkssg6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_def_atkssg6, 36, fnum::ad_def_atkssg7, [] (Ent self) { qc::ad_ai_face (self); qc::ad_defender_ssg (); }}, // $attack6
	{fnum::ad_def_atkssg7, 37, fnum::ad_def_atkssg8}, // $attack7
	{fnum::ad_def_atkssg8, 38, fnum::ad_def_atkssg9}, // $attack8
	{fnum::ad_def_atkssg9, 39, fnum::ad_def_atkssg10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack9
	{fnum::ad_def_atkssg10, 40, fnum::ad_enf_run1, [] (Ent self) { QCPP_VM (); qc::ad_SUB_CheckRefire (self, G->ad_def_atkssg1); }}, // $attack10

	// ad/ad_mon_enforcer.qc:150
	{fnum::ad_def_atkgl1, 31, fnum::ad_def_atkgl2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack1
	{fnum::ad_def_atkgl2, 32, fnum::ad_def_atkgl3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_def_atkgl3, 33, fnum::ad_def_atkgl4, ad_def_atkgl3_act}, // $attack3
	{fnum::ad_def_atkgl4, 34, fnum::ad_def_atkgl5, ad_def_atkgl4_act}, // $attack4
	{fnum::ad_def_atkgl5, 35, fnum::ad_def_atkgl6, ad_def_atkgl5_act}, // $attack5
	{fnum::ad_def_atkgl6, 36, fnum::ad_def_atkgl7, ad_def_atkgl6_act}, // $attack6
	{fnum::ad_def_atkgl7, 37, fnum::ad_def_atkgl8}, // $attack7
	{fnum::ad_def_atkgl8, 38, fnum::ad_def_atkgl9}, // $attack8
	{fnum::ad_def_atkgl9, 39, fnum::ad_def_atkgl10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack9
	{fnum::ad_def_atkgl10, 40, fnum::ad_enf_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack10

	// ad/ad_mon_enforcer.qc:195
	{fnum::ad_elim_atk1, 31, fnum::ad_elim_atk2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->TRUE_, qstr::enforcer_elim_pg_load_wav, 1.0f, G->TRUE_); }}, // $attack1
	{fnum::ad_elim_atk2, 32, fnum::ad_elim_atk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_elim_atk3, 33, fnum::ad_elim_atk4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_elim_atk4, 34, fnum::ad_elim_atk5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack4
	{fnum::ad_elim_atk5, 35, fnum::ad_elim_atk6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_elim_atk6, 36, fnum::ad_elim_atk7, [] (Ent self) { qc::ad_ai_face (self); qc::ad_eliminator_fire (self); }}, // $attack6
	{fnum::ad_elim_atk7, 37, fnum::ad_elim_atk8}, // $attack7
	{fnum::ad_elim_atk8, 38, fnum::ad_elim_atk9}, // $attack8
	{fnum::ad_elim_atk9, 35, fnum::ad_elim_atk10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_elim_atk10, 36, fnum::ad_elim_atk11, [] (Ent self) { qc::ad_ai_face (self); qc::ad_eliminator_fire (self); }}, // $attack6
	{fnum::ad_elim_atk11, 37, fnum::ad_elim_atk12}, // $attack7
	{fnum::ad_elim_atk12, 38, fnum::ad_elim_atk13}, // $attack8
	{fnum::ad_elim_atk13, 39, fnum::ad_elim_atk14, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack9
	{fnum::ad_elim_atk14, 40, fnum::ad_enf_run1, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_SUB_CheckRefire (self, G->ad_elim_atk1); }}, // $attack10

	// ad/ad_mon_enforcer.qc:212
	{fnum::ad_enf_paina1, 66, fnum::ad_enf_paina2}, // $paina1
	{fnum::ad_enf_paina2, 67, fnum::ad_enf_paina3}, // $paina2
	{fnum::ad_enf_paina3, 68, fnum::ad_enf_paina4}, // $paina3
	{fnum::ad_enf_paina4, 69, fnum::ad_enf_run1}, // $paina4

	// ad/ad_mon_enforcer.qc:218
	{fnum::ad_enf_painb1, 70, fnum::ad_enf_painb2}, // $painb1
	{fnum::ad_enf_painb2, 71, fnum::ad_enf_painb3}, // $painb2
	{fnum::ad_enf_painb3, 72, fnum::ad_enf_painb4}, // $painb3
	{fnum::ad_enf_painb4, 73, fnum::ad_enf_painb5}, // $painb4
	{fnum::ad_enf_painb5, 74, fnum::ad_enf_run1}, // $painb5

	// ad/ad_mon_enforcer.qc:225
	{fnum::ad_enf_painc1, 75, fnum::ad_enf_painc2}, // $painc1
	{fnum::ad_enf_painc2, 76, fnum::ad_enf_painc3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painc2
	{fnum::ad_enf_painc3, 77, fnum::ad_enf_painc4}, // $painc3
	{fnum::ad_enf_painc4, 78, fnum::ad_enf_painc5}, // $painc4
	{fnum::ad_enf_painc5, 79, fnum::ad_enf_painc6}, // $painc5
	{fnum::ad_enf_painc6, 80, fnum::ad_enf_painc7}, // $painc6
	{fnum::ad_enf_painc7, 81, fnum::ad_enf_painc8}, // $painc7
	{fnum::ad_enf_painc8, 82, fnum::ad_enf_run1}, // $painc8

	// ad/ad_mon_enforcer.qc:235
	{fnum::ad_enf_paind1, 83, fnum::ad_enf_paind2}, // $paind1
	{fnum::ad_enf_paind2, 84, fnum::ad_enf_paind3}, // $paind2
	{fnum::ad_enf_paind3, 85, fnum::ad_enf_paind4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $paind3
	{fnum::ad_enf_paind4, 86, fnum::ad_enf_paind5, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $paind4
	{fnum::ad_enf_paind5, 87, fnum::ad_enf_paind6, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind5
	{fnum::ad_enf_paind6, 88, fnum::ad_enf_paind7}, // $paind6
	{fnum::ad_enf_paind7, 89, fnum::ad_enf_paind8}, // $paind7
	{fnum::ad_enf_paind8, 90, fnum::ad_enf_paind9}, // $paind8
	{fnum::ad_enf_paind9, 91, fnum::ad_enf_paind10}, // $paind9
	{fnum::ad_enf_paind10, 92, fnum::ad_enf_paind11}, // $paind10
	{fnum::ad_enf_paind11, 93, fnum::ad_enf_paind12, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind11
	{fnum::ad_enf_paind12, 94, fnum::ad_enf_paind13, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind12
	{fnum::ad_enf_paind13, 95, fnum::ad_enf_paind14, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind13
	{fnum::ad_enf_paind14, 96, fnum::ad_enf_paind15}, // $paind14
	{fnum::ad_enf_paind15, 97, fnum::ad_enf_paind16}, // $paind15
	{fnum::ad_enf_paind16, 98, fnum::ad_enf_paind17, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind16
	{fnum::ad_enf_paind17, 99, fnum::ad_enf_paind18, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind17
	{fnum::ad_enf_paind18, 100, fnum::ad_enf_paind19}, // $paind18
	{fnum::ad_enf_paind19, 101, fnum::ad_enf_run1}, // $paind19

	// ad/ad_mon_enforcer.qc:288
	{fnum::ad_enf_die1, 41, fnum::ad_enf_die2}, // $death1
	{fnum::ad_enf_die2, 42, fnum::ad_enf_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_enf_die3, 43, fnum::ad_enf_die4, ad_enf_die3_act}, // $death3
	{fnum::ad_enf_die4, 44, fnum::ad_enf_die5, [] (Ent self) { qc::ad_ai_forward (self, 14.0f); }}, // $death4
	{fnum::ad_enf_die5, 45, fnum::ad_enf_die6, [] (Ent self) { qc::ad_ai_forward (self, 2.0f); }}, // $death5
	{fnum::ad_enf_die6, 46, fnum::ad_enf_die7}, // $death6
	{fnum::ad_enf_die7, 47, fnum::ad_enf_die8}, // $death7
	{fnum::ad_enf_die8, 48, fnum::ad_enf_die9}, // $death8
	{fnum::ad_enf_die9, 49, fnum::ad_enf_die10, [] (Ent self) { qc::ad_ai_forward (self, 3.0f); }}, // $death9
	{fnum::ad_enf_die10, 50, fnum::ad_enf_die11, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $death10
	{fnum::ad_enf_die11, 51, fnum::ad_enf_die12, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $death11
	{fnum::ad_enf_die12, 52, fnum::ad_enf_die13, [] (Ent self) { qc::ad_ai_forward (self, 5.0f); }}, // $death12
	{fnum::ad_enf_die13, 53, fnum::ad_enf_die14, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death13
	{fnum::ad_enf_die14, 54, fnum::ad_enf_die14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death14

	// ad/ad_mon_enforcer.qc:305
	{fnum::ad_enf_fdie1, 55, fnum::ad_enf_fdie2}, // $fdeath1
	{fnum::ad_enf_fdie2, 56, fnum::ad_enf_fdie3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $fdeath2
	{fnum::ad_enf_fdie3, 57, fnum::ad_enf_fdie4, ad_enf_fdie3_act}, // $fdeath3
	{fnum::ad_enf_fdie4, 58, fnum::ad_enf_fdie5}, // $fdeath4
	{fnum::ad_enf_fdie5, 59, fnum::ad_enf_fdie6}, // $fdeath5
	{fnum::ad_enf_fdie6, 60, fnum::ad_enf_fdie7}, // $fdeath6
	{fnum::ad_enf_fdie7, 61, fnum::ad_enf_fdie8}, // $fdeath7
	{fnum::ad_enf_fdie8, 62, fnum::ad_enf_fdie9}, // $fdeath8
	{fnum::ad_enf_fdie9, 63, fnum::ad_enf_fdie10}, // $fdeath9
	{fnum::ad_enf_fdie10, 64, fnum::ad_enf_fdie11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $fdeath10
	{fnum::ad_enf_fdie11, 65, fnum::ad_enf_fdie11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $fdeath11
};
// clang-format on
extern const game::FrameTable ad_mon_enforcer_frames {frames_ad_mon_enforcer, (int)Q_COUNTOF (frames_ad_mon_enforcer)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_enforcer_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_enforcer_fire (game::self ());
	QCPP_DONEG ();
}
void ad_defender_ssg ()
{
	float* const qg = qcvm->globals;
	qc::ad_defender_ssg ();
	QCPP_DONEG ();
}
void ad_eliminator_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_eliminator_fire (game::self ());
	QCPP_DONEG ();
}
void ad_enf_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_enf_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_enf_die ();
	QCPP_DONEG ();
}
void ad_monster_base_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_base_enforcer ();
	QCPP_DONEG ();
}
void ad_monster_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_enforcer ();
	QCPP_DONEG ();
}
void ad_monster_defender ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_defender ();
	QCPP_DONEG ();
}
void ad_monster_eliminator ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_eliminator ();
	QCPP_DONEG ();
}
} // namespace qct
