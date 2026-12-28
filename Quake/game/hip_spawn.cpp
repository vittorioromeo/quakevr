// hip_spawn.cpp -- the game code of QuakeC's hip_spawn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/hip_spawn.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int spawn_think = 7091;
constexpr int spawn_use = 7092;
constexpr int func_spawn = 7093;
constexpr int func_spawn_small = 7094;
constexpr int monster_demon1 = 5010;
constexpr int monster_dog = 5109;
constexpr int monster_ogre = 5753;
constexpr int monster_shambler = 5987;
constexpr int monster_zombie = 6484;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm no_spawnclassname_defined {62287}; // "No spawnclassname defined"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_spawn.qc:14
void spawn_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_think);
	self.set (&qfields::think, game::Fn (fnum::spawn_think));
	self.set (&qfields::nextthink, G->time + 1.0f);
}

// hip_spawn.qc:26
void spawn_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_use);
	int spawnentity;
	if ((self->spawnmulti == 1.0f) || G->horn_active)
	{
		spawnentity = bi::spawn ().ofs ();
		qc::SUB_CopyEntity (self->spawnmaster, Ent (spawnentity));
	}
	else
	{
		spawnentity = self->spawnmaster.ofs ();
	}
	Ent (spawnentity).set (&qfields::model, E (spawnentity)->spawnmodel);
	Ent (spawnentity).set (&qfields::solid, E (spawnentity)->spawnsolidtype);
	Ent (spawnentity).set (&qfields::think, E (spawnentity)->spawnthink);
	bi::setmodel (Ent (spawnentity), E (spawnentity)->model);
	bi::setorigin (Ent (spawnentity), E (spawnentity)->origin);
	Ent (spawnentity).set (&qfields::mins, E (spawnentity)->spawnmins);
	Ent (spawnentity).set (&qfields::maxs, E (spawnentity)->spawnmaxs);
	bi::setsize (Ent (spawnentity), E (spawnentity)->mins, E (spawnentity)->maxs);
	if (self->spawnsilent == 0.0f)
	{
		qc::spawn_tfog (E (spawnentity)->origin);
	}
	if (G->horn_active != 0.0f)
	{
		Ent (spawnentity).set (&qfields::charmer, G->horn_charmer);
		Ent (spawnentity).set (&qfields::charmed, 1.0f);
	}
	if ((float)((int)E (spawnentity)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if ((self->spawnmulti != 0.0f) && (G->horn_active == 0.0f))
		{
			G->total_monsters = G->total_monsters + 1.0f;
			qc::WriteByte (to::everyoneLossy (), qk::SVC_UPDATESTAT);
			qc::WriteByte (to::everyoneLossy (), qk::STAT_TOTALMONSTERS);
			qc::WriteLong (to::everyoneLossy (), G->total_monsters);
		}
		if (G->horn_active != 0.0f)
		{
			Ent (spawnentity).set (&qfields::effects, (float)((int)E (spawnentity)->effects | (int)qk::EF_DIMLIGHT));
		}
	}
	if ((self->spawnmulti == 0.0f) && (G->horn_active == 0.0f))
	{
		bi::remove (self);
	}
}

