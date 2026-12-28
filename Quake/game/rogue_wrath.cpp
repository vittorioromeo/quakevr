// rogue_wrath.cpp -- the game code of QuakeC's rogue_wrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_wrath.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_wrath.h"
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
constexpr int wrath_stand1 = 8193;
constexpr int wrath_walk01 = 8194;
constexpr int wrath_walk02 = 8195;
constexpr int wrath_walk03 = 8196;
constexpr int wrath_walk04 = 8197;
constexpr int wrath_walk05 = 8198;
constexpr int wrath_walk06 = 8199;
constexpr int wrath_walk07 = 8200;
constexpr int wrath_walk08 = 8201;
constexpr int wrath_walk09 = 8202;
constexpr int wrath_walk10 = 8203;
constexpr int wrath_walk11 = 8204;
constexpr int wrath_walk12 = 8205;
constexpr int wrath_run01 = 8206;
constexpr int wrath_run02 = 8207;
constexpr int wrath_run03 = 8208;
constexpr int wrath_run04 = 8209;
constexpr int wrath_run05 = 8210;
constexpr int wrath_run06 = 8211;
constexpr int wrath_run07 = 8212;
constexpr int wrath_run08 = 8213;
constexpr int wrath_run09 = 8214;
constexpr int wrath_run10 = 8215;
constexpr int wrath_run11 = 8216;
constexpr int wrath_run12 = 8217;
constexpr int wrath_at_a01 = 8218;
constexpr int wrath_at_a02 = 8219;
constexpr int wrath_at_a03 = 8220;
constexpr int wrath_at_a04 = 8221;
constexpr int wrath_at_a05 = 8222;
constexpr int wrath_at_a06 = 8223;
constexpr int wrath_at_a07 = 8224;
constexpr int wrath_at_a08 = 8225;
constexpr int wrath_at_a09 = 8226;
constexpr int wrath_at_a10 = 8227;
constexpr int wrath_at_a11 = 8228;
constexpr int wrath_at_a12 = 8229;
constexpr int wrath_at_a13 = 8230;
constexpr int wrath_at_a14 = 8231;
constexpr int wrath_at_b01 = 8232;
constexpr int wrath_at_b02 = 8233;
constexpr int wrath_at_b03 = 8234;
constexpr int wrath_at_b04 = 8235;
constexpr int wrath_at_b05 = 8236;
constexpr int wrath_at_b06 = 8237;
constexpr int wrath_at_b07 = 8238;
constexpr int wrath_at_b08 = 8239;
constexpr int wrath_at_b09 = 8240;
constexpr int wrath_at_b10 = 8241;
constexpr int wrath_at_b11 = 8242;
constexpr int wrath_at_b12 = 8243;
constexpr int wrath_at_b13 = 8244;
constexpr int wrath_at_c01 = 8245;
constexpr int wrath_at_c02 = 8246;
constexpr int wrath_at_c03 = 8247;
constexpr int wrath_at_c04 = 8248;
constexpr int wrath_at_c05 = 8249;
constexpr int wrath_at_c06 = 8250;
constexpr int wrath_at_c07 = 8251;
constexpr int wrath_at_c08 = 8252;
constexpr int wrath_at_c09 = 8253;
constexpr int wrath_at_c10 = 8254;
constexpr int wrath_at_c11 = 8255;
constexpr int wrath_at_c12 = 8256;
constexpr int wrath_at_c13 = 8257;
constexpr int wrath_at_c14 = 8258;
constexpr int wrath_at_c15 = 8259;
constexpr int wrath_attack = 8260;
constexpr int wrath_pn_a01 = 8261;
constexpr int wrath_pn_a02 = 8262;
constexpr int wrath_pn_a03 = 8263;
constexpr int wrath_pn_a04 = 8264;
constexpr int wrath_pn_a05 = 8265;
constexpr int wrath_pn_a06 = 8266;
constexpr int wrath_pn_b01 = 8267;
constexpr int wrath_pn_b02 = 8268;
constexpr int wrath_pn_b03 = 8269;
constexpr int wrath_pn_b04 = 8270;
constexpr int wrath_pn_b05 = 8271;
constexpr int wrath_pn_b06 = 8272;
constexpr int wrath_pn_b07 = 8273;
constexpr int wrath_pn_b08 = 8274;
constexpr int wrath_pn_b09 = 8275;
constexpr int wrath_pn_b10 = 8276;
constexpr int wrath_pn_b11 = 8277;
constexpr int wrath_pain = 8278;
constexpr int wrath_die02 = 8279;
constexpr int wrath_die03 = 8280;
constexpr int wrath_die04 = 8281;
constexpr int wrath_die05 = 8282;
constexpr int wrath_die07 = 8283;
constexpr int wrath_die09 = 8284;
constexpr int wrath_die11 = 8285;
constexpr int wrath_die13 = 8286;
constexpr int wrath_die15 = 8287;
constexpr int monster_wrath = 8288;
constexpr int WrathMissile = 8289;
constexpr int WrathHome = 8290;
constexpr int WrathMissileTouch = 8291;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl_wrathmissile_at_285 {
    62808}; // "Assertion failure!\n'WrathMissile' at 285\nExpression is ..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm monster_wrath {53644}; // "monster_wrath"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_w_ball_mdl {62661}; // "progs/w_ball.mdl"
