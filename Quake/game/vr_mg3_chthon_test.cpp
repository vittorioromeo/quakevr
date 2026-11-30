// vr_mg3_chthon_test.cpp -- the game code of QuakeC's vr_mg3_chthon_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int health = 48;
constexpr int target = 90;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int strlen = 60;
constexpr int nextent = 41;
constexpr int substring = 62;
constexpr int spawn = 13;
constexpr int hitmodel_segment = 210;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int cvar_set = 49;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_chthon_test.qc:30
void MG3_CT_Total ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Total, 4);
	float t0;
	int p;
	// dprint(sprintf("mg3ctest: total %g/%g\n", vr_test_pass, vr_test_fail));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63654, "mg3ctest: total %g/%g\n"), G->vr_test_pass, G->vr_test_fail));
	// mg3ct_step = 0;
	G->mg3ct_step = 0.0f;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p) p.flags = p.flags - (p.flags & FL_GODMODE);
	if (p)
	{
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
	}
	// };
}

// vr_mg3_chthon_test.qc:39
int MG3_CT_Chthon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Chthon, 4);
	float t0 = F(86366); // (read before written on a path: the VM's slot)
	int e;
	// entity e = find(world, classname, "monster_boss");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53517, "monster_boss"));
	// while(e && !e.mg3_chthon) e = find(e, classname, "monster_boss");
	for (;;)
	{
		frame.loop (1);
		if (e)
		{
			t0 = !E(e)->mg3_chthon;
		}
		t0 = QF(e) && t0;
		if (!QI(t0)) break;
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53517, "monster_boss"));
	}
	// return e;
	return e;
}

// vr_mg3_chthon_test.qc:46
float MG3_CT_CountClass (int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_CountClass, 5);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, xClass);
	e = QBUILTINI(qb::find, G->world, fld::classname, xClass);
	// while(e) { n++; e = find(e, classname, xClass); }
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		n = n + 1.0f;
		e = QBUILTINI(qb::find, e, fld::classname, xClass);
	}
	// return n;
	return n;
}

// vr_mg3_chthon_test.qc:55
float MG3_CT_CountWave (int xPrefix)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_CountWave, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float n, len, t0;
	int e;
	// float n = 0;
	n = 0.0f;
	// float len = strlen(xPrefix);
	len = QBUILTINF(qb::strlen, xPrefix);
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.movetype == MOVETYPE_PUSH && substring(e.targetname, 0, len) == xPrefix && (e.state == STATE_UP || e.state == STATE_TOP))
		t0 = E(e)->movetype == G->AID_PLASMA_;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(QBUILTINI(qb::substring, E(e)->targetname.bits (), 0.0f, len), xPrefix);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->state == G->VR_ATT_DAGGER_ || E(e)->state == G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return n;
	return n;
}

// vr_mg3_chthon_test.qc:68
void MG3_CT_W1_ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_W1, 2);
	// void() MG3_CT_W1 = { mg3ct_w1++; };
	G->mg3ct_w1 = G->mg3ct_w1 + 1.0f;
}

// vr_mg3_chthon_test.qc:69
void MG3_CT_W2_ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_W2, 2);
	// void() MG3_CT_W2 = { mg3ct_w2++; };
	G->mg3ct_w2 = G->mg3ct_w2 + 1.0f;
}

// vr_mg3_chthon_test.qc:70
void MG3_CT_W3_ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_W3, 2);
	// void() MG3_CT_W3 = { mg3ct_w3++; };
	G->mg3ct_w3 = G->mg3ct_w3 + 1.0f;
}

// vr_mg3_chthon_test.qc:71
void MG3_CT_Tele ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Tele, 2);
	// void() MG3_CT_Tele = { mg3ct_tele++; };
	G->mg3ct_tele = G->mg3ct_tele + 1.0f;
}

// vr_mg3_chthon_test.qc:72
void MG3_CT_Used ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Used, 2);
	// void() MG3_CT_Used = { mg3ct_used++; };
	G->mg3ct_used = G->mg3ct_used + 1.0f;
}

// vr_mg3_chthon_test.qc:74
void MG3_CT_Target (int xName, int xUse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Target, 4);
	int t;
	// entity t = find(world, targetname, xName);
	t = QBUILTINI(qb::find, G->world, fld::targetname, xName);
	// if(!t) { t = spawn(); t.classname = "mg3ct_target"; t.targetname = xName; t.use = xUse; }
	if (!t)
	{
		t = QBUILTINI(qb::spawn);
		Ent (t).set (&qfields::classname, game::Str (QSTR(63655, "mg3ct_target")));
		Ent (t).set (&qfields::targetname, game::Str (xName));
		Ent (t).set (&qfields::use, game::Fn (xUse));
	}
	// };
}

// vr_mg3_chthon_test.qc:81
void MG3_CT_Hit (int c, int p, float xDamage, float xLightning)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Hit, 1);
	float w1, w2;
	// if(!xLightning) { T_Damage(c, p, p, xDamage); return; }
	if (!QI(xLightning))
	{
		qc::T_Damage(c, p, p, xDamage);
		return;
	}
	// float w1 = p.weapon, w2 = p.weapon2;
	w1 = E(p)->weapon;
	w2 = E(p)->weapon2;
	// p.weapon = p.weapon2 = WID_LIGHTNING;
	Ent (p).set (&qfields::weapon2, 11.0f);
	Ent (p).set (&qfields::weapon, 11.0f);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', '0 0 0');
	qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// T_Damage(c, p, p, xDamage);
	qc::T_Damage(c, p, p, xDamage);
	// VR_Hit_End();
	qc::VR_Hit_End();
	// p.weapon = w1; p.weapon2 = w2;
	Ent (p).set (&qfields::weapon, w1);
	Ent (p).set (&qfields::weapon2, w2);
	// };
}

