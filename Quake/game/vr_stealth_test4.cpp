// vr_stealth_test4.cpp -- the game code of QuakeC's vr_stealth_test4.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_stealth.h"
#include "decls/vr.h"
#include "gview/vr_stealth_test4.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT4_Hide = 2180;
constexpr int VR_STT4_Crates = 2181;
constexpr int VR_STT4_Unhide = 2182;
constexpr int VR_STT4_ClearAxis = 2183;
constexpr int VR_STT4_End = 2184;
constexpr int VR_STT4_Saw = 2185;
constexpr int VR_STT4_Hidden = 2186;
constexpr int VR_STT4_Beyond = 2187;
constexpr int VR_STT4_TrailNav = 2188;
constexpr int VR_STT4_Floor = 2189;
constexpr int VR_STT4_Seed = 2190;
constexpr int VR_STT4_CornerFind = 2191;
constexpr int VR_STT4_CornerScene = 2192;
constexpr int VR_STT4_CornerReady = 2193;
constexpr int VR_STT4_Corner = 2194;
constexpr int VR_STT4_NoiseTrial = 2195;
constexpr int VR_STT4_Noises = 2196;
constexpr int VR_STT4_Frame = 2197;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm came_within_0f_of_the_noise {56185}; // "came within %.0f of the noise, scouted %g spots, back %.0..."
constexpr game::StrImm came_within_0f_of_where_it {56145}; // "came within %.0f of where it saw him last, %g navmesh ste..."
constexpr game::StrImm came_within_0f_of_where_it_2 {56230}; // "came within %.0f of where it saw him last; trail step %g;..."
constexpr game::StrImm corner {56168}; // "corner"
constexpr game::StrImm corner_carry {56171}; // "corner_carry"
constexpr game::StrImm corner_gives_up {56172}; // "corner_gives_up"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm dog_steps {56215}; // "dog_steps"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g_navmesh_steps_the_far_grunt {56186}; // "%g navmesh steps; the far grunt %s"
constexpr game::StrImm gave_up_2f_s_after_it {56151}; // "gave up %.2f s after it last saw him (15), state %g"
constexpr game::StrImm gave_up_2f_s_after_it_2 {56234}; // "gave up %.2f s after it last saw him (8), state %g"
constexpr game::StrImm heard_it {56187}; // "heard it"
constexpr game::StrImm him_0f_units_off_gave_up {56239}; // "him %.0f units off: gave up %.2f s after it last saw him (2)"
constexpr game::StrImm hunt {56222}; // "hunt"
constexpr game::StrImm hunt_far {56236}; // "hunt_far"
constexpr game::StrImm hunt_gives_up {56231}; // "hunt_gives_up"
constexpr game::StrImm hunt_trail {56229}; // "hunt_trail"
constexpr game::StrImm idle_didn_t_hear {56188}; // "Idle, didn't hear"
constexpr game::StrImm its_step_2_spot_0f_round {56170}; // "its step 2 spot %.0f round the corner, it went %.0f round..."
constexpr game::StrImm its_trail_at_0f_from_the {56183}; // "its trail at %.0f from the shot, it came within %.0f of i..."
constexpr game::StrImm meter_2f_state_g_hostile_g {56200}; // "meter %.2f state %g hostile %g heard %g (want %g)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n10 {56192}; // "*10"
constexpr game::StrImm n128 {56062}; // "128"
constexpr game::StrImm n15 {56140}; // "15"
constexpr game::StrImm n1500 {56127}; // "1500"
constexpr game::StrImm n1_5 {56128}; // "1.5"
constexpr game::StrImm n20 {56126}; // "20"
constexpr game::StrImm n29 {56191}; // "*29"
constexpr game::StrImm n600 {56235}; // "600"
constexpr game::StrImm n8 {56223}; // "8"
constexpr game::StrImm no_corner_near_his_spot_g {56166}; // "no corner near his spot (%g places; rejects %v)"
constexpr game::StrImm no_dog {56216}; // "no dog"
constexpr game::StrImm no_knight {56209}; // "no knight"
constexpr game::StrImm no_navmesh {56141}; // "no navmesh"
constexpr game::StrImm no_place_out_of_sight_with {56142}; // "no place out of sight with a path there"
constexpr game::StrImm no_room {56139}; // "no room"
constexpr game::StrImm no_room_to_dart {56227}; // "no room to dart"
constexpr game::StrImm noises {56175}; // "noises"
constexpr game::StrImm noises_clue {56180}; // "noises_clue"
constexpr game::StrImm noises_knock {56178}; // "noises_knock"
constexpr game::StrImm noises_shot {56179}; // "noises_shot"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm none_not_checked {56177}; // " (none: not checked)"
constexpr game::StrImm not_hunting_him_enemy_s {56143}; // "not hunting him (enemy %s)"
constexpr game::StrImm not_hunting_him_enemy_s_or {56228}; // "not hunting him (enemy %s) or no place out of sight"
constexpr game::StrImm not_hunting_him_or_no_place {56237}; // "not hunting him or no place far out of sight"
constexpr game::StrImm not_reached {56154}; // "not reached"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm props {55230}; // "props"
constexpr game::StrImm props_round {56210}; // "props_round"
constexpr game::StrImm reached {56153}; // "reached"
constexpr game::StrImm seethrough_alpha {56196}; // "seethrough_alpha"
constexpr game::StrImm seethrough_fence {56198}; // "seethrough_fence"
constexpr game::StrImm seethrough_nofence {56199}; // "seethrough_nofence"
constexpr game::StrImm seethrough_off {56197}; // "seethrough_off"
constexpr game::StrImm seethrough_opaque {56195}; // "seethrough_opaque"
constexpr game::StrImm seethrough_wall {56189}; // "seethrough_wall"
constexpr game::StrImm stealthtest_corner_done_g_failed_nl {56174}; // "stealthtest: corner done, %g failed\n"
constexpr game::StrImm stealthtest_corner_off_info_s_nl {56173}; // "stealthtest: corner_off info: %s\n"
constexpr game::StrImm stealthtest_crate {56205}; // "stealthtest_crate"
constexpr game::StrImm stealthtest_dog_steps_the_dog_s {56218}; // "stealthtest: dog_steps the dog %s, %.0f units off\n"
constexpr game::StrImm stealthtest_dogs_done_nl {56220}; // "stealthtest: dogs done\n"
constexpr game::StrImm stealthtest_hunt_done_nl {56240}; // "stealthtest: hunt done\n"
constexpr game::StrImm stealthtest_noises_done_g_failed_nl {56184}; // "stealthtest: noises done, %g failed\n"
constexpr game::StrImm stealthtest_noises_info_reach_0f_the {56176}; // "stealthtest: noises info: reach %.0f, the near grunt %.0f..."
constexpr game::StrImm stealthtest_noises_info_the_clue_shot {56182}; // "stealthtest: noises info: the clue shot: its trail step %..."
constexpr game::StrImm stealthtest_props_done_nl {56213}; // "stealthtest: props done\n"
constexpr game::StrImm stealthtest_props_quake_vr_ai_props {56212}; // "stealthtest: props_quake vr_ai_props 0: the knight came w..."
constexpr game::StrImm stealthtest_s_info_the_grunt_at {56167}; // "stealthtest: %s info: the grunt at %v, he at %v, the corn..."
constexpr game::StrImm stealthtest_seethrough_done_nl {56201}; // "stealthtest: seethrough done\n"
constexpr game::StrImm stealthtest_trailnav_done_g_failed_nl {56155}; // "stealthtest: trailnav done, %g failed\n"
constexpr game::StrImm stealthtest_trailnav_off_info_within_0f {
    56152}; // "stealthtest: trailnav_off info: within %.0f of him (%s, %..."
