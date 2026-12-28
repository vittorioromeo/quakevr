// rogue_morph.cpp -- the game code of QuakeC's rogue_morph.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_morph.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/rogue_s.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_morph.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int morph_stand1 = 7547;
constexpr int morph_walk1 = 7548;
constexpr int morph_walk2 = 7549;
constexpr int morph_walk3 = 7550;
constexpr int morph_walk4 = 7551;
constexpr int morph_walk5 = 7552;
constexpr int morph_walk6 = 7553;
constexpr int morph_walk7 = 7554;
constexpr int morph_walk8 = 7555;
constexpr int morph_walk9 = 7556;
constexpr int morph_walk10 = 7557;
constexpr int morph_walk11 = 7558;
constexpr int morph_walk12 = 7559;
constexpr int morph_walk13 = 7560;
constexpr int morph_run1 = 7561;
constexpr int morph_run2 = 7562;
constexpr int morph_run3 = 7563;
constexpr int morph_run4 = 7564;
constexpr int morph_run5 = 7565;
constexpr int morph_run6 = 7566;
constexpr int morph_run7 = 7567;
constexpr int morph_run8 = 7568;
constexpr int morph_run9 = 7569;
constexpr int morph_run10 = 7570;
constexpr int morph_run11 = 7571;
constexpr int morph_mface = 7572;
constexpr int morph_stab2 = 7573;
constexpr int morph_attack01 = 7574;
constexpr int morph_attack02 = 7575;
constexpr int morph_attack03 = 7576;
constexpr int morph_attack04 = 7577;
constexpr int morph_attack05 = 7578;
constexpr int morph_attack06 = 7579;
constexpr int morph_attack07 = 7580;
constexpr int morph_attack08 = 7581;
constexpr int morph_attack09 = 7582;
constexpr int morph_attack10 = 7583;
constexpr int morph_attack11 = 7584;
constexpr int morph_attack12 = 7585;
constexpr int morph_bigattack01 = 7586;
constexpr int morph_bigattack02 = 7587;
constexpr int morph_bigattack03 = 7588;
constexpr int morph_bigattack04 = 7589;
constexpr int morph_bigattack05 = 7590;
constexpr int morph_bigattack06 = 7591;
constexpr int morph_bigattack07 = 7592;
constexpr int morph_bigattack08 = 7593;
constexpr int morph_bigattack09 = 7594;
constexpr int morph_bigattack10 = 7595;
constexpr int morph_bigattack11 = 7596;
constexpr int morph_bigattack12 = 7597;
constexpr int morph_bigattack13 = 7598;
constexpr int morph_bigattack14 = 7599;
constexpr int morph_bigattack15 = 7600;
constexpr int morph_bigattack16 = 7601;
constexpr int morph_bigattack17 = 7602;
constexpr int morph_smack = 7603;
constexpr int morph_knockback01 = 7604;
constexpr int morph_knockback02 = 7605;
constexpr int morph_knockback03 = 7606;
constexpr int morph_knockback04 = 7607;
constexpr int morph_knockback05 = 7608;
constexpr int morph_knockback06 = 7609;
constexpr int morph_knockback07 = 7610;
constexpr int morph_knockback08 = 7611;
constexpr int morph_knockback09 = 7612;
constexpr int morph_knockback10 = 7613;
constexpr int morph_knockback11 = 7614;
constexpr int morph_knockback12 = 7615;
constexpr int morph_attack = 7616;
constexpr int morph_fire = 7617;
constexpr int morph_fire1 = 7618;
constexpr int morph_fire2 = 7619;
constexpr int morph_fire3 = 7620;
constexpr int morph_fire4 = 7621;
constexpr int morph_fire5 = 7622;
constexpr int morph_fire6 = 7623;
constexpr int morph_fire7 = 7624;
constexpr int morph_fire8 = 7625;
constexpr int morph_fire9 = 7626;
constexpr int morph_painA1 = 7627;
constexpr int morph_painA2 = 7628;
constexpr int morph_painA3 = 7629;
constexpr int morph_painA4 = 7630;
constexpr int morph_painA5 = 7631;
constexpr int morph_painA6 = 7632;
constexpr int morph_painA7 = 7633;
constexpr int morph_painA8 = 7634;
constexpr int morph_painA9 = 7635;
constexpr int morph_painA10 = 7636;
constexpr int morph_painB1 = 7637;
constexpr int morph_painB2 = 7638;
constexpr int morph_painB3 = 7639;
constexpr int morph_painB4 = 7640;
constexpr int morph_painB5 = 7641;
constexpr int morph_painB6 = 7642;
constexpr int morph_painB7 = 7643;
constexpr int morph_pain = 7644;
constexpr int morph_die1 = 7645;
constexpr int morph_die2 = 7646;
constexpr int morph_die3 = 7647;
constexpr int morph_die4 = 7648;
constexpr int morph_die5 = 7649;
constexpr int morph_die6 = 7650;
constexpr int morph_die7 = 7651;
constexpr int morph_die8 = 7652;
constexpr int morph_die9 = 7653;
constexpr int morph_die10 = 7654;
constexpr int morph_die11 = 7655;
constexpr int morph_die12 = 7656;
constexpr int morph_die13 = 7657;
constexpr int morph_die14 = 7658;
constexpr int morph_die15 = 7659;
constexpr int morph_die16 = 7660;
constexpr int morph_die17 = 7661;
constexpr int morph_die18 = 7662;
constexpr int morph_die19 = 7663;
constexpr int morph_die20 = 7664;
constexpr int morph_die21 = 7665;
constexpr int morph_die = 7666;
constexpr int morph_wake1 = 7667;
constexpr int morph_wake2 = 7668;
constexpr int morph_wake3 = 7669;
constexpr int morph_wake4 = 7670;
constexpr int morph_wake5 = 7671;
constexpr int morph_wake6 = 7672;
constexpr int morph_wake7 = 7673;
constexpr int morph_wake8 = 7674;
constexpr int morph_wake9 = 7675;
constexpr int morph_wake10 = 7676;
constexpr int morph_wake11 = 7677;
constexpr int morph_wake12 = 7678;
constexpr int morph_wake13 = 7679;
constexpr int morph_wake14 = 7680;
constexpr int morph_wake15 = 7681;
constexpr int morph_wake16 = 7682;
constexpr int morph_wake17 = 7683;
constexpr int morph_wake18 = 7684;
constexpr int morph_wake20 = 7685;
constexpr int morph_wake21 = 7686;
constexpr int morph_wake22 = 7687;
constexpr int morph_wake23 = 7688;
constexpr int morph_wake24 = 7689;
constexpr int morph_wake25 = 7690;
constexpr int morph_wake26 = 7691;
constexpr int morph_wake27 = 7692;
constexpr int morph_wake28 = 7693;
constexpr int morph_wake29 = 7694;
constexpr int morph_wake30 = 7695;
constexpr int morph_wake31 = 7696;
constexpr int morph_setup = 7697;
constexpr int morph_wake = 7698;
constexpr int morph_use = 7699;
constexpr int morph_teleport = 7700;
constexpr int monster_morph = 7701;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm guard_death_wav {62409}; // "guard/death.wav"
constexpr game::StrImm guard_pain1_wav {62408}; // "guard/pain1.wav"
constexpr game::StrImm guard_see1_wav {62410}; // "guard/see1.wav"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm monster_morph_no_skin_selection {62417}; // "monster_morph: no skin selection!"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_morph_az_mdl {62411}; // "progs/morph_az.mdl"
constexpr game::StrImm progs_morph_eg_mdl {56456}; // "progs/morph_eg.mdl"
constexpr game::StrImm progs_morph_gr_mdl {62412}; // "progs/morph_gr.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_enforcer_enfire_wav {62413}; // "sound/enforcer/enfire.wav"
constexpr game::StrImm sound_guard_death_wav {62414}; // "sound/guard/death.wav"
constexpr game::StrImm sound_guard_pain1_wav {62415}; // "sound/guard/pain1.wav"
constexpr game::StrImm sound_guard_see1_wav {62416}; // "sound/guard/see1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_morph.qc:108
void morph_mface (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_mface);
	// self.vr_melee_time = time;
	self.set (&qfields::vr_melee_time, G->time);
	// VR_MeleeArc_Face();
	qc::VR_MeleeArc_Face (self);
	// };
}

