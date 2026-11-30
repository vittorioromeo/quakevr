// vr_spawnloop_test.cpp -- the game code of QuakeC's vr_spawnloop_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/vr_spawnloop_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int cvar_set = 49;
constexpr int sprintf = 65;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SpawnLoopTest_Frame = 9647;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_spawnloop_test.qc:14
void VR_SpawnLoopTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SpawnLoopTest_Frame, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ask, alive, spawned, dmStarts, t0;
	int p, oself, oself2, s;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget(G->cvarh_vr_dm_test);
	// if(ask == 22)
	if (ask == 22.0f)
	{
		// if(mapname != "start" || VR_Player() == world)
		t0 = QCPP_SNE(G->mapname, QSTR(54065, "start"));
		if (!QI(t0))
		{
			QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
			t1 = I(OFS_RETURN) == G->world.ofs ();
		}
		if (t0 || t1)
		{
			// return; // (the campaign's start not loaded yet, or its player not in)
			return;
		}
		// if(vr_slt_n == 0)
		if (G->vr_slt_n == 0.0f)
		{
			// VR_Test_BeginFlags("spawnloop", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(64280, "spawnloop"), G->TRUE_);
		}
		// vr_slt_n++;
		G->vr_slt_n = G->vr_slt_n + 1.0f;
		// float alive = 0;
		alive = 0.0f;
		// float spawned = 0; // (a deathmatch bot may kill the player at once: spawned, not alive)
		spawned = 0.0f;
		// entity p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// while(p)
		for (;;)
		{
			frame.loop (1);
			if (!p) break;
			// if(p.health > 0 && p.deadflag == DEAD_NO) { alive++; }
			t0 = E(p)->health > 0.0f;
			if (QI(t0))
			{
				t1 = E(p)->deadflag == G->cVR_OffHand;
			}
			if (t0 && t1)
			{
				alive = alive + 1.0f;
			}
			// spawned++;
			spawned = spawned + 1.0f;
			// p = VR_NextPlayer(p);
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// }
		// if(spawned < 2 && vr_slt_n < VR_SLT_GIVEUP)
		if ((spawned < 2.0f) && (G->vr_slt_n < G->VR_SLT_GIVEUP_))
		{
			// if(!vr_slt_bot && vr_slt_n >= 30 && ClientNextAvailable() != -1)
			t1 = G->vr_slt_n >= 30.0f;
			t0 = (!G->vr_slt_bot) && t1;
			if (QI(t0))
			{
				t1 = qc::ClientNextAvailable() != -1.0f;
			}
			if (t0 && t1)
			{
				// vr_slt_bot = 1;
				G->vr_slt_bot = 1.0f;
				// entity oself = self;
				oself = G->self.ofs ();
				// self = VR_Player();
				G->self = game::Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
				// BotConnect(0, 0, 1); // (a second player spawned here: SelectSpawnPoint again)
				qc::BotConnect(0.0f, 0.0f, 1.0f);
				// self = oself;
				G->self = game::Ent (oself);
				// dprint("spawnloop: a bot connected\n");
				QBUILTIN(qb::dprint, QSTR(64281, "spawnloop: a bot connected\n"));
			}
			// return;
			return;
		}
		// cvar_set("vr_dm_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51903, "vr_dm_test"), QSTR(53525, "0"));
		// for(p = VR_Player(); p; p = VR_NextPlayer(p))
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		for (;;)
		{
			frame.loop (1);
			if (!p) break;
			// bprint(sprintf("spawnloop: %s health %g deadflag %g at %v\n", p.netname, p.health, p.deadflag, p.origin));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(64282, "spawnloop: %s health %g deadflag %g at %v\n"), E(p)->netname.bits (), E(p)->health, E(p)->deadflag, E(p)->origin));
			// }
			p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
		}
		// VR_Test_Check(vr_slt_n < VR_SLT_GIVEUP && alive >= 2, sprintf("two players spawned and alive on %s (%g of %g; the bot "
		t1 = alive >= 2.0f;
		t0 = (G->vr_slt_n < G->VR_SLT_GIVEUP_) && t1;
		// "connected by the test %g; timed out if not)", mapname, alive, spawned, vr_slt_bot));
		QBUILTIN(qb::sprintf, QSTR(64283, "two players spawned and alive on %s (%g of %g; the bot conne..."), G->mapname, alive, spawned, G->vr_slt_bot);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(deathmatch || coop, sprintf("a multiplayer game (deathmatch %g, coop %g)", deathmatch, coop));
		t0 = G->deathmatch || G->coop;
		QBUILTIN(qb::sprintf, QSTR(64284, "a multiplayer game (deathmatch %g, coop %g)"), G->deathmatch, G->coop);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity oself2 = self;
		oself2 = G->self.ofs ();
		// self = VR_Player();
		G->self = game::Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// entity s = SelectSpawnPoint(); // (looped for ever with no deathmatch start)
		s = qc::SelectSpawnPoint();
		// self = oself2;
		G->self = game::Ent (oself2);
		// float dmStarts = find(world, classname, "info_player_deathmatch") != world;
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(56544, "info_player_deathmatch"));
		dmStarts = I(OFS_RETURN) != G->world.ofs ();
		// VR_Test_Check(s != world && s.classname != "", // (deathmatch without its starts: coop's, VR_CoopSpawnPoint)
		t0 = s != G->world.ofs () && QCPP_SNE(E(s)->classname, QSTR(53425, ""));
		// sprintf("SelectSpawnPoint returns (%s; deathmatch starts on the map: %g)", s.classname, dmStarts));
		QBUILTIN(qb::sprintf, QSTR(64285, "SelectSpawnPoint returns (%s; deathmatch starts on the map: ..."), E(s)->classname.bits (), dmStarts);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SpawnLoopTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_SpawnLoopTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