constexpr game::StrImm progs_wrath_mdl {56454}; // "progs/wrath.mdl"
constexpr game::StrImm progs_wrthgib1_mdl {62657}; // "progs/wrthgib1.mdl"
constexpr game::StrImm progs_wrthgib2_mdl {62658}; // "progs/wrthgib2.mdl"
constexpr game::StrImm progs_wrthgib3_mdl {62659}; // "progs/wrthgib3.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_wrath_watt_wav {62663}; // "sound/wrath/watt.wav"
constexpr game::StrImm sound_wrath_wdthc_wav {62664}; // "sound/wrath/wdthc.wav"
constexpr game::StrImm sound_wrath_wpain_wav {62665}; // "sound/wrath/wpain.wav"
constexpr game::StrImm sound_wrath_wsee_wav {62666}; // "sound/wrath/wsee.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm wrath_watt_wav {62667}; // "wrath/watt.wav"
constexpr game::StrImm wrath_wdthc_wav {62668}; // "wrath/wdthc.wav"
constexpr game::StrImm wrath_wpain_wav {62654}; // "wrath/wpain.wav"
constexpr game::StrImm wrath_wsee_wav {53645}; // "wrath/wsee.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_wrath.qc:103
void wrath_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_attack);
	float r;
	// r = random();
	r = qbi::random ();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// wrath_at_a01();
		game::playFrame (G->wrath_at_a01, self);
		// else if(r < 0.65)
	}
	else if (r < 0.649999976f)
	{
		// wrath_at_b01();
		game::playFrame (G->wrath_at_b01, self);
		// else
		// wrath_at_c01();
	}
	else
	{
		game::playFrame (G->wrath_at_c01, self);
		// sound(self, CHAN_VOICE, "wrath/watt.wav", 1, ATTN_NORM);
	}
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_watt_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_wrath.qc:144
void wrath_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wrath_pain);
	float r;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// r = random();
	r = qbi::random ();
	// if(r > 0.1)
	if (r > 0.100000001f)
	{
		// self.pain_finished = time + 0.5;
		self.set (&qfields::pain_finished, G->time + 0.5f);
		// return;
		return;
	}
	// if(r < 0.07)
	if (r < 0.0700000003f)
	{
		// wrath_pn_a01();
		game::playFrame (G->wrath_pn_a01);
		// else
		// wrath_pn_b01();
	}
	else
	{
		game::playFrame (G->wrath_pn_b01);
		// self.pain_finished = time + 3;
	}
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// sound(self, CHAN_VOICE, "wrath/wpain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_wpain_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_wrath.qc:176
static void wrath_die15_act (Ent)
{
	QCPP_VM ();
	// void()    wrath_die15 =[ $wrthdt15, wrath_die15 ]
	// ThrowGib("progs/wrthgib1.mdl", self.health);
	qc::ThrowGib (game::self (), qstr::progs_wrthgib1_mdl, E (G->self)->health);
	// ThrowGib("progs/wrthgib2.mdl", self.health);
	qc::ThrowGib (game::self (), qstr::progs_wrthgib2_mdl, E (G->self)->health);
	// ThrowGib("progs/wrthgib3.mdl", self.health);
	qc::ThrowGib (game::self (), qstr::progs_wrthgib3_mdl, E (G->self)->health);
	// T_RadiusDamage(self, self, 80, world);
	qc::T_RadiusDamage (G->self, G->self, 80.0f, G->world);
	// self.origin = self.origin + '0 0 24';
	game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// WriteByte(MSG_BROADCAST, 0);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteByte(MSG_BROADCAST, 4);
	qc::WriteByte (to::everyoneLossy (), 4.0f);
	// remove(self);
	bi::remove (G->self);
	// };
}

