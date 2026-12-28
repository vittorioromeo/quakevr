// cu_m_boss.cpp -- the game code of QuakeC's copper/cu_m_boss.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_boss.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_boss.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int target = 90;
constexpr int cu_attack_finished = 4290;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_boss_rise1 = 23743;
constexpr int cu_boss_rise2 = 23744;
constexpr int cu_boss_rise3 = 23745;
constexpr int cu_boss_rise4 = 23746;
constexpr int cu_boss_rise5 = 23747;
constexpr int cu_boss_rise6 = 23748;
constexpr int cu_boss_rise7 = 23749;
constexpr int cu_boss_rise8 = 23750;
constexpr int cu_boss_rise9 = 23751;
constexpr int cu_boss_rise10 = 23752;
constexpr int cu_boss_rise11 = 23753;
constexpr int cu_boss_rise12 = 23754;
constexpr int cu_boss_rise13 = 23755;
constexpr int cu_boss_rise14 = 23756;
constexpr int cu_boss_rise15 = 23757;
constexpr int cu_boss_rise16 = 23758;
constexpr int cu_boss_rise17 = 23759;
constexpr int cu_boss_idle1 = 23760;
constexpr int cu_boss_idle2 = 23761;
constexpr int cu_boss_idle3 = 23762;
constexpr int cu_boss_idle4 = 23763;
constexpr int cu_boss_idle5 = 23764;
constexpr int cu_boss_idle6 = 23765;
constexpr int cu_boss_idle7 = 23766;
constexpr int cu_boss_idle8 = 23767;
constexpr int cu_boss_idle9 = 23768;
constexpr int cu_boss_idle10 = 23769;
constexpr int cu_boss_idle11 = 23770;
constexpr int cu_boss_idle12 = 23771;
constexpr int cu_boss_idle13 = 23772;
constexpr int cu_boss_idle14 = 23773;
constexpr int cu_boss_idle15 = 23774;
constexpr int cu_boss_idle16 = 23775;
constexpr int cu_boss_idle17 = 23776;
constexpr int cu_boss_idle18 = 23777;
constexpr int cu_boss_idle19 = 23778;
constexpr int cu_boss_idle20 = 23779;
constexpr int cu_boss_idle21 = 23780;
constexpr int cu_boss_idle22 = 23781;
constexpr int cu_boss_idle23 = 23782;
constexpr int cu_boss_idle24 = 23783;
constexpr int cu_boss_idle25 = 23784;
constexpr int cu_boss_idle26 = 23785;
constexpr int cu_boss_idle27 = 23786;
constexpr int cu_boss_idle28 = 23787;
constexpr int cu_boss_idle29 = 23788;
constexpr int cu_boss_idle30 = 23789;
constexpr int cu_boss_idle31 = 23790;
constexpr int cu_boss_missile1 = 23791;
constexpr int cu_boss_missile2 = 23792;
constexpr int cu_boss_missile3 = 23793;
constexpr int cu_boss_missile4 = 23794;
constexpr int cu_boss_missile5 = 23795;
constexpr int cu_boss_missile6 = 23796;
constexpr int cu_boss_missile7 = 23797;
constexpr int cu_boss_missile8 = 23798;
constexpr int cu_boss_missile9 = 23799;
constexpr int cu_boss_missile10 = 23800;
constexpr int cu_boss_missile11 = 23801;
constexpr int cu_boss_missile12 = 23802;
constexpr int cu_boss_missile13 = 23803;
constexpr int cu_boss_missile14 = 23804;
constexpr int cu_boss_missile15 = 23805;
constexpr int cu_boss_missile16 = 23806;
constexpr int cu_boss_missile17 = 23807;
constexpr int cu_boss_missile18 = 23808;
constexpr int cu_boss_missile19 = 23809;
constexpr int cu_boss_missile20 = 23810;
constexpr int cu_boss_missile21 = 23811;
constexpr int cu_boss_missile22 = 23812;
constexpr int cu_boss_missile23 = 23813;
constexpr int cu_boss_shocka1 = 23814;
constexpr int cu_boss_shocka2 = 23815;
constexpr int cu_boss_shocka3 = 23816;
constexpr int cu_boss_shocka4 = 23817;
constexpr int cu_boss_shocka5 = 23818;
constexpr int cu_boss_shocka6 = 23819;
constexpr int cu_boss_shocka7 = 23820;
constexpr int cu_boss_shocka8 = 23821;
constexpr int cu_boss_shocka9 = 23822;
constexpr int cu_boss_shocka10 = 23823;
constexpr int cu_boss_shockb1 = 23824;
constexpr int cu_boss_shockb2 = 23825;
constexpr int cu_boss_shockb3 = 23826;
constexpr int cu_boss_shockb4 = 23827;
constexpr int cu_boss_shockb5 = 23828;
constexpr int cu_boss_shockb6 = 23829;
constexpr int cu_boss_shockb7 = 23830;
constexpr int cu_boss_shockb8 = 23831;
constexpr int cu_boss_shockb9 = 23832;
constexpr int cu_boss_shockb10 = 23833;
constexpr int cu_boss_shockc1 = 23834;
constexpr int cu_boss_shockc2 = 23835;
constexpr int cu_boss_shockc3 = 23836;
constexpr int cu_boss_shockc4 = 23837;
constexpr int cu_boss_shockc5 = 23838;
constexpr int cu_boss_shockc6 = 23839;
constexpr int cu_boss_shockc7 = 23840;
constexpr int cu_boss_shockc8 = 23841;
constexpr int cu_boss_shockc9 = 23842;
constexpr int cu_boss_shockc10 = 23843;
constexpr int cu_boss_death1 = 23844;
constexpr int cu_boss_death2 = 23845;
constexpr int cu_boss_death3 = 23846;
constexpr int cu_boss_death4 = 23847;
constexpr int cu_boss_death5 = 23848;
constexpr int cu_boss_death6 = 23849;
constexpr int cu_boss_death7 = 23850;
constexpr int cu_boss_death8 = 23851;
constexpr int cu_boss_death9 = 23852;
constexpr int cu_boss_death10 = 23853;
constexpr int cu_boss_missile_touch = 23854;
constexpr int cu_boss_lavahiss = 23855;
constexpr int cu_boss_missile_think = 23856;
constexpr int cu_boss_missile = 23857;
constexpr int cu_boss_pain = 23858;
constexpr int cu_boss_awake = 23859;
constexpr int cu_monster_boss = 23860;
constexpr int cu_lightning_fire = 23861;
constexpr int cu_lightning_use = 23862;
constexpr int cu_event_lightning = 23863;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm boss1_death_wav {61930}; // "boss1/death.wav"
constexpr game::StrImm boss1_out1_wav {61922}; // "boss1/out1.wav"
constexpr game::StrImm boss1_pain_wav {61941}; // "boss1/pain.wav"
constexpr game::StrImm boss1_sight1_wav {61923}; // "boss1/sight1.wav"
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm missing_lightning_targets_nl {61942}; // "missing lightning targets\n"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm nomonsters {68086}; // "nomonsters"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_boss_mdl {56466}; // "progs/boss.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm was_owned_by_chthon {76080}; // "was owned by Chthon"
constexpr game::StrImm weapons_lavabal1_wav {76075}; // "weapons/lavabal1.wav"
constexpr game::StrImm weapons_lavabal2_wav {76076}; // "weapons/lavabal2.wav"
constexpr game::StrImm weapons_lavabal3_wav {76077}; // "weapons/lavabal3.wav"
constexpr game::StrImm weapons_lavabal4_wav {76078}; // "weapons/lavabal4.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_boss.qc:41
static void cu_boss_rise1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_boss_rise1 =[ $rise1, cu_boss_rise2 ] {
	// self.cu_pain_finished = time + 3;
	self.set (&qfields::cu_pain_finished, G->time + 3.0f);
	// self.cu_dmgtime = time + 3;
	self.set (&qfields::cu_dmgtime, G->time + 3.0f);
	// sound (self, cu_CHAN_WEAPON, "boss1/out1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_boss.qc:97
static void cu_boss_missile1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_boss_missile1 =[ $attack1, cu_boss_missile2 ] {
	float t0;
	// if (self.cu_lifetime_finished == -1)
	if (self->cu_lifetime_finished == -1.0f)
	{
		// cu_boss_idle1();
		game::playFrame (G->cu_boss_idle1, self);
		// return;
		return;
	}
	// cu_ai_face();
	qc::cu_ai_face (self);
	// if (!cu_alive(self.enemy)) self.enemy = cu_get_closest_client(); // break out of infights with dead monsters
	t0 = qc::cu_alive (self->enemy);
	if (!QI (t0))
	{
		self.set (&qfields::enemy, qc::cu_get_closest_client (self));
	}
	// if (random() < 0.66) cu_ReprioritizeEnemy();
	t0 = qbi::random () < 0.660000026f;
	if (QI (t0))
	{
		qc::cu_ReprioritizeEnemy (self);
	}
	// }
}

// copper/cu_m_boss.qc:117
static void cu_boss_missile12_act (Ent self)
{
	// void() cu_boss_missile12 =[ $attack12, cu_boss_missile13 ] {
	float t0;
	// cu_ai_face();
	qc::cu_ai_face (self);
	// if (!cu_alive(self.enemy)) self.enemy = cu_get_closest_client(); // break out of infights with dead monsters
	t0 = qc::cu_alive (self->enemy);
	if (!QI (t0))
	{
		self.set (&qfields::enemy, qc::cu_get_closest_client (self));
	}
	// if (random() < 0.66) cu_ReprioritizeEnemy();
	t0 = qbi::random () < 0.660000026f;
	if (QI (t0))
	{
		qc::cu_ReprioritizeEnemy (self);
	}
	// }
}

// copper/cu_m_boss.qc:165
static void cu_boss_shockc10_act (Ent self)
{
	QCPP_VM ();
	// void() cu_boss_shockc10 =[ $shockc10, cu_boss_death1 ] {
	float t0, t1;
	// if ((self.spawnflags & 1) && self.health > 0)
	t0 = (float)((int)self->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.think = cu_boss_missile1;
		self.set (&qfields::think, G->cu_boss_missile1);
	}
	// }
}

// copper/cu_m_boss.qc:170
static void cu_boss_death1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_boss_death1 = [$death1, cu_boss_death2] {
	// self.takedamage = cu_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// sound (self, cu_CHAN_VOICE, "boss1/death.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_death_wav, 1.0f, G->TRUE_);
	// if (self.health == -99) // telefragged or crushed or something
	if (self->health == -99.0f)
	{
		// self.solid = cu_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// cu_ThrowGib ("progs/gib1.mdl", cu_GibVelocityForHealth(96));
		qc::cu_ThrowGib (self, qstr::progs_gib1_mdl, qc::cu_GibVelocityForHealth (96.0f));
		// cu_ThrowGib ("progs/gib2.mdl", cu_GibVelocityForHealth(97));
		qc::cu_ThrowGib (self, qstr::progs_gib2_mdl, qc::cu_GibVelocityForHealth (97.0f));
		// cu_ThrowGib ("progs/gib3.mdl", cu_GibVelocityForHealth(98));
		qc::cu_ThrowGib (self, qstr::progs_gib3_mdl, qc::cu_GibVelocityForHealth (98.0f));
		// cu_ThrowGib ("progs/gib1.mdl", cu_GibVelocityForHealth(99));
		qc::cu_ThrowGib (self, qstr::progs_gib1_mdl, qc::cu_GibVelocityForHealth (99.0f));
		// cu_ThrowGib ("progs/gib2.mdl", cu_GibVelocityForHealth(101));
		qc::cu_ThrowGib (self, qstr::progs_gib2_mdl, qc::cu_GibVelocityForHealth (101.0f));
		// cu_ThrowGib ("progs/gib3.mdl", cu_GibVelocityForHealth(103));
		qc::cu_ThrowGib (self, qstr::progs_gib3_mdl, qc::cu_GibVelocityForHealth (103.0f));
	}
	// }
}

// copper/cu_m_boss.qc:191
static void cu_boss_death9_act (Ent self)
{
	QCPP_VM ();
	// void() cu_boss_death9 = [$death9, cu_boss_death10]
	// if (!(self.spawnflags & 1))
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		// killed_monsters = killed_monsters + 1;
		G->killed_monsters = G->killed_monsters + 1.0f;
		// WriteByte (cu_MSG_ALL, cu_SVC_KILLEDMONSTER);
		qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	}
	// sound (self, cu_CHAN_BODY, "boss1/out1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::boss1_out1_wav, 1.0f, G->TRUE_);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// }
}

