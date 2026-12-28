// vr_footstep_test.cpp -- the game code of QuakeC's vr_footstep_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "gview/vr_footstep_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FST_Way = 21245;
constexpr int VR_FST_Spawn = 21246;
constexpr int VR_FST_Class = 21247;
constexpr int VR_FST_At = 21248;
constexpr int VR_FST_Next = 21249;
constexpr int VR_Footstep_TestFrame = 21250;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_footstep_info_nl_vr_footstep {73848}; // "vr_footstep_info\nvr_footstep_report\n"
constexpr game::StrImm vr_fst_goal {73845}; // "vr_fst_goal"
constexpr game::StrImm vr_fst_prey {73846}; // "vr_fst_prey"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_footstep_test.qc:26
glm::vec3 VR_FST_Way ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Way);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	glm::vec3 best = glm::vec3 (1.0f, 0.0f, 0.0f);
	float most = 0.0f;
	float a = 0.0f;
	while (frame.turn () && (a < 360.0f))
	{
		glm::vec3 d = glm::vec3 (0.0f, 0.0f, 0.0f);
		d.x = qbi::cos (a);
		d.y = qbi::sin (a);
		bi::traceline (E (p)->origin, E (p)->origin + (d * 4000.0f), 1.0f, Ent (p));
		float len = qbi::vlen (G->trace_endpos - E (p)->origin);
		if (len > most)
		{
			most = len;
			best = d;
		}
		a = a + 45.0f;
	}
	return best;
}

// vr_footstep_test.qc:48
float VR_FST_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Spawn);
	if (G->vr_fst_case == 1.0f)
	{
		qc::monster_army ();
		return 1.0f;
	}
	if (G->vr_fst_case == 2.0f)
	{
		qc::monster_enforcer ();
		return 1.0f;
	}
	if (G->vr_fst_case == 3.0f)
	{
		qc::monster_knight ();
		return 1.0f;
	}
	if (G->vr_fst_case == 4.0f)
	{
		qc::monster_hell_knight ();
		return 1.0f;
	}
	if (G->vr_fst_case == 5.0f)
	{
		qc::monster_zombie ();
		return 1.0f;
	}
	if (G->vr_fst_case == 6.0f)
	{
		qc::VR_AGR_StockOgre (game::self ());
		return 1.0f;
	}
	if (G->vr_fst_case == 7.0f)
	{
		qc::monster_demon1 (game::self ());
		return 1.0f;
	}
	if (G->vr_fst_case == 8.0f)
	{
		qc::monster_shambler (game::self ());
		return 1.0f;
	}
	return 0.0f;
}

// vr_footstep_test.qc:62
game::Str VR_FST_Class ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Class);
	if (G->vr_fst_case == 1.0f)
	{
		return qstr::monster_army;
	}
	if (G->vr_fst_case == 2.0f)
	{
		return qstr::monster_enforcer;
	}
	if (G->vr_fst_case == 3.0f)
	{
		return qstr::monster_knight;
	}
	if (G->vr_fst_case == 4.0f)
	{
		return qstr::monster_hell_knight;
	}
	if (G->vr_fst_case == 5.0f)
	{
		return qstr::monster_zombie;
	}
	if (G->vr_fst_case == 6.0f)
	{
		return qstr::monster_ogre;
	}
	if (G->vr_fst_case == 7.0f)
	{
		return qstr::monster_demon1;
	}
	return qstr::monster_shambler;
}

// vr_footstep_test.qc:75
glm::vec3 VR_FST_At (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_At);
	bi::traceline (G->vr_fst_home, G->vr_fst_home + (G->vr_fst_way * dist), 1.0f, G->world);
	return G->trace_endpos - (G->vr_fst_way * 32.0f);
}

// vr_footstep_test.qc:81
void VR_FST_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FST_Next);
	G->vr_fst_case = G->vr_fst_case + 1.0f;
	if ((qbi::cvar_hget (G->cvarh_vr_footstep_test) >= 100.0f) && (G->vr_fst_case == 2.0f))
	{
		// (the lone runs: the grunt to compare with, then the heavy ones)
		G->vr_fst_case = 6.0f;
	}
	G->vr_fst_phase = 0.0f;
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	int t90 = qc::VR_FST_Class ().id ();
	game::self ().set (&qfields::classname, game::Str (t90));
	QSETV (OFS_RETURN, qc::VR_FST_At (120.0f));
	bi::setorigin (G->self, QV (OFS_RETURN));
	bi::vectoyaw (G->vr_fst_way);
	QSETF (G->self, fld::angles_y, 741924, F (OFS_RETURN));
	if (!QI (qc::VR_FST_Spawn ()))
	{
		G->vr_fst_mon = G->world;
		G->self = Ent (oldself);
		return;
	}
	G->vr_fst_mon = G->self;
	G->self = Ent (oldself);
	G->vr_fst_phase = 0.0f;
	// (its spawn's walkmonster_start takes a frame or two)
	G->vr_fst_until = G->time + 0.300000012f;
}

