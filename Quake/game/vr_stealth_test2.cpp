// vr_stealth_test2.cpp -- the game code of QuakeC's vr_stealth_test2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_stealth.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_stealth_test2.h"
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
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT2_Report = 2156;
constexpr int VR_STT2_Stage = 2157;
constexpr int VR_STT2_End = 2158;
constexpr int VR_STT2_Spawn = 2159;
constexpr int VR_STT2_Calm = 2160;
constexpr int VR_STT2_Remove = 2161;
constexpr int VR_STT2_RemoveAll = 2162;
constexpr int VR_STT2_Room = 2163;
constexpr int VR_STT2_ClearWay = 2164;
constexpr int VR_STT2_Walled = 2165;
constexpr int VR_STT2_Way = 2166;
constexpr int VR_STT2_Ways = 2167;
constexpr int VR_STT2_Heard = 2168;
constexpr int VR_STT2_NoMissiles = 2169;
constexpr int VR_STT2_GunReach = 2170;
constexpr int VR_STT2_Kind = 2171;
constexpr int VR_STT2_Start = 2172;
constexpr int VR_STT2_Frame = 2173;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm behind_a_wall_0_8 {56010}; // "behind a wall (0.8)"
constexpr game::StrImm big_behind_a_wall {56021}; // "big: behind a wall"
constexpr game::StrImm big_far {56020}; // "big: far"
constexpr game::StrImm big_near {56019}; // "big: near"
constexpr game::StrImm blast_big {56022}; // "blast_big"
constexpr game::StrImm blast_small {56017}; // "blast_small"
constexpr game::StrImm client_s_lamp_on_g {56033}; // "client's lamp on %g"
constexpr game::StrImm client_s_lamp_on_g_range {56030}; // "client's lamp on %g range %.0f cone %.2f; host's on %g"
constexpr game::StrImm coop {56024}; // "coop"
constexpr game::StrImm coop_client_lamp_known {56029}; // "coop_client_lamp_known"
constexpr game::StrImm coop_client_lamp_lights_it {56040}; // "coop_client_lamp_lights_it"
constexpr game::StrImm coop_client_lamp_off_known {56032}; // "coop_client_lamp_off_known"
constexpr game::StrImm coop_client_light {56027}; // "coop_client_light"
constexpr game::StrImm coop_meter_client_lit {56034}; // "coop_meter_client_lit"
constexpr game::StrImm coop_meter_host_lit {56035}; // "coop_meter_host_lit"
constexpr game::StrImm damage_200_reach_0f {56023}; // "damage 200, reach %.0f"
constexpr game::StrImm damage_50_reach_0f {56018}; // "damage 50, reach %.0f"
constexpr game::StrImm echo_mark_lamp_toggled_by_the {56031}; // "echo MARK lamp toggled by the server;vr_flashlight_toggle\n"
constexpr game::StrImm echo_mark_told_to_quit_disconnect {56043}; // "echo MARK told to quit;disconnect;quit\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm far_1_2 {56009}; // "far (1.2)"
constexpr game::StrImm fought_the_other_g_the_third {56067}; // "fought the other %g (the third not drawn in %g); after: e..."
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm gun_g {56002}; // "gun_%g"
constexpr game::StrImm host_1f_client_1f {56028}; // "host %.1f, client %.1f"
constexpr game::StrImm idle {56055}; // "idle"
constexpr game::StrImm in_it_g_health_g_phase {56080}; // "in it %g; health %g, phase %g after %.1f s, %.0f from the..."
constexpr game::StrImm infighting {56066}; // "infighting"
constexpr game::StrImm it_died_or_went {56060}; // "it died or went"
constexpr game::StrImm kind_g {56059}; // "kind_%g"
constexpr game::StrImm liquid_edge {56073}; // "liquid_edge"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n1000 {55992}; // "1000"
constexpr game::StrImm n128 {56062}; // "128"
constexpr game::StrImm n1_2 {54853}; // "1"
constexpr game::StrImm n256 {55991}; // "256"
constexpr game::StrImm n3f {56001}; // "%.3f"
constexpr game::StrImm near_0_8 {56008}; // "near (0.8)"
constexpr game::StrImm no_alert_monster_after_the_load {56052}; // "no Alert monster after the load"
constexpr game::StrImm no_room_0f_units {56003}; // "no room (%.0f units)"
constexpr game::StrImm no_second_player {56025}; // "no second player"
constexpr game::StrImm no_shot_the_trigger_pulled {56006}; // "no shot (the trigger pulled?)"
constexpr game::StrImm nobody {54254}; // "nobody"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm phase_after_the_load_g_came {56054}; // "phase after the load %g; came within %.0f of the point; %..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_dark_in_front_idle_g {56063}; // "%s: dark in front idle %g; a knock: alert %g (phase %g); ..."
constexpr game::StrImm s_left_to_quake_s_ai {56061}; // "%s: left to Quake's AI (class %g, flyer or swimmer %g, do..."
constexpr game::StrImm saveload {56051}; // "saveload"
constexpr game::StrImm skip_no_dry_floor_found_beside {56078}; // "SKIP: no dry floor found beside the pool"
constexpr game::StrImm skip_no_lava_or_slime_on {56074}; // "SKIP: no lava or slime on this map"
constexpr game::StrImm small_behind_a_wall_0_8 {56016}; // "small: behind a wall (0.8)"
constexpr game::StrImm small_far_1_2 {56015}; // "small: far (1.2)"
constexpr game::StrImm small_near_0_8 {56014}; // "small: near (0.8)"
constexpr game::StrImm spotted_s_after_2f_s_the {56036}; // "spotted %s after %.2f s (the lit one: %s)"
constexpr game::StrImm state_g_its_point_0f_from {56041}; // "state %g, its point %.0f from the client's lens (lamp on %g)"
constexpr game::StrImm stealthtest_blasts_reach_x_2f_room {56013}; // "stealthtest: blasts: reach x%.2f, room %.0f\n"
constexpr game::StrImm stealthtest_coop_host_light_1f_the {56026}; // "stealthtest: coop: host light %.1f (the host's view %.1f)..."
constexpr game::StrImm stealthtest_done_g_failed_nl {56042}; // "stealthtest: done, %g failed\n"
constexpr game::StrImm stealthtest_gun_g_reach_0f_x {56004}; // "stealthtest: gun %g: reach %.0f x%.2f = %.0f, room %.0f\n"
constexpr game::StrImm stealthtest_gun_ready_nl {56005}; // "stealthtest: gun ready\n"
constexpr game::StrImm stealthtest_horde_done_g_idle_g {56049}; // "stealthtest: horde done: %g idle, %g alert, %g hostile\n"
constexpr game::StrImm stealthtest_horde_g_grunts_nl {56046}; // "stealthtest: horde: %g grunts\n"
constexpr game::StrImm stealthtest_horde_ready_nl {56048}; // "stealthtest: horde ready\n"
constexpr game::StrImm stealthtest_kind_g_not_installed_nl {56058}; // "stealthtest: kind %g: not installed\n"
constexpr game::StrImm stealthtest_kinds_done_g_failed_nl {56057}; // "stealthtest: kinds done, %g failed\n"
constexpr game::StrImm stealthtest_liquid_g_at_v_the {56079}; // "stealthtest: liquid (%g) at %v, the grunt at %v, the poin..."
constexpr game::StrImm stealthtest_no_walled_place_found_nl {56011}; // "stealthtest:   no walled place found\n"
constexpr game::StrImm stealthtest_s_0f_units_off_heard {55998}; // "stealthtest:   %s %.0f units off: heard %g (its way x%.2f..."
constexpr game::StrImm stealthtest_s_s_s_nl {55990}; // "stealthtest: %s %s %s\n"
constexpr game::StrImm stealthtest_saveload_after_state_g_phase {
    56053}; // "stealthtest: saveload: after: state %g phase %g at %v, po..."
constexpr game::StrImm stealthtest_saveload_before_state_g {56050}; // "stealthtest: saveload: before: state %g phase %g at %v, p..."
constexpr game::StrImm stealthtest_the_shot_s_noise_reach {56007}; // "stealthtest:   the shot's noise: reach %.0f (x%.2f: %.0f;..."
constexpr game::StrImm stealthtest_the_third_heard_g_kind {56065}; // "stealthtest:   the third heard %g, kind %g from %s (its s..."
constexpr game::StrImm still_alert {56056}; // "still alert"
constexpr game::StrImm stl_marker {55939}; // "stl_marker"
constexpr game::StrImm the_client {56038}; // "the client"
constexpr game::StrImm the_host {56037}; // "the host"
constexpr game::StrImm vr_flashlight_toggle_nl {56039}; // "vr_flashlight_toggle\n"
constexpr game::StrImm vr_stealth_light_force {53221}; // "vr_stealth_light_force"
constexpr game::StrImm vr_stealth_noise_blasts {53231}; // "vr_stealth_noise_blasts"
constexpr game::StrImm vr_stealth_noise_guns {53232}; // "vr_stealth_noise_guns"
constexpr game::StrImm vr_stealth_share_near {53247}; // "vr_stealth_share_near"
constexpr game::StrImm vr_stealth_share_view {53248}; // "vr_stealth_share_view"
constexpr game::StrImm weapon_g_reach_0f {56012}; // "weapon %g, reach %.0f"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_stealth_test2.qc:42
void VR_STT2_Report (Str xName, float xPass, Str xInfo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Report);
	int ternary;
	// if(!xPass)
	if (!QI (xPass))
	{
		// stt2_fails = stt2_fails + 1;
		G->stt2_fails = G->stt2_fails + 1.0f;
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

// vr_stealth_test2.qc:51
void VR_STT2_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Stage);
	// stt2_stage = xStage;
	G->stt2_stage = xStage;
	// stt2_t0 = time;
	G->stt2_t0 = G->time;
	// };
}

// vr_stealth_test2.qc:57
void VR_STT2_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_End);
	// stt2_step = 0;
	G->stt2_step = 0.0f;
	// cvar_set("vr_stealth_light_force", "-1");
	bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1);
	// cvar_set("vr_stealth_share_near", "256");
	bi::cvar_set (qstr::vr_stealth_share_near, qstr::n256);
	// cvar_set("vr_stealth_share_view", "1000");
	bi::cvar_set (qstr::vr_stealth_share_view, qstr::n1000);
	// cvar_set("vr_stealth_noise_guns", "1");
	bi::cvar_set (qstr::vr_stealth_noise_guns, qstr::n1_2);
	// cvar_set("vr_stealth_noise_blasts", "1");
	bi::cvar_set (qstr::vr_stealth_noise_blasts, qstr::n1_2);
	// };
}

// vr_stealth_test2.qc:68
Ent VR_STT2_Spawn (glm::vec3 at, float yaw, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Spawn);
	int e;
	// entity e = VR_Test_Spawn(world, xKind, at, -1);
	e = qc::VR_Test_Spawn (G->world, xKind, at, -1.0f).ofs ();
	// if(!e)
	if (!e)
	{
		// return world;
		return G->world;
	}
	// e.angles_y = yaw;
	QSETF (e, fld::angles_y, 168001, yaw);
	// return e;
	return Ent (e);
}

