// cu_subs.cpp -- the game code of QuakeC's copper/cu_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int model = 29;
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int owner = 95;
constexpr int impulse = 68;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int dprint = 22;
constexpr int spawn = 13;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_subs.qc:13
void cu_SUB_Null ()
{
	QCPP_ENTERF(21828, 1);
	// void() cu_SUB_Null = {}
	QCPP_LEAVE(); return;
}

// copper/cu_subs.qc:22
void cu_SUB_Remove ()
{
	QCPP_ENTERF(21829, 2);
	// void() cu_SUB_Remove = { remove(self); }
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(783697, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// copper/cu_subs.qc:24
void cu_SUB_RemoveSoon ()
{
	QCPP_ENTERF(21830, 13);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 783699, G->cu_string_null);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 783701, 0.0f);
	// self.touch = cu_SUB_Null;
	QSETI(G->self, fld::touch, 783703, G->cu_SUB_Null);
	// self.use = cu_SUB_Null;
	QSETI(G->self, fld::use, 783705, G->cu_SUB_Null);
	// self.think = cu_SUB_Remove;
	QSETI(G->self, fld::think, 783707, G->cu_SUB_Remove);
	// self.nextthink = time;
	QSETF(G->self, fld::nextthink, 783709, G->time);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs.qc:44
void cu_RemoveTarget (int cu_victim)
{
	QCPP_ENTERF(21831, 4);
	float t0, t1;
	// if (cu_victim.flags & cu_FL_MONSTER && cu_victim.deadflag == cu_DEAD_NO) // iw -- don't change kill count when removing a dead monster
	t0 = (float)((int)E(cu_victim)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(cu_victim)->deadflag == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// cu_addmonster(-1);
		qc::cu_addmonster(-1.0f);
		// else if (cu_victim.cu_customflags & cu_CFL_SPAWNER)
	}
	else if ((float)((int)E(cu_victim)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (cu_victim.count > 0)
		if (E(cu_victim)->count > 0.0f)
		{
			// cu_addmonster(-1 * cu_victim.count);
			qc::cu_addmonster(-1.0f * E(cu_victim)->count);
		}
		// else if (cu_victim.cu_trigger_field != world)
	}
	else if (E(cu_victim)->cu_trigger_field != G->world)
	{
		// remove(cu_victim.cu_trigger_field);
		QBUILTIN(qb::remove, QF(E(cu_victim)->cu_trigger_field));
	}
	// sound(cu_victim, cu_CHAN_VOICE, "misc/null.wav", 1, 1);
	qc::sound(cu_victim, G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, 1.0f);
	// remove (cu_victim);
	QBUILTIN(qb::remove, cu_victim);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs.qc:75
void cu_SUB_CallAsSelf (int cu_fun, int cu_newself)
{
	QCPP_ENTERF(21832, 3);
	int cu_oself;
	// cu_oself = self;
	cu_oself = G->self;
	// self = cu_newself;
	G->self = cu_newself;
	// cu_fun();
	QCALLD(cu_fun);
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs.qc:92
void cu_SUB_ChangeModel (int cu_ent, int cu_mdl)
{
	QCPP_ENTERF(21833, 6);
	glm::vec3 cu_sz, cu_smin, cu_smax;
	// cu_sz = cu_ent.size;
	cu_sz = E(cu_ent)->size;
	// cu_smin = cu_ent.mins;
	cu_smin = E(cu_ent)->mins;
	// cu_smax = cu_ent.maxs;
	cu_smax = E(cu_ent)->maxs;
	// setmodel(cu_ent, cu_mdl);
	QBUILTIN(qb::setmodel, cu_ent, cu_mdl);
	// if (cu_sz == cu_VEC_ORIGIN)
	if (qveq(cu_sz, G->VEC_ORIGIN_))
	{
		// setsize(cu_ent, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
		QBUILTIN(qb::setsize, cu_ent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// }
		QCPP_LEAVE(); return;
	}
	// setsize(cu_ent, cu_smin, cu_smax);
	QBUILTIN(qb::setsize, cu_ent, cu_smin, cu_smax);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs.qc:122
float cu_SUB_ShouldSpawn ()
{
	QCPP_ENTERF(21834, 3);
	float t0, t1;
	int cu_t;
	// if (self.cu_version && self.cu_version <= cu_version_f)
	t0 = E(G->self)->worldtype;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->worldtype <= G->VR_MELEE_GUN_BUTT_;
	}
	if (t0 && t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (self.spawnflags & cu_SPAWN_COOPONLY && self.spawnflags & cu_SPAWN_NOTCOOP)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	if (t0 && t1)
	{
		// dprint("\bwarning:\b cooponly and notincoop flags both set on the same entity");
		QBUILTIN(qb::dprint, QSTR(75657, "........ cooponly and notincoop flags both set on the same e..."));
	}
	// if ( ((self.spawnflags & cu_SPAWN_NOTCOOP) && coop) || ((self.spawnflags & cu_SPAWN_COOPONLY) && !(coop)) )
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	t1 = t0 != 0.0f;
	t0 = t0 && G->coop;
	if (!QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		t1 = t1 && (!G->coop);
	}
	if (t0 || t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (self.impulse)
	if (E(G->self)->impulse != 0.0f)
	{
		// if (self.impulse >= 20 && self.impulse < 40)
		if (E(G->self)->impulse >= 20.0f && E(G->self)->impulse < 40.0f)
		{
			// entity cu_t = spawn();
			cu_t = QBUILTINI(qb::spawn);
			// cu_t.owner = self;
			QSETI(cu_t, fld::owner, 783818, G->self);
			// cu_t.impulse = self.impulse;
			QSETF(cu_t, fld::impulse, 783821, E(G->self)->impulse);
			// cu_t.classname = "tg_imp";
			QSETI(cu_t, fld::classname, 783823, QSTR(75658, "tg_imp"));
			// self.impulse = 0;
			QSETF(G->self, fld::impulse, 783825, 0.0f);
			// return cu_TRUE;
			return QRET(G->TRUE_);
		}
		// else cu_dprint5("\bwarning:\b ", self.classname," with impulse ", ftos(self.impulse), "not in the triggerable range (20-39)\n");
		QBUILTIN(qb::ftos, E(G->self)->impulse);
		qc::cu_dprint5(QSTR(75659, "........ "), QI(QF(E(G->self)->classname)), QSTR(75660, " with impulse "), QI(F(OFS_RETURN)), QSTR(75661, "not in the triggerable range (20-39)\n"));
	}
	// return cu_TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SUB_Null ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_Null ();
	QCPP_DONEG();
}
void cu_SUB_Remove ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_Remove ();
	QCPP_DONEG();
}
void cu_SUB_RemoveSoon ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_RemoveSoon ();
	QCPP_DONEG();
}
void cu_RemoveTarget ()
{
	float *const qg = qcvm->globals;
	qc::cu_RemoveTarget (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_SUB_CallAsSelf ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CallAsSelf (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_SUB_ChangeModel ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_ChangeModel (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_SUB_ShouldSpawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_SUB_ShouldSpawn ();
}
} // namespace qct
