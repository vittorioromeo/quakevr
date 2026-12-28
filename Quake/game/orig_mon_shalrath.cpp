// orig_mon_shalrath.cpp -- the game code of QuakeC's orig_mon_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_shalrath.h"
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
constexpr int shal_stand = 5826;
constexpr int shal_walk1 = 5827;
constexpr int shal_walk2 = 5828;
constexpr int shal_walk3 = 5829;
constexpr int shal_walk4 = 5830;
constexpr int shal_walk5 = 5831;
constexpr int shal_walk6 = 5832;
constexpr int shal_walk7 = 5833;
constexpr int shal_walk8 = 5834;
constexpr int shal_walk9 = 5835;
constexpr int shal_walk10 = 5836;
constexpr int shal_walk11 = 5837;
constexpr int shal_walk12 = 5838;
constexpr int shal_run1 = 5839;
constexpr int shal_run2 = 5840;
constexpr int shal_run3 = 5841;
constexpr int shal_run4 = 5842;
constexpr int shal_run5 = 5843;
constexpr int shal_run6 = 5844;
constexpr int shal_run7 = 5845;
constexpr int shal_run8 = 5846;
constexpr int shal_run9 = 5847;
constexpr int shal_run10 = 5848;
constexpr int shal_run11 = 5849;
constexpr int shal_run12 = 5850;
constexpr int shal_attack1 = 5851;
constexpr int shal_attack2 = 5852;
constexpr int shal_attack3 = 5853;
constexpr int shal_attack4 = 5854;
constexpr int shal_attack5 = 5855;
constexpr int shal_attack6 = 5856;
constexpr int shal_attack7 = 5857;
constexpr int shal_attack8 = 5858;
constexpr int shal_attack9 = 5859;
constexpr int shal_attack10 = 5860;
constexpr int shal_attack11 = 5861;
constexpr int shal_shove1 = 5862;
constexpr int shal_shove2 = 5863;
constexpr int shal_shove3 = 5864;
constexpr int shal_shove4 = 5865;
constexpr int shal_shove5 = 5866;
constexpr int shal_shove6 = 5867;
constexpr int shal_shove7 = 5868;
constexpr int shal_pain1 = 5869;
constexpr int shal_pain2 = 5870;
constexpr int shal_pain3 = 5871;
constexpr int shal_pain4 = 5872;
constexpr int shal_pain5 = 5873;
constexpr int shal_death1 = 5874;
constexpr int shal_death2 = 5875;
constexpr int shal_death3 = 5876;
constexpr int shal_death4 = 5877;
constexpr int shal_death5 = 5878;
constexpr int shal_death6 = 5879;
constexpr int shal_death7 = 5880;
constexpr int shalrath_pain = 5881;
constexpr int shalrath_die = 5882;
constexpr int ShalMissile = 5883;
constexpr int ShalHome = 5884;
constexpr int ShalMissileTouch = 5885;
constexpr int monster_shalrath = 5886;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_v_spike_mdl {55604}; // "progs/v_spike.mdl"
constexpr game::StrImm shal_missile {62028}; // "shal_missile"
constexpr game::StrImm shalrath_attack2_wav {55606}; // "shalrath/attack2.wav"
constexpr game::StrImm shalrath_attack_wav {55605}; // "shalrath/attack.wav"
constexpr game::StrImm shalrath_death_wav {55607}; // "shalrath/death.wav"
constexpr game::StrImm shalrath_idle_wav {55608}; // "shalrath/idle.wav"
constexpr game::StrImm shalrath_pain_wav {55609}; // "shalrath/pain.wav"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_shalrath.qc:31
static void shal_walk1_act (Ent)
{
	QCPP_VM ();
	// void() shal_walk1     =[      $walk2,       shal_walk2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shalrath/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shalrath_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// ai_walk(6);};
	qc::ai_walk (6.0f);
}

// orig_mon_shalrath.qc:47
static void shal_run1_act (Ent)
{
	QCPP_VM ();
	// void() shal_run1     =[      $walk2,       shal_run2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shalrath/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::shalrath_idle_wav, 1.0f, qk::ATTN_IDLE);
	}
	// ai_run(6);};
	qc::ai_run (6.0f);
}

// orig_mon_shalrath.qc:108
void shalrath_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shalrath_pain);
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shalrath/pain.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shalrath_pain_wav, 1.0f, qk::ATTN_NORM);
	// shal_pain1();
	game::playFrame (G->shal_pain1);
	// self.pain_finished = time + 3;
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// };
}