// vr_stealth_test2.qc:80
void VR_STT2_Calm (Ent m, float yaw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Calm);
	// if(m == world)
	if (m == G->world)
	{
		// return;
		return;
	}
	// m.enemy = m.oldenemy = m.goalentity = m.movetarget = world;
	m.set (&qfields::movetarget, G->world);
	m.set (&qfields::goalentity, G->world);
	m.set (&qfields::oldenemy, G->world);
	m.set (&qfields::enemy, G->world);
	// m.stl_state = STL_IDLE;
	m.set (&qfields::stl_state, 0.0f);
	// m.stl_phase = 0;
	m.set (&qfields::stl_phase, 0.0f);
	// m.stl_meter = 0;
	m.set (&qfields::stl_meter, 0.0f);
	// m.stl_wary = 0;
	m.set (&qfields::stl_wary, 0.0f);
	// m.stl_lit = 0;
	m.set (&qfields::stl_lit, 0.0f);
	// m.stl_settle = 0;
	m.set (&qfields::stl_settle, 0.0f);
	// m.stl_heard = 0;
	m.set (&qfields::stl_heard, 0.0f);
	// m.stl_suspect = world;
	m.set (&qfields::stl_suspect, G->world);
	// m.health = 500;
	m.set (&qfields::health, 500.0f);
	// m.velocity = '0 0 0';
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.angles = '0 1 0' * yaw;
	m.set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	// m.ideal_yaw = yaw;
	m.set (&qfields::ideal_yaw, yaw);
	// m.attack_finished = time + 1;
	m.set (&qfields::attack_finished, G->time + 1.0f);
	// m.pain_finished = 0;
	m.set (&qfields::pain_finished, 0.0f);
	// entity os = self;
	// self = m;
	const SelfScope selfScope (m);
	// self.pausetime = 99999999;
	game::self ().set (&qfields::pausetime, 100000000.0f);
	// self.th_stand();
	QCALLD (E (G->self)->th_stand);
	// self = os;
	// };
}

// vr_stealth_test2.qc:108
void VR_STT2_Remove (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Remove);
	float t0;
	int t1 = I (80712); // (read before written on a path: the VM's slot)
	// if(m != world && m.classname != "")
	t0 = m != G->world;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (m)->classname, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// if(m.stl_marker != world && m.stl_marker.classname == "stl_marker")
		t0 = E (m)->stl_marker != G->world;
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker));
		}
		if (t0 && QF (t1))
		{
			// remove(m.stl_marker);
			bi::remove (E (m)->stl_marker);
		}
		// remove(m);
		bi::remove (m);
	}
	// };
}

// vr_stealth_test2.qc:120
void VR_STT2_RemoveAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_RemoveAll);
	// VR_STT2_Remove(stt2_m1);
	qc::VR_STT2_Remove (G->stt2_m1);
	// VR_STT2_Remove(stt2_m2);
	qc::VR_STT2_Remove (G->stt2_m2);
	// VR_STT2_Remove(stt2_m3);
	qc::VR_STT2_Remove (G->stt2_m3);
	// VR_STT2_Remove(stt2_m4);
	qc::VR_STT2_Remove (G->stt2_m4);
	// stt2_m1 = stt2_m2 = stt2_m3 = stt2_m4 = world;
	G->stt2_m4 = G->world;
	G->stt2_m3 = G->world;
	G->stt2_m2 = G->world;
	G->stt2_m1 = G->world;
	// };
}

// vr_stealth_test2.qc:130
float VR_STT2_Room (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Room);
	float t0;
	bool t1;
	// tracebox(at, '-16 -16 -24', '16 16 40', at, TRUE, world);
	bi::tracebox (at, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f), at, G->TRUE_, G->world);
	// return !trace_startsolid && !trace_allsolid && pointcontents(at) == CONTENT_EMPTY;
	t1 = !G->trace_allsolid;
	t0 = (!G->trace_startsolid) && t1;
	if (QI (t0))
	{
		t1 = bi::pointcontents (at) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	return t0 && t1;
}

// vr_stealth_test2.qc:138
float VR_STT2_ClearWay (glm::vec3 org, glm::vec3 away, float xMax)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_ClearWay);
	float best, pass, a, len, t1;
	glm::vec3 d;
	bool t0;
	// float best = 0;
	best = 0.0f;
	// for(float pass = 0; pass < 2 && best < 200; pass++)
	pass = 0.0f;
	for (;;)
	{
		frame.loop ();
		t1 = best < 200.0f;
		if (!((pass < 2.0f) && t1))
			break;
		// for(float a = 0; a < 360; a = a + 22.5)
		a = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(a < 360.0f))
				break;
			// makevectors('0 1 0' * a);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			// vector d = v_forward;
			d = G->v_forward;
			// if(pass == 0 && d * away > -0.1)
			t0 = pass == 0.0f;
			if (t0)
			{
				t1 = qdot (d, away) > -0.100000001f;
			}
			if (t0 && t1)
			{
				// continue;
				// tracebox(org, '-16 -16 -24', '16 16 40', org + d * xMax, TRUE, world);
			}
			else
			{
				bi::tracebox (org,
				              glm::vec3 (-16.0f, -16.0f, -24.0f),
				              glm::vec3 (16.0f, 16.0f, 40.0f),
				              org + (d * xMax),
				              G->TRUE_,
				              G->world);
				// float len = trace_fraction * xMax;
				len = G->trace_fraction * xMax;
				// if(len > best)
				if (len > best)
				{
					// best = len;
					best = len;
					// stt2_dir = d;
					G->stt2_dir = d;
				}
				// }
			}
			a = a + 22.5f;
		}
		// }
		pass = pass + 1.0f;
	}
	// return best;
	return best;
}

// vr_stealth_test2.qc:164
float VR_STT2_Walled (glm::vec3 org, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Walled);
	float a;
	glm::vec3 at;
	// for(float a = 0; a < 360; a = a + 11.25)
	a = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(a < 360.0f))
			break;
		// makevectors('0 1 0' * a);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
		// vector at = org + v_forward * xDist;
		at = org + (G->v_forward * xDist);
		// traceline(org, at, TRUE, world);
		bi::traceline (org, at, G->TRUE_, G->world);
		// if(trace_fraction >= 1 || !VR_STT2_Room(at))
		if (G->trace_fraction >= 1.0f || !qc::VR_STT2_Room (at))
		{
			// continue;
			// stt2_at = at;
		}
		else
		{
			G->stt2_at = at;
			// return TRUE;
			return G->TRUE_;
			// }
		}
		a = a + 11.25f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_stealth_test2.qc:186
glm::vec3 VR_STT2_Way (Ent m, glm::vec3 org, Ent src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Way);
	glm::vec3 v0, v1;
	// if(m == world)
	if (m == G->world)
	{
		// return '0 0 0';
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// return '1 0 0' * VR_Stealth_NoisePath(org, m, src) + '0 1 0' * vlen(m.origin + m.view_ofs - org);
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::VR_Stealth_NoisePath (org, m, src);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::vlen ((E (m)->origin + E (m)->view_ofs) - org);
	return v0 + v1;
}

// vr_stealth_test2.qc:195
void VR_STT2_Ways (glm::vec3 org, Ent src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Ways);
	// stt2_way1 = VR_STT2_Way(stt2_m1, org, src);
	G->stt2_way1 = qc::VR_STT2_Way (G->stt2_m1, org, src);
	// stt2_way2 = VR_STT2_Way(stt2_m2, org, src);
	G->stt2_way2 = qc::VR_STT2_Way (G->stt2_m2, org, src);
	// stt2_way3 = VR_STT2_Way(stt2_m3, org, src);
	G->stt2_way3 = qc::VR_STT2_Way (G->stt2_m3, org, src);
	// };
}

// vr_stealth_test2.qc:204
float VR_STT2_Heard (Ent m, Str xName, glm::vec3 xWay, Ent src, float xKind, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Heard);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float heard, d, f, reach, should, t0;
	// float heard = m.stl_heard >= stt2_x && m.stl_heard_kind == xKind && m.stl_heard_src == src;
	t0 = E (m)->stl_heard >= G->stt2_x;
	if (QI (t0))
	{
		t1 = E (m)->stl_heard_kind == xKind;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (m)->stl_heard_src == src;
	}
	heard = t0 && t1;
	// float d = xWay_y;
	d = xWay.y;
	// float f = xWay_x;
	f = xWay.x;
	// float reach = stt2_r * VR_Stealth_Hearing(m) * f;
	F (OFS_RETURN) = qc::VR_Stealth_Hearing (m);
	reach = (G->stt2_r * F (OFS_RETURN)) * f;
	// float should = reach >= d;
	should = reach >= d;
	// heard, f, reach, xWant));
	bi::bprint (bi::sprintf (qstr::stealthtest_s_0f_units_off_heard, xName, d, heard, f, reach, xWant));
	// return heard == should && (xWant < 0 || heard == xWant);
	t0 = heard == should;
	if (QI (t0))
	{
		t1 = (xWant < 0.0f) || (heard == xWant);
	}
	return t0 && t1;
}

// vr_stealth_test2.qc:217
void VR_STT2_NoMissiles (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_NoMissiles);
	int e, e_77501;
	// for(entity e = find(world, classname, "missile"); e; e = find(e, classname, "missile"))
	e = bi::find (G->world, fld::classname, qstr::missile).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.owner == p) { remove(e); }
		if (E (e)->owner == p)
		{
			bi::remove (Ent (e));
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::missile).ofs ();
	}
	// for(entity e = find(world, classname, "grenade"); e; e = find(e, classname, "grenade"))
	e_77501 = bi::find (G->world, fld::classname, qstr::grenade).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e_77501)
			break;
		// if(e.owner == p) { remove(e); }
		if (E (e_77501)->owner == p)
		{
			bi::remove (Ent (e_77501));
		}
		// }
		e_77501 = bi::find (Ent (e_77501), fld::classname, qstr::grenade).ofs ();
	}
	// };
}

// vr_stealth_test2.qc:229
float VR_STT2_GunReach (float xWeapon)
{
	const FnFrame frame (fnum::VR_STT2_GunReach);
	bool t0;
	// if(xWeapon == WID_SHOTGUN) { return 1100; }
	if (xWeapon == 4.0f)
	{
		return 1100.0f;
	}
	// if(xWeapon == WID_SUPER_SHOTGUN) { return 1300; }
	if (xWeapon == 5.0f)
	{
		return 1300.0f;
	}
	// if(xWeapon == WID_NAILGUN) { return 800; }
	if (xWeapon == 6.0f)
	{
		return 800.0f;
	}
	// if(xWeapon == WID_NAILPISTOL) { return 700; }
	if (xWeapon == 29.0f)
	{
		return 700.0f;
	}
	// if(xWeapon == WID_FLAREGUN) { return 600; }
	if (xWeapon == 30.0f)
	{
		return 600.0f;
	}
	// if(xWeapon == WID_REVOLVER) { return 1200; }
	if (xWeapon == 31.0f)
	{
		return 1200.0f;
	}
	// if(xWeapon == WID_SUPER_NAILGUN) { return 900; }
	if (xWeapon == 7.0f)
	{
		return 900.0f;
	}
	// if(xWeapon == WID_GRENADE_LAUNCHER || xWeapon == WID_PROXIMITY_GUN) { return 600; }
	if ((xWeapon == 8.0f) || (xWeapon == 9.0f))
	{
		return 600.0f;
	}
	// if(xWeapon == WID_ROCKET_LAUNCHER || xWeapon == WID_LIGHTNING || xWeapon == WID_LASER_CANNON) { return 900; }
	t0 = (xWeapon == 10.0f) || (xWeapon == 11.0f);
	if (t0 || (xWeapon == 12.0f))
	{
		return 900.0f;
	}
	// if(xWeapon == WID_CHAINSAW) { return 700; }
	if (xWeapon == 14.0f)
	{
		return 700.0f;
	}
	// if(xWeapon == WID_GRAPPLE) { return 250; }
	if (xWeapon == 1.0f)
	{
		return 250.0f;
	}
	// return 1000;
	return 1000.0f;
}

