// vr_skewerlist_test.cpp -- the game code of QuakeC's vr_skewerlist_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "gview/vr_skewerlist_test.h"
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
constexpr int VR_SKL_Begin = 4240;
constexpr int VR_SKL_StabInto = 4241;
constexpr int VR_SKL_Stab = 4242;
constexpr int VR_SKL_Shot = 4243;
constexpr int VR_SKL_Gone = 4244;
constexpr int VR_SKL_End = 4245;
constexpr int VR_SKL_Step = 4246;
constexpr int VR_SKL_AfterLoad = 4247;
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
	// VR_Test_BeginFlags("skewerlist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::skewerlist, qk::VR_TEST_LOUD);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	// vr_et_on = 49;
	G->vr_et_on = 49.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_skewerlist_test.qc:35
Ent VR_SKL_StabInto (Ent p, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_StabInto);
	glm::vec3 at;
	// if(g == world)
	if (g_ == G->world)
	{
		// g = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		g_ = qc::VR_ETS_Gib (p, qc::VR_ETS_OnLine (game::self (), 0.0f));
		// else
		// vector at = VR_ETS_OnLine(0);
	}
	else
	{
		at = qc::VR_ETS_OnLine (game::self (), 0.0f);
		// setmodel(g, "progs/gib1.mdl");
		bi::setmodel (g_, qstr::progs_gib1_mdl);
		// setsize(g, '0 0 0', '0 0 0');
		bi::setsize (g_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// g.movetype = MOVETYPE_NONE;
		g_.set (&qfields::movetype, 0.0f);
		// g.solid = SOLID_NOT;
		g_.set (&qfields::solid, 0.0f);
		// g.think = SUB_Remove;
		g_.set (&qfields::think, G->SUB_Remove);
		// g.ltime = time;
		g_.set (&qfields::ltime, G->time);
		// g.nextthink = time + 10;
		g_.set (&qfields::nextthink, G->time + 10.0f);
		// VR_MakeGibGrabbable(g);
		qc::VR_MakeGibGrabbable (g_);
		// VR_Gib_MakeDestroyable(g, 1);
		qc::VR_Gib_MakeDestroyable (g_, 1.0f);
		// setorigin(g, at - (g.mins + g.maxs) * 0.5);
		bi::setorigin (g_, at - ((E (g_)->mins + E (g_)->maxs) * 0.5f));
		// VR_ETS_PutOn(g, 0);
	}
	qc::VR_ETS_PutOn (g_, 0.0f);
	// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
	qc::VR_ETS_Blow (p, g_, qk::VR_MKIND_STAB, 6.0f);
	// return g;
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
	glm::vec3 at, ternary;
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector at = g != world ? g.vr_skewer_c : p.origin + '0 0 200';
	if (g_ != G->world)
	{
		ternary = E (g_)->vr_skewer_c;
	}
	else
	{
		ternary = E (p)->origin + glm::vec3 (0.0f, 0.0f, 200.0f);
	}
	at = ternary;
	// trace_fraction = 1;
	G->trace_fraction = 1.0f;
	// trace_ent = world;
	G->trace_ent = G->world;
	// hit_hand = -1;
	G->hit_hand = -1.0f;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// VR_Gib_TraceHeld(at + v_right * 60, at - v_right * 60);
		qc::VR_Gib_TraceHeld (game::self (), at + (G->v_right * 60.0f), at - (G->v_right * 60.0f));
		// self = os;
	}
	// return trace_ent;
	return G->trace_ent;
}

// vr_skewerlist_test.qc:77
void VR_SKL_Gone (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Gone);
	// if(g != world && g.modelindex)
	if ((g_ != G->world) && E (g_)->modelindex)
	{
		// remove(g);
		bi::remove (g_);
	}
	// };
}

