// vr_mg_func_toss.cpp -- the game code of QuakeC's vr_mg_func_toss.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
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
constexpr int velocity = 16;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int use = 43;
constexpr int netname = 74;
constexpr int delay = 512;
constexpr int oldorigin = 13;
constexpr int movedir = 96;
constexpr int movedir_y = 97;
constexpr int movedir_z = 98;
constexpr int speed = 470;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int wait = 511;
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
} // namespace

namespace qc
{

// vr_mg_func_toss.qc:26
void MG_func_toss_think ()
{
	QCPP_ENTERF(1734, 2);
	float t0;
	// if(vlen(self.velocity) < 0.01)
	t0 = qbi::vlen(E(G->self)->velocity) < 0.00999999978f;
	if (QI(t0))
	{
		// if(self.spawnflags & TOSS_REMOVE_ON_STOP)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// if(self.spawnflags & TOSS_ONLY_REMOVE_IF_FAR_FALL)
			if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// if(vlen(self.oldorigin - self.origin) > 64)
				t0 = qbi::vlen(E(G->self)->oldorigin - E(G->self)->origin) > 64.0f;
				if (!QI(t0)) goto s148838;
				// remove(self);
				QBUILTIN(qb::remove, G->self);
				// return;
				QCPP_LEAVE(); return;
			}
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.velocity = '0 0 0';
s148838:
		QSETV3(G->self, fld::velocity, 148838, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.solid = SOLID_BSP;
		QSETF(G->self, fld::solid, 148840, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 148842, G->AID_PLASMA_);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 148846, G->time + 0.5f);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_toss.qc:53
void MG_func_toss_toss ()
{
	QCPP_ENTERF(1735, 12);
	glm::vec3 min_, max_;
	// vector min = self.mins + '4 4 0';
	min_ = E(G->self)->mins + glm::vec3(4.0f, 4.0f, 0.0f);
	// vector max = self.maxs - '4 4 0' - self.dest2;
	max_ = (E(G->self)->maxs - glm::vec3(4.0f, 4.0f, 0.0f)) - E(G->self)->dest2;
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 148855, G->VR_ATT_DAGGER_);
	// if(self.spawnflags & TOSS_NO_BOUNCE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = MOVETYPE_TOSS;
		QSETF(G->self, fld::movetype, 148861, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// else
		// self.movetype = MOVETYPE_BOUNCE;
	}
	else
	{
		QSETF(G->self, fld::movetype, 148864, G->MOVETYPE_BOUNCE_);
		// setsize(self, min, max);
	}
	QBUILTIN(qb::setsize, G->self, min_, max_);
	// self.velocity = self.movedir;
	QSETV3(G->self, fld::velocity, 148871, E(G->self)->movedir);
	// if(self.noise != "")
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// sound (self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// self.think = MG_func_toss_think;
	QSETI(G->self, fld::think, 148882, G->MG_func_toss_think);
	// self.nextthink = time + 0.25;
	QSETF(G->self, fld::nextthink, 148885, G->time + 0.25f);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_toss.qc:77
void MG_func_toss_use ()
{
	QCPP_ENTERF(1736, 5);
	int t0;
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 148888, G->SUB_Null);
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// self.think = MG_func_toss_toss;
		QSETI(G->self, fld::think, 148893, G->MG_func_toss_toss);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(E(G->self)->ltime + E(G->self)->delay);
		QSETF(G->self, fld::nextthink, 148898, QF(t0));
		// }
		QCPP_LEAVE(); return;
	}
	// MG_func_toss_toss();
	qc::MG_func_toss_toss();
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_toss.qc:90
void MG_func_toss_linkcascade ()
{
	QCPP_ENTERF(1737, 4);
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
		QCPP_LOOP(1);
		if (!o) break;
		// if(o.targetname == self.targetname)
		if (QCPP_SEQ(E(o)->targetname, E(G->self)->targetname))
		{
			// vector p = self.mins + self.size * 0.5;
			p = E(G->self)->mins + (E(G->self)->size * 0.5f);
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
		QSETF(G->self, fld::delay, 148938, mindist);
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_toss.qc:108
void func_toss ()
{
	QCPP_ENTERF(1738, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 148945, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 148947, G->AID_PLASMA_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 148956, E(G->self)->origin);
	// self.use = MG_func_toss_use;
	QSETI(G->self, fld::use, 148958, G->MG_func_toss_use);
	// if(!self.movedir)
	if (qvnot(E(G->self)->movedir))
	{
		// self.movedir = '0 0 200';
		QSETV3(G->self, fld::movedir, 148963, glm::vec3(0.0f, 0.0f, 200.0f));
	}
	// if(self.dest)
	if (!qvnot(E(G->self)->dest))
	{
		// self.movedir_x += crandom() * self.dest_x;
		F(OFS_RETURN) = qc::crandom();
		t0 = E(G->self)->movedir.x + (F(OFS_RETURN) * E(G->self)->dest.x);
		QSETF(G->self, fld::movedir, 148973, t0);
		// self.movedir_y += crandom() * self.dest_y;
		F(OFS_RETURN) = qc::crandom();
		t0 = E(G->self)->movedir.y + (F(OFS_RETURN) * E(G->self)->dest.y);
		QSETF(G->self, fld::movedir_y, 148980, t0);
		// self.movedir_z += crandom() * self.dest_z;
		F(OFS_RETURN) = qc::crandom();
		t0 = E(G->self)->movedir.z + (F(OFS_RETURN) * E(G->self)->dest.z);
		QSETF(G->self, fld::movedir_z, 148987, t0);
	}
	// if(self.spawnflags & TOSS_WAVE_ORIGIN)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.netname = TOSS_WAVE_NETNAME;
		QSETI(G->self, fld::netname, 148993, G->TOSS_WAVE_NETNAME_);
		// if(!self.speed) self.speed = 200;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 148997, 200.0f);
		}
		// else if(!self.delay)
	}
	else if (!QI(E(G->self)->delay))
	{
		// self.think = MG_func_toss_linkcascade;
		QSETI(G->self, fld::think, 149002, G->MG_func_toss_linkcascade);
		// self.nextthink = self.ltime + 0.2;
		QSETF(G->self, fld::nextthink, 149006, E(G->self)->ltime + 0.200000003f);
	}
	// if(self.noise != "")
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// precache_sound (self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_func_toss.qc:148
void MG_func_shatter_use ()
{
	QCPP_ENTERF(1739, 10);
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 149014, G->SUB_Null);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 149016, 0.0f);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 149018, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = self.movedir;
	QSETV3(G->self, fld::velocity, 149021, E(G->self)->movedir);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_func_toss.qc:154
void func_shatter ()
{
	QCPP_ENTERF(1740, 1);
	float dist, t0;
	glm::vec3 v0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_BSP;
	QSETF(G->self, fld::solid, 149028, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 149030, G->AID_PLASMA_);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.pos1 = (self.absmax - (self.size/2));
	QSETV3(G->self, fld::pos1, 149042, E(G->self)->absmax - (E(G->self)->size * 0.5f));
	// if(!self.pos2)
	if (qvnot(E(G->self)->pos2))
	{
		// dprint("No pos2 provided for func_shatter\n");
		QBUILTIN(qb::dprint, QSTR(55400, "No pos2 provided for func_shatter\n"));
		// self.pos2 = self.origin - '0 0 100';
		QSETV3(G->self, fld::pos2, 149051, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 100.0f));
	}
	// dist = vlen(self.pos1 - self.pos2);
	dist = qbi::vlen(E(G->self)->pos1 - E(G->self)->pos2);
	// dist = dist * dist;
	dist = dist * dist;
	// if(!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 200;
		QSETF(G->self, fld::speed, 149061, 200.0f);
	}
	// self.speed = self.speed * 10000/dist;
	QSETF(G->self, fld::speed, 149066, (E(G->self)->speed * 10000.0f) / dist);
	// if(!self.wait) // use for random variance
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 10;
		QSETF(G->self, fld::wait, 149070, 10.0f);
	}
	// self.movedir = normalize(self.pos1 - self.pos2) * self.speed;
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos1 - E(G->self)->pos2));
	v0 = QV(OFS_RETURN) * E(G->self)->speed;
	QSETV3(G->self, fld::movedir, 149078, v0);
	// self.movedir_x = self.movedir_x + crandom() * self.wait;
	t0 = E(G->self)->movedir.x;
	F(OFS_RETURN) = qc::crandom();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
	QSETF(G->self, fld::movedir, 149085, t0);
	// self.movedir_y = self.movedir_y + crandom() * self.wait;
	t0 = E(G->self)->movedir.y;
	F(OFS_RETURN) = qc::crandom();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
	QSETF(G->self, fld::movedir_y, 149092, t0);
	// self.movedir_z = self.movedir_z + crandom() * self.wait;
	t0 = E(G->self)->movedir.z;
	F(OFS_RETURN) = qc::crandom();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->wait);
	QSETF(G->self, fld::movedir_z, 149099, t0);
	// self.use = MG_func_shatter_use;
	QSETI(G->self, fld::use, 149101, G->MG_func_shatter_use);
	// }
	QCPP_LEAVE(); return;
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
