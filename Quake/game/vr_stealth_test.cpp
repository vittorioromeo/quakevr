// vr_stealth_test.cpp -- the game code of QuakeC's vr_stealth_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_stealth.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_stealth_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT_Report = 2233;
constexpr int VR_STT_Reset = 2234;
constexpr int VR_STT_Stage = 2235;
constexpr int VR_STT_Next = 2236;
constexpr int VR_STT_FindWalled = 2237;
constexpr int VR_Stealth_TestFrame = 2238;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alert_after_2f_s_then_s {56355}; // "alert after %.2f s, then %s (meter %.2f)"
constexpr game::StrImm alert_g_off_g_off_dark {56380}; // "alert %g -> off: %g; off, dark, in front: hostile %g; on ..."
constexpr game::StrImm beam_in_its_face {56395}; // "beam_in_its_face"
constexpr game::StrImm beam_on_its_back {56392}; // "beam_on_its_back"
constexpr game::StrImm behind_the_wall_state_g_pvs {56361}; // "behind the wall: state %g (pvs %g); in the open (%.0f uni..."
constexpr game::StrImm body_seen {56377}; // "body_seen"
constexpr game::StrImm came_within_0f_of_the_point {56384}; // "came within %.0f of the point (%.0f away), searched until..."
constexpr game::StrImm crate_drop {56399}; // "crate_drop"
constexpr game::StrImm dark_in_front {56349}; // "dark_in_front"
constexpr game::StrImm enemy_s {56358}; // "enemy %s"
constexpr game::StrImm enemy_s_0f_units_apart {56365}; // "enemy %s, %.0f units apart"
constexpr game::StrImm enemy_s_meter_2f_state_g {56350}; // "enemy %s meter %.2f state %g"
constexpr game::StrImm enemy_s_state_g_looking_0f {56389}; // "enemy %s, state %g, looking %.0f from where it saw him last"
constexpr game::StrImm enemy_s_the_lens_s_glare {56396}; // "enemy %s (the lens's glare in the dark)"
constexpr game::StrImm eye_1f_stand_1f_vis_2f {56391}; // " eye %.1f stand %.1f vis %.2f move %.2f\n"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm grabbed_spotted_contact_off {56363}; // "grabbed: spotted (contact off)"
constexpr game::StrImm graze {56369}; // "graze"
constexpr game::StrImm half_lit_glimpse {56354}; // "half_lit_glimpse"
constexpr game::StrImm hostile {55958}; // "hostile"
constexpr game::StrImm hostile_after_2f_s {56352}; // "hostile after %.2f s"
constexpr game::StrImm investigate {56309}; // "investigate"
constexpr game::StrImm lamp_on_g_range_0f_state {56393}; // "lamp on %g range %.0f; state %g, point %.0f from the lens"
constexpr game::StrImm lit_in_front {56351}; // "lit_in_front"
constexpr game::StrImm lose_him {56386}; // "lose_him"
constexpr game::StrImm map_trigger_wakes {56366}; // "map_trigger_wakes"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n128 {56062}; // "128"
constexpr game::StrImm n1500 {56127}; // "1500"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm n20 {56126}; // "20"
constexpr game::StrImm n250_units_off_state_g_40 {56370}; // "250 units off: state %g; 40 off: state %g"
constexpr game::StrImm n45 {56353}; // "45"
constexpr game::StrImm n6 {56385}; // "6"
constexpr game::StrImm n64_g_96_g_128_g {56398}; // ", <64 %g, <96 %g, <128 %g, more %g\n"
constexpr game::StrImm no_hiding_place_found {56387}; // "no hiding place found"
constexpr game::StrImm no_walled_point_found {56360}; // "no walled point found"
constexpr game::StrImm noise_wall {56359}; // "noise_wall"
constexpr game::StrImm not_hostile {56356}; // "not hostile"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm run_noise_behind {56357}; // "run_noise_behind"
constexpr game::StrImm sneak_attack {56367}; // "sneak_attack"
constexpr game::StrImm sneak_g_then_g_x_2f {56368}; // "sneak %g, then %g (x%.2f)"
constexpr game::StrImm state_after_the_knock_g_came {56400}; // "state after the knock %g; came within %.0f of the knock i..."
constexpr game::StrImm state_g_phase_g_point_v {56378}; // "state %g phase %g point %v (gib at %v)"
constexpr game::StrImm stealthtest_done_g_failed_nl {56042}; // "stealthtest: done, %g failed\n"
constexpr game::StrImm stealthtest_lens_v_dir_v_cos {56394}; // "stealthtest: lens %v dir %v cos to it %.3f (cone %.3f)\n"
constexpr game::StrImm stealthtest_light_s_g_places_8 {56397}; // "stealthtest: light %s: %g places: <8 %g, <16 %g, <32 %g, ..."
constexpr game::StrImm stealthtest_no_monster_near_nl {56347}; // "stealthtest: no monster near\n"
constexpr game::StrImm stealthtest_probe_t_1f_speed_0f {56390}; // "stealthtest: probe t %.1f speed %.0f light %.1f crouch %.2f"
constexpr game::StrImm stealthtest_returning_t_0f_phase_g {56383}; // "stealthtest: returning t %.0f phase %g at %v, %.0f from i..."
constexpr game::StrImm stealthtest_s_at_v_player_at {56348}; // "stealthtest: %s at %v, player at %v (%.0f units), light t..."
constexpr game::StrImm stealthtest_s_s_s_nl {55990}; // "stealthtest: %s %s %s\n"
constexpr game::StrImm stealthtest_t_1f_phase_g_at {56381}; // "stealthtest: t %.1f phase %g at %v yaw %.0f ideal %.0f go..."
constexpr game::StrImm stuck_in_phase_g_nearest_0f {56382}; // "stuck in phase %g, nearest %.0f of %.0f"
constexpr game::StrImm touch_contact_on {56364}; // "touch (contact on)"
constexpr game::StrImm touch_unnoticed_contact_off {56362}; // "touch unnoticed (contact off)"
constexpr game::StrImm umbrella_switch {56379}; // "umbrella_switch"
constexpr game::StrImm vr_ai_enhanced {51540}; // "vr_ai_enhanced"
constexpr game::StrImm vr_stealth_chase_trail {53208}; // "vr_stealth_chase_trail"
constexpr game::StrImm vr_stealth_contact {53209}; // "vr_stealth_contact"
constexpr game::StrImm vr_stealth_light_force {53221}; // "vr_stealth_light_force"
constexpr game::StrImm vr_stealth_lose_far {53223}; // "vr_stealth_lose_far"
constexpr game::StrImm vr_stealth_lose_time {53224}; // "vr_stealth_lose_time"
constexpr game::StrImm vr_stealth_test {53252}; // "vr_stealth_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_stealth_test.qc:25
void VR_STT_Report (game::Str xName, float xPass, game::Str xInfo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Report);
	int ternary;
	if (!QI (xPass))
	{
		G->stt_fails = G->stt_fails + 1.0f;
	}
	if (xPass != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::stealthtest_s_s_s_nl, xName, ternary, xInfo));
}