constexpr game::StrImm stealthtest_wall {56190}; // "stealthtest_wall"
constexpr game::StrImm stt4_probe {56134}; // "stt4_probe"
constexpr game::StrImm tech0_key01 {56193}; // "tech0 key01"
constexpr game::StrImm trailnav {56138}; // "trailnav"
constexpr game::StrImm trailnav_gives_up {56148}; // "trailnav_gives_up"
constexpr game::StrImm trailnav_not_him {56146}; // "trailnav_not_him"
constexpr game::StrImm trailnav_spot {56144}; // "trailnav_spot"
constexpr game::StrImm tune_vr_stealth_hunt_clue_256 {56129}; // "tune vr_stealth_hunt_clue 256\n"
constexpr game::StrImm tune_vr_stealth_hunt_clue_4000 {56181}; // "tune vr_stealth_hunt_clue 4000\n"
constexpr game::StrImm vr_ai_props {51542}; // "vr_ai_props"
constexpr game::StrImm vr_ai_props_1_the_knight {56211}; // "vr_ai_props 1: the knight came within %.0f units in %.1f s"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm vr_stealth_chase_predict {53206}; // "vr_stealth_chase_predict"
constexpr game::StrImm vr_stealth_chase_trail {53208}; // "vr_stealth_chase_trail"
constexpr game::StrImm vr_stealth_light_force {53221}; // "vr_stealth_light_force"
constexpr game::StrImm vr_stealth_lose_far {53223}; // "vr_stealth_lose_far"
constexpr game::StrImm vr_stealth_lose_time {53224}; // "vr_stealth_lose_time"
constexpr game::StrImm vr_stealth_seethrough {53242}; // "vr_stealth_seethrough"
constexpr game::StrImm vr_stealth_share_near {53247}; // "vr_stealth_share_near"
constexpr game::StrImm vr_stealth_share_view {53248}; // "vr_stealth_share_view"
constexpr game::StrImm vr_stealth_test_fence {56125}; // "vr_stealth_test_fence"
constexpr game::StrImm within_0f_of_him_0f_on {56147}; // "within %.0f of him (%.0f on, unseen); goal him %g frames;..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_stealth_test4.qc:43
glm::vec3 VR_STT4_Hide (Ent p, float xMin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Hide);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float down = qbi::max_ (256.0f, xMin);
	while (frame.turn () && (down <= 4096.0f))
	{
		glm::vec3 at = E (p)->origin - (glm::vec3 (0.0f, 0.0f, 1.0f) * down);
		float t0 = bi::pointcontents (at) == qk::CONTENT_SOLID;
		if (QI (t0))
		{
			t1 = bi::pointcontents (at + E (p)->view_ofs) == qk::CONTENT_SOLID;
		}
		if (t0 && t1)
		{
			p.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
			p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::setorigin (p, at);
			return at;
		}
		down = down + 64.0f;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:60
void VR_STT4_Crates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Crates);
	int e = bi::find (G->world, fld::classname, qstr::vr_crate).ofs ();
	while (frame.turn () && e)
	{
		if (qbi::vlen (E (e)->origin - glm::vec3 (-1290.0f, 530.0f, 40.0f)) < 250.0f)
		{
			// (out of the way at once: removed next frame)
			bi::setorigin (Ent (e), E (e)->origin - glm::vec3 (0.0f, 0.0f, 4000.0f));
			Ent (e).set (&qfields::solid, qk::SOLID_NOT);
			Ent (e).set (&qfields::think, game::Fn (fnum::SUB_Remove));
			Ent (e).set (&qfields::nextthink, G->time);
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_crate).ofs ();
	}
}

// vr_stealth_test4.qc:74
void VR_STT4_Unhide (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Unhide);
	p.set (&qfields::movetype, qk::MOVETYPE_WALK);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (p, G->stt2_phome);
}

// vr_stealth_test4.qc:82
glm::vec3 VR_STT4_ClearAxis (glm::vec3 org, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_ClearAxis);
	glm::vec3 ternary, ternary_77510, ternary_77513;
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		if (i == 0.0f)
		{
			ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77510 = glm::vec3 (-1.0f, 0.0f, 0.0f);
			}
			else
			{
				if (i == 2.0f)
				{
					ternary_77513 = glm::vec3 (0.0f, 1.0f, 0.0f);
				}
				else
				{
					ternary_77513 = glm::vec3 (0.0f, -1.0f, 0.0f);
				}
				ternary_77510 = ternary_77513;
			}
			ternary = ternary_77510;
		}
		glm::vec3 d = ternary;
		bi::tracebox (org, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f), org + (d * xDist), 1.0f, G->stt2_p);
		if (G->trace_fraction >= 1.0f)
		{
			return d;
		}
		i = i + 1.0f;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:97
void VR_STT4_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_End);
	if (G->stt4_wall)
	{
		bi::remove (G->stt4_wall);
		G->stt4_wall = G->world;
	}
	bi::cvar_set (qstr::vr_stealth_seethrough, qstr::n1);
	bi::cvar_set (qstr::vr_stealth_test_fence, qstr::empty);
	bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n20);
	bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n1500);
	bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
	bi::cvar_set (qstr::vr_stealth_chase_predict, qstr::n1_5);
	// (a tunable: by the console)
	bi::localcmd (qstr::tune_vr_stealth_hunt_clue_256);
	if (G->stt4_probe)
	{
		bi::remove (G->stt4_probe);
		G->stt4_probe = G->world;
	}
	if (E (G->stt2_p)->movetype == qk::MOVETYPE_NOCLIP)
	{
		qc::VR_STT4_Unhide (G->stt2_p);
	}
	qc::VR_STT2_RemoveAll ();
	qc::VR_STT2_End ();
}

// vr_stealth_test4.qc:125
float VR_STT4_Saw (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Saw);
	return (E (m)->stl_meter >= qbi::cvar_hget (G->cvarh_vr_stealth_glimpse)) || (E (m)->stl_state == qk::STL_ALERT) ||
	       (E (m)->enemy != G->world);
}

// vr_stealth_test4.qc:132
float VR_STT4_Hidden (glm::vec3 c, glm::vec3 p1, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Hidden);
	glm::vec3 head = c + glm::vec3 (0.0f, 0.0f, 22.0f);
	bi::traceline (E (m)->origin + E (m)->view_ofs, head, 1.0f, m);
	if (G->trace_fraction >= 1.0f)
	{
		return 0.0f;
	}
	float a = -45.0f;
	while (frame.turn () && (a < 360.0f))
	{
		glm::vec3 eye = p1;
		if (a >= 0.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			bi::traceline (p1, p1 + (G->v_forward * 160.0f), 1.0f, G->world);
			eye = G->trace_endpos - (G->v_forward * qbi::min_ (16.0f, qbi::vlen (G->trace_endpos - p1)));
		}
		bi::traceline (eye, head, 1.0f, G->world);
		if (G->trace_fraction >= 1.0f)
		{
			return 0.0f;
		}
		bi::traceline (eye, c, 1.0f, G->world);
		if (G->trace_fraction >= 1.0f)
		{
			return 0.0f;
		}
		a = a + 45.0f;
	}
	return 1.0f;
}

