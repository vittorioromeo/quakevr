// ad_mon_soldier.cpp -- the game code of QuakeC's ad/ad_mon_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_soldier.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_soldier.h"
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
constexpr int ad_army_stand1 = 12562;
constexpr int ad_army_stand2 = 12563;
constexpr int ad_army_stand3 = 12564;
constexpr int ad_army_stand4 = 12565;
constexpr int ad_army_stand5 = 12566;
constexpr int ad_army_stand6 = 12567;
constexpr int ad_army_stand7 = 12568;
constexpr int ad_army_stand8 = 12569;
constexpr int ad_army_walk1 = 12570;
constexpr int ad_army_walk2 = 12571;
constexpr int ad_army_walk3 = 12572;
constexpr int ad_army_walk4 = 12573;
constexpr int ad_army_walk5 = 12574;
constexpr int ad_army_walk6 = 12575;
constexpr int ad_army_walk7 = 12576;
constexpr int ad_army_walk8 = 12577;
constexpr int ad_army_walk9 = 12578;
constexpr int ad_army_walk10 = 12579;
constexpr int ad_army_walk11 = 12580;
constexpr int ad_army_walk12 = 12581;
constexpr int ad_army_walk13 = 12582;
constexpr int ad_army_walk14 = 12583;
constexpr int ad_army_walk15 = 12584;
constexpr int ad_army_walk16 = 12585;
constexpr int ad_army_walk17 = 12586;
constexpr int ad_army_walk18 = 12587;
constexpr int ad_army_walk19 = 12588;
constexpr int ad_army_walk20 = 12589;
constexpr int ad_army_walk21 = 12590;
constexpr int ad_army_walk22 = 12591;
constexpr int ad_army_walk23 = 12592;
constexpr int ad_army_walk24 = 12593;
constexpr int ad_army_run1 = 12594;
constexpr int ad_army_run2 = 12595;
constexpr int ad_army_run3 = 12596;
constexpr int ad_army_run4 = 12597;
constexpr int ad_army_run5 = 12598;
constexpr int ad_army_run6 = 12599;
constexpr int ad_army_run7 = 12600;
constexpr int ad_army_run8 = 12601;
constexpr int ad_army_runback1 = 12602;
constexpr int ad_army_runback2 = 12603;
constexpr int ad_army_runback3 = 12604;
constexpr int ad_army_runback4 = 12605;
constexpr int ad_army_runback5 = 12606;
constexpr int ad_army_runback6 = 12607;
constexpr int ad_army_runback7 = 12608;
constexpr int ad_army_runback8 = 12609;
constexpr int ad_army_fire = 12610;
constexpr int ad_army_atk1 = 12611;
constexpr int ad_army_atk2 = 12612;
constexpr int ad_army_atk3 = 12613;
constexpr int ad_army_atk4 = 12614;
constexpr int ad_army_atk5 = 12615;
constexpr int ad_army_atk6 = 12616;
constexpr int ad_army_atk7 = 12617;
constexpr int ad_army_atk8 = 12618;
constexpr int ad_army_atk9 = 12619;
constexpr int ad_army_fire_rocket = 12620;
constexpr int ad_army_rocket_atk1 = 12621;
constexpr int ad_army_rocket_atk2 = 12622;
constexpr int ad_army_rocket_atk3 = 12623;
constexpr int ad_army_rocket_atk4 = 12624;
constexpr int ad_army_rocket_atk5 = 12625;
constexpr int ad_army_rocket_atk6 = 12626;
constexpr int ad_army_rocket_atk7 = 12627;
constexpr int ad_army_rocket_atk8 = 12628;
constexpr int ad_army_rocket_atk9 = 12629;
constexpr int ad_army_rocket_atk10 = 12630;
constexpr int ad_army_rocket_atk11 = 12631;
constexpr int ad_army_rocket_atk12 = 12632;
constexpr int ad_army_grenade_atk1 = 12633;
constexpr int ad_army_grenade_atk2 = 12634;
constexpr int ad_army_grenade_atk3 = 12635;
constexpr int ad_army_grenade_atk4 = 12636;
constexpr int ad_army_grenade_atk5 = 12637;
constexpr int ad_army_grenade_atk6 = 12638;
constexpr int ad_army_grenade_atk7 = 12639;
constexpr int ad_army_grenade_atk8 = 12640;
constexpr int ad_army_grenade_atk9 = 12641;
constexpr int ad_army_plasma_fire = 12642;
constexpr int ad_army_plasma_atk1 = 12643;
constexpr int ad_army_plasma_atk2 = 12644;
constexpr int ad_army_plasma_atk3 = 12645;
constexpr int ad_army_plasma_atk4 = 12646;
constexpr int ad_army_plasma_atk5 = 12647;
constexpr int ad_army_plasma_atk6 = 12648;
constexpr int ad_army_plasma_atk7 = 12649;
constexpr int ad_army_plasma_atk8 = 12650;
constexpr int ad_army_plasma_atk9 = 12651;
constexpr int ad_army_pain1 = 12652;
constexpr int ad_army_pain2 = 12653;
constexpr int ad_army_pain3 = 12654;
constexpr int ad_army_pain4 = 12655;
constexpr int ad_army_pain5 = 12656;
constexpr int ad_army_pain6 = 12657;
constexpr int ad_army_painb1 = 12658;
constexpr int ad_army_painb2 = 12659;
constexpr int ad_army_painb3 = 12660;
constexpr int ad_army_painb4 = 12661;
constexpr int ad_army_painb5 = 12662;
constexpr int ad_army_painb6 = 12663;
constexpr int ad_army_painb7 = 12664;
constexpr int ad_army_painb8 = 12665;
constexpr int ad_army_painb9 = 12666;
constexpr int ad_army_painb10 = 12667;
constexpr int ad_army_painb11 = 12668;
constexpr int ad_army_painb12 = 12669;
constexpr int ad_army_painb13 = 12670;
constexpr int ad_army_painb14 = 12671;
constexpr int ad_army_painc1 = 12672;
constexpr int ad_army_painc2 = 12673;
constexpr int ad_army_painc3 = 12674;
constexpr int ad_army_painc4 = 12675;
constexpr int ad_army_painc5 = 12676;
constexpr int ad_army_painc6 = 12677;
constexpr int ad_army_painc7 = 12678;
constexpr int ad_army_painc8 = 12679;
constexpr int ad_army_painc9 = 12680;
constexpr int ad_army_painc10 = 12681;
constexpr int ad_army_painc11 = 12682;
constexpr int ad_army_painc12 = 12683;
constexpr int ad_army_painc13 = 12684;
constexpr int ad_army_pain = 12685;
constexpr int ad_army_die1 = 12686;
constexpr int ad_army_die2 = 12687;
constexpr int ad_army_die3 = 12688;
constexpr int ad_army_die4 = 12689;
constexpr int ad_army_die5 = 12690;
constexpr int ad_army_die6 = 12691;
constexpr int ad_army_die7 = 12692;
constexpr int ad_army_die8 = 12693;
constexpr int ad_army_die9 = 12694;
constexpr int ad_army_die10 = 12695;
constexpr int ad_army_cdie1 = 12696;
constexpr int ad_army_cdie2 = 12697;
constexpr int ad_army_cdie3 = 12698;
constexpr int ad_army_cdie4 = 12699;
constexpr int ad_army_cdie5 = 12700;
constexpr int ad_army_cdie6 = 12701;
constexpr int ad_army_cdie7 = 12702;
constexpr int ad_army_cdie8 = 12703;
constexpr int ad_army_cdie9 = 12704;
constexpr int ad_army_cdie10 = 12705;
constexpr int ad_army_cdie11 = 12706;
constexpr int ad_army_die = 12707;
constexpr int ad_monster_army = 12708;
constexpr int ad_monster_army_rocket = 12709;
constexpr int ad_monster_army_grenade = 12710;
constexpr int ad_monster_army_plasma = 12711;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_elim_pg_load_wav {68759}; // "enforcer/elim_pg_load.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib_soldfoot1_mdl {68443}; // "progs/gib_soldfoot1.mdl"
constexpr game::StrImm progs_gib_soldfoot2_mdl {68444}; // "progs/gib_soldfoot2.mdl"
constexpr game::StrImm progs_h_soldier_mdl {58023}; // "progs/h_soldier.mdl"
constexpr game::StrImm progs_mon_soldier_mdl {68844}; // "progs/mon_soldier.mdl"
constexpr game::StrImm progs_w_soldiergun_mdl {68446}; // "progs/w_soldiergun.mdl"
constexpr game::StrImm soldier_death1_wav {55582}; // "soldier/death1.wav"
constexpr game::StrImm soldier_idle_wav {55583}; // "soldier/idle.wav"
constexpr game::StrImm soldier_pain1_wav {55584}; // "soldier/pain1.wav"
constexpr game::StrImm soldier_pain2_wav {55585}; // "soldier/pain2.wav"
constexpr game::StrImm soldier_rocket_fire_wav {68842}; // "soldier/rocket_fire.wav"
constexpr game::StrImm soldier_rocket_hit_wav {67655}; // "soldier/rocket_hit.wav"
constexpr game::StrImm soldier_rocket_load_wav {68843}; // "soldier/rocket_load.wav"
constexpr game::StrImm soldier_sattck1_wav {55586}; // "soldier/sattck1.wav"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm was_blown_up_by_a_rocketeer {68848}; // " was blown up by a Rocketeer\n"
constexpr game::StrImm was_fried_by_an_electrocutioner_nl {68850}; // " was fried by an Electrocutioner\n"
constexpr game::StrImm was_pineappled_by_a_grenader_nl {68849}; // " was pineappled by a Grenader\n"
constexpr game::StrImm was_shot_by_a_grunt_nl {56595}; // " was shot by a Grunt\n"
constexpr game::StrImm weapons_plasma_fire_wav {66913}; // "weapons/plasma_fire.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_soldier.qc:99
void ad_army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_fire);
	float t0;
	// if (VR_AimCone_Wait(ad_army_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_army_fire, G->TRUE_) != 0.0f;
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
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "soldier/sattck1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::soldier_sattck1_wav, 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		// ad_FireBullets (ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT);
		qc::ad_FireBullets (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(1);
	qc::ad_Launch_ShellCasing (game::self (), 1.0f);
	// };
}