// copper/cu_m_boss.qc:209
static void cu_boss_death10_act (Ent self)
{
	QCPP_VM ();
	// void() cu_boss_death10 = [$death9, cu_boss_death10]
	// if (!(self.spawnflags & 1))
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		// cu_activator = self.enemy;
		G->cu_activator = self->enemy;
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets ();
	}
	// remove (self);
	bi::remove (G->self);
	// }
}

// copper/cu_m_boss.qc:220
void cu_boss_missile_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_boss_missile_touch);
	// sound(self, cu_CHAN_VOICE, "misc/null.wav", 0.5, cu_ATTN_STATIC);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_null_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound(self, cu_CHAN_WEAPON, "misc/null.wav", 0.5, cu_ATTN_STATIC);
	qc::sound (G->self, G->TRUE_, qstr::misc_null_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound(self, cu_CHAN_BODY, "misc/null.wav", 0.5, cu_ATTN_STATIC);
	qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_null_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_T_MissileTouch();
	qc::cu_T_MissileTouch ();
	// }
}

// copper/cu_m_boss.qc:228
void cu_boss_lavahiss (Ent self, float cu_chan)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_boss_lavahiss);
	float cu_r;
	// float cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// sound(self, cu_chan + 1, "weapons/lavabal1.wav", 1, cu_ATTN_STATIC);
		qc::sound (self, cu_chan + 1.0f, qstr::weapons_lavabal1_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// }
		return;
	}
	// else if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// sound(self, cu_chan + 1, "weapons/lavabal2.wav", 1, cu_ATTN_STATIC);
		qc::sound (self, cu_chan + 1.0f, qstr::weapons_lavabal2_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// }
		return;
	}
	// else if (cu_r < 0.75)
	if (cu_r < 0.75f)
	{
		// sound(self, cu_chan + 1, "weapons/lavabal3.wav", 1, cu_ATTN_STATIC);
		qc::sound (self, cu_chan + 1.0f, qstr::weapons_lavabal3_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// }
		return;
	}
	// sound(self, cu_chan + 1, "weapons/lavabal4.wav", 1, cu_ATTN_STATIC);
	qc::sound (self, cu_chan + 1.0f, qstr::weapons_lavabal4_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
}

// copper/cu_m_boss.qc:241
void cu_boss_missile_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_boss_missile_think);
	// self.state = cu_cycle(self.state, 3);
	self.set (&qfields::state, qc::cu_cycle (self->state, 3.0f));
	// cu_boss_lavahiss(self.state);
	qc::cu_boss_lavahiss (self, self->state);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_boss.qc:248
