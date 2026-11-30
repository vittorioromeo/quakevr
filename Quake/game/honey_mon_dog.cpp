// honey_mon_dog.cpp -- the game code of QuakeC's honey_mon_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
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
constexpr int cnt = 519;
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int target = 90;
constexpr int killtarget = 459;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int solid = 9;
constexpr int movetype = 8;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// honey_mon_dog.qc:2
void dog_start ()
{
	QCPP_ENTERF(8385, 4);
	float t0, t1;
	int n;
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE && self.cnt != 0)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->cnt != 0.0f;
	}
	if (t0 && t1)
	{
		// self.cnt = self.cnt - 1;
		QSETF(G->self, fld::cnt, 397479, E(G->self)->cnt - 1.0f);
		// n = spawn();
		n = QBUILTINI(qb::spawn);
		// setorigin(n, self.origin);
		QBUILTIN(qb::setorigin, n, E(G->self)->origin);
		// n.angles = self.angles;
		QSETV3(n, fld::angles, 397487, E(G->self)->angles);
		// n.classname = "monster_dog";
		QSETI(n, fld::classname, 397489, QSTR(53519, "monster_dog"));
		// n.spawnflags = self.spawnflags;
		QSETF(n, fld::spawnflags, 397492, E(G->self)->spawnflags);
		// n.target = self.target;
		QSETI(n, fld::target, 397495, E(G->self)->target);
		// n.killtarget = self.killtarget;
		QSETI(n, fld::killtarget, 397498, E(G->self)->killtarget);
		// n.health = 25;
		QSETF(n, fld::health, 397500, 25.0f);
		// n.th_stand = dog_stand1;
		QSETI(n, fld::th_stand, 397502, G->dog_stand1);
		// n.th_walk = dog_walk1;
		QSETI(n, fld::th_walk, 397504, G->dog_walk1);
		// n.th_run = dog_run1;
		QSETI(n, fld::th_run, 397506, G->dog_run1);
		// n.th_pain = dog_pain;
		QSETI(n, fld::th_pain, 397508, G->dog_pain);
		// n.th_die = dog_die;
		QSETI(n, fld::th_die, 397510, G->dog_die);
		// n.th_melee = dog_atta1;
		QSETI(n, fld::th_melee, 397512, G->dog_atta1);
		// n.th_missile = dog_leap1;
		QSETI(n, fld::th_missile, 397514, G->dog_leap1);
		// if(self.cnt <= -1){
		if (E(G->self)->cnt <= -1.0f)
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// WriteByte(MSG_ALL, SVC_UPDATESTAT);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte(MSG_ALL, 12);
			qc::WriteByte(G->VR_ATT_DAGGER_, 12.0f);
			// WriteLong (MSG_ALL, total_monsters);
			qc::WriteLong(G->VR_ATT_DAGGER_, G->total_monsters);
		}
		// }else{
		// n = self;
	}
	else
	{
		n = G->self;
		// n.solid = SOLID_SLIDEBOX;
	}
	QSETF(n, fld::solid, 397531, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	QSETF(n, fld::movetype, 397533, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(n, "progs/dog.mdl");
	QBUILTIN(qb::setmodel, n, QSTR(55469, "progs/dog.mdl"));
	// setsize(n, '-32 -32 -24', '32 32 40');
	QBUILTIN(qb::setsize, n, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 40.0f));
	// self = n;
	G->self = n;
	// teleport_glitter();
	qc::teleport_glitter();
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dog_start ()
{
	float *const qg = qcvm->globals;
	qc::dog_start ();
	QCPP_DONEG();
}
} // namespace qct