// rogue_morph.qc:114
void morph_stab2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_stab2);
	float dist, attackDamage;
	int t0;
	glm::vec3 org, dir, v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// morph_mface(); // QVR: (melee arc)
	qc::morph_mface (game::self ());
	// dir = self.enemy.origin - self.origin + self.enemy.view_ofs;
	v0 = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	dir = v0 + E (E (G->self)->enemy)->view_ofs;
	// dist = vlen(dir);
	dist = qbi::vlen (dir);
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// if(dist <= VR_MeleeReach(90))
	t0 = QI (dist <= qc::VR_MeleeReach (game::self (), 90.0f));
	if (t0)
	{
		// if(!VR_MeleeBlow(TRUE, FALSE, FALSE))
		t0 = QI (qc::VR_MeleeBlow (game::self (), G->TRUE_, G->cVR_OffHand, G->cVR_OffHand));
		if (!t0)
		{
			// return; // QVR: (melee arc: the stab misses beside or behind it; no lasers point-blank either)
			return;
		}
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound (G->self, G->TRUE_, qstr::enforcer_enfstop_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// attackDamage = (random() * 10) + 20;
		t0 = QI (qbi::random () * 10.0f);
		attackDamage = QF (t0) + 20.0f;
		// T_Damage(self.enemy, self, self, attackDamage);
		qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, attackDamage);
		// SpawnBlood (self.enemy.origin, v_forward * 150, 14);
		qc::SpawnBlood (E (E (G->self)->enemy)->origin, G->v_forward * 150.0f, 14.0f);
		// };
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// org = self.origin + v_forward * 80 + v_right * 4 + '0 0 4';
	v0 = E (G->self)->origin + (G->v_forward * 80.0f);
	org = (v0 + (G->v_right * 4.0f)) + glm::vec3 (0.0f, 0.0f, 4.0f);
	// LaunchLaser(org, dir);
	qc::LaunchLaser (game::self (), org, dir);
	// if(dist)
	if (dist != 0.0f)
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser (game::self (), org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser (game::self (), org, dir - (G->v_right * 0.0399999991f));
		// };
		return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser (game::self (), org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser (game::self (), org, dir - (G->v_right * 0.100000001f));
	// };
}

// rogue_morph.qc:194
void morph_smack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_smack);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// morph_mface(); // QVR: (melee arc)
	qc::morph_mface (game::self ());
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() * 10) + 10;
	t0 = QI (qbi::random () * 10.0f);
	ldmg = QF (t0) + 10.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// self.enemy.velocity = v_forward * 100 + '0 0 100';
	Ent (E (G->self)->enemy).set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3 (0.0f, 0.0f, 100.0f));
	// };
}

