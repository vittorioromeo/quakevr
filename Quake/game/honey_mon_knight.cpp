// honey_mon_knight.cpp -- the game code of QuakeC's honey_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int th_melee = 466;
constexpr int th_pain = 467;
constexpr int th_die = 468;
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

// honey_mon_knight.qc:2
void knight_start ()
{
	QCPP_ENTERF(8389, 4);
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
		QSETF(G->self, fld::cnt, 397783, E(G->self)->cnt - 1.0f);
		// n = spawn();
		n = QBUILTINI(qb::spawn);
		// setorigin(n, self.origin);
		QBUILTIN(qb::setorigin, n, E(G->self)->origin);
		// n.angles = self.angles;
		QSETV3(n, fld::angles, 397791, E(G->self)->angles);
		// n.classname = "monster_knight";
		QSETI(n, fld::classname, 397793, QSTR(53524, "monster_knight"));
		// n.spawnflags = self.spawnflags;
		QSETF(n, fld::spawnflags, 397796, E(G->self)->spawnflags);
		// n.target = self.target;
		QSETI(n, fld::target, 397799, E(G->self)->target);
		// n.killtarget = self.killtarget;
		QSETI(n, fld::killtarget, 397802, E(G->self)->killtarget);
		// n.health = 75;
		QSETF(n, fld::health, 397804, 75.0f);
		// n.th_stand = knight_stand1;
		QSETI(n, fld::th_stand, 397806, G->knight_stand1);
		// n.th_walk = knight_walk1;
		QSETI(n, fld::th_walk, 397808, G->knight_walk1);
		// n.th_run = knight_run1;
		QSETI(n, fld::th_run, 397810, G->knight_run1);
		// n.th_melee = knight_atk1;
		QSETI(n, fld::th_melee, 397812, G->knight_atk1);
		// n.th_pain = knight_pain;
		QSETI(n, fld::th_pain, 397814, G->knight_pain);
		// n.th_die = knight_die;
		QSETI(n, fld::th_die, 397816, G->knight_die);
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
	QSETF(n, fld::solid, 397833, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	QSETF(n, fld::movetype, 397835, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(n, "progs/knight.mdl");
	QBUILTIN(qb::setmodel, n, QSTR(55473, "progs/knight.mdl"));
	// setsize(n, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, n, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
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
void knight_start ()
{
	float *const qg = qcvm->globals;
	qc::knight_start ();
	QCPP_DONEG();
}
} // namespace qct