void cu_boss_missile (Ent self, glm::vec3 cu_p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_boss_missile);
	float cu_hard, cu_spd, cu_lead, t0, t1;
	int cu_missile;
	glm::vec3 cu_org, cu_vec, cu_dir, v0;
	// cu_org = self.origin + cu_p_x*v_forward + cu_p_y*v_right + cu_p_z * '0 0 1';
	v0 = self->origin + (cu_p.x * G->v_forward);
	v0 = v0 + (cu_p.y * G->v_right);
	cu_org = v0 + (cu_p.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// cu_hard = (1 - (self.health+self.armorvalue)/self.max_health);
	t0 = self->health + self->armorvalue;
	cu_hard = 1.0f - (t0 / self->max_health);
	// cu_spd = 300 + 200 * cu_hard;
	cu_spd = 300.0f + (200.0f * cu_hard);
	// cu_lead = cu_skill * 0.333;
	cu_lead = G->cu_skill * 0.333000004f;
	// cu_lead = cu_lead * cu_lead + 0.05 * cu_hard;
	t1 = 0.0500000007f * cu_hard;
	cu_lead = (cu_lead * cu_lead) + t1;
	// if (self.enemy.teleport_time > time) // don't instantly snipe the player the moment he teleports in
	if (E (self->enemy)->teleport_time > G->time)
	{
		// cu_dir = normalize(cu_enemy_vispos() - cu_org);
		cu_dir = qbi::normalize (qc::cu_enemy_vispos (self) - cu_org);
		// else
		// cu_dir = cu_LeadTarget(cu_org, cu_spd, cu_min(cu_lead, 0.8));
	}
	else
	{
		cu_dir = qc::cu_LeadTarget (self, cu_org, cu_spd, qc::cu_min (cu_lead, 0.800000012f));
		// cu_vec = normalize (cu_dir);
	}
	cu_vec = qbi::normalize (cu_dir);
	// cu_missile = cu_launch_lavamissile (cu_org, cu_vec*cu_spd);
	cu_missile = qc::cu_launch_lavamissile (cu_org, cu_vec * cu_spd).ofs ();
	// cu_missile.avelocity = '200 100 300';
	Ent (cu_missile).set (&qfields::avelocity, glm::vec3 (200.0f, 100.0f, 300.0f));
	// cu_missile.dmg = 100;
	Ent (cu_missile).set (&qfields::dmg, 100.0f);
	// cu_missile.think = cu_boss_missile_think;
	Ent (cu_missile).set (&qfields::think, G->cu_boss_missile_think);
	// cu_missile.nextthink = time;
	Ent (cu_missile).set (&qfields::nextthink, G->time);
	// cu_missile.touch = cu_boss_missile_touch;
	Ent (cu_missile).set (&qfields::touch, G->cu_boss_missile_touch);
	// sound (self, cu_CHAN_WEAPON, "boss1/throw.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boss1_throw_wav, 1.0f, G->TRUE_);
	// if (!cu_alive(self.enemy))
	t0 = qc::cu_alive (self->enemy);
	if (!QI (t0))
	{
		// if (self.enemy.classname == "player")
		if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
		{
			// if (!coop || (coop == 1 && !cu_clientsAlive))
			t0 = !G->coop;
			if (!QI (t0))
			{
				t1 = (G->coop == 1.0f) && (!G->cu_clientsAlive);
			}
			if (t0 || t1)
			{
				// cu_boss_idle1 ();
				game::playFrame (G->cu_boss_idle1, self);
				// else
				return;
			}
			// cu_ReprioritizeEnemy();
			qc::cu_ReprioritizeEnemy (self);
			// }
			return;
		}
		// self.enemy = cu_get_closest_client(); // break out of infights with dead monsters
		self.set (&qfields::enemy, qc::cu_get_closest_client (self));
	}
	// }
}