/*QUAKED monster_wrath (1 0 0) (-16 -16 -24) (16 16 32) Ambush
*/
// rogue_wrath.qc:197
void monster_wrath (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_wrath);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/w_ball.mdl", "progs/wrath.mdl", "progs/wrthgib1.mdl", "progs/wrthgib2.mdl") && VR_Has4("progs/wrthgib3.mdl", "sound/wrat
	t0 = qc::VR_Has4 (qstr::progs_w_ball_mdl, qstr::progs_wrath_mdl, qstr::progs_wrthgib1_mdl, qstr::progs_wrthgib2_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::progs_wrthgib3_mdl,
		                              qstr::sound_wrath_watt_wav,
		                              qstr::sound_wrath_wdthc_wav,
		                              qstr::sound_wrath_wpain_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_wrath_wsee_wav, qstr::empty, qstr::empty, qstr::empty);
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
	// precache_model("progs/wrath.mdl");
	bi::precache_model (qstr::progs_wrath_mdl);
	// precache_model("progs/w_ball.mdl");
	bi::precache_model (qstr::progs_w_ball_mdl);
	// precache_model("progs/wrthgib1.mdl");
	bi::precache_model (qstr::progs_wrthgib1_mdl);
	// precache_model("progs/wrthgib2.mdl");
	bi::precache_model (qstr::progs_wrthgib2_mdl);
	// precache_model("progs/wrthgib3.mdl");
	bi::precache_model (qstr::progs_wrthgib3_mdl);
	// precache_sound("wrath/wsee.wav");
	bi::precache_sound (qstr::wrath_wsee_wav);
	// precache_sound("wrath/watt.wav");
	bi::precache_sound (qstr::wrath_watt_wav);
	// precache_sound("wrath/wpain.wav");
	bi::precache_sound (qstr::wrath_wpain_wav);
	// precache_sound("wrath/wdthc.wav");
	bi::precache_sound (qstr::wrath_wdthc_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/wrath.mdl");
	bi::setmodel (self, qstr::progs_wrath_mdl);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 400;
	self.set (&qfields::health, 400.0f);
	// self.yaw_speed = 35;
	self.set (&qfields::yaw_speed, 35.0f);
	// self.th_stand = wrath_stand1;
	self.set (&qfields::th_stand, G->wrath_stand1);
	// self.th_walk = wrath_walk01;
	self.set (&qfields::th_walk, G->wrath_walk01);
	// self.th_run = wrath_run01;
	self.set (&qfields::th_run, G->wrath_run01);
	// self.th_missile = wrath_attack;
	self.set (&qfields::th_missile, G->wrath_attack);
	// self.th_pain = wrath_pain;
	self.set (&qfields::th_pain, G->wrath_pain);
	// self.th_die = wrath_die02;
	self.set (&qfields::th_die, G->wrath_die02);
	// flymonster_start();
	qc::flymonster_start (self);
	// };
}