// orig_mon_shalrath.qc:118
void shalrath_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shalrath_die);
	// if(self.health < -90)
	if (self->health < -90.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead ("progs/h_shal.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_shal_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shalrath/death.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::shalrath_death_wav, 1.0f, qk::ATTN_NORM);
	// shal_death1();
	game::playFrame (G->shal_death1);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// };
}

// orig_mon_shalrath.qc:144
void ShalMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShalMissile);
	float dist, flytime, t0;
	int missile;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 10')) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 10.0f));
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
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// sound(self, CHAN_WEAPON, "shalrath/attack2.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::shalrath_attack2_wav, 1.0f, qk::ATTN_NORM);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// setmodel(missile, "progs/v_spike.mdl");
	bi::setmodel (Ent (missile), qstr::progs_v_spike_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// missile.origin = self.origin + '0 0 10';
	Ent (missile).set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 10.0f));
	// missile.velocity = dir * 400;
	Ent (missile).set (&qfields::velocity, dir * 400.0f);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.nextthink = flytime + time;
	Ent (missile).set (&qfields::nextthink, flytime + G->time);
	// missile.think = ShalHome;
	Ent (missile).set (&qfields::think, G->ShalHome);
	// if(MG3_Campaign())
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		// missile.classname = "shal_missile"; // (Dawn of the Machine's balls keep apart: MG3_ShalSteer)
		Ent (missile).set (&qfields::classname, qstr::shal_missile);
	}
	// missile.enemy = self.enemy;
	Ent (missile).set (&qfields::enemy, self->enemy);
	// missile.touch = ShalMissileTouch;
	Ent (missile).set (&qfields::touch, G->ShalMissileTouch);
	// };
}

// orig_mon_shalrath.qc:181
void ShalHome (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShalHome);
	int t0;
	glm::vec3 dir, vtemp;
	// vtemp = VR_AI_HomePoint(self.enemy.origin + '0 0 10');
	vtemp = qc::VR_AI_HomePoint (self, E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, 10.0f));
	// if(self.enemy.health < 1)
	if (E (self->enemy)->health < 1.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// dir = normalize(vtemp - self.origin);
	dir = qbi::normalize (vtemp - self->origin);
	// if(MG3_ShalSteer(dir))
	t0 = QI (qc::MG3_ShalSteer (self, dir) != 0.0f);
	if (t0)
	{
		// return; // QVR: Dawn of the Machine's (vr_mg3_bn.qc)
		return;
	}
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// self.velocity = dir * 350;
		self.set (&qfields::velocity, dir * 350.0f);
		// else
		// self.velocity = dir * 250;
	}
	else
	{
		self.set (&qfields::velocity, dir * 250.0f);
		// self.nextthink = time + 0.2;
	}
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.think = ShalHome;
	self.set (&qfields::think, G->ShalHome);
	// };
}

// orig_mon_shalrath.qc:201
void ShalMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShalMissileTouch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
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
	// T_RadiusDamage(self, self.owner, 40, world);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 40.0f, G->world);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_r_exp3_wav, 1.0f, qk::ATTN_NORM);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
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

