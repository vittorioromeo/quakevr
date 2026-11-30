// vr_armedgrunt_aware_test.cpp -- the game code of QuakeC's vr_armedgrunt_aware_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_aware_test.h"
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
constexpr int angles_y = 20;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int makevectors = 2;
constexpr int localcmd = 39;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int ragdollshovetopple = 161;
constexpr int ragdollfling = 173;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAW_Name = 21017;
constexpr int VR_AGAW_Wid = 21018;
constexpr int VR_AGAW_Dual = 21019;
constexpr int VR_AGAW_Holds = 21020;
constexpr int VR_AGAW_PunchFrom = 21021;
constexpr int VR_AGAW_PunchThrough = 21022;
constexpr int VR_AGAW_Target = 21023;
constexpr int VR_AGAW_Calm = 21024;
constexpr int VR_AGAW_End = 21025;
constexpr int VR_AGAW_Spawn = 21026;
constexpr int VR_AGAW_DualBlow = 21027;
constexpr int VR_AGAW_Watch = 21028;
constexpr int VR_AGAW_Frame = 21029;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_aware_test.qc:43
int VR_AGAW_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Name, 2);
	// if(c == 0) { return "punch on an unaware grunt's shotgun"; }
	if (c == 0.0f)
	{
		return QSTR(73062, "punch on an unaware grunt's shotgun");
	}
	// if(c == 1) { return "a shot on its shotgun, roll lost, notarget"; }
	if (c == 1.0f)
	{
		return QSTR(73063, "a shot on its shotgun, roll lost, notarget");
	}
	// if(c == 2) { return "a shot on its shotgun, roll won, notarget"; }
	if (c == 2.0f)
	{
		return QSTR(73064, "a shot on its shotgun, roll won, notarget");
	}
	// if(c == 3) { return "a strike into its raised parry, it after nobody"; }
	if (c == 3.0f)
	{
		return QSTR(73065, "a strike into its raised parry, it after nobody");
	}
	// if(c == 4) { return "a blow on an unaware sword grunt's blade"; }
	if (c == 4.0f)
	{
		return QSTR(73066, "a blow on an unaware sword grunt's blade");
	}
	// if(c == 5) { return "dual swords, left then right"; }
	if (c == 5.0f)
	{
		return QSTR(73067, "dual swords, left then right");
	}
	// if(c == 6) { return "dual swords, right then left"; }
	if (c == 6.0f)
	{
		return QSTR(73068, "dual swords, right then left");
	}
	// if(c == 7) { return "dual nail pistols, left then right"; }
	if (c == 7.0f)
	{
		return QSTR(73069, "dual nail pistols, left then right");
	}
	// if(c == 8) { return "dual nail pistols, right then left"; }
	if (c == 8.0f)
	{
		return QSTR(73070, "dual nail pistols, right then left");
	}
	// if(c == 9) { return "dual swords, lying: the left one struck out"; }
	if (c == 9.0f)
	{
		return QSTR(73071, "dual swords, lying: the left one struck out");
	}
	// return "a straight punch at an unaware grunt's shotgun (on into its body)";
	return QSTR(73072, "a straight punch at an unaware grunt's shotgun (on into its ...");
}

// vr_armedgrunt_aware_test.qc:57
float VR_AGAW_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGAW_Wid, 8);
	float ternary, ternary_77501;
	bool t0;
	// float(float c) VR_AGAW_Wid = { return (c == 4 || c == 5 || c == 6 || c == 9) ? WID_SWORD : ((c == 7 || c == 8) ? WID_NAILPISTOL : WID_SHOTGUN); };
	t0 = (c == 4.0f) || (c == 5.0f);
	t0 = t0 || (c == 6.0f);
	if (t0 || (c == 9.0f))
	{
		ternary = 13.0f;
		return ternary;
	}
	if ((c == 7.0f) || (c == 8.0f))
	{
		ternary_77501 = 29.0f;
	}
	else
	{
		ternary_77501 = 4.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_aware_test.qc:58
float VR_AGAW_Dual (float c)
{
	const FnFrame frame (fnum::VR_AGAW_Dual, 4);
	// float(float c) VR_AGAW_Dual = { return c >= 5 && c <= 9; };
	return (c >= 5.0f) && (c <= 9.0f);
}

// vr_armedgrunt_aware_test.qc:61
int VR_AGAW_Holds (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Holds, 2);
	int ternary, ternary_77501;
	// return sprintf("%s, %s", g.vr_ag_prop ? g.vr_ag_prop.netname : "-", g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "-");
	if (E(g_)->vr_ag_prop)
	{
		ternary = E(E(g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = QSTR(58150, "-");
	}
	if (E(g_)->vr_ag_prop2)
	{
		ternary_77501 = E(E(g_)->vr_ag_prop2)->netname.id ();
	}
	else
	{
		ternary_77501 = QSTR(58150, "-");
	}
	return QBUILTINI(qb::sprintf, QSTR(60272, "%s, %s"), ternary, ternary_77501);
}

// vr_armedgrunt_aware_test.qc:68
void VR_AGAW_PunchFrom (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_PunchFrom, 4);
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// localcmd(sprintf("vr_mock_hand_glide 0\nvr_mock_hand_to off %s\nvr_mock_button off grip 1\n", VR_AGTP_Xyz(at - vr_agaw_way * 28)));
	I(OFS_RETURN) = qc::VR_AGTP_Xyz(at - (G->vr_agaw_way * 28.0f));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(72980, "vr_mock_hand_glide 0\nvr_mock_hand_to off %s\nvr_mock_button o..."), F(OFS_RETURN)));
	// };
}

