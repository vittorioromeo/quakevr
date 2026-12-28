// vr_stealth_test7.cpp -- the game code of QuakeC's vr_stealth_test7.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int nextthink = 46;
constexpr int classname = 28;
} // namespace fld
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
constexpr int plat_go_down = 2462;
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
	if (G->stt7_case == 0.0f)
	{
		return qstr::investigate;
	}
	if (G->stt7_case == 1.0f)
	{
		return qstr::fight;
	}
	if (G->stt7_case == 3.0f)
	{
		return qstr::bot;
	}
	if (G->stt7_case == 4.0f)
	{
		return bi::sprintf (qstr::under_g, G->stt7_lift);
	}
	if (G->stt2_step == 133.0f)
	{
		return bi::sprintf (qstr::ride_g, G->stt7_lift);
	}
	return qstr::ride;
}

// vr_stealth_test7.qc:50
void VR_STT7_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Stage);
	G->stt7_stage = xStage;
	G->stt7_t0 = G->time;
	G->stt7_wait = 0.0f;
}

// vr_stealth_test7.qc:58
float VR_STT7_InLiveBy (Ent m, float xExtra)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_InLiveBy);
	float g_ = qbi::cvar_hget (G->cvarh_vr_shaft_margin) + xExtra;
	glm::vec3 lo = E (G->stt7_plat)->absmin;
	glm::vec3 hi = E (G->stt7_plat)->absmax;
	float zlo = E (G->stt7_plat)->pos2.z + E (G->stt7_plat)->mins.z;
	return (E (G->stt7_plat)->absmin.z > (zlo + 2.0f)) && (E (m)->absmin.x < (hi.x + g_)) &&
	       (E (m)->absmax.x > (lo.x - g_)) && (E (m)->absmin.y < (hi.y + g_)) && (E (m)->absmax.y > (lo.y - g_)) &&
	       (E (m)->absmin.z < (E (G->stt7_plat)->absmin.z - 2.0f)) && (E (m)->absmax.z > zlo);
}

// vr_stealth_test7.qc:68
float VR_STT7_InLive (Ent m)
{
	const FnFrame frame (fnum::VR_STT7_InLive);
	return qc::VR_STT7_InLiveBy (m, 0.0f);
}

// vr_stealth_test7.qc:74
glm::vec3 VR_STT7_Spot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Spot);
	float len = qc::VR_STT2_ClearWay (G->stt7_mid, glm::vec3 (0.0f, 0.0f, 0.0f), 400.0f);
	return G->stt7_mid + (G->stt2_dir * qbi::min_ (len - 32.0f, 260.0f));
}

// vr_stealth_test7.qc:81
glm::vec3 VR_STT7_TopSpot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_TopSpot);
	float t90;
	glm::vec3 c = (E (G->stt7_plat)->absmin + E (G->stt7_plat)->absmax) * 0.5f;
	float d = 40.0f;
	while (frame.turn () && (d <= 160.0f))
	{
		float a = 0.0f;
		while (frame.turn () && (a < 360.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			float t0 = (qbi::fabs (G->v_forward.x) * E (G->stt7_plat)->size.x) * 0.5f;
			glm::vec3 at = c +
			               (G->v_forward * ((t0 + ((qbi::fabs (G->v_forward.y) * E (G->stt7_plat)->size.y) * 0.5f)) + d));
			at.z = (E (G->stt7_plat)->pos1.z + E (G->stt7_plat)->maxs.z) + 40.0f;
			bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 60.0f), 1.0f, G->world);
			at.z = G->trace_endpos.z + 25.0f;
			t0 = (G->trace_fraction < 1.0f) && (!G->trace_startsolid);
			if (QI (t0))
			{
				t90 = qc::VR_STT2_Room (at);
			}
			if (t0 && t90)
			{
				return at;
			}
			a = a + 45.0f;
		}
		d = d + 40.0f;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test7.qc:102