// ad/ad_mon_soldier.qc:131
void ad_army_fire_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_fire_rocket);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_army_fire_rocket, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_army_fire_rocket, G->TRUE_) != 0.0f;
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
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::soldier_rocket_fire_wav, 1.0f, G->TRUE_);
	// weaponfired(self, QVR_FIRED_ROCKET); // AD support: its tube's flash, smoke and backblast (vr_weaponfx.cpp, vr_gunfx.cpp)
	bi::weaponfired (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_speed = ad_SPEED_ARMYROCKPROJ + (ad_skill * ad_SPEED_ARMYROCKPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ARMY, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ARMY, self->ad_attack_speed);
	// };
}

// ad/ad_mon_soldier.qc:158
static void ad_army_rocket_atk1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_army_rocket_atk1 =[ $load2, ad_army_rocket_atk2 ] {ad_ai_face();
	glm::vec3 v0;
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_load.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::soldier_rocket_load_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_soldier.qc:176
static void ad_army_grenade_atk1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_army_grenade_atk1 =[ $shoot1, ad_army_grenade_atk2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// if (self.enemy.ad_bouncegrenade) ad_army_atk1();
	if (E (self->enemy)->ad_bouncegrenade != 0.0f)
	{
		game::playFrame (G->ad_army_atk1, self);
	}
	// };
}

// ad/ad_mon_soldier.qc:181
static void ad_army_grenade_atk2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_army_grenade_atk2 =[ $shoot2, ad_army_grenade_atk3 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);};
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_soldier.qc:184
static void ad_army_grenade_atk3_act (Ent self)
{
	// void() ad_army_grenade_atk3 =[ $shoot3, ad_army_grenade_atk4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_soldier.qc:186
static void ad_army_grenade_atk4_act (Ent self)
{
	// void() ad_army_grenade_atk4 =[ $shoot4, ad_army_grenade_atk5 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_soldier.qc:188
static void ad_army_grenade_atk5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_army_grenade_atk5 =[ $shoot5, ad_army_grenade_atk6 ] {
	float t0;
	glm::vec3 v0;
	// if (VR_AimCone_Wait(ad_army_grenade_atk5, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_army_grenade_atk5, G->VR_ATT_DAGGER_) != 0.0f;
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

// ad/ad_mon_soldier.qc:202
void ad_army_plasma_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_army_plasma_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_army_plasma_fire, G->TRUE_) != 0.0f;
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
	// sound (self, ad_CHAN_WEAPON, "weapons/plasma_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_plasma_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize (E (self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONARMYPLASMA, ad_SPEED_PLASMA);
	qc::ad_launch_plasma (self, ad_org, ad_vec, G->ad_CT_MONARMYPLASMA, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_soldier.qc:221
static void ad_army_plasma_atk1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_army_plasma_atk1 =[ $shoot1, ad_army_plasma_atk2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::enforcer_elim_pg_load_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_soldier.qc:275
void ad_army_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.2) {
			if (self->lip < 0.200000003f)
			{
				// self.ad_pain_finished = time + 0.6;
				self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
				// ad_army_pain1();
				game::playFrame (G->ad_army_pain1);
				// else if (self.lip < 0.6) {
				return;
			}
			if (self->lip < 0.600000024f)
			{
				// self.ad_pain_finished = time + 1.1;
				self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
				// ad_army_painb1();
				game::playFrame (G->ad_army_painb1);
				// else {
				return;
			}
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// ad_army_painc1();
			game::playFrame (G->ad_army_painc1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.3;
			self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
				// if (random() < 0.5) ad_army_painb1();
			}
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				game::playFrame (G->ad_army_painb1);
				// };
				return;
			}
			// else ad_army_painc1();
			game::playFrame (G->ad_army_painc1);
		}
		// };
	}
}