// vr_stealth_test2.qc:246
float VR_STT2_Kind (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Kind);
	float n, ternary;
	// float n = cvar_hget(cvarh_vr_stealth_test_kinds);
	n = qbi::cvar_hget (G->cvarh_vr_stealth_test_kinds);
	// if(n > 0)
	if (n > 0.0f)
	{
		// return i == 0 ? n : -1;
		if (i == 0.0f)
		{
			ternary = n;
			return ternary;
		}
		ternary = -1.0f;
		return ternary;
	}
	// if(i == 0) { return 0; } if(i == 1) { return 1; } if(i == 2) { return 2; } if(i == 3) { return 3; }
	if (i == 0.0f)
	{
		return 0.0f;
	}
	if (i == 1.0f)
	{
		return 1.0f;
	}
	if (i == 2.0f)
	{
		return 2.0f;
	}
	if (i == 3.0f)
	{
		return 3.0f;
	}
	// if(i == 4) { return 4; } if(i == 5) { return 5; } if(i == 6) { return 6; } if(i == 7) { return 7; }
	if (i == 4.0f)
	{
		return 4.0f;
	}
	if (i == 5.0f)
	{
		return 5.0f;
	}
	if (i == 6.0f)
	{
		return 6.0f;
	}
	if (i == 7.0f)
	{
		return 7.0f;
	}
	// if(i == 8) { return 8; } if(i == 9) { return 9; } if(i == 10) { return 10; } if(i == 11) { return 11; }
	if (i == 8.0f)
	{
		return 8.0f;
	}
	if (i == 9.0f)
	{
		return 9.0f;
	}
	if (i == 10.0f)
	{
		return 10.0f;
	}
	if (i == 11.0f)
	{
		return 11.0f;
	}
	// if(i == 12) { return 12; } if(i == 13) { return 13; } if(i == 14) { return 14; } if(i == 15) { return 15; }
	if (i == 12.0f)
	{
		return 12.0f;
	}
	if (i == 13.0f)
	{
		return 13.0f;
	}
	if (i == 14.0f)
	{
		return 14.0f;
	}
	if (i == 15.0f)
	{
		return 15.0f;
	}
	// if(i == 16) { return 16; } if(i == 17) { return 17; } if(i == 18) { return 18; } if(i == 19) { return 20; }
	if (i == 16.0f)
	{
		return 16.0f;
	}
	if (i == 17.0f)
	{
		return 17.0f;
	}
	if (i == 18.0f)
	{
		return 18.0f;
	}
	if (i == 19.0f)
	{
		return 20.0f;
	}
	// if(i == 20) { return 30; } if(i == 21) { return 31; } if(i == 22) { return 32; } if(i == 23) { return 33; }
	if (i == 20.0f)
	{
		return 30.0f;
	}
	if (i == 21.0f)
	{
		return 31.0f;
	}
	if (i == 22.0f)
	{
		return 32.0f;
	}
	if (i == 23.0f)
	{
		return 33.0f;
	}
	// if(i == 24) { return 34; } if(i == 25) { return 35; } if(i == 26) { return 36; }
	if (i == 24.0f)
	{
		return 34.0f;
	}
	if (i == 25.0f)
	{
		return 35.0f;
	}
	if (i == 26.0f)
	{
		return 36.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_stealth_test2.qc:266
void VR_STT2_Start (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Start);
	// stt2_p = VR_Player();
	G->stt2_p = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	// stt2_phome = stt2_p.origin;
	G->stt2_phome = E (G->stt2_p)->origin;
	// stt2_fails = 0;
	G->stt2_fails = 0.0f;
	// stt2_step = xAsk;
	G->stt2_step = xAsk;
	// stt2_kind_i = 0;
	G->stt2_kind_i = 0.0f;
	// stt2_v = 0;
	G->stt2_v = 0.0f;
	// VR_STT2_Stage(0);
	qc::VR_STT2_Stage (0.0f);
	// if(xAsk == 131)
	if (xAsk == 131.0f)
	{
		// VR_STT6_Start();
		qc::VR_STT6_Start ();
	}
	// if(xAsk >= 132 && xAsk <= 134)
	if ((xAsk >= 132.0f) && (xAsk <= 134.0f))
	{
		// VR_STT7_Start();
		qc::VR_STT7_Start ();
	}
	// };
}

