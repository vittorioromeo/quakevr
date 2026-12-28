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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
constexpr int SUB_Null = 879;
constexpr int monster_use = 2451;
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
	// QVR: killed while it stood paused: its trigger never raises the body
	if ((E (G->self)->health <= 0.0f) || E (G->self)->deadflag)
	{
		return;
	}
	game::self ().set (&qfields::use, game::Fn (fnum::monster_use));
	game::self ().set (&qfields::pausetime, 0.0f);
	QCALLD (E (G->self)->th_walk);
}

// vr_mg_activation.qc:37
float MG_MonsterStartPaused ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterStartPaused);
	float t0 = qc::MG_WorldCampaign ();
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)4096.0f);
	}
	if (!(t0 && t1))
	{
		return 0.0f;
	}
	game::self ().set (&qfields::pausetime, 100000000.0f);
	QCALLD (E (G->self)->th_stand);
	game::self ().set (&qfields::use, game::Fn (fnum::MG_MonsterBeginWalking));
	return 1.0f;
}

// vr_mg_activation.qc:44
void MG_MonsterRunStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterRunStart);
	int oldact = G->activator.ofs ();
	G->activator = E (G->self)->MG_monster_activator;
	QCALLD (E (G->self)->MG_monster_start);
	if (qc::MGH_Active () != 0.0f)
	{
		qc::MGH_MarkMonster (game::self ());
	}
	int t0 = QI ((float)((int)E (G->self)->spawnflags & (int)4.0f));
	float t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)8.0f);
	}
	if (QF (t0) && t1)
	{
		qc::monster_use (game::self ());
	}
	G->activator = Ent (oldact);
}

// vr_mg_activation.qc:52
void MG_MonsterActivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterActivate);
	if (!QI (self->MG_deferred))
	{
		return;
	}
	self.set (&qfields::MG_deferred, 0.0f);
	self.set (&qfields::solid, self->MG_monster_solid);
	self.set (&qfields::movetype, self->MG_monster_move);
	bi::setmodel (self, self->MG_monster_model);
	bi::setsize (self, self->MG_monster_mins, self->MG_monster_maxs);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::MG_monster_activator, G->activator);
	qc::spawn_tdeath (self->origin, self);
	if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		qc::spawn_tfog (self->origin);
	}
	self.set (&qfields::think, game::Fn (fnum::MG_MonsterRunStart));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg_activation.qc:67
float MG_MonsterPrepare (Ent self, game::Fn start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterPrepare);
	// Dawn of the Machine: not with this many runes (every monster's start)
	if (qc::MG3_RuneRemoved (self) != 0.0f)
	{
		return 1.0f;
	}
	if (!qc::MG_WorldCampaign () || !(float)((int)self->spawnflags & (int)4.0f))
	{
		return 0.0f;
	}
	self.set (&qfields::MG_monster_start, start);
	self.set (&qfields::MG_monster_model, self->model);
	self.set (&qfields::MG_monster_mins, self->mins);
	self.set (&qfields::MG_monster_maxs, self->maxs);
	self.set (&qfields::MG_monster_solid, self->solid);
	self.set (&qfields::MG_monster_move, self->movetype);
	self.set (&qfields::MG_deferred, 1.0f);
	self.set (&qfields::use, game::Fn (fnum::MG_MonsterActivate));
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Official FL_FUTUREMONSTER collides with VR FL_SPECIFICDAMAGE; MG_deferred owns it.
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_MONSTER));
	bi::setmodel (self, qstr::empty);
	return 1.0f;
}

// vr_mg_activation.qc:89
void MG_KillTarget (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_KillTarget);
	if (E (t)->MG_deferred != 0.0f)
	{
		qc::MG_MonsterKillDeferred (t, G->activator);
		return;
	}
	if ((float)((int)E (t)->flags & (int)qk::FL_MONSTER) && (E (t)->health > 0.0f))
	{
		qc::Killed (t, G->activator);
		return;
	}
	bi::remove (t);
}

// vr_mg_activation.qc:94
void MG_MonsterKillDeferred (Ent m, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_MonsterKillDeferred);
	if (!QI (E (m)->MG_deferred))
	{
		return;
	}
	m.set (&qfields::MG_deferred, 0.0f);
	G->killed_monsters = G->killed_monsters + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
	bi::remove (m);
}

// vr_mg_activation.qc:102
void MG_CoopActivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_CoopActivate);
	float ternary;
	int s = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	while (frame.turn () && s)
	{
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
}

/*QUAKED trigger_activate_coop_spawns (1 0 1) (-8 -8 -8) (8 8 8)
Activates the named cooperative checkpoint spawnpoints and disables the previous set.
*/
// vr_mg_activation.qc:109
void trigger_activate_coop_spawns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_activate_coop_spawns);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	if (!QI (G->coop))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::MG_CoopActivate));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
