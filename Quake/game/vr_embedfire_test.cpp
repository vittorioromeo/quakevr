// vr_embedfire_test.cpp -- the game code of QuakeC's vr_embedfire_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_embedfire_test.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_EF_To = 4295;
constexpr int VR_EF_Trigger = 4296;
constexpr int VR_EF_Begin = 4297;
constexpr int VR_EF_Next = 4298;
constexpr int VR_EF_Note = 4299;
constexpr int VR_EF_Stab = 4300;
constexpr int VR_EF_ShotCheck = 4301;
constexpr int VR_EF_Frame = 4302;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_tap_of_the_fire_button {60028}; // "a tap of the fire button"
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm charged_and_let_go_stuck {60026}; // "charged and let go stuck"
constexpr game::StrImm charged_in_the_hand_let_go {60025}; // "charged in the hand, let go stuck"
constexpr game::StrImm embed_fire {53474}; // "embed_fire"
constexpr game::StrImm embedfire {60016}; // "embedfire"
constexpr game::StrImm embedfireflat {60015}; // "embedfireflat"
constexpr game::StrImm from_the_hand {60019}; // "from the hand"
constexpr game::StrImm from_the_stuck_lance {60018}; // "from the stuck Lance"
constexpr game::StrImm grabmain_nl_vr_mock_button_main {60033}; // "-grabmain\nvr_mock_button main grip 0\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pulled_out_charging {60027}; // "pulled out charging"
constexpr game::StrImm s_6_cells_spent_once_g {60020}; // "%s: 6 cells spent, once (%g)"
constexpr game::StrImm s_a_pull_no_shot_pulls {60037}; // "%s: a pull, no shot (pulls %g, shots %g, cells %g)"
constexpr game::StrImm s_charged_full_on_the_stuck {60034}; // "%s: charged full on the stuck Lance (%.2f), still held"
constexpr game::StrImm s_charging_on_the_stuck_lance {60038}; // "%s: charging on the stuck Lance (%.2f)"
constexpr game::StrImm s_its_hand_drives_it_embed {60031}; // "%s: its hand drives it (embed_fire %g, hands %g)"
constexpr game::StrImm s_let_go_it_stays_stuck {60035}; // "%s: let go, it stays stuck (hands %g)"
constexpr game::StrImm s_one_charge_carried_through_g {60022}; // "%s: one charge, carried through (%g begun)"
constexpr game::StrImm s_one_shot_fired_s_shots {60017}; // "%s: one shot fired %s (shots %g, from a prop %g)"
constexpr game::StrImm s_out_in_the_hand_the {60040}; // "%s: out in the hand, the charge going on (%.2f, %g begun)"
constexpr game::StrImm s_stuck_charging_2f_the_hand {60032}; // "%s: stuck charging (%.2f), the hand's charge (%g begun)"
constexpr game::StrImm s_the_bolt_from_the_stuck {60023}; // "%s: the bolt from the stuck Lance's tip (%.2f units off i..."
constexpr game::StrImm s_the_fire_button_held_and {60024}; // "%s: the fire button held and let go is no pull (%g pulls)"
constexpr game::StrImm s_the_grunt_hit_by_the {60021}; // "%s: the grunt hit by the bolt (%g damage)"
constexpr game::StrImm s_the_lance_sticks_in_the {60030}; // "%s: the Lance sticks in the grunt"
constexpr game::StrImm s_the_trigger_held_and_let {60036}; // "%s: the trigger held and let go fires nothing (shots %g, ..."
constexpr game::StrImm the_hand_off_it {60029}; // "the hand off it"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_case_g_state_g {59998}; // "timed out: case %g state %g/%g"
constexpr game::StrImm vr_ad_test_207_nl {59971}; // "vr_ad_test 207\n"
constexpr game::StrImm vr_flat_punch_v_nl {59889}; // "vr_flat_punch v\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_melee_push {52651}; // "vr_melee_push"
constexpr game::StrImm vr_mock_button_main_trigger_g {60014}; // "vr_mock_button main trigger %g\n"
constexpr game::StrImm vr_mock_hand_to_absolute_0 {59219}; // "vr_mock_hand_to_absolute 0\n"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embedfire_test.qc:36
void VR_EF_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_To);
	// vr_ef_s = xS;
	G->vr_ef_s = xS;
	// vr_ef_t0 = time;
	G->vr_ef_t0 = G->time;
	// };
}

