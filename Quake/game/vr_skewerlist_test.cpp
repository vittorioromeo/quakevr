// vr_skewerlist_test.cpp -- the game code of QuakeC's vr_skewerlist_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "gview/vr_skewerlist_test.h"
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
constexpr int VR_SKL_Begin = 4240;
constexpr int VR_SKL_StabInto = 4241;
constexpr int VR_SKL_Stab = 4242;
constexpr int VR_SKL_Shot = 4243;
constexpr int VR_SKL_Gone = 4244;
constexpr int VR_SKL_End = 4245;
constexpr int VR_SKL_Step = 4246;
constexpr int VR_SKL_AfterLoad = 4247;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_loop_the_reused_edict_skewered {59763}; // "a loop (the reused edict skewered again): the walk made t..."
constexpr game::StrImm a_second_across_the_other_hits {59765}; // "... a second across the other hits it, the list not made ..."
constexpr game::StrImm a_second_across_the_other_hits_2 {59772}; // "a second across the other hits it"
constexpr game::StrImm a_shot_across_them_hits_one {59764}; // "a shot across them hits one"
constexpr game::StrImm after_the_load_both_gibs_on {59770}; // "after the load, both gibs on the blade"
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm its_edict_reused_the_walk_made {59761}; // "its edict reused: the walk made the list again (%g) and a..."
constexpr game::StrImm none_skewered_a_shot_s_walk {59755}; // "none skewered: a shot's walk visits nothing (%g visited)"
constexpr game::StrImm one_burst_a_shot_across_the {59758}; // "one burst: a shot across the other hits it (%s)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm removed_by_their_own_fade_the {59768}; // "removed by their own fade: the walk still visits nothing ..."
constexpr game::StrImm save_vr_skewerlist_test_nl_load {59769}; // "save vr_skewerlist_test\nload vr_skewerlist_test\n"
constexpr game::StrImm skewerlist {59753}; // "skewerlist"
constexpr game::StrImm skewerlist_ready_nl {59754}; // "skewerlist: ready\n"
constexpr game::StrImm the_blade_gone_both_fell_off {59767}; // "the blade gone: both fell off, the walk visits nothing (%..."
constexpr game::StrImm the_head_removed_by_the_toolgun {59757}; // "the head removed by the toolgun: a shot across the other ..."
constexpr game::StrImm the_list_made_at_the_load {59771}; // "the list made at the load holds both (%g visited)"
constexpr game::StrImm the_removed_gib_s_edict_used {59760}; // "the removed gib's edict used again"
constexpr game::StrImm the_removed_gib_s_edict_used_2 {59762}; // "the removed gib's edict used again, for a new gib"
constexpr game::StrImm two_gibs_on_the_blade {59756}; // "two gibs on the blade"
constexpr game::StrImm two_gibs_on_the_blade_again {59766}; // "two gibs on the blade again"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_skl_filler {59759}; // "vr_skl_filler"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_skewerlist_test.qc:24
void VR_SKL_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Begin);
	qc::VR_Test_BeginFlags (qstr::skewerlist, qk::VR_TEST_LOUD);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	G->vr_et_on = 49.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_skewerlist_test.qc:35
Ent VR_SKL_StabInto (Ent p, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_StabInto);
	if (g_ == G->world)
	{
		g_ = qc::VR_ETS_Gib (p, qc::VR_ETS_OnLine (game::self (), 0.0f));
	}
	else
	{
		glm::vec3 at = qc::VR_ETS_OnLine (game::self (), 0.0f);
		bi::setmodel (g_, qstr::progs_gib1_mdl);
		bi::setsize (g_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		g_.set (&qfields::movetype, qk::MOVETYPE_NONE);
		g_.set (&qfields::solid, qk::SOLID_NOT);
		g_.set (&qfields::think, game::Fn (fnum::SUB_Remove));
		g_.set (&qfields::ltime, G->time);
		g_.set (&qfields::nextthink, G->time + 10.0f);
		qc::VR_MakeGibGrabbable (g_);
		qc::VR_Gib_MakeDestroyable (g_, 1.0f);
		bi::setorigin (g_, at - ((E (g_)->mins + E (g_)->maxs) * 0.5f));
	}
	qc::VR_ETS_PutOn (g_, 0.0f);
	qc::VR_ETS_Blow (p, g_, qk::VR_MKIND_STAB, 6.0f);
	return g_;
}

