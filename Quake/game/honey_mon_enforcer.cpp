// honey_mon_enforcer.cpp -- the game code of QuakeC's honey_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_mon_enforcer.h"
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
constexpr int enforcer_start = 8386;
constexpr int enf_stand1 = 5113;
constexpr int enf_walk1 = 5120;
constexpr int enf_run1 = 5136;
constexpr int enf_atk1 = 5144;
constexpr int enf_pain = 5200;
constexpr int enf_die = 5227;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_mon_enforcer.qc:2
void enforcer_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::enforcer_start);
	float t0, t1;
	int n;
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE && self.cnt != 0)
	t0 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->cnt != 0.0f;
	}
	if (t0 && t1)
	{
		// self.cnt = self.cnt - 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		// n = spawn();
		n = bi::spawn ().ofs ();
		// setorigin(n, self.origin);
		bi::setorigin (Ent (n), E (G->self)->origin);
		// n.angles = self.angles;
		Ent (n).set (&qfields::angles, E (G->self)->angles);
		// n.classname = "monster_enforcer";
		Ent (n).set (&qfields::classname, qstr::monster_enforcer);
		// n.spawnflags = self.spawnflags;
		Ent (n).set (&qfields::spawnflags, E (G->self)->spawnflags);
		// n.target = self.target;
		Ent (n).set (&qfields::target, E (G->self)->target);
		// n.killtarget = self.killtarget;
		Ent (n).set (&qfields::killtarget, E (G->self)->killtarget);
		// n.health = 80;
		Ent (n).set (&qfields::health, 80.0f);
		// n.th_stand = enf_stand1;
		Ent (n).set (&qfields::th_stand, game::Fn (fnum::enf_stand1));
		// n.th_walk = enf_walk1;
		Ent (n).set (&qfields::th_walk, game::Fn (fnum::enf_walk1));
		// n.th_run = enf_run1;
		Ent (n).set (&qfields::th_run, game::Fn (fnum::enf_run1));
		// n.th_pain = enf_pain;
		Ent (n).set (&qfields::th_pain, game::Fn (fnum::enf_pain));
		// n.th_die = enf_die;
		Ent (n).set (&qfields::th_die, game::Fn (fnum::enf_die));
		// n.th_missile = enf_atk1;
		Ent (n).set (&qfields::th_missile, game::Fn (fnum::enf_atk1));
		// if(self.cnt <= -1){
		if (E (G->self)->cnt <= -1.0f)
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// WriteByte(MSG_ALL, SVC_UPDATESTAT);
			qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte(MSG_ALL, 12);
			qc::WriteByte (to::everyone (), 12.0f);
			// WriteLong (MSG_ALL, total_monsters);
			qc::WriteLong (to::everyone (), G->total_monsters);
		}
		// }else{
		// n = self;
	}
	else
	{
		n = G->self.ofs ();
		// n.solid = SOLID_SLIDEBOX;
	}
	Ent (n).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	Ent (n).set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(n, "progs/enforcer.mdl");
	bi::setmodel (Ent (n), qstr::progs_enforcer_mdl);
	// setsize(n, '-16 -16 -24', '16 16 40');
	bi::setsize (Ent (n), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self = n;
	G->self = Ent (n);
	// teleport_glitter();
	qc::teleport_glitter (game::self ());
	// walkmonster_start();
	qc::walkmonster_start (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
