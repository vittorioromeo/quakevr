// vr_mg3_chthon_test.cpp -- the game code of QuakeC's vr_mg3_chthon_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_chthon_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int health = 48;
constexpr int target = 90;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_CT_Total = 9314;
constexpr int MG3_CT_Chthon = 9315;
constexpr int MG3_CT_CountClass = 9316;
constexpr int MG3_CT_CountWave = 9317;
constexpr int MG3_CT_W1 = 9318;
constexpr int MG3_CT_W2 = 9319;
constexpr int MG3_CT_W3 = 9320;
constexpr int MG3_CT_Tele = 9321;
constexpr int MG3_CT_Used = 9322;
constexpr int MG3_CT_Target = 9323;
constexpr int MG3_CT_Hit = 9324;
constexpr int MG3_CT_WaveReport = 9325;
constexpr int MG3_CT_Report = 9326;
constexpr int MG3_CT_Ready = 9327;
constexpr int MG3_CT_Fraction = 9328;
constexpr int MG3_CT_Zone = 9330;
constexpr int MG3_CT_AfterFit = 9331;
constexpr int MG3_CT_FightStep = 9332;
constexpr int MG3_CT_Spawn = 9333;
constexpr int MG3_CT_AnywhereStep = 9334;
constexpr int MG3_CT_MapStep = 9335;
constexpr int MG3_ChthonTestFrame = 9336;
constexpr int SUB_Null = 879;
constexpr int monster_use = 2451;
constexpr int boss_final_awake = 9060;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_chthon_test.qc:30
void MG3_CT_Total ()
{
	QCPP_FN (MG3_CT_Total);
	bi::dprint (bi::sprintf (QS ("mg3ctest: total %g/%g\n"), G->vr_test_pass, G->vr_test_fail));
	G->mg3ct_step = 0.0f;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p)
	{
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
	}
}

// vr_mg3_chthon_test.qc:39
Ent MG3_CT_Chthon ()
{
	QCPP_FN (MG3_CT_Chthon);
	float t0 = F (86366); // (read before written on a path: the VM's slot)
	int e = bi::find (G->world, fld::classname, QS ("monster_boss")).ofs ();
	while (frame.turn ())
	{
		if (e)
		{
			t0 = !E (e)->mg3_chthon;
		}
		t0 = QF (e) && t0;
		if (!QI (t0))
			break;
		e = bi::find (Ent (e), fld::classname, QS ("monster_boss")).ofs ();
	}
	return Ent (e);
}

// vr_mg3_chthon_test.qc:46
float MG3_CT_CountClass (Str xClass)
{
	QCPP_FN (MG3_CT_CountClass);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return n;
}

// vr_mg3_chthon_test.qc:55
float MG3_CT_CountWave (Str xPrefix)
{
	QCPP_FN (MG3_CT_CountWave);
	float t1 = F (86387); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	float len = bi::strlen (xPrefix);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = E (e)->movetype == qk::MOVETYPE_PUSH;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (bi::substring (E (e)->targetname, 0.0f, len).id (), xPrefix);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->state == qk::STATE_UP || E (e)->state == qk::STATE_TOP;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_mg3_chthon_test.qc:68
void MG3_CT_W1_ ()
{
	QCPP_FN (MG3_CT_W1);
	// void() MG3_CT_W1 = { mg3ct_w1++; };
	G->mg3ct_w1 = G->mg3ct_w1 + 1.0f;
}

// vr_mg3_chthon_test.qc:69
void MG3_CT_W2_ ()
{
	QCPP_FN (MG3_CT_W2);
	// void() MG3_CT_W2 = { mg3ct_w2++; };
	G->mg3ct_w2 = G->mg3ct_w2 + 1.0f;
}

// vr_mg3_chthon_test.qc:70
void MG3_CT_W3_ ()
{
	QCPP_FN (MG3_CT_W3);
	// void() MG3_CT_W3 = { mg3ct_w3++; };
	G->mg3ct_w3 = G->mg3ct_w3 + 1.0f;
}

// vr_mg3_chthon_test.qc:71
void MG3_CT_Tele ()
{
	QCPP_FN (MG3_CT_Tele);
	G->mg3ct_tele = G->mg3ct_tele + 1.0f;
}

// vr_mg3_chthon_test.qc:72
void MG3_CT_Used ()
{
	QCPP_FN (MG3_CT_Used);
	G->mg3ct_used = G->mg3ct_used + 1.0f;
}

// vr_mg3_chthon_test.qc:74
void MG3_CT_Target (Str xName, game::Fn xUse)
{
	QCPP_FN (MG3_CT_Target);
	int t = bi::find (G->world, fld::targetname, xName).ofs ();
	if (!t)
	{
		t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::classname, QS ("mg3ct_target"));
		Ent (t).set (&qfields::targetname, xName);
		Ent (t).set (&qfields::use, xUse);
	}
}