// copper/cu_m_boss.qc:293
void cu_boss_pain (Ent self, Ent, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_boss_pain);
	float cu_d, t0, t1;
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// if (time < self.cu_pain_finished)
		if (G->time < self->cu_pain_finished)
		{
			// return;
			return;
		}
		// if (self.health + cu_damage < self.max_health) // always pain the first time, to ensure players recognize we're takedamage 1
		if ((self->health + cu_damage) < self->max_health)
		{
			// if (self.cu_customflags & cu_CFL_ZAPPED) // boost LG stun chance a little
			if ((float)((int)self->cu_customflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// cu_d = cu_damage;
				cu_d = cu_damage;
				// else
				// cu_d = cu_max(0, cu_damage - 30);
			}
			else
			{
				cu_d = qc::cu_max (0.0f, cu_damage - 30.0f);
				// if (cu_d <= 0)
			}
			if (cu_d <= 0.0f)
			{
				// return;
				return;
			}
			// if (cu_d < random() * 400)
			t0 = qbi::random () * 400.0f;
			if (cu_d < t0)
			{
				// return;
				return;
			}
			// sound (self, cu_CHAN_VOICE, "boss1/pain.wav", 1, cu_ATTN_NORM);
		}
	}
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_pain_wav, 1.0f, G->TRUE_);
	// cu_d = floor(3 * self.health / self.max_health);
	cu_d = qbi::floor ((3.0f * self->health) / self->max_health);
	// if (cu_d >= 2)
	if (cu_d >= 2.0f)
	{
		// cu_boss_shocka1();
		game::playFrame (G->cu_boss_shocka1);
		// else if (cu_d == 1)
	}
	else if (cu_d == 1.0f)
	{
		// cu_boss_shockb1();
		game::playFrame (G->cu_boss_shockb1);
		// else if (cu_d == 0)
	}
	else if (cu_d == 0.0f)
	{
		// cu_boss_shockc1();
		game::playFrame (G->cu_boss_shockc1);
	}
	// self.cu_pain_finished = time + 1 + random() + random() * 2;
	t0 = G->time + 1.0f;
	t0 = t0 + qbi::random ();
	t1 = qbi::random () * 2.0f;
	t0 = t0 + t1;
	self.set (&qfields::cu_pain_finished, t0);
	// }
}

// copper/cu_m_boss.qc:331
void cu_boss_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_boss_awake);
	int t0;
	// self.cu_type = "boss"; // so nobody gets mad at us
	self.set (&qfields::cu_type, qstr::boss);
	// self.classname = "monster_boss"; // map hack back compat
	self.set (&qfields::classname, qstr::monster_boss);
	// self.solid = cu_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/boss.mdl");
	bi::setmodel (self, qstr::progs_boss_mdl);
	// setsize (self, '-128 -128 -24', '128 128 256');
	bi::setsize (self, glm::vec3 (-128.0f, -128.0f, -24.0f), glm::vec3 (128.0f, 128.0f, 256.0f));
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.takedamage = cu_DAMAGE_AIM;
		self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// self.flags |= cu_FL_MONSTER;
		self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
		// self.health = cu_zeroconvertdefault(self.health, 1000);
		self.set (&qfields::health, qc::cu_zeroconvertdefault (self->health, 1000.0f));
		// self.max_health = self.health;
		self.set (&qfields::max_health, self->health);
		// else
		// self.takedamage = cu_DAMAGE_NO;
	}
	else
	{
		self.set (&qfields::takedamage, 0.0f);
		// if (cu_skill == 0)
		if (G->cu_skill == 0.0f)
		{
			// self.health = 1;
			self.set (&qfields::health, 1.0f);
			// else
			// self.health = 3;
		}
		else
		{
			self.set (&qfields::health, 3.0f);
			// self.max_health = self.health + self.armorvalue; // for hacked takedamage cthons
		}
	}
	t0 = QI (self->health + self->armorvalue);
	self.set (&qfields::max_health, QF (t0));
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// if (self.enemy.classname != "player")
	if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
	{
		// self.enemy = cu_get_closest_client(); // just get mad at player1 for now
		self.set (&qfields::enemy, qc::cu_get_closest_client (self));
	}
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// self.yaw_speed = 20;
	self.set (&qfields::yaw_speed, 20.0f);
	// cu_boss_rise1 ();
	game::playFrame (G->cu_boss_rise1, self);
	// }
}