// rogue_wrath.qc:245
void WrathMissile (Ent self, float AttackNumber)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathMissile);
	float dist, flytime, t0;
	int missile;
	glm::vec3 dir, org, v0;
	// if(!VR_AI_ShotReady(self.origin + self.view_ofs)) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + self->view_ofs);
	if (!QI (t0))
	{
		return;
	}
	// dir = normalize((VR_AI_Origin(self.enemy) + '0 0 10') - self.origin);
	v0 = qc::VR_AI_Origin (self, self->enemy) + glm::vec3 (0.0f, 0.0f, 10.0f);
	dir = qbi::normalize (v0 - self->origin);
	// dist = vlen(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dist = qbi::vlen (QV (OFS_RETURN) - self->origin);
	// flytime = dist * 0.002;
	flytime = dist * 0.00200000009f;
	// if(flytime < 0.1)
	if (flytime < 0.100000001f)
	{
		// flytime = 0.1;
		flytime = 0.100000001f;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setmodel(missile, "progs/w_ball.mdl");
	bi::setmodel (Ent (missile), qstr::progs_w_ball_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(AttackNumber == 1)
	switch (qcpp_case (AttackNumber))
	{
		case 1:
			// org = self.origin + v_forward*20 + v_up*12; // 20 // 44;
			v0 = self->origin + (G->v_forward * 20.0f);
			org = v0 + (G->v_up * 12.0f);
			// else if(AttackNumber == 2)
			break;
		case 2:
			// org = self.origin + v_forward*18 + v_up*10; // 18 // 42;
			v0 = self->origin + (G->v_forward * 18.0f);
			org = v0 + (G->v_up * 10.0f);
			// else if(AttackNumber == 3)
			break;
		case 3:
			// org = self.origin + v_forward*12 + v_up*12 + v_right*20;
			v0 = self->origin + (G->v_forward * 12.0f);
			v0 = v0 + (G->v_up * 12.0f);
			org = v0 + (G->v_right * 20.0f);
			// else
			// ASSERT(AttackNumber == 4);
			break;
		default:
			if (!(AttackNumber == 4.0f))
			{
				bi::bprint (qstr::assertion_failure_nl_wrathmissile_at_285);
			}
			// org = self.origin + v_forward*20 + v_up*16;
			v0 = self->origin + (G->v_forward * 20.0f);
			org = v0 + (G->v_up * 16.0f);
			// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
			break;
	}
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		bi::remove (Ent (missile));
		return;
	}
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// missile.velocity = dir * 400;
	Ent (missile).set (&qfields::velocity, dir * 400.0f);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.enemy = self.enemy;
	Ent (missile).set (&qfields::enemy, self->enemy);
	// missile.touch = WrathMissileTouch;
	Ent (missile).set (&qfields::touch, G->WrathMissileTouch);
	// missile.nextthink = time + 0.1;
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
	// missile.think = WrathHome;
	Ent (missile).set (&qfields::think, G->WrathHome);
	// self.attack_finished = time + 2;
	self.set (&qfields::attack_finished, G->time + 2.0f);
	// };
}

