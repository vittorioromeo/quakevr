// vr_stealth_test2.cpp -- the game code of QuakeC's vr_stealth_test2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_stealth.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_stealth_test2.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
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
	if (!QI (xPass))
	{
		G->stt2_fails = G->stt2_fails + 1.0f;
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

// vr_stealth_test2.qc:51
void VR_STT2_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Stage);
	G->stt2_stage = xStage;
	G->stt2_t0 = G->time;
}

// vr_stealth_test2.qc:57
void VR_STT2_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_End);
	G->stt2_step = 0.0f;
	bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1);
	bi::cvar_set (qstr::vr_stealth_share_near, qstr::n256);
	bi::cvar_set (qstr::vr_stealth_share_view, qstr::n1000);
	bi::cvar_set (qstr::vr_stealth_noise_guns, qstr::n1_2);
	bi::cvar_set (qstr::vr_stealth_noise_blasts, qstr::n1_2);
}

// vr_stealth_test2.qc:68
Ent VR_STT2_Spawn (glm::vec3 at, float yaw, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Spawn);
	int e = qc::VR_Test_Spawn (G->world, xKind, at, -1.0f).ofs ();
	if (!e)
	{
		return G->world;
	}
	QSETF (e, fld::angles_y, 168001, yaw);
	return Ent (e);
}

// vr_stealth_test2.qc:80
void VR_STT2_Calm (Ent m, float yaw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Calm);
	if (m == G->world)
	{
		return;
	}
	m.set (&qfields::movetarget, G->world);
	m.set (&qfields::goalentity, G->world);
	m.set (&qfields::oldenemy, G->world);
	m.set (&qfields::enemy, G->world);
	m.set (&qfields::stl_state, qk::STL_IDLE);
	m.set (&qfields::stl_phase, 0.0f);
	m.set (&qfields::stl_meter, 0.0f);
	m.set (&qfields::stl_wary, 0.0f);
	m.set (&qfields::stl_lit, 0.0f);
	m.set (&qfields::stl_settle, 0.0f);
	m.set (&qfields::stl_heard, 0.0f);
	m.set (&qfields::stl_suspect, G->world);
	m.set (&qfields::health, 500.0f);
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	m.set (&qfields::ideal_yaw, yaw);
	m.set (&qfields::attack_finished, G->time + 1.0f);
	m.set (&qfields::pain_finished, 0.0f);
	const SelfScope selfScope (m);
	game::self ().set (&qfields::pausetime, 100000000.0f);
	QCALLD (E (G->self)->th_stand);
}

// vr_stealth_test2.qc:108
void VR_STT2_Remove (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Remove);
	if ((m != G->world) && QCPP_SNE (E (m)->classname, qstr::empty))
	{
		if ((E (m)->stl_marker != G->world) && QCPP_SEQ (E (E (m)->stl_marker)->classname, qstr::stl_marker))
		{
			bi::remove (E (m)->stl_marker);
		}
		bi::remove (m);
	}
}

// vr_stealth_test2.qc:120
void VR_STT2_RemoveAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_RemoveAll);
	qc::VR_STT2_Remove (G->stt2_m1);
	qc::VR_STT2_Remove (G->stt2_m2);
	qc::VR_STT2_Remove (G->stt2_m3);
	qc::VR_STT2_Remove (G->stt2_m4);
	G->stt2_m4 = G->world;
	G->stt2_m3 = G->world;
	G->stt2_m2 = G->world;
	G->stt2_m1 = G->world;
}

// vr_stealth_test2.qc:130
float VR_STT2_Room (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Room);
	bi::tracebox (at, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f), at, 1.0f, G->world);
	bool t1 = !G->trace_allsolid;
	return (!G->trace_startsolid) && t1 && (bi::pointcontents (at) == qk::CONTENT_EMPTY);
}

// vr_stealth_test2.qc:138
float VR_STT2_ClearWay (glm::vec3 org, glm::vec3 away, float xMax)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_ClearWay);
	float best = 0.0f;
	float pass = 0.0f;
	while (frame.turn ())
	{
		float t1 = best < 200.0f;
		if (!((pass < 2.0f) && t1))
			break;
		float a = 0.0f;
		while (frame.turn () && (a < 360.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			glm::vec3 d = G->v_forward;
			bool t0 = pass == 0.0f;
			if (t0)
			{
				t1 = qdot (d, away) > -0.100000001f;
			}
			if (t0 && t1)
			{
			}
			else
			{
				bi::tracebox (org,
				              glm::vec3 (-16.0f, -16.0f, -24.0f),
				              glm::vec3 (16.0f, 16.0f, 40.0f),
				              org + (d * xMax),
				              1.0f,
				              G->world);
				float len = G->trace_fraction * xMax;
				if (len > best)
				{
					best = len;
					G->stt2_dir = d;
				}
			}
			a = a + 22.5f;
		}
		pass = pass + 1.0f;
	}
	return best;
}

// vr_stealth_test2.qc:164
float VR_STT2_Walled (glm::vec3 org, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Walled);
	float a = 0.0f;
	while (frame.turn () && (a < 360.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
		glm::vec3 at = org + (G->v_forward * xDist);
		bi::traceline (org, at, 1.0f, G->world);
		if (G->trace_fraction >= 1.0f || !qc::VR_STT2_Room (at))
		{
		}
		else
		{
			G->stt2_at = at;
			return 1.0f;
		}
		a = a + 11.25f;
	}
	return 0.0f;
}

// vr_stealth_test2.qc:186
glm::vec3 VR_STT2_Way (Ent m, glm::vec3 org, Ent src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Way);
	if (m == G->world)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qc::VR_Stealth_NoisePath (org, m, src);
	glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::vlen ((E (m)->origin + E (m)->view_ofs) - org);
	return v0 + v1;
}

// vr_stealth_test2.qc:195
void VR_STT2_Ways (glm::vec3 org, Ent src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Ways);
	G->stt2_way1 = qc::VR_STT2_Way (G->stt2_m1, org, src);
	G->stt2_way2 = qc::VR_STT2_Way (G->stt2_m2, org, src);
	G->stt2_way3 = qc::VR_STT2_Way (G->stt2_m3, org, src);
}

