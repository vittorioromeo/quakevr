// vr_mg_func_toss.cpp -- the game code of QuakeC's vr_mg_func_toss.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/frikbot.h"
#include "decls/weapons.h"
#include "gview/vr_mg_func_toss.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int netname = 74;
constexpr int movedir = 96;
constexpr int movedir_y = 97;
constexpr int movedir_z = 98;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setsize = 5;
constexpr int find = 17;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_func_toss_think = 1734;
constexpr int MG_func_toss_toss = 1735;
constexpr int MG_func_toss_use = 1736;
constexpr int MG_func_toss_linkcascade = 1737;
constexpr int func_toss = 1738;
constexpr int MG_func_shatter_use = 1739;
constexpr int func_shatter = 1740;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_func_toss.qc:26
void MG_func_toss_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_toss_think, 2);
	const Ent self = game::self ();
	float t0;
	// if(vlen(self.velocity) < 0.01)
	t0 = qbi::vlen(self->velocity) < 0.00999999978f;
	if (QI(t0))
	{
		// if(self.spawnflags & TOSS_REMOVE_ON_STOP)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// if(self.spawnflags & TOSS_ONLY_REMOVE_IF_FAR_FALL)
			if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// if(vlen(self.oldorigin - self.origin) > 64)
				t0 = qbi::vlen(self->oldorigin - self->origin) > 64.0f;
				if (!QI(t0)) goto s148838;
				// remove(self);
				QBUILTIN(qb::remove, G->self);
				// return;
				return;
			}
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			return;
		}
		// self.velocity = '0 0 0';
s148838:
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.solid = SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// return;
		return;
	}
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// }
}

// vr_mg_func_toss.qc:53
void MG_func_toss_toss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_toss_toss, 12);
	const Ent self = game::self ();
	glm::vec3 min_, max_;
	// vector min = self.mins + '4 4 0';
	min_ = self->mins + glm::vec3(4.0f, 4.0f, 0.0f);
	// vector max = self.maxs - '4 4 0' - self.dest2;
	max_ = (self->maxs - glm::vec3(4.0f, 4.0f, 0.0f)) - self->dest2;
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// if(self.spawnflags & TOSS_NO_BOUNCE)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = MOVETYPE_TOSS;
		self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// self.movetype = MOVETYPE_BOUNCE;
	}
	else
	{
		self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// setsize(self, min, max);
	}
	QBUILTIN(qb::setsize, G->self, min_, max_);
	// self.velocity = self.movedir;
	self.set (&qfields::velocity, self->movedir);
	// if(self.noise != "")
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		// sound (self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// self.think = MG_func_toss_think;
	self.set (&qfields::think, G->MG_func_toss_think);
	// self.nextthink = time + 0.25;
	self.set (&qfields::nextthink, G->time + 0.25f);
	// }
}

// vr_mg_func_toss.qc:77
void MG_func_toss_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_toss_use, 5);
	const Ent self = game::self ();
	int t0;
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// if(self.delay)
	if (self->delay != 0.0f)
	{
		// self.think = MG_func_toss_toss;
		self.set (&qfields::think, G->MG_func_toss_toss);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(self->ltime + self->delay);
		self.set (&qfields::nextthink, QF(t0));
		// }
		return;
	}
	// MG_func_toss_toss();
	qc::MG_func_toss_toss();
	// }
}

// vr_mg_func_toss.qc:90
void MG_func_toss_linkcascade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_toss_linkcascade, 4);
	const Ent self = game::self ();
	float dist, mindist;
	int o;
	glm::vec3 p;
	// entity o = find(world, netname, TOSS_WAVE_NETNAME);
	o = QBUILTINI(qb::find, G->world, fld::netname, G->TOSS_WAVE_NETNAME_);
	// float dist, mindist = 16384;
	mindist = 16384.0f;
	// while(o)
	for (;;)
	{
		frame.loop (1);
		if (!o) break;
		// if(o.targetname == self.targetname)
		if (QCPP_SEQ(E(o)->targetname, self->targetname))
		{
			// vector p = self.mins + self.size * 0.5;
			p = self->mins + (self->size * 0.5f);
			// p -= o.mins + o.size * 0.5;
			p = p - (E(o)->mins + (E(o)->size * 0.5f));
			// dist = vlen(p) / o.speed;
			dist = qbi::vlen(p) / E(o)->speed;
			// if(dist < mindist) mindist = dist;
			if (dist < mindist)
			{
				mindist = dist;
			}
			// o = find(o, netname, TOSS_WAVE_NETNAME);
		}
		o = QBUILTINI(qb::find, o, fld::netname, G->TOSS_WAVE_NETNAME_);
	}
	// }
	// if(mindist < 16384)
	if (mindist < 16384.0f)
	{
		// self.delay = mindist;
		self.set (&qfields::delay, mindist);
	}
	// }
}