// vr_skewerlist_test.qc:85
void VR_SKL_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_End);
	// localcmd("-grabmain\n");
	bi::localcmd (qstr::grabmain_nl);
	// VR_SKL_Gone(vr_skl_g1);
	qc::VR_SKL_Gone (G->vr_skl_g1);
	// VR_SKL_Gone(vr_skl_g2);
	qc::VR_SKL_Gone (G->vr_skl_g2);
	// VRSetHandEmpty(VR_Player(), cVR_MainHand);
	F (OFS_PARM0) = bi::find (G->world, fld::classname, qstr::player).bits ();
	F (OFS_PARM1) = qk::cVR_MainHand;
	QCPP_CALL (303131, 2, qct::VRSetHandEmpty);
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// if(vr_skl_save)
	if (G->vr_skl_save != 0.0f)
	{
		// vr_skl_save = 0;
		G->vr_skl_save = 0.0f;
		// bprint("skewerlist: ready\n");
		bi::bprint (qstr::skewerlist_ready_nl);
		// return;
		return;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_skewerlist_test.qc:101
void VR_SKL_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_Step);
	float t10 = F (85100); // (read before written on a path: the VM's slot)
	float t, s, k, k2, t0, t1, t4;
	int p, none, hit, hit2, filler, e, hit3, again, e2, hit4, rest, ternary, hit5;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float s = vr_et_s;
	s = G->vr_et_s;
	// if(s == 0)
	if (s == 0.0f)
	{
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand) && t > 0.1)
	t0 = s == 1.0f;
	if (QI (t0))
	{
		t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
		t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.100000001f))
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give (game::self (), 13.0f, 0.0f);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(s == 2 && t > 0.3)
	if ((s == 2.0f) && (t > 0.300000012f))
	{
		// if(!vr_skl_save)
		if (!QI (G->vr_skl_save))
		{
			// entity none = VR_SKL_Shot(p, world);
			none = qc::VR_SKL_Shot (Ent (p), G->world).ofs ();
			// VR_Test_Check(none == world && vr_skewer_walked == 0 && vr_skewer_head == world,
			t0 = (none == G->world.ofs ()) && (G->vr_skewer_walked == 0.0f);
			t0 = t0 && (G->vr_skewer_head == G->world);
			// sprintf("none skewered: a shot's walk visits nothing (%g visited)", vr_skewer_walked));
			bi::sprintf (qstr::none_skewered_a_shot_s_walk, G->vr_skewer_walked);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		// vr_skl_g1 = VR_SKL_Stab(p);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// };
		return;
	}
	// else if(s == 3 && t > 0.2)
	if ((s == 3.0f) && (t > 0.200000003f))
	{
		// vr_skl_g2 = VR_SKL_Stab(p);
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// };
		return;
	}
	// else if(s == 4 && t > 0.2)
	t1 = t > 0.200000003f;
	if ((s == 4.0f) && t1)
	{
		// VR_Test_Check(vr_skl_g1.vr_skewer_p == p && vr_skl_g2.vr_skewer_p == p, "two gibs on the blade");
		t0 = E (G->vr_skl_g1)->vr_skewer_p.ofs () == p;
		if (QI (t0))
		{
			t1 = E (G->vr_skl_g2)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::two_gibs_on_the_blade);
		// if(vr_skl_save)
		if (G->vr_skl_save != 0.0f)
		{
			// VR_ET_To(60);
			qc::VR_ET_To (60.0f);
			// return;
			return;
		}
		// vr_skl_reb = vr_skewer_rebuilds;
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		// VR_Toolgun_Remove(vr_skl_g2);
		qc::VR_Toolgun_Remove (G->vr_skl_g2);
		// vr_skl_g2 = world;
		G->vr_skl_g2 = G->world;
		// entity hit = VR_SKL_Shot(p, vr_skl_g1);
		hit = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g1).ofs ();
		// VR_Test_Check(hit == vr_skl_g1 && vr_skewer_rebuilds == vr_skl_reb,
		t0 = (hit == G->vr_skl_g1.ofs ()) && (G->vr_skewer_rebuilds == G->vr_skl_reb);
		// vr_skewer_rebuilds - vr_skl_reb));
		bi::sprintf (qstr::the_head_removed_by_the_toolgun, E (hit)->classname.bits (), G->vr_skewer_rebuilds - G->vr_skl_reb);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_SKL_Gone(vr_skl_g1);
		qc::VR_SKL_Gone (G->vr_skl_g1);
		// vr_skl_g1 = VR_SKL_Stab(p);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(5);
		qc::VR_ET_To (5.0f);
		// };
		return;
	}
	// else if(s == 5 && t > 0.2)
	if ((s == 5.0f) && (t > 0.200000003f))
	{
		// vr_skl_g2 = VR_SKL_Stab(p);
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(6);
		qc::VR_ET_To (6.0f);
		// };
		return;
	}
	// else if(s == 6 && t > 0.2)
	if ((s == 6.0f) && (t > 0.200000003f))
	{
		// VR_Gib_Burst(vr_skl_g2, '0 0 1');
		qc::VR_Gib_Burst (G->vr_skl_g2, glm::vec3 (0.0f, 0.0f, 1.0f));
		// vr_skl_g2 = world;
		G->vr_skl_g2 = G->world;
		// entity hit2 = VR_SKL_Shot(p, vr_skl_g1);
		hit2 = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g1).ofs ();
		// VR_Test_Check(hit2 == vr_skl_g1, sprintf("one burst: a shot across the other hits it (%s)", hit2.classname));
		t0 = hit2 == G->vr_skl_g1.ofs ();
		bi::sprintf (qstr::one_burst_a_shot_across_the, E (hit2)->classname.bits ());
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_SKL_Gone(vr_skl_g1);
		qc::VR_SKL_Gone (G->vr_skl_g1);
		// vr_skl_g1 = VR_SKL_Stab(p);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(7);
		qc::VR_ET_To (7.0f);
		// };
		return;
	}
	// else if(s == 7 && t > 0.2)
	if ((s == 7.0f) && (t > 0.200000003f))
	{
		// vr_skl_g2 = VR_SKL_Stab(p);
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(8);
		qc::VR_ET_To (8.0f);
		// };
		return;
	}
	// else if(s == 8 && t > 0.2)
	if ((s == 8.0f) && (t > 0.200000003f))
	{
		// vr_skl_old = vr_skl_g1;
		G->vr_skl_old = G->vr_skl_g1;
		// remove(vr_skl_g1);
		bi::remove (G->vr_skl_g1);
		// vr_skl_g1 = world;
		G->vr_skl_g1 = G->world;
		// VR_ET_To(9);
		qc::VR_ET_To (9.0f);
		// };
		return;
	}
	// else if(s == 9 && t > 2.5)
	if ((s == 9.0f) && (t > 2.5f))
	{
		// entity filler = world;
		filler = G->world.ofs ();
		// for(float k = 0; k < 400 && filler == world; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			t1 = filler == G->world.ofs ();
			if (!((k < 400.0f) && t1))
				break;
			// entity e = spawn();
			e = bi::spawn ().ofs ();
			// e.classname = "vr_skl_filler";
			Ent (e).set (&qfields::classname, qstr::vr_skl_filler);
			// if(e == vr_skl_old) { filler = e; } else { e.think = SUB_Remove; e.nextthink = time + 0.1; }
			if (e == G->vr_skl_old.ofs ())
			{
				filler = e;
			}
			else
			{
				Ent (e).set (&qfields::think, G->SUB_Remove);
				Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
				// }
			}
			k = k + 1.0f;
		}
		// VR_Test_Check(filler != world, "the removed gib's edict used again");
		qc::VR_Test_Check (float (filler != G->world.ofs ()), qstr::the_removed_gib_s_edict_used);
		// vr_skl_reb = vr_skewer_rebuilds;
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		// entity hit3 = VR_SKL_Shot(p, vr_skl_g2);
		hit3 = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g2).ofs ();
		// VR_Test_Check(hit3 == vr_skl_g2 && vr_skewer_rebuilds == vr_skl_reb + 1,
		t0 = hit3 == G->vr_skl_g2.ofs ();
		if (QI (t0))
		{
			t1 = G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f);
		}
		t0 = t0 && t1;
		// vr_skewer_rebuilds - vr_skl_reb, hit3.classname));
		bi::sprintf (qstr::its_edict_reused_the_walk_made, G->vr_skewer_rebuilds - G->vr_skl_reb, E (hit3)->classname.bits ());
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// if(filler != world) { remove(filler); }
		if (filler != G->world.ofs ())
		{
			bi::remove (Ent (filler));
		}
		// VR_SKL_Gone(vr_skl_g2);
		qc::VR_SKL_Gone (G->vr_skl_g2);
		// vr_skl_g1 = VR_SKL_Stab(p);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(10);
		qc::VR_ET_To (10.0f);
		// };
		return;
	}
	// else if(s == 10 && t > 0.2)
	if ((s == 10.0f) && (t > 0.200000003f))
	{
		// vr_skl_g2 = VR_SKL_Stab(p);
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// };
		return;
	}
	// else if(s == 11 && t > 0.2)
	if ((s == 11.0f) && (t > 0.200000003f))
	{
		// vr_skl_old = vr_skl_g1; // (behind the head)
		G->vr_skl_old = G->vr_skl_g1;
		// remove(vr_skl_g1);
		bi::remove (G->vr_skl_g1);
		// vr_skl_g1 = world;
		G->vr_skl_g1 = G->world;
		// VR_ET_To(12);
		qc::VR_ET_To (12.0f);
		// };
		return;
	}
	// else if(s == 12 && t > 2.5)
	if ((s == 12.0f) && (t > 2.5f))
	{
		// entity again = world;
		again = G->world.ofs ();
		// for(float k2 = 0; k2 < 400 && again == world; k2++)
		k2 = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!((k2 < 400.0f) && (again == G->world.ofs ())))
				break;
			// entity e2 = spawn();
			e2 = bi::spawn ().ofs ();
			// if(e2 == vr_skl_old) { again = e2; } else { e2.think = SUB_Remove; e2.nextthink = time + 0.1; }
			if (e2 == G->vr_skl_old.ofs ())
			{
				again = e2;
			}
			else
			{
				Ent (e2).set (&qfields::think, G->SUB_Remove);
				Ent (e2).set (&qfields::nextthink, G->time + 0.100000001f);
				// }
			}
			k2 = k2 + 1.0f;
		}
		// VR_Test_Check(again != world, "the removed gib's edict used again, for a new gib");
		qc::VR_Test_Check (float (again != G->world.ofs ()), qstr::the_removed_gib_s_edict_used_2);
		// if(again != world)
		if (again != G->world.ofs ())
		{
			// vr_skl_g1 = VR_SKL_StabInto(p, again);
			G->vr_skl_g1 = qc::VR_SKL_StabInto (Ent (p), Ent (again));
		}
		// VR_ET_To(13);
		qc::VR_ET_To (13.0f);
		// };
		return;
	}
	// else if(s == 13 && t > 0.2)
	t1 = t > 0.200000003f;
	if ((s == 13.0f) && t1)
	{
		// vr_skl_reb = vr_skewer_rebuilds;
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		// VR_SKL_Shot(p, world); // (a walk: the shot through the air above)
		qc::VR_SKL_Shot (Ent (p), G->world);
		// VR_Test_Check(vr_skl_g1 != world && vr_skewer_rebuilds == vr_skl_reb + 1 && vr_skewer_walked == 2,
		t0 = G->vr_skl_g1 != G->world && G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f);
		t0 = t0 && (G->vr_skewer_walked == 2.0f);
		// vr_skewer_rebuilds - vr_skl_reb, vr_skewer_walked));
		t1 = G->vr_skewer_rebuilds - G->vr_skl_reb;
		bi::sprintf (qstr::a_loop_the_reused_edict_skewered, t1, G->vr_skewer_walked);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// entity hit4 = VR_SKL_Shot(p, vr_skl_g2);
		hit4 = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g2).ofs ();
		// VR_Test_Check(hit4 != world && (hit4 == vr_skl_g1 || hit4 == vr_skl_g2), "a shot across them hits one");
		t0 = hit4 != G->world.ofs ();
		if (QI (t0))
		{
			t1 = (hit4 == G->vr_skl_g1.ofs ()) || (hit4 == G->vr_skl_g2.ofs ());
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::a_shot_across_them_hits_one);
		// entity rest = hit4 == vr_skl_g1 ? vr_skl_g2 : vr_skl_g1;
		if (hit4 == G->vr_skl_g1.ofs ())
		{
			ternary = G->vr_skl_g2.ofs ();
		}
		else
		{
			ternary = G->vr_skl_g1.ofs ();
		}
		rest = ternary;
		// entity hit5 = VR_SKL_Shot(p, rest);
		hit5 = qc::VR_SKL_Shot (Ent (p), Ent (rest)).ofs ();
		// VR_Test_Check(hit5 == rest && vr_skewer_rebuilds == vr_skl_reb + 1,
		t0 = hit5 == rest && G->vr_skewer_rebuilds == (G->vr_skl_reb + 1.0f);
		// sprintf("... a second across the other hits it, the list not made again (%g)", vr_skewer_rebuilds - vr_skl_reb));
		bi::sprintf (qstr::a_second_across_the_other_hits, G->vr_skewer_rebuilds - G->vr_skl_reb);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_SKL_Gone(vr_skl_g1);
		qc::VR_SKL_Gone (G->vr_skl_g1);
		// VR_SKL_Gone(vr_skl_g2);
		qc::VR_SKL_Gone (G->vr_skl_g2);
		// vr_skl_g1 = VR_SKL_Stab(p);
		G->vr_skl_g1 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(14);
		qc::VR_ET_To (14.0f);
		// };
		return;
	}
	// else if(s == 14 && t > 0.2)
	if ((s == 14.0f) && (t > 0.200000003f))
	{
		// vr_skl_g2 = VR_SKL_Stab(p);
		G->vr_skl_g2 = qc::VR_SKL_Stab (Ent (p));
		// VR_ET_To(15);
		qc::VR_ET_To (15.0f);
		// };
		return;
	}
	// else if(s == 15 && t > 0.2)
	t1 = t > 0.200000003f;
	if ((s == 15.0f) && t1)
	{
		// VR_Test_Check(vr_skl_g1.vr_skewer_p == p && vr_skl_g2.vr_skewer_p == p, "two gibs on the blade again");
		t0 = E (G->vr_skl_g1)->vr_skewer_p.ofs () == p;
		if (QI (t0))
		{
			t1 = E (G->vr_skl_g2)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::two_gibs_on_the_blade_again);
		// VRSetHandEmpty(p, cVR_MainHand); // (the blade gone: as a disconnect's or a death's, VR_Skewer_Find finds none)
		qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
		// VR_ET_To(16);
		qc::VR_ET_To (16.0f);
		// };
		return;
	}
	// else if(s == 16 && t > 0.3)
	t1 = t > 0.300000012f;
	if ((s == 16.0f) && t1)
	{
		// VR_SKL_Shot(p, world);
		qc::VR_SKL_Shot (Ent (p), G->world);
		// VR_Test_Check(vr_skl_g1.vr_skewer_p == world && vr_skl_g2.vr_skewer_p == world && vr_skewer_walked == 0 &&
		t0 = E (G->vr_skl_g1)->vr_skewer_p == G->world && E (G->vr_skl_g2)->vr_skewer_p == G->world;
		t0 = t0 && (G->vr_skewer_walked == 0.0f);
		// vr_skewer_head == world, sprintf("the blade gone: both fell off, the walk visits nothing (%g) and the list is empty",
		t0 = t0 && (G->vr_skewer_head == G->world);
		// vr_skewer_walked));
		bi::sprintf (qstr::the_blade_gone_both_fell_off, G->vr_skewer_walked);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_skl_g1.nextthink = time + 0.05; // (their own fade: SUB_Remove)
		G->vr_skl_g1.set (&qfields::nextthink, G->time + 0.0500000007f);
		// vr_skl_g2.nextthink = time + 0.05;
		G->vr_skl_g2.set (&qfields::nextthink, G->time + 0.0500000007f);
		// VR_ET_To(17);
		qc::VR_ET_To (17.0f);
		// };
		return;
	}
	// else if(s == 17 && t > 0.3)
	t1 = t > 0.300000012f;
	if ((s == 17.0f) && t1)
	{
		// VR_SKL_Shot(p, world);
		qc::VR_SKL_Shot (Ent (p), G->world);
		// VR_Test_Check(!vr_skl_g1.modelindex && !vr_skl_g2.modelindex && vr_skewer_walked == 0,
		t0 = !E (G->vr_skl_g1)->modelindex && !E (G->vr_skl_g2)->modelindex;
		t0 = t0 && (G->vr_skewer_walked == 0.0f);
		// sprintf("removed by their own fade: the walk still visits nothing (%g)", vr_skewer_walked));
		bi::sprintf (qstr::removed_by_their_own_fade_the, G->vr_skewer_walked);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_skl_g1 = world;
		G->vr_skl_g1 = G->world;
		// vr_skl_g2 = world;
		G->vr_skl_g2 = G->world;
		// VR_SKL_End();
		qc::VR_SKL_End ();
		// };
		return;
	}
	// else if(s == 60 && t > 0.2)
	if ((s == 60.0f) && (t > 0.200000003f))
	{
		// bprint("skewerlist: ready\n");
		bi::bprint (qstr::skewerlist_ready_nl);
		// vr_et_on = 0; // (the gibs stay on the blade, the hand gripping: saved so)
		G->vr_et_on = 0.0f;
		// vr_skl_save = 0;
		G->vr_skl_save = 0.0f;
		// vr_skl_reb = vr_skewer_rebuilds;
		G->vr_skl_reb = G->vr_skewer_rebuilds;
		// vr_skl_phase = 1;
		G->vr_skl_phase = 1.0f;
		// localcmd("save vr_skewerlist_test\nload vr_skewerlist_test\n");
		bi::localcmd (qstr::save_vr_skewerlist_test_nl_load);
	}
	// };
}

