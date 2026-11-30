// orig_mon_enforcer.cpp -- the game code of QuakeC's orig_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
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
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int effects = 32;
constexpr int classname = 28;
constexpr int skin = 31;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int pain_finished = 476;
constexpr int ammo_cells = 57;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_missile = 465;
constexpr int th_vrshove = 2068;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int WriteVec3 = 273;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int weaponfired = 76;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
} // namespace

namespace qc
{

// orig_mon_enforcer.qc:45
void Laser_Touch ()
{
	QCPP_ENTERF(5110, 2);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float dmg, ternary, t0;
	int ternary_77504;
	glm::vec3 org, v0, v1;
	// if(VR_OwnerSpared(other))
	t0 = qc::VR_OwnerSpared(G->other) != 0.0f;
	if (QI(t0))
	{
		// return;        // don't explode on owner (QVR: unless through a teleporter)
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_SILENT))))
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	if (!(t0 && t1))
	{
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound(G->self, G->TRUE_, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// org = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	org = v0 - v1;
	// float dmg = self.vr_laser_damage ? self.vr_laser_damage : VR_RN_LaserDamage(); // VR: an enforcer's rifle's (vr_enemyguns.qc); else the ruleset's (15, Copper's 
	if (E(G->self)->vr_laser_damage != 0.0f)
	{
		ternary = E(G->self)->vr_laser_damage;
	}
	else
	{
		ternary = qc::VR_RN_LaserDamage();
	}
	dmg = ternary;
	// VR_Proj_Begin(QVR_PROJ_LASER, dmg);
	qc::VR_Proj_Begin(G->VR_ATT_DAGGER_, dmg);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("shot: a laser met %s (health %g) at %v\n", other == world ? "the world" : other.classname,
		if (G->other == G->world)
		{
			ternary_77504 = QSTR(55813, "the world");
		}
		else
		{
			ternary_77504 = E(G->other)->classname;
			// other.health, self.origin));
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(61956, "shot: a laser met %s (health %g) at %v\n"), ternary_77504, E(G->other)->health, E(G->self)->origin));
	}
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// VR_HitBlood(other, org, self.velocity*0.2, 15);
		qc::VR_HitBlood(G->other, org, E(G->self)->velocity * 0.200000003f, 15.0f);
		// T_Damage(other, self, self.owner, dmg);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), dmg);
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
		qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
		// WriteVec3(MSG_BROADCAST, org);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, org);
		// VR_Proj_End();
	}
	qc::VR_Proj_End();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:89
