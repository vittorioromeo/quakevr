// hip_spawn.cpp -- the game code of QuakeC's hip_spawn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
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
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int model = 29;
constexpr int solid = 9;
constexpr int mins = 33;
constexpr int maxs = 36;
constexpr int charmer = 2764;
constexpr int charmed = 2763;
constexpr int effects = 32;
constexpr int spawnfunction = 2749;
constexpr int spawnclassname = 2750;
constexpr int classname = 28;
constexpr int spawnmodel = 2752;
constexpr int spawnmins = 2755;
constexpr int spawnmaxs = 2758;
constexpr int spawnsolidtype = 2751;
constexpr int spawnthink = 2753;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int use = 43;
constexpr int spawnmaster = 2754;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int objerror = 10;
} // namespace qb
} // namespace

namespace qc
{

// hip_spawn.qc:14
void spawn_think ()
{
	QCPP_ENTERF(7091, 6);
	// self.think = spawn_think;
	QSETI(G->self, fld::think, 376974, G->spawn_think);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 376977, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_spawn.qc:26
void spawn_use ()
{
	QCPP_ENTERF(7092, 4);
	int spawnentity;
	// if((self.spawnmulti == 1) || (horn_active))
	if ((E(G->self)->spawnmulti == 1.0f) || G->horn_active)
	{
		// spawnentity = spawn();
		spawnentity = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(self.spawnmaster,spawnentity);
		qc::SUB_CopyEntity(QI(QF(E(G->self)->spawnmaster)), spawnentity);
		// else
		// spawnentity = self.spawnmaster;
	}
	else
	{
		spawnentity = E(G->self)->spawnmaster;
		// spawnentity.model = spawnentity.spawnmodel;
	}
	QSETI(spawnentity, fld::model, 376992, E(spawnentity)->spawnmodel);
	// spawnentity.solid = spawnentity.spawnsolidtype;
	QSETF(spawnentity, fld::solid, 376995, E(spawnentity)->spawnsolidtype);
	// spawnentity.think = spawnentity.spawnthink;
	QSETI(spawnentity, fld::think, 376998, E(spawnentity)->spawnthink);
	// setmodel(spawnentity, spawnentity.model);
	QBUILTIN(qb::setmodel, spawnentity, QF(E(spawnentity)->model));
	// setorigin(spawnentity, spawnentity.origin);
	QBUILTIN(qb::setorigin, spawnentity, E(spawnentity)->origin);
	// spawnentity.mins = spawnentity.spawnmins;
	QSETV3(spawnentity, fld::mins, 377007, E(spawnentity)->spawnmins);
	// spawnentity.maxs = spawnentity.spawnmaxs;
	QSETV3(spawnentity, fld::maxs, 377010, E(spawnentity)->spawnmaxs);
	// setsize(spawnentity, spawnentity.mins, spawnentity.maxs);
	QBUILTIN(qb::setsize, spawnentity, E(spawnentity)->mins, E(spawnentity)->maxs);
	// if(self.spawnsilent == 0)
	if (E(G->self)->spawnsilent == 0.0f)
	{
		// spawn_tfog (spawnentity.origin);
		qc::spawn_tfog(E(spawnentity)->origin);
	}
	// if(horn_active)
	if (G->horn_active != 0.0f)
	{
		// spawnentity.charmer = horn_charmer;
		QSETI(spawnentity, fld::charmer, 377023, G->horn_charmer);
		// spawnentity.charmed = 1;
		QSETF(spawnentity, fld::charmed, 377025, 1.0f);
	}
	// if(spawnentity.flags & FL_MONSTER)
	if ((float)((int)E(spawnentity)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if((self.spawnmulti != 0) && (horn_active == 0))
		if ((E(G->self)->spawnmulti != 0.0f) && (G->horn_active == 0.0f))
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
			qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
			qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
			// WriteLong (MSG_BROADCAST, total_monsters);
			qc::WriteLong(G->cVR_OffHand, G->total_monsters);
		}
		// if(horn_active)
		if (G->horn_active != 0.0f)
		{
			// spawnentity.effects = spawnentity.effects | EF_DIMLIGHT;
			QSETF(spawnentity, fld::effects, 377050, (float)((int)E(spawnentity)->effects | (int)G->FL_CLIENT_));
		}
		// if((self.spawnmulti == 0) && (horn_active == 0))
	}
	if ((E(G->self)->spawnmulti == 0.0f) && (G->horn_active == 0.0f))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7093, 5);
	float t1, t2, spawnchance;
	int t0, monster;
	// tempself = self;
	t0 = G->self;
	// tempdeathmatch = deathmatch;
	t1 = G->deathmatch;
	// deathmatch = 0;
	G->deathmatch = 0.0f;
	// if(!self.spawnfunction)
	if (!E(G->self)->spawnfunction)
	{
		// spawnchance = random();
		spawnchance = qbi::random();
		// monster = tempself;
		monster = t0;
		// temptotal_monsters = total_monsters;
		t2 = G->total_monsters;
		// self = spawn();
		G->self = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity(t0, G->self);
		// self.spawnfunction = monster_dog;
		QSETI(G->self, fld::spawnfunction, 377074, G->monster_dog);
		// self.spawnclassname = "monster_dog";
		QSETI(G->self, fld::spawnclassname, 377076, QSTR(53519, "monster_dog"));
		// self.classname = self.spawnclassname;
		QSETI(G->self, fld::classname, 377079, E(G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD(E(G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		QSETI(G->self, fld::spawnmodel, 377084, E(G->self)->model);
		// self.spawnmins = self.mins;
		QSETV3(G->self, fld::spawnmins, 377087, E(G->self)->mins);
		// self.spawnmaxs = self.maxs;
		QSETV3(G->self, fld::spawnmaxs, 377090, E(G->self)->maxs);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setsize(self, self.spawnmins, self.spawnmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->spawnmins, E(G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		QSETF(G->self, fld::spawnsolidtype, 377100, E(G->self)->solid);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 377102, 0.0f);
		// self.spawnthink = self.think;
		QSETI(G->self, fld::spawnthink, 377105, E(G->self)->think);
		// self.think = spawn_think;
		QSETI(G->self, fld::think, 377107, G->spawn_think);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 377110, G->time + 1.0f);
		// if(spawnchance<0.5 && monster==tempself)
		if ((spawnchance < 0.5f) && (monster == t0))
		{
			// monster = self;
			monster = G->self;
		}
		// self = spawn();
		G->self = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity(t0, G->self);
		// self.spawnfunction = monster_ogre;
		QSETI(G->self, fld::spawnfunction, 377122, G->monster_ogre);
		// self.spawnclassname = "monster_ogre";
		QSETI(G->self, fld::spawnclassname, 377124, QSTR(53624, "monster_ogre"));
		// self.classname = self.spawnclassname;
		QSETI(G->self, fld::classname, 377127, E(G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD(E(G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		QSETI(G->self, fld::spawnmodel, 377132, E(G->self)->model);
		// self.spawnmins = self.mins;
		QSETV3(G->self, fld::spawnmins, 377135, E(G->self)->mins);
		// self.spawnmaxs = self.maxs;
		QSETV3(G->self, fld::spawnmaxs, 377138, E(G->self)->maxs);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setsize(self, self.spawnmins, self.spawnmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->spawnmins, E(G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		QSETF(G->self, fld::spawnsolidtype, 377148, E(G->self)->solid);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 377150, 0.0f);
		// self.spawnthink = self.think;
		QSETI(G->self, fld::spawnthink, 377153, E(G->self)->think);
		// self.think = spawn_think;
		QSETI(G->self, fld::think, 377155, G->spawn_think);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 377158, G->time + 1.0f);
		// if(spawnchance<0.8 && monster==tempself)
		if ((spawnchance < 0.800000012f) && (monster == t0))
		{
			// monster = self;
			monster = G->self;
		}
		// self = spawn();
		G->self = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity(t0, G->self);
		// self.spawnfunction = monster_demon1;
		QSETI(G->self, fld::spawnfunction, 377170, G->monster_demon1);
		// self.spawnclassname = "monster_demon1";
		QSETI(G->self, fld::spawnclassname, 377172, QSTR(53520, "monster_demon1"));
		// self.classname = self.spawnclassname;
		QSETI(G->self, fld::classname, 377175, E(G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD(E(G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		QSETI(G->self, fld::spawnmodel, 377180, E(G->self)->model);
		// self.spawnmins = self.mins;
		QSETV3(G->self, fld::spawnmins, 377183, E(G->self)->mins);
		// self.spawnmaxs = self.maxs;
		QSETV3(G->self, fld::spawnmaxs, 377186, E(G->self)->maxs);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setsize(self, self.spawnmins, self.spawnmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->spawnmins, E(G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		QSETF(G->self, fld::spawnsolidtype, 377196, E(G->self)->solid);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 377198, 0.0f);
		// self.spawnthink = self.think;
		QSETI(G->self, fld::spawnthink, 377201, E(G->self)->think);
		// self.think = spawn_think;
		QSETI(G->self, fld::think, 377203, G->spawn_think);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 377206, G->time + 1.0f);
		// if(spawnchance<0.92 && monster==tempself)
		if ((spawnchance < 0.920000017f) && (monster == t0))
		{
			// monster = self;
			monster = G->self;
		}
		// self = spawn();
		G->self = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity(t0, G->self);
		// self.spawnfunction = monster_zombie;
		QSETI(G->self, fld::spawnfunction, 377218, G->monster_zombie);
		// self.spawnclassname = "monster_zombie";
		QSETI(G->self, fld::spawnclassname, 377220, QSTR(53635, "monster_zombie"));
		// self.classname = self.spawnclassname;
		QSETI(G->self, fld::classname, 377223, E(G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD(E(G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		QSETI(G->self, fld::spawnmodel, 377228, E(G->self)->model);
		// self.spawnmins = self.mins;
		QSETV3(G->self, fld::spawnmins, 377231, E(G->self)->mins);
		// self.spawnmaxs = self.maxs;
		QSETV3(G->self, fld::spawnmaxs, 377234, E(G->self)->maxs);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setsize(self, self.spawnmins, self.spawnmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->spawnmins, E(G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		QSETF(G->self, fld::spawnsolidtype, 377244, E(G->self)->solid);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 377246, 0.0f);
		// self.spawnthink = self.think;
		QSETI(G->self, fld::spawnthink, 377249, E(G->self)->think);
		// self.think = spawn_think;
		QSETI(G->self, fld::think, 377251, G->spawn_think);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 377254, G->time + 1.0f);
		// if(spawnchance<0.97 && monster==tempself)
		if ((spawnchance < 0.970000029f) && (monster == t0))
		{
			// monster = self;
			monster = G->self;
		}
		// self = spawn();
		G->self = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity(t0, G->self);
		// self.spawnfunction = monster_shambler;
		QSETI(G->self, fld::spawnfunction, 377266, G->monster_shambler);
		// self.spawnclassname = "monster_shambler";
		QSETI(G->self, fld::spawnclassname, 377268, QSTR(53630, "monster_shambler"));
		// self.classname = self.spawnclassname;
		QSETI(G->self, fld::classname, 377271, E(G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD(E(G->self)->spawnfunction);
		// self.spawnmodel = self.model;
		QSETI(G->self, fld::spawnmodel, 377276, E(G->self)->model);
		// self.spawnmins = self.mins;
		QSETV3(G->self, fld::spawnmins, 377279, E(G->self)->mins);
		// self.spawnmaxs = self.maxs;
		QSETV3(G->self, fld::spawnmaxs, 377282, E(G->self)->maxs);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setsize(self, self.spawnmins, self.spawnmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->spawnmins, E(G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		QSETF(G->self, fld::spawnsolidtype, 377292, E(G->self)->solid);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 377294, 0.0f);
		// self.spawnthink = self.think;
		QSETI(G->self, fld::spawnthink, 377297, E(G->self)->think);
		// self.think = spawn_think;
		QSETI(G->self, fld::think, 377299, G->spawn_think);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 377302, G->time + 1.0f);
		// if(monster==tempself)
		if (monster == t0)
		{
			// monster = self;
			monster = G->self;
		}
		// total_monsters = temptotal_monsters + 1;
		G->total_monsters = t2 + 1.0f;
		// else
		// self = spawn();
	}
	else
	{
		G->self = QBUILTINI(qb::spawn);
		// SUB_CopyEntity(tempself,self);
		qc::SUB_CopyEntity(t0, G->self);
		// temptotal_monsters = total_monsters;
		t2 = G->total_monsters;
		// if(self.spawnclassname == string_null)
		if (QCPP_SEQ(E(G->self)->spawnclassname, G->string_null))
		{
			// objerror("No spawnclassname defined");
			QBUILTIN(qb::objerror, QSTR(62287, "No spawnclassname defined"));
		}
		// self.classname = self.spawnclassname;
		QSETI(G->self, fld::classname, 377321, E(G->self)->spawnclassname);
		// self.spawnfunction();
		QCALLD(E(G->self)->spawnfunction);
		// if(self.spawnmulti != 0)
		if (E(G->self)->spawnmulti != 0.0f)
		{
			// total_monsters = temptotal_monsters;
			G->total_monsters = t2;
		}
		// self.spawnmodel = self.model;
		QSETI(G->self, fld::spawnmodel, 377330, E(G->self)->model);
		// self.spawnmins = self.mins;
		QSETV3(G->self, fld::spawnmins, 377333, E(G->self)->mins);
		// self.spawnmaxs = self.maxs;
		QSETV3(G->self, fld::spawnmaxs, 377336, E(G->self)->maxs);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// self.model = "";
		QSETI(G->self, fld::model, 377341, QSTR(53425, ""));
		// setsize(self, self.spawnmins, self.spawnmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->spawnmins, E(G->self)->spawnmaxs);
		// self.spawnsolidtype = self.solid;
		QSETF(G->self, fld::spawnsolidtype, 377348, E(G->self)->solid);
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 377350, 0.0f);
		// self.spawnthink = self.think;
		QSETI(G->self, fld::spawnthink, 377353, E(G->self)->think);
		// self.think = spawn_think;
		QSETI(G->self, fld::think, 377355, G->spawn_think);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 377358, G->time + 1.0f);
		// monster = self;
		monster = G->self;
		// self = tempself;
	}
	G->self = t0;
	// deathmatch = tempdeathmatch;
	G->deathmatch = t1;
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 377363, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 377365, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 377367, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 377369, QSTR(53425, ""));
	// setmodel(self, self.model);  // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.use = spawn_use;
	QSETI(G->self, fld::use, 377374, G->spawn_use);
	// self.spawnmaster = monster;
	QSETI(G->self, fld::spawnmaster, 377376, monster);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7094, 1);
	// func_spawn();
	QCPP_CALL(377379, 0, qct::func_spawn);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void spawn_think ()
{
	float *const qg = qcvm->globals;
	qc::spawn_think ();
	QCPP_DONEG();
}
void spawn_use ()
{
	float *const qg = qcvm->globals;
	qc::spawn_use ();
	QCPP_DONEG();
}
void func_spawn ()
{
	float *const qg = qcvm->globals;
	qc::func_spawn ();
	QCPP_DONEG();
}
void func_spawn_small ()
{
	float *const qg = qcvm->globals;
	qc::func_spawn_small ();
	QCPP_DONEG();
}
} // namespace qct