// vr_skewerlist_test.qc:294
void VR_SKL_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SKL_AfterLoad);
	int t1 = I (85062); // (read before written on a path: the VM's slot)
	int p, hit, rest, ternary, hit2, t0;
	// vr_skl_phase = 0;
	G->vr_skl_phase = 0.0f;
	// VR_Test_BeginFlags("skewerlist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::skewerlist, qk::VR_TEST_LOUD);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Check(vr_skl_g1.vr_skewer_p == p && vr_skl_g2.vr_skewer_p == p, "after the load, both gibs on the blade");
	t0 = QI (E (G->vr_skl_g1)->vr_skewer_p.ofs () == p);
	if (t0)
	{
		t1 = QI (E (G->vr_skl_g2)->vr_skewer_p.ofs () == p);
	}
	qc::VR_Test_Check (float (QF (t0) && QF (t1)), qstr::after_the_load_both_gibs_on);
	// VR_SKL_Shot(p, world);
	qc::VR_SKL_Shot (Ent (p), G->world);
	// VR_Test_Check(vr_skewer_walked == 2, sprintf("the list made at the load holds both (%g visited)", vr_skewer_walked));
	t0 = QI (G->vr_skewer_walked == 2.0f);
	bi::sprintf (qstr::the_list_made_at_the_load, G->vr_skewer_walked);
	qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
	// entity hit = VR_SKL_Shot(p, vr_skl_g2);
	hit = qc::VR_SKL_Shot (Ent (p), G->vr_skl_g2).ofs ();
	// VR_Test_Check(hit == vr_skl_g1 || hit == vr_skl_g2, "a shot across them hits one");
	qc::VR_Test_Check (float (float (hit == G->vr_skl_g1.ofs ()) || float (hit == G->vr_skl_g2.ofs ())),
	                   qstr::a_shot_across_them_hits_one);
	// entity rest = hit == vr_skl_g1 ? vr_skl_g2 : vr_skl_g1;
	if (hit == G->vr_skl_g1.ofs ())
	{
		ternary = G->vr_skl_g2.ofs ();
	}
	else
	{
		ternary = G->vr_skl_g1.ofs ();
	}
	rest = ternary;
	// entity hit2 = VR_SKL_Shot(p, rest);
	hit2 = qc::VR_SKL_Shot (Ent (p), Ent (rest)).ofs ();
	// VR_Test_Check(hit2 == rest, "a second across the other hits it");
	qc::VR_Test_Check (float (hit2 == rest), qstr::a_second_across_the_other_hits_2);
	// localcmd("-grabmain\n");
	bi::localcmd (qstr::grabmain_nl);
	// VR_SKL_Gone(vr_skl_g1);
	qc::VR_SKL_Gone (G->vr_skl_g1);
	// VR_SKL_Gone(vr_skl_g2);
	qc::VR_SKL_Gone (G->vr_skl_g2);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SKL_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_SKL_Begin ();
	QCPP_DONEG ();
}
void VR_SKL_StabInto ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SKL_StabInto (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1))).ofs ();
}
void VR_SKL_Stab ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SKL_Stab (Ent (I (OFS_PARM0))).ofs ();
}
void VR_SKL_Shot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SKL_Shot (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1))).ofs ();
}
void VR_SKL_Gone ()
{
	float* const qg = qcvm->globals;
	qc::VR_SKL_Gone (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SKL_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_SKL_End ();
	QCPP_DONEG ();
}
void VR_SKL_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_SKL_Step ();
	QCPP_DONEG ();
}
void VR_SKL_AfterLoad ()
{
	float* const qg = qcvm->globals;
	qc::VR_SKL_AfterLoad ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