int LaunchLaser (glm::vec3 org, glm::vec3 vec)
{
	QCPP_ENTERF(5111, 3);
	int newmis;
	glm::vec3 v0;
	// if(self.classname == "monster_enforcer")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53646, "monster_enforcer")))
	{
		// sound(self, CHAN_WEAPON, "enforcer/enfire.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	}
	// vec = VR_AimCone_Bend(normalize(vec), VR_AIM_NARROW); // QVR: a monster's bent to its facing's aim cone (vr_aimcone.qc)
	QSETV(OFS_PARM0, qbi::normalize(vec));
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(356017, 2, qct::VR_AimCone_Bend);
	vec = QV(OFS_RETURN);
	// newmis = spawn();
	newmis = QBUILTINI(qb::spawn);
	// newmis.owner = self;
	QSETI(newmis, fld::owner, 356021, G->self);
	// VR_AI_Tag(newmis);
	qc::VR_AI_Tag(newmis);
	// newmis.movetype = MOVETYPE_FLYMISSILE; // shot-target collisions include mounted torches
	QSETF(newmis, fld::movetype, 356025, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	QSETF(newmis, fld::solid, 356027, G->VR_ATT_DAGGER_);
	// newmis.effects = EF_DIMLIGHT;
	QSETF(newmis, fld::effects, 356029, G->FL_CLIENT_);
	// newmis.classname = "enforcer_laser";
	QSETI(newmis, fld::classname, 356031, QSTR(61957, "enforcer_laser"));
	// setmodel(newmis, "progs/laser.mdl");
	QBUILTIN(qb::setmodel, newmis, QSTR(55587, "progs/laser.mdl"));
	// setsize(newmis, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, newmis, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.classname == "monster_morph")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53776, "monster_morph")))
	{
		// if(!self.owner)
		if (!E(G->self)->owner)
		{
			// newmis.skin = 1;
			QSETF(newmis, fld::skin, 356045, 1.0f);
		}
		// setorigin(newmis, org);
	}
	QBUILTIN(qb::setorigin, newmis, org);
	// newmis.velocity = vec * max(100, cvar_hget(cvarh_vr_enforcer_laser_speed)); // QVR: 690 (id's 600: 15% faster, 2026-11-11)
	v0 = vec * qbi::max_(100.0f, qbi::cvar_hget(G->cvarh_vr_enforcer_laser_speed));
	QSETV3(newmis, fld::velocity, 356056, v0);
	// newmis.angles = vectoangles(newmis.velocity);
	QBUILTIN(qb::vectoangles, E(newmis)->velocity);
	QSETV3(newmis, fld::angles, 356060, QV(OFS_RETURN));
	// newmis.nextthink = time + 5;
	QSETF(newmis, fld::nextthink, 356063, G->time + 5.0f);
	// newmis.think = SUB_Remove;
	QSETI(newmis, fld::think, 356065, G->SUB_Remove);
	// newmis.touch = Laser_Touch;
	QSETI(newmis, fld::touch, 356067, G->Laser_Touch);
	// VR_ShotPush_Launch(newmis, QVR_SHOTPUSH_NAIL); // VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch(newmis, G->VR_ATT_DAGGER_);
	// return newmis;
	return QRET(newmis);
}

// orig_mon_enforcer.qc:132
void enforcer_fire ()
{
	QCPP_ENTERF(5112, 3);
	float t0;
	glm::vec3 org, v0;
	// if(VR_AimCone_Wait(enforcer_fire, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->enforcer_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 356081, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// org = self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
	v0 = E(G->self)->origin + (G->v_forward * 30.0f);
	org = (v0 + (G->v_right * 8.5f)) + glm::vec3(0.0f, 0.0f, 16.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// LaunchLaser(org, VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	qc::LaunchLaser(org, QV(OFS_RETURN) - E(G->self)->origin);
	// vr_agr_shots_enf = vr_agr_shots_enf + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_enf = G->vr_agr_shots_enf + 1.0f;
	// MG3_EnforcerAltLaser(org); // QVR: Dawn of the Machine's Bloody Nightmare: a second (vr_mg3_bn.qc)
	qc::MG3_EnforcerAltLaser(org);
	// weaponfired(self, -1); // VR: its rifle's muzzle flash (an enforcer's: vr_weaponfx.cpp)
	QBUILTIN(qb::weaponfired, G->self, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:150
void enf_stand1 ()
{
	QCPP_ENTERF(5113, 2);
	// void()    enf_stand1    =[    $stand1,    enf_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->enf_stand2);
	QCPP_CALL(356111, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:151
void enf_stand2 ()
{
	QCPP_ENTERF(5114, 2);
	// void()    enf_stand2    =[    $stand2,    enf_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->enf_stand3);
	QCPP_CALL(356114, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:152
void enf_stand3 ()
{
	QCPP_ENTERF(5115, 2);
	// void()    enf_stand3    =[    $stand3,    enf_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->enf_stand4);
	QCPP_CALL(356117, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:153
void enf_stand4 ()
{
	QCPP_ENTERF(5116, 2);
	// void()    enf_stand4    =[    $stand4,    enf_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->enf_stand5);
	QCPP_CALL(356120, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:154
void enf_stand5 ()
{
	QCPP_ENTERF(5117, 2);
	// void()    enf_stand5    =[    $stand5,    enf_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->enf_stand6);
	QCPP_CALL(356123, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:155
void enf_stand6 ()
{
	QCPP_ENTERF(5118, 2);
	// void()    enf_stand6    =[    $stand6,    enf_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->enf_stand7);
	QCPP_CALL(356126, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:156
void enf_stand7 ()
{
	QCPP_ENTERF(5119, 2);
	// void()    enf_stand7    =[    $stand7,    enf_stand1    ] {ai_stand();};
	QCPP_STATE(6.0f, G->enf_stand1);
	QCPP_CALL(356129, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:158
void enf_walk1 ()
{
	QCPP_ENTERF(5120, 2);
	bool t0;
	// void()    enf_walk1    =[    $walk1 ,    enf_walk2    ] {
	QCPP_STATE(7.0f, G->enf_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "enforcer/idle1.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55591, "enforcer/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(2);};
	qc::ai_walk(2.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:162
void enf_walk2 ()
{
	QCPP_ENTERF(5121, 3);
	// void()    enf_walk2    =[    $walk2 ,    enf_walk3    ] {ai_walk(4);};
	QCPP_STATE(8.0f, G->enf_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(356146, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:163
void enf_walk3 ()
{
	QCPP_ENTERF(5122, 3);
	// void()    enf_walk3    =[    $walk3 ,    enf_walk4    ] {ai_walk(4);};
	QCPP_STATE(9.0f, G->enf_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(356150, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:164
void enf_walk4 ()
{
	QCPP_ENTERF(5123, 3);
	// void()    enf_walk4    =[    $walk4 ,    enf_walk5    ] {ai_walk(3);};
	QCPP_STATE(10.0f, G->enf_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(356154, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:165
void enf_walk5 ()
{
	QCPP_ENTERF(5124, 3);
	// void()    enf_walk5    =[    $walk5 ,    enf_walk6    ] {ai_walk(1);};
	QCPP_STATE(11.0f, G->enf_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356158, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:166
void enf_walk6 ()
{
	QCPP_ENTERF(5125, 3);
	// void()    enf_walk6    =[    $walk6 ,    enf_walk7    ] {ai_walk(2);};
	QCPP_STATE(12.0f, G->enf_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356162, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:167
void enf_walk7 ()
{
	QCPP_ENTERF(5126, 3);
	// void()    enf_walk7    =[    $walk7 ,    enf_walk8    ] {ai_walk(2);};
	QCPP_STATE(13.0f, G->enf_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356166, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:168
void enf_walk8 ()
{
	QCPP_ENTERF(5127, 3);
	// void()    enf_walk8    =[    $walk8 ,    enf_walk9    ] {ai_walk(1);};
	QCPP_STATE(14.0f, G->enf_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356170, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:169
void enf_walk9 ()
{
	QCPP_ENTERF(5128, 3);
	// void()    enf_walk9    =[    $walk9 ,    enf_walk10    ] {ai_walk(2);};
	QCPP_STATE(15.0f, G->enf_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356174, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:170
void enf_walk10 ()
{
	QCPP_ENTERF(5129, 3);
	// void()    enf_walk10    =[    $walk10,    enf_walk11    ] {ai_walk(4);};
	QCPP_STATE(16.0f, G->enf_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(356178, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:171
void enf_walk11 ()
{
	QCPP_ENTERF(5130, 3);
	// void()    enf_walk11    =[    $walk11,    enf_walk12    ] {ai_walk(4);};
	QCPP_STATE(17.0f, G->enf_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(356182, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:172
void enf_walk12 ()
{
	QCPP_ENTERF(5131, 3);
	// void()    enf_walk12    =[    $walk12,    enf_walk13    ] {ai_walk(1);};
	QCPP_STATE(18.0f, G->enf_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356186, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:173
void enf_walk13 ()
{
	QCPP_ENTERF(5132, 3);
	// void()    enf_walk13    =[    $walk13,    enf_walk14    ] {ai_walk(2);};
	QCPP_STATE(19.0f, G->enf_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356190, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:174
void enf_walk14 ()
{
	QCPP_ENTERF(5133, 3);
	// void()    enf_walk14    =[    $walk14,    enf_walk15    ] {ai_walk(3);};
	QCPP_STATE(20.0f, G->enf_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(356194, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:175
void enf_walk15 ()
{
	QCPP_ENTERF(5134, 3);
	// void()    enf_walk15    =[    $walk15,    enf_walk16    ] {ai_walk(4);};
	QCPP_STATE(21.0f, G->enf_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(356198, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:176
void enf_walk16 ()
{
	QCPP_ENTERF(5135, 3);
	// void()    enf_walk16    =[    $walk16,    enf_walk1    ] {ai_walk(2);};
	QCPP_STATE(22.0f, G->enf_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356202, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:178
void enf_run1 ()
{
	QCPP_ENTERF(5136, 2);
	bool t0;
	// void()    enf_run1    =[    $run1  ,    enf_run2    ] {
	QCPP_STATE(23.0f, G->enf_run2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "enforcer/idle1.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55591, "enforcer/idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(18);};
	qc::ai_run(18.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:182
void enf_run2 ()
{
	QCPP_ENTERF(5137, 3);
	// void()    enf_run2    =[    $run2  ,    enf_run3    ] {ai_run(14);};
	QCPP_STATE(24.0f, G->enf_run3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(356219, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:183
void enf_run3 ()
{
	QCPP_ENTERF(5138, 3);
	// void()    enf_run3    =[    $run3  ,    enf_run4    ] {ai_run(7);};
	QCPP_STATE(25.0f, G->enf_run4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(356223, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:184
void enf_run4 ()
{
	QCPP_ENTERF(5139, 3);
	// void()    enf_run4    =[    $run4  ,    enf_run5    ] {ai_run(12);};
	QCPP_STATE(26.0f, G->enf_run5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356227, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:185
void enf_run5 ()
{
	QCPP_ENTERF(5140, 3);
	// void()    enf_run5    =[    $run5  ,    enf_run6    ] {ai_run(14);};
	QCPP_STATE(27.0f, G->enf_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(356231, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:186
void enf_run6 ()
{
	QCPP_ENTERF(5141, 3);
	// void()    enf_run6    =[    $run6  ,    enf_run7    ] {ai_run(14);};
	QCPP_STATE(28.0f, G->enf_run7);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(356235, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:187
void enf_run7 ()
{
	QCPP_ENTERF(5142, 3);
	// void()    enf_run7    =[    $run7  ,    enf_run8    ] {ai_run(7);};
	QCPP_STATE(29.0f, G->enf_run8);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(356239, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:188
void enf_run8 ()
{
	QCPP_ENTERF(5143, 3);
	// void()    enf_run8    =[    $run8  ,    enf_run1    ] {ai_run(11);};
	QCPP_STATE(30.0f, G->enf_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(356243, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:190
void enf_atk1 ()
{
	QCPP_ENTERF(5144, 2);
	// void()    enf_atk1    =[    $attack1,    enf_atk2    ] {ai_face();};
	QCPP_STATE(31.0f, G->enf_atk2);
	QCPP_CALL(356246, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:191
void enf_atk2 ()
{
	QCPP_ENTERF(5145, 2);
	// void()    enf_atk2    =[    $attack2,    enf_atk3    ] {ai_face();};
	QCPP_STATE(32.0f, G->enf_atk3);
	QCPP_CALL(356249, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:192
void enf_atk3 ()
{
	QCPP_ENTERF(5146, 2);
	// void()    enf_atk3    =[    $attack3,    enf_atk4    ] {ai_face();};
	QCPP_STATE(33.0f, G->enf_atk4);
	QCPP_CALL(356252, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:193
void enf_atk4 ()
{
	QCPP_ENTERF(5147, 2);
	// void()    enf_atk4    =[    $attack4,    enf_atk5    ] {ai_face();};
	QCPP_STATE(34.0f, G->enf_atk5);
	QCPP_CALL(356255, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:194
void enf_atk5 ()
{
	QCPP_ENTERF(5148, 2);
	// void()    enf_atk5    =[    $attack5,    enf_atk6    ] {ai_face();};
	QCPP_STATE(35.0f, G->enf_atk6);
	QCPP_CALL(356258, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:195
void enf_atk6 ()
{
	QCPP_ENTERF(5149, 2);
	// void()    enf_atk6    =[    $attack6,    enf_atk7    ] {enforcer_fire();};
	QCPP_STATE(36.0f, G->enf_atk7);
	QCPP_CALL(356261, 0, qct::enforcer_fire);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:196
void enf_atk7 ()
{
	QCPP_ENTERF(5150, 2);
	// void()    enf_atk7    =[    $attack7,    enf_atk8    ] {ai_face();};
	QCPP_STATE(37.0f, G->enf_atk8);
	QCPP_CALL(356264, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:197
void enf_atk8 ()
{
	QCPP_ENTERF(5151, 2);
	// void()    enf_atk8    =[    $attack8,    enf_atk9    ] {ai_face();};
	QCPP_STATE(38.0f, G->enf_atk9);
	QCPP_CALL(356267, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:198
void enf_atk9 ()
{
	QCPP_ENTERF(5152, 2);
	// void()    enf_atk9    =[    $attack5,    enf_atk10    ] {ai_face();};
	QCPP_STATE(35.0f, G->enf_atk10);
	QCPP_CALL(356270, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:199
void enf_atk10 ()
{
	QCPP_ENTERF(5153, 2);
	// void()    enf_atk10    =[    $attack6,    enf_atk11    ] {enforcer_fire();};
	QCPP_STATE(36.0f, G->enf_atk11);
	QCPP_CALL(356273, 0, qct::enforcer_fire);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:200
void enf_atk11 ()
{
	QCPP_ENTERF(5154, 2);
	// void()    enf_atk11    =[    $attack7,    enf_atk12    ] {ai_face();};
	QCPP_STATE(37.0f, G->enf_atk12);
	QCPP_CALL(356276, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:201
void enf_atk12 ()
{
	QCPP_ENTERF(5155, 2);
	// void()    enf_atk12    =[    $attack8,    enf_atk13    ] {ai_face();};
	QCPP_STATE(38.0f, G->enf_atk13);
	QCPP_CALL(356279, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:202
void enf_atk13 ()
{
	QCPP_ENTERF(5156, 2);
	// void()    enf_atk13    =[    $attack9,    enf_atk14    ] {ai_face();};
	QCPP_STATE(39.0f, G->enf_atk14);
	QCPP_CALL(356282, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:203
void enf_atk14 ()
{
	QCPP_ENTERF(5157, 2);
	// void()    enf_atk14    =[    $attack10,    enf_run1    ] {ai_face();
	QCPP_STATE(40.0f, G->enf_run1);
	QCPP_CALL(356285, 0, qct::ai_face);
	// SUB_CheckRefire (enf_atk1);
	I(OFS_PARM0) = G->enf_atk1;
	QCPP_CALL(356287, 1, qct::SUB_CheckRefire);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:208
void enf_shove1 ()
{
	QCPP_ENTERF(5158, 2);
	// void()    enf_shove1    =[    $shove1,    enf_shove2    ] {ai_face();};
	QCPP_STATE(102.0f, G->enf_shove2);
	QCPP_CALL(356290, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:209
void enf_shove2 ()
{
	QCPP_ENTERF(5159, 2);
	// void()    enf_shove2    =[    $shove2,    enf_shove3    ] {ai_face();};
	QCPP_STATE(103.0f, G->enf_shove3);
	QCPP_CALL(356293, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:210
void enf_shove3 ()
{
	QCPP_ENTERF(5160, 2);
	// void()    enf_shove3    =[    $shove3,    enf_shove4    ] {ai_face();};
	QCPP_STATE(104.0f, G->enf_shove4);
	QCPP_CALL(356296, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:211
void enf_shove4 ()
{
	QCPP_ENTERF(5161, 2);
	// void()    enf_shove4    =[    $shove4,    enf_shove5    ] {VR_EnemyShove_Hit();};
	QCPP_STATE(105.0f, G->enf_shove5);
	QCPP_CALL(356299, 0, qct::VR_EnemyShove_Hit);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:212
void enf_shove5 ()
{
	QCPP_ENTERF(5162, 2);
	// void()    enf_shove5    =[    $shove5,    enf_shove6    ] {};
	QCPP_STATE(106.0f, G->enf_shove6);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:213
void enf_shove6 ()
{
	QCPP_ENTERF(5163, 2);
	// void()    enf_shove6    =[    $shove6,    enf_run1    ] {};
	QCPP_STATE(107.0f, G->enf_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:215
void enf_paina1 ()
{
	QCPP_ENTERF(5164, 2);
	// void()    enf_paina1    =[    $paina1,    enf_paina2    ] {};
	QCPP_STATE(66.0f, G->enf_paina2);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:216
void enf_paina2 ()
{
	QCPP_ENTERF(5165, 2);
	// void()    enf_paina2    =[    $paina2,    enf_paina3    ] {};
	QCPP_STATE(67.0f, G->enf_paina3);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:217
void enf_paina3 ()
{
	QCPP_ENTERF(5166, 2);
	// void()    enf_paina3    =[    $paina3,    enf_paina4    ] {};
	QCPP_STATE(68.0f, G->enf_paina4);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:218
void enf_paina4 ()
{
	QCPP_ENTERF(5167, 2);
	// void()    enf_paina4    =[    $paina4,    enf_run1    ] {};
	QCPP_STATE(69.0f, G->enf_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:220
void enf_painb1 ()
{
	QCPP_ENTERF(5168, 2);
	// void()    enf_painb1    =[    $painb1,    enf_painb2    ] {};
	QCPP_STATE(70.0f, G->enf_painb2);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:221
void enf_painb2 ()
{
	QCPP_ENTERF(5169, 2);
	// void()    enf_painb2    =[    $painb2,    enf_painb3    ] {};
	QCPP_STATE(71.0f, G->enf_painb3);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:222
void enf_painb3 ()
{
	QCPP_ENTERF(5170, 2);
	// void()    enf_painb3    =[    $painb3,    enf_painb4    ] {};
	QCPP_STATE(72.0f, G->enf_painb4);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:223
void enf_painb4 ()
{
	QCPP_ENTERF(5171, 2);
	// void()    enf_painb4    =[    $painb4,    enf_painb5    ] {};
	QCPP_STATE(73.0f, G->enf_painb5);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:224
void enf_painb5 ()
{
	QCPP_ENTERF(5172, 2);
	// void()    enf_painb5    =[    $painb5,    enf_run1    ] {};
	QCPP_STATE(74.0f, G->enf_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:226
void enf_painc1 ()
{
	QCPP_ENTERF(5173, 2);
	// void()    enf_painc1    =[    $painc1,    enf_painc2    ] {};
	QCPP_STATE(75.0f, G->enf_painc2);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:227
void enf_painc2 ()
{
	QCPP_ENTERF(5174, 2);
	// void()    enf_painc2    =[    $painc2,    enf_painc3    ] {};
	QCPP_STATE(76.0f, G->enf_painc3);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:228
void enf_painc3 ()
{
	QCPP_ENTERF(5175, 2);
	// void()    enf_painc3    =[    $painc3,    enf_painc4    ] {};
	QCPP_STATE(77.0f, G->enf_painc4);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:229
void enf_painc4 ()
{
	QCPP_ENTERF(5176, 2);
	// void()    enf_painc4    =[    $painc4,    enf_painc5    ] {};
	QCPP_STATE(78.0f, G->enf_painc5);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:230
void enf_painc5 ()
{
	QCPP_ENTERF(5177, 2);
	// void()    enf_painc5    =[    $painc5,    enf_painc6    ] {};
	QCPP_STATE(79.0f, G->enf_painc6);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:231
void enf_painc6 ()
{
	QCPP_ENTERF(5178, 2);
	// void()    enf_painc6    =[    $painc6,    enf_painc7    ] {};
	QCPP_STATE(80.0f, G->enf_painc7);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:232
void enf_painc7 ()
{
	QCPP_ENTERF(5179, 2);
	// void()    enf_painc7    =[    $painc7,    enf_painc8    ] {};
	QCPP_STATE(81.0f, G->enf_painc8);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:233
void enf_painc8 ()
{
	QCPP_ENTERF(5180, 2);
	// void()    enf_painc8    =[    $painc8,    enf_run1    ] {};
	QCPP_STATE(82.0f, G->enf_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:235
void enf_paind1 ()
{
	QCPP_ENTERF(5181, 2);
	// void()    enf_paind1    =[    $paind1,    enf_paind2    ] {};
	QCPP_STATE(83.0f, G->enf_paind2);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:236
void enf_paind2 ()
{
	QCPP_ENTERF(5182, 2);
	// void()    enf_paind2    =[    $paind2,    enf_paind3    ] {};
	QCPP_STATE(84.0f, G->enf_paind3);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:237
void enf_paind3 ()
{
	QCPP_ENTERF(5183, 2);
	// void()    enf_paind3    =[    $paind3,    enf_paind4    ] {};
	QCPP_STATE(85.0f, G->enf_paind4);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:238
void enf_paind4 ()
{
	QCPP_ENTERF(5184, 3);
	// void()    enf_paind4    =[    $paind4,    enf_paind5    ] {ai_painforward(2);};
	QCPP_STATE(86.0f, G->enf_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356347, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:239
void enf_paind5 ()
{
	QCPP_ENTERF(5185, 3);
	// void()    enf_paind5    =[    $paind5,    enf_paind6    ] {ai_painforward(1);};
	QCPP_STATE(87.0f, G->enf_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356351, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:240
void enf_paind6 ()
{
	QCPP_ENTERF(5186, 2);
	// void()    enf_paind6    =[    $paind6,    enf_paind7    ] {};
	QCPP_STATE(88.0f, G->enf_paind7);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:241
void enf_paind7 ()
{
	QCPP_ENTERF(5187, 2);
	// void()    enf_paind7    =[    $paind7,    enf_paind8    ] {};
	QCPP_STATE(89.0f, G->enf_paind8);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:242
void enf_paind8 ()
{
	QCPP_ENTERF(5188, 2);
	// void()    enf_paind8    =[    $paind8,    enf_paind9    ] {};
	QCPP_STATE(90.0f, G->enf_paind9);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:243
void enf_paind9 ()
{
	QCPP_ENTERF(5189, 2);
	// void()    enf_paind9    =[    $paind9,    enf_paind10    ] {};
	QCPP_STATE(91.0f, G->enf_paind10);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:244
void enf_paind10 ()
{
	QCPP_ENTERF(5190, 2);
	// void()    enf_paind10    =[    $paind10,    enf_paind11    ] {};
	QCPP_STATE(92.0f, G->enf_paind11);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:245
void enf_paind11 ()
{
	QCPP_ENTERF(5191, 3);
	// void()    enf_paind11    =[    $paind11,    enf_paind12    ] {ai_painforward(1);};
	QCPP_STATE(93.0f, G->enf_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356365, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:246
void enf_paind12 ()
{
	QCPP_ENTERF(5192, 3);
	// void()    enf_paind12    =[    $paind12,    enf_paind13    ] {ai_painforward(1);};
	QCPP_STATE(94.0f, G->enf_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356369, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:247
void enf_paind13 ()
{
	QCPP_ENTERF(5193, 3);
	// void()    enf_paind13    =[    $paind13,    enf_paind14    ] {ai_painforward(1);};
	QCPP_STATE(95.0f, G->enf_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356373, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:248
void enf_paind14 ()
{
	QCPP_ENTERF(5194, 2);
	// void()    enf_paind14    =[    $paind14,    enf_paind15    ] {};
	QCPP_STATE(96.0f, G->enf_paind15);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:249
void enf_paind15 ()
{
	QCPP_ENTERF(5195, 2);
	// void()    enf_paind15    =[    $paind15,    enf_paind16    ] {};
	QCPP_STATE(97.0f, G->enf_paind16);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:250
void enf_paind16 ()
{
	QCPP_ENTERF(5196, 3);
	// void()    enf_paind16    =[    $paind16,    enf_paind17    ] {ai_pain(1);};
	QCPP_STATE(98.0f, G->enf_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356381, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:251
void enf_paind17 ()
{
	QCPP_ENTERF(5197, 3);
	// void()    enf_paind17    =[    $paind17,    enf_paind18    ] {ai_pain(1);};
	QCPP_STATE(99.0f, G->enf_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(356385, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:252
void enf_paind18 ()
{
	QCPP_ENTERF(5198, 2);
	// void()    enf_paind18    =[    $paind18,    enf_paind19    ] {};
	QCPP_STATE(100.0f, G->enf_paind19);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:253
void enf_paind19 ()
{
	QCPP_ENTERF(5199, 2);
	// void()    enf_paind19    =[    $paind19,    enf_run1    ] {};
	QCPP_STATE(101.0f, G->enf_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:256
void enf_pain (int, float damage)
{
	QCPP_ENTERF(5200, 1);
	float r, t0;
	// r = random();
	r = qbi::random();
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(MG3_ShrugsOff(200, damage))
	t0 = qc::MG3_ShrugsOff(200.0f, damage) != 0.0f;
	if (QI(t0))
	{
		// return; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		QCPP_LEAVE(); return;
	}
	// if(r < 0.5)
	if (r < 0.5f)
	{
		// sound(self, CHAN_VOICE, "enforcer/pain1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55592, "enforcer/pain1.wav"), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "enforcer/pain2.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55593, "enforcer/pain2.wav"), 1.0f, G->TRUE_);
		// if(r < 0.2)
	}
	if (r < 0.200000003f)
	{
		// self.pain_finished = time + 1;
		QSETF(G->self, fld::pain_finished, 356421, G->time + 1.0f);
		// enf_paina1();
		qc::enf_paina1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(r < 0.4)
	if (r < 0.400000006f)
	{
		// self.pain_finished = time + 1;
		QSETF(G->self, fld::pain_finished, 356428, G->time + 1.0f);
		// enf_painb1();
		qc::enf_painb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(r < 0.7)
	if (r < 0.699999988f)
	{
		// self.pain_finished = time + 1;
		QSETF(G->self, fld::pain_finished, 356435, G->time + 1.0f);
		// enf_painc1();
		qc::enf_painc1();
		// };
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 2;
	QSETF(G->self, fld::pain_finished, 356440, G->time + 2.0f);
	// enf_paind1();
	qc::enf_paind1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:296
void EnforcerDrop ()
{
	QCPP_ENTERF(5201, 1);
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop();
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 356446, 0.0f);
	// if(VR_AG_SoldierDrop())
	t0 = QI(qc::VR_AG_SoldierDrop() != 0.0f);
	if (t0)
	{
		// return; // VR: an armed enforcer's loot: its reserve's ammo (vr_armedgrunt.qc; its weapon fell as it died)
		QCPP_LEAVE(); return;
	}
	// self.ammo_cells = 5;
	QSETF(G->self, fld::ammo_cells, 356452, 5.0f);
	// DropBackpack();
	qc::DropBackpack();
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI(entPlayer != G->world);
	if (t0)
	{
		F(OFS_RETURN) = qc::ShouldDropEnemyWpn(0.449999988f);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_NAILGUN, 0.5))
		t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 6.0f, 0.5f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_NAILGUN, 0.5))
			t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 7.0f, 0.5f));
			if (!t0)
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_LASER_CANNON, 0.5))
				t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 12.0f, 0.5f));
				if (!t0)
				{
					// if(!TryEnemyDrop(self, entPlayer, WID_LIGHTNING, 0.5))
					t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 11.0f, 0.5f));
					if (!t0)
					{
						// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.5))
						t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 2.0f, 0.5f));
						if (!t0)
						{
							// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.2))
							t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 5.0f, 0.200000003f));
							if (!t0)
							{
								// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.2))
								t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 4.0f, 0.200000003f));
								if (!t0)
								{
								}
								// }
							}
						}
					}
				}
			}
		}
	}
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:322
void enf_die1 ()
{
	QCPP_ENTERF(5202, 2);
	// void()    enf_die1    =[    $death1,    enf_die2    ] {};
	QCPP_STATE(41.0f, G->enf_die2);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:323
void enf_die2 ()
{
	QCPP_ENTERF(5203, 2);
	// void()    enf_die2    =[    $death2,    enf_die3    ] {};
	QCPP_STATE(42.0f, G->enf_die3);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:324
void enf_die3 ()
{
	QCPP_ENTERF(5204, 2);
	// void()    enf_die3    =[    $death3,    enf_die4    ]
	QCPP_STATE(43.0f, G->enf_die4);
	// {EnforcerDrop();};
	QCPP_CALL(356516, 0, qct::EnforcerDrop);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:326
void enf_die4 ()
{
	QCPP_ENTERF(5205, 3);
	// void()    enf_die4    =[    $death4,    enf_die5    ] {ai_forward(14);};
	QCPP_STATE(44.0f, G->enf_die5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(356520, 1, qct::ai_forward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:327
void enf_die5 ()
{
	QCPP_ENTERF(5206, 3);
	// void()    enf_die5    =[    $death5,    enf_die6    ] {ai_forward(2);};
	QCPP_STATE(45.0f, G->enf_die6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(356524, 1, qct::ai_forward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:328
void enf_die6 ()
{
	QCPP_ENTERF(5207, 2);
	// void()    enf_die6    =[    $death6,    enf_die7    ] {};
	QCPP_STATE(46.0f, G->enf_die7);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:329
void enf_die7 ()
{
	QCPP_ENTERF(5208, 2);
	// void()    enf_die7    =[    $death7,    enf_die8    ] {};
	QCPP_STATE(47.0f, G->enf_die8);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:330
void enf_die8 ()
{
	QCPP_ENTERF(5209, 2);
	// void()    enf_die8    =[    $death8,    enf_die9    ] {};
	QCPP_STATE(48.0f, G->enf_die9);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:331
void enf_die9 ()
{
	QCPP_ENTERF(5210, 3);
	// void()    enf_die9    =[    $death9,    enf_die10    ] {ai_forward(3);};
	QCPP_STATE(49.0f, G->enf_die10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(356534, 1, qct::ai_forward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:332
void enf_die10 ()
{
	QCPP_ENTERF(5211, 3);
	// void()    enf_die10    =[    $death10,    enf_die11    ] {ai_forward(5);};
	QCPP_STATE(50.0f, G->enf_die11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(356538, 1, qct::ai_forward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:333
void enf_die11 ()
{
	QCPP_ENTERF(5212, 3);
	// void()    enf_die11    =[    $death11,    enf_die12    ] {ai_forward(5);};
	QCPP_STATE(51.0f, G->enf_die12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(356542, 1, qct::ai_forward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:334
void enf_die12 ()
{
	QCPP_ENTERF(5213, 3);
	// void()    enf_die12    =[    $death12,    enf_die13    ] {ai_forward(5);};
	QCPP_STATE(52.0f, G->enf_die13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(356546, 1, qct::ai_forward);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:335
void enf_die13 ()
{
	QCPP_ENTERF(5214, 2);
	// void()    enf_die13    =[    $death13,    enf_die14    ] {};
	QCPP_STATE(53.0f, G->enf_die14);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:336
void enf_die14 ()
{
	QCPP_ENTERF(5215, 2);
	// void()    enf_die14    =[    $death14,    enf_die14    ] { monster_check_remove_corpse(); };
	QCPP_STATE(54.0f, G->enf_die14);
	QCPP_CALL(356551, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:338
void enf_fdie1 ()
{
	QCPP_ENTERF(5216, 2);
	// void()    enf_fdie1    =[    $fdeath1,    enf_fdie2    ] {
	QCPP_STATE(55.0f, G->enf_fdie2);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:341
void enf_fdie2 ()
{
	QCPP_ENTERF(5217, 2);
	// void()    enf_fdie2    =[    $fdeath2,    enf_fdie3    ] {};
	QCPP_STATE(56.0f, G->enf_fdie3);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:342
void enf_fdie3 ()
{
	QCPP_ENTERF(5218, 2);
	// void()    enf_fdie3    =[    $fdeath3,    enf_fdie4    ]
	QCPP_STATE(57.0f, G->enf_fdie4);
	// {EnforcerDrop();};
	QCPP_CALL(356558, 0, qct::EnforcerDrop);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:344
void enf_fdie4 ()
{
	QCPP_ENTERF(5219, 2);
	// void()    enf_fdie4    =[    $fdeath4,    enf_fdie5    ] {};
	QCPP_STATE(58.0f, G->enf_fdie5);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:345
void enf_fdie5 ()
{
	QCPP_ENTERF(5220, 2);
	// void()    enf_fdie5    =[    $fdeath5,    enf_fdie6    ] {};
	QCPP_STATE(59.0f, G->enf_fdie6);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:346
void enf_fdie6 ()
{
	QCPP_ENTERF(5221, 2);
	// void()    enf_fdie6    =[    $fdeath6,    enf_fdie7    ] {};
	QCPP_STATE(60.0f, G->enf_fdie7);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:347
void enf_fdie7 ()
{
	QCPP_ENTERF(5222, 2);
	// void()    enf_fdie7    =[    $fdeath7,    enf_fdie8    ] {};
	QCPP_STATE(61.0f, G->enf_fdie8);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:348
void enf_fdie8 ()
{
	QCPP_ENTERF(5223, 2);
	// void()    enf_fdie8    =[    $fdeath8,    enf_fdie9    ] {};
	QCPP_STATE(62.0f, G->enf_fdie9);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:349
void enf_fdie9 ()
{
	QCPP_ENTERF(5224, 2);
	// void()    enf_fdie9    =[    $fdeath9,    enf_fdie10    ] {};
	QCPP_STATE(63.0f, G->enf_fdie10);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:350
void enf_fdie10 ()
{
	QCPP_ENTERF(5225, 2);
	// void()    enf_fdie10    =[    $fdeath10,    enf_fdie11    ] {};
	QCPP_STATE(64.0f, G->enf_fdie11);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:351
void enf_fdie11 ()
{
	QCPP_ENTERF(5226, 2);
	// void()    enf_fdie11    =[    $fdeath11,    enf_fdie11    ] { monster_check_remove_corpse(); };
	QCPP_STATE(65.0f, G->enf_fdie11);
	QCPP_CALL(356575, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_enforcer.qc:355
void enf_die ()
{
	QCPP_ENTERF(5227, 1);
	float t0;
	// if(!VR_AG_Dying())
	t0 = qc::VR_AG_Dying();
	if (!QI(t0))
	{
		// VR_DropEnemyGun(WID_ENFRIFLE);
		qc::VR_DropEnemyGun(16.0f);
	}
	// if(self.health < -35)
	if (E(G->self)->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_mega.mdl", self.health);
		qc::ThrowHead(QSTR(53706, "progs/h_mega.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// EnforcerDrop();
		qc::EnforcerDrop();
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "enforcer/death1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
	// if(random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// enf_die1();
		qc::enf_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// enf_fdie1();
	qc::enf_fdie1();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_enforcer (1 0 0) (-16 -16 -24) (16 16 40) Ambush

*/
// orig_mon_enforcer.qc:388
void monster_enforcer ()
{
	QCPP_ENTERF(5228, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_AGR_Replace(1)) return; // VR: its armed version in its place, its own rifle (vr_agrunt_repl: vr_armedrepl.qc)
	t0 = qc::VR_AGR_Replace(1.0f) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_model2("progs/enforcer.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55470, "progs/enforcer.mdl"));
	// precache_model2("progs/h_mega.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53706, "progs/h_mega.mdl"));
	// precache_model2("progs/laser.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55587, "progs/laser.mdl"));
	// precache_sound2("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55588, "enforcer/death1.wav"));
	// precache_sound2("enforcer/enfire.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
	// precache_sound2("enforcer/enfstop.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55590, "enforcer/enfstop.wav"));
	// precache_sound2("enforcer/idle1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55591, "enforcer/idle1.wav"));
	// precache_sound2("enforcer/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55592, "enforcer/pain1.wav"));
	// precache_sound2("enforcer/pain2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55593, "enforcer/pain2.wav"));
	// precache_sound2("enforcer/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53647, "enforcer/sight1.wav"));
	// precache_sound2("enforcer/sight2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53648, "enforcer/sight2.wav"));
	// precache_sound2("enforcer/sight3.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53649, "enforcer/sight3.wav"));
	// precache_sound2("enforcer/sight4.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53650, "enforcer/sight4.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 356669, -1.0f);
	}
	// self.health = 80;
	QSETF(G->self, fld::health, 356671, 80.0f);
	// self.th_stand = enf_stand1;
	QSETI(G->self, fld::th_stand, 356673, G->enf_stand1);
	// self.th_walk = enf_walk1;
	QSETI(G->self, fld::th_walk, 356675, G->enf_walk1);
	// self.th_run = enf_run1;
	QSETI(G->self, fld::th_run, 356677, G->enf_run1);
	// self.th_pain = enf_pain;
	QSETI(G->self, fld::th_pain, 356679, G->enf_pain);
	// self.th_die = enf_die;
	QSETI(G->self, fld::th_die, 356681, G->enf_die);
	// self.th_missile = enf_atk1;
	QSETI(G->self, fld::th_missile, 356683, G->enf_atk1);
	// self.th_vrshove = enf_shove1;
	QSETI(G->self, fld::th_vrshove, 356685, G->enf_shove1);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = enforcer_start;
		QSETI(G->self, fld::use, 356695, G->enforcer_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 356698, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 356700, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/enforcer.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55470, "progs/enforcer.mdl"));
	// setsize(self, '-14 -14 -24', '14 14 28');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-14.0f, -14.0f, -24.0f), glm::vec3(14.0f, 14.0f, 28.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_enforcer, $paind7, enf_paind7); // VR: knocked down (vr_knockdown.qc): on a knee: paind7 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_enforcer, 89.0f, G->enf_paind7);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void Laser_Touch ()
{
	float *const qg = qcvm->globals;
	qc::Laser_Touch ();
	QCPP_DONEG();
}
void LaunchLaser ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::LaunchLaser (QV(OFS_PARM0), QV(OFS_PARM1));
}
void enforcer_fire ()
{
	float *const qg = qcvm->globals;
	qc::enforcer_fire ();
	QCPP_DONEG();
}
void enf_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand1 ();
	QCPP_DONEG();
}
void enf_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand2 ();
	QCPP_DONEG();
}
void enf_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand3 ();
	QCPP_DONEG();
}
void enf_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand4 ();
	QCPP_DONEG();
}
void enf_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand5 ();
	QCPP_DONEG();
}
void enf_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand6 ();
	QCPP_DONEG();
}
void enf_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_stand7 ();
	QCPP_DONEG();
}
void enf_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk1 ();
	QCPP_DONEG();
}
void enf_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk2 ();
	QCPP_DONEG();
}
void enf_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk3 ();
	QCPP_DONEG();
}
void enf_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk4 ();
	QCPP_DONEG();
}
void enf_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk5 ();
	QCPP_DONEG();
}
void enf_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk6 ();
	QCPP_DONEG();
}
void enf_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk7 ();
	QCPP_DONEG();
}
void enf_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk8 ();
	QCPP_DONEG();
}
void enf_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk9 ();
	QCPP_DONEG();
}
void enf_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk10 ();
	QCPP_DONEG();
}
void enf_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk11 ();
	QCPP_DONEG();
}
void enf_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk12 ();
	QCPP_DONEG();
}
void enf_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk13 ();
	QCPP_DONEG();
}
void enf_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk14 ();
	QCPP_DONEG();
}
void enf_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk15 ();
	QCPP_DONEG();
}
void enf_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::enf_walk16 ();
	QCPP_DONEG();
}
void enf_run1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run1 ();
	QCPP_DONEG();
}
void enf_run2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run2 ();
	QCPP_DONEG();
}
void enf_run3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run3 ();
	QCPP_DONEG();
}
void enf_run4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run4 ();
	QCPP_DONEG();
}
void enf_run5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run5 ();
	QCPP_DONEG();
}
void enf_run6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run6 ();
	QCPP_DONEG();
}
void enf_run7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run7 ();
	QCPP_DONEG();
}
void enf_run8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_run8 ();
	QCPP_DONEG();
}
void enf_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk1 ();
	QCPP_DONEG();
}
void enf_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk2 ();
	QCPP_DONEG();
}
void enf_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk3 ();
	QCPP_DONEG();
}
void enf_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk4 ();
	QCPP_DONEG();
}
void enf_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk5 ();
	QCPP_DONEG();
}
void enf_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk6 ();
	QCPP_DONEG();
}
void enf_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk7 ();
	QCPP_DONEG();
}
void enf_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk8 ();
	QCPP_DONEG();
}
void enf_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk9 ();
	QCPP_DONEG();
}
void enf_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk10 ();
	QCPP_DONEG();
}
void enf_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk11 ();
	QCPP_DONEG();
}
void enf_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk12 ();
	QCPP_DONEG();
}
void enf_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk13 ();
	QCPP_DONEG();
}
void enf_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::enf_atk14 ();
	QCPP_DONEG();
}
void enf_shove1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_shove1 ();
	QCPP_DONEG();
}
void enf_shove2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_shove2 ();
	QCPP_DONEG();
}
void enf_shove3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_shove3 ();
	QCPP_DONEG();
}
void enf_shove4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_shove4 ();
	QCPP_DONEG();
}
void enf_shove5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_shove5 ();
	QCPP_DONEG();
}
void enf_shove6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_shove6 ();
	QCPP_DONEG();
}
void enf_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paina1 ();
	QCPP_DONEG();
}
void enf_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paina2 ();
	QCPP_DONEG();
}
void enf_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paina3 ();
	QCPP_DONEG();
}
void enf_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paina4 ();
	QCPP_DONEG();
}
void enf_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painb1 ();
	QCPP_DONEG();
}
void enf_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painb2 ();
	QCPP_DONEG();
}
void enf_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painb3 ();
	QCPP_DONEG();
}
void enf_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painb4 ();
	QCPP_DONEG();
}
void enf_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painb5 ();
	QCPP_DONEG();
}
void enf_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc1 ();
	QCPP_DONEG();
}
void enf_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc2 ();
	QCPP_DONEG();
}
void enf_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc3 ();
	QCPP_DONEG();
}
void enf_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc4 ();
	QCPP_DONEG();
}
void enf_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc5 ();
	QCPP_DONEG();
}
void enf_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc6 ();
	QCPP_DONEG();
}
void enf_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc7 ();
	QCPP_DONEG();
}
void enf_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_painc8 ();
	QCPP_DONEG();
}
void enf_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind1 ();
	QCPP_DONEG();
}
void enf_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind2 ();
	QCPP_DONEG();
}
void enf_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind3 ();
	QCPP_DONEG();
}
void enf_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind4 ();
	QCPP_DONEG();
}
void enf_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind5 ();
	QCPP_DONEG();
}
void enf_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind6 ();
	QCPP_DONEG();
}
void enf_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind7 ();
	QCPP_DONEG();
}
void enf_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind8 ();
	QCPP_DONEG();
}
void enf_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind9 ();
	QCPP_DONEG();
}
void enf_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind10 ();
	QCPP_DONEG();
}
void enf_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind11 ();
	QCPP_DONEG();
}
void enf_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind12 ();
	QCPP_DONEG();
}
void enf_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind13 ();
	QCPP_DONEG();
}
void enf_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind14 ();
	QCPP_DONEG();
}
void enf_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind15 ();
	QCPP_DONEG();
}
void enf_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind16 ();
	QCPP_DONEG();
}
void enf_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind17 ();
	QCPP_DONEG();
}
void enf_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind18 ();
	QCPP_DONEG();
}
void enf_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::enf_paind19 ();
	QCPP_DONEG();
}
void enf_pain ()
{
	float *const qg = qcvm->globals;
	qc::enf_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void EnforcerDrop ()
{
	float *const qg = qcvm->globals;
	qc::EnforcerDrop ();
	QCPP_DONEG();
}
void enf_die1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die1 ();
	QCPP_DONEG();
}
void enf_die2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die2 ();
	QCPP_DONEG();
}
void enf_die3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die3 ();
	QCPP_DONEG();
}
void enf_die4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die4 ();
	QCPP_DONEG();
}
void enf_die5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die5 ();
	QCPP_DONEG();
}
void enf_die6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die6 ();
	QCPP_DONEG();
}
void enf_die7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die7 ();
	QCPP_DONEG();
}
void enf_die8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die8 ();
	QCPP_DONEG();
}
void enf_die9 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die9 ();
	QCPP_DONEG();
}
void enf_die10 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die10 ();
	QCPP_DONEG();
}
void enf_die11 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die11 ();
	QCPP_DONEG();
}
void enf_die12 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die12 ();
	QCPP_DONEG();
}
void enf_die13 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die13 ();
	QCPP_DONEG();
}
void enf_die14 ()
{
	float *const qg = qcvm->globals;
	qc::enf_die14 ();
	QCPP_DONEG();
}
void enf_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie1 ();
	QCPP_DONEG();
}
void enf_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie2 ();
	QCPP_DONEG();
}
void enf_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie3 ();
	QCPP_DONEG();
}
void enf_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie4 ();
	QCPP_DONEG();
}
void enf_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie5 ();
	QCPP_DONEG();
}
void enf_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie6 ();
	QCPP_DONEG();
}
void enf_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie7 ();
	QCPP_DONEG();
}
void enf_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie8 ();
	QCPP_DONEG();
}
void enf_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie9 ();
	QCPP_DONEG();
}
void enf_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie10 ();
	QCPP_DONEG();
}
void enf_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::enf_fdie11 ();
	QCPP_DONEG();
}
void enf_die ()
{
	float *const qg = qcvm->globals;
	qc::enf_die ();
	QCPP_DONEG();
}
void monster_enforcer ()
{
	float *const qg = qcvm->globals;
	qc::monster_enforcer ();
	QCPP_DONEG();
}
} // namespace qct