/*cu:QUAKED monster_boss (1 0 0) (-128 -128 -24) (128 128 256) SHOOTABLE
Ch'thon. Throws lava bombs until electrocuted to death.
The more health he's lost, and the higher the skill level the player is on, the more accurately he leads his shots.
The E1M7 boss fight requires an event_lightning.

If 'SHOOTABLE' is set, he'll bleed when shot, and die the old-fashioned way when shot enough. Can even be telefragged. 'Health' defaults to 1000.
*/
// copper/cu_m_boss.qc:395
void cu_monster_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_boss);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// cu_precache_model_safe ("progs/boss.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_boss_mdl);
	// cu_precache_model_safe ("progs/lavaball.mdl");
	qc::cu_precache_model_safe (self, qstr::progs_lavaball_mdl);
	// cu_precache_sound_safe ("weapons/rocket1i.wav");
	qc::cu_precache_sound_safe (qstr::weapons_rocket1i_wav);
	// cu_precache_sound_safe ("weapons/lavabal1.wav");
	qc::cu_precache_sound_safe (qstr::weapons_lavabal1_wav);
	// cu_precache_sound_safe ("weapons/lavabal2.wav");
	qc::cu_precache_sound_safe (qstr::weapons_lavabal2_wav);
	// cu_precache_sound_safe ("weapons/lavabal3.wav");
	qc::cu_precache_sound_safe (qstr::weapons_lavabal3_wav);
	// cu_precache_sound_safe ("weapons/lavabal4.wav");
	qc::cu_precache_sound_safe (qstr::weapons_lavabal4_wav);
	// cu_precache_sound_safe ("boss1/out1.wav");
	qc::cu_precache_sound_safe (qstr::boss1_out1_wav);
	// cu_precache_sound_safe ("boss1/sight1.wav");
	qc::cu_precache_sound_safe (qstr::boss1_sight1_wav);
	// cu_precache_sound_safe ("misc/power.wav");
	qc::cu_precache_sound_safe (qstr::misc_power_wav);
	// cu_precache_sound_safe ("boss1/throw.wav");
	qc::cu_precache_sound_safe (qstr::boss1_throw_wav);
	// cu_precache_sound_safe ("boss1/pain.wav");
	qc::cu_precache_sound_safe (qstr::boss1_pain_wav);
	// cu_precache_sound_safe ("boss1/death.wav");
	qc::cu_precache_sound_safe (qstr::boss1_death_wav);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (self->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was owned by Chthon";
		self.set (&qfields::deathtype, qstr::was_owned_by_chthon);
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.cu_type = "boss"; // so nobody gets mad at us
	self.set (&qfields::cu_type, qstr::boss);
	// self.use = cu_boss_awake;
	self.set (&qfields::use, G->cu_boss_awake);
	// self.cu_th_pain = cu_boss_pain;
	self.set (&qfields::cu_th_pain, G->cu_boss_pain);
	// self.cu_th_die = cu_boss_death1;
	self.set (&qfields::cu_th_die, G->cu_boss_death1);
	// self.cu_th_run = cu_boss_missile1;
	self.set (&qfields::cu_th_run, G->cu_boss_missile1);
	// self.cu_th_stand = cu_boss_missile1;
	self.set (&qfields::cu_th_stand, G->cu_boss_missile1);
	// self.cu_th_walk = cu_boss_missile1;
	self.set (&qfields::cu_th_walk, G->cu_boss_missile1);
	// if (cvar("nomonsters") != 0)
	t0 = bi::cvar (qstr::nomonsters) != 0.0f;
	if (QI (t0))
	{
		// self.cu_lifetime_finished = -1;
		self.set (&qfields::cu_lifetime_finished, -1.0f);
	}
	// }
}

// copper/cu_m_boss.qc:438
void cu_lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lightning_fire);
	const Ent self = game::self ();
	int cu_le1, cu_le2;
	glm::vec3 cu_p1, cu_p2, v0;
	// cu_le1 = self.cu_buddy;
	cu_le1 = self->cu_buddy.ofs ();
	// cu_le2 = cu_le1.cu_buddy;
	cu_le2 = E (cu_le1)->cu_buddy.ofs ();
	// if (time >= self.cu_attack_finished)
	if (G->time >= self->cu_attack_finished)
	{
		// cu_activator = self.enemy;
		G->cu_activator = self->enemy;
		// cu_SUB_CallAsSelf(cu_door_go_down, cu_le1);
		qc::cu_SUB_CallAsSelf (G->cu_door_go_down, Ent (cu_le1));
		// cu_SUB_CallAsSelf(cu_door_go_down, cu_le2);
		qc::cu_SUB_CallAsSelf (G->cu_door_go_down, Ent (cu_le2));
		// return;
		return;
	}
	// cu_p1 = (cu_le1.mins + cu_le1.maxs) * 0.5;
	cu_p1 = (E (cu_le1)->mins + E (cu_le1)->maxs) * 0.5f;
	// cu_p1_z = cu_le1.absmin_z - 8;
	cu_p1.z = E (cu_le1)->absmin.z - 8.0f;
	// cu_p2 = (cu_le2.mins + cu_le2.maxs) * 0.5;
	cu_p2 = (E (cu_le2)->mins + E (cu_le2)->maxs) * 0.5f;
	// cu_p2_z = cu_le2.absmin_z - 8;
	cu_p2.z = E (cu_le2)->absmin.z - 8.0f;
	// cu_p2 = cu_p2 - normalize(cu_p2-cu_p1)*100;
	v0 = qbi::normalize (cu_p2 - cu_p1) * 100.0f;
	cu_p2 = cu_p2 - v0;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = cu_lightning_fire;
	self.set (&qfields::think, G->cu_lightning_fire);
	// WriteByte (cu_MSG_ALL, cu_SVC_TEMPENTITY);
	qc::WriteByte (to::everyone (), G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_ALL, cu_TE_LIGHTNING3);
	qc::WriteByte (to::everyone (), G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity (cu_MSG_ALL, world); WriteByte (cu_MSG_ALL, 0);
	qc::WriteEntity (to::everyone (), G->world);
	qc::WriteByte (to::everyone (), 0.0f);
	// WriteCoord (cu_MSG_ALL, cu_p1_x);
	qc::WriteCoord (to::everyone (), cu_p1.x);
	// WriteCoord (cu_MSG_ALL, cu_p1_y);
	qc::WriteCoord (to::everyone (), cu_p1.y);
	// WriteCoord (cu_MSG_ALL, cu_p1_z);
	qc::WriteCoord (to::everyone (), cu_p1.z);
	// WriteCoord (cu_MSG_ALL, cu_p2_x);
	qc::WriteCoord (to::everyone (), cu_p2.x);
	// WriteCoord (cu_MSG_ALL, cu_p2_y);
	qc::WriteCoord (to::everyone (), cu_p2.y);
	// WriteCoord (cu_MSG_ALL, cu_p2_z);
	qc::WriteCoord (to::everyone (), cu_p2.z);
	// }
}

