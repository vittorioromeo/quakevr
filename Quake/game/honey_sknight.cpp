// honey_sknight.cpp -- the game code of QuakeC's honey_sknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "gview/honey_sknight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sknight_spears_do = 8407;
constexpr int sknight_spears_do_if = 8408;
constexpr int sknight_spears_do_if_not = 8409;
constexpr int IS_PARENTED = 8410;
constexpr int getSpearOffset = 8411;
constexpr int sknight_reset_spears_think2 = 8412;
constexpr int sknight_reset_spears_think = 8413;
constexpr int sknight_reset_spears = 8414;
constexpr int sknight_move_spears_think = 8415;
constexpr int sknight_move_spears = 8416;
constexpr int sknight_getNextSpearPos = 8417;
constexpr int sknight_spears_orbit = 8418;
constexpr int sknight_star_attack_end_think = 8419;
constexpr int sknight_star_attack_end = 8420;
constexpr int sknight_star_attack_begin_think = 8421;
constexpr int sknight_star_attack_begin = 8422;
constexpr int sknight_setup_spears = 8423;
constexpr int sknight_die = 8424;
constexpr int monster_sknight = 8425;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int flymonster_start = 2456;
constexpr int hknight_stand1 = 5329;
constexpr int hknight_run1 = 5358;
constexpr int hknight_die = 5392;
constexpr int hknight_magicc1 = 5420;
constexpr int sknight_spearpos_init = 8406;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_grunt_wav {55567}; // "hknight/grunt.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm hknight_slash1_wav {55565}; // "hknight/slash1.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm progs_spear_mdl {62961}; // "progs/spear.mdl"
constexpr game::StrImm spear {59881}; // "spear"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_sknight.qc:37
void sknight_spears_do (game::Fn call)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_do);
	int oself = G->self.ofs ();
	G->self = Ent (bi::find (G->world, fld::classname, qstr::spear).ofs ());
	while (frame.turn () && G->self)
	{
		QCALLD (call);
		G->self = Ent (bi::find (G->self, fld::classname, qstr::spear).ofs ());
	}
	G->self = Ent (oself);
}

// honey_sknight.qc:50
void sknight_spears_do_if (game::Fn conditional, game::Fn call)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_do_if);
	int spear = bi::find (G->world, fld::classname, qstr::spear).ofs ();
	int oself = G->self.ofs ();
	while (frame.turn () && spear)
	{
		G->self = Ent (spear);
		if (QCALLDF (conditional) != 0.0f)
		{
			QCALLD (call);
		}
		spear = bi::find (Ent (spear), fld::classname, qstr::spear).ofs ();
	}
	G->self = Ent (oself);
}

// honey_sknight.qc:66
void sknight_spears_do_if_not (game::Fn conditional, game::Fn call)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_do_if_not);
	int spear = bi::find (G->world, fld::classname, qstr::spear).ofs ();
	int oself = G->self.ofs ();
	while (frame.turn () && spear)
	{
		G->self = Ent (spear);
		QCALLD (conditional);
		if (F (OFS_RETURN) == 0.0f)
		{
			QCALLD (call);
		}
		spear = bi::find (Ent (spear), fld::classname, qstr::spear).ofs ();
	}
	G->self = Ent (oself);
}

// honey_sknight.qc:82
float IS_PARENTED_ (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::IS_PARENTED);
	int t0 = QI (QCPP_SEQ (self->classname, qstr::spear));
	if (t0)
	{
		self.set (&qfields::flags, qk::SPEAR_STATE_PARENTED);
	}
	return QF (t0) && qk::SPEAR_STATE_PARENTED;
}

// honey_sknight.qc:90
glm::vec3 getSpearOffset (glm::vec3 o, glm::vec3 a, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getSpearOffset);
	// Why?
	a.x = a.x * -1.0f;
	bi::makevectors (a);
	glm::vec3 dir = qbi::normalize (G->v_forward) * d;
	return o + dir;
}

