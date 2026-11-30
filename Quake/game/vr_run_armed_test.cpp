// vr_run_armed_test.cpp -- the game code of QuakeC's vr_run_armed_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int attack_finished = 475;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int nextent = 41;
constexpr int find = 17;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// vr_run_armed_test.qc:18
void VR_RAT_Expect (int what, float ok)
{
	QCPP_ENTERF(21338, 3);
	// void(string what, float ok) VR_RAT_Expect = { VR_Test_Check(ok, what); };
	qc::VR_Test_Check(ok, what);
	QCPP_LEAVE(); return;
}

// vr_run_armed_test.qc:22
void VR_RAT_Share (int what, float n, float of, float want, float tol)
{
	QCPP_ENTERF(21339, 3);
	float f, t0, t1;
	// float f = n / max(1, of);
	f = n / qbi::max_(1.0f, of);
	// VR_RAT_Expect(sprintf("%s: %g of %g (%.3f, want %.3f +- %.2f)", what, n, of, f, want, tol), fabs(f - want) <= tol);
	QBUILTIN(qb::sprintf, QSTR(74140, "%s: %g of %g (%.3f, want %.3f +- %.2f)"), what, n, of, f, want, tol);
	t0 = F(OFS_RETURN);
	t1 = qbi::fabs(f - want) <= tol;
	qc::VR_RAT_Expect(QI(t0), t1);
	// };
	QCPP_LEAVE(); return;
}

// vr_run_armed_test.qc:29
glm::vec3 VR_RAT_Seed (float i)
{
	QCPP_ENTERF(21340, 4);
	glm::vec3 s;
	// s_x = VR_AGR_Mod(i * 37 + 11, 30011);
	s.x = qc::VR_AGR_Mod((i * 37.0f) + 11.0f, 30011.0f);
	// s_y = VR_AGR_Mod(i * 101 + 5, 30011);
	s.y = qc::VR_AGR_Mod((i * 101.0f) + 5.0f, 30011.0f);
	// s_z = 50 + VR_AGR_Mod(i, 7);
	s.z = 50.0f + qc::VR_AGR_Mod(i, 7.0f);
	// return s;
	return QRET(s);
}

// vr_run_armed_test.qc:39
float VR_RAT_Owned (float code)
{
	QCPP_ENTERF(21341, 2);
	bool t0;
	// if(!VR_AG_Decode(code) || VR_IsADGun(code) || code == WID_SHOTGUN || code == WID_NAILPISTOL)
	t0 = !qc::VR_AG_Decode(code);
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_IsADGun(code);
	}
	t0 = (t0 || F(OFS_RETURN)) || (code == 4.0f);
	if (t0 || (code == 29.0f))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return VR_AGR_Owned(vr_ag_dec_wid);
	return QRET(qc::VR_AGR_Owned(G->vr_ag_dec_wid));
}

// vr_run_armed_test.qc:49
float VR_RAT_TierOf (float code)
{
	QCPP_ENTERF(21342, 1);
	float t, i;
	bool t0;
	// for(t = 1; t <= 3; t++)
	t = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(t <= 3.0f)) break;
		// for(i = 0; VR_AGR_TierCode(t, i) >= 0; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(3);
			t0 = qc::VR_AGR_TierCode(t, i) >= 0.0f;
			if (!t0) break;
			// if(VR_AGR_TierCode(t, i) == code)
			t0 = qc::VR_AGR_TierCode(t, i) == code;
			if (t0)
			{
				// return t;
				return QRET(t);
			}
			// }
			i = i + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// return 0;
	return QRET(0.0f);
}

// vr_run_armed_test.qc:67
float VR_RAT_RareEarly ()
{
	QCPP_ENTERF(21343, 2);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float from, t0;
	// float from = cvar_hget(cvarh_vr_agrunt_repl_rare_map);
	from = qbi::cvar_hget(G->cvarh_vr_agrunt_repl_rare_map);
	// return from > 0 && VR_AGR_MapIndex() < max(1, from);
	t0 = from > 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_AGR_MapIndex();
		t1 = F(OFS_RETURN);
		t1 = t1 < qbi::max_(1.0f, from);
	}
	return QRET(t0 && t1);
}