// rogue_wrath.qc:302
void WrathHome (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathHome);
	float ternary;
	glm::vec3 aim, v0;
	// if(self.enemy.health < 1)
	if (E (self->enemy)->health < 1.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// vector aim = VR_AI_HomePoint(self.enemy.origin);
	aim = qc::VR_AI_HomePoint (self, E (self->enemy)->origin);
	// if(self.vr_ai_gate > 0)
	if (self->vr_ai_gate > 0.0f)
	{
		// self.velocity = normalize(aim - self.origin) * (skill == 3 ? 550 : 400);
		v0 = qbi::normalize (aim - self->origin);
		if (G->skill == 3.0f)
		{
			ternary = 550.0f;
		}
		else
		{
			ternary = 400.0f;
		}
		self.set (&qfields::velocity, v0 * ternary);
		// else if(skill == 3)
	}
	else if (G->skill == 3.0f)
	{
		// ai_track(self.enemy, 550);
		qc::ai_track (self, self->enemy, 550.0f);
		// else
		// ai_track(self.enemy, 400);
	}
	else
	{
		qc::ai_track (self, self->enemy, 400.0f);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = WrathHome;
	self.set (&qfields::think, G->WrathHome);
	// };
}

// rogue_wrath.qc:322
void WrathMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WrathMissileTouch);
	int t1 = I (86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other == self.owner ||
	t0 = QI (G->other == E (G->self)->owner);
	if (!t0)
	{
		// other.classname == "monster_wrath" ||
		t1 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_wrath));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// other.classname == "monster_super_wrath")
		t1 = QI (QCPP_SEQ (E (G->other)->classname, qstr::monster_super_wrath));
	}
	if (QF (t0) || QF (t1))
	{
		// remove(self);
		bi::remove (G->self);
		// return;        // don't explode on any wraths
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(other.classname == "monster_zombie")
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_zombie))
	{
		// T_Damage(other, self, self, 110);
		qc::T_Damage (G->other, G->self, G->self, 110.0f);
	}
	// T_RadiusDamage(self, self.owner, 20, world);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 20.0f, G->world);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_r_exp3_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	bi::setmodel (G->self, qstr::progs_s_explod_spr);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	game::playFrame (G->s_explode1);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_wrath[] = {
	// rogue_wrath.qc:29
	{fnum::wrath_stand1, 1, fnum::wrath_stand1, [] (Ent) { qc::ai_stand (); }}, // $wrthwk01

	// rogue_wrath.qc:31
	{fnum::wrath_walk01, 1, fnum::wrath_walk02, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk01
	{fnum::wrath_walk02, 2, fnum::wrath_walk03, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk02
	{fnum::wrath_walk03, 3, fnum::wrath_walk04, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk03
	{fnum::wrath_walk04, 4, fnum::wrath_walk05, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk04
	{fnum::wrath_walk05, 5, fnum::wrath_walk06, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk05
	{fnum::wrath_walk06, 6, fnum::wrath_walk07, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk06
	{fnum::wrath_walk07, 7, fnum::wrath_walk08, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk07
	{fnum::wrath_walk08, 8, fnum::wrath_walk09, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk08
	{fnum::wrath_walk09, 9, fnum::wrath_walk10, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk09
	{fnum::wrath_walk10, 10, fnum::wrath_walk11, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk10
	{fnum::wrath_walk11, 11, fnum::wrath_walk12, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk11
	{fnum::wrath_walk12, 12, fnum::wrath_walk01, [] (Ent) { qc::ai_walk (8.0f); }}, // $wrthwk12

	// rogue_wrath.qc:44
	{fnum::wrath_run01, 1, fnum::wrath_run02, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk01
	{fnum::wrath_run02, 2, fnum::wrath_run03, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk02
	{fnum::wrath_run03, 3, fnum::wrath_run04, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk03
	{fnum::wrath_run04, 4, fnum::wrath_run05, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk04
	{fnum::wrath_run05, 5, fnum::wrath_run06, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk05
	{fnum::wrath_run06, 6, fnum::wrath_run07, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk06
	{fnum::wrath_run07, 7, fnum::wrath_run08, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk07
	{fnum::wrath_run08, 8, fnum::wrath_run09, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk08
	{fnum::wrath_run09, 9, fnum::wrath_run10, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk09
	{fnum::wrath_run10, 10, fnum::wrath_run11, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk10
	{fnum::wrath_run11, 11, fnum::wrath_run12, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk11
	{fnum::wrath_run12, 12, fnum::wrath_run01, [] (Ent) { qc::ai_run (12.0f); }}, // $wrthwk12

	// rogue_wrath.qc:57
	{fnum::wrath_at_a01, 13, fnum::wrath_at_a02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa01
	{fnum::wrath_at_a02, 14, fnum::wrath_at_a03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa02
	{fnum::wrath_at_a03, 15, fnum::wrath_at_a04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa03
	{fnum::wrath_at_a04, 16, fnum::wrath_at_a05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa04
	{fnum::wrath_at_a05, 17, fnum::wrath_at_a06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa05
	{fnum::wrath_at_a06, 18, fnum::wrath_at_a07, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa06
	{fnum::wrath_at_a07, 19, fnum::wrath_at_a08, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa07
	{fnum::wrath_at_a08, 20, fnum::wrath_at_a09, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa08
	{fnum::wrath_at_a09, 21, fnum::wrath_at_a10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa09
	{fnum::wrath_at_a10, 22, fnum::wrath_at_a11, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa10
	{fnum::wrath_at_a11, 23, fnum::wrath_at_a12, [] (Ent self) { qc::WrathMissile (self, 1.0f); }}, // $wrthaa11
	{fnum::wrath_at_a12, 24, fnum::wrath_at_a13, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa12
	{fnum::wrath_at_a13, 25, fnum::wrath_at_a14, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa13
	{fnum::wrath_at_a14, 26, fnum::wrath_run01, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthaa14

	// rogue_wrath.qc:72
	{fnum::wrath_at_b01, 27, fnum::wrath_at_b02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab01
	{fnum::wrath_at_b02, 28, fnum::wrath_at_b03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab02
	{fnum::wrath_at_b03, 29, fnum::wrath_at_b04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab03
	{fnum::wrath_at_b04, 30, fnum::wrath_at_b05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab04
	{fnum::wrath_at_b05, 31, fnum::wrath_at_b06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab05
	{fnum::wrath_at_b06, 32, fnum::wrath_at_b07, [] (Ent self) { qc::WrathMissile (self, 2.0f); }}, // $wrthab06
	{fnum::wrath_at_b07, 33, fnum::wrath_at_b08, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab07
	{fnum::wrath_at_b08, 34, fnum::wrath_at_b09, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab08
	{fnum::wrath_at_b09, 35, fnum::wrath_at_b10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab09
	{fnum::wrath_at_b10, 36, fnum::wrath_at_b11, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab10
	{fnum::wrath_at_b11, 37, fnum::wrath_at_b12, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab11
	{fnum::wrath_at_b12, 38, fnum::wrath_at_b13, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab12
	{fnum::wrath_at_b13, 39, fnum::wrath_run01, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthab13

	// rogue_wrath.qc:86
	{fnum::wrath_at_c01, 40, fnum::wrath_at_c02, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac01
	{fnum::wrath_at_c02, 41, fnum::wrath_at_c03, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac02
	{fnum::wrath_at_c03, 42, fnum::wrath_at_c04, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac03
	{fnum::wrath_at_c04, 43, fnum::wrath_at_c05, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac04
	{fnum::wrath_at_c05, 44, fnum::wrath_at_c06, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac05
	{fnum::wrath_at_c06, 45, fnum::wrath_at_c07, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac06
	{fnum::wrath_at_c07, 46, fnum::wrath_at_c08, [] (Ent self) { qc::WrathMissile (self, 3.0f); }}, // $wrthac07
	{fnum::wrath_at_c08, 47, fnum::wrath_at_c09, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac08
	{fnum::wrath_at_c09, 48, fnum::wrath_at_c10, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac09
	{fnum::wrath_at_c10, 49, fnum::wrath_at_c11, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac10
	{fnum::wrath_at_c11, 50, fnum::wrath_at_c12, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac11
	{fnum::wrath_at_c12, 51, fnum::wrath_at_c13, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac12
	{fnum::wrath_at_c13, 52, fnum::wrath_at_c14, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac13
	{fnum::wrath_at_c14, 53, fnum::wrath_at_c15, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac14
	{fnum::wrath_at_c15, 54, fnum::wrath_run01, [] (Ent self) { qc::ai_charge (self, 12.0f); }}, // $wrthac15

	// rogue_wrath.qc:123
	{fnum::wrath_pn_a01, 55, fnum::wrath_pn_a02}, // $wrthpa01
	{fnum::wrath_pn_a02, 56, fnum::wrath_pn_a03}, // $wrthpa02
	{fnum::wrath_pn_a03, 57, fnum::wrath_pn_a04}, // $wrthpa03
	{fnum::wrath_pn_a04, 58, fnum::wrath_pn_a05}, // $wrthpa04
	{fnum::wrath_pn_a05, 59, fnum::wrath_pn_a06}, // $wrthpa05
	{fnum::wrath_pn_a06, 60, fnum::wrath_run01}, // $wrthpa06

	// rogue_wrath.qc:130
	{fnum::wrath_pn_b01, 61, fnum::wrath_pn_b02}, // $wrthpb01
	{fnum::wrath_pn_b02, 62, fnum::wrath_pn_b03}, // $wrthpb02
	{fnum::wrath_pn_b03, 63, fnum::wrath_pn_b04}, // $wrthpb03
	{fnum::wrath_pn_b04, 64, fnum::wrath_pn_b05}, // $wrthpb04
	{fnum::wrath_pn_b05, 65, fnum::wrath_pn_b06}, // $wrthpb05
	{fnum::wrath_pn_b06, 66, fnum::wrath_pn_b07}, // $wrthpb06
	{fnum::wrath_pn_b07, 67, fnum::wrath_pn_b08}, // $wrthpb07
	{fnum::wrath_pn_b08, 68, fnum::wrath_pn_b09}, // $wrthpb08
	{fnum::wrath_pn_b09, 69, fnum::wrath_pn_b10}, // $wrthpb09
	{fnum::wrath_pn_b10, 70, fnum::wrath_pn_b11}, // $wrthpb10
	{fnum::wrath_pn_b11, 71, fnum::wrath_run01}, // $wrthpb11

	// rogue_wrath.qc:167
	{fnum::wrath_die02, 73, fnum::wrath_die03, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::wrath_wdthc_wav, 1.0f, G->TRUE_); }}, // $wrthdt02
	{fnum::wrath_die03, 74, fnum::wrath_die04}, // $wrthdt03
	{fnum::wrath_die04, 75, fnum::wrath_die05}, // $wrthdt04
	{fnum::wrath_die05, 76, fnum::wrath_die07}, // $wrthdt05
	{fnum::wrath_die07, 78, fnum::wrath_die09}, // $wrthdt07
	{fnum::wrath_die09, 80, fnum::wrath_die11}, // $wrthdt09
	{fnum::wrath_die11, 82, fnum::wrath_die13}, // $wrthdt11
	{fnum::wrath_die13, 84, fnum::wrath_die15}, // $wrthdt13
	{fnum::wrath_die15, 86, fnum::wrath_die15, wrath_die15_act}, // $wrthdt15
};
// clang-format on
extern const game::FrameTable rogue_wrath_frames {frames_rogue_wrath, (int)Q_COUNTOF (frames_rogue_wrath)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void wrath_attack ()
{
	float* const qg = qcvm->globals;
	qc::wrath_attack (game::self ());
	QCPP_DONEG ();
}
void wrath_pain ()
{
	float* const qg = qcvm->globals;
	qc::wrath_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_wrath ()
{
	float* const qg = qcvm->globals;
	qc::monster_wrath (game::self ());
	QCPP_DONEG ();
}
void WrathMissile ()
{
	float* const qg = qcvm->globals;
	qc::WrathMissile (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void WrathHome ()
{
	float* const qg = qcvm->globals;
	qc::WrathHome (game::self ());
	QCPP_DONEG ();
}
void WrathMissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::WrathMissileTouch ();
	QCPP_DONEG ();
}
} // namespace qct
