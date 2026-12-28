// vr_mg3_shub_test.cpp -- the game code of QuakeC's vr_mg3_shub_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3_shub.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "gview/vr_mg3_shub_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int origin_z = 12;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_ST_Total = 9277;
constexpr int MG3_ST_TargetUse = 9278;
constexpr int MG3_ST_Count = 9279;
constexpr int MG3_ST_Report = 9280;
constexpr int MG3_ST_Shub = 9281;
constexpr int MG3_ST_Wake = 9282;
constexpr int MG3_ST_KillChildren = 9283;
constexpr int MG3_ST_Attacks = 9284;
constexpr int MG3_ST_Mark = 9285;
constexpr int MG3_ST_Made = 9286;
constexpr int MG3_ST_MadeStr = 9287;
constexpr int MG3_ST_PhaseStep = 9288;
constexpr int MG3_ST_EndStep = 9289;
constexpr int MG3_ST_SZombies = 9290;
constexpr int MG3_ST_ZombieStep = 9291;
constexpr int MG3_ST_DummyStep = 9292;
constexpr int MG3_ShubTestFrame = 9293;
constexpr int oldnew_idle1 = 9098;
constexpr int spammer_think = 9241;
constexpr int oldnew_swipe = 9243;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_shub_test.qc:25
void MG3_ST_Total ()
{
	QCPP_FN (MG3_ST_Total);
	bi::sprintf (QS ("mg3shubtest: total %g/%g\n"), G->vr_test_pass, G->vr_test_fail);
	bi::dprint (Str (QI (F (OFS_RETURN))));
	G->mg3st_step = 0.0f;
}

// vr_mg3_shub_test.qc:30
void MG3_ST_TargetUse ()
{
	QCPP_FN (MG3_ST_TargetUse);
	G->mg3st_used = G->mg3st_used + 1.0f;
}

// vr_mg3_shub_test.qc:34
float MG3_ST_Count (Str xClass)
{
	QCPP_FN (MG3_ST_Count);
	float n = 0.0f;
	G->mg3st_n2 = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		if (E (e)->health > 0.0f)
		{
			G->mg3st_n2 = G->mg3st_n2 + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return n;
}

// vr_mg3_shub_test.qc:48
void MG3_ST_Report ()
{
	QCPP_FN (MG3_ST_Report);
	int m = bi::find (G->world, fld::classname, QS ("monster_oldone_new")).ofs ();
	float t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	F (OFS_RETURN) = qc::MG3_Shub_Available ();
	bi::dprint (
	    bi::sprintf (QS ("mg3shubtest: report map %s campaign %g skill %g data %g\n"), G->mapname, t0, G->skill, F (OFS_RETURN)));
	bi::dprint (bi::sprintf (QS ("mg3shubtest: shub %g phase %g health %g/%g immune %g free %g at %v\n"),
	                         float (m != G->world.ofs ()),
	                         E (m)->mg3_shub_phase,
	                         E (m)->health,
	                         E (m)->max_health,
	                         E (m)->mg3_shub_immune,
	                         E (m)->mg3_shub_free,
	                         E (m)->origin));
	float spawns = qc::MG3_ST_Count (QS ("info_szombie_spawn"));
	float pillars = qc::MG3_ST_Count (QS ("func_breakable"));
	float zombies = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("monster_zombie")).ofs ();
	while (frame.turn () && e)
	{
		if (qc::MG3_SZombie_Is (Ent (e)) != 0.0f)
		{
			zombies = zombies + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("monster_zombie")).ofs ();
	}
	float kids = qc::MG3_ST_Count (QS ("oldnew_child"));
	float eyes = qc::MG3_ST_Count (QS ("oldnew_eye"));
	bi::dprint (
	    bi::sprintf (QS ("mg3shubtest: szombie spawns %g, pillars %g, shub zombies %g, children %g, seekers %g; monsters %g/%g\n"),
	                 spawns,
	                 pillars,
	                 zombies,
	                 kids,
	                 eyes,
	                 G->killed_monsters,
	                 G->total_monsters));
	int sunk = QS ("").id ();
	e = bi::find (G->world, fld::classname, QS ("func_breakable")).ofs ();
	while (frame.turn () && e)
	{
		bi::sprintf (QS (" %g"), 0.0f - E (e)->origin.z);
		sunk = bi::strcat (Str (sunk), Str (QI (F (OFS_RETURN)))).id ();
		e = bi::find (Ent (e), fld::classname, QS ("func_breakable")).ofs ();
	}
	if (pillars != 0.0f)
	{
		bi::dprint (bi::sprintf (QS ("mg3shubtest: pillars sunk by:%s\n"), sunk));
	}
}

