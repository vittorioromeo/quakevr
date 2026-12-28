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
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int spawn_think = 7091;
constexpr int spawn_use = 7092;
constexpr int func_spawn = 7093;
constexpr int func_spawn_small = 7094;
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
	// self.think = spawn_think;
	self.set (&qfields::think, G->spawn_think);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// hip_spawn.qc:26
void spawn_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_use);
	int spawnentity;
	// if((self.spawnmulti == 1) || (horn_active))
	if ((self->spawnmulti == 1.0f) || G->horn_active)
	{
		// spawnentity = spawn();
		spawnentity = bi::spawn ().ofs ();
		// SUB_CopyEntity(self.spawnmaster,spawnentity);
		qc::SUB_CopyEntity (self->spawnmaster, Ent (spawnentity));
		// else
		// spawnentity = self.spawnmaster;
	}
	else
	{
		spawnentity = self->spawnmaster.ofs ();
		// spawnentity.model = spawnentity.spawnmodel;
	}
	Ent (spawnentity).set (&qfields::model, E (spawnentity)->spawnmodel);
	// spawnentity.solid = spawnentity.spawnsolidtype;
	Ent (spawnentity).set (&qfields::solid, E (spawnentity)->spawnsolidtype);
	// spawnentity.think = spawnentity.spawnthink;
	Ent (spawnentity).set (&qfields::think, E (spawnentity)->spawnthink);
	// setmodel(spawnentity, spawnentity.model);
	bi::setmodel (Ent (spawnentity), E (spawnentity)->model);
	// setorigin(spawnentity, spawnentity.origin);
	bi::setorigin (Ent (spawnentity), E (spawnentity)->origin);
	// spawnentity.mins = spawnentity.spawnmins;
	Ent (spawnentity).set (&qfields::mins, E (spawnentity)->spawnmins);
	// spawnentity.maxs = spawnentity.spawnmaxs;
	Ent (spawnentity).set (&qfields::maxs, E (spawnentity)->spawnmaxs);
	// setsize(spawnentity, spawnentity.mins, spawnentity.maxs);
	bi::setsize (Ent (spawnentity), E (spawnentity)->mins, E (spawnentity)->maxs);
	// if(self.spawnsilent == 0)
	if (self->spawnsilent == 0.0f)
	{
		// spawn_tfog (spawnentity.origin);
		qc::spawn_tfog (E (spawnentity)->origin);
	}
	// if(horn_active)
	if (G->horn_active != 0.0f)
	{
		// spawnentity.charmer = horn_charmer;
		Ent (spawnentity).set (&qfields::charmer, G->horn_charmer);
		// spawnentity.charmed = 1;
		Ent (spawnentity).set (&qfields::charmed, 1.0f);
	}
	// if(spawnentity.flags & FL_MONSTER)
	if ((float)((int)E (spawnentity)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// if((self.spawnmulti != 0) && (horn_active == 0))
		if ((self->spawnmulti != 0.0f) && (G->horn_active == 0.0f))
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
			qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
			qc::WriteByte (to::everyoneLossy (), qk::STAT_TOTALMONSTERS);
			// WriteLong (MSG_BROADCAST, total_monsters);
			qc::WriteLong (to::everyoneLossy (), G->total_monsters);
		}
		// if(horn_active)
		if (G->horn_active != 0.0f)
		{
			// spawnentity.effects = spawnentity.effects | EF_DIMLIGHT;
			Ent (spawnentity).set (&qfields::effects, (float)((int)E (spawnentity)->effects | (int)qk::EF_DIMLIGHT));
		}
		// if((self.spawnmulti == 0) && (horn_active == 0))
	}
	if ((self->spawnmulti == 0.0f) && (G->horn_active == 0.0f))
	{
		// remove(self);
		bi::remove (self);
	}
	// };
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
	float t1, t2, spawnchance;
	int t0, monster;
	// tempself = self;
	t0 = G->self.ofs ();
	// tempdeathmatch = deathmatch;
	t1 = G->deathmatch;
	// deathmatch = 0;
	G->deathmatch = 0.0f;
	// if(!self.spawnfunction)
	if (!E (G->self)->spawnfunction)
	{
		// spawnchance = random();
		spawnchance = qbi::random ();
		// monster = tempself;
		monster = t0;
		// temptotal_monsters = total_monsters;
		t2 = G->total_monsters;
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity (Ent (t0), G->self);
		// self.spawnfunction = monster_dog;
		game::self ().set (&qfields::spawnfunction, G->monster_dog);
		// self.spawnclassname = "monster_dog";
		game::self ().set (&qfields::spawnclassname, qstr::monster_dog);
		// self.classname = self.spawnclassname;
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD (E (G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		// self.spawnmins = self.mins;
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		// self.spawnmaxs = self.maxs;
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		// setmodel(self, "");
		bi::setmodel (G->self, qstr::empty);
		// setsize(self, self.spawnmins, self.spawnmaxs);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.spawnthink = self.think;
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		// self.think = spawn_think;
		game::self ().set (&qfields::think, G->spawn_think);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// if(spawnchance<0.5 && monster==tempself)
		if ((spawnchance < 0.5f) && (monster == t0))
		{
			// monster = self;
			monster = G->self.ofs ();
		}
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity (Ent (t0), G->self);
		// self.spawnfunction = monster_ogre;
		game::self ().set (&qfields::spawnfunction, G->monster_ogre);
		// self.spawnclassname = "monster_ogre";
		game::self ().set (&qfields::spawnclassname, qstr::monster_ogre);
		// self.classname = self.spawnclassname;
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD (E (G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		// self.spawnmins = self.mins;
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		// self.spawnmaxs = self.maxs;
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		// setmodel(self, "");
		bi::setmodel (G->self, qstr::empty);
		// setsize(self, self.spawnmins, self.spawnmaxs);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.spawnthink = self.think;
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		// self.think = spawn_think;
		game::self ().set (&qfields::think, G->spawn_think);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// if(spawnchance<0.8 && monster==tempself)
		if ((spawnchance < 0.800000012f) && (monster == t0))
		{
			// monster = self;
			monster = G->self.ofs ();
		}
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity (Ent (t0), G->self);
		// self.spawnfunction = monster_demon1;
		game::self ().set (&qfields::spawnfunction, G->monster_demon1);
		// self.spawnclassname = "monster_demon1";
		game::self ().set (&qfields::spawnclassname, qstr::monster_demon1);
		// self.classname = self.spawnclassname;
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD (E (G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		// self.spawnmins = self.mins;
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		// self.spawnmaxs = self.maxs;
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		// setmodel(self, "");
		bi::setmodel (G->self, qstr::empty);
		// setsize(self, self.spawnmins, self.spawnmaxs);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.spawnthink = self.think;
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		// self.think = spawn_think;
		game::self ().set (&qfields::think, G->spawn_think);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// if(spawnchance<0.92 && monster==tempself)
		if ((spawnchance < 0.920000017f) && (monster == t0))
		{
			// monster = self;
			monster = G->self.ofs ();
		}
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity (Ent (t0), G->self);
		// self.spawnfunction = monster_zombie;
		game::self ().set (&qfields::spawnfunction, G->monster_zombie);
		// self.spawnclassname = "monster_zombie";
		game::self ().set (&qfields::spawnclassname, qstr::monster_zombie);
		// self.classname = self.spawnclassname;
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD (E (G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		// self.spawnmins = self.mins;
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		// self.spawnmaxs = self.maxs;
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		// setmodel(self, "");
		bi::setmodel (G->self, qstr::empty);
		// setsize(self, self.spawnmins, self.spawnmaxs);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.spawnthink = self.think;
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		// self.think = spawn_think;
		game::self ().set (&qfields::think, G->spawn_think);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// if(spawnchance<0.97 && monster==tempself)
		if ((spawnchance < 0.970000029f) && (monster == t0))
		{
			// monster = self;
			monster = G->self.ofs ();
		}
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity (Ent (t0), G->self);
		// self.spawnfunction = monster_shambler;
		game::self ().set (&qfields::spawnfunction, G->monster_shambler);
		// self.spawnclassname = "monster_shambler";
		game::self ().set (&qfields::spawnclassname, qstr::monster_shambler);
		// self.classname = self.spawnclassname;
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD (E (G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		// self.spawnmins = self.mins;
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		// self.spawnmaxs = self.maxs;
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		// setmodel(self, "");
		bi::setmodel (G->self, qstr::empty);
		// setsize(self, self.spawnmins, self.spawnmaxs);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.spawnthink = self.think;
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		// self.think = spawn_think;
		game::self ().set (&qfields::think, G->spawn_think);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// if(monster==tempself)
		if (monster == t0)
		{
			// monster = self;
			monster = G->self.ofs ();
		}
		// total_monsters = temptotal_monsters + 1;
		G->total_monsters = t2 + 1.0f;
		// else
		// self = spawn();
	}
	else
	{
		G->self = Ent (bi::spawn ().ofs ());
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity (Ent (t0), G->self);
		// temptotal_monsters = total_monsters;
		t2 = G->total_monsters;
		// if(self.spawnclassname == string_null)
		if (QCPP_SEQ (E (G->self)->spawnclassname, G->string_null))
		{
			// objerror("No spawnclassname defined");
			bi::objerror (qstr::no_spawnclassname_defined);
		}
		// self.classname = self.spawnclassname;
		game::self ().set (&qfields::classname, E (G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD (E (G->self)->spawnfunction);
		// if(self.spawnmulti != 0)
		if (E (G->self)->spawnmulti != 0.0f)
		{
			// total_monsters = temptotal_monsters;
			G->total_monsters = t2;
		}
		// self.spawnmodel = self.model;
		game::self ().set (&qfields::spawnmodel, E (G->self)->model);
		// self.spawnmins = self.mins;
		game::self ().set (&qfields::spawnmins, E (G->self)->mins);
		// self.spawnmaxs = self.maxs;
		game::self ().set (&qfields::spawnmaxs, E (G->self)->maxs);
		// setmodel(self, "");
		bi::setmodel (G->self, qstr::empty);
		// self.model = "";
		game::self ().set (&qfields::model, qstr::empty);
		// setsize(self, self.spawnmins, self.spawnmaxs);
		bi::setsize (G->self, E (G->self)->spawnmins, E (G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		game::self ().set (&qfields::spawnsolidtype, E (G->self)->solid);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.spawnthink = self.think;
		game::self ().set (&qfields::spawnthink, E (G->self)->think);
		// self.think = spawn_think;
		game::self ().set (&qfields::think, G->spawn_think);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// monster = self;
		monster = G->self.ofs ();
		// self = tempself;
	}
	G->self = Ent (t0);
	// deathmatch = tempdeathmatch;
	G->deathmatch = t1;
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	game::self ().set (&qfields::modelindex, 0.0f);
	// self.model = "";
	game::self ().set (&qfields::model, qstr::empty);
	// setmodel(self, self.model);  // set size and link into world
	bi::setmodel (G->self, E (G->self)->model);
	// self.use = spawn_use;
	game::self ().set (&qfields::use, G->spawn_use);
	// self.spawnmaster = monster;
	game::self ().set (&qfields::spawnmaster, Ent (monster));
	// };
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
	// func_spawn();
	qc::func_spawn ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void spawn_think ()
{
	float* const qg = qcvm->globals;
	qc::spawn_think (game::self ());
	QCPP_DONEG ();
}
void spawn_use ()
{
	float* const qg = qcvm->globals;
	qc::spawn_use (game::self ());
	QCPP_DONEG ();
}
void func_spawn ()
{
	float* const qg = qcvm->globals;
	qc::func_spawn ();
	QCPP_DONEG ();
}
void func_spawn_small ()
{
	float* const qg = qcvm->globals;
	qc::func_spawn_small ();
	QCPP_DONEG ();
}
} // namespace qct