// vr_stealth_test.qc:35
void VR_STT_Reset (float xAway)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Reset);
	float ternary;
	int m = G->stt_m.ofs ();
	Ent (m).set (&qfields::movetarget, G->world);
	Ent (m).set (&qfields::goalentity, G->world);
	Ent (m).set (&qfields::oldenemy, G->world);
	Ent (m).set (&qfields::enemy, G->world);
	Ent (m).set (&qfields::stl_state, qk::STL_IDLE);
	Ent (m).set (&qfields::stl_phase, 0.0f);
	Ent (m).set (&qfields::stl_meter, 0.0f);
	Ent (m).set (&qfields::stl_wary, 0.0f);
	Ent (m).set (&qfields::stl_lit, 0.0f);
	Ent (m).set (&qfields::stl_settle, 0.0f);
	Ent (m).set (&qfields::stl_body, G->world);
	Ent (m).set (&qfields::health, 500.0f);
	Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (m), G->stt_home);
	if (xAway != 0.0f)
	{
		int t0 = QI (bi::anglemod (G->stt_yaw + 180.0f));
		ternary = QF (t0);
	}
	else
	{
		ternary = G->stt_yaw;
	}
	Ent (m).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * ternary);
	Ent (m).set (&qfields::ideal_yaw, E (m)->angles.y);
	Ent (m).set (&qfields::attack_finished, G->time + 1.0f);
	Ent (m).set (&qfields::pain_finished, 0.0f);
	{
		const SelfScope selfScope {Ent (m)};
		bi::droptofloor ();
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_ONGROUND));
		// (its stand, paused for good: AD's monsters' too)
		qc::VR_Stealth_Anim (Ent (m), 0.0f);
	}
	G->stt_p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (G->stt_p, G->stt_phome);
	G->sight_entity = G->world;
	G->sight_entity_time = -100.0f;
	// AD support: AD's own enemy, path and sight relay
	qc::VR_AD_StealthTestReset (Ent (m));
	bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
}

// vr_stealth_test.qc:67
void VR_STT_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Stage);
	G->stt_stage = xStage;
	G->stt_t0 = G->time;
}