// vr_run_armed_test.qc:73
void VR_RAT_Knights (float ww)
{
	QCPP_ENTERF(21344, 9);
	float t1 = F(77518); // (read before written on a path: the VM's slot)
	float n, sword, dual, xbow, xsword, saw, gun, unowned, i, ws, wx, ternary, wc, ternary_77513, wg, ternary_77515, tot, t0;
	// float n = 1000; // (each pick reads every gun's eligibility: more, a runaway loop with Wild Weaponry)
	n = 1000.0f;
	// float sword = 0;
	sword = 0.0f;
	// float dual = 0;
	dual = 0.0f;
	// float xbow = 0;
	xbow = 0.0f;
	// float xsword = 0;
	xsword = 0.0f;
	// float saw = 0;
	saw = 0.0f;
	// float gun = 0;
	gun = 0.0f;
	// float unowned = 0;
	unowned = 0.0f;
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// VR_AKN_Pick(VR_AM_KNIGHT, VR_RAT_Seed(i));
		QSETV(OFS_RETURN, qc::VR_RAT_Seed(i));
		qc::VR_AKN_Pick(G->VR_ATT_DAGGER_, QV(OFS_RETURN));
		// if(vr_agr_tier == 0) { sword = sword + 1; if(vr_agr_code2 == WID_SWORD) { dual = dual + 1; } }
		if (G->vr_agr_tier == 0.0f)
		{
			sword = sword + 1.0f;
			if (G->vr_agr_code2 == 13.0f)
			{
				dual = dual + 1.0f;
			}
			// if(vr_agr_tier == 1) { xbow = xbow + 1; if(vr_agr_code2 == WID_SWORD && vr_agr_gunaxe) { xsword = xsword + 1; } }
		}
		if (G->vr_agr_tier == 1.0f)
		{
			xbow = xbow + 1.0f;
			if ((G->vr_agr_code2 == 13.0f) && G->vr_agr_gunaxe)
			{
				xsword = xsword + 1.0f;
			}
			// if(vr_agr_tier == 2) { saw = saw + 1; }
		}
		if (G->vr_agr_tier == 2.0f)
		{
			saw = saw + 1.0f;
		}
		// if(vr_agr_tier == 3)
		if (G->vr_agr_tier == 3.0f)
		{
			// gun = gun + 1;
			gun = gun + 1.0f;
			// if(!VR_RAT_Owned(vr_agr_code) || (VR_RAT_TierOf(vr_agr_code) == 3 && VR_RAT_RareEarly()))
			t0 = !qc::VR_RAT_Owned(G->vr_agr_code);
			if (!QI(t0))
			{
				t1 = qc::VR_RAT_TierOf(G->vr_agr_code) == 3.0f && qc::VR_RAT_RareEarly();
			}
			if (t0 || t1)
			{
				// unowned = unowned + 1;
				unowned = unowned + 1.0f;
			}
			// }
		}
		i = i + 1.0f;
	}
	// float ws = max(0, cvar_hget(cvarh_vr_rangedknights_w_sword));
	ws = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_rangedknights_w_sword));
	// float wx = (VR_AG_Decode(WID_ADCROSSBOW) && AD_Rules()) ? max(0, cvar_hget(cvarh_vr_rangedknights_w_crossbow)) : 0;
	t0 = qc::VR_AG_Decode(28.0f);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::AD_Rules();
	}
	if (t0 && F(OFS_RETURN))
	{
		t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_rangedknights_w_crossbow));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	wx = ternary;
	// float wc = VR_AG_Decode(WID_CHAINSAW) ? max(0, cvar_hget(cvarh_vr_rangedknights_w_chainsaw)) : 0;
	t0 = qc::VR_AG_Decode(14.0f) != 0.0f;
	if (QI(t0))
	{
		t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_rangedknights_w_chainsaw));
		ternary_77513 = t0;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	wc = ternary_77513;
	// float wg = VR_AKN_GunCount() > 0 ? max(0, cvar_hget(cvarh_vr_rangedknights_w_gun)) : 0;
	t0 = qc::VR_AKN_GunCount() > 0.0f;
	if (QI(t0))
	{
		t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_rangedknights_w_gun));
		ternary_77515 = t0;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	wg = ternary_77515;
	// float tot = max(0.001, ws + wx + wc + wg);
	tot = qbi::max_(0.00100000005f, ((ws + wx) + wc) + wg);
	// xbow, xsword));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74141, "vr_run_armed_check: knights' pool over %g: sword %g (two %g)..."), n, sword, dual, xbow, xsword));
	// dprint(sprintf("chainsaw %g, other gun %g (%g unowned or early; %g guns open)\n", saw, gun, unowned, VR_AKN_GunCount()));
	F(OFS_RETURN) = qc::VR_AKN_GunCount();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74142, "chainsaw %g, other gun %g (%g unowned or early; %g guns open..."), saw, gun, unowned, F(OFS_RETURN)));
	// VR_RAT_Share("knights: the sword", sword, n, ws / tot, 0.04);
	qc::VR_RAT_Share(QSTR(74143, "knights: the sword"), sword, n, ws / tot, 0.0399999991f);
	// VR_RAT_Share("knights: the crossbow", xbow, n, wx / tot, 0.03);
	qc::VR_RAT_Share(QSTR(74144, "knights: the crossbow"), xbow, n, wx / tot, 0.0299999993f);
	// VR_RAT_Share("knights: the chainsaw", saw, n, wc / tot, 0.02);
	qc::VR_RAT_Share(QSTR(74145, "knights: the chainsaw"), saw, n, wc / tot, 0.0199999996f);
	// VR_RAT_Share("knights: other guns", gun, n, wg / tot, 0.02);
	qc::VR_RAT_Share(QSTR(74146, "knights: other guns"), gun, n, wg / tot, 0.0199999996f);
	// if(sword >= 50)
	if (sword >= 50.0f)
	{
		// VR_RAT_Share("knights: two swords among the swords", dual, sword, VR_AGR_Unit(cvar_hget(cvarh_vr_rangedknights_dual)), 0.05);
		F(OFS_RETURN) = qc::VR_AGR_Unit(qbi::cvar_hget(G->cvarh_vr_rangedknights_dual));
		qc::VR_RAT_Share(QSTR(74147, "knights: two swords among the swords"), dual, sword, F(OFS_RETURN), 0.0500000007f);
	}
	// if(xbow >= 50)
	if (xbow >= 50.0f)
	{
		// VR_AGR_Unit(cvar_hget(cvarh_vr_rangedknights_xbow_sword)), 0.08);
		F(OFS_RETURN) = qc::VR_AGR_Unit(qbi::cvar_hget(G->cvarh_vr_rangedknights_xbow_sword));
		qc::VR_RAT_Share(QSTR(74148, "knights: crossbow and sword among the crossbows"), xsword, xbow, F(OFS_RETURN), 0.0799999982f);
	}
	// if(ws >= wx && ws >= wc && ws >= wg) // (the shipped weights; a test may set the sword's to 0)
	t0 = (ws >= wx) && (ws >= wc);
	if (t0 && (ws >= wg))
	{
		// VR_RAT_Expect("knights: the sword the most common", sword > xbow && sword > saw && sword > gun);
		t0 = (sword > xbow) && (sword > saw);
		qc::VR_RAT_Expect(QSTR(74149, "knights: the sword the most common"), float(t0 && (sword > gun)));
	}
	// if(!ww)
	if (!QI(ww))
	{
		// VR_RAT_Expect(sprintf("knights: other guns owned and in their map (%g not)", unowned), unowned == 0);
		QBUILTIN(qb::sprintf, QSTR(74150, "knights: other guns owned and in their map (%g not)"), unowned);
		qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float(unowned == 0.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(VR_RAT_RareEarly())
	t0 = qc::VR_RAT_RareEarly() != 0.0f;
	if (QI(t0))
	{
		// VR_RAT_Expect(sprintf("knights: Wild Weaponry: guns not owned or before their map (%g)", unowned), unowned > 0);
		QBUILTIN(qb::sprintf, QSTR(74151, "knights: Wild Weaponry: guns not owned or before their map (..."), unowned);
		qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float(unowned > 0.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_run_armed_test.qc:135
void VR_RAT_Grunts (float ww)
{
	QCPP_ENTERF(21345, 4);
	float n, unowned, early, i, t0;
	// float n = 800; // (a pick reads every tier's eligibility: fewer, or a runaway loop)
	n = 800.0f;
	// float unowned = 0;
	unowned = 0.0f;
	// float early = 0;
	early = 0.0f;
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// VR_AGR_Pick(VR_AM_GRUNT, VR_RAT_Seed(i));
		QSETV(OFS_RETURN, qc::VR_RAT_Seed(i));
		qc::VR_AGR_Pick(G->cVR_OffHand, QV(OFS_RETURN));
		// if(vr_agr_tier >= 2 && !VR_RAT_Owned(vr_agr_code))
		if (G->vr_agr_tier >= 2.0f && !qc::VR_RAT_Owned(G->vr_agr_code))
		{
			// unowned = unowned + 1;
			unowned = unowned + 1.0f;
		}
		// if(vr_agr_tier == 3 && VR_RAT_RareEarly())
		t0 = G->vr_agr_tier == 3.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_RAT_RareEarly();
		}
		if (t0 && F(OFS_RETURN))
		{
			// early = early + 1;
			early = early + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// cvar_hget(cvarh_vr_agrunt_repl_rare_map), VR_AGR_MapIndex()));
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_repl_rare_map);
	F(OFS_RETURN) = qc::VR_AGR_MapIndex();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74152, "vr_run_armed_check: grunts over %g: %g not owned, %g rare be..."), n, unowned, early, t0, F(OFS_RETURN)));
	// if(!ww)
	if (!QI(ww))
	{
		// VR_RAT_Expect(sprintf("grunts: every weapon owned, no rare before its map (%g, %g)", unowned, early), unowned == 0 && early == 0);
		QBUILTIN(qb::sprintf, QSTR(74153, "grunts: every weapon owned, no rare before its map (%g, %g)"), unowned, early);
		qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float((unowned == 0.0f) && (early == 0.0f)));
		// };
		QCPP_LEAVE(); return;
	}
	// VR_RAT_Expect(sprintf("grunts: Wild Weaponry: weapons not owned yet (%g)", unowned), unowned > 0);
	QBUILTIN(qb::sprintf, QSTR(74154, "grunts: Wild Weaponry: weapons not owned yet (%g)"), unowned);
	qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float(unowned > 0.0f));
	// if(VR_RAT_RareEarly())
	t0 = qc::VR_RAT_RareEarly() != 0.0f;
	if (QI(t0))
	{
		// VR_RAT_Expect(sprintf("grunts: Wild Weaponry: rare ones before their map (%g)", early), early > 0);
		QBUILTIN(qb::sprintf, QSTR(74155, "grunts: Wild Weaponry: rare ones before their map (%g)"), early);
		qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float(early > 0.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_run_armed_test.qc:169
void VR_RAT_Armour (float af)
{
	QCPP_ENTERF(21346, 2);
	float sk, c, want, ternary, seq, n, worn, i, t0, t4;
	glm::vec3 at;
	// float sk = max(0, min(3, floor(cvar_hget(cvarh_skill))));
	F(OFS_RETURN) = qbi::floor(qbi::cvar_hget(G->cvarh_skill));
	sk = qbi::max_(0.0f, qbi::min_(3.0f, F(OFS_RETURN)));
	// float c = min(1, max(0, VR_AgArmor_SkillValue(sk, 0)));
	F(OFS_RETURN) = qc::VR_AgArmor_SkillValue(sk, 0.0f);
	c = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// float want = af ? 1 - (1 - c) * (1 - min(1, max(0, cvar_hget(cvarh_vr_armoredfoes_chance)))) : c;
	if (af != 0.0f)
	{
		t0 = 1.0f - c;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_armoredfoes_chance);
		t4 = 1.0f - qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
		ternary = 1.0f - (t0 * t4);
	}
	else
	{
		ternary = c;
	}
	want = ternary;
	// float seq = vr_ar_seq;
	seq = G->vr_ar_seq;
	// float n = 2000;
	n = 2000.0f;
	// float worn = 0;
	worn = 0.0f;
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// at_x = i * 37.3;
		at.x = i * 37.2999992f;
		// at_y = i * 11.1;
		at.y = i * 11.1000004f;
		// at_z = 0;
		at.z = 0.0f;
		// VR_AgArmor_Roll(sk, at);
		qc::VR_AgArmor_Roll(sk, at);
		// if(vr_ar_roll_type > 0)
		if (G->vr_ar_roll_type > 0.0f)
		{
			// worn = worn + 1;
			worn = worn + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// vr_ar_seq = seq; // (the game's own sequence as it was)
	G->vr_ar_seq = seq;
	// VR_RAT_Share(sprintf("armour rolls on skill %g", sk), worn, n, want, 0.04);
	qc::VR_RAT_Share(QI(QBUILTINF(qb::sprintf, QSTR(74158, "armour rolls on skill %g"), sk)), worn, n, want, 0.0399999991f);
	// };
	QCPP_LEAVE(); return;
}

// vr_run_armed_test.qc:194
void VR_RAT_Map (float rk, float af)
{
	QCPP_ENTERF(21347, 8);
	float t2 = F(87718); // (read before written on a path: the VM's slot)
	float knights, ranged, takes, pending, armed, armoured, pick, ternary, t0, t1;
	int e;
	// float knights = 0;
	knights = 0.0f;
	// float ranged = 0;
	ranged = 0.0f;
	// float takes = 0;
	takes = 0.0f;
	// float pending = 0;
	pending = 0.0f;
	// float armed = 0;
	armed = 0.0f;
	// float armoured = 0;
	armoured = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.vr_ag && e.health > 0)
		t0 = E(e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// armed = armed + 1;
			armed = armed + 1.0f;
			// if(e.vr_ar_type > 0)
			if (E(e)->vr_ar_type > 0.0f)
			{
				// armoured = armoured + 1;
				armoured = armoured + 1.0f;
			}
			// if(e.vr_agr_pending)
			if (E(e)->vr_agr_pending != 0.0f)
			{
				// pending = pending + 1;
				pending = pending + 1.0f;
			}
			// if(VR_AKN_IsKnight(e.vr_ag_kind))
			t0 = qc::VR_AKN_IsKnight(E(e)->vr_ag_kind) != 0.0f;
			if (QI(t0))
			{
				// knights = knights + 1;
				knights = knights + 1.0f;
				// if((e.vr_ag_prop && e.vr_ag_wid != WID_SWORD) || (e.vr_ag_prop2 && e.vr_ag_wid2 != WID_SWORD))
				t0 = QF(E(e)->vr_ag_prop);
				if (QI(t0))
				{
					t1 = E(e)->vr_ag_wid != 13.0f;
				}
				t0 = t0 && t1;
				if (!QI(t0))
				{
					t1 = QF(E(e)->vr_ag_prop2);
					if (QI(t1))
					{
						t2 = E(e)->vr_ag_wid2 != 13.0f;
					}
					t1 = t1 && t2;
				}
				if (t0 || t1)
				{
					// ranged = ranged + 1;
					ranged = ranged + 1.0f;
				}
				// if(VR_AM_Takes(e, WID_SHOTGUN))
				t0 = qc::VR_AM_Takes(e, 4.0f) != 0.0f;
				if (QI(t0))
				{
					// takes = takes + 1;
					takes = takes + 1.0f;
				}
				// e = nextent(e);
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// armed, armoured, knights, ranged, takes, pending));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74159, "vr_run_armed_check: the map: %g armed (%g armoured), %g knig..."), armed, armoured, knights, ranged, takes, pending));
	// VR_RAT_Expect("the map: every armed humanoid rolled", pending == 0);
	qc::VR_RAT_Expect(QSTR(74160, "the map: every armed humanoid rolled"), float(pending == 0.0f));
	// if(!rk)
	if (!QI(rk))
	{
		// VR_RAT_Expect("the map: knights hold swords only", ranged == 0);
		qc::VR_RAT_Expect(QSTR(74161, "the map: knights hold swords only"), float(ranged == 0.0f));
		// else if(cvar_hget(cvarh_vr_rangedknights_w_sword) <= 0 && knights > 0)
	}
	else
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_rangedknights_w_sword) <= 0.0f;
		if (t0 && (knights > 0.0f))
		{
			// VR_RAT_Expect(sprintf("the map: no sword weight: every knight holds a gun or the chainsaw (%g of %g)", ranged, knights),
			QBUILTIN(qb::sprintf, QSTR(74162, "the map: no sword weight: every knight holds a gun or the ch..."), ranged, knights);
			// ranged == knights);
			qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float(ranged == knights));
		}
		// float pick = cvar_hget(cvarh_vr_agknight_ranged_pickup);
	}
	pick = qbi::cvar_hget(G->cvarh_vr_agknight_ranged_pickup);
	// VR_RAT_Expect(sprintf("the map: knights take guns up as the run says (%g of %g)", takes, knights),
	// takes == ((rk || pick) ? knights : 0));
	t0 = QBUILTINF(qb::sprintf, QSTR(74163, "the map: knights take guns up as the run says (%g of %g)"), takes, knights);
	if (rk || pick)
	{
		ternary = knights;
	}
	else
	{
		ternary = 0.0f;
	}
	qc::VR_RAT_Expect(QI(t0), float(takes == ternary));
	// if(af && armed >= 6)
	if (af && (armed >= 6.0f))
	{
		// VR_RAT_Expect(sprintf("the map: Armored Foes: most armoured (%g of %g)", armoured, armed), armoured * 2 > armed);
		QBUILTIN(qb::sprintf, QSTR(74164, "the map: Armored Foes: most armoured (%g of %g)"), armoured, armed);
		qc::VR_RAT_Expect(QI(F(OFS_RETURN)), float((armoured * 2.0f) > armed));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_run_armed_test.qc:253
float VR_Run_ArmedCheck1 (float, float ww, float)
{
	QCPP_ENTERF(21348, 2);
	// float(float rk, float ww, float af) VR_Run_ArmedCheck1 = { VR_Test_Begin("vr_run_armed_check"); VR_RAT_Knights(ww); return vr_test_fail == 0; };
	qc::VR_Test_Begin(QSTR(74165, "vr_run_armed_check"));
	qc::VR_RAT_Knights(ww);
	return QRET(G->vr_test_fail == 0.0f);
}

// vr_run_armed_test.qc:254
float VR_Run_ArmedCheck2 (float, float ww, float)
{
	QCPP_ENTERF(21349, 2);
	// float(float rk, float ww, float af) VR_Run_ArmedCheck2 = { VR_Test_Begin("vr_run_armed_check"); VR_RAT_Grunts(ww); return vr_test_fail == 0; };
	qc::VR_Test_Begin(QSTR(74165, "vr_run_armed_check"));
	qc::VR_RAT_Grunts(ww);
	return QRET(G->vr_test_fail == 0.0f);
}

// vr_run_armed_test.qc:255
float VR_Run_ArmedCheck3 (float, float, float af)
{
	QCPP_ENTERF(21350, 2);
	// float(float rk, float ww, float af) VR_Run_ArmedCheck3 = { VR_Test_Begin("vr_run_armed_check"); VR_RAT_Armour(af); return vr_test_fail == 0; };
	qc::VR_Test_Begin(QSTR(74165, "vr_run_armed_check"));
	qc::VR_RAT_Armour(af);
	return QRET(G->vr_test_fail == 0.0f);
}

// vr_run_armed_test.qc:256
float VR_Run_ArmedCheck4 (float rk, float, float af)
{
	QCPP_ENTERF(21351, 2);
	// float(float rk, float ww, float af) VR_Run_ArmedCheck4 = { VR_Test_Begin("vr_run_armed_check"); VR_RAT_Map(rk, af); return vr_test_fail == 0; };
	qc::VR_Test_Begin(QSTR(74165, "vr_run_armed_check"));
	qc::VR_RAT_Map(rk, af);
	return QRET(G->vr_test_fail == 0.0f);
}

// vr_run_armed_test.qc:263
float VR_Run_ElitesCheck (float ae, float, float)
{
	QCPP_ENTERF(21352, 2);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float armed, elites, others, otherElites, pending, ternary_77510, hold0, roll0, arena, preset, tools, map, t0;
	int probe, e, ternary;
	// VR_Test_Begin("vr_run_elites_check");
	qc::VR_Test_Begin(QSTR(74166, "vr_run_elites_check"));
	// float armed = 0, elites = 0, others = 0, otherElites = 0, pending = 0;
	armed = 0.0f;
	elites = 0.0f;
	others = 0.0f;
	otherElites = 0.0f;
	pending = 0.0f;
	// entity probe = world;
	probe = G->world;
	// for(e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(!(e.flags & FL_MONSTER) || e.health <= 0)
		t0 = !(float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		if (!QI(t0))
		{
			t1 = E(e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// continue;
			// if(e.vr_ag)
		}
		else if (E(e)->vr_ag != 0.0f)
		{
			// armed = armed + 1;
			armed = armed + 1.0f;
			// elites = elites + ((e.vr_attrs & VR_ATTR_ELITE) != 0);
			elites = elites + ((float)((int)E(e)->vr_attrs & (int)G->VR_ATT_DAGGER_) != 0.0f);
			// pending = pending + (e.vr_agr_pending != 0);
			pending = pending + (E(e)->vr_agr_pending != 0.0f);
			// probe = probe ? probe : e;
			if (probe)
			{
				ternary = probe;
			}
			else
			{
				ternary = e;
			}
			probe = ternary;
			// else
			// others = others + 1;
		}
		else
		{
			others = others + 1.0f;
			// otherElites = otherElites + ((e.vr_attrs & VR_ATTR_ELITE) != 0);
			otherElites = otherElites + ((float)((int)E(e)->vr_attrs & (int)G->VR_ATT_DAGGER_) != 0.0f);
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// VR_Test_Check(armed > 0 && pending == 0, sprintf("the map: %g armed humanoids, %g still to roll", armed, pending));
	t1 = pending == 0.0f;
	t0 = (armed > 0.0f) && t1;
	QBUILTIN(qb::sprintf, QSTR(74167, "the map: %g armed humanoids, %g still to roll"), armed, pending);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(elites == (ae ? armed : 0), sprintf("the map: %g of %g armed humanoids elite (all elites %g)", elites, armed, ae));
	if (ae != 0.0f)
	{
		ternary_77510 = armed;
	}
	else
	{
		ternary_77510 = 0.0f;
	}
	t0 = elites == ternary_77510;
	QBUILTIN(qb::sprintf, QSTR(74168, "the map: %g of %g armed humanoids elite (all elites %g)"), elites, armed, ae);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(otherElites == 0, sprintf("the map: %g of its %g other monsters elite", otherElites, others));
	t0 = otherElites == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74169, "the map: %g of its %g other monsters elite"), otherElites, others);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// if(probe)
	if (probe)
	{
		// float hold0 = vr_agr_hold, roll0 = vr_ar_hold_roll;
		hold0 = G->vr_agr_hold;
		roll0 = G->vr_ar_hold_roll;
		// vr_agr_hold = 0;
		G->vr_agr_hold = 0.0f;
		// vr_ar_hold_roll = 1;
		G->vr_ar_hold_roll = 1.0f;
		// float arena = VR_Run_ForcesElite(probe);
		arena = qc::VR_Run_ForcesElite(probe);
		// vr_agr_hold = 1;
		G->vr_agr_hold = 1.0f;
		// float preset = VR_Run_ForcesElite(probe);
		preset = qc::VR_Run_ForcesElite(probe);
		// vr_ar_hold_roll = 0;
		G->vr_ar_hold_roll = 0.0f;
		// float tools = VR_Run_ForcesElite(probe);
		tools = qc::VR_Run_ForcesElite(probe);
		// vr_agr_hold = 0;
		G->vr_agr_hold = 0.0f;
		// float map = VR_Run_ForcesElite(probe);
		map = qc::VR_Run_ForcesElite(probe);
		// vr_agr_hold = hold0;
		G->vr_agr_hold = hold0;
		// vr_ar_hold_roll = roll0;
		G->vr_ar_hold_roll = roll0;
		// VR_Test_Check(arena == (ae != 0) && preset == (ae != 0) && map == (ae != 0) && !tools,
		t0 = arena == (ae != 0.0f);
		if (QI(t0))
		{
			t1 = preset == (ae != 0.0f);
		}
		t0 = (t0 && t1) && map == (ae != 0.0f);
		t0 = t0 && (!tools);
		// map, tools, ae));
		QBUILTIN(qb::sprintf, QSTR(74170, "the hook: an arena wave's %g, a preset wave's %g, the map's ..."), arena, preset, map, tools, ae);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	}
	// return vr_test_fail == 0;
	return QRET(G->vr_test_fail == 0.0f);
}

// vr_run_armed_test.qc:315
float VR_Classic_Check (float, float, float)
{
	QCPP_ENTERF(21353, 2);
	float t1 = F(77510); // (read before written on a path: the VM's slot)
	float modes, wid, grunts, armed, t0;
	int pl, ternary, e;
	// VR_Test_Begin("vr_gameplay_classic_check");
	qc::VR_Test_Begin(QSTR(74171, "vr_gameplay_classic_check"));
	// float modes = 0;
	modes = 0.0f;
	// for(wid = 1; wid <= 40; wid = wid + 1)
	wid = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(wid <= 40.0f)) break;
		// modes = modes + VR_Reload_ModeOf(wid);
		modes = modes + qc::VR_Reload_ModeOf(wid);
		// }
		wid = wid + 1.0f;
	}
	// VR_Test_Check(modes == 0, sprintf("no gun has a reloading mode (sum %g)", modes));
	t0 = modes == 0.0f;
	QBUILTIN(qb::sprintf, QSTR(74172, "no gun has a reloading mode (sum %g)"), modes);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(VR_Reload_ModeOf(WID_SHOTGUN) == 0 && VR_Reload_ModeOf(WID_ROCKET_LAUNCHER) == 0 &&
	t0 = qc::VR_Reload_ModeOf(4.0f) == 0.0f;
	if (QI(t0))
	{
		t1 = qc::VR_Reload_ModeOf(10.0f) == 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Reload_ModeOf(WID_REVOLVER) == 0, "the shotgun, rocket launcher and revolver fire from the reserve");
		t1 = qc::VR_Reload_ModeOf(31.0f) == 0.0f;
	}
	qc::VR_Test_Check(float(t0 && t1), QSTR(74173, "the shotgun, rocket launcher and revolver fire from the rese..."));
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_Test_Check(pl != world && !VRIsWeaponReloadingEnabled(pl),
	t0 = pl != G->world && !qc::VRIsWeaponReloadingEnabled(pl);
	// sprintf("the player reloads nothing (%s play)", (pl != world && VR_FlatPlay(pl)) ? "flat-screen" : "VR"));
	t1 = pl != G->world;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_FlatPlay(pl);
	}
	if (t1 && F(OFS_RETURN))
	{
		ternary = QSTR(59562, "flat-screen");
	}
	else
	{
		ternary = QSTR(57421, "VR");
	}
	QBUILTIN(qb::sprintf, QSTR(74174, "the player reloads nothing (%s play)"), ternary);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(cvar_hget(cvarh_vr_grunt_burst) == 0, "no burst rifle grunts");
	qc::VR_Test_Check(float(qbi::cvar_hget(G->cvarh_vr_grunt_burst) == 0.0f), QSTR(74175, "no burst rifle grunts"));
	// float grunts = 0;
	grunts = 0.0f;
	// float armed = 0;
	armed = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.health > 0)
		if (E(e)->health > 0.0f)
		{
			// if(e.vr_ag)
			if (E(e)->vr_ag != 0.0f)
			{
				// armed = armed + 1;
				armed = armed + 1.0f;
			}
			// if(e.classname == "monster_army")
			if (QCPP_SEQ(E(e)->classname, QSTR(53651, "monster_army")))
			{
				// grunts = grunts + 1;
				grunts = grunts + 1.0f;
			}
			// e = nextent(e);
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// dprint(sprintf("vr_gameplay_classic_check: the map: %g grunts, %g armed humanoids\n", grunts, armed));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74176, "vr_gameplay_classic_check: the map: %g grunts, %g armed huma..."), grunts, armed));
	// VR_Test_Check(armed == 0, "no armed humanoid in the map");
	qc::VR_Test_Check(float(armed == 0.0f), QSTR(74177, "no armed humanoid in the map"));
	// VR_Test_Check(grunts > 0, "the map's grunts are the original monster_army");
	qc::VR_Test_Check(float(grunts > 0.0f), QSTR(74178, "the map's grunts are the original monster_army"));
	// return vr_test_fail == 0;
	return QRET(G->vr_test_fail == 0.0f);
}

// vr_run_armed_test.qc:363
float VR_Classic_DropCheck (float, float, float)
{
	QCPP_ENTERF(21354, 2);
	float t1 = F(77519); // (read before written on a path: the VM's slot)
	float t2 = F(77520); // (read before written on a path: the VM's slot)
	float held, scenery, takeable, lying, packs, burst, clip, left, after, t0;
	int pl, g_, e, oldSelf;
	glm::vec3 at;
	// VR_Test_Begin("classicdrop");
	qc::VR_Test_Begin(QSTR(74179, "classicdrop"));
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// float held = cvar_hget(cvarh_vr_enemy_held_drops);
	held = qbi::cvar_hget(G->cvarh_vr_enemy_held_drops);
	// entity g = world;
	g_ = G->world;
	// entity e = find(world, classname, "monster_army");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53651, "monster_army"));
	// while(e)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(pl != world && e.health > 0 && !e.vr_ag && (g == world || vlen(e.origin - pl.origin) < vlen(g.origin - pl.origin)))
		t0 = pl != G->world;
		if (QI(t0))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(e)->vr_ag;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = g_ == G->world;
			if (!QI(t1))
			{
				t2 = qbi::vlen(E(e)->origin - E(pl)->origin);
				t2 = t2 < qbi::vlen(E(g_)->origin - E(pl)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// g = e;
			g_ = e;
		}
		// e = find(e, classname, "monster_army");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53651, "monster_army"));
	}
	// }
	// VR_Test_Check(pl != world && g != world, "a live plain grunt in the map");
	qc::VR_Test_Check(float(float(pl != G->world) && float(g_ != G->world)), QSTR(74180, "a live plain grunt in the map"));
	// if(pl == world || g == world)
	t1 = g_ == G->world;
	if ((pl == G->world) || t1)
	{
		// return vr_test_fail * 1000 + vr_test_pass;
		return QRET((G->vr_test_fail * 1000.0f) + G->vr_test_pass);
	}
	// float scenery = vr_held_scenery_n;
	scenery = G->vr_held_scenery_n;
	// vector at = g.origin;
	at = E(g_)->origin;
	// T_Damage(g, pl, pl, 5000); // (gibbed: its gun and its backpack at once)
	qc::T_Damage(g_, pl, pl, 5000.0f);
	// float takeable = 0;
	takeable = 0.0f;
	// float lying = 0;
	lying = 0.0f;
	// float packs = 0;
	packs = 0.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(vlen(e.origin - at) > 160)
		t0 = qbi::vlen(E(e)->origin - at) > 160.0f;
		if (QI(t0))
		{
			// continue;
			// if(e.classname == "thrown_weapon" && e.weapon == WID_GRUNTGUN)
		}
		else
		{
			t0 = QCPP_SEQ(E(e)->classname, QSTR(53762, "thrown_weapon"));
			if (QI(t0))
			{
				t1 = E(e)->weapon == 15.0f;
			}
			if (t0 && t1)
			{
				// if(e.vr_drop_fade > 0 && e.handtouch == SUB_Null && !(e.flags & FL_FORCEGRABBABLE)) { lying = lying + 1; }
				t0 = E(e)->vr_drop_fade > 0.0f;
				if (QI(t0))
				{
					t1 = E(e)->handtouch == G->SUB_Null;
				}
				t0 = t0 && t1;
				if (QI(t0))
				{
					t1 = !(float)((int)E(e)->flags & (int)G->FL_FORCEGRABBABLE_);
				}
				if (t0 && t1)
				{
					lying = lying + 1.0f;
					// else if(e.vr_drop_fade == 0) { takeable = takeable + 1; }
				}
				else if (E(e)->vr_drop_fade == 0.0f)
				{
					takeable = takeable + 1.0f;
				}
				// if(e.model == "progs/backpack.mdl")
			}
			if (QCPP_SEQ(E(e)->model, QSTR(54033, "progs/backpack.mdl")))
			{
				// packs = packs + 1;
				packs = packs + 1.0f;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// held, at, takeable, lying, packs));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(74181, "classicdrop: vr_enemy_held_drops %g: grunt gibbed at %v: %g ..."), held, at, takeable, lying, packs));
	// VR_Test_Check(g.health <= 0, "the grunt died");
	qc::VR_Test_Check(float(E(g_)->health <= 0.0f), QSTR(74182, "the grunt died"));
	// VR_Test_Check(packs >= 1, "its backpack fell (Quake's ammo)");
	qc::VR_Test_Check(float(packs >= 1.0f), QSTR(74183, "its backpack fell (Quake's ammo)"));
	// if(held)
	if (held != 0.0f)
	{
		// VR_Test_Check(takeable == 1 && lying == 0 && vr_held_scenery_n == scenery, "its burst rifle fell, to be taken");
		t0 = (takeable == 1.0f) && (lying == 0.0f);
		t1 = G->vr_held_scenery_n == scenery;
		qc::VR_Test_Check(float(t0 && t1), QSTR(74184, "its burst rifle fell, to be taken"));
		// else
		// VR_Test_Check(takeable == 0, "no weapon to take (Classic: enemies drop no weapons)");
	}
	else
	{
		qc::VR_Test_Check(float(takeable == 0.0f), QSTR(74185, "no weapon to take (Classic: enemies drop no weapons)"));
		// VR_Test_Check(lying == 1 && vr_held_scenery_n == scenery + 1, "its gun fell as scenery (its death frames have none)");
		t0 = lying == 1.0f;
		if (QI(t0))
		{
			t1 = G->vr_held_scenery_n == (scenery + 1.0f);
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(74186, "its gun fell as scenery (its death frames have none)"));
		// float burst = cvar_hget(cvarh_vr_grunt_burst);
	}
	burst = qbi::cvar_hget(G->cvarh_vr_grunt_burst);
	// cvar_set("vr_grunt_burst", "0");
	QBUILTIN(qb::cvar_set, QSTR(52408, "vr_grunt_burst"), QSTR(53525, "0"));
	// entity oldSelf = self;
	oldSelf = G->self;
	// self = pl;
	G->self = pl;
	// VRGiveEntWeapon(self, cVR_MainHand, WID_GRUNTGUN, 0, WeaponIdToBaseClipSize(WID_GRUNTGUN));
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(15.0f);
	qc::VRGiveEntWeapon(G->self, G->TRUE_, 15.0f, 0.0f, F(OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor(G->TRUE_);
	// float clip = VRGetEntWeaponClip(pl, cVR_MainHand);
	clip = qc::VRGetEntWeaponClip(pl, G->TRUE_);
	// self.attack_finished = 0;
	QSETF(G->self, fld::attack_finished, 751639, 0.0f);
	// VR_EnemyGun_Attack(cVR_MainHand, WID_GRUNTGUN, 0, &self.attack_finished);
	t0 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 751641));
	qc::VR_EnemyGun_Attack(G->TRUE_, 15.0f, 0.0f, QI(t0));
	// float left = VR_GetBurstLeft(cVR_MainHand);
	left = qc::VR_GetBurstLeft(G->TRUE_);
	// float after = VRGetEntWeaponClip(pl, cVR_MainHand);
	after = qc::VRGetEntWeaponClip(pl, G->TRUE_);
	// VR_SetBurst(cVR_MainHand, 0, 0);
	qc::VR_SetBurst(G->TRUE_, 0.0f, 0.0f);
	// self = oldSelf;
	G->self = oldSelf;
	// cvar_set("vr_grunt_burst", ftos(burst));
	QBUILTIN(qb::ftos, burst);
	QBUILTIN(qb::cvar_set, QSTR(52408, "vr_grunt_burst"), F(OFS_RETURN));
	// VR_Test_Check(clip >= VR_BURST_ROUNDS && clip == VR_GruntGun_ClipSize() && clip == rint(clip / VR_BURST_ROUNDS) * VR_BURST_ROUNDS,
	t0 = clip >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = clip == qc::VR_GruntGun_ClipSize();
	}
	t0 = (t0 && t1) && clip == (qbi::rint(clip / G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sprintf("vr_grunt_burst 0: a burst rifle's clip is rounds, a multiple of 3 (%g)", clip));
	QBUILTIN(qb::sprintf, QSTR(74187, "vr_grunt_burst 0: a burst rifle's clip is rounds, a multiple..."), clip);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(left == VR_BURST_ROUNDS - 1 && after == clip - 1,
	t0 = left == 2.0f && after == (clip - 1.0f);
	// sprintf("vr_grunt_burst 0: a pull begins a burst (%g more to come, %g of %g left), not a shotgun's shot", left, after, clip));
	QBUILTIN(qb::sprintf, QSTR(74188, "vr_grunt_burst 0: a pull begins a burst (%g more to come, %g..."), left, after, clip);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(VR_EnemyGun_Name(WID_GRUNTGUN) == "Burst Rifle", "it is named the burst rifle");
	qc::VR_Test_Check(float(QCPP_SEQ(qc::VR_EnemyGun_Name(15.0f), QSTR(54132, "Burst Rifle"))), QSTR(74189, "it is named the burst rifle"));
	// return vr_test_fail * 1000 + vr_test_pass;
	return QRET((G->vr_test_fail * 1000.0f) + G->vr_test_pass);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RAT_Expect ()
{
	float *const qg = qcvm->globals;
	qc::VR_RAT_Expect (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_RAT_Share ()
{
	float *const qg = qcvm->globals;
	qc::VR_RAT_Share (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_RAT_Seed ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RAT_Seed (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_RAT_Owned ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RAT_Owned (F(OFS_PARM0));
}
void VR_RAT_TierOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RAT_TierOf (F(OFS_PARM0));
}
void VR_RAT_RareEarly ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RAT_RareEarly ();
}
void VR_RAT_Knights ()
{
	float *const qg = qcvm->globals;
	qc::VR_RAT_Knights (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RAT_Grunts ()
{
	float *const qg = qcvm->globals;
	qc::VR_RAT_Grunts (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RAT_Armour ()
{
	float *const qg = qcvm->globals;
	qc::VR_RAT_Armour (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RAT_Map ()
{
	float *const qg = qcvm->globals;
	qc::VR_RAT_Map (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Run_ArmedCheck1 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_ArmedCheck1 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Run_ArmedCheck2 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_ArmedCheck2 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Run_ArmedCheck3 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_ArmedCheck3 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Run_ArmedCheck4 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_ArmedCheck4 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Run_ElitesCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Run_ElitesCheck (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Classic_Check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Classic_Check (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Classic_DropCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Classic_DropCheck (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct

#endif // QVR_TESTS
