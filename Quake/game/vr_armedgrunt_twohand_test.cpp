// vr_armedgrunt_twohand_test.cpp -- the game code of QuakeC's vr_armedgrunt_twohand_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_funcs.h"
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
constexpr int weapon2 = 125;
constexpr int velocity = 16;
constexpr int offhandpos = 242;
constexpr int offhandvel = 248;
constexpr int mh_thing = 1181;
constexpr int mh_time = 1178;
constexpr int mh_fast = 1329;
constexpr int mh_vfar_last = 1301;
constexpr int vrbits0 = 343;
constexpr int vr_ag_knock_off = 4112;
constexpr int offhand_lastreleasetime = 569;
constexpr int mainhand_lastreleasetime = 570;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int localcmd = 39;
} // namespace qb
} // namespace

namespace qc
{

// vr_armedgrunt_twohand_test.qc:34
void VR_AG2_Print (int s)
{
	QCPP_ENTERF(20987, 3);
	// void(string s) VR_AG2_Print = { bprint(sprintf("agtwo: %s\n", s)); };
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(72950, "agtwo: %s\n"), s));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_twohand_test.qc:38
void VR_AG2_Pull (float m, float o)
{
	QCPP_ENTERF(20988, 2);
	// cvar_set("vr_mock_hand_pull", ftos(m));
	QBUILTIN(qb::ftos, m);
	QBUILTIN(qb::cvar_set, QSTR(52680, "vr_mock_hand_pull"), F(OFS_RETURN));
	// cvar_set("vr_mock_hand_pull_off", ftos(o));
	QBUILTIN(qb::ftos, o);
	QBUILTIN(qb::cvar_set, QSTR(72951, "vr_mock_hand_pull_off"), F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_twohand_test.qc:45
void VR_AG2_Fresh ()
{
	QCPP_ENTERF(20989, 2);
	float ternary;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear();
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand(p);
	// p.weapon2 = WID_FIST;
	QSETF(p, fld::weapon2, 716874, 0.0f);
	// VR_AG2_Pull(0, 0);
	qc::VR_AG2_Pull(0.0f, 0.0f);
	// cvar_set("vr_mock_hand_lift", "0");
	QBUILTIN(qb::cvar_set, QSTR(52679, "vr_mock_hand_lift"), QSTR(53518, "0"));
	// if(vr_ag2_phase == 0)
	if (G->vr_ag2_phase == 0.0f)
	{
		// vr_ag2_start = p.origin;
		G->vr_ag2_start = E(p)->origin;
		// else
		// setorigin(p, vr_ag2_start);
	}
	else
	{
		QBUILTIN(qb::setorigin, p, G->vr_ag2_start);
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 716889, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_agt_grunt =VR_AGT_Spawn(vr_ag2_phase == 6 ? WID_SWORD : WID_SHOTGUN, 60);
	}
	if (G->vr_ag2_phase == 6.0f)
	{
		ternary = 13.0f;
	}
	else
	{
		ternary = 4.0f;
	}
	G->vr_agt_grunt = qc::VR_AGT_Spawn(ternary, 60.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_twohand_test.qc:69
float VR_AG2_OffStrike (int g_, int p, float sp)
{
	QCPP_ENTERF(20990, 3);
	int pl, was, b;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player;
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine(p);
	// pl.offhandpos = (vr_ag_wa + vr_ag_wb) * 0.5;
	QSETV3(pl, fld::offhandpos, 716906, (G->vr_ag_wa + G->vr_ag_wb) * 0.5f);
	// makevectors(pl.angles);
	QBUILTIN(qb::makevectors, E(pl)->angles);
	// pl.offhandvel = v_forward * sp; // (metres a second)
	QSETV3(pl, fld::offhandvel, 716911, G->v_forward * sp);
	// pl.velocity = '0 0 0';
	QSETV3(pl, fld::velocity, 716913, glm::vec3(0.0f, 0.0f, 0.0f));
	// entity was = self;
	was = G->self;
	// self = pl;
	G->self = pl;
	// entity b = VR_Blow(cVR_OffHand);
	b = qc::VR_Blow(G->cVR_OffHand);
	// self = was;
	G->self = was;
	// b.mh_thing = VR_MTHING_FIST;
	QSETF(b, fld::mh_thing, 716921, 0.0f);
	// b.mh_time = time;
	QSETF(b, fld::mh_time, 716923, G->time);
	// b.mh_fast = sp;
	QSETF(b, fld::mh_fast, 716925, sp);
	// b.mh_vfar_last = v_forward * sp;
	QSETV3(b, fld::mh_vfar_last, 716928, G->v_forward * sp);
	// pl.vrbits0 = pl.vrbits0 | QVR_VRBITS0_OFFHAND_GRABBING;
	QSETF(pl, fld::vrbits0, 716932, (float)((int)E(pl)->vrbits0 | (int)G->VR_ATT_DAGGER_));
	// pl.vr_ag_knock_off = 0;
	QSETF(pl, fld::vr_ag_knock_off, 716934, 0.0f);
	// return VR_AG_WeaponStruck(g, p);
	return QRET(qc::VR_AG_WeaponStruck(g_, p));
}

// vr_armedgrunt_twohand_test.qc:90
void VR_AG2_Frame ()
{
	QCPP_ENTERF(20991, 5);
	float t2 = F(77515); // (read before written on a path: the VM's slot)
	float ph, ternary_77490, slow, hard, ternary_77493, rate, ternary_77499, pull, ternary_77501, got, ternary_77503, won, ternary_77505, took, ternary_77507, t0, t1;
	int p, g_, ternary, ternary_77486, ternary_77494, ternary_77495, ternary_77496, ternary_77497, what, ternary_77509, ternary_77510, ternary_77511, ternary_77512;
	glm::vec3 ternary_77487;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// float ph = vr_ag2_phase;
	ph = G->vr_ag2_phase;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(ph == 0)
		if (ph == 0.0f)
		{
			// vr_ag2_keep_drop = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_ag2_keep_drop = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_drop);
			// vr_ag2_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
			G->vr_ag2_keep_scale = qbi::cvar_hget(G->cvarh_vr_agrunt_tug_downed_scale);
			// cvar_set("vr_agrunt_fall_drop", "0"); // (knocked down: it keeps it, for the tug)
			QBUILTIN(qb::cvar_set, QSTR(51265, "vr_agrunt_fall_drop"), QSTR(53518, "0"));
			// cvar_set("vr_agrunt_tug_downed_scale", "0.5");
			QBUILTIN(qb::cvar_set, QSTR(51450, "vr_agrunt_tug_downed_scale"), QSTR(58898, "0.5"));
		}
		// if(ph > 6)
		if (ph > 6.0f)
		{
			// cvar_set("vr_agrunt_fall_drop", ftos(vr_ag2_keep_drop));
			QBUILTIN(qb::ftos, G->vr_ag2_keep_drop);
			QBUILTIN(qb::cvar_set, QSTR(51265, "vr_agrunt_fall_drop"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_ag2_keep_scale));
			QBUILTIN(qb::ftos, G->vr_ag2_keep_scale);
			QBUILTIN(qb::cvar_set, QSTR(51450, "vr_agrunt_tug_downed_scale"), F(OFS_RETURN));
			// VR_AG2_Pull(0, 0);
			qc::VR_AG2_Pull(0.0f, 0.0f);
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// vr_ag2_phase = 0;
			G->vr_ag2_phase = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51434, "vr_agrunt_test"), QSTR(53518, "0"));
			// return;
			QCPP_LEAVE(); return;
		}
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab by the hands' own touches: the test's grabs)
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(53518, "0"));
		// VR_AG2_Fresh();
		qc::VR_AG2_Fresh();
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < vr_agt_until && vr_agt_step != 4 && vr_agt_step != 5) { return; }
	t0 = (G->time < G->vr_agt_until) && (G->vr_agt_step != 4.0f);
	t1 = G->vr_agt_step != 5.0f;
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt(g_);
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight(p, E(E(g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(ph >= 4)
		if (ph >= 4.0f)
		{
			// makevectors('0 1 0' * g.angles_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
			// VR_Knockdown_Stagger(g, v_forward * -1, 0.5, 0.95); // (as test 23)
			qc::VR_Knockdown_Stagger(g_, G->v_forward * -1.0f, 0.5f, 0.949999988f);
			// if(ph >= 5) { VR_Knockdown_Start(g); }
			if (ph >= 5.0f)
			{
				qc::VR_Knockdown_Start(g_);
			}
			// if(ph < 4) { VR_AGPT_ToHand(g, p); }
		}
		if (ph < 4.0f)
		{
			qc::VR_AGPT_ToHand(g_, p);
			// else { cvar_set("vr_mock_hand_lift", "0"); localcmd("vr_mock_hand_to main agweapon 0.5\n"); }
		}
		else
		{
			QBUILTIN(qb::cvar_set, QSTR(52679, "vr_mock_hand_lift"), QSTR(53518, "0"));
			QBUILTIN(qb::localcmd, QSTR(72952, "vr_mock_hand_to main agweapon 0.5\n"));
			// if(ph == 1 || ph == 3) { localcmd("vr_mock_hand_to off agweapon 0.85\n"); }
		}
		if ((ph == 1.0f) || (ph == 3.0f))
		{
			QBUILTIN(qb::localcmd, QSTR(72953, "vr_mock_hand_to off agweapon 0.85\n"));
		}
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.15;
		G->vr_agt_until = G->time + 0.150000006f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// cvar_set("vr_agrunt_disarm_yank", "1");
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(54846, "1"));
		// VR_AG_GrabBy(g, p, cVR_MainHand);
		qc::VR_AG_GrabBy(g_, p, G->TRUE_);
		// if((ph == 1 || ph == 3) && g.vr_ag_tug_pl == p)
		t1 = ph == 3.0f;
		t0 = (ph == 1.0f) || t1;
		if (QI(t0))
		{
			t1 = E(g_)->vr_ag_tug_pl == p;
		}
		if (t0 && t1)
		{
			// VR_AG_GrabBy(g, p, cVR_OffHand);
			qc::VR_AG_GrabBy(g_, p, G->cVR_OffHand);
		}
		// if(ph <= 3)
		if (ph <= 3.0f)
		{
			// VR_AGT_Check(sprintf("two %g: begun: tug %g, second hand %g:", ph, g.vr_ag_tug_pl == p,
			// g.vr_ag_tug_two), g.vr_ag_tug_pl == p && g.vr_ag_tug_two == (ph == 1 || ph == 3));
			QBUILTIN(qb::sprintf, QSTR(72954, "two %g: begun: tug %g, second hand %g:"), ph, float(E(g_)->vr_ag_tug_pl == p), E(g_)->vr_ag_tug_two);
			t0 = E(g_)->vr_ag_tug_pl == p;
			t1 = F(OFS_RETURN);
			if (QI(t0))
			{
				t2 = E(g_)->vr_ag_tug_two == ((ph == 1.0f) || (ph == 3.0f));
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && t2));
			// else
			// ph == 4 ? "staggering" : "knocked down", g.vr_ag_tug_pl == p, g.vr_ag_tug_down,
		}
		else
		{
			if (ph == 4.0f)
			{
				ternary = QSTR(59341, "staggering");
			}
			else
			{
				ternary = QSTR(58542, "knocked down");
			}
			t0 = E(g_)->vr_ag_tug_pl == p;
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_tug_pl == p && g.vr_ag_tug_down > 0 &&
			if (E(g_)->vr_ag_prop)
			{
				ternary_77486 = E(E(g_)->vr_ag_prop)->netname;
			}
			else
			{
				ternary_77486 = QSTR(54835, "nothing");
			}
			QBUILTIN(qb::sprintf, QSTR(72955, "two %g: %s grabbed: not at once: tug %g (eased %g), it holds..."), ph, ternary, t0, E(g_)->vr_ag_tug_down, ternary_77486);
			t0 = E(g_)->vr_ag_tug_pl == p;
			t1 = F(OFS_RETURN);
			if (QI(t0))
			{
				t2 = E(g_)->vr_ag_tug_down > 0.0f;
			}
			t0 = t0 && t2;
			if (QI(t0))
			{
				// g.vr_ag_prop != world);
				t2 = E(g_)->vr_ag_prop != G->world;
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && t2));
			// vr_ag2_w0 = g.vr_ag_prop ? g.vr_ag_prop.origin : '0 0 0';
		}
		if (E(g_)->vr_ag_prop)
		{
			ternary_77487 = E(E(g_)->vr_ag_prop)->origin;
		}
		else
		{
			ternary_77487 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		G->vr_ag2_w0 = ternary_77487;
		// vr_ag2_moved = 0;
		G->vr_ag2_moved = 0.0f;
		// vr_ag2_back = 0;
		G->vr_ag2_back = 0.0f;
		// vr_ag2_rose = FALSE;
		G->vr_ag2_rose = G->cVR_OffHand;
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + (ph >= 4 ? 0.4 : 0.5);
		if (ph >= 4.0f)
		{
			ternary_77490 = 0.400000006f;
		}
		else
		{
			ternary_77490 = 0.5f;
		}
		G->vr_agt_until = G->time + ternary_77490;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(time < vr_agt_until)
		if (G->time < G->vr_agt_until)
		{
			// if(ph >= 4 && !g.vr_ag_tug_pl)
			t0 = ph >= 4.0f;
			if (QI(t0))
			{
				t1 = QCPP_ENOT(E(g_)->vr_ag_tug_pl);
			}
			if (t0 && t1)
			{
				// VR_AGT_Check(sprintf("two %g: held still: kept: %s:", ph, vr_ag_tug_why), FALSE);
				F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(72956, "two %g: held still: kept: %s:"), ph, G->vr_ag_tug_why);
				F(OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL(717155, 2, qct::VR_AGT_Check);
				// vr_agt_step = 9;
				G->vr_agt_step = 9.0f;
				// vr_agt_until = time;
				G->vr_agt_until = G->time;
			}
			// if(ph >= 5 && g.vr_ag_tug_pl)
			if ((ph >= 5.0f) && QF(E(g_)->vr_ag_tug_pl))
			{
				// vr_ag2_back = max(vr_ag2_back, vr_ag_tug_fjoint);
				G->vr_ag2_back = qbi::max_(G->vr_ag2_back, G->vr_ag_tug_fjoint);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(ph == 2)
		if (ph == 2.0f)
		{
			// float slow = VR_AG2_OffStrike(g, g.vr_ag_prop, 2);
			slow = qc::VR_AG2_OffStrike(g_, QI(QF(E(g_)->vr_ag_prop)), 2.0f);
			// float hard = slow ? 0 : VR_AG2_OffStrike(g, g.vr_ag_prop, 3.5);
			if (slow != 0.0f)
			{
				ternary_77493 = 0.0f;
			}
			else
			{
				ternary_77493 = qc::VR_AG2_OffStrike(g_, QI(QF(E(g_)->vr_ag_prop)), 3.5f);
			}
			hard = ternary_77493;
			// slow ? "struck" : "kept", hard ? "struck" : "kept", vr_ag_tug_why, VR_AGT_Name(p.weapon),
			if (slow != 0.0f)
			{
				ternary_77494 = QSTR(58180, "struck");
			}
			else
			{
				ternary_77494 = QSTR(72795, "kept");
			}
			if (hard != 0.0f)
			{
				ternary_77495 = QSTR(58180, "struck");
			}
			else
			{
				ternary_77495 = QSTR(72795, "kept");
			}
			I(OFS_RETURN) = qc::VR_AGT_Name(E(p)->weapon);
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), !slow && hard && p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
			t1 = F(OFS_RETURN);
			if (E(g_)->vr_ag_prop)
			{
				ternary_77496 = E(E(g_)->vr_ag_prop)->netname;
			}
			else
			{
				ternary_77496 = QSTR(54835, "nothing");
			}
			QBUILTIN(qb::sprintf, QSTR(72957, "two 2: the other fist at 2 m/s %s, 3.5 m/s %s (%s): your mai..."), ternary_77494, ternary_77495, G->vr_ag_tug_why, t1, ternary_77496);
			t1 = F(OFS_RETURN);
			t0 = (!slow) && hard;
			if (QI(t0))
			{
				t2 = E(p)->weapon == 4.0f;
			}
			t0 = t0 && t2;
			if (QI(t0))
			{
				t2 = QCPP_ENOT(E(g_)->vr_ag_prop);
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && t2));
			// vr_agt_step = 9;
			G->vr_agt_step = 9.0f;
			// vr_agt_until = time + 0.5;
			G->vr_agt_until = G->time + 0.5f;
			// return;
			QCPP_LEAVE(); return;
		}
		// if(ph == 3)
		if (ph == 3.0f)
		{
			// p.offhand_lastreleasetime = time; // (the off hand lets go)
			QSETF(p, fld::offhand_lastreleasetime, 717229, G->time);
			// vr_agt_step = 6;
			G->vr_agt_step = 6.0f;
			// vr_agt_until = time + 0.1;
			G->vr_agt_until = G->time + 0.100000001f;
			// return;
			QCPP_LEAVE(); return;
		}
		// if(ph >= 4)
		if (ph >= 4.0f)
		{
			// VR_AGT_Check(sprintf("two %g: held still 0.4 s: tug %g, it holds %s:", ph, g.vr_ag_tug_pl == p,
			t0 = E(g_)->vr_ag_tug_pl == p;
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_tug_pl == p && g.vr_ag_prop != world);
			if (E(g_)->vr_ag_prop)
			{
				ternary_77497 = E(E(g_)->vr_ag_prop)->netname;
			}
			else
			{
				ternary_77497 = QSTR(54835, "nothing");
			}
			QBUILTIN(qb::sprintf, QSTR(72958, "two %g: held still 0.4 s: tug %g, it holds %s:"), ph, t0, ternary_77497);
			t0 = E(g_)->vr_ag_tug_pl == p;
			t1 = F(OFS_RETURN);
			if (QI(t0))
			{
				t2 = E(g_)->vr_ag_prop != G->world;
			}
			qc::VR_AGT_Check(QI(t1), float(t0 && t2));
		}
		// if(ph >= 5)
		if (ph >= 5.0f)
		{
			// g.vr_ag_tug_pl != world, vr_ag2_back, VR_AG_TugDownBack(g)), g.vr_ag_tug_pl && vr_ag2_back > 0);
			t0 = E(g_)->vr_ag_tug_pl != G->world;
			F(OFS_RETURN) = qc::VR_AG_TugDownBack(g_);
			QBUILTIN(qb::sprintf, QSTR(72959, "two %g: downed: tug %g, its arm's pull on the still hold %.0..."), ph, t0, G->vr_ag2_back, F(OFS_RETURN));
			qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(QF(E(g_)->vr_ag_tug_pl) && (G->vr_ag2_back > 0.0f)));
		}
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 5;
		G->vr_agt_until = G->time + 5.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 5) // pulling
	if (G->vr_agt_step == 5.0f)
	{
		// float rate = ph >= 4 ? 0.6 : 0.4;
		if (ph >= 4.0f)
		{
			ternary_77499 = 0.600000024f;
		}
		else
		{
			ternary_77499 = 0.400000006f;
		}
		rate = ternary_77499;
		// float pull = min(0.7, (time - vr_agt_clip) * rate);
		pull = qbi::min_(0.699999988f, (G->time - G->vr_agt_clip) * rate);
		// VR_AG2_Pull(pull, ph == 1 ? pull : 0);
		if (ph == 1.0f)
		{
			ternary_77501 = pull;
		}
		else
		{
			ternary_77501 = 0.0f;
		}
		qc::VR_AG2_Pull(pull, ternary_77501);
		// if(ph >= 5 && g.vr_ag_prop && g.vr_ag_tug_pl)
		t0 = (ph >= 5.0f) && QF(E(g_)->vr_ag_prop);
		if (t0 && QF(E(g_)->vr_ag_tug_pl))
		{
			// vr_ag2_moved = max(vr_ag2_moved, vlen(g.vr_ag_prop.origin - vr_ag2_w0));
			G->vr_ag2_moved = qbi::max_(G->vr_ag2_moved, qbi::vlen(E(E(g_)->vr_ag_prop)->origin - G->vr_ag2_w0));
		}
		// if(ph == 4 && g.vr_ag_tug_pl && !g.vr_ag_tug_down) // (VR_AG_TugFrame: up again, the eased tug over)
		t1 = QF(E(g_)->vr_ag_tug_pl);
		t0 = (ph == 4.0f) && t1;
		if (QI(t0))
		{
			t1 = !E(g_)->vr_ag_tug_down;
		}
		if (t0 && t1)
		{
			// vr_ag2_rose = TRUE;
			G->vr_ag2_rose = G->TRUE_;
		}
		// if(g.vr_ag_tug_pl && floor((time - vr_agt_clip) * 2) != floor((time - frametime - vr_agt_clip) * 2))
		t0 = QF(E(g_)->vr_ag_tug_pl);
		if (QI(t0))
		{
			F(OFS_RETURN) = qbi::floor((G->time - G->vr_agt_clip) * 2.0f);
			F(OFS_PARM0) = ((G->time - G->frametime) - G->vr_agt_clip) * 2.0f;
			t1 = F(OFS_RETURN);
			QCPP_BUILTIN(717336, 1, 33); // floor
			t1 = t1 != F(OFS_RETURN);
		}
		if (t0 && t1)
		{
			// VR_AG2_Print(sprintf("two %g at %.1f s: %.0f N (joint %.0f, stretch %.0f), held %.2f s,", ph, time - vr_agt_clip,
			// vr_ag_tug_force, vr_ag_tug_fjoint, vr_ag_tug_fstretch, g.vr_ag_tug_held));
			qc::VR_AG2_Print(QI(QBUILTINF(qb::sprintf, QSTR(72960, "two %g at %.1f s: %.0f N (joint %.0f, stretch %.0f), held %...."), ph, G->time - G->vr_agt_clip, G->vr_ag_tug_force, G->vr_ag_tug_fjoint, G->vr_ag_tug_fstretch, E(g_)->vr_ag_tug_held)));
			// g.vr_ag_tug_imp, g.vr_ag_tug_prog, ragdolltug(g, p, cVR_OffHand, 1), ragdolltug(g, p, cVR_OffHand, 3)));
			F(OFS_RETURN) = qc::ragdolltug(g_, p, G->cVR_OffHand, 1.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::ragdolltug(g_, p, G->cVR_OffHand, 3.0f, QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
			qc::VR_AG2_Print(QI(QBUILTINF(qb::sprintf, QSTR(72961, "    %.0f N s, progress %.2f; the off hand: joint %.0f, stret..."), E(g_)->vr_ag_tug_imp, E(g_)->vr_ag_tug_prog, t0, F(OFS_RETURN))));
			// VR_AG2_Print(sprintf("    tug %g, knockdown %g stagger %g, hand to grunt %.1f (off hand %.1f)", g.vr_ag_tug_pl != world, g.vr_knockdown,
			t0 = E(g_)->vr_ag_tug_pl != G->world;
			// g.vr_kd_stagger, vlen(p.handpos - g.origin), vlen(p.offhandpos - g.origin)));
			t1 = qbi::vlen(E(p)->handpos - E(g_)->origin);
			F(OFS_RETURN) = qbi::vlen(E(p)->offhandpos - E(g_)->origin);
			qc::VR_AG2_Print(QI(QBUILTINF(qb::sprintf, QSTR(72962, "    tug %g, knockdown %g stagger %g, hand to grunt %.1f (off..."), t0, E(g_)->vr_knockdown, E(g_)->vr_kd_stagger, t1, F(OFS_RETURN))));
		}
		// if(g.vr_ag_tug_pl && time < vr_agt_until) { return; }
		t1 = G->time < G->vr_agt_until;
		if (QF(E(g_)->vr_ag_tug_pl) && t1)
		{
			QCPP_LEAVE(); return;
		}
		// float got = ph == 1 ? p.weapon2 : p.weapon;
		if (ph == 1.0f)
		{
			ternary_77503 = E(p)->weapon2;
		}
		else
		{
			ternary_77503 = E(p)->weapon;
		}
		got = ternary_77503;
		// float won = g.vr_ag_tug_wins >= 1 && got == (ph == 6 ? WID_SWORD : WID_SHOTGUN) && !g.vr_ag_prop;
		t0 = E(g_)->vr_ag_tug_wins >= 1.0f;
		if (QI(t0))
		{
			if (ph == 6.0f)
			{
				ternary_77505 = 13.0f;
			}
			else
			{
				ternary_77505 = 4.0f;
			}
			t1 = got == ternary_77505;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_ENOT(E(g_)->vr_ag_prop);
		}
		won = t0 && t1;
		// if(ph >= 5)
		if (ph >= 5.0f)
		{
			// VR_AGT_Check(sprintf("two %g: downed: your pull moved its weapon %.1f units (over 8):", ph, vr_ag2_moved),
			QBUILTIN(qb::sprintf, QSTR(72963, "two %g: downed: your pull moved its weapon %.1f units (over ..."), ph, G->vr_ag2_moved);
			// vr_ag2_moved > 8);
			qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(G->vr_ag2_moved > 8.0f));
		}
		// float took = won ? time - vr_agt_clip : 99;
		if (won != 0.0f)
		{
			ternary_77507 = G->time - G->vr_agt_clip;
		}
		else
		{
			ternary_77507 = 99.0f;
		}
		took = ternary_77507;
		// won ? "won" : vr_ag_tug_why, time - vr_agt_clip, g.vr_ag_tug_peak, ph == 1 ? "off (placed last)" : "main",
		if (won != 0.0f)
		{
			ternary_77509 = QSTR(71797, "won");
		}
		else
		{
			ternary_77509 = G->vr_ag_tug_why;
		}
		t0 = G->time - G->vr_agt_clip;
		if (ph == 1.0f)
		{
			ternary_77510 = QSTR(72965, "off (placed last)");
		}
		else
		{
			ternary_77510 = QSTR(53493, "main");
			// VR_AGT_Name(got));
		}
		I(OFS_RETURN) = qc::VR_AGT_Name(got);
		what = QBUILTINI(qb::sprintf, QSTR(72964, "two %g: pulled at %.1f m/s: %s after %.2f s (peak %.0f N), y..."), ph, rate, ternary_77509, t0, E(g_)->vr_ag_tug_peak, ternary_77510, F(OFS_RETURN));
		// if(ph == 1)
		if (ph == 1.0f)
		{
			// VR_AGT_Check(sprintf("two 1: the hand placed first (main) left empty: %s:", VR_AGT_Name(p.weapon)),
			I(OFS_RETURN) = qc::VR_AGT_Name(E(p)->weapon);
			QBUILTIN(qb::sprintf, QSTR(72966, "two 1: the hand placed first (main) left empty: %s:"), F(OFS_RETURN));
			// !won || p.weapon == WID_FIST);
			t0 = !won;
			t1 = F(OFS_RETURN);
			if (!QI(t0))
			{
				t2 = E(p)->weapon == 0.0f;
			}
			qc::VR_AGT_Check(QI(t1), float(t0 || t2));
		}
		// if(ph == 0)
		if (ph == 0.0f)
		{
			// vr_ag2_one = took;
			G->vr_ag2_one = took;
			// VR_AG2_Print(what);
			qc::VR_AG2_Print(what);
			// else if(ph == 1)
		}
		else if (ph == 1.0f)
		{
			// VR_AGT_Check(sprintf("%s one hand's %.2f s:", what, vr_ag2_one), won && (vr_ag2_one >= 99 || took <= vr_ag2_one * 0.75));
			t0 = QBUILTINF(qb::sprintf, QSTR(72967, "%s one hand's %.2f s:"), what, G->vr_ag2_one);
			t1 = won != 0.0f;
			if (QI(t1))
			{
				t1 = G->vr_ag2_one >= 99.0f;
				if (!QI(t1))
				{
					t2 = took <= (G->vr_ag2_one * 0.75f);
				}
				t1 = t1 || t2;
			}
			qc::VR_AGT_Check(QI(t0), float(won && t1));
			// else if(ph == 4 && vr_ag2_rose)
		}
		else if ((ph == 4.0f) && G->vr_ag2_rose)
		{
			// g.vr_ag_tug_imp), won ? g.vr_ag_tug_peak >= cvar_hget(cvarh_vr_agrunt_tug_break_force) ||
			QBUILTIN(qb::sprintf, QSTR(72968, "%s it got up mid-tug, the tug went on standing (standing rul..."), what, G->vr_ag_tug_why, E(g_)->vr_ag_tug_imp);
			t1 = F(OFS_RETURN);
			if (won != 0.0f)
			{
				t0 = E(g_)->vr_ag_tug_peak;
				t0 = t0 >= qbi::cvar_hget(G->cvarh_vr_agrunt_tug_break_force);
				if (!QI(t0))
				{
					// g.vr_ag_tug_imp >= cvar_hget(cvarh_vr_agrunt_tug_break_impulse) : vr_ag_tug_why == "torn away");
					t2 = E(g_)->vr_ag_tug_imp;
					t2 = t2 >= qbi::cvar_hget(G->cvarh_vr_agrunt_tug_break_impulse);
				}
				ternary_77511 = QI(t0 || t2);
			}
			else
			{
				ternary_77511 = QI(QCPP_SEQ(G->vr_ag_tug_why, QSTR(71811, "torn away")));
			}
			qc::VR_AGT_Check(QI(t1), QF(ternary_77511));
			// else
			// VR_AGT_Check(sprintf("%s within 2 s:", what), won && took <= 2);
		}
		else
		{
			t0 = QBUILTINF(qb::sprintf, QSTR(72969, "%s within 2 s:"), what);
			qc::VR_AGT_Check(QI(t0), float(won && (took <= 2.0f)));
			// VR_AG2_Pull(0, 0);
		}
		qc::VR_AG2_Pull(0.0f, 0.0f);
		// vr_agt_step = 9;
		G->vr_agt_step = 9.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 6) // phase 3: the off hand let go
	if (G->vr_agt_step == 6.0f)
	{
		// VR_AGT_Check(sprintf("two 3: the off hand let go: tug %g on hand %g, second hand %g:", g.vr_ag_tug_pl == p,
		// g.vr_ag_tug_hand, g.vr_ag_tug_two), g.vr_ag_tug_pl == p && g.vr_ag_tug_hand == cVR_MainHand && !g.vr_ag_tug_two);
		QBUILTIN(qb::sprintf, QSTR(72970, "two 3: the off hand let go: tug %g on hand %g, second hand %..."), float(E(g_)->vr_ag_tug_pl == p), E(g_)->vr_ag_tug_hand, E(g_)->vr_ag_tug_two);
		t0 = E(g_)->vr_ag_tug_pl == p;
		t1 = F(OFS_RETURN);
		if (QI(t0))
		{
			t2 = E(g_)->vr_ag_tug_hand == G->TRUE_;
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = !E(g_)->vr_ag_tug_two;
		}
		qc::VR_AGT_Check(QI(t1), float(t0 && t2));
		// VR_AG_GrabBy(g, p, cVR_OffHand); // (again)
		qc::VR_AG_GrabBy(g_, p, G->cVR_OffHand);
		// p.mainhand_lastreleasetime = time + 0.01; // (then the main lets go)
		QSETF(p, fld::mainhand_lastreleasetime, 717566, G->time + 0.00999999978f);
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// VR_AGT_Check(sprintf("two 3: the main hand let go: tug %g on hand %g, second hand %g, it holds %s:", g.vr_ag_tug_pl == p,
		t0 = E(g_)->vr_ag_tug_pl == p;
		// g.vr_ag_tug_hand, g.vr_ag_tug_two, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"),
		if (E(g_)->vr_ag_prop)
		{
			ternary_77512 = E(E(g_)->vr_ag_prop)->netname;
		}
		else
		{
			ternary_77512 = QSTR(54835, "nothing");
		}
		QBUILTIN(qb::sprintf, QSTR(72971, "two 3: the main hand let go: tug %g on hand %g, second hand ..."), t0, E(g_)->vr_ag_tug_hand, E(g_)->vr_ag_tug_two, ternary_77512);
		// g.vr_ag_tug_pl == p && g.vr_ag_tug_hand == cVR_OffHand && !g.vr_ag_tug_two && g.vr_ag_prop != world);
		t0 = E(g_)->vr_ag_tug_pl == p;
		t1 = F(OFS_RETURN);
		if (QI(t0))
		{
			t2 = E(g_)->vr_ag_tug_hand == G->cVR_OffHand;
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = !E(g_)->vr_ag_tug_two;
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = E(g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGT_Check(QI(t1), float(t0 && t2));
		// p.offhand_lastreleasetime = time + 0.01;
		QSETF(p, fld::offhand_lastreleasetime, 717606, G->time + 0.00999999978f);
		// vr_agt_step = 9;
		G->vr_agt_step = 9.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_AG2_Pull(0, 0);
	qc::VR_AG2_Pull(0.0f, 0.0f);
	// p.mainhand_lastreleasetime = time; // (both let go: any tug over)
	QSETF(p, fld::mainhand_lastreleasetime, 717614, G->time);
	// p.offhand_lastreleasetime = time;
	QSETF(p, fld::offhand_lastreleasetime, 717616, G->time);
	// if(g.vr_ag_tug_pl && time < vr_agt_until + 1) { return; }
	t0 = QF(E(g_)->vr_ag_tug_pl);
	if (QI(t0))
	{
		t1 = G->time < (G->vr_agt_until + 1.0f);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// vr_ag2_phase = vr_ag2_phase + 1;
	G->vr_ag2_phase = G->vr_ag2_phase + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AG2_Print ()
{
	float *const qg = qcvm->globals;
	qc::VR_AG2_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AG2_Pull ()
{
	float *const qg = qcvm->globals;
	qc::VR_AG2_Pull (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AG2_Fresh ()
{
	float *const qg = qcvm->globals;
	qc::VR_AG2_Fresh ();
	QCPP_DONEG();
}
void VR_AG2_OffStrike ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AG2_OffStrike (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_AG2_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AG2_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
