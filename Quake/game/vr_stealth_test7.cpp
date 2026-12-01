// vr_stealth_test7.cpp -- the game code of QuakeC's vr_stealth_test7.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_stealth.h"
#include "decls/base.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "gview/vr_stealth_test7.h"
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
constexpr int nextthink = 46;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT7_Name = 2220;
constexpr int VR_STT7_Stage = 2221;
constexpr int VR_STT7_InLiveBy = 2222;
constexpr int VR_STT7_InLive = 2223;
constexpr int VR_STT7_Spot = 2224;
constexpr int VR_STT7_TopSpot = 2225;
constexpr int VR_STT7_Release = 2226;
constexpr int VR_STT7_Shaft = 2227;
constexpr int VR_STT7_Bot = 2228;
constexpr int VR_STT7_Next = 2229;
constexpr int VR_STT7_Fail = 2230;
constexpr int VR_STT7_Frame = 2231;
constexpr int VR_STT7_Start = 2232;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bot {56311}; // "bot"
constexpr game::StrImm down_with_no_bounce_g_1f {56343}; // "down with no bounce (%g, %.1f s)"
constexpr game::StrImm fight {56310}; // "fight"
constexpr game::StrImm investigate {56309}; // "investigate"
constexpr game::StrImm never_in_the_raised_lift_s {56338}; // "never in the raised lift's shaft (%g frames)"
constexpr game::StrImm no_bot_the_script_maxplayers_2 {56323}; // "no bot (the script: maxplayers 2; coop 1; impulse 100)"
constexpr game::StrImm no_lift {56320}; // "no lift"
constexpr game::StrImm no_monster {56325}; // "no monster"
constexpr game::StrImm no_place_at_the_top {56324}; // "no place at the top"
constexpr game::StrImm out_from_under_the_lift_v {56332}; // "out from under the lift (%v; the lift %v - %v)"
constexpr game::StrImm outside_the_shaft_in_it_g {56334}; // "outside the shaft (in it %g frames)"
constexpr game::StrImm plat {56292}; // "plat"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm ride {56314}; // "ride"
constexpr game::StrImm ride_g {56313}; // "ride%g"
constexpr game::StrImm rode_up_1f_s_g_bounces {56345}; // "rode up (%.1f s, %g bounces, in the raised shaft %g frames)"
constexpr game::StrImm s_g {56308}; // "%s%g"
constexpr game::StrImm s_s {56318}; // "%s_%s"
constexpr game::StrImm searched_1f_s {56333}; // "searched (%.1f s)"
constexpr game::StrImm shafttest {56346}; // "shafttest"
constexpr game::StrImm shafttest_bot_0f_s_at_v {56341}; // "shafttest:   bot %.0f s: at %v, moving %v, the lift's sta..."
constexpr game::StrImm shafttest_bot_its_goal_under_the {56331}; // "shafttest:   bot: its goal under the lift, from %v (in th..."
constexpr game::StrImm shafttest_investigate_the_noise_at_v {56326}; // "shafttest:   investigate: the noise at %v, its walk to %v\n"
constexpr game::StrImm shafttest_s_0f_s_the_monster {56328}; // "shafttest:   %s %.0f s: the monster at %v (state %g, phas..."
constexpr game::StrImm shafttest_s_the_monster_after_s {56327}; // "shafttest:   %s: the monster after %s (his flags %g)\n"
constexpr game::StrImm timed_out_never_at_its_bottom {56342}; // "timed out: never at its bottom (%g bounces)"
constexpr game::StrImm timed_out_never_rode_up_g {56344}; // "timed out: never rode up (%g bounces)"
constexpr game::StrImm timed_out_never_went_in_after {56335}; // "timed out: never went in after him"
constexpr game::StrImm timed_out_still_in_the_shaft {56340}; // "timed out: still in the shaft"
constexpr game::StrImm timed_out_the_bot_still_in {56329}; // "timed out: the bot still in the shaft"
constexpr game::StrImm timed_out_the_lift_never_at {56321}; // "timed out: the lift never at its bottom"
constexpr game::StrImm timed_out_the_lift_never_at_2 {56322}; // "timed out: the lift never at its top"
constexpr game::StrImm under_g {56312}; // "under%g"
constexpr game::StrImm waited_by_the_shaft_1f_s {56337}; // "waited by the shaft (%.1f s)"
constexpr game::StrImm waits_by_the_shaft_s_edge {56339}; // "waits by the shaft's edge (%.0f units from its middle, fr..."
constexpr game::StrImm walked_out_1f_s {56330}; // "walked out (%.1f s)"
constexpr game::StrImm went_in_after_him_1f_s {56336}; // "went in after him (%.1f s)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_stealth_test7.qc:39
game::Str VR_STT7_Name ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Name);
	int ternary;
	// if(stt2_step == 133 && stt7_case < 2) { return sprintf("%s%g", (stt7_case == 0 ? "investigate" : "fight"), stt7_lift); }
	if ((G->stt2_step == 133.0f) && (G->stt7_case < 2.0f))
	{
		if (G->stt7_case == 0.0f)
		{
			ternary = qstr::investigate.id ();
		}
		else
		{
			ternary = qstr::fight.id ();
		}
		return bi::sprintf (qstr::s_g, ternary, G->stt7_lift);
	}
	// if(stt7_case == 0) { return "investigate"; }
	if (G->stt7_case == 0.0f)
	{
		return qstr::investigate;
	}
	// if(stt7_case == 1) { return "fight"; }
	if (G->stt7_case == 1.0f)
	{
		return qstr::fight;
	}
	// if(stt7_case == 3) { return "bot"; }
	if (G->stt7_case == 3.0f)
	{
		return qstr::bot;
	}
	// if(stt7_case == 4) { return sprintf("under%g", stt7_lift); }
	if (G->stt7_case == 4.0f)
	{
		return bi::sprintf (qstr::under_g, G->stt7_lift);
	}
	// if(stt2_step == 133) { return sprintf("ride%g", stt7_lift); }
	if (G->stt2_step == 133.0f)
	{
		return bi::sprintf (qstr::ride_g, G->stt7_lift);
	}
	// return "ride";
	return qstr::ride;
}

