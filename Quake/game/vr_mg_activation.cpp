// vr_mg_activation.cpp -- the game code of QuakeC's vr_mg_activation.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_mg3.h"
#include "gview/vr_mg_activation.h"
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
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_MonsterBeginWalking = 1706;
constexpr int MG_MonsterStartPaused = 1707;
constexpr int MG_MonsterRunStart = 1708;
constexpr int MG_MonsterActivate = 1709;
constexpr int MG_MonsterPrepare = 1710;
constexpr int MG_KillTarget = 1711;
constexpr int MG_MonsterKillDeferred = 1712;
constexpr int MG_CoopActivate = 1713;
constexpr int trigger_activate_coop_spawns = 1714;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_player_coop {55342}; // "info_player_coop"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_activation.qc:29
void MG_MonsterBeginWalking ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterBeginWalking);
	// if(self.health <= 0 || self.deadflag) return; // QVR: killed while it stood paused: its trigger never raises the body
	if ((E (G->self)->health <= 0.0f) || E (G->self)->deadflag)
	{
		return;
	}
	// self.use = monster_use;
	game::self ().set (&qfields::use, G->monster_use);
	// self.pausetime = 0;
	game::self ().set (&qfields::pausetime, 0.0f);
	// self.th_walk();
	QCALLD (E (G->self)->th_walk);
	// };
}

// vr_mg_activation.qc:37
float MG_MonsterStartPaused ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterStartPaused);
	float t0, t1;
	// if(!(MG_WorldCampaign() && (self.spawnflags & 4096))) return FALSE;
	t0 = qc::MG_WorldCampaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)4096.0f);
	}
	if (!(t0 && t1))
	{
		return 0.0f;
	}
	// self.pausetime = 99999999;
	game::self ().set (&qfields::pausetime, 100000000.0f);
	// self.th_stand();
	QCALLD (E (G->self)->th_stand);
	// self.use = MG_MonsterBeginWalking;
	game::self ().set (&qfields::use, G->MG_MonsterBeginWalking);
	// return TRUE;
	return 1.0f;
}

// vr_mg_activation.qc:44
void MG_MonsterRunStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterRunStart);
	float t1;
	int oldact, t0;
	// entity oldact = activator;
	oldact = G->activator.ofs ();
	// activator = self.MG_monster_activator;
	G->activator = E (G->self)->MG_monster_activator;
	// self.MG_monster_start();
	QCALLD (E (G->self)->MG_monster_start);
	// if(MGH_Active()) MGH_MarkMonster();
	t0 = QI (qc::MGH_Active () != 0.0f);
	if (t0)
	{
		qc::MGH_MarkMonster (game::self ());
	}
	// if((self.spawnflags & 4) && (self.spawnflags & 8)) monster_use();
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)4.0f));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)8.0f);
	}
	if (QF (t0) && t1)
	{
		qc::monster_use (game::self ());
	}
	// activator = oldact;
	G->activator = Ent (oldact);
	// };
}

// vr_mg_activation.qc:52
void MG_MonsterActivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterActivate);
	// if(!self.MG_deferred) return;
	if (!QI (self->MG_deferred))
	{
		return;
	}
	// self.MG_deferred = FALSE;
	self.set (&qfields::MG_deferred, 0.0f);
	// self.solid = self.MG_monster_solid;
	self.set (&qfields::solid, self->MG_monster_solid);
	// self.movetype = self.MG_monster_move;
	self.set (&qfields::movetype, self->MG_monster_move);
	// setmodel(self, self.MG_monster_model);
	bi::setmodel (self, self->MG_monster_model);
	// setsize(self, self.MG_monster_mins, self.MG_monster_maxs);
	bi::setsize (self, self->MG_monster_mins, self->MG_monster_maxs);
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	// self.MG_monster_activator = activator;
	self.set (&qfields::MG_monster_activator, G->activator);
	// spawn_tdeath(self.origin, self);
	qc::spawn_tdeath (self->origin, self);
	// if(self.spawnflags & 16) spawn_tfog(self.origin);
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		qc::spawn_tfog (self->origin);
	}
	// self.think = MG_MonsterRunStart;
	self.set (&qfields::think, G->MG_MonsterRunStart);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg_activation.qc:67