// vr_mg3_chthon_test.qc:93
void MG3_CT_WaveReport (int xPrefix)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_WaveReport, 6);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float nAlive, nWaiting, nDead, nRest, len, dTop, dBottom, dMoving, t0;
	int e;
	// float nAlive = 0, nWaiting = 0, nDead = 0, nRest = 0;
	nAlive = 0.0f;
	nWaiting = 0.0f;
	nDead = 0.0f;
	nRest = 0.0f;
	// float len = strlen(xPrefix);
	len = QBUILTINF(qb::strlen, xPrefix);
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(substring(e.targetname, 0, len) == xPrefix)
		t0 = QCPP_SEQ(QBUILTINI(qb::substring, E(e)->targetname.bits (), 0.0f, len), xPrefix);
		if (QI(t0))
		{
			// if(e.MG_deferred)
			if (E(e)->MG_deferred != 0.0f)
			{
				// nWaiting = nWaiting + 1;
				nWaiting = nWaiting + 1.0f;
				// else if((e.flags & FL_MONSTER) && e.health > 0)
			}
			else
			{
				t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = E(e)->health > 0.0f;
				}
				if (t0 && t1)
				{
					// nAlive = nAlive + 1;
					nAlive = nAlive + 1.0f;
					// else if(e.th_die)
				}
				else if (E(e)->th_die)
				{
					// nDead = nDead + 1;
					nDead = nDead + 1.0f;
					// else
					// nRest = nRest + 1;
				}
				else
				{
					nRest = nRest + 1.0f;
					// e = nextent(e);
				}
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// float dTop = 0, dBottom = 0, dMoving = 0;
	dTop = 0.0f;
	dBottom = 0.0f;
	dMoving = 0.0f;
	// e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.movetype == MOVETYPE_PUSH && substring(e.targetname, 0, len) == xPrefix)
		t0 = E(e)->movetype == G->AID_PLASMA_;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(QBUILTINI(qb::substring, E(e)->targetname.bits (), 0.0f, len), xPrefix);
		}
		if (t0 && t1)
		{
			// if(e.state == STATE_TOP) dTop = dTop + 1;
			if (E(e)->state == G->cVR_OffHand)
			{
				dTop = dTop + 1.0f;
				// else if(e.state == STATE_BOTTOM) dBottom = dBottom + 1;
			}
			else if (E(e)->state == G->TRUE_)
			{
				dBottom = dBottom + 1.0f;
				// else dMoving = dMoving + 1;
			}
			else
			{
				dMoving = dMoving + 1.0f;
				// e = nextent(e);
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// dprint(sprintf("mg3ctest: wave %s doors: %g open, %g shut, %g moving\n", xPrefix, dTop, dBottom, dMoving));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63656, "mg3ctest: wave %s doors: %g open, %g shut, %g moving\n"), xPrefix, dTop, dBottom, dMoving));
	// dprint(sprintf("mg3ctest: wave %s: %g alive, %g waiting, %g dead, %g other\n", xPrefix, nAlive, nWaiting, nDead, nRest));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63657, "mg3ctest: wave %s: %g alive, %g waiting, %g dead, %g other\n"), xPrefix, nAlive, nWaiting, nDead, nRest));
	// };
}

// vr_mg3_chthon_test.qc:137
void MG3_CT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Report, 2);
	float t0, t1, t2, t3, t4;
	int c;
	// dprint(sprintf("mg3ctest: report map %s campaign %g data %g skill %g serverflags %g\n", mapname, cvar_hget(cvarh_vr_campaign),
	// MG3_Chthon_Available(), skill, serverflags));
	t0 = qbi::cvar_hget(G->cvarh_vr_campaign);
	F(OFS_RETURN) = qc::MG3_Chthon_Available();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63658, "mg3ctest: report map %s campaign %g data %g skill %g serverf..."), G->mapname, t0, F(OFS_RETURN), G->skill, G->serverflags));
	// entity c = MG3_CT_Chthon();
	c = qc::MG3_CT_Chthon();
	// if(c)
	if (c)
	{
		// c.spawnflags, c.health, c.max_health, c.wait, c.frags, c.mg3_chthon_immune));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63659, "mg3ctest: Chthon (%g) spawnflags %g health %g/%g phase %g fi..."), E(c)->mg3_chthon, E(c)->spawnflags, E(c)->health, E(c)->max_health, E(c)->wait, E(c)->frags, E(c)->mg3_chthon_immune));
	}
	// MG3_CT_CountClass("info_boss_teleport_first"), MG3_CT_CountClass("info_boss_teleport_second"),
	F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(63108, "info_boss_teleport_first"));
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(63125, "info_boss_teleport_second"));
	// MG3_CT_CountClass("info_boss_teleport_boss"), MG3_CT_CountClass("trigger_boss_teleport"),
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(63126, "info_boss_teleport_boss"));
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(63661, "trigger_boss_teleport"));
	// MG3_CT_CountClass("item_artifact_lavasuit"), MG3_CT_CountClass("trigger_music")));
	t3 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(54000, "item_artifact_lavasuit"));
	t4 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(56905, "trigger_music"));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63660, "mg3ctest: points first %g second %g boss %g; trigger_boss_te..."), t0, t1, t2, t3, t4, F(OFS_RETURN)));
	// if(MG3_CT_Chthon()) { MG3_CT_WaveReport("rein1"); MG3_CT_WaveReport("lavaman3"); MG3_CT_WaveReport("lavaman4"); }
	t0 = QF(qc::MG3_CT_Chthon());
	if (QI(t0))
	{
		qc::MG3_CT_WaveReport(QSTR(63662, "rein1"));
		qc::MG3_CT_WaveReport(QSTR(63663, "lavaman3"));
		qc::MG3_CT_WaveReport(QSTR(63664, "lavaman4"));
	}
	// };
}

// vr_mg3_chthon_test.qc:153
float MG3_CT_Ready (int c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Ready, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float t0;
	// return c.health > 0 && c.attack_finished <= time && c.pain_finished <= time && !c.mg3_chthon_immune &&
	t0 = E(c)->health > 0.0f;
	if (QI(t0))
	{
		t1 = E(c)->attack_finished <= G->time;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(c)->pain_finished <= G->time;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(c)->mg3_chthon_immune;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// c.think != SUB_Null && c.frame >= MG3_CT_WALK1;
		t1 = E(c)->think != G->SUB_Null;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(c)->frame >= G->QVR_PARTICLE_PRESET_CONTACTSPARKS_;
	}
	return t0 && t1;
}

// vr_mg3_chthon_test.qc:160
float MG3_CT_Fraction (float k)
{
	const FnFrame frame (fnum::MG3_CT_Fraction, 2);
	// if(k == 2) return 0.82;
	if (k == 2.0f)
	{
		return 0.819999993f;
	}
	// if(k == 3) return 0.65;
	if (k == 3.0f)
	{
		return 0.649999976f;
	}
	// if(k == 4) return 0.49;
	if (k == 4.0f)
	{
		return 0.49000001f;
	}
	// if(k == 5) return 0.32;
	if (k == 5.0f)
	{
		return 0.319999993f;
	}
	// return 0.15;
	return 0.150000006f;
}

