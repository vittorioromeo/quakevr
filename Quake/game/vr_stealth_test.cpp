// vr_stealth_test.cpp -- the game code of QuakeC's vr_stealth_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT_Report = 2233;
constexpr int VR_STT_Reset = 2234;
constexpr int VR_STT_Stage = 2235;
constexpr int VR_STT_Next = 2236;
constexpr int VR_STT_FindWalled = 2237;
constexpr int VR_Stealth_TestFrame = 2238;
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
	// if(!xPass)
	if (!QI (xPass))
	{
		// stt_fails = stt_fails + 1;
		G->stt_fails = G->stt_fails + 1.0f;
	}
	// bprint(sprintf("stealthtest: %s %s %s\n", xName, xPass ? "PASS" : "FAIL", xInfo));
	if (xPass != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::stealthtest_s_s_s_nl, xName, ternary, xInfo));
	// };
}

// vr_stealth_test.qc:35
void VR_STT_Reset (float xAway)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Reset);
	float ternary;
	int m, t0;
	// entity m = stt_m;
	m = G->stt_m.ofs ();
	// m.enemy = m.oldenemy = m.goalentity = m.movetarget = world;
	Ent (m).set (&qfields::movetarget, G->world);
	Ent (m).set (&qfields::goalentity, G->world);
	Ent (m).set (&qfields::oldenemy, G->world);
	Ent (m).set (&qfields::enemy, G->world);
	// m.stl_state = STL_IDLE;
	Ent (m).set (&qfields::stl_state, 0.0f);
	// m.stl_phase = 0;
	Ent (m).set (&qfields::stl_phase, 0.0f);
	// m.stl_meter = 0;
	Ent (m).set (&qfields::stl_meter, 0.0f);
	// m.stl_wary = 0;
	Ent (m).set (&qfields::stl_wary, 0.0f);
	// m.stl_lit = 0;
	Ent (m).set (&qfields::stl_lit, 0.0f);
	// m.stl_settle = 0;
	Ent (m).set (&qfields::stl_settle, 0.0f);
	// m.stl_body = world;
	Ent (m).set (&qfields::stl_body, G->world);
	// m.health = 500;
	Ent (m).set (&qfields::health, 500.0f);
	// m.velocity = '0 0 0';
	Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(m, stt_home);
	bi::setorigin (Ent (m), G->stt_home);
	// m.angles = '0 1 0' * (xAway ? anglemod(stt_yaw + 180) : stt_yaw);
	if (xAway != 0.0f)
	{
		t0 = QI (bi::anglemod (G->stt_yaw + 180.0f));
		ternary = QF (t0);
	}
	else
	{
		ternary = G->stt_yaw;
	}
	Ent (m).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * ternary);
	// m.ideal_yaw = m.angles_y;
	Ent (m).set (&qfields::ideal_yaw, E (m)->angles.y);
	// m.attack_finished = time + 1;
	Ent (m).set (&qfields::attack_finished, G->time + 1.0f);
	// m.pain_finished = 0;
	Ent (m).set (&qfields::pain_finished, 0.0f);
	// entity os = self;
	// self = m;
	{
		const SelfScope selfScope {Ent (m)};
		// droptofloor();
		bi::droptofloor ();
		// self.flags = self.flags | FL_ONGROUND;
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->FL_ONGROUND_));
		// VR_Stealth_Anim(m, FALSE); // (its stand, paused for good: AD's monsters' too)
		qc::VR_Stealth_Anim (Ent (m), G->cVR_OffHand);
		// self = os;
	}
	// stt_p.velocity = '0 0 0';
	G->stt_p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(stt_p, stt_phome);
	bi::setorigin (G->stt_p, G->stt_phome);
	// sight_entity = world;
	G->sight_entity = G->world;
	// sight_entity_time = -100;
	G->sight_entity_time = -100.0f;
	// VR_AD_StealthTestReset(m); // AD support: AD's own enemy, path and sight relay
	qc::VR_AD_StealthTestReset (Ent (m));
	// cvar_set("vr_stealth_light_force", "0");
	bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
	// };
}

// vr_stealth_test.qc:67
void VR_STT_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Stage);
	// stt_stage = xStage;
	G->stt_stage = xStage;
	// stt_t0 = time;
	G->stt_t0 = G->time;
	// };
}

// vr_stealth_test.qc:73
void VR_STT_Next (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_Next);
	// stt_step = xStep;
	G->stt_step = xStep;
	// VR_STT_Stage(0);
	qc::VR_STT_Stage (0.0f);
	// };
}

// vr_stealth_test.qc:81
float VR_STT_FindWalled ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT_FindWalled);
	float a;
	glm::vec3 eye, p;
	// vector eye = stt_m.origin + stt_m.view_ofs;
	eye = E (G->stt_m)->origin + E (G->stt_m)->view_ofs;
	// for(float a = 0; a < 360; a = a + 22.5)
	a = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(a < 360.0f))
			break;
		// makevectors('0 1 0' * a);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
		// traceline(eye, eye + v_forward * stt_v, TRUE, stt_m);
		bi::traceline (eye, eye + (G->v_forward * G->stt_v), G->TRUE_, G->stt_m);
		// if(trace_fraction >= 1 || trace_fraction * stt_v > stt_v - 40)
		if (G->trace_fraction >= 1.0f || (G->trace_fraction * G->stt_v) > (G->stt_v - 40.0f))
		{
			// continue;
			// vector p = eye + v_forward * stt_v;
		}
		else
		{
			p = eye + (G->v_forward * G->stt_v);
			// if(pointcontents(p) != CONTENT_EMPTY)
			if (bi::pointcontents (p) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				// continue;
				// stt_at = p;
			}
			else
			{
				G->stt_at = p;
				// return TRUE;
				return G->TRUE_;
				// }
			}
		}
		a = a + 22.5f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_stealth_test.qc:103
