// vr_armedgrunt_bayonet_test.cpp -- the game code of QuakeC's vr_armedgrunt_bayonet_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_bayonet_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGBY_ShotAt = 20954;
constexpr int VR_AGBY_Chances = 20955;
constexpr int VR_AGBY_ChancesBack = 20956;
constexpr int VR_AGBY_Spawn = 20957;
constexpr int VR_AGBY_Has = 20958;
constexpr int VR_AGBY_End = 20959;
constexpr int VR_AGBY_To = 20960;
constexpr int VR_AGBY_Frame = 20961;
constexpr int VR_AGBY_SpawnOne = 20962;
constexpr int VR_AGBY_StripFrame = 20963;
constexpr int VR_AGBY_LoopStop = 20964;
constexpr int VR_AGBY_LoopFrame = 20965;
constexpr int SUB_Null = 879;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_bayonet_test.qc:36
float VR_AGBY_ShotAt (float i)
{
	const FnFrame frame (fnum::VR_AGBY_ShotAt);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	if (i == 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = 0.159999996f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 0.310000002f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 0.370000005f;
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = 0.419999987f;
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77505 = 0.49000001f;
					}
					else
					{
						if (i == 6.0f)
						{
							ternary_77506 = 0.620000005f;
						}
						else
						{
							ternary_77506 = 0.850000024f;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_bayonet_test.qc:41
void VR_AGBY_Chances (Str xVal)
{
	QCPP_FN (VR_AGBY_Chances);
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_easy"), xVal);
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_normal"), xVal);
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_hard"), xVal);
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_nm"), xVal);
}

// vr_armedgrunt_bayonet_test.qc:49
void VR_AGBY_ChancesBack ()
{
	QCPP_FN (VR_AGBY_ChancesBack);
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_easy"), Str (QI (bi::ftos (G->vr_agby_keep1).bits ())));
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_normal"), Str (QI (bi::ftos (G->vr_agby_keep2).bits ())));
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_hard"), Str (QI (bi::ftos (G->vr_agby_keep3).bits ())));
	bi::cvar_set (QS ("vr_agrunt_bayonet_chance_nm"), Str (QI (bi::ftos (G->vr_agby_keep4).bits ())));
}

// vr_armedgrunt_bayonet_test.qc:58
Ent VR_AGBY_Spawn (float wid, float dist, Str xChance)
{
	QCPP_FN (VR_AGBY_Spawn);
	G->vr_agby_keep1 = qbi::cvar_hget (G->cvarh_vr_agrunt_bayonet_chance_easy);
	G->vr_agby_keep2 = qbi::cvar_hget (G->cvarh_vr_agrunt_bayonet_chance_normal);
	G->vr_agby_keep3 = qbi::cvar_hget (G->cvarh_vr_agrunt_bayonet_chance_hard);
	G->vr_agby_keep4 = qbi::cvar_hget (G->cvarh_vr_agrunt_bayonet_chance_nm);
	qc::VR_AGBY_Chances (xChance);
	int g_ = qc::VR_AGT_Spawn (wid, dist).ofs ();
	qc::VR_AGBY_ChancesBack ();
	return Ent (g_);
}

// vr_armedgrunt_bayonet_test.qc:69
float VR_AGBY_Has (Ent g_)
{
	QCPP_FN (VR_AGBY_Has);
	int t1 = I (87690); // (read before written on a path: the VM's slot)
	// float(entity g) VR_AGBY_Has = { return g && g.vr_ag_prop && VR_Attach_Of(g.vr_ag_prop.weaponinst) == VR_ATT_BAYONET; };
	int t0 = QI (g_.bits () && E (g_)->vr_ag_prop.bits ());
	if (t0)
	{
		float t90 = qc::VR_Attach_Of (Ent (QI (E (E (g_)->vr_ag_prop)->weaponinst.bits ())));
		t1 = QI (t90 == qk::VR_ATT_BAYONET);
	}
	return QF (t0) && QF (t1);
}

// vr_armedgrunt_bayonet_test.qc:72
void VR_AGBY_End ()
{
	QCPP_FN (VR_AGBY_End);
	bi::localcmd (QS ("-grabmain\n-graboff\nvr_test_handcontact 1 0\n"));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_bayonet_test.qc:78
void VR_AGBY_To (float xCase)
{
	QCPP_FN (VR_AGBY_To);
	G->vr_agby_case = xCase;
	G->vr_agby_n = 0.0f;
	G->vr_agt_until = G->time + 12.0f;
}

// vr_armedgrunt_bayonet_test.qc:85
void VR_AGBY_Frame ()
{
	QCPP_FN (VR_AGBY_Frame);
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	float t2 = F (77514); // (read before written on a path: the VM's slot)
	float t4;
	float t0, t9;
	glm::vec3 v0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	G->vr_agby_n = G->vr_agby_n + 1.0f;
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		G->vr_agt_step = 1.0f;
		int a = qc::VR_AGBY_Spawn (WID_SHOTGUN, 140.0f, QS ("1")).ofs ();
		int b = qc::VR_AGBY_Spawn (WID_AXE, 140.0f, QS ("1")).ofs ();
		int c = qc::VR_AGBY_Spawn (WID_SHOTGUN, 140.0f, QS ("0")).ofs ();
		bi::sprintf (QS ("agbayonet: chance 1: a shotgun grunt spawns with a bayonet on its gun (kind %g)"),
		             E (a)->vr_ag_prop ? qc::VR_Attach_Of (Ent (QI (E (E (a)->vr_ag_prop)->weaponinst.bits ()))) : -1.0f);
		t0 = F (OFS_RETURN);
		float t90 = qc::VR_AGBY_Has (Ent (a));
		qc::VR_AGT_Check (Str (QI (t0)), t90);
		t0 = E (b)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			t1 = !qc::VR_AGBY_Has (Ent (b));
		}
		qc::VR_AGT_Check (QS ("agbayonet: chance 1: an axe grunt has none"), float (t0 && t1));
		t0 = E (c)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			t1 = !qc::VR_AGBY_Has (Ent (c));
		}
		qc::VR_AGT_Check (QS ("agbayonet: chance 0: a shotgun grunt has none"), float (t0 && t1));
		qc::VR_AGT_Remove (Ent (b));
		qc::VR_AGT_Remove (Ent (c));
		g_ = a;
		G->vr_agt_grunt = Ent (a);
		G->vr_agby_rec = E (E (a)->vr_ag_prop)->weaponinst;
		// (your guard down: the gun at your hip)
		bi::localcmd (QS ("vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n"));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// (up close: in its shove's reach)
		v0.x = E (p)->origin.x;
		v0.y = E (p)->origin.y;
		v0.z = E (g_)->origin.z;
		bi::setorigin (Ent (g_), v0 + (G->v_forward * 60.0f));
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agby_s0 = G->vr_agp_stabs;
		G->vr_agby_d0 = G->vr_ag_player_dmg;
		G->vr_agby_thrust = 0.0f;
		qc::VR_AGBY_To (1.0f);
		return;
	}
	if (G->time >= G->vr_agt_until)
	{
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("agbayonet: close shoves %g steps %g holds %g, its strikes %g"),
		                                        G->vr_ag_close_shoves,
		                                        G->vr_ag_close_steps,
		                                        G->vr_ag_close_holds,
		                                        E (g_)->vr_ag_strikes)
		                               .bits ())));
		F (OFS_PARM0) = bi::sprintf (QS ("agbayonet: timed out in case %g (act %g, stabs %g, %.0f units off)"),
		                             G->vr_agby_case,
		                             E (g_)->vr_ag_act,
		                             G->vr_agp_stabs - G->vr_agby_s0,
		                             qbi::vlen (E (g_)->origin - E (p)->origin))
		                    .bits ();
		F (OFS_PARM1) = 0.0f;
		QCPP_CALL (714799, 2, game::entry<qc::VR_AGT_Check>);
		qc::VR_AGBY_End ();
		return;
	}
	t0 = G->vr_agby_case <= 2.0f;
	if (QI (t0))
	{
		t1 = QCPP_ENOT (g_);
		if (!QI (t1))
		{
			t2 = E (g_)->health <= 0.0f;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		qc::VR_AGT_Check (QS ("agbayonet: the grunt is gone"), 0.0f);
		qc::VR_AGBY_End ();
		return;
	}
	if ((E (g_)->vr_ag_act == qk::VR_AGP_THRUST) && !G->vr_agby_thrust)
	{
		G->vr_agby_thrust = 1.0f;
	}
	if (G->vr_agby_case == 1.0f)
	{
		if (G->vr_agp_stabs <= G->vr_agby_s0)
		{
			return;
		}
		float dmg = G->vr_ag_player_dmg - G->vr_agby_d0;
		F (OFS_PARM0) = bi::sprintf (QS ("agbayonet: up close it thrusts with the bayonet (act seen %g)"), G->vr_agby_thrust)
		                    .bits ();
		F (OFS_PARM1) = G->vr_agby_thrust;
		QCPP_CALL (714833, 2, game::entry<qc::VR_AGT_Check>);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_dmg_fist);
		bi::sprintf (QS ("agbayonet: its stab lands on you, %g damage (the punch's %g)"), G->vr_agp_stab_dmg, F (OFS_RETURN));
		t0 = G->vr_agp_stab_on.ofs () == p;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = G->vr_agp_stab_dmg == qbi::cvar_hget (G->cvarh_vr_agrunt_melee_dmg_bayonet);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = G->vr_agp_stab_dmg > qbi::cvar_hget (G->cvarh_vr_agrunt_melee_dmg_fist);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		bi::sprintf (QS ("agbayonet: ... and hurts you (%.0f damage counted)"), dmg);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (dmg > 0.0f));
		qc::VR_AGT_Check (QS ("agbayonet: ... never stuck in you (nothing of its stuck to you)"),
		                  !qc::VR_AxeStick_IsStuck (E (g_)->vr_ag_prop));
		{
			const SelfScope selfScope {Ent (p)};
			// (the meleerules test's guard: the crowbar across)
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_CROWBAR, 0.0f, 0.0f);
			qc::W_SetCurrentAmmo (game::self ());
		}
		bi::localcmd (
		    QS ("vr_mock_hand off -0.35 0.85 0 0 0 0\nvr_mock_hand main 0.15 1.35 -0.35 0 90 0\nwait5\nimpulse 249\n"));
		G->vr_agby_p0 = G->vr_parry_count;
		qc::VR_AGBY_To (2.0f);
		return;
	}
	if (G->vr_agby_case == 2.0f)
	{
		if ((G->vr_agby_n < 3.0f) || ((G->vr_agby_s0 >= 0.0f) && E (g_)->vr_ag_act))
		{
			// (the guard's hand in place; the last thrust over)
			return;
		}
		if (G->vr_agby_s0 >= 0.0f)
		{
			{
				const SelfScope selfScope2 {Ent (g_)};
				// (its next thrust at once, not after its shove's cool-down)
				qc::VR_AGP_Thrust ();
			}
			// (forced)
			G->vr_agby_s0 = -1.0f;
			G->vr_agby_p0 = G->vr_parry_count;
			return;
		}
		if ((E (g_)->vr_ag_act == qk::VR_AGP_THRUST) && (G->vr_agby_thrust < 2.0f))
		{
			qc::VR_AGT_Check (QS ("agbayonet: its thrust is a parryable melee blow (VR_Parry_MeleeMonster)"),
			                  qc::VR_Parry_MeleeMonster (Ent (g_)));
			G->vr_agby_thrust = 2.0f;
		}
		if (E (g_)->vr_ag_act != 0.0f)
		{
			return;
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("agbayonet: parries of its thrust in the mock: %g (stab on %s)"),
		                                        G->vr_parry_count - G->vr_agby_p0,
		                                        E (G->vr_agp_stab_on)->classname.bits ())
		                               .bits ())));
		// (its death: its gun falls)
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 5.0f);
		qc::VR_AGBY_To (3.0f);
		return;
	}
	t0 = G->vr_agby_case == 3.0f;
	if (QI (t0))
	{
		int w = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn ())
		{
			if (w)
			{
				t0 = E (w)->weaponinst != G->vr_agby_rec;
			}
			t0 = QF (w) && t0;
			if (!QI (t0))
				break;
			w = bi::find (Ent (w), fld::classname, QS ("thrown_weapon")).ofs ();
		}
		if (!w)
		{
			return;
		}
		if (G->vr_agt_grunt)
		{
			F (OFS_RETURN) = qc::VR_Attach_Of (E (w)->weaponinst);
			bi::sprintf (QS ("agbayonet: the gun it drops as it dies carries the bayonet (kind %g)"), F (OFS_RETURN));
			t0 = F (OFS_RETURN);
			float t93 = qc::VR_Attach_Of (E (w)->weaponinst);
			qc::VR_AGT_Check (Str (QI (t0)), float (t93 == qk::VR_ATT_BAYONET));
			G->vr_agt_grunt = G->world;
			G->vr_agby_n = 0.0f;
		}
		if (G->vr_agby_n < 60.0f)
		{
			// (lying still first)
			return;
		}
		v0.x = E (w)->origin.x;
		v0.y = E (w)->origin.y - 30.0f;
		v0.z = E (p)->origin.z;
		bi::setorigin (Ent (p), v0);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VR_AGBY_To (4.0f);
		return;
	}
	if (G->vr_agby_case == 4.0f)
	{
		if (G->vr_agby_n <= 12.0f)
		{
			if (qc::mod (G->vr_agby_n, 3.0f) == 1.0f)
			{
				bi::localcmd (QS ("vr_mock_hand_to main weaponpalm 0.5\n"));
			}
			if (G->vr_agby_n == 12.0f)
			{
				// (attach test 79's pick-up: its grip pressed there)
				bi::localcmd (QS ("vr_test_handcontact 1 1\n+grabmain\n"));
			}
			return;
		}
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
		if ((I (OFS_RETURN) != G->vr_agby_rec.ofs ()) && (G->vr_agby_n < 120.0f))
		{
			return;
		}
		// VRGetEntWeapon(p, cVR_MainHand)), VRGetEntWeaponInst(p, cVR_MainHand) == vr_agby_rec && vr_agby_rec.wi_attach == VR_ATT_BAYONET);
		bi::sprintf (QS ("agbayonet: your hand takes it up: the same record, the bayonet on it (weapon %g)"),
		             E (p)->weapon + (E (p)->weapon2 * 0.0f));
		t2 = F (OFS_RETURN);
		int t94 = qc::VRGetEntWeaponInst (Ent (p), 1.0f).ofs ();
		float t3 = t94 == G->vr_agby_rec.ofs ();
		if (QI (t3))
		{
			t4 = E (G->vr_agby_rec)->wi_attach == qk::VR_ATT_BAYONET;
		}
		qc::VR_AGT_Check (Str (QI (t2)), float (t3 && t4));
		bi::localcmd (QS ("vr_test_handcontact 1 0\n+graboff\nwait2\nimpulse 52\n"));
		qc::VR_AGBY_To (5.0f);
		return;
	}
	if (G->vr_agby_case == 5.0f)
	{
		if (G->vr_agby_n < 8.0f)
		{
			return;
		}
		int c5 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
		// vr_agby_rec.wi_attach, c5.classname, VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeapon(p, cVR_MainHand)),
		bi::sprintf (QS ("agbayonet: the Attach key takes the bayonet off into your off hand (on %g; off hand %s, weapon %g; main %g)"),
		             E (G->vr_agby_rec)->wi_attach,
		             E (c5)->classname.bits (),
		             (E (p)->weapon * 0.0f) + E (p)->weapon2,
		             E (p)->weapon + (E (p)->weapon2 * 0.0f));
		float t8 = F (OFS_RETURN);
		int t5 = QI ((E (G->vr_agby_rec)->wi_attach == 0.0f) && (c5 != G->world.ofs ()));
		if (t5)
		{
			t9 = QCPP_SEQ (E (c5)->classname, QS ("vr_bayonet"));
		}
		qc::VR_AGT_Check (Str (QI (t8)), float (QF (t5) && t9));
		{
			const SelfScope selfScope3 {Ent (p)};
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_NAILGUN, 0.0f, 0.0f);
			qc::W_SetCurrentAmmo (game::self ());
		}
		bi::localcmd (QS ("impulse 52\n"));
		qc::VR_AGBY_To (6.0f);
		return;
	}
	if (G->vr_agby_case == 6.0f)
	{
		if (G->vr_agby_n < 8.0f)
		{
			return;
		}
		int r6 = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
		// VR_AGT_Check(sprintf("agbayonet: ... and on a nailgun (weapon %g, kind %g, the off hand empty %g)", VRGetEntWeapon(p, cVR_MainHand),
		float t10 = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		// VR_Attach_Of(r6), VR_Carry_Held(p, cVR_OffHand) == world), VRGetEntWeapon(p, cVR_MainHand) == WID_NAILGUN &&
		t9 = qc::VR_Attach_Of (Ent (r6));
		int t95 = qc::VR_Carry_Held (Ent (p), 0.0f).ofs ();
		t9 = bi::sprintf (QS ("agbayonet: ... and on a nailgun (weapon %g, kind %g, the off hand empty %g)"),
		                  t10,
		                  t9,
		                  float (t95 == G->world.ofs ()))
		         .bits ();
		float t13 = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		float t12 = t13 == WID_NAILGUN;
		if (QI (t12))
		{
			t13 = qc::VR_Attach_Of (Ent (r6)) == qk::VR_ATT_BAYONET;
		}
		t12 = t12 && t13;
		if (QI (t12))
		{
			int t97 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
			t13 = t97 == G->world.ofs ();
		}
		qc::VR_AGT_Check (Str (QI (t9)), float (t12 && t13));
		qc::VR_AGBY_End ();
	}
}