// vr_stealth_test4.qc:156
glm::vec3 VR_STT4_Beyond (Ent m, glm::vec3 p1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Beyond);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	if (!G->stt4_probe)
	{
		G->stt4_probe = Ent (bi::spawn ().ofs ());
		G->stt4_probe.set (&qfields::classname, qstr::stt4_probe);
	}
	bi::setsize (G->stt4_probe, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	float r = 288.0f;
	while (frame.turn () && (r <= 768.0f))
	{
		float a = 0.0f;
		while (frame.turn () && (a < 360.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			glm::vec3 c = p1 + (G->v_forward * r);
			if (bi::pointcontents (c) == qk::CONTENT_SOLID)
			{
			}
			else
			{
				bi::traceline (c, c - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->world);
				if ((G->trace_fraction >= 1.0f) || G->trace_startsolid)
				{
				}
				else
				{
					c = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 25.0f);
					bi::tracebox (c, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, c, 0.0f, G->world);
					int t0 = QI (G->trace_startsolid || G->trace_allsolid);
					if (!t0)
					{
						t1 = !qc::VR_STT4_Hidden (c, p1, m);
					}
					if (QF (t0) || t1)
					{
					}
					else
					{
						bi::setorigin (G->stt4_probe, c);
						if (bi::navreach (m, G->stt4_probe) > 0.0f)
						{
							return c;
						}
					}
				}
			}
			a = a + 22.5f;
		}
		r = r + 48.0f;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:188
void VR_STT4_TrailNav (Ent p, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_TrailNav);
	float on = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	if (G->stt2_stage == 0.0f)
	{
		G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
		if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			qc::VR_STT2_Report (qstr::trailnav, 0.0f, qstr::no_room);
			qc::VR_STT4_End ();
			return;
		}
		bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
		bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
		bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
		bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n15);
		bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
		bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
		bi::cvar_set (qstr::vr_stealth_chase_predict, qstr::n1_5);
		glm::vec3 v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
		G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
		G->stt4_p2 = glm::vec3 (0.0f, 0.0f, 0.0f);
		qc::VR_STT2_Stage (1.0f);
		return;
	}
	if (G->stt2_stage == 1.0f)
	{
		if (qveq (G->stt4_p2, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			if (bi::navreach (m, p) < 0.0f)
			{
				if (t > 20.0f)
				{
					qc::VR_STT2_Report (qstr::trailnav, 0.0f, qstr::no_navmesh);
					qc::VR_STT4_End ();
				}
				return;
			}
			G->stt4_p2 = qc::VR_STT4_Beyond (m, E (p)->origin);
			if (qveq (G->stt4_p2, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				qc::VR_STT2_Report (qstr::trailnav, 0.0f, qstr::no_place_out_of_sight_with);
				qc::VR_STT4_End ();
				return;
			}
			qc::VR_STT2_Stage (G->stt2_stage);
			return;
		}
		if (t < 0.100000001f)
		{
			qc::VR_STT2_Calm (m, E (m)->angles.y);
			qc::VR_Stealth_Spot (m, p);
			return;
		}
		if (t < 1.20000005f)
		{
			return;
		}
		if (E (m)->enemy != p)
		{
			bi::sprintf (qstr::not_hunting_him_enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT2_Report (qstr::trailnav, 0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_STT4_End ();
			return;
		}
		G->stt2_at = E (p)->origin;
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (p, G->stt4_p2);
		G->stt4_hid = G->time;
		G->stt4_trail = 0.0f;
		G->stt4_near = 99999.0f;
		G->stt4_min2 = 99999.0f;
		G->stt4_omni = 0.0f;
		G->stt4_steps0 = G->vr_nav_trail_steps;
		qc::VR_STT2_Stage (2.0f);
		return;
	}
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (E (m)->enemy == p)
	{
		G->stt4_trail = qbi::max_ (G->stt4_trail, E (m)->stl_trail);
		glm::vec3 d1 = E (m)->origin - G->stt2_at;
		G->stt4_near = qbi::min_ (G->stt4_near,
		                          qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d1.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d1.y)));
		G->stt4_min2 = qbi::min_ (G->stt4_min2, qbi::vlen (E (m)->origin - E (p)->origin));
		if ((E (m)->goalentity == p) && (E (m)->stl_trail > 0.0f))
		{
			G->stt4_omni = G->stt4_omni + 1.0f;
		}
		if ((t < 20.0f) && (G->stt4_min2 > 64.0f))
		{
			return;
		}
	}
	float gave = G->time - E (m)->stl_lost_time;
	float steps = G->vr_nav_trail_steps - G->stt4_steps0;
	if (on != 0.0f)
	{
		float t0 = (G->stt4_near < 64.0f) && (steps > 0.0f);
		bi::sprintf (qstr::came_within_0f_of_where_it, G->stt4_near, steps);
		qc::VR_STT2_Report (qstr::trailnav_spot, t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->stt4_min2 > 160.0f) && (!G->stt4_omni);
		F (OFS_RETURN) = qbi::vlen (G->stt4_p2 - G->stt2_at);
		bi::sprintf (qstr::within_0f_of_him_0f_on, G->stt4_min2, F (OFS_RETURN), G->stt4_omni, G->stt4_trail);
		qc::VR_STT2_Report (qstr::trailnav_not_him, t0, Str (QI (F (OFS_RETURN))));
		t0 = ((E (m)->enemy == G->world) && (gave > 14.6000004f) && (gave < 15.6000004f)) &&
		     E (m)->stl_state == qk::STL_ALERT;
		bi::sprintf (qstr::gave_up_2f_s_after_it, gave, E (m)->stl_state);
		qc::VR_STT2_Report (qstr::trailnav_gives_up, t0, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		bi::bprint (bi::sprintf (qstr::stealthtest_trailnav_off_info_within_0f,
		                         G->stt4_min2,
		                         G->stt4_min2 <= 64.0f ? qstr::reached.id () : qstr::not_reached.id (),
		                         qbi::vlen (G->stt4_p2 - G->stt2_at),
		                         G->stt4_near,
		                         G->stt4_omni));
	}
	bi::bprint (bi::sprintf (qstr::stealthtest_trailnav_done_g_failed_nl, G->stt2_fails));
	qc::VR_STT4_End ();
}

// vr_stealth_test4.qc:320
float VR_STT4_Floor (glm::vec3 a, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Floor);
	bi::traceline (a, a - (glm::vec3 (0.0f, 0.0f, 1.0f) * h), 1.0f, G->world);
	return (G->trace_fraction < 1.0f) && (!G->trace_startsolid);
}

// vr_stealth_test4.qc:332
glm::vec3 VR_STT4_Seed (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Seed);
	if (i == 0.0f)
	{
		return G->stt2_phome;
	}
	if (QI (QCPP_SNE (G->mapname, qstr::e1m1)))
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// (nav_tele_metric's start)
	if (i == 1.0f)
	{
		return glm::vec3 (-32.0f, 2000.0f, -29.0f);
	}
	// (nav_lift's, below the lift)
	if (i == 2.0f)
	{
		return glm::vec3 (-466.0f, 2662.0f, -96.0f);
	}
	// (and above it)
	if (i == 3.0f)
	{
		return glm::vec3 (-544.0f, 2540.0f, 58.0f);
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:342
float VR_STT4_CornerFind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_CornerFind);
	G->stt4_rej = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->stt4_n = 0.0f;
	while (frame.turn ())
	{
		float t0 = qvne (qc::VR_STT4_Seed (G->stt4_seed), glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
			break;
		glm::vec3 walked = bi::navplace (-1.0f, qc::VR_STT4_Seed (G->stt4_seed), 48.0f, 600.0f);
		float n = walked.x;
		G->stt4_n = G->stt4_n + n;
		while (frame.turn () && (G->stt4_cand < (n * 8.0f)))
		{
			glm::vec3 pp = bi::navplace (qbi::floor (G->stt4_cand / 8.0f));
			float k = G->stt4_cand - (qbi::floor (G->stt4_cand / 8.0f) * 8.0f);
			float a = qbi::floor (k / 2.0f);
			glm::vec3 dir = a == 0.0f
			                    ? glm::vec3 (1.0f, 0.0f, 0.0f)
			                    : (a == 1.0f ? glm::vec3 (-1.0f, 0.0f, 0.0f)
			                                 : (a == 2.0f ? glm::vec3 (0.0f, 1.0f, 0.0f) : glm::vec3 (0.0f, -1.0f, 0.0f)));
			glm::vec3 side = (glm::vec3 (1.0f, 0.0f, 0.0f) * (0.0f - dir.y)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dir.x);
			if ((k - (a * 2.0f)) > 0.0f)
			{
				side = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
			}
			bi::tracebox (pp, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, pp + (dir * 640.0f), 1.0f, G->world);
			float len = qbi::vlen (G->trace_endpos - pp);
			bool t4 = len < 160.0f;
			if ((G->trace_startsolid || (G->trace_fraction >= 1.0f)) || t4)
			{
				G->stt4_rej.x = G->stt4_rej.x + 1.0f;
			}
			else
			{
				glm::vec3 c = pp + (dir * (len - 40.0f));
				bi::tracebox (c, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, c + (side * 192.0f), 1.0f, G->world);
				if (G->trace_fraction < 1.0f)
				{
					G->stt4_rej.y = G->stt4_rej.y + 1.0f;
				}
				else
				{
					if (!qc::VR_STT4_Floor (c + (side * 96.0f), 80.0f) || !qc::VR_STT4_Floor (c + (side * 160.0f), 80.0f))
					{
					}
					else
					{
						float hid = 0.0f;
						glm::vec3 mp = glm::vec3 (0.0f, 0.0f, 0.0f);
						float b = 0.0f;
						while (frame.turn () && (b < 4.0f) && (!hid))
						{
							glm::vec3 v0 = pp - (dir * (b < 2.0f ? 160.0f : 256.0f));
							t4 = b == 3.0f;
							mp = v0 + (side * ((b == 1.0f) || t4 ? 48.0f : 0.0f));
							bi::tracebox (pp, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, mp, 1.0f, G->world);
							if ((G->trace_fraction < 1.0f) || !qc::VR_STT4_Floor (mp, 80.0f))
							{
							}
							else
							{
								glm::vec3 eye = mp + glm::vec3 (0.0f, 0.0f, 22.0f);
								bi::traceline (eye, c + glm::vec3 (0.0f, 0.0f, 22.0f), 1.0f, G->world);
								if (G->trace_fraction < 1.0f)
								{
								}
								else
								{
									hid = 1.0f;
									float j = 128.0f;
									while (frame.turn () && (j <= 160.0f))
									{
										bi::traceline (eye, (c + (side * j)) + glm::vec3 (0.0f, 0.0f, 22.0f), 1.0f, G->world);
										if (G->trace_fraction >= 1.0f)
										{
											hid = 0.0f;
										}
										bi::traceline (eye, c + (side * j), 1.0f, G->world);
										if (G->trace_fraction >= 1.0f)
										{
											hid = 0.0f;
										}
										j = j + 32.0f;
									}
								}
							}
							b = b + 1.0f;
						}
						if (!QI (hid))
						{
							G->stt4_rej.z = G->stt4_rej.z + 1.0f;
						}
						else
						{
							G->stt4_pp = pp;
							G->stt4_c = c;
							G->stt4_s = side;
							G->stt4_d = c + (side * 160.0f);
							G->stt4_mpos = mp + glm::vec3 (0.0f, 0.0f, 8.0f);
							G->stt2_dir = dir;
							G->stt4_cand = G->stt4_cand + 1.0f;
							return 1.0f;
						}
					}
				}
			}
			G->stt4_cand = G->stt4_cand + 1.0f;
		}
		G->stt4_cand = 0.0f;
		G->stt4_seed = G->stt4_seed + 1.0f;
	}
	return 0.0f;
}

// vr_stealth_test4.qc:405
float VR_STT4_CornerScene (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_CornerScene);
	bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
	bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
	bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
	bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n15);
	bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
	bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
	if (!QI (qc::VR_STT4_CornerFind ()))
	{
		bi::sprintf (qstr::no_corner_near_his_spot_g, G->stt4_n, G->stt4_rej);
		qc::VR_STT2_Report (xName, 0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_STT4_End ();
		return 0.0f;
	}
	if (G->stt2_m1 == G->world)
	{
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = QCPP_SNE (E (e)->classname, qstr::player);
			}
			if (t0 && t1)
			{
				Ent (e).set (&qfields::flags, E (e)->flags - qk::FL_MONSTER);
				Ent (e).set (&qfields::solid, qk::SOLID_NOT);
				Ent (e).set (&qfields::health, 0.0f);
				Ent (e).set (&qfields::think, game::Fn (fnum::SUB_Remove));
				Ent (e).set (&qfields::nextthink, G->time);
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		G->stt2_m1 = qc::VR_STT2_Spawn (G->stt4_mpos, bi::vectoyaw (G->stt2_dir), 0.0f);
		bi::bprint (
		    bi::sprintf (qstr::stealthtest_s_info_the_grunt_at, xName, G->stt4_mpos, G->stt4_pp, G->stt4_c, G->stt4_d));
	}
	bi::setorigin (G->stt2_m1, G->stt4_mpos);
	// (put down Idle once its start has run: VR_STT4_CornerReady)
	bi::vectoyaw (G->stt2_dir);
	QSETF (G->stt2_m1, fld::angles_y, 171675, F (OFS_RETURN));
	if (!G->stt4_probe)
	{
		G->stt4_probe = Ent (bi::spawn ().ofs ());
		G->stt4_probe.set (&qfields::classname, qstr::stt4_probe);
	}
	bi::setsize (G->stt4_probe, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	bi::setorigin (G->stt4_probe, G->stt4_d);
	return 1.0f;
}

// vr_stealth_test4.qc:451
float VR_STT4_CornerReady (Str xName, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_CornerReady);
	// (its start first: a monster put down before it never takes damage, nor the rules)
	if (t < 0.5f)
	{
		return 0.0f;
	}
	float r = bi::navreach (m, G->stt4_probe);
	if (r < 0.0f)
	{
		if (t > 20.0f)
		{
			qc::VR_STT2_Report (xName, 0.0f, qstr::no_navmesh);
			qc::VR_STT4_End ();
			return -1.0f;
		}
		return 0.0f;
	}
	if (r == 0.0f)
	{
		if (!QI (qc::VR_STT4_CornerScene (xName)))
		{
			return -1.0f;
		}
		return 0.0f;
	}
	return 1.0f;
}