// vr_stealth_test7.qc:50
void VR_STT7_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Stage);
	// stt7_stage = xStage;
	G->stt7_stage = xStage;
	// stt7_t0 = time;
	G->stt7_t0 = G->time;
	// stt7_wait = 0;
	G->stt7_wait = 0.0f;
	// };
}

// vr_stealth_test7.qc:58
float VR_STT7_InLiveBy (Ent m, float xExtra)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_InLiveBy);
	float g_, zlo, t4, t5;
	glm::vec3 lo, hi;
	// float g = cvar_hget(cvarh_vr_shaft_margin) + xExtra;
	g_ = qbi::cvar_hget (G->cvarh_vr_shaft_margin) + xExtra;
	// vector lo = stt7_plat.absmin;
	lo = E (G->stt7_plat)->absmin;
	// vector hi = stt7_plat.absmax;
	hi = E (G->stt7_plat)->absmax;
	// float zlo = stt7_plat.pos2_z + stt7_plat.mins_z;
	zlo = E (G->stt7_plat)->pos2.z + E (G->stt7_plat)->mins.z;
	// return stt7_plat.absmin_z > zlo + 2 && m.absmin_x < hi_x + g && m.absmax_x > lo_x - g && m.absmin_y < hi_y + g &&
	t5 = zlo + 2.0f;
	t4 = E (G->stt7_plat)->absmin.z > t5;
	if (QI (t4))
	{
		t5 = E (m)->absmin.x < (hi.x + g_);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = E (m)->absmax.x > (lo.x - g_);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = E (m)->absmin.y < (hi.y + g_);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		// m.absmax_y > lo_y - g && m.absmin_z < stt7_plat.absmin_z - 2 && m.absmax_z > zlo;
		t5 = E (m)->absmax.y > (lo.y - g_);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = E (m)->absmin.z < (E (G->stt7_plat)->absmin.z - 2.0f);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = E (m)->absmax.z > zlo;
	}
	return t4 && t5;
}

// vr_stealth_test7.qc:68
float VR_STT7_InLive (Ent m)
{
	const FnFrame frame (fnum::VR_STT7_InLive);
	// return VR_STT7_InLiveBy(m, 0);
	return qc::VR_STT7_InLiveBy (m, 0.0f);
}

// vr_stealth_test7.qc:74
glm::vec3 VR_STT7_Spot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Spot);
	float len;
	// float len = VR_STT2_ClearWay(stt7_mid, '0 0 0', 400);
	len = qc::VR_STT2_ClearWay (G->stt7_mid, glm::vec3 (0.0f, 0.0f, 0.0f), 400.0f);
	// return stt7_mid + stt2_dir * min(len - 32, 260);
	return G->stt7_mid + (G->stt2_dir * qbi::min_ (len - 32.0f, 260.0f));
}

// vr_stealth_test7.qc:81
glm::vec3 VR_STT7_TopSpot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_TopSpot);
	float d, a, t0;
	glm::vec3 c, at;
	// vector c = (stt7_plat.absmin + stt7_plat.absmax) * 0.5;
	c = (E (G->stt7_plat)->absmin + E (G->stt7_plat)->absmax) * 0.5f;
	// for(float d = 40; d <= 160; d = d + 40)
	d = 40.0f;
	for (;;)
	{
		frame.loop ();
		if (!(d <= 160.0f))
			break;
		// for(float a = 0; a < 360; a = a + 45)
		a = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(a < 360.0f))
				break;
			// makevectors('0 1 0' * a);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			// vector at = c + v_forward * (fabs(v_forward_x) * stt7_plat.size_x * 0.5 + fabs(v_forward_y) * stt7_plat.size_y * 0.5 + d);
			t0 = (qbi::fabs (G->v_forward.x) * E (G->stt7_plat)->size.x) * 0.5f;
			at = c + (G->v_forward * ((t0 + ((qbi::fabs (G->v_forward.y) * E (G->stt7_plat)->size.y) * 0.5f)) + d));
			// at_z = stt7_plat.pos1_z + stt7_plat.maxs_z + 40;
			at.z = (E (G->stt7_plat)->pos1.z + E (G->stt7_plat)->maxs.z) + 40.0f;
			// traceline(at, at - '0 0 60', TRUE, world);
			bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 60.0f), G->TRUE_, G->world);
			// at_z = trace_endpos_z + 25;
			at.z = G->trace_endpos.z + 25.0f;
			// if(trace_fraction < 1 && !trace_startsolid && VR_STT2_Room(at))
			t0 = (G->trace_fraction < 1.0f) && (!G->trace_startsolid);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_STT2_Room (at);
			}
			if (t0 && F (OFS_RETURN))
			{
				// return at;
				return at;
			}
			// }
			a = a + 45.0f;
		}
		// }
		d = d + 40.0f;
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test7.qc:102
void VR_STT7_Release ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Release);
	// stt7_held = FALSE;
	G->stt7_held = G->cVR_OffHand;
	// if(stt7_plat.state == STATE_TOP)
	if (E (G->stt7_plat)->state == G->cVR_OffHand)
	{
		// stt7_plat.think = plat_go_down;
		G->stt7_plat.set (&qfields::think, G->plat_go_down);
		// stt7_plat.nextthink = stt7_plat.ltime + 0.05;
		G->stt7_plat.set (&qfields::nextthink, E (G->stt7_plat)->ltime + 0.0500000007f);
	}
	// };
}

