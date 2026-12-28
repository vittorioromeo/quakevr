// vr_mg_activation_test.cpp -- the game code of QuakeC's vr_mg_activation_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr.h"
#include "gview/vr_mg_activation_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int target = 90;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_ActivationTestFinish = 1715;
constexpr int MG_ActivationTest = 1716;
constexpr int MG_ProgressTest = 1717;
constexpr int FoundTarget = 629;
constexpr int MG_MonsterBeginWalking = 1706;
constexpr int monster_use = 2451;
constexpr int play_teleport = 2650;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_activation_test.qc:5
void MG_ActivationTestFinish (Ent self)
{
	QCPP_FN (MG_ActivationTestFinish);
	qc::MG_TestCheck (float (E (G->MG_telefrag_victim)->health <= 0.0f),
	                  QS ("activation telefrag kills overlapping monster through VR damage"));
	qc::VR_Test_Verdict ();
	bi::remove (G->MG_telefrag_victim);
	bi::remove (G->MG_telefrag_monster);
	bi::remove (self);
}

// vr_mg_activation_test.qc:11
void MG_ActivationTest ()
{
	QCPP_FN (MG_ActivationTest);
	int oldself = G->self.ofs ();
	int oldact = G->activator.ofs ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	qc::VR_Test_Begin (QS ("mgactivationtest"));
	float total = G->total_monsters;
	int e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, QS ("monster_army"));
	Ent (e).set (&qfields::spawnflags, 28.0f);
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	qc::MG_TestCheck (float (E (e)->MG_deferred && !E (e)->modelindex && !E (e)->solid && !E (e)->takedamage &&
	                         !E (e)->nextthink),
	                  QS ("deferred monster invisible non-solid idle invulnerable"));
	qc::MG_TestCheck (float ((G->total_monsters == (total + 1.0f)) &&
	                         !(float)((int)E (e)->flags & (int)qk::FL_MONSTER) && E (e)->MG_deferred),
	                  QS ("deferred counted exactly once as future monster"));
	G->activator = Ent (p);
	qc::MG_MonsterActivate (game::self ());
	qc::MG_TestCheck (float ((!E (e)->MG_deferred) && E (e)->modelindex && (E (e)->solid == qk::SOLID_SLIDEBOX) &&
	                         (float)((int)E (e)->flags & (int)qk::FL_MONSTER)),
	                  QS ("activation restores native VR monster model bounds"));
	qc::MG_MonsterRunStart ();
	qc::MG_TestCheck (float ((E (e)->enemy.ofs () == p) && (E (e)->think == game::Fn (fnum::FoundTarget))),
	                  QS ("angry activation attacks triggering player"));
	qc::MG_TestCheck (float (G->total_monsters == (total + 1.0f)), QS ("activation does not count monster twice"));
	int thought = E (e)->think.num ();
	qc::MG_MonsterActivate (game::self ());
	qc::MG_TestCheck (float ((E (e)->enemy.ofs () == p) && (E (e)->think.num () == thought)),
	                  QS ("repeated target use cannot corrupt active attack"));
	Ent (e).set (&qfields::MG_deferred, 0.0f);
	float kills = G->killed_monsters;
	Ent (e).set (&qfields::health, 1.0f);
	qc::Killed (Ent (e), Ent (p));
	qc::MG_TestCheck (float (G->killed_monsters == (kills + 1.0f)), QS ("activated monster death counts once"));
	bi::remove (Ent (e));
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, QS ("monster_army"));
	Ent (e).set (&qfields::spawnflags, 4.0f);
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	qc::MG_MonsterKillDeferred (Ent (e), Ent (p));
	qc::MG_TestCheck (float (G->killed_monsters == (kills + 2.0f)), QS ("deferred killtarget counts once"));
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::spawnflags, 32768.0f);
	float before = G->total_monsters;
	qc::monster_army ();
	qc::MG_TestCheck (float (G->total_monsters == before), QS ("solo coop-only monster inhibited without affecting count"));
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, QS ("monster_ogre_marksman"));
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (256.0f, 0.0f, 32.0f));
	qc::monster_ogre_marksman (game::self ());
	qc::MG_TestCheck (float (QCPP_SEQ (E (e)->wad, QS ("progs/ogre.mdl"))),
	                  QS ("official marksman uses authored ogre without Honey crown"));
	bi::remove (Ent (e));
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, QS ("monster_knight"));
	Ent (e).set (&qfields::spawnflags, 2.0f);
	// (the stock knight's statue code)
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (256.0f, 0.0f, 32.0f));
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::monster_knight ();
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	qc::MG_TestCheck (float ((E (e)->health == 75.0f) && (E (e)->skin == 0.0f)),
	                  QS ("official monster flags do not enable Rogue statue"));
	bi::remove (Ent (e));
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, QS ("monster_army"));
	Ent (e).set (&qfields::spawnflags, 4096.0f);
	int path = bi::spawn ().ofs ();
	Ent (path).set (&qfields::classname, QS ("path_corner"));
	Ent (path).set (&qfields::targetname, QS ("mg_activation_path"));
	bi::setorigin (Ent (path), E (p)->origin + glm::vec3 (256.0f, 0.0f, 32.0f));
	float t1 = QF (QCPP_ADDRESS (e, fld::target, 148014));
	QCPP_STOREP (QI (t1), E (path)->targetname);
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	qc::walkmonster_start_go ();
	int t0 = QI (E (e)->use == game::Fn (fnum::MG_MonsterBeginWalking));
	if (t0)
	{
		t1 = E (e)->movetarget.ofs () == path;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), QS ("waitwalk retains authored path and waits for use"));
	qc::MG_MonsterBeginWalking ();
	t0 = QI (E (e)->use == game::Fn (fnum::monster_use));
	if (t0)
	{
		t1 = !E (e)->pausetime;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), QS ("waitwalk use resumes authored walking"));
	bi::remove (Ent (e));
	bi::remove (Ent (path));
	float oldcoop = G->coop;
	G->coop = 1.0f;
	float prior = G->total_monsters;
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::spawnflags, 131072.0f);
	qc::monster_army ();
	qc::MG_TestCheck (float (G->total_monsters == prior),
	                  QS ("coop inhibition rejects not-in-coop monsters without counting"));
	int a = bi::spawn ().ofs ();
	G->self = Ent (a);
	Ent (a).set (&qfields::classname, QS ("info_player_coop"));
	Ent (a).set (&qfields::targetname, QS ("mg_checkpoint_a"));
	qc::info_player_coop (game::self ());
	int b = bi::spawn ().ofs ();
	G->self = Ent (b);
	Ent (b).set (&qfields::classname, QS ("info_player_coop"));
	Ent (b).set (&qfields::targetname, QS ("mg_checkpoint_b"));
	qc::info_player_coop (game::self ());
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::target, QS ("mg_checkpoint_b"));
	qc::MG_CoopActivate (game::self ());
	t0 = QI (E (a)->state == 0.0f);
	if (t0)
	{
		t1 = E (b)->state == 73.0f;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), QS ("checkpoint activation switches named spawn set"));
	int previous = G->lastspawn.ofs ();
	G->self = Ent (p);
	qc::MG_TestCheck (float (qc::SelectSpawnPoint (game::self ()).ofs () == b),
	                  QS ("coop respawn selects activated checkpoint"));
	G->lastspawn = Ent (previous);
	G->coop = oldcoop;
	bi::remove (Ent (a));
	bi::remove (Ent (b));
	bi::remove (Ent (e));
	G->MG_telefrag_victim = Ent (bi::spawn ().ofs ());
	G->self = G->MG_telefrag_victim;
	game::self ().set (&qfields::classname, QS ("monster_army"));
	bi::setorigin (G->self, E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	qc::walkmonster_start_go ();
	G->MG_telefrag_monster = Ent (bi::spawn ().ofs ());
	G->self = G->MG_telefrag_monster;
	game::self ().set (&qfields::classname, QS ("monster_army"));
	game::self ().set (&qfields::spawnflags, 20.0f);
	bi::setorigin (G->self, E (G->MG_telefrag_victim)->origin);
	qc::monster_army ();
	G->activator = Ent (p);
	qc::MG_MonsterActivate (game::self ());
	int fog = bi::nextent (G->world).ofs ();
	float found = 0.0f;
	while (frame.turn () && fog)
	{
		t0 = QI (E (fog)->think == game::Fn (fnum::play_teleport));
		if (t0)
		{
			t1 = qveq (E (fog)->origin, E (G->self)->origin);
		}
		if (QF (t0) && t1)
		{
			found = 1.0f;
		}
		fog = bi::nextent (Ent (fog)).ofs ();
	}
	qc::MG_TestCheck (found, QS ("tfog flag emits authored teleport effect and sound helper"));
	int finish = bi::spawn ().ofs ();
	Ent (finish).set (&qfields::think, game::Fn (fnum::MG_ActivationTestFinish));
	Ent (finish).set (&qfields::nextthink, G->time + 0.400000006f);
	G->self = Ent (oldself);
	G->activator = Ent (oldact);
}