// vr_armedgrunt_aware_test.qc:74
void VR_AGAW_PunchThrough (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_PunchThrough, 4);
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// localcmd(sprintf("vr_mock_hand_glide 0.2\nvr_mock_hand_to off %s\n", VR_AGTP_Xyz(at + vr_agaw_way * 10)));
	I(OFS_RETURN) = qc::VR_AGTP_Xyz(at + (G->vr_agaw_way * 10.0f));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(72985, "vr_mock_hand_glide 0.2\nvr_mock_hand_to off %s\n"), F(OFS_RETURN)));
	// };
}

// vr_armedgrunt_aware_test.qc:83
glm::vec3 VR_AGAW_Target (int g_, int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Target, 2);
	bool t0;
	// if(VR_AG_Class(w.weapon) == VR_AG_CLASS_MELEE)
	t0 = qc::VR_AG_Class(E(w)->weapon) == 1.0f;
	if (t0)
	{
		// VR_AGS_HandLine(g, w);
		qc::VR_AGS_HandLine(g_, w);
		// return vr_ags_ha + (vr_ags_hb - vr_ags_ha) * 0.2;
		return G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * 0.200000003f);
	}
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine(w);
	// return (vr_ag_wa + vr_ag_wb) * 0.5;
	return (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
}

// vr_armedgrunt_aware_test.qc:95
void VR_AGAW_Calm (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Calm, 12);
	int p, was;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// g.enemy = world;
	Ent (g_).set (&qfields::enemy, G->world);
	// g.oldenemy = world;
	Ent (g_).set (&qfields::oldenemy, G->world);
	// g.goalentity = world;
	Ent (g_).set (&qfields::goalentity, G->world);
	// g.vr_parry_stagger_until = 0;
	Ent (g_).set (&qfields::vr_parry_stagger_until, 0.0f);
	// setorigin(g, vr_agaw_home);
	QBUILTIN(qb::setorigin, g_, G->vr_agaw_home);
	// g.angles_y = vectoyaw(p.origin - g.origin);
	QBUILTIN(qb::vectoyaw, E(p)->origin - E(g_)->origin);
	QSETF(g_, fld::angles_y, 720429, F(OFS_RETURN));
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// entity was = self;
	was = G->self.ofs ();
	// self = g;
	G->self = Ent (g_);
	// self.th_stand();
	QCALLD(E(G->self)->th_stand);
	// self = was;
	G->self = Ent (was);
	// };
}

// vr_armedgrunt_aware_test.qc:111
void VR_AGAW_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_End, 3);
	int p, t0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// localcmd("vr_mock_button off grip 0\nvr_mock_hand_glide 0\n");
	QBUILTIN(qb::localcmd, QSTR(72987, "vr_mock_button off grip 0\nvr_mock_hand_glide 0\n"));
	// cvar_set("vr_agrunt_shotdisarm_chance", ftos(vr_agaw_keep_chance));
	QBUILTIN(qb::ftos, G->vr_agaw_keep_chance);
	QBUILTIN(qb::cvar_set, QSTR(51403, "vr_agrunt_shotdisarm_chance"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_shotdisarm_chance_scale", ftos(vr_agaw_keep_scale));
	QBUILTIN(qb::ftos, G->vr_agaw_keep_scale);
	QBUILTIN(qb::cvar_set, QSTR(51404, "vr_agrunt_shotdisarm_chance_scale"), F(OFS_RETURN));
	// localcmd(sprintf("tune vr_agrunt_strike_beat %g\n", vr_agaw_keep_beat)); // (a tunable: set by `tune`)
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73049, "tune vr_agrunt_strike_beat %g\n"), G->vr_agaw_keep_beat));
	// cvar_set("vr_agrunt_disarm_yank", ftos(vr_agaw_keep_yank));
	QBUILTIN(qb::ftos, G->vr_agaw_keep_yank);
	QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), F(OFS_RETURN));
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear();
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// p.enemy = world;
	Ent (p).set (&qfields::enemy, G->world);
	// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
	t0 = QI(E(p)->flags - (float)((int)E(p)->flags & (int)192.0f));
	Ent (p).set (&qfields::flags, QF(t0));
	// p.vrbits0 = p.vrbits0 - (p.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	t0 = QI(E(p)->vrbits0 - (float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_));
	Ent (p).set (&qfields::vrbits0, QF(t0));
	// vr_agaw_case = 0;
	G->vr_agaw_case = 0.0f;
	// vr_agaw_step = 0;
	G->vr_agaw_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
}

// vr_armedgrunt_aware_test.qc:130
void VR_AGAW_Spawn (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Spawn, 1);
	float wid, ternary;
	bool t0;
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear();
	// float wid = VR_AGAW_Wid(c);
	wid = qc::VR_AGAW_Wid(c);
	// vr_agt_weapon2 = VR_AGAW_Dual(c) ? wid : 0;
	t0 = qc::VR_AGAW_Dual(c) != 0.0f;
	if (t0)
	{
		ternary = wid;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agt_weapon2 = ternary;
	// vr_agt_grunt = VR_AGT_Spawn(wid, 60);
	G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(wid, 60.0f));
	// vr_agt_weapon2 = 0;
	G->vr_agt_weapon2 = 0.0f;
	// vr_agaw_home = vr_agt_grunt.origin;
	G->vr_agaw_home = E(G->vr_agt_grunt)->origin;
	// vr_agaw_round = 0;
	G->vr_agaw_round = 0.0f;
	// };
}