// vr_embedfire_test.qc:42
void VR_EF_Trigger (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Trigger);
	int ternary;
	// vr_ef_pressed = xOn;
	G->vr_ef_pressed = xOn;
	// if(vr_ef_flat)
	if (G->vr_ef_flat != 0.0f)
	{
		// localcmd(xOn ? "+attack\n" : "-attack\n");
		if (xOn != 0.0f)
		{
			ternary = qstr::attack_nl.id ();
		}
		else
		{
			ternary = qstr::attack_nl_2.id ();
		}
		bi::localcmd (Str (ternary));
		// };
		return;
	}
	// localcmd(sprintf("vr_mock_button main trigger %g\n", xOn));
	bi::localcmd (bi::sprintf (qstr::vr_mock_button_main_trigger_g, xOn));
	// };
}

// vr_embedfire_test.qc:55
void VR_EF_Begin (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Begin);
	int ternary;
	// vr_ef_flat = xAsk == 78;
	G->vr_ef_flat = xAsk == 78.0f;
	// VR_Test_BeginFlags(vr_ef_flat ? "embedfireflat" : "embedfire", VR_TEST_LOUD);
	if (G->vr_ef_flat != 0.0f)
	{
		ternary = qstr::embedfireflat.id ();
	}
	else
	{
		ternary = qstr::embedfire.id ();
	}
	qc::VR_Test_BeginFlags (Str (ternary), G->TRUE_);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// cvar_set("vr_melee_push", "0");
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	// if(!vr_ef_flat)
	if (!QI (G->vr_ef_flat))
	{
		// localcmd("vr_mock_hand_to_absolute 1\n");
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	}
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = xAsk;
	G->vr_et_on = xAsk;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_EF_To(0);
	qc::VR_EF_To (0.0f);
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_embedfire_test.qc:76
void VR_EF_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Next);
	// VR_EF_Trigger(FALSE);
	qc::VR_EF_Trigger (G->cVR_OffHand);
	// VR_EF_To(0);
	qc::VR_EF_To (0.0f);
	// VR_EH_NextCase();
	qc::VR_EH_NextCase (self);
	// };
}

// vr_embedfire_test.qc:84
void VR_EF_Note (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Note);
	float ternary;
	int p;
	// entity p = self;
	p = self.ofs ();
	// vr_ef_cells = p.ammo_cells;
	G->vr_ef_cells = E (p)->ammo_cells;
	// vr_ef_health = vr_et_m != world ? vr_et_m.health : 0;
	if (G->vr_et_m != G->world)
	{
		ternary = E (G->vr_et_m)->health;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ef_health = ternary;
	// vr_ef_shots = dw_variant_shots;
	G->vr_ef_shots = G->dw_variant_shots;
	// vr_ef_pshots = vr_pfire_shots;
	G->vr_ef_pshots = G->vr_pfire_shots;
	// };
}

