// vr_mg_world.cpp -- the game code of QuakeC's vr_mg_world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/vr_mg_world.h"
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
constexpr int origin_z = 12;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambient_generic_with_no_noise_removing {55487}; // "ambient_generic with no noise. Removing.\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_explode {53698}; // "func_explode"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
constexpr float movetypePush = 7.0f; // MOVETYPE_PUSH
constexpr float solidBbox = 2.0f;    // SOLID_BBOX
// id1's explosive box (maps/b_explob.bsp, quakevr/data/props.txt prop 0): its mass (kg) and volume (32 x 32 x 64)
constexpr float exploboxMass = 80.5f;
constexpr float exploboxVolume = 32.0f * 32.0f * 64.0f;
} // namespace

namespace qc
{

// vr_mg_world.qc:19
void MG_func_explode_detonate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_explode_detonate);
	glm::vec3 pos;
	// vector pos = self.mins + (self.size * 0.5);
	// VR: + its origin: a loose prop's (vr_explobox_physics: its box round its origin, which moves; fixed: 0).
	pos = E (G->self)->origin + E (G->self)->mins + (E (G->self)->size * 0.5f);
	qc::VR_Carry_Forget (G->self); // (blown up in a hand, as id1's barrel_explode)
	game::self ().set (&qfields::model_offset, glm::vec3 (0.0f)); // (the explosion's sprite drawn at its origin)
	// pos_z -= 32;
	pos.z = pos.z - 32.0f;
	// setmodel(self, string_null);
	bi::setmodel (G->self, G->string_null);
	// setorigin(self, pos);
	bi::setorigin (G->self, pos);
	// self.origin_z += 32;
	QSETF (G->self, fld::origin_z, 150216, E (G->self)->origin.z + 32.0f);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// T_RadiusDamage(self, self, 160, world);
	qc::T_RadiusDamage (G->self, G->self, 160.0f, G->world);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// activator = self.enemy;
	G->activator = E (G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// }
}

// vr_mg_world.qc:38
void MG_func_explode_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_explode_die);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.think = MG_func_explode_detonate;
	self.set (&qfields::think, G->MG_func_explode_detonate);
	// self.nextthink = self.ltime + 0.15;
	// VR: a loose prop (MOVETYPE_TOSS: vr_explobox_physics) thinks on the level's clock; only a pusher has an ltime.
	const float clock = self->movetype == movetypePush ? self->ltime : game::glob<QG_VIEW> ().time;
	self.set (&qfields::nextthink, clock + 0.150000006f);
	// }
}

/*QUAKED func_explode (0 .5 .8) (0 0 0) (32 32 64)
Custom exploding box
*/
// vr_mg_world.qc:50
void func_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_explode);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.model);
	bi::setmodel (self, self->model);
	// precache_sound ("weapons/r_exp3.wav");
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	// self.health = 20;
	self.set (&qfields::health, 20.0f);
	// self.th_die = MG_func_explode_die;
	self.set (&qfields::th_die, G->MG_func_explode_die);
	// self.classname = "func_explode";
	self.set (&qfields::classname, qstr::func_explode);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// VR: a loose prop as id1's explosive boxes (misc.cpp VR_Explobox_Setup: pushed, carried, thrown, blown up by a hard
	// hit), its submodel and box kept, when vr_explobox_physics is on.
	if (qbi::cvar_hget (G->cvarh_vr_explobox_physics) != 0.0f)
	{
		// Its origin moved to its middle, the submodel drawn round it (model_offset): it turns, is held and thrown about
		// its middle as every prop (a submodel's origin is the map's 0 0 0: a degree's turn swung it many units).
		const glm::vec3 lo = self->mins, hi = self->maxs; // (setmodel's: the submodel's box in the map)
		const glm::vec3 middle = (lo + hi) * 0.5f;
		self.set (&qfields::model_offset, -middle);
		self.set (&qfields::solid, solidBbox);
		bi::setorigin (self, middle);
		bi::setsize (self, lo - middle, hi - middle); // (relinked as a box)
		self.set (&qfields::vr_blocksight, 1.0f); // monsters don't see through it (as id1's)
		// as heavy as id1's box per its volume (a submodel has no Held Object Offsets: a solid block's weight, 10 times it)
		const glm::vec3 size = self->size;
		self.set (&qfields::vr_prop_mass, exploboxMass * (size.x * size.y * size.z) / exploboxVolume);
		qc::VR_Explobox_Setup (self);
	}
	// };
}

// vr_mg_world.qc:68
void MG_func_hurt_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_hurt_touch);
	// if(!self.state) return;
	if (!QI (E (G->self)->state))
	{
		return;
	}
	// if(other.health <= 0) return;
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	// if(!other.takedamage) return;
	if (!QI (E (G->other)->takedamage))
	{
		return;
	}
	// if(!(other.flags & (FL_CLIENT | FL_MONSTER))) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)40.0f)))
	{
		return;
	}
	// if(self.attack_finished > time) return;
	if (E (G->self)->attack_finished > G->time)
	{
		return;
	}
	// T_Damage(other, self, world, self.dmg);
	qc::T_Damage (G->other, G->self, G->world, E (G->self)->dmg);
	// self.attack_finished = time + self.wait;
	game::self ().set (&qfields::attack_finished, G->time + E (G->self)->wait);
	// }
}

