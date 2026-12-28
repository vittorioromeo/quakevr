// vr_embedfire_test.cpp -- the game code of QuakeC's vr_embedfire_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_embedfire_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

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
constexpr int VR_EF_To = 4295;
constexpr int VR_EF_Trigger = 4296;
constexpr int VR_EF_Begin = 4297;
constexpr int VR_EF_Next = 4298;
constexpr int VR_EF_Note = 4299;
constexpr int VR_EF_Stab = 4300;
constexpr int VR_EF_ShotCheck = 4301;
constexpr int VR_EF_Frame = 4302;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embedfire_test.qc:36
void VR_EF_To (float xS)
{
	QCPP_FN (VR_EF_To);
	G->vr_ef_s = xS;
	G->vr_ef_t0 = G->time;
}

// vr_embedfire_test.qc:42
void VR_EF_Trigger (float xOn)
{
	QCPP_FN (VR_EF_Trigger);
	int ternary;
	G->vr_ef_pressed = xOn;
	if (G->vr_ef_flat != 0.0f)
	{
		if (xOn != 0.0f)
		{
			ternary = QS ("+attack\n").id ();
		}
		else
		{
			ternary = QS ("-attack\n").id ();
		}
		bi::localcmd (Str (ternary));
		return;
	}
	bi::localcmd (bi::sprintf (QS ("vr_mock_button main trigger %g\n"), xOn));
}

// vr_embedfire_test.qc:55
void VR_EF_Begin (float xAsk)
{
	QCPP_FN (VR_EF_Begin);
	int ternary;
	G->vr_ef_flat = xAsk == 78.0f;
	if (G->vr_ef_flat != 0.0f)
	{
		ternary = QS ("embedfireflat").id ();
	}
	else
	{
		ternary = QS ("embedfire").id ();
	}
	qc::VR_Test_BeginFlags (Str (ternary), qk::VR_TEST_LOUD);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	bi::cvar_set (QS ("vr_melee_push"), QS ("0"));
	if (!QI (G->vr_ef_flat))
	{
		bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	}
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_et_on = xAsk;
	G->vr_et_case = 0.0f;
	qc::VR_EF_To (0.0f);
	qc::VR_ET_To (0.0f);
}

// vr_embedfire_test.qc:76
void VR_EF_Next (Ent self)
{
	QCPP_FN (VR_EF_Next);
	qc::VR_EF_Trigger (0.0f);
	qc::VR_EF_To (0.0f);
	qc::VR_EH_NextCase (self);
}