// vr_mg3_chthon_test.qc:170
void MG3_CT_DriveFit (int c, int p)
{
	QCPP_ENTERF(9329, 2);
	float h, ternary, h2, t0, t1;
	// if(mg3ct_k == 1)
	if (G->mg3ct_k == 1.0f)
	{
		// float h = c.health;
		h = E(c)->health;
		// MG3_CT_Hit(c, p, 100, FALSE);
		qc::MG3_CT_Hit(c, p, 100.0f, G->cVR_OffHand);
		// VR_Test_Check(h - c.health == 80 * ((MG3_Campaign() && (serverflags & MG3_SF_BN_ACTIVE)) ? 0.8 : 1),
		t0 = h - E(c)->health;
		t1 = qc::MG3_Campaign();
		if (t1 && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
		{
			ternary = 0.800000012f;
		}
		else
		{
			ternary = 1.0f;
		}
		t0 = t0 == (80.0f * ternary);
		// sprintf("a plain blow of 100: %g (0.8)", h - c.health));
		QBUILTIN(qb::sprintf, QSTR(63666, "a plain blow of 100: %g (0.8)"), h - E(c)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// else
		// c.health = c.max_health * MG3_CT_Fraction(mg3ct_k) + 1;
	}
	else
	{
		t0 = E(c)->max_health;
		t0 = t0 * qc::MG3_CT_Fraction(G->mg3ct_k);
		QSETF(c, fld::health, 416431, t0 + 1.0f);
		// MG3_CT_Hit(c, p, 4, TRUE);
		qc::MG3_CT_Hit(c, p, 4.0f, G->TRUE_);
		// VR_Test_Check(c.frags == mg3ct_k && c.mg3_chthon_immune && c.frame >= MG3_CT_SHOCKA1,
	}
	t1 = E(c)->mg3_chthon_immune;
	t0 = ((E(c)->frags == G->mg3ct_k) && t1) && E(c)->frame >= G->VR_TD_FROM_;
	// sprintf("fit %g at %g of %g health: immune, his fit (frame %g)", mg3ct_k, c.health, c.max_health, c.frame));
	QBUILTIN(qb::sprintf, QSTR(63667, "fit %g at %g of %g health: immune, his fit (frame %g)"), G->mg3ct_k, E(c)->health, E(c)->max_health, E(c)->frame);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float h2 = c.health;
	h2 = E(c)->health;
	// MG3_CT_Hit(c, p, 100, TRUE);
	qc::MG3_CT_Hit(c, p, 100.0f, G->TRUE_);
	// VR_Test_Check(c.health == h2, "nothing during it");
	qc::VR_Test_Check(float(E(c)->health == h2), QSTR(63668, "nothing during it"));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon_test.qc:192
float MG3_CT_Zone (int c, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Zone, 10);
	float f;
	glm::vec3 a, b;
	// vector a = at + v_forward * 300, b = at - v_forward * 64;
	a = at + (G->v_forward * 300.0f);
	b = at - (G->v_forward * 64.0f);
	// float f = hitmodel_segment(c, a, b, 0, HITCLASS_GUNS);
	f = QBUILTINF(qb::hitmodel_segment, c, a, b, 0.0f, G->cVR_OffHand);
	// if(f < 0) return -2;
	if (f < 0.0f)
	{
		return -2.0f;
	}
	// return PositionalRegion(c, a + (b - a) * f, b - a);
	return qc::PositionalRegion(c, a + ((b - a) * f), b - a);
}

// vr_mg3_chthon_test.qc:201
void MG3_CT_AfterFit (int c, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_AfterFit, 7);
	float k, h, bn, ternary, zh, zb, t0, t1;
	int lm;
	glm::vec3 v0;
	// float k = mg3ct_k;
	k = G->mg3ct_k;
	// VR_Test_Check(c.wait == k, sprintf("phase %g after fit %g", c.wait, k));
	t0 = E(c)->wait == k;
	QBUILTIN(qb::sprintf, QSTR(63669, "phase %g after fit %g"), E(c)->wait, k);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// if(k == 1)
	if (k == 1.0f)
	{
		// float h = c.health;
		h = E(c)->health;
		// MG3_CT_Hit(c, p, 100, TRUE);
		qc::MG3_CT_Hit(c, p, 100.0f, G->TRUE_);
		// float bn = (MG3_Campaign() && (serverflags & MG3_SF_BN_ACTIVE)) ? 0.8 : 1;
		t0 = qc::MG3_Campaign();
		if (t0 && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
		{
			ternary = 0.800000012f;
		}
		else
		{
			ternary = 1.0f;
		}
		bn = ternary;
		// VR_Test_Check(h - c.health == 100 * bn, sprintf("the lightning gun's bolt of 100: %g (whole)", h - c.health));
		t0 = (h - E(c)->health) == (100.0f * bn);
		QBUILTIN(qb::sprintf, QSTR(63670, "the lightning gun's bolt of 100: %g (whole)"), h - E(c)->health);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity lm = spawn();
		lm = QBUILTINI(qb::spawn);
		// lm.classname = "monster_lava_man";
		Ent (lm).set (&qfields::classname, game::Str (QSTR(53859, "monster_lava_man")));
		// h = c.health;
		h = E(c)->health;
		// T_Damage(c, lm, lm, 100);
		qc::T_Damage(c, lm, lm, 100.0f);
		// remove(lm);
		QBUILTIN(qb::remove, lm);
		// VR_Test_Check(c.health == h, "nothing from a lava man");
		qc::VR_Test_Check(float(E(c)->health == h), QSTR(63671, "nothing from a lava man"));
		// VR_Test_Check(mg3_chthon_spheres > mg3ct_sph, sprintf("he throws fans of spheres (%g)", mg3_chthon_spheres - mg3ct_sph));
		t0 = G->mg3_chthon_spheres > G->mg3ct_sph;
		QBUILTIN(qb::sprintf, QSTR(63672, "he throws fans of spheres (%g)"), G->mg3_chthon_spheres - G->mg3ct_sph);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// makevectors('0 1 0' * c.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(c)->angles.y);
		// PositionalHead(c);
		qc::PositionalHead(c);
		// float zh = MG3_CT_Zone(c, c.origin + v_forward * xHeadForward + '0 0 1' * xHeadUp);
		v0 = E(c)->origin + (G->v_forward * G->xHeadForward);
		zh = qc::MG3_CT_Zone(c, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * G->xHeadUp));
		// float zb = MG3_CT_Zone(c, c.origin + '0 0 140');
		zb = qc::MG3_CT_Zone(c, E(c)->origin + glm::vec3(0.0f, 0.0f, 140.0f));
		// VR_Test_Check(zh == 1 && zb == 0, sprintf("a shot at his head: zone %g; at his chest: %g (1 head, 0 body, 2 limbs)", zh, zb));
		t0 = (zh == 1.0f) && (zb == 0.0f);
		QBUILTIN(qb::sprintf, QSTR(63673, "a shot at his head: zone %g; at his chest: %g (1 head, 0 bod..."), zh, zb);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	}
	// if(k == 2 && !mg3ct_map) VR_Test_Check(mg3ct_w1 == 1 && mg3ct_w2 == 0, "phase 2: wave1 sent");
	t1 = !G->mg3ct_map;
	if ((k == 2.0f) && t1)
	{
		t1 = G->mg3ct_w2 == 0.0f;
		qc::VR_Test_Check(float(float(G->mg3ct_w1 == 1.0f) && t1), QSTR(63674, "phase 2: wave1 sent"));
	}
	// if(k == 3)
	if (k == 3.0f)
	{
		// if(!mg3ct_map)
		if (!QI(G->mg3ct_map))
		{
			// VR_Test_Check(mg3ct_tele == 1 && c.think != SUB_Null && !c.mg3_chthon_immune,
			t0 = G->mg3ct_tele == 1.0f;
			if (QI(t0))
			{
				t1 = E(c)->think != G->SUB_Null;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = !E(c)->mg3_chthon_immune;
			}
			// "phase 3: his tele_target fired; no second arena here: he fights on");
			qc::VR_Test_Check(float(t0 && t1), QSTR(63675, "phase 3: his tele_target fired; no second arena here: he fig..."));
		}
		// if(k == 4 && !mg3ct_map) VR_Test_Check(mg3ct_w2 == 1, "phase 4: wave2 sent");
	}
	if ((k == 4.0f) && (!G->mg3ct_map))
	{
		qc::VR_Test_Check(float(G->mg3ct_w2 == 1.0f), QSTR(63676, "phase 4: wave2 sent"));
	}
	// if(k == 5)
	if (k == 5.0f)
	{
		// if(!mg3ct_map) VR_Test_Check(mg3ct_w3 == 1, "phase 5: wave3 sent");
		if (!QI(G->mg3ct_map))
		{
			qc::VR_Test_Check(float(G->mg3ct_w3 == 1.0f), QSTR(63677, "phase 5: wave3 sent"));
		}
		// VR_Test_Check(find(world, classname, "chthon_spiral") != world && mg3_chthon_spirals == 1, "phase 5: the spiral");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(63120, "chthon_spiral"));
		qc::VR_Test_Check(float(float(I(OFS_RETURN) != G->world.ofs ()) && float(G->mg3_chthon_spirals == 1.0f)), QSTR(63678, "phase 5: the spiral"));
	}
	// };
}

// vr_mg3_chthon_test.qc:241
void MG3_CT_FightStep (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_FightStep, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float near_, near2, t0;
	int c, ternary, ternary_77502, pt, bp, pt2, w, ternary_77509, c2;
	// entity c = mg3ct_c;
	c = G->mg3ct_c.ofs ();
	// if(mg3ct_step == 10) // waiting for him to be ready for fit mg3ct_k
	if (G->mg3ct_step == 10.0f)
	{
		// if(c.classname != "monster_boss" || c.health <= 0) { VR_Test_Check(FALSE, "he is gone"); MG3_CT_Total(); return; }
		t0 = QCPP_SNE(E(c)->classname, QSTR(53517, "monster_boss"));
		if (!QI(t0))
		{
			t1 = E(c)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			qc::VR_Test_Check(G->cVR_OffHand, QSTR(63679, "he is gone"));
			qc::MG3_CT_Total();
			return;
		}
		// if(!MG3_CT_Ready(c))
		t0 = qc::MG3_CT_Ready(c);
		if (!QI(t0))
		{
			// if(time - mg3ct_waited > 40)
			if ((G->time - G->mg3ct_waited) > 40.0f)
			{
				// c.think == SUB_Null, c.mg3_chthon_immune, c.frame));
				QBUILTIN(qb::sprintf, QSTR(63680, "he was never ready for fit %g (think frozen %g, immune %g, f..."), G->mg3ct_k, float(E(c)->think == G->SUB_Null), E(c)->mg3_chthon_immune, E(c)->frame);
				qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// MG3_CT_Total();
				qc::MG3_CT_Total();
				// return;
				return;
			}
			// mg3ct_next = time + 0.1;
			G->mg3ct_next = G->time + 0.100000001f;
			// return;
			return;
		}
		// if(mg3ct_map) // (the map's wave doors before the fit whose phase opens them)
		if (G->mg3ct_map != 0.0f)
		{
			// mg3ct_n = MG3_CT_CountWave(mg3ct_k == 2 ? "rein1" : (mg3ct_k == 4 ? "lavaman3" : "lavaman4"));
			if (G->mg3ct_k == 2.0f)
			{
				ternary = QSTR(63662, "rein1");
			}
			else
			{
				if (G->mg3ct_k == 4.0f)
				{
					ternary_77502 = QSTR(63663, "lavaman3");
				}
				else
				{
					ternary_77502 = QSTR(63664, "lavaman4");
				}
				ternary = ternary_77502;
			}
			G->mg3ct_n = qc::MG3_CT_CountWave(ternary);
		}
		// MG3_CT_DriveFit(c, p);
		qc::MG3_CT_DriveFit(c, p);
		// mg3ct_step = 11; mg3ct_next = time + 1.3; // (a fit: 1 s)
		G->mg3ct_step = 11.0f;
		G->mg3ct_next = G->time + 1.29999995f;
		// return;
		return;
	}
	// if(mg3ct_step == 11)
	if (G->mg3ct_step == 11.0f)
	{
		// MG3_CT_AfterFit(c, p);
		qc::MG3_CT_AfterFit(c, p);
		// if(mg3ct_map && mg3ct_k == 2) { mg3ct_step = 12; mg3ct_next = time + 8; return; }
		if (G->mg3ct_map && (G->mg3ct_k == 2.0f))
		{
			G->mg3ct_step = 12.0f;
			G->mg3ct_next = G->time + 8.0f;
			return;
		}
		// if(mg3ct_map && mg3ct_k == 3) { mg3ct_step = 13; mg3ct_next = time; mg3ct_waited = time; return; }
		if (G->mg3ct_map && (G->mg3ct_k == 3.0f))
		{
			G->mg3ct_step = 13.0f;
			G->mg3ct_next = G->time;
			G->mg3ct_waited = G->time;
			return;
		}
		// if(mg3ct_map && mg3ct_k == 4) { mg3ct_step = 15; mg3ct_next = time + 3; return; }
		if (G->mg3ct_map && (G->mg3ct_k == 4.0f))
		{
			G->mg3ct_step = 15.0f;
			G->mg3ct_next = G->time + 3.0f;
			return;
		}
		// if(mg3ct_map && mg3ct_k == 5) { mg3ct_step = 16; mg3ct_next = time + 3; return; }
		if (G->mg3ct_map && (G->mg3ct_k == 5.0f))
		{
			G->mg3ct_step = 16.0f;
			G->mg3ct_next = G->time + 3.0f;
			return;
		}
		// mg3ct_step = 18; mg3ct_next = time;
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		// return;
		return;
	}
	// if(mg3ct_step == 12) // the map's wave1: rein1's relays open its doors and its knights come (1 to 7 s on)
	if (G->mg3ct_step == 12.0f)
	{
		// mg3ct_n2 = MG3_CT_CountWave("rein1");
		G->mg3ct_n2 = qc::MG3_CT_CountWave(QSTR(63662, "rein1"));
		// VR_Test_Check(mg3ct_n2 > mg3ct_n, sprintf("wave1: %g of rein1's doors open (%g before)", mg3ct_n2, mg3ct_n));
		t0 = G->mg3ct_n2 > G->mg3ct_n;
		QBUILTIN(qb::sprintf, QSTR(63681, "wave1: %g of rein1's doors open (%g before)"), G->mg3ct_n2, G->mg3ct_n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3ct_step = 18; mg3ct_next = time;
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		// return;
		return;
	}
	// if(mg3ct_step == 13) // the map's phase 3: the players in the second arena, he sunk, frozen, immune
	if (G->mg3ct_step == 13.0f)
	{
		// entity pt = find(world, classname, "info_boss_teleport_first");
		pt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63108, "info_boss_teleport_first"));
		// float near = 0;
		near_ = 0.0f;
		// while(pt) { if(vlen(p.origin - pt.origin) < 64) near = 1; pt = find(pt, classname, "info_boss_teleport_first"); }
		for (;;)
		{
			frame.loop (1);
			if (!pt) break;
			t0 = qbi::vlen(E(p)->origin - E(pt)->origin) < 64.0f;
			if (QI(t0))
			{
				near_ = 1.0f;
			}
			pt = QBUILTINI(qb::find, pt, fld::classname, QSTR(63108, "info_boss_teleport_first"));
		}
		// VR_Test_Check(near, sprintf("phase 3: the player moved to a first point (%v)", p.origin));
		QBUILTIN(qb::sprintf, QSTR(63682, "phase 3: the player moved to a first point (%v)"), E(p)->origin);
		qc::VR_Test_Check(near_, QI(F(OFS_RETURN)));
		// VR_Test_Check(c.think == SUB_Null && c.mg3_chthon_immune && c.frame == 0, "he sank and waits, immune");
		t1 = E(c)->mg3_chthon_immune;
		t0 = (E(c)->think == G->SUB_Null) && t1;
		if (QI(t0))
		{
			t1 = E(c)->frame == 0.0f;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(63683, "he sank and waits, immune"));
		// VR_Test_Check(mg3_chthon_fades == mg3ct_fades + 1, "the player's view faded in from black (comfort)");
		qc::VR_Test_Check(float(G->mg3_chthon_fades == (G->mg3ct_fades + 1.0f)), QSTR(63684, "the player's view faded in from black (comfort)"));
		// mg3ct_step = 14; mg3ct_next = time + 0.5; mg3ct_waited = time;
		G->mg3ct_step = 14.0f;
		G->mg3ct_next = G->time + 0.5f;
		G->mg3ct_waited = G->time;
		// return;
		return;
	}
	// if(mg3ct_step == 14) // the countdown (the arena's trigger touched as the player lands) brings trigger_boss_teleport
	if (G->mg3ct_step == 14.0f)
	{
		// entity bp = find(world, classname, "info_boss_teleport_boss");
		bp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63126, "info_boss_teleport_boss"));
		// if(c.think == SUB_Null)
		t0 = E(c)->think == G->SUB_Null;
		if (QI(t0))
		{
			// if(time - mg3ct_waited > 30)
			if ((G->time - G->mg3ct_waited) > 30.0f)
			{
				// VR_Test_Check(FALSE, "no trigger_boss_teleport in 30 s (the countdown)");
				qc::VR_Test_Check(G->cVR_OffHand, QSTR(63685, "no trigger_boss_teleport in 30 s (the countdown)"));
				// MG3_CT_Total();
				qc::MG3_CT_Total();
				// return;
				return;
			}
			// mg3ct_next = time + 0.2;
			G->mg3ct_next = G->time + 0.200000003f;
			// return;
			return;
		}
		// VR_Test_Check(bp && vlen(c.origin - bp.origin) < 1, sprintf("%.1f s on: he rose at his point (%v)", time - mg3ct_waited, c.origin));
		if (bp)
		{
			t0 = qbi::vlen(E(c)->origin - E(bp)->origin) < 1.0f;
		}
		t0 = QF(bp) && t0;
		QBUILTIN(qb::sprintf, QSTR(63686, "%.1f s on: he rose at his point (%v)"), G->time - G->mg3ct_waited, E(c)->origin);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity pt2 = find(world, classname, "info_boss_teleport_second");
		pt2 = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63125, "info_boss_teleport_second"));
		// float near2 = 0;
		near2 = 0.0f;
		// while(pt2) { if(vlen(p.origin - pt2.origin) < 96) near2 = 1; pt2 = find(pt2, classname, "info_boss_teleport_second"); }
		for (;;)
		{
			frame.loop (1);
			if (!pt2) break;
			t0 = qbi::vlen(E(p)->origin - E(pt2)->origin) < 96.0f;
			if (QI(t0))
			{
				near2 = 1.0f;
			}
			pt2 = QBUILTINI(qb::find, pt2, fld::classname, QSTR(63125, "info_boss_teleport_second"));
		}
		// VR_Test_Check(near2, sprintf("the player moved to a second point (%v)", p.origin));
		QBUILTIN(qb::sprintf, QSTR(63687, "the player moved to a second point (%v)"), E(p)->origin);
		qc::VR_Test_Check(near2, QI(F(OFS_RETURN)));
		// VR_Test_Check(mg3_chthon_fades == mg3ct_fades + 2, "faded in from black again");
		qc::VR_Test_Check(float(G->mg3_chthon_fades == (G->mg3ct_fades + 2.0f)), QSTR(63688, "faded in from black again"));
		// mg3ct_step = 18; mg3ct_next = time;
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		// return;
		return;
	}
	// if(mg3ct_step == 15 || mg3ct_step == 16) // the map's waves 2 and 3
	t1 = G->mg3ct_step == 16.0f;
	if ((G->mg3ct_step == 15.0f) || t1)
	{
		// string w = (mg3ct_step == 15) ? "lavaman3" : "lavaman4";
		if (G->mg3ct_step == 15.0f)
		{
			ternary_77509 = QSTR(63663, "lavaman3");
		}
		else
		{
			ternary_77509 = QSTR(63664, "lavaman4");
		}
		w = ternary_77509;
		// mg3ct_n2 = MG3_CT_CountWave(w);
		G->mg3ct_n2 = qc::MG3_CT_CountWave(w);
		// VR_Test_Check(mg3ct_n2 > mg3ct_n, sprintf("wave%g: %g of %s's doors open (%g before)", mg3ct_step - 13, mg3ct_n2, w, mg3ct_n));
		t0 = G->mg3ct_n2 > G->mg3ct_n;
		QBUILTIN(qb::sprintf, QSTR(63689, "wave%g: %g of %s's doors open (%g before)"), G->mg3ct_step - 13.0f, G->mg3ct_n2, w, G->mg3ct_n);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3ct_step = 18; mg3ct_next = time;
		G->mg3ct_step = 18.0f;
		G->mg3ct_next = G->time;
		// return;
		return;
	}
	// if(mg3ct_step == 18) // the next fit, or the kill
	if (G->mg3ct_step == 18.0f)
	{
		// if(mg3ct_k < 6) { mg3ct_k++; mg3ct_step = 10; mg3ct_next = time; mg3ct_waited = time; return; }
		if (G->mg3ct_k < 6.0f)
		{
			G->mg3ct_k = G->mg3ct_k + 1.0f;
			G->mg3ct_step = 10.0f;
			G->mg3ct_next = G->time;
			G->mg3ct_waited = G->time;
			return;
		}
		// mg3ct_t = total_monsters; mg3ct_kills = killed_monsters; mg3ct_used = 0; mg3ct_sph = mg3_chthon_spheres;
		G->mg3ct_t = G->total_monsters;
		G->mg3ct_kills = G->killed_monsters;
		G->mg3ct_used = 0.0f;
		G->mg3ct_sph = G->mg3_chthon_spheres;
		// mg3_chthon_gibs = 0;
		G->mg3_chthon_gibs = 0.0f;
		// c.health = 10;
		Ent (c).set (&qfields::health, 10.0f);
		// MG3_CT_Hit(c, p, 50, TRUE);
		qc::MG3_CT_Hit(c, p, 50.0f, G->TRUE_);
		// VR_Test_Check(c.health <= 0 && killed_monsters == mg3ct_kills + 1 && c.frame >= MG3_CT_DEATH1 && c.frame <= MG3_CT_DEATH9,
		t0 = E(c)->health <= 0.0f;
		if (QI(t0))
		{
			t1 = G->killed_monsters == (G->mg3ct_kills + 1.0f);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(c)->frame >= G->VR_MELEE_RIBS_;
		}
		t0 = (t0 && t1) && E(c)->frame <= G->AR_NAV_NEAR_;
		// sprintf("killed: counted once (%g/%g), sinking", killed_monsters, total_monsters));
		QBUILTIN(qb::sprintf, QSTR(63690, "killed: counted once (%g/%g), sinking"), G->killed_monsters, G->total_monsters);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3ct_step = 20; mg3ct_next = time + 1.5;
		G->mg3ct_step = 20.0f;
		G->mg3ct_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3ct_step == 20) // sunk (death 1..9 and 10: 1 s), the first ring (1 s)
	if (G->mg3ct_step == 20.0f)
	{
		// VR_Test_Check(MG3_CT_Chthon() == world, "gone under the lava");
		I(OFS_RETURN) = qc::MG3_CT_Chthon();
		qc::VR_Test_Check(float(I(OFS_RETURN) == G->world.ofs ()), QSTR(63691, "gone under the lava"));
		// VR_Test_Check(mg3_chthon_gibs == 49, sprintf("a shower of %g gibs", mg3_chthon_gibs));
		t0 = G->mg3_chthon_gibs == 49.0f;
		QBUILTIN(qb::sprintf, QSTR(63692, "a shower of %g gibs"), G->mg3_chthon_gibs);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(mg3_chthon_spheres - mg3ct_sph == 72 && MG3_CT_CountClass("chthon_circle") == 3,
		t0 = (G->mg3_chthon_spheres - G->mg3ct_sph) == 72.0f && qc::MG3_CT_CountClass(QSTR(63121, "chthon_circle")) == 3.0f;
		// sprintf("a ring of %g spheres, two more to come", mg3_chthon_spheres - mg3ct_sph));
		QBUILTIN(qb::sprintf, QSTR(63693, "a ring of %g spheres, two more to come"), G->mg3_chthon_spheres - G->mg3ct_sph);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(!mg3ct_map) // (on the map his rings kill knights too)
		if (!QI(G->mg3ct_map))
		{
			// VR_Test_Check(killed_monsters == mg3ct_kills + 1, "counted once");
			qc::VR_Test_Check(float(G->killed_monsters == (G->mg3ct_kills + 1.0f)), QSTR(63694, "counted once"));
		}
		// if(!mg3ct_map)
		if (!QI(G->mg3ct_map))
		{
			// VR_Test_Check(mg3ct_used == 1, sprintf("his target used by his death alone (every fit had): %g", mg3ct_used));
			t0 = G->mg3ct_used == 1.0f;
			QBUILTIN(qb::sprintf, QSTR(63695, "his target used by his death alone (every fit had): %g"), G->mg3ct_used);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		}
		// mg3ct_step = 21; mg3ct_next = time + 8;
		G->mg3ct_step = 21.0f;
		G->mg3ct_next = G->time + 8.0f;
		// return;
		return;
	}
	// if(mg3ct_step == 21) // 9.5 s after his death
	if (G->mg3ct_step == 21.0f)
	{
		// if(!mg3ct_map)
		if (!QI(G->mg3ct_map))
		{
			// VR_Test_Check(!intermission_running && nextmap == mg3ct_nextmap, "the Debug spawner's: no ending");
			qc::VR_Test_Check(float(float(!G->intermission_running) && float(QCPP_SEQ(G->nextmap, G->mg3ct_nextmap))), QSTR(63696, "the Debug spawner's: no ending"));
			// mg3ct_used = 0;
			G->mg3ct_used = 0.0f;
			// entity c2 = MG3_CT_Spawn(p, 600);
			c2 = qc::MG3_CT_Spawn(p, 600.0f);
			// c2.target = "mg3ct_used";
			Ent (c2).set (&qfields::target, game::Str (QSTR(63697, "mg3ct_used")));
			// mg3ct_c = c2;
			G->mg3ct_c = Ent (c2);
			// mg3ct_step = 22; mg3ct_next = time + 2.5; // (risen)
			G->mg3ct_step = 22.0f;
			G->mg3ct_next = G->time + 2.5f;
			// return;
			return;
		}
		// VR_Test_Check(mg3_chthon_endings == 1 && intermission_running && MG_intermissiontext == "$mg3_qc_boss_finale",
		t0 = ((G->mg3_chthon_endings == 1.0f) && G->intermission_running) && QCPP_SEQ(G->MG_intermissiontext, QSTR(56923, "$mg3_qc_boss_finale"));
		// sprintf("the ending: the finale text (intermission %g)", intermission_running));
		QBUILTIN(qb::sprintf, QSTR(63698, "the ending: the finale text (intermission %g)"), G->intermission_running);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(mg3ct_bn)
		if (G->mg3ct_bn != 0.0f)
		{
			// VR_Test_Check(nextmap == "map1" && serverflags == (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED | MG3_SF_BN_NEWGAME),
			t0 = QCPP_SEQ(G->nextmap, QSTR(55736, "map1")) && (G->serverflags == 448.0f);
			// sprintf("Bloody Nightmare: its new game next (%s, serverflags %g)", nextmap, serverflags));
			QBUILTIN(qb::sprintf, QSTR(63699, "Bloody Nightmare: its new game next (%s, serverflags %g)"), G->nextmap, G->serverflags);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(nextmap == "start", sprintf("next: %s (the credits)", nextmap));
		}
		else
		{
			t0 = QCPP_SEQ(G->nextmap, QSTR(54065, "start"));
			QBUILTIN(qb::sprintf, QSTR(63700, "next: %s (the credits)"), G->nextmap);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// MG3_CT_Total();
		}
		qc::MG3_CT_Total();
		// return;
		return;
	}
	// if(mg3ct_step == 22)
	if (G->mg3ct_step == 22.0f)
	{
		// mg3ct_c.health = 10;
		Ent (G->mg3ct_c).set (&qfields::health, 10.0f);
		// MG3_CT_Hit(mg3ct_c, p, 50, TRUE);
		qc::MG3_CT_Hit(G->mg3ct_c.ofs (), p, 50.0f, G->TRUE_);
		// mg3ct_step = 23; mg3ct_next = time + 1.5;
		G->mg3ct_step = 23.0f;
		G->mg3ct_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3ct_step == 23)
	if (G->mg3ct_step == 23.0f)
	{
		// VR_Test_Check(mg3ct_used == 5, sprintf("killed before any fit: his target used %g times", mg3ct_used));
		t0 = G->mg3ct_used == 5.0f;
		QBUILTIN(qb::sprintf, QSTR(63701, "killed before any fit: his target used %g times"), G->mg3ct_used);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// MG3_CT_Total();
		qc::MG3_CT_Total();
		// return;
		return;
	}
	// };
}