// vr_stealth_test7.qc:113
Ent VR_STT7_Shaft (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Shaft);
	int e;
	// for(entity e = find(world, classname, "plat"); e; e = find(e, classname, "plat"))
	e = bi::find (G->world, fld::classname, qstr::plat).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(fabs(e.pos1_z - e.pos2_z) > e.size_z + 18)
		if (qbi::fabs (E (e)->pos1.z - E (e)->pos2.z) > (E (e)->size.z + 18.0f))
		{
			// if(n == 0) { return e; }
			if (n == 0.0f)
			{
				return Ent (e);
			}
			// n = n - 1;
			n = n - 1.0f;
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::plat).ofs ();
	}
	// return world;
	return G->world;
}

// vr_stealth_test7.qc:129
Ent VR_STT7_Bot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Bot);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0;
	int b;
	// for(entity b = VR_Player(); b; b = VR_NextPlayer(b))
	b = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		// if(!b.ishuman && (b.flags & FL_CLIENT) && b.health > 0) { return b; }
		t0 = !E (b)->ishuman;
		if (QI (t0))
		{
			t1 = (float)((int)E (b)->flags & (int)G->FL_CLIENT_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (b)->health > 0.0f;
		}
		if (t0 && t1)
		{
			return Ent (b);
		}
		// }
		b = bi::find (Ent (b), fld::classname, qstr::player).ofs ();
	}
	// return world;
	return G->world;
}

// vr_stealth_test7.qc:138
void VR_STT7_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Next);
	float t0;
	int t1;
	// if(stt7_case != 3)
	if (G->stt7_case != 3.0f)
	{
		// VR_STT2_Remove(stt7_m);
		qc::VR_STT2_Remove (G->stt7_m);
	}
	// stt7_m = world;
	G->stt7_m = G->world;
	// VR_STT7_Release();
	qc::VR_STT7_Release ();
	// stt2_p.flags = stt2_p.flags | FL_NOTARGET;
	G->stt2_p.set (&qfields::flags, (float)((int)E (G->stt2_p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// setorigin(stt2_p, stt2_phome);
	bi::setorigin (G->stt2_p, G->stt2_phome);
	// stt2_p.velocity = '0 0 0';
	G->stt2_p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// stt7_case = stt7_case + 1;
	G->stt7_case = G->stt7_case + 1.0f;
	// if(stt7_case > stt7_last && stt2_step == 133 && VR_STT7_Shaft(stt7_lift + 1) != world)
	t1 = QI (G->stt2_step == 133.0f);
	t0 = (G->stt7_case > G->stt7_last) && QF (t1);
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_STT7_Shaft (G->stt7_lift + 1.0f).ofs ();
		t1 = QI (I (OFS_RETURN) != G->world.ofs ());
	}
	if (t0 && QF (t1))
	{
		// stt7_lift = stt7_lift + 1;
		G->stt7_lift = G->stt7_lift + 1.0f;
		// stt7_case = 4;
		G->stt7_case = 4.0f;
	}
	// if(stt7_case > stt7_last)
	if (G->stt7_case > G->stt7_last)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// VR_STT2_End();
		qc::VR_STT2_End ();
		// return;
		return;
	}
	// VR_STT7_Stage(0);
	qc::VR_STT7_Stage (0.0f);
	// };
}

// vr_stealth_test7.qc:164
void VR_STT7_Fail (game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Fail);
	// VR_Test_Check(FALSE, sprintf("%s_%s", VR_STT7_Name(), xWhy));
	I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
	bi::sprintf (qstr::s_s, F (OFS_RETURN), xWhy);
	qc::VR_Test_Check (G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))));
	// VR_STT7_Next();
	qc::VR_STT7_Next ();
	// };
}