// vr_stealth_test4.qc:478
void VR_STT4_Corner (Ent p, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Corner);
	float carry = qbi::cvar_hget (G->cvarh_vr_nav_trail_carry);
	if (G->stt2_stage == 0.0f)
	{
		G->stt4_cand = 0.0f;
		G->stt4_seed = 0.0f;
		if (!QI (qc::VR_STT4_CornerScene (qstr::corner)))
		{
			return;
		}
		m = G->stt2_m1;
		p.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (p, G->stt4_pp);
		qc::VR_STT2_Stage (1.0f);
		return;
	}
	if (G->stt2_stage == 1.0f)
	{
		float ok = qc::VR_STT4_CornerReady (qstr::corner, m, t);
		if (ok <= 0.0f)
		{
			return;
		}
		bi::setorigin (p, G->stt4_pp);
		qc::VR_STT2_Calm (m, bi::vectoyaw (G->stt2_dir));
		qc::VR_Stealth_Spot (m, p);
		qc::VR_STT2_Stage (2.0f);
		return;
	}
	if (G->stt2_stage == 2.0f)
	{
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (t < 1.0f)
		{
			return;
		}
		if (E (m)->enemy != p)
		{
			bi::sprintf (qstr::not_hunting_him_enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT2_Report (qstr::corner, 0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_STT4_End ();
			return;
		}
		float step = 300.0f * G->frametime;
		glm::vec3 to = (qbi::vlen (E (p)->origin - G->stt4_c) > 1.0f) && (qdot (E (p)->origin - G->stt4_c, G->stt4_s) < 1.0f)
		                   ? G->stt4_c
		                   : G->stt4_c + (G->stt4_s * 32.0f);
		if (qbi::vlen (to - E (p)->origin) <= step)
		{
			bi::setorigin (p, to);
			if (qvne (to, G->stt4_c))
			{
				qc::VR_STT4_Hide (p, 256.0f);
				G->stt4_hid = G->time;
				G->stt4_trail = 0.0f;
				G->stt4_prog = -9999.0f;
				G->stt4_aprog = -9999.0f;
				G->stt4_omni = 0.0f;
				qc::VR_STT2_Stage (3.0f);
			}
			return;
		}
		bi::setorigin (p, E (p)->origin + (qbi::normalize (to - E (p)->origin) * step));
		return;
	}
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (E (m)->enemy == p)
	{
		G->stt4_trail = qbi::max_ (G->stt4_trail, E (m)->stl_trail);
		G->stt4_prog = qbi::max_ (G->stt4_prog, qdot (E (m)->origin - G->stt4_c, G->stt4_s));
		if ((E (m)->stl_trail == 2.0f) && (E (m)->stl_marker != G->world))
		{
			G->stt4_aprog = qbi::max_ (G->stt4_aprog, qdot (E (E (m)->stl_marker)->origin - G->stt4_c, G->stt4_s));
		}
		if ((E (m)->goalentity == p) && (E (m)->stl_trail > 0.0f))
		{
			G->stt4_omni = G->stt4_omni + 1.0f;
		}
		if (t < 25.0f)
		{
			return;
		}
	}
	float gave = G->time - E (m)->stl_lost_time;
	int info = bi::sprintf (qstr::its_step_2_spot_0f_round, G->stt4_aprog, G->stt4_prog, G->stt4_trail, G->stt4_omni, gave)
	               .id ();
	if (carry > 0.0f)
	{
		float t0 = (G->stt4_aprog >= 128.0f) && (G->stt4_prog >= 96.0f) && (G->stt4_trail >= 3.0f);
		qc::VR_STT2_Report (qstr::corner_carry, float (t0 && (!G->stt4_omni)), Str (info));
		t0 = ((E (m)->enemy == G->world) && (gave > 14.6000004f) && (gave < 15.6000004f)) &&
		     E (m)->stl_state == qk::STL_ALERT;
		bi::sprintf (qstr::gave_up_2f_s_after_it, gave, E (m)->stl_state);
		qc::VR_STT2_Report (qstr::corner_gives_up, t0, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		bi::bprint (bi::sprintf (qstr::stealthtest_corner_off_info_s_nl, info));
	}
	bi::bprint (bi::sprintf (qstr::stealthtest_corner_done_g_failed_nl, G->stt2_fails));
	qc::VR_STT4_End ();
}

// vr_stealth_test4.qc:565
void VR_STT4_NoiseTrial (Ent, float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_NoiseTrial);
	G->stt4_trial = xTrial;
	bi::setorigin (G->stt2_m1, G->stt4_mpos);
	qc::VR_STT2_Calm (G->stt2_m1, bi::vectoyaw (G->stt2_dir));
	G->stt2_m1.set (&qfields::stl_scouted, 0.0f);
	G->stt4_minD = 99999.0f;
	G->stt4_steps0 = G->vr_nav_trail_steps;
	G->stt4_omni = 0.0f;
	// (Alert seen)
	G->stt4_trail = 0.0f;
	G->stt4_nt = 0.0f;
	qc::VR_STT2_Stage (10.0f + xTrial);
}

// vr_stealth_test4.qc:585
void VR_STT4_Noises (Ent p, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Noises);
	float t0;
	if (G->stt2_stage == 0.0f)
	{
		G->stt4_cand = 0.0f;
		G->stt4_seed = 0.0f;
		if (!QI (qc::VR_STT4_CornerScene (qstr::noises)))
		{
			return;
		}
		p.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		qc::VR_STT4_Hide (p, 256.0f);
		qc::VR_STT2_Stage (1.0f);
		return;
	}
	if (G->stt2_stage == 1.0f)
	{
		float ok = qc::VR_STT4_CornerReady (qstr::noises, m, t);
		if (ok <= 0.0f)
		{
			return;
		}
		float d = qbi::vlen ((E (m)->origin + E (m)->view_ofs) - G->stt4_d);
		t0 = 1.29999995f * d;
		float t1 = qc::VR_Stealth_NoisePath (G->stt4_d, m, G->world);
		G->stt4_r = t0 / qbi::max_ (0.00999999978f, t1 * qc::VR_Stealth_Hearing (m));
		glm::vec3 walked = bi::navplace (-1.0f, qc::VR_STT4_Seed (G->stt4_seed), 48.0f, 600.0f);
		float n = walked.x;
		G->stt4_fpos = glm::vec3 (0.0f, 0.0f, 0.0f);
		float best = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < n))
		{
			glm::vec3 f = bi::navplace (i) + glm::vec3 (0.0f, 0.0f, 8.0f);
			float df = qbi::vlen ((f + glm::vec3 (0.0f, 0.0f, 22.0f)) - G->stt4_d);
			float t90 = qc::VR_Stealth_Hearing (m);
			t0 = G->stt4_r * t90;
			float reach = t0 * qc::VR_Stealth_NoiseLine (G->stt4_d, f + glm::vec3 (0.0f, 0.0f, 22.0f), m, G->world);
			bi::traceline (f + glm::vec3 (0.0f, 0.0f, 22.0f), G->stt4_pp + glm::vec3 (0.0f, 0.0f, 22.0f), 1.0f, G->world);
			if (reach < (df * 0.899999976f) && df < (G->stt4_r * 1.60000002f) && (df > best) &&
			    (qbi::vlen (f - G->stt4_mpos) > 128.0f))
			{
				best = df;
				G->stt4_fpos = f;
			}
			i = i + 1.0f;
		}
		if (qvne (G->stt4_fpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			G->stt2_m2 = qc::VR_STT2_Spawn (G->stt4_fpos, 0.0f, 0.0f);
		}
		bi::bprint (bi::sprintf (qstr::stealthtest_noises_info_reach_0f_the,
		                         G->stt4_r,
		                         d,
		                         best,
		                         G->stt2_m2 == G->world ? qstr::none_not_checked.id () : qstr::empty.id ()));
		qc::VR_STT4_NoiseTrial (p, 1.0f);
		return;
	}
	float mk = G->stt4_trial == 1.0f ? qk::STL_N_PROP : qk::STL_N_GUN;
	int nm = G->stt4_trial == 1.0f ? qstr::noises_knock.id ()
	                               : (G->stt4_trial == 2.0f ? qstr::noises_shot.id () : qstr::noises_clue.id ());
	if ((G->stt4_trial == 3.0f) && (G->stt2_stage == 13.0f))
	{
		if (t < 0.100000001f)
		{
			// (the far one done with: not to see him at C)
			qc::VR_STT2_Remove (G->stt2_m2);
			G->stt2_m2 = G->world;
			p.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
			bi::setorigin (p, G->stt4_c);
			qc::VR_Stealth_Spot (m, p);
			// (he is under the floor, maybe far below: the clue's rule, not its range)
			bi::localcmd (qstr::tune_vr_stealth_hunt_clue_4000);
			return;
		}
		if (t < 1.20000005f)
		{
			return;
		}
		if (G->stt4_nt == 0.0f)
		{
			qc::VR_STT4_Hide (p, 256.0f);
			G->stt4_nt = -1.0f;
			return;
		}
		if ((G->stt4_nt < 0.0f) && (t > 2.20000005f))
		{
			G->stt4_nt = G->time;
			// (louder: heard from wherever its trail took it)
			qc::VR_Stealth_Noise (G->stt4_d, G->stt4_r * 4.0f, G->world, mk);
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_hunt_clue);
			bi::bprint (bi::sprintf (qstr::stealthtest_noises_info_the_clue_shot,
			                         E (m)->stl_trail,
			                         t0,
			                         qbi::vlen (G->stt4_d - E (p)->origin),
			                         qbi::vlen (G->stt4_d - E (m)->origin)));
			return;
		}
		if (G->stt4_nt <= 0.0f)
		{
			return;
		}
		glm::vec3 dd = E (m)->origin - G->stt4_d;
		G->stt4_minD = qbi::min_ (G->stt4_minD,
		                          qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * dd.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dd.y)));
		if (E (m)->goalentity == p && E (m)->stl_trail > 0.0f)
		{
			G->stt4_omni = G->stt4_omni + 1.0f;
		}
		if ((E (m)->enemy == p) && (G->stt4_minD > 64.0f) && ((G->time - G->stt4_nt) < 20.0f))
		{
			return;
		}
		float steps = G->vr_nav_trail_steps - G->stt4_steps0;
		t0 = (E (m)->enemy == p) && (qbi::vlen (E (m)->stl_lost_at - G->stt4_d) < 1.0f) && (G->stt4_minD <= 64.0f) &&
		     (!G->stt4_omni);
		F (OFS_RETURN) = qbi::vlen (E (m)->stl_lost_at - G->stt4_d);
		bi::sprintf (qstr::its_trail_at_0f_from_the,
		             F (OFS_RETURN),
		             G->stt4_minD,
		             G->time - G->stt4_nt,
		             steps,
		             G->stt4_omni,
		             E (E (m)->enemy)->classname.bits ());
		qc::VR_STT2_Report (Str (nm), t0, Str (QI (F (OFS_RETURN))));
		bi::bprint (bi::sprintf (qstr::stealthtest_noises_done_g_failed_nl, G->stt2_fails));
		qc::VR_STT4_End ();
		return;
	}
	if (t < 1.0f)
	{
		return;
	}
	if (G->stt4_nt == 0.0f)
	{
		bi::setorigin (m, G->stt4_mpos);
		qc::VR_STT2_Calm (m, bi::vectoyaw (G->stt2_dir));
		if (G->stt2_m2 != G->world)
		{
			bi::setorigin (G->stt2_m2, G->stt4_fpos);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
		}
		G->stt4_nt = -2.0f;
		return;
	}
	if (G->stt4_nt == -2.0f)
	{
		if (t < 1.5f)
		{
			return;
		}
		G->stt4_nt = G->time;
		qc::VR_Stealth_Noise (G->stt4_d, G->stt4_r, G->world, mk);
		return;
	}
	glm::vec3 dn = E (m)->origin - G->stt4_d;
	G->stt4_minD = qbi::min_ (G->stt4_minD,
	                          qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * dn.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dn.y)));
	if (E (m)->stl_state == qk::STL_ALERT)
	{
		G->stt4_trail = 1.0f;
	}
	float far_ = (G->stt2_m2 != G->world) &&
	             ((E (G->stt2_m2)->stl_state != qk::STL_IDLE) || (E (G->stt2_m2)->stl_heard >= G->stt4_nt) ||
	              (E (G->stt2_m2)->enemy != G->world));
	t0 = (G->stt4_trail != 0.0f) && (E (m)->stl_state == qk::STL_IDLE);
	float back = G->stt4_trail && t0 && (E (m)->enemy == G->world) && (qbi::vlen (E (m)->origin - G->stt4_mpos) < 48.0f);
	if ((!back && (E (m)->enemy == G->world)) && (G->time - G->stt4_nt) < 90.0f)
	{
		return;
	}
	float nsteps = G->vr_nav_trail_steps - G->stt4_steps0;
	t0 = (back && (G->stt4_minD <= 64.0f)) && E (m)->stl_scouted >= 1.0f && (G->stt2_m2 != G->world) && (!far_);
	F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt4_mpos);
	bi::sprintf (qstr::came_within_0f_of_the_noise,
	             G->stt4_minD,
	             E (m)->stl_scouted,
	             F (OFS_RETURN),
	             G->time - G->stt4_nt,
	             E (m)->stl_state,
	             E (E (m)->enemy)->classname.bits ());
	int t2 = QI (F (OFS_RETURN));
	bi::sprintf (qstr::g_navmesh_steps_the_far_grunt,
	             nsteps,
	             G->stt2_m2 == G->world ? qstr::none.id ()
	                                    : (far_ != 0.0f ? qstr::heard_it.id () : qstr::idle_didn_t_hear.id ()));
	qc::VR_STT2_Report (Str (nm), t0, Str (QI (bi::strcat (Str (t2), Str (QI (F (OFS_RETURN)))).bits ())));
	G->stt4_nt = 0.0f;
	qc::VR_STT4_NoiseTrial (p, G->stt4_trial + 1.0f);
}