// copper/cu_m_boss.qc:477
void cu_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lightning_use);
	float t0, t1;
	int cu_le1, cu_le2;
	// if (self.cu_attack_finished >= time + 1)
	if (E (G->self)->cu_attack_finished >= (G->time + 1.0f))
	{
		// return;
		return;
	}
	// cu_le1 = find( world, target, "lightning");
	cu_le1 = bi::find (G->world, fld::target, qstr::lightning).ofs ();
	// cu_le2 = find( cu_le1, target, "lightning");
	cu_le2 = bi::find (Ent (cu_le1), fld::target, qstr::lightning).ofs ();
	// if (!cu_le1 || !cu_le2)
	if (QCPP_ENOT (cu_le1) || QCPP_ENOT (cu_le2))
	{
		// dprint ("missing lightning targets\n");
		bi::dprint (qstr::missing_lightning_targets_nl);
		// return;
		return;
	}
	// self.cu_buddy = cu_le1;
	game::self ().set (&qfields::cu_buddy, Ent (cu_le1));
	// cu_le1.cu_buddy = cu_le2;
	Ent (cu_le1).set (&qfields::cu_buddy, Ent (cu_le2));
	// if ((cu_le1.state != cu_le2.state) ||
	t1 = E (cu_le2)->state;
	t0 = E (cu_le1)->state != t1;
	if (!QI (t0))
	{
		// (cu_le1.state != cu_STATE_TOP && cu_le1.state != cu_STATE_BOTTOM) ||
		t1 = E (cu_le1)->state != G->cVR_OffHand && E (cu_le1)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (cu_le2.state != cu_STATE_TOP && cu_le2.state != cu_STATE_BOTTOM) )
		t1 = E (cu_le2)->state != G->cVR_OffHand && E (cu_le2)->state != G->TRUE_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// cu_le1.nextthink = -1;
	Ent (cu_le1).set (&qfields::nextthink, -1.0f);
	// cu_le2.nextthink = -1;
	Ent (cu_le2).set (&qfields::nextthink, -1.0f);
	// self.cu_attack_finished = time + 1;
	t1 = QF (QCPP_ADDRESS (G->self, fld::cu_attack_finished, 822747));
	QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
	// self.enemy = cu_activator;
	game::self ().set (&qfields::enemy, G->cu_activator);
	// sound (self, cu_CHAN_VOICE, "misc/power.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// cu_lightning_fire ();
	qc::cu_lightning_fire ();
	// if (cu_le1.state == cu_STATE_TOP && cu_le2.state == cu_STATE_TOP)
	if (E (cu_le1)->state == G->cVR_OffHand && E (cu_le2)->state == G->cVR_OffHand)
	{
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets ();
	}
	// self = find (world, classname, "monster_boss");
	G->self = Ent (bi::find (G->world, fld::classname, qstr::monster_boss).ofs ());
	// if (!self)
	if (!G->self)
	{
		// return;
		return;
	}
	// if (cu_le1.state == cu_STATE_TOP && self.health > 0)
	if (E (cu_le1)->state == G->cVR_OffHand && E (G->self)->health > 0.0f)
	{
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
		// cu_boss_pain(cu_activator, 1);
		qc::cu_boss_pain (game::self (), G->cu_activator, 1.0f);
	}
	// }
}

