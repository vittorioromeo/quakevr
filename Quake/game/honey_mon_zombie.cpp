// honey_mon_zombie.cpp -- the game code of QuakeC's honey_mon_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_mon_zombie.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int zombie_start2 = 8401;
constexpr int zombie_stand1 = 6252;
constexpr int zombie_walk1 = 6274;
constexpr int zombie_run1 = 6293;
constexpr int zombie_missile = 6352;
constexpr int zombie_die = 6456;
constexpr int zombie_pain = 6458;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_mon_zombie.qc:3
void zombie_start2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_start2);
	int n;
	if ((float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE) && (E (G->self)->cnt != 0.0f))
	{
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		n = bi::spawn ().ofs ();
		bi::setorigin (Ent (n), E (G->self)->origin);
		Ent (n).set (&qfields::angles, E (G->self)->angles);
		Ent (n).set (&qfields::classname, qstr::monster_zombie);
		Ent (n).set (&qfields::spawnflags, E (G->self)->spawnflags);
		Ent (n).set (&qfields::target, E (G->self)->target);
		Ent (n).set (&qfields::killtarget, E (G->self)->killtarget);
		Ent (n).set (&qfields::health, 60.0f);
		Ent (n).set (&qfields::th_stand, game::Fn (fnum::zombie_stand1));
		Ent (n).set (&qfields::th_walk, game::Fn (fnum::zombie_walk1));
		Ent (n).set (&qfields::th_run, game::Fn (fnum::zombie_run1));
		Ent (n).set (&qfields::th_pain, game::Fn (fnum::zombie_pain));
		Ent (n).set (&qfields::th_die, game::Fn (fnum::zombie_die));
		Ent (n).set (&qfields::th_missile, game::Fn (fnum::zombie_missile));
		if (E (G->self)->cnt <= -1.0f)
		{
			G->total_monsters = G->total_monsters + 1.0f;
			qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
			qc::WriteByte (to::everyone (), 12.0f);
			qc::WriteLong (to::everyone (), G->total_monsters);
		}
	}
	else
	{
		n = G->self.ofs ();
	}
	Ent (n).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (n).set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (Ent (n), qstr::progs_zombie_mdl);
	bi::setsize (Ent (n), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	G->self = Ent (n);
	qc::teleport_glitter (game::self ());
	qc::walkmonster_start (game::self ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