// vr_stealth_test7.qc:170
void VR_STT7_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Frame);
	float t, d6, t0;
	int t1 = I (77523); // (read before written on a path: the VM's slot)
	int p, os, e;
	glm::vec3 c, spot, at, far_, from, d, v0;
	// entity p = stt2_p;
	p = G->stt2_p.ofs ();
	// float t = time - stt7_t0;
	t = G->time - G->stt7_t0;
	// entity os = self;
	os = G->self.ofs ();
	// if(stt7_plat != world)
	if (G->stt7_plat != G->world)
	{
		// if(stt7_held && stt7_plat.state == STATE_TOP)
		t0 = G->stt7_held != 0.0f;
		if (QI (t0))
		{
			t0 = E (G->stt7_plat)->state == G->cVR_OffHand;
		}
		if (G->stt7_held && t0)
		{
			// stt7_plat.nextthink = stt7_plat.ltime + 999;
			t1 = QCPP_ADDRESS (G->stt7_plat, fld::nextthink, 174105);
			QCPP_STOREP (t1, QI (E (G->stt7_plat)->ltime + 999.0f));
		}
		// if(stt7_prev == STATE_DOWN && stt7_plat.state == STATE_UP)
		t0 = G->stt7_prev == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (QI (t0))
		{
			t1 = QI (E (G->stt7_plat)->state == G->VR_ATT_DAGGER_);
		}
		if (t0 && QF (t1))
		{
			// stt7_bounces = stt7_bounces + 1;
			G->stt7_bounces = G->stt7_bounces + 1.0f;
		}
		// stt7_prev = stt7_plat.state;
		G->stt7_prev = E (G->stt7_plat)->state;
		// if(stt7_case == 3 && !VR_STT7_InLive(stt7_m))
		t0 = G->stt7_case == 3.0f;
		if (QI (t0))
		{
			t1 = QI (!qc::VR_STT7_InLive (G->stt7_m));
		}
		if (t0 && QF (t1))
		{
			// stt7_out = TRUE;
			G->stt7_out = G->TRUE_;
		}
		// if(stt7_m != world && stt7_stage >= 2 && VR_STT7_InLive(stt7_m) && (stt7_case != 3 || stt7_out))
		t1 = QI (G->stt7_stage >= 2.0f);
		t0 = ((G->stt7_m != G->world) && QF (t1)) && qc::VR_STT7_InLive (G->stt7_m);
		if (QI (t0))
		{
			t1 = QI ((G->stt7_case != 3.0f) || G->stt7_out);
		}
		if (t0 && QF (t1))
		{
			// stt7_entered = stt7_entered + 1;
			G->stt7_entered = G->stt7_entered + 1.0f;
		}
		// if(stt7_stage == 0)
	}
	if (G->stt7_stage == 0.0f)
	{
		// stt7_plat = world;
		G->stt7_plat = G->world;
		// if(stt2_step == 133)
		if (G->stt2_step == 133.0f)
		{
			// stt7_plat = VR_STT7_Shaft(stt7_lift);
			G->stt7_plat = qc::VR_STT7_Shaft (G->stt7_lift);
		}
		// for(entity e = find(world, classname, "plat"); e && stt2_step != 133; e = find(e, classname, "plat"))
		e = bi::find (G->world, fld::classname, qstr::plat).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(QF (e) && (G->stt2_step != 133.0f)))
				break;
			// vector c = (e.absmin + e.absmax) * 0.5;
			c = (E (e)->absmin + E (e)->absmax) * 0.5f;
			// if(fabs(c_x - 792) < 64 && fabs(c_y - 512) < 64)
			t0 = qbi::fabs (c.x - 792.0f) < 64.0f;
			if (QI (t0))
			{
				t1 = QI (qbi::fabs (c.y - 512.0f) < 64.0f);
			}
			if (t0 && QF (t1))
			{
				// stt7_plat = e;
				G->stt7_plat = Ent (e);
			}
			// }
			e = bi::find (Ent (e), fld::classname, qstr::plat).ofs ();
		}
		// if(stt7_plat == world)
		if (G->stt7_plat == G->world)
		{
			// VR_STT7_Fail("no lift");
			qc::VR_STT7_Fail (qstr::no_lift);
			// return;
			return;
		}
		// if(stt7_plat.state != STATE_BOTTOM || stt7_plat.velocity != '0 0 0')
		t0 = E (G->stt7_plat)->state != G->TRUE_;
		if (!QI (t0))
		{
			t1 = QI (qvne (E (G->stt7_plat)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		if (t0 || QF (t1))
		{
			// if(t > 20) { VR_STT7_Fail("timed out: the lift never at its bottom"); }
			if (t > 20.0f)
			{
				qc::VR_STT7_Fail (qstr::timed_out_the_lift_never_at);
			}
			// return;
			return;
		}
		// stt7_mid = (stt7_plat.absmin + stt7_plat.absmax) * 0.5;
		G->stt7_mid = (E (G->stt7_plat)->absmin + E (G->stt7_plat)->absmax) * 0.5f;
		// stt7_mid_z = stt7_plat.pos2_z + stt7_plat.mins_z + 26; // (the floor below: a grunt's origin there)
		G->stt7_mid.z = (E (G->stt7_plat)->pos2.z + E (G->stt7_plat)->mins.z) + 26.0f;
		// self = stt7_plat;
		G->self = G->stt7_plat;
		// plat_go_up();
		qc::plat_go_up (game::self ());
		// self = os;
		G->self = Ent (os);
		// stt7_held = TRUE;
		G->stt7_held = G->TRUE_;
		// stt7_bounces = 0;
		G->stt7_bounces = 0.0f;
		// stt7_entered = 0;
		G->stt7_entered = 0.0f;
		// stt7_prev = stt7_plat.state;
		G->stt7_prev = E (G->stt7_plat)->state;
		// VR_STT7_Stage(1);
		qc::VR_STT7_Stage (1.0f);
		// return;
		return;
	}
	// if(stt7_stage == 1)
	if (G->stt7_stage == 1.0f)
	{
		// if(stt7_plat.state != STATE_TOP)
		if (E (G->stt7_plat)->state != G->cVR_OffHand)
		{
			// if(t > 15) { VR_STT7_Fail("timed out: the lift never at its top"); }
			if (t > 15.0f)
			{
				qc::VR_STT7_Fail (qstr::timed_out_the_lift_never_at_2);
			}
			// return;
			return;
		}
		// vector spot = VR_STT7_Spot();
		spot = qc::VR_STT7_Spot ();
		// if(stt7_case == 3)
		if (G->stt7_case == 3.0f)
		{
			// stt7_m = VR_STT7_Bot();
			G->stt7_m = qc::VR_STT7_Bot ();
			// if(stt7_m == world)
			if (G->stt7_m == G->world)
			{
				// VR_STT7_Fail("no bot (the script: maxplayers 2; coop 1; impulse 100)");
				qc::VR_STT7_Fail (qstr::no_bot_the_script_maxplayers_2);
				// return;
				return;
			}
			// setorigin(p, stt2_phome);
			bi::setorigin (Ent (p), G->stt2_phome);
			// setorigin(stt7_m, stt7_mid);
			bi::setorigin (G->stt7_m, G->stt7_mid);
			// stt7_m.velocity = '0 0 0';
			G->stt7_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_STT7_BotGoal(stt7_m, 0, '0 0 0');
			qc::VR_STT7_BotGoal (G->stt7_m, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
			// stt7_m.takedamage = DAMAGE_NO;
			G->stt7_m.set (&qfields::takedamage, 0.0f);
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// VR_STT7_Stage(2);
			qc::VR_STT7_Stage (2.0f);
			// return;
			return;
		}
		// if(stt7_case == 4)
		if (G->stt7_case == 4.0f)
		{
			// stt7_m = VR_STT2_Spawn(stt7_mid, 0, 0);
			G->stt7_m = qc::VR_STT2_Spawn (G->stt7_mid, 0.0f, 0.0f);
			// setorigin(p, [(stt7_plat.absmin_x + stt7_plat.absmax_x) * 0.5, (stt7_plat.absmin_y + stt7_plat.absmax_y) * 0.5,
			t0 = (E (G->stt7_plat)->absmin.x + E (G->stt7_plat)->absmax.x) * 0.5f;
			t1 = QI ((E (G->stt7_plat)->absmin.y + E (G->stt7_plat)->absmax.y) * 0.5f);
			// stt7_plat.absmax_z + 25]);
			v0.x = t0;
			v0.y = QF (t1);
			v0.z = E (G->stt7_plat)->absmax.z + 25.0f;
			bi::setorigin (Ent (p), v0);
			// else if(stt7_case == 0)
		}
		else if (G->stt7_case == 0.0f)
		{
			// stt7_m = VR_STT2_Spawn(spot, vectoyaw(stt7_mid - spot), 0);
			G->stt7_m = qc::VR_STT2_Spawn (spot, bi::vectoyaw (G->stt7_mid - spot), 0.0f);
			// setorigin(p, [(stt7_plat.absmin_x + stt7_plat.absmax_x) * 0.5, (stt7_plat.absmin_y + stt7_plat.absmax_y) * 0.5,
			t0 = (E (G->stt7_plat)->absmin.x + E (G->stt7_plat)->absmax.x) * 0.5f;
			t1 = QI ((E (G->stt7_plat)->absmin.y + E (G->stt7_plat)->absmax.y) * 0.5f);
			// stt7_plat.absmax_z + 25]);
			v0.x = t0;
			v0.y = QF (t1);
			v0.z = E (G->stt7_plat)->absmax.z + 25.0f;
			bi::setorigin (Ent (p), v0);
			// else
			// vector at = stt7_mid;
		}
		else
		{
			at = G->stt7_mid;
			// if(stt7_case == 2)
			if (G->stt7_case == 2.0f)
			{
				// at = VR_STT7_TopSpot();
				at = qc::VR_STT7_TopSpot ();
				// if(at == '0 0 0')
				if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
				{
					// VR_STT7_Fail("no place at the top");
					qc::VR_STT7_Fail (qstr::no_place_at_the_top);
					// return;
					return;
				}
				// setorigin(p, at);
			}
			bi::setorigin (Ent (p), at);
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// stt7_m = VR_STT2_Spawn(spot, vectoyaw(stt7_mid - spot), 5);
			G->stt7_m = qc::VR_STT2_Spawn (spot, bi::vectoyaw (G->stt7_mid - spot), 5.0f);
			// p.velocity = '0 0 0';
		}
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(stt7_m == world)
		if (G->stt7_m == G->world)
		{
			// VR_STT7_Fail("no monster");
			qc::VR_STT7_Fail (qstr::no_monster);
			// return;
			return;
		}
		// VR_STT7_Stage(5);
		qc::VR_STT7_Stage (5.0f);
		// return;
		return;
	}
	// if(stt7_stage == 5)
	if (G->stt7_stage == 5.0f)
	{
		// if(t < 0.6)
		if (t < 0.600000024f)
		{
			// return;
			return;
		}
		// if(stt7_case == 4)
		if (G->stt7_case == 4.0f)
		{
			// VR_STT2_Calm(stt7_m, stt7_m.angles_y);
			qc::VR_STT2_Calm (G->stt7_m, E (G->stt7_m)->angles.y);
			// VR_Stealth_Alert(stt7_m, stt7_mid, STL_N_PROP, 1, FALSE);
			qc::VR_Stealth_Alert (G->stt7_m, G->stt7_mid, G->VR_ATT_DAGGER_, 1.0f, G->cVR_OffHand);
			// else if(stt7_case == 0)
		}
		else if (G->stt7_case == 0.0f)
		{
			// VR_STT2_Calm(stt7_m, stt7_m.angles_y);
			qc::VR_STT2_Calm (G->stt7_m, E (G->stt7_m)->angles.y);
			// vector far = stt7_mid + normalize(stt7_mid - stt7_m.origin) * 40;
			v0 = qbi::normalize (G->stt7_mid - E (G->stt7_m)->origin) * 40.0f;
			far_ = G->stt7_mid + v0;
			// far_z = stt7_mid_z;
			far_.z = G->stt7_mid.z;
			// VR_Stealth_Alert(stt7_m, far, STL_N_PROP, 1, FALSE);
			qc::VR_Stealth_Alert (G->stt7_m, far_, G->VR_ATT_DAGGER_, 1.0f, G->cVR_OffHand);
			// bprint(sprintf("shafttest:   investigate: the noise at %v, its walk to %v\n", far, navshaftclear(stt7_m, far)));
			bi::bprint (bi::sprintf (qstr::shafttest_investigate_the_noise_at_v, far_, bi::navshaftclear (G->stt7_m, far_)));
			// else
			// stt7_m.health = 500;
		}
		else
		{
			G->stt7_m.set (&qfields::health, 500.0f);
			// VR_Stealth_Spot(stt7_m, p);
			qc::VR_Stealth_Spot (G->stt7_m, Ent (p));
			// bprint(sprintf("shafttest:   %s: the monster after %s (his flags %g)\n", VR_STT7_Name(), stt7_m.enemy.classname, p.flags));
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			bi::bprint (bi::sprintf (qstr::shafttest_s_the_monster_after_s,
			                         F (OFS_RETURN),
			                         E (E (G->stt7_m)->enemy)->classname.bits (),
			                         E (p)->flags));
			// stt7_entered = 0;
		}
		G->stt7_entered = 0.0f;
		// VR_STT7_Stage(2);
		qc::VR_STT7_Stage (2.0f);
		// return;
		return;
	}
	// if(stt7_stage == 2)
	if (G->stt7_stage == 2.0f)
	{
		// if(floor(t * 72) % 144 == 0)
		t0 = qc::mod (qbi::floor (t * 72.0f), 144.0f) == 0.0f;
		if (QI (t0))
		{
			// bprint(sprintf("shafttest:   %s %.0f s: the monster at %v (state %g, phase %g), the shaft at %v\n", VR_STT7_Name(),
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			// t, stt7_m.origin, stt7_m.stl_state, stt7_m.stl_phase, stt7_mid));
			bi::bprint (bi::sprintf (qstr::shafttest_s_0f_s_the_monster,
			                         F (OFS_RETURN),
			                         t,
			                         E (G->stt7_m)->origin,
			                         E (G->stt7_m)->stl_state,
			                         E (G->stt7_m)->stl_phase,
			                         G->stt7_mid));
		}
		// if(stt7_case == 3)
		if (G->stt7_case == 3.0f)
		{
			// if(VR_STT7_InLive(stt7_m))
			t0 = qc::VR_STT7_InLive (G->stt7_m) != 0.0f;
			if (QI (t0))
			{
				// if(t > 8) { VR_STT7_Fail("timed out: the bot still in the shaft"); }
				if (t > 8.0f)
				{
					qc::VR_STT7_Fail (qstr::timed_out_the_bot_still_in);
				}
				// return;
				return;
			}
			// VR_Test_Check(TRUE, sprintf("%s_%s", VR_STT7_Name(), sprintf("walked out (%.1f s)", t)));
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::walked_out_1f_s, t);
			bi::sprintf (qstr::s_s, t0, F (OFS_RETURN));
			qc::VR_Test_Check (G->TRUE_, game::Str (QI (F (OFS_RETURN))));
			// vector from = VR_STT7_Spot();
			from = qc::VR_STT7_Spot ();
			// setorigin(stt7_m, from);
			bi::setorigin (G->stt7_m, from);
			// stt7_m.velocity = '0 0 0';
			G->stt7_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// stt7_wait = vlen([from_x - stt7_mid_x, from_y - stt7_mid_y]);
			v0.x = from.x - G->stt7_mid.x;
			v0.y = from.y - G->stt7_mid.y;
			v0.z = 0.0f;
			G->stt7_wait = qbi::vlen (v0);
			// VR_STT7_BotGoal(stt7_m, 1, stt7_mid);
			qc::VR_STT7_BotGoal (G->stt7_m, 1.0f, G->stt7_mid);
			// stt7_entered = 0;
			G->stt7_entered = 0.0f;
			// stt7_out = !VR_STT7_InLive(stt7_m);
			G->stt7_out = !qc::VR_STT7_InLive (G->stt7_m);
			// bprint(sprintf("shafttest:   bot: its goal under the lift, from %v (in the margin: %g)\n", from, !stt7_out));
			bi::bprint (bi::sprintf (qstr::shafttest_bot_its_goal_under_the, from, float (!G->stt7_out)));
			// stt7_t0 = time;
			G->stt7_t0 = G->time;
			// stt7_stage = 6;
			G->stt7_stage = 6.0f;
			// return;
			return;
		}
		// if(stt7_case == 4)
		if (G->stt7_case == 4.0f)
		{
			// if(t < 3) { return; }
			if (t < 3.0f)
			{
				return;
			}
			// VR_Test_Check(!VR_STT7_InLiveBy(stt7_m, 0 - cvar_hget(cvarh_vr_shaft_margin)), sprintf("%s_%s", VR_STT7_Name(),
			t0 = 0.0f - qbi::cvar_hget (G->cvarh_vr_shaft_margin);
			t0 = !qc::VR_STT7_InLiveBy (G->stt7_m, t0);
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			// sprintf("out from under the lift (%v; the lift %v - %v)", stt7_m.origin, stt7_plat.absmin, stt7_plat.absmax)));
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::out_from_under_the_lift_v,
			             E (G->stt7_m)->origin,
			             E (G->stt7_plat)->absmin,
			             E (G->stt7_plat)->absmax);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// else if(stt7_case == 0)
		}
		else if (G->stt7_case == 0.0f)
		{
			// if(stt7_m.stl_state == STL_ALERT && stt7_m.stl_phase == STL_SEARCH) { stt7_wait = stt7_wait + 1; }
			t0 = E (G->stt7_m)->stl_state == G->TRUE_;
			if (QI (t0))
			{
				t1 = QI (E (G->stt7_m)->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			if (t0 && QF (t1))
			{
				G->stt7_wait = G->stt7_wait + 1.0f;
			}
			// if(stt7_wait < 144 && t < 25) { return; }
			if ((G->stt7_wait < 144.0f) && (t < 25.0f))
			{
				return;
			}
			// VR_Test_Check(t < 25, sprintf("%s_%s", VR_STT7_Name(), sprintf("searched (%.1f s)", t)));
			t0 = t < 25.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::searched_1f_s, t);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!VR_STT7_InLive(stt7_m), sprintf("%s_%s", VR_STT7_Name(), sprintf("outside the shaft (in it %g frames)", stt7_entered)));
			t0 = !qc::VR_STT7_InLive (G->stt7_m);
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::outside_the_shaft_in_it_g, G->stt7_entered);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// else if(stt7_case == 1)
		}
		else
		{
			if (G->stt7_case == 1.0f)
			{
				// if(!VR_STT7_InLive(stt7_m))
				t0 = qc::VR_STT7_InLive (G->stt7_m);
				if (!QI (t0))
				{
					// if(t > 20) { VR_STT7_Fail("timed out: never went in after him"); }
					if (t > 20.0f)
					{
						qc::VR_STT7_Fail (qstr::timed_out_never_went_in_after);
					}
					// return;
					return;
				}
				// VR_Test_Check(TRUE, sprintf("%s_%s", VR_STT7_Name(), sprintf("went in after him (%.1f s)", t)));
				I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
				t0 = F (OFS_RETURN);
				bi::sprintf (qstr::went_in_after_him_1f_s, t);
				bi::sprintf (qstr::s_s, t0, F (OFS_RETURN));
				qc::VR_Test_Check (G->TRUE_, game::Str (QI (F (OFS_RETURN))));
				// p.flags = p.flags | FL_NOTARGET;
				Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
				// setorigin(p, stt2_phome);
				bi::setorigin (Ent (p), G->stt2_phome);
				// p.velocity = '0 0 0';
				Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				// VR_STT7_Stage(3);
				qc::VR_STT7_Stage (3.0f);
				// return;
				return;
			}
			// vector d = stt7_m.origin - stt7_mid;
			d = E (G->stt7_m)->origin - G->stt7_mid;
			// d_z = 0;
			d.z = 0.0f;
			// if(vlen(d) < 160 && stt7_m.flags & FL_ONGROUND) { stt7_wait = stt7_wait + 1; }
			t0 = qbi::vlen (d) < 160.0f;
			if (QI (t0))
			{
				t1 = QI ((float)((int)E (G->stt7_m)->flags & (int)G->FL_ONGROUND_));
			}
			if (t0 && QF (t1))
			{
				G->stt7_wait = G->stt7_wait + 1.0f;
			}
			// if(stt7_wait < 72 && t < 20) { return; }
			if ((G->stt7_wait < 72.0f) && (t < 20.0f))
			{
				return;
			}
			// VR_Test_Check(t < 20, sprintf("%s_%s", VR_STT7_Name(), sprintf("waited by the shaft (%.1f s)", t)));
			t0 = t < 20.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::waited_by_the_shaft_1f_s, t);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(stt7_entered == 0, sprintf("%s_%s", VR_STT7_Name(), sprintf("never in the raised lift's shaft (%g frames)", stt7_entered)));
			t0 = G->stt7_entered == 0.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::never_in_the_raised_lift_s, G->stt7_entered);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT7_Release();
		}
		qc::VR_STT7_Release ();
		// VR_STT7_Stage(4);
		qc::VR_STT7_Stage (4.0f);
		// return;
		return;
	}
	// if(stt7_stage == 6)
	if (G->stt7_stage == 6.0f)
	{
		// if(t < 2.5)
		if (t < 2.5f)
		{
			// return;
			return;
		}
		// float d6 = vlen([stt7_m.origin_x - stt7_mid_x, stt7_m.origin_y - stt7_mid_y]);
		v0.x = E (G->stt7_m)->origin.x - G->stt7_mid.x;
		v0.y = E (G->stt7_m)->origin.y - G->stt7_mid.y;
		v0.z = 0.0f;
		d6 = qbi::vlen (v0);
		// VR_Test_Check(VR_STT7_InLiveBy(stt7_m, 64), sprintf("%s_%s", VR_STT7_Name(), sprintf("waits by the shaft's edge (%.0f units from its middle, from %.0f)", d6, st
		t0 = qc::VR_STT7_InLiveBy (G->stt7_m, 64.0f);
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t1 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::waits_by_the_shaft_s_edge, d6, G->stt7_wait);
		bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(stt7_entered == 0, sprintf("%s_%s", VR_STT7_Name(), sprintf("never in the raised lift's shaft (%g frames)", stt7_entered)));
		t0 = G->stt7_entered == 0.0f;
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t1 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::never_in_the_raised_lift_s, G->stt7_entered);
		bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_STT7_Release();
		qc::VR_STT7_Release ();
		// VR_STT7_BotGoal(stt7_m, 1, stt7_mid); // (its goal again: FrikBot's 5 s search time)
		qc::VR_STT7_BotGoal (G->stt7_m, 1.0f, G->stt7_mid);
		// VR_STT7_Stage(4);
		qc::VR_STT7_Stage (4.0f);
		// return;
		return;
	}
	// if(stt7_stage == 3)
	if (G->stt7_stage == 3.0f)
	{
		// if(VR_STT7_InLive(stt7_m))
		t0 = qc::VR_STT7_InLive (G->stt7_m) != 0.0f;
		if (QI (t0))
		{
			// if(t > 15) { VR_STT7_Fail("timed out: still in the shaft"); }
			if (t > 15.0f)
			{
				qc::VR_STT7_Fail (qstr::timed_out_still_in_the_shaft);
			}
			// return;
			return;
		}
		// VR_Test_Check(TRUE, sprintf("%s_%s", VR_STT7_Name(), sprintf("walked out (%.1f s)", t)));
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::walked_out_1f_s, t);
		bi::sprintf (qstr::s_s, t0, F (OFS_RETURN));
		qc::VR_Test_Check (G->TRUE_, game::Str (QI (F (OFS_RETURN))));
		// VR_STT7_Release();
		qc::VR_STT7_Release ();
		// VR_STT7_Stage(4);
		qc::VR_STT7_Stage (4.0f);
		// return;
		return;
	}
	// if(stt7_stage == 4)
	if (G->stt7_stage == 4.0f)
	{
		// if(stt7_case == 3)
		if (G->stt7_case == 3.0f)
		{
			// VR_STT7_BotGoal(stt7_m, 2, stt7_mid); // (its goal kept on while the lift comes down and it walks on)
			qc::VR_STT7_BotGoal (G->stt7_m, 2.0f, G->stt7_mid);
			// if(floor(t * 72) % 144 == 0)
			t0 = qc::mod (qbi::floor (t * 72.0f), 144.0f) == 0.0f;
			if (QI (t0))
			{
				// stt7_plat.state));
				bi::bprint (bi::sprintf (qstr::shafttest_bot_0f_s_at_v,
				                         t,
				                         E (G->stt7_m)->origin,
				                         E (G->stt7_m)->velocity,
				                         E (G->stt7_plat)->state));
			}
			// if(stt7_wait == 0)
		}
		if (G->stt7_wait == 0.0f)
		{
			// if(stt7_plat.state != STATE_BOTTOM)
			if (E (G->stt7_plat)->state != G->TRUE_)
			{
				// if(t > 20) { VR_STT7_Fail(sprintf("timed out: never at its bottom (%g bounces)", stt7_bounces)); }
				if (t > 20.0f)
				{
					qc::VR_STT7_Fail (
					    game::Str (QI (bi::sprintf (qstr::timed_out_never_at_its_bottom, G->stt7_bounces).bits ())));
				}
				// return;
				return;
			}
			// stt7_wait = 1;
			G->stt7_wait = 1.0f;
			// VR_Test_Check(stt7_bounces == 0, sprintf("%s_%s", VR_STT7_Name(), sprintf("down with no bounce (%g, %.1f s)", stt7_bounces, t)));
			t0 = G->stt7_bounces == 0.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::down_with_no_bounce_g_1f, G->stt7_bounces, t);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// if(stt7_case < 2 || stt7_case == 4)
			if ((G->stt7_case < 2.0f) || (G->stt7_case == 4.0f))
			{
				// VR_STT7_Next();
				qc::VR_STT7_Next ();
			}
			// return;
			return;
		}
		// if(stt7_m.absmin_z < stt7_plat.pos1_z + stt7_plat.maxs_z - 4)
		if (E (G->stt7_m)->absmin.z < ((E (G->stt7_plat)->pos1.z + E (G->stt7_plat)->maxs.z) - 4.0f))
		{
			// if(t > 40) { VR_STT7_Fail(sprintf("timed out: never rode up (%g bounces)", stt7_bounces)); }
			if (t > 40.0f)
			{
				qc::VR_STT7_Fail (game::Str (QI (bi::sprintf (qstr::timed_out_never_rode_up_g, G->stt7_bounces).bits ())));
			}
			// return;
			return;
		}
		// VR_Test_Check(stt7_bounces == 0, sprintf("%s_%s", VR_STT7_Name(), sprintf("rode up (%.1f s, %g bounces, in the raised shaft %g frames)", t, stt7_bounces,
		t0 = G->stt7_bounces == 0.0f;
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		// stt7_entered)));
		t1 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::rode_up_1f_s_g_bounces, t, G->stt7_bounces, G->stt7_entered);
		bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_STT7_Next();
		qc::VR_STT7_Next ();
		// return;
		return;
	}
	// };
}