// vr_embedfire_test.qc:94
float VR_EF_Stab (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Stab);
	float t0;
	int p;
	bool t1;
	// entity p = self;
	p = G->self.ofs ();
	// if(!vr_ef_flat)
	if (!QI (G->vr_ef_flat))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_eh_givecmd = "vr_ad_test 207\n";
			G->vr_eh_givecmd = qstr::vr_ad_test_207_nl;
			// vr_eh_flags = 0;
			G->vr_eh_flags = 0.0f;
		}
		// if(vr_et_s == 3 && vr_et_case == 0 && !vr_ef_pressed)
		t0 = (G->vr_et_s == 3.0f) && (G->vr_et_case == 0.0f);
		if (t0 && (!G->vr_ef_pressed))
		{
			// VR_EF_Trigger(TRUE); // (aimed, the glide next: charging in the hand as it goes in)
			qc::VR_EF_Trigger (G->TRUE_);
			// vr_ef_starts = dw_lc_starts;
			G->vr_ef_starts = G->dw_lc_starts;
		}
		// return VR_EH_Blow(WID_LIGHTNING, 6, 0, FALSE, t);
		return qc::VR_EH_Blow (11.0f, 6.0f, 0.0f, G->cVR_OffHand, t);
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty (Ent (p), G->TRUE_);
		// localcmd("vr_ad_test 207\n");
		bi::localcmd (qstr::vr_ad_test_207_nl);
		// vr_et_m = world;
		G->vr_et_m = G->world;
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 1 && t > 0.8)
	if ((G->vr_et_s == 1.0f) && (t > 0.800000012f))
	{
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt (42.0f);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 2 && t > 0.6)
	if ((G->vr_et_s == 2.0f) && (t > 0.600000024f))
	{
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_EF_Trigger(TRUE);
			qc::VR_EF_Trigger (G->TRUE_);
			// vr_ef_starts = dw_lc_starts;
			G->vr_ef_starts = G->dw_lc_starts;
		}
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 3 && t > 0.15)
	t1 = t > 0.150000006f;
	if ((G->vr_et_s == 3.0f) && t1)
	{
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == 4 && (VR_EH_Blade() != world || t > 0.9))
	t0 = G->vr_et_s == 4.0f;
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
		t1 = (I (OFS_RETURN) != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t0 && t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_embedfire_test.qc:149
void VR_EF_ShotCheck (Ent self, Ent w, float xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_ShotCheck);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float shots, pshots, ternary, ternary_77506, t0;
	int p, ternary_77505;
	glm::vec3 m;
	// entity p = self;
	p = self.ofs ();
	// float shots = dw_variant_shots - vr_ef_shots;
	shots = G->dw_variant_shots - G->vr_ef_shots;
	// float pshots = vr_pfire_shots - vr_ef_pshots;
	pshots = G->vr_pfire_shots - G->vr_ef_pshots;
	// VR_Test_Check(shots == 1 && pshots == (xProp ? 1 : 0), sprintf("%s: one shot fired %s (shots %g, from a prop %g)", vr_ef_name,
	t0 = shots == 1.0f;
	if (QI (t0))
	{
		if (xProp != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		t1 = pshots == ternary;
	}
	t0 = t0 && t1;
	// xProp ? "from the stuck Lance" : "from the hand", shots, pshots));
	if (xProp != 0.0f)
	{
		ternary_77505 = qstr::from_the_stuck_lance.id ();
	}
	else
	{
		ternary_77505 = qstr::from_the_hand.id ();
	}
	bi::sprintf (qstr::s_one_shot_fired_s_shots, G->vr_ef_name, ternary_77505, shots, pshots);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_ef_cells - p.ammo_cells == 6, sprintf("%s: 6 cells spent, once (%g)", vr_ef_name, vr_ef_cells - p.ammo_cells));
	t0 = (G->vr_ef_cells - E (p)->ammo_cells) == 6.0f;
	t1 = G->vr_ef_cells - E (p)->ammo_cells;
	bi::sprintf (qstr::s_6_cells_spent_once_g, G->vr_ef_name, t1);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_et_m != world && vr_ef_health - vr_et_m.health >= 150, sprintf("%s: the grunt hit by the bolt (%g damage)", vr_ef_name,
	t0 = G->vr_et_m != G->world && (G->vr_ef_health - E (G->vr_et_m)->health) >= 150.0f;
	// vr_et_m != world ? vr_ef_health - vr_et_m.health : 0));
	if (G->vr_et_m != G->world)
	{
		ternary_77506 = G->vr_ef_health - E (G->vr_et_m)->health;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	bi::sprintf (qstr::s_the_grunt_hit_by_the, G->vr_ef_name, ternary_77506);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(dw_lc_starts == vr_ef_starts + 1, sprintf("%s: one charge, carried through (%g begun)", vr_ef_name, dw_lc_starts - vr_ef_starts));
	t0 = G->dw_lc_starts == (G->vr_ef_starts + 1.0f);
	t1 = G->dw_lc_starts - G->vr_ef_starts;
	bi::sprintf (qstr::s_one_charge_carried_through_g, G->vr_ef_name, t1);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(xProp && w != world)
	if (xProp && (w != G->world))
	{
		// vector m = weapondrawnpose(w, 0, 6);
		m = bi::weapondrawnpose (w, 0.0f, 6.0f);
		// VR_Test_Check(vlen(dw_lance_last_from - m) < 1 && vlen(m - w.origin) > 8, sprintf("%s: the bolt from the stuck Lance's tip (%.2f units off its muzzle, %.1f from
		t0 = qbi::vlen (G->dw_lance_last_from - m) < 1.0f && qbi::vlen (m - E (w)->origin) > 8.0f;
		// vr_ef_name, vlen(dw_lance_last_from - m), vlen(m - w.origin)));
		t1 = qbi::vlen (G->dw_lance_last_from - m);
		F (OFS_RETURN) = qbi::vlen (m - E (w)->origin);
		bi::sprintf (qstr::s_the_bolt_from_the_stuck, G->vr_ef_name, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// if(vr_ef_flat && w != world)
	if (G->vr_ef_flat && (w != G->world))
	{
		// VR_Test_Check(w.vr_hold_flatpulls == vr_ef_pulls, sprintf("%s: the fire button held and let go is no pull (%g pulls)", vr_ef_name, w.vr_hold_flatpulls - vr_ef_p
		t0 = E (w)->vr_hold_flatpulls == G->vr_ef_pulls;
		bi::sprintf (qstr::s_the_fire_button_held_and, G->vr_ef_name, E (w)->vr_hold_flatpulls - G->vr_ef_pulls);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_embedfire_test.qc:172
void VR_EF_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EF_Frame);
	float t6 = F (85369); // (read before written on a path: the VM's slot)
	float t7 = F (85383); // (read before written on a path: the VM's slot)
	float t, u, h, full, ternary, ternary_77510, ternary_77512, pulls, ternary_77514, t0, t1;
	int p, w, ternary_77506, ternary_77507, ternary_77508, ternary_77509, was;
	glm::vec3 v3, v4;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float u = time - vr_ef_t0;
	u = G->time - G->vr_ef_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// float full = max(0.05, cvar_hget(cvarh_vr_dw_lance_charge));
	full = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge));
	// if(vr_et_case > (vr_ef_flat ? 2 : 3))
	if (G->vr_ef_flat != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 3.0f;
	}
	if (G->vr_et_case > ternary)
	{
		// VR_EF_Trigger(FALSE);
		qc::VR_EF_Trigger (G->cVR_OffHand);
		// if(!vr_ef_flat)
		if (!QI (G->vr_ef_flat))
		{
			// localcmd("vr_mock_hand_to_absolute 0\n");
			bi::localcmd (qstr::vr_mock_hand_to_absolute_0);
		}
		// VR_PE_Finish();
		qc::VR_PE_Finish ();
		// return;
		return;
	}
	// if((vr_ef_s == 0 && t > VR_ET_GIVEUP) || (vr_ef_s > 0 && u > VR_ET_GIVEUP))
	t1 = t > G->MOVETYPE_BOUNCE_;
	t0 = (G->vr_ef_s == 0.0f) && t1;
	if (!QI (t0))
	{
		t6 = u > G->MOVETYPE_BOUNCE_;
		t1 = (G->vr_ef_s > 0.0f) && t6;
	}
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g/%g", vr_et_case, vr_et_s, vr_ef_s));
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s, G->vr_ef_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_EF_Next();
		qc::VR_EF_Next (game::self ());
		// return;
		return;
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill ();
	// if(vr_et_m != world && vr_et_m.health > 0 && vr_et_m.health < VR_EF_HEALTH - 1000)
	t0 = G->vr_et_m != G->world;
	if (QI (t0))
	{
		t1 = E (G->vr_et_m)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (G->vr_et_m)->health < 4000.0f;
	}
	if (t0 && t1)
	{
		// vr_et_m.health = VR_EF_HEALTH; // (the stab's and the bolts' damage measured, never killed)
		G->vr_et_m.set (&qfields::health, G->VR_EF_HEALTH_);
	}
	// if(vr_ef_s == 0)
	if (G->vr_ef_s == 0.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_ef_name = vr_et_case == 0 ? "charged in the hand, let go stuck" : (vr_et_case == 1 ? "charged and let go stuck" :
			if (G->vr_et_case == 0.0f)
			{
				ternary_77506 = qstr::charged_in_the_hand_let_go.id ();
			}
			else
			{
				if (G->vr_et_case == 1.0f)
				{
					ternary_77507 = qstr::charged_and_let_go_stuck.id ();
					// (vr_et_case == 3 ? "pulled out charging" : (vr_ef_flat ? "a tap of the fire button" : "the hand off it")));
				}
				else
				{
					if (G->vr_et_case == 3.0f)
					{
						ternary_77508 = qstr::pulled_out_charging.id ();
					}
					else
					{
						if (G->vr_ef_flat != 0.0f)
						{
							ternary_77509 = qstr::a_tap_of_the_fire_button.id ();
						}
						else
						{
							ternary_77509 = qstr::the_hand_off_it.id ();
						}
						ternary_77508 = ternary_77509;
					}
					ternary_77507 = ternary_77508;
				}
				ternary_77506 = ternary_77507;
			}
			G->vr_ef_name = game::Str (ternary_77506);
			// p.ammo_cells = 100;
			Ent (p).set (&qfields::ammo_cells, 100.0f);
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
			// VRSetAttackFinished(cVR_MainHand, 0);
			qc::VRSetAttackFinished (game::self (), G->TRUE_, 0.0f);
			// VRSetAttackFinished(cVR_OffHand, 0);
			qc::VRSetAttackFinished (game::self (), G->cVR_OffHand, 0.0f);
			// vr_ef_pressed = FALSE;
			G->vr_ef_pressed = G->cVR_OffHand;
		}
		// if(!VR_EF_Stab(t))
		t0 = qc::VR_EF_Stab (t);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// VR_Test_Check(w != world, sprintf("%s: the Lance sticks in the grunt", vr_ef_name));
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_the_lance_sticks_in_the, G->vr_ef_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_EF_Next();
			qc::VR_EF_Next (game::self ());
			// return;
			return;
		}
		// VR_Test_Check(VR_PropFire_Held(p, h) == w, sprintf("%s: its hand drives it (embed_fire %g, hands %g)", vr_ef_name, weaponvalue(w.model, "embed_fire"), w.vr_hold
		t0 = qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		bi::weaponvalue (E (w)->model, qstr::embed_fire);
		bi::sprintf (qstr::s_its_hand_drives_it_embed, G->vr_ef_name, F (OFS_RETURN), E (w)->vr_hold_hands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_ef_pulls = w.vr_hold_flatpulls;
		G->vr_ef_pulls = E (w)->vr_hold_flatpulls;
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_Test_Check(p.dw_lc1 > 0 && dw_lc_starts == vr_ef_starts + 1, sprintf("%s: stuck charging (%.2f), the hand's charge (%g begun)", vr_ef_name,
			t0 = E (p)->dw_lc1 > 0.0f && G->dw_lc_starts == (G->vr_ef_starts + 1.0f);
			// p.dw_lc1, dw_lc_starts - vr_ef_starts));
			bi::sprintf (qstr::s_stuck_charging_2f_the_hand, G->vr_ef_name, E (p)->dw_lc1, G->dw_lc_starts - G->vr_ef_starts);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_EF_To(12);
			qc::VR_EF_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_case == 1 || (vr_ef_flat && vr_et_case == 2))
		if (G->vr_et_case == 1.0f || (G->vr_ef_flat && (G->vr_et_case == 2.0f)))
		{
			// VR_EF_To(11);
			qc::VR_EF_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_case == 2)
		if (G->vr_et_case == 2.0f)
		{
			// localcmd("-grabmain\nvr_mock_button main grip 0\n");
			bi::localcmd (qstr::grabmain_nl_vr_mock_button_main);
			// VR_EF_To(20);
			qc::VR_EF_To (20.0f);
			// return;
			return;
		}
		// VR_EF_To(40);
		qc::VR_EF_To (40.0f);
		// return;
		return;
	}
	// if(vr_ef_s == 11 && u > 0.2)
	t1 = u > 0.200000003f;
	if ((G->vr_ef_s == 11.0f) && t1)
	{
		// VR_EF_Trigger(TRUE);
		qc::VR_EF_Trigger (G->TRUE_);
		// vr_ef_starts = dw_lc_starts;
		G->vr_ef_starts = G->dw_lc_starts;
		// VR_EF_To((vr_ef_flat && vr_et_case == 2) ? 30 : 12);
		if (G->vr_ef_flat && (G->vr_et_case == 2.0f))
		{
			ternary_77510 = 30.0f;
		}
		else
		{
			ternary_77510 = 12.0f;
		}
		qc::VR_EF_To (ternary_77510);
		// };
		return;
	}
	// else if(vr_ef_s == 12 && (p.dw_lc1 >= 1 || u > full + 1))
	t0 = G->vr_ef_s == 12.0f;
	if (QI (t0))
	{
		t1 = E (p)->dw_lc1 >= 1.0f;
		if (!QI (t1))
		{
			t6 = u > (full + 1.0f);
		}
		t1 = t1 || t6;
	}
	if (t0 && t1)
	{
		// VR_Test_Check(p.dw_lc1 >= 1 && w != world && VR_PropFire_Held(p, h) == w, sprintf("%s: charged full on the stuck Lance (%.2f), still held", vr_ef_name, p.dw_lc1
		t1 = w != G->world.ofs ();
		t0 = (E (p)->dw_lc1 >= 1.0f) && t1;
		if (QI (t0))
		{
			t1 = qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::s_charged_full_on_the_stuck, G->vr_ef_name, E (p)->dw_lc1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_EF_Note();
		qc::VR_EF_Note (game::self ());
		// VR_EF_Trigger(FALSE);
		qc::VR_EF_Trigger (G->cVR_OffHand);
		// VR_EF_To(13);
		qc::VR_EF_To (13.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 13 && (dw_variant_shots != vr_ef_shots || u > VR_EF_SHOT_WAIT))
	t0 = G->vr_ef_s == 13.0f;
	if (QI (t0))
	{
		t6 = u > G->VR_RAGDOLL_LETGO_SPARE_;
		t1 = (G->dw_variant_shots != G->vr_ef_shots) || t6;
	}
	if (t0 && t1)
	{
		// VR_EF_ShotCheck(w, TRUE);
		qc::VR_EF_ShotCheck (game::self (), Ent (w), G->TRUE_);
		// VR_EF_To(14);
		qc::VR_EF_To (14.0f);
		// };
		return;
	}
	// else if((vr_ef_s == 14 || vr_ef_s == 45) && u > VR_EF_SETTLE)
	t0 = (G->vr_ef_s == 14.0f) || (G->vr_ef_s == 45.0f);
	t1 = u > G->VR_CARRY_GRIP_WINDOW_;
	if (t0 && t1)
	{
		// VR_EF_Next();
		qc::VR_EF_Next (game::self ());
		// };
		return;
	}
	// else if(vr_ef_s == 20 && (w == world || u > 1))
	t0 = G->vr_ef_s == 20.0f;
	if (QI (t0))
	{
		t6 = u > 1.0f;
		t1 = (w == G->world.ofs ()) || t6;
	}
	if (t0 && t1)
	{
		// entity was = find(world, classname, "thrown_weapon");
		was = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// VR_Test_Check(w == world && was != world && was.vr_hold_hands == 0 && VR_AxeStick_IsStuck(was), sprintf("%s: let go, it stays stuck (hands %g)",
		t1 = was != G->world.ofs ();
		t0 = (w == G->world.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = E (was)->vr_hold_hands == 0.0f;
		}
		t0 = (t0 && t1) && qc::VR_AxeStick_IsStuck (Ent (was));
		// vr_ef_name, was != world ? was.vr_hold_hands : -1));
		if (was != G->world.ofs ())
		{
			ternary_77512 = E (was)->vr_hold_hands;
		}
		else
		{
			ternary_77512 = -1.0f;
		}
		bi::sprintf (qstr::s_let_go_it_stays_stuck, G->vr_ef_name, ternary_77512);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_EF_Note();
		qc::VR_EF_Note (game::self ());
		// vr_ef_starts = dw_lc_starts;
		G->vr_ef_starts = G->dw_lc_starts;
		// VR_EF_Trigger(TRUE);
		qc::VR_EF_Trigger (G->TRUE_);
		// VR_EF_To(21);
		qc::VR_EF_To (21.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 21 && u > full + 0.3)
	t0 = G->vr_ef_s == 21.0f;
	if (QI (t0))
	{
		t1 = u > (full + 0.300000012f);
	}
	if (t0 && t1)
	{
		// VR_EF_Trigger(FALSE);
		qc::VR_EF_Trigger (G->cVR_OffHand);
		// VR_EF_To(22);
		qc::VR_EF_To (22.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 22 && u > VR_EF_SHOT_WAIT)
	if ((G->vr_ef_s == 22.0f) && (u > G->VR_RAGDOLL_LETGO_SPARE_))
	{
		// VR_Test_Check(dw_variant_shots == vr_ef_shots && vr_pfire_shots == vr_ef_pshots && p.ammo_cells == vr_ef_cells && dw_lc_starts == vr_ef_starts,
		t1 = G->vr_pfire_shots == G->vr_ef_pshots;
		t0 = ((G->dw_variant_shots == G->vr_ef_shots) && t1) && E (p)->ammo_cells == G->vr_ef_cells;
		t0 = t0 && (G->dw_lc_starts == G->vr_ef_starts);
		// sprintf("%s: the trigger held and let go fires nothing (shots %g, charges %g, cells %g)", vr_ef_name, dw_variant_shots - vr_ef_shots,
		// dw_lc_starts - vr_ef_starts, vr_ef_cells - p.ammo_cells));
		bi::sprintf (qstr::s_the_trigger_held_and_let,
		             G->vr_ef_name,
		             G->dw_variant_shots - G->vr_ef_shots,
		             G->dw_lc_starts - G->vr_ef_starts,
		             G->vr_ef_cells - E (p)->ammo_cells);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_EF_Next();
		qc::VR_EF_Next (game::self ());
		// };
		return;
	}
	// else if(vr_ef_s == 30 && u > 0.1)
	if ((G->vr_ef_s == 30.0f) && (u > 0.100000001f))
	{
		// VR_EF_Note();
		qc::VR_EF_Note (game::self ());
		// VR_EF_Trigger(FALSE);
		qc::VR_EF_Trigger (G->cVR_OffHand);
		// VR_EF_To(31);
		qc::VR_EF_To (31.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 31 && u > 0.15)
	t1 = u > 0.150000006f;
	if ((G->vr_ef_s == 31.0f) && t1)
	{
		// float pulls = w != world ? w.vr_hold_flatpulls - vr_ef_pulls : -1;
		if (w != G->world.ofs ())
		{
			ternary_77514 = E (w)->vr_hold_flatpulls - G->vr_ef_pulls;
		}
		else
		{
			ternary_77514 = -1.0f;
		}
		pulls = ternary_77514;
		// VR_Test_Check(pulls == 1 && dw_variant_shots == vr_ef_shots && p.ammo_cells == vr_ef_cells, sprintf("%s: a pull, no shot (pulls %g, shots %g, cells %g)",
		t1 = G->dw_variant_shots == G->vr_ef_shots;
		t0 = (pulls == 1.0f) && t1;
		if (QI (t0))
		{
			t1 = E (p)->ammo_cells == G->vr_ef_cells;
		}
		t0 = t0 && t1;
		// vr_ef_name, pulls, dw_variant_shots - vr_ef_shots, vr_ef_cells - p.ammo_cells));
		bi::sprintf (qstr::s_a_pull_no_shot_pulls,
		             G->vr_ef_name,
		             pulls,
		             G->dw_variant_shots - G->vr_ef_shots,
		             G->vr_ef_cells - E (p)->ammo_cells);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_EF_Next();
		qc::VR_EF_Next (game::self ());
		// };
		return;
	}
	// else if(vr_ef_s == 40)
	if (G->vr_ef_s == 40.0f)
	{
		// VR_EF_Trigger(TRUE);
		qc::VR_EF_Trigger (G->TRUE_);
		// vr_ef_starts = dw_lc_starts;
		G->vr_ef_starts = G->dw_lc_starts;
		// VR_EF_To(41);
		qc::VR_EF_To (41.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 41 && (p.dw_lc1 >= VR_EF_PULL_AT || u > full + 1))
	t0 = G->vr_ef_s == 41.0f;
	if (QI (t0))
	{
		t1 = E (p)->dw_lc1 >= G->VR_PARRY_ROCK_;
		if (!QI (t1))
		{
			t6 = u > (full + 1.0f);
		}
		t1 = t1 || t6;
	}
	if (t0 && t1)
	{
		// VR_Test_Check(p.dw_lc1 >= VR_EF_PULL_AT && p.dw_lc1 < 1 && w != world, sprintf("%s: charging on the stuck Lance (%.2f)", vr_ef_name, p.dw_lc1));
		t0 = E (p)->dw_lc1 >= G->VR_PARRY_ROCK_ && E (p)->dw_lc1 < 1.0f;
		t0 = t0 && (w != G->world.ofs ());
		bi::sprintf (qstr::s_charging_on_the_stuck_lance, G->vr_ef_name, E (p)->dw_lc1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_EH_HandTo(VRGetHandPos(h) - w.vr_stick_dir * (max(0, w.vr_hold_err) + w.vr_stick_depth + w.vr_stick_slide + 12), VR_EF_PULL_TIME);
			v4 = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			     (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
			v3 = E (w)->vr_stick_dir;
			F (OFS_RETURN) = qbi::max_ (0.0f, E (w)->vr_hold_err);
			qc::VR_EH_HandTo (v4 - (v3 * (((F (OFS_RETURN) + E (w)->vr_stick_depth) + E (w)->vr_stick_slide) + 12.0f)),
			                  G->vr_reload_out_hand_most);
		}
		// VR_EF_To(42);
		qc::VR_EF_To (42.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 42 && ((w == world && VRGetEntWeapon(p, h) == WID_LIGHTNING) || u > VR_EF_PULL_TIME + 1))
	t1 = G->vr_ef_s == 42.0f;
	if (QI (t1))
	{
		t6 = w == G->world.ofs () &&
		     ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 11.0f;
		t7 = u > 1.45000005f;
		t6 = t6 || t7;
	}
	if (t1 && t6)
	{
		// VR_Test_Check(w == world && DW_LanceInHand(h) && p.dw_lc1 > 0 && dw_lc_starts == vr_ef_starts + 1,
		t1 = w == G->world.ofs () && qc::DW_LanceInHand (game::self (), h);
		if (QI (t1))
		{
			t6 = E (p)->dw_lc1 > 0.0f;
		}
		t1 = (t1 && t6) && G->dw_lc_starts == (G->vr_ef_starts + 1.0f);
		// sprintf("%s: out in the hand, the charge going on (%.2f, %g begun)", vr_ef_name, p.dw_lc1, dw_lc_starts - vr_ef_starts));
		bi::sprintf (qstr::s_out_in_the_hand_the, G->vr_ef_name, E (p)->dw_lc1, G->dw_lc_starts - G->vr_ef_starts);
		qc::VR_Test_Check (t1, Str (QI (F (OFS_RETURN))));
		// VR_EF_To(43);
		qc::VR_EF_To (43.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 43 && (p.dw_lc1 >= 1 || u > full + 1))
	if (G->vr_ef_s == 43.0f && (E (p)->dw_lc1 >= 1.0f || u > (full + 1.0f)))
	{
		// VR_EF_Note();
		qc::VR_EF_Note (game::self ());
		// VR_EF_Trigger(FALSE);
		qc::VR_EF_Trigger (G->cVR_OffHand);
		// VR_EF_To(44);
		qc::VR_EF_To (44.0f);
		// };
		return;
	}
	// else if(vr_ef_s == 44 && (dw_variant_shots != vr_ef_shots || u > VR_EF_SHOT_WAIT))
	if (G->vr_ef_s == 44.0f && ((G->dw_variant_shots != G->vr_ef_shots) || (u > G->VR_RAGDOLL_LETGO_SPARE_)))
	{
		// VR_EF_ShotCheck(world, FALSE);
		qc::VR_EF_ShotCheck (game::self (), G->world, G->cVR_OffHand);
		// VR_EF_To(45);
		qc::VR_EF_To (45.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_EF_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_EF_Trigger ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_Trigger (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_EF_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_Begin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_EF_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_Next (game::self ());
	QCPP_DONEG ();
}
void VR_EF_Note ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_Note (game::self ());
	QCPP_DONEG ();
}
void VR_EF_Stab ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EF_Stab (F (OFS_PARM0));
}
void VR_EF_ShotCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_ShotCheck (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_EF_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_EF_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