/*QUAKED func_spawn (0 .5 .8) (-32 -32 -24) (32 32 64) big/ambush megahealth
This will spawn a thing upon being used. The thing that
is spawned depends upon the value of "spawnfunction".
"spawnclassname" should contain the same value as "spawnfunction".
If "spawnfunction" is unspecified a random monster is chosen.
The angles, target and all flags are passed on
Think of it like setting up a normal entity.
"spawnsilent" set this to 1 if you want a silent spawn.
"spawnmulti" set this to 1 if you want this spawn to be reoccuring.
*/
// hip_spawn.qc:116
void func_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_spawn);
	float t2;
	int monster;
	int t0 = G->self.ofs ();
	float t1 = G->deathmatch;
	G->deathmatch = 0.0f;
	if (!E (G->self)->spawnfunction)
	{
		float spawnchance = qbi::random ();
		monster = t0;
		t2 = G->total_monsters;
		G->self = Ent (bi::spawn ().ofs ());
		qc::SUB_CopyEntity (Ent (t0), G->self);
		game::self ().set (&qfields::spawnfunction, game::Fn (fnum::monster_dog));
		game::self ().set (&qfields::spawnclassname, qstr::monster_dog);
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		QCALLD (E (G->self)->spawnfunction);
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		bi::setmodel (G->self, qstr::empty);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		game::self ().set (&qfields::think, game::Fn (fnum::spawn_think));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		if ((spawnchance < 0.5f) && (monster == t0))
		{
			monster = G->self.ofs ();
		}
		G->self = Ent (bi::spawn ().ofs ());
		qc::SUB_CopyEntity (Ent (t0), G->self);
		game::self ().set (&qfields::spawnfunction, game::Fn (fnum::monster_ogre));
		game::self ().set (&qfields::spawnclassname, qstr::monster_ogre);
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		QCALLD (E (G->self)->spawnfunction);
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		bi::setmodel (G->self, qstr::empty);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		game::self ().set (&qfields::think, game::Fn (fnum::spawn_think));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		if ((spawnchance < 0.800000012f) && (monster == t0))
		{
			monster = G->self.ofs ();
		}
		G->self = Ent (bi::spawn ().ofs ());
		qc::SUB_CopyEntity (Ent (t0), G->self);
		game::self ().set (&qfields::spawnfunction, game::Fn (fnum::monster_demon1));
		game::self ().set (&qfields::spawnclassname, qstr::monster_demon1);
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		QCALLD (E (G->self)->spawnfunction);
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		bi::setmodel (G->self, qstr::empty);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		game::self ().set (&qfields::think, game::Fn (fnum::spawn_think));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		if ((spawnchance < 0.920000017f) && (monster == t0))
		{
			monster = G->self.ofs ();
		}
		G->self = Ent (bi::spawn ().ofs ());
		qc::SUB_CopyEntity (Ent (t0), G->self);
		game::self ().set (&qfields::spawnfunction, game::Fn (fnum::monster_zombie));
		game::self ().set (&qfields::spawnclassname, qstr::monster_zombie);
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		QCALLD (E (G->self)->spawnfunction);
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		bi::setmodel (G->self, qstr::empty);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		game::self ().set (&qfields::think, game::Fn (fnum::spawn_think));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		if ((spawnchance < 0.970000029f) && (monster == t0))
		{
			monster = G->self.ofs ();
		}
		G->self = Ent (bi::spawn ().ofs ());
		qc::SUB_CopyEntity (Ent (t0), G->self);
		game::self ().set (&qfields::spawnfunction, game::Fn (fnum::monster_shambler));
		game::self ().set (&qfields::spawnclassname, qstr::monster_shambler);
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		QCALLD (E (G->self)->spawnfunction);
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		bi::setmodel (G->self, qstr::empty);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		game::self ().set (&qfields::think, game::Fn (fnum::spawn_think));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		if (monster == t0)
		{
			monster = G->self.ofs ();
		}
		G->total_monsters = t2 + 1.0f;
	}
	else
	{
		G->self = Ent (bi::spawn ().ofs ());
		qc::SUB_CopyEntity (Ent (t0), G->self);
		t2 = G->total_monsters;
		if (QCPP_SEQ (E (G->self)->spawnclassname, G->string_null))
		{
			bi::objerror (qstr::no_spawnclassname_defined);
		}
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		QCALLD (E (G->self)->spawnfunction);
		if (E (G->self)->spawnmulti != 0.0f)
		{
			G->total_monsters = t2;
		}
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		bi::setmodel (G->self, qstr::empty);
		game::self ().set (&qfields::model, qstr::empty);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		game::self ().set (&qfields::think, game::Fn (fnum::spawn_think));
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		monster = G->self.ofs ();
	}
	G->self = Ent (t0);
	G->deathmatch = t1;
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::modelindex, 0.0f);
	game::self ().set (&qfields::model, qstr::empty);
	// set size and link into world
	bi::setmodel (G->self, E (G->self)->model);
	game::self ().set (&qfields::use, game::Fn (fnum::spawn_use));
	game::self ().set (&qfields::spawnmaster, Ent (monster));
}

/*QUAKED func_spawn_small (0 .5 .8) (-16 -16 -24) (16 16 40) big/ambush megahealth
This will spawn a thing upon being used. The thing that
is spawned depends upon the value of "spawnfunction".
"spawnclassname" should contain the same value as "spawnfunction".
If "spawnfunction" is unspecified a random monster is chosen.
The angles, target and all flags are passed on
Think of it like setting up a normal entity.
"spawnsilent" set this to 1 if you want a silent spawn.
"spawnmulti" set this to 1 if you want this spawn to be reoccuring.
*/
// hip_spawn.qc:354
void func_spawn_small ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_spawn_small);
	qc::func_spawn ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