// honey_sknight.qc:107
void sknight_reset_spears_think2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_reset_spears_think2);
	glm::vec3 d = E (self->owner)->origin + self->pos1;
	// SUB_CalcMoveRotateTime(d, SKNIGHT_MOVETIME / 4 , self.pos2, SUB_Null);
	qc::SUB_CalcMoveRotateTime (self, d, G->SKNIGHT_MOVETIME_ / 4.0f, self->pos2, game::Fn (fnum::SUB_Null));
}

// honey_sknight.qc:116
void sknight_reset_spears_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_reset_spears_think);
	glm::vec3 d = E (self->owner)->origin + self->pos1;
	d = qc::getSpearOffset (d, self->pos2, -192.0f);
	// SUB_CalcMoveSpline(d, self.pos2, 3 * SKNIGHT_MOVETIME / 4, 192, '0 0 0', sknight_reset_spears_think2);
	qc::SUB_CalcMoveSpline (self,
	                        d,
	                        self->pos2,
	                        (3.0f * G->SKNIGHT_MOVETIME_) / 4.0f,
	                        192.0f,
	                        glm::vec3 (0.0f, 0.0f, 0.0f),
	                        game::Fn (fnum::sknight_reset_spears_think2));
}

// honey_sknight.qc:129
void sknight_reset_spears (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_reset_spears);
	// SKNIGHT_MOVETIME = t;
	G->SKNIGHT_MOVETIME_ = t;
	qc::sknight_spears_do (game::Fn (fnum::sknight_reset_spears_think));
}

// honey_sknight.qc:139
void sknight_move_spears_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_move_spears_think);
	glm::vec3 d = self->origin + E (self->owner)->dest;
	qc::SUB_CalcMoveRotate (self, d, qk::SKNIGHT_SPEED, self->angles, game::Fn (fnum::SUB_Null));
}

// honey_sknight.qc:146
void sknight_move_spears (glm::vec3 offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_move_spears);
	const Ent self = game::self ();
	self.set (&qfields::dest, offset);
	qc::sknight_spears_do (game::Fn (fnum::sknight_move_spears_think));
}

// honey_sknight.qc:156
glm::vec3 sknight_getNextSpearPos (glm::vec3 center, glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_getNextSpearPos);
	bi::makevectors (ang);
	glm::vec3 org = center;
	glm::vec3 vx = G->v_forward * qk::SKNIGHT_RADIUS;
	glm::vec3 vy = G->v_right * qk::SKNIGHT_RADIUS;
	// + vz;
	org = vx + vy;
	return org + center;
}

// honey_sknight.qc:171
void sknight_spears_orbit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spears_orbit);
	glm::vec3 ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	ang.y = ((self->cnt / qk::SKNIGHT_NUMSPEARS) * 360.0f) + (G->time * qk::SKNIGHT_SPEED);
	glm::vec3 center = E (self->owner)->origin;
	glm::vec3 nOrg = qc::sknight_getNextSpearPos (center, ang);
	ang.y = ang.y - 90.0f;
	ang.z = 90.0f;
	qc::SUB_CalcMoveRotateTime (self, nOrg, 0.100000001f, ang, game::Fn (fnum::sknight_spears_orbit));
}

// honey_sknight.qc:188
void sknight_star_attack_end_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_end_think);
	[[maybe_unused]] glm::vec3 ang;
	ang = self->angles;
	glm::vec3 dir = self->origin - E (self->owner)->origin;
	dir = qbi::normalize (dir);
	dir = dir * 384.0f;
	dir = dir + E (self->owner)->origin;
	qc::SUB_CalcMoveRotate (self, dir, qk::SKNIGHT_SPEED, self->angles, game::Fn (fnum::SUB_Null));
}

// honey_sknight.qc:203
void sknight_star_attack_end ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_end);
	const Ent self = game::self ();
	qc::sknight_spears_do (game::Fn (fnum::sknight_star_attack_end_think));
	self.set (&qfields::state, qk::SK_STATE_DOWN);
}

// honey_sknight.qc:209
void sknight_star_attack_begin_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_begin_think);
	glm::vec3 ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	ang.y = ((self->cnt / qk::SKNIGHT_NUMSPEARS) * 360.0f) + ((G->time + 0.899999976f) * qk::SKNIGHT_SPEED);
	glm::vec3 center = E (self->owner)->origin;
	glm::vec3 nOrg = qc::sknight_getNextSpearPos (center, ang);
	ang.y = ang.y - 90.0f;
	ang.z = 90.0f;
	qc::SUB_CalcMoveRotateTime (self, nOrg, 1.0f, ang, game::Fn (fnum::sknight_spears_orbit));
}