/*cu:QUAKED event_lightning (0 1 1) (-16 -16 -16) (16 16 16)
Just for boss level. Fires targets on a successful zap.
*/
// copper/cu_m_boss.qc:535
void cu_event_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_event_lightning);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound ("misc/power.wav");   //lightning for boss
	bi::precache_sound (qstr::misc_power_wav);
	// self.use = cu_lightning_use;
	self.set (&qfields::use, G->cu_lightning_use);
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_boss[] = {
	// copper/cu_m_boss.qc:41
	{fnum::cu_boss_rise1, 0, fnum::cu_boss_rise2, cu_boss_rise1_act}, // $rise1
	{fnum::cu_boss_rise2, 1, fnum::cu_boss_rise3, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss1_sight1_wav, 1.0f, G->TRUE_); }}, // $rise2
	{fnum::cu_boss_rise3, 2, fnum::cu_boss_rise4}, // $rise3
	{fnum::cu_boss_rise4, 3, fnum::cu_boss_rise5}, // $rise4
	{fnum::cu_boss_rise5, 4, fnum::cu_boss_rise6}, // $rise5
	{fnum::cu_boss_rise6, 5, fnum::cu_boss_rise7}, // $rise6
	{fnum::cu_boss_rise7, 6, fnum::cu_boss_rise8}, // $rise7
	{fnum::cu_boss_rise8, 7, fnum::cu_boss_rise9}, // $rise8
	{fnum::cu_boss_rise9, 8, fnum::cu_boss_rise10}, // $rise9
	{fnum::cu_boss_rise10, 9, fnum::cu_boss_rise11}, // $rise10
	{fnum::cu_boss_rise11, 10, fnum::cu_boss_rise12}, // $rise11
	{fnum::cu_boss_rise12, 11, fnum::cu_boss_rise13}, // $rise12
	{fnum::cu_boss_rise13, 12, fnum::cu_boss_rise14}, // $rise13
	{fnum::cu_boss_rise14, 13, fnum::cu_boss_rise15}, // $rise14
	{fnum::cu_boss_rise15, 14, fnum::cu_boss_rise16}, // $rise15
	{fnum::cu_boss_rise16, 15, fnum::cu_boss_rise17}, // $rise16
	{fnum::cu_boss_rise17, 16, fnum::cu_boss_missile1, [] (Ent self) { self.set (&qfields::cu_pain_finished, 0.0f); }}, // $rise17

	// copper/cu_m_boss.qc:65
	{fnum::cu_boss_idle1, 17, fnum::cu_boss_idle2, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk1
	{fnum::cu_boss_idle2, 18, fnum::cu_boss_idle3, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk2
	{fnum::cu_boss_idle3, 19, fnum::cu_boss_idle4, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk3
	{fnum::cu_boss_idle4, 20, fnum::cu_boss_idle5, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk4
	{fnum::cu_boss_idle5, 21, fnum::cu_boss_idle6, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk5
	{fnum::cu_boss_idle6, 22, fnum::cu_boss_idle7, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk6
	{fnum::cu_boss_idle7, 23, fnum::cu_boss_idle8, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk7
	{fnum::cu_boss_idle8, 24, fnum::cu_boss_idle9, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk8
	{fnum::cu_boss_idle9, 25, fnum::cu_boss_idle10, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk9
	{fnum::cu_boss_idle10, 26, fnum::cu_boss_idle11, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk10
	{fnum::cu_boss_idle11, 27, fnum::cu_boss_idle12, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk11
	{fnum::cu_boss_idle12, 28, fnum::cu_boss_idle13, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk12
	{fnum::cu_boss_idle13, 29, fnum::cu_boss_idle14, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk13
	{fnum::cu_boss_idle14, 30, fnum::cu_boss_idle15, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk14
	{fnum::cu_boss_idle15, 31, fnum::cu_boss_idle16, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk15
	{fnum::cu_boss_idle16, 32, fnum::cu_boss_idle17, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk16
	{fnum::cu_boss_idle17, 33, fnum::cu_boss_idle18, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk17
	{fnum::cu_boss_idle18, 34, fnum::cu_boss_idle19, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk18
	{fnum::cu_boss_idle19, 35, fnum::cu_boss_idle20, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk19
	{fnum::cu_boss_idle20, 36, fnum::cu_boss_idle21, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk20
	{fnum::cu_boss_idle21, 37, fnum::cu_boss_idle22, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk21
	{fnum::cu_boss_idle22, 38, fnum::cu_boss_idle23, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk22
	{fnum::cu_boss_idle23, 39, fnum::cu_boss_idle24, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk23
	{fnum::cu_boss_idle24, 40, fnum::cu_boss_idle25, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk24
	{fnum::cu_boss_idle25, 41, fnum::cu_boss_idle26, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk25
	{fnum::cu_boss_idle26, 42, fnum::cu_boss_idle27, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk26
	{fnum::cu_boss_idle27, 43, fnum::cu_boss_idle28, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk27
	{fnum::cu_boss_idle28, 44, fnum::cu_boss_idle29, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk28
	{fnum::cu_boss_idle29, 45, fnum::cu_boss_idle30, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk29
	{fnum::cu_boss_idle30, 46, fnum::cu_boss_idle31, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk30
	{fnum::cu_boss_idle31, 47, fnum::cu_boss_idle1, [] (Ent self) { qc::cu_ai_face (self); }}, // $walk31

	// copper/cu_m_boss.qc:97
	{fnum::cu_boss_missile1, 57, fnum::cu_boss_missile2, cu_boss_missile1_act}, // $attack1
	{fnum::cu_boss_missile2, 58, fnum::cu_boss_missile3, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack2
	{fnum::cu_boss_missile3, 59, fnum::cu_boss_missile4, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack3
	{fnum::cu_boss_missile4, 60, fnum::cu_boss_missile5, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack4
	{fnum::cu_boss_missile5, 61, fnum::cu_boss_missile6, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack5
	{fnum::cu_boss_missile6, 62, fnum::cu_boss_missile7, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack6
	{fnum::cu_boss_missile7, 63, fnum::cu_boss_missile8, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack7
	{fnum::cu_boss_missile8, 64, fnum::cu_boss_missile9, [] (Ent self) { qc::cu_boss_missile (self, glm::vec3 (100.0f, -100.0f, 200.0f)); }}, // $attack8
	{fnum::cu_boss_missile9, 65, fnum::cu_boss_missile10, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack9
	{fnum::cu_boss_missile10, 66, fnum::cu_boss_missile11, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack10
	{fnum::cu_boss_missile11, 67, fnum::cu_boss_missile12, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack11
	{fnum::cu_boss_missile12, 68, fnum::cu_boss_missile13, cu_boss_missile12_act}, // $attack12
	{fnum::cu_boss_missile13, 69, fnum::cu_boss_missile14, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack13
	{fnum::cu_boss_missile14, 70, fnum::cu_boss_missile15, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack14
	{fnum::cu_boss_missile15, 71, fnum::cu_boss_missile16, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack15
	{fnum::cu_boss_missile16, 72, fnum::cu_boss_missile17, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack16
	{fnum::cu_boss_missile17, 73, fnum::cu_boss_missile18, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack17
	{fnum::cu_boss_missile18, 74, fnum::cu_boss_missile19, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack18
	{fnum::cu_boss_missile19, 75, fnum::cu_boss_missile20, [] (Ent self) { qc::cu_boss_missile (self, glm::vec3 (100.0f, 100.0f, 200.0f)); }}, // $attack19
	{fnum::cu_boss_missile20, 76, fnum::cu_boss_missile21, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack20
	{fnum::cu_boss_missile21, 77, fnum::cu_boss_missile22, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack21
	{fnum::cu_boss_missile22, 78, fnum::cu_boss_missile23, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack22
	{fnum::cu_boss_missile23, 79, fnum::cu_boss_missile1, [] (Ent self) { qc::cu_ai_face (self); }}, // $attack23

	// copper/cu_m_boss.qc:134
	{fnum::cu_boss_shocka1, 80, fnum::cu_boss_shocka2}, // $shocka1
	{fnum::cu_boss_shocka2, 81, fnum::cu_boss_shocka3}, // $shocka2
	{fnum::cu_boss_shocka3, 82, fnum::cu_boss_shocka4}, // $shocka3
	{fnum::cu_boss_shocka4, 83, fnum::cu_boss_shocka5}, // $shocka4
	{fnum::cu_boss_shocka5, 84, fnum::cu_boss_shocka6}, // $shocka5
	{fnum::cu_boss_shocka6, 85, fnum::cu_boss_shocka7}, // $shocka6
	{fnum::cu_boss_shocka7, 86, fnum::cu_boss_shocka8}, // $shocka7
	{fnum::cu_boss_shocka8, 87, fnum::cu_boss_shocka9}, // $shocka8
	{fnum::cu_boss_shocka9, 88, fnum::cu_boss_shocka10}, // $shocka9
	{fnum::cu_boss_shocka10, 89, fnum::cu_boss_missile1, [] (Ent self) { qc::cu_ReprioritizeEnemy (self); }}, // $shocka10

	// copper/cu_m_boss.qc:145
	{fnum::cu_boss_shockb1, 90, fnum::cu_boss_shockb2}, // $shockb1
	{fnum::cu_boss_shockb2, 91, fnum::cu_boss_shockb3}, // $shockb2
	{fnum::cu_boss_shockb3, 92, fnum::cu_boss_shockb4}, // $shockb3
	{fnum::cu_boss_shockb4, 93, fnum::cu_boss_shockb5}, // $shockb4
	{fnum::cu_boss_shockb5, 94, fnum::cu_boss_shockb6}, // $shockb5
	{fnum::cu_boss_shockb6, 95, fnum::cu_boss_shockb7}, // $shockb6
	{fnum::cu_boss_shockb7, 90, fnum::cu_boss_shockb8}, // $shockb1
	{fnum::cu_boss_shockb8, 91, fnum::cu_boss_shockb9}, // $shockb2
	{fnum::cu_boss_shockb9, 92, fnum::cu_boss_shockb10}, // $shockb3
	{fnum::cu_boss_shockb10, 93, fnum::cu_boss_missile1, [] (Ent self) { qc::cu_ReprioritizeEnemy (self); }}, // $shockb4

	// copper/cu_m_boss.qc:156
	{fnum::cu_boss_shockc1, 96, fnum::cu_boss_shockc2}, // $shockc1
	{fnum::cu_boss_shockc2, 97, fnum::cu_boss_shockc3}, // $shockc2
	{fnum::cu_boss_shockc3, 98, fnum::cu_boss_shockc4}, // $shockc3
	{fnum::cu_boss_shockc4, 99, fnum::cu_boss_shockc5}, // $shockc4
	{fnum::cu_boss_shockc5, 100, fnum::cu_boss_shockc6}, // $shockc5
	{fnum::cu_boss_shockc6, 101, fnum::cu_boss_shockc7}, // $shockc6
	{fnum::cu_boss_shockc7, 102, fnum::cu_boss_shockc8}, // $shockc7
	{fnum::cu_boss_shockc8, 103, fnum::cu_boss_shockc9}, // $shockc8
	{fnum::cu_boss_shockc9, 104, fnum::cu_boss_shockc10}, // $shockc9
	{fnum::cu_boss_shockc10, 105, fnum::cu_boss_death1, cu_boss_shockc10_act}, // $shockc10

	// copper/cu_m_boss.qc:170
	{fnum::cu_boss_death1, 48, fnum::cu_boss_death2, cu_boss_death1_act}, // $death1
	{fnum::cu_boss_death2, 49, fnum::cu_boss_death3}, // $death2
	{fnum::cu_boss_death3, 50, fnum::cu_boss_death4}, // $death3
	{fnum::cu_boss_death4, 51, fnum::cu_boss_death5}, // $death4
	{fnum::cu_boss_death5, 52, fnum::cu_boss_death6}, // $death5
	{fnum::cu_boss_death6, 53, fnum::cu_boss_death7}, // $death6
	{fnum::cu_boss_death7, 54, fnum::cu_boss_death8}, // $death7
	{fnum::cu_boss_death8, 55, fnum::cu_boss_death9}, // $death8
	{fnum::cu_boss_death9, 56, fnum::cu_boss_death10, cu_boss_death9_act}, // $death9
	{fnum::cu_boss_death10, 56, fnum::cu_boss_death10, cu_boss_death10_act}, // $death9
};
// clang-format on
extern const game::FrameTable cu_m_boss_frames {frames_cu_m_boss, (int)Q_COUNTOF (frames_cu_m_boss)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_boss_missile_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_boss_missile_touch ();
	QCPP_DONEG ();
}
void cu_boss_lavahiss ()
{
	float* const qg = qcvm->globals;
	qc::cu_boss_lavahiss (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_boss_missile_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_boss_missile_think (game::self ());
	QCPP_DONEG ();
}
void cu_boss_missile ()
{
	float* const qg = qcvm->globals;
	qc::cu_boss_missile (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_boss_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_boss_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_boss_awake ()
{
	float* const qg = qcvm->globals;
	qc::cu_boss_awake (game::self ());
	QCPP_DONEG ();
}
void cu_monster_boss ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_boss (game::self ());
	QCPP_DONEG ();
}
void cu_lightning_fire ()
{
	float* const qg = qcvm->globals;
	qc::cu_lightning_fire ();
	QCPP_DONEG ();
}
void cu_lightning_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_lightning_use ();
	QCPP_DONEG ();
}
void cu_event_lightning ()
{
	float* const qg = qcvm->globals;
	qc::cu_event_lightning (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