// vr_footstep_test.qc:106
void VR_Footstep_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Footstep_TestFrame);
	float req = qbi::rint (qbi::cvar_hget (G->cvarh_vr_footstep_test));
	if (req <= 0.0f)
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	if (!G->vr_fst_goal)
	{
		Ent (p).set (&qfields::flags,
		             (float)((int)(float)((int)E (p)->flags | (int)qk::FL_NOTARGET) | (int)qk::FL_GODMODE));
		G->vr_fst_home = E (p)->origin;
		G->vr_fst_way = qc::VR_FST_Way ();
		G->vr_fst_goal = Ent (bi::spawn ().ofs ());
		G->vr_fst_goal.set (&qfields::classname, qstr::vr_fst_goal);
		G->vr_fst_prey = Ent (bi::spawn ().ofs ());
		G->vr_fst_prey.set (&qfields::classname, qstr::vr_fst_prey);
		G->vr_fst_prey.set (&qfields::health, 100.0f);
		G->vr_fst_prey.set (&qfields::takedamage, qk::DAMAGE_NO);
		G->vr_fst_prey.set (&qfields::flags, qk::FL_NOTARGET);
		G->vr_fst_case = 0.0f;
		if (req == 2.0f)
		{
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			float i = 0.0f;
			while (frame.turn () && (i < 32.0f))
			{
				int oself = G->self.ofs ();
				G->self = Ent (bi::spawn ().ofs ());
				game::self ().set (&qfields::classname, qstr::monster_army);
				glm::vec3 v0 = qc::VR_FST_At (200.0f + (qbi::floor (i / 6.0f) * 48.0f));
				bi::setorigin (G->self,
				               v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) *
				                     (((i - (qbi::floor (i / 6.0f) * 6.0f)) * 40.0f) - 100.0f)));
				qc::monster_army ();
				G->self = Ent (oself);
				i = i + 1.0f;
			}
			G->vr_fst_case = 999.0f;
			// (their spawns' walkmonster_start)
			G->vr_fst_until = G->time + 0.5f;
			return;
		}
		qc::VR_FST_Next ();
		return;
	}
	if (G->vr_fst_case == 999.0f)
	{
		if (G->time >= G->vr_fst_until)
		{
			// (each hunts you)
			qc::VR_MonstersTest_Run (2.0f);
			G->vr_fst_case = 1000.0f;
			G->vr_fst_until = G->time + 8.0f;
		}
		return;
	}
	if (G->vr_fst_case >= 1000.0f)
	{
		if ((G->time >= G->vr_fst_until) && (G->vr_fst_case == 1000.0f))
		{
			G->vr_fst_case = 1001.0f;
			bi::localcmd (qstr::vr_footstep_info_nl_vr_footstep);
		}
		return;
	}
	if ((req >= 100.0f) && G->vr_fst_mon.bits ())
	{
		// (held there through whatever is in the way)
		Ent (p).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (Ent (p), E (G->vr_fst_mon)->origin - (G->vr_fst_way * req));
	}
	if (!G->vr_fst_mon)
	{
		if (G->vr_fst_case > 0.0f)
		{
			G->vr_fst_case = 1000.0f;
			G->vr_fst_until = G->time;
		}
		return;
	}
	if (G->time < G->vr_fst_until)
	{
		return;
	}
	int oldself = G->self.ofs ();
	if (G->vr_fst_phase == 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_FST_At (2000.0f));
		bi::setorigin (G->vr_fst_goal, QV (OFS_RETURN));
		G->vr_fst_goal.set (&qfields::solid, qk::SOLID_NOT);
		G->self = G->vr_fst_mon;
		game::self ().set (&qfields::goalentity, G->vr_fst_goal);
		game::self ().set (&qfields::movetarget, G->vr_fst_goal);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (G->vr_fst_way));
		game::self ().set (&qfields::pausetime, 0.0f);
		QCALLD (E (G->self)->th_walk);
		G->self = Ent (oldself);
		G->vr_fst_phase = 1.0f;
		G->vr_fst_until = G->time + 3.20000005f;
		return;
	}
	if (G->vr_fst_phase == 1.0f)
	{
		bi::setorigin (G->vr_fst_prey, (G->vr_fst_home - (G->vr_fst_way * 3000.0f)) - glm::vec3 (0.0f, 0.0f, 4000.0f));
		G->self = G->vr_fst_mon;
		game::self ().set (&qfields::enemy, G->vr_fst_prey);
		game::self ().set (&qfields::goalentity, G->vr_fst_prey);
		game::self ().set (&qfields::show_hostile, 0.0f);
		QCALLD (E (G->self)->th_run);
		G->self = Ent (oldself);
		G->vr_fst_phase = 2.0f;
		G->vr_fst_until = G->time + 3.20000005f;
		return;
	}
	bi::remove (G->vr_fst_mon);
	qc::VR_FST_Next ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#else // (a release: the QuakeC's empty stubs)

namespace // (the tests' fnum and FnFrame above are inside QVR_TESTS: the stubs' own, the same numbers)
{
namespace fnum
{
constexpr int VR_Footstep_TestFrame = 21250;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{
void VR_Footstep_TestFrame ()
{
	const FnFrame frame (fnum::VR_Footstep_TestFrame);
}
} // namespace qc


#endif // QVR_TESTS