// vr_stealth_test.qc:73
void VR_STT_Next (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Next);
	G->stt_step = xStep;
	qc::VR_STT_Stage (0.0f);
}

// vr_stealth_test.qc:81
float VR_STT_FindWalled ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_FindWalled);
	glm::vec3 eye = E (G->stt_m)->origin + E (G->stt_m)->view_ofs;
	float a = 0.0f;
	while (frame.turn () && (a < 360.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
		bi::traceline (eye, eye + (G->v_forward * G->stt_v), 1.0f, G->stt_m);
		if (G->trace_fraction >= 1.0f || (G->trace_fraction * G->stt_v) > (G->stt_v - 40.0f))
		{
		}
		else
		{
			glm::vec3 p = eye + (G->v_forward * G->stt_v);
			if (bi::pointcontents (p) != qk::CONTENT_EMPTY)
			{
			}
			else
			{
				G->stt_at = p;
				return 1.0f;
			}
		}
		a = a + 22.5f;
	}
	return 0.0f;
}

// vr_stealth_test.qc:103
void VR_Stealth_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TestFrame);
	float t1 = F (77560); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	float ask = qbi::cvar_hget (G->cvarh_vr_stealth_test);
	if (ask >= 100.0f)
	{
		bi::cvar_set (qstr::vr_stealth_test, qstr::n0);
		// (the further scenes: vr_stealth_test2.qc)
		qc::VR_STT2_Start (ask);
		ask = 0.0f;
	}
	if (G->stt2_step != 0.0f)
	{
		qc::VR_STT2_Frame ();
	}
	if (ask > 0.0f)
	{
		bi::cvar_set (qstr::vr_stealth_test, qstr::n0);
		G->stt_p = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		G->stt_m = G->world;
		float nearest = 1000.0f;
		int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
		while (frame.turn () && e)
		{
			t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (e)->origin - E (G->stt_p)->origin) < nearest;
			}
			if (t0 && t1)
			{
				nearest = qbi::vlen (E (e)->origin - E (G->stt_p)->origin);
				G->stt_m = Ent (e);
			}
			e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
		}
		if (G->stt_m == G->world)
		{
			bi::bprint (qstr::stealthtest_no_monster_near_nl);
			return;
		}
		G->stt_home = E (G->stt_m)->origin;
		G->stt_phome = E (G->stt_p)->origin;
		G->stt_yaw = bi::vectoyaw (E (G->stt_p)->origin - E (G->stt_m)->origin);
		G->stt_fails = 0.0f;
		bi::stealthlight (E (G->stt_p)->origin);
		bi::bprint (bi::sprintf (qstr::stealthtest_s_at_v_player_at,
		                         E (G->stt_m)->classname.bits (),
		                         E (G->stt_m)->origin,
		                         E (G->stt_p)->origin,
		                         nearest,
		                         F (OFS_RETURN)));
		qc::VR_STT_Next (ask == 2.0f ? 60.0f : (ask >= 3.0f ? ask - 2.0f : 1.0f));
	}
	if ((!G->stt_step) || (G->stt_m == G->world))
	{
		return;
	}
	int m = G->stt_m.ofs ();
	int p = G->stt_p.ofs ();
	float t = G->time - G->stt_t0;
	int os = G->self.ofs ();
	if (G->stt_step == 1.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (0.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if (t < 4.0f)
		{
			return;
		}
		t0 = (E (m)->enemy == G->world) && (E (m)->stl_meter == 0.0f);
		bi::sprintf (qstr::enemy_s_meter_2f_state_g, E (E (m)->enemy)->classname.bits (), E (m)->stl_meter, E (m)->stl_state);
		qc::VR_STT_Report (qstr::dark_in_front, t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_STT_Next (2.0f);
		return;
	}
	if (G->stt_step == 2.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (0.0f);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			qc::VR_STT_Stage (1.0f);
			G->stt_v = -1.0f;
			return;
		}
		if ((E (m)->enemy.ofs () == p) && (G->stt_v < 0.0f))
		{
			G->stt_v = t;
		}
		if (t < 4.0f)
		{
			return;
		}
		t0 = E (m)->enemy.ofs () == p;
		bi::sprintf (qstr::hostile_after_2f_s, G->stt_v);
		qc::VR_STT_Report (qstr::lit_in_front, t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_STT_Next (3.0f);
		return;
	}
	if (G->stt_step == 3.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (0.0f);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n45);
			qc::VR_STT_Stage (1.0f);
			G->stt_v = -1.0f;
			return;
		}
		if ((E (m)->stl_state == qk::STL_ALERT) && (G->stt_v < 0.0f))
		{
			G->stt_v = t;
		}
		if (t < 6.0f)
		{
			return;
		}
		// VR_STT_Report("half_lit_glimpse", stt_v >= 0, sprintf("alert after %.2f s, then %s (meter %.2f)", stt_v, m.enemy == p ? "hostile" : "not hostile", m.stl_meter))
		t0 = G->stt_v >= 0.0f;
		bi::sprintf (qstr::alert_after_2f_s_then_s,
		             G->stt_v,
		             E (m)->enemy.ofs () == p ? qstr::hostile.id () : qstr::not_hostile.id (),
		             E (m)->stl_meter);
		qc::VR_STT_Report (qstr::half_lit_glimpse, t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_STT_Next (4.0f);
		return;
	}
	if (G->stt_step == 4.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 0.5f))
		{
			qc::VR_Stealth_Noise (E (p)->origin, qbi::cvar_hget (G->cvarh_vr_stealth_noise_run), Ent (p), qk::STL_N_STEP);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 1.0f))
		{
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::run_noise_behind, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (5.0f);
		}
		return;
	}
	if (G->stt_step == 5.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (0.0f);
			G->stt_v = 300.0f;
			if (!QI (qc::VR_STT_FindWalled ()))
			{
				qc::VR_STT_Report (qstr::noise_wall, 0.0f, qstr::no_walled_point_found);
				qc::VR_STT_Next (6.0f);
				return;
			}
			qc::VR_Stealth_Noise (G->stt_at, 400.0f, G->world, qk::STL_N_PROP);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 1.0f))
		{
			float walled = E (m)->stl_state;
			float pvs = bi::pvsvisible (E (m)->origin + E (m)->view_ofs, G->stt_at);
			qc::VR_STT_Reset (0.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			glm::vec3 open = (E (m)->origin + E (m)->view_ofs) + (G->v_forward * 300.0f);
			bi::traceline (E (m)->origin + E (m)->view_ofs, open, 1.0f, Ent (m));
			G->stt_at = G->trace_endpos;
			qc::VR_Stealth_Noise (G->stt_at, 400.0f, G->world, qk::STL_N_PROP);
			G->stt_n = walled;
			G->stt_v = pvs;
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 1.0f))
		{
			t0 = (G->stt_n == qk::STL_IDLE) && (E (m)->stl_state == qk::STL_ALERT);
			F (OFS_RETURN) = qbi::vlen (G->stt_at - E (m)->origin);
			bi::sprintf (qstr::behind_the_wall_state_g_pvs, G->stt_n, G->stt_v, F (OFS_RETURN), E (m)->stl_state);
			qc::VR_STT_Report (qstr::noise_wall, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (6.0f);
		}
		return;
	}
	if (G->stt_step == 6.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			bi::cvar_set (qstr::vr_stealth_contact, qstr::n0);
			qc::VR_STT_Stage (10.0f);
			return;
		}
		if ((G->stt_stage == 10.0f) && (t > 0.300000012f))
		{
			glm::vec3 d0 = qbi::normalize (G->stt_phome - E (m)->origin);
			d0.z = 0.0f;
			v0 = E (m)->origin;
			QSETV (OFS_RETURN, qbi::normalize (d0));
			v0 = v0 + (QV (OFS_RETURN) * ((E (m)->maxs.x - E (p)->mins.x) + 2.0f));
			bi::setorigin (Ent (p), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (p)->origin.z - E (m)->origin.z)));
			qc::VR_STT_Stage (11.0f);
			return;
		}
		if ((G->stt_stage == 11.0f) && (t > 0.5f))
		{
			t0 = E (m)->enemy.ofs () != p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::touch_unnoticed_contact_off, t0, game::Str (QI (F (OFS_RETURN))));
			{
				const SelfScope selfScope {Ent (p)};
				qc::VR_FoeGrab_Taken (Ent (m), qk::cVR_MainHand, 0.0f);
			}
			qc::VR_STT_Stage (12.0f);
			return;
		}
		if ((G->stt_stage == 12.0f) && (t > 0.200000003f))
		{
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::grabbed_spotted_contact_off, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Reset (1.0f);
			bi::cvar_set (qstr::vr_stealth_contact, qstr::n1);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			glm::vec3 d = qbi::normalize (G->stt_phome - E (m)->origin);
			d.z = 0.0f;
			v0 = E (m)->origin;
			QSETV (OFS_RETURN, qbi::normalize (d));
			v0 = v0 + (QV (OFS_RETURN) * ((E (m)->maxs.x - E (p)->mins.x) + 2.0f));
			bi::setorigin (Ent (p), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (p)->origin.z - E (m)->origin.z)));
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 0.5f))
		{
			t0 = E (m)->enemy.ofs () == p;
			t1 = E (m)->enemy.bits ();
			F (OFS_RETURN) = qbi::vlen (E (p)->origin - E (m)->origin);
			bi::sprintf (qstr::enemy_s_0f_units_apart, E (QI (t1))->classname.bits (), F (OFS_RETURN));
			qc::VR_STT_Report (qstr::touch_contact_on, t0, game::Str (QI (F (OFS_RETURN))));
			bi::cvar_set (qstr::vr_stealth_contact, qstr::n0);
			qc::VR_STT_Next (7.0f);
		}
		return;
	}
	if (G->stt_step == 7.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			G->self = Ent (m);
			G->activator = Ent (p);
			if (qc::VR_Stealth_AD (Ent (m)) != 0.0f)
			{
				float adclass = E (p)->ad_classtype;
				Ent (p).set (&qfields::ad_classtype, qk::ad_CT_PLAYER);
				qc::VR_AD_StealthTestUse ();
				Ent (p).set (&qfields::ad_classtype, adclass);
			}
			else
			{
				qc::monster_use (game::self ());
			}
			G->self = Ent (os);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 0.400000006f))
		{
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::map_trigger_wakes, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (8.0f);
		}
		return;
	}
	if (G->stt_step == 8.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		t1 = t > 0.300000012f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			float h0 = E (m)->health;
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 20.0f);
			float sneak = h0 - E (m)->health;
			h0 = E (m)->health;
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 20.0f);
			float plain = h0 - E (m)->health;
			t0 = plain > 0.0f;
			if (QI (t0))
			{
				t1 = sneak / plain;
				t1 = qbi::fabs (t1 - qbi::cvar_hget (G->cvarh_vr_stealth_sneak)) < 0.0599999987f;
			}
			t0 = t0 && t1;
			bi::sprintf (qstr::sneak_g_then_g_x_2f, sneak, plain, plain > 0.0f ? sneak / plain : 0.0f);
			qc::VR_STT_Report (qstr::sneak_attack, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (9.0f);
		}
		return;
	}
	if (G->stt_step == 9.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			glm::vec3 c = (E (m)->absmin + E (m)->absmax) * 0.5f;
			v0 = (c - (G->v_right * 250.0f)) - (G->v_forward * 2000.0f);
			qc::VR_Stealth_Graze (v0, (c - (G->v_right * 250.0f)) + (G->v_forward * 600.0f), Ent (p), G->world);
			G->stt_n = E (m)->stl_state;
			qc::VR_Stealth_Graze ((c - (G->v_right * 40.0f)) - (G->v_forward * 2000.0f),
			                      (c - (G->v_right * 40.0f)) + (G->v_forward * 600.0f),
			                      Ent (p),
			                      G->world);
			t0 = (G->stt_n == qk::STL_IDLE) && (E (m)->stl_state == qk::STL_ALERT);
			bi::sprintf (qstr::n250_units_off_state_g_40, G->stt_n, E (m)->stl_state);
			qc::VR_STT_Report (qstr::graze, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (10.0f);
		}
		return;
	}
	if (G->stt_step == 10.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (0.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			int g_ = bi::spawn ().ofs ();
			bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
			bi::setsize (Ent (g_), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
			bi::traceline (E (m)->origin, E (m)->origin + (G->v_forward * 120.0f), 1.0f, Ent (m));
			bi::setorigin (Ent (g_), G->trace_endpos - (G->v_forward * 16.0f));
			Ent (g_).set (&qfields::stl_notice, qk::STL_NOTICE_BODY);
			G->stt_gib = Ent (g_);
			Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
			Ent (g_).set (&qfields::nextthink, G->time + 20.0f);
			G->stt_at = E (g_)->origin;
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if (t < 1.5f)
		{
			return;
		}
		t0 = E (m)->stl_state == qk::STL_ALERT;
		bi::sprintf (qstr::state_g_phase_g_point_v, E (m)->stl_state, E (m)->stl_phase, E (m)->stl_point, G->stt_at);
		qc::VR_STT_Report (qstr::body_seen, t0, game::Str (QI (F (OFS_RETURN))));
		bi::remove (G->stt_gib);
		qc::VR_STT_Next (11.0f);
		return;
	}
	if (G->stt_step == 11.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			qc::VR_Stealth_Alert (Ent (m), G->stt_phome + glm::vec3 (0.0f, 0.0f, 0.0f), qk::STL_A_GRAZE, 2.0f, 0.0f);
			G->stt_n = E (m)->stl_state;
			bi::cvar_set (qstr::vr_ai_enhanced, qstr::n0);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 0.200000003f))
		{
			G->stt_v = E (m)->stl_state;
			qc::VR_STT_Reset (0.0f);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 2.0f))
		{
			G->stt_at.x = E (m)->enemy.ofs () == p;
			bi::cvar_set (qstr::vr_ai_enhanced, qstr::n1);
			qc::VR_STT_Reset (0.0f);
			qc::VR_STT_Stage (3.0f);
			return;
		}
		if ((G->stt_stage == 3.0f) && (t > 3.0f))
		{
			t0 = ((G->stt_n == qk::STL_ALERT) && (G->stt_v == qk::STL_IDLE)) && G->stt_at.x && (E (m)->enemy == G->world);
			bi::sprintf (qstr::alert_g_off_g_off_dark, G->stt_n, G->stt_v, G->stt_at.x, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::umbrella_switch, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (12.0f);
		}
		return;
	}
	if (G->stt_step == 12.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (0.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			bi::traceline (E (m)->origin, E (m)->origin - (G->v_forward * 250.0f), 1.0f, Ent (m));
			G->stt_at = G->trace_endpos + (G->v_forward * 24.0f);
			G->stt_v = 9999.0f;
			G->stt_n = 0.0f;
			qc::VR_Stealth_Alert (Ent (m), G->stt_at, qk::STL_N_PROP, 1.0f, 0.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		float d2 = qbi::vlen (E (m)->origin - G->stt_at);
		if (G->stt_stage == 1.0f)
		{
			// if(cvar_hget(cvarh_vr_stealth_debug) && time >= stt_n) { stt_n = time + 0.5; bprint(sprintf("stealthtest: t %.1f phase %g at %v yaw %.0f ideal %.0f goal %s flag
			if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) && (G->time >= G->stt_n))
			{
				G->stt_n = G->time + 0.5f;
				bi::bprint (bi::sprintf (qstr::stealthtest_t_1f_phase_g_at,
				                         t,
				                         E (m)->stl_phase,
				                         E (m)->origin,
				                         E (m)->angles.y,
				                         E (m)->ideal_yaw,
				                         E (E (m)->goalentity)->classname.bits (),
				                         E (m)->flags));
			}
			G->stt_v = qbi::min_ (G->stt_v, d2);
			if (E (m)->stl_phase == qk::STL_RETURN || E (m)->stl_state == qk::STL_IDLE)
			{
				G->stt_n = t;
				qc::VR_STT_Stage (2.0f);
				return;
			}
			// else if(t > 20) { VR_STT_Report("investigate", FALSE, sprintf("stuck in phase %g, nearest %.0f of %.0f", m.stl_phase, stt_v, vlen(stt_home - stt_at))); VR_STT_N
			if (t > 20.0f)
			{
				F (OFS_RETURN) = qbi::vlen (G->stt_home - G->stt_at);
				bi::sprintf (qstr::stuck_in_phase_g_nearest_0f, E (m)->stl_phase, G->stt_v, F (OFS_RETURN));
				qc::VR_STT_Report (qstr::investigate, 0.0f, game::Str (QI (F (OFS_RETURN))));
				qc::VR_STT_Next (13.0f);
			}
			return;
		}
		if ((G->stt_stage == 2.0f) && (G->time >= G->stt_tick) && (E (m)->stl_state != qk::STL_IDLE))
		{
			G->stt_tick = G->time + 2.0f;
			bi::bprint (bi::sprintf (qstr::stealthtest_returning_t_0f_phase_g,
			                         t,
			                         E (m)->stl_phase,
			                         E (m)->origin,
			                         qbi::vlen (E (m)->origin - G->stt_home),
			                         E (E (m)->goalentity)->classname.bits (),
			                         E (QI (E (m)->goalentity.bits ()))->origin));
		}
		if ((G->stt_stage == 2.0f) && ((E (m)->stl_state == qk::STL_IDLE) || (t > 40.0f)))
		{
			t0 = ((G->stt_v < 90.0f) && (E (m)->stl_state == qk::STL_IDLE)) &&
			     qbi::vlen (E (m)->origin - G->stt_home) < 40.0f;
			t1 = qbi::vlen (G->stt_home - G->stt_at);
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt_home);
			bi::sprintf (qstr::came_within_0f_of_the_point, G->stt_v, t1, G->stt_n, F (OFS_RETURN), E (m)->stl_state);
			qc::VR_STT_Report (qstr::investigate, t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_STT_Next (13.0f);
		}
		return;
	}
	if (G->stt_step == 13.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n6);
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n0);
			qc::VR_STT_Reset (0.0f);
			G->self = Ent (m);
			game::self ().set (&qfields::enemy, Ent (p));
			// (AD's FoundTarget for AD's monsters)
			qc::VR_Stealth_Found (game::self ());
			G->self = Ent (os);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 0.5f))
		{
			int hide = G->world.ofs ();
			int it = bi::findflags (G->world, fld::flags, qk::FL_ITEM).ofs ();
			while (frame.turn () && it)
			{
				bi::traceline (E (m)->origin + E (m)->view_ofs, E (it)->origin + glm::vec3 (0.0f, 0.0f, 24.0f), 1.0f, Ent (m));
				t0 = qbi::vlen (E (it)->origin - E (m)->origin) > 800.0f;
				if (t0 && (G->trace_fraction < 1.0f))
				{
					hide = it;
					break;
				}
				it = bi::findflags (Ent (it), fld::flags, 256.0f).ofs ();
			}
			if (!hide)
			{
				qc::VR_STT_Report (qstr::lose_him, 0.0f, qstr::no_hiding_place_found);
				qc::VR_STT_Next (14.0f);
				return;
			}
			bi::setorigin (Ent (p), E (hide)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 7.5f))
		{
			t0 = ((E (m)->enemy == G->world) && (E (m)->stl_state == qk::STL_ALERT)) &&
			     qbi::vlen (E (m)->stl_point - G->stt_phome) < 80.0f;
			t1 = E (m)->enemy.bits ();
			F (OFS_RETURN) = qbi::vlen (E (m)->stl_point - G->stt_phome);
			bi::sprintf (qstr::enemy_s_state_g_looking_0f, E (QI (t1))->classname.bits (), E (m)->stl_state, F (OFS_RETURN));
			qc::VR_STT_Report (qstr::lose_him, t0, game::Str (QI (F (OFS_RETURN))));
			bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n20);
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n1500);
			bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
			qc::VR_STT_Next (14.0f);
		}
		return;
	}
	if (G->stt_step == 14.0f)
	{
		qc::VR_STT_Reset (0.0f);
		bi::bprint (bi::sprintf (qstr::stealthtest_done_g_failed_nl, G->stt_fails));
		G->stt_step = 0.0f;
		bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
		return;
	}
	if (G->stt_step == 20.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
			qc::VR_STT_Stage (1.0f);
			G->stt_n = 0.0f;
			return;
		}
		if (G->time >= G->stt_n)
		{
			G->stt_n = G->time + 0.5f;
			glm::vec3 hv = E (p)->velocity;
			hv.z = 0.0f;
			t0 = qbi::vlen (hv);
			t1 = qc::VR_Stealth_LightOf (Ent (p));
			bi::bprint (
			    bi::sprintf (qstr::stealthtest_probe_t_1f_speed_0f, t, t0, t1, qc::VR_Stealth_CrouchShare (Ent (p))));
			t0 = E (p)->headpos.z - E (p)->absmin.z;
			float t94 = qc::VR_Stealth_MoveShare (Ent (p));
			bi::bprint (bi::sprintf (qstr::eye_1f_stand_1f_vis_2f, t0, E (p)->stl_stand_eye, E (p)->stl_vis, t94));
		}
		if (t > 4.0f)
		{
			G->stt_step = 0.0f;
		}
		return;
	}
	if (G->stt_step == 30.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (1.0f);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		t1 = t > 1.5f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			glm::vec3 bm = bi::flashlightbeam (Ent (p), 2.0f);
			t0 = E (m)->stl_state == qk::STL_ALERT;
			if (QI (t0))
			{
				v0 = E (m)->stl_point;
				t1 = qbi::vlen (v0 - bi::flashlightbeam (Ent (p), 0.0f)) < 1.0f;
			}
			t0 = t0 && t1;
			v0 = E (m)->stl_point;
			F (OFS_RETURN) = qbi::vlen (v0 - bi::flashlightbeam (Ent (p), 0.0f));
			bi::sprintf (qstr::lamp_on_g_range_0f_state, bm.x, bm.y, E (m)->stl_state, F (OFS_RETURN));
			qc::VR_STT_Report (qstr::beam_on_its_back, t0, game::Str (QI (F (OFS_RETURN))));
			v0 = bi::flashlightbeam (Ent (p), 0.0f);
			bi::flashlightbeam (Ent (p), 1.0f);
			glm::vec3 v1 = (E (m)->absmin + E (m)->absmax) * 0.5f;
			glm::vec3 v2 = QV (OFS_RETURN);
			QSETV (OFS_RETURN, qbi::normalize (v1 - bi::flashlightbeam (Ent (p), 0.0f)));
			v1 = QV (OFS_RETURN);
			t0 = qdot (v1, bi::flashlightbeam (Ent (p), 1.0f));
			bi::bprint (bi::sprintf (qstr::stealthtest_lens_v_dir_v_cos, v0, v2, t0, bm.z));
			qc::VR_STT_Reset (0.0f);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if ((G->stt_stage == 2.0f) && (t > 4.0f))
		{
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s_the_lens_s_glare, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::beam_in_its_face, t0, game::Str (QI (F (OFS_RETURN))));
			G->stt_step = 0.0f;
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
		}
		return;
	}
	if (G->stt_step == 24.0f)
	{
		float b0 = 0.0f;
		float b1 = 0.0f;
		float b2 = 0.0f;
		float b3 = 0.0f;
		float b4 = 0.0f;
		float b5 = 0.0f;
		float b6 = 0.0f;
		float b7 = 0.0f;
		float nall = 0.0f;
		int h = bi::nextent (G->world).ofs ();
		while (frame.turn () && h)
		{
			// if(!(h.flags & (FL_MONSTER | FL_ITEM)))
			if (!QI ((float)((int)E (h)->flags & (int)288.0f)))
			{
			}
			else
			{
				float l = bi::stealthlight (E (h)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
				nall = nall + 1.0f;
				if (l < 8.0f)
				{
					b0 = b0 + 1.0f;
				}
				else if (l < 16.0f)
				{
					b1 = b1 + 1.0f;
				}
				else if (l < 32.0f)
				{
					b2 = b2 + 1.0f;
				}
				else if (l < 48.0f)
				{
					b3 = b3 + 1.0f;
				}
				else if (l < 64.0f)
				{
					b4 = b4 + 1.0f;
				}
				else if (l < 96.0f)
				{
					b5 = b5 + 1.0f;
				}
				else if (l < 128.0f)
				{
					b6 = b6 + 1.0f;
				}
				else
				{
					b7 = b7 + 1.0f;
				}
			}
			h = bi::nextent (Ent (h)).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::stealthtest_light_s_g_places_8, G->mapname, nall, b0, b1, b2, b3));
		bi::bprint (bi::sprintf (qstr::n64_g_96_g_128_g, b4, b5, b6, b7));
		G->stt_step = 0.0f;
		return;
	}
	if (G->stt_step == 60.0f)
	{
		if (G->stt_stage == 0.0f)
		{
			if (G->time < 4.5f)
			{
				// (a new map's first seconds: props settling, their knocks unheard)
				return;
			}
			qc::VR_STT_Reset (0.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			bi::traceline (E (m)->origin, E (m)->origin - (G->v_forward * 200.0f), 1.0f, Ent (m));
			G->stt_at = G->trace_endpos + (G->v_forward * 24.0f);
			G->stt_gib = qc::VR_Crate_TestSpawn (G->stt_at, 1.0f, 0.0f, 0.0f);
			G->stt_v = 9999.0f;
			qc::VR_STT_Stage (1.0f);
			return;
		}
		if ((G->stt_stage == 1.0f) && (t > 1.5f))
		{
			bi::physicsblast ((((E (G->stt_gib)->absmin + E (G->stt_gib)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, -6.0f)) +
			                      (G->v_forward * 24.0f),
			                  300.0f);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		if (G->stt_stage >= 3.0f)
		{
			G->stt_v = qbi::min_ (G->stt_v, qbi::vlen (E (m)->origin - G->stt_at));
		}
		// (the crate may f
		if ((G->stt_stage == 2.0f) && (t > 1.5f) && ((E (m)->stl_state == qk::STL_ALERT) || (t > 5.0f)))
		{
			G->stt_n = E (m)->stl_state;
			G->stt_at = E (m)->stl_point;
			qc::VR_STT_Stage (3.0f);
			return;
		}
		if ((G->stt_stage == 3.0f) && (t > 45.0f || E (m)->stl_phase == qk::STL_SEARCH))
		{
			// VR_STT_Report("crate_drop", stt_n == STL_ALERT && stt_v < 100, sprintf("state after the knock %g; came within %.0f of the knock it heard (the crate now %.0f fro
			t0 = (G->stt_n == qk::STL_ALERT) && (G->stt_v < 100.0f);
			F (OFS_RETURN) = qbi::vlen (E (G->stt_gib)->origin - G->stt_at);
			bi::sprintf (qstr::state_after_the_knock_g_came, G->stt_n, G->stt_v, F (OFS_RETURN));
			qc::VR_STT_Report (qstr::crate_drop, t0, game::Str (QI (F (OFS_RETURN))));
			G->stt_step = 0.0f;
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
		}
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