// vr_armedgrunt_aware_test.qc:144
void VR_AGAW_DualBlow (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_DualBlow, 3);
	float st, t0;
	int t1 = I(87701); // (read before written on a path: the VM's slot)
	int first, second, was;
	glm::vec3 at, side;
	// vector at = VR_AGAW_Target(g, vr_agaw_aim);
	at = qc::VR_AGAW_Target(g_, G->vr_agaw_aim.ofs ());
	// VR_AG_WeaponLine(vr_agaw_aim);
	qc::VR_AG_WeaponLine(G->vr_agaw_aim.ofs ());
	// vector side = normalize(VR_Cross(normalize(vr_ag_wb - vr_ag_wa), '0 0 1'));
	side = qbi::normalize(qc::VR_Cross(qbi::normalize(G->vr_ag_wb - G->vr_ag_wa), glm::vec3(0.0f, 0.0f, 1.0f)));
	// float st = 6 * VRMetersToUnits() / 72;
	t0 = 6.0f * qc::VRMetersToUnits();
	st = t0 / 72.0f;
	// VR_AGST_Blow(at + side * st * 0.5, '0 0 0', at - side * st * 0.5, '0 0 0', 1, side * -1, 6, TRUE, VR_MTHING_FIST);
	F(54559) = G->cVR_OffHand;
	QCALL(qc::VR_AGST_Blow, at + ((side * st) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), at - ((side * st) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, side * -1.0f, 6.0f, G->TRUE_);
	// entity first = g.vr_ag_prop;
	first = E(g_)->vr_ag_prop.ofs ();
	// entity second = g.vr_ag_prop2;
	second = E(g_)->vr_ag_prop2.ofs ();
	// entity was = self;
	was = G->self.ofs ();
	// self = first;
	G->self = Ent (first);
	// VR_AG_PropThink();
	qc::VR_AG_PropThink();
	// if(second && (g.vr_ag_prop == second || g.vr_ag_prop2 == second)) // (still held: not removed by a drop)
	if (second)
	{
		t0 = E(g_)->vr_ag_prop.ofs () == second;
		if (!QI(t0))
		{
			t1 = QI(E(g_)->vr_ag_prop2.ofs () == second);
		}
		t0 = t0 || QF(t1);
	}
	if (QF(second) && t0)
	{
		// self = second;
		G->self = Ent (second);
		// VR_AG_PropThink();
		qc::VR_AG_PropThink();
	}
	// self = was;
	G->self = Ent (was);
	// };
}

// vr_armedgrunt_aware_test.qc:165
void VR_AGAW_Watch (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Watch, 3);
	// vr_agaw_stag = max(vr_agaw_stag, g.vr_parry_stagger_until);
	G->vr_agaw_stag = qbi::max_(G->vr_agaw_stag, E(g_)->vr_parry_stagger_until);
	// };
}