// vr_mg3_shub_test.qc:70
Ent MG3_ST_Shub (Ent p)
{
	QCPP_FN (MG3_ST_Shub);
	int m = bi::find (G->world, fld::classname, QS ("monster_oldone_new")).ofs ();
	if (m)
	{
		int dest = bi::find (G->world, fld::targetname, QS ("tele1")).ofs ();
		if (dest)
		{
			bi::setorigin (p, E (dest)->origin);
			p.set (&qfields::angles, E (dest)->angles);
			p.set (&qfields::fixangle, 1.0f);
		}
		return Ent (m);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	return qc::VR_Test_Spawn (p, 60.0f, E (p)->origin + (G->v_forward * 450.0f), -1.0f);
}

// vr_mg3_shub_test.qc:89
void MG3_ST_Wake (Ent e, Ent p)
{
	QCPP_FN (MG3_ST_Wake);
	const SelfScope selfScope (e);
	game::self ().set (&qfields::enemy, p);
	qc::FoundTarget (game::self ());
}

// vr_mg3_shub_test.qc:99
float MG3_ST_KillChildren (Ent p, float spend)
{
	QCPP_FN (MG3_ST_KillChildren);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("oldnew_child")).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, QS ("oldnew_child")).ofs ();
		if (E (e)->takedamage && (E (e)->health > 0.0f))
		{
			if (spend != 0.0f)
			{
				Ent (e).set (&qfields::count, 72.0f);
				spend = 0.0f;
			}
			else
			{
				qc::T_Damage (Ent (e), p, p, 500.0f);
				n = n + 1.0f;
			}
		}
		e = nx;
	}
	e = bi::find (G->world, fld::classname, QS ("oldnew_eye")).ofs ();
	while (frame.turn () && e)
	{
		int nx2 = bi::find (Ent (e), fld::classname, QS ("oldnew_eye")).ofs ();
		qc::T_Damage (Ent (e), p, p, 500.0f);
		n = n + 1.0f;
		e = nx2;
	}
	return n;
}

// vr_mg3_shub_test.qc:125
void MG3_ST_Attacks (Ent self, float phase, float n)
{
	const FnFrame frame (fnum::MG3_ST_Attacks);
	self.set (&qfields::mg3_shub_phase, phase);
	self.set (&qfields::count, 0.0f);
	while (frame.turn () && (n > 0.0f))
	{
		self.set (&qfields::cnt, 0.0f);
		qc::oldnew_attack (self);
		n = n + -1.0f;
	}
}

// vr_mg3_shub_test.qc:137
void MG3_ST_Mark ()
{
	QCPP_FN (MG3_ST_Mark);
	// void() MG3_ST_Mark = { mg3st_c1 = mg3_shub_spammers; mg3st_c2 = mg3_shub_swipers; mg3st_c3 = mg3_shub_vortices; mg3st_c4 = mg3_shub_blasters; mg3st_c5 = mg3_shu
	G->mg3st_c1 = G->mg3_shub_spammers;
	G->mg3st_c2 = G->mg3_shub_swipers;
	G->mg3st_c3 = G->mg3_shub_vortices;
	G->mg3st_c4 = G->mg3_shub_blasters;
	G->mg3st_c5 = G->mg3_shub_eyes;
}

// vr_mg3_shub_test.qc:139
float MG3_ST_Made (float a, float b, float c, float d, float e)
{
	QCPP_FN (MG3_ST_Made);
	return ((G->mg3_shub_spammers - G->mg3st_c1) == a) && ((G->mg3_shub_swipers - G->mg3st_c2) == b) &&
	       ((G->mg3_shub_vortices - G->mg3st_c3) == c) && ((G->mg3_shub_blasters - G->mg3st_c4) == d) &&
	       ((G->mg3_shub_eyes - G->mg3st_c5) == e);
}

// vr_mg3_shub_test.qc:144
Str MG3_ST_MadeStr ()
{
	QCPP_FN (MG3_ST_MadeStr);
	return bi::sprintf (QS ("spammers %g swipers %g vortices %g blasters %g seekers %g"),
	                    G->mg3_shub_spammers - G->mg3st_c1,
	                    G->mg3_shub_swipers - G->mg3st_c2,
	                    G->mg3_shub_vortices - G->mg3st_c3,
	                    G->mg3_shub_blasters - G->mg3st_c4,
	                    G->mg3_shub_eyes - G->mg3st_c5);
}