void VR_STT7_Release ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Release);
	G->stt7_held = 0.0f;
	if (E (G->stt7_plat)->state == qk::STATE_TOP)
	{
		G->stt7_plat.set (&qfields::think, game::Fn (fnum::plat_go_down));
		G->stt7_plat.set (&qfields::nextthink, E (G->stt7_plat)->ltime + 0.0500000007f);
	}
}

// vr_stealth_test7.qc:113
Ent VR_STT7_Shaft (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Shaft);
	int e = bi::find (G->world, fld::classname, qstr::plat).ofs ();
	while (frame.turn () && e)
	{
		if (qbi::fabs (E (e)->pos1.z - E (e)->pos2.z) > (E (e)->size.z + 18.0f))
		{
			if (n == 0.0f)
			{
				return Ent (e);
			}
			n = n - 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::plat).ofs ();
	}
	return G->world;
}

// vr_stealth_test7.qc:129
Ent VR_STT7_Bot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Bot);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	int b = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && b)
	{
		float t0 = !E (b)->ishuman;
		if (QI (t0))
		{
			t1 = (float)((int)E (b)->flags & (int)qk::FL_CLIENT);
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
		b = bi::find (Ent (b), fld::classname, qstr::player).ofs ();
	}
	return G->world;
}

// vr_stealth_test7.qc:138
void VR_STT7_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Next);
	if (G->stt7_case != 3.0f)
	{
		qc::VR_STT2_Remove (G->stt7_m);
	}
	G->stt7_m = G->world;
	qc::VR_STT7_Release ();
	G->stt2_p.set (&qfields::flags, (float)((int)E (G->stt2_p)->flags | (int)qk::FL_NOTARGET));
	bi::setorigin (G->stt2_p, G->stt2_phome);
	G->stt2_p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->stt7_case = G->stt7_case + 1.0f;
	int t1 = QI (G->stt2_step == 133.0f);
	float t0 = (G->stt7_case > G->stt7_last) && QF (t1);
	if (QI (t0))
	{
		int t90 = qc::VR_STT7_Shaft (G->stt7_lift + 1.0f).ofs ();
		t1 = QI (t90 != G->world.ofs ());
	}
	if (t0 && QF (t1))
	{
		G->stt7_lift = G->stt7_lift + 1.0f;
		G->stt7_case = 4.0f;
	}
	if (G->stt7_case > G->stt7_last)
	{
		qc::VR_Test_Verdict ();
		qc::VR_STT2_End ();
		return;
	}
	qc::VR_STT7_Stage (0.0f);
}

// vr_stealth_test7.qc:164
void VR_STT7_Fail (game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Fail);
	I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
	bi::sprintf (qstr::s_s, F (OFS_RETURN), xWhy);
	qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
	qc::VR_STT7_Next ();
}