// vr_skewerlist_test.qc:59
Ent VR_SKL_Stab (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Stab);
	// entity(entity p) VR_SKL_Stab = { return VR_SKL_StabInto(p, world); };
	return qc::VR_SKL_StabInto (p, G->world);
}

// vr_skewerlist_test.qc:63
Ent VR_SKL_Shot (Ent p, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Shot);
	glm::vec3 ternary;
	bi::makevectors (E (p)->angles);
	if (g_ != G->world)
	{
		ternary = E (g_)->vr_skewer_c;
	}
	else
	{
		ternary = E (p)->origin + glm::vec3 (0.0f, 0.0f, 200.0f);
	}
	glm::vec3 at = ternary;
	G->trace_fraction = 1.0f;
	G->trace_ent = G->world;
	G->hit_hand = -1.0f;
	{
		const SelfScope selfScope (p);
		qc::VR_Gib_TraceHeld (game::self (), at + (G->v_right * 60.0f), at - (G->v_right * 60.0f));
	}
	return G->trace_ent;
}

// vr_skewerlist_test.qc:77
void VR_SKL_Gone (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Gone);
	if ((g_ != G->world) && E (g_)->modelindex)
	{
		bi::remove (g_);
	}
}

// vr_skewerlist_test.qc:85
void VR_SKL_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_End);
	bi::localcmd (qstr::grabmain_nl);
	qc::VR_SKL_Gone (G->vr_skl_g1);
	qc::VR_SKL_Gone (G->vr_skl_g2);
	F (OFS_PARM0) = bi::find (G->world, fld::classname, qstr::player).bits ();
	F (OFS_PARM1) = qk::cVR_MainHand;
	QCPP_CALL (303131, 2, game::entry<qc::VRSetHandEmpty>);
	G->vr_et_on = 0.0f;
	if (G->vr_skl_save != 0.0f)
	{
		G->vr_skl_save = 0.0f;
		bi::bprint (qstr::skewerlist_ready_nl);
		return;
	}
	qc::VR_Test_Verdict ();
}

