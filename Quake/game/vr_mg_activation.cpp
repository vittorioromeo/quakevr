// vr_mg_activation.cpp -- the game code of QuakeC's vr_mg_activation.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_mg3.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int use = 43;
constexpr int pausetime = 515;
constexpr int MG_deferred = 1971;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int flags = 76;
constexpr int MG_monster_activator = 1982;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int MG_monster_start = 1981;
constexpr int MG_monster_model = 1972;
constexpr int MG_monster_mins = 1973;
constexpr int MG_monster_maxs = 1976;
constexpr int MG_monster_solid = 1979;
constexpr int MG_monster_move = 1980;
constexpr int takedamage = 59;
constexpr int classname = 28;
constexpr int state = 529;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_activation.qc:29
void MG_MonsterBeginWalking ()
{
	QCPP_ENTERF(1706, 5);
	// if(self.health <= 0 || self.deadflag) return; // QVR: killed while it stood paused: its trigger never raises the body
	if ((E(G->self)->health <= 0.0f) || E(G->self)->deadflag)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = monster_use;
	QSETI(G->self, fld::use, 147602, G->monster_use);
	// self.pausetime = 0;
	QSETF(G->self, fld::pausetime, 147604, 0.0f);
	// self.th_walk();
	QCALLD(E(G->self)->th_walk);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_activation.qc:37
float MG_MonsterStartPaused ()
{
	QCPP_ENTERF(1707, 1);
	float t0, t1;
	// if(!(MG_WorldCampaign() && (self.spawnflags & 4096))) return FALSE;
	t0 = qc::MG_WorldCampaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)4096.0f);
	}
	if (!(t0 && t1))
	{
		return QRET(0.0f);
	}
	// self.pausetime = 99999999;
	QSETF(G->self, fld::pausetime, 147618, 100000000.0f);
	// self.th_stand();
	QCALLD(E(G->self)->th_stand);
	// self.use = MG_MonsterBeginWalking;
	QSETI(G->self, fld::use, 147622, G->MG_MonsterBeginWalking);
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_mg_activation.qc:44
void MG_MonsterRunStart ()
{
	QCPP_ENTERF(1708, 4);
	float t1;
	int oldact, t0;
	// entity oldact = activator;
	oldact = G->activator;
	// activator = self.MG_monster_activator;
	G->activator = E(G->self)->MG_monster_activator;
	// self.MG_monster_start();
	QCALLD(E(G->self)->MG_monster_start);
	// if(MGH_Active()) MGH_MarkMonster();
	t0 = QI(qc::MGH_Active() != 0.0f);
	if (t0)
	{
		qc::MGH_MarkMonster();
	}
	// if((self.spawnflags & 4) && (self.spawnflags & 8)) monster_use();
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)4.0f));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)8.0f);
	}
	if (QF(t0) && t1)
	{
		qc::monster_use();
	}
	// activator = oldact;
	G->activator = oldact;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_activation.qc:52
void MG_MonsterActivate ()
{
	QCPP_ENTERF(1709, 2);
	// if(!self.MG_deferred) return;
	if (!QI(E(G->self)->MG_deferred))
	{
		QCPP_LEAVE(); return;
	}
	// self.MG_deferred = FALSE;
	QSETF(G->self, fld::MG_deferred, 147647, 0.0f);
	// self.solid = self.MG_monster_solid;
	QSETF(G->self, fld::solid, 147650, E(G->self)->MG_monster_solid);
	// self.movetype = self.MG_monster_move;
	QSETF(G->self, fld::movetype, 147653, E(G->self)->MG_monster_move);
	// setmodel(self, self.MG_monster_model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->MG_monster_model));
	// setsize(self, self.MG_monster_mins, self.MG_monster_maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->MG_monster_mins, E(G->self)->MG_monster_maxs);
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 147664, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.MG_monster_activator = activator;
	QSETI(G->self, fld::MG_monster_activator, 147666, G->activator);
	// spawn_tdeath(self.origin, self);
	qc::spawn_tdeath(E(G->self)->origin, G->self);
	// if(self.spawnflags & 16) spawn_tfog(self.origin);
	if ((float)((int)E(G->self)->spawnflags & (int)16.0f) != 0.0f)
	{
		qc::spawn_tfog(E(G->self)->origin);
	}
	// self.think = MG_MonsterRunStart;
	QSETI(G->self, fld::think, 147677, G->MG_MonsterRunStart);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 147680, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_activation.qc:67
float MG_MonsterPrepare (int start)
{
	QCPP_ENTERF(1710, 1);
	float t0;
	// if(MG3_RuneRemoved()) return TRUE; // Dawn of the Machine: not with this many runes (every monster's start)
	t0 = qc::MG3_RuneRemoved() != 0.0f;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// if(!MG_WorldCampaign() || !(self.spawnflags & 4)) return FALSE;
	if (!qc::MG_WorldCampaign() || !(float)((int)E(G->self)->spawnflags & (int)4.0f))
	{
		return QRET(0.0f);
	}
	// self.MG_monster_start = start;
	QSETI(G->self, fld::MG_monster_start, 147696, start);
	// self.MG_monster_model = self.model;
	QSETI(G->self, fld::MG_monster_model, 147699, E(G->self)->model);
	// self.MG_monster_mins = self.mins;
	QSETV3(G->self, fld::MG_monster_mins, 147702, E(G->self)->mins);
	// self.MG_monster_maxs = self.maxs;
	QSETV3(G->self, fld::MG_monster_maxs, 147705, E(G->self)->maxs);
	// self.MG_monster_solid = self.solid;
	QSETF(G->self, fld::MG_monster_solid, 147708, E(G->self)->solid);
	// self.MG_monster_move = self.movetype;
	QSETF(G->self, fld::MG_monster_move, 147711, E(G->self)->movetype);
	// self.MG_deferred = TRUE;
	QSETF(G->self, fld::MG_deferred, 147713, G->TRUE_);
	// self.use = MG_MonsterActivate;
	QSETI(G->self, fld::use, 147715, G->MG_MonsterActivate);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 147717, 0.0f);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 147719, G->SUB_Null);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 147721, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 147723, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 147725, 0.0f);
	// self.flags = self.flags - (self.flags & FL_MONSTER); // Official FL_FUTUREMONSTER collides with VR FL_SPECIFICDAMAGE; MG_deferred owns it.
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::flags, 147731, t0);
	// setmodel(self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_mg_activation.qc:89