// ad/ad_mon_soldier.qc:317
static void ad_army_die3_act (Ent)
{
	QCPP_VM ();
	// void() ad_army_die3 =[ $death3, ad_army_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_soldier.qc:330
static void ad_army_cdie3_act (Ent)
{
	QCPP_VM ();
	// void() ad_army_cdie3 =[ $deathc3, ad_army_cdie4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); ad_ai_back(4);};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
	qc::ad_ai_back (game::self (), 4.0f);
}

// ad/ad_mon_soldier.qc:343
void ad_army_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "soldier/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::soldier_death1_wav, 1.0f, G->TRUE_);
		// if (random() < 0.5) ad_army_die1 ();  // Forward
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_army_die1);
			// };
			return;
		}
		// else ad_army_cdie1 ();         // Backward/side
		game::playFrame (G->ad_army_cdie1);
	}
	// };
}

// ad/ad_mon_soldier.qc:359
void ad_monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army);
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
	// self.mdl = "progs/mon_soldier.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_soldier_mdl);
	// self.ad_headmdl = "progs/h_soldier.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_soldier_mdl);
	// self.ad_gib1mdl = "progs/w_soldiergun.mdl"; // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_soldiergun_mdl);
	// self.ad_gib2mdl = "progs/gib_soldfoot1.mdl"; // Upright foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_soldfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_soldfoot2.mdl"; // Fallen down foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_soldfoot2_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	game::self ().set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1skin = 1;  // Bloody weapon
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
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
	// self.ad_idle_sound = "soldier/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::soldier_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("soldier/death1.wav");
	bi::precache_sound (qstr::soldier_death1_wav);
	// self.ad_pain_sound = "soldier/pain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::soldier_pain1_wav);
	// self.ad_pain_sound2 = "soldier/pain2.wav";
	game::self ().set (&qfields::ad_pain_sound2, qstr::soldier_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (E (G->self)->ad_pain_sound2);
	// precache_sound ("player/udeath.wav"); // gib death
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_sound ("soldier/sattck1.wav"); // Shotgun sound
	bi::precache_sound (qstr::soldier_sattck1_wav);
	// self.ad_sight_sound = "soldier/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::soldier_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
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
	// if (self.health < 1) self.health = ad_HP_MONARMY;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->IID_LAVA_NAILGUN_);
	}
	// self.ad_gibhealth = -35;    // Easy to gib
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;    // Still together
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // Easy to pain
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Average feet
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_offset = '12 8 12';  // End of Gun
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (12.0f, 8.0f, 12.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ (E (G->self)->ad_deathstring, qstr::empty))
	{
		// self.ad_deathstring = " was shot by a Grunt\n";
		game::self ().set (&qfields::ad_deathstring, qstr::was_shot_by_a_grunt_nl);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SoldierCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_SoldierCheckAttack);
	// self.ad_th_stand = ad_army_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_army_stand1);
	// self.ad_th_walk = ad_army_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_army_walk1);
	// self.ad_th_run = ad_army_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_army_run1);
	// if (!self.ad_th_missile) self.ad_th_missile = ad_army_atk1;
	if (!E (G->self)->ad_th_missile)
	{
		game::self ().set (&qfields::ad_th_missile, G->ad_army_atk1);
	}
	// self.ad_th_pain = ad_army_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_army_pain);
	// self.ad_th_die = ad_army_die;
	game::self ().set (&qfields::ad_th_die, G->ad_army_die);
	// if (!self.ad_classtype) {
	if (!QI (E (G->self)->ad_classtype))
	{
		// self.ad_classtype = ad_CT_MONARMY;
		game::self ().set (&qfields::ad_classtype, G->VR_DUMMY_HEALTH_);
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
		// if (!self.ad_exactskin) self.ad_randomskin = 4;
		if (!QI (E (G->self)->ad_exactskin))
		{
			game::self ().set (&qfields::ad_randomskin, 4.0f);
		}
		// self.ad_classgroup = ad_CG_ARMY;
	}
	game::self ().set (&qfields::ad_classgroup, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_soldier.qc:444
void ad_monster_army_rocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_rocket);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ROCKET)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYROCKET;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYROCKET);
	// precache_model (ad_MODEL_PROJ_ROCKET);
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_ROCKETGRN);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKETGRN));
	}
	// if (self.health < 1) self.health = 45;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 45.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 4;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_exactskin, 4.0f);
		// else self.ad_exactskin = 5;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 5.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E (G->self)->ammo_rockets < 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E (G->self)->ammo_rockets == 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// precache_sound ("soldier/rocket_load.wav");
	bi::precache_sound (qstr::soldier_rocket_load_wav);
	// precache_sound ("soldier/rocket_fire.wav");
	bi::precache_sound (qstr::soldier_rocket_fire_wav);
	// precache_sound ("soldier/rocket_hit.wav");
	bi::precache_sound (qstr::soldier_rocket_hit_wav);
	// self.ad_th_missile = ad_army_rocket_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_rocket_atk1);
	// self.ad_th_melee = ad_army_runback1;
	game::self ().set (&qfields::ad_th_melee, G->ad_army_runback1);
	// self.ad_deathstring = " was blown up by a Rocketeer\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_blown_up_by_a_rocketeer);
	// ad_monster_army();
	qc::ad_monster_army ();
	// };
}

