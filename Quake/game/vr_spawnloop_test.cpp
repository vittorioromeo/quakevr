// vr_spawnloop_test.cpp -- the game code of QuakeC's vr_spawnloop_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/vr_spawnloop_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SpawnLoopTest_Frame = 9647;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_multiplayer_game_deathmatch_g_coop {64284}; // "a multiplayer game (deathmatch %g, coop %g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm selectspawnpoint_returns_s_deathmatch {64285}; // "SelectSpawnPoint returns (%s; deathmatch starts on the ma..."
constexpr game::StrImm spawnloop {64280}; // "spawnloop"
constexpr game::StrImm spawnloop_a_bot_connected_nl {64281}; // "spawnloop: a bot connected\n"
constexpr game::StrImm spawnloop_s_health_g_deadflag_g {64282}; // "spawnloop: %s health %g deadflag %g at %v\n"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm two_players_spawned_and_alive_on {64283}; // "two players spawned and alive on %s (%g of %g; the bot co..."
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_spawnloop_test.qc:14
void VR_SpawnLoopTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SpawnLoopTest_Frame);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	if (ask == 22.0f)
	{
		float t0 = QCPP_SNE (G->mapname, qstr::start);
		if (!QI (t0))
		{
			t1 = bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ();
		}
		if (t0 || t1)
		{
			// (the campaign's start not loaded yet, or its player not in)
			return;
		}
		if (G->vr_slt_n == 0.0f)
		{
			qc::VR_Test_BeginFlags (qstr::spawnloop, qk::VR_TEST_LOUD);
		}
		G->vr_slt_n = G->vr_slt_n + 1.0f;
		float alive = 0.0f;
		// (a deathmatch bot may kill the player at once: spawned, not alive)
		float spawned = 0.0f;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			t0 = E (p)->health > 0.0f;
			if (QI (t0))
			{
				t1 = E (p)->deadflag == qk::DEAD_NO;
			}
			if (t0 && t1)
			{
				alive = alive + 1.0f;
			}
			spawned = spawned + 1.0f;
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		if ((spawned < 2.0f) && (G->vr_slt_n < qk::VR_SLT_GIVEUP))
		{
			t1 = G->vr_slt_n >= 30.0f;
			if ((!G->vr_slt_bot) && t1 && (qc::ClientNextAvailable () != -1.0f))
			{
				G->vr_slt_bot = 1.0f;
				int oself = G->self.ofs ();
				G->self = game::Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
				// (a second player spawned here: SelectSpawnPoint again)
				qc::BotConnect (0.0f, 0.0f, 1.0f);
				G->self = game::Ent (oself);
				bi::dprint (qstr::spawnloop_a_bot_connected_nl);
			}
			return;
		}
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			bi::bprint (bi::sprintf (qstr::spawnloop_s_health_g_deadflag_g,
			                         E (p)->netname.bits (),
			                         E (p)->health,
			                         E (p)->deadflag,
			                         E (p)->origin));
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		t0 = (G->vr_slt_n < qk::VR_SLT_GIVEUP) && float (alive >= 2.0f);
		bi::sprintf (qstr::two_players_spawned_and_alive_on, G->mapname, alive, spawned, G->vr_slt_bot);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		t0 = G->deathmatch || G->coop;
		bi::sprintf (qstr::a_multiplayer_game_deathmatch_g_coop, G->deathmatch, G->coop);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		int oself2 = G->self.ofs ();
		G->self = game::Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// (looped for ever with no deathmatch start)
		int s = qc::SelectSpawnPoint (game::self ()).ofs ();
		G->self = game::Ent (oself2);
		float dmStarts = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs () != G->world.ofs ();
		// (deathmatch without its starts: coop's, VR_CoopSpawnPoint)
		t0 = s != G->world.ofs () && QCPP_SNE (E (s)->classname, qstr::empty);
		bi::sprintf (qstr::selectspawnpoint_returns_s_deathmatch, E (s)->classname.bits (), dmStarts);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
