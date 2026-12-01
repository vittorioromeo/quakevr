// vr_saveload_test.cpp -- the game code of QuakeC's vr_saveload_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_saveload_test.h"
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
constexpr int VR_SLTest_Start = 20817;
constexpr int VR_SLTest_Grunts = 20818;
constexpr int VR_SLTest_Hands = 20819;
constexpr int VR_SLTest_Frame = 20820;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm after_the_load {72498}; // "after the load"
constexpr game::StrImm after_the_load_two_armed_grunts {72499}; // "after the load: two armed grunts"
constexpr game::StrImm armed_kind_g_at_v_its {72490}; // "armed kind %g at %v: its gun %.1f from its hand"
constexpr game::StrImm before {72495}; // "before"
constexpr game::StrImm echo_sltest_wet_after_nl_vr {72500}; // "echo \"sltest: wet after\"\nvr_drips_info\nvr_wounds_info\n"
constexpr game::StrImm echo_sltest_wet_before_nl_vr {72497}; // "echo \"sltest: wet before\"\nvr_drips_info\nvr_wounds_inf..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_the_main_hand_holds_the {72492}; // "%s: the main hand holds the shotgun (%g)"
constexpr game::StrImm s_the_off_hand_empty_g {72493}; // "%s: the off hand empty (%g, %s)"
constexpr game::StrImm sltest {72489}; // "sltest"
constexpr game::StrImm the_grunt_at_v_no_spell {72491}; // "the grunt at %v: no spell"
constexpr game::StrImm timed_out_the_waterdrips_scene_not {72494}; // "timed out: the waterdrips scene not placed (run vr_scenar..."
constexpr game::StrImm vr_drips_soak_nl {72496}; // "vr_drips_soak\n"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_saveload_test.qc:24
void VR_SLTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SLTest_Start);
	// VR_Test_BeginFlags("sltest", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::sltest, 5.0f);
	// vr_slt_phase = 1;
	G->vr_slt_phase = 1.0f;
	// vr_slt_until = time + 30;
	G->vr_slt_until = G->time + 30.0f;
	// vr_slt_frames = 0;
	G->vr_slt_frames = 0.0f;
	// vr_slt_asked = FALSE;
	G->vr_slt_asked = G->cVR_OffHand;
	// };
}

