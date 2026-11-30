// vr_mg_world.cpp -- the game code of QuakeC's vr_mg_world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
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
constexpr int origin_z = 12;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int angles = 19;
constexpr int movetype = 8;
constexpr int health = 48;
constexpr int th_die = 468;
constexpr int classname = 28;
constexpr int attack_finished = 475;
constexpr int state = 529;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int MG_tick = 1962;
constexpr int dmg = 518;
constexpr int wait = 511;
constexpr int volume = 540;
constexpr int delay = 512;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int WriteVec3 = 273;
constexpr int precache_sound = 18;
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int ambientsound = 50;
constexpr int makestatic = 47;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_world.qc:19
void MG_func_explode_detonate ()
{
	QCPP_ENTERF(1776, 8);
	glm::vec3 pos;
	// vector pos = self.mins + (self.size * 0.5);
	pos = E(G->self)->mins + (E(G->self)->size * 0.5f);
	// pos_z -= 32;
	pos.z = pos.z - 32.0f;
	// setmodel(self, string_null);
	QBUILTIN(qb::setmodel, G->self, G->string_null);
	// setorigin(self, pos);
	QBUILTIN(qb::setorigin, G->self, pos);
	// self.origin_z += 32;
	QSETF(G->self, fld::origin_z, 150216, E(G->self)->origin.z + 32.0f);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 150218, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 150220, 0.0f);
	// T_RadiusDamage(self, self, 160, world);
	qc::T_RadiusDamage(G->self, G->self, 160.0f, G->world);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// BecomeExplosion();
	qc::BecomeExplosion();
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_world.qc:38
void MG_func_explode_die ()
{
	QCPP_ENTERF(1777, 9);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 150240, 0.0f);
	// self.think = MG_func_explode_detonate;
	QSETI(G->self, fld::think, 150242, G->MG_func_explode_detonate);
	// self.nextthink = self.ltime + 0.15;
	QSETF(G->self, fld::nextthink, 150246, E(G->self)->ltime + 0.150000006f);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_explode (0 .5 .8) (0 0 0) (32 32 64)