// vr_skewerlist_test.qc:101
void VR_SKL_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Step);
	float t10 = F (85100); // (read before written on a path: the VM's slot)
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float s = G->vr_et_s;
	if (s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::localcmd (qstr::grabmain_nl_2);
		qc::VR_ET_To (1.0f);
		return;
	}
	// else if(s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand) && t > 0.1)
	float t0 = s == 1.0f;
	if (QI (t0))
	{
		float t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
		t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.100000001f))
	{
		qc::VR_EH_Give (game::self (), WID_SWORD, 0.0f);
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((s == 2.0f) && (t > 0.300000012f))
	{
		if (!QI (G->vr_skl_save))
		{
			int none = qc::VR_SKL_Shot (Ent (p), G->world).ofs ();
			t0 = (none == G->world.ofs ()) && (G->vr_skewer_walked == 0.0f) && (G->vr_skewer_head == G->world);
			bi::sprintf (qstr::none_skewered_a_shot_s_walk, G->vr_skewer_walked);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((s == 3.0f) && (t > 0.200000003f))
	{
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((s == 4.0f) && (t > 0.200000003f))
	{
		qc::VR_Test_Check (float ((E (G->vr_skl_g1)->vr_skewer_p.ofs () == p) && (E (G->vr_skl_g2)->vr_skewer_p.ofs () == p)),
		                   qstr::two_gibs_on_the_blade);
		if (G->vr_skl_save != 0.0f)
		{
			qc::VR_ET_To (60.0f);
			return;
		}
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		qc::VR_Toolgun_Remove (G->vr_skl_g2);
		G->vr_skl_g2 = G->world;
		int hit = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g1).ofs ();
		t0 = (hit == G->vr_skl_g1.ofs ()) && (G->vr_skewer_rebuilds == G->vr_skl_reb);
		bi::sprintf (qstr::the_head_removed_by_the_toolgun, E (hit)->classname.bits (), G->vr_skewer_rebuilds - G->vr_skl_reb);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_SKL_Gone (G->vr_skl_g1);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (5.0f);
		return;
	}
	if ((s == 5.0f) && (t > 0.200000003f))
	{
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (6.0f);
		return;
	}
	if ((s == 6.0f) && (t > 0.200000003f))
	{
		qc::VR_Gib_Burst (G->vr_skl_g2, glm::vec3 (0.0f, 0.0f, 1.0f));
		G->vr_skl_g2 = G->world;
		int hit2 = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g1).ofs ();
		t0 = hit2 == G->vr_skl_g1.ofs ();
		bi::sprintf (qstr::one_burst_a_shot_across_the, E (hit2)->classname.bits ());
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_SKL_Gone (G->vr_skl_g1);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (7.0f);
		return;
	}
	if ((s == 7.0f) && (t > 0.200000003f))
	{
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (8.0f);
		return;
	}
	if ((s == 8.0f) && (t > 0.200000003f))
	{
		G->vr_skl_old = G->vr_skl_g1;
		bi::remove (G->vr_skl_g1);
		G->vr_skl_g1 = G->world;
		qc::VR_ET_To (9.0f);
		return;
	}
	if ((s == 9.0f) && (t > 2.5f))
	{
		int filler = G->world.ofs ();
		float k = 0.0f;
		while (frame.turn ())
		{
			float t1 = filler == G->world.ofs ();
			if (!((k < 400.0f) && t1))
				break;
			int e = bi::spawn ().ofs ();
			Ent (e).set (&qfields::classname, qstr::vr_skl_filler);
			if (e == G->vr_skl_old.ofs ())
			{
				filler = e;
			}
			else
			{
				Ent (e).set (&qfields::think, game::Fn (fnum::SUB_Remove));
				Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
			}
			k = k + 1.0f;
		}
		qc::VR_Test_Check (float (filler != G->world.ofs ()), qstr::the_removed_gib_s_edict_used);
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		int hit3 = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g2).ofs ();
		t0 = (hit3 == G->vr_skl_g2.ofs ()) && (G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f));
		bi::sprintf (qstr::its_edict_reused_the_walk_made, G->vr_skewer_rebuilds - G->vr_skl_reb, E (hit3)->classname.bits ());
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		if (filler != G->world.ofs ())
		{
			bi::remove (Ent (filler));
		}
		qc::VR_SKL_Gone (G->vr_skl_g2);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (10.0f);
		return;
	}
	if ((s == 10.0f) && (t > 0.200000003f))
	{
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((s == 11.0f) && (t > 0.200000003f))
	{
		// (behind the head)
		G->vr_skl_old = G->vr_skl_g1;
		bi::remove (G->vr_skl_g1);
		G->vr_skl_g1 = G->world;
		qc::VR_ET_To (12.0f);
		return;
	}
	if ((s == 12.0f) && (t > 2.5f))
	{
		int again = G->world.ofs ();
		float k2 = 0.0f;
		while (frame.turn () && (k2 < 400.0f) && (again == G->world.ofs ()))
		{
			int e2 = bi::spawn ().ofs ();
			if (e2 == G->vr_skl_old.ofs ())
			{
				again = e2;
			}
			else
			{
				Ent (e2).set (&qfields::think, game::Fn (fnum::SUB_Remove));
				Ent (e2).set (&qfields::nextthink, G->time + 0.100000001f);
			}
			k2 = k2 + 1.0f;
		}
		qc::VR_Test_Check (float (again != G->world.ofs ()), qstr::the_removed_gib_s_edict_used_2);
		if (again != G->world.ofs ())
		{
			G->vr_skl_g1 = qc::VR_SKL_StabInto (Ent (p), Ent (again));
		}
		qc::VR_ET_To (13.0f);
		return;
	}
	if ((s == 13.0f) && (t > 0.200000003f))
	{
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		// (a walk: the shot through the air above)
		qc::VR_SKL_Shot (Ent (p), G->world);
		t0 = G->vr_skl_g1 != G->world && G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f) && (G->vr_skewer_walked == 2.0f);
		bi::sprintf (qstr::a_loop_the_reused_edict_skewered, G->vr_skewer_rebuilds - G->vr_skl_reb, G->vr_skewer_walked);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		int hit4 = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g2).ofs ();
		qc::VR_Test_Check (float ((hit4 != G->world.ofs ()) &&
		                          ((hit4 == G->vr_skl_g1.ofs ()) || (hit4 == G->vr_skl_g2.ofs ()))),
		                   qstr::a_shot_across_them_hits_one);
		int rest = hit4 == G->vr_skl_g1.ofs () ? G->vr_skl_g2.ofs () : G->vr_skl_g1.ofs ();
		int hit5 = qc::VR_SKL_Shot (Ent (p), Ent (rest)).ofs ();
		t0 = hit5 == rest && G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f);
		bi::sprintf (qstr::a_second_across_the_other_hits, G->vr_skewer_rebuilds - G->vr_skl_reb);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_SKL_Gone (G->vr_skl_g1);
		qc::VR_SKL_Gone (G->vr_skl_g2);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (14.0f);
		return;
	}
	if ((s == 14.0f) && (t > 0.200000003f))
	{
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		qc::VR_ET_To (15.0f);
		return;
	}
	if ((s == 15.0f) && (t > 0.200000003f))
	{
		qc::VR_Test_Check (float ((E (G->vr_skl_g1)->vr_skewer_p.ofs () == p) && (E (G->vr_skl_g2)->vr_skewer_p.ofs () == p)),
		                   qstr::two_gibs_on_the_blade_again);
		// (the blade gone: as a disconnect's or a death's, VR_Skewer_Find finds none)
		qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
		qc::VR_ET_To (16.0f);
		return;
	}
	if ((s == 16.0f) && (t > 0.300000012f))
	{
		qc::VR_SKL_Shot (Ent (p), G->world);
		t0 = E (G->vr_skl_g1)->vr_skewer_p == G->world && E (G->vr_skl_g2)->vr_skewer_p == G->world &&
		     (G->vr_skewer_walked == 0.0f) && (G->vr_skewer_head == G->world);
		bi::sprintf (qstr::the_blade_gone_both_fell_off, G->vr_skewer_walked);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// (their own fade: SUB_Remove)
		G->vr_skl_g1.set (&qfields::nextthink, G->time + 0.0500000007f);
		G->vr_skl_g2.set (&qfields::nextthink, G->time + 0.0500000007f);
		qc::VR_ET_To (17.0f);
		return;
	}
	if ((s == 17.0f) && (t > 0.300000012f))
	{
		qc::VR_SKL_Shot (Ent (p), G->world);
		t0 = !E (G->vr_skl_g1)->modelindex && !E (G->vr_skl_g2)->modelindex && (G->vr_skewer_walked == 0.0f);
		bi::sprintf (qstr::removed_by_their_own_fade_the, G->vr_skewer_walked);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_skl_g1 = G->world;
		G->vr_skl_g2 = G->world;
		qc::VR_SKL_End ();
		return;
	}
	if ((s == 60.0f) && (t > 0.200000003f))
	{
		bi::bprint (qstr::skewerlist_ready_nl);
		// (the gibs stay on the blade, the hand gripping: saved so)
		G->vr_et_on = 0.0f;
		G->vr_skl_save = 0.0f;
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		G->vr_skl_phase = 1.0f;
		bi::localcmd (qstr::save_vr_skewerlist_test_nl_load);
	}
}

