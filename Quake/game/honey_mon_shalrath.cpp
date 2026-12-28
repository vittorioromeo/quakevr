// honey_mon_shalrath.cpp -- the game code of QuakeC's honey_mon_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_mon_shalrath.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int shalrath_start = 8396;
constexpr int shal_stand = 5826;
constexpr int shal_walk1 = 5827;
constexpr int shal_run1 = 5839;
constexpr int shal_attack1 = 5851;
constexpr int shal_shove1 = 5862;
constexpr int shalrath_pain = 5881;
constexpr int shalrath_die = 5882;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_mon_shalrath.qc:3
void shalrath_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shalrath_start);
	int n;
	if ((float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE) && (E (G->self)->cnt != 0.0f))
	{
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		n = bi::spawn ().ofs ();
		bi::setorigin (Ent (n), E (G->self)->origin);
		Ent (n).set (&qfields::angles, E (G->self)->angles);
		Ent (n).set (&qfields::classname, qstr::monster_shalrath);
		Ent (n).set (&qfields::spawnflags, E (G->self)->spawnflags);
		Ent (n).set (&qfields::target, E (G->self)->target);
		Ent (n).set (&qfields::killtarget, E (G->self)->killtarget);
		Ent (n).set (&qfields::health, 400.0f);
		Ent (n).set (&qfields::th_stand, game::Fn (fnum::shal_stand));
		Ent (n).set (&qfields::th_walk, game::Fn (fnum::shal_walk1));
		Ent (n).set (&qfields::th_run, game::Fn (fnum::shal_run1));
		Ent (n).set (&qfields::th_die, game::Fn (fnum::shalrath_die));
		Ent (n).set (&qfields::th_pain, game::Fn (fnum::shalrath_pain));
		Ent (n).set (&qfields::th_missile, game::Fn (fnum::shal_attack1));
		// (VR: up close, vr_enemyshove.qc)
		Ent (n).set (&qfields::th_vrshove, game::Fn (fnum::shal_shove1));
		// n.vr_eshove_kind = VR_ESHOVE_VORE; // (syshands2: the vore's shove, vr_enemyshove.cpp; was its classname)
		Ent (n).set (&qfields::vr_eshove_kind, 1.0f);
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
	bi::setmodel (Ent (n), qstr::progs_shalrath_mdl);
	bi::setsize (Ent (n), qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	G->self = Ent (n);
	qc::teleport_glitter (game::self ());
	qc::walkmonster_start (game::self ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
