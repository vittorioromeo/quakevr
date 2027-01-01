// vr_rules_monsters.cpp -- the game code of QuakeC's vr_rules_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/copper_cu.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "gview/vr_rules_monsters.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "common.h" // (Q_memcpy)

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// A Copper map can throw a monster out as it comes: `movedir`, or `rmovedir` by its angles, is its velocity, from where the
// map has it and not from the floor below.
static void copperPush (Ent monster, const glm::vec3& place)
{
	QCPP_VM ();
	if (!qc::CU_Rules ())
	{
		return;
	}
	glm::vec3 push = monster->movedir;
	if (qvne (monster->cu_finaldest, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (monster->angles);
		push = G->v_forward * monster->cu_finaldest.x + G->v_right * monster->cu_finaldest.y +
		       G->v_up * monster->cu_finaldest.z;
	}
	if (qveq (push, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	monster.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	monster.set (&qfields::cu_finaldest, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (monster, place);
	monster.set (&qfields::flags, (float)((int)monster->flags & ~(int)qk::FL_ONGROUND));
	monster.set (&qfields::velocity, push);
}

// vr_rules_monsters.qc:8
void VR_SF_MonsterRunStart ()
{
	QCPP_FN (VR_SF_MonsterRunStart);
	int oldact = G->activator.ofs ();
	G->activator = E (G->self)->MG_monster_activator;
	qc::AD_ShareActivator (); // (one of AD's kinds comes awake at him)
	const glm::vec3 place = E (G->self)->origin;
	bool playersOnly = qc::CU_Rules () && qc::VR_SF_Has (G->self, qk::VR_SF_MON_NOTELEFRAG);
	if (playersOnly)
	{
		// (another monster has stepped beside it since it came: spared, as one there before)
		const Ent self = game::self ();
		const float solid = self->solid;
		self.set (&qfields::solid, qk::SOLID_NOT);
		playersOnly = !qc::cu_find_touching (self, 1.0f);
		self.set (&qfields::solid, solid);
	}
	QCALLD (E (G->self)->MG_monster_start);
	if (playersOnly && E (G->self)->maxs.z >= 0.0f)
	{
		// (it kills this one, which can be hurt from now on, where a player stands, and is gone before a monster walks
		// into it)
		qc::spawn_tdeath (place, game::self ()).set (&qfields::nextthink, G->time + 0.0500000007f);
	}
	copperPush (game::self (), place);
	if (qc::VR_SF_Has (G->self, qk::VR_SF_MON_ANGRY) != 0.0f && !qc::AD_Run (game::self ()))
	{
		qc::monster_use (game::self ());
	}
	G->activator = Ent (oldact);
}

// A waiting monster is there: its body, its flash, the death of what stands in its place.
void VR_SF_MonsterAppear (Ent self)
{
	QCPP_FN (VR_SF_MonsterAppear);
	const bool copper = qc::CU_Rules () != 0.0f;
	const bool noTelefrag = qc::VR_SF_Has (self, qk::VR_SF_MON_NOTELEFRAG) != 0.0f;
	if (copper && noTelefrag)
	{
		bi::setsize (self, self->MG_monster_mins, self->MG_monster_maxs);
		if (qc::cu_find_touching (self, 1.0f))
		{
			// (another monster in its place: once that has left, cu_mon_spawner_tryspawn)
			self.set (&qfields::think, game::Fn (fnum::VR_SF_MonsterAppear));
			self.set (&qfields::nextthink, G->time + 0.25f);
			return;
		}
	}
	if (copper)
	{
		self.set (&qfields::count, 0.0f); // (VR_SF_MonsterPrepare's)
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags & ~(int)qk::cu_CFL_SPAWNER));
	}
	self.set (&qfields::MG_deferred, 0.0f);
	self.set (&qfields::solid, self->MG_monster_solid);
	self.set (&qfields::movetype, self->MG_monster_move);
	bi::setmodel (self, self->MG_monster_model);
	bi::setsize (self, self->MG_monster_mins, self->MG_monster_maxs);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	if (copper && self->maxs.z < 0.0f)
	{
		// (a zombie lying down: it is in nobody's way until it gets up)
	}
	else if (!noTelefrag)
	{
		qc::spawn_tdeath (self->origin, self);
	}
	if (!QI (qc::VR_SF_Has (self, qk::VR_SF_MON_NOSPAWNFX)))
	{
		qc::spawn_tfog (self->origin);
	}
	self.set (&qfields::think, game::Fn (fnum::VR_SF_MonsterRunStart));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_rules_monsters.qc:19
void VR_SF_MonsterActivate (Ent self)
{
	QCPP_FN (VR_SF_MonsterActivate);
	qc::AD_SyncActivator ();
	if (!QI (self->MG_deferred))
	{
		return;
	}
	self.set (&qfields::MG_monster_activator, G->activator);
	if (qc::CU_Rules () != 0.0f)
	{
		// Copper's spawner: its monster comes after `wait` and up to `rand` more, once, and goes by the spawner's netname
		self.set (&qfields::use, game::Fn (fnum::SUB_Null));
		self.set (&qfields::targetname, self->netname);
		const float pause = self->wait + qbi::random () * self->healamount;
		if (pause > 0.0f)
		{
			self.set (&qfields::think, game::Fn (fnum::VR_SF_MonsterAppear));
			self.set (&qfields::nextthink, G->time + pause);
			return;
		}
	}
	qc::VR_SF_MonsterAppear (self);
}

// ---- Copper's spawner of several monsters: `count` of them, one each time it is triggered; -1: without end; -4: one a
// player. An entity of its own (vr_spawner), with the map entity's keys as the map gave them and its targetname. The next
// monster waits, made (vr_spawner_next), so that the first is there for the map's precaches and none costs its spawn
// function's time as it comes.

static void copyKeys (Ent from, Ent to)
{
	QCPP_VM ();
	edict_t* const target = PROG_TO_EDICT (to.ofs ());
	const edict_t* const source = PROG_TO_EDICT (from.ofs ());
	Q_memcpy (&target->v, &source->v, sizeof (qfields));
	target->alpha = source->alpha;
	VR_EdictIndex_Touch (target);
}

static void addToTotal (float more)
{
	QCPP_VM ();
	G->total_monsters = G->total_monsters + more;
	qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
	qc::WriteByte (to::everyone (), qk::STAT_TOTALMONSTERS);
	qc::WriteLong (to::everyone (), G->total_monsters);
}

// Before a map's monster runs its spawn function (the engine's ED_CallSpawn).
void VR_SF_SpawnerKeys (Ent self)
{
	QCPP_FN (VR_SF_SpawnerKeys);
	if (!qc::CU_Rules () || G->deathmatch || qc::VR_SF_NotInThisGame (self))
	{
		return;
	}
	if (self->count == -4.0f && !G->coop)
	{
		self.set (&qfields::count, 1.0f);
		return;
	}
	const Ent spawner = bi::spawn ();
	copyKeys (self, spawner);
	spawner.set (&qfields::classname, QS ("vr_spawner"));
	spawner.set (&qfields::vr_spawner_class, self->classname);
	spawner.set (&qfields::vr_spawner_next, self);
	spawner.set (&qfields::use, game::Fn (fnum::VR_SF_SpawnerUse));
	spawner.set (&qfields::cu_customflags, (float)((int)spawner->cu_customflags | (int)qk::cu_CFL_SPAWNER));
	// (the first counts itself; those of a spawner without a number are counted as they come)
	G->total_monsters = G->total_monsters + (self->count > 1.0f ? self->count - 1.0f : -1.0f);
	self.set (&qfields::targetname, game::Str {});
	self.set (&qfields::count, 0.0f);
}

// Its waiting monster didn't spawn (a kind of Randomized Enemies its map refuses: the map's own takes its place, with its
// keys again): the spawner goes.
void VR_SF_SpawnerGone (Ent monster)
{
	QCPP_VM ();
	for (Ent e = bi::find (G->world, fld::classname, QS ("vr_spawner")); e;
	     e = bi::find (e, fld::classname, QS ("vr_spawner")))
	{
		if (e->vr_spawner_next == monster)
		{
			bi::remove (e);
			return;
		}
	}
}

static Ent spawnerMakes (Ent spawner)
{
	QCPP_VM ();
	const Ent monster = bi::spawn ();
	copyKeys (spawner, monster);
	monster.set (&qfields::classname, spawner->vr_spawner_class);
	monster.set (&qfields::targetname, game::Str {});
	monster.set (&qfields::count, 0.0f);
	monster.set (&qfields::use, game::Fn {});
	monster.set (&qfields::cu_customflags, 0.0f);
	monster.set (&qfields::vr_spawner_next, G->world);
	const float total = G->total_monsters;
	const game::SelfScope scope (monster);
	VR_ED_SpawnKeys (PROG_TO_EDICT (monster.ofs ()));
	G->total_monsters = total; // (counted by the spawner)
	return monster;
}

void VR_SF_SpawnerUse (Ent self)
{
	QCPP_FN (VR_SF_SpawnerUse);
	if (self->count == -4.0f)
	{
		self.set (&qfields::count, qc::VR_CU_Players ());
		addToTotal (self->count);
	}
	Ent monster = self->vr_spawner_next;
	if (!monster || !monster->MG_deferred)
	{
		monster = spawnerMakes (self);
	}
	self.set (&qfields::vr_spawner_next, G->world);
	if (self->count > 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
	}
	else
	{
		addToTotal (1.0f);
	}
	qc::VR_SF_MonsterActivate (monster);
	if (self->count == 0.0f)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::vr_spawner_next, spawnerMakes (self));
}

// vr_rules_monsters.qc:39
float VR_Rules_MonsterThCheck (Ent e)
{
	QCPP_FN (VR_Rules_MonsterThCheck);
	int missing = QS ("").id ();
	if (!E (e)->th_stand)
	{
		missing = bi::strcat (Str (missing), QS (" th_stand")).id ();
	}
	if (!E (e)->th_walk)
	{
		missing = bi::strcat (Str (missing), QS (" th_walk")).id ();
	}
	if (!E (e)->th_run)
	{
		missing = bi::strcat (Str (missing), QS (" th_run")).id ();
	}
	if (!E (e)->th_die)
	{
		missing = bi::strcat (Str (missing), QS (" th_die")).id ();
	}
	if (QCPP_SEQ (missing, QS ("")))
	{
		return 1.0f;
	}
	bi::bprint (
	    bi::sprintf (QS ("VR_Rules: QC error: %s at %v has no%s (its spawn function or an adapter left it unset)\n"),
	                 E (e)->classname.bits (),
	                 E (e)->origin,
	                 missing));
	return 0.0f;
}

// vr_rules_monsters.qc:59
float VR_Rules_PathCornerTouch ()
{
	QCPP_FN (VR_Rules_PathCornerTouch);
	float t0 = !(float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::AD_Run (G->other);
	}
	if ((t0 || F (OFS_RETURN)) || qc::CU_Run (G->other))
	{
		return 0.0f;
	}
	qc::t_movetarget ();
	return 1.0f;
}

static void waitForTrigger (Ent self, game::Fn start);

// vr_rules_monsters.qc:71
float VR_SF_MonsterPrepare (Ent self, game::Fn start)
{
	QCPP_FN (VR_SF_MonsterPrepare);
	qc::VR_Rules_MonsterThCheck (self);
	// the ruleset's health for our vanilla monster (vr_rules_numbers.qc)
	qc::VR_RN_MonsterNumbers (self);
	F (OFS_PARM0) = qc::VR_Ruleset ();
	F (OFS_PARM1) = qk::VR_SF_MON_DELAYED;
	QCPP_CALL (619151, 2, game::entry<qc::VR_SF_Bit>);
	if (!QI (F (OFS_RETURN)))
	{
		// (Quake's and MG's rulesets: MG_MonsterPrepare's own)
		return 0.0f;
	}
	if (qc::AD_Rules () && self->ad_nomonstercount)
	{
		G->total_monsters = G->total_monsters - 1.0f;
	}
	if (!QI (qc::VR_SF_Has (self, qk::VR_SF_MON_DELAYED)))
	{
		return 0.0f;
	}
	waitForTrigger (self, start);
	return 1.0f;
}

static void waitForTrigger (Ent self, game::Fn start)
{
	QCPP_VM ();
	self.set (&qfields::MG_monster_start, start);
	self.set (&qfields::MG_monster_model, self->model);
	self.set (&qfields::MG_monster_mins, self->mins);
	self.set (&qfields::MG_monster_maxs, self->maxs);
	self.set (&qfields::MG_monster_solid, self->solid);
	self.set (&qfields::MG_monster_move, self->movetype);
	self.set (&qfields::MG_deferred, 1.0f);
	if (qc::CU_Rules () != 0.0f)
	{
		// (killtargeted before it came, it no longer counts: cu_RemoveTarget)
		self.set (&qfields::count, 1.0f);
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_SPAWNER));
	}
	self.set (&qfields::use, game::Fn (fnum::VR_SF_MonsterActivate));
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_MONSTER));
	bi::setmodel (self, QS (""));
}

