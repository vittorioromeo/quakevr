// dw_monsters.cpp -- the game code of QuakeC's dwell/dw_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/orig_mon_ogre.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int cnt = 519;
constexpr int rad_time = 487;
constexpr int enemy = 75;
constexpr int pain_finished = 476;
constexpr int classname = 28;
constexpr int dw_mon = 847;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int movetype = 8;
constexpr int flags = 76;
constexpr int velocity_z = 18;
constexpr int effects = 32;
constexpr int owner = 95;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int attack_finished = 475;
constexpr int ammo_rockets = 56;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int vr_th_checkattack = 839;
constexpr int yaw_speed = 86;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
} // namespace qb
} // namespace

namespace qc
{

// dwell/dw_monsters.qc:13
void dw_kami_stand ()
{
	QCPP_ENTERF(24553, 7);
	// void() dw_kami_stand = { DW_Seq(24, 48, DW_AI_STAND, 0, __NULL__, __NULL__); };
	F(OFS_PARM0) = 24.0f;
	F(OFS_PARM1) = 48.0f;
	F(OFS_PARM2) = G->TRUE_;
	F(OFS_PARM3) = 0.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(829514, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:16
void dw_kami_explode ()
{
	QCPP_ENTERF(24554, 2);
	// DW_Boom(self.origin); // (the explosion's sight: BecomeExplosion alone drew none, his note 2026-11-21)
	QSETV(OFS_PARM0, E(G->self)->origin);
	QCPP_CALL(829517, 1, qct::DW_Boom);
	// sound(self, CHAN_VOICE, "zombie/z_gib.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55619, "zombie/z_gib.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(829523, 5, qct::sound);
	// ThrowGib("progs/gib3.mdl", -60);
	I(OFS_PARM0) = QSTR(53704, "progs/gib3.mdl");
	F(OFS_PARM1) = -60.0f;
	QCPP_CALL(829526, 2, qct::ThrowGib);
	// ThrowGib("progs/gib3.mdl", -60);
	I(OFS_PARM0) = QSTR(53704, "progs/gib3.mdl");
	F(OFS_PARM1) = -60.0f;
	QCPP_CALL(829529, 2, qct::ThrowGib);
	// ThrowGib("progs/gib1.mdl", -60);
	I(OFS_PARM0) = QSTR(53702, "progs/gib1.mdl");
	F(OFS_PARM1) = -60.0f;
	QCPP_CALL(829532, 2, qct::ThrowGib);
	// DW_Blast(self, self, 60, 190);
	I(OFS_PARM0) = G->self;
	I(OFS_PARM1) = G->self;
	F(OFS_PARM2) = 60.0f;
	F(OFS_PARM3) = 190.0f;
	QCPP_CALL(829537, 4, qct::DW_Blast);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(55486, "weapons/r_exp3.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(829543, 5, qct::sound);
	// BecomeExplosion();
	QCPP_CALL(829544, 0, qct::BecomeExplosion);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:28
void dw_kami_die ()
{
	QCPP_ENTERF(24555, 3);
	// if(self.think == dw_kami_explode) { return; }
	if (E(G->self)->think == G->dw_kami_explode)
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 829550, 0.0f);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 829552, 0.0f);
	// self.think = dw_kami_explode;
	QSETI(G->self, fld::think, 829554, G->dw_kami_explode);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 829557, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:40
float dw_kami_reached (int e)
{
	QCPP_ENTERF(24556, 7);
	float t7 = F(87952); // (read before written on a path: the VM's slot)
	float t6;
	glm::vec3 lo, hi;
	// vector lo = self.absmin - '8 8 8', hi = self.absmax + '8 8 8';
	lo = E(G->self)->absmin - glm::vec3(8.0f, 8.0f, 8.0f);
	hi = E(G->self)->absmax + glm::vec3(8.0f, 8.0f, 8.0f);
	// if(e.absmin_x <= hi_x && e.absmax_x >= lo_x && e.absmin_y <= hi_y && e.absmax_y >= lo_y && e.absmin_z <= hi_z &&
	t6 = E(e)->absmin.x <= hi.x;
	if (QI(t6))
	{
		t7 = E(e)->absmax.x >= lo.x;
	}
	t6 = t6 && t7;
	if (QI(t6))
	{
		t7 = E(e)->absmin.y <= hi.y;
	}
	t6 = t6 && t7;
	if (QI(t6))
	{
		t7 = E(e)->absmax.y >= lo.y;
	}
	t6 = t6 && t7;
	if (QI(t6))
	{
		t7 = E(e)->absmin.z <= hi.z;
	}
	t6 = t6 && t7;
	if (QI(t6))
	{
		// e.absmax_z >= lo_z)
		t7 = E(e)->absmax.z >= lo.z;
	}
	if (t6 && t7)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return vlen(VR_AI_Origin(e) - self.origin) < 64;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(e));
	t6 = qbi::vlen(QV(OFS_RETURN) - E(G->self)->origin) < 64.0f;
	return QRET(t6);
}

// dwell/dw_monsters.qc:53
void dw_kami_runev ()
{
	QCPP_ENTERF(24557, 2);
	int t1 = I(87952); // (read before written on a path: the VM's slot)
	int t0;
	// if(!self.enemy) { return; }
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if(dw_kami_reached(self.enemy))
	t0 = QI(qc::dw_kami_reached(QI(QF(E(G->self)->enemy))) != 0.0f);
	if (t0)
	{
		// Killed(self, self.enemy);
		qc::Killed(G->self, QI(QF(E(G->self)->enemy)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.cnt <= 0)
	if (E(G->self)->cnt <= 0.0f)
	{
		// sound(self, CHAN_VOICE, "kamikaze/kami_scream.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(76202, "kamikaze/kami_scream.wav"), 1.0f, G->TRUE_);
		// self.cnt = 6;
		QSETF(G->self, fld::cnt, 829615, 6.0f);
		// else { self.cnt = self.cnt - 1; }
	}
	else
	{
		t1 = QCPP_ADDRESS(G->self, fld::cnt, 829620);
		QCPP_STOREP(t1, QI(E(G->self)->cnt - 1.0f));
		// if(!self.rad_time) { self.rad_time = time + 60; }
	}
	if (!QI(E(G->self)->rad_time))
	{
		t1 = QCPP_ADDRESS(G->self, fld::rad_time, 829625);
		QCPP_STOREP(t1, QI(G->time + 60.0f));
	}
	// if(time >= self.rad_time && !visible(self.enemy))
	t0 = QI(G->time >= E(G->self)->rad_time);
	if (t0)
	{
		t1 = QI(!qc::visible(QI(QF(E(G->self)->enemy))));
	}
	if (QF(t0) && QF(t1))
	{
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 829635, G->world);
		// self.rad_time = 0;
		QSETF(G->self, fld::rad_time, 829637, 0.0f);
		// self.th_stand();
		QCALLD(E(G->self)->th_stand);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:75
void dw_kami_run ()
{
	QCPP_ENTERF(24558, 7);
	// void() dw_kami_run = { DW_Seq(0, 10, DW_AI_RUN, 28, dw_kami_runev, __NULL__); };
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 10.0f;
	F(OFS_PARM2) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	F(OFS_PARM3) = 28.0f;
	I(OFS_PARM4) = G->dw_kami_runev;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(829648, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:78
void dw_kami_pain (int, float)
{
	QCPP_ENTERF(24559, 6);
	float r;
	// self.rad_time = time + 60;
	QSETF(G->self, fld::rad_time, 829651, G->time + 60.0f);
	// if(self.pain_finished > time) { return; }
	if (E(G->self)->pain_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 1.5;
	QSETF(G->self, fld::pain_finished, 829658, G->time + 1.5f);
	// sound(self, CHAN_VOICE, "kamikaze/kami_pain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(76203, "kamikaze/kami_pain.wav"), 1.0f, G->TRUE_);
	// float r = random();
	r = qbi::random();
	// if(r < 0.34)      { DW_Seq(49, 57, DW_AI_NONE, 0, __NULL__, DW_Run); }
	if (r < 0.340000004f)
	{
		qc::DW_Seq(49.0f, 57.0f, G->cVR_OffHand, 0.0f, QI(0.0f), G->DW_Run);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(r < 0.67) { DW_Seq(59, 67, DW_AI_NONE, 0, __NULL__, DW_Run); }
	if (r < 0.670000017f)
	{
		qc::DW_Seq(59.0f, 67.0f, G->cVR_OffHand, 0.0f, QI(0.0f), G->DW_Run);
		// };
		QCPP_LEAVE(); return;
	}
	// else              { DW_Seq(69, 77, DW_AI_NONE, 0, __NULL__, DW_Run); }
	qc::DW_Seq(69.0f, 77.0f, G->cVR_OffHand, 0.0f, QI(0.0f), G->DW_Run);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:89
void dw_kami_walk ()
{
	QCPP_ENTERF(24560, 7);
	// void() dw_kami_walk = { DW_Seq(11, 23, DW_AI_WALK, 3, __NULL__, __NULL__); };
	F(OFS_PARM0) = 11.0f;
	F(OFS_PARM1) = 23.0f;
	F(OFS_PARM2) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 3.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(829702, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

/*dw:QUAKED monster_kamikaze (1 0 0) (-16 -16 -24) (16 16 24) AMBUSH
Dwell's Kamikaze: 40 health; runs screaming at its enemy and bursts on contact (60 near, nothing at 190 units).
*/
// dwell/dw_monsters.qc:95
void dw_monster_kamikaze ()
{
	QCPP_ENTERF(24561, 1);
	float t0;
	// if(!DW_SpawnOk()) { return; }
	t0 = qc::DW_SpawnOk();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/e1/mon_kami.mdl");
	QBUILTIN(qb::precache_model, QSTR(56467, "progs/e1/mon_kami.mdl"));
	// precache_sound("kamikaze/kami_idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(76204, "kamikaze/kami_idle.wav"));
	// precache_sound("kamikaze/kami_scream.wav");
	QBUILTIN(qb::precache_sound, QSTR(76202, "kamikaze/kami_scream.wav"));
	// precache_sound("kamikaze/kami_pain.wav");
	QBUILTIN(qb::precache_sound, QSTR(76203, "kamikaze/kami_pain.wav"));
	// precache_sound("zombie/z_gib.wav");
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// self.classname = "monster_kamikaze";
	QSETI(G->self, fld::classname, 829723, QSTR(55779, "monster_kamikaze"));
	// self.dw_mon = DW_MON_KAMIKAZE;
	QSETF(G->self, fld::dw_mon, 829725, G->TRUE_);
	// self.health = 40;
	QSETF(G->self, fld::health, 829727, 40.0f);
	// self.th_stand = dw_kami_stand;
	QSETI(G->self, fld::th_stand, 829729, G->dw_kami_stand);
	// self.th_walk = dw_kami_walk;
	QSETI(G->self, fld::th_walk, 829731, G->dw_kami_walk);
	// self.th_run = dw_kami_run;
	QSETI(G->self, fld::th_run, 829733, G->dw_kami_run);
	// self.th_pain = dw_kami_pain;
	QSETI(G->self, fld::th_pain, 829735, G->dw_kami_pain);
	// self.th_die = dw_kami_die;
	QSETI(G->self, fld::th_die, 829737, G->dw_kami_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 829740, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 829742, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/e1/mon_kami.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56467, "progs/e1/mon_kami.mdl"));
	// setsize(self, '-16 -16 -24', '16 16 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 24.0f));
	// DW_MonsterRow();
	qc::DW_MonsterRow();
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:125
void dw_brute_standev ()
{
	QCPP_ENTERF(24562, 1);
	int ternary;
	bool t0;
	// if(random() < 0.02) { sound(self, CHAN_VOICE, random() < 0.5 ? "brute/idle1.wav" : "brute/idle2.wav", 1, ATTN_IDLE); }
	t0 = qbi::random() < 0.0199999996f;
	if (t0)
	{
		t0 = qbi::random() < 0.5f;
		if (t0)
		{
			ternary = QSTR(76205, "brute/idle1.wav");
		}
		else
		{
			ternary = QSTR(76206, "brute/idle2.wav");
		}
		qc::sound(G->self, G->VR_ATT_DAGGER_, ternary, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:128
void dw_brute_stand ()
{
	QCPP_ENTERF(24563, 7);
	// void() dw_brute_stand = { DW_Seq(0, 20, DW_AI_STAND, 0, dw_brute_standev, __NULL__); };
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 20.0f;
	F(OFS_PARM2) = G->TRUE_;
	F(OFS_PARM3) = 0.0f;
	I(OFS_PARM4) = G->dw_brute_standev;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(829776, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:129
void dw_brute_walk ()
{
	QCPP_ENTERF(24564, 7);
	// void() dw_brute_walk = { DW_Seq(76, 98, DW_AI_WALK, 3, __NULL__, __NULL__); };
	F(OFS_PARM0) = 76.0f;
	F(OFS_PARM1) = 98.0f;
	F(OFS_PARM2) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 3.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(829784, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:130
void dw_brute_run ()
{
	QCPP_ENTERF(24565, 7);
	// void() dw_brute_run = { DW_Seq(99, 108, DW_AI_RUN, 9, __NULL__, __NULL__); };
	F(OFS_PARM0) = 99.0f;
	F(OFS_PARM1) = 108.0f;
	F(OFS_PARM2) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	F(OFS_PARM3) = 9.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(829792, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:133
void dw_brute_punch ()
{
	QCPP_ENTERF(24566, 3);
	int t1 = I(87952); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if(!self.enemy || vlen(self.enemy.origin - self.origin) > 100 || !CanDamage(self.enemy, self)) { return; }
	t0 = QI(QCPP_ENOT(E(G->self)->enemy));
	if (!t0)
	{
		t1 = QI(qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin) > 100.0f);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(!qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self));
	}
	if (QF(t0) || QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.enemy.flags & FL_ONGROUND)
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.enemy.flags = self.enemy.flags - FL_ONGROUND;
		QSETF(E(G->self)->enemy, fld::flags, 829821, E(E(G->self)->enemy)->flags - G->FL_ONGROUND_);
		// self.enemy.velocity_z = self.enemy.velocity_z + 270;
		QSETF(E(G->self)->enemy, fld::velocity_z, 829827, E(E(G->self)->enemy)->velocity.z + 270.0f);
	}
	// T_Damage(self.enemy, self, self, 60);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, 60.0f);
	// sound(self, CHAN_WEAPON, "shambler/smack.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55603, "shambler/smack.wav"), 1.0f, G->TRUE_);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// SpawnMeatSpray(self.origin + v_forward * 16, crandom() * 100 * v_right);
	v0 = E(G->self)->origin + (G->v_forward * 16.0f);
	t0 = QI(qc::crandom() * 100.0f);
	qc::SpawnMeatSpray(v0, QF(t0) * G->v_right);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:148
void dw_brute_grenade (float hand, float spray)
{
	QCPP_ENTERF(24567, 2);
	float side, ternary;
	int g_, t0;
	glm::vec3 org, v0;
	// if(!self.enemy) { return; }
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// vector org = self.origin + v_forward * 10 + v_up * 40;
	v0 = E(G->self)->origin + (G->v_forward * 10.0f);
	org = v0 + (G->v_up * 40.0f);
	// float side = spray ? -5 + random() * 30 : 0;
	if (spray != 0.0f)
	{
		t0 = QI(qbi::random() * 30.0f);
		ternary = -5.0f + QF(t0);
	}
	else
	{
		ternary = 0.0f;
	}
	side = ternary;
	// if(hand == 1) { org = org - v_right * 12; }
	if (hand == 1.0f)
	{
		org = org - (G->v_right * 12.0f);
		// else if(hand == 2) { org = org + v_right * 38; side = -side; }
	}
	else if (hand == 2.0f)
	{
		org = org + (G->v_right * 38.0f);
		side = 0.0f - side;
		// else if(random() < 0.5) { side = -side; }
	}
	else
	{
		t0 = QI(qbi::random() < 0.5f);
		if (t0)
		{
			side = 0.0f - side;
		}
		// self.effects = self.effects | EF_MUZZLEFLASH;
	}
	QSETF(G->self, fld::effects, 829887, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "brute/shoot.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(76207, "brute/shoot.wav"), 1.0f, G->TRUE_);
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// g.owner = self;
	QSETI(g_, fld::owner, 829897, G->self);
	// VR_AI_Tag(g);
	qc::VR_AI_Tag(g_);
	// g.movetype = MOVETYPE_BOUNCE;
	QSETF(g_, fld::movetype, 829901, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_BBOX;
	QSETF(g_, fld::solid, 829903, G->VR_ATT_DAGGER_);
	// g.classname = "ogre_grenade";
	QSETI(g_, fld::classname, 829905, QSTR(56879, "ogre_grenade"));
	// setmodel(g, "progs/grenade.mdl");
	QBUILTIN(qb::setmodel, g_, QSTR(54214, "progs/grenade.mdl"));
	// setsize(g, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(g, org);
	QBUILTIN(qb::setorigin, g_, org);
	// OgreGrenadeAim(g); // (our ogre's lob, shared: Z-aware toward its enemy)
	qc::OgreGrenadeAim(g_);
	// g.velocity = normalize(g.velocity) * 632 + v_right * (side * 11);
	v0 = qbi::normalize(E(g_)->velocity) * 632.0f;
	v0 = v0 + (G->v_right * (side * 11.0f));
	QSETV3(g_, fld::velocity, 829925, v0);
	// g.avelocity = '300 300 300';
	QSETV3(g_, fld::avelocity, 829927, glm::vec3(300.0f, 300.0f, 300.0f));
	// g.angles = vectoangles(g.velocity);
	QBUILTIN(qb::vectoangles, E(g_)->velocity);
	QSETV3(g_, fld::angles, 829931, QV(OFS_RETURN));
	// g.touch = OgreGrenadeTouch;
	QSETI(g_, fld::touch, 829933, G->OgreGrenadeTouch);
	// g.think = OgreGrenadeExplode;
	QSETI(g_, fld::think, 829935, G->OgreGrenadeExplode);
	// g.nextthink = time + VR_Grenade_Fuse();
	F(OFS_RETURN) = qc::VR_Grenade_Fuse();
	QSETF(g_, fld::nextthink, 829939, G->time + F(OFS_RETURN));
	// VR_Grenade_Make(g, OgreGrenadeExplode, g.nextthink - time, FALSE);
	qc::VR_Grenade_Make(g_, G->OgreGrenadeExplode, E(g_)->nextthink - G->time, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:178
void dw_brute_grenaev ()
{
	QCPP_ENTERF(24568, 3);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.frame == 120) { dw_brute_grenade(1, 0); }
	if (E(G->self)->frame == 120.0f)
	{
		qc::dw_brute_grenade(1.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 121 || self.frame == 122) { dw_brute_grenade(1, 1); }
	t0 = E(G->self)->frame == 121.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 122.0f;
	}
	if (t0 || t1)
	{
		qc::dw_brute_grenade(1.0f, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 131) { dw_brute_grenade(2, 0); }
	if (E(G->self)->frame == 131.0f)
	{
		qc::dw_brute_grenade(2.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 132 || self.frame == 133) { dw_brute_grenade(2, 1); }
	t0 = E(G->self)->frame == 132.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 133.0f;
	}
	if (t0 || t1)
	{
		qc::dw_brute_grenade(2.0f, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 140) { self.attack_finished = time + 1 + 2 * random(); }
	if (E(G->self)->frame == 140.0f)
	{
		t0 = G->time + 1.0f;
		t1 = 2.0f * qbi::random();
		t0 = t0 + t1;
		QSETF(G->self, fld::attack_finished, 829992, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:186
void dw_brute_grenbev ()
{
	QCPP_ENTERF(24569, 3);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.frame == 151 || self.frame == 161) { dw_brute_grenade(3, 0); }
	t0 = E(G->self)->frame == 151.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 161.0f;
	}
	if (t0 || t1)
	{
		qc::dw_brute_grenade(3.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 152 || self.frame == 153 || self.frame == 162 || self.frame == 163) { dw_brute_grenade(3, 1); }
	t0 = E(G->self)->frame == 152.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 153.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 162.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 163.0f;
	}
	if (t0 || t1)
	{
		qc::dw_brute_grenade(3.0f, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 175) { self.attack_finished = time + 1 + 2 * random(); }
	if (E(G->self)->frame == 175.0f)
	{
		t0 = G->time + 1.0f;
		t1 = 2.0f * qbi::random();
		t0 = t0 + t1;
		QSETF(G->self, fld::attack_finished, 830032, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:192
void dw_brute_missile ()
{
	QCPP_ENTERF(24570, 1);
	bool t0;
	// if(random() < 0.5) { DW_Seq(112, 140, DW_AI_FACE, 0, dw_brute_grenaev, DW_Run); }
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		qc::DW_Seq(112.0f, 140.0f, G->AID_LAVA_NAILS_, 0.0f, G->dw_brute_grenaev, G->DW_Run);
		// };
		QCPP_LEAVE(); return;
	}
	// else               { DW_Seq(145, 175, DW_AI_FACE, 0, dw_brute_grenbev, DW_Run); }
	qc::DW_Seq(145.0f, 175.0f, G->AID_LAVA_NAILS_, 0.0f, G->dw_brute_grenbev, G->DW_Run);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:198
void dw_brute_meleeev ()
{
	QCPP_ENTERF(24571, 3);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.frame == 178 || self.frame == 190) { sound(self, CHAN_WEAPON, "brute/meleeswing.wav", 1, ATTN_NORM); }
	t0 = E(G->self)->frame == 178.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 190.0f;
	}
	if (t0 || t1)
	{
		qc::sound(G->self, G->TRUE_, QSTR(76208, "brute/meleeswing.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 179 || self.frame == 191) { dw_brute_punch(); }
	t0 = E(G->self)->frame == 179.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 191.0f;
	}
	if (t0 || t1)
	{
		qc::dw_brute_punch();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 185 || self.frame == 198) { self.attack_finished = time + 1 + 2 * random(); }
	t0 = E(G->self)->frame == 185.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->frame == 198.0f;
	}
	if (t0 || t1)
	{
		t0 = G->time + 1.0f;
		t1 = 2.0f * qbi::random();
		t0 = t0 + t1;
		QSETF(G->self, fld::attack_finished, 830088, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:204
void dw_brute_melee ()
{
	QCPP_ENTERF(24572, 7);
	// self.cnt = !self.cnt; // (the two swings in turn)
	QSETF(G->self, fld::cnt, 830093, !E(G->self)->cnt);
	// if(self.cnt) { DW_Seq(176, 185, DW_AI_CHARGE, 6, dw_brute_meleeev, DW_Run); }
	if (E(G->self)->cnt != 0.0f)
	{
		qc::DW_Seq(176.0f, 185.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 6.0f, G->dw_brute_meleeev, G->DW_Run);
		// };
		QCPP_LEAVE(); return;
	}
	// else         { DW_Seq(186, 198, DW_AI_CHARGE, 4, dw_brute_meleeev, DW_Run); }
	qc::DW_Seq(186.0f, 198.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 4.0f, G->dw_brute_meleeev, G->DW_Run);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:211
void dw_brute_pain (int, float damage)
{
	QCPP_ENTERF(24573, 3);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	float t0;
	int ternary;
	// if(self.health <= 0 || self.pain_finished > time || random() * 700 > damage) { return; }
	t0 = E(G->self)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->pain_finished > G->time;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qbi::random() * 700.0f;
		t1 = t1 > damage;
	}
	if (t0 || t1)
	{
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 1;
	QSETF(G->self, fld::pain_finished, 830128, G->time + 1.0f);
	// sound(self, CHAN_VOICE, random() < 0.5 ? "brute/injure1.wav" : "brute/injure2.wav", 1, ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		ternary = QSTR(76209, "brute/injure1.wav");
	}
	else
	{
		ternary = QSTR(76210, "brute/injure2.wav");
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, ternary, 1.0f, G->TRUE_);
	// DW_Seq(212, 218, DW_AI_NONE, 0, __NULL__, DW_Run);
	qc::DW_Seq(212.0f, 218.0f, G->cVR_OffHand, 0.0f, QI(0.0f), G->DW_Run);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:219
void dw_brute_dieev ()
{
	QCPP_ENTERF(24574, 3);
	// if(self.frame == 199 || self.frame == 221)
	if (E(G->self)->frame == 199.0f || E(G->self)->frame == 221.0f)
	{
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 830157, 0.0f);
		// self.ammo_rockets = 3;
		QSETF(G->self, fld::ammo_rockets, 830159, 3.0f);
		// DropBackpack();
		qc::DropBackpack();
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:228
void dw_brute_die ()
{
	QCPP_ENTERF(24575, 1);
	float t0;
	int ternary;
	// sound(self, CHAN_VOICE, random() < 0.5 ? "brute/death1.wav" : "brute/death2.wav", 1, ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		ternary = QSTR(76211, "brute/death1.wav");
	}
	else
	{
		ternary = QSTR(76212, "brute/death2.wav");
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, ternary, 1.0f, G->TRUE_);
	// if(self.health < -150)
	if (E(G->self)->health < -150.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// ThrowHead("progs/e2/h_brute.mdl", self.health);
		qc::ThrowHead(QSTR(76148, "progs/e2/h_brute.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() < 0.5) { DW_Seq(199, 211, DW_AI_NONE, 0, dw_brute_dieev, DW_Lie); }
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::DW_Seq(199.0f, 211.0f, G->cVR_OffHand, 0.0f, G->dw_brute_dieev, G->DW_Lie);
		// };
		QCPP_LEAVE(); return;
	}
	// else               { DW_Seq(221, 233, DW_AI_NONE, 0, dw_brute_dieev, DW_Lie); }
	qc::DW_Seq(221.0f, 233.0f, G->cVR_OffHand, 0.0f, G->dw_brute_dieev, G->DW_Lie);
	// };
	QCPP_LEAVE(); return;
}

/*dw:QUAKED monster_brute (1 0 0) (-32 -32 -24) (32 32 64) AMBUSH
Dwell's Brute: 600 health; punches (60, throwing up) and lobs grenade volleys; drops 3 rockets.
*/
// dwell/dw_monsters.qc:247
void dw_monster_brute ()
{
	QCPP_ENTERF(24576, 1);
	float t0;
	// if(!DW_SpawnOk()) { return; }
	t0 = qc::DW_SpawnOk();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/e2/mon_brute.mdl");
	QBUILTIN(qb::precache_model, QSTR(56469, "progs/e2/mon_brute.mdl"));
	// precache_model("progs/e2/h_brute.mdl");
	QBUILTIN(qb::precache_model, QSTR(76148, "progs/e2/h_brute.mdl"));
	// precache_model("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54214, "progs/grenade.mdl"));
	// precache_sound("brute/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(76211, "brute/death1.wav"));
	// precache_sound("brute/death2.wav");
	QBUILTIN(qb::precache_sound, QSTR(76212, "brute/death2.wav"));
	// precache_sound("brute/idle1.wav");
	QBUILTIN(qb::precache_sound, QSTR(76205, "brute/idle1.wav"));
	// precache_sound("brute/idle2.wav");
	QBUILTIN(qb::precache_sound, QSTR(76206, "brute/idle2.wav"));
	// precache_sound("brute/injure1.wav");
	QBUILTIN(qb::precache_sound, QSTR(76209, "brute/injure1.wav"));
	// precache_sound("brute/injure2.wav");
	QBUILTIN(qb::precache_sound, QSTR(76210, "brute/injure2.wav"));
	// precache_sound("brute/meleeswing.wav");
	QBUILTIN(qb::precache_sound, QSTR(76208, "brute/meleeswing.wav"));
	// precache_sound("brute/shoot.wav");
	QBUILTIN(qb::precache_sound, QSTR(76207, "brute/shoot.wav"));
	// precache_sound("brute/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(76213, "brute/sight1.wav"));
	// precache_sound("brute/sight2.wav");
	QBUILTIN(qb::precache_sound, QSTR(76214, "brute/sight2.wav"));
	// precache_sound("shambler/smack.wav");
	QBUILTIN(qb::precache_sound, QSTR(55603, "shambler/smack.wav"));
	// self.classname = "monster_brute";
	QSETI(G->self, fld::classname, 830253, QSTR(55780, "monster_brute"));
	// self.dw_mon = DW_MON_BRUTE;
	QSETF(G->self, fld::dw_mon, 830255, G->VR_ATT_DAGGER_);
	// self.health = 600;
	QSETF(G->self, fld::health, 830257, 600.0f);
	// self.th_stand = dw_brute_stand;
	QSETI(G->self, fld::th_stand, 830259, G->dw_brute_stand);
	// self.th_walk = dw_brute_walk;
	QSETI(G->self, fld::th_walk, 830261, G->dw_brute_walk);
	// self.th_run = dw_brute_run;
	QSETI(G->self, fld::th_run, 830263, G->dw_brute_run);
	// self.th_melee = dw_brute_melee;
	QSETI(G->self, fld::th_melee, 830265, G->dw_brute_melee);
	// self.th_missile = dw_brute_missile;
	QSETI(G->self, fld::th_missile, 830267, G->dw_brute_missile);
	// self.th_pain = dw_brute_pain;
	QSETI(G->self, fld::th_pain, 830269, G->dw_brute_pain);
	// self.th_die = dw_brute_die;
	QSETI(G->self, fld::th_die, 830271, G->dw_brute_die);
	// self.vr_th_checkattack = DW_BruteCheckAttack;
	QSETI(G->self, fld::vr_th_checkattack, 830273, G->DW_BruteCheckAttack);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 830276, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 830278, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/e2/mon_brute.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56469, "progs/e2/mon_brute.mdl"));
	// setsize(self, '-32 -32 -24', '32 32 64');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 64.0f));
	// DW_MonsterRow();
	qc::DW_MonsterRow();
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:289
void dw_exca_stand ()
{
	QCPP_ENTERF(24577, 7);
	// void() dw_exca_stand = { DW_Seq(1, 1, DW_AI_STAND, 0, __NULL__, __NULL__); };
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 1.0f;
	F(OFS_PARM2) = G->TRUE_;
	F(OFS_PARM3) = 0.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(830296, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:290
void dw_exca_walk ()
{
	QCPP_ENTERF(24578, 7);
	// void() dw_exca_walk = { DW_Seq(6, 25, DW_AI_WALK, 8, __NULL__, __NULL__); };
	F(OFS_PARM0) = 6.0f;
	F(OFS_PARM1) = 25.0f;
	F(OFS_PARM2) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 8.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(830304, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:291
void dw_exca_run ()
{
	QCPP_ENTERF(24579, 7);
	// void() dw_exca_run = { DW_Seq(6, 25, DW_AI_RUN, 16, __NULL__, __NULL__); };
	F(OFS_PARM0) = 6.0f;
	F(OFS_PARM1) = 25.0f;
	F(OFS_PARM2) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	F(OFS_PARM3) = 16.0f;
	F(OFS_PARM4) = 0.0f;
	F(OFS_PARM5) = 0.0f;
	QCPP_CALL(830312, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:294
void dw_exca_fireev ()
{
	QCPP_ENTERF(24580, 3);
	glm::vec3 org, dir, v0;
	// if(self.frame == 57) { sound(self, CHAN_WEAPON, "exca/ex_fire.wav", 1, ATTN_NORM); }
	if (E(G->self)->frame == 57.0f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(76215, "exca/ex_fire.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 63 && self.enemy)
	if ((E(G->self)->frame == 63.0f) && QF(E(G->self)->enemy))
	{
		// self.effects = self.effects | EF_MUZZLEFLASH;
		QSETF(G->self, fld::effects, 830331, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
		// vector org = self.origin + '0 0 35';
		org = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 35.0f);
		// vector dir = normalize(VR_AI_Origin(self.enemy) + '0 0 10' - org);
		v0 = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))) + glm::vec3(0.0f, 0.0f, 10.0f);
		dir = qbi::normalize(v0 - org);
		// DW_Missile(org, dir * 700, "progs/e2/proj_crystal.mdl", 40, 40, 6);
		qc::DW_Missile(org, dir * 700.0f, QSTR(76216, "progs/e2/proj_crystal.mdl"), 40.0f, 40.0f, 6.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.frame == 65) { self.attack_finished = time + 1.25; }
	if (E(G->self)->frame == 65.0f)
	{
		QSETF(G->self, fld::attack_finished, 830354, G->time + 1.25f);
	}
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:305
void dw_exca_missile ()
{
	QCPP_ENTERF(24581, 7);
	// void() dw_exca_missile = { DW_Seq(56, 65, DW_AI_FACE, 0, dw_exca_fireev, DW_Run); };
	F(OFS_PARM0) = 56.0f;
	F(OFS_PARM1) = 65.0f;
	F(OFS_PARM2) = G->AID_LAVA_NAILS_;
	F(OFS_PARM3) = 0.0f;
	I(OFS_PARM4) = G->dw_exca_fireev;
	I(OFS_PARM5) = G->DW_Run;
	QCPP_CALL(830363, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:308
void dw_exca_die ()
{
	QCPP_ENTERF(24582, 5);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 830365, 0.0f);
	// ThrowGib("progs/e2/gib_excavatord.mdl", -100);
	qc::ThrowGib(QSTR(76217, "progs/e2/gib_excavatord.mdl"), -100.0f);
	// ThrowGib("progs/e2/gib_excavatorc.mdl", -100);
	qc::ThrowGib(QSTR(76218, "progs/e2/gib_excavatorc.mdl"), -100.0f);
	// ThrowGib("progs/e2/gib_excavatorb.mdl", -100);
	qc::ThrowGib(QSTR(76219, "progs/e2/gib_excavatorb.mdl"), -100.0f);
	// ThrowGib("progs/e2/gib_excavatora.mdl", -100);
	qc::ThrowGib(QSTR(76220, "progs/e2/gib_excavatora.mdl"), -100.0f);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// DW_Boom(self.origin); // (as the Kamikaze's: BecomeExplosion alone drew none)
	qc::DW_Boom(E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:320
void dw_exca_divetouch ()
{
	QCPP_ENTERF(24583, 3);
	int t1 = I(87952); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname == "spike" || other.classname == "rocket" || other.classname == "grenade") { return; }
	t0 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(55218, "spike")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53558, "rocket")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53559, "grenade")));
	}
	if (QF(t0) || QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.health <= 0) { return; }
	if (E(G->self)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// T_RadiusDamage(self, self, 60, world);
	qc::T_RadiusDamage(G->self, G->self, 60.0f, G->world);
	// Killed(self, self.enemy);
	qc::Killed(G->self, QI(QF(E(G->self)->enemy)));
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:329
void dw_exca_diveev ()
{
	QCPP_ENTERF(24584, 3);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 want, have, v0;
	// if(self.frame < 44) { return; }
	if (E(G->self)->frame < 44.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if(self.frame == 44)
	if (E(G->self)->frame == 44.0f)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.velocity = v_forward * 600;
		QSETV3(G->self, fld::velocity, 830424, G->v_forward * 600.0f);
		// self.movetype = MOVETYPE_FLY;
		QSETF(G->self, fld::movetype, 830426, G->AID_LAVA_NAILS_);
	}
	// if(self.enemy && (self.frame & 1) == 0)
	t0 = QF(E(G->self)->enemy);
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->frame & (int)1.0f) == 0.0f;
	}
	if (t0 && t1)
	{
		// vector want = normalize(VR_AI_Origin(self.enemy) - '0 0 16' - self.origin);
		v0 = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))) - glm::vec3(0.0f, 0.0f, 16.0f);
		want = qbi::normalize(v0 - E(G->self)->origin);
		// vector have = normalize(self.velocity);
		have = qbi::normalize(E(G->self)->velocity);
		// self.velocity = normalize(have + want * (0.3 + 0.45 * (1 - have * want))) * 600;
		v0 = qbi::normalize(have + (want * (0.300000012f + (0.449999988f * (1.0f - qdot(have, want)))))) * 600.0f;
		QSETV3(G->self, fld::velocity, 830453, v0);
	}
	// self.angles = vectoangles(self.velocity);
	QBUILTIN(qb::vectoangles, E(G->self)->velocity);
	QSETV3(G->self, fld::angles, 830457, QV(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:345
void dw_exca_diveloop ()
{
	QCPP_ENTERF(24585, 7);
	// void() dw_exca_diveloop = { DW_Seq(46, 54, DW_AI_NONE, 0, dw_exca_diveev, dw_exca_diveloop); };
	F(OFS_PARM0) = 46.0f;
	F(OFS_PARM1) = 54.0f;
	F(OFS_PARM2) = G->cVR_OffHand;
	F(OFS_PARM3) = 0.0f;
	I(OFS_PARM4) = G->dw_exca_diveev;
	I(OFS_PARM5) = G->dw_exca_diveloop;
	QCPP_CALL(830466, 6, qct::DW_Seq);
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:347
void dw_exca_dive ()
{
	QCPP_ENTERF(24586, 6);
	// sound(self, CHAN_VOICE, "exca/ex_kami.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(76221, "exca/ex_kami.wav"), 1.0f, G->TRUE_);
	// self.touch = dw_exca_divetouch;
	QSETI(G->self, fld::touch, 830474, G->dw_exca_divetouch);
	// self.th_missile = SUB_Null;
	QSETI(G->self, fld::th_missile, 830476, G->SUB_Null);
	// self.th_run = dw_exca_dive; // (no way back: it dives on)
	QSETI(G->self, fld::th_run, 830478, G->dw_exca_dive);
	// DW_Seq(27, 54, DW_AI_FACE, 0, dw_exca_diveev, dw_exca_diveloop);
	qc::DW_Seq(27.0f, 54.0f, G->AID_LAVA_NAILS_, 0.0f, G->dw_exca_diveev, G->dw_exca_diveloop);
	// };
	QCPP_LEAVE(); return;
}

// dwell/dw_monsters.qc:356
void dw_exca_pain (int, float damage)
{
	QCPP_ENTERF(24587, 3);
	float t1 = F(87952); // (read before written on a path: the VM's slot)
	int ternary, t0;
	// if(self.touch == dw_exca_divetouch) { return; }
	if (E(G->self)->touch == G->dw_exca_divetouch)
	{
		QCPP_LEAVE(); return;
	}
	// if(self.health < 340)
	if (E(G->self)->health < 340.0f)
	{
		// dw_exca_dive();
		qc::dw_exca_dive();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() * 70 + 20 > damage || self.pain_finished > time) { return; }
	t0 = QI(qbi::random() * 70.0f);
	t0 = QI((QF(t0) + 20.0f) > damage);
	if (!t0)
	{
		t1 = E(G->self)->pain_finished > G->time;
	}
	if (QF(t0) || t1)
	{
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 1;
	QSETF(G->self, fld::pain_finished, 830508, G->time + 1.0f);
	// sound(self, CHAN_VOICE, random() > 0.5 ? "exca/ex_pain1.wav" : "exca/ex_pain2.wav", 1, ATTN_NORM);
	t0 = QI(qbi::random() > 0.5f);
	if (t0)
	{
		ternary = QSTR(76222, "exca/ex_pain1.wav");
	}
	else
	{
		ternary = QSTR(76223, "exca/ex_pain2.wav");
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, ternary, 1.0f, G->TRUE_);
	// DW_Seq(66, 71, DW_AI_NONE, 0, __NULL__, DW_Run);
	qc::DW_Seq(66.0f, 71.0f, G->cVR_OffHand, 0.0f, QI(0.0f), G->DW_Run);
	// };
	QCPP_LEAVE(); return;
}

/*dw:QUAKED monster_excavator (1 0 0) (-32 -32 -16) (32 32 72) AMBUSH
Dwell's Construct: a flyer, 600 health; fires crystals (40); below 340 health it dives and bursts (60 around).
*/
// dwell/dw_monsters.qc:373
void dw_monster_excavator ()
{
	QCPP_ENTERF(24588, 1);
	float t0;
	// if(!DW_SpawnOk()) { return; }
	t0 = qc::DW_SpawnOk();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/e2/mon_excavator.mdl");
	QBUILTIN(qb::precache_model, QSTR(56470, "progs/e2/mon_excavator.mdl"));
	// precache_model("progs/e2/proj_crystal.mdl");
	QBUILTIN(qb::precache_model, QSTR(76216, "progs/e2/proj_crystal.mdl"));
	// precache_model("progs/e2/gib_excavatora.mdl");
	QBUILTIN(qb::precache_model, QSTR(76220, "progs/e2/gib_excavatora.mdl"));
	// precache_model("progs/e2/gib_excavatorb.mdl");
	QBUILTIN(qb::precache_model, QSTR(76219, "progs/e2/gib_excavatorb.mdl"));
	// precache_model("progs/e2/gib_excavatorc.mdl");
	QBUILTIN(qb::precache_model, QSTR(76218, "progs/e2/gib_excavatorc.mdl"));
	// precache_model("progs/e2/gib_excavatord.mdl");
	QBUILTIN(qb::precache_model, QSTR(76217, "progs/e2/gib_excavatord.mdl"));
	// precache_sound("exca/ex_alert1.wav");
	QBUILTIN(qb::precache_sound, QSTR(76224, "exca/ex_alert1.wav"));
	// precache_sound("exca/ex_alert2.wav");
	QBUILTIN(qb::precache_sound, QSTR(76225, "exca/ex_alert2.wav"));
	// precache_sound("exca/ex_kami.wav");
	QBUILTIN(qb::precache_sound, QSTR(76221, "exca/ex_kami.wav"));
	// precache_sound("exca/ex_pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(76222, "exca/ex_pain1.wav"));
	// precache_sound("exca/ex_pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(76223, "exca/ex_pain2.wav"));
	// precache_sound("exca/ex_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(76215, "exca/ex_fire.wav"));
	// self.classname = "monster_excavator";
	QSETI(G->self, fld::classname, 830563, QSTR(55781, "monster_excavator"));
	// self.dw_mon = DW_MON_CONSTRUCT;
	QSETF(G->self, fld::dw_mon, 830565, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.health = 600;
	QSETF(G->self, fld::health, 830567, 600.0f);
	// self.yaw_speed = 30;
	QSETF(G->self, fld::yaw_speed, 830569, 30.0f);
	// self.th_stand = dw_exca_stand;
	QSETI(G->self, fld::th_stand, 830571, G->dw_exca_stand);
	// self.th_walk = dw_exca_walk;
	QSETI(G->self, fld::th_walk, 830573, G->dw_exca_walk);
	// self.th_run = dw_exca_run;
	QSETI(G->self, fld::th_run, 830575, G->dw_exca_run);
	// self.th_missile = dw_exca_missile;
	QSETI(G->self, fld::th_missile, 830577, G->dw_exca_missile);
	// self.th_pain = dw_exca_pain;
	QSETI(G->self, fld::th_pain, 830579, G->dw_exca_pain);
	// self.th_die = dw_exca_die;
	QSETI(G->self, fld::th_die, 830581, G->dw_exca_die);
	// self.vr_th_checkattack = DW_ConstructCheckAttack;
	QSETI(G->self, fld::vr_th_checkattack, 830583, G->DW_ConstructCheckAttack);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 830586, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 830588, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/e2/mon_excavator.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56470, "progs/e2/mon_excavator.mdl"));
	// setsize(self, '-32 -32 -16', '32 32 72');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -16.0f), glm::vec3(32.0f, 32.0f, 72.0f));
	// DW_MonsterRow();
	qc::DW_MonsterRow();
	// flymonster_start();
	qc::flymonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dw_kami_stand ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_stand ();
	QCPP_DONEG();
}
void dw_kami_explode ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_explode ();
	QCPP_DONEG();
}
void dw_kami_die ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_die ();
	QCPP_DONEG();
}
void dw_kami_reached ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::dw_kami_reached (I(OFS_PARM0));
}
void dw_kami_runev ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_runev ();
	QCPP_DONEG();
}
void dw_kami_run ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_run ();
	QCPP_DONEG();
}
void dw_kami_pain ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dw_kami_walk ()
{
	float *const qg = qcvm->globals;
	qc::dw_kami_walk ();
	QCPP_DONEG();
}
void dw_monster_kamikaze ()
{
	float *const qg = qcvm->globals;
	qc::dw_monster_kamikaze ();
	QCPP_DONEG();
}
void dw_brute_standev ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_standev ();
	QCPP_DONEG();
}
void dw_brute_stand ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_stand ();
	QCPP_DONEG();
}
void dw_brute_walk ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_walk ();
	QCPP_DONEG();
}
void dw_brute_run ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_run ();
	QCPP_DONEG();
}
void dw_brute_punch ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_punch ();
	QCPP_DONEG();
}
void dw_brute_grenade ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_grenade (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dw_brute_grenaev ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_grenaev ();
	QCPP_DONEG();
}
void dw_brute_grenbev ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_grenbev ();
	QCPP_DONEG();
}
void dw_brute_missile ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_missile ();
	QCPP_DONEG();
}
void dw_brute_meleeev ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_meleeev ();
	QCPP_DONEG();
}
void dw_brute_melee ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_melee ();
	QCPP_DONEG();
}
void dw_brute_pain ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dw_brute_dieev ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_dieev ();
	QCPP_DONEG();
}
void dw_brute_die ()
{
	float *const qg = qcvm->globals;
	qc::dw_brute_die ();
	QCPP_DONEG();
}
void dw_monster_brute ()
{
	float *const qg = qcvm->globals;
	qc::dw_monster_brute ();
	QCPP_DONEG();
}
void dw_exca_stand ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_stand ();
	QCPP_DONEG();
}
void dw_exca_walk ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_walk ();
	QCPP_DONEG();
}
void dw_exca_run ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_run ();
	QCPP_DONEG();
}
void dw_exca_fireev ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_fireev ();
	QCPP_DONEG();
}
void dw_exca_missile ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_missile ();
	QCPP_DONEG();
}
void dw_exca_die ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_die ();
	QCPP_DONEG();
}
void dw_exca_divetouch ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_divetouch ();
	QCPP_DONEG();
}
void dw_exca_diveev ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_diveev ();
	QCPP_DONEG();
}
void dw_exca_diveloop ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_diveloop ();
	QCPP_DONEG();
}
void dw_exca_dive ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_dive ();
	QCPP_DONEG();
}
void dw_exca_pain ()
{
	float *const qg = qcvm->globals;
	qc::dw_exca_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dw_monster_excavator ()
{
	float *const qg = qcvm->globals;
	qc::dw_monster_excavator ();
	QCPP_DONEG();
}
} // namespace qct