/*QUAKED monster_shalrath (1 0 0) (-32 -32 -24) (32 32 48) Ambush
*/
// orig_mon_shalrath.qc:227
void monster_shalrath (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shalrath);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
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
	// precache_model2("progs/shalrath.mdl");
	bi::precache_model2 (qstr::progs_shalrath_mdl);
	// precache_model2("progs/h_shal.mdl");
	bi::precache_model2 (qstr::progs_h_shal_mdl);
	// precache_model2("progs/v_spike.mdl");
	bi::precache_model2 (qstr::progs_v_spike_mdl);
	// precache_sound2("shalrath/attack.wav");
	bi::precache_sound2 (qstr::shalrath_attack_wav);
	// precache_sound2("shalrath/attack2.wav");
	bi::precache_sound2 (qstr::shalrath_attack2_wav);
	// precache_sound2("shalrath/death.wav");
	bi::precache_sound2 (qstr::shalrath_death_wav);
	// precache_sound2("shalrath/idle.wav");
	bi::precache_sound2 (qstr::shalrath_idle_wav);
	// precache_sound2("shalrath/pain.wav");
	bi::precache_sound2 (qstr::shalrath_pain_wav);
	// precache_sound2("shalrath/sight.wav");
	bi::precache_sound2 (qstr::shalrath_sight_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 400;
	self.set (&qfields::health, 400.0f);
	// self.th_stand = shal_stand;
	self.set (&qfields::th_stand, G->shal_stand);
	// self.th_walk = shal_walk1;
	self.set (&qfields::th_walk, G->shal_walk1);
	// self.th_run = shal_run1;
	self.set (&qfields::th_run, G->shal_run1);
	// self.th_die = shalrath_die;
	self.set (&qfields::th_die, G->shalrath_die);
	// self.th_pain = shalrath_pain;
	self.set (&qfields::th_pain, G->shalrath_pain);
	// self.th_missile = shal_attack1;
	self.set (&qfields::th_missile, G->shal_attack1);
	// self.th_vrshove = shal_shove1; // (VR: up close, vr_enemyshove.qc)
	self.set (&qfields::th_vrshove, G->shal_shove1);
	// self.vr_eshove_kind = VR_ESHOVE_VORE; // (syshands2: the vore's shove, vr_enemyshove.cpp; was its classname)
	self.set (&qfields::vr_eshove_kind, 1.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = shalrath_start;
		self.set (&qfields::use, G->shalrath_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/shalrath.mdl");
	bi::setmodel (self, qstr::progs_shalrath_mdl);
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	bi::setsize (self, qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_shalrath[] = {
	// orig_mon_shalrath.qc:29
	{fnum::shal_stand, 23, fnum::shal_stand, [] (Ent) { qc::ai_stand (); }}, // $walk1

	// orig_mon_shalrath.qc:31
	{fnum::shal_walk1, 24, fnum::shal_walk2, shal_walk1_act}, // $walk2
	{fnum::shal_walk2, 25, fnum::shal_walk3, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk3
	{fnum::shal_walk3, 26, fnum::shal_walk4, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk4
	{fnum::shal_walk4, 27, fnum::shal_walk5, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk5
	{fnum::shal_walk5, 28, fnum::shal_walk6, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk6
	{fnum::shal_walk6, 29, fnum::shal_walk7, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk7
	{fnum::shal_walk7, 30, fnum::shal_walk8, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk8
	{fnum::shal_walk8, 31, fnum::shal_walk9, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk9
	{fnum::shal_walk9, 32, fnum::shal_walk10, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk10
	{fnum::shal_walk10, 33, fnum::shal_walk11, [] (Ent) { qc::ai_walk (0.0f); }}, // $walk11
	{fnum::shal_walk11, 34, fnum::shal_walk12, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk12
	{fnum::shal_walk12, 23, fnum::shal_walk1, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk1

	// orig_mon_shalrath.qc:47
	{fnum::shal_run1, 24, fnum::shal_run2, shal_run1_act}, // $walk2
	{fnum::shal_run2, 25, fnum::shal_run3, [] (Ent) { qc::ai_run (4.0f); }}, // $walk3
	{fnum::shal_run3, 26, fnum::shal_run4, [] (Ent) { qc::ai_run (0.0f); }}, // $walk4
	{fnum::shal_run4, 27, fnum::shal_run5, [] (Ent) { qc::ai_run (0.0f); }}, // $walk5
	{fnum::shal_run5, 28, fnum::shal_run6, [] (Ent) { qc::ai_run (0.0f); }}, // $walk6
	{fnum::shal_run6, 29, fnum::shal_run7, [] (Ent) { qc::ai_run (0.0f); }}, // $walk7
	{fnum::shal_run7, 30, fnum::shal_run8, [] (Ent) { qc::ai_run (5.0f); }}, // $walk8
	{fnum::shal_run8, 31, fnum::shal_run9, [] (Ent) { qc::ai_run (6.0f); }}, // $walk9
	{fnum::shal_run9, 32, fnum::shal_run10, [] (Ent) { qc::ai_run (5.0f); }}, // $walk10
	{fnum::shal_run10, 33, fnum::shal_run11, [] (Ent) { qc::ai_run (0.0f); }}, // $walk11
	{fnum::shal_run11, 34, fnum::shal_run12, [] (Ent) { qc::ai_run (4.0f); }}, // $walk12
	{fnum::shal_run12, 23, fnum::shal_run1, [] (Ent) { qc::ai_run (5.0f); }}, // $walk1

	// orig_mon_shalrath.qc:63
	{fnum::shal_attack1, 0, fnum::shal_attack2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, qstr::shalrath_attack_wav, 1.0f, qk::ATTN_NORM); qc::ai_face (self); }}, // $attack1
	{fnum::shal_attack2, 1, fnum::shal_attack3, [] (Ent self) { qc::ai_face (self); }}, // $attack2
	{fnum::shal_attack3, 2, fnum::shal_attack4, [] (Ent self) { qc::ai_face (self); }}, // $attack3
	{fnum::shal_attack4, 3, fnum::shal_attack5, [] (Ent self) { qc::ai_face (self); }}, // $attack4
	{fnum::shal_attack5, 4, fnum::shal_attack6, [] (Ent self) { qc::ai_face (self); }}, // $attack5
	{fnum::shal_attack6, 5, fnum::shal_attack7, [] (Ent self) { qc::ai_face (self); }}, // $attack6
	{fnum::shal_attack7, 6, fnum::shal_attack8, [] (Ent self) { qc::ai_face (self); }}, // $attack7
	{fnum::shal_attack8, 7, fnum::shal_attack9, [] (Ent self) { qc::ai_face (self); }}, // $attack8
	{fnum::shal_attack9, 8, fnum::shal_attack10, [] (Ent self) { qc::ShalMissile (self); }}, // $attack9
	{fnum::shal_attack10, 9, fnum::shal_attack11, [] (Ent self) { qc::ai_face (self); }}, // $attack10
	{fnum::shal_attack11, 10, fnum::shal_run1}, // $attack11

	// orig_mon_shalrath.qc:81
	{fnum::shal_shove1, 36, fnum::shal_shove2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, qstr::shalrath_attack_wav, 1.0f, qk::ATTN_NORM); qc::ai_face (self); }}, // $shove1
	{fnum::shal_shove2, 37, fnum::shal_shove3, [] (Ent self) { qc::ai_face (self); }}, // $shove2
	{fnum::shal_shove3, 38, fnum::shal_shove4, [] (Ent self) { qc::ai_face (self); }}, // $shove3
	{fnum::shal_shove4, 39, fnum::shal_shove5, [] (Ent self) { qc::ai_face (self); }}, // $shove4
	{fnum::shal_shove5, 40, fnum::shal_shove6, [] (Ent) { qc::VR_EnemyShove_Hit (); }}, // $shove5
	{fnum::shal_shove6, 41, fnum::shal_shove7}, // $shove6
	{fnum::shal_shove7, 42, fnum::shal_run1}, // $shove7

	// orig_mon_shalrath.qc:92
	{fnum::shal_pain1, 11, fnum::shal_pain2}, // $pain1
	{fnum::shal_pain2, 12, fnum::shal_pain3}, // $pain2
	{fnum::shal_pain3, 13, fnum::shal_pain4}, // $pain3
	{fnum::shal_pain4, 14, fnum::shal_pain5}, // $pain4
	{fnum::shal_pain5, 15, fnum::shal_run1}, // $pain5

	// orig_mon_shalrath.qc:98
	{fnum::shal_death1, 16, fnum::shal_death2}, // $death1
	{fnum::shal_death2, 17, fnum::shal_death3}, // $death2
	{fnum::shal_death3, 18, fnum::shal_death4}, // $death3
	{fnum::shal_death4, 19, fnum::shal_death5}, // $death4
	{fnum::shal_death5, 20, fnum::shal_death6}, // $death5
	{fnum::shal_death6, 21, fnum::shal_death7}, // $death6
	{fnum::shal_death7, 22, fnum::shal_death7, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death7
};
// clang-format on
extern const game::FrameTable orig_mon_shalrath_frames {frames_orig_mon_shalrath, (int)Q_COUNTOF (frames_orig_mon_shalrath)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void shalrath_pain ()
{
	float* const qg = qcvm->globals;
	qc::shalrath_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void shalrath_die ()
{
	float* const qg = qcvm->globals;
	qc::shalrath_die (game::self ());
	QCPP_DONEG ();
}
void ShalMissile ()
{
	float* const qg = qcvm->globals;
	qc::ShalMissile (game::self ());
	QCPP_DONEG ();
}
void ShalHome ()
{
	float* const qg = qcvm->globals;
	qc::ShalHome (game::self ());
	QCPP_DONEG ();
}
void ShalMissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::ShalMissileTouch ();
	QCPP_DONEG ();
}
void monster_shalrath ()
{
	float* const qg = qcvm->globals;
	qc::monster_shalrath (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