void MG_KillTarget (int t)
{
	QCPP_ENTERF(1711, 3);
	float t0, t1;
	// if(t.MG_deferred) MG_MonsterKillDeferred(t, activator);
	if (E(t)->MG_deferred != 0.0f)
	{
		qc::MG_MonsterKillDeferred(t, G->activator);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(t.flags & FL_MONSTER && t.health > 0) Killed(t, activator);
	t0 = (float)((int)E(t)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(t)->health > 0.0f;
	}
	if (t0 && t1)
	{
		qc::Killed(t, G->activator);
		// };
		QCPP_LEAVE(); return;
	}
	// else remove(t);
	QBUILTIN(qb::remove, t);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_activation.qc:94
void MG_MonsterKillDeferred (int m, int)
{
	QCPP_ENTERF(1712, 2);
	// if(!m.MG_deferred) return;
	if (!QI(E(m)->MG_deferred))
	{
		QCPP_LEAVE(); return;
	}
	// m.MG_deferred = FALSE;
	QSETF(m, fld::MG_deferred, 147762, 0.0f);
	// killed_monsters++;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// remove(m);
	QBUILTIN(qb::remove, m);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg_activation.qc:102
void MG_CoopActivate ()
{
	QCPP_ENTERF(1713, 4);
	float ternary;
	int s;
	// entity s = find(world, classname, "info_player_coop");
	s = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
	// while(s) { s.state = s.targetname == self.target ? 73 : 0; s = find(s, classname, "info_player_coop"); }
	for (;;)
	{
		QCPP_LOOP(1);
		if (!s) break;
		if (QCPP_SEQ(E(s)->targetname, E(G->self)->target))
		{
			ternary = 73.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		QSETF(s, fld::state, 147784, ternary);
		s = QBUILTINI(qb::find, s, fld::classname, QSTR(55342, "info_player_coop"));
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_activate_coop_spawns (1 0 1) (-8 -8 -8) (8 8 8)
Activates the named cooperative checkpoint spawnpoints and disables the previous set.
*/
// vr_mg_activation.qc:109
void trigger_activate_coop_spawns ()
{
	QCPP_ENTERF(1714, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!coop) { remove(self); return; }
	if (!QI(G->coop))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// self.use = MG_CoopActivate;
	QSETI(G->self, fld::use, 147801, G->MG_CoopActivate);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_MonsterBeginWalking ()
{
	float *const qg = qcvm->globals;
	qc::MG_MonsterBeginWalking ();
	QCPP_DONEG();
}
void MG_MonsterStartPaused ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_MonsterStartPaused ();
}
void MG_MonsterRunStart ()
{
	float *const qg = qcvm->globals;
	qc::MG_MonsterRunStart ();
	QCPP_DONEG();
}
void MG_MonsterActivate ()
{
	float *const qg = qcvm->globals;
	qc::MG_MonsterActivate ();
	QCPP_DONEG();
}
void MG_MonsterPrepare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_MonsterPrepare (I(OFS_PARM0));
}
void MG_KillTarget ()
{
	float *const qg = qcvm->globals;
	qc::MG_KillTarget (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG_MonsterKillDeferred ()
{
	float *const qg = qcvm->globals;
	qc::MG_MonsterKillDeferred (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG_CoopActivate ()
{
	float *const qg = qcvm->globals;
	qc::MG_CoopActivate ();
	QCPP_DONEG();
}
void trigger_activate_coop_spawns ()
{
	float *const qg = qcvm->globals;
	qc::trigger_activate_coop_spawns ();
	QCPP_DONEG();
}
} // namespace qct