// rogue_morph.qc:231
void morph_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack);
	float attackChoice;
	// attackChoice = random();
	attackChoice = qbi::random ();
	// if(attackChoice < 0.50)
	if (attackChoice < 0.5f)
	{
		// morph_bigattack01();
		game::playFrame (G->morph_bigattack01);
		// };
		return;
	}
	// else if(attackChoice < 0.75)
	if (attackChoice < 0.75f)
	{
		// morph_attack01();
		game::playFrame (G->morph_attack01);
		// };
		return;
	}
	// morph_knockback01();
	game::playFrame (G->morph_knockback01);
	// };
}

// rogue_morph.qc:248
void morph_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire);
	float t0;
	glm::vec3 org, dir, v0;
	// if(VR_AimCone_Wait(morph_fire, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->morph_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ai_face();
	qc::ai_face (self);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// org = self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
	v0 = self->origin + (G->v_forward * 30.0f);
	org = (v0 + (G->v_right * 8.5f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin) ;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// LaunchLaser(org, dir);
	qc::LaunchLaser (self, org, dir);
	// if(vlen(VR_AI_Origin(self.enemy) - self.origin) > 400)
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	t0 = qbi::vlen (QV (OFS_RETURN) - self->origin) > 400.0f;
	if (QI (t0))
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser (self, org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser (self, org, dir - (G->v_right * 0.0399999991f));
		// };
		return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser (self, org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser (self, org, dir - (G->v_right * 0.100000001f));
	// };
}

// rogue_morph.qc:307
void morph_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_pain);
	float painChoice, t0;
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// if(random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// morph_teleport();
			qc::morph_teleport (self);
		}
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(random() > 0.25)
	t0 = qbi::random () > 0.25f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// painChoice = random();
	painChoice = qbi::random ();
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "guard/pain1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::guard_pain1_wav, 1.0f, G->TRUE_);
	// if(painChoice > 0.6)
	if (painChoice > 0.600000024f)
	{
		// self.think = morph_painB1;
		self.set (&qfields::think, G->morph_painB1);
		// else
		// self.think = morph_painA1;
	}
	else
	{
		self.set (&qfields::think, G->morph_painA1);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:364
void morph_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die);
	// sound(self, CHAN_VOICE, "guard/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::guard_death_wav, 1.0f, G->TRUE_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.think = morph_die1;
	self.set (&qfields::think, G->morph_die1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:375
static void morph_wake1_act (Ent self)
{
	QCPP_VM ();
	// void() morph_wake1 = [ $start01, morph_wake2 ]
	// sound(self, CHAN_VOICE, "guard/see1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::guard_see1_wav, 1.0f, G->TRUE_);
	// if(self.owner)
	if (self->owner)
	{
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// self.owner.childrenSpawned = self.owner.childrenSpawned + 1;
		self->owner.set (&qfields::childrenSpawned, E (self->owner)->childrenSpawned + 1.0f);
		// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
		qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
		// WriteLong (MSG_BROADCAST, total_monsters);
		qc::WriteLong (to::everyoneLossy (), G->total_monsters);
	}
	// };
}

// rogue_morph.qc:422
static void morph_wake31_act (Ent self)
{
	QCPP_VM ();
	// void() morph_wake31 = [ $start31, morph_stand1 ]
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.skin = self.skin - 1;
	self.set (&qfields::skin, self->skin - 1.0f);
	// if(self.owner)
	if (self->owner)
	{
		// self.think = morph_run1;
		self.set (&qfields::think, G->morph_run1);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// rogue_morph.qc:435
void morph_setup (Ent theMorph)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_setup);
	// theMorph.solid = SOLID_SLIDEBOX;
	theMorph.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// theMorph.movetype = MOVETYPE_STEP;
	theMorph.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// theMorph.takedamage = DAMAGE_NO;
	theMorph.set (&qfields::takedamage, 0.0f);
	// theMorph.flags = theMorph.flags | FL_MONSTER;
	theMorph.set (&qfields::flags, (float)((int)E (theMorph)->flags | (int)G->FL_MONSTER_));
	// theMorph.ideal_yaw = theMorph.angles * '0 1 0';
	theMorph.set (&qfields::ideal_yaw, qdot (E (theMorph)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!theMorph.yaw_speed)
	if (!QI (E (theMorph)->yaw_speed))
	{
		// theMorph.yaw_speed = 20;
		theMorph.set (&qfields::yaw_speed, 20.0f);
	}
	// theMorph.view_ofs = '0 0 25';
	theMorph.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// theMorph.frame = $start01;
	theMorph.set (&qfields::frame, 1.0f);
	// setmodel(theMorph, theMorph.model);
	bi::setmodel (theMorph, E (theMorph)->model);
	// setsize(theMorph, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (theMorph, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// theMorph.th_stand = morph_stand1;
	theMorph.set (&qfields::th_stand, G->morph_stand1);
	// theMorph.th_walk = morph_walk1;
	theMorph.set (&qfields::th_walk, G->morph_walk1);
	// theMorph.th_run = morph_run1;
	theMorph.set (&qfields::th_run, G->morph_run1);
	// theMorph.th_missile = morph_fire1;
	theMorph.set (&qfields::th_missile, G->morph_fire1);
	// theMorph.th_melee = morph_attack;
	theMorph.set (&qfields::th_melee, G->morph_attack);
	// theMorph.th_pain = morph_pain;
	theMorph.set (&qfields::th_pain, G->morph_pain);
	// theMorph.th_die = morph_die;
	theMorph.set (&qfields::th_die, G->morph_die);
	// if(theMorph.owner)
	if (E (theMorph)->owner)
	{
		// theMorph.effects = 0;
		theMorph.set (&qfields::effects, 0.0f);
		// theMorph.health = 200;
		theMorph.set (&qfields::health, 200.0f);
		// theMorph.spawnflags = theMorph.owner.spawnflags;
		theMorph.set (&qfields::spawnflags, E (E (theMorph)->owner)->spawnflags);
		// else
		// theMorph.effects = theMorph.effects | EF_DIMLIGHT;
	}
	else
	{
		theMorph.set (&qfields::effects, (float)((int)E (theMorph)->effects | (int)G->FL_CLIENT_));
		// theMorph.health = 2000;
		theMorph.set (&qfields::health, 2000.0f);
		// theMorph.skin = 2;
	}
	theMorph.set (&qfields::skin, 2.0f);
	// };
}

// rogue_morph.qc:476
void morph_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake);
	float t0;
	// if(isSpawnPointEmpty(self))
	t0 = qc::isSpawnPointEmpty (self) != 0.0f;
	if (QI (t0))
	{
		// morph_setup(self);
		qc::morph_setup (self);
		// self.think = morph_wake1;
		self.set (&qfields::think, G->morph_wake1);
		// else
		// self.think = morph_wake;
	}
	else
	{
		self.set (&qfields::think, G->morph_wake);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:491
void morph_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_use);
	// if(self.delay)
	if (self->delay != 0.0f)
	{
		// self.think = morph_wake;
		self.set (&qfields::think, G->morph_wake);
		// self.nextthink = time + self.delay;
		self.set (&qfields::nextthink, G->time + self->delay);
		// };
		return;
	}
	// self.think = morph_wake;
	self.set (&qfields::think, G->morph_wake);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:507
void morph_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_teleport);
	int theDest, theChild;
	// if(self.owner)
	if (self->owner)
	{
		// return;
		return;
	}
	// if(self.childrenSpawned > (1+skill))
	if (self->childrenSpawned > (1.0f + G->skill))
	{
		// return;
		return;
	}
	// theDest = overlord_find_dest3();
	theDest = qc::overlord_find_dest3 ().ofs ();
	// if(theDest == world)
	if (theDest == G->world.ofs ())
	{
		// return;
		return;
	}
	// theChild = spawn();
	theChild = bi::spawn ().ofs ();
	// theChild.model = self.model;
	Ent (theChild).set (&qfields::model, self->model);
	// theChild.angles = theDest.mangle;
	Ent (theChild).set (&qfields::angles, E (theDest)->mangle);
	// theChild.owner = self;
	Ent (theChild).set (&qfields::owner, self);
	// theChild.enemy = self.enemy;
	Ent (theChild).set (&qfields::enemy, self->enemy);
	// theChild.movetarget = self.movetarget;
	Ent (theChild).set (&qfields::movetarget, self->movetarget);
	// theChild.goalentity = self.goalentity;
	Ent (theChild).set (&qfields::goalentity, self->goalentity);
	// theChild.mangle = theDest.mangle;
	Ent (theChild).set (&qfields::mangle, E (theDest)->mangle);
	// theChild.classname = "monster_morph";
	Ent (theChild).set (&qfields::classname, qstr::monster_morph);
	// morph_setup (theChild);
	qc::morph_setup (Ent (theChild));
	// setorigin(theChild, theDest.origin);
	bi::setorigin (Ent (theChild), E (theDest)->origin);
	// droptofloor();
	bi::droptofloor ();
	// theChild.think = morph_wake1;
	Ent (theChild).set (&qfields::think, G->morph_wake1);
	// theChild.nextthink = time + 0.3;
	Ent (theChild).set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