// vr_mg_func_toss.qc:108
void func_toss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_toss, 1);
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
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.use = MG_func_toss_use;
	self.set (&qfields::use, G->MG_func_toss_use);
	// if(!self.movedir)
	if (qvnot(self->movedir))
	{
		// self.movedir = '0 0 200';
		self.set (&qfields::movedir, glm::vec3(0.0f, 0.0f, 200.0f));
	}
	// if(self.dest)
	if (!qvnot(self->dest))
	{
		// self.movedir_x += crandom() * self.dest_x;
		F(OFS_RETURN) = qc::crandom();
		t0 = self->movedir.x + (F(OFS_RETURN) * self->dest.x);
		QSETF(G->self, fld::movedir, 148973, t0);
		// self.movedir_y += crandom() * self.dest_y;
		F(OFS_RETURN) = qc::crandom();
		t0 = self->movedir.y + (F(OFS_RETURN) * self->dest.y);
		QSETF(G->self, fld::movedir_y, 148980, t0);
		// self.movedir_z += crandom() * self.dest_z;
		F(OFS_RETURN) = qc::crandom();
		t0 = self->movedir.z + (F(OFS_RETURN) * self->dest.z);
		QSETF(G->self, fld::movedir_z, 148987, t0);
	}
	// if(self.spawnflags & TOSS_WAVE_ORIGIN)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.netname = TOSS_WAVE_NETNAME;
		self.set (&qfields::netname, game::Str (G->TOSS_WAVE_NETNAME_));
		// if(!self.speed) self.speed = 200;
		if (!QI(self->speed))
		{
			self.set (&qfields::speed, 200.0f);
		}
		// else if(!self.delay)
	}
	else if (!QI(self->delay))
	{
		// self.think = MG_func_toss_linkcascade;
		self.set (&qfields::think, G->MG_func_toss_linkcascade);
		// self.nextthink = self.ltime + 0.2;
		self.set (&qfields::nextthink, self->ltime + 0.200000003f);
	}
	// if(self.noise != "")
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		// precache_sound (self.noise);
		QBUILTIN(qb::precache_sound, self->noise.bits ());
	}
	// }
}

// vr_mg_func_toss.qc:148
void MG_func_shatter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_func_shatter_use, 10);
	const Ent self = game::self ();
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = self.movedir;
	self.set (&qfields::velocity, self->movedir);
	// };
}

// vr_mg_func_toss.qc:154
void func_shatter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_shatter, 1);
	const Ent self = game::self ();
	float dist, t0;
	glm::vec3 v0;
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
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.pos1 = (self.absmax - (self.size/2));
	self.set (&qfields::pos1, self->absmax - (self->size * 0.5f));
	// if(!self.pos2)
	if (qvnot(self->pos2))
	{
		// dprint("No pos2 provided for func_shatter\n");
		QBUILTIN(qb::dprint, QSTR(55400, "No pos2 provided for func_shatter\n"));
		// self.pos2 = self.origin - '0 0 100';
		self.set (&qfields::pos2, self->origin - glm::vec3(0.0f, 0.0f, 100.0f));
	}
	// dist = vlen(self.pos1 - self.pos2);
	dist = qbi::vlen(self->pos1 - self->pos2);
	// dist = dist * dist;
	dist = dist * dist;
	// if(!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 200;
		self.set (&qfields::speed, 200.0f);
	}
	// self.speed = self.speed * 10000/dist;
	self.set (&qfields::speed, (self->speed * 10000.0f) / dist);
	// if(!self.wait) // use for random variance
	if (!QI(self->wait))
	{
		// self.wait = 10;
		self.set (&qfields::wait, 10.0f);
	}
	// self.movedir = normalize(self.pos1 - self.pos2) * self.speed;
	QSETV(OFS_RETURN, qbi::normalize(self->pos1 - self->pos2));
	v0 = QV(OFS_RETURN) * self->speed;
	self.set (&qfields::movedir, v0);
	// self.movedir_x = self.movedir_x + crandom() * self.wait;
	t0 = self->movedir.x;
	F(OFS_RETURN) = qc::crandom();
	t0 = t0 + (F(OFS_RETURN) * self->wait);
	QSETF(G->self, fld::movedir, 149085, t0);
	// self.movedir_y = self.movedir_y + crandom() * self.wait;
	t0 = self->movedir.y;
	F(OFS_RETURN) = qc::crandom();
	t0 = t0 + (F(OFS_RETURN) * self->wait);
	QSETF(G->self, fld::movedir_y, 149092, t0);
	// self.movedir_z = self.movedir_z + crandom() * self.wait;
	t0 = self->movedir.z;
	F(OFS_RETURN) = qc::crandom();
	t0 = t0 + (F(OFS_RETURN) * self->wait);
	QSETF(G->self, fld::movedir_z, 149099, t0);
	// self.use = MG_func_shatter_use;
	self.set (&qfields::use, G->MG_func_shatter_use);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_func_toss_think ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_toss_think ();
	QCPP_DONEG();
}
void MG_func_toss_toss ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_toss_toss ();
	QCPP_DONEG();
}
void MG_func_toss_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_toss_use ();
	QCPP_DONEG();
}
void MG_func_toss_linkcascade ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_toss_linkcascade ();
	QCPP_DONEG();
}
void func_toss ()
{
	float *const qg = qcvm->globals;
	qc::func_toss ();
	QCPP_DONEG();
}
void MG_func_shatter_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_func_shatter_use ();
	QCPP_DONEG();
}
void func_shatter ()
{
	float *const qg = qcvm->globals;
	qc::func_shatter ();
	QCPP_DONEG();
}
} // namespace qct