// vr_stealth_test2.qc:291
void VR_STT2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Frame);
	float t, base, room, yaw, loud, ok, room1, yaw1, okSmall, okBig, room2, lit2, ternary, ternary_77530, want_77549,
	    ternary_77550, n, ring, a2, k, awake, alert, idle, kind, applies, fly, dormant, ternary_77571, gy, gz, c,
	    placed, a3, dd, fc, roomBack, fc2, t0, t1, t2;
	int p, os, m, b, b2, p2, want, ternary_77535, ternary_77536, ternary_77537, ternary_77538, ternary_77539, g_, h, h2,
	    h3, e, ternary_77566;
	glm::vec3 aim, blastAt, beam, beam1, beamOff, lens, dir, beam2, at2, q, pool, at3, floor, back, v0;
	// if(stt2_step >= 110 && stt2_step < 120)
	if ((G->stt2_step >= 110.0f) && (G->stt2_step < 120.0f))
	{
		// VR_STT3_Frame();
		qc::VR_STT3_Frame ();
		// return;
		return;
	}
	// if(stt2_step >= 120 && stt2_step < 130)
	if ((G->stt2_step >= 120.0f) && (G->stt2_step < 130.0f))
	{
		// VR_STT4_Frame();
		qc::VR_STT4_Frame ();
		// return;
		return;
	}
	// if(stt2_step == 130)
	if (G->stt2_step == 130.0f)
	{
		// VR_STT5_Frame();
		qc::VR_STT5_Frame ();
		// return;
		return;
	}
	// if(stt2_step == 131)
	if (G->stt2_step == 131.0f)
	{
		// VR_STT6_Frame();
		qc::VR_STT6_Frame ();
		// return;
		return;
	}
	// if(stt2_step >= 132 && stt2_step <= 134)
	t1 = G->stt2_step <= 134.0f;
	if ((G->stt2_step >= 132.0f) && t1)
	{
		// VR_STT7_Frame();
		qc::VR_STT7_Frame ();
		// return;
		return;
	}
	// entity p = stt2_p;
	p = G->stt2_p.ofs ();
	// float t = time - stt2_t0;
	t = G->time - G->stt2_t0;
	// entity os = self;
	os = G->self.ofs ();
	// if(stt2_step == 100)
	if (G->stt2_step == 100.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// makevectors(VRGetWeaponFireRot(cVR_MainHand));
			bi::makevectors (qc::VRGetWeaponFireRot (game::self (), G->TRUE_));
			// vector aim = v_forward;
			aim = G->v_forward;
			// aim_z = 0;
			aim.z = 0.0f;
			// float base = VR_STT2_GunReach(p.weapon);
			base = qc::VR_STT2_GunReach (E (p)->weapon);
			// float room = VR_STT2_ClearWay(p.origin, normalize(aim), 1400);
			QSETV (OFS_RETURN, qbi::normalize (aim));
			room = qc::VR_STT2_ClearWay (E (p)->origin, QV (OFS_RETURN), 1400.0f);
			// stt2_s = min(1, (room - 48) / (1.25 * base));
			G->stt2_s = qbi::min_ (1.0f, (room - 48.0f) / (1.25f * base));
			// cvar_set("vr_stealth_noise_guns", sprintf("%.3f", stt2_s));
			bi::sprintf (qstr::n3f, G->stt2_s);
			bi::cvar_set (qstr::vr_stealth_noise_guns, Str (QI (F (OFS_RETURN))));
			// stt2_s = cvar_hget(cvarh_vr_stealth_noise_guns);
			G->stt2_s = qbi::cvar_hget (G->cvarh_vr_stealth_noise_guns);
			// if(stt2_s < 0.08)
			if (G->stt2_s < 0.0799999982f)
			{
				// VR_STT2_Report(sprintf("gun_%g", p.weapon), FALSE, sprintf("no room (%.0f units)", room));
				bi::sprintf (qstr::gun_g, E (p)->weapon);
				t0 = F (OFS_RETURN);
				bi::sprintf (qstr::no_room_0f_units, room);
				qc::VR_STT2_Report (Str (QI (t0)), G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
				// VR_STT2_End();
				qc::VR_STT2_End ();
				// return;
				return;
			}
			// stt2_r = base * stt2_s;
			G->stt2_r = base * G->stt2_s;
			// cvar_set("vr_stealth_share_near", "0");
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			// cvar_set("vr_stealth_share_view", "0");
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// float yaw = vectoyaw(-stt2_dir);
			yaw = bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir);
			// stt2_m1 = VR_STT2_Spawn(p.origin + stt2_dir * 0.8 * stt2_r + '0 0 8', yaw, 0);
			G->stt2_m1 = qc::VR_STT2_Spawn ((E (p)->origin + ((G->stt2_dir * 0.800000012f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw,
			                                0.0f);
			// stt2_m2 = VR_STT2_Spawn(p.origin + stt2_dir * 1.2 * stt2_r + '0 0 8', yaw, 0);
			G->stt2_m2 = qc::VR_STT2_Spawn ((E (p)->origin + ((G->stt2_dir * 1.20000005f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw,
			                                0.0f);
			// stt2_m3 = world;
			G->stt2_m3 = G->world;
			// if(VR_STT2_Walled(p.origin, 0.8 * stt2_r))
			t0 = qc::VR_STT2_Walled (E (p)->origin, 0.800000012f * G->stt2_r) != 0.0f;
			if (QI (t0))
			{
				// stt2_m3 = VR_STT2_Spawn(stt2_at + '0 0 8', yaw, 0);
				G->stt2_m3 = qc::VR_STT2_Spawn (G->stt2_at + glm::vec3 (0.0f, 0.0f, 8.0f), yaw, 0.0f);
			}
			// stt2_w = p.stl_shot_time;
			G->stt2_w = E (p)->stl_shot_time;
			// bprint(sprintf("stealthtest: gun %g: reach %.0f x%.2f = %.0f, room %.0f\n", p.weapon, base, stt2_s, stt2_r, room));
			bi::bprint (bi::sprintf (qstr::stealthtest_gun_g_reach_0f_x, E (p)->weapon, base, G->stt2_s, G->stt2_r, room));
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 && t > 0.5)
		if ((G->stt2_stage == 1.0f) && (t > 0.5f))
		{
			// VR_STT2_Calm(stt2_m1, stt2_m1.angles_y);
			qc::VR_STT2_Calm (G->stt2_m1, E (G->stt2_m1)->angles.y);
			// VR_STT2_Calm(stt2_m2, stt2_m2.angles_y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
			// VR_STT2_Calm(stt2_m3, stt2_m3.angles_y);
			qc::VR_STT2_Calm (G->stt2_m3, E (G->stt2_m3)->angles.y);
			// stt2_x = time;
			G->stt2_x = G->time;
			// bprint("stealthtest: gun ready\n");
			bi::bprint (qstr::stealthtest_gun_ready_nl);
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// if(p.stl_shot_time > stt2_w)
			if (E (p)->stl_shot_time > G->stt2_w)
			{
				// stt2_v = time;
				G->stt2_v = G->time;
				// VR_STT2_Ways(p.origin, p);
				qc::VR_STT2_Ways (E (p)->origin, Ent (p));
				// VR_STT2_NoMissiles(p);
				qc::VR_STT2_NoMissiles (Ent (p));
				// VR_STT2_Stage(3);
				qc::VR_STT2_Stage (3.0f);
				// return;
				return;
			}
			// else if(t > 5)
			if (t > 5.0f)
			{
				// VR_STT2_Report(sprintf("gun_%g", p.weapon), FALSE, "no shot (the trigger pulled?)");
				F (OFS_PARM0) = bi::sprintf (qstr::gun_g, E (p)->weapon).bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				I (OFS_PARM2) = qstr::no_shot_the_trigger_pulled.id ();
				QCPP_CALL (168596, 3, qct::VR_STT2_Report);
				// VR_STT2_RemoveAll();
				qc::VR_STT2_RemoveAll ();
				// VR_STT2_End();
				qc::VR_STT2_End ();
			}
			// return;
			return;
		}
		// if(stt2_stage == 3)
		if (G->stt2_stage == 3.0f)
		{
			// VR_STT2_NoMissiles(p);
			qc::VR_STT2_NoMissiles (Ent (p));
			// if(t < 0.3)
			if (t < 0.300000012f)
			{
				// return;
				return;
			}
			// float loud = p.stl_loud / stt2_s;
			loud = E (p)->stl_loud / G->stt2_s;
			// VR_STT2_GunReach(p.weapon)));
			F (OFS_RETURN) = qc::VR_STT2_GunReach (E (p)->weapon);
			bi::bprint (
			    bi::sprintf (qstr::stealthtest_the_shot_s_noise_reach, E (p)->stl_loud, G->stt2_s, loud, F (OFS_RETURN)));
			// float ok = fabs(loud - VR_STT2_GunReach(p.weapon)) < 2;
			ok = qbi::fabs (loud - qc::VR_STT2_GunReach (E (p)->weapon)) < 2.0f;
			// ok = (VR_STT2_Heard(stt2_m1, "near (0.8)", stt2_way1, p, STL_N_GUN, 1) && ok);
			t0 = qc::VR_STT2_Heard (G->stt2_m1, qstr::near_0_8, G->stt2_way1, Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
			ok = t0 && ok;
			// ok = (VR_STT2_Heard(stt2_m2, "far (1.2)", stt2_way2, p, STL_N_GUN, 0) && ok);
			t0 = qc::VR_STT2_Heard (G->stt2_m2, qstr::far_1_2, G->stt2_way2, Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f);
			ok = t0 && ok;
			// if(stt2_m3 != world)
			if (G->stt2_m3 != G->world)
			{
				// ok = (VR_STT2_Heard(stt2_m3, "behind a wall (0.8)", stt2_way3, p, STL_N_GUN, 0) && ok);
				t0 = qc::VR_STT2_Heard (G->stt2_m3,
				                        qstr::behind_a_wall_0_8,
				                        G->stt2_way3,
				                        Ent (p),
				                        G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
				                        0.0f);
				ok = t0 && ok;
				// else
				// bprint("stealthtest:   no walled place found\n");
			}
			else
			{
				bi::bprint (qstr::stealthtest_no_walled_place_found_nl);
				// ok = FALSE;
				ok = G->cVR_OffHand;
				// VR_STT2_Report(sprintf("gun_%g", p.weapon), ok, sprintf("weapon %g, reach %.0f", p.weapon, loud));
			}
			bi::sprintf (qstr::gun_g, E (p)->weapon);
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::weapon_g_reach_0f, E (p)->weapon, loud);
			qc::VR_STT2_Report (Str (QI (t0)), ok, Str (QI (F (OFS_RETURN))));
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// VR_STT2_End();
			qc::VR_STT2_End ();
		}
		// return;
		return;
	}
	// if(stt2_step == 101)
	if (G->stt2_step == 101.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// float room1 = VR_STT2_ClearWay(p.origin, '0 0 0', 1400);
			room1 = qc::VR_STT2_ClearWay (E (p)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1400.0f);
			// stt2_s = min(1, (room1 - 48) / (1.25 * 800));
			G->stt2_s = qbi::min_ (1.0f, (room1 - 48.0f) / 1000.0f);
			// cvar_set("vr_stealth_noise_blasts", sprintf("%.3f", stt2_s));
			bi::sprintf (qstr::n3f, G->stt2_s);
			bi::cvar_set (qstr::vr_stealth_noise_blasts, Str (QI (F (OFS_RETURN))));
			// stt2_s = cvar_hget(cvarh_vr_stealth_noise_blasts);
			G->stt2_s = qbi::cvar_hget (G->cvarh_vr_stealth_noise_blasts);
			// stt2_at = p.origin;
			G->stt2_at = E (p)->origin;
			// stt2_r = 800 * stt2_s;
			G->stt2_r = 800.0f * G->stt2_s;
			// cvar_set("vr_stealth_share_near", "0");
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			// cvar_set("vr_stealth_share_view", "0");
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// float yaw1 = vectoyaw(-stt2_dir);
			yaw1 = bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir);
			// stt2_m1 = VR_STT2_Spawn(stt2_at + stt2_dir * 0.8 * stt2_r + '0 0 8', yaw1, 0);
			G->stt2_m1 = qc::VR_STT2_Spawn ((G->stt2_at + ((G->stt2_dir * 0.800000012f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw1,
			                                0.0f);
			// stt2_m2 = VR_STT2_Spawn(stt2_at + stt2_dir * 1.2 * stt2_r + '0 0 8', yaw1, 0);
			G->stt2_m2 = qc::VR_STT2_Spawn ((G->stt2_at + ((G->stt2_dir * 1.20000005f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw1,
			                                0.0f);
			// stt2_m3 = world;
			G->stt2_m3 = G->world;
			// vector blastAt = stt2_at;
			blastAt = G->stt2_at;
			// if(VR_STT2_Walled(blastAt, 0.8 * stt2_r))
			t0 = qc::VR_STT2_Walled (blastAt, 0.800000012f * G->stt2_r) != 0.0f;
			if (QI (t0))
			{
				// stt2_m3 = VR_STT2_Spawn(stt2_at + '0 0 8', yaw1, 0);
				G->stt2_m3 = qc::VR_STT2_Spawn (G->stt2_at + glm::vec3 (0.0f, 0.0f, 8.0f), yaw1, 0.0f);
			}
			// stt2_at = blastAt;
			G->stt2_at = blastAt;
			// bprint(sprintf("stealthtest: blasts: reach x%.2f, room %.0f\n", stt2_s, room1));
			bi::bprint (bi::sprintf (qstr::stealthtest_blasts_reach_x_2f_room, G->stt2_s, room1));
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 && t > 0.5)
		if ((G->stt2_stage == 1.0f) && (t > 0.5f))
		{
			// VR_STT2_Calm(stt2_m1, stt2_m1.angles_y);
			qc::VR_STT2_Calm (G->stt2_m1, E (G->stt2_m1)->angles.y);
			// VR_STT2_Calm(stt2_m2, stt2_m2.angles_y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
			// VR_STT2_Calm(stt2_m3, stt2_m3.angles_y);
			qc::VR_STT2_Calm (G->stt2_m3, E (G->stt2_m3)->angles.y);
			// stt2_x = time;
			G->stt2_x = G->time;
			// entity b = spawn();
			b = bi::spawn ().ofs ();
			// setorigin(b, stt2_at);
			bi::setorigin (Ent (b), G->stt2_at);
			// VR_STT2_Ways(stt2_at, world);
			qc::VR_STT2_Ways (G->stt2_at, G->world);
			// T_RadiusDamage(b, world, 50, world);
			qc::T_RadiusDamage (Ent (b), G->world, 50.0f, G->world);
			// remove(b);
			bi::remove (Ent (b));
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2 && t > 0.3)
		if ((G->stt2_stage == 2.0f) && (t > 0.300000012f))
		{
			// stt2_r = 800 * stt2_s;
			G->stt2_r = 800.0f * G->stt2_s;
			// float okSmall = VR_STT2_Heard(stt2_m1, "small: near (0.8)", stt2_way1, world, STL_N_BLAST, 1);
			okSmall = qc::VR_STT2_Heard (G->stt2_m1, qstr::small_near_0_8, G->stt2_way1, G->world, G->AID_LAVA_NAILS_, 1.0f);
			// okSmall = (VR_STT2_Heard(stt2_m2, "small: far (1.2)", stt2_way2, world, STL_N_BLAST, 0) && okSmall);
			t0 = qc::VR_STT2_Heard (G->stt2_m2, qstr::small_far_1_2, G->stt2_way2, G->world, G->AID_LAVA_NAILS_, 0.0f);
			okSmall = t0 && okSmall;
			// if(stt2_m3 != world)
			if (G->stt2_m3 != G->world)
			{
				// okSmall = (VR_STT2_Heard(stt2_m3, "small: behind a wall (0.8)", stt2_way3, world, STL_N_BLAST, 0) && okSmall);
				t0 = qc::VR_STT2_Heard (G->stt2_m3, qstr::small_behind_a_wall_0_8, G->stt2_way3, G->world, G->AID_LAVA_NAILS_, 0.0f);
				okSmall = t0 && okSmall;
			}
			// VR_STT2_Report("blast_small", okSmall && stt2_m3 != world, sprintf("damage 50, reach %.0f", stt2_r));
			t0 = okSmall && (G->stt2_m3 != G->world);
			bi::sprintf (qstr::damage_50_reach_0f, G->stt2_r);
			qc::VR_STT2_Report (qstr::blast_small, t0, Str (QI (F (OFS_RETURN))));
			// stt2_x = time;
			G->stt2_x = G->time;
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(p, stt2_phome);
			bi::setorigin (Ent (p), G->stt2_phome);
			// entity b2 = spawn();
			b2 = bi::spawn ().ofs ();
			// setorigin(b2, stt2_at);
			bi::setorigin (Ent (b2), G->stt2_at);
			// VR_STT2_Ways(stt2_at, world);
			qc::VR_STT2_Ways (G->stt2_at, G->world);
			// T_RadiusDamage(b2, world, 200, world);
			qc::T_RadiusDamage (Ent (b2), G->world, 200.0f, G->world);
			// remove(b2);
			bi::remove (Ent (b2));
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3 && t > 0.3)
		if ((G->stt2_stage == 3.0f) && (t > 0.300000012f))
		{
			// stt2_r = 1600 * stt2_s;
			G->stt2_r = 1600.0f * G->stt2_s;
			// float okBig = VR_STT2_Heard(stt2_m1, "big: near", stt2_way1, world, STL_N_BLAST, 1);
			okBig = qc::VR_STT2_Heard (G->stt2_m1, qstr::big_near, G->stt2_way1, G->world, G->AID_LAVA_NAILS_, 1.0f);
			// okBig = (VR_STT2_Heard(stt2_m2, "big: far", stt2_way2, world, STL_N_BLAST, 1) && okBig);
			t0 = qc::VR_STT2_Heard (G->stt2_m2, qstr::big_far, G->stt2_way2, G->world, G->AID_LAVA_NAILS_, 1.0f);
			okBig = t0 && okBig;
			// if(stt2_m3 != world)
			if (G->stt2_m3 != G->world)
			{
				// okBig = (VR_STT2_Heard(stt2_m3, "big: behind a wall", stt2_way3, world, STL_N_BLAST, -1) && okBig);
				t0 = qc::VR_STT2_Heard (G->stt2_m3, qstr::big_behind_a_wall, G->stt2_way3, G->world, G->AID_LAVA_NAILS_, -1.0f);
				okBig = t0 && okBig;
			}
			// VR_STT2_Report("blast_big", okBig, sprintf("damage 200, reach %.0f", stt2_r));
			bi::sprintf (qstr::damage_200_reach_0f, G->stt2_r);
			qc::VR_STT2_Report (qstr::blast_big, okBig, Str (QI (F (OFS_RETURN))));
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(p, stt2_phome);
			bi::setorigin (Ent (p), G->stt2_phome);
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// VR_STT2_End();
			qc::VR_STT2_End ();
		}
		// return;
		return;
	}
	// if(stt2_step == 102)
	if (G->stt2_step == 102.0f)
	{
		// entity p2 = VR_NextPlayer(p);
		p2 = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// if(p2 == world)
			if (p2 == G->world.ofs ())
			{
				// VR_STT2_Report("coop", FALSE, "no second player");
				qc::VR_STT2_Report (qstr::coop, G->cVR_OffHand, qstr::no_second_player);
				// VR_STT2_End();
				qc::VR_STT2_End ();
				// return;
				return;
			}
			// clientlight(p), stealthlight(p.origin), clientlight(p2), stealthlight(p2.origin)));
			t0 = bi::clientlight (Ent (p));
			t1 = bi::stealthlight (E (p)->origin);
			t2 = bi::clientlight (Ent (p2));
			bi::stealthlight (E (p2)->origin);
			bi::bprint (bi::sprintf (qstr::stealthtest_coop_host_light_1f_the, t0, t1, t2, F (OFS_RETURN)));
			// VR_STT2_Report("coop_client_light", clientlight(p) >= 0 && clientlight(p2) >= 0,
			t0 = bi::clientlight (Ent (p)) >= 0.0f && bi::clientlight (Ent (p2)) >= 0.0f;
			// sprintf("host %.1f, client %.1f", clientlight(p), clientlight(p2)));
			t1 = bi::clientlight (Ent (p));
			bi::sprintf (qstr::host_1f_client_1f, t1, bi::clientlight (Ent (p2)));
			qc::VR_STT2_Report (qstr::coop_client_light, t0, Str (QI (F (OFS_RETURN))));
			// vector beam = flashlightbeam(p2, 2);
			beam = bi::flashlightbeam (Ent (p2), 2.0f);
			// vector beam1 = flashlightbeam(p, 2);
			beam1 = bi::flashlightbeam (Ent (p), 2.0f);
			// VR_STT2_Report("coop_client_lamp_known", beam_x == 1 && beam_y > 100 && beam1_x == 0,
			t0 = (beam.x == 1.0f) && (beam.y > 100.0f);
			t0 = t0 && (beam1.x == 0.0f);
			// sprintf("client's lamp on %g range %.0f cone %.2f; host's on %g", beam_x, beam_y, beam_z, beam1_x));
			bi::sprintf (qstr::client_s_lamp_on_g_range, beam.x, beam.y, beam.z, beam1.x);
			qc::VR_STT2_Report (qstr::coop_client_lamp_known, t0, Str (QI (F (OFS_RETURN))));
			// float room2 = VR_STT2_ClearWay(p.origin, '0 0 0', 400);
			room2 = qc::VR_STT2_ClearWay (E (p)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 400.0f);
			// stt2_mhome = p.origin + stt2_dir * min(220, room2 - 40) + '0 0 8';
			v0 = E (p)->origin;
			G->stt2_mhome = (v0 + (G->stt2_dir * qbi::min_ (220.0f, room2 - 40.0f))) + glm::vec3 (0.0f, 0.0f, 8.0f);
			// stt2_m1 = VR_STT2_Spawn(stt2_mhome, vectoyaw(-stt2_dir), 0);
			G->stt2_m1 = qc::VR_STT2_Spawn (G->stt2_mhome, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
			// stt2_at = stt2_dir;
			G->stt2_at = G->stt2_dir;
			// stuffcmd(p2, "echo MARK lamp toggled by the server;vr_flashlight_toggle\n");
			qc::stuffcmd (Ent (p2), qstr::echo_mark_lamp_toggled_by_the);
			// cvar_set("vr_stealth_light_force", "-1");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1);
			// cvar_set("vr_stealth_share_near", "0");
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			// cvar_set("vr_stealth_share_view", "0");
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// stt2_kind_i = 0;
			G->stt2_kind_i = 0.0f;
			// return;
			return;
		}
		// m = stt2_m1;
		m = G->stt2_m1.ofs ();
		// float lit2 = stt2_kind_i == 0;
		lit2 = G->stt2_kind_i == 0.0f;
		// p.stl_light = lit2 ? 0 : 128;
		if (lit2 != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 128.0f;
		}
		Ent (p).set (&qfields::stl_light, ternary);
		// p2.stl_light = lit2 ? 128 : 0;
		if (lit2 != 0.0f)
		{
			ternary_77530 = 128.0f;
		}
		else
		{
			ternary_77530 = 0.0f;
		}
		Ent (p2).set (&qfields::stl_light, ternary_77530);
		// p.stl_light_time = p2.stl_light_time = time + 0.5;
		t0 = G->time + 0.5f;
		Ent (p2).set (&qfields::stl_light_time, t0);
		Ent (p).set (&qfields::stl_light_time, t0);
		// if(stt2_stage == 1 && t > 1)
		t1 = t > 1.0f;
		if ((G->stt2_stage == 1.0f) && t1)
		{
			// if(stt2_kind_i == 0)
			if (G->stt2_kind_i == 0.0f)
			{
				// vector beamOff = flashlightbeam(p2, 2);
				beamOff = bi::flashlightbeam (Ent (p2), 2.0f);
				// VR_STT2_Report("coop_client_lamp_off_known", beamOff_x == 0, sprintf("client's lamp on %g", beamOff_x));
				t0 = beamOff.x == 0.0f;
				bi::sprintf (qstr::client_s_lamp_on_g, beamOff.x);
				qc::VR_STT2_Report (qstr::coop_client_lamp_off_known, t0, Str (QI (F (OFS_RETURN))));
			}
			// setorigin(m, stt2_mhome);
			bi::setorigin (Ent (m), G->stt2_mhome);
			// self = m;
			G->self = Ent (m);
			// droptofloor();
			bi::droptofloor ();
			// self = os;
			G->self = Ent (os);
			// makevectors('0 1 0' * vectoyaw(-stt2_at));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_at));
			// setorigin(p, m.origin - stt2_at * 200 + v_right * 32 + '0 0 8');
			v0 = E (m)->origin - (G->stt2_at * 200.0f);
			bi::setorigin (Ent (p), (v0 + (G->v_right * 32.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
			// setorigin(p2, m.origin - stt2_at * 200 - v_right * 32 + '0 0 8');
			v0 = E (m)->origin - (G->stt2_at * 200.0f);
			bi::setorigin (Ent (p2), (v0 - (G->v_right * 32.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
			// p.velocity = p2.velocity = '0 0 0';
			Ent (p2).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_STT2_Calm(m, vectoyaw(-stt2_at));
			qc::VR_STT2_Calm (Ent (m), bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_at));
			// stt2_v = -1;
			G->stt2_v = -1.0f;
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// if(m.enemy != world && stt2_v < 0)
			t1 = G->stt2_v < 0.0f;
			if ((E (m)->enemy != G->world) && t1)
			{
				// stt2_v = t;
				G->stt2_v = t;
			}
			// if(t < 6 && m.enemy == world)
			t0 = t < 6.0f;
			if (QI (t0))
			{
				t1 = E (m)->enemy == G->world;
			}
			if (t0 && t1)
			{
				// return;
				return;
			}
			// entity want = lit2 ? p2 : p;
			if (lit2 != 0.0f)
			{
				ternary_77535 = p2;
			}
			else
			{
				ternary_77535 = p;
			}
			want = ternary_77535;
			// VR_STT2_Report(lit2 ? "coop_meter_client_lit" : "coop_meter_host_lit", m.enemy == want && stt2_v > 0 && stt2_v < 4.5,
			if (lit2 != 0.0f)
			{
				ternary_77536 = qstr::coop_meter_client_lit.id ();
			}
			else
			{
				ternary_77536 = qstr::coop_meter_host_lit.id ();
			}
			t0 = (E (m)->enemy.ofs () == want) && (G->stt2_v > 0.0f);
			t0 = t0 && (G->stt2_v < 4.5f);
			// sprintf("spotted %s after %.2f s (the lit one: %s)", m.enemy == p ? "the host" : (m.enemy == p2 ? "the client" : "nobody"),
			if (E (m)->enemy.ofs () == p)
			{
				ternary_77537 = qstr::the_host.id ();
			}
			else
			{
				if (E (m)->enemy.ofs () == p2)
				{
					ternary_77538 = qstr::the_client.id ();
				}
				else
				{
					ternary_77538 = qstr::nobody.id ();
				}
				ternary_77537 = ternary_77538;
				// stt2_v, lit2 ? "the client" : "the host"));
			}
			if (lit2 != 0.0f)
			{
				ternary_77539 = qstr::the_client.id ();
			}
			else
			{
				ternary_77539 = qstr::the_host.id ();
			}
			bi::sprintf (qstr::spotted_s_after_2f_s_the, ternary_77537, G->stt2_v, ternary_77539);
			qc::VR_STT2_Report (Str (ternary_77536), t0, Str (QI (F (OFS_RETURN))));
			// if(stt2_kind_i == 0)
			if (G->stt2_kind_i == 0.0f)
			{
				// stt2_kind_i = 1;
				G->stt2_kind_i = 1.0f;
				// VR_STT2_Stage(1);
				qc::VR_STT2_Stage (1.0f);
				// return;
				return;
			}
			// stuffcmd(p2, "vr_flashlight_toggle\n"); // (his lamp on again)
			qc::stuffcmd (Ent (p2), qstr::vr_flashlight_toggle_nl);
			// p.stl_light_time = p2.stl_light_time = 0;
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			// setorigin(p, stt2_phome);
			bi::setorigin (Ent (p), G->stt2_phome);
			// VR_STT2_Calm(m, m.angles_y);
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			// VR_STT2_Stage(4);
			qc::VR_STT2_Stage (4.0f);
			// return;
			return;
		}
		// if(stt2_stage == 4)
		if (G->stt2_stage == 4.0f)
		{
			// p.stl_light_time = p2.stl_light_time = 0;
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			// if(t < 1)
			if (t < 1.0f)
			{
				// return;
				return;
			}
			// vector lens = flashlightbeam(p2, 0);
			lens = bi::flashlightbeam (Ent (p2), 0.0f);
			// vector dir = flashlightbeam(p2, 1);
			dir = bi::flashlightbeam (Ent (p2), 1.0f);
			// p.stl_light_time = p2.stl_light_time = 0;
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			// setorigin(p, stt2_phome);
			bi::setorigin (Ent (p), G->stt2_phome);
			// VR_STT2_Calm(m, vectoyaw(dir));
			qc::VR_STT2_Calm (Ent (m), bi::vectoyaw (dir));
			// traceline(lens, lens + dir * 160, TRUE, p2);
			bi::traceline (lens, lens + (dir * 160.0f), G->TRUE_, Ent (p2));
			// setorigin(m, trace_endpos - dir * 24 - '0 0 8');
			bi::setorigin (Ent (m), (G->trace_endpos - (dir * 24.0f)) - glm::vec3 (0.0f, 0.0f, 8.0f));
			// self = m;
			G->self = Ent (m);
			// droptofloor();
			bi::droptofloor ();
			// self = os;
			G->self = Ent (os);
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// stt2_at = lens;
			G->stt2_at = lens;
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3)
		if (G->stt2_stage == 3.0f)
		{
			// p.stl_light_time = p2.stl_light_time = 0;
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			// if(t < 1.5)
			if (t < 1.5f)
			{
				// return;
				return;
			}
			// vector beam2 = flashlightbeam(p2, 2);
			beam2 = bi::flashlightbeam (Ent (p2), 2.0f);
			// VR_STT2_Report("coop_client_lamp_lights_it", m.stl_state == STL_ALERT && vlen(m.stl_point - stt2_at) < 48,
			t0 = E (m)->stl_state == G->TRUE_;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (m)->stl_point - G->stt2_at) < 48.0f;
			}
			t0 = t0 && t1;
			// sprintf("state %g, its point %.0f from the client's lens (lamp on %g)", m.stl_state, vlen(m.stl_point - stt2_at),
			F (OFS_RETURN) = qbi::vlen (E (m)->stl_point - G->stt2_at);
			// beam2_x));
			bi::sprintf (qstr::state_g_its_point_0f_from, E (m)->stl_state, F (OFS_RETURN), beam2.x);
			qc::VR_STT2_Report (qstr::coop_client_lamp_lights_it, t0, Str (QI (F (OFS_RETURN))));
			// bprint(sprintf("stealthtest: done, %g failed\n", stt2_fails));
			bi::bprint (bi::sprintf (qstr::stealthtest_done_g_failed_nl, G->stt2_fails));
			// if(cvar_hget(cvarh_vr_stealth_test_quitclient))
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_test_quitclient) != 0.0f;
			if (QI (t0))
			{
				// stuffcmd(p2, "echo MARK told to quit;disconnect;quit\n"); // (stealth_mp_test.sh sets it: its client waits for this)
				qc::stuffcmd (Ent (p2), qstr::echo_mark_told_to_quit_disconnect);
			}
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// VR_STT2_End();
			qc::VR_STT2_End ();
		}
		// return;
		return;
	}
	// if(stt2_step == 103)
	if (G->stt2_step == 103.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// float want = cvar_hget(cvarh_vr_stealth_test_count);
			want_77549 = qbi::cvar_hget (G->cvarh_vr_stealth_test_count);
			// want = want > 0 ? want : 60;
			if (want_77549 > 0.0f)
			{
				ternary_77550 = want_77549;
			}
			else
			{
				ternary_77550 = 60.0f;
			}
			want_77549 = ternary_77550;
			// float n = 0;
			n = 0.0f;
			// for(float ring = 80; ring < 1600 && n < want; ring = ring + 56)
			ring = 80.0f;
			for (;;)
			{
				frame.loop ();
				if (!((ring < 1600.0f) && (n < want_77549)))
					break;
				// for(float a2 = 0; a2 < 360 && n < want; a2 = a2 + max(5, 3500 / ring))
				a2 = 0.0f;
				for (;;)
				{
					frame.loop ();
					t1 = n < want_77549;
					if (!((a2 < 360.0f) && t1))
						break;
					// makevectors('0 1 0' * a2);
					bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a2);
					// vector at2 = p.origin + v_forward * ring + '0 0 8';
					at2 = (E (p)->origin + (G->v_forward * ring)) + glm::vec3 (0.0f, 0.0f, 8.0f);
					// if(!VR_STT2_Room(at2))
					t0 = qc::VR_STT2_Room (at2);
					if (!QI (t0))
					{
						// continue;
						// traceline(p.origin, at2, TRUE, p);
					}
					else
					{
						bi::traceline (E (p)->origin, at2, G->TRUE_, Ent (p));
						// if(trace_fraction < 1 && random() < 0.3)
						t0 = G->trace_fraction < 1.0f;
						if (QI (t0))
						{
							t1 = qbi::random () < 0.300000012f;
						}
						if (t0 && t1)
						{
							// continue; // (most in his sight)
							// entity g = VR_STT2_Spawn(at2, a2 + 180, 0);
						}
						else
						{
							g_ = qc::VR_STT2_Spawn (at2, a2 + 180.0f, 0.0f).ofs ();
							// if(g)
							if (g_)
							{
								// g.stl_notice = 77; // (the scene's: taken away after)
								Ent (g_).set (&qfields::stl_notice, 77.0f);
								// n++;
								n = n + 1.0f;
							}
							// }
						}
					}
					a2 = a2 + qbi::max_ (5.0f, 3500.0f / ring);
				}
				// }
				ring = ring + 56.0f;
			}
			// cvar_set("vr_stealth_light_force", ftos(cvar_hget(cvarh_vr_stealth_light_dark) + 0.5));
			bi::cvar_set (qstr::vr_stealth_light_force,
			              Str (QI (bi::ftos (qbi::cvar_hget (G->cvarh_vr_stealth_light_dark) + 0.5f).bits ())));
			// bprint(sprintf("stealthtest: horde: %g grunts\n", n));
			bi::bprint (bi::sprintf (qstr::stealthtest_horde_g_grunts_nl, n));
			// stt2_v = n;
			G->stt2_v = n;
			// stt2_tick = 0;
			G->stt2_tick = 0.0f;
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 && t > 0.6)
		if ((G->stt2_stage == 1.0f) && (t > 0.600000024f))
		{
			// float k = 0;
			k = 0.0f;
			// for(entity h = findflags(world, flags, FL_MONSTER); h; h = findflags(h, flags, FL_MONSTER))
			h = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!h)
					break;
				// if(h.stl_notice == 77)
				if (E (h)->stl_notice == 77.0f)
				{
					// VR_STT2_Calm(h, h.angles_y);
					qc::VR_STT2_Calm (Ent (h), E (h)->angles.y);
					// h.stl_notice = 78;
					Ent (h).set (&qfields::stl_notice, 78.0f);
					// k++;
					k = k + 1.0f;
					// if(k % 6 == 0)
					t0 = qc::mod (k, 6.0f) == 0.0f;
					if (QI (t0))
					{
						// T_Damage(h, world, world, h.health + 1);
						qc::T_Damage (Ent (h), G->world, G->world, E (h)->health + 1.0f);
					}
					// }
				}
				h = bi::findflags (Ent (h), fld::flags, G->FL_MONSTER_).ofs ();
			}
			// bprint("stealthtest: horde ready\n");
			bi::bprint (qstr::stealthtest_horde_ready_nl);
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// if(time >= stt2_tick)
			if (G->time >= G->stt2_tick)
			{
				// stt2_tick = time + 2;
				G->stt2_tick = G->time + 2.0f;
				// makevectors('0 1 0' * random() * 360);
				v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::random ();
				bi::makevectors (v0 * 360.0f);
				// traceline(p.origin, p.origin + v_forward * 400, TRUE, p);
				bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * 400.0f), G->TRUE_, Ent (p));
				// VR_Stealth_Noise(trace_endpos - v_forward * 16, 350, world, STL_N_PROP);
				qc::VR_Stealth_Noise (G->trace_endpos - (G->v_forward * 16.0f), 350.0f, G->world, G->VR_ATT_DAGGER_);
			}
			// if(t < 20)
			if (t < 20.0f)
			{
				// return;
				return;
			}
			// float awake = 0, alert = 0, idle = 0;
			awake = 0.0f;
			alert = 0.0f;
			idle = 0.0f;
			// for(entity h2 = nextent(world); h2; h2 = nextent(h2))
			h2 = bi::nextent (G->world).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!h2)
					break;
				// if(h2.stl_notice != 78)
				if (E (h2)->stl_notice != 78.0f)
				{
					// continue;
					// if(h2.enemy != world) { awake++; } else if(h2.stl_state == STL_ALERT) { alert++; } else { idle++; }
				}
				else if (E (h2)->enemy != G->world)
				{
					awake = awake + 1.0f;
				}
				else if (E (h2)->stl_state == G->TRUE_)
				{
					alert = alert + 1.0f;
				}
				else
				{
					idle = idle + 1.0f;
					// }
				}
				h2 = bi::nextent (Ent (h2)).ofs ();
			}
			// bprint(sprintf("stealthtest: horde done: %g idle, %g alert, %g hostile\n", idle, alert, awake));
			bi::bprint (bi::sprintf (qstr::stealthtest_horde_done_g_idle_g, idle, alert, awake));
			// for(entity h3 = nextent(world); h3; h3 = nextent(h3))
			h3 = bi::nextent (G->world).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!h3)
					break;
				// if(h3.stl_notice == 78)
				if (E (h3)->stl_notice == 78.0f)
				{
					// VR_STT2_Remove(h3);
					qc::VR_STT2_Remove (Ent (h3));
				}
				// }
				h3 = bi::nextent (Ent (h3)).ofs ();
			}
			// VR_STT2_End();
			qc::VR_STT2_End ();
		}
		// return;
		return;
	}
	// if(stt2_step == 104)
	if (G->stt2_step == 104.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			// stt2_m1 = VR_STT2_Spawn(p.origin + v_forward * 150 + '0 0 8', p.v_viewangle_y + 180, 0);
			G->stt2_m1 = qc::VR_STT2_Spawn ((E (p)->origin + (G->v_forward * 150.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 && t > 0.5)
		if ((G->stt2_stage == 1.0f) && (t > 0.5f))
		{
			// m = stt2_m1;
			m = G->stt2_m1.ofs ();
			// VR_STT2_Calm(m, m.angles_y);
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			// makevectors(m.angles);
			bi::makevectors (E (m)->angles);
			// traceline(m.origin, m.origin - v_forward * 250, TRUE, m);
			bi::traceline (E (m)->origin, E (m)->origin - (G->v_forward * 250.0f), G->TRUE_, Ent (m));
			// VR_Stealth_Alert(m, trace_endpos + v_forward * 24, STL_N_PROP, 1, FALSE);
			qc::VR_Stealth_Alert (Ent (m), G->trace_endpos + (G->v_forward * 24.0f), G->VR_ATT_DAGGER_, 1.0f, G->cVR_OffHand);
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2 && t > 2)
		if ((G->stt2_stage == 2.0f) && (t > 2.0f))
		{
			// m = stt2_m1;
			m = G->stt2_m1.ofs ();
			// m.stl_phase, m.origin, m.stl_post, m.stl_point, m.goalentity.classname));
			bi::bprint (bi::sprintf (qstr::stealthtest_saveload_before_state_g,
			                         E (m)->stl_state,
			                         E (m)->stl_phase,
			                         E (m)->origin,
			                         E (m)->stl_post,
			                         E (m)->stl_point,
			                         E (E (m)->goalentity)->classname.bits ()));
			// stt2_step = 0; // (the light stays forced dark: the load restores the cvar's as it was)
			G->stt2_step = 0.0f;
		}
		// return;
		return;
	}
	// if(stt2_step == 105)
	if (G->stt2_step == 105.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// stt2_m1 = world;
			G->stt2_m1 = G->world;
			// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
			e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// if(e.stl_state == STL_ALERT && e.health > 0)
				t0 = E (e)->stl_state == G->TRUE_;
				if (QI (t0))
				{
					t1 = E (e)->health > 0.0f;
				}
				if (t0 && t1)
				{
					// stt2_m1 = e;
					G->stt2_m1 = Ent (e);
				}
				// }
				e = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
			}
			// m = stt2_m1;
			m = G->stt2_m1.ofs ();
			// if(m == world)
			if (m == G->world.ofs ())
			{
				// VR_STT2_Report("saveload", FALSE, "no Alert monster after the load");
				qc::VR_STT2_Report (qstr::saveload, G->cVR_OffHand, qstr::no_alert_monster_after_the_load);
				// VR_STT2_End();
				qc::VR_STT2_End ();
				// return;
				return;
			}
			// m.stl_state, m.stl_phase, m.origin, m.stl_post, m.stl_point, m.goalentity.classname, m.goalentity == m.stl_marker));
			bi::bprint (bi::sprintf (qstr::stealthtest_saveload_after_state_g_phase,
			                         E (m)->stl_state,
			                         E (m)->stl_phase,
			                         E (m)->origin,
			                         E (m)->stl_post,
			                         E (m)->stl_point,
			                         E (E (m)->goalentity)->classname.bits (),
			                         float (E (m)->goalentity == E (m)->stl_marker)));
			// stt2_v = m.stl_phase;
			G->stt2_v = E (m)->stl_phase;
			// stt2_w = 9999;
			G->stt2_w = 9999.0f;
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// m = stt2_m1;
		m = G->stt2_m1.ofs ();
		// stt2_w = min(stt2_w, vlen(m.origin - m.stl_point));
		G->stt2_w = qbi::min_ (G->stt2_w, qbi::vlen (E (m)->origin - E (m)->stl_point));
		// if(m.stl_state == STL_IDLE || t > 45 || m.health <= 0)
		t1 = t > 45.0f;
		t0 = (E (m)->stl_state == G->cVR_OffHand) || t1;
		if (!QI (t0))
		{
			t1 = E (m)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// VR_STT2_Report("saveload", m.stl_state == STL_IDLE && m.enemy == world && vlen(m.origin - m.stl_post) < 40 && stt2_w < 90,
			t0 = E (m)->stl_state == G->cVR_OffHand;
			if (QI (t0))
			{
				t1 = E (m)->enemy == G->world;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (m)->origin - E (m)->stl_post) < 40.0f;
			}
			t0 = t0 && t1;
			t0 = t0 && (G->stt2_w < 90.0f);
			// m.stl_state == STL_IDLE ? "idle" : "still alert", vlen(m.origin - m.stl_post), t));
			if (E (m)->stl_state == G->cVR_OffHand)
			{
				ternary_77566 = qstr::idle.id ();
			}
			else
			{
				ternary_77566 = qstr::still_alert.id ();
			}
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - E (m)->stl_post);
			bi::sprintf (qstr::phase_after_the_load_g_came, G->stt2_v, G->stt2_w, ternary_77566, F (OFS_RETURN), t);
			qc::VR_STT2_Report (qstr::saveload, t0, Str (QI (F (OFS_RETURN))));
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// VR_STT2_End();
			qc::VR_STT2_End ();
		}
		// return;
		return;
	}
	// if(stt2_step == 106)
	if (G->stt2_step == 106.0f)
	{
		// float kind = VR_STT2_Kind(stt2_kind_i);
		kind = qc::VR_STT2_Kind (G->stt2_kind_i);
		// if(kind < 0)
		if (kind < 0.0f)
		{
			// bprint(sprintf("stealthtest: kinds done, %g failed\n", stt2_fails));
			bi::bprint (bi::sprintf (qstr::stealthtest_kinds_done_g_failed_nl, G->stt2_fails));
			// VR_STT2_End();
			qc::VR_STT2_End ();
			// return;
			return;
		}
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			// setorigin(p, stt2_phome);
			bi::setorigin (Ent (p), G->stt2_phome);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// stt2_m1 = VR_STT2_Spawn(stt2_phome + v_forward * 200 + '0 0 16', p.v_viewangle_y + 180, kind);
			G->stt2_m1 = qc::VR_STT2_Spawn ((G->stt2_phome + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                kind);
			// if(stt2_m1 == world)
			if (G->stt2_m1 == G->world)
			{
				// bprint(sprintf("stealthtest: kind %g: not installed\n", kind));
				bi::bprint (bi::sprintf (qstr::stealthtest_kind_g_not_installed_nl, kind));
				// stt2_kind_i++;
				G->stt2_kind_i = G->stt2_kind_i + 1.0f;
				// return;
				return;
			}
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// cvar_set("vr_stealth_share_near", "0");
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			// cvar_set("vr_stealth_share_view", "0");
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// m = stt2_m1;
		m = G->stt2_m1.ofs ();
		// if(m.classname == "" || m.health <= 0)
		t0 = QCPP_SEQ (E (m)->classname, qstr::empty);
		if (!QI (t0))
		{
			t1 = E (m)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// VR_STT2_Report(sprintf("kind_%g", kind), FALSE, "it died or went");
			F (OFS_PARM0) = bi::sprintf (qstr::kind_g, kind).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			I (OFS_PARM2) = qstr::it_died_or_went.id ();
			QCPP_CALL (169733, 3, qct::VR_STT2_Report);
			// stt2_m1 = world;
			G->stt2_m1 = G->world;
			// stt2_kind_i++;
			G->stt2_kind_i = G->stt2_kind_i + 1.0f;
			// VR_STT2_Stage(0);
			qc::VR_STT2_Stage (0.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 && t > 0.8)
		t1 = t > 0.800000012f;
		if ((G->stt2_stage == 1.0f) && t1)
		{
			// VR_STT2_Calm(m, m.angles_y);
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			// float applies = VR_Stealth_Applies(m);
			applies = qc::VR_Stealth_Applies (Ent (m));
			// if(!applies)
			if (!QI (applies))
			{
				// float fly = (m.flags & (FL_FLY | FL_SWIM)) != 0;
				fly = (float)((int)E (m)->flags & (int)3.0f) != 0.0f;
				// float dormant = (m.takedamage == DAMAGE_NO || m.solid == SOLID_NOT);
				dormant = E (m)->takedamage == G->cVR_OffHand || E (m)->solid == G->cVR_OffHand;
				// VR_STT2_Report(sprintf("kind_%g", kind), m.stl_class < 0 || dormant,
				bi::sprintf (qstr::kind_g, kind);
				t1 = F (OFS_RETURN);
				t0 = (E (m)->stl_class < 0.0f) || dormant;
				// m.stl_class, fly, dormant));
				bi::sprintf (qstr::s_left_to_quake_s_ai, E (m)->classname.bits (), E (m)->stl_class, fly, dormant);
				qc::VR_STT2_Report (Str (QI (t1)), t0, Str (QI (F (OFS_RETURN))));
				// VR_STT2_Remove(m);
				qc::VR_STT2_Remove (Ent (m));
				// stt2_m1 = world;
				G->stt2_m1 = G->world;
				// stt2_kind_i++;
				G->stt2_kind_i = G->stt2_kind_i + 1.0f;
				// VR_STT2_Stage(0);
				qc::VR_STT2_Stage (0.0f);
				// return;
				return;
			}
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2 && t > 2)
		t1 = t > 2.0f;
		if ((G->stt2_stage == 2.0f) && t1)
		{
			// stt2_v = (m.enemy == world && m.stl_state == STL_IDLE);
			t0 = E (m)->enemy == G->world;
			if (QI (t0))
			{
				t1 = E (m)->stl_state == G->cVR_OffHand;
			}
			G->stt2_v = t0 && t1;
			// makevectors(m.angles);
			bi::makevectors (E (m)->angles);
			// traceline(m.origin, m.origin + v_right * 160, TRUE, m);
			bi::traceline (E (m)->origin, E (m)->origin + (G->v_right * 160.0f), G->TRUE_, Ent (m));
			// stt2_at = trace_endpos - v_right * 16;
			G->stt2_at = G->trace_endpos - (G->v_right * 16.0f);
			// VR_Stealth_Noise(stt2_at, 400, world, STL_N_PROP);
			qc::VR_Stealth_Noise (G->stt2_at, 400.0f, G->world, G->VR_ATT_DAGGER_);
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3 && t > 0.5)
		if ((G->stt2_stage == 3.0f) && (t > 0.5f))
		{
			// stt2_w = m.stl_state == STL_ALERT ? 1 : 0;
			if (E (m)->stl_state == G->TRUE_)
			{
				ternary_77571 = 1.0f;
			}
			else
			{
				ternary_77571 = 0.0f;
			}
			G->stt2_w = ternary_77571;
			// stt2_x = m.stl_phase;
			G->stt2_x = E (m)->stl_phase;
			// VR_STT2_Stage(4);
			qc::VR_STT2_Stage (4.0f);
			// return;
			return;
		}
		// if(stt2_stage == 4 && t > 4)
		if ((G->stt2_stage == 4.0f) && (t > 4.0f))
		{
			// stt2_x = max(stt2_x, m.stl_phase);
			G->stt2_x = qbi::max_ (G->stt2_x, E (m)->stl_phase);
			// VR_STT2_Calm(m, vectoyaw(p.origin - m.origin));
			qc::VR_STT2_Calm (Ent (m), bi::vectoyaw (E (p)->origin - E (m)->origin));
			// cvar_set("vr_stealth_light_force", "128");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			// stt2_r = -1;
			G->stt2_r = -1.0f;
			// VR_STT2_Stage(5);
			qc::VR_STT2_Stage (5.0f);
			// return;
			return;
		}
		// if(stt2_stage == 5)
		if (G->stt2_stage == 5.0f)
		{
			// if(m.enemy == p && stt2_r < 0)
			t1 = G->stt2_r < 0.0f;
			if ((E (m)->enemy.ofs () == p) && t1)
			{
				// stt2_r = t;
				G->stt2_r = t;
			}
			// if(t < 8 && m.enemy != p)
			if (t < 8.0f && E (m)->enemy.ofs () != p)
			{
				// return;
				return;
			}
			// VR_STT2_Report(sprintf("kind_%g", kind), stt2_v && stt2_w && stt2_r > 0,
			t0 = bi::sprintf (qstr::kind_g, kind).bits ();
			t1 = (G->stt2_v && G->stt2_w) && (G->stt2_r > 0.0f);
			// stt2_w, stt2_x, stt2_r));
			bi::sprintf (qstr::s_dark_in_front_idle_g, E (m)->classname.bits (), G->stt2_v, G->stt2_w, G->stt2_x, G->stt2_r);
			qc::VR_STT2_Report (Str (QI (t0)), t1, Str (QI (F (OFS_RETURN))));
			// VR_STT2_Remove(m);
			qc::VR_STT2_Remove (Ent (m));
			// stt2_m1 = world;
			G->stt2_m1 = G->world;
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// stt2_kind_i++;
			G->stt2_kind_i = G->stt2_kind_i + 1.0f;
			// VR_STT2_Stage(0);
			qc::VR_STT2_Stage (0.0f);
		}
		// return;
		return;
	}
	// if(stt2_step == 107)
	if (G->stt2_step == 107.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			// stt2_m1 = VR_STT2_Spawn(p.origin + v_forward * 220 + '0 0 8', p.v_viewangle_y + 180, 0);
			G->stt2_m1 = qc::VR_STT2_Spawn ((E (p)->origin + (G->v_forward * 220.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			// stt2_m2 = VR_STT2_Spawn(p.origin + v_forward * 220 + v_right * 96 + '0 0 8', p.v_viewangle_y + 180, 0);
			v0 = E (p)->origin + (G->v_forward * 220.0f);
			G->stt2_m2 = qc::VR_STT2_Spawn ((v0 + (G->v_right * 96.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			// stt2_m3 = VR_STT2_Spawn(p.origin + v_forward * 220 - v_right * 96 + '0 0 8', p.v_viewangle_y + 180, 0);
			v0 = E (p)->origin + (G->v_forward * 220.0f);
			G->stt2_m3 = qc::VR_STT2_Spawn ((v0 - (G->v_right * 96.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 && t > 0.6)
		if ((G->stt2_stage == 1.0f) && (t > 0.600000024f))
		{
			// VR_STT2_Calm(stt2_m1, stt2_m1.angles_y);
			qc::VR_STT2_Calm (G->stt2_m1, E (G->stt2_m1)->angles.y);
			// VR_STT2_Calm(stt2_m2, stt2_m2.angles_y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
			// VR_STT2_Calm(stt2_m3, stt2_m3.angles_y);
			qc::VR_STT2_Calm (G->stt2_m3, E (G->stt2_m3)->angles.y);
			// stt2_m2.health = 30;
			G->stt2_m2.set (&qfields::health, 30.0f);
			// stt2_x = time;
			G->stt2_x = G->time;
			// T_Damage(stt2_m1, stt2_m2, stt2_m2, 5);
			qc::T_Damage (G->stt2_m1, G->stt2_m2, G->stt2_m2, 5.0f);
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2 && t > 1.5)
		if ((G->stt2_stage == 2.0f) && (t > 1.5f))
		{
			// stt2_v = stt2_m1.enemy == stt2_m2;
			G->stt2_v = E (G->stt2_m1)->enemy == G->stt2_m2;
			// stt2_w = stt2_m3.enemy == world;
			G->stt2_w = E (G->stt2_m3)->enemy == G->world;
			// T_Damage(stt2_m2, world, world, 1000);
			qc::T_Damage (G->stt2_m2, G->world, G->world, 1000.0f);
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3 && t > 6)
		if ((G->stt2_stage == 3.0f) && (t > 6.0f))
		{
			// m = stt2_m1;
			m = G->stt2_m1.ofs ();
			// bprint(sprintf("stealthtest:   the third heard %g, kind %g from %s (its state %g)\n", stt2_m3.stl_heard >= stt2_x,
			// stt2_m3.stl_heard_kind, stt2_m3.stl_heard_src.classname, stt2_m3.stl_state));
			t1 = E (G->stt2_m3)->stl_heard_src.bits ();
			bi::bprint (bi::sprintf (qstr::stealthtest_the_third_heard_g_kind,
			                         float (E (G->stt2_m3)->stl_heard >= G->stt2_x),
			                         E (G->stt2_m3)->stl_heard_kind,
			                         E (QI (t1))->classname.bits (),
			                         E (G->stt2_m3)->stl_state));
			// VR_STT2_Report("infighting", stt2_v && stt2_w && m.enemy == world && m.health > 0,
			t0 = G->stt2_v && G->stt2_w;
			if (QI (t0))
			{
				t1 = E (m)->enemy == G->world;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (m)->health > 0.0f;
			}
			t0 = t0 && t1;
			// m.enemy.classname, m.stl_state, m.stl_meter));
			bi::sprintf (qstr::fought_the_other_g_the_third,
			             G->stt2_v,
			             G->stt2_w,
			             E (E (m)->enemy)->classname.bits (),
			             E (m)->stl_state,
			             E (m)->stl_meter);
			qc::VR_STT2_Report (qstr::infighting, t0, Str (QI (F (OFS_RETURN))));
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// VR_STT2_End();
			qc::VR_STT2_End ();
		}
		// return;
		return;
	}
	// if(stt2_step == 108)
	if (G->stt2_step == 108.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// if(stt2_v == 0)
			if (G->stt2_v == 0.0f)
			{
				// stt2_v = 1;
				G->stt2_v = 1.0f;
				// stt2_dir = p.origin - '3072 3072 1024'; // (round him: the world's bounds aren't set for QC)
				G->stt2_dir = E (p)->origin - glm::vec3 (3072.0f, 3072.0f, 1024.0f);
				// stt2_x = stt2_dir_x;
				G->stt2_x = G->stt2_dir.x;
				// stt2_w = 99999;
				G->stt2_w = 99999.0f;
				// stt2_at = '0 0 0';
				G->stt2_at = glm::vec3 (0.0f, 0.0f, 0.0f);
				// return;
				return;
			}
			// if(stt2_x <= p.origin_x + 3072)
			if (G->stt2_x <= (E (p)->origin.x + 3072.0f))
			{
				// for(float gy = stt2_dir_y; gy <= stt2_dir_y + 6144; gy = gy + 64)
				gy = G->stt2_dir.y;
				for (;;)
				{
					frame.loop ();
					if (!(gy <= (G->stt2_dir.y + 6144.0f)))
						break;
					// for(float gz = stt2_dir_z; gz <= stt2_dir_z + 2048; gz = gz + 32)
					gz = G->stt2_dir.z;
					for (;;)
					{
						frame.loop ();
						if (!(gz <= (G->stt2_dir.z + 2048.0f)))
							break;
						// vector q = '1 0 0' * stt2_x + '0 1 0' * gy + '0 0 1' * gz;
						v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * G->stt2_x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * gy);
						q = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * gz);
						// float c = pointcontents(q);
						c = bi::pointcontents (q);
						// if((c == CONTENT_LAVA || c == CONTENT_SLIME) && vlen(q - p.origin) < stt2_w &&
						t1 = c == G->CONTENT_SLIME_;
						t0 = (c == G->CONTENT_LAVA_) || t1;
						if (QI (t0))
						{
							t1 = qbi::vlen (q - E (p)->origin) < G->stt2_w;
						}
						t0 = t0 && t1;
						if (QI (t0))
						{
							// pointcontents(q + '0 0 40') == CONTENT_EMPTY)
							t1 = bi::pointcontents (q + glm::vec3 (0.0f, 0.0f, 40.0f)) == G->MGH_HORDE_SQUAD_CAT_ERROR_;
						}
						if (t0 && t1)
						{
							// stt2_w = vlen(q - p.origin);
							G->stt2_w = qbi::vlen (q - E (p)->origin);
							// stt2_at = q;
							G->stt2_at = q;
						}
						// }
						gz = gz + 32.0f;
					}
					// }
					gy = gy + 64.0f;
				}
				// stt2_x = stt2_x + 64;
				G->stt2_x = G->stt2_x + 64.0f;
				// return;
				return;
			}
			// if(stt2_w >= 99999)
			if (G->stt2_w >= 99999.0f)
			{
				// VR_STT2_Report("liquid_edge", TRUE, "SKIP: no lava or slime on this map");
				qc::VR_STT2_Report (qstr::liquid_edge, G->TRUE_, qstr::skip_no_lava_or_slime_on);
				// VR_STT2_End();
				qc::VR_STT2_End ();
				// return;
				return;
			}
			// vector pool = stt2_at;
			pool = G->stt2_at;
			// float placed = FALSE;
			placed = 0.0f;
			// for(float a3 = 0; a3 < 360 && !placed; a3 = a3 + 22.5)
			a3 = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((a3 < 360.0f) && (!placed)))
					break;
				// makevectors('0 1 0' * a3);
				bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a3);
				// for(float dd = 48; dd < 400 && !placed; dd = dd + 16)
				dd = 48.0f;
				for (;;)
				{
					frame.loop ();
					if (!((dd < 400.0f) && (!placed)))
						break;
					// vector at3 = pool + v_forward * dd;
					at3 = pool + (G->v_forward * dd);
					// at3_z = pool_z;
					at3.z = pool.z;
					// traceline(at3 + '0 0 64', at3 - '0 0 64', TRUE, world);
					bi::traceline (at3 + glm::vec3 (0.0f, 0.0f, 64.0f), at3 - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, G->world);
					// vector floor = trace_endpos;
					floor = G->trace_endpos;
					// float fc = pointcontents(floor + '0 0 1');
					fc = bi::pointcontents (floor + glm::vec3 (0.0f, 0.0f, 1.0f));
					// if(trace_fraction >= 1 || fc != CONTENT_EMPTY || !VR_STT2_Room(floor + '0 0 26'))
					t1 = fc != G->MGH_HORDE_SQUAD_CAT_ERROR_;
					t0 = (G->trace_fraction >= 1.0f) || t1;
					if (!QI (t0))
					{
						t1 = !qc::VR_STT2_Room (floor + glm::vec3 (0.0f, 0.0f, 26.0f));
					}
					if (t0 || t1)
					{
						// continue;
						// vector back = floor + '0 0 30' + v_forward * 72;
					}
					else
					{
						back = (floor + glm::vec3 (0.0f, 0.0f, 30.0f)) + (G->v_forward * 72.0f);
						// tracebox(floor + '0 0 30', '-16 -16 -24', '16 16 40', back, TRUE, world);
						bi::tracebox (floor + glm::vec3 (0.0f, 0.0f, 30.0f),
						              glm::vec3 (-16.0f, -16.0f, -24.0f),
						              glm::vec3 (16.0f, 16.0f, 40.0f),
						              back,
						              G->TRUE_,
						              G->world);
						// float roomBack = trace_fraction >= 1;
						roomBack = G->trace_fraction >= 1.0f;
						// traceline(back, back - '0 0 64', TRUE, world);
						bi::traceline (back, back - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, G->world);
						// roomBack = (roomBack && trace_fraction < 1 && fabs(trace_endpos_z - floor_z) < 4 &&
						t0 = roomBack && (G->trace_fraction < 1.0f);
						if (QI (t0))
						{
							t1 = qbi::fabs (G->trace_endpos.z - floor.z) < 4.0f;
						}
						t0 = t0 && t1;
						if (QI (t0))
						{
							// pointcontents(trace_endpos + '0 0 1') == CONTENT_EMPTY);
							t1 = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f)) ==
							     G->MGH_HORDE_SQUAD_CAT_ERROR_;
						}
						roomBack = t0 && t1;
						// if(!roomBack)
						if (!QI (roomBack))
						{
							// break; // (another way out of the pool)
							break;
						}
						// stt2_dir = floor + '0 0 30';
						G->stt2_dir = floor + glm::vec3 (0.0f, 0.0f, 30.0f);
						// stt2_m1 = VR_STT2_Spawn(back, a3 + 180, 0);
						G->stt2_m1 = qc::VR_STT2_Spawn (back, a3 + 180.0f, 0.0f);
						// stt2_at = pool - v_forward * 96;
						G->stt2_at = pool - (G->v_forward * 96.0f);
						// stt2_at_z = floor_z + 24;
						G->stt2_at.z = floor.z + 24.0f;
						// placed = TRUE;
						placed = G->TRUE_;
						// }
					}
					dd = dd + 16.0f;
				}
				// }
				a3 = a3 + 22.5f;
			}
			// if(!placed)
			if (!QI (placed))
			{
				// VR_STT2_Report("liquid_edge", TRUE, "SKIP: no dry floor found beside the pool");
				qc::VR_STT2_Report (qstr::liquid_edge, G->TRUE_, qstr::skip_no_dry_floor_found_beside);
				// VR_STT2_End();
				qc::VR_STT2_End ();
				// return;
				return;
			}
			// bprint(sprintf("stealthtest: liquid (%g) at %v, the grunt at %v, the point across %v\n", pointcontents(pool), pool,
			bi::pointcontents (pool);
			// stt2_m1.origin, stt2_at));
			bi::bprint (
			    bi::sprintf (qstr::stealthtest_liquid_g_at_v_the, F (OFS_RETURN), pool, E (G->stt2_m1)->origin, G->stt2_at));
			// cvar_set("vr_stealth_light_force", "0");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			// stt2_v = FALSE;
			G->stt2_v = G->cVR_OffHand;
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// m = stt2_m1;
		m = G->stt2_m1.ofs ();
		// if(stt2_stage == 1 && t > 0.6)
		if ((G->stt2_stage == 1.0f) && (t > 0.600000024f))
		{
			// VR_STT2_Calm(m, m.angles_y);
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			// VR_Stealth_Alert(m, stt2_at, STL_N_PROP, 1, FALSE);
			qc::VR_Stealth_Alert (Ent (m), G->stt2_at, G->VR_ATT_DAGGER_, 1.0f, G->cVR_OffHand);
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// float fc2 = pointcontents(m.origin + '0 0 1' * (m.mins_z + 2));
			fc2 = bi::pointcontents (E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->mins.z + 2.0f)));
			// if(fc2 == CONTENT_LAVA || fc2 == CONTENT_SLIME)
			t1 = fc2 == G->CONTENT_SLIME_;
			if ((fc2 == G->CONTENT_LAVA_) || t1)
			{
				// stt2_v = TRUE;
				G->stt2_v = G->TRUE_;
			}
			// if(t < 12 && m.health > 0 && m.stl_phase != STL_SEARCH && m.stl_state == STL_ALERT)
			t0 = t < 12.0f;
			if (QI (t0))
			{
				t1 = E (m)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (m)->stl_phase != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			if ((t0 && t1) && E (m)->stl_state == G->TRUE_)
			{
				// return;
				return;
			}
			// VR_STT2_Report("liquid_edge", !stt2_v && m.health > 0, sprintf("in it %g; health %g, phase %g after %.1f s, %.0f from the point, %.0f from the edge's first dry
			t0 = !G->stt2_v && E (m)->health > 0.0f;
			// stt2_v, m.health, m.stl_phase, t, vlen(m.origin - stt2_at), vlen(m.origin - stt2_dir)));
			t1 = qbi::vlen (E (m)->origin - G->stt2_at);
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt2_dir);
			bi::sprintf (qstr::in_it_g_health_g_phase, G->stt2_v, E (m)->health, E (m)->stl_phase, t, t1, F (OFS_RETURN));
			qc::VR_STT2_Report (qstr::liquid_edge, t0, Str (QI (F (OFS_RETURN))));
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// VR_STT2_End();
			qc::VR_STT2_End ();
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
void VR_STT2_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Report (Str (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_STT2_Stage ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Stage (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT2_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_End ();
	QCPP_DONEG ();
}
void VR_STT2_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_STT2_Spawn (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_STT2_Calm ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Calm (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_STT2_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_STT2_RemoveAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_RemoveAll ();
	QCPP_DONEG ();
}
void VR_STT2_Room ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT2_Room (QV (OFS_PARM0));
}
void VR_STT2_ClearWay ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT2_ClearWay (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_STT2_Walled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT2_Walled (QV (OFS_PARM0), F (OFS_PARM1));
}
void VR_STT2_Way ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT2_Way (Ent (I (OFS_PARM0)), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
	QSETV (OFS_RETURN, r);
}
void VR_STT2_Ways ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Ways (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_STT2_Heard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT2_Heard (Ent (I (OFS_PARM0)),
	                                    Str (I (OFS_PARM1)),
	                                    QV (OFS_PARM2),
	                                    Ent (I (OFS_PARM3)),
	                                    F (OFS_PARM4),
	                                    F (OFS_PARM5));
}
void VR_STT2_NoMissiles ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_NoMissiles (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_STT2_GunReach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT2_GunReach (F (OFS_PARM0));
}
void VR_STT2_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT2_Kind (F (OFS_PARM0));
}
void VR_STT2_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Start (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT2_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT2_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