// vr_armedgrunt_bayonet_test.qc:280
void VR_AGBY_SpawnOne ()
{
	QCPP_FN (VR_AGBY_SpawnOne);
	qc::VR_AGPT_Clear ();
	G->vr_agt_grunt = qc::VR_AGBY_Spawn (WID_SHOTGUN, 160.0f, QS ("1"));
	qc::VR_AGT_Hunt (G->vr_agt_grunt);
	I (OFS_PARM0) = G->vr_agt_grunt.ofs ();
	QCPP_CALL (715153, 1, game::entry<qc::VR_AGBY_Has>);
	F (OFS_PARM1) = E (G->vr_agt_grunt)->classname.bits ();
	I (OFS_PARM0) = QS ("agbayonet: a %s with a bayonet (%g) 160 units ahead, hunting you").id ();
	F (OFS_PARM2) = F (OFS_RETURN);
	QCPP_BUILTIN (715157, 3, 65); // sprintf
	qc::VR_AGT_Print (Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_bayonet_test.qc:291
void VR_AGBY_StripFrame ()
{
	QCPP_FN (VR_AGBY_StripFrame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float side = qbi::cvar_hget (G->cvarh_scratch1) == 0.0f;
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		int t90 = qc::VR_AGBY_Spawn (WID_SHOTGUN, 110.0f, QS ("1")).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		if (!G->vr_agby_tgt)
		{
			G->vr_agby_tgt = Ent (bi::spawn ().ofs ());
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		bi::setorigin (G->vr_agby_tgt, (E (g_)->origin + (G->v_right * 60.0f)) + glm::vec3 (0.0f, 0.0f, 6.0f));
		bi::setsize (G->vr_agby_tgt, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
		G->vr_agby_shot = 0.0f;
		// (its gun up, aimed at its target)
		G->vr_agt_until = G->time + 1.20000005f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (QCPP_ENOT (g_) || (E (g_)->health <= 0.0f))
	{
		qc::VR_AGT_Print (QS ("agbystrip: the grunt is gone"));
		qc::VR_AGT_Print (QS ("agbystrip: done"));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		return;
	}
	int t = side != 0.0f ? G->vr_agby_tgt.ofs () : p;
	if (G->vr_agt_step == 1.0f)
	{
		Ent (g_).set (&qfields::enemy, Ent (t));
		QSETF (g_, fld::nextthink, 715224, G->time + 1.0f);
		bi::vectoyaw (E (t)->origin - E (g_)->origin);
		QSETF (g_, fld::angles_y, 715230, F (OFS_RETURN));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// (aimed at it: the thrust's start)
		Ent (g_).set (&qfields::vr_ag_aim, G->v_forward);
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		{
			const SelfScope selfScope {Ent (g_)};
			qc::VR_AGP_Thrust ();
		}
		G->vr_agt_step = 2.0f;
	}
	float s = G->time - E (g_)->vr_ag_act_at;
	if (G->vr_agby_shot < qk::VR_AGBY_SHOTS && s >= qc::VR_AGBY_ShotAt (G->vr_agby_shot))
	{
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("agbystrip: shot %g at %.2f s (act %g, out %.1f)"), G->vr_agby_shot, s, E (g_)->vr_ag_act, G->vr_agp_thrust_out)
		        .bits ())));
		bi::localcmd (QS ("screenshot\n"));
		G->vr_agby_shot = G->vr_agby_shot + 1.0f;
	}
	if (G->vr_agby_shot >= qk::VR_AGBY_SHOTS)
	{
		// (held after: nothing more of its AI)
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, -1.0f);
		qc::VR_AGT_Print (QS ("agbystrip: done"));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}

// vr_armedgrunt_bayonet_test.qc:365
void VR_AGBY_LoopStop ()
{
	QCPP_FN (VR_AGBY_LoopStop);
	if (G->vr_agt_grunt.bits () && (G->vr_agt_grunt == G->vr_agby_lg))
	{
		// (the loop's grunt only: the map's own kept)
		qc::VR_AGT_Remove (G->vr_agby_lg);
		G->vr_agby_lg = G->world;
	}
	if (G->vr_agby_tgt)
	{
		bi::remove (G->vr_agby_tgt);
		G->vr_agby_tgt = G->world;
	}
	qc::VR_AGT_Print (QS ("agbyloop: stopped"));
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_armedgrunt_bayonet_test.qc:381
void VR_AGBY_LoopFrame (float atYou)
{
	QCPP_FN (VR_AGBY_LoopFrame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float t0 = (G->vr_agt_step == 0.0f) || QCPP_ENOT (g_) || (E (g_)->health <= 0.0f) || (g_ != G->vr_agby_lg.ofs ());
	if (QI (t0))
	{
		if (G->vr_agby_lg)
		{
			t0 = E (G->vr_agby_lg)->health > 0.0f;
		}
		if (G->vr_agby_lg.bits () && t0)
		{
			// (a loop before: its grunt only, the map's own kept)
			qc::VR_AGT_Remove (G->vr_agby_lg);
		}
		I (OFS_RETURN) = qc::VR_AGBY_Spawn (WID_SHOTGUN, 110.0f, QS ("1")).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		G->vr_agby_lg = Ent (g_);
		G->vr_agby_min = 999.0f;
		G->vr_agby_home = E (g_)->origin;
		if (!G->vr_agby_tgt)
		{
			G->vr_agby_tgt = Ent (bi::spawn ().ofs ());
			G->vr_agby_tgt.set (&qfields::classname, QS ("vr_agby_dummy"));
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		bi::setmodel (G->vr_agby_tgt, Str (atYou != 0.0f ? QS ("").id () : QS ("progs/player.mdl").id ()));
		bi::setorigin (G->vr_agby_tgt, E (g_)->origin + (G->v_right * 60.0f));
		bi::setsize (G->vr_agby_tgt, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
		bi::vectoyaw (E (g_)->origin - E (G->vr_agby_tgt)->origin);
		QSETF (G->vr_agby_tgt, fld::angles_y, 715351, F (OFS_RETURN));
		G->vr_agby_loops = 0.0f;
		// (its gun up, aimed at its target)
		G->vr_agby_next = G->time + 1.20000005f;
		G->vr_agt_step = 1.0f;
		float t1 = qc::VR_AGBY_Has (Ent (g_));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("agbyloop: a %s with a bayonet (%g) thrusting on a loop at %s (vr_agrunt_test 245 stops it)"),
		                 E (g_)->classname.bits (),
		                 t1,
		                 atYou != 0.0f ? QS ("you").id () : QS ("a dummy, side on").id ())
		        .bits ())));
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_freeze) != 0.0f)
		{
			qc::VR_AGT_Print (QS ("agbyloop: Hold Still (vr_agrunt_freeze) is on: it stands frozen until it is off"));
		}
		return;
	}
	int t = atYou != 0.0f ? p : G->vr_agby_tgt.ofs ();
	Ent (g_).set (&qfields::enemy, Ent (t));
	if (E (g_)->vr_ag_act == qk::VR_AGP_THRUST)
	{
		G->vr_agby_min = qbi::min_ (G->vr_agby_min, G->vr_agp_thrust_out);
		G->vr_agby_max = qbi::max_ (G->vr_agby_max, G->vr_agp_thrust_out);
		return;
	}
	Ent (g_).set (&qfields::nextthink, G->time + 1.0f);
	if (qbi::vlen (E (g_)->origin - G->vr_agby_home) > 0.5f)
	{
		bi::setorigin (Ent (g_), G->vr_agby_home);
	}
	bi::vectoyaw (E (t)->origin - E (g_)->origin);
	QSETF (g_, fld::angles_y, 715413, F (OFS_RETURN));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	Ent (g_).set (&qfields::vr_ag_aim, G->v_forward);
	if ((G->vr_agby_loops > 0.0f) && (G->vr_agby_min < 999.0f))
	{
		float ok = ((G->vr_agby_min < -1.0f) && (G->vr_agby_max > 10.0f)) && qbi::fabs (G->vr_agp_thrust_out) < 1.0f;
		qc::VR_Test_Count (ok);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("agbyloop: thrust %g %s: out %.1f .. %.1f"),
		                                        G->vr_agby_loops,
		                                        ok != 0.0f ? QS ("PASS").id () : QS ("FAIL").id (),
		                                        G->vr_agby_min,
		                                        G->vr_agby_max)
		                               .bits ())));
		G->vr_agby_min = 999.0f;
		float most = qbi::cvar_hget (G->cvarh_scratch2);
		if ((most > 0.0f) && (G->vr_agby_loops >= most))
		{
			qc::VR_Test_VerdictPart (QS ("agbyloop:"));
			qc::VR_AGBY_LoopStop ();
			return;
		}
	}
	if (G->time < G->vr_agby_next)
	{
		return;
	}
	{
		const SelfScope selfScope {Ent (g_)};
		qc::VR_AGP_Thrust ();
		// (no blow dealt: harmless, at you too)
		game::self ().set (&qfields::vr_ag_act_hit, 2.0f);
	}
	G->vr_agby_loops = G->vr_agby_loops + 1.0f;
	G->vr_agby_min = 0.0f;
	G->vr_agby_max = 0.0f;
	float t90 = qc::VR_AGP_Length (Ent (g_));
	G->vr_agby_next = (G->time + t90) + 0.800000012f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