// vr_stealth_test7.qc:473
void VR_STT7_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Start);
	// stt7_case = 0;
	G->stt7_case = 0.0f;
	// stt7_last = 2;
	G->stt7_last = 2.0f;
	// stt7_lift = 0;
	G->stt7_lift = 0.0f;
	// if(stt2_step == 134)
	if (G->stt2_step == 134.0f)
	{
		// stt7_case = stt7_last = 3;
		G->stt7_last = 3.0f;
		G->stt7_case = 3.0f;
	}
	// if(stt2_step == 133)
	if (G->stt2_step == 133.0f)
	{
		// stt7_case = stt7_last = 4; // (e2m4: a grunt under each lift; e1m1's cases need e1m1's room)
		G->stt7_last = 4.0f;
		G->stt7_case = 4.0f;
	}
	// stt7_plat = world;
	G->stt7_plat = G->world;
	// stt7_m = world;
	G->stt7_m = G->world;
	// VR_Test_BeginFlags("shafttest", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::shafttest, G->TRUE_);
	// VR_STT7_Stage(0);
	qc::VR_STT7_Stage (0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT7_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
}
void VR_STT7_Stage ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT7_Stage (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT7_InLiveBy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT7_InLiveBy (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_STT7_InLive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT7_InLive (Ent (I (OFS_PARM0)));
}
void VR_STT7_Spot ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT7_Spot ();
	QSETV (OFS_RETURN, r);
}
void VR_STT7_TopSpot ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT7_TopSpot ();
	QSETV (OFS_RETURN, r);
}
void VR_STT7_Release ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT7_Release ();
	QCPP_DONEG ();
}
void VR_STT7_Shaft ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_STT7_Shaft (F (OFS_PARM0)).ofs ();
}
void VR_STT7_Bot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_STT7_Bot ().ofs ();
}
void VR_STT7_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT7_Next ();
	QCPP_DONEG ();
}
void VR_STT7_Fail ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT7_Fail (game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_STT7_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT7_Frame ();
	QCPP_DONEG ();
}
void VR_STT7_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT7_Start ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