// vr_stealth_test2.qc:204
float VR_STT2_Heard (Ent m, Str xName, glm::vec3 xWay, Ent src, float xKind, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Heard);
	float heard = (E (m)->stl_heard >= G->stt2_x) && (E (m)->stl_heard_kind == xKind) && (E (m)->stl_heard_src == src);
	float d = xWay.y;
	float f = xWay.x;
	float t90 = qc::VR_Stealth_Hearing (m);
	float reach = (G->stt2_r * t90) * f;
	float should = reach >= d;
	bi::bprint (bi::sprintf (qstr::stealthtest_s_0f_units_off_heard, xName, d, heard, f, reach, xWant));
	return (heard == should) && ((xWant < 0.0f) || (heard == xWant));
}

// vr_stealth_test2.qc:217
void VR_STT2_NoMissiles (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_NoMissiles);
	int e = bi::find (G->world, fld::classname, qstr::missile).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->owner == p)
		{
			bi::remove (Ent (e));
		}
		e = bi::find (Ent (e), fld::classname, qstr::missile).ofs ();
	}
	int e_77501 = bi::find (G->world, fld::classname, qstr::grenade).ofs ();
	while (frame.turn () && e_77501)
	{
		if (E (e_77501)->owner == p)
		{
			bi::remove (Ent (e_77501));
		}
		e_77501 = bi::find (Ent (e_77501), fld::classname, qstr::grenade).ofs ();
	}
}

// vr_stealth_test2.qc:229
float VR_STT2_GunReach (float xWeapon)
{
	const FnFrame frame (fnum::VR_STT2_GunReach);
	if (xWeapon == WID_SHOTGUN)
	{
		return 1100.0f;
	}
	if (xWeapon == WID_SUPER_SHOTGUN)
	{
		return 1300.0f;
	}
	if (xWeapon == WID_NAILGUN)
	{
		return 800.0f;
	}
	if (xWeapon == WID_NAILPISTOL)
	{
		return 700.0f;
	}
	if (xWeapon == WID_FLAREGUN)
	{
		return 600.0f;
	}
	if (xWeapon == WID_REVOLVER)
	{
		return 1200.0f;
	}
	if (xWeapon == WID_SUPER_NAILGUN)
	{
		return 900.0f;
	}
	if ((xWeapon == WID_GRENADE_LAUNCHER) || (xWeapon == WID_PROXIMITY_GUN))
	{
		return 600.0f;
	}
	if ((xWeapon == WID_ROCKET_LAUNCHER) || (xWeapon == WID_LIGHTNING) || (xWeapon == WID_LASER_CANNON))
	{
		return 900.0f;
	}
	if (xWeapon == WID_CHAINSAW)
	{
		return 700.0f;
	}
	if (xWeapon == WID_GRAPPLE)
	{
		return 250.0f;
	}
	return 1000.0f;
}

// vr_stealth_test2.qc:246
float VR_STT2_Kind (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Kind);
	float ternary;
	float n = qbi::cvar_hget (G->cvarh_vr_stealth_test_kinds);
	if (n > 0.0f)
	{
		if (i == 0.0f)
		{
			ternary = n;
			return ternary;
		}
		ternary = -1.0f;
		return ternary;
	}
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
	return -1.0f;
}

// vr_stealth_test2.qc:266
void VR_STT2_Start (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Start);
	G->stt2_p = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	G->stt2_phome = E (G->stt2_p)->origin;
	G->stt2_fails = 0.0f;
	G->stt2_step = xAsk;
	G->stt2_kind_i = 0.0f;
	G->stt2_v = 0.0f;
	qc::VR_STT2_Stage (0.0f);
	if (xAsk == 131.0f)
	{
		qc::VR_STT6_Start ();
	}
	if ((xAsk >= 132.0f) && (xAsk <= 134.0f))
	{
		qc::VR_STT7_Start ();
	}
}