// vr_mg3_chthon_test.qc:390
int MG3_CT_Spawn (int p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_Spawn, 3);
	int m;
	// makevectors('0 1 0' * p.v_angle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_angle.y);
	// entity m = VR_Test_Spawn(p, 50, p.origin + v_forward * xDist, -1);
	m = qc::VR_Test_Spawn(p, 50.0f, E(p)->origin + (G->v_forward * xDist), -1.0f);
	// if(!m)
	if (!m)
	{
		// return m;
		return m;
	}
	// m.wave1 = "mg3ct_w1"; m.wave2 = "mg3ct_w2"; m.wave3 = "mg3ct_w3"; m.tele_target = "mg3ct_tele";
	Ent (m).set (&qfields::wave1, game::Str (QSTR(63702, "mg3ct_w1")));
	Ent (m).set (&qfields::wave2, game::Str (QSTR(63703, "mg3ct_w2")));
	Ent (m).set (&qfields::wave3, game::Str (QSTR(63704, "mg3ct_w3")));
	Ent (m).set (&qfields::tele_target, game::Str (QSTR(63705, "mg3ct_tele")));
	// return m;
	return m;
}

// vr_mg3_chthon_test.qc:403
void MG3_CT_AnywhereStep (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_AnywhereStep, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float h, t0;
	int c;
	// entity c = mg3ct_c;
	c = G->mg3ct_c.ofs ();
	// if(mg3ct_step == 1)
	if (G->mg3ct_step == 1.0f)
	{
		// MG3_CT_Target("mg3ct_w1", MG3_CT_W1); MG3_CT_Target("mg3ct_w2", MG3_CT_W2);
		qc::MG3_CT_Target(QSTR(63702, "mg3ct_w1"), G->MG3_CT_W1_);
		qc::MG3_CT_Target(QSTR(63703, "mg3ct_w2"), G->MG3_CT_W2_);
		// MG3_CT_Target("mg3ct_w3", MG3_CT_W3); MG3_CT_Target("mg3ct_tele", MG3_CT_Tele);
		qc::MG3_CT_Target(QSTR(63704, "mg3ct_w3"), G->MG3_CT_W3_);
		qc::MG3_CT_Target(QSTR(63705, "mg3ct_tele"), G->MG3_CT_Tele.num ());
		// MG3_CT_Target("mg3ct_used", MG3_CT_Used);
		qc::MG3_CT_Target(QSTR(63697, "mg3ct_used"), G->MG3_CT_Used.num ());
		// mg3ct_w1 = mg3ct_w2 = mg3ct_w3 = mg3ct_tele = mg3ct_used = 0;
		G->mg3ct_used = 0.0f;
		G->mg3ct_tele = 0.0f;
		G->mg3ct_w3 = 0.0f;
		G->mg3ct_w2 = 0.0f;
		G->mg3ct_w1 = 0.0f;
		// mg3_chthon_spirals = 0;
		G->mg3_chthon_spirals = 0.0f;
		// mg3ct_nextmap = nextmap;
		G->mg3ct_nextmap = G->nextmap;
		// mg3ct_t = total_monsters;
		G->mg3ct_t = G->total_monsters;
		// c = MG3_CT_Spawn(p, 600);
		c = qc::MG3_CT_Spawn(p, 600.0f);
		// c.target = "mg3ct_used";
		Ent (c).set (&qfields::target, game::Str (QSTR(63697, "mg3ct_used")));
		// mg3ct_c = c;
		G->mg3ct_c = Ent (c);
		// VR_Test_Check(c.classname == "monster_boss" && c.mg3_chthon == 2 && (c.spawnflags & MG3_CHTHON_KILLABLE),
		t0 = QCPP_SEQ(E(c)->classname, QSTR(53517, "monster_boss"));
		if (QI(t0))
		{
			t1 = E(c)->mg3_chthon == 2.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = (float)((int)E(c)->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		// "the spawner's Chthon: killable, not the map's");
		qc::VR_Test_Check(float(t0 && t1), QSTR(63706, "the spawner's Chthon: killable, not the map's"));
		// VR_Test_Check(total_monsters == mg3ct_t + 1, "counted");
		qc::VR_Test_Check(float(G->total_monsters == (G->mg3ct_t + 1.0f)), QSTR(63707, "counted"));
		// VR_Test_Check(PositionalHead(c) && xHeadUp == 240 && xHeadForward == 80 && VR_Decap_HeadModel(c) == "",
		t0 = qc::PositionalHead(c);
		t0 = t0 && (G->xHeadUp == 240.0f);
		t1 = G->xHeadForward == 80.0f;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(qc::VR_Decap_HeadModel(c), QSTR(53425, ""));
		}
		// "his head zone (80 forward, 240 up); no head to cut off");
		qc::VR_Test_Check(float(t0 && t1), QSTR(63708, "his head zone (80 forward, 240 up); no head to cut off"));
		// VR_Test_Check(VR_Grapple_MonsterMass(c) == 5000, "Chthon's grapple mass");
		qc::VR_Test_Check(float(qc::VR_Grapple_MonsterMass(c) == 5000.0f), QSTR(63709, "Chthon's grapple mass"));
		// VR_Test_Check(VR_Dummy_Available(40), "training dummy 40");
		qc::VR_Test_Check(qc::VR_Dummy_Available(40.0f), QSTR(63710, "training dummy 40"));
		// mg3ct_step = 2; mg3ct_next = time + 0.5;
		G->mg3ct_step = 2.0f;
		G->mg3ct_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3ct_step == 2)
	if (G->mg3ct_step == 2.0f)
	{
		// VR_Test_Check(c.use == monster_use && c.health == 12000 && c.frame < MG3_CT_WALK1 && c.enemy == p, "woken at you: rising, 12000 health");
		t0 = E(c)->use == G->monster_use;
		if (QI(t0))
		{
			t1 = E(c)->health == 12000.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(c)->frame < G->QVR_PARTICLE_PRESET_CONTACTSPARKS_;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(c)->enemy.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(63711, "woken at you: rising, 12000 health"));
		// float h = c.health;
		h = E(c)->health;
		// MG3_CT_Hit(c, p, 100, TRUE);
		qc::MG3_CT_Hit(c, p, 100.0f, G->TRUE_);
		// VR_Test_Check(c.health == h, "nothing while he rises");
		qc::VR_Test_Check(float(E(c)->health == h), QSTR(63712, "nothing while he rises"));
		// mg3ct_sph = mg3_chthon_spheres;
		G->mg3ct_sph = G->mg3_chthon_spheres;
		// mg3ct_k = 1; mg3ct_step = 10; mg3ct_next = time; mg3ct_waited = time;
		G->mg3ct_k = 1.0f;
		G->mg3ct_step = 10.0f;
		G->mg3ct_next = G->time;
		G->mg3ct_waited = G->time;
		// return;
		return;
	}
	// };
}

// vr_mg3_chthon_test.qc:441
void MG3_CT_MapStep (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CT_MapStep, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float t0;
	int c, tb, trig, m;
	// entity c = mg3ct_c;
	c = G->mg3ct_c.ofs ();
	// if(mg3ct_step == 30)
	t0 = G->mg3ct_step == 30.0f;
	if (QI(t0))
	{
		// c = MG3_CT_Chthon();
		c = qc::MG3_CT_Chthon();
		// mg3ct_c = c;
		G->mg3ct_c = Ent (c);
		// VR_Test_Check(c && c.mg3_chthon == 1 && (c.spawnflags & MG3_CHTHON_KILLABLE) && c.use == boss_final_awake &&
		if (c)
		{
			t0 = E(c)->mg3_chthon == 1.0f;
		}
		t0 = QF(c) && t0;
		if (QI(t0))
		{
			t1 = (float)((int)E(c)->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(c)->use == G->boss_final_awake;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// c.wave1 == "rein1" && c.wave2 == "lavaman3" && c.wave3 == "lavaman4" && c.tele_target == "boss_tele1",
			t1 = QCPP_SEQ(E(c)->wave1, QSTR(63662, "rein1"));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(c)->wave2, QSTR(63663, "lavaman3"));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(c)->wave3, QSTR(63664, "lavaman4"));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(c)->tele_target, QSTR(63713, "boss_tele1"));
		}
		// "the map's Chthon waits, killable, his waves and teleport target");
		qc::VR_Test_Check(float(t0 && t1), QSTR(63714, "the map's Chthon waits, killable, his waves and teleport tar..."));
		// VR_Test_Check(MG3_CT_CountClass("info_boss_teleport_first") == 4 && MG3_CT_CountClass("info_boss_teleport_second") == 4 &&
		t0 = qc::MG3_CT_CountClass(QSTR(63108, "info_boss_teleport_first")) == 4.0f;
		if (QI(t0))
		{
			t1 = qc::MG3_CT_CountClass(QSTR(63125, "info_boss_teleport_second")) == 4.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			// MG3_CT_CountClass("info_boss_teleport_boss") == 1, "4 + 4 + 1 teleport points");
			t1 = qc::MG3_CT_CountClass(QSTR(63126, "info_boss_teleport_boss")) == 1.0f;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(63715, "4 + 4 + 1 teleport points"));
		// entity tb = find(world, classname, "trigger_boss_teleport");
		tb = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63661, "trigger_boss_teleport"));
		// VR_Test_Check(tb && (tb.spawnflags & 1) && tb.targetname == "tele", "trigger_boss_teleport (BOSS) on the countdown's end");
		if (tb)
		{
			t0 = (float)((int)E(tb)->spawnflags & (int)1.0f);
		}
		t0 = QF(tb) && t0;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(tb)->targetname, QSTR(63716, "tele"));
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(63717, "trigger_boss_teleport (BOSS) on the countdown's end"));
		// VR_Test_Check(MG3_CT_CountClass("item_artifact_lavasuit") > 0, sprintf("%g lava suits (of the map's 21 by skill)", MG3_CT_CountClass("item_artifact_lavasuit")))
		t0 = qc::MG3_CT_CountClass(QSTR(54000, "item_artifact_lavasuit")) > 0.0f;
		F(OFS_RETURN) = qc::MG3_CT_CountClass(QSTR(54000, "item_artifact_lavasuit"));
		QBUILTIN(qb::sprintf, QSTR(63718, "%g lava suits (of the map's 21 by skill)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// entity trig = find(world, target, "chthon_count");
		trig = QBUILTINI(qb::find, G->world, fld::target, QSTR(63719, "chthon_count"));
		// VR_Test_Check(trig != world, "the trigger that wakes him");
		qc::VR_Test_Check(float(trig != G->world.ofs ()), QSTR(63720, "the trigger that wakes him"));
		// if(!c || !trig) { MG3_CT_Total(); return; }
		if (QCPP_ENOT(c) || QCPP_ENOT(trig))
		{
			qc::MG3_CT_Total();
			return;
		}
		// mg3ct_sph = mg3_chthon_spheres;
		G->mg3ct_sph = G->mg3_chthon_spheres;
		// mg3_chthon_spirals = 0;
		G->mg3_chthon_spirals = 0.0f;
		// setorigin(p, (trig.absmin + trig.absmax) * 0.5); // (the player walks into it)
		QBUILTIN(qb::setorigin, p, (E(trig)->absmin + E(trig)->absmax) * 0.5f);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// mg3ct_step = 31; mg3ct_next = time + 0.5;
		G->mg3ct_step = 31.0f;
		G->mg3ct_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3ct_step == 31)
	if (G->mg3ct_step == 31.0f)
	{
		// VR_Test_Check(c.use == monster_use && c.health == 12000 && c.enemy == p, "the trigger woke him at you");
		t0 = E(c)->use == G->monster_use;
		if (QI(t0))
		{
			t1 = E(c)->health == 12000.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(c)->enemy.ofs () == p;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(63721, "the trigger woke him at you"));
		// entity m = find(world, classname, "trigger_music");
		m = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56905, "trigger_music"));
		// VR_Test_Check(m && m.sounds == 12, sprintf("the music: track %g", m.sounds));
		if (m)
		{
			t0 = E(m)->sounds == 12.0f;
		}
		t0 = QF(m) && t0;
		QBUILTIN(qb::sprintf, QSTR(63722, "the music: track %g"), E(m)->sounds);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// mg3ct_k = 1; mg3ct_step = 10; mg3ct_next = time; mg3ct_waited = time;
		G->mg3ct_k = 1.0f;
		G->mg3ct_step = 10.0f;
		G->mg3ct_next = G->time;
		G->mg3ct_waited = G->time;
		// return;
		return;
	}
	// };
}