Custom exploding box
*/
// vr_mg_world.qc:50
void func_explode ()
{
	QCPP_ENTERF(1778, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 150253, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 150255, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 150257, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// precache_sound ("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// self.health = 20;
	QSETF(G->self, fld::health, 150264, 20.0f);
	// self.th_die = MG_func_explode_die;
	QSETI(G->self, fld::th_die, 150266, G->MG_func_explode_die);
	// self.classname = "func_explode";
	QSETI(G->self, fld::classname, 150268, QSTR(53698, "func_explode"));
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 150270, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_world.qc:68
void MG_func_hurt_touch ()
{
	QCPP_ENTERF(1779, 2);
	// if(!self.state) return;
	if (!QI(E(G->self)->state))
	{
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0) return;
	if (E(G->other)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if(!other.takedamage) return;
	if (!QI(E(G->other)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// if(!(other.flags & (FL_CLIENT | FL_MONSTER))) return;
	if (!QI((float)((int)E(G->other)->flags & (int)40.0f)))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.attack_finished > time) return;
	if (E(G->self)->attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// T_Damage(other, self, world, self.dmg);
	qc::T_Damage(G->other, G->self, G->world, E(G->self)->dmg);
	// self.attack_finished = time + self.wait;
	QSETF(G->self, fld::attack_finished, 150298, G->time + E(G->self)->wait);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_world.qc:79
void MG_func_hurt_use ()
{
	QCPP_ENTERF(1780, 7);
	// self.state = 1 - self.state;
	QSETF(G->self, fld::state, 150303, 1.0f - E(G->self)->state);
	// self.attack_finished = 0;
	QSETF(G->self, fld::attack_finished, 150305, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_world.qc:85
void MG_func_hurt_tick (float)
{
	QCPP_ENTERF(1781, 3);
	float t0 = F(77503); // (read before written on a path: the VM's slot)
	float t4 = F(80529); // (read before written on a path: the VM's slot)
	float got, t3;
	int oother, p;
	// if(!self.state || self.attack_finished > time) return;
	t3 = !E(G->self)->state;
	if (!QI(t3))
	{
		t0 = E(G->self)->attack_finished > G->time;
	}
	if (t3 || t0)
	{
		QCPP_LEAVE(); return;
	}
	// entity oother = other;
	oother = G->other;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!p) break;
		// if(p.ishuman && p.health > 0 && VRHandsTracked(p)) {
		t3 = E(p)->ishuman;
		t0 = t3 != 0.0f;
		if (QI(t0))
		{
			t0 = E(p)->health > 0.0f;
		}
		t3 = t3 && t0;
		if (QI(t3))
		{
			t4 = !(!(float)((int)E(p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		}
		if (t3 && t4)
		{
			// traceline(p.handpos, p.handpos, FALSE, p);
			QBUILTIN(qb::traceline, E(p)->handpos, E(p)->handpos, G->cVR_OffHand, p);
			// float got = ((trace_ent == self) && (trace_startsolid || trace_allsolid));
			t3 = G->trace_ent == G->self;
			if (QI(t3))
			{
				t4 = G->trace_startsolid || G->trace_allsolid;
			}
			got = t3 && t4;
			// if(!got) {
			if (!QI(got))
			{
				// traceline(p.offhandpos, p.offhandpos, FALSE, p);
				QBUILTIN(qb::traceline, E(p)->offhandpos, E(p)->offhandpos, G->cVR_OffHand, p);
				// got = ((trace_ent == self) && (trace_startsolid || trace_allsolid));
				t3 = G->trace_ent == G->self;
				if (QI(t3))
				{
					t4 = G->trace_startsolid || G->trace_allsolid;
				}
				got = t3 && t4;
			}
			// if(got) { other = p; MG_func_hurt_touch(); }
			if (got != 0.0f)
			{
				G->other = p;
				qc::MG_func_hurt_touch();
			}
			// p = VR_NextPlayer(p);
		}
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// other = oother;
	G->other = oother;
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_hurt (0 .5 .8) ?
Hurts alive things when they touch it
*/
// vr_mg_world.qc:107
void func_hurt ()
{
	QCPP_ENTERF(1782, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 150373, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 150375, G->AID_PLASMA_);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.touch = MG_func_hurt_touch;
	QSETI(G->self, fld::touch, 150383, G->MG_func_hurt_touch);
	// self.use = MG_func_hurt_use;
	QSETI(G->self, fld::use, 150385, G->MG_func_hurt_use);
	// self.MG_tick = MG_func_hurt_tick;
	QSETI(G->self, fld::MG_tick, 150387, G->MG_func_hurt_tick);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self);
	// if(!self.dmg) self.dmg = 10;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 150393, 10.0f);
	}
	// if(!self.wait) self.wait = 0.2;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 150397, 0.200000003f);
	}
	// if(self.spawnflags & FUNC_HURT_START_ON)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 150403, 1.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED ambient_generic (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// vr_mg_world.qc:130
void ambient_generic ()
{
	QCPP_ENTERF(1783, 3);
	// if(self.noise == "")
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// dprint("ambient_generic with no noise. Removing.\n");
		QBUILTIN(qb::dprint, QSTR(55487, "ambient_generic with no noise. Removing.\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.volume) self.volume = 0.5;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 150416, 0.5f);
	}
	// if(!self.delay) self.delay = 3;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 150420, 3.0f);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// ambientsound (self.origin, self.noise, self.volume, self.delay);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QF(E(G->self)->noise), E(G->self)->volume, E(G->self)->delay);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_func_explode_detonate ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_explode_detonate ();
	QCPP_DONEG();
}
void MG_func_explode_die ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_explode_die ();
	QCPP_DONEG();
}
void func_explode ()
{
	float *const qg = qcvm->globals;
	qc::func_explode ();
	QCPP_DONEG();
}
void MG_func_hurt_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_hurt_touch ();
	QCPP_DONEG();
}
void MG_func_hurt_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_hurt_use ();
	QCPP_DONEG();
}
void MG_func_hurt_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_hurt_tick (F(OFS_PARM0));
	QCPP_DONEG();
}
void func_hurt ()
{
	float *const qg = qcvm->globals;
	qc::func_hurt ();
	QCPP_DONEG();
}
void ambient_generic ()
{
	float *const qg = qcvm->globals;
	qc::ambient_generic ();
	QCPP_DONEG();
}
} // namespace qct
