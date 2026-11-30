// honey_mon_shalrath.cpp -- the game code of QuakeC's honey_mon_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int th_die = 468;
constexpr int th_pain = 467;
constexpr int th_missile = 465;
constexpr int th_vrshove = 2068;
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

// honey_mon_shalrath.qc:3
void shalrath_start ()
{
	QCPP_ENTERF(8396, 4);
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
		QSETF(G->self, fld::cnt, 398084, E(G->self)->cnt - 1.0f);
		// n = spawn();
		n = QBUILTINI(qb::spawn);
		// setorigin(n, self.origin);
		QBUILTIN(qb::setorigin, n, E(G->self)->origin);
		// n.angles = self.angles;
		QSETV3(n, fld::angles, 398092, E(G->self)->angles);
		// n.classname = "monster_shalrath";
		QSETI(n, fld::classname, 398094, QSTR(53653, "monster_shalrath"));
		// n.spawnflags = self.spawnflags;
		QSETF(n, fld::spawnflags, 398097, E(G->self)->spawnflags);
		// n.target = self.target;
		QSETI(n, fld::target, 398100, E(G->self)->target);
		// n.killtarget = self.killtarget;
		QSETI(n, fld::killtarget, 398103, E(G->self)->killtarget);
		// n.health = 400;
		QSETF(n, fld::health, 398105, 400.0f);
		// n.th_stand = shal_stand;
		QSETI(n, fld::th_stand, 398107, G->shal_stand);
		// n.th_walk = shal_walk1;
		QSETI(n, fld::th_walk, 398109, G->shal_walk1);
		// n.th_run = shal_run1;
		QSETI(n, fld::th_run, 398111, G->shal_run1);
		// n.th_die = shalrath_die;
		QSETI(n, fld::th_die, 398113, G->shalrath_die);
		// n.th_pain = shalrath_pain;
		QSETI(n, fld::th_pain, 398115, G->shalrath_pain);
		// n.th_missile = shal_attack1;
		QSETI(n, fld::th_missile, 398117, G->shal_attack1);
		// n.th_vrshove = shal_shove1; // (VR: up close, vr_enemyshove.qc)
		QSETI(n, fld::th_vrshove, 398119, G->shal_shove1);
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
	QSETF(n, fld::solid, 398136, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	QSETF(n, fld::movetype, 398138, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(n, "progs/shalrath.mdl");
	QBUILTIN(qb::setmodel, n, QSTR(55477, "progs/shalrath.mdl"));
	// setsize(n, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, n, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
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
void shalrath_start ()
{
	float *const qg = qcvm->globals;
	qc::shalrath_start ();
	QCPP_DONEG();
}
} // namespace qct