// vr_mg3_chthon_test.qc:477
void MG3_ChthonTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ChthonTestFrame, 4);
	float request, ternary, t0;
	int os, oo, oa, p, pl, oldself, oldother, oldact;
	// if(mg3ct_step && time >= mg3ct_next)
	if (G->mg3ct_step && (G->time >= G->mg3ct_next))
	{
		// entity os = self, oo = other, oa = activator;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		oa = G->activator.ofs ();
		// entity p = VR_Player();
		p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// if(!p) mg3ct_step = 0;
		if (!p)
		{
			G->mg3ct_step = 0.0f;
			// else if(mg3ct_step < 10) MG3_CT_AnywhereStep(p);
		}
		else if (G->mg3ct_step < 10.0f)
		{
			qc::MG3_CT_AnywhereStep(p);
			// else if(mg3ct_step < 30) MG3_CT_FightStep(p);
		}
		else if (G->mg3ct_step < 30.0f)
		{
			qc::MG3_CT_FightStep(p);
			// else MG3_CT_MapStep(p);
		}
		else
		{
			qc::MG3_CT_MapStep(p);
			// self = os; other = oo; activator = oa;
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	// float request = cvar_hget(cvarh_vr_mg3_ctest);
	request = qbi::cvar_hget(G->cvarh_vr_mg3_ctest);
	// if(!request) return;
	if (!QI(request))
	{
		return;
	}
	// cvar_set("vr_mg3_ctest", "0");
	QBUILTIN(qb::cvar_set, QSTR(52672, "vr_mg3_ctest"), QSTR(53525, "0"));
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!pl) return;
	if (!pl)
	{
		return;
	}
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(request == 1) MG3_CT_Report();
	if (request == 1.0f)
	{
		qc::MG3_CT_Report();
		// else if(request == 2 || request == 3 || request == 4)
	}
	else
	{
		t0 = (request == 2.0f) || (request == 3.0f);
		if (t0 || (request == 4.0f))
		{
			// if(!MG3_Chthon_Available()) dprint("mg3ctest: the Dawn of the Machine data is not there (no Chthon)\n");
			t0 = qc::MG3_Chthon_Available();
			if (!QI(t0))
			{
				QBUILTIN(qb::dprint, QSTR(63723, "mg3ctest: the Dawn of the Machine data is not there (no Chth..."));
				// else
				// VR_Test_Begin("mg3ctest");
			}
			else
			{
				qc::VR_Test_Begin(QSTR(63724, "mg3ctest"));
				// mg3ct_map = request >= 3;
				G->mg3ct_map = request >= 3.0f;
				// mg3ct_bn = request == 4;
				G->mg3ct_bn = request == 4.0f;
				// if(mg3ct_bn) serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED;
				if (G->mg3ct_bn != 0.0f)
				{
					G->serverflags = (float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_);
				}
				// mg3ct_fades = mg3_chthon_fades;
				G->mg3ct_fades = G->mg3_chthon_fades;
				// pl.flags = pl.flags | FL_GODMODE;
				Ent (pl).set (&qfields::flags, (float)((int)E(pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
				// mg3ct_step = mg3ct_map ? 30 : 1;
				if (G->mg3ct_map != 0.0f)
				{
					ternary = 30.0f;
				}
				else
				{
					ternary = 1.0f;
				}
				G->mg3ct_step = ternary;
				// mg3ct_next = time;
				G->mg3ct_next = G->time;
				// self = oldself; other = oldother; activator = oldact;
			}
		}
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_CT_Total ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_Total ();
	QCPP_DONEG();
}
void MG3_CT_Chthon ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_CT_Chthon ();
}
void MG3_CT_CountClass ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_CT_CountClass (I(OFS_PARM0));
}
void MG3_CT_CountWave ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_CT_CountWave (I(OFS_PARM0));
}
void MG3_CT_W1_ ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_W1_ ();
	QCPP_DONEG();
}
void MG3_CT_W2_ ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_W2_ ();
	QCPP_DONEG();
}
void MG3_CT_W3_ ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_W3_ ();
	QCPP_DONEG();
}
void MG3_CT_Tele ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_Tele ();
	QCPP_DONEG();
}
void MG3_CT_Used ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_Used ();
	QCPP_DONEG();
}
void MG3_CT_Target ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_Target (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_CT_Hit ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_Hit (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void MG3_CT_WaveReport ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_WaveReport (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_CT_Report ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_Report ();
	QCPP_DONEG();
}
void MG3_CT_Ready ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_CT_Ready (I(OFS_PARM0));
}
void MG3_CT_Fraction ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_CT_Fraction (F(OFS_PARM0));
}
void MG3_CT_DriveFit ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_DriveFit (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_CT_Zone ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_CT_Zone (I(OFS_PARM0), QV(OFS_PARM1));
}
void MG3_CT_AfterFit ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_AfterFit (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_CT_FightStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_FightStep (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_CT_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_CT_Spawn (I(OFS_PARM0), F(OFS_PARM1));
}
void MG3_CT_AnywhereStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_AnywhereStep (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_CT_MapStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_CT_MapStep (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_ChthonTestFrame ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ChthonTestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