// vr_saveload_test.qc:34
float VR_SLTest_Grunts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SLTest_Grunts);
	float n, d, ternary, t0, t1;
	int e, q;
	glm::vec3 v0;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_ag && e.health > 0)
		t0 = E (e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// n++;
			n = n + 1.0f;
			// entity q = e.vr_ag_prop;
			q = E (e)->vr_ag_prop.ofs ();
			// float d = q ? vlen(q.origin - VR_AM_Hand(e)) : 0;
			if (q)
			{
				v0 = E (q)->origin;
				t0 = qbi::vlen (v0 - qc::VR_AM_Hand (Ent (e)));
				ternary = t0;
			}
			else
			{
				ternary = 0.0f;
			}
			d = ternary;
			// VR_Test_Check(d < VR_SLT_HAND_NEAR, sprintf("armed kind %g at %v: its gun %.1f from its hand", e.vr_ag_kind,
			t0 = d < G->QVR_PARTICLE_PRESET_BATTERYSMOKE_;
			// e.origin, d));
			bi::sprintf (qstr::armed_kind_g_at_v_its, E (e)->vr_ag_kind, E (e)->origin, d);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// if(e.vr_ag_kind == 0)
			if (E (e)->vr_ag_kind == 0.0f)
			{
				// VR_Test_Check(!VR_AM_HasSpell(e), sprintf("the grunt at %v: no spell", e.origin));
				t0 = !qc::VR_AM_HasSpell (Ent (e));
				bi::sprintf (qstr::the_grunt_at_v_no_spell, E (e)->origin);
				qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_saveload_test.qc:57
void VR_SLTest_Hands (Ent p, game::Str when)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SLTest_Hands);
	float t0, t2, t3, t6, t10;
	int t7;
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SHOTGUN, sprintf("%s: the main hand holds the shotgun (%g)", when,
	t0 = E (p)->weapon;
	t2 = (t0 + (E (p)->weapon2 * 0.0f)) == 4.0f;
	// VRGetEntWeapon(p, cVR_MainHand)));
	t3 = E (p)->weapon;
	bi::sprintf (qstr::s_the_main_hand_holds_the, when, t3 + (E (p)->weapon2 * 0.0f));
	qc::VR_Test_Check (t2, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_FIST, sprintf("%s: the off hand empty (%g, %s)", when,
	t6 = E (p)->weapon2;
	t7 = QI (((E (p)->weapon * 0.0f) + t6) == 0.0f);
	// VRGetEntWeapon(p, cVR_OffHand), p.weaponmodel2));
	t10 = E (p)->weapon2;
	bi::sprintf (qstr::s_the_off_hand_empty_g, when, (E (p)->weapon * 0.0f) + t10, E (p)->weaponmodel2.bits ());
	qc::VR_Test_Check (QF (t7), game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_saveload_test.qc:66
void VR_SLTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SLTest_Frame);
	float grunts, t0, t1, t2;
	int p, e;
	// if(!vr_slt_phase || vr_slt_asked)
	if ((!G->vr_slt_phase) || G->vr_slt_asked)
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vr_slt_frames++;
	G->vr_slt_frames = G->vr_slt_frames + 1.0f;
	// if(vr_slt_phase == 1)
	if (G->vr_slt_phase == 1.0f)
	{
		// float grunts = 0;
		grunts = 0.0f;
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// grunts = grunts + (e.vr_ag && e.health > 0);
			t0 = E (e)->vr_ag;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			grunts = grunts + (t0 && t1);
			// e = nextent(e);
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// if(VRGetEntWeapon(p, cVR_MainHand) != WID_SHOTGUN || grunts < 2)
		t0 = E (p)->weapon;
		t2 = (t0 + (E (p)->weapon2 * 0.0f)) != 4.0f;
		if (t2 || (grunts < 2.0f))
		{
			// if(time > vr_slt_until)
			if (G->time > G->vr_slt_until)
			{
				// VR_Test_Check(FALSE, "timed out: the waterdrips scene not placed (run vr_scenario waterdrips first)");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::timed_out_the_waterdrips_scene_not);
				// vr_slt_phase = 0;
				G->vr_slt_phase = 0.0f;
				// VR_Test_Verdict();
				qc::VR_Test_Verdict ();
			}
			// return;
			return;
		}
		// VR_SLTest_Hands(p, "before");
		qc::VR_SLTest_Hands (Ent (p), qstr::before);
		// VR_SLTest_Grunts();
		qc::VR_SLTest_Grunts ();
		// localcmd("vr_drips_soak\n");
		bi::localcmd (qstr::vr_drips_soak_nl);
		// vr_slt_phase = 2;
		G->vr_slt_phase = 2.0f;
		// vr_slt_frames = 0;
		G->vr_slt_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_slt_frames < VR_SLT_FRAMES)
	if (G->vr_slt_frames < G->IID_LAVA_NAILS_)
	{
		// return;
		return;
	}
	// if(vr_slt_phase == 2)
	if (G->vr_slt_phase == 2.0f)
	{
		// vr_slt_phase = 3; // (saved so: the load goes on at phase 3)
		G->vr_slt_phase = 3.0f;
		// vr_slt_asked = TRUE;
		G->vr_slt_asked = G->TRUE_;
		// localcmd("echo \"sltest: wet before\"\nvr_drips_info\nvr_wounds_info\nsave qvr_saveload\nload qvr_saveload\n");
		bi::localcmd (qstr::echo_sltest_wet_before_nl_vr);
		// return;
		return;
	}
	// VR_SLTest_Hands(p, "after the load");
	qc::VR_SLTest_Hands (Ent (p), qstr::after_the_load);
	// VR_Test_Check(VR_SLTest_Grunts() >= 2, "after the load: two armed grunts");
	qc::VR_Test_Check (float (qc::VR_SLTest_Grunts () >= 2.0f), qstr::after_the_load_two_armed_grunts);
	// vr_slt_phase = 0;
	G->vr_slt_phase = 0.0f;
	// localcmd("echo \"sltest: wet after\"\nvr_drips_info\nvr_wounds_info\n");
	bi::localcmd (qstr::echo_sltest_wet_after_nl_vr);
	// VR_Test_Verdict(); // (echoed: after the drips' lines)
	qc::VR_Test_Verdict ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SLTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_SLTest_Start ();
	QCPP_DONEG ();
}
void VR_SLTest_Grunts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SLTest_Grunts ();
}
void VR_SLTest_Hands ()
{
	float* const qg = qcvm->globals;
	qc::VR_SLTest_Hands (Ent (I (OFS_PARM0)), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_SLTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_SLTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