// vr_mg3_shub_test.qc:150
void MG3_ST_PhaseStep ()
{
	QCPP_FN (MG3_ST_PhaseStep);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int m = G->mg3st_m.ofs ();
	int oldself = G->self.ofs ();
	if (G->mg3st_step == 1.0f)
	{
		qc::VR_Test_Begin (QS ("mg3shubtest"));
		QSETF (p, fld::flags, 412034, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		G->mg3st_t = G->total_monsters;
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		t0 = QCPP_SEQ (E (m)->classname, QS ("monster_oldone_new")) && QCPP_SEQ (E (m)->model, QS ("progs/oldone.mdl")) &&
		     (E (m)->health == 12000.0f) && (E (m)->max_health == 12000.0f) && (E (m)->mg3_shub_phase == 0.0f) &&
		     (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		bi::sprintf (QS ("Shub: her model, 12000 health, the prelude (%s %s %g, free %g)"),
		             E (m)->classname.bits (),
		             E (m)->model.bits (),
		             E (m)->health,
		             E (m)->mg3_shub_free);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_Grapple_MonsterMass (Ent (m)) == 10000.0f;
		F (OFS_RETURN) = qc::VR_Grapple_MonsterMass (Ent (m));
		bi::sprintf (QS ("10000 kg to the grapple (%g)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int t = bi::find (G->world, fld::targetname, QS ("mg3st_target")).ofs ();
		if (!t)
		{
			t = bi::spawn ().ofs ();
			Ent (t).set (&qfields::targetname, QS ("mg3st_target"));
			Ent (t).set (&qfields::use, game::Fn (fnum::MG3_ST_TargetUse));
		}
		Ent (m).set (&qfields::wave1, QS ("mg3st_target"));
		Ent (m).set (&qfields::wave2, QS ("mg3st_target"));
		G->mg3st_used = 0.0f;
		qc::MG3_ST_Wake (Ent (m), Ent (p));
		G->mg3st_step = 2.0f;
		G->mg3st_next = G->time + 0.300000012f;
		return;
	}
	if (G->mg3st_step == 2.0f)
	{
		qc::VR_Test_Check (float ((E (m)->enemy.ofs () == p) && (E (m)->think != game::Fn (fnum::oldnew_idle1))),
		                   QS ("awake: facing you"));
		glm::vec3 o = E (m)->origin;
		qc::VR_Push (Ent (m), glm::vec3 (1.0f, 0.0f, 0.0f), 700.0f, 200.0f);
		qc::VR_Test_Check (float (qveq (E (m)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) && qveq (E (m)->origin, o)),
		                   QS ("no shove moves her"));
		G->mg3st_n = G->mg3_shub_eyes;
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 10.0f);
		t0 = (E (m)->mg3_shub_phase == 1.0f) && E (m)->mg3_shub_immune && (E (m)->health == 11990.0f);
		bi::sprintf (QS ("her first wound: phase 1, thrashing, immune (phase %g health %g)"),
		             E (m)->mg3_shub_phase,
		             E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 100.0f);
		t0 = E (m)->health == 11990.0f;
		bi::sprintf (QS ("immune: no damage while she thrashes (%g)"), E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = 3.0f;
		G->mg3st_next = G->time + 1.70000005f;
		return;
	}
	if ((G->mg3st_step >= 3.0f) && (G->mg3st_step <= 5.0f))
	{
		float want = G->mg3st_step - 1.0f;
		float hp = E (m)->health;
		qc::VR_Test_Check (float (!E (m)->mg3_shub_immune), QS ("the thrash over: not immune"));
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 3000.0f);
		t0 = (E (m)->mg3_shub_phase == want) && E (m)->mg3_shub_immune && (E (m)->health == (hp - 3000.0f));
		bi::sprintf (QS ("under %g/4 of her health: phase %g (%g, health %g)"),
		             QI (5.0f - want),
		             want,
		             E (m)->mg3_shub_phase,
		             E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (want == 2.0f)
		{
			qc::VR_Test_Check (float ((G->mg3_shub_eyes == (G->mg3st_n + 1.0f)) &&
			                          (bi::find (G->world, fld::classname, QS ("oldnew_eye")).ofs () != G->world.ofs ())),
			                   QS ("phase 2: a seeker eye"));
		}
		t0 = G->mg3st_used == (want - 1.0f);
		bi::sprintf (QS ("her waves fired: %g (wave1 at 2, wave2 at 3 and 4)"), G->mg3st_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.70000005f;
		return;
	}
	if (G->mg3st_step == 6.0f)
	{
		G->mg3st_t = G->total_monsters;
		G->self = Ent (m);
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 1.0f, 2.0f);
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (QS ("phase 1: a spammer, a swiper (%s)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 2.0f, 3.0f);
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (QS ("phase 2: a vortex, a swiper, a spammer (%s)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 3.0f, 4.0f);
		t0 = qc::MG3_ST_Made (0.0f, 3.0f, 0.0f, 1.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (QS ("phase 3: blasters, three swipers (%s)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 4.0f, 4.0f);
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (QS ("phase 4: a spammer, a seeker, a swiper, blasters (%s)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_n = qc::MG3_ST_Count (QS ("oldnew_chunks"));
		game::self ().set (&qfields::cnt, 1.0f);
		qc::oldnew_attack (game::self ());
		F (OFS_RETURN) = qc::MG3_ST_Count (QS ("oldnew_chunks"));
		qc::VR_Test_Check (float ((F (OFS_RETURN) == (G->mg3st_n + 1.0f)) && (E (G->self)->cnt == 2.0f)),
		                   QS ("a volley of diamonds between"));
		qc::MG3_ST_Mark ();
		game::self ().set (&qfields::mg3_shub_immune, 1.0f);
		game::self ().set (&qfields::cnt, 0.0f);
		qc::oldnew_attack (game::self ());
		t0 = qc::MG3_ST_Made (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		int t1 = QI ((t0 != 0.0f) && (E (G->self)->cnt == 0.0f));
		qc::VR_Test_Check (float (t0 && QF (t1)), QS ("none while immune"));
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		G->mg3st_n = G->mg3_shub_autogun;
		float c = 1.0f;
		float expect = 0.0f;
		while (frame.turn () && (c <= 5.0f))
		{
			qc::oldnew_autogun_check (1.0f, 0.0500000007f * c, c);
			t0 = G->skill > 0.0f;
			if (QI (t0))
			{
				t1 = QI (c <= (E (G->self)->mg3_shub_phase + 2.0f));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (c <= (G->skill + 1.0f));
			}
			if (t0 && QF (t1))
			{
				expect = expect + 1.0f;
			}
			c = c + 1.0f;
		}
		t0 = (G->mg3_shub_autogun - G->mg3st_n) == expect;
		bi::sprintf (QS ("her autoguns at skill %g: %g of 5 (%g)"), G->skill, expect, G->mg3_shub_autogun - G->mg3st_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->total_monsters == (G->mg3st_t + 5.0f);
		bi::sprintf (QS ("her eyes counted as they appear: %g (5)"), QI (G->total_monsters - G->mg3st_t));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_k = G->killed_monsters;
		G->mg3st_n = qc::MG3_ST_KillChildren (Ent (p), 0.0f);
		t0 = (G->mg3st_n == 7.0f) && ((G->killed_monsters - G->mg3st_k) == 5.0f);
		bi::sprintf (QS ("killed: 5 eyes and 2 seekers (%g), the eyes counted dead (%g)"),
		             G->mg3st_n,
		             G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = Ent (oldself);
		// (once their telefrag triggers are gone: 0.2 s)
		G->mg3st_step = 9.0f;
		G->mg3st_next = G->time + 0.5f;
		return;
	}
	if (G->mg3st_step == 9.0f)
	{
		G->self = Ent (m);
		qc::spawn_blaster (game::self ());
		G->self = Ent (oldself);
		G->mg3st_n2 = G->mg3_shub_blasts;
		G->mg3st_step = 7.0f;
		G->mg3st_next = G->time + 3.0f;
		return;
	}
	if (G->mg3st_step == 7.0f)
	{
		float spammers = 0.0f;
		float swipers = 0.0f;
		int e = bi::find (G->world, fld::classname, QS ("oldnew_child")).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->think == game::Fn (fnum::spammer_think))
			{
				spammers = spammers + 1.0f;
			}
			if (E (e)->think == game::Fn (fnum::oldnew_swipe))
			{
				swipers = swipers + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("oldnew_child")).ofs ();
		}
		t0 = (spammers == 0.0f) && (swipers == 0.0f);
		bi::sprintf (QS ("spammers and swipers done and gone (%g, %g)"), spammers, swipers);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->mg3_shub_spam >= 39.0f;
		bi::sprintf (QS ("the spammers' plasma: 13 each (%g)"), G->mg3_shub_spam);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->mg3_shub_blasts > G->mg3st_n2;
		bi::sprintf (QS ("the eyes spiral spheres at you (%g)"), G->mg3_shub_blasts - G->mg3st_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_k = G->killed_monsters;
		G->mg3st_n = qc::MG3_ST_KillChildren (Ent (p), 1.0f);
		G->mg3st_step = 8.0f;
		G->mg3st_next = G->time + 1.5f;
		return;
	}
	if (G->mg3st_step == 8.0f)
	{
		F (OFS_RETURN) = qc::MG3_ST_Count (QS ("oldnew_child"));
		t0 = F (OFS_RETURN);
		float left = t0 + qc::MG3_ST_Count (QS ("oldnew_eye"));
		t0 = left == 0.0f;
		bi::sprintf (QS ("every child dead: %g killed, the other eye spent its shots; %g left"), G->mg3st_n, left);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->killed_monsters - G->mg3st_k) == 2.0f;
		bi::sprintf (QS ("the blasters counted dead: %g (2)"), G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float inflight = qc::MG3_ST_Count (QS ("spam"));
		t0 = (((G->mg3_shub_spamblasts + G->mg3_shub_spamhits) + inflight) == G->mg3_shub_spam) &&
		     (G->mg3_shub_spamblasts > 0.0f);
		bi::sprintf (QS ("the plasma: %g fired, %g blown up where they landed, %g on something alive, %g still about"),
		             G->mg3_shub_spam,
		             G->mg3_shub_spamblasts,
		             G->mg3_shub_spamhits,
		             inflight);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:288
void MG3_ST_EndStep ()
{
	QCPP_FN (MG3_ST_EndStep);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int m = G->mg3st_m.ofs ();
	if (G->mg3st_step == 20.0f)
	{
		qc::VR_Test_Begin (QS ("mg3shubtest"));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		qc::MG3_ST_Wake (Ent (m), Ent (p));
		{
			const SelfScope selfScope {Ent (m)};
			qc::spawn_blaster (game::self ());
			qc::spawn_eye (game::self ());
			qc::MG3_SZombie_Raise ();
			qc::MG3_SZombie_Raise ();
		}
		Ent (m).set (&qfields::mg3_shub_phase, 4.0f);
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		Ent (m).set (&qfields::health, 100.0f);
		G->mg3st_k = G->killed_monsters;
		G->mg3st_n = G->mg3_shub_gibs;
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 200.0f);
		t0 = (E (m)->takedamage == qk::DAMAGE_NO) && E (m)->mg3_shub_immune && (G->killed_monsters == (G->mg3st_k + 1.0f));
		bi::sprintf (QS ("killed: counted, immune, dying (%g)"), G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (bi::find (G->world, fld::classname, QS ("oldnew_zombie_cleaner")).ofs () !=
		                          G->world.ofs ()),
		                   QS ("her zombies' cleaner set"));
		G->mg3st_step = 21.0f;
		G->mg3st_next = G->time + 1.0f;
		return;
	}
	if (G->mg3st_step == 21.0f)
	{
		qc::VR_Test_Check (float ((qc::MG3_ST_Count (QS ("oldnew_child")) == 0.0f) &&
		                          (qc::MG3_ST_Count (QS ("oldnew_eye")) == 0.0f)),
		                   QS ("her children gone"));
		qc::VR_Test_Check (float (QCPP_SEQ (E (m)->classname, QS ("monster_oldone_new")) &&
		                          (G->intermission_running == 0.0f)),
		                   QS ("still thrashing"));
		G->mg3st_step = 22.0f;
		G->mg3st_next = G->time + 5.0f;
		return;
	}
	if (G->mg3st_step == 22.0f)
	{
		float up = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < 100.0f))
		{
			glm::vec3 v = qc::MG3_Shub_SphereDir (i);
			if (v.z > 0.0f)
			{
				up = up + 1.0f;
			}
			i = i + 1.0f;
		}
		qc::VR_Test_Check (float ((E (m)->modelindex == 0.0f) && !E (m)->takedamage), QS ("burst: gone"));
		t0 = (G->mg3_shub_gibs - G->mg3st_n) == up;
		bi::sprintf (QS ("her gibs: %g (%g)"), G->mg3_shub_gibs - G->mg3st_n, up);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float zs = 0.0f;
		int z = bi::find (G->world, fld::classname, QS ("monster_zombie")).ofs ();
		while (frame.turn () && z)
		{
			if (qc::MG3_SZombie_Is (Ent (z)) != 0.0f)
			{
				zs = zs + 1.0f;
			}
			z = bi::find (Ent (z), fld::classname, QS ("monster_zombie")).ofs ();
		}
		t0 = zs == 0.0f;
		bi::sprintf (QS ("her zombies gibbed by her cleaner: %g left"), zs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (!bi::find (G->world, fld::classname, QS ("oldnew_zombie_cleaner")).ofs ()),
		                   Str::engine ("her zombies' cleaner gone, its work done"));
		{
			// One of her shots against a door (a brush model without health).
			const Ent door = bi::spawn (), shot = bi::spawn ();
			door.set (&qfields::solid, 4.0f); // SOLID_BSP
			const SelfScope selfScope (shot);
			const Ent other0 = G->other;
			G->other = door;
			qc::oldnew_spam_touch ();
			G->other = other0;
			qc::VR_Test_Check (float (shot.ed ()->free), Str::engine ("her shot stopped by a door is gone"));
			bi::remove (door);
		}
		if (E (m)->mg3_shub_free != 0.0f)
		{
			qc::VR_Test_Check (float (G->intermission_running == 0.0f), QS ("a free Shub ends nothing"));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
			qc::MG3_ST_Total ();
			return;
		}
		t0 = (G->intermission_running == 1.0f) && QCPP_SEQ (G->nextmap, QS ("start")) &&
		     QCPP_SEQ (G->MG_intermissiontext, QS ("$map_dopa_endtext_final"));
		bi::sprintf (QS ("the ending: intermission %g, next map %s, text %s"),
		             G->intermission_running,
		             G->nextmap,
		             G->MG_intermissiontext);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = 23.0f;
		G->mg3st_next = G->time + 2.5f;
		return;
	}
	if ((G->mg3st_step == 23.0f) || (G->mg3st_step == 24.0f))
	{
		{
			const SelfScope selfScope2 {Ent (p)};
			qc::ExitIntermission ();
		}
		if (G->mg3st_step == 23.0f)
		{
			t0 = (G->intermission_running == 2.0f) && QCPP_SEQ (G->MG_intermissiontext, QS (""));
			bi::sprintf (QS ("a press: the final text (stage %g)"), G->intermission_running);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			G->mg3st_step = 24.0f;
			G->mg3st_next = G->time + 1.5f;
			return;
		}
		t0 = G->intermission_running == 3.0f;
		bi::sprintf (QS ("another: the credits (stage %g; disconnect, menu_credits queued)"), G->intermission_running);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:365
float MG3_ST_SZombies (float alive)
{
	QCPP_FN (MG3_ST_SZombies);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("monster_zombie")).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->mg3_szombie && (!alive || E (e)->health > 0.0f))
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("monster_zombie")).ofs ();
	}
	return n;
}

// vr_mg3_shub_test.qc:374
void MG3_ST_ZombieStep ()
{
	QCPP_FN (MG3_ST_ZombieStep);
	float t0;
	int t1;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	int m = G->mg3st_m.ofs ();
	int oldself = G->self.ofs ();
	if (G->mg3st_step == 50.0f)
	{
		qc::VR_Test_Begin (QS ("mg3shubtest"));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		float spawns = 0.0f;
		float rested = 0.0f;
		int e = bi::find (G->world, fld::classname, QS ("info_szombie_spawn")).ofs ();
		while (frame.turn () && e)
		{
			spawns = spawns + 1.0f;
			if (E (e)->wait == -1.0f)
			{
				rested = rested + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("info_szombie_spawn")).ofs ();
		}
		t0 = (spawns == 36.0f) && float (rested == 36.0f);
		bi::sprintf (QS ("boss2's 36 shub zombie spawns, unused (%g, %g)"), spawns, rested);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float pillars = 0.0f;
		float good = 0.0f;
		e = bi::find (G->world, fld::classname, QS ("func_breakable")).ofs ();
		while (frame.turn () && e)
		{
			pillars = pillars + 1.0f;
			if ((E (e)->solid == qk::SOLID_BSP) && (E (e)->movetype == qk::MOVETYPE_PUSH) &&
			    (E (e)->health == 10000.0f) && E (e)->takedamage)
			{
				good = good + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("func_breakable")).ofs ();
		}
		t1 = QI (good == 8.0f);
		t0 = (pillars == 8.0f) && QF (t1);
		bi::sprintf (QS ("its 8 pillars, solid pushers of 10000 (%g, %g)"), pillars, good);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_t = G->total_monsters;
		G->self = Ent (m);
		qc::MG3_SZombie_Raise ();
		G->self = Ent (oldself);
		int z = bi::find (G->world, fld::classname, QS ("monster_zombie")).ofs ();
		while (frame.turn ())
		{
			if (z)
			{
				t0 = !E (z)->mg3_szombie;
			}
			t0 = QF (z) && t0;
			if (!QI (t0))
				break;
			z = bi::find (Ent (z), fld::classname, QS ("monster_zombie")).ofs ();
		}
		G->mg3st_z = Ent (z);
		e = bi::find (G->world, fld::classname, QS ("info_szombie_spawn")).ofs ();
		float at = 0.0f;
		while (frame.turn () && e)
		{
			t0 = qveq (E (e)->origin, E (z)->origin);
			if (QI (t0))
			{
				t1 = QI (E (e)->wait > G->time);
			}
			if (t0 && QF (t1))
			{
				at = 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("info_szombie_spawn")).ofs ();
		}
		// VR_Test_Check(z && at && z.solid == SOLID_NOT && z.frame == MG3_ZOMBIE_PAINE12 + 1 && z.inpain == 2 && z.health == 60 &&
		t0 = QF (z) && at && (E (z)->solid == qk::SOLID_NOT) && (E (z)->frame == 174.0f) && (E (z)->inpain == 2.0f) &&
		     (E (z)->health == 60.0f) && (E (z)->enemy.ofs () == p) && (G->total_monsters == (G->mg3st_t + 1.0f)) &&
		     QCPP_SEQ (E (z)->model, QS ("progs/zombie.mdl"));
		bi::sprintf (QS ("a shub zombie raised: lying at a spawn point (resting now), 60, counted, after you (%v)"),
		             E (z)->origin);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (QCPP_SEQ (qc::VR_Decap_HeadModel (Ent (z)), QS ("progs/h_zombie.mdl"))),
		                   QS ("a zombie's head to lose"));
		float i = 0.0f;
		G->self = Ent (m);
		while (frame.turn () && (i < 40.0f))
		{
			qc::MG3_SZombie_Raise ();
			i = i + 1.0f;
		}
		G->self = Ent (oldself);
		G->mg3st_n = qc::MG3_ST_SZombies (1.0f);
		t0 = (G->mg3st_n == 33.0f) && (G->total_monsters == (G->mg3st_t + 33.0f));
		bi::sprintf (QS ("at most 33 alive (%g; counted %g)"), G->mg3st_n, G->total_monsters - G->mg3st_t);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int s1 = bi::spawn ().ofs ();
		Ent (s1).set (&qfields::owner, Ent (m));
		Ent (s1).set (&qfields::classname, QS ("spike"));
		QSETF (s1, fld::nextthink, 412958, G->time + 5.0f);
		G->self = Ent (s1);
		G->other = Ent (z);
		qc::sphere_mis_touch ();
		G->self = Ent (oldself);
		// (freed: nextthink -1)
		qc::VR_Test_Check (float ((E (z)->health == 60.0f) && (E (s1)->nextthink == -1.0f)),
		                   QS ("her sphere passes it (gone, no harm)"));
		G->self = Ent (z);
		t0 = QF (QCPP_ADDRESS (z, fld::enemy, 412973));
		QCPP_STOREP (QI (t0), p);
		bi::makevectors (E (z)->angles);
		qc::ZombieFireGrenade (game::self (), glm::vec3 (-10.0f, -22.0f, 30.0f));
		G->self = Ent (oldself);
		int g_ = bi::find (G->world, fld::classname, QS ("zgrenade")).ofs ();
		while (frame.turn ())
		{
			if (g_)
			{
				t0 = E (g_)->owner.ofs () != z;
			}
			t0 = QF (g_) && t0;
			if (!QI (t0))
				break;
			g_ = bi::find (Ent (g_), fld::classname, QS ("zgrenade")).ofs ();
		}
		float hp = E (m)->health;
		G->self = Ent (g_);
		G->other = Ent (m);
		t0 = E (g_)->touch.bits ();
		QCALLD (QI (t0));
		G->self = Ent (oldself);
		if (g_)
		{
			t0 = E (m)->health == hp;
		}
		t0 = QF (g_) && t0 && (E (g_)->nextthink == -1.0f);
		bi::sprintf (QS ("its flesh passes her (%g)"), E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = 51.0f;
		G->mg3st_next = G->time + 8.0f;
		return;
	}
	if (G->mg3st_step == 51.0f)
	{
		float up = 0.0f;
		int e2 = bi::find (G->world, fld::classname, QS ("monster_zombie")).ofs ();
		while (frame.turn () && e2)
		{
			if (E (e2)->mg3_szombie && (E (e2)->health > 0.0f) && (E (e2)->solid == qk::SOLID_SLIDEBOX))
			{
				up = up + 1.0f;
			}
			e2 = bi::find (Ent (e2), fld::classname, QS ("monster_zombie")).ofs ();
		}
		t0 = (up >= 1.0f) && (E (G->mg3st_z)->solid == qk::SOLID_SLIDEBOX);
		F (OFS_RETURN) = qc::MG3_ST_SZombies (1.0f);
		bi::sprintf (QS ("up 7 s later: %g of %g standing (the rest wait for room)"), up, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_k = G->killed_monsters;
		qc::T_Damage (G->mg3st_z, Ent (m), Ent (m), 100.0f);
		qc::VR_Test_Check (float ((E (G->mg3st_z)->health <= 0.0f) && (G->killed_monsters == (G->mg3st_k + 1.0f))),
		                   QS ("a 100 kills one, counted"));
		float n = 0.0f;
		e2 = bi::find (G->world, fld::classname, QS ("monster_zombie")).ofs ();
		while (frame.turn () && e2)
		{
			int nx = bi::find (Ent (e2), fld::classname, QS ("monster_zombie")).ofs ();
			if (qc::MG3_SZombie_Is (Ent (e2)) != 0.0f)
			{
				qc::T_Damage (Ent (e2), Ent (p), Ent (p), 200.0f);
				n = n + 1.0f;
			}
			e2 = nx;
		}
		t0 = (qc::MG3_ST_SZombies (1.0f) == 0.0f) && (G->killed_monsters == ((G->mg3st_k + 1.0f) + n));
		bi::sprintf (QS ("all %g more killed, counted"), n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_b = Ent (bi::find (G->world, fld::classname, QS ("func_breakable")).ofs ());
		while (frame.turn ())
		{
			if (G->mg3st_b)
			{
				t0 = QCPP_SNE (E (G->mg3st_b)->model, QS ("*52"));
			}
			t0 = G->mg3st_b.bits () && t0;
			if (!QI (t0))
				break;
			G->mg3st_b = Ent (bi::find (G->mg3st_b, fld::classname, QS ("func_breakable")).ofs ());
		}
		G->mg3st_z0 = E (G->mg3st_b)->origin.z;
		qc::T_Damage (G->mg3st_b, Ent (p), Ent (p), 10.0f);
		qc::VR_Test_Check (float ((E (G->mg3st_b)->health == 10000.0f) && (E (G->mg3st_b)->velocity.z == -20.0f)),
		                   QS ("a pillar hit: sinking, its health back"));
		G->mg3st_step = 52.0f;
		G->mg3st_next = G->time + 1.5f;
		return;
	}
	if (G->mg3st_step == 52.0f)
	{
		float d = G->mg3st_z0 - E (G->mg3st_b)->origin.z;
		t0 = (qbi::fabs (d - 20.0f) < 1.0f) && qveq (E (G->mg3st_b)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::sprintf (QS ("20 down, stopped (%g)"), d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int bl = bi::spawn ().ofs ();
		bi::setorigin (Ent (bl),
		               ((E (G->mg3st_b)->absmin + E (G->mg3st_b)->absmax) * 0.5f) + glm::vec3 (0.0f, -100.0f, 0.0f));
		QSETF (bl, fld::origin_z, 413172, 32.0f);
		qc::T_RadiusDamage (Ent (bl), Ent (bl), 100.0f, G->world);
		bi::remove (Ent (bl));
		qc::VR_Test_Check (float (E (G->mg3st_b)->velocity.z == -20.0f), QS ("a blast beside it sinks it"));
		bi::setorigin (Ent (p),
		               glm::vec3 (2840.0f, -496.0f, 0.0f) +
		                   (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (G->mg3st_b)->absmax.z + 26.0f)));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// (the floor beside it)
		bi::traceline (glm::vec3 (2700.0f, -496.0f, 64.0f), glm::vec3 (2700.0f, -496.0f, -64.0f), 1.0f, Ent (p));
		G->mg3st_floor = G->trace_endpos.z;
		G->mg3st_n = 0.0f;
		G->mg3st_step = 53.0f;
		G->mg3st_next = G->time + 0.5f;
		return;
	}
	if (G->mg3st_step == 53.0f)
	{
		qc::T_Damage (G->mg3st_b, Ent (p), Ent (p), 1.0f);
		G->mg3st_n = G->mg3st_n + 1.0f;
		if ((E (G->mg3st_b)->absmax.z > (G->mg3st_floor + 2.0f)) && (G->mg3st_n < 40.0f))
		{
			G->mg3st_next = G->time + 0.899999976f;
			return;
		}
		G->mg3st_step = 54.0f;
		G->mg3st_next = G->time + 3.0f;
		return;
	}
	if (G->mg3st_step == 54.0f)
	{
		float feet = E (p)->origin.z + E (p)->mins.z;
		float onground = (float)((int)E (p)->flags & (int)qk::FL_ONGROUND) != 0.0f;
		// VR_Test_Check(mg3st_b.absmax_z < mg3st_floor + 2 && feet >= mg3st_floor - 1 && pointcontents(p.origin) != CONTENT_SOLID &&
		t1 = QI (G->mg3st_floor + 2.0f);
		t0 = ((E (G->mg3st_b)->absmax.z < QF (t1)) && (feet >= (G->mg3st_floor - 1.0f)) &&
		      (bi::pointcontents (E (p)->origin) != qk::CONTENT_SOLID)) &&
		     onground;
		bi::sprintf (QS ("you rode it down %g hits, the floor took you as it sank on: its top %g, the floor %g, your feet %g, on the ground %g"),
		             G->mg3st_n,
		             E (G->mg3st_b)->absmax.z,
		             G->mg3st_floor,
		             feet,
		             onground);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:512
void MG3_ST_DummyStep ()
{
	QCPP_FN (MG3_ST_DummyStep);
	float t0;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if ((G->mg3st_step == 30.0f) || (G->mg3st_step == 33.0f))
	{
		if (G->mg3st_step == 30.0f)
		{
			qc::VR_Test_Begin (QS ("mg3shubtest"));
		}
		bi::cvar_set (QS ("vr_dummy_type"), Str (G->mg3st_step == 30.0f ? QS ("50").id () : QS ("51").id ()));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		int oldself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, QS ("vr_dummy"));
		bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 300.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		QSETF (G->self, fld::angles_y, 413301, E (p)->v_angle.y + 180.0f);
		qc::vr_dummy ();
		G->mg3st_d = G->self;
		G->self = Ent (oldself);
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.0f;
		return;
	}
	if ((G->mg3st_step == 31.0f) || (G->mg3st_step == 34.0f))
	{
		int want = G->mg3st_step == 31.0f ? QS ("progs/oldone.mdl").id () : QS ("owned/mg3/progs/teleporter_eye.mdl").id ();
		t0 = QCPP_SEQ (E (G->mg3st_d)->model, want) && ((G->mg3st_step != 31.0f) || E (G->mg3st_d)->mg3_shub_free);
		I (OFS_RETURN) = qc::VR_Dummy_Name (G->mg3st_d).id ();
		bi::sprintf (QS ("the dummy as %s (%s; free %g)"),
		             F (OFS_RETURN),
		             E (G->mg3st_d)->model.bits (),
		             E (G->mg3st_d)->mg3_shub_free);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (QS ("vr_dummy_test"), QS ("1"));
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 0.5f;
		if (G->mg3st_step == 32.0f)
		{
			bi::cvar_set (QS ("vr_dummy_test"), QS ("1"));
		}
		return;
	}
	if ((G->mg3st_step == 32.0f) || (G->mg3st_step == 35.0f))
	{
		qc::T_Damage (G->mg3st_d, Ent (p), Ent (p), 100000.0f);
		G->mg3st_step = G->mg3st_step + 10.0f;
		G->mg3st_next = G->time + 7.0f;
		return;
	}
	if ((G->mg3st_step == 42.0f) || (G->mg3st_step == 45.0f))
	{
		qc::VR_Test_Check (float (G->intermission_running == 0.0f), QS ("killed as its enemy, it ends nothing"));
		float stands = 0.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			if (qc::VR_IsDummy (Ent (e)) && !E (e)->vr_dummy_dead)
			{
				stands = stands + 1.0f;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		t0 = stands == 1.0f;
		bi::sprintf (QS ("a dummy stands again (%g)"), stands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->mg3st_step == 42.0f)
		{
			e = bi::nextent (G->world).ofs ();
			while (frame.turn () && e)
			{
				if (qc::VR_IsDummy (Ent (e)) != 0.0f)
				{
					bi::remove (Ent (e));
				}
				e = bi::nextent (Ent (e)).ofs ();
			}
			G->mg3st_step = 33.0f;
			G->mg3st_next = G->time + 0.5f;
			return;
		}
		bi::cvar_set (QS ("vr_dummy_type"), QS ("0"));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:568
void MG3_ShubTestFrame ()
{
	QCPP_FN (MG3_ShubTestFrame);
	if (G->mg3st_step && (G->time >= G->mg3st_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		if (G->mg3st_step < 20.0f)
		{
			qc::MG3_ST_PhaseStep ();
		}
		else if (G->mg3st_step < 30.0f)
		{
			qc::MG3_ST_EndStep ();
		}
		else if (G->mg3st_step < 50.0f)
		{
			qc::MG3_ST_DummyStep ();
		}
		else if (G->mg3st_step < 60.0f)
		{
			qc::MG3_ST_ZombieStep ();
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_shubtest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_mg3_shubtest"), QS ("0"));
	if (!QI (bi::find (G->world, fld::classname, QS ("player")).bits ()))
	{
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	if (request == 1.0f)
	{
		qc::MG3_ST_Report ();
	}
	else
	{
		if (!QI (qc::MG3_Shub_Available ()))
		{
			bi::dprint (QS ("mg3shubtest: the Dawn of the Machine data is not there (no Shub)\n"));
		}
		else
		{
			switch (qcpp_case (request))
			{
				case 2:
					G->mg3st_step = 1.0f;
					G->mg3st_next = G->time;
					break;
				case 4:
					G->mg3st_step = 20.0f;
					G->mg3st_next = G->time;
					break;
				case 3:
					if (QI (QCPP_SNE (G->mapname, QS ("boss2"))))
					{
						bi::dprint (QS ("mg3shubtest: Dawn of the Machine's boss2 needed\n"));
					}
					else
					{
						G->mg3st_step = 50.0f;
						G->mg3st_next = G->time;
					}
					break;
				case 5:
					G->mg3st_step = 30.0f;
					G->mg3st_next = G->time;
					break;
				default:
					bi::dprint (bi::sprintf (QS ("mg3shubtest: unknown request %g\n"), request));
					break;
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