// honey_sknight.qc:223
void sknight_star_attack_begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_star_attack_begin);
	const Ent self = game::self ();
	qc::sknight_spears_do (game::Fn (fnum::sknight_star_attack_begin_think));
	self.set (&qfields::state, qk::SK_STATE_SATTACK);
}

// honey_sknight.qc:232
void sknight_setup_spears (Ent sknight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_setup_spears);
	[[maybe_unused]] glm::vec3 dOrg;
	dOrg = E (sknight)->origin;
	float i = 0.0f;
	while (frame.turn () && (i < qk::SKNIGHT_NUMSPEARS))
	{
		int spear = bi::spawn ().ofs ();
		Ent (spear).set (&qfields::classname, qstr::spear);
		Ent (spear).set (&qfields::cnt, i);
		Ent (spear).set (&qfields::solid, qk::SOLID_NOT);
		Ent (spear).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		Ent (spear).set (&qfields::owner, sknight);
		Ent (spear).set (&qfields::flags, qk::SPEAR_STATE_PARENTED);
		bi::setmodel (Ent (spear), qstr::progs_spear_mdl);
		bi::setsize (Ent (spear), glm::vec3 (-1.0f, -1.0f, -34.0f), glm::vec3 (1.0f, 1.0f, 37.0f));
		i = i + 1.0f;
	}
	qc::sknight_spears_do (game::Fn (fnum::sknight_spearpos_init));
	qc::sknight_reset_spears (0.200000003f);
}

// honey_sknight.qc:266
void sknight_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_die);
	if (self->health < -40.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		qc::ThrowHead (self, qstr::progs_h_hellkn_mdl, self->health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::hknight_death1_wav, 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, -1.0f);
}

/*QUAKED monster_sknight (1 0 0) (-16 -16 -24) (16 16 40)
    Only one per level please!
*/
// honey_sknight.qc:288
void monster_sknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_sknight);
	const Ent self = game::self ();
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	bi::precache_model2 (qstr::progs_hknight_mdl);
	bi::precache_model2 (qstr::progs_k_spike_mdl);
	bi::precache_model2 (qstr::progs_h_hellkn_mdl);
	bi::precache_model2 (qstr::progs_spear_mdl);
	bi::precache_model2 (qstr::progs_s_light_spr);
	bi::precache_model2 (qstr::progs_s_bubble_spr);
	bi::precache_sound2 (qstr::hknight_attack1_wav);
	bi::precache_sound2 (qstr::hknight_death1_wav);
	bi::precache_sound2 (qstr::hknight_pain1_wav);
	bi::precache_sound2 (qstr::hknight_sight1_wav);
	// used by C code, so don't sound2
	bi::precache_sound (qstr::hknight_hit_wav);
	bi::precache_sound2 (qstr::hknight_slash1_wav);
	bi::precache_sound2 (qstr::hknight_idle_wav);
	bi::precache_sound2 (qstr::hknight_grunt_wav);
	bi::precache_sound (qstr::knight_sword1_wav);
	bi::precache_sound (qstr::knight_sword2_wav);
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE) && !self->cnt)
	{
		self.set (&qfields::cnt, -1.0f);
	}
	self.set (&qfields::health, 250.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::hknight_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_run, game::Fn (fnum::hknight_run1));
	self.set (&qfields::th_melee, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_missile, game::Fn (fnum::hknight_magicc1));
	self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	self.set (&qfields::th_die, game::Fn (fnum::hknight_die));
	self.set (&qfields::state, qk::SK_STATE_SLEEPING);
	qc::sknight_setup_spears (G->self);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		G->total_monsters = G->total_monsters + 1.0f;
		self.set (&qfields::movetype, qk::MOVETYPE_STEP);
		self.set (&qfields::use, game::Fn (fnum::flymonster_start));
	}
	else
	{
		qc::flymonster_start (self);
	}
	bi::setmodel (G->self, qstr::progs_hknight_mdl);
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