// vr_stealth_test4.qc:717
void VR_STT4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Frame);
	float t0;
	int ternary_77513;
	glm::vec3 v0;
	int p = G->stt2_p.ofs ();
	float t = G->time - G->stt2_t0;
	int m = G->stt2_m1.ofs ();
	if (G->stt2_step == 120.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
			if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				qc::VR_STT2_Report (qstr::seethrough_wall, 0.0f, qstr::no_room);
				qc::VR_STT4_End ();
				return;
			}
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			bi::cvar_set (qstr::vr_stealth_seethrough, qstr::n1);
			v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
			G->stt4_wall = Ent (bi::spawn ().ofs ());
			G->stt4_wall.set (&qfields::classname, qstr::stealthtest_wall);
			G->stt4_wall.set (&qfields::solid, qk::SOLID_BSP);
			G->stt4_wall.set (&qfields::movetype, qk::MOVETYPE_PUSH);
			bi::setmodel (G->stt4_wall, Str (G->stt2_dir.y != 0.0f ? qstr::n29.id () : qstr::n10.id ()));
			G->stt4_alpha = 0.0f;
			G->stt2_v = 0.0f;
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if ((G->stt2_stage >= 1.0f) && (G->stt2_stage <= 5.0f))
		{
			if (t < 0.100000001f)
			{
				glm::vec3 mid = (((E (p)->origin + E (p)->view_ofs) + E (m)->origin) + E (m)->view_ofs) * 0.5f;
				bi::setorigin (G->stt4_wall, mid - ((E (G->stt4_wall)->mins + E (G->stt4_wall)->maxs) * 0.5f));
				G->stt4_wall.set (&qfields::alpha, (G->stt2_stage == 2.0f) || (G->stt2_stage == 3.0f) ? 0.5f : 0.0f);
				bi::cvar_set (qstr::vr_stealth_seethrough, Str (G->stt2_stage == 3.0f ? qstr::n0.id () : qstr::n1.id ()));
				bi::cvar_set (qstr::vr_stealth_test_fence,
				              Str (G->stt2_stage == 4.0f ? qstr::tech0_key01.id () : qstr::empty.id ()));
				qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
				G->stt2_w = 0.0f;
				return;
			}
			if ((t >= 0.5f) && (!G->stt2_w))
			{
				G->stt2_w = 1.0f;
				G->stt2_x = E (m)->stl_heard;
				qc::VR_Stealth_Noise (E (p)->origin,
				                      qbi::vlen ((E (m)->origin + E (m)->view_ofs) - E (p)->origin) * 1.14999998f,
				                      G->world,
				                      qk::STL_N_PROP);
			}
			if (t < 3.0f)
			{
				return;
			}
			float saw = qc::VR_STT4_Saw (Ent (m));
			float heard = E (m)->stl_heard > G->stt2_x;
			float want = (G->stt2_stage == 2.0f) || (G->stt2_stage == 4.0f);
			if (G->stt2_stage == 1.0f)
			{
				ternary_77513 = qstr::seethrough_opaque.id ();
			}
			else
			{
				ternary_77513 = G->stt2_stage == 2.0f
				                    ? qstr::seethrough_alpha.id ()
				                    : (G->stt2_stage == 3.0f ? qstr::seethrough_off.id ()
				                                             : (G->stt2_stage == 4.0f ? qstr::seethrough_fence.id ()
				                                                                      : qstr::seethrough_nofence.id ()));
			}
			int name = ternary_77513;
			t0 = (saw == want) && (heard == want);
			bi::sprintf (qstr::meter_2f_state_g_hostile_g,
			             E (m)->stl_meter,
			             E (m)->stl_state,
			             float (E (m)->enemy != G->world),
			             heard,
			             want);
			qc::VR_STT2_Report (Str (name), t0, Str (QI (F (OFS_RETURN))));
			qc::VR_STT2_Stage (G->stt2_stage + 1.0f);
			return;
		}
		bi::bprint (qstr::stealthtest_seethrough_done_nl);
		qc::VR_STT4_End ();
		return;
	}
	if (G->stt2_step == 124.0f)
	{
		if ((G->stt2_stage == 0.0f) || (G->stt2_stage == 2.0f))
		{
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			bi::cvar_set (qstr::vr_ai_props, Str (G->stt2_stage == 0.0f ? qstr::n1.id () : qstr::n0.id ()));
			qc::VR_STT2_RemoveAll ();
			bi::setorigin (Ent (p), glm::vec3 (-1030.0f, 530.0f, 24.0f));
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->stt2_phome = E (p)->origin;
			qc::VR_STT4_Crates ();
			float k = -2.0f;
			while (frame.turn () && (k <= 2.0f))
			{
				int os = G->self.ofs ();
				int c = bi::spawn ().ofs ();
				Ent (c).set (&qfields::origin, glm::vec3 (-1290.0f, 530.0f, 40.0f) + (glm::vec3 (0.0f, 44.0f, 0.0f) * k));
				Ent (c).set (&qfields::spawnflags, 1.0f);
				Ent (c).set (&qfields::classname, qstr::stealthtest_crate);
				G->self = Ent (c);
				qc::vr_crate ();
				G->self = Ent (os);
				k = k + 1.0f;
			}
			G->stt2_m1 = qc::VR_STT2_Spawn (glm::vec3 (-1540.0f, 530.0f, 32.0f), 0.0f, 5.0f);
			if (!G->stt2_m1)
			{
				qc::VR_STT2_Report (qstr::props, 0.0f, qstr::no_knight);
				qc::VR_STT4_End ();
				return;
			}
			G->stt2_m1.set (&qfields::health, 5000.0f);
			G->stt2_v = 99999.0f;
			qc::VR_STT2_Stage (G->stt2_stage + 1.0f);
			return;
		}
		if ((G->stt2_stage == 1.0f) || (G->stt2_stage == 3.0f))
		{
			if (t < 0.100000001f)
			{
				qc::VR_Stealth_Spot (Ent (m), Ent (p));
				return;
			}
			G->stt2_v = qbi::min_ (G->stt2_v, qbi::vlen (E (m)->origin - E (p)->origin));
			if ((G->stt2_v > 80.0f) && (t < 15.0f))
			{
				return;
			}
			if (G->stt2_stage == 1.0f)
			{
				t0 = (G->stt2_v <= 80.0f) && (t < 6.0f);
				bi::sprintf (qstr::vr_ai_props_1_the_knight, G->stt2_v, t);
				qc::VR_STT2_Report (qstr::props_round, t0, Str (QI (F (OFS_RETURN))));
			}
			else
			{
				bi::bprint (bi::sprintf (qstr::stealthtest_props_quake_vr_ai_props, G->stt2_v, t));
			}
			qc::VR_STT2_Stage (G->stt2_stage + 1.0f);
			if (G->stt2_stage == 4.0f)
			{
				bi::bprint (qstr::stealthtest_props_done_nl);
				bi::cvar_set (qstr::vr_ai_props, qstr::n1);
				qc::VR_STT4_Crates ();
				qc::VR_STT4_End ();
			}
			return;
		}
		qc::VR_STT4_End ();
		return;
	}
	if (G->stt2_step == 123.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
			if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				qc::VR_STT2_Report (qstr::dog_steps, 0.0f, qstr::no_room);
				qc::VR_STT4_End ();
				return;
			}
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 7.0f);
			if (!G->stt2_m1)
			{
				qc::VR_STT2_Report (qstr::dog_steps, 0.0f, qstr::no_dog);
				qc::VR_STT4_End ();
				return;
			}
			// (his blows don't land: he only runs)
			G->stt2_m1.set (&qfields::health, 5000.0f);
			qc::VR_Stealth_Spot (G->stt2_m1, Ent (p));
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if (G->stt2_stage == 1.0f)
		{
			if (t < 30.0f)
			{
				float a = t * 200.0f;
				v0 = G->stt2_phome + (glm::vec3 (1.0f, 0.0f, 0.0f) * (140.0f * qbi::cos (a * 0.0174532793f)));
				glm::vec3 want_77522 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (140.0f * qbi::sin (a * 0.0174532793f)));
				glm::vec3 v = (glm::vec3 (-1.0f, 0.0f, 0.0f) * qbi::sin (a * 0.0174532793f)) +
				              (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cos (a * 0.0174532793f));
				v = (v * 250.0f) + ((want_77522 - E (p)->origin) * 4.0f);
				v.z = E (p)->velocity.z;
				Ent (p).set (&qfields::velocity, v);
				return;
			}
			bi::bprint (bi::sprintf (qstr::stealthtest_dog_steps_the_dog_s,
			                         E (G->stt2_m1)->health > 0.0f ? qstr::alive.id () : qstr::dead.id (),
			                         qbi::vlen (E (G->stt2_m1)->origin - E (p)->origin)));
			bi::bprint (qstr::stealthtest_dogs_done_nl);
			qc::VR_STT4_End ();
			return;
		}
		qc::VR_STT4_End ();
		return;
	}
	if (G->stt2_step == 125.0f)
	{
		qc::VR_STT4_TrailNav (Ent (p), Ent (m), t);
		return;
	}
	if (G->stt2_step == 126.0f)
	{
		qc::VR_STT4_Corner (Ent (p), Ent (m), t);
		return;
	}
	if (G->stt2_step == 127.0f)
	{
		qc::VR_STT4_Noises (Ent (p), Ent (m), t);
		return;
	}
	if (G->stt2_step == 122.0f)
	{
		if (G->stt2_stage == 0.0f)
		{
			G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
			if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				qc::VR_STT2_Report (qstr::hunt, 0.0f, qstr::no_room);
				qc::VR_STT4_End ();
				return;
			}
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n8);
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
			bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
			bi::cvar_set (qstr::vr_stealth_chase_predict, qstr::n1_5);
			v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
			glm::vec3 side = (glm::vec3 (-1.0f, 0.0f, 0.0f) * G->stt2_dir.y) +
			                 (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt2_dir.x);
			G->stt4_side = glm::vec3 (0.0f, 0.0f, 0.0f);
			float k_77532 = 0.0f;
			while (frame.turn () && (k_77532 < 4.0f) && qveq (G->stt4_side, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				glm::vec3 w = k_77532 == 0.0f
				                  ? side
				                  : (k_77532 == 1.0f
				                         ? glm::vec3 (0.0f, 0.0f, 0.0f) - side
				                         : (k_77532 == 2.0f ? glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir : G->stt2_dir));
				bi::tracebox (E (p)->origin,
				              glm::vec3 (-16.0f, -16.0f, -16.0f),
				              glm::vec3 (16.0f, 16.0f, 32.0f),
				              E (p)->origin + (w * 200.0f),
				              1.0f,
				              Ent (p));
				if (G->trace_fraction >= 1.0f)
				{
					G->stt4_side = w;
				}
				k_77532 = k_77532 + 1.0f;
			}
			if (qveq (G->stt4_side, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				qc::VR_STT2_Report (qstr::hunt, 0.0f, qstr::no_room_to_dart);
				qc::VR_STT4_End ();
				return;
			}
			qc::VR_STT2_Stage (1.0f);
			return;
		}
		if (G->stt2_stage == 1.0f)
		{
			if (t < 0.100000001f)
			{
				qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
				qc::VR_Stealth_Spot (Ent (m), Ent (p));
				return;
			}
			if (t < 1.39999998f)
			{
				if (t >= 1.0f)
				{
					Ent (p).set (&qfields::velocity, G->stt4_side * 300.0f);
				}
				return;
			}
			G->stt2_at = E (p)->origin;
			if ((E (m)->enemy.ofs () != p) || qveq (qc::VR_STT4_Hide (Ent (p), 256.0f), glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				bi::sprintf (qstr::not_hunting_him_enemy_s_or, E (E (m)->enemy)->classname.bits ());
				qc::VR_STT2_Report (qstr::hunt, 0.0f, Str (QI (F (OFS_RETURN))));
				qc::VR_STT4_End ();
				return;
			}
			G->stt4_hid = G->time;
			G->stt4_trail = 0.0f;
			G->stt4_near = 99999.0f;
			G->stt4_ahead = glm::vec3 (0.0f, 0.0f, 0.0f);
			qc::VR_STT2_Stage (2.0f);
			return;
		}
		if (G->stt2_stage == 2.0f)
		{
			if (E (m)->enemy.ofs () == p)
			{
				if (E (m)->stl_trail > G->stt4_trail)
				{
					G->stt4_trail = E (m)->stl_trail;
					if (G->stt4_trail == 2.0f)
					{
						G->stt4_ahead = E (E (m)->stl_marker)->origin;
					}
				}
				G->stt4_near = qbi::min_ (G->stt4_near,
				                          qbi::vlen (
				                              (E (m)->origin - E (m)->stl_lost_at) -
				                              (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->origin.z - E (m)->stl_lost_at.z))));
				if (t < 20.0f)
				{
					return;
				}
			}
			float gave = G->time - E (m)->stl_lost_time;
			float aheadWay = qdot (G->stt4_ahead - E (m)->stl_lost_at, G->stt4_side);
			t0 = (G->stt4_near < 64.0f) && (G->stt4_trail >= 2.0f) && (aheadWay > 150.0f);
			bi::sprintf (qstr::came_within_0f_of_where_it_2, G->stt4_near, G->stt4_trail, aheadWay);
			qc::VR_STT2_Report (qstr::hunt_trail, t0, Str (QI (F (OFS_RETURN))));
			t0 = (E (m)->enemy == G->world) && (gave > 7.5999999f) && (gave < 8.60000038f) &&
			     (E (m)->stl_state == qk::STL_ALERT);
			bi::sprintf (qstr::gave_up_2f_s_after_it_2, gave, E (m)->stl_state);
			qc::VR_STT2_Report (qstr::hunt_gives_up, t0, Str (QI (F (OFS_RETURN))));
			qc::VR_STT4_Unhide (Ent (p));
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n600);
			qc::VR_STT2_Stage (3.0f);
			return;
		}
		if (G->stt2_stage == 3.0f)
		{
			if (t < 0.100000001f)
			{
				qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
				qc::VR_Stealth_Spot (Ent (m), Ent (p));
				return;
			}
			if (t < 1.0f)
			{
				return;
			}
			if ((E (m)->enemy.ofs () != p) || qveq (qc::VR_STT4_Hide (Ent (p), 900.0f), glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				qc::VR_STT2_Report (qstr::hunt_far, 0.0f, qstr::not_hunting_him_or_no_place);
				qc::VR_STT4_End ();
				return;
			}
			qc::VR_STT2_Stage (4.0f);
			return;
		}
		if (G->stt2_stage == 4.0f)
		{
			if ((E (m)->enemy.ofs () == p) && (t < 10.0f))
			{
				return;
			}
			float gave2 = G->time - E (m)->stl_lost_time;
			t0 = (E (m)->enemy == G->world) && (gave2 > 1.60000002f) && (gave2 < 2.5999999f);
			F (OFS_RETURN) = qbi::vlen (E (p)->origin - E (m)->origin);
			bi::sprintf (qstr::him_0f_units_off_gave_up, F (OFS_RETURN), gave2);
			qc::VR_STT2_Report (qstr::hunt_far, t0, Str (QI (F (OFS_RETURN))));
			bi::bprint (qstr::stealthtest_hunt_done_nl);
			qc::VR_STT4_End ();
			return;
		}
		qc::VR_STT4_End ();
		return;
	}
	qc::VR_STT4_End ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