// vr_mg_activation_test.qc:78
void MG_ProgressTest (float request)
{
	QCPP_FN (MG_ProgressTest);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	if (request == 4.0f)
	{
		float dormant = 0.0f;
		float active = 0.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->MG_deferred != 0.0f)
			{
				dormant = dormant + 1.0f;
			}
			else
			{
				if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f))
				{
					active = active + 1.0f;
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// dprint(sprintf("mgprogresstest: map %s total %g active %g deferred %g kills %g health %g max %g\n",mapname,total_monsters,active,dormant,killed_monsters,p.healt
		bi::dprint (bi::sprintf (QS ("mgprogresstest: map %s total %g active %g deferred %g kills %g health %g max %g\n"),
		                         G->mapname,
		                         G->total_monsters,
		                         active,
		                         dormant,
		                         G->killed_monsters,
		                         E (p)->health,
		                         E (p)->max_health));
		// dprint(sprintf("mgprogresstest: shells %g hands %g %g clips %g %g ids %g\n",p.ammo_shells,p.weapon,p.weapon2,p.weaponinst.wi_clip,p.weaponinst2.wi_clip,p.weapon
		bi::dprint (bi::sprintf (QS ("mgprogresstest: shells %g hands %g %g clips %g %g ids %g\n"),
		                         E (p)->ammo_shells,
		                         E (p)->weapon,
		                         E (p)->weapon2,
		                         E (E (p)->weaponinst)->wi_clip,
		                         E (E (p)->weaponinst2)->wi_clip,
		                         E (E (p)->weaponinst)->wi_uid));
		// dprint(sprintf("mgprogresstest: offid %g holster %g clip %g id %g flags %g\n",p.weaponinst2.wi_uid,p.holsterweapon0,p.holsterweaponinst0.wi_clip,p.holsterweapon
		bi::dprint (bi::sprintf (QS ("mgprogresstest: offid %g holster %g clip %g id %g flags %g\n"),
		                         E (E (p)->weaponinst2)->wi_uid,
		                         E (p)->holsterweapon0,
		                         E (E (p)->holsterweaponinst0)->wi_clip,
		                         E (E (p)->holsterweaponinst0)->wi_uid,
		                         G->serverflags));
	}
	else if ((request == 11.0f) || (request == 12.0f))
	{
		Ent (p).set (&qfields::health, 40.0f);
		int pickup = bi::spawn ().ofs ();
		G->self = Ent (pickup);
		G->other = Ent (p);
		qc::item_health (game::self ());
		qc::health_touch ();
		bi::dprint (bi::sprintf (QS ("mghealthtest: ordinary health %g max %g\n"), E (p)->health, E (p)->max_health));
		bi::remove (Ent (pickup));
		if (request == 12.0f)
		{
			pickup = bi::spawn ().ofs ();
			G->self = Ent (pickup);
			G->other = Ent (p);
			Ent (pickup).set (&qfields::spawnflags, qk::H_MEGA);
			qc::item_health (game::self ());
			qc::health_touch ();
			bi::dprint (bi::sprintf (QS ("mghealthtest: mega health %g max %g\n"), E (p)->health, E (p)->max_health));
		}
	}
	else if (request == 8.0f)
	{
		Ent (p).set (&qfields::health, 73.0f);
		Ent (p).set (&qfields::ammo_shells, 42.0f);
		Ent (p).set (&qfields::ammo_nails, 67.0f);
		Ent (p).set (&qfields::weapon, WID_SHOTGUN);
		Ent (p).set (&qfields::weapon2, WID_NAILGUN);
		Ent (p).set (&qfields::weaponflags2, 0.0f);
		Ent (p).set (&qfields::weaponflags, 0.0f);
		Ent (p).set (&qfields::weaponinst, qc::WeaponInst_Carried (WID_SHOTGUN, 3.0f, 0.0f));
		Ent (p).set (&qfields::weaponinst2, qc::WeaponInst_Carried (WID_NAILGUN, 7.0f, 0.0f));
		Ent (p).set (&qfields::holsterweapon0, WID_SUPER_SHOTGUN);
		Ent (p).set (&qfields::holsterweaponflags0, 0.0f);
		Ent (p).set (&qfields::holsterweaponinst0, qc::WeaponInst_Carried (WID_SUPER_SHOTGUN, 2.0f, 0.0f));
		bi::dprint (QS ("mgprogresstest: seeded independent hands/holster clips and health\n"));
	}
	else
	{
		if ((request == 5.0f) || (request == 6.0f))
		{
			int e_77508 = bi::find (G->world, fld::classname, QS ("trigger_changelevel")).ofs ();
			while (frame.turn () && e_77508)
			{
				float secret = QCPP_SEQ (E (e_77508)->map, QS ("e5sm1")) || QCPP_SEQ (E (e_77508)->map, QS ("e5sm2"));
				float t1 = !secret;
				t0 = (request == 5.0f) && t1;
				if (!QI (t0))
				{
					t1 = (request == 6.0f) && secret;
				}
				if (t0 || t1)
				{
					break;
				}
				e_77508 = bi::find (Ent (e_77508), fld::classname, QS ("trigger_changelevel")).ofs ();
			}
			// if(e) { self = e; other = activator = p; changelevel_touch(); dprint(sprintf("mgprogresstest: exit %s -> %s text %s\n", mapname, nextmap, MG_intermissiontext));
			if (e_77508)
			{
				G->self = Ent (e_77508);
				G->activator = Ent (p);
				G->other = Ent (p);
				qc::changelevel_touch ();
				bi::dprint (
				    bi::sprintf (QS ("mgprogresstest: exit %s -> %s text %s\n"), G->mapname, G->nextmap, G->MG_intermissiontext));
			}
		}
		else
		{
			t0 = request == 9.0f;
			if (QI (t0))
			{
				int e_77510 = bi::nextent (G->world).ofs ();
				while (frame.turn ())
				{
					if (e_77510)
					{
						t0 = !E (e_77510)->MG_deferred || QCPP_SEQ (E (e_77510)->targetname, QS (""));
					}
					t0 = QF (e_77510) && t0;
					if (!QI (t0))
						break;
					e_77510 = bi::nextent (Ent (e_77510)).ofs ();
				}
				if (e_77510)
				{
					int relay = bi::spawn ().ofs ();
					G->self = Ent (relay);
					Ent (relay).set (&qfields::target, E (e_77510)->targetname);
					G->activator = Ent (p);
					qc::SUB_UseTargets ();
					bi::dprint (bi::sprintf (QS ("mgprogresstest: authored target relay %s activated %s\n"),
					                         E (relay)->target.bits (),
					                         E (e_77510)->classname.bits ()));
					bi::remove (Ent (relay));
				}
			}
			else if ((request == 7.0f) || (request == 10.0f))
			{
				G->self = Ent (p);
				if (G->intermission_running != 0.0f)
				{
					qc::ExitIntermission ();
				}
				bi::dprint (
				    bi::sprintf (QS ("mgprogresstest: intermission %g next %s\n"), G->intermission_running, G->nextmap));
				if (request == 10.0f)
				{
					bi::localcmd (QS ("exec mgactivation_after.cfg\n"));
				}
			}
		}
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