// vr_skewerlist_test.qc:294
void VR_SKL_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_AfterLoad);
	G->vr_skl_phase = 0.0f;
	qc::VR_Test_BeginFlags (qstr::skewerlist, qk::VR_TEST_LOUD);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Check (float ((E (G->vr_skl_g1)->vr_skewer_p.ofs () == p) && (E (G->vr_skl_g2)->vr_skewer_p.ofs () == p)),
	                   qstr::after_the_load_both_gibs_on);
	qc::VR_SKL_Shot (Ent (p), G->world);
	int t0 = QI (G->vr_skewer_walked == 2.0f);
	bi::sprintf (qstr::the_list_made_at_the_load, G->vr_skewer_walked);
	qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
	int hit = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g2).ofs ();
	qc::VR_Test_Check (float ((hit == G->vr_skl_g1.ofs ()) || (hit == G->vr_skl_g2.ofs ())),
	                   qstr::a_shot_across_them_hits_one);
	int rest = hit == G->vr_skl_g1.ofs () ? G->vr_skl_g2.ofs () : G->vr_skl_g1.ofs ();
	int hit2 = qc::VR_SKL_Shot (Ent (p), Ent (rest)).ofs ();
	qc::VR_Test_Check (float (hit2 == rest), qstr::a_second_across_the_other_hits_2);
	bi::localcmd (qstr::grabmain_nl);
	qc::VR_SKL_Gone (G->vr_skl_g1);
	qc::VR_SKL_Gone (G->vr_skl_g2);
	qc::VR_Test_Verdict ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