// vr_mg3_chthon_test.qc:81
void MG3_CT_Hit (Ent c, Ent p, float xDamage, float xLightning)
{
	QCPP_FN (MG3_CT_Hit);
	if (!QI (xLightning))
	{
		qc::T_Damage (c, p, p, xDamage);
		return;
	}
	float w1 = E (p)->weapon;
	float w2 = E (p)->weapon2;
	// p.weapon = p.weapon2 = WID_LIGHTNING;
	p.set (&qfields::weapon2, 11.0f);
	p.set (&qfields::weapon, 11.0f);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::T_Damage (c, p, p, xDamage);
	qc::VR_Hit_End ();
	p.set (&qfields::weapon, w1);
	p.set (&qfields::weapon2, w2);
}

// vr_mg3_chthon_test.qc:93
void MG3_CT_WaveReport (Str xPrefix)
{
	QCPP_FN (MG3_CT_WaveReport);
	float t1 = F (86387); // (read before written on a path: the VM's slot)
	float t0;
	float nAlive = 0.0f;
	float nWaiting = 0.0f;
	float nDead = 0.0f;
	float nRest = 0.0f;
	float len = bi::strlen (xPrefix);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (bi::substring (E (e)->targetname, 0.0f, len).id (), xPrefix))
		{
			if (E (e)->MG_deferred != 0.0f)
			{
				nWaiting = nWaiting + 1.0f;
			}
			else
			{
				t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
				t1 = (t0 != 0.0f) && (E (e)->health > 0.0f);
				if (t0 && t1)
				{
					nAlive = nAlive + 1.0f;
				}
				else if (E (e)->th_die)
				{
					nDead = nDead + 1.0f;
				}
				else
				{
					nRest = nRest + 1.0f;
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	float dTop = 0.0f;
	float dBottom = 0.0f;
	float dMoving = 0.0f;
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->movetype == qk::MOVETYPE_PUSH;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (bi::substring (E (e)->targetname, 0.0f, len).id (), xPrefix);
		}
		if (t0 && t1)
		{
			if (E (e)->state == qk::STATE_TOP)
			{
				dTop = dTop + 1.0f;
			}
			else if (E (e)->state == qk::STATE_BOTTOM)
			{
				dBottom = dBottom + 1.0f;
			}
			else
			{
				dMoving = dMoving + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (
	    bi::sprintf (QS ("mg3ctest: wave %s doors: %g open, %g shut, %g moving\n"), xPrefix, dTop, dBottom, dMoving));
	bi::dprint (
	    bi::sprintf (QS ("mg3ctest: wave %s: %g alive, %g waiting, %g dead, %g other\n"), xPrefix, nAlive, nWaiting, nDead, nRest));
}

// vr_mg3_chthon_test.qc:137
void MG3_CT_Report ()
{
	QCPP_FN (MG3_CT_Report);
	float t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	float t90 = qc::MG3_Chthon_Available ();
	bi::dprint (bi::sprintf (QS ("mg3ctest: report map %s campaign %g data %g skill %g serverflags %g\n"),
	                         G->mapname,
	                         t0,
	                         t90,
	                         G->skill,
	                         G->serverflags));
	int c = qc::MG3_CT_Chthon ().ofs ();
	if (c)
	{
		bi::dprint (bi::sprintf (QS ("mg3ctest: Chthon (%g) spawnflags %g health %g/%g phase %g fits %g immune %g\n"),
		                         E (c)->mg3_chthon,
		                         E (c)->spawnflags,
		                         E (c)->health,
		                         E (c)->max_health,
		                         E (c)->wait,
		                         E (c)->frags,
		                         E (c)->mg3_chthon_immune));
	}
	t0 = qc::MG3_CT_CountClass (QS ("info_boss_teleport_first"));
	float t1 = qc::MG3_CT_CountClass (QS ("info_boss_teleport_second"));
	float t2 = qc::MG3_CT_CountClass (QS ("info_boss_teleport_boss"));
	float t3 = qc::MG3_CT_CountClass (QS ("trigger_boss_teleport"));
	float t4 = qc::MG3_CT_CountClass (QS ("item_artifact_lavasuit"));
	bi::dprint (
	    bi::sprintf (QS ("mg3ctest: points first %g second %g boss %g; trigger_boss_teleport %g; lava suits %g; trigger_music %g\n"),
	                 t0,
	                 t1,
	                 t2,
	                 t3,
	                 t4,
	                 qc::MG3_CT_CountClass (QS ("trigger_music"))));
	if (QI (qc::MG3_CT_Chthon ().bits ()))
	{
		qc::MG3_CT_WaveReport (QS ("rein1"));
		qc::MG3_CT_WaveReport (QS ("lavaman3"));
		qc::MG3_CT_WaveReport (QS ("lavaman4"));
	}
}

// vr_mg3_chthon_test.qc:153
float MG3_CT_Ready (Ent c)
{
	QCPP_FN (MG3_CT_Ready);
	// c.think != SUB_Null && c.frame >= MG3_CT_WALK1;
	return (E (c)->health > 0.0f) && (E (c)->attack_finished <= G->time) && (E (c)->pain_finished <= G->time) &&
	       !E (c)->mg3_chthon_immune && (E (c)->think != game::Fn (fnum::SUB_Null)) && (E (c)->frame >= 17.0f);
}

// vr_mg3_chthon_test.qc:160
float MG3_CT_Fraction (float k)
{
	const FnFrame frame (fnum::MG3_CT_Fraction);
	if (k == 2.0f)
	{
		return 0.819999993f;
	}
	if (k == 3.0f)
	{
		return 0.649999976f;
	}
	if (k == 4.0f)
	{
		return 0.49000001f;
	}
	if (k == 5.0f)
	{
		return 0.319999993f;
	}
	return 0.150000006f;
}

// vr_mg3_chthon_test.qc:170
void MG3_CT_DriveFit (Ent c, Ent p)
{
	QCPP_ENTERF (9329);
	float t0;
	if (G->mg3ct_k == 1.0f)
	{
		float h = E (c)->health;
		qc::MG3_CT_Hit (c, p, 100.0f, 0.0f);
		t0 = h - E (c)->health;
		t0 = t0 ==
		     (80.0f *
		      (qc::MG3_Campaign () && (float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE) ? 0.800000012f : 1.0f));
		bi::sprintf (QS ("a plain blow of 100: %g (0.8)"), h - E (c)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		t0 = E (c)->max_health;
		QSETF (c, fld::health, 416431, (t0 * qc::MG3_CT_Fraction (G->mg3ct_k)) + 1.0f);
		qc::MG3_CT_Hit (c, p, 4.0f, 1.0f);
		// VR_Test_Check(c.frags == mg3ct_k && c.mg3_chthon_immune && c.frame >= MG3_CT_SHOCKA1,
	}
	t0 = ((E (c)->frags == G->mg3ct_k) && E (c)->mg3_chthon_immune) && E (c)->frame >= 80.0f;
	bi::sprintf (QS ("fit %g at %g of %g health: immune, his fit (frame %g)"),
	             G->mg3ct_k,
	             E (c)->health,
	             E (c)->max_health,
	             E (c)->frame);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float h2 = E (c)->health;
	qc::MG3_CT_Hit (c, p, 100.0f, 1.0f);
	qc::VR_Test_Check (float (E (c)->health == h2), QS ("nothing during it"));
	QCPP_LEAVE ();
	return;
}

// vr_mg3_chthon_test.qc:192
float MG3_CT_Zone (Ent c, glm::vec3 at)
{
	QCPP_FN (MG3_CT_Zone);
	glm::vec3 a = at + (G->v_forward * 300.0f);
	glm::vec3 b = at - (G->v_forward * 64.0f);
	float f = bi::hitmodel_segment (c, a, b, 0.0f, qk::HITCLASS_GUNS);
	if (f < 0.0f)
	{
		return -2.0f;
	}
	return qc::PositionalRegion (c, a + ((b - a) * f), b - a);
}

// vr_mg3_chthon_test.qc:201
void MG3_CT_AfterFit (Ent c, Ent p)
{
	QCPP_FN (MG3_CT_AfterFit);
	float k = G->mg3ct_k;
	float t0 = E (c)->wait == k;
	bi::sprintf (QS ("phase %g after fit %g"), E (c)->wait, k);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if (k == 1.0f)
	{
		float h = E (c)->health;
		qc::MG3_CT_Hit (c, p, 100.0f, 1.0f);
		float bn = qc::MG3_Campaign () && (float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE) ? 0.800000012f : 1.0f;
		t0 = (h - E (c)->health) == (100.0f * bn);
		bi::sprintf (QS ("the lightning gun's bolt of 100: %g (whole)"), h - E (c)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int lm = bi::spawn ().ofs ();
		Ent (lm).set (&qfields::classname, QS ("monster_lava_man"));
		h = E (c)->health;
		qc::T_Damage (c, Ent (lm), Ent (lm), 100.0f);
		bi::remove (Ent (lm));
		qc::VR_Test_Check (float (E (c)->health == h), QS ("nothing from a lava man"));
		t0 = G->mg3_chthon_spheres > G->mg3ct_sph;
		bi::sprintf (QS ("he throws fans of spheres (%g)"), G->mg3_chthon_spheres - G->mg3ct_sph);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (c)->angles.y);
		qc::PositionalHead (c);
		float zh = qc::MG3_CT_Zone (c,
		                            (E (c)->origin + (G->v_forward * G->xHeadForward)) +
		                                (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp));
		float zb = qc::MG3_CT_Zone (c, E (c)->origin + glm::vec3 (0.0f, 0.0f, 140.0f));
		t0 = (zh == 1.0f) && (zb == 0.0f);
		bi::sprintf (QS ("a shot at his head: zone %g; at his chest: %g (1 head, 0 body, 2 limbs)"), zh, zb);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	if ((k == 2.0f) && !G->mg3ct_map)
	{
		qc::VR_Test_Check (float ((G->mg3ct_w1 == 1.0f) && (G->mg3ct_w2 == 0.0f)), QS ("phase 2: wave1 sent"));
	}
	if (k == 3.0f)
	{
		if (!QI (G->mg3ct_map))
		{
			qc::VR_Test_Check (float ((G->mg3ct_tele == 1.0f) && (E (c)->think != game::Fn (fnum::SUB_Null)) &&
			                          !E (c)->mg3_chthon_immune),
			                   QS ("phase 3: his tele_target fired; no second arena here: he fights on"));
		}
	}
	if ((k == 4.0f) && (!G->mg3ct_map))
	{
		qc::VR_Test_Check (float (G->mg3ct_w2 == 1.0f), QS ("phase 4: wave2 sent"));
	}
	if (k == 5.0f)
	{
		if (!QI (G->mg3ct_map))
		{
			qc::VR_Test_Check (float (G->mg3ct_w3 == 1.0f), QS ("phase 5: wave3 sent"));
		}
		qc::VR_Test_Check (float ((bi::find (G->world, fld::classname, QS ("chthon_spiral")).ofs () != G->world.ofs ()) &&
		                          (G->mg3_chthon_spirals == 1.0f)),
		                   QS ("phase 5: the spiral"));
	}
}

// vr_mg3_chthon_test.qc:241
void MG3_CT_FightStep (Ent p)
{
	QCPP_FN (MG3_CT_FightStep);
	float t0;
	int c = G->mg3ct_c.ofs ();
	// waiting for him to be ready for fit mg3ct_k
	if (G->mg3ct_step == 10.0f)
	{
		if (QCPP_SNE (E (c)->classname, QS ("monster_boss")) || (E (c)->health <= 0.0f))
		{
			qc::VR_Test_Check (0.0f, QS ("he is gone"));
			qc::MG3_CT_Total ();
			return;
		}
		if (!QI (qc::MG3_CT_Ready (Ent (c))))
		{
			if ((G->time - G->mg3ct_waited) > 40.0f)
			{
				bi::sprintf (QS ("he was never ready for fit %g (think frozen %g, immune %g, frame %g)"),
				             G->mg3ct_k,
				             float (E (c)->think == game::Fn (fnum::SUB_Null)),
				             E (c)->mg3_chthon_immune,
				             E (c)->frame);
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				qc::MG3_CT_Total ();
				return;
			}
			G->mg3ct_next = G->time + 0.100000001f;
			return;
		}
		// (the map's wave doors before the fit whose phase opens them)
		if (G->mg3ct_map != 0.0f)
		{
			G->mg3ct_n = qc::MG3_CT_CountWave (
			    Str (G->mg3ct_k == 2.0f ? QS ("rein1").id ()
			                            : (G->mg3ct_k == 4.0f ? QS ("lavaman3").id () : QS ("lavaman4").id ())));
		}
		qc::MG3_CT_DriveFit (Ent (c), p);
		// (a fit: 1 s)
		G->mg3ct_step = 11.0f;
		G->mg3ct_next = G->time + 1.29999995f;
		return;
	}
	if (G->mg3ct_step == 11.0f)
	{
		qc::MG3_CT_AfterFit (Ent (c), p);
		if (G->mg3ct_map && (G->mg3ct_k == 2.0f))
		{
			G->mg3ct_step = 12.0f;
			G->mg3ct_next = G->time + 8.0f;
			return;
		}
		if (G->mg3ct_map && (G->mg3ct_k == 3.0f))
		{
			G->mg3ct_step = 13.0f;
			G->mg3ct_next = G->time;
			G->mg3ct_waited = G->time;
			return;
		}
		if (G->mg3ct_map && (G->mg3ct_k == 4.0f))
		{
			G->mg3ct_step = 15.0f;
			G->mg3ct_next = G->time + 3.0f;
			return;
		}
		if (G->mg3ct_map && (G->mg3ct_k == 5.0f))
		{
			G->mg3ct_step = 16.0f;
			G->mg3ct_next = G->time + 3.0f;
			return;
		}
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		return;
	}
	// the map's wave1: rein1's relays open its doors and its knights come (1 to 7 s on)
	if (G->mg3ct_step == 12.0f)
	{
		G->mg3ct_n2 = qc::MG3_CT_CountWave (QS ("rein1"));
		t0 = G->mg3ct_n2 > G->mg3ct_n;
		bi::sprintf (QS ("wave1: %g of rein1's doors open (%g before)"), G->mg3ct_n2, G->mg3ct_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		return;
	}
	// the map's phase 3: the players in the second arena, he sunk, frozen, immune
	if (G->mg3ct_step == 13.0f)
	{
		int pt = bi::find (G->world, fld::classname, QS ("info_boss_teleport_first")).ofs ();
		float near_ = 0.0f;
		while (frame.turn () && pt)
		{
			if (qbi::vlen (E (p)->origin - E (pt)->origin) < 64.0f)
			{
				near_ = 1.0f;
			}
			pt = bi::find (Ent (pt), fld::classname, QS ("info_boss_teleport_first")).ofs ();
		}
		bi::sprintf (QS ("phase 3: the player moved to a first point (%v)"), E (p)->origin);
		qc::VR_Test_Check (near_, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float ((E (c)->think == game::Fn (fnum::SUB_Null)) && E (c)->mg3_chthon_immune &&
		                          (E (c)->frame == 0.0f)),
		                   QS ("he sank and waits, immune"));
		qc::VR_Test_Check (float (G->mg3_chthon_fades == (G->mg3ct_fades + 1.0f)),
		                   QS ("the player's view faded in from black (comfort)"));
		G->mg3ct_step = 14.0f;
		G->mg3ct_next = G->time + 0.5f;
		G->mg3ct_waited = G->time;
		return;
	}
	// the countdown (the arena's trigger touched as the player lands) brings trigger_boss_teleport
	if (G->mg3ct_step == 14.0f)
	{
		int bp = bi::find (G->world, fld::classname, QS ("info_boss_teleport_boss")).ofs ();
		t0 = E (c)->think == game::Fn (fnum::SUB_Null);
		if (QI (t0))
		{
			if ((G->time - G->mg3ct_waited) > 30.0f)
			{
				qc::VR_Test_Check (0.0f, QS ("no trigger_boss_teleport in 30 s (the countdown)"));
				qc::MG3_CT_Total ();
				return;
			}
			G->mg3ct_next = G->time + 0.200000003f;
			return;
		}
		if (bp)
		{
			t0 = qbi::vlen (E (c)->origin - E (bp)->origin) < 1.0f;
		}
		t0 = QF (bp) && t0;
		bi::sprintf (QS ("%.1f s on: he rose at his point (%v)"), G->time - G->mg3ct_waited, E (c)->origin);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int pt2 = bi::find (G->world, fld::classname, QS ("info_boss_teleport_second")).ofs ();
		float near2 = 0.0f;
		while (frame.turn () && pt2)
		{
			if (qbi::vlen (E (p)->origin - E (pt2)->origin) < 96.0f)
			{
				near2 = 1.0f;
			}
			pt2 = bi::find (Ent (pt2), fld::classname, QS ("info_boss_teleport_second")).ofs ();
		}
		bi::sprintf (QS ("the player moved to a second point (%v)"), E (p)->origin);
		qc::VR_Test_Check (near2, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (G->mg3_chthon_fades == (G->mg3ct_fades + 2.0f)), QS ("faded in from black again"));
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		return;
	}
	// the map's waves 2 and 3
	if ((G->mg3ct_step == 15.0f) || (G->mg3ct_step == 16.0f))
	{
		int w = G->mg3ct_step == 15.0f ? QS ("lavaman3").id () : QS ("lavaman4").id ();
		G->mg3ct_n2 = qc::MG3_CT_CountWave (Str (w));
		t0 = G->mg3ct_n2 > G->mg3ct_n;
		bi::sprintf (QS ("wave%g: %g of %s's doors open (%g before)"), G->mg3ct_step - 13.0f, G->mg3ct_n2, w, G->mg3ct_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		return;
	}
	// the next fit, or the kill
	if (G->mg3ct_step == 18.0f)
	{
		if (G->mg3ct_k < 6.0f)
		{
			G->mg3ct_k = G->mg3ct_k + 1.0f;
			G->mg3ct_step = 10.0f;
			G->mg3ct_next = G->time;
			G->mg3ct_waited = G->time;
			return;
		}
		G->mg3ct_t = G->total_monsters;
		G->mg3ct_kills = G->killed_monsters;
		G->mg3ct_used = 0.0f;
		G->mg3ct_sph = G->mg3_chthon_spheres;
		G->mg3_chthon_gibs = 0.0f;
		Ent (c).set (&qfields::health, 10.0f);
		qc::MG3_CT_Hit (Ent (c), p, 50.0f, 1.0f);
		// VR_Test_Check(c.health <= 0 && killed_monsters == mg3ct_kills + 1 && c.frame >= MG3_CT_DEATH1 && c.frame <= MG3_CT_DEATH9,
		t0 = ((E (c)->health <= 0.0f) && (G->killed_monsters == (G->mg3ct_kills + 1.0f)) && (E (c)->frame >= 48.0f)) &&
		     E (c)->frame <= 56.0f;
		bi::sprintf (QS ("killed: counted once (%g/%g), sinking"), G->killed_monsters, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3ct_step = 20.0f;
		G->mg3ct_next = G->time + 1.5f;
		return;
	}
	// sunk (death 1..9 and 10: 1 s), the first ring (1 s)
	if (G->mg3ct_step == 20.0f)
	{
		I (OFS_RETURN) = qc::MG3_CT_Chthon ().ofs ();
		qc::VR_Test_Check (float (I (OFS_RETURN) == G->world.ofs ()), QS ("gone under the lava"));
		t0 = G->mg3_chthon_gibs == 49.0f;
		bi::sprintf (QS ("a shower of %g gibs"), G->mg3_chthon_gibs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->mg3_chthon_spheres - G->mg3ct_sph) == 72.0f && qc::MG3_CT_CountClass (QS ("chthon_circle")) == 3.0f;
		bi::sprintf (QS ("a ring of %g spheres, two more to come"), G->mg3_chthon_spheres - G->mg3ct_sph);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// (on the map his rings kill knights too)
		if (!QI (G->mg3ct_map))
		{
			qc::VR_Test_Check (float (G->killed_monsters == (G->mg3ct_kills + 1.0f)), QS ("counted once"));
		}
		if (!QI (G->mg3ct_map))
		{
			t0 = G->mg3ct_used == 1.0f;
			bi::sprintf (QS ("his target used by his death alone (every fit had): %g"), G->mg3ct_used);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		G->mg3ct_step = 21.0f;
		G->mg3ct_next = G->time + 8.0f;
		return;
	}
	// 9.5 s after his death
	if (G->mg3ct_step == 21.0f)
	{
		if (!QI (G->mg3ct_map))
		{
			qc::VR_Test_Check (float (!G->intermission_running && QCPP_SEQ (G->nextmap, G->mg3ct_nextmap)),
			                   QS ("the Debug spawner's: no ending"));
			G->mg3ct_used = 0.0f;
			int c2 = qc::MG3_CT_Spawn (p, 600.0f).ofs ();
			Ent (c2).set (&qfields::target, QS ("mg3ct_used"));
			G->mg3ct_c = Ent (c2);
			// (risen)
			G->mg3ct_step = 22.0f;
			G->mg3ct_next = G->time + 2.5f;
			return;
		}
		t0 = ((G->mg3_chthon_endings == 1.0f) && G->intermission_running) &&
		     QCPP_SEQ (G->MG_intermissiontext, QS ("$mg3_qc_boss_finale"));
		bi::sprintf (QS ("the ending: the finale text (intermission %g)"), G->intermission_running);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->mg3ct_bn != 0.0f)
		{
			// VR_Test_Check(nextmap == "map1" && serverflags == (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED | MG3_SF_BN_NEWGAME),
			t0 = QCPP_SEQ (G->nextmap, QS ("map1")) && (G->serverflags == 448.0f);
			bi::sprintf (QS ("Bloody Nightmare: its new game next (%s, serverflags %g)"), G->nextmap, G->serverflags);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = QCPP_SEQ (G->nextmap, QS ("start"));
			bi::sprintf (QS ("next: %s (the credits)"), G->nextmap);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::MG3_CT_Total ();
		return;
	}
	if (G->mg3ct_step == 22.0f)
	{
		G->mg3ct_c.set (&qfields::health, 10.0f);
		qc::MG3_CT_Hit (G->mg3ct_c, p, 50.0f, 1.0f);
		G->mg3ct_step = 23.0f;
		G->mg3ct_next = G->time + 1.5f;
		return;
	}
	if (G->mg3ct_step == 23.0f)
	{
		t0 = G->mg3ct_used == 5.0f;
		bi::sprintf (QS ("killed before any fit: his target used %g times"), G->mg3ct_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_CT_Total ();
		return;
	}
}

// vr_mg3_chthon_test.qc:390
Ent MG3_CT_Spawn (Ent p, float xDist)
{
	QCPP_FN (MG3_CT_Spawn);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	int m = qc::VR_Test_Spawn (p, 50.0f, E (p)->origin + (G->v_forward * xDist), -1.0f).ofs ();
	if (!m)
	{
		return Ent (m);
	}
	Ent (m).set (&qfields::wave1, QS ("mg3ct_w1"));
	Ent (m).set (&qfields::wave2, QS ("mg3ct_w2"));
	Ent (m).set (&qfields::wave3, QS ("mg3ct_w3"));
	Ent (m).set (&qfields::tele_target, QS ("mg3ct_tele"));
	return Ent (m);
}

// vr_mg3_chthon_test.qc:403
void MG3_CT_AnywhereStep (Ent p)
{
	QCPP_FN (MG3_CT_AnywhereStep);
	int c = G->mg3ct_c.ofs ();
	if (G->mg3ct_step == 1.0f)
	{
		// MG3_CT_Target("mg3ct_w1", MG3_CT_W1); MG3_CT_Target("mg3ct_w2", MG3_CT_W2);
		qc::MG3_CT_Target (QS ("mg3ct_w1"), game::Fn (G->MG3_CT_W1_));
		qc::MG3_CT_Target (QS ("mg3ct_w2"), game::Fn (G->MG3_CT_W2_));
		// MG3_CT_Target("mg3ct_w3", MG3_CT_W3); MG3_CT_Target("mg3ct_tele", MG3_CT_Tele);
		qc::MG3_CT_Target (QS ("mg3ct_w3"), game::Fn (G->MG3_CT_W3_));
		qc::MG3_CT_Target (QS ("mg3ct_tele"), game::Fn (fnum::MG3_CT_Tele));
		qc::MG3_CT_Target (QS ("mg3ct_used"), game::Fn (fnum::MG3_CT_Used));
		G->mg3ct_used = 0.0f;
		G->mg3ct_tele = 0.0f;
		G->mg3ct_w3 = 0.0f;
		G->mg3ct_w2 = 0.0f;
		G->mg3ct_w1 = 0.0f;
		G->mg3_chthon_spirals = 0.0f;
		G->mg3ct_nextmap = G->nextmap;
		G->mg3ct_t = G->total_monsters;
		c = qc::MG3_CT_Spawn (p, 600.0f).ofs ();
		Ent (c).set (&qfields::target, QS ("mg3ct_used"));
		G->mg3ct_c = Ent (c);
		// VR_Test_Check(c.classname == "monster_boss" && c.mg3_chthon == 2 && (c.spawnflags & MG3_CHTHON_KILLABLE),
		qc::VR_Test_Check (float (QCPP_SEQ (E (c)->classname, QS ("monster_boss")) && (E (c)->mg3_chthon == 2.0f) &&
		                          (float)((int)E (c)->spawnflags & 2)),
		                   QS ("the spawner's Chthon: killable, not the map's"));
		qc::VR_Test_Check (float (G->total_monsters == (G->mg3ct_t + 1.0f)), QS ("counted"));
		float t0 = qc::PositionalHead (Ent (c)) && (G->xHeadUp == 240.0f);
		float t1 = G->xHeadForward == 80.0f;
		qc::VR_Test_Check (float (t0 && t1 && QCPP_SEQ (qc::VR_Decap_HeadModel (Ent (c)), QS (""))),
		                   QS ("his head zone (80 forward, 240 up); no head to cut off"));
		qc::VR_Test_Check (float (qc::VR_Grapple_MonsterMass (Ent (c)) == 5000.0f), QS ("Chthon's grapple mass"));
		qc::VR_Test_Check (qc::VR_Dummy_Available (40.0f), QS ("training dummy 40"));
		G->mg3ct_step = 2.0f;
		G->mg3ct_next = G->time + 0.5f;
		return;
	}
	if (G->mg3ct_step == 2.0f)
	{
		// VR_Test_Check(c.use == monster_use && c.health == 12000 && c.frame < MG3_CT_WALK1 && c.enemy == p, "woken at you: rising, 12000 health");
		qc::VR_Test_Check (float ((E (c)->use == game::Fn (fnum::monster_use)) && (E (c)->health == 12000.0f) &&
		                          (E (c)->frame < 17.0f) && (E (c)->enemy == p)),
		                   QS ("woken at you: rising, 12000 health"));
		float h = E (c)->health;
		qc::MG3_CT_Hit (Ent (c), p, 100.0f, 1.0f);
		qc::VR_Test_Check (float (E (c)->health == h), QS ("nothing while he rises"));
		G->mg3ct_sph = G->mg3_chthon_spheres;
		G->mg3ct_k = 1.0f;
		G->mg3ct_step = 10.0f;
		G->mg3ct_next = G->time;
		G->mg3ct_waited = G->time;
		return;
	}
}

// vr_mg3_chthon_test.qc:441
void MG3_CT_MapStep (Ent p)
{
	QCPP_FN (MG3_CT_MapStep);
	float t1;
	int c = G->mg3ct_c.ofs ();
	float t0 = G->mg3ct_step == 30.0f;
	if (QI (t0))
	{
		c = qc::MG3_CT_Chthon ().ofs ();
		G->mg3ct_c = Ent (c);
		// VR_Test_Check(c && c.mg3_chthon == 1 && (c.spawnflags & MG3_CHTHON_KILLABLE) && c.use == boss_final_awake &&
		if (c)
		{
			t0 = E (c)->mg3_chthon == 1.0f;
		}
		qc::VR_Test_Check (float (QF (c) && t0 && (float)((int)E (c)->spawnflags & (int)qk::MG3_CHTHON_KILLABLE) &&
		                          (E (c)->use == game::Fn (fnum::boss_final_awake)) && QCPP_SEQ (E (c)->wave1, QS ("rein1")) &&
		                          QCPP_SEQ (E (c)->wave2, QS ("lavaman3")) && QCPP_SEQ (E (c)->wave3, QS ("lavaman4")) &&
		                          QCPP_SEQ (E (c)->tele_target, QS ("boss_tele1"))),
		                   QS ("the map's Chthon waits, killable, his waves and teleport target"));
		t0 = (qc::MG3_CT_CountClass (QS ("info_boss_teleport_first")) == 4.0f) &&
		     (qc::MG3_CT_CountClass (QS ("info_boss_teleport_second")) == 4.0f);
		if (QI (t0))
		{
			t1 = qc::MG3_CT_CountClass (QS ("info_boss_teleport_boss")) == 1.0f;
		}
		qc::VR_Test_Check (float (t0 && t1), QS ("4 + 4 + 1 teleport points"));
		int tb = bi::find (G->world, fld::classname, QS ("trigger_boss_teleport")).ofs ();
		if (tb)
		{
			t0 = (float)((int)E (tb)->spawnflags & (int)1.0f);
		}
		qc::VR_Test_Check (float (QF (tb) && t0 && QCPP_SEQ (E (tb)->targetname, QS ("tele"))),
		                   QS ("trigger_boss_teleport (BOSS) on the countdown's end"));
		// VR_Test_Check(MG3_CT_CountClass("item_artifact_lavasuit") > 0, sprintf("%g lava suits (of the map's 21 by skill)", MG3_CT_CountClass("item_artifact_lavasuit")))
		t0 = qc::MG3_CT_CountClass (QS ("item_artifact_lavasuit")) > 0.0f;
		F (OFS_RETURN) = qc::MG3_CT_CountClass (QS ("item_artifact_lavasuit"));
		bi::sprintf (QS ("%g lava suits (of the map's 21 by skill)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int trig = bi::find (G->world, fld::target, QS ("chthon_count")).ofs ();
		qc::VR_Test_Check (float (trig != G->world.ofs ()), QS ("the trigger that wakes him"));
		if (QCPP_ENOT (c) || QCPP_ENOT (trig))
		{
			qc::MG3_CT_Total ();
			return;
		}
		G->mg3ct_sph = G->mg3_chthon_spheres;
		G->mg3_chthon_spirals = 0.0f;
		// (the player walks into it)
		bi::setorigin (p, (E (trig)->absmin + E (trig)->absmax) * 0.5f);
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->mg3ct_step = 31.0f;
		G->mg3ct_next = G->time + 0.5f;
		return;
	}
	if (G->mg3ct_step == 31.0f)
	{
		t0 = (E (c)->use == game::Fn (fnum::monster_use)) && (E (c)->health == 12000.0f);
		if (QI (t0))
		{
			t1 = E (c)->enemy == p;
		}
		qc::VR_Test_Check (float (t0 && t1), QS ("the trigger woke him at you"));
		int m = bi::find (G->world, fld::classname, QS ("trigger_music")).ofs ();
		if (m)
		{
			t0 = E (m)->sounds == 12.0f;
		}
		t0 = QF (m) && t0;
		bi::sprintf (QS ("the music: track %g"), E (m)->sounds);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3ct_k = 1.0f;
		G->mg3ct_step = 10.0f;
		G->mg3ct_next = G->time;
		G->mg3ct_waited = G->time;
		return;
	}
}

// vr_mg3_chthon_test.qc:477
void MG3_ChthonTestFrame ()
{
	QCPP_FN (MG3_ChthonTestFrame);
	float ternary;
	if (G->mg3ct_step && (G->time >= G->mg3ct_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
		if (!p)
		{
			G->mg3ct_step = 0.0f;
		}
		else if (G->mg3ct_step < 10.0f)
		{
			qc::MG3_CT_AnywhereStep (Ent (p));
		}
		else if (G->mg3ct_step < 30.0f)
		{
			qc::MG3_CT_FightStep (Ent (p));
		}
		else
		{
			qc::MG3_CT_MapStep (Ent (p));
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_ctest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (QS ("vr_mg3_ctest"), QS ("0"));
	int pl = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (!pl)
	{
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	if (request == 1.0f)
	{
		qc::MG3_CT_Report ();
	}
	else
	{
		if ((request == 2.0f) || (request == 3.0f) || (request == 4.0f))
		{
			if (!QI (qc::MG3_Chthon_Available ()))
			{
				bi::dprint (QS ("mg3ctest: the Dawn of the Machine data is not there (no Chthon)\n"));
			}
			else
			{
				qc::VR_Test_Begin (QS ("mg3ctest"));
				G->mg3ct_map = request >= 3.0f;
				G->mg3ct_bn = request == 4.0f;
				if (G->mg3ct_bn != 0.0f)
				{
					G->serverflags = (float)((int)(float)((int)G->serverflags | (int)qk::MG3_SF_BN_ACTIVE) |
					                         (int)qk::MG3_SF_BN_DISCOVERED);
				}
				G->mg3ct_fades = G->mg3_chthon_fades;
				Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_GODMODE));
				if (G->mg3ct_map != 0.0f)
				{
					ternary = 30.0f;
				}
				else
				{
					ternary = 1.0f;
				}
				G->mg3ct_step = ternary;
				G->mg3ct_next = G->time;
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