// vr_stealth_test2.qc:291
void VR_STT2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT2_Frame);
	float t0;
	int m;
	if ((G->stt2_step >= 110.0f) && (G->stt2_step < 120.0f))
	{
		qc::VR_STT3_Frame ();
		return;
	}
	if ((G->stt2_step >= 120.0f) && (G->stt2_step < 130.0f))
	{
		qc::VR_STT4_Frame ();
		return;
	}
	if (G->stt2_step == 130.0f)
	{
		qc::VR_STT5_Frame ();
		return;
	}
	if (G->stt2_step == 131.0f)
	{
		qc::VR_STT6_Frame ();
		return;
	}
	float t1 = G->stt2_step <= 134.0f;
	if ((G->stt2_step >= 132.0f) && t1)
	{
		qc::VR_STT7_Frame ();
		return;
	}
	int p = G->stt2_p.ofs ();
	float t = G->time - G->stt2_t0;
	int os = G->self.ofs ();
	if (G->stt2_step == 100.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			bi::makevectors (qc::VRGetWeaponFireRot (game::self (), qk::cVR_MainHand));
			glm::vec3 aim = G->v_forward;
			aim.z = 0.0f;
			float base = qc::VR_STT2_GunReach (E (p)->weapon);
			QSETV (OFS_RETURN, qbi::normalize (aim));
			float room = qc::VR_STT2_ClearWay (E (p)->origin, QV (OFS_RETURN), 1400.0f);
			G->stt2_s = qbi::min_ (1.0f, (room - 48.0f) / (1.25f * base));
			bi::sprintf (qstr::n3f, G->stt2_s);
			bi::cvar_set (qstr::vr_stealth_noise_guns, Str (QI (F (OFS_RETURN))));
			G->stt2_s = qbi::cvar_hget (G->cvarh_vr_stealth_noise_guns);
			if (G->stt2_s < 0.0799999982f)
			{
				bi::sprintf (qstr::gun_g, E (p)->weapon);
				t0 = F (OFS_RETURN);
				bi::sprintf (qstr::no_room_0f_units, room);
				qc::VR_STT2_Report (Str (QI (t0)), 0.0f, Str (QI (F (OFS_RETURN))));
				qc::VR_STT2_End ();
				return;
			}
			G->stt2_r = base * G->stt2_s;
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			float yaw = bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir);
			G->stt2_m1 = qc::VR_STT2_Spawn ((E (p)->origin + ((G->stt2_dir * 0.800000012f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw,
			                                0.0f);
			G->stt2_m2 = qc::VR_STT2_Spawn ((E (p)->origin + ((G->stt2_dir * 1.20000005f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw,
			                                0.0f);
			G->stt2_m3 = G->world;
			if (qc::VR_STT2_Walled (E (p)->origin, 0.800000012f * G->stt2_r) != 0.0f)
			{
				G->stt2_m3 = qc::VR_STT2_Spawn (G->stt2_at + glm::vec3 (0.0f, 0.0f, 8.0f), yaw, 0.0f);
			}
			G->stt2_w = E (p)->stl_shot_time;
			bi::bprint (bi::sprintf (qstr::stealthtest_gun_g_reach_0f_x, E (p)->weapon, base, G->stt2_s, G->stt2_r, room));
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) && (t > 0.5f))
		{
			qc::VR_STT2_Calm (G->stt2_m1, E (G->stt2_m1)->angles.y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
			qc::VR_STT2_Calm (G->stt2_m3, E (G->stt2_m3)->angles.y);
			G->stt2_x = G->time;
			bi::bprint (qstr::stealthtest_gun_ready_nl);
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if (G->stt2_stage == 2.0f)
		{
			if (E (p)->stl_shot_time > G->stt2_w)
			{
				G->stt2_v = G->time;
				qc::VR_STT2_Ways (E (p)->origin, Ent (p));
				qc::VR_STT2_NoMissiles (Ent (p));
				qc::VR_STT2_Stage (3.0f);
				return;
			}
			if (t > 5.0f)
			{
				F (OFS_PARM0) = bi::sprintf (qstr::gun_g, E (p)->weapon).bits ();
				F (OFS_PARM1) = 0.0f;
				I (OFS_PARM2) = qstr::no_shot_the_trigger_pulled.id ();
				QCPP_CALL (168596, 3, game::entry<qc::VR_STT2_Report>);
				qc::VR_STT2_RemoveAll ();
				qc::VR_STT2_End ();
			}
			return;
		}
		if (G->stt2_stage == 3.0f)
		{
			qc::VR_STT2_NoMissiles (Ent (p));
			if (t < 0.300000012f)
			{
				return;
			}
			float loud = E (p)->stl_loud / G->stt2_s;
			F (OFS_RETURN) = qc::VR_STT2_GunReach (E (p)->weapon);
			bi::bprint (
			    bi::sprintf (qstr::stealthtest_the_shot_s_noise_reach, E (p)->stl_loud, G->stt2_s, loud, F (OFS_RETURN)));
			float ok = qbi::fabs (loud - qc::VR_STT2_GunReach (E (p)->weapon)) < 2.0f;
			ok = qc::VR_STT2_Heard (G->stt2_m1, qstr::near_0_8, G->stt2_way1, Ent (p), qk::STL_N_GUN, 1.0f) && ok;
			ok = qc::VR_STT2_Heard (G->stt2_m2, qstr::far_1_2, G->stt2_way2, Ent (p), qk::STL_N_GUN, 0.0f) && ok;
			if (G->stt2_m3 != G->world)
			{
				ok = qc::VR_STT2_Heard (G->stt2_m3, qstr::behind_a_wall_0_8, G->stt2_way3, Ent (p), qk::STL_N_GUN, 0.0f) &&
				     ok;
			}
			else
			{
				bi::bprint (qstr::stealthtest_no_walled_place_found_nl);
				ok = 0.0f;
			}
			bi::sprintf (qstr::gun_g, E (p)->weapon);
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::weapon_g_reach_0f, E (p)->weapon, loud);
			qc::VR_STT2_Report (Str (QI (t0)), ok, Str (QI (F (OFS_RETURN))));
			qc::VR_STT2_RemoveAll ();
			qc::VR_STT2_End ();
		}
		return;
	}
	if (G->stt2_step == 101.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			float room1 = qc::VR_STT2_ClearWay (E (p)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1400.0f);
			G->stt2_s = qbi::min_ (1.0f, (room1 - 48.0f) / 1000.0f);
			bi::sprintf (qstr::n3f, G->stt2_s);
			bi::cvar_set (qstr::vr_stealth_noise_blasts, Str (QI (F (OFS_RETURN))));
			G->stt2_s = qbi::cvar_hget (G->cvarh_vr_stealth_noise_blasts);
			G->stt2_at = E (p)->origin;
			G->stt2_r = 800.0f * G->stt2_s;
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			float yaw1 = bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir);
			G->stt2_m1 = qc::VR_STT2_Spawn ((G->stt2_at + ((G->stt2_dir * 0.800000012f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw1,
			                                0.0f);
			G->stt2_m2 = qc::VR_STT2_Spawn ((G->stt2_at + ((G->stt2_dir * 1.20000005f) * G->stt2_r)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                yaw1,
			                                0.0f);
			G->stt2_m3 = G->world;
			glm::vec3 blastAt = G->stt2_at;
			if (qc::VR_STT2_Walled (blastAt, 0.800000012f * G->stt2_r) != 0.0f)
			{
				G->stt2_m3 = qc::VR_STT2_Spawn (G->stt2_at + glm::vec3 (0.0f, 0.0f, 8.0f), yaw1, 0.0f);
			}
			G->stt2_at = blastAt;
			bi::bprint (bi::sprintf (qstr::stealthtest_blasts_reach_x_2f_room, G->stt2_s, room1));
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) && (t > 0.5f))
		{
			qc::VR_STT2_Calm (G->stt2_m1, E (G->stt2_m1)->angles.y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
			qc::VR_STT2_Calm (G->stt2_m3, E (G->stt2_m3)->angles.y);
			G->stt2_x = G->time;
			int b = bi::spawn ().ofs ();
			bi::setorigin (Ent (b), G->stt2_at);
			qc::VR_STT2_Ways (G->stt2_at, G->world);
			qc::T_RadiusDamage (Ent (b), G->world, 50.0f, G->world);
			bi::remove (Ent (b));
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if ((G->stt2_stage == 2.0f) && (t > 0.300000012f))
		{
			G->stt2_r = 800.0f * G->stt2_s;
			float okSmall = qc::VR_STT2_Heard (G->stt2_m1, qstr::small_near_0_8, G->stt2_way1, G->world, qk::STL_N_BLAST, 1.0f);
			okSmall = qc::VR_STT2_Heard (G->stt2_m2, qstr::small_far_1_2, G->stt2_way2, G->world, qk::STL_N_BLAST, 0.0f) &&
			          okSmall;
			if (G->stt2_m3 != G->world)
			{
				okSmall = qc::VR_STT2_Heard (G->stt2_m3, qstr::small_behind_a_wall_0_8, G->stt2_way3, G->world, qk::STL_N_BLAST, 0.0f) &&
				          okSmall;
			}
			t0 = okSmall && (G->stt2_m3 != G->world);
			bi::sprintf (qstr::damage_50_reach_0f, G->stt2_r);
			qc::VR_STT2_Report (qstr::blast_small, t0, Str (QI (F (OFS_RETURN))));
			G->stt2_x = G->time;
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::setorigin (Ent (p), G->stt2_phome);
			int b2 = bi::spawn ().ofs ();
			bi::setorigin (Ent (b2), G->stt2_at);
			qc::VR_STT2_Ways (G->stt2_at, G->world);
			qc::T_RadiusDamage (Ent (b2), G->world, 200.0f, G->world);
			bi::remove (Ent (b2));
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if ((G->stt2_stage == 3.0f) && (t > 0.300000012f))
		{
			G->stt2_r = 1600.0f * G->stt2_s;
			float okBig = qc::VR_STT2_Heard (G->stt2_m1, qstr::big_near, G->stt2_way1, G->world, qk::STL_N_BLAST, 1.0f);
			okBig = qc::VR_STT2_Heard (G->stt2_m2, qstr::big_far, G->stt2_way2, G->world, qk::STL_N_BLAST, 1.0f) && okBig;
			if (G->stt2_m3 != G->world)
			{
				okBig = qc::VR_STT2_Heard (G->stt2_m3, qstr::big_behind_a_wall, G->stt2_way3, G->world, qk::STL_N_BLAST, -1.0f) &&
				        okBig;
			}
			bi::sprintf (qstr::damage_200_reach_0f, G->stt2_r);
			qc::VR_STT2_Report (qstr::blast_big, okBig, Str (QI (F (OFS_RETURN))));
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::setorigin (Ent (p), G->stt2_phome);
			qc::VR_STT2_RemoveAll ();
			qc::VR_STT2_End ();
		}
		return;
	}
	if (G->stt2_step == 102.0f)
	{
		int p2 = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		if (G->stt2_stage == 0.0f)
		{
			if (p2 == G->world.ofs ())
			{
				qc::VR_STT2_Report (qstr::coop, 0.0f, qstr::no_second_player);
				qc::VR_STT2_End ();
				return;
			}
			t0 = bi::clientlight (Ent (p));
			t1 = bi::stealthlight (E (p)->origin);
			float t2 = bi::clientlight (Ent (p2));
			bi::stealthlight (E (p2)->origin);
			bi::bprint (bi::sprintf (qstr::stealthtest_coop_host_light_1f_the, t0, t1, t2, F (OFS_RETURN)));
			t0 = bi::clientlight (Ent (p)) >= 0.0f && bi::clientlight (Ent (p2)) >= 0.0f;
			t1 = bi::clientlight (Ent (p));
			bi::sprintf (qstr::host_1f_client_1f, t1, bi::clientlight (Ent (p2)));
			qc::VR_STT2_Report (qstr::coop_client_light, t0, Str (QI (F (OFS_RETURN))));
			glm::vec3 beam = bi::flashlightbeam (Ent (p2), 2.0f);
			glm::vec3 beam1 = bi::flashlightbeam (Ent (p), 2.0f);
			t0 = (beam.x == 1.0f) && (beam.y > 100.0f) && (beam1.x == 0.0f);
			bi::sprintf (qstr::client_s_lamp_on_g_range, beam.x, beam.y, beam.z, beam1.x);
			qc::VR_STT2_Report (qstr::coop_client_lamp_known, t0, Str (QI (F (OFS_RETURN))));
			float room2 = qc::VR_STT2_ClearWay (E (p)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 400.0f);
			G->stt2_mhome = (E (p)->origin + (G->stt2_dir * qbi::min_ (220.0f, room2 - 40.0f))) +
			                glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (G->stt2_mhome, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
			G->stt2_at = G->stt2_dir;
			qc::stuffcmd (Ent (p2), qstr::echo_mark_lamp_toggled_by_the);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n1);
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			qc::VR_STT2_Stage (1.0f);
			G->stt2_kind_i = 0.0f;
			return;
		}
		m = G->stt2_m1.ofs ();
		float lit2 = G->stt2_kind_i == 0.0f;
		Ent (p).set (&qfields::stl_light, lit2 != 0.0f ? 0.0f : 128.0f);
		Ent (p2).set (&qfields::stl_light, lit2 != 0.0f ? 128.0f : 0.0f);
		t0 = G->time + 0.5f;
		Ent (p2).set (&qfields::stl_light_time, t0);
		Ent (p).set (&qfields::stl_light_time, t0);
		if ((G->stt2_stage == 1.0f) && (t > 1.0f))
		{
			if (G->stt2_kind_i == 0.0f)
			{
				glm::vec3 beamOff = bi::flashlightbeam (Ent (p2), 2.0f);
				t0 = beamOff.x == 0.0f;
				bi::sprintf (qstr::client_s_lamp_on_g, beamOff.x);
				qc::VR_STT2_Report (qstr::coop_client_lamp_off_known, t0, Str (QI (F (OFS_RETURN))));
			}
			bi::setorigin (Ent (m), G->stt2_mhome);
			G->self = Ent (m);
			bi::droptofloor ();
			G->self = Ent (os);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_at));
			bi::setorigin (Ent (p),
			               ((E (m)->origin - (G->stt2_at * 200.0f)) + (G->v_right * 32.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
			bi::setorigin (Ent (p2),
			               ((E (m)->origin - (G->stt2_at * 200.0f)) - (G->v_right * 32.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
			Ent (p2).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			qc::VR_STT2_Calm (Ent (m), bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_at));
			G->stt2_v = -1.0f;
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if (G->stt2_stage == 2.0f)
		{
			if ((E (m)->enemy != G->world) && (G->stt2_v < 0.0f))
			{
				G->stt2_v = t;
			}
			if ((t < 6.0f) && (E (m)->enemy == G->world))
			{
				return;
			}
			int want = lit2 != 0.0f ? p2 : p;
			int ternary_77536 = lit2 != 0.0f ? qstr::coop_meter_client_lit.id () : qstr::coop_meter_host_lit.id ();
			t0 = (E (m)->enemy.ofs () == want) && (G->stt2_v > 0.0f) && (G->stt2_v < 4.5f);
			int ternary_77537 = E (m)->enemy.ofs () == p
			                        ? qstr::the_host.id ()
			                        : (E (m)->enemy.ofs () == p2 ? qstr::the_client.id () : qstr::nobody.id ());
			bi::sprintf (qstr::spotted_s_after_2f_s_the,
			             ternary_77537,
			             G->stt2_v,
			             lit2 != 0.0f ? qstr::the_client.id () : qstr::the_host.id ());
			qc::VR_STT2_Report (Str (ternary_77536), t0, Str (QI (F (OFS_RETURN))));
			if (G->stt2_kind_i == 0.0f)
			{
				G->stt2_kind_i = 1.0f;
				qc::VR_STT2_Stage (1.0f);
				return;
			}
			// (his lamp on again)
			qc::stuffcmd (Ent (p2), qstr::vr_flashlight_toggle_nl);
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			bi::setorigin (Ent (p), G->stt2_phome);
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			qc::VR_STT2_Stage (4.0f);
			return;
		}
		if (G->stt2_stage == 4.0f)
		{
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			if (t < 1.0f)
			{
				return;
			}
			glm::vec3 lens = bi::flashlightbeam (Ent (p2), 0.0f);
			glm::vec3 dir = bi::flashlightbeam (Ent (p2), 1.0f);
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			bi::setorigin (Ent (p), G->stt2_phome);
			qc::VR_STT2_Calm (Ent (m), bi::vectoyaw (dir));
			bi::traceline (lens, lens + (dir * 160.0f), 1.0f, Ent (p2));
			bi::setorigin (Ent (m), (G->trace_endpos - (dir * 24.0f)) - glm::vec3 (0.0f, 0.0f, 8.0f));
			G->self = Ent (m);
			bi::droptofloor ();
			G->self = Ent (os);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			G->stt2_at = lens;
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if (G->stt2_stage == 3.0f)
		{
			Ent (p2).set (&qfields::stl_light_time, 0.0f);
			Ent (p).set (&qfields::stl_light_time, 0.0f);
			if (t < 1.5f)
			{
				return;
			}
			glm::vec3 beam2 = bi::flashlightbeam (Ent (p2), 2.0f);
			t0 = (E (m)->stl_state == qk::STL_ALERT) && (qbi::vlen (E (m)->stl_point - G->stt2_at) < 48.0f);
			F (OFS_RETURN) = qbi::vlen (E (m)->stl_point - G->stt2_at);
			bi::sprintf (qstr::state_g_its_point_0f_from, E (m)->stl_state, F (OFS_RETURN), beam2.x);
			qc::VR_STT2_Report (qstr::coop_client_lamp_lights_it, t0, Str (QI (F (OFS_RETURN))));
			bi::bprint (bi::sprintf (qstr::stealthtest_done_g_failed_nl, G->stt2_fails));
			if (qbi::cvar_hget (G->cvarh_vr_stealth_test_quitclient) != 0.0f)
			{
				// (stealth_mp_test.sh sets it: its client waits for this)
				qc::stuffcmd (Ent (p2), qstr::echo_mark_told_to_quit_disconnect);
			}
			qc::VR_STT2_RemoveAll ();
			qc::VR_STT2_End ();
		}
		return;
	}
	if (G->stt2_step == 103.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			float want_77549 = qbi::cvar_hget (G->cvarh_vr_stealth_test_count);
			want_77549 = want_77549 > 0.0f ? want_77549 : 60.0f;
			float n = 0.0f;
			float ring = 80.0f;
			while (frame.turn () && (ring < 1600.0f) && (n < want_77549))
			{
				float a2 = 0.0f;
				while (frame.turn ())
				{
					t1 = n < want_77549;
					if (!((a2 < 360.0f) && t1))
						break;
					bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a2);
					glm::vec3 at2 = (E (p)->origin + (G->v_forward * ring)) + glm::vec3 (0.0f, 0.0f, 8.0f);
					if (!QI (qc::VR_STT2_Room (at2)))
					{
					}
					else
					{
						bi::traceline (E (p)->origin, at2, 1.0f, Ent (p));
						if ((G->trace_fraction < 1.0f) && (qbi::random () < 0.300000012f))
						{
							// (most in his sight)
						}
						else
						{
							int g_ = qc::VR_STT2_Spawn (at2, a2 + 180.0f, 0.0f).ofs ();
							if (g_)
							{
								// (the scene's: taken away after)
								Ent (g_).set (&qfields::stl_notice, 77.0f);
								n = n + 1.0f;
							}
						}
					}
					a2 = a2 + qbi::max_ (5.0f, 3500.0f / ring);
				}
				ring = ring + 56.0f;
			}
			bi::cvar_set (qstr::vr_stealth_light_force,
			              Str (QI (bi::ftos (qbi::cvar_hget (G->cvarh_vr_stealth_light_dark) + 0.5f).bits ())));
			bi::bprint (bi::sprintf (qstr::stealthtest_horde_g_grunts_nl, n));
			G->stt2_v = n;
			G->stt2_tick = 0.0f;
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) && (t > 0.600000024f))
		{
			float k = 0.0f;
			int h = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
			while (frame.turn () && h)
			{
				if (E (h)->stl_notice == 77.0f)
				{
					qc::VR_STT2_Calm (Ent (h), E (h)->angles.y);
					Ent (h).set (&qfields::stl_notice, 78.0f);
					k = k + 1.0f;
					if (qc::mod (k, 6.0f) == 0.0f)
					{
						qc::T_Damage (Ent (h), G->world, G->world, E (h)->health + 1.0f);
					}
				}
				h = bi::findflags (Ent (h), fld::flags, qk::FL_MONSTER).ofs ();
			}
			bi::bprint (qstr::stealthtest_horde_ready_nl);
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if (G->stt2_stage == 2.0f)
		{
			if (G->time >= G->stt2_tick)
			{
				G->stt2_tick = G->time + 2.0f;
				bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::random ()) * 360.0f);
				bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * 400.0f), 1.0f, Ent (p));
				qc::VR_Stealth_Noise (G->trace_endpos - (G->v_forward * 16.0f), 350.0f, G->world, qk::STL_N_PROP);
			}
			if (t < 20.0f)
			{
				return;
			}
			float awake = 0.0f;
			float alert = 0.0f;
			float idle = 0.0f;
			int h2 = bi::nextent (G->world).ofs ();
			while (frame.turn () && h2)
			{
				if (E (h2)->stl_notice != 78.0f)
				{
				}
				else if (E (h2)->enemy != G->world)
				{
					awake = awake + 1.0f;
				}
				else if (E (h2)->stl_state == qk::STL_ALERT)
				{
					alert = alert + 1.0f;
				}
				else
				{
					idle = idle + 1.0f;
				}
				h2 = bi::nextent (Ent (h2)).ofs ();
			}
			bi::bprint (bi::sprintf (qstr::stealthtest_horde_done_g_idle_g, idle, alert, awake));
			int h3 = bi::nextent (G->world).ofs ();
			while (frame.turn () && h3)
			{
				if (E (h3)->stl_notice == 78.0f)
				{
					qc::VR_STT2_Remove (Ent (h3));
				}
				h3 = bi::nextent (Ent (h3)).ofs ();
			}
			qc::VR_STT2_End ();
		}
		return;
	}
	if (G->stt2_step == 104.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			G->stt2_m1 = qc::VR_STT2_Spawn ((E (p)->origin + (G->v_forward * 150.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) && (t > 0.5f))
		{
			m = G->stt2_m1.ofs ();
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			bi::makevectors (E (m)->angles);
			bi::traceline (E (m)->origin, E (m)->origin - (G->v_forward * 250.0f), 1.0f, Ent (m));
			qc::VR_Stealth_Alert (Ent (m), G->trace_endpos + (G->v_forward * 24.0f), qk::STL_N_PROP, 1.0f, 0.0f);
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if ((G->stt2_stage == 2.0f) && (t > 2.0f))
		{
			m = G->stt2_m1.ofs ();
			bi::bprint (bi::sprintf (qstr::stealthtest_saveload_before_state_g,
			                         E (m)->stl_state,
			                         E (m)->stl_phase,
			                         E (m)->origin,
			                         E (m)->stl_post,
			                         E (m)->stl_point,
			                         E (E (m)->goalentity)->classname.bits ()));
			// (the light stays forced dark: the load restores the cvar's as it was)
			G->stt2_step = 0.0f;
		}
		return;
	}
	if (G->stt2_step == 105.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			G->stt2_m1 = G->world;
			int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
			while (frame.turn () && e)
			{
				t0 = E (e)->stl_state == qk::STL_ALERT;
				if (QI (t0))
				{
					t1 = E (e)->health > 0.0f;
				}
				if (t0 && t1)
				{
					G->stt2_m1 = Ent (e);
				}
				e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
			}
			m = G->stt2_m1.ofs ();
			if (m == G->world.ofs ())
			{
				qc::VR_STT2_Report (qstr::saveload, 0.0f, qstr::no_alert_monster_after_the_load);
				qc::VR_STT2_End ();
				return;
			}
			bi::bprint (bi::sprintf (qstr::stealthtest_saveload_after_state_g_phase,
			                         E (m)->stl_state,
			                         E (m)->stl_phase,
			                         E (m)->origin,
			                         E (m)->stl_post,
			                         E (m)->stl_point,
			                         E (E (m)->goalentity)->classname.bits (),
			                         float (E (m)->goalentity == E (m)->stl_marker)));
			G->stt2_v = E (m)->stl_phase;
			G->stt2_w = 9999.0f;
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		m = G->stt2_m1.ofs ();
		G->stt2_w = qbi::min_ (G->stt2_w, qbi::vlen (E (m)->origin - E (m)->stl_point));
		if ((E (m)->stl_state == qk::STL_IDLE) || (t > 45.0f) || (E (m)->health <= 0.0f))
		{
			t0 = (E (m)->stl_state == qk::STL_IDLE) && (E (m)->enemy == G->world) &&
			     (qbi::vlen (E (m)->origin - E (m)->stl_post) < 40.0f) && (G->stt2_w < 90.0f);
			int ternary_77566 = E (m)->stl_state == qk::STL_IDLE ? qstr::idle.id () : qstr::still_alert.id ();
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - E (m)->stl_post);
			bi::sprintf (qstr::phase_after_the_load_g_came, G->stt2_v, G->stt2_w, ternary_77566, F (OFS_RETURN), t);
			qc::VR_STT2_Report (qstr::saveload, t0, Str (QI (F (OFS_RETURN))));
			qc::VR_STT2_RemoveAll ();
			qc::VR_STT2_End ();
		}
		return;
	}
	if (G->stt2_step == 106.0f)
	{
		float kind = qc::VR_STT2_Kind (G->stt2_kind_i);
		if (kind < 0.0f)
		{
			bi::bprint (bi::sprintf (qstr::stealthtest_kinds_done_g_failed_nl, G->stt2_fails));
			qc::VR_STT2_End ();
			return;
		}
		if (G->stt2_stage == 0.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			bi::setorigin (Ent (p), G->stt2_phome);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->stt2_m1 = qc::VR_STT2_Spawn ((G->stt2_phome + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                kind);
			if (G->stt2_m1 == G->world)
			{
				bi::bprint (bi::sprintf (qstr::stealthtest_kind_g_not_installed_nl, kind));
				G->stt2_kind_i = G->stt2_kind_i + 1.0f;
				return;
			}
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		m = G->stt2_m1.ofs ();
		if (QCPP_SEQ (E (m)->classname, qstr::empty) || (E (m)->health <= 0.0f))
		{
			F (OFS_PARM0) = bi::sprintf (qstr::kind_g, kind).bits ();
			F (OFS_PARM1) = 0.0f;
			I (OFS_PARM2) = qstr::it_died_or_went.id ();
			QCPP_CALL (169733, 3, game::entry<qc::VR_STT2_Report>);
			G->stt2_m1 = G->world;
			G->stt2_kind_i = G->stt2_kind_i + 1.0f;
			qc::VR_STT2_Stage (0.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) && (t > 0.800000012f))
		{
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			float applies = qc::VR_Stealth_Applies (Ent (m));
			if (!QI (applies))
			{
				// float fly = (m.flags & (FL_FLY | FL_SWIM)) != 0;
				float fly = (float)((int)E (m)->flags & (int)3.0f) != 0.0f;
				float dormant = E (m)->takedamage == qk::DAMAGE_NO || E (m)->solid == qk::SOLID_NOT;
				bi::sprintf (qstr::kind_g, kind);
				t1 = F (OFS_RETURN);
				t0 = (E (m)->stl_class < 0.0f) || dormant;
				bi::sprintf (qstr::s_left_to_quake_s_ai, E (m)->classname.bits (), E (m)->stl_class, fly, dormant);
				qc::VR_STT2_Report (Str (QI (t1)), t0, Str (QI (F (OFS_RETURN))));
				qc::VR_STT2_Remove (Ent (m));
				G->stt2_m1 = G->world;
				G->stt2_kind_i = G->stt2_kind_i + 1.0f;
				qc::VR_STT2_Stage (0.0f);
				return;
			}
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if ((G->stt2_stage == 2.0f) && (t > 2.0f))
		{
			G->stt2_v = (E (m)->enemy == G->world) && (E (m)->stl_state == qk::STL_IDLE);
			bi::makevectors (E (m)->angles);
			bi::traceline (E (m)->origin, E (m)->origin + (G->v_right * 160.0f), 1.0f, Ent (m));
			G->stt2_at = G->trace_endpos - (G->v_right * 16.0f);
			qc::VR_Stealth_Noise (G->stt2_at, 400.0f, G->world, qk::STL_N_PROP);
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if ((G->stt2_stage == 3.0f) && (t > 0.5f))
		{
			G->stt2_w = E (m)->stl_state == qk::STL_ALERT ? 1.0f : 0.0f;
			G->stt2_x = E (m)->stl_phase;
			qc::VR_STT2_Stage (4.0f);
			return;
		}
		if ((G->stt2_stage == 4.0f) && (t > 4.0f))
		{
			G->stt2_x = qbi::max_ (G->stt2_x, E (m)->stl_phase);
			qc::VR_STT2_Calm (Ent (m), bi::vectoyaw (E (p)->origin - E (m)->origin));
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			G->stt2_r = -1.0f;
			qc::VR_STT2_Stage (5.0f);
			return;
		}
		if (G->stt2_stage == 5.0f)
		{
			if ((E (m)->enemy.ofs () == p) && (G->stt2_r < 0.0f))
			{
				G->stt2_r = t;
			}
			if (t < 8.0f && E (m)->enemy.ofs () != p)
			{
				return;
			}
			t0 = bi::sprintf (qstr::kind_g, kind).bits ();
			t1 = (G->stt2_v && G->stt2_w) && (G->stt2_r > 0.0f);
			bi::sprintf (qstr::s_dark_in_front_idle_g, E (m)->classname.bits (), G->stt2_v, G->stt2_w, G->stt2_x, G->stt2_r);
			qc::VR_STT2_Report (Str (QI (t0)), t1, Str (QI (F (OFS_RETURN))));
			qc::VR_STT2_Remove (Ent (m));
			G->stt2_m1 = G->world;
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			G->stt2_kind_i = G->stt2_kind_i + 1.0f;
			qc::VR_STT2_Stage (0.0f);
		}
		return;
	}
	if (G->stt2_step == 107.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			G->stt2_m1 = qc::VR_STT2_Spawn ((E (p)->origin + (G->v_forward * 220.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			G->stt2_m2 = qc::VR_STT2_Spawn (((E (p)->origin + (G->v_forward * 220.0f)) + (G->v_right * 96.0f)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			G->stt2_m3 = qc::VR_STT2_Spawn (((E (p)->origin + (G->v_forward * 220.0f)) - (G->v_right * 96.0f)) +
			                                    glm::vec3 (0.0f, 0.0f, 8.0f),
			                                E (p)->v_viewangle.y + 180.0f,
			                                0.0f);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) && (t > 0.600000024f))
		{
			qc::VR_STT2_Calm (G->stt2_m1, E (G->stt2_m1)->angles.y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
			qc::VR_STT2_Calm (G->stt2_m3, E (G->stt2_m3)->angles.y);
			G->stt2_m2.set (&qfields::health, 30.0f);
			G->stt2_x = G->time;
			qc::T_Damage (G->stt2_m1, G->stt2_m2, G->stt2_m2, 5.0f);
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if ((G->stt2_stage == 2.0f) && (t > 1.5f))
		{
			G->stt2_v = E (G->stt2_m1)->enemy == G->stt2_m2;
			G->stt2_w = E (G->stt2_m3)->enemy == G->world;
			qc::T_Damage (G->stt2_m2, G->world, G->world, 1000.0f);
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if ((G->stt2_stage == 3.0f) && (t > 6.0f))
		{
			m = G->stt2_m1.ofs ();
			bi::bprint (bi::sprintf (qstr::stealthtest_the_third_heard_g_kind,
			                         float (E (G->stt2_m3)->stl_heard >= G->stt2_x),
			                         E (G->stt2_m3)->stl_heard_kind,
			                         E (QI (E (G->stt2_m3)->stl_heard_src.bits ()))->classname.bits (),
			                         E (G->stt2_m3)->stl_state));
			t0 = G->stt2_v && G->stt2_w && (E (m)->enemy == G->world) && (E (m)->health > 0.0f);
			bi::sprintf (qstr::fought_the_other_g_the_third,
			             G->stt2_v,
			             G->stt2_w,
			             E (E (m)->enemy)->classname.bits (),
			             E (m)->stl_state,
			             E (m)->stl_meter);
			qc::VR_STT2_Report (qstr::infighting, t0, Str (QI (F (OFS_RETURN))));
			qc::VR_STT2_RemoveAll ();
			qc::VR_STT2_End ();
		}
		return;
	}
	if (G->stt2_step == 108.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			if (G->stt2_v == 0.0f)
			{
				G->stt2_v = 1.0f;
				// (round him: the world's bounds aren't set for QC)
				G->stt2_dir = E (p)->origin - glm::vec3 (3072.0f, 3072.0f, 1024.0f);
				G->stt2_x = G->stt2_dir.x;
				G->stt2_w = 99999.0f;
				G->stt2_at = glm::vec3 (0.0f, 0.0f, 0.0f);
				return;
			}
			if (G->stt2_x <= (E (p)->origin.x + 3072.0f))
			{
				float gy = G->stt2_dir.y;
				while (frame.turn () && (gy <= (G->stt2_dir.y + 6144.0f)))
				{
					float gz = G->stt2_dir.z;
					while (frame.turn () && (gz <= (G->stt2_dir.z + 2048.0f)))
					{
						glm::vec3 q = ((glm::vec3 (1.0f, 0.0f, 0.0f) * G->stt2_x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * gy)) +
						              (glm::vec3 (0.0f, 0.0f, 1.0f) * gz);
						float c = bi::pointcontents (q);
						// if((c == CONTENT_LAVA || c == CONTENT_SLIME) && vlen(q - p.origin) < stt2_w &&
						t1 = c == qk::CONTENT_SLIME;
						if (((c == qk::CONTENT_LAVA) || t1) && (qbi::vlen (q - E (p)->origin) < G->stt2_w) &&
						    (bi::pointcontents (q + glm::vec3 (0.0f, 0.0f, 40.0f)) == qk::CONTENT_EMPTY))
						{
							G->stt2_w = qbi::vlen (q - E (p)->origin);
							G->stt2_at = q;
						}
						gz = gz + 32.0f;
					}
					gy = gy + 64.0f;
				}
				G->stt2_x = G->stt2_x + 64.0f;
				return;
			}
			if (G->stt2_w >= 99999.0f)
			{
				qc::VR_STT2_Report (qstr::liquid_edge, 1.0f, qstr::skip_no_lava_or_slime_on);
				qc::VR_STT2_End ();
				return;
			}
			glm::vec3 pool = G->stt2_at;
			float placed = 0.0f;
			float a3 = 0.0f;
			while (frame.turn () && (a3 < 360.0f) && (!placed))
			{
				bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a3);
				float dd = 48.0f;
				while (frame.turn () && (dd < 400.0f) && (!placed))
				{
					glm::vec3 at3 = pool + (G->v_forward * dd);
					at3.z = pool.z;
					bi::traceline (at3 + glm::vec3 (0.0f, 0.0f, 64.0f), at3 - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, G->world);
					glm::vec3 floor = G->trace_endpos;
					float fc = bi::pointcontents (floor + glm::vec3 (0.0f, 0.0f, 1.0f));
					t1 = fc != qk::CONTENT_EMPTY;
					t0 = (G->trace_fraction >= 1.0f) || t1;
					if (!QI (t0))
					{
						t1 = !qc::VR_STT2_Room (floor + glm::vec3 (0.0f, 0.0f, 26.0f));
					}
					if (t0 || t1)
					{
					}
					else
					{
						glm::vec3 back = (floor + glm::vec3 (0.0f, 0.0f, 30.0f)) + (G->v_forward * 72.0f);
						bi::tracebox (floor + glm::vec3 (0.0f, 0.0f, 30.0f),
						              glm::vec3 (-16.0f, -16.0f, -24.0f),
						              glm::vec3 (16.0f, 16.0f, 40.0f),
						              back,
						              1.0f,
						              G->world);
						float roomBack = G->trace_fraction >= 1.0f;
						bi::traceline (back, back - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, G->world);
						roomBack = roomBack && (G->trace_fraction < 1.0f) &&
						           (qbi::fabs (G->trace_endpos.z - floor.z) < 4.0f) &&
						           (bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f)) == qk::CONTENT_EMPTY);
						if (!QI (roomBack))
						{
							// (another way out of the pool)
							break;
						}
						G->stt2_dir = floor + glm::vec3 (0.0f, 0.0f, 30.0f);
						G->stt2_m1 = qc::VR_STT2_Spawn (back, a3 + 180.0f, 0.0f);
						G->stt2_at = pool - (G->v_forward * 96.0f);
						G->stt2_at.z = floor.z + 24.0f;
						placed = 1.0f;
					}
					dd = dd + 16.0f;
				}
				a3 = a3 + 22.5f;
			}
			if (!QI (placed))
			{
				qc::VR_STT2_Report (qstr::liquid_edge, 1.0f, qstr::skip_no_dry_floor_found_beside);
				qc::VR_STT2_End ();
				return;
			}
			bi::pointcontents (pool);
			bi::bprint (
			    bi::sprintf (qstr::stealthtest_liquid_g_at_v_the, F (OFS_RETURN), pool, E (G->stt2_m1)->origin, G->stt2_at));
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
			G->stt2_v = 0.0f;
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		m = G->stt2_m1.ofs ();
		if ((G->stt2_stage == 1.0f) && (t > 0.600000024f))
		{
			qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
			qc::VR_Stealth_Alert (Ent (m), G->stt2_at, qk::STL_N_PROP, 1.0f, 0.0f);
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if (G->stt2_stage == 2.0f)
		{
			float fc2 = bi::pointcontents (E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->mins.z + 2.0f)));
			if ((fc2 == qk::CONTENT_LAVA) || (fc2 == qk::CONTENT_SLIME))
			{
				G->stt2_v = 1.0f;
			}
			if (((t < 12.0f) && (E (m)->health > 0.0f) && (E (m)->stl_phase != qk::STL_SEARCH)) &&
			    E (m)->stl_state == qk::STL_ALERT)
			{
				return;
			}
			// VR_STT2_Report("liquid_edge", !stt2_v && m.health > 0, sprintf("in it %g; health %g, phase %g after %.1f s, %.0f from the point, %.0f from the edge's first dry
			t0 = !G->stt2_v && E (m)->health > 0.0f;
			t1 = qbi::vlen (E (m)->origin - G->stt2_at);
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt2_dir);
			bi::sprintf (qstr::in_it_g_health_g_phase, G->stt2_v, E (m)->health, E (m)->stl_phase, t, t1, F (OFS_RETURN));
			qc::VR_STT2_Report (qstr::liquid_edge, t0, Str (QI (F (OFS_RETURN))));
			qc::VR_STT2_RemoveAll ();
			qc::VR_STT2_End ();
		}
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
