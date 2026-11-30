// vr_mg_world.cpp -- the game code of QuakeC's vr_mg_world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/weapons.h"
#include "gview/vr_mg_world.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int classname = 28;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_func_explode_detonate = 1776;
constexpr int MG_func_explode_die = 1777;
constexpr int func_explode = 1778;
constexpr int MG_func_hurt_touch = 1779;
constexpr int MG_func_hurt_use = 1780;
constexpr int MG_func_hurt_tick = 1781;
constexpr int func_hurt = 1782;
constexpr int ambient_generic = 1783;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_world.qc:19
void MG_func_explode_detonate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_explode_detonate, 8);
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
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// T_RadiusDamage(self, self, 160, world);
	qc::T_RadiusDamage(G->self.ofs (), G->self.ofs (), 160.0f, G->world.ofs ());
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
}

// vr_mg_world.qc:38
void MG_func_explode_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_explode_die, 9);
	const Ent self = game::self ();
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.think = MG_func_explode_detonate;
	self.set (&qfields::think, G->MG_func_explode_detonate);
	// self.nextthink = self.ltime + 0.15;
	self.set (&qfields::nextthink, self->ltime + 0.150000006f);
	// }
}

/*QUAKED func_explode (0 .5 .8) (0 0 0) (32 32 64)
Custom exploding box
*/
// vr_mg_world.qc:50
void func_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_explode, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return;
	}
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// precache_sound ("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// self.health = 20;
	self.set (&qfields::health, 20.0f);
	// self.th_die = MG_func_explode_die;
	self.set (&qfields::th_die, G->MG_func_explode_die);
	// self.classname = "func_explode";
	self.set (&qfields::classname, game::Str (QSTR(53698, "func_explode")));
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// };
}

// vr_mg_world.qc:68
void MG_func_hurt_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_hurt_touch, 2);
	// if(!self.state) return;
	if (!QI(E(G->self)->state))
	{
		return;
	}
	// if(other.health <= 0) return;
	if (E(G->other)->health <= 0.0f)
	{
		return;
	}
	// if(!other.takedamage) return;
	if (!QI(E(G->other)->takedamage))
	{
		return;
	}
	// if(!(other.flags & (FL_CLIENT | FL_MONSTER))) return;
	if (!QI((float)((int)E(G->other)->flags & (int)40.0f)))
	{
		return;
	}
	// if(self.attack_finished > time) return;
	if (E(G->self)->attack_finished > G->time)
	{
		return;
	}
	// T_Damage(other, self, world, self.dmg);
	qc::T_Damage(G->other.ofs (), G->self.ofs (), G->world.ofs (), E(G->self)->dmg);
	// self.attack_finished = time + self.wait;
	game::self ().set (&qfields::attack_finished, G->time + E(G->self)->wait);
	// }
}

// vr_mg_world.qc:79
void MG_func_hurt_use ()
{
	const FnFrame frame (fnum::MG_func_hurt_use, 7);
	const Ent self = game::self ();
	// self.state = 1 - self.state;
	self.set (&qfields::state, 1.0f - self->state);
	// self.attack_finished = 0;
	self.set (&qfields::attack_finished, 0.0f);
	// }
}

// vr_mg_world.qc:85
void MG_func_hurt_tick (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_hurt_tick, 3);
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
		return;
	}
	// entity oother = other;
	oother = G->other.ofs ();
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p) {
	for (;;)
	{
		frame.loop (1);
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
				G->other = Ent (p);
				qc::MG_func_hurt_touch();
			}
			// p = VR_NextPlayer(p);
		}
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// other = oother;
	G->other = Ent (oother);
	// };
}

/*QUAKED func_hurt (0 .5 .8) ?
Hurts alive things when they touch it
*/
// vr_mg_world.qc:107
void func_hurt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_hurt, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		return;
	}
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.touch = MG_func_hurt_touch;
	self.set (&qfields::touch, G->MG_func_hurt_touch);
	// self.use = MG_func_hurt_use;
	self.set (&qfields::use, G->MG_func_hurt_use);
	// self.MG_tick = MG_func_hurt_tick;
	self.set (&qfields::MG_tick, G->MG_func_hurt_tick);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self.ofs ());
	// if(!self.dmg) self.dmg = 10;
	if (!QI(self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
	// if(!self.wait) self.wait = 0.2;
	if (!QI(self->wait))
	{
		self.set (&qfields::wait, 0.200000003f);
	}
	// if(self.spawnflags & FUNC_HURT_START_ON)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = 1;
		self.set (&qfields::state, 1.0f);
	}
	// }
}

/*QUAKED ambient_generic (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// vr_mg_world.qc:130
void ambient_generic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_generic, 3);
	const Ent self = game::self ();
	// if(self.noise == "")
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		// dprint("ambient_generic with no noise. Removing.\n");
		QBUILTIN(qb::dprint, QSTR(55487, "ambient_generic with no noise. Removing.\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!self.volume) self.volume = 0.5;
	if (!QI(self->volume))
	{
		self.set (&qfields::volume, 0.5f);
	}
	// if(!self.delay) self.delay = 3;
	if (!QI(self->delay))
	{
		self.set (&qfields::delay, 3.0f);
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// ambientsound (self.origin, self.noise, self.volume, self.delay);
	QBUILTIN(qb::ambientsound, self->origin, self->noise.bits (), self->volume, self->delay);
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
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