// vr_embedfire_test.qc:84
void VR_EF_Note (Ent self)
{
	QCPP_FN (VR_EF_Note);
	float ternary;
	int p = self.ofs ();
	G->vr_ef_cells = E (p)->ammo_cells;
	if (G->vr_et_m != G->world)
	{
		ternary = E (G->vr_et_m)->health;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ef_health = ternary;
	G->vr_ef_shots = G->dw_variant_shots;
	G->vr_ef_pshots = G->vr_pfire_shots;
}

// vr_embedfire_test.qc:94
float VR_EF_Stab (float t)
{
	QCPP_FN (VR_EF_Stab);
	int p = G->self.ofs ();
	if (!QI (G->vr_ef_flat))
	{
		if (G->vr_et_s == 0.0f)
		{
			G->vr_eh_givecmd = QS ("vr_ad_test 207\n");
			G->vr_eh_flags = 0.0f;
		}
		if ((G->vr_et_s == 3.0f) && (G->vr_et_case == 0.0f) && (!G->vr_ef_pressed))
		{
			// (aimed, the glide next: charging in the hand as it goes in)
			qc::VR_EF_Trigger (1.0f);
			G->vr_ef_starts = G->dw_lc_starts;
		}
		return qc::VR_EH_Blow (WID_LIGHTNING, 6.0f, 0.0f, 0.0f, t);
	}
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
		bi::localcmd (QS ("vr_ad_test 207\n"));
		G->vr_et_m = G->world;
		qc::VR_ET_To (1.0f);
		return 0.0f;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.800000012f))
	{
		qc::VR_PE_Grunt (42.0f);
		qc::VR_ET_To (2.0f);
		return 0.0f;
	}
	if ((G->vr_et_s == 2.0f) && (t > 0.600000024f))
	{
		if (G->vr_et_case == 0.0f)
		{
			qc::VR_EF_Trigger (1.0f);
			G->vr_ef_starts = G->dw_lc_starts;
		}
		qc::VR_ET_To (3.0f);
		return 0.0f;
	}
	bool t1 = t > 0.150000006f;
	if ((G->vr_et_s == 3.0f) && t1)
	{
		bi::localcmd (QS ("vr_flat_punch v\n"));
		qc::VR_ET_To (4.0f);
		return 0.0f;
	}
	float t0 = G->vr_et_s == 4.0f;
	if (QI (t0))
	{
		int t90 = qc::VR_EH_Blade (game::self ()).ofs ();
		t1 = (t90 != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t0 && t1)
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_embedfire_test.qc:149
void VR_EF_ShotCheck (Ent self, Ent w, float xProp)
{
	QCPP_FN (VR_EF_ShotCheck);
	int p = self.ofs ();
	float shots = G->dw_variant_shots - G->vr_ef_shots;
	float pshots = G->vr_pfire_shots - G->vr_ef_pshots;
	float t0 = (shots == 1.0f) && (pshots == (xProp != 0.0f ? 1.0f : 0.0f));
	bi::sprintf (QS ("%s: one shot fired %s (shots %g, from a prop %g)"),
	             G->vr_ef_name,
	             xProp != 0.0f ? QS ("from the stuck Lance").id () : QS ("from the hand").id (),
	             shots,
	             pshots);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_ef_cells - E (p)->ammo_cells) == 6.0f;
	bi::sprintf (QS ("%s: 6 cells spent, once (%g)"), G->vr_ef_name, G->vr_ef_cells - E (p)->ammo_cells);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_et_m != G->world && (G->vr_ef_health - E (G->vr_et_m)->health) >= 150.0f;
	bi::sprintf (QS ("%s: the grunt hit by the bolt (%g damage)"),
	             G->vr_ef_name,
	             G->vr_et_m != G->world ? G->vr_ef_health - E (G->vr_et_m)->health : 0.0f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->dw_lc_starts == (G->vr_ef_starts + 1.0f);
	bi::sprintf (QS ("%s: one charge, carried through (%g begun)"), G->vr_ef_name, G->dw_lc_starts - G->vr_ef_starts);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if (xProp && (w != G->world))
	{
		glm::vec3 m = bi::weapondrawnpose (w, 0.0f, 6.0f);
		// VR_Test_Check(vlen(dw_lance_last_from - m) < 1 && vlen(m - w.origin) > 8, sprintf("%s: the bolt from the stuck Lance's tip (%.2f units off its muzzle, %.1f from
		t0 = qbi::vlen (G->dw_lance_last_from - m) < 1.0f && qbi::vlen (m - E (w)->origin) > 8.0f;
		float t1 = qbi::vlen (G->dw_lance_last_from - m);
		F (OFS_RETURN) = qbi::vlen (m - E (w)->origin);
		bi::sprintf (QS ("%s: the bolt from the stuck Lance's tip (%.2f units off its muzzle, %.1f from its handle)"),
		             G->vr_ef_name,
		             t1,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	if (G->vr_ef_flat && (w != G->world))
	{
		// VR_Test_Check(w.vr_hold_flatpulls == vr_ef_pulls, sprintf("%s: the fire button held and let go is no pull (%g pulls)", vr_ef_name, w.vr_hold_flatpulls - vr_ef_p
		t0 = E (w)->vr_hold_flatpulls == G->vr_ef_pulls;
		bi::sprintf (QS ("%s: the fire button held and let go is no pull (%g pulls)"),
		             G->vr_ef_name,
		             E (w)->vr_hold_flatpulls - G->vr_ef_pulls);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
}

// vr_embedfire_test.qc:172
void VR_EF_Frame ()
{
	QCPP_FN (VR_EF_Frame);
	float t0, t1;
	int ternary_77506, ternary_77507;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float u = G->time - G->vr_ef_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	float full = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge));
	if (G->vr_et_case > (G->vr_ef_flat != 0.0f ? 2.0f : 3.0f))
	{
		qc::VR_EF_Trigger (0.0f);
		if (!QI (G->vr_ef_flat))
		{
			bi::localcmd (QS ("vr_mock_hand_to_absolute 0\n"));
		}
		qc::VR_PE_Finish ();
		return;
	}
	if (((G->vr_ef_s == 0.0f) && (t > qk::VR_ET_GIVEUP)) || ((G->vr_ef_s > 0.0f) && (u > qk::VR_ET_GIVEUP)))
	{
		bi::sprintf (QS ("timed out: case %g state %g/%g"), G->vr_et_case, G->vr_et_s, G->vr_ef_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_EF_Next (game::self ());
		return;
	}
	qc::VR_PE_HoldStill ();
	// if(vr_et_m != world && vr_et_m.health > 0 && vr_et_m.health < VR_EF_HEALTH - 1000)
	if ((G->vr_et_m != G->world) && (E (G->vr_et_m)->health > 0.0f) && (E (G->vr_et_m)->health < 4000.0f))
	{
		// (the stab's and the bolts' damage measured, never killed)
		G->vr_et_m.set (&qfields::health, qk::VR_EF_HEALTH);
	}
	if (G->vr_ef_s == 0.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			if (G->vr_et_case == 0.0f)
			{
				ternary_77506 = QS ("charged in the hand, let go stuck").id ();
			}
			else
			{
				if (G->vr_et_case == 1.0f)
				{
					ternary_77507 = QS ("charged and let go stuck").id ();
				}
				else
				{
					ternary_77507 = G->vr_et_case == 3.0f
					                    ? QS ("pulled out charging").id ()
					                    : (G->vr_ef_flat != 0.0f ? QS ("a tap of the fire button").id ()
					                                             : QS ("the hand off it").id ());
				}
				ternary_77506 = ternary_77507;
			}
			G->vr_ef_name = game::Str (ternary_77506);
			Ent (p).set (&qfields::ammo_cells, 100.0f);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
			qc::VRSetAttackFinished (game::self (), qk::cVR_OffHand, 0.0f);
			G->vr_ef_pressed = 0.0f;
		}
		if (!QI (qc::VR_EF_Stab (t)))
		{
			return;
		}
		t0 = w != G->world.ofs ();
		bi::sprintf (QS ("%s: the Lance sticks in the grunt"), G->vr_ef_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_EF_Next (game::self ());
			return;
		}
		// VR_Test_Check(VR_PropFire_Held(p, h) == w, sprintf("%s: its hand drives it (embed_fire %g, hands %g)", vr_ef_name, weaponvalue(w.model, "embed_fire"), w.vr_hold
		t0 = qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		bi::weaponvalue (E (w)->model, QS ("embed_fire"));
		bi::sprintf (QS ("%s: its hand drives it (embed_fire %g, hands %g)"), G->vr_ef_name, F (OFS_RETURN), E (w)->vr_hold_hands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_ef_pulls = E (w)->vr_hold_flatpulls;
		if (G->vr_et_case == 0.0f)
		{
			t0 = E (p)->dw_lc1 > 0.0f && G->dw_lc_starts == (G->vr_ef_starts + 1.0f);
			bi::sprintf (QS ("%s: stuck charging (%.2f), the hand's charge (%g begun)"),
			             G->vr_ef_name,
			             E (p)->dw_lc1,
			             G->dw_lc_starts - G->vr_ef_starts);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EF_To (12.0f);
			return;
		}
		if (G->vr_et_case == 1.0f || (G->vr_ef_flat && (G->vr_et_case == 2.0f)))
		{
			qc::VR_EF_To (11.0f);
			return;
		}
		if (G->vr_et_case == 2.0f)
		{
			bi::localcmd (QS ("-grabmain\nvr_mock_button main grip 0\n"));
			qc::VR_EF_To (20.0f);
			return;
		}
		qc::VR_EF_To (40.0f);
		return;
	}
	if ((G->vr_ef_s == 11.0f) && (u > 0.200000003f))
	{
		qc::VR_EF_Trigger (1.0f);
		G->vr_ef_starts = G->dw_lc_starts;
		qc::VR_EF_To (G->vr_ef_flat && (G->vr_et_case == 2.0f) ? 30.0f : 12.0f);
		return;
	}
	if ((G->vr_ef_s == 12.0f) && ((E (p)->dw_lc1 >= 1.0f) || (u > (full + 1.0f))))
	{
		// VR_Test_Check(p.dw_lc1 >= 1 && w != world && VR_PropFire_Held(p, h) == w, sprintf("%s: charged full on the stuck Lance (%.2f), still held", vr_ef_name, p.dw_lc1
		t1 = w != G->world.ofs ();
		t0 = (E (p)->dw_lc1 >= 1.0f) && t1 && (qc::VR_PropFire_Held (Ent (p), h).ofs () == w);
		bi::sprintf (QS ("%s: charged full on the stuck Lance (%.2f), still held"), G->vr_ef_name, E (p)->dw_lc1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EF_Note (game::self ());
		qc::VR_EF_Trigger (0.0f);
		qc::VR_EF_To (13.0f);
		return;
	}
	if ((G->vr_ef_s == 13.0f) && ((G->dw_variant_shots != G->vr_ef_shots) || (u > qk::VR_EF_SHOT_WAIT)))
	{
		qc::VR_EF_ShotCheck (game::self (), Ent (w), 1.0f);
		qc::VR_EF_To (14.0f);
		return;
	}
	if (((G->vr_ef_s == 14.0f) || (G->vr_ef_s == 45.0f)) && (u > qk::VR_EF_SETTLE))
	{
		qc::VR_EF_Next (game::self ());
		return;
	}
	if ((G->vr_ef_s == 20.0f) && ((w == G->world.ofs ()) || (u > 1.0f)))
	{
		int was = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		t1 = was != G->world.ofs ();
		t0 = ((w == G->world.ofs ()) && t1 && (E (was)->vr_hold_hands == 0.0f)) && qc::VR_AxeStick_IsStuck (Ent (was));
		bi::sprintf (QS ("%s: let go, it stays stuck (hands %g)"),
		             G->vr_ef_name,
		             was != G->world.ofs () ? E (was)->vr_hold_hands : -1.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EF_Note (game::self ());
		G->vr_ef_starts = G->dw_lc_starts;
		qc::VR_EF_Trigger (1.0f);
		qc::VR_EF_To (21.0f);
		return;
	}
	if ((G->vr_ef_s == 21.0f) && (u > (full + 0.300000012f)))
	{
		qc::VR_EF_Trigger (0.0f);
		qc::VR_EF_To (22.0f);
		return;
	}
	if ((G->vr_ef_s == 22.0f) && (u > qk::VR_EF_SHOT_WAIT))
	{
		t1 = G->vr_pfire_shots == G->vr_ef_pshots;
		t0 = ((G->dw_variant_shots == G->vr_ef_shots) && t1) && E (p)->ammo_cells == G->vr_ef_cells &&
		     (G->dw_lc_starts == G->vr_ef_starts);
		bi::sprintf (QS ("%s: the trigger held and let go fires nothing (shots %g, charges %g, cells %g)"),
		             G->vr_ef_name,
		             G->dw_variant_shots - G->vr_ef_shots,
		             G->dw_lc_starts - G->vr_ef_starts,
		             G->vr_ef_cells - E (p)->ammo_cells);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EF_Next (game::self ());
		return;
	}
	if ((G->vr_ef_s == 30.0f) && (u > 0.100000001f))
	{
		qc::VR_EF_Note (game::self ());
		qc::VR_EF_Trigger (0.0f);
		qc::VR_EF_To (31.0f);
		return;
	}
	if ((G->vr_ef_s == 31.0f) && (u > 0.150000006f))
	{
		float pulls = w != G->world.ofs () ? E (w)->vr_hold_flatpulls - G->vr_ef_pulls : -1.0f;
		t0 = (pulls == 1.0f) && (G->dw_variant_shots == G->vr_ef_shots) && (E (p)->ammo_cells == G->vr_ef_cells);
		bi::sprintf (QS ("%s: a pull, no shot (pulls %g, shots %g, cells %g)"),
		             G->vr_ef_name,
		             pulls,
		             G->dw_variant_shots - G->vr_ef_shots,
		             G->vr_ef_cells - E (p)->ammo_cells);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EF_Next (game::self ());
		return;
	}
	if (G->vr_ef_s == 40.0f)
	{
		qc::VR_EF_Trigger (1.0f);
		G->vr_ef_starts = G->dw_lc_starts;
		qc::VR_EF_To (41.0f);
		return;
	}
	if ((G->vr_ef_s == 41.0f) && ((E (p)->dw_lc1 >= qk::VR_EF_PULL_AT) || (u > (full + 1.0f))))
	{
		t0 = E (p)->dw_lc1 >= qk::VR_EF_PULL_AT && E (p)->dw_lc1 < 1.0f && (w != G->world.ofs ());
		bi::sprintf (QS ("%s: charging on the stuck Lance (%.2f)"), G->vr_ef_name, E (p)->dw_lc1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w != G->world.ofs ())
		{
			glm::vec3 v4 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			               (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (v4 - (E (w)->vr_stick_dir *
			                        (((qbi::max_ (0.0f, E (w)->vr_hold_err) + E (w)->vr_stick_depth) + E (w)->vr_stick_slide) +
			                         12.0f)),
			                  qk::VR_EF_PULL_TIME);
		}
		qc::VR_EF_To (42.0f);
		return;
	}
	// else if(vr_ef_s == 42 && ((w == world && VRGetEntWeapon(p, h) == WID_LIGHTNING) || u > VR_EF_PULL_TIME + 1))
	if ((G->vr_ef_s == 42.0f) &&
	    ((w == G->world.ofs () &&
	      ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_LIGHTNING) ||
	     (u > 1.45000005f)))
	{
		t1 = (w == G->world.ofs () && qc::DW_LanceInHand (game::self (), h) && (E (p)->dw_lc1 > 0.0f)) &&
		     G->dw_lc_starts == (G->vr_ef_starts + 1.0f);
		bi::sprintf (QS ("%s: out in the hand, the charge going on (%.2f, %g begun)"),
		             G->vr_ef_name,
		             E (p)->dw_lc1,
		             G->dw_lc_starts - G->vr_ef_starts);
		qc::VR_Test_Check (t1, Str (QI (F (OFS_RETURN))));
		qc::VR_EF_To (43.0f);
		return;
	}
	if (G->vr_ef_s == 43.0f && (E (p)->dw_lc1 >= 1.0f || u > (full + 1.0f)))
	{
		qc::VR_EF_Note (game::self ());
		qc::VR_EF_Trigger (0.0f);
		qc::VR_EF_To (44.0f);
		return;
	}
	if (G->vr_ef_s == 44.0f && ((G->dw_variant_shots != G->vr_ef_shots) || (u > qk::VR_EF_SHOT_WAIT)))
	{
		qc::VR_EF_ShotCheck (game::self (), G->world, 0.0f);
		qc::VR_EF_To (45.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