/*QUAKED monster_morph (1 0 0) (-16 -16 -24) (16 16 32) Ambush Aztec Egyptian Greek
The morphing monster.

Select the look of the monster (Aztec,Greek,Egyptian).
If the monster has a targetname (triggered by something) he will rise up out of the floor when triggered.
*/
// rogue_morph.qc:545
void monster_morph (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_morph);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/laser.mdl", "progs/morph_az.mdl", "progs/morph_eg.mdl", "progs/morph_gr.mdl") && VR_Has4("sound/enforcer/enfire.wav", "s
	t0 = qc::VR_Has4 (qstr::progs_laser_mdl, qstr::progs_morph_az_mdl, qstr::progs_morph_eg_mdl, qstr::progs_morph_gr_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_enforcer_enfire_wav,
		                              qstr::sound_guard_death_wav,
		                              qstr::sound_guard_pain1_wav,
		                              qstr::sound_guard_see1_wav);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(self.spawnflags & MORPH_AZTEC)        // Aztec
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model("progs/morph_az.mdl");
		bi::precache_model (qstr::progs_morph_az_mdl);
		// self.model = "progs/morph_az.mdl";
		self.set (&qfields::model, qstr::progs_morph_az_mdl);
		// else if(self.spawnflags & MORPH_EGYPT)
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// precache_model("progs/morph_eg.mdl");
		bi::precache_model (qstr::progs_morph_eg_mdl);
		// self.model = "progs/morph_eg.mdl";
		self.set (&qfields::model, qstr::progs_morph_eg_mdl);
		// else if(self.spawnflags & MORPH_GREEK)    // greek
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// precache_model("progs/morph_gr.mdl");
		bi::precache_model (qstr::progs_morph_gr_mdl);
		// self.model = "progs/morph_gr.mdl";
		self.set (&qfields::model, qstr::progs_morph_gr_mdl);
		// else
		// objerror ("monster_morph: no skin selection!");
	}
	else
	{
		bi::objerror (qstr::monster_morph_no_skin_selection);
		// precache_model2("progs/laser.mdl");
	}
	bi::precache_model2 (qstr::progs_laser_mdl);
	// precache_sound2("enforcer/enfire.wav");
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	// precache_sound2("guard/death.wav");
	bi::precache_sound2 (qstr::guard_death_wav);
	// precache_sound2("guard/pain1.wav");
	bi::precache_sound2 (qstr::guard_pain1_wav);
	// precache_sound2("guard/see1.wav");
	bi::precache_sound2 (qstr::guard_see1_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if(self.targetname != NULLSTR)
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		// self.use = morph_use;
		self.set (&qfields::use, G->morph_use);
		// };
		return;
	}
	// morph_wake ();
	qc::morph_wake (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_morph[] = {
	// rogue_morph.qc:56
	{fnum::morph_stand1, 0, fnum::morph_stand1, [] (Ent) { qc::ai_stand (); }}, // $mfstand1

	// rogue_morph.qc:65
	{fnum::morph_walk1, 43, fnum::morph_walk2, [] (Ent) { qc::ai_walk (3.0f); }}, // $mfwlk01
	{fnum::morph_walk2, 44, fnum::morph_walk3, [] (Ent) { qc::ai_walk (2.0f); }}, // $mfwlk02
	{fnum::morph_walk3, 45, fnum::morph_walk4, [] (Ent) { qc::ai_walk (4.0f); }}, // $mfwlk03
	{fnum::morph_walk4, 46, fnum::morph_walk5, [] (Ent) { qc::ai_walk (5.0f); }}, // $mfwlk04
	{fnum::morph_walk5, 47, fnum::morph_walk6, [] (Ent) { qc::ai_walk (5.0f); }}, // $mfwlk05
	{fnum::morph_walk6, 48, fnum::morph_walk7, [] (Ent) { qc::ai_walk (4.0f); }}, // $mfwlk06
	{fnum::morph_walk7, 49, fnum::morph_walk8, [] (Ent) { qc::ai_walk (2.0f); }}, // $mfwlk07
	{fnum::morph_walk8, 50, fnum::morph_walk9, [] (Ent) { qc::ai_walk (3.0f); }}, // $mfwlk08
	{fnum::morph_walk9, 51, fnum::morph_walk10, [] (Ent) { qc::ai_walk (4.0f); }}, // $mfwlk09
	{fnum::morph_walk10, 52, fnum::morph_walk11, [] (Ent) { qc::ai_walk (5.0f); }}, // $mfwlk10
	{fnum::morph_walk11, 53, fnum::morph_walk12, [] (Ent) { qc::ai_walk (5.0f); }}, // $mfwlk11
	{fnum::morph_walk12, 54, fnum::morph_walk13, [] (Ent) { qc::ai_walk (4.0f); }}, // $mfwlk12
	{fnum::morph_walk13, 55, fnum::morph_walk1, [] (Ent) { qc::ai_walk (3.0f); }}, // $mfwlk13

	// rogue_morph.qc:85
	{fnum::morph_run1, 32, fnum::morph_run2, [] (Ent) { qc::ai_run (7.0f); }}, // $mfrun01
	{fnum::morph_run2, 33, fnum::morph_run3, [] (Ent) { qc::ai_run (11.0f); }}, // $mfrun02
	{fnum::morph_run3, 34, fnum::morph_run4, [] (Ent) { qc::ai_run (16.0f); }}, // $mfrun03
	{fnum::morph_run4, 35, fnum::morph_run5, [] (Ent) { qc::ai_run (16.0f); }}, // $mfrun04
	{fnum::morph_run5, 36, fnum::morph_run6, [] (Ent) { qc::ai_run (11.0f); }}, // $mfrun05
	{fnum::morph_run6, 37, fnum::morph_run7, [] (Ent) { qc::ai_run (7.0f); }}, // $mfrun06
	{fnum::morph_run7, 38, fnum::morph_run8, [] (Ent) { qc::ai_run (11.0f); }}, // $mfrun07
	{fnum::morph_run8, 39, fnum::morph_run9, [] (Ent) { qc::ai_run (15.0f); }}, // $mfrun08
	{fnum::morph_run9, 40, fnum::morph_run10, [] (Ent) { qc::ai_run (19.0f); }}, // $mfrun09
	{fnum::morph_run10, 41, fnum::morph_run11, [] (Ent) { qc::ai_run (15.0f); }}, // $mfrun10
	{fnum::morph_run11, 42, fnum::morph_run1, [] (Ent) { qc::ai_run (11.0f); }}, // $mfrun11

	// rogue_morph.qc:162
	{fnum::morph_attack01, 65, fnum::morph_attack02, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb01
	{fnum::morph_attack02, 66, fnum::morph_attack03, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb02
	{fnum::morph_attack03, 67, fnum::morph_attack04, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb03
	{fnum::morph_attack04, 68, fnum::morph_attack05, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb04
	{fnum::morph_attack05, 69, fnum::morph_attack06, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb05
	{fnum::morph_attack06, 70, fnum::morph_attack07, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb06
	{fnum::morph_attack07, 71, fnum::morph_attack08, [] (Ent) { qc::morph_stab2 (); }}, // $mfatb07
	{fnum::morph_attack08, 72, fnum::morph_attack09, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb08
	{fnum::morph_attack09, 73, fnum::morph_attack10, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb09
	{fnum::morph_attack10, 74, fnum::morph_attack11, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb10
	{fnum::morph_attack11, 75, fnum::morph_attack12, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb11
	{fnum::morph_attack12, 65, fnum::morph_run1, [] (Ent self) { qc::morph_mface (self); }}, // $mfatb01

	// rogue_morph.qc:175
	{fnum::morph_bigattack01, 76, fnum::morph_bigattack02, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc01
	{fnum::morph_bigattack02, 77, fnum::morph_bigattack03, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc02
	{fnum::morph_bigattack03, 78, fnum::morph_bigattack04, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc03
	{fnum::morph_bigattack04, 79, fnum::morph_bigattack05, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc04
	{fnum::morph_bigattack05, 80, fnum::morph_bigattack06, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc05
	{fnum::morph_bigattack06, 81, fnum::morph_bigattack07, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc06
	{fnum::morph_bigattack07, 82, fnum::morph_bigattack08, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc07
	{fnum::morph_bigattack08, 83, fnum::morph_bigattack09, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc08
	{fnum::morph_bigattack09, 84, fnum::morph_bigattack10, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc09
	{fnum::morph_bigattack10, 85, fnum::morph_bigattack11, [] (Ent) { qc::morph_stab2 (); }}, // $mfatc10
	{fnum::morph_bigattack11, 86, fnum::morph_bigattack12, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc11
	{fnum::morph_bigattack12, 87, fnum::morph_bigattack13, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc12
	{fnum::morph_bigattack13, 88, fnum::morph_bigattack14, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc13
	{fnum::morph_bigattack14, 89, fnum::morph_bigattack15, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc14
	{fnum::morph_bigattack15, 90, fnum::morph_bigattack16, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc15
	{fnum::morph_bigattack16, 91, fnum::morph_bigattack17, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc16
	{fnum::morph_bigattack17, 76, fnum::morph_run1, [] (Ent self) { qc::morph_mface (self); }}, // $mfatc01

	// rogue_morph.qc:217
	{fnum::morph_knockback01, 92, fnum::morph_knockback02, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck01
	{fnum::morph_knockback02, 93, fnum::morph_knockback03, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck02
	{fnum::morph_knockback03, 94, fnum::morph_knockback04, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck03
	{fnum::morph_knockback04, 95, fnum::morph_knockback05, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck04
	{fnum::morph_knockback05, 96, fnum::morph_knockback06, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck05
	{fnum::morph_knockback06, 97, fnum::morph_knockback07, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck06
	{fnum::morph_knockback07, 98, fnum::morph_knockback08, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck07
	{fnum::morph_knockback08, 99, fnum::morph_knockback09, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck08
	{fnum::morph_knockback09, 100, fnum::morph_knockback10, [] (Ent) { qc::morph_smack (); }}, // $mfknck09
	{fnum::morph_knockback10, 101, fnum::morph_knockback11, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck10
	{fnum::morph_knockback11, 102, fnum::morph_knockback12, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck11
	{fnum::morph_knockback12, 103, fnum::morph_run1, [] (Ent self) { qc::morph_mface (self); }}, // $mfknck12

	// rogue_morph.qc:274
	{fnum::morph_fire1, 56, fnum::morph_fire2, [] (Ent self) { qc::ai_face (self); }}, // $mfata01
	{fnum::morph_fire2, 57, fnum::morph_fire3, [] (Ent self) { qc::ai_face (self); }}, // $mfata02
	{fnum::morph_fire3, 58, fnum::morph_fire4, [] (Ent self) { qc::ai_face (self); }}, // $mfata03
	{fnum::morph_fire4, 59, fnum::morph_fire5, [] (Ent self) { qc::morph_fire (self); }}, // $mfata04
	{fnum::morph_fire5, 60, fnum::morph_fire6, [] (Ent self) { qc::ai_face (self); }}, // $mfata05
	{fnum::morph_fire6, 61, fnum::morph_fire7, [] (Ent self) { qc::ai_face (self); }}, // $mfata06
	{fnum::morph_fire7, 62, fnum::morph_fire8, [] (Ent self) { qc::ai_face (self); }}, // $mfata07
	{fnum::morph_fire8, 63, fnum::morph_fire9, [] (Ent self) { qc::ai_face (self); }}, // $mfata08
	{fnum::morph_fire9, 64, fnum::morph_run1, [] (Ent self) { qc::ai_face (self); }}, // $mfata09

	// rogue_morph.qc:287
	{fnum::morph_painA1, 104, fnum::morph_painA2}, // $mfpain01
	{fnum::morph_painA2, 105, fnum::morph_painA3}, // $mfpain02
	{fnum::morph_painA3, 106, fnum::morph_painA4}, // $mfpain03
	{fnum::morph_painA4, 107, fnum::morph_painA5}, // $mfpain04
	{fnum::morph_painA5, 108, fnum::morph_painA6}, // $mfpain05
	{fnum::morph_painA6, 109, fnum::morph_painA7}, // $mfpain06
	{fnum::morph_painA7, 110, fnum::morph_painA8}, // $mfpain07
	{fnum::morph_painA8, 111, fnum::morph_painA9}, // $mfpain08
	{fnum::morph_painA9, 112, fnum::morph_painA10}, // $mfpain09
	{fnum::morph_painA10, 113, fnum::morph_run1, [] (Ent self) { qc::morph_teleport (self); }}, // $mfpain10

	// rogue_morph.qc:298
	{fnum::morph_painB1, 114, fnum::morph_painB2}, // $mfpbin01
	{fnum::morph_painB2, 115, fnum::morph_painB3}, // $mfpbin02
	{fnum::morph_painB3, 116, fnum::morph_painB4}, // $mfpbin03
	{fnum::morph_painB4, 117, fnum::morph_painB5}, // $mfpbin04
	{fnum::morph_painB5, 118, fnum::morph_painB6}, // $mfpbin05
	{fnum::morph_painB6, 119, fnum::morph_painB7}, // $mfpbin06
	{fnum::morph_painB7, 120, fnum::morph_run1, [] (Ent self) { qc::morph_teleport (self); }}, // $mfpbin07

	// rogue_morph.qc:338
	{fnum::morph_die1, 121, fnum::morph_die2}, // $mfdth01; 122
	{fnum::morph_die2, 122, fnum::morph_die3}, // $mfdth02
	{fnum::morph_die3, 123, fnum::morph_die4}, // $mfdth03
	{fnum::morph_die4, 124, fnum::morph_die5}, // $mfdth04
	{fnum::morph_die5, 125, fnum::morph_die6}, // $mfdth05; 126
	{fnum::morph_die6, 126, fnum::morph_die7}, // $mfdth06
	{fnum::morph_die7, 127, fnum::morph_die8}, // $mfdth07
	{fnum::morph_die8, 128, fnum::morph_die9}, // $mfdth08; 129
	{fnum::morph_die9, 129, fnum::morph_die10, [] (Ent self) { self.set (&qfields::skin, self->skin + 1.0f); }}, // $mfdth09
	{fnum::morph_die10, 130, fnum::morph_die11}, // $mfdth10
	{fnum::morph_die11, 131, fnum::morph_die12}, // $mfdth11
	{fnum::morph_die12, 132, fnum::morph_die13}, // $mfdth12; 132
	{fnum::morph_die13, 133, fnum::morph_die14}, // $mfdth13
	{fnum::morph_die14, 134, fnum::morph_die15}, // $mfdth14
	{fnum::morph_die15, 135, fnum::morph_die16}, // $mfdth15
	{fnum::morph_die16, 136, fnum::morph_die17}, // $mfdth16; 136
	{fnum::morph_die17, 137, fnum::morph_die18}, // $mfdth17
	{fnum::morph_die18, 138, fnum::morph_die19}, // $mfdth18
	{fnum::morph_die19, 139, fnum::morph_die20}, // $mfdth19
	{fnum::morph_die20, 140, fnum::morph_die21}, // $mfdth20; 140
	{fnum::morph_die21, 141, fnum::morph_die21, [] (Ent self) { bi::remove (self); }}, // $mfdth21

	// rogue_morph.qc:375
	{fnum::morph_wake1, 1, fnum::morph_wake2, morph_wake1_act}, // $start01
	{fnum::morph_wake2, 2, fnum::morph_wake3}, // $start02
	{fnum::morph_wake3, 3, fnum::morph_wake4}, // $start03
	{fnum::morph_wake4, 4, fnum::morph_wake5}, // $start04
	{fnum::morph_wake5, 5, fnum::morph_wake6}, // $start05
	{fnum::morph_wake6, 6, fnum::morph_wake7}, // $start06
	{fnum::morph_wake7, 7, fnum::morph_wake8}, // $start07
	{fnum::morph_wake8, 8, fnum::morph_wake9}, // $start08
	{fnum::morph_wake9, 9, fnum::morph_wake10}, // $start09
	{fnum::morph_wake10, 10, fnum::morph_wake11}, // $start10
	{fnum::morph_wake11, 11, fnum::morph_wake12}, // $start11
	{fnum::morph_wake12, 12, fnum::morph_wake13}, // $start12
	{fnum::morph_wake13, 13, fnum::morph_wake14}, // $start13
	{fnum::morph_wake14, 14, fnum::morph_wake15}, // $start14
	{fnum::morph_wake15, 15, fnum::morph_wake16, [] (Ent self) { self.set (&qfields::skin, 1.0f); }}, // $start15
	{fnum::morph_wake16, 16, fnum::morph_wake17}, // $start16
	{fnum::morph_wake17, 17, fnum::morph_wake18}, // $start17
	{fnum::morph_wake18, 18, fnum::morph_wake20}, // $start18
	{fnum::morph_wake20, 20, fnum::morph_wake21}, // $start20
	{fnum::morph_wake21, 21, fnum::morph_wake22}, // $start21
	{fnum::morph_wake22, 22, fnum::morph_wake23}, // $start22
	{fnum::morph_wake23, 23, fnum::morph_wake24}, // $start23
	{fnum::morph_wake24, 24, fnum::morph_wake25}, // $start24
	{fnum::morph_wake25, 25, fnum::morph_wake26}, // $start25
	{fnum::morph_wake26, 26, fnum::morph_wake27}, // $start26
	{fnum::morph_wake27, 27, fnum::morph_wake28}, // $start27
	{fnum::morph_wake28, 28, fnum::morph_wake29}, // $start28
	{fnum::morph_wake29, 29, fnum::morph_wake30}, // $start29
	{fnum::morph_wake30, 30, fnum::morph_wake31}, // $start30
	{fnum::morph_wake31, 31, fnum::morph_stand1, morph_wake31_act}, // $start31
};
// clang-format on
extern const game::FrameTable rogue_morph_frames {frames_rogue_morph, (int)Q_COUNTOF (frames_rogue_morph)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void morph_mface ()
{
	float* const qg = qcvm->globals;
	qc::morph_mface (game::self ());
	QCPP_DONEG ();
}
void morph_stab2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_stab2 ();
	QCPP_DONEG ();
}
void morph_smack ()
{
	float* const qg = qcvm->globals;
	qc::morph_smack ();
	QCPP_DONEG ();
}
void morph_attack ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack ();
	QCPP_DONEG ();
}
void morph_fire ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire (game::self ());
	QCPP_DONEG ();
}
void morph_pain ()
{
	float* const qg = qcvm->globals;
	qc::morph_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void morph_die ()
{
	float* const qg = qcvm->globals;
	qc::morph_die (game::self ());
	QCPP_DONEG ();
}
void morph_setup ()
{
	float* const qg = qcvm->globals;
	qc::morph_setup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void morph_wake ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake (game::self ());
	QCPP_DONEG ();
}
void morph_use ()
{
	float* const qg = qcvm->globals;
	qc::morph_use (game::self ());
	QCPP_DONEG ();
}
void morph_teleport ()
{
	float* const qg = qcvm->globals;
	qc::morph_teleport (game::self ());
	QCPP_DONEG ();
}
void monster_morph ()
{
	float* const qg = qcvm->globals;
	qc::monster_morph (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