void VR_Stealth_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stealth_TestFrame);
	float t1 = F (77560); // (read before written on a path: the VM's slot)
	float t8 = F (80715); // (read before written on a path: the VM's slot)
	float ask, nearest, ternary, ternary_77503, t, walled, pvs, adclass, h0, sneak, plain, ternary_77525, d2, b0, b1,
	    b2, b3, b4, b5, b6, b7, nall, l, t0;
	int e, m, p, os, ternary_77508, g_, hide, it, h;
	glm::vec3 open, d0, d, c, hv, bm, v0, v1, v2;
	// float ask = cvar_hget(cvarh_vr_stealth_test);
	ask = qbi::cvar_hget (G->cvarh_vr_stealth_test);
	// if(ask >= 100)
	if (ask >= 100.0f)
	{
		// cvar_set("vr_stealth_test", "0");
		bi::cvar_set (qstr::vr_stealth_test, qstr::n0);
		// VR_STT2_Start(ask); // (the further scenes: vr_stealth_test2.qc)
		qc::VR_STT2_Start (ask);
		// ask = 0;
		ask = 0.0f;
	}
	// if(stt2_step)
	if (G->stt2_step != 0.0f)
	{
		// VR_STT2_Frame();
		qc::VR_STT2_Frame ();
	}
	// if(ask > 0)
	if (ask > 0.0f)
	{
		// cvar_set("vr_stealth_test", "0");
		bi::cvar_set (qstr::vr_stealth_test, qstr::n0);
		// stt_p = VR_Player();
		G->stt_p = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// stt_m = world;
		G->stt_m = G->world;
		// float nearest = 1000;
		nearest = 1000.0f;
		// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
		e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.health > 0 && vlen(e.origin - stt_p.origin) < nearest)
			t0 = E (e)->health > 0.0f;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (e)->origin - E (G->stt_p)->origin) < nearest;
			}
			if (t0 && t1)
			{
				// nearest = vlen(e.origin - stt_p.origin);
				nearest = qbi::vlen (E (e)->origin - E (G->stt_p)->origin);
				// stt_m = e;
				G->stt_m = Ent (e);
			}
			// }
			e = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
		}
		// if(stt_m == world)
		if (G->stt_m == G->world)
		{
			// bprint("stealthtest: no monster near\n");
			bi::bprint (qstr::stealthtest_no_monster_near_nl);
			// return;
			return;
		}
		// stt_home = stt_m.origin;
		G->stt_home = E (G->stt_m)->origin;
		// stt_phome = stt_p.origin;
		G->stt_phome = E (G->stt_p)->origin;
		// stt_yaw = vectoyaw(stt_p.origin - stt_m.origin);
		G->stt_yaw = bi::vectoyaw (E (G->stt_p)->origin - E (G->stt_m)->origin);
		// stt_fails = 0;
		G->stt_fails = 0.0f;
		// stt_p.origin, nearest, stealthlight(stt_p.origin)));
		bi::stealthlight (E (G->stt_p)->origin);
		bi::bprint (bi::sprintf (qstr::stealthtest_s_at_v_player_at,
		                         E (G->stt_m)->classname.bits (),
		                         E (G->stt_m)->origin,
		                         E (G->stt_p)->origin,
		                         nearest,
		                         F (OFS_RETURN)));
		// VR_STT_Next(ask == 2 ? 60 : (ask >= 3 ? ask - 2 : 1));
		if (ask == 2.0f)
		{
			ternary = 60.0f;
		}
		else
		{
			if (ask >= 3.0f)
			{
				ternary_77503 = ask - 2.0f;
			}
			else
			{
				ternary_77503 = 1.0f;
			}
			ternary = ternary_77503;
		}
		qc::VR_STT_Next (ternary);
	}
	// if(!stt_step || stt_m == world)
	t1 = G->stt_m == G->world;
	if ((!G->stt_step) || t1)
	{
		// return;
		return;
	}
	// entity m = stt_m;
	m = G->stt_m.ofs ();
	// entity p = stt_p;
	p = G->stt_p.ofs ();
	// float t = time - stt_t0;
	t = G->time - G->stt_t0;
	// entity os = self;
	os = G->self.ofs ();
	// if(stt_step == 1)
	if (G->stt_step == 1.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(FALSE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->cVR_OffHand);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		// if(t < 4) { return; }
		if (t < 4.0f)
		{
			return;
		}
		// VR_STT_Report("dark_in_front", m.enemy == world && m.stl_meter == 0, sprintf("enemy %s meter %.2f state %g", m.enemy.classname, m.stl_meter, m.stl_state));
		t0 = E (m)->enemy == G->world;
		if (QI (t0))
		{
			t1 = E (m)->stl_meter == 0.0f;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::enemy_s_meter_2f_state_g, E (E (m)->enemy)->classname.bits (), E (m)->stl_meter, E (m)->stl_state);
		qc::VR_STT_Report (qstr::dark_in_front, t0, game::Str (QI (F (OFS_RETURN))));
		// VR_STT_Next(2);
		qc::VR_STT_Next (2.0f);
		// return;
		return;
	}
	// if(stt_step == 2)
	if (G->stt_step == 2.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(FALSE); cvar_set("vr_stealth_light_force", "128"); VR_STT_Stage(1); stt_v = -1; return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->cVR_OffHand);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			qc::VR_STT_Stage (1.0f);
			G->stt_v = -1.0f;
			return;
		}
		// if(m.enemy == p && stt_v < 0) { stt_v = t; }
		if ((E (m)->enemy.ofs () == p) && (G->stt_v < 0.0f))
		{
			G->stt_v = t;
		}
		// if(t < 4) { return; }
		if (t < 4.0f)
		{
			return;
		}
		// VR_STT_Report("lit_in_front", m.enemy == p, sprintf("hostile after %.2f s", stt_v));
		t0 = E (m)->enemy.ofs () == p;
		bi::sprintf (qstr::hostile_after_2f_s, G->stt_v);
		qc::VR_STT_Report (qstr::lit_in_front, t0, game::Str (QI (F (OFS_RETURN))));
		// VR_STT_Next(3);
		qc::VR_STT_Next (3.0f);
		// return;
		return;
	}
	// if(stt_step == 3)
	if (G->stt_step == 3.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(FALSE); cvar_set("vr_stealth_light_force", "45"); VR_STT_Stage(1); stt_v = -1; return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->cVR_OffHand);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n45);
			qc::VR_STT_Stage (1.0f);
			G->stt_v = -1.0f;
			return;
		}
		// if(m.stl_state == STL_ALERT && stt_v < 0) { stt_v = t; }
		if ((E (m)->stl_state == G->TRUE_) && (G->stt_v < 0.0f))
		{
			G->stt_v = t;
		}
		// if(t < 6) { return; }
		if (t < 6.0f)
		{
			return;
		}
		// VR_STT_Report("half_lit_glimpse", stt_v >= 0, sprintf("alert after %.2f s, then %s (meter %.2f)", stt_v, m.enemy == p ? "hostile" : "not hostile", m.stl_meter))
		t0 = G->stt_v >= 0.0f;
		if (E (m)->enemy.ofs () == p)
		{
			ternary_77508 = qstr::hostile.id ();
		}
		else
		{
			ternary_77508 = qstr::not_hostile.id ();
		}
		bi::sprintf (qstr::alert_after_2f_s_then_s, G->stt_v, ternary_77508, E (m)->stl_meter);
		qc::VR_STT_Report (qstr::half_lit_glimpse, t0, game::Str (QI (F (OFS_RETURN))));
		// VR_STT_Next(4);
		qc::VR_STT_Next (4.0f);
		// return;
		return;
	}
	// if(stt_step == 4)
	if (G->stt_step == 4.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->TRUE_);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		// if(stt_stage == 1 && t > 0.5) { VR_Stealth_Noise(p.origin, cvar_hget(cvarh_vr_stealth_noise_run), p, STL_N_STEP); VR_STT_Stage(2); return; }
		if ((G->stt_stage == 1.0f) && (t > 0.5f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stealth_noise_run);
			qc::VR_Stealth_Noise (E (p)->origin, F (OFS_RETURN), Ent (p), G->TRUE_);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		// if(stt_stage == 2 && t > 1)
		if ((G->stt_stage == 2.0f) && (t > 1.0f))
		{
			// VR_STT_Report("run_noise_behind", m.enemy == p, sprintf("enemy %s", m.enemy.classname));
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::run_noise_behind, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(5);
			qc::VR_STT_Next (5.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 5)
	if (G->stt_step == 5.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// stt_v = 300;
			G->stt_v = 300.0f;
			// if(!VR_STT_FindWalled()) { VR_STT_Report("noise_wall", FALSE, "no walled point found"); VR_STT_Next(6); return; }
			t0 = qc::VR_STT_FindWalled ();
			if (!QI (t0))
			{
				qc::VR_STT_Report (qstr::noise_wall, G->cVR_OffHand, qstr::no_walled_point_found);
				qc::VR_STT_Next (6.0f);
				return;
			}
			// VR_Stealth_Noise(stt_at, 400, world, STL_N_PROP);
			qc::VR_Stealth_Noise (G->stt_at, 400.0f, G->world, G->VR_ATT_DAGGER_);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// if(stt_stage == 1 && t > 1)
		if ((G->stt_stage == 1.0f) && (t > 1.0f))
		{
			// float walled = m.stl_state;
			walled = E (m)->stl_state;
			// float pvs = pvsvisible(m.origin + m.view_ofs, stt_at);
			pvs = bi::pvsvisible (E (m)->origin + E (m)->view_ofs, G->stt_at);
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// vector open = m.origin + m.view_ofs + v_forward * 300;
			v0 = E (m)->origin + E (m)->view_ofs;
			open = v0 + (G->v_forward * 300.0f);
			// traceline(m.origin + m.view_ofs, open, TRUE, m);
			bi::traceline (E (m)->origin + E (m)->view_ofs, open, G->TRUE_, Ent (m));
			// stt_at = trace_endpos;
			G->stt_at = G->trace_endpos;
			// VR_Stealth_Noise(stt_at, 400, world, STL_N_PROP);
			qc::VR_Stealth_Noise (G->stt_at, 400.0f, G->world, G->VR_ATT_DAGGER_);
			// stt_n = walled;
			G->stt_n = walled;
			// stt_v = pvs;
			G->stt_v = pvs;
			// VR_STT_Stage(2);
			qc::VR_STT_Stage (2.0f);
			// return;
			return;
		}
		// if(stt_stage == 2 && t > 1)
		t1 = t > 1.0f;
		if ((G->stt_stage == 2.0f) && t1)
		{
			// VR_STT_Report("noise_wall", stt_n == STL_IDLE && m.stl_state == STL_ALERT, sprintf("behind the wall: state %g (pvs %g); in the open (%.0f units): state %g",
			t0 = G->stt_n == G->cVR_OffHand;
			if (QI (t0))
			{
				t1 = E (m)->stl_state == G->TRUE_;
			}
			t0 = t0 && t1;
			// stt_n, stt_v, vlen(stt_at - m.origin), m.stl_state));
			F (OFS_RETURN) = qbi::vlen (G->stt_at - E (m)->origin);
			bi::sprintf (qstr::behind_the_wall_state_g_pvs, G->stt_n, G->stt_v, F (OFS_RETURN), E (m)->stl_state);
			qc::VR_STT_Report (qstr::noise_wall, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(6);
			qc::VR_STT_Next (6.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 6)
	if (G->stt_step == 6.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); cvar_set("vr_stealth_contact", "0"); VR_STT_Stage(10); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->TRUE_);
			bi::cvar_set (qstr::vr_stealth_contact, qstr::n0);
			qc::VR_STT_Stage (10.0f);
			return;
		}
		// if(stt_stage == 10 && t > 0.3)
		if ((G->stt_stage == 10.0f) && (t > 0.300000012f))
		{
			// vector d0 = normalize(stt_phome - m.origin);
			d0 = qbi::normalize (G->stt_phome - E (m)->origin);
			// d0_z = 0;
			d0.z = 0.0f;
			// setorigin(p, m.origin + normalize(d0) * (m.maxs_x - p.mins_x + 2) + '0 0 1' * (p.origin_z - m.origin_z));
			v0 = E (m)->origin;
			QSETV (OFS_RETURN, qbi::normalize (d0));
			v0 = v0 + (QV (OFS_RETURN) * ((E (m)->maxs.x - E (p)->mins.x) + 2.0f));
			bi::setorigin (Ent (p), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (p)->origin.z - E (m)->origin.z)));
			// VR_STT_Stage(11);
			qc::VR_STT_Stage (11.0f);
			// return;
			return;
		}
		// if(stt_stage == 11 && t > 0.5)
		if ((G->stt_stage == 11.0f) && (t > 0.5f))
		{
			// VR_STT_Report("touch unnoticed (contact off)", m.enemy != p, sprintf("enemy %s", m.enemy.classname));
			t0 = E (m)->enemy.ofs () != p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::touch_unnoticed_contact_off, t0, game::Str (QI (F (OFS_RETURN))));
			// entity os6 = self;
			// self = p;
			{
				const SelfScope selfScope {Ent (p)};
				// VR_FoeGrab_Taken(m, cVR_MainHand, 0);
				qc::VR_FoeGrab_Taken (Ent (m), G->TRUE_, 0.0f);
				// self = os6;
			}
			// VR_STT_Stage(12);
			qc::VR_STT_Stage (12.0f);
			// return;
			return;
		}
		// if(stt_stage == 12 && t > 0.2)
		if ((G->stt_stage == 12.0f) && (t > 0.200000003f))
		{
			// VR_STT_Report("grabbed: spotted (contact off)", m.enemy == p, sprintf("enemy %s", m.enemy.classname));
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::grabbed_spotted_contact_off, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Reset(TRUE);
			qc::VR_STT_Reset (G->TRUE_);
			// cvar_set("vr_stealth_contact", "1");
			bi::cvar_set (qstr::vr_stealth_contact, qstr::n1);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// if(stt_stage == 1 && t > 0.3)
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			// vector d = normalize(stt_phome - m.origin);
			d = qbi::normalize (G->stt_phome - E (m)->origin);
			// d_z = 0;
			d.z = 0.0f;
			// setorigin(p, m.origin + normalize(d) * (m.maxs_x - p.mins_x + 2) + '0 0 1' * (p.origin_z - m.origin_z));
			v0 = E (m)->origin;
			QSETV (OFS_RETURN, qbi::normalize (d));
			v0 = v0 + (QV (OFS_RETURN) * ((E (m)->maxs.x - E (p)->mins.x) + 2.0f));
			bi::setorigin (Ent (p), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (p)->origin.z - E (m)->origin.z)));
			// VR_STT_Stage(2);
			qc::VR_STT_Stage (2.0f);
			// return;
			return;
		}
		// if(stt_stage == 2 && t > 0.5)
		if ((G->stt_stage == 2.0f) && (t > 0.5f))
		{
			// VR_STT_Report("touch (contact on)", m.enemy == p, sprintf("enemy %s, %.0f units apart", m.enemy.classname, vlen(p.origin - m.origin)));
			t0 = E (m)->enemy.ofs () == p;
			t1 = E (m)->enemy.bits ();
			F (OFS_RETURN) = qbi::vlen (E (p)->origin - E (m)->origin);
			bi::sprintf (qstr::enemy_s_0f_units_apart, E (QI (t1))->classname.bits (), F (OFS_RETURN));
			qc::VR_STT_Report (qstr::touch_contact_on, t0, game::Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_stealth_contact", "0");
			bi::cvar_set (qstr::vr_stealth_contact, qstr::n0);
			// VR_STT_Next(7);
			qc::VR_STT_Next (7.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 7)
	if (G->stt_step == 7.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->TRUE_);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		// if(stt_stage == 1 && t > 0.3)
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			// self = m;
			G->self = Ent (m);
			// activator = p;
			G->activator = Ent (p);
			// if(VR_Stealth_AD(m))
			t0 = qc::VR_Stealth_AD (Ent (m)) != 0.0f;
			if (QI (t0))
			{
				// float adclass = p.ad_classtype;
				adclass = E (p)->ad_classtype;
				// p.ad_classtype = ad_CT_PLAYER;
				Ent (p).set (&qfields::ad_classtype, G->AID_PLASMA_);
				// VR_AD_StealthTestUse();
				qc::VR_AD_StealthTestUse ();
				// p.ad_classtype = adclass;
				Ent (p).set (&qfields::ad_classtype, adclass);
				// else
				// monster_use();
			}
			else
			{
				qc::monster_use (game::self ());
				// self = os;
			}
			G->self = Ent (os);
			// VR_STT_Stage(2);
			qc::VR_STT_Stage (2.0f);
			// return;
			return;
		}
		// if(stt_stage == 2 && t > 0.4)
		if ((G->stt_stage == 2.0f) && (t > 0.400000006f))
		{
			// VR_STT_Report("map_trigger_wakes", m.enemy == p, sprintf("enemy %s", m.enemy.classname));
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::map_trigger_wakes, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(8);
			qc::VR_STT_Next (8.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 8)
	if (G->stt_step == 8.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->TRUE_);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		// if(stt_stage == 1 && t > 0.3)
		t1 = t > 0.300000012f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			// float h0 = m.health;
			h0 = E (m)->health;
			// T_Damage(m, p, p, 20);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 20.0f);
			// float sneak = h0 - m.health;
			sneak = h0 - E (m)->health;
			// h0 = m.health;
			h0 = E (m)->health;
			// T_Damage(m, p, p, 20);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 20.0f);
			// float plain = h0 - m.health;
			plain = h0 - E (m)->health;
			// VR_STT_Report("sneak_attack", plain > 0 && fabs(sneak / plain - cvar_hget(cvarh_vr_stealth_sneak)) < 0.06,
			t0 = plain > 0.0f;
			if (QI (t0))
			{
				t1 = sneak / plain;
				t1 = qbi::fabs (t1 - qbi::cvar_hget (G->cvarh_vr_stealth_sneak)) < 0.0599999987f;
			}
			t0 = t0 && t1;
			// sprintf("sneak %g, then %g (x%.2f)", sneak, plain, plain > 0 ? sneak / plain : 0));
			if (plain > 0.0f)
			{
				ternary_77525 = sneak / plain;
			}
			else
			{
				ternary_77525 = 0.0f;
			}
			bi::sprintf (qstr::sneak_g_then_g_x_2f, sneak, plain, ternary_77525);
			qc::VR_STT_Report (qstr::sneak_attack, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(9);
			qc::VR_STT_Next (9.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 9)
	if (G->stt_step == 9.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->TRUE_);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		// if(stt_stage == 1 && t > 0.3)
		t1 = t > 0.300000012f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			// makevectors('0 1 0' * stt_yaw);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// vector c = (m.absmin + m.absmax) * 0.5;
			c = (E (m)->absmin + E (m)->absmax) * 0.5f;
			// VR_Stealth_Graze(c - v_right * 250 - v_forward * 2000, c - v_right * 250 + v_forward * 600, p, world);
			v0 = (c - (G->v_right * 250.0f)) - (G->v_forward * 2000.0f);
			qc::VR_Stealth_Graze (v0, (c - (G->v_right * 250.0f)) + (G->v_forward * 600.0f), Ent (p), G->world);
			// stt_n = m.stl_state;
			G->stt_n = E (m)->stl_state;
			// VR_Stealth_Graze(c - v_right * 40 - v_forward * 2000, c - v_right * 40 + v_forward * 600, p, world);
			v0 = (c - (G->v_right * 40.0f)) - (G->v_forward * 2000.0f);
			qc::VR_Stealth_Graze (v0, (c - (G->v_right * 40.0f)) + (G->v_forward * 600.0f), Ent (p), G->world);
			// VR_STT_Report("graze", stt_n == STL_IDLE && m.stl_state == STL_ALERT, sprintf("250 units off: state %g; 40 off: state %g", stt_n, m.stl_state));
			t0 = G->stt_n == G->cVR_OffHand;
			if (QI (t0))
			{
				t1 = E (m)->stl_state == G->TRUE_;
			}
			t0 = t0 && t1;
			bi::sprintf (qstr::n250_units_off_state_g_40, G->stt_n, E (m)->stl_state);
			qc::VR_STT_Report (qstr::graze, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(10);
			qc::VR_STT_Next (10.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 10)
	if (G->stt_step == 10.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// entity g = spawn();
			g_ = bi::spawn ().ofs ();
			// setmodel(g, "progs/gib1.mdl");
			bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
			// setsize(g, '-4 -4 -4', '4 4 4');
			bi::setsize (Ent (g_), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
			// traceline(m.origin, m.origin + v_forward * 120, TRUE, m);
			bi::traceline (E (m)->origin, E (m)->origin + (G->v_forward * 120.0f), G->TRUE_, Ent (m));
			// setorigin(g, trace_endpos - v_forward * 16);
			bi::setorigin (Ent (g_), G->trace_endpos - (G->v_forward * 16.0f));
			// g.stl_notice = STL_NOTICE_BODY;
			Ent (g_).set (&qfields::stl_notice, G->TRUE_);
			// stt_gib = g;
			G->stt_gib = Ent (g_);
			// g.think = SUB_Remove;
			Ent (g_).set (&qfields::think, G->SUB_Remove);
			// g.nextthink = time + 20;
			Ent (g_).set (&qfields::nextthink, G->time + 20.0f);
			// stt_at = g.origin;
			G->stt_at = E (g_)->origin;
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// if(t < 1.5) { return; }
		if (t < 1.5f)
		{
			return;
		}
		// VR_STT_Report("body_seen", m.stl_state == STL_ALERT, sprintf("state %g phase %g point %v (gib at %v)", m.stl_state, m.stl_phase, m.stl_point, stt_at));
		t0 = E (m)->stl_state == G->TRUE_;
		bi::sprintf (qstr::state_g_phase_g_point_v, E (m)->stl_state, E (m)->stl_phase, E (m)->stl_point, G->stt_at);
		qc::VR_STT_Report (qstr::body_seen, t0, game::Str (QI (F (OFS_RETURN))));
		// remove(stt_gib);
		bi::remove (G->stt_gib);
		// VR_STT_Next(11);
		qc::VR_STT_Next (11.0f);
		// return;
		return;
	}
	// if(stt_step == 11)
	if (G->stt_step == 11.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(TRUE);
			qc::VR_STT_Reset (G->TRUE_);
			// VR_Stealth_Alert(m, stt_phome + '0 0 0', STL_A_GRAZE, 2, FALSE);
			qc::VR_Stealth_Alert (Ent (m), G->stt_phome + glm::vec3 (0.0f, 0.0f, 0.0f), G->IID_WETSUIT_, 2.0f, G->cVR_OffHand);
			// stt_n = m.stl_state;
			G->stt_n = E (m)->stl_state;
			// cvar_set("vr_ai_enhanced", "0");
			bi::cvar_set (qstr::vr_ai_enhanced, qstr::n0);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// if(stt_stage == 1 && t > 0.2)
		if ((G->stt_stage == 1.0f) && (t > 0.200000003f))
		{
			// stt_v = m.stl_state;
			G->stt_v = E (m)->stl_state;
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// VR_STT_Stage(2);
			qc::VR_STT_Stage (2.0f);
			// return;
			return;
		}
		// if(stt_stage == 2 && t > 2)
		if ((G->stt_stage == 2.0f) && (t > 2.0f))
		{
			// stt_at_x = m.enemy == p;
			G->stt_at.x = E (m)->enemy.ofs () == p;
			// cvar_set("vr_ai_enhanced", "1");
			bi::cvar_set (qstr::vr_ai_enhanced, qstr::n1);
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// VR_STT_Stage(3);
			qc::VR_STT_Stage (3.0f);
			// return;
			return;
		}
		// if(stt_stage == 3 && t > 3)
		if ((G->stt_stage == 3.0f) && (t > 3.0f))
		{
			// VR_STT_Report("umbrella_switch", stt_n == STL_ALERT && stt_v == STL_IDLE && stt_at_x && m.enemy == world,
			t1 = G->stt_v == G->cVR_OffHand;
			t0 = ((G->stt_n == G->TRUE_) && t1) && G->stt_at.x;
			if (QI (t0))
			{
				t1 = E (m)->enemy == G->world;
			}
			t0 = t0 && t1;
			// sprintf("alert %g -> off: %g; off, dark, in front: hostile %g; on again: enemy %s", stt_n, stt_v, stt_at_x, m.enemy.classname));
			bi::sprintf (qstr::alert_g_off_g_off_dark, G->stt_n, G->stt_v, G->stt_at.x, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::umbrella_switch, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(12);
			qc::VR_STT_Next (12.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 12)
	if (G->stt_step == 12.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// traceline(m.origin, m.origin - v_forward * 250, TRUE, m);
			bi::traceline (E (m)->origin, E (m)->origin - (G->v_forward * 250.0f), G->TRUE_, Ent (m));
			// stt_at = trace_endpos + v_forward * 24;
			G->stt_at = G->trace_endpos + (G->v_forward * 24.0f);
			// stt_v = 9999;
			G->stt_v = 9999.0f;
			// stt_n = 0;
			G->stt_n = 0.0f;
			// VR_Stealth_Alert(m, stt_at, STL_N_PROP, 1, FALSE);
			qc::VR_Stealth_Alert (Ent (m), G->stt_at, G->VR_ATT_DAGGER_, 1.0f, G->cVR_OffHand);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// float d2 = vlen(m.origin - stt_at);
		d2 = qbi::vlen (E (m)->origin - G->stt_at);
		// if(stt_stage == 1)
		if (G->stt_stage == 1.0f)
		{
			// if(cvar_hget(cvarh_vr_stealth_debug) && time >= stt_n) { stt_n = time + 0.5; bprint(sprintf("stealthtest: t %.1f phase %g at %v yaw %.0f ideal %.0f goal %s flag
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_debug);
			t1 = G->time >= G->stt_n;
			if (t0 && t1)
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
			// stt_v = min(stt_v, d2);
			G->stt_v = qbi::min_ (G->stt_v, d2);
			// if(m.stl_phase == STL_RETURN || m.stl_state == STL_IDLE) { stt_n = t; VR_STT_Stage(2); }
			if (E (m)->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E (m)->stl_state == G->cVR_OffHand)
			{
				G->stt_n = t;
				qc::VR_STT_Stage (2.0f);
				// return;
				return;
			}
			// else if(t > 20) { VR_STT_Report("investigate", FALSE, sprintf("stuck in phase %g, nearest %.0f of %.0f", m.stl_phase, stt_v, vlen(stt_home - stt_at))); VR_STT_N
			if (t > 20.0f)
			{
				F (OFS_RETURN) = qbi::vlen (G->stt_home - G->stt_at);
				bi::sprintf (qstr::stuck_in_phase_g_nearest_0f, E (m)->stl_phase, G->stt_v, F (OFS_RETURN));
				qc::VR_STT_Report (qstr::investigate, G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))));
				qc::VR_STT_Next (13.0f);
			}
			// return;
			return;
		}
		// if(stt_stage == 2 && time >= stt_tick && m.stl_state != STL_IDLE)
		t1 = G->time >= G->stt_tick;
		t0 = (G->stt_stage == 2.0f) && t1;
		if (QI (t0))
		{
			t1 = E (m)->stl_state != G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// stt_tick = time + 2;
			G->stt_tick = G->time + 2.0f;
			// m.origin, vlen(m.origin - stt_home), m.goalentity.classname, m.goalentity.origin));
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt_home);
			t1 = E (m)->goalentity.bits ();
			bi::bprint (bi::sprintf (qstr::stealthtest_returning_t_0f_phase_g,
			                         t,
			                         E (m)->stl_phase,
			                         E (m)->origin,
			                         F (OFS_RETURN),
			                         E (E (m)->goalentity)->classname.bits (),
			                         E (QI (t1))->origin));
		}
		// if(stt_stage == 2 && (m.stl_state == STL_IDLE || t > 40))
		t0 = G->stt_stage == 2.0f;
		if (QI (t0))
		{
			t1 = (E (m)->stl_state == G->cVR_OffHand) || (t > 40.0f);
		}
		if (t0 && t1)
		{
			// VR_STT_Report("investigate", stt_v < 90 && m.stl_state == STL_IDLE && vlen(m.origin - stt_home) < 40,
			t0 = G->stt_v < 90.0f;
			if (QI (t0))
			{
				t1 = E (m)->stl_state == G->cVR_OffHand;
			}
			t0 = (t0 && t1) && qbi::vlen (E (m)->origin - G->stt_home) < 40.0f;
			// stt_v, vlen(stt_home - stt_at), stt_n, vlen(m.origin - stt_home), m.stl_state));
			t1 = qbi::vlen (G->stt_home - G->stt_at);
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt_home);
			bi::sprintf (qstr::came_within_0f_of_the_point, G->stt_v, t1, G->stt_n, F (OFS_RETURN), E (m)->stl_state);
			qc::VR_STT_Report (qstr::investigate, t0, game::Str (QI (F (OFS_RETURN))));
			// VR_STT_Next(13);
			qc::VR_STT_Next (13.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 13)
	if (G->stt_step == 13.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// cvar_set("vr_stealth_lose_time", "6");
			bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n6);
			// cvar_set("vr_stealth_lose_far", "0");
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
			// cvar_set("vr_stealth_chase_trail", "0");
			bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n0);
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// self = m;
			G->self = Ent (m);
			// self.enemy = p;
			game::self ().set (&qfields::enemy, Ent (p));
			// VR_Stealth_Found(); // (AD's FoundTarget for AD's monsters)
			qc::VR_Stealth_Found (game::self ());
			// self = os;
			G->self = Ent (os);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// if(stt_stage == 1 && t > 0.5)
		if ((G->stt_stage == 1.0f) && (t > 0.5f))
		{
			// entity hide = world;
			hide = G->world.ofs ();
			// for(entity it = findflags(world, flags, FL_ITEM); it; it = findflags(it, flags, FL_ITEM))
			it = bi::findflags (G->world, fld::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!it)
					break;
				// traceline(m.origin + m.view_ofs, it.origin + '0 0 24', TRUE, m);
				v0 = E (m)->origin + E (m)->view_ofs;
				bi::traceline (v0, E (it)->origin + glm::vec3 (0.0f, 0.0f, 24.0f), G->TRUE_, Ent (m));
				// if(vlen(it.origin - m.origin) > 800 && trace_fraction < 1)
				t0 = qbi::vlen (E (it)->origin - E (m)->origin) > 800.0f;
				if (t0 && (G->trace_fraction < 1.0f))
				{
					// hide = it;
					hide = it;
					// break;
					break;
				}
				// }
				it = bi::findflags (Ent (it), fld::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_).ofs ();
			}
			// if(!hide) { VR_STT_Report("lose_him", FALSE, "no hiding place found"); VR_STT_Next(14); return; }
			if (!hide)
			{
				qc::VR_STT_Report (qstr::lose_him, G->cVR_OffHand, qstr::no_hiding_place_found);
				qc::VR_STT_Next (14.0f);
				return;
			}
			// setorigin(p, hide.origin + '0 0 24');
			bi::setorigin (Ent (p), E (hide)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
			// VR_STT_Stage(2);
			qc::VR_STT_Stage (2.0f);
			// return;
			return;
		}
		// if(stt_stage == 2 && t > 7.5)
		t1 = t > 7.5f;
		if ((G->stt_stage == 2.0f) && t1)
		{
			// VR_STT_Report("lose_him", m.enemy == world && m.stl_state == STL_ALERT && vlen(m.stl_point - stt_phome) < 80,
			t0 = E (m)->enemy == G->world;
			if (QI (t0))
			{
				t1 = E (m)->stl_state == G->TRUE_;
			}
			t0 = (t0 && t1) && qbi::vlen (E (m)->stl_point - G->stt_phome) < 80.0f;
			// sprintf("enemy %s, state %g, looking %.0f from where it saw him last", m.enemy.classname, m.stl_state, vlen(m.stl_point - stt_phome)));
			t1 = E (m)->enemy.bits ();
			F (OFS_RETURN) = qbi::vlen (E (m)->stl_point - G->stt_phome);
			bi::sprintf (qstr::enemy_s_state_g_looking_0f, E (QI (t1))->classname.bits (), E (m)->stl_state, F (OFS_RETURN));
			qc::VR_STT_Report (qstr::lose_him, t0, game::Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_stealth_lose_time", "20");
			bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n20);
			// cvar_set("vr_stealth_lose_far", "1500");
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n1500);
			// cvar_set("vr_stealth_chase_trail", "1");
			bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
			// VR_STT_Next(14);
			qc::VR_STT_Next (14.0f);
		}
		// return;
		return;
	}
	// if(stt_step == 14)
	if (G->stt_step == 14.0f)
	{
		// VR_STT_Reset(FALSE);
		qc::VR_STT_Reset (G->cVR_OffHand);
		// bprint(sprintf("stealthtest: done, %g failed\n", stt_fails));
		bi::bprint (bi::sprintf (qstr::stealthtest_done_g_failed_nl, G->stt_fails));
		// stt_step = 0;
		G->stt_step = 0.0f;
		// cvar_set("vr_stealth_light_force", "-1");
		bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
		// return;
		return;
	}
	// if(stt_step == 20)
	if (G->stt_step == 20.0f)
	{
		// if(stt_stage == 0) { cvar_set("vr_stealth_light_force", "-1"); VR_STT_Stage(1); stt_n = 0; return; }
		if (G->stt_stage == 0.0f)
		{
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
			qc::VR_STT_Stage (1.0f);
			G->stt_n = 0.0f;
			return;
		}
		// if(time >= stt_n)
		if (G->time >= G->stt_n)
		{
			// stt_n = time + 0.5;
			G->stt_n = G->time + 0.5f;
			// vector hv = p.velocity;
			hv = E (p)->velocity;
			// hv_z = 0;
			hv.z = 0.0f;
			// bprint(sprintf("stealthtest: probe t %.1f speed %.0f light %.1f crouch %.2f", t, vlen(hv), VR_Stealth_LightOf(p),
			t0 = qbi::vlen (hv);
			F (OFS_RETURN) = qc::VR_Stealth_LightOf (Ent (p));
			// VR_Stealth_CrouchShare(p)));
			t1 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_Stealth_CrouchShare (Ent (p));
			bi::bprint (bi::sprintf (qstr::stealthtest_probe_t_1f_speed_0f, t, t0, t1, F (OFS_RETURN)));
			// bprint(sprintf(" eye %.1f stand %.1f vis %.2f move %.2f\n", p.headpos_z - p.absmin_z, p.stl_stand_eye, p.stl_vis,
			t0 = E (p)->headpos.z - E (p)->absmin.z;
			// VR_Stealth_MoveShare(p)));
			F (OFS_RETURN) = qc::VR_Stealth_MoveShare (Ent (p));
			bi::bprint (
			    bi::sprintf (qstr::eye_1f_stand_1f_vis_2f, t0, E (p)->stl_stand_eye, E (p)->stl_vis, F (OFS_RETURN)));
		}
		// if(t > 4) { stt_step = 0; }
		if (t > 4.0f)
		{
			G->stt_step = 0.0f;
		}
		// return;
		return;
	}
	// if(stt_step == 30)
	if (G->stt_step == 30.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset (G->TRUE_);
			qc::VR_STT_Stage (1.0f);
			return;
		}
		// if(stt_stage == 1 && t > 1.5)
		t1 = t > 1.5f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			// vector bm = flashlightbeam(p, 2);
			bm = bi::flashlightbeam (Ent (p), 2.0f);
			// VR_STT_Report("beam_on_its_back", m.stl_state == STL_ALERT && vlen(m.stl_point - flashlightbeam(p, 0)) < 1,
			t0 = E (m)->stl_state == G->TRUE_;
			if (QI (t0))
			{
				v0 = E (m)->stl_point;
				t1 = qbi::vlen (v0 - bi::flashlightbeam (Ent (p), 0.0f)) < 1.0f;
			}
			t0 = t0 && t1;
			// sprintf("lamp on %g range %.0f; state %g, point %.0f from the lens", bm_x, bm_y, m.stl_state, vlen(m.stl_point - flashlightbeam(p, 0))));
			v0 = E (m)->stl_point;
			F (OFS_RETURN) = qbi::vlen (v0 - bi::flashlightbeam (Ent (p), 0.0f));
			bi::sprintf (qstr::lamp_on_g_range_0f_state, bm.x, bm.y, E (m)->stl_state, F (OFS_RETURN));
			qc::VR_STT_Report (qstr::beam_on_its_back, t0, game::Str (QI (F (OFS_RETURN))));
			// bprint(sprintf("stealthtest: lens %v dir %v cos to it %.3f (cone %.3f)\n", flashlightbeam(p, 0), flashlightbeam(p, 1),
			v0 = bi::flashlightbeam (Ent (p), 0.0f);
			bi::flashlightbeam (Ent (p), 1.0f);
			// normalize((m.absmin + m.absmax) * 0.5 - flashlightbeam(p, 0)) * flashlightbeam(p, 1), bm_z));
			v1 = (E (m)->absmin + E (m)->absmax) * 0.5f;
			v2 = QV (OFS_RETURN);
			QSETV (OFS_RETURN, qbi::normalize (v1 - bi::flashlightbeam (Ent (p), 0.0f)));
			v1 = QV (OFS_RETURN);
			t0 = qdot (v1, bi::flashlightbeam (Ent (p), 1.0f));
			bi::bprint (bi::sprintf (qstr::stealthtest_lens_v_dir_v_cos, v0, v2, t0, bm.z));
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// VR_STT_Stage(2);
			qc::VR_STT_Stage (2.0f);
			// return;
			return;
		}
		// if(stt_stage == 2 && t > 4)
		if ((G->stt_stage == 2.0f) && (t > 4.0f))
		{
			// VR_STT_Report("beam_in_its_face", m.enemy == p, sprintf("enemy %s (the lens's glare in the dark)", m.enemy.classname));
			t0 = E (m)->enemy.ofs () == p;
			bi::sprintf (qstr::enemy_s_the_lens_s_glare, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT_Report (qstr::beam_in_its_face, t0, game::Str (QI (F (OFS_RETURN))));
			// stt_step = 0;
			G->stt_step = 0.0f;
			// cvar_set("vr_stealth_light_force", "-1");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
		}
		// return;
		return;
	}
	// if(stt_step == 24)
	if (G->stt_step == 24.0f)
	{
		// float b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0, b7 = 0, nall = 0;
		b0 = 0.0f;
		b1 = 0.0f;
		b2 = 0.0f;
		b3 = 0.0f;
		b4 = 0.0f;
		b5 = 0.0f;
		b6 = 0.0f;
		b7 = 0.0f;
		nall = 0.0f;
		// for(entity h = nextent(world); h; h = nextent(h))
		h = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!h)
				break;
			// if(!(h.flags & (FL_MONSTER | FL_ITEM)))
			if (!QI ((float)((int)E (h)->flags & (int)288.0f)))
			{
				// continue;
				// float l = stealthlight(h.origin + '0 0 8');
			}
			else
			{
				l = bi::stealthlight (E (h)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
				// nall = nall + 1;
				nall = nall + 1.0f;
				// if(l < 8) { b0++; } else if(l < 16) { b1++; } else if(l < 32) { b2++; } else if(l < 48) { b3++; }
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
					// else if(l < 64) { b4++; } else if(l < 96) { b5++; } else if(l < 128) { b6++; } else { b7++; }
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
					// }
				}
			}
			h = bi::nextent (Ent (h)).ofs ();
		}
		// bprint(sprintf("stealthtest: light %s: %g places: <8 %g, <16 %g, <32 %g, <48 %g", mapname, nall, b0, b1, b2, b3));
		bi::bprint (bi::sprintf (qstr::stealthtest_light_s_g_places_8, G->mapname, nall, b0, b1, b2, b3));
		// bprint(sprintf(", <64 %g, <96 %g, <128 %g, more %g\n", b4, b5, b6, b7));
		bi::bprint (bi::sprintf (qstr::n64_g_96_g_128_g, b4, b5, b6, b7));
		// stt_step = 0;
		G->stt_step = 0.0f;
		// return;
		return;
	}
	// if(stt_step == 60)
	if (G->stt_step == 60.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// if(time < 4.5)
			if (G->time < 4.5f)
			{
				// return; // (a new map's first seconds: props settling, their knocks unheard)
				return;
			}
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset (G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// traceline(m.origin, m.origin - v_forward * 200, TRUE, m);
			bi::traceline (E (m)->origin, E (m)->origin - (G->v_forward * 200.0f), G->TRUE_, Ent (m));
			// stt_at = trace_endpos + v_forward * 24;
			G->stt_at = G->trace_endpos + (G->v_forward * 24.0f);
			// stt_gib = VR_Crate_TestSpawn(stt_at, 1, 0, FALSE);
			G->stt_gib = qc::VR_Crate_TestSpawn (G->stt_at, 1.0f, 0.0f, G->cVR_OffHand);
			// stt_v = 9999;
			G->stt_v = 9999.0f;
			// VR_STT_Stage(1);
			qc::VR_STT_Stage (1.0f);
			// return;
			return;
		}
		// if(stt_stage == 1 && t > 1.5) { physicsblast((stt_gib.absmin + stt_gib.absmax) * 0.5 + '0 0 -6' + v_forward * 24, 300); VR_STT_Stage(2); return; }
		if ((G->stt_stage == 1.0f) && (t > 1.5f))
		{
			v0 = ((E (G->stt_gib)->absmin + E (G->stt_gib)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, -6.0f);
			bi::physicsblast (v0 + (G->v_forward * 24.0f), 300.0f);
			qc::VR_STT_Stage (2.0f);
			return;
		}
		// if(stt_stage >= 3) { stt_v = min(stt_v, vlen(m.origin - stt_at)); }
		if (G->stt_stage >= 3.0f)
		{
			G->stt_v = qbi::min_ (G->stt_v, qbi::vlen (E (m)->origin - G->stt_at));
		}
		// if(stt_stage == 2 && t > 1.5 && (m.stl_state == STL_ALERT || t > 5)) { stt_n = m.stl_state; stt_at = m.stl_point; VR_STT_Stage(3); return; } // (the crate may f
		t1 = t > 1.5f;
		t0 = (G->stt_stage == 2.0f) && t1;
		if (QI (t0))
		{
			t8 = t > 5.0f;
			t1 = (E (m)->stl_state == G->TRUE_) || t8;
		}
		if (t0 && t1)
		{
			G->stt_n = E (m)->stl_state;
			G->stt_at = E (m)->stl_point;
			qc::VR_STT_Stage (3.0f);
			return;
		}
		// if(stt_stage == 3 && (t > 45 || m.stl_phase == STL_SEARCH))
		t0 = G->stt_stage == 3.0f;
		if (QI (t0))
		{
			t1 = t > 45.0f || E (m)->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		if (t0 && t1)
		{
			// VR_STT_Report("crate_drop", stt_n == STL_ALERT && stt_v < 100, sprintf("state after the knock %g; came within %.0f of the knock it heard (the crate now %.0f fro
			t0 = (G->stt_n == G->TRUE_) && (G->stt_v < 100.0f);
			F (OFS_RETURN) = qbi::vlen (E (G->stt_gib)->origin - G->stt_at);
			bi::sprintf (qstr::state_after_the_knock_g_came, G->stt_n, G->stt_v, F (OFS_RETURN));
			qc::VR_STT_Report (qstr::crate_drop, t0, game::Str (QI (F (OFS_RETURN))));
			// stt_step = 0;
			G->stt_step = 0.0f;
			// cvar_set("vr_stealth_light_force", "-1");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1_2);
		}
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT_Report (game::Str (I (OFS_PARM0)), F (OFS_PARM1), game::Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_STT_Reset ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT_Reset (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT_Stage ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT_Stage (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT_Next (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT_FindWalled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT_FindWalled ();
}
void VR_Stealth_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stealth_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