// One of AD's monsters about to start in a map with another ruleset (ad_monster_start): its map's flags mean other things
// to AD's code, which gets its own. True: it waits for its trigger as the map's own one would have.
bool VR_SF_ADKindWaits (Ent self)
{
	QCPP_VM ();
	if (qc::AD_Rules () || self->vr_run_mapclass.empty ())
	{
		return false;
	}
	// (AD's kill what touches them as they start: here the next one in a row of the map's, which has it stand there; what is
	// in a waiting one's place dies as it appears)
	self.set (&qfields::ad_nospawndamage, 1.0f);
	if (!qc::VR_OtherFlags ())
	{
		return false;
	}
	const bool mg = qc::MG_WorldCampaign () != 0.0f;
	const int flags = qc::VR_SF_MapFlags (self);
	const bool waits = mg ? (flags & 4) != 0 : qc::VR_SF_Has (self, qk::VR_SF_MON_DELAYED) != 0.0f;
	const bool angry = waits && (mg ? (flags & 8) != 0 : qc::VR_SF_Has (self, qk::VR_SF_MON_ANGRY) != 0.0f);
	// (3: an ambush, a zombie's: VR_RunEnemyRandom_Swap's)
	self.set (&qfields::spawnflags, (float)((flags & 3) | (angry ? (int)qk::ad_MON_SPAWN_ANGRY : 0)));
	if (!waits)
	{
		return false;
	}
	bi::setmodel (self, self->mdl);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, self->ad_classmove == qk::ad_MON_MOVESTATIC ? qk::MOVETYPE_NONE : qk::MOVETYPE_STEP);
	if (mg)
	{
		qc::MG_MonsterWait (self, game::Fn (fnum::ad_monster_spawn));
	}
	else
	{
		waitForTrigger (self, game::Fn (fnum::ad_monster_spawn));
	}
	return true;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