// vr_stealth_test7.qc:170
void VR_STT7_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Frame);
	float t0;
	int t1 = I (77523); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	int p = G->stt2_p.ofs ();
	float t = G->time - G->stt7_t0;
	int os = G->self.ofs ();
	if (G->stt7_plat != G->world)
	{
		if (G->stt7_held && (E (G->stt7_plat)->state == qk::STATE_TOP))
		{
			QSETF (G->stt7_plat, fld::nextthink, 174105, E (G->stt7_plat)->ltime + 999.0f);
		}
		if ((G->stt7_prev == qk::STATE_DOWN) && (E (G->stt7_plat)->state == qk::STATE_UP))
		{
			G->stt7_bounces = G->stt7_bounces + 1.0f;
		}
		G->stt7_prev = E (G->stt7_plat)->state;
		if ((G->stt7_case == 3.0f) && !qc::VR_STT7_InLive (G->stt7_m))
		{
			G->stt7_out = 1.0f;
		}
		t1 = QI (G->stt7_stage >= 2.0f);
		t0 = ((G->stt7_m != G->world) && QF (t1)) && qc::VR_STT7_InLive (G->stt7_m);
		if (QI (t0))
		{
			t1 = QI ((G->stt7_case != 3.0f) || G->stt7_out);
		}
		if (t0 && QF (t1))
		{
			G->stt7_entered = G->stt7_entered + 1.0f;
		}
	}
	if (G->stt7_stage == 0.0f)
	{
		G->stt7_plat = G->world;
		if (G->stt2_step == 133.0f)
		{
			G->stt7_plat = qc::VR_STT7_Shaft (G->stt7_lift);
		}
		int e = bi::find (G->world, fld::classname, qstr::plat).ofs ();
		while (frame.turn () && QF (e) && (G->stt2_step != 133.0f))
		{
			glm::vec3 c = (E (e)->absmin + E (e)->absmax) * 0.5f;
			t0 = qbi::fabs (c.x - 792.0f) < 64.0f;
			if (QI (t0))
			{
				t1 = QI (qbi::fabs (c.y - 512.0f) < 64.0f);
			}
			if (t0 && QF (t1))
			{
				G->stt7_plat = Ent (e);
			}
			e = bi::find (Ent (e), fld::classname, qstr::plat).ofs ();
		}
		if (G->stt7_plat == G->world)
		{
			qc::VR_STT7_Fail (qstr::no_lift);
			return;
		}
		if ((E (G->stt7_plat)->state != qk::STATE_BOTTOM) ||
		    qvne (E (G->stt7_plat)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			if (t > 20.0f)
			{
				qc::VR_STT7_Fail (qstr::timed_out_the_lift_never_at);
			}
			return;
		}
		G->stt7_mid = (E (G->stt7_plat)->absmin + E (G->stt7_plat)->absmax) * 0.5f;
		// (the floor below: a grunt's origin there)
		G->stt7_mid.z = (E (G->stt7_plat)->pos2.z + E (G->stt7_plat)->mins.z) + 26.0f;
		G->self = G->stt7_plat;
		qc::plat_go_up (game::self ());
		G->self = Ent (os);
		G->stt7_held = 1.0f;
		G->stt7_bounces = 0.0f;
		G->stt7_entered = 0.0f;
		G->stt7_prev = E (G->stt7_plat)->state;
		qc::VR_STT7_Stage (1.0f);
		return;
	}
	if (G->stt7_stage == 1.0f)
	{
		if (E (G->stt7_plat)->state != qk::STATE_TOP)
		{
			if (t > 15.0f)
			{
				qc::VR_STT7_Fail (qstr::timed_out_the_lift_never_at_2);
			}
			return;
		}
		glm::vec3 spot = qc::VR_STT7_Spot ();
		if (G->stt7_case == 3.0f)
		{
			G->stt7_m = qc::VR_STT7_Bot ();
			if (G->stt7_m == G->world)
			{
				qc::VR_STT7_Fail (qstr::no_bot_the_script_maxplayers_2);
				return;
			}
			bi::setorigin (Ent (p), G->stt2_phome);
			bi::setorigin (G->stt7_m, G->stt7_mid);
			G->stt7_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			qc::VR_STT7_BotGoal (G->stt7_m, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->stt7_m.set (&qfields::takedamage, qk::DAMAGE_NO);
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
			qc::VR_STT7_Stage (2.0f);
			return;
		}
		if (G->stt7_case == 4.0f)
		{
			G->stt7_m = qc::VR_STT2_Spawn (G->stt7_mid, 0.0f, 0.0f);
			t0 = (E (G->stt7_plat)->absmin.x + E (G->stt7_plat)->absmax.x) * 0.5f;
			t1 = QI ((E (G->stt7_plat)->absmin.y + E (G->stt7_plat)->absmax.y) * 0.5f);
			v0.x = t0;
			v0.y = QF (t1);
			v0.z = E (G->stt7_plat)->absmax.z + 25.0f;
			bi::setorigin (Ent (p), v0);
		}
		else if (G->stt7_case == 0.0f)
		{
			G->stt7_m = qc::VR_STT2_Spawn (spot, bi::vectoyaw (G->stt7_mid - spot), 0.0f);
			t0 = (E (G->stt7_plat)->absmin.x + E (G->stt7_plat)->absmax.x) * 0.5f;
			t1 = QI ((E (G->stt7_plat)->absmin.y + E (G->stt7_plat)->absmax.y) * 0.5f);
			v0.x = t0;
			v0.y = QF (t1);
			v0.z = E (G->stt7_plat)->absmax.z + 25.0f;
			bi::setorigin (Ent (p), v0);
		}
		else
		{
			glm::vec3 at = G->stt7_mid;
			if (G->stt7_case == 2.0f)
			{
				at = qc::VR_STT7_TopSpot ();
				if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
				{
					qc::VR_STT7_Fail (qstr::no_place_at_the_top);
					return;
				}
			}
			bi::setorigin (Ent (p), at);
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			G->stt7_m = qc::VR_STT2_Spawn (spot, bi::vectoyaw (G->stt7_mid - spot), 5.0f);
		}
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->stt7_m == G->world)
		{
			qc::VR_STT7_Fail (qstr::no_monster);
			return;
		}
		qc::VR_STT7_Stage (5.0f);
		return;
	}
	if (G->stt7_stage == 5.0f)
	{
		if (t < 0.600000024f)
		{
			return;
		}
		if (G->stt7_case == 4.0f)
		{
			qc::VR_STT2_Calm (G->stt7_m, E (G->stt7_m)->angles.y);
			qc::VR_Stealth_Alert (G->stt7_m, G->stt7_mid, qk::STL_N_PROP, 1.0f, 0.0f);
		}
		else if (G->stt7_case == 0.0f)
		{
			qc::VR_STT2_Calm (G->stt7_m, E (G->stt7_m)->angles.y);
			glm::vec3 far_ = G->stt7_mid + (qbi::normalize (G->stt7_mid - E (G->stt7_m)->origin) * 40.0f);
			far_.z = G->stt7_mid.z;
			qc::VR_Stealth_Alert (G->stt7_m, far_, qk::STL_N_PROP, 1.0f, 0.0f);
			bi::bprint (bi::sprintf (qstr::shafttest_investigate_the_noise_at_v, far_, bi::navshaftclear (G->stt7_m, far_)));
		}
		else
		{
			G->stt7_m.set (&qfields::health, 500.0f);
			qc::VR_Stealth_Spot (G->stt7_m, Ent (p));
			int t90 = qc::VR_STT7_Name ().id ();
			bi::bprint (bi::sprintf (qstr::shafttest_s_the_monster_after_s,
			                         QF (t90),
			                         E (E (G->stt7_m)->enemy)->classname.bits (),
			                         E (p)->flags));
		}
		G->stt7_entered = 0.0f;
		qc::VR_STT7_Stage (2.0f);
		return;
	}
	if (G->stt7_stage == 2.0f)
	{
		if (qc::mod (qbi::floor (t * 72.0f), 144.0f) == 0.0f)
		{
			int t91 = qc::VR_STT7_Name ().id ();
			bi::bprint (bi::sprintf (qstr::shafttest_s_0f_s_the_monster,
			                         QF (t91),
			                         t,
			                         E (G->stt7_m)->origin,
			                         E (G->stt7_m)->stl_state,
			                         E (G->stt7_m)->stl_phase,
			                         G->stt7_mid));
		}
		if (G->stt7_case == 3.0f)
		{
			if (qc::VR_STT7_InLive (G->stt7_m) != 0.0f)
			{
				if (t > 8.0f)
				{
					qc::VR_STT7_Fail (qstr::timed_out_the_bot_still_in);
				}
				return;
			}
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::walked_out_1f_s, t);
			bi::sprintf (qstr::s_s, t0, F (OFS_RETURN));
			qc::VR_Test_Check (1.0f, game::Str (QI (F (OFS_RETURN))));
			glm::vec3 from = qc::VR_STT7_Spot ();
			bi::setorigin (G->stt7_m, from);
			G->stt7_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			v0.x = from.x - G->stt7_mid.x;
			v0.y = from.y - G->stt7_mid.y;
			v0.z = 0.0f;
			G->stt7_wait = qbi::vlen (v0);
			qc::VR_STT7_BotGoal (G->stt7_m, 1.0f, G->stt7_mid);
			G->stt7_entered = 0.0f;
			G->stt7_out = !qc::VR_STT7_InLive (G->stt7_m);
			bi::bprint (bi::sprintf (qstr::shafttest_bot_its_goal_under_the, from, float (!G->stt7_out)));
			G->stt7_t0 = G->time;
			G->stt7_stage = 6.0f;
			return;
		}
		if (G->stt7_case == 4.0f)
		{
			if (t < 3.0f)
			{
				return;
			}
			t0 = 0.0f - qbi::cvar_hget (G->cvarh_vr_shaft_margin);
			t0 = !qc::VR_STT7_InLiveBy (G->stt7_m, t0);
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::out_from_under_the_lift_v,
			             E (G->stt7_m)->origin,
			             E (G->stt7_plat)->absmin,
			             E (G->stt7_plat)->absmax);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		else if (G->stt7_case == 0.0f)
		{
			if ((E (G->stt7_m)->stl_state == qk::STL_ALERT) && (E (G->stt7_m)->stl_phase == qk::STL_SEARCH))
			{
				G->stt7_wait = G->stt7_wait + 1.0f;
			}
			if ((G->stt7_wait < 144.0f) && (t < 25.0f))
			{
				return;
			}
			t0 = t < 25.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::searched_1f_s, t);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = !qc::VR_STT7_InLive (G->stt7_m);
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::outside_the_shaft_in_it_g, G->stt7_entered);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		else
		{
			if (G->stt7_case == 1.0f)
			{
				if (!QI (qc::VR_STT7_InLive (G->stt7_m)))
				{
					if (t > 20.0f)
					{
						qc::VR_STT7_Fail (qstr::timed_out_never_went_in_after);
					}
					return;
				}
				I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
				t0 = F (OFS_RETURN);
				bi::sprintf (qstr::went_in_after_him_1f_s, t);
				bi::sprintf (qstr::s_s, t0, F (OFS_RETURN));
				qc::VR_Test_Check (1.0f, game::Str (QI (F (OFS_RETURN))));
				Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
				bi::setorigin (Ent (p), G->stt2_phome);
				Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				qc::VR_STT7_Stage (3.0f);
				return;
			}
			glm::vec3 d = E (G->stt7_m)->origin - G->stt7_mid;
			d.z = 0.0f;
			if ((qbi::vlen (d) < 160.0f) && (float)((int)E (G->stt7_m)->flags & (int)qk::FL_ONGROUND))
			{
				G->stt7_wait = G->stt7_wait + 1.0f;
			}
			if ((G->stt7_wait < 72.0f) && (t < 20.0f))
			{
				return;
			}
			t0 = t < 20.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::waited_by_the_shaft_1f_s, t);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = G->stt7_entered == 0.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::never_in_the_raised_lift_s, G->stt7_entered);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_STT7_Release ();
		qc::VR_STT7_Stage (4.0f);
		return;
	}
	if (G->stt7_stage == 6.0f)
	{
		if (t < 2.5f)
		{
			return;
		}
		v0.x = E (G->stt7_m)->origin.x - G->stt7_mid.x;
		v0.y = E (G->stt7_m)->origin.y - G->stt7_mid.y;
		v0.z = 0.0f;
		float d6 = qbi::vlen (v0);
		// VR_Test_Check(VR_STT7_InLiveBy(stt7_m, 64), sprintf("%s_%s", VR_STT7_Name(), sprintf("waits by the shaft's edge (%.0f units from its middle, from %.0f)", d6, st
		t0 = qc::VR_STT7_InLiveBy (G->stt7_m, 64.0f);
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t1 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::waits_by_the_shaft_s_edge, d6, G->stt7_wait);
		bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		t0 = G->stt7_entered == 0.0f;
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t1 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::never_in_the_raised_lift_s, G->stt7_entered);
		bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_STT7_Release ();
		// (its goal again: FrikBot's 5 s search time)
		qc::VR_STT7_BotGoal (G->stt7_m, 1.0f, G->stt7_mid);
		qc::VR_STT7_Stage (4.0f);
		return;
	}
	if (G->stt7_stage == 3.0f)
	{
		if (qc::VR_STT7_InLive (G->stt7_m) != 0.0f)
		{
			if (t > 15.0f)
			{
				qc::VR_STT7_Fail (qstr::timed_out_still_in_the_shaft);
			}
			return;
		}
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::walked_out_1f_s, t);
		bi::sprintf (qstr::s_s, t0, F (OFS_RETURN));
		qc::VR_Test_Check (1.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_STT7_Release ();
		qc::VR_STT7_Stage (4.0f);
		return;
	}
	if (G->stt7_stage == 4.0f)
	{
		if (G->stt7_case == 3.0f)
		{
			// (its goal kept on while the lift comes down and it walks on)
			qc::VR_STT7_BotGoal (G->stt7_m, 2.0f, G->stt7_mid);
			if (qc::mod (qbi::floor (t * 72.0f), 144.0f) == 0.0f)
			{
				bi::bprint (bi::sprintf (qstr::shafttest_bot_0f_s_at_v,
				                         t,
				                         E (G->stt7_m)->origin,
				                         E (G->stt7_m)->velocity,
				                         E (G->stt7_plat)->state));
			}
		}
		if (G->stt7_wait == 0.0f)
		{
			if (E (G->stt7_plat)->state != qk::STATE_BOTTOM)
			{
				if (t > 20.0f)
				{
					qc::VR_STT7_Fail (
					    game::Str (QI (bi::sprintf (qstr::timed_out_never_at_its_bottom, G->stt7_bounces).bits ())));
				}
				return;
			}
			G->stt7_wait = 1.0f;
			t0 = G->stt7_bounces == 0.0f;
			I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
			t1 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::down_with_no_bounce_g_1f, G->stt7_bounces, t);
			bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			if ((G->stt7_case < 2.0f) || (G->stt7_case == 4.0f))
			{
				qc::VR_STT7_Next ();
			}
			return;
		}
		if (E (G->stt7_m)->absmin.z < ((E (G->stt7_plat)->pos1.z + E (G->stt7_plat)->maxs.z) - 4.0f))
		{
			if (t > 40.0f)
			{
				qc::VR_STT7_Fail (game::Str (QI (bi::sprintf (qstr::timed_out_never_rode_up_g, G->stt7_bounces).bits ())));
			}
			return;
		}
		t0 = G->stt7_bounces == 0.0f;
		I (OFS_RETURN) = qc::VR_STT7_Name ().id ();
		t1 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::rode_up_1f_s_g_bounces, t, G->stt7_bounces, G->stt7_entered);
		bi::sprintf (qstr::s_s, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_STT7_Next ();
		return;
	}
}

// vr_stealth_test7.qc:473
void VR_STT7_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_Start);
	G->stt7_case = 0.0f;
	G->stt7_last = 2.0f;
	G->stt7_lift = 0.0f;
	if (G->stt2_step == 134.0f)
	{
		G->stt7_last = 3.0f;
		G->stt7_case = 3.0f;
	}
	if (G->stt2_step == 133.0f)
	{
		// (e2m4: a grunt under each lift; e1m1's cases need e1m1's room)
		G->stt7_last = 4.0f;
		G->stt7_case = 4.0f;
	}
	G->stt7_plat = G->world;
	G->stt7_m = G->world;
	qc::VR_Test_BeginFlags (qstr::shafttest, qk::VR_TEST_LOUD);
	qc::VR_STT7_Stage (0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