// ad/ad_mon_soldier.qc:475
void ad_monster_army_grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_grenade);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_GRENADE)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYGRENADE;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYGRENADE);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_GRENADEGRN);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// if (self.health < 1) self.health = 60;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 60.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 6;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_exactskin, 6.0f);
		// else self.ad_exactskin = 7;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 7.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E (G->self)->ammo_rockets < 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E (G->self)->ammo_rockets == 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_th_missile = ad_army_grenade_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_grenade_atk1);
	// self.ad_th_melee = ad_army_runback1;
	game::self ().set (&qfields::ad_th_melee, G->ad_army_runback1);
	// self.ad_bouncegrenade = ad_TRUE;
	game::self ().set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_deathstring = " was pineappled by a Grenader\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_pineappled_by_a_grenader_nl);
	// ad_monster_army();
	qc::ad_monster_army ();
	// };
}

// ad/ad_mon_soldier.qc:503
void ad_monster_army_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_plasma);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_PLASMA)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->QVR_HS_LEFT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYPLASMA;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYPLASMA);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_PLASMAGRN);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	}
	// if (self.health < 1) self.health = 75;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 75.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 8;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_exactskin, 8.0f);
		// else self.ad_exactskin = 9;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 9.0f);
		// if (self.ammo_cells < 0) self.ammo_cells = 0;
	}
	if (E (G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 2;
	}
	else if (E (G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 2.0f);
	}
	// precache_sound ("enforcer/elim_pg_load.wav");
	bi::precache_sound (qstr::enforcer_elim_pg_load_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// self.ad_th_missile = ad_army_plasma_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_plasma_atk1);
	// self.ad_deathstring = " was fried by an Electrocutioner\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_fried_by_an_electrocutioner_nl);
	// ad_monster_army();
	qc::ad_monster_army ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_soldier[] = {
	// ad/ad_mon_soldier.qc:42
	{fnum::ad_army_stand1, 0, fnum::ad_army_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_army_stand2, 1, fnum::ad_army_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_army_stand3, 2, fnum::ad_army_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_army_stand4, 3, fnum::ad_army_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_army_stand5, 4, fnum::ad_army_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_army_stand6, 5, fnum::ad_army_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_army_stand7, 6, fnum::ad_army_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_army_stand8, 7, fnum::ad_army_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8

	// ad/ad_mon_soldier.qc:52
	{fnum::ad_army_walk1, 90, fnum::ad_army_walk2, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (1.0f); }}, // $walk_1
	{fnum::ad_army_walk2, 91, fnum::ad_army_walk3, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (1.0f); }}, // $walk_2
	{fnum::ad_army_walk3, 92, fnum::ad_army_walk4, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_3
	{fnum::ad_army_walk4, 93, fnum::ad_army_walk5, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_4
	{fnum::ad_army_walk5, 94, fnum::ad_army_walk6, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk_5
	{fnum::ad_army_walk6, 95, fnum::ad_army_walk7, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk_6
	{fnum::ad_army_walk7, 96, fnum::ad_army_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk_7
	{fnum::ad_army_walk8, 97, fnum::ad_army_walk9, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk_8
	{fnum::ad_army_walk9, 98, fnum::ad_army_walk10, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk_9
	{fnum::ad_army_walk10, 99, fnum::ad_army_walk11, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk_10
	{fnum::ad_army_walk11, 100, fnum::ad_army_walk12, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk_11
	{fnum::ad_army_walk12, 101, fnum::ad_army_walk13, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (1.0f); }}, // $walk_12
	{fnum::ad_army_walk13, 102, fnum::ad_army_walk14, [] (Ent) { qc::ad_ai_walk (0.0f); }}, // $walk_13
	{fnum::ad_army_walk14, 103, fnum::ad_army_walk15, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_14
	{fnum::ad_army_walk15, 104, fnum::ad_army_walk16, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_15
	{fnum::ad_army_walk16, 105, fnum::ad_army_walk17, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_16
	{fnum::ad_army_walk17, 106, fnum::ad_army_walk18, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk_17
	{fnum::ad_army_walk18, 107, fnum::ad_army_walk19, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk_18
	{fnum::ad_army_walk19, 108, fnum::ad_army_walk20, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk_19
	{fnum::ad_army_walk20, 109, fnum::ad_army_walk21, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk_20
	{fnum::ad_army_walk21, 110, fnum::ad_army_walk22, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk_21
	{fnum::ad_army_walk22, 111, fnum::ad_army_walk23, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_22
	{fnum::ad_army_walk23, 112, fnum::ad_army_walk24, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_23
	{fnum::ad_army_walk24, 113, fnum::ad_army_walk1, [] (Ent) { qc::ad_ai_walk (1.0f); }}, // $walk_24

	// ad/ad_mon_soldier.qc:78
	{fnum::ad_army_run1, 73, fnum::ad_army_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (11.0f); }}, // $run1
	{fnum::ad_army_run2, 74, fnum::ad_army_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (15.0f); }}, // $run2
	{fnum::ad_army_run3, 75, fnum::ad_army_run4, [] (Ent) { qc::ad_ai_run (10.0f); }}, // $run3
	{fnum::ad_army_run4, 76, fnum::ad_army_run5, [] (Ent) { qc::ad_ai_run (10.0f); }}, // $run4
	{fnum::ad_army_run5, 77, fnum::ad_army_run6, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run5
	{fnum::ad_army_run6, 78, fnum::ad_army_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (15.0f); }}, // $run6
	{fnum::ad_army_run7, 79, fnum::ad_army_run8, [] (Ent) { qc::ad_ai_run (10.0f); }}, // $run7
	{fnum::ad_army_run8, 80, fnum::ad_army_run1, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $run8

	// ad/ad_mon_soldier.qc:88
	{fnum::ad_army_runback1, 80, fnum::ad_army_runback2, [] (Ent self) { qc::ad_ai_backface (self, 8.0f); }}, // $run8
	{fnum::ad_army_runback2, 79, fnum::ad_army_runback3, [] (Ent self) { qc::ad_ai_backface (self, 10.0f); }}, // $run7
	{fnum::ad_army_runback3, 78, fnum::ad_army_runback4, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_backface (self, 15.0f); }}, // $run6
	{fnum::ad_army_runback4, 77, fnum::ad_army_runback5, [] (Ent self) { qc::ad_ai_backface (self, 8.0f); }}, // $run5
	{fnum::ad_army_runback5, 76, fnum::ad_army_runback6, [] (Ent self) { qc::ad_ai_backface (self, 10.0f); }}, // $run4
	{fnum::ad_army_runback6, 75, fnum::ad_army_runback7, [] (Ent self) { qc::ad_ai_backface (self, 10.0f); }}, // $run3
	{fnum::ad_army_runback7, 74, fnum::ad_army_runback8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_backface (self, 15.0f); }}, // $run2
	{fnum::ad_army_runback8, 73, fnum::ad_army_run1, [] (Ent self) { qc::ad_ai_backface (self, 11.0f); }}, // $run1

	// ad/ad_mon_soldier.qc:119
	{fnum::ad_army_atk1, 81, fnum::ad_army_atk2, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot1
	{fnum::ad_army_atk2, 82, fnum::ad_army_atk3, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot2
	{fnum::ad_army_atk3, 83, fnum::ad_army_atk4, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot3
	{fnum::ad_army_atk4, 84, fnum::ad_army_atk5, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot4
	{fnum::ad_army_atk5, 85, fnum::ad_army_atk6, [] (Ent self) { qc::ad_ai_face (self); qc::ad_army_fire (); }}, // $shoot5
	{fnum::ad_army_atk6, 86, fnum::ad_army_atk7}, // $shoot6
	{fnum::ad_army_atk7, 87, fnum::ad_army_atk8, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_SUB_CheckRefire (self, G->ad_army_atk1); }}, // $shoot7
	{fnum::ad_army_atk8, 88, fnum::ad_army_atk9}, // $shoot8
	{fnum::ad_army_atk9, 89, fnum::ad_army_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot9

	// ad/ad_mon_soldier.qc:158
	{fnum::ad_army_rocket_atk1, 30, fnum::ad_army_rocket_atk2, ad_army_rocket_atk1_act}, // $load2
	{fnum::ad_army_rocket_atk2, 31, fnum::ad_army_rocket_atk3, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load3
	{fnum::ad_army_rocket_atk3, 32, fnum::ad_army_rocket_atk4, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load4
	{fnum::ad_army_rocket_atk4, 33, fnum::ad_army_rocket_atk5, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load5
	{fnum::ad_army_rocket_atk5, 34, fnum::ad_army_rocket_atk6, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load6
	{fnum::ad_army_rocket_atk6, 35, fnum::ad_army_rocket_atk7, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load7
	{fnum::ad_army_rocket_atk7, 36, fnum::ad_army_rocket_atk8, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load8
	{fnum::ad_army_rocket_atk8, 37, fnum::ad_army_rocket_atk9, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $load9
	{fnum::ad_army_rocket_atk9, 86, fnum::ad_army_rocket_atk10, [] (Ent self) { qc::ad_army_fire_rocket (self); }}, // $shoot6
	{fnum::ad_army_rocket_atk10, 87, fnum::ad_army_rocket_atk11}, // $shoot7
	{fnum::ad_army_rocket_atk11, 88, fnum::ad_army_rocket_atk12, [] (Ent self) { QCPP_VM (); qc::ad_SUB_CheckRefire (self, G->ad_army_rocket_atk1); }}, // $shoot8
	{fnum::ad_army_rocket_atk12, 89, fnum::ad_army_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot9

	// ad/ad_mon_soldier.qc:176
	{fnum::ad_army_grenade_atk1, 81, fnum::ad_army_grenade_atk2, ad_army_grenade_atk1_act}, // $shoot1
	{fnum::ad_army_grenade_atk2, 82, fnum::ad_army_grenade_atk3, ad_army_grenade_atk2_act}, // $shoot2
	{fnum::ad_army_grenade_atk3, 83, fnum::ad_army_grenade_atk4, ad_army_grenade_atk3_act}, // $shoot3
	{fnum::ad_army_grenade_atk4, 84, fnum::ad_army_grenade_atk5, ad_army_grenade_atk4_act}, // $shoot4
	{fnum::ad_army_grenade_atk5, 85, fnum::ad_army_grenade_atk6, ad_army_grenade_atk5_act}, // $shoot5
	{fnum::ad_army_grenade_atk6, 86, fnum::ad_army_grenade_atk7}, // $shoot6
	{fnum::ad_army_grenade_atk7, 87, fnum::ad_army_grenade_atk8, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot7
	{fnum::ad_army_grenade_atk8, 88, fnum::ad_army_grenade_atk9, [] (Ent self) { QCPP_VM (); qc::ad_SUB_CheckRefire (self, G->ad_army_grenade_atk1); }}, // $shoot8
	{fnum::ad_army_grenade_atk9, 89, fnum::ad_army_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot9

	// ad/ad_mon_soldier.qc:221
	{fnum::ad_army_plasma_atk1, 81, fnum::ad_army_plasma_atk2, ad_army_plasma_atk1_act}, // $shoot1
	{fnum::ad_army_plasma_atk2, 82, fnum::ad_army_plasma_atk3, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot2
	{fnum::ad_army_plasma_atk3, 83, fnum::ad_army_plasma_atk4, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot3
	{fnum::ad_army_plasma_atk4, 84, fnum::ad_army_plasma_atk5, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot4
	{fnum::ad_army_plasma_atk5, 85, fnum::ad_army_plasma_atk6, [] (Ent self) { qc::ad_ai_face (self); qc::ad_army_plasma_fire (self); }}, // $shoot5
	{fnum::ad_army_plasma_atk6, 86, fnum::ad_army_plasma_atk7}, // $shoot6
	{fnum::ad_army_plasma_atk7, 87, fnum::ad_army_plasma_atk8, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot7
	{fnum::ad_army_plasma_atk8, 88, fnum::ad_army_plasma_atk9, [] (Ent self) { QCPP_VM (); qc::ad_SUB_CheckRefire (self, G->ad_army_plasma_atk1); }}, // $shoot8
	{fnum::ad_army_plasma_atk9, 89, fnum::ad_army_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $shoot9

	// ad/ad_mon_soldier.qc:235
	{fnum::ad_army_pain1, 40, fnum::ad_army_pain2}, // $pain1
	{fnum::ad_army_pain2, 41, fnum::ad_army_pain3}, // $pain2
	{fnum::ad_army_pain3, 42, fnum::ad_army_pain4}, // $pain3
	{fnum::ad_army_pain4, 43, fnum::ad_army_pain5}, // $pain4
	{fnum::ad_army_pain5, 44, fnum::ad_army_pain6}, // $pain5
	{fnum::ad_army_pain6, 45, fnum::ad_army_run1, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $pain6

	// ad/ad_mon_soldier.qc:243
	{fnum::ad_army_painb1, 46, fnum::ad_army_painb2}, // $painb1
	{fnum::ad_army_painb2, 47, fnum::ad_army_painb3, [] (Ent self) { qc::ad_ai_painforward (self, 13.0f); }}, // $painb2
	{fnum::ad_army_painb3, 48, fnum::ad_army_painb4, [] (Ent self) { qc::ad_ai_painforward (self, 9.0f); }}, // $painb3
	{fnum::ad_army_painb4, 49, fnum::ad_army_painb5}, // $painb4
	{fnum::ad_army_painb5, 50, fnum::ad_army_painb6}, // $painb5
	{fnum::ad_army_painb6, 51, fnum::ad_army_painb7}, // $painb6
	{fnum::ad_army_painb7, 52, fnum::ad_army_painb8}, // $painb7
	{fnum::ad_army_painb8, 53, fnum::ad_army_painb9}, // $painb8
	{fnum::ad_army_painb9, 54, fnum::ad_army_painb10}, // $painb9
	{fnum::ad_army_painb10, 55, fnum::ad_army_painb11}, // $painb10
	{fnum::ad_army_painb11, 56, fnum::ad_army_painb12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painb11
	{fnum::ad_army_painb12, 57, fnum::ad_army_painb13, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb12
	{fnum::ad_army_painb13, 58, fnum::ad_army_painb14}, // $painb13
	{fnum::ad_army_painb14, 59, fnum::ad_army_run1}, // $painb14

	// ad/ad_mon_soldier.qc:259
	{fnum::ad_army_painc1, 60, fnum::ad_army_painc2}, // $painc1
	{fnum::ad_army_painc2, 61, fnum::ad_army_painc3, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painc2
	{fnum::ad_army_painc3, 62, fnum::ad_army_painc4}, // $painc3
	{fnum::ad_army_painc4, 63, fnum::ad_army_painc5}, // $painc4
	{fnum::ad_army_painc5, 64, fnum::ad_army_painc6, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $painc5
	{fnum::ad_army_painc6, 65, fnum::ad_army_painc7, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $painc6
	{fnum::ad_army_painc7, 66, fnum::ad_army_painc8}, // $painc7
	{fnum::ad_army_painc8, 67, fnum::ad_army_painc9, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $painc8
	{fnum::ad_army_painc9, 68, fnum::ad_army_painc10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_painforward (self, 4.0f); }}, // $painc9
	{fnum::ad_army_painc10, 69, fnum::ad_army_painc11, [] (Ent self) { qc::ad_ai_painforward (self, 3.0f); }}, // $painc10
	{fnum::ad_army_painc11, 70, fnum::ad_army_painc12, [] (Ent self) { qc::ad_ai_painforward (self, 6.0f); }}, // $painc11
	{fnum::ad_army_painc12, 71, fnum::ad_army_painc13, [] (Ent self) { qc::ad_ai_painforward (self, 8.0f); }}, // $painc12
	{fnum::ad_army_painc13, 72, fnum::ad_army_run1}, // $painc13

	// ad/ad_mon_soldier.qc:315
	{fnum::ad_army_die1, 8, fnum::ad_army_die2}, // $death1
	{fnum::ad_army_die2, 9, fnum::ad_army_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_army_die3, 10, fnum::ad_army_die4, ad_army_die3_act}, // $death3
	{fnum::ad_army_die4, 11, fnum::ad_army_die5}, // $death4
	{fnum::ad_army_die5, 12, fnum::ad_army_die6}, // $death5
	{fnum::ad_army_die6, 13, fnum::ad_army_die7}, // $death6
	{fnum::ad_army_die7, 14, fnum::ad_army_die8}, // $death7
	{fnum::ad_army_die8, 15, fnum::ad_army_die9}, // $death8
	{fnum::ad_army_die9, 16, fnum::ad_army_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death9
	{fnum::ad_army_die10, 17, fnum::ad_army_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death10

	// ad/ad_mon_soldier.qc:328
	{fnum::ad_army_cdie1, 18, fnum::ad_army_cdie2}, // $deathc1
	{fnum::ad_army_cdie2, 19, fnum::ad_army_cdie3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_back (game::self (), 5.0f); }}, // $deathc2
	{fnum::ad_army_cdie3, 20, fnum::ad_army_cdie4, ad_army_cdie3_act}, // $deathc3
	{fnum::ad_army_cdie4, 21, fnum::ad_army_cdie5, [] (Ent self) { qc::ad_ai_back (self, 13.0f); }}, // $deathc4
	{fnum::ad_army_cdie5, 22, fnum::ad_army_cdie6, [] (Ent self) { qc::ad_ai_back (self, 3.0f); }}, // $deathc5
	{fnum::ad_army_cdie6, 23, fnum::ad_army_cdie7, [] (Ent self) { qc::ad_ai_back (self, 4.0f); }}, // $deathc6
	{fnum::ad_army_cdie7, 24, fnum::ad_army_cdie8}, // $deathc7
	{fnum::ad_army_cdie8, 25, fnum::ad_army_cdie9}, // $deathc8
	{fnum::ad_army_cdie9, 26, fnum::ad_army_cdie10}, // $deathc9
	{fnum::ad_army_cdie10, 27, fnum::ad_army_cdie11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathc10
	{fnum::ad_army_cdie11, 28, fnum::ad_army_cdie11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathc11
};
// clang-format on
extern const game::FrameTable ad_mon_soldier_frames {frames_ad_mon_soldier, (int)Q_COUNTOF (frames_ad_mon_soldier)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_army_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_fire ();
	QCPP_DONEG ();
}
void ad_army_fire_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_fire_rocket (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_fire (game::self ());
	QCPP_DONEG ();
}
void ad_army_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_army_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die ();
	QCPP_DONEG ();
}
void ad_monster_army ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army ();
	QCPP_DONEG ();
}
void ad_monster_army_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army_rocket ();
	QCPP_DONEG ();
}
void ad_monster_army_grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army_grenade ();
	QCPP_DONEG ();
}
void ad_monster_army_plasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army_plasma ();
	QCPP_DONEG ();
}
} // namespace qct
