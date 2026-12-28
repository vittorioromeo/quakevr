// honey_mon_hknight.cpp -- the game code of QuakeC's honey_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_mon_hknight.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int hell_knight_start = 8388;
constexpr int hknight_stand1 = 5329;
constexpr int hknight_walk1 = 5338;
constexpr int hknight_run1 = 5358;
constexpr int hknight_die = 5392;
constexpr int hknight_magicc1 = 5420;
constexpr int hknight_pain = 5497;
constexpr int hknight_melee = 5498;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_mon_hknight.qc:2
void hell_knight_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hell_knight_start);
	int n;
	if ((float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE) && (E (G->self)->cnt != 0.0f))
	{
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		n = bi::spawn ().ofs ();
		bi::setorigin (Ent (n), E (G->self)->origin);
		Ent (n).set (&qfields::angles, E (G->self)->angles);
		Ent (n).set (&qfields::classname, qstr::monster_hell_knight);
		Ent (n).set (&qfields::spawnflags, E (G->self)->spawnflags);
		Ent (n).set (&qfields::target, E (G->self)->target);
		Ent (n).set (&qfields::killtarget, E (G->self)->killtarget);
		Ent (n).set (&qfields::health, 250.0f);
		Ent (n).set (&qfields::th_stand, game::Fn (fnum::hknight_stand1));
		Ent (n).set (&qfields::th_walk, game::Fn (fnum::hknight_walk1));
		Ent (n).set (&qfields::th_run, game::Fn (fnum::hknight_run1));
		Ent (n).set (&qfields::th_melee, game::Fn (fnum::hknight_melee));
		Ent (n).set (&qfields::th_missile, game::Fn (fnum::hknight_magicc1));
		Ent (n).set (&qfields::th_pain, game::Fn (fnum::hknight_pain));
		Ent (n).set (&qfields::th_die, game::Fn (fnum::hknight_die));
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
	bi::setmodel (Ent (n), qstr::progs_hknight_mdl);
	bi::setsize (Ent (n), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	G->self = Ent (n);
	qc::teleport_glitter (game::self ());
	qc::walkmonster_start (game::self ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