// vr_armedgrunt_aware_test.qc:170
void VR_AGAW_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAW_Frame, 10);
	float t2 = F(87702); // (read before written on a path: the VM's slot)
	float c, leftFirst, ternary_77525, st, pn, bn, u, gone9, kept9, gone, kept, t0, t3;
	int p, g_, ternary, ternary_77503, ternary_77504, left, ternary_77506, right, ternary_77508, ternary_77510, ternary_77511, w, ternary_77529, ternary_77530, ternary_77531, ternary_77532, ternary_77540, ternary_77542, t1;
	glm::vec3 ternary_77512, along, side, at, hp, v0, v3;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_agaw_case;
	c = G->vr_agaw_case;
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS(p, fld::flags, 720567);
	QCPP_STOREP(t1, QI((float)((int)(float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agaw_step == 0)
	if (G->vr_agaw_step == 0.0f)
	{
		// if(time < vr_agaw_until)
		if (G->time < G->vr_agaw_until)
		{
			// return; // (the last punch's fist on its way back; the last grunt gone a while)
			return;
		}
		// if(g)
		if (g_)
		{
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// vr_agt_grunt = world;
			G->vr_agt_grunt = G->world;
			// vr_agaw_until = time + 0.3;
			G->vr_agaw_until = G->time + 0.300000012f;
			// return;
			return;
		}
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_agaw_keep_chance = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance);
			G->vr_agaw_keep_chance = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_chance);
			// vr_agaw_keep_scale = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance_scale);
			G->vr_agaw_keep_scale = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_chance_scale);
			// vr_agaw_keep_beat = cvar_hget(cvarh_vr_agrunt_strike_beat);
			G->vr_agaw_keep_beat = qbi::cvar_hget(G->cvarh_vr_agrunt_strike_beat);
			// vr_agaw_keep_yank = cvar_hget(cvarh_vr_agrunt_disarm_yank);
			G->vr_agaw_keep_yank = qbi::cvar_hget(G->cvarh_vr_agrunt_disarm_yank);
			// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab by the fist's own touch: a punch)
			QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), QSTR(53525, "0"));
			// VR_AGPT_EmptyHand(p);
			qc::VR_AGPT_EmptyHand(p);
			// p.weapon2 = WID_FIST;
			Ent (p).set (&qfields::weapon2, 0.0f);
			// cvar_set("vr_mock_hand_pull", "0");
			QBUILTIN(qb::cvar_set, QSTR(52687, "vr_mock_hand_pull"), QSTR(53525, "0"));
			// cvar_set("vr_mock_hand_pull_off", "0");
			QBUILTIN(qb::cvar_set, QSTR(72958, "vr_mock_hand_pull_off"), QSTR(53525, "0"));
			// cvar_set("vr_mock_hand_lift", "0");
			QBUILTIN(qb::cvar_set, QSTR(52686, "vr_mock_hand_lift"), QSTR(53525, "0"));
		}
		// if(c >= VR_AGAW_CASES)
		if (c >= G->IID_WETSUIT_)
		{
			// VR_AGAW_End();
			qc::VR_AGAW_End();
			// return;
			return;
		}
		// VR_AGAW_Spawn(c);
		qc::VR_AGAW_Spawn(c);
		// vr_agaw_step = 1;
		G->vr_agaw_step = 1.0f;
		// vr_agaw_until = time + 0.5; // (armed and standing: its weapons placed, drawn)
		G->vr_agaw_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agaw_step == 1)
	if (G->vr_agaw_step == 1.0f)
	{
		// if(time < vr_agaw_until) { return; }
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		// VR_AGT_Check(sprintf("aware %g (%s): set up: armed (%s), after nobody (%s)", c, VR_AGAW_Name(c), VR_AGAW_Holds(g),
		I(OFS_RETURN) = qc::VR_AGAW_Name(c);
		t0 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
		// g.enemy ? g.enemy.classname : "-"), g.vr_ag_prop != world && (!VR_AGAW_Dual(c) || vr_agaw_round == 1 || g.vr_ag_prop2 != world) &&
		t2 = F(OFS_RETURN);
		if (E(g_)->enemy)
		{
			ternary = E(E(g_)->enemy)->classname.id ();
		}
		else
		{
			ternary = QSTR(58150, "-");
		}
		QBUILTIN(qb::sprintf, QSTR(73073, "aware %g (%s): set up: armed (%s), after nobody (%s)"), c, t0, t2, ternary);
		t0 = E(g_)->vr_ag_prop != G->world;
		t1 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			t2 = !qc::VR_AGAW_Dual(c);
			t3 = G->vr_agaw_round == 1.0f;
			t2 = (t2 || t3) || E(g_)->vr_ag_prop2 != G->world;
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			// g.enemy != p);
			t2 = E(g_)->enemy.ofs () != p;
		}
		qc::VR_AGT_Check(t1, float(t0 && t2));
		// vr_agaw_stag = 0;
		G->vr_agaw_stag = 0.0f;
		// vr_agaw_tries0 = vr_ag_tries;
		G->vr_agaw_tries0 = G->vr_ag_tries;
		// vr_agaw_shots = 0;
		G->vr_agaw_shots = 0.0f;
		// if(c == 1 || c == 2)
		if ((c == 1.0f) || (c == 2.0f))
		{
			// vr_agaw_shots = 1;
			G->vr_agaw_shots = 1.0f;
			// cvar_set("vr_agrunt_shotdisarm_chance", c == 1 ? "0" : "1");
			if (c == 1.0f)
			{
				ternary_77503 = QSTR(53525, "0");
			}
			else
			{
				ternary_77503 = QSTR(54853, "1");
			}
			QBUILTIN(qb::cvar_set, QSTR(51403, "vr_agrunt_shotdisarm_chance"), ternary_77503);
			// cvar_set("vr_agrunt_shotdisarm_chance_scale", c == 1 ? "0" : ftos(vr_agaw_keep_scale));
			if (c == 1.0f)
			{
				ternary_77504 = QSTR(53525, "0");
			}
			else
			{
				ternary_77504 = QBUILTINI(qb::ftos, G->vr_agaw_keep_scale);
			}
			QBUILTIN(qb::cvar_set, QSTR(51404, "vr_agrunt_shotdisarm_chance_scale"), ternary_77504);
			// vr_agst_dist = 64;
			G->vr_agst_dist = 64.0f;
			// vr_agst_kind = 0;
			G->vr_agst_kind = 0.0f;
			// vr_agst_aim = 0;
			G->vr_agst_aim = 0.0f;
			// VR_AGST_Fire(g, g.vr_ag_prop); // (one shotgun blast on its gun's middle: vr_armedgrunt_shot_test.qc)
			qc::VR_AGST_Fire(g_, QI(E(g_)->vr_ag_prop.bits ()));
			// vr_agaw_step = 4;
			G->vr_agaw_step = 4.0f;
			// vr_agaw_until = time + 0.3; // (its roll: the next frame)
			G->vr_agaw_until = G->time + 0.300000012f;
			// return;
			return;
		}
		// if(c == 3 || c == 4)
		if ((c == 3.0f) || (c == 4.0f))
		{
			// if(c == 3)
			if (c == 3.0f)
			{
				// localcmd("tune vr_agrunt_strike_beat 0\n");
				QBUILTIN(qb::localcmd, QSTR(73074, "tune vr_agrunt_strike_beat 0\n"));
				// VR_AGST_Hold(g, 2);
				qc::VR_AGST_Hold(g_, 2.0f);
				// g.enemy = world; // (its parry up, but after nobody: you came at it, VR_AGPar_Able's other way)
				Ent (g_).set (&qfields::enemy, G->world);
				// p.enemy = g;
				Ent (p).set (&qfields::enemy, Ent (g_));
			}
			// vr_agaw_step = 3;
			G->vr_agaw_step = 3.0f;
			// return;
			return;
		}
		// entity left = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : g.vr_ag_prop2;
		if (E(E(g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77506 = E(g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77506 = E(g_)->vr_ag_prop2.ofs ();
		}
		left = ternary_77506;
		// entity right = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop2 : g.vr_ag_prop;
		if (E(E(g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77508 = E(g_)->vr_ag_prop2.ofs ();
		}
		else
		{
			ternary_77508 = E(g_)->vr_ag_prop.ofs ();
		}
		right = ternary_77508;
		// vr_agaw_aim = g.vr_ag_prop;
		G->vr_agaw_aim = E(g_)->vr_ag_prop;
		// if(VR_AGAW_Dual(c))
		t0 = qc::VR_AGAW_Dual(c) != 0.0f;
		if (QI(t0))
		{
			// float leftFirst = (c == 5 || c == 7 || c == 9);
			t0 = (c == 5.0f) || (c == 7.0f);
			leftFirst = t0 || (c == 9.0f);
			// vr_agaw_aim = (leftFirst == (vr_agaw_round == 0)) ? left : right;
			if (leftFirst == (G->vr_agaw_round == 0.0f))
			{
				ternary_77510 = left;
			}
			else
			{
				ternary_77510 = right;
			}
			G->vr_agaw_aim = Ent (ternary_77510);
		}
		// if(vr_agaw_round == 1)
		if (G->vr_agaw_round == 1.0f)
		{
			// vr_agaw_aim = g.vr_ag_prop; // (the one left: in its right hand now, VR_AG_Settle)
			G->vr_agaw_aim = E(g_)->vr_ag_prop;
		}
		// vr_agaw_other = vr_agaw_aim == g.vr_ag_prop ? g.vr_ag_prop2 : g.vr_ag_prop;
		if (G->vr_agaw_aim == E(g_)->vr_ag_prop)
		{
			ternary_77511 = E(g_)->vr_ag_prop2.ofs ();
		}
		else
		{
			ternary_77511 = E(g_)->vr_ag_prop.ofs ();
		}
		G->vr_agaw_other = Ent (ternary_77511);
		// if(c == 9 && vr_agaw_step == 1)
		if ((c == 9.0f) && (G->vr_agaw_step == 1.0f))
		{
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start(g_);
			// makevectors('0 1 0' * g.angles_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
			// ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
			QBUILTIN(qb::ragdollshovetopple, g_, G->v_forward * -1.0f, 1.0f, G->cVR_OffHand, 40.0f);
			// vr_agaw_step = 7;
			G->vr_agaw_step = 7.0f;
			// vr_agaw_until = time + 1.5;
			G->vr_agaw_until = G->time + 1.5f;
			// return;
			return;
		}
		// if(VR_AGAW_Dual(c))
		t0 = qc::VR_AGAW_Dual(c) != 0.0f;
		if (QI(t0))
		{
			// VR_AGAW_DualBlow(g);
			qc::VR_AGAW_DualBlow(g_);
			// vr_agaw_step = 5;
			G->vr_agaw_step = 5.0f;
			// vr_agaw_until = time; // (checked now)
			G->vr_agaw_until = G->time;
			// return;
			return;
		}
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// vr_agaw_way = c == 10 ? v_forward : v_right;
		if (c == 10.0f)
		{
			ternary_77512 = G->v_forward;
		}
		else
		{
			ternary_77512 = G->v_right;
		}
		G->vr_agaw_way = ternary_77512;
		// VR_AGT_HandToHeight(p, vr_agaw_aim.origin_z);
		qc::VR_AGT_HandToHeight(p, E(G->vr_agaw_aim)->origin.z);
		// VR_AGAW_PunchFrom(VR_AGAW_Target(g, vr_agaw_aim));
		qc::VR_AGAW_PunchFrom(qc::VR_AGAW_Target(g_, G->vr_agaw_aim.ofs ()));
		// vr_agaw_step = 2;
		G->vr_agaw_step = 2.0f;
		// vr_agaw_until = time + 0.3; // (the fist there: the mock's hand at rest)
		G->vr_agaw_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agaw_step == 2)
	if (G->vr_agaw_step == 2.0f)
	{
		// if(time < vr_agaw_until) { return; }
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		// VR_AGAW_PunchThrough(VR_AGAW_Target(g, vr_agaw_aim));
		qc::VR_AGAW_PunchThrough(qc::VR_AGAW_Target(g_, G->vr_agaw_aim.ofs ()));
		// vr_agaw_gap = 999;
		G->vr_agaw_gap = 999.0f;
		// vr_agaw_step = 5;
		G->vr_agaw_step = 5.0f;
		// vr_agaw_until = time + 0.5; // (safety net: the punch takes 0.2 s)
		G->vr_agaw_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agaw_step == 3)
	if (G->vr_agaw_step == 3.0f)
	{
		// entity w = g.vr_ag_prop;
		w = E(g_)->vr_ag_prop.ofs ();
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine(w);
		// vector along = normalize(vr_ag_wb - vr_ag_wa);
		along = qbi::normalize(G->vr_ag_wb - G->vr_ag_wa);
		// vector side = normalize(VR_Cross(along, '0 0 1'));
		side = qbi::normalize(qc::VR_Cross(along, glm::vec3(0.0f, 0.0f, 1.0f)));
		// vector at = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * (c == 4 ? 0.9 : 0.75);
		v0 = G->vr_ag_wb - G->vr_ag_wa;
		if (c == 4.0f)
		{
			ternary_77525 = 0.899999976f;
		}
		else
		{
			ternary_77525 = 0.75f;
		}
		at = G->vr_ag_wa + (v0 * ternary_77525);
		// float st = 6 * VRMetersToUnits() / 72;
		t0 = 6.0f * qc::VRMetersToUnits();
		st = t0 / 72.0f;
		// VR_AGST_Blow(at + side * st * 0.5, '0 0 0', at - side * st * 0.5, '0 0 0', 1, side * -1, 6, TRUE, VR_MTHING_FIST);
		F(54559) = G->cVR_OffHand;
		QCALL(qc::VR_AGST_Blow, at + ((side * st) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), at - ((side * st) * 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, side * -1.0f, 6.0f, G->TRUE_);
		// float pn = vr_agpar_n;
		pn = G->vr_agpar_n;
		// float bn = vr_agbc_n;
		bn = G->vr_agbc_n;
		// VR_AG_WeaponStruck(g, w);
		qc::VR_AG_WeaponStruck(g_, w);
		// p.enemy = world;
		Ent (p).set (&qfields::enemy, G->world);
		// if(c == 3)
		if (c == 3.0f)
		{
			// VR_AGT_Check(sprintf("aware 3: parried (%s; %s): hunting you (%s)", vr_ag_strike_why, VR_AGAW_Holds(g),
			I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
			// g.enemy ? g.enemy.classname : "-"), vr_agpar_n > pn && g.vr_ag_prop == w && g.enemy == p);
			t1 = QI(F(OFS_RETURN));
			if (E(g_)->enemy)
			{
				ternary_77529 = E(E(g_)->enemy)->classname.id ();
			}
			else
			{
				ternary_77529 = QSTR(58150, "-");
			}
			QBUILTIN(qb::sprintf, QSTR(73075, "aware 3: parried (%s; %s): hunting you (%s)"), G->vr_ag_strike_why, t1, ternary_77529);
			t0 = G->vr_agpar_n > pn;
			t1 = QI(F(OFS_RETURN));
			if (QI(t0))
			{
				t2 = E(g_)->vr_ag_prop.ofs () == w;
			}
			t0 = t0 && t2;
			if (QI(t0))
			{
				t2 = E(g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check(t1, float(t0 && t2));
			// else
			// g.enemy ? g.enemy.classname : "-"), vr_agbc_n > bn && g.vr_ag_prop == w && g.enemy == p);
		}
		else
		{
			if (E(g_)->enemy)
			{
				ternary_77530 = E(E(g_)->enemy)->classname.id ();
			}
			else
			{
				ternary_77530 = QSTR(58150, "-");
			}
			QBUILTIN(qb::sprintf, QSTR(73076, "aware 4: a blade contact (%s): still armed, hunting you (%s)"), G->vr_agbc_why, ternary_77530);
			t0 = G->vr_agbc_n > bn;
			t1 = QI(F(OFS_RETURN));
			if (QI(t0))
			{
				t2 = E(g_)->vr_ag_prop.ofs () == w;
			}
			t0 = t0 && t2;
			if (QI(t0))
			{
				t2 = E(g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check(t1, float(t0 && t2));
			// VR_AGT_Check(sprintf("aware %g: one disarm attempt counted (%g)", c, vr_ag_tries - vr_agaw_tries0),
		}
		QBUILTIN(qb::sprintf, QSTR(73077, "aware %g: one disarm attempt counted (%g)"), c, G->vr_ag_tries - G->vr_agaw_tries0);
		// vr_ag_tries - vr_agaw_tries0 == 1);
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), float((G->vr_ag_tries - G->vr_agaw_tries0) == 1.0f));
		// vr_agaw_case = vr_agaw_case + 1;
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		// vr_agaw_step = 0;
		G->vr_agaw_step = 0.0f;
		// return;
		return;
	}
	// if(vr_agaw_step == 4)
	if (G->vr_agaw_step == 4.0f)
	{
		// VR_AGAW_Watch(g);
		qc::VR_AGAW_Watch(g_);
		// if(time < vr_agaw_until) { return; }
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		// if(c == 2 && g.vr_ag_prop && vr_agaw_shots < 3)
		t0 = (c == 2.0f) && E(g_)->vr_ag_prop.bits ();
		if (t0 && (G->vr_agaw_shots < 3.0f))
		{
			// g.vr_ag_prop.vr_ags_cool = 0;
			Ent (E(g_)->vr_ag_prop).set (&qfields::vr_ags_cool, 0.0f);
			// VR_AGST_Fire(g, g.vr_ag_prop);
			qc::VR_AGST_Fire(g_, QI(E(g_)->vr_ag_prop.bits ()));
			// vr_agaw_shots = vr_agaw_shots + 1;
			G->vr_agaw_shots = G->vr_agaw_shots + 1.0f;
			// vr_agaw_until = time + 0.3;
			G->vr_agaw_until = G->time + 0.300000012f;
			// return;
			return;
		}
		// if(c == 1)
		if (c == 1.0f)
		{
			// VR_AGT_Check(sprintf("aware 1: the roll lost: still armed (%s), hunting you (%s), attempts %g", VR_AGAW_Holds(g),
			I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
			// g.enemy ? g.enemy.classname : "-", vr_ag_tries - vr_agaw_tries0), g.vr_ag_prop != world && g.enemy == p &&
			t1 = QI(F(OFS_RETURN));
			if (E(g_)->enemy)
			{
				ternary_77531 = E(E(g_)->enemy)->classname.id ();
			}
			else
			{
				ternary_77531 = QSTR(58150, "-");
			}
			QBUILTIN(qb::sprintf, QSTR(73078, "aware 1: the roll lost: still armed (%s), hunting you (%s), ..."), t1, ternary_77531, G->vr_ag_tries - G->vr_agaw_tries0);
			t0 = E(g_)->vr_ag_prop != G->world;
			t1 = QI(F(OFS_RETURN));
			if (QI(t0))
			{
				t2 = E(g_)->enemy.ofs () == p;
			}
			t0 = t0 && t2;
			// vr_ag_tries > vr_agaw_tries0);
			qc::VR_AGT_Check(t1, float(t0 && (G->vr_ag_tries > G->vr_agaw_tries0)));
			// else
			// VR_AGT_Check(sprintf("aware 2: shot out (%s), staggered (%.2f s on), hunting you (%s)", VR_AGAW_Holds(g),
		}
		else
		{
			I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
			// vr_agaw_stag - time, g.enemy ? g.enemy.classname : "-"), !g.vr_ag_prop && vr_agaw_stag > 0 && g.enemy == p);
			t0 = G->vr_agaw_stag - G->time;
			t2 = F(OFS_RETURN);
			if (E(g_)->enemy)
			{
				ternary_77532 = E(E(g_)->enemy)->classname.id ();
			}
			else
			{
				ternary_77532 = QSTR(58150, "-");
			}
			QBUILTIN(qb::sprintf, QSTR(73079, "aware 2: shot out (%s), staggered (%.2f s on), hunting you (..."), t2, t0, ternary_77532);
			t1 = QI(F(OFS_RETURN));
			t2 = G->vr_agaw_stag > 0.0f;
			t0 = QCPP_ENOT(E(g_)->vr_ag_prop) && t2;
			if (QI(t0))
			{
				t2 = E(g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check(t1, float(t0 && t2));
			// cvar_set("vr_agrunt_shotdisarm_chance", ftos(vr_agaw_keep_chance));
		}
		QBUILTIN(qb::ftos, G->vr_agaw_keep_chance);
		QBUILTIN(qb::cvar_set, QSTR(51403, "vr_agrunt_shotdisarm_chance"), F(OFS_RETURN));
		// cvar_set("vr_agrunt_shotdisarm_chance_scale", ftos(vr_agaw_keep_scale));
		QBUILTIN(qb::ftos, G->vr_agaw_keep_scale);
		QBUILTIN(qb::cvar_set, QSTR(51404, "vr_agrunt_shotdisarm_chance_scale"), F(OFS_RETURN));
		// vr_agaw_case = vr_agaw_case + 1;
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		// vr_agaw_step = 0;
		G->vr_agaw_step = 0.0f;
		// return;
		return;
	}
	// if(vr_agaw_step == 7)
	if (G->vr_agaw_step == 7.0f)
	{
		// if(time < vr_agaw_until) { return; }
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		// float u = VRMetersToUnits();
		u = qc::VRMetersToUnits();
		// VR_AGT_Check(sprintf("aware 9: floored gently, it holds both (%s; knockdown %g)", VR_AGAW_Holds(g), g.vr_knockdown),
		I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
		QBUILTIN(qb::sprintf, QSTR(73080, "aware 9: floored gently, it holds both (%s; knockdown %g)"), F(OFS_RETURN), E(g_)->vr_knockdown);
		// g.vr_knockdown == 1 && g.vr_ag_prop && g.vr_ag_prop2);
		t0 = (E(g_)->vr_knockdown == 1.0f) && E(g_)->vr_ag_prop.bits ();
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(t0 && E(g_)->vr_ag_prop2.bits ()));
		// VR_AGAW_DualBlow(g);
		qc::VR_AGAW_DualBlow(g_);
		// makevectors('0 1 0' * g.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// ragdollfling(g, (v_forward * -1 + '0 0 0.3') * 6 * u);
		QBUILTIN(qb::ragdollfling, g_, (((G->v_forward * -1.0f) + glm::vec3(0.0f, 0.0f, 0.300000012f)) * 6.0f) * u);
		// vr_agaw_step = 8;
		G->vr_agaw_step = 8.0f;
		// vr_agaw_until = time + 1; // (its body come to rest: the fall rule's impacts measured)
		G->vr_agaw_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_agaw_step == 8)
	if (G->vr_agaw_step == 8.0f)
	{
		// if(time < vr_agaw_until) { return; }
		if (G->time < G->vr_agaw_until)
		{
			return;
		}
		// float gone9 = g.vr_ag_prop != vr_agaw_aim && g.vr_ag_prop2 != vr_agaw_aim;
		t0 = E(g_)->vr_ag_prop != G->vr_agaw_aim;
		if (QI(t0))
		{
			t1 = QI(E(g_)->vr_ag_prop2 != G->vr_agaw_aim);
		}
		gone9 = t0 && QF(t1);
		// float kept9 = vr_agaw_other != world && (g.vr_ag_prop == vr_agaw_other || g.vr_ag_prop2 == vr_agaw_other);
		t0 = G->vr_agaw_other != G->world;
		if (QI(t0))
		{
			t1 = QI(E(g_)->vr_ag_prop == G->vr_agaw_other);
			if (!t1)
			{
				t2 = E(g_)->vr_ag_prop2 == G->vr_agaw_other;
			}
			t1 = QI(QF(t1) || t2);
		}
		kept9 = t0 && QF(t1);
		// "hardest impact %.1f m/s)", VR_AGAW_Holds(g), vr_ag_strike_why, g.vr_ag_fall_hit / VRMetersToUnits()), gone9 && kept9);
		I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
		t0 = E(g_)->vr_ag_fall_hit;
		t1 = QI(F(OFS_RETURN));
		t0 = t0 / qc::VRMetersToUnits();
		t0 = QBUILTINF(qb::sprintf, QSTR(73081, "aware 9: lying, its left weapon struck out, its body knocked..."), t1, G->vr_ag_strike_why, t0);
		qc::VR_AGT_Check(QI(t0), float(gone9 && kept9));
		// vr_agaw_case = vr_agaw_case + 1;
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		// vr_agaw_step = 0;
		G->vr_agaw_step = 0.0f;
		// return;
		return;
	}
	// if(vr_agaw_step == 5)
	if (G->vr_agaw_step == 5.0f)
	{
		// VR_AGAW_Watch(g);
		qc::VR_AGAW_Watch(g_);
		// float gone = g.vr_ag_prop != vr_agaw_aim && g.vr_ag_prop2 != vr_agaw_aim;
		t0 = E(g_)->vr_ag_prop != G->vr_agaw_aim;
		if (QI(t0))
		{
			t1 = QI(E(g_)->vr_ag_prop2 != G->vr_agaw_aim);
		}
		gone = t0 && QF(t1);
		// if(!gone)
		if (!QI(gone))
		{
			// vector hp = VRGetEntHandPos(p, cVR_OffHand);
			hp = (E(p)->handpos * 0.0f) + (E(p)->offhandpos * 1.0f);
			// vr_agaw_gap = min(vr_agaw_gap, min(VR_AGS_HullGap(g, vr_agaw_aim, 1, hp, hp, 0),
			F(OFS_RETURN) = qc::VR_AGS_HullGap(g_, G->vr_agaw_aim.ofs (), 1.0f, hp, hp, 0.0f);
			// VR_AGS_HullGap(g, vr_agaw_aim, 2, hp, hp, 0)));
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_AGS_HullGap(g_, G->vr_agaw_aim.ofs (), 2.0f, hp, hp, 0.0f);
			G->vr_agaw_gap = qbi::min_(G->vr_agaw_gap, qbi::min_(t0, F(OFS_RETURN)));
		}
		// if(!gone && time < vr_agaw_until)
		if ((!gone) && (G->time < G->vr_agaw_until))
		{
			// return;
			return;
		}
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// VR_AGTP_Xyz(p.origin - v_forward * 12 - v_right * 20 + '0 0 8')));
		v3 = E(p)->origin - (G->v_forward * 12.0f);
		I(OFS_RETURN) = qc::VR_AGTP_Xyz((v3 - (G->v_right * 20.0f)) + glm::vec3(0.0f, 0.0f, 8.0f));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73082, "vr_mock_button off grip 0\nvr_mock_hand_glide 0\nvr_mock_hand_..."), F(OFS_RETURN)));
		// if(!gone)
		if (!QI(gone))
		{
			// VR_AGT_Print(sprintf("aware %g: the fist's least gap to the struck weapon or its hand %.1f", c, vr_agaw_gap));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73083, "aware %g: the fist's least gap to the struck weapon or its h..."), c, G->vr_agaw_gap)));
		}
		// vr_agaw_until = time + 0.1;
		G->vr_agaw_until = G->time + 0.100000001f;
		// if(c == 0 || c == 10)
		t1 = QI(c == 10.0f);
		if ((c == 0.0f) || QF(t1))
		{
			// c, VR_AGAW_Holds(g), vr_ag_strike_why, vr_agaw_stag - time, g.enemy ? g.enemy.classname : "-"),
			I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
			t0 = G->vr_agaw_stag - G->time;
			t2 = F(OFS_RETURN);
			if (E(g_)->enemy)
			{
				ternary_77540 = E(E(g_)->enemy)->classname.id ();
			}
			else
			{
				ternary_77540 = QSTR(58150, "-");
			}
			// gone && vr_agaw_stag > 0 && g.enemy == p);
			t0 = QBUILTINF(qb::sprintf, QSTR(73084, "aware %g: punched out of its hand (%s; strike: %s), staggere..."), c, t2, G->vr_ag_strike_why, t0, ternary_77540);
			t1 = QI(gone && (G->vr_agaw_stag > 0.0f));
			if (t1)
			{
				t2 = E(g_)->enemy.ofs () == p;
			}
			qc::VR_AGT_Check(QI(t0), float(QF(t1) && t2));
			// vr_agaw_case = vr_agaw_case + 1;
			G->vr_agaw_case = G->vr_agaw_case + 1.0f;
			// vr_agaw_step = 0;
			G->vr_agaw_step = 0.0f;
			// return;
			return;
		}
		// float kept = g.vr_ag_prop == vr_agaw_other || g.vr_ag_prop2 == vr_agaw_other;
		t0 = E(g_)->vr_ag_prop == G->vr_agaw_other;
		if (!QI(t0))
		{
			t1 = QI(E(g_)->vr_ag_prop2 == G->vr_agaw_other);
		}
		kept = t0 || QF(t1);
		// c, vr_agaw_round + 1, vr_agaw_aim.vr_ag_left ? "left" : "right", VR_AGAW_Holds(g), vr_ag_strike_why, g.enemy == p),
		t0 = G->vr_agaw_round + 1.0f;
		if (E(G->vr_agaw_aim)->vr_ag_left != 0.0f)
		{
			ternary_77542 = QSTR(60612, "left");
		}
		else
		{
			ternary_77542 = QSTR(60611, "right");
		}
		I(OFS_RETURN) = qc::VR_AGAW_Holds(g_);
		// gone && (vr_agaw_round == 1 || kept) && g.enemy == p);
		t0 = QBUILTINF(qb::sprintf, QSTR(73085, "aware %g round %g: the struck %s weapon alone dropped: holds..."), c, t0, ternary_77542, F(OFS_RETURN), G->vr_ag_strike_why, float(E(g_)->enemy.ofs () == p));
		t1 = QI(gone != 0.0f);
		if (t1)
		{
			t1 = QI((G->vr_agaw_round == 1.0f) || kept);
		}
		t1 = QI(gone && QF(t1));
		if (t1)
		{
			t2 = E(g_)->enemy.ofs () == p;
		}
		qc::VR_AGT_Check(QI(t0), float(QF(t1) && t2));
		// if(vr_agaw_round == 0 && g.vr_ag_prop)
		if ((G->vr_agaw_round == 0.0f) && E(g_)->vr_ag_prop.bits ())
		{
			// vr_agaw_round = 1;
			G->vr_agaw_round = 1.0f;
			// VR_AGAW_Calm(g);
			qc::VR_AGAW_Calm(g_);
			// vr_agaw_step = 1;
			G->vr_agaw_step = 1.0f;
			// vr_agaw_until = time + 0.5; // (its weapon placed in its other hand: drawn)
			G->vr_agaw_until = G->time + 0.5f;
			// return;
			return;
		}
		// vr_agaw_case = vr_agaw_case + 1;
		G->vr_agaw_case = G->vr_agaw_case + 1.0f;
		// vr_agaw_step = 0;
		G->vr_agaw_step = 0.0f;
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGAW_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGAW_Name (F(OFS_PARM0));
}
void VR_AGAW_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGAW_Wid (F(OFS_PARM0));
}
void VR_AGAW_Dual ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGAW_Dual (F(OFS_PARM0));
}
void VR_AGAW_Holds ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGAW_Holds (I(OFS_PARM0));
}
void VR_AGAW_PunchFrom ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_PunchFrom (QV(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAW_PunchThrough ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_PunchThrough (QV(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAW_Target ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGAW_Target (I(OFS_PARM0), I(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_AGAW_Calm ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_Calm (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAW_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_End ();
	QCPP_DONEG();
}
void VR_AGAW_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_Spawn (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAW_DualBlow ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_DualBlow (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAW_Watch ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_Watch (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGAW_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGAW_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
