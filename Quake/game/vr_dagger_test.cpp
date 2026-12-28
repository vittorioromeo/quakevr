// vr_dagger_test.cpp -- the game code of QuakeC's vr_dagger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_dagger_test.h"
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
constexpr int VR_DG_Flags = 4260;
constexpr int VR_DG_Begin = 4261;
constexpr int VR_DG_Frame = 4262;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dagger_test.qc:20
float VR_DG_Flags ()
{
	QCPP_FN (VR_DG_Flags);
	// float() VR_DG_Flags = { return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); };
	return qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
}

// vr_dagger_test.qc:23
void VR_DG_Begin ()
{
	QCPP_FN (VR_DG_Begin);
	float ternary;
	qc::VR_Test_BeginFlags (QS ("embeddagger"), qk::VR_TEST_LOUD);
	// (as test 7: a blow's chance of one takes the body from the hand)
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	// (as test 11: a blow's own chance of a stagger moves the body off the stab)
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	G->vr_et_on = 40.0f;
	// (flat-screen play: its swing alone)
	if (qc::VR_FlatPlay (Ent (QI (bi::find (G->world, fld::classname, QS ("player")).bits ()))) != 0.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	qc::VR_ET_To (0.0f);
}

// vr_dagger_test.qc:35
void VR_DG_Frame ()
{
	QCPP_FN (VR_DG_Frame);
	float t4, t20, t28;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (QS ("timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if ((G->vr_et_case <= 2.0f) && (G->vr_et_m != G->world) && (E (G->vr_et_m)->health > 0.0f))
	{
		// (the body stands where it is, its blow's anger put off: as test 7's)
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (VR_EH_Blow's give; VR_EH_NextCase clears it)
	G->vr_eh_flags = (G->vr_et_case == 2.0f) || (G->vr_et_case == 7.0f) ? 0.0f : qc::VR_DG_Flags ();
	if (G->vr_et_case == 0.0f)
	{
		if (qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 1.0f, t) != 0.0f)
		{
			float kind = qc::VR_ADMelee_Kind (
			    (E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand)));
			t4 = E (G->vr_et_m)->health < E (G->vr_et_m)->max_health;
			bi::sprintf (QS ("a dagger's swing at 6 m/s hurts a grunt (%g damage)"),
			             E (G->vr_et_m)->max_health - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			t4 = (w != G->world.ofs ()) ||
			     ((((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) &&
			      (kind == qk::VR_SWORDKIND_DAGGER));
			bi::sprintf (QS ("the dagger is still in the hand (holds %g, kind %g)"),
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)),
			             kind);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if ((G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f))
	{
		if (qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 0.0f, t) != 0.0f)
		{
			int name = G->vr_et_case == 1.0f ? QS ("dagger").id () : QS ("knight's sword").id ();
			float stuck = (w != G->world.ofs () && qc::VR_AxeStick_InMonster (Ent (w))) &&
			              E (w)->vr_stick_embed == qk::AXESTICK_POINT;
			float depth = w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f;
			float blade = w != G->world.ofs () ? E (w)->vr_stick_bladelen : 0.0f;
			bi::sprintf (QS ("a %s's stab at 6 m/s is stuck by its point (depth %.1f units)"), name, depth);
			qc::VR_Test_Check (stuck, game::Str (QI (F (OFS_RETURN))));
			t4 = E (G->vr_et_m)->health < E (G->vr_et_m)->max_health;
			bi::sprintf (QS ("its blow dealt %g damage"), E (G->vr_et_m)->max_health - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			if (G->vr_et_case == 1.0f)
			{
				t4 = w == G->world.ofs () || QCPP_SEQ (E (w)->model, QS ("progs/v_dagger.mdl"));
				bi::sprintf (QS ("the stuck blade is the dagger (%s)"), E (w)->model.bits ());
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
				G->vr_dg_blade = blade;
			}
			else if (stuck != 0.0f)
			{
				// (under half since bladeone 2da0836853: a stab's blade counts from the weapon's own bl_from, and his dagger blade
				// shape f05a5ab42d starts it at 0.05 of the hand-to-tip line, by the hand, the sword's past its guard (0.27):
				// 9.2 units of 20.3, 0.45; before, 6.9 of 21.0)
				t4 = G->vr_dg_blade > (blade * 0.25f) && G->vr_dg_blade < (blade * 0.5f);
				bi::sprintf (QS ("the dagger's blade (a held stab's reach in) is a third of the sword's: %.1f units of %.1f"),
				             G->vr_dg_blade,
				             blade);
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			}
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 3.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			G->vr_et_at = qc::VR_ET_FaceWall (game::self (), 220.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			G->vr_et_flags = qc::VR_DG_Flags ();
			G->vr_et_w = qc::VR_ET_ThrowSword (game::self (),
			                                   WID_SWORD,
			                                   G->vr_et_at - (G->v_forward * 90.0f),
			                                   G->v_forward,
			                                   G->v_forward,
			                                   0.0f);
			G->vr_et_flags = 0.0f;
			qc::VR_ET_To (1.0f);
			return;
		}
		if (qc::VR_ET_Resolved (G->vr_et_w) != 0.0f)
		{
			t4 = E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_LEVEL &&
			     QCPP_SEQ (E (G->vr_et_w)->model, QS ("progs/v_dagger.mdl"));
			bi::sprintf (QS ("a thrown dagger sticks in the wall (kind %g, how %g, depth %.1f, %s)"),
			             E (G->vr_et_w)->vr_stick_kind,
			             E (G->vr_et_w)->vr_stick_embed,
			             E (G->vr_et_w)->vr_stick_depth,
			             E (G->vr_et_w)->model.bits ());
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			if (E (G->vr_et_w)->vr_stick_embed == qk::AXESTICK_POINT)
			{
				qc::VR_ET_CheckTip (G->vr_et_w);
			}
			qc::VR_ET_NextCase ();
		}
		return;
	}
	if (G->vr_et_case == 4.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			G->vr_et_m = qc::VR_ET_Grunt (110.0f);
			G->vr_dg_hp = E (G->vr_et_m)->health;
			G->vr_et_flags = qc::VR_DG_Flags ();
			QSETV (OFS_PARM0, qc::VR_ET_Chest (G->vr_et_m));
			F (OFS_PARM1) = 80.0f;
			F (OFS_PARM2) = 1.0f;
			QCPP_CALL (305284, 3, game::entrySelf<qc::VR_ET_SwordAt>);
			G->vr_et_w = Ent (I (OFS_RETURN));
			G->vr_et_flags = 0.0f;
			qc::VR_ET_To (1.0f);
			return;
		}
		if (qc::VR_ET_Resolved (G->vr_et_w) != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AxeStick_InMonster (G->vr_et_w);
			t4 = F (OFS_RETURN);
			bi::sprintf (QS ("a dagger thrown at a grunt sticks in it (kind %g, how %g, depth %.1f)"),
			             E (G->vr_et_w)->vr_stick_kind,
			             E (G->vr_et_w)->vr_stick_embed,
			             E (G->vr_et_w)->vr_stick_depth);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			t4 = E (G->vr_et_m)->health < G->vr_dg_hp;
			bi::sprintf (QS ("the throw hurt it (%g damage)"), G->vr_dg_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			qc::VR_ET_NextCase ();
		}
		return;
	}
	if (G->vr_et_case == 5.0f && qc::VR_FlatPlay (Ent (p)))
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			float t90 = qc::VR_DG_Flags ();
			qc::VR_EH_Give (game::self (), WID_SWORD, t90);
			G->vr_et_m = qc::VR_ET_Grunt (34.0f);
			qc::VR_ET_To (1.0f);
			return;
		}
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			float k = qc::VR_ADMelee_Kind (
			    (E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand)));
			t20 = (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) &&
			      (k == qk::VR_SWORDKIND_DAGGER);
			bi::sprintf (QS ("flat screen: the dagger held in the main hand (holds %g, kind %g)"),
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)),
			             k);
			qc::VR_Test_Check (t20, game::Str (QI (F (OFS_RETURN))));
			G->vr_dg_hp = E (G->vr_et_m)->health;
			bi::localcmd (QS ("vr_flat_punch main\n"));
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && ((E (G->vr_et_m)->health < G->vr_dg_hp) || (t > 2.5f)))
		{
			t20 = E (G->vr_et_m)->health < G->vr_dg_hp;
			bi::sprintf (QS ("flat screen: its swing hurts a grunt ahead (%g damage)"),
			             G->vr_dg_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t20, game::Str (QI (F (OFS_RETURN))));
			t28 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			bi::sprintf (QS ("the dagger still in the hand (holds %g)"),
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			qc::VR_ET_NextCase ();
		}
		return;
	}
	float t33 = G->vr_et_case == 7.0f;
	if (((G->vr_et_case == 6.0f) || t33) && !qc::VR_FlatPlay (Ent (p)))
	{
		float dag = G->vr_et_case == 6.0f;
		float want = qbi::cvar_hget (G->cvarh_vr_embed_skewer_depth) * (dag != 0.0f ? 0.5f : 1.0f);
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::cvar_set (QS ("vr_embed"), QS ("1"));
			bi::tune_set (QS ("vr_embed_skewer_most"), QS ("3"));
			bi::localcmd (QS ("+grabmain\n"));
			qc::VR_ET_To (10.0f);
			return;
		}
		if ((G->vr_et_s == 10.0f) &&
		    ((!(!(float)((int)E (p)->vrbits0 & 8))) * (h != qk::cVR_OffHand)) +
		        ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand)))
		{
			float ternary_77516 = dag != 0.0f ? qc::VR_DG_Flags () : 0.0f;
			qc::VR_EH_Give (game::self (), WID_SWORD, ternary_77516);
			int t91 = qc::VR_Blow (game::self (), h).ofs ();
			Ent (t91).set (&qfields::mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
			qc::VR_ET_To (1.0f);
			return;
		}
		if ((G->vr_et_s == 1.0f) && qvne (E (qc::VR_Blow (game::self (), h))->mh_far, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			bi::makevectors (E (p)->v_angle);
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_ets_g[0] = qc::VR_ETS_Head (Ent (p), QV (OFS_RETURN)).ofs ();
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_ets_g[1] = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN)).ofs ();
			// (a soldier's leg)
			Ent (G->vr_ets_g[1]).set (&qfields::vr_prop_mass, 12.3999996f);
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_ets_g[2] = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN)).ofs ();
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && E (G->vr_ets_g[0])->takedamage && E (G->vr_ets_g[1])->takedamage &&
		    E (G->vr_ets_g[2])->takedamage)
		{
			int g_ = G->vr_ets_g[0];
			qc::VR_ETS_PutOn (Ent (g_), 0.0f);
			qc::VR_ETS_Blow (Ent (p), Ent (g_), qk::VR_MKIND_STAB, 6.0f);
			float len = qc::VR_Skewer_Line (Ent (g_));
			float back = qc::VR_Skewer_Back (Ent (g_), len);
			t28 = E (g_)->vr_skewer_p.ofs () == p;
			bi::sprintf (QS ("%s: a head skewered"), dag != 0.0f ? QS ("dagger").id () : QS ("sword").id ());
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			t28 = qbi::fabs (back - want) < 0.5f;
			bi::sprintf (QS ("%s: the head's middle %.1f from the tip (wanted %.1f); %.1f from the hilt end of the blade's line (%.1f long)"),
			             dag != 0.0f ? QS ("dagger").id () : QS ("sword").id (),
			             back,
			             want,
			             len - back,
			             len);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			t28 = (len - back) > (len * 0.5f);
			bi::sprintf (QS ("well short of the hilt: %.0f%% of the line from it"), (100.0f * (len - back)) / len);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			g_ = G->vr_ets_g[1];
			qc::VR_ETS_PutOn (Ent (g_), 0.0f);
			qc::VR_ETS_Blow (Ent (p), Ent (g_), qk::VR_MKIND_STAB, 6.0f);
			if (dag != 0.0f)
			{
				qc::VR_Test_Check (float (E (g_)->vr_skewer_p == G->world),
				                   QS ("a second gib is not taken (blade full: one at most)"));
			}
			else
			{
				qc::VR_Test_Check (float (E (g_)->vr_skewer_p.ofs () == p), QS ("a second gib is taken, as before"));
			}
			qc::VR_ET_To (3.0f);
			return;
		}
		if (G->vr_et_s == 3.0f)
		{
			if (E (G->vr_ets_g[0])->vr_skewer_p.ofs () == p)
			{
				bi::remove (Ent (G->vr_ets_g[0]));
			}
			int g__77522 = G->vr_ets_g[2];
			if (dag && (E (G->vr_ets_g[1])->vr_skewer_p.ofs () == p))
			{
				bi::remove (Ent (G->vr_ets_g[1]));
			}
			if (!QI (dag))
			{
				// (the sword: the limb that is on it)
				g__77522 = G->vr_ets_g[1];
			}
			if (E (g__77522)->vr_skewer_p.ofs () != p)
			{
				qc::VR_ETS_PutOn (Ent (g__77522), 0.0f);
				Ent (g__77522).set (&qfields::vr_prop_mass, 12.3999996f);
				qc::VR_ETS_Blow (Ent (p), Ent (g__77522), qk::VR_MKIND_STAB, 6.0f);
			}
			float len2 = qc::VR_Skewer_Line (Ent (g__77522));
			float back2 = qc::VR_Skewer_Back (Ent (g__77522), len2);
			t28 = E (g__77522)->vr_skewer_p.ofs () == p;
			bi::sprintf (QS ("%s: a limb skewered"), dag != 0.0f ? QS ("dagger").id () : QS ("sword").id ());
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			float shift = dag != 0.0f ? 0.0f : qbi::cvar_hget (G->cvarh_vr_embed_skewer_gap) * E (g__77522)->vr_skewer_slot;
			t28 = qbi::fabs (back2 - (want + shift)) < 0.5f;
			bi::sprintf (QS ("%s: the limb's middle %.1f from the tip (wanted %.1f); %.1f from the hilt end (%.1f long)"),
			             dag != 0.0f ? QS ("dagger").id () : QS ("sword").id (),
			             back2,
			             want + shift,
			             len2 - back2,
			             len2);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 5.0f && !qc::VR_FlatPlay (Ent (p)))
	{
		qc::VR_ET_NextCase ();
		return;
	}
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