// vr_mg_world.qc:79
void MG_func_hurt_use (Ent self)
{
	const FnFrame frame (fnum::MG_func_hurt_use);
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
	const FnFrame frame (fnum::MG_func_hurt_tick);
	float t0 = F (77503); // (read before written on a path: the VM's slot)
	float t4 = F (80529); // (read before written on a path: the VM's slot)
	float got, t3;
	int oother, p;
	// if(!self.state || self.attack_finished > time) return;
	t3 = !E (G->self)->state;
	if (!QI (t3))
	{
		t0 = E (G->self)->attack_finished > G->time;
	}
	if (t3 || t0)
	{
		return;
	}
	// entity oother = other;
	oother = G->other.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p) {
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.ishuman && p.health > 0 && VRHandsTracked(p)) {
		t3 = E (p)->ishuman;
		t0 = t3 != 0.0f;
		if (QI (t0))
		{
			t0 = E (p)->health > 0.0f;
		}
		t3 = t3 && t0;
		if (QI (t3))
		{
			t4 = !(!(float)((int)E (p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		}
		if (t3 && t4)
		{
			// traceline(p.handpos, p.handpos, FALSE, p);
			bi::traceline (E (p)->handpos, E (p)->handpos, G->cVR_OffHand, Ent (p));
			// float got = ((trace_ent == self) && (trace_startsolid || trace_allsolid));
			t3 = G->trace_ent == G->self;
			if (QI (t3))
			{
				t4 = G->trace_startsolid || G->trace_allsolid;
			}
			got = t3 && t4;
			// if(!got) {
			if (!QI (got))
			{
				// traceline(p.offhandpos, p.offhandpos, FALSE, p);
				bi::traceline (E (p)->offhandpos, E (p)->offhandpos, G->cVR_OffHand, Ent (p));
				// got = ((trace_ent == self) && (trace_startsolid || trace_allsolid));
				t3 = G->trace_ent == G->self;
				if (QI (t3))
				{
					t4 = G->trace_startsolid || G->trace_allsolid;
				}
				got = t3 && t4;
			}
			// if(got) { other = p; MG_func_hurt_touch(); }
			if (got != 0.0f)
			{
				G->other = Ent (p);
				qc::MG_func_hurt_touch ();
			}
			// p = VR_NextPlayer(p);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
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
void func_hurt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_hurt);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// self.solid = SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// self.touch = MG_func_hurt_touch;
	self.set (&qfields::touch, G->MG_func_hurt_touch);
	// self.use = MG_func_hurt_use;
	self.set (&qfields::use, G->MG_func_hurt_use);
	// self.MG_tick = MG_func_hurt_tick;
	self.set (&qfields::MG_tick, G->MG_func_hurt_tick);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity (self);
	// if(!self.dmg) self.dmg = 10;
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 10.0f);
	}
	// if(!self.wait) self.wait = 0.2;
	if (!QI (self->wait))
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
void ambient_generic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_generic);
	// if(self.noise == "")
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		// dprint("ambient_generic with no noise. Removing.\n");
		bi::dprint (qstr::ambient_generic_with_no_noise_removing);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!self.volume) self.volume = 0.5;
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.5f);
	}
	// if(!self.delay) self.delay = 3;
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 3.0f);
	}
	// precache_sound (self.noise);
	bi::precache_sound (self->noise);
	// ambientsound (self.origin, self.noise, self.volume, self.delay);
	bi::ambientsound (self->origin, self->noise, self->volume, self->delay);
	// makestatic(self);
	bi::makestatic (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_func_explode_detonate ()
{
	float* const qg = qcvm->globals;
	qc::MG_func_explode_detonate ();
	QCPP_DONEG ();
}
void MG_func_explode_die ()
{
	float* const qg = qcvm->globals;
	qc::MG_func_explode_die (game::self ());
	QCPP_DONEG ();
}
void func_explode ()
{
	float* const qg = qcvm->globals;
	qc::func_explode (game::self ());
	QCPP_DONEG ();
}
void MG_func_hurt_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG_func_hurt_touch ();
	QCPP_DONEG ();
}
void MG_func_hurt_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_func_hurt_use (game::self ());
	QCPP_DONEG ();
}
void MG_func_hurt_tick ()
{
	float* const qg = qcvm->globals;
	qc::MG_func_hurt_tick (F (OFS_PARM0));
	QCPP_DONEG ();
}
void func_hurt ()
{
	float* const qg = qcvm->globals;
	qc::func_hurt (game::self ());
	QCPP_DONEG ();
}
void ambient_generic ()
{
	float* const qg = qcvm->globals;
	qc::ambient_generic (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