float MG_MonsterPrepare (Ent self, game::Fn start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterPrepare);
	float t0;
	// if(MG3_RuneRemoved()) return TRUE; // Dawn of the Machine: not with this many runes (every monster's start)
	t0 = qc::MG3_RuneRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return 1.0f;
	}
	// if(!MG_WorldCampaign() || !(self.spawnflags & 4)) return FALSE;
	if (!qc::MG_WorldCampaign () || !(float)((int)self->spawnflags & (int)4.0f))
	{
		return 0.0f;
	}
	// self.MG_monster_start = start;
	self.set (&qfields::MG_monster_start, start);
	// self.MG_monster_model = self.model;
	self.set (&qfields::MG_monster_model, self->model);
	// self.MG_monster_mins = self.mins;
	self.set (&qfields::MG_monster_mins, self->mins);
	// self.MG_monster_maxs = self.maxs;
	self.set (&qfields::MG_monster_maxs, self->maxs);
	// self.MG_monster_solid = self.solid;
	self.set (&qfields::MG_monster_solid, self->solid);
	// self.MG_monster_move = self.movetype;
	self.set (&qfields::MG_monster_move, self->movetype);
	// self.MG_deferred = TRUE;
	self.set (&qfields::MG_deferred, 1.0f);
	// self.use = MG_MonsterActivate;
	self.set (&qfields::use, G->MG_MonsterActivate);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.flags = self.flags - (self.flags & FL_MONSTER); // Official FL_FUTUREMONSTER collides with VR FL_SPECIFICDAMAGE; MG_deferred owns it.
	t0 = self->flags - (float)((int)self->flags & (int)qk::FL_MONSTER);
	self.set (&qfields::flags, t0);
	// setmodel(self, "");
	bi::setmodel (self, qstr::empty);
	// return TRUE;
	return 1.0f;
}

// vr_mg_activation.qc:89
void MG_KillTarget (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_KillTarget);
	float t0, t1;
	// if(t.MG_deferred) MG_MonsterKillDeferred(t, activator);
	if (E (t)->MG_deferred != 0.0f)
	{
		qc::MG_MonsterKillDeferred (t, G->activator);
		// };
		return;
	}
	// else if(t.flags & FL_MONSTER && t.health > 0) Killed(t, activator);
	t0 = (float)((int)E (t)->flags & (int)qk::FL_MONSTER);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (t)->health > 0.0f;
	}
	if (t0 && t1)
	{
		qc::Killed (t, G->activator);
		// };
		return;
	}
	// else remove(t);
	bi::remove (t);
	// };
}

// vr_mg_activation.qc:94
void MG_MonsterKillDeferred (Ent m, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterKillDeferred);
	// if(!m.MG_deferred) return;
	if (!QI (E (m)->MG_deferred))
	{
		return;
	}
	// m.MG_deferred = FALSE;
	m.set (&qfields::MG_deferred, 0.0f);
	// killed_monsters++;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);
	qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
	// remove(m);
	bi::remove (m);
	// };
}

// vr_mg_activation.qc:102
void MG_CoopActivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CoopActivate);
	float ternary;
	int s;
	// entity s = find(world, classname, "info_player_coop");
	s = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	// while(s) { s.state = s.targetname == self.target ? 73 : 0; s = find(s, classname, "info_player_coop"); }
	for (;;)
	{
		frame.loop ();
		if (!s)
			break;
		if (QCPP_SEQ (E (s)->targetname, self->target))
		{
			ternary = 73.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		Ent (s).set (&qfields::state, ternary);
		s = bi::find (Ent (s), fld::classname, qstr::info_player_coop).ofs ();
	}
	// };
}

/*QUAKED trigger_activate_coop_spawns (1 0 1) (-8 -8 -8) (8 8 8)
Activates the named cooperative checkpoint spawnpoints and disables the previous set.
*/
// vr_mg_activation.qc:109
void trigger_activate_coop_spawns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_activate_coop_spawns);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(!coop) { remove(self); return; }
	if (!QI (G->coop))
	{
		bi::remove (self);
		return;
	}
	// self.use = MG_CoopActivate;
	self.set (&qfields::use, G->MG_CoopActivate);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_MonsterBeginWalking ()
{
	float* const qg = qcvm->globals;
	qc::MG_MonsterBeginWalking ();
	QCPP_DONEG ();
}
void MG_MonsterStartPaused ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_MonsterStartPaused ();
}
void MG_MonsterRunStart ()
{
	float* const qg = qcvm->globals;
	qc::MG_MonsterRunStart ();
	QCPP_DONEG ();
}
void MG_MonsterActivate ()
{
	float* const qg = qcvm->globals;
	qc::MG_MonsterActivate (game::self ());
	QCPP_DONEG ();
}
void MG_MonsterPrepare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_MonsterPrepare (game::self (), game::Fn (I (OFS_PARM0)));
}
void MG_KillTarget ()
{
	float* const qg = qcvm->globals;
	qc::MG_KillTarget (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG_MonsterKillDeferred ()
{
	float* const qg = qcvm->globals;
	qc::MG_MonsterKillDeferred (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void MG_CoopActivate ()
{
	float* const qg = qcvm->globals;
	qc::MG_CoopActivate (game::self ());
	QCPP_DONEG ();
}
void trigger_activate_coop_spawns ()
{
	float* const qg = qcvm->globals;
	qc::trigger_activate_coop_spawns (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
