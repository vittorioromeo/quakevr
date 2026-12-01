// vr_stealth_test4.cpp -- the game code of QuakeC's vr_stealth_test4.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_stealth.h"
#include "decls/vr.h"
#include "gview/vr_stealth_test4.h"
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
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float down, t0;
	glm::vec3 at;
	// for(float down = max(256, xMin); down <= 4096; down = down + 64)
	down = qbi::max_ (256.0f, xMin);
	for (;;)
	{
		frame.loop ();
		if (!(down <= 4096.0f))
			break;
		// vector at = p.origin - '0 0 1' * down;
		at = E (p)->origin - (glm::vec3 (0.0f, 0.0f, 1.0f) * down);
		// if(pointcontents(at) == CONTENT_SOLID && pointcontents(at + p.view_ofs) == CONTENT_SOLID)
		t0 = bi::pointcontents (at) == G->CONTENT_SOLID_;
		if (QI (t0))
		{
			t1 = bi::pointcontents (at + E (p)->view_ofs) == G->CONTENT_SOLID_;
		}
		if (t0 && t1)
		{
			// p.movetype = MOVETYPE_NOCLIP;
			p.set (&qfields::movetype, G->FL_CLIENT_);
			// p.velocity = '0 0 0';
			p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(p, at);
			bi::setorigin (p, at);
			// return at;
			return at;
		}
		// }
		down = down + 64.0f;
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:60
void VR_STT4_Crates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Crates);
	float t0;
	int e;
	// for(entity e = find(world, classname, "vr_crate"); e; e = find(e, classname, "vr_crate"))
	e = bi::find (G->world, fld::classname, qstr::vr_crate).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(vlen(e.origin - '-1290 530 40') < 250)
		t0 = qbi::vlen (E (e)->origin - glm::vec3 (-1290.0f, 530.0f, 40.0f)) < 250.0f;
		if (QI (t0))
		{
			// setorigin(e, e.origin - '0 0 4000'); // (out of the way at once: removed next frame)
			bi::setorigin (Ent (e), E (e)->origin - glm::vec3 (0.0f, 0.0f, 4000.0f));
			// e.solid = SOLID_NOT;
			Ent (e).set (&qfields::solid, 0.0f);
			// e.think = SUB_Remove;
			Ent (e).set (&qfields::think, G->SUB_Remove);
			// e.nextthink = time;
			Ent (e).set (&qfields::nextthink, G->time);
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::vr_crate).ofs ();
	}
	// };
}

// vr_stealth_test4.qc:74
void VR_STT4_Unhide (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Unhide);
	// p.movetype = MOVETYPE_WALK;
	p.set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(p, stt2_phome);
	bi::setorigin (p, G->stt2_phome);
	// };
}

// vr_stealth_test4.qc:82
glm::vec3 VR_STT4_ClearAxis (glm::vec3 org, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_ClearAxis);
	float i;
	glm::vec3 d, ternary, ternary_77510, ternary_77513;
	// for(float i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 4.0f))
			break;
		// d = i == 0 ? '1 0 0' : (i == 1 ? '-1 0 0' : (i == 2 ? '0 1 0' : '0 -1 0'));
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
		d = ternary;
		// tracebox(org, '-16 -16 -24', '16 16 32', org + d * xDist, TRUE, stt2_p);
		bi::tracebox (org,
		              glm::vec3 (-16.0f, -16.0f, -24.0f),
		              glm::vec3 (16.0f, 16.0f, 32.0f),
		              org + (d * xDist),
		              G->TRUE_,
		              G->stt2_p);
		// if(trace_fraction >= 1)
		if (G->trace_fraction >= 1.0f)
		{
			// return d;
			return d;
		}
		// }
		i = i + 1.0f;
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:97
void VR_STT4_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_End);
	// if(stt4_wall)
	if (G->stt4_wall)
	{
		// remove(stt4_wall);
		bi::remove (G->stt4_wall);
		// stt4_wall = world;
		G->stt4_wall = G->world;
	}
	// cvar_set("vr_stealth_seethrough", "1");
	bi::cvar_set (qstr::vr_stealth_seethrough, qstr::n1);
	// cvar_set("vr_stealth_test_fence", "");
	bi::cvar_set (qstr::vr_stealth_test_fence, qstr::empty);
	// cvar_set("vr_stealth_lose_time", "20");
	bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n20);
	// cvar_set("vr_stealth_lose_far", "1500");
	bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n1500);
	// cvar_set("vr_stealth_chase_trail", "1");
	bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
	// cvar_set("vr_stealth_chase_predict", "1.5");
	bi::cvar_set (qstr::vr_stealth_chase_predict, qstr::n1_5);
	// localcmd("tune vr_stealth_hunt_clue 256\n"); // (a tunable: by the console)
	bi::localcmd (qstr::tune_vr_stealth_hunt_clue_256);
	// if(stt4_probe)
	if (G->stt4_probe)
	{
		// remove(stt4_probe);
		bi::remove (G->stt4_probe);
		// stt4_probe = world;
		G->stt4_probe = G->world;
	}
	// if(stt2_p.movetype == MOVETYPE_NOCLIP)
	if (E (G->stt2_p)->movetype == G->FL_CLIENT_)
	{
		// VR_STT4_Unhide(stt2_p);
		qc::VR_STT4_Unhide (G->stt2_p);
	}
	// VR_STT2_RemoveAll();
	qc::VR_STT2_RemoveAll ();
	// VR_STT2_End();
	qc::VR_STT2_End ();
	// };
}

// vr_stealth_test4.qc:125
float VR_STT4_Saw (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Saw);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0;
	// return m.stl_meter >= cvar_hget(cvarh_vr_stealth_glimpse) || m.stl_state == STL_ALERT || m.enemy != world;
	t0 = E (m)->stl_meter;
	t0 = t0 >= qbi::cvar_hget (G->cvarh_vr_stealth_glimpse);
	if (!QI (t0))
	{
		t1 = E (m)->stl_state == G->TRUE_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (m)->enemy != G->world;
	}
	return t0 || t1;
}

// vr_stealth_test4.qc:132
float VR_STT4_Hidden (glm::vec3 c, glm::vec3 p1, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Hidden);
	float a;
	glm::vec3 head, eye;
	// vector head = c + '0 0 22';
	head = c + glm::vec3 (0.0f, 0.0f, 22.0f);
	// traceline(m.origin + m.view_ofs, head, TRUE, m);
	bi::traceline (E (m)->origin + E (m)->view_ofs, head, G->TRUE_, m);
	// if(trace_fraction >= 1) { return FALSE; }
	if (G->trace_fraction >= 1.0f)
	{
		return 0.0f;
	}
	// for(float a = -45; a < 360; a = a + 45)
	a = -45.0f;
	for (;;)
	{
		frame.loop ();
		if (!(a < 360.0f))
			break;
		// vector eye = p1;
		eye = p1;
		// if(a >= 0)
		if (a >= 0.0f)
		{
			// makevectors('0 1 0' * a);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * a);
			// traceline(p1, p1 + v_forward * 160, TRUE, world);
			bi::traceline (p1, p1 + (G->v_forward * 160.0f), G->TRUE_, G->world);
			// eye = trace_endpos - v_forward * min(16, vlen(trace_endpos - p1));
			eye = G->trace_endpos - (G->v_forward * qbi::min_ (16.0f, qbi::vlen (G->trace_endpos - p1)));
		}
		// traceline(eye, head, TRUE, world);
		bi::traceline (eye, head, G->TRUE_, G->world);
		// if(trace_fraction >= 1) { return FALSE; }
		if (G->trace_fraction >= 1.0f)
		{
			return 0.0f;
		}
		// traceline(eye, c, TRUE, world);
		bi::traceline (eye, c, G->TRUE_, G->world);
		// if(trace_fraction >= 1) { return FALSE; }
		if (G->trace_fraction >= 1.0f)
		{
			return 0.0f;
		}
		// }
		a = a + 45.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth_test4.qc:156
glm::vec3 VR_STT4_Beyond (Ent m, glm::vec3 p1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Beyond);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float r, a;
	int t0;
	glm::vec3 c;
	// if(!stt4_probe)
	if (!G->stt4_probe)
	{
		// stt4_probe = spawn();
		G->stt4_probe = Ent (bi::spawn ().ofs ());
		// stt4_probe.classname = "stt4_probe";
		G->stt4_probe.set (&qfields::classname, qstr::stt4_probe);
	}
	// setsize(stt4_probe, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (G->stt4_probe, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// for(float r = 288; r <= 768; r = r + 48)
	r = 288.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r <= 768.0f))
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
			// vector c = p1 + v_forward * r;
			c = p1 + (G->v_forward * r);
			// if(pointcontents(c) == CONTENT_SOLID) { continue; }
			if (bi::pointcontents (c) == G->CONTENT_SOLID_)
			{
				// traceline(c, c - '0 0 256', TRUE, world);
			}
			else
			{
				bi::traceline (c, c - glm::vec3 (0.0f, 0.0f, 256.0f), G->TRUE_, G->world);
				// if(trace_fraction >= 1 || trace_startsolid) { continue; }
				if ((G->trace_fraction >= 1.0f) || G->trace_startsolid)
				{
					// c = trace_endpos + '0 0 25';
				}
				else
				{
					c = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 25.0f);
					// tracebox(c, VEC_HULL_MIN, VEC_HULL_MAX, c, FALSE, world);
					bi::tracebox (c, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, c, G->cVR_OffHand, G->world);
					// if(trace_startsolid || trace_allsolid || !VR_STT4_Hidden(c, p1, m)) { continue; }
					t0 = QI (G->trace_startsolid || G->trace_allsolid);
					if (!t0)
					{
						t1 = !qc::VR_STT4_Hidden (c, p1, m);
					}
					if (QF (t0) || t1)
					{
						// setorigin(stt4_probe, c);
					}
					else
					{
						bi::setorigin (G->stt4_probe, c);
						// if(navreach(m, stt4_probe) > 0) { return c; }
						t0 = QI (bi::navreach (m, G->stt4_probe) > 0.0f);
						if (t0)
						{
							return c;
						}
						// }
					}
				}
			}
			a = a + 22.5f;
		}
		// }
		r = r + 48.0f;
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:188
void VR_STT4_TrailNav (Ent p, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_TrailNav);
	float t3 = F (80712); // (read before written on a path: the VM's slot)
	float on, gave, steps, t0;
	int ternary;
	glm::vec3 d1, v0;
	// float on = cvar_hget(cvarh_vr_nav_trail);
	on = qbi::cvar_hget (G->cvarh_vr_nav_trail);
	// if(stt2_stage == 0)
	if (G->stt2_stage == 0.0f)
	{
		// stt2_dir = VR_STT4_ClearAxis(p.origin, 320);
		G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
		// if(stt2_dir == '0 0 0')
		if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// VR_STT2_Report("trailnav", FALSE, "no room");
			qc::VR_STT2_Report (qstr::trailnav, G->cVR_OffHand, qstr::no_room);
			// VR_STT4_End();
			qc::VR_STT4_End ();
			// return;
			return;
		}
		// cvar_set("vr_stealth_share_near", "0");
		bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
		// cvar_set("vr_stealth_share_view", "0");
		bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
		// cvar_set("vr_stealth_light_force", "128");
		bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
		// cvar_set("vr_stealth_lose_time", "15");
		bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n15);
		// cvar_set("vr_stealth_lose_far", "0");
		bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
		// cvar_set("vr_stealth_chase_trail", "1");
		bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
		// cvar_set("vr_stealth_chase_predict", "1.5");
		bi::cvar_set (qstr::vr_stealth_chase_predict, qstr::n1_5);
		// stt2_m1 = VR_STT2_Spawn(p.origin + stt2_dir * 300 + '0 0 8', vectoyaw(-stt2_dir), 0);
		v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
		G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
		// stt4_p2 = '0 0 0';
		G->stt4_p2 = glm::vec3 (0.0f, 0.0f, 0.0f);
		// VR_STT2_Stage(1);
		qc::VR_STT2_Stage (1.0f);
		// return;
		return;
	}
	// if(stt2_stage == 1)
	if (G->stt2_stage == 1.0f)
	{
		// if(stt4_p2 == '0 0 0')
		if (qveq (G->stt4_p2, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// if(navreach(m, p) < 0)
			t0 = bi::navreach (m, p) < 0.0f;
			if (QI (t0))
			{
				// if(t > 20)
				if (t > 20.0f)
				{
					// VR_STT2_Report("trailnav", FALSE, "no navmesh");
					qc::VR_STT2_Report (qstr::trailnav, G->cVR_OffHand, qstr::no_navmesh);
					// VR_STT4_End();
					qc::VR_STT4_End ();
				}
				// return;
				return;
			}
			// stt4_p2 = VR_STT4_Beyond(m, p.origin);
			G->stt4_p2 = qc::VR_STT4_Beyond (m, E (p)->origin);
			// if(stt4_p2 == '0 0 0')
			if (qveq (G->stt4_p2, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// VR_STT2_Report("trailnav", FALSE, "no place out of sight with a path there");
				qc::VR_STT2_Report (qstr::trailnav, G->cVR_OffHand, qstr::no_place_out_of_sight_with);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// VR_STT2_Stage(stt2_stage);
			qc::VR_STT2_Stage (G->stt2_stage);
			// return;
			return;
		}
		// if(t < 0.1)
		if (t < 0.100000001f)
		{
			// VR_STT2_Calm(m, m.angles_y);
			qc::VR_STT2_Calm (m, E (m)->angles.y);
			// VR_Stealth_Spot(m, p);
			qc::VR_Stealth_Spot (m, p);
			// return;
			return;
		}
		// if(t < 1.2)
		if (t < 1.20000005f)
		{
			// return;
			return;
		}
		// if(m.enemy != p)
		if (E (m)->enemy != p)
		{
			// VR_STT2_Report("trailnav", FALSE, sprintf("not hunting him (enemy %s)", m.enemy.classname));
			bi::sprintf (qstr::not_hunting_him_enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT2_Report (qstr::trailnav, G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_STT4_End();
			qc::VR_STT4_End ();
			// return;
			return;
		}
		// stt2_at = p.origin;
		G->stt2_at = E (p)->origin;
		// p.velocity = '0 0 0';
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(p, stt4_p2);
		bi::setorigin (p, G->stt4_p2);
		// stt4_hid = time;
		G->stt4_hid = G->time;
		// stt4_trail = 0;
		G->stt4_trail = 0.0f;
		// stt4_near = 99999;
		G->stt4_near = 99999.0f;
		// stt4_min2 = 99999;
		G->stt4_min2 = 99999.0f;
		// stt4_omni = 0;
		G->stt4_omni = 0.0f;
		// stt4_steps0 = vr_nav_trail_steps;
		G->stt4_steps0 = G->vr_nav_trail_steps;
		// VR_STT2_Stage(2);
		qc::VR_STT2_Stage (2.0f);
		// return;
		return;
	}
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(m.enemy == p)
	if (E (m)->enemy == p)
	{
		// stt4_trail = max(stt4_trail, m.stl_trail);
		G->stt4_trail = qbi::max_ (G->stt4_trail, E (m)->stl_trail);
		// vector d1 = m.origin - stt2_at;
		d1 = E (m)->origin - G->stt2_at;
		// stt4_near = min(stt4_near, vlen('1 0 0' * d1_x + '0 1 0' * d1_y));
		G->stt4_near = qbi::min_ (G->stt4_near,
		                          qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d1.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d1.y)));
		// stt4_min2 = min(stt4_min2, vlen(m.origin - p.origin));
		G->stt4_min2 = qbi::min_ (G->stt4_min2, qbi::vlen (E (m)->origin - E (p)->origin));
		// if(m.goalentity == p && m.stl_trail > 0)
		t0 = E (m)->goalentity == p;
		if (QI (t0))
		{
			t3 = E (m)->stl_trail > 0.0f;
		}
		if (t0 && t3)
		{
			// stt4_omni = stt4_omni + 1;
			G->stt4_omni = G->stt4_omni + 1.0f;
		}
		// if(t < 20 && stt4_min2 > 64)
		if ((t < 20.0f) && (G->stt4_min2 > 64.0f))
		{
			// return;
			return;
		}
		// float gave = time - m.stl_lost_time;
	}
	gave = G->time - E (m)->stl_lost_time;
	// float steps = vr_nav_trail_steps - stt4_steps0;
	steps = G->vr_nav_trail_steps - G->stt4_steps0;
	// if(on)
	if (on != 0.0f)
	{
		// VR_STT2_Report("trailnav_spot", stt4_near < 64 && steps > 0,
		t0 = (G->stt4_near < 64.0f) && (steps > 0.0f);
		// sprintf("came within %.0f of where it saw him last, %g navmesh steps along his trail", stt4_near, steps));
		bi::sprintf (qstr::came_within_0f_of_where_it, G->stt4_near, steps);
		qc::VR_STT2_Report (qstr::trailnav_spot, t0, Str (QI (F (OFS_RETURN))));
		// VR_STT2_Report("trailnav_not_him", stt4_min2 > 160 && !stt4_omni,
		t0 = (G->stt4_min2 > 160.0f) && (!G->stt4_omni);
		// stt4_min2, vlen(stt4_p2 - stt2_at), stt4_omni, stt4_trail));
		F (OFS_RETURN) = qbi::vlen (G->stt4_p2 - G->stt2_at);
		bi::sprintf (qstr::within_0f_of_him_0f_on, G->stt4_min2, F (OFS_RETURN), G->stt4_omni, G->stt4_trail);
		qc::VR_STT2_Report (qstr::trailnav_not_him, t0, Str (QI (F (OFS_RETURN))));
		// VR_STT2_Report("trailnav_gives_up", m.enemy == world && gave > 14.6 && gave < 15.6 && m.stl_state == STL_ALERT,
		t0 = (E (m)->enemy == G->world) && (gave > 14.6000004f);
		t3 = gave < 15.6000004f;
		t0 = (t0 && t3) && E (m)->stl_state == G->TRUE_;
		// sprintf("gave up %.2f s after it last saw him (15), state %g", gave, m.stl_state));
		bi::sprintf (qstr::gave_up_2f_s_after_it, gave, E (m)->stl_state);
		qc::VR_STT2_Report (qstr::trailnav_gives_up, t0, Str (QI (F (OFS_RETURN))));
		// else
		// stt4_min2, stt4_min2 <= 64 ? "reached" : "not reached", vlen(stt4_p2 - stt2_at), stt4_near, stt4_omni));
	}
	else
	{
		if (G->stt4_min2 <= 64.0f)
		{
			ternary = qstr::reached.id ();
		}
		else
		{
			ternary = qstr::not_reached.id ();
		}
		F (OFS_RETURN) = qbi::vlen (G->stt4_p2 - G->stt2_at);
		bi::bprint (bi::sprintf (qstr::stealthtest_trailnav_off_info_within_0f,
		                         G->stt4_min2,
		                         ternary,
		                         F (OFS_RETURN),
		                         G->stt4_near,
		                         G->stt4_omni));
		// bprint(sprintf("stealthtest: trailnav done, %g failed\n", stt2_fails));
	}
	bi::bprint (bi::sprintf (qstr::stealthtest_trailnav_done_g_failed_nl, G->stt2_fails));
	// VR_STT4_End();
	qc::VR_STT4_End ();
	// };
}

// vr_stealth_test4.qc:320
float VR_STT4_Floor (glm::vec3 a, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Floor);
	// traceline(a, a - '0 0 1' * h, TRUE, world);
	bi::traceline (a, a - (glm::vec3 (0.0f, 0.0f, 1.0f) * h), G->TRUE_, G->world);
	// return trace_fraction < 1 && !trace_startsolid;
	return (G->trace_fraction < 1.0f) && (!G->trace_startsolid);
}

// vr_stealth_test4.qc:332
glm::vec3 VR_STT4_Seed (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Seed);
	// if(i == 0) { return stt2_phome; }
	if (i == 0.0f)
	{
		return G->stt2_phome;
	}
	// if(mapname != "e1m1") { return '0 0 0'; }
	if (QI (QCPP_SNE (G->mapname, qstr::e1m1)))
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// if(i == 1) { return '-32 2000 -29'; }  // (nav_tele_metric's start)
	if (i == 1.0f)
	{
		return glm::vec3 (-32.0f, 2000.0f, -29.0f);
	}
	// if(i == 2) { return '-466 2662 -96'; } // (nav_lift's, below the lift)
	if (i == 2.0f)
	{
		return glm::vec3 (-466.0f, 2662.0f, -96.0f);
	}
	// if(i == 3) { return '-544 2540 58'; }  // (and above it)
	if (i == 3.0f)
	{
		return glm::vec3 (-544.0f, 2540.0f, 58.0f);
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_stealth_test4.qc:342
float VR_STT4_CornerFind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_CornerFind);
	float n, k, a, len, hid, b, ternary_77532, ternary_77533, j, t0;
	glm::vec3 walked, pp, dir, ternary, ternary_77514, ternary_77517, side, c, mp, eye, v0;
	bool t4;
	// stt4_rej = '0 0 0';
	G->stt4_rej = glm::vec3 (0.0f, 0.0f, 0.0f);
	// stt4_n = 0;
	G->stt4_n = 0.0f;
	// for(; VR_STT4_Seed(stt4_seed) != '0 0 0'; stt4_seed++)
	for (;;)
	{
		frame.loop ();
		t0 = qvne (qc::VR_STT4_Seed (G->stt4_seed), glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!QI (t0))
			break;
		// vector walked = navplace(-1, VR_STT4_Seed(stt4_seed), 48, 600);
		walked = bi::navplace (-1.0f, qc::VR_STT4_Seed (G->stt4_seed), 48.0f, 600.0f);
		// float n = walked_x;
		n = walked.x;
		// stt4_n = stt4_n + n;
		G->stt4_n = G->stt4_n + n;
		// for(; stt4_cand < n * 8; stt4_cand++)
		for (;;)
		{
			frame.loop ();
			if (!(G->stt4_cand < (n * 8.0f)))
				break;
			// vector pp = navplace(floor(stt4_cand / 8));
			pp = bi::navplace (qbi::floor (G->stt4_cand / 8.0f));
			// float k = stt4_cand - floor(stt4_cand / 8) * 8;
			t0 = qbi::floor (G->stt4_cand / 8.0f) * 8.0f;
			k = G->stt4_cand - t0;
			// float a = floor(k / 2);
			a = qbi::floor (k / 2.0f);
			// vector dir = a == 0 ? '1 0 0' : (a == 1 ? '-1 0 0' : (a == 2 ? '0 1 0' : '0 -1 0'));
			if (a == 0.0f)
			{
				ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
			}
			else
			{
				if (a == 1.0f)
				{
					ternary_77514 = glm::vec3 (-1.0f, 0.0f, 0.0f);
				}
				else
				{
					if (a == 2.0f)
					{
						ternary_77517 = glm::vec3 (0.0f, 1.0f, 0.0f);
					}
					else
					{
						ternary_77517 = glm::vec3 (0.0f, -1.0f, 0.0f);
					}
					ternary_77514 = ternary_77517;
				}
				ternary = ternary_77514;
			}
			dir = ternary;
			// vector side = '1 0 0' * (0 - dir_y) + '0 1 0' * dir_x;
			side = (glm::vec3 (1.0f, 0.0f, 0.0f) * (0.0f - dir.y)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dir.x);
			// if(k - a * 2 > 0) { side = '0 0 0' - side; }
			if ((k - (a * 2.0f)) > 0.0f)
			{
				side = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
			}
			// tracebox(pp, VEC_HULL_MIN, VEC_HULL_MAX, pp + dir * 640, TRUE, world);
			bi::tracebox (pp, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, pp + (dir * 640.0f), G->TRUE_, G->world);
			// float len = vlen(trace_endpos - pp);
			len = qbi::vlen (G->trace_endpos - pp);
			// if(trace_startsolid || trace_fraction >= 1 || len < 160) { stt4_rej_x = stt4_rej_x + 1; continue; }
			t4 = len < 160.0f;
			if ((G->trace_startsolid || (G->trace_fraction >= 1.0f)) || t4)
			{
				G->stt4_rej.x = G->stt4_rej.x + 1.0f;
				// vector c = pp + dir * (len - 40);
			}
			else
			{
				c = pp + (dir * (len - 40.0f));
				// tracebox(c, VEC_HULL_MIN, VEC_HULL_MAX, c + side * 192, TRUE, world);
				bi::tracebox (c, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, c + (side * 192.0f), G->TRUE_, G->world);
				// if(trace_fraction < 1) { stt4_rej_y = stt4_rej_y + 1; continue; }
				if (G->trace_fraction < 1.0f)
				{
					G->stt4_rej.y = G->stt4_rej.y + 1.0f;
					// if(!VR_STT4_Floor(c + side * 96, 80) || !VR_STT4_Floor(c + side * 160, 80))
				}
				else
				{
					t0 = !qc::VR_STT4_Floor (c + (side * 96.0f), 80.0f);
					if (!QI (t0))
					{
						t4 = !qc::VR_STT4_Floor (c + (side * 160.0f), 80.0f);
					}
					if (t0 || t4)
					{
						// continue;
						// float hid = FALSE;
					}
					else
					{
						hid = 0.0f;
						// vector mp = '0 0 0';
						mp = glm::vec3 (0.0f, 0.0f, 0.0f);
						// for(float b = 0; b < 4 && !hid; b++)
						b = 0.0f;
						for (;;)
						{
							frame.loop ();
							if (!((b < 4.0f) && (!hid)))
								break;
							// mp = pp - dir * (b < 2 ? 160 : 256) + side * ((b == 1 || b == 3) ? 48 : 0);
							if (b < 2.0f)
							{
								ternary_77532 = 160.0f;
							}
							else
							{
								ternary_77532 = 256.0f;
							}
							v0 = pp - (dir * ternary_77532);
							t4 = b == 3.0f;
							if ((b == 1.0f) || t4)
							{
								ternary_77533 = 48.0f;
							}
							else
							{
								ternary_77533 = 0.0f;
							}
							mp = v0 + (side * ternary_77533);
							// tracebox(pp, VEC_HULL_MIN, VEC_HULL_MAX, mp, TRUE, world);
							bi::tracebox (pp, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, mp, G->TRUE_, G->world);
							// if(trace_fraction < 1 || !VR_STT4_Floor(mp, 80)) { continue; }
							t0 = G->trace_fraction < 1.0f;
							if (!QI (t0))
							{
								t4 = !qc::VR_STT4_Floor (mp, 80.0f);
							}
							if (t0 || t4)
							{
								// vector eye = mp + '0 0 22';
							}
							else
							{
								eye = mp + glm::vec3 (0.0f, 0.0f, 22.0f);
								// traceline(eye, c + '0 0 22', TRUE, world);
								bi::traceline (eye, c + glm::vec3 (0.0f, 0.0f, 22.0f), G->TRUE_, G->world);
								// if(trace_fraction < 1) { continue; }
								if (G->trace_fraction < 1.0f)
								{
									// hid = TRUE;
								}
								else
								{
									hid = G->TRUE_;
									// for(float j = 128; j <= 160; j = j + 32)
									j = 128.0f;
									for (;;)
									{
										frame.loop ();
										if (!(j <= 160.0f))
											break;
										// traceline(eye, c + side * j + '0 0 22', TRUE, world);
										bi::traceline (eye, (c + (side * j)) + glm::vec3 (0.0f, 0.0f, 22.0f), G->TRUE_, G->world);
										// if(trace_fraction >= 1) { hid = FALSE; }
										if (G->trace_fraction >= 1.0f)
										{
											hid = G->cVR_OffHand;
										}
										// traceline(eye, c + side * j, TRUE, world);
										bi::traceline (eye, c + (side * j), G->TRUE_, G->world);
										// if(trace_fraction >= 1) { hid = FALSE; }
										if (G->trace_fraction >= 1.0f)
										{
											hid = G->cVR_OffHand;
										}
										// }
										j = j + 32.0f;
									}
									// }
								}
							}
							b = b + 1.0f;
						}
						// if(!hid) { stt4_rej_z = stt4_rej_z + 1; continue; }
						if (!QI (hid))
						{
							G->stt4_rej.z = G->stt4_rej.z + 1.0f;
							// stt4_pp = pp;
						}
						else
						{
							G->stt4_pp = pp;
							// stt4_c = c;
							G->stt4_c = c;
							// stt4_s = side;
							G->stt4_s = side;
							// stt4_d = c + side * 160;
							G->stt4_d = c + (side * 160.0f);
							// stt4_mpos = mp + '0 0 8';
							G->stt4_mpos = mp + glm::vec3 (0.0f, 0.0f, 8.0f);
							// stt2_dir = dir;
							G->stt2_dir = dir;
							// stt4_cand++;
							G->stt4_cand = G->stt4_cand + 1.0f;
							// return TRUE;
							return G->TRUE_;
							// }
						}
					}
				}
			}
			G->stt4_cand = G->stt4_cand + 1.0f;
		}
		// stt4_cand = 0;
		G->stt4_cand = 0.0f;
		// }
		G->stt4_seed = G->stt4_seed + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_stealth_test4.qc:405
float VR_STT4_CornerScene (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_CornerScene);
	float t0, t1;
	int e;
	// cvar_set("vr_stealth_share_near", "0");
	bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
	// cvar_set("vr_stealth_share_view", "0");
	bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
	// cvar_set("vr_stealth_light_force", "128");
	bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
	// cvar_set("vr_stealth_lose_time", "15");
	bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n15);
	// cvar_set("vr_stealth_lose_far", "0");
	bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
	// cvar_set("vr_stealth_chase_trail", "1");
	bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
	// if(!VR_STT4_CornerFind())
	t0 = qc::VR_STT4_CornerFind ();
	if (!QI (t0))
	{
		// VR_STT2_Report(xName, FALSE, sprintf("no corner near his spot (%g places; rejects %v)", stt4_n, stt4_rej));
		bi::sprintf (qstr::no_corner_near_his_spot_g, G->stt4_n, G->stt4_rej);
		qc::VR_STT2_Report (xName, G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_STT4_End();
		qc::VR_STT4_End ();
		// return FALSE;
		return 0.0f;
	}
	// if(stt2_m1 == world)
	if (G->stt2_m1 == G->world)
	{
		// for(entity e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if((e.flags & FL_MONSTER) && e.classname != "player")
			t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = QCPP_SNE (E (e)->classname, qstr::player);
			}
			if (t0 && t1)
			{
				// e.flags = e.flags - FL_MONSTER;
				Ent (e).set (&qfields::flags, E (e)->flags - G->FL_MONSTER_);
				// e.solid = SOLID_NOT;
				Ent (e).set (&qfields::solid, 0.0f);
				// e.health = 0;
				Ent (e).set (&qfields::health, 0.0f);
				// e.think = SUB_Remove;
				Ent (e).set (&qfields::think, G->SUB_Remove);
				// e.nextthink = time;
				Ent (e).set (&qfields::nextthink, G->time);
			}
			// }
			e = bi::nextent (Ent (e)).ofs ();
		}
		// stt2_m1 = VR_STT2_Spawn(stt4_mpos, vectoyaw(stt2_dir), 0);
		G->stt2_m1 = qc::VR_STT2_Spawn (G->stt4_mpos, bi::vectoyaw (G->stt2_dir), 0.0f);
		// stt4_pp, stt4_c, stt4_d));
		bi::bprint (
		    bi::sprintf (qstr::stealthtest_s_info_the_grunt_at, xName, G->stt4_mpos, G->stt4_pp, G->stt4_c, G->stt4_d));
	}
	// setorigin(stt2_m1, stt4_mpos);
	bi::setorigin (G->stt2_m1, G->stt4_mpos);
	// stt2_m1.angles_y = vectoyaw(stt2_dir); // (put down Idle once its start has run: VR_STT4_CornerReady)
	bi::vectoyaw (G->stt2_dir);
	QSETF (G->stt2_m1, fld::angles_y, 171675, F (OFS_RETURN));
	// if(!stt4_probe)
	if (!G->stt4_probe)
	{
		// stt4_probe = spawn();
		G->stt4_probe = Ent (bi::spawn ().ofs ());
		// stt4_probe.classname = "stt4_probe";
		G->stt4_probe.set (&qfields::classname, qstr::stt4_probe);
	}
	// setsize(stt4_probe, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (G->stt4_probe, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// setorigin(stt4_probe, stt4_d);
	bi::setorigin (G->stt4_probe, G->stt4_d);
	// return TRUE;
	return G->TRUE_;
}

// vr_stealth_test4.qc:451
float VR_STT4_CornerReady (Str xName, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_CornerReady);
	float r, t0;
	// if(t < 0.5) { return 0; } // (its start first: a monster put down before it never takes damage, nor the rules)
	if (t < 0.5f)
	{
		return 0.0f;
	}
	// float r = navreach(m, stt4_probe);
	r = bi::navreach (m, G->stt4_probe);
	// if(r < 0)
	if (r < 0.0f)
	{
		// if(t > 20)
		if (t > 20.0f)
		{
			// VR_STT2_Report(xName, FALSE, "no navmesh");
			qc::VR_STT2_Report (xName, G->cVR_OffHand, qstr::no_navmesh);
			// VR_STT4_End();
			qc::VR_STT4_End ();
			// return -1;
			return -1.0f;
		}
		// return 0;
		return 0.0f;
	}
	// if(r == 0)
	if (r == 0.0f)
	{
		// if(!VR_STT4_CornerScene(xName)) { return -1; }
		t0 = qc::VR_STT4_CornerScene (xName);
		if (!QI (t0))
		{
			return -1.0f;
		}
		// return 0;
		return 0.0f;
	}
	// return 1;
	return 1.0f;
}

// vr_stealth_test4.qc:478
void VR_STT4_Corner (Ent p, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Corner);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float carry, ok, step, gave, t0;
	int info;
	glm::vec3 to, ternary, v0, v1;
	// float carry = cvar_hget(cvarh_vr_nav_trail_carry);
	carry = qbi::cvar_hget (G->cvarh_vr_nav_trail_carry);
	// if(stt2_stage == 0)
	if (G->stt2_stage == 0.0f)
	{
		// stt4_cand = 0;
		G->stt4_cand = 0.0f;
		// stt4_seed = 0;
		G->stt4_seed = 0.0f;
		// if(!VR_STT4_CornerScene("corner")) { return; }
		t0 = qc::VR_STT4_CornerScene (qstr::corner);
		if (!QI (t0))
		{
			return;
		}
		// m = stt2_m1;
		m = G->stt2_m1;
		// p.movetype = MOVETYPE_NOCLIP;
		p.set (&qfields::movetype, G->FL_CLIENT_);
		// p.velocity = '0 0 0';
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(p, stt4_pp);
		bi::setorigin (p, G->stt4_pp);
		// VR_STT2_Stage(1);
		qc::VR_STT2_Stage (1.0f);
		// return;
		return;
	}
	// if(stt2_stage == 1)
	if (G->stt2_stage == 1.0f)
	{
		// float ok = VR_STT4_CornerReady("corner", m, t);
		ok = qc::VR_STT4_CornerReady (qstr::corner, m, t);
		// if(ok <= 0) { return; }
		if (ok <= 0.0f)
		{
			return;
		}
		// setorigin(p, stt4_pp);
		bi::setorigin (p, G->stt4_pp);
		// VR_STT2_Calm(m, vectoyaw(stt2_dir));
		qc::VR_STT2_Calm (m, bi::vectoyaw (G->stt2_dir));
		// VR_Stealth_Spot(m, p);
		qc::VR_Stealth_Spot (m, p);
		// VR_STT2_Stage(2);
		qc::VR_STT2_Stage (2.0f);
		// return;
		return;
	}
	// if(stt2_stage == 2)
	if (G->stt2_stage == 2.0f)
	{
		// p.velocity = '0 0 0';
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(t < 1) { return; }
		if (t < 1.0f)
		{
			return;
		}
		// if(m.enemy != p)
		if (E (m)->enemy != p)
		{
			// VR_STT2_Report("corner", FALSE, sprintf("not hunting him (enemy %s)", m.enemy.classname));
			bi::sprintf (qstr::not_hunting_him_enemy_s, E (E (m)->enemy)->classname.bits ());
			qc::VR_STT2_Report (qstr::corner, G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_STT4_End();
			qc::VR_STT4_End ();
			// return;
			return;
		}
		// float step = 300 * frametime;
		step = 300.0f * G->frametime;
		// vector to = (vlen(p.origin - stt4_c) > 1 && (p.origin - stt4_c) * stt4_s < 1) ? stt4_c : stt4_c + stt4_s * 32;
		t0 = qbi::vlen (E (p)->origin - G->stt4_c) > 1.0f;
		if (QI (t0))
		{
			t1 = qdot (E (p)->origin - G->stt4_c, G->stt4_s) < 1.0f;
		}
		if (t0 && t1)
		{
			ternary = G->stt4_c;
		}
		else
		{
			ternary = G->stt4_c + (G->stt4_s * 32.0f);
		}
		to = ternary;
		// if(vlen(to - p.origin) <= step)
		t0 = qbi::vlen (to - E (p)->origin) <= step;
		if (QI (t0))
		{
			// setorigin(p, to);
			bi::setorigin (p, to);
			// if(to != stt4_c)
			if (qvne (to, G->stt4_c))
			{
				// VR_STT4_Hide(p, 256);
				qc::VR_STT4_Hide (p, 256.0f);
				// stt4_hid = time;
				G->stt4_hid = G->time;
				// stt4_trail = 0;
				G->stt4_trail = 0.0f;
				// stt4_prog = -9999;
				G->stt4_prog = -9999.0f;
				// stt4_aprog = -9999;
				G->stt4_aprog = -9999.0f;
				// stt4_omni = 0;
				G->stt4_omni = 0.0f;
				// VR_STT2_Stage(3);
				qc::VR_STT2_Stage (3.0f);
			}
			// return;
			return;
		}
		// setorigin(p, p.origin + normalize(to - p.origin) * step);
		v0 = E (p)->origin;
		v1 = qbi::normalize (to - E (p)->origin) * step;
		bi::setorigin (p, v0 + v1);
		// return;
		return;
	}
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(m.enemy == p)
	if (E (m)->enemy == p)
	{
		// stt4_trail = max(stt4_trail, m.stl_trail);
		G->stt4_trail = qbi::max_ (G->stt4_trail, E (m)->stl_trail);
		// stt4_prog = max(stt4_prog, (m.origin - stt4_c) * stt4_s);
		G->stt4_prog = qbi::max_ (G->stt4_prog, qdot (E (m)->origin - G->stt4_c, G->stt4_s));
		// if(m.stl_trail == 2 && m.stl_marker != world)
		t0 = E (m)->stl_trail == 2.0f;
		if (QI (t0))
		{
			t1 = E (m)->stl_marker != G->world;
		}
		if (t0 && t1)
		{
			// stt4_aprog = max(stt4_aprog, (m.stl_marker.origin - stt4_c) * stt4_s);
			G->stt4_aprog = qbi::max_ (G->stt4_aprog, qdot (E (E (m)->stl_marker)->origin - G->stt4_c, G->stt4_s));
		}
		// if(m.goalentity == p && m.stl_trail > 0) { stt4_omni = stt4_omni + 1; }
		t0 = E (m)->goalentity == p;
		if (QI (t0))
		{
			t1 = E (m)->stl_trail > 0.0f;
		}
		if (t0 && t1)
		{
			G->stt4_omni = G->stt4_omni + 1.0f;
		}
		// if(t < 25) { return; }
		if (t < 25.0f)
		{
			return;
		}
		// float gave = time - m.stl_lost_time;
	}
	gave = G->time - E (m)->stl_lost_time;
	// stt4_aprog, stt4_prog, stt4_trail, stt4_omni, gave);
	info = bi::sprintf (qstr::its_step_2_spot_0f_round, G->stt4_aprog, G->stt4_prog, G->stt4_trail, G->stt4_omni, gave).id ();
	// if(carry > 0)
	if (carry > 0.0f)
	{
		// VR_STT2_Report("corner_carry", stt4_aprog >= 128 && stt4_prog >= 96 && stt4_trail >= 3 && !stt4_omni, info);
		t0 = (G->stt4_aprog >= 128.0f) && (G->stt4_prog >= 96.0f);
		t0 = t0 && (G->stt4_trail >= 3.0f);
		qc::VR_STT2_Report (qstr::corner_carry, float (t0 && (!G->stt4_omni)), Str (info));
		// VR_STT2_Report("corner_gives_up", m.enemy == world && gave > 14.6 && gave < 15.6 && m.stl_state == STL_ALERT,
		t0 = (E (m)->enemy == G->world) && (gave > 14.6000004f);
		t1 = gave < 15.6000004f;
		t0 = (t0 && t1) && E (m)->stl_state == G->TRUE_;
		// sprintf("gave up %.2f s after it last saw him (15), state %g", gave, m.stl_state));
		bi::sprintf (qstr::gave_up_2f_s_after_it, gave, E (m)->stl_state);
		qc::VR_STT2_Report (qstr::corner_gives_up, t0, Str (QI (F (OFS_RETURN))));
		// else
		// bprint(sprintf("stealthtest: corner_off info: %s\n", info));
	}
	else
	{
		bi::bprint (bi::sprintf (qstr::stealthtest_corner_off_info_s_nl, info));
		// bprint(sprintf("stealthtest: corner done, %g failed\n", stt2_fails));
	}
	bi::bprint (bi::sprintf (qstr::stealthtest_corner_done_g_failed_nl, G->stt2_fails));
	// VR_STT4_End();
	qc::VR_STT4_End ();
	// };
}

// vr_stealth_test4.qc:565
void VR_STT4_NoiseTrial (Ent, float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_NoiseTrial);
	// stt4_trial = xTrial;
	G->stt4_trial = xTrial;
	// setorigin(stt2_m1, stt4_mpos);
	bi::setorigin (G->stt2_m1, G->stt4_mpos);
	// VR_STT2_Calm(stt2_m1, vectoyaw(stt2_dir));
	qc::VR_STT2_Calm (G->stt2_m1, bi::vectoyaw (G->stt2_dir));
	// stt2_m1.stl_scouted = 0;
	G->stt2_m1.set (&qfields::stl_scouted, 0.0f);
	// stt4_minD = 99999;
	G->stt4_minD = 99999.0f;
	// stt4_steps0 = vr_nav_trail_steps;
	G->stt4_steps0 = G->vr_nav_trail_steps;
	// stt4_omni = 0;
	G->stt4_omni = 0.0f;
	// stt4_trail = 0; // (Alert seen)
	G->stt4_trail = 0.0f;
	// stt4_nt = 0;
	G->stt4_nt = 0.0f;
	// VR_STT2_Stage(10 + xTrial);
	qc::VR_STT2_Stage (10.0f + xTrial);
	// };
}

// vr_stealth_test4.qc:585
void VR_STT4_Noises (Ent p, Ent m, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Noises);
	float ok, d, n, best, i, df, reach, mk, ternary_77517, steps, far_, back, nsteps, t0, t1;
	int t2 = I (77535); // (read before written on a path: the VM's slot)
	int ternary, nm, ternary_77519, ternary_77520, ternary_77531, ternary_77532;
	glm::vec3 walked, f, dd, dn;
	// if(stt2_stage == 0)
	if (G->stt2_stage == 0.0f)
	{
		// stt4_cand = 0;
		G->stt4_cand = 0.0f;
		// stt4_seed = 0;
		G->stt4_seed = 0.0f;
		// if(!VR_STT4_CornerScene("noises")) { return; }
		t0 = qc::VR_STT4_CornerScene (qstr::noises);
		if (!QI (t0))
		{
			return;
		}
		// p.movetype = MOVETYPE_NOCLIP;
		p.set (&qfields::movetype, G->FL_CLIENT_);
		// VR_STT4_Hide(p, 256);
		qc::VR_STT4_Hide (p, 256.0f);
		// VR_STT2_Stage(1);
		qc::VR_STT2_Stage (1.0f);
		// return;
		return;
	}
	// if(stt2_stage == 1)
	if (G->stt2_stage == 1.0f)
	{
		// float ok = VR_STT4_CornerReady("noises", m, t);
		ok = qc::VR_STT4_CornerReady (qstr::noises, m, t);
		// if(ok <= 0) { return; }
		if (ok <= 0.0f)
		{
			return;
		}
		// float d = vlen(m.origin + m.view_ofs - stt4_d);
		d = qbi::vlen ((E (m)->origin + E (m)->view_ofs) - G->stt4_d);
		// stt4_r = 1.3 * d / max(0.01, VR_Stealth_NoisePath(stt4_d, m, world) * VR_Stealth_Hearing(m));
		t0 = 1.29999995f * d;
		t1 = qc::VR_Stealth_NoisePath (G->stt4_d, m, G->world);
		t1 = t1 * qc::VR_Stealth_Hearing (m);
		G->stt4_r = t0 / qbi::max_ (0.00999999978f, t1);
		// vector walked = navplace(-1, VR_STT4_Seed(stt4_seed), 48, 600);
		walked = bi::navplace (-1.0f, qc::VR_STT4_Seed (G->stt4_seed), 48.0f, 600.0f);
		// float n = walked_x;
		n = walked.x;
		// stt4_fpos = '0 0 0';
		G->stt4_fpos = glm::vec3 (0.0f, 0.0f, 0.0f);
		// float best = 0;
		best = 0.0f;
		// for(float i = 0; i < n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			// vector f = navplace(i) + '0 0 8';
			f = bi::navplace (i) + glm::vec3 (0.0f, 0.0f, 8.0f);
			// float df = vlen(f + '0 0 22' - stt4_d);
			df = qbi::vlen ((f + glm::vec3 (0.0f, 0.0f, 22.0f)) - G->stt4_d);
			// float reach = stt4_r * VR_Stealth_Hearing(m) * VR_Stealth_NoiseLine(stt4_d, f + '0 0 22', m, world);
			F (OFS_RETURN) = qc::VR_Stealth_Hearing (m);
			t0 = G->stt4_r * F (OFS_RETURN);
			reach = t0 * qc::VR_Stealth_NoiseLine (G->stt4_d, f + glm::vec3 (0.0f, 0.0f, 22.0f), m, G->world);
			// traceline(f + '0 0 22', stt4_pp + '0 0 22', TRUE, world);
			bi::traceline (f + glm::vec3 (0.0f, 0.0f, 22.0f), G->stt4_pp + glm::vec3 (0.0f, 0.0f, 22.0f), G->TRUE_, G->world);
			// if(reach < df * 0.9 && df < stt4_r * 1.6 && df > best && vlen(f - stt4_mpos) > 128)
			t0 = reach < (df * 0.899999976f) && df < (G->stt4_r * 1.60000002f);
			t1 = df > best;
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (f - G->stt4_mpos) > 128.0f;
			}
			if (t0 && t1)
			{
				// best = df;
				best = df;
				// stt4_fpos = f;
				G->stt4_fpos = f;
			}
			// }
			i = i + 1.0f;
		}
		// if(stt4_fpos != '0 0 0')
		if (qvne (G->stt4_fpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// stt2_m2 = VR_STT2_Spawn(stt4_fpos, 0, 0);
			G->stt2_m2 = qc::VR_STT2_Spawn (G->stt4_fpos, 0.0f, 0.0f);
		}
		// stt2_m2 == world ? " (none: not checked)" : ""));
		if (G->stt2_m2 == G->world)
		{
			ternary = qstr::none_not_checked.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::bprint (bi::sprintf (qstr::stealthtest_noises_info_reach_0f_the, G->stt4_r, d, best, ternary));
		// VR_STT4_NoiseTrial(p, 1);
		qc::VR_STT4_NoiseTrial (p, 1.0f);
		// return;
		return;
	}
	// float mk = stt4_trial == 1 ? STL_N_PROP : STL_N_GUN;
	if (G->stt4_trial == 1.0f)
	{
		ternary_77517 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77517 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	mk = ternary_77517;
	// string nm = stt4_trial == 1 ? "noises_knock" : (stt4_trial == 2 ? "noises_shot" : "noises_clue");
	if (G->stt4_trial == 1.0f)
	{
		ternary_77519 = qstr::noises_knock.id ();
	}
	else
	{
		if (G->stt4_trial == 2.0f)
		{
			ternary_77520 = qstr::noises_shot.id ();
		}
		else
		{
			ternary_77520 = qstr::noises_clue.id ();
		}
		ternary_77519 = ternary_77520;
	}
	nm = ternary_77519;
	// if(stt4_trial == 3 && stt2_stage == 13)
	t1 = G->stt2_stage == 13.0f;
	if ((G->stt4_trial == 3.0f) && t1)
	{
		// if(t < 0.1)
		if (t < 0.100000001f)
		{
			// VR_STT2_Remove(stt2_m2); // (the far one done with: not to see him at C)
			qc::VR_STT2_Remove (G->stt2_m2);
			// stt2_m2 = world;
			G->stt2_m2 = G->world;
			// p.movetype = MOVETYPE_NOCLIP;
			p.set (&qfields::movetype, G->FL_CLIENT_);
			// setorigin(p, stt4_c);
			bi::setorigin (p, G->stt4_c);
			// VR_Stealth_Spot(m, p);
			qc::VR_Stealth_Spot (m, p);
			// localcmd("tune vr_stealth_hunt_clue 4000\n"); // (he is under the floor, maybe far below: the clue's rule, not its range)
			bi::localcmd (qstr::tune_vr_stealth_hunt_clue_4000);
			// return;
			return;
		}
		// if(t < 1.2) { return; }
		if (t < 1.20000005f)
		{
			return;
		}
		// if(stt4_nt == 0)
		if (G->stt4_nt == 0.0f)
		{
			// VR_STT4_Hide(p, 256);
			qc::VR_STT4_Hide (p, 256.0f);
			// stt4_nt = -1;
			G->stt4_nt = -1.0f;
			// return;
			return;
		}
		// if(stt4_nt < 0 && t > 2.2)
		t1 = t > 2.20000005f;
		if ((G->stt4_nt < 0.0f) && t1)
		{
			// stt4_nt = time;
			G->stt4_nt = G->time;
			// VR_Stealth_Noise(stt4_d, stt4_r * 4, world, mk); // (louder: heard from wherever its trail took it)
			qc::VR_Stealth_Noise (G->stt4_d, G->stt4_r * 4.0f, G->world, mk);
			// m.stl_trail, cvar_hget(cvarh_vr_stealth_hunt_clue), vlen(stt4_d - p.origin), vlen(stt4_d - m.origin)));
			t0 = qbi::cvar_hget (G->cvarh_vr_stealth_hunt_clue);
			t1 = qbi::vlen (G->stt4_d - E (p)->origin);
			bi::bprint (bi::sprintf (qstr::stealthtest_noises_info_the_clue_shot,
			                         E (m)->stl_trail,
			                         t0,
			                         t1,
			                         qbi::vlen (G->stt4_d - E (m)->origin)));
			// return;
			return;
		}
		// if(stt4_nt <= 0) { return; }
		if (G->stt4_nt <= 0.0f)
		{
			return;
		}
		// vector dd = m.origin - stt4_d;
		dd = E (m)->origin - G->stt4_d;
		// stt4_minD = min(stt4_minD, vlen('1 0 0' * dd_x + '0 1 0' * dd_y));
		G->stt4_minD = qbi::min_ (G->stt4_minD,
		                          qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * dd.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dd.y)));
		// if(m.goalentity == p && m.stl_trail > 0) { stt4_omni = stt4_omni + 1; }
		if (E (m)->goalentity == p && E (m)->stl_trail > 0.0f)
		{
			G->stt4_omni = G->stt4_omni + 1.0f;
		}
		// if(m.enemy == p && stt4_minD > 64 && time - stt4_nt < 20) { return; }
		t1 = G->stt4_minD > 64.0f;
		t0 = (E (m)->enemy == p) && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->stt4_nt) < 20.0f;
		}
		if (t0 && t1)
		{
			return;
		}
		// float steps = vr_nav_trail_steps - stt4_steps0;
		steps = G->vr_nav_trail_steps - G->stt4_steps0;
		// VR_STT2_Report(nm, m.enemy == p && vlen(m.stl_lost_at - stt4_d) < 1 && stt4_minD <= 64 && !stt4_omni,
		t0 = E (m)->enemy == p;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (m)->stl_lost_at - G->stt4_d) < 1.0f;
		}
		t0 = t0 && t1;
		t0 = t0 && (G->stt4_minD <= 64.0f);
		t0 = t0 && (!G->stt4_omni);
		// vlen(m.stl_lost_at - stt4_d), stt4_minD, time - stt4_nt, steps, stt4_omni, m.enemy.classname));
		F (OFS_RETURN) = qbi::vlen (E (m)->stl_lost_at - G->stt4_d);
		bi::sprintf (qstr::its_trail_at_0f_from_the,
		             F (OFS_RETURN),
		             G->stt4_minD,
		             G->time - G->stt4_nt,
		             steps,
		             G->stt4_omni,
		             E (E (m)->enemy)->classname.bits ());
		qc::VR_STT2_Report (Str (nm), t0, Str (QI (F (OFS_RETURN))));
		// bprint(sprintf("stealthtest: noises done, %g failed\n", stt2_fails));
		bi::bprint (bi::sprintf (qstr::stealthtest_noises_done_g_failed_nl, G->stt2_fails));
		// VR_STT4_End();
		qc::VR_STT4_End ();
		// return;
		return;
	}
	// if(t < 1)
	if (t < 1.0f)
	{
		// return;
		return;
	}
	// if(stt4_nt == 0)
	if (G->stt4_nt == 0.0f)
	{
		// setorigin(m, stt4_mpos);
		bi::setorigin (m, G->stt4_mpos);
		// VR_STT2_Calm(m, vectoyaw(stt2_dir));
		qc::VR_STT2_Calm (m, bi::vectoyaw (G->stt2_dir));
		// if(stt2_m2 != world)
		if (G->stt2_m2 != G->world)
		{
			// setorigin(stt2_m2, stt4_fpos);
			bi::setorigin (G->stt2_m2, G->stt4_fpos);
			// VR_STT2_Calm(stt2_m2, stt2_m2.angles_y);
			qc::VR_STT2_Calm (G->stt2_m2, E (G->stt2_m2)->angles.y);
		}
		// stt4_nt = -2;
		G->stt4_nt = -2.0f;
		// return;
		return;
	}
	// if(stt4_nt == -2)
	if (G->stt4_nt == -2.0f)
	{
		// if(t < 1.5) { return; }
		if (t < 1.5f)
		{
			return;
		}
		// stt4_nt = time;
		G->stt4_nt = G->time;
		// VR_Stealth_Noise(stt4_d, stt4_r, world, mk);
		qc::VR_Stealth_Noise (G->stt4_d, G->stt4_r, G->world, mk);
		// return;
		return;
	}
	// vector dn = m.origin - stt4_d;
	dn = E (m)->origin - G->stt4_d;
	// stt4_minD = min(stt4_minD, vlen('1 0 0' * dn_x + '0 1 0' * dn_y));
	G->stt4_minD = qbi::min_ (G->stt4_minD,
	                          qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * dn.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dn.y)));
	// if(m.stl_state == STL_ALERT) { stt4_trail = 1; }
	if (E (m)->stl_state == G->TRUE_)
	{
		G->stt4_trail = 1.0f;
	}
	// float far = stt2_m2 != world && (stt2_m2.stl_state != STL_IDLE || stt2_m2.stl_heard >= stt4_nt || stt2_m2.enemy != world);
	t0 = G->stt2_m2 != G->world;
	if (QI (t0))
	{
		t1 = E (G->stt2_m2)->stl_state != G->cVR_OffHand;
		if (!QI (t1))
		{
			t2 = QI (E (G->stt2_m2)->stl_heard >= G->stt4_nt);
		}
		t1 = t1 || QF (t2);
		if (!QI (t1))
		{
			t2 = QI (E (G->stt2_m2)->enemy != G->world);
		}
		t1 = t1 || QF (t2);
	}
	far_ = t0 && t1;
	// float back = stt4_trail && m.stl_state == STL_IDLE && m.enemy == world && vlen(m.origin - stt4_mpos) < 48;
	t0 = G->stt4_trail != 0.0f;
	if (QI (t0))
	{
		t0 = E (m)->stl_state == G->cVR_OffHand;
	}
	t0 = G->stt4_trail && t0;
	if (QI (t0))
	{
		t1 = E (m)->enemy == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (m)->origin - G->stt4_mpos) < 48.0f;
	}
	back = t0 && t1;
	// if(!back && m.enemy == world && time - stt4_nt < 90) { return; }
	t0 = !back;
	if (QI (t0))
	{
		t1 = E (m)->enemy == G->world;
	}
	if ((t0 && t1) && (G->time - G->stt4_nt) < 90.0f)
	{
		return;
	}
	// float nsteps = vr_nav_trail_steps - stt4_steps0;
	nsteps = G->vr_nav_trail_steps - G->stt4_steps0;
	// VR_STT2_Report(nm, back && stt4_minD <= 64 && m.stl_scouted >= 1 && stt2_m2 != world && !far,
	t0 = (back && (G->stt4_minD <= 64.0f)) && E (m)->stl_scouted >= 1.0f;
	t0 = t0 && (G->stt2_m2 != G->world);
	t0 = t0 && (!far_);
	// stt4_minD, m.stl_scouted, vlen(m.origin - stt4_mpos), time - stt4_nt, m.stl_state, m.enemy.classname),
	F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->stt4_mpos);
	bi::sprintf (qstr::came_within_0f_of_the_noise,
	             G->stt4_minD,
	             E (m)->stl_scouted,
	             F (OFS_RETURN),
	             G->time - G->stt4_nt,
	             E (m)->stl_state,
	             E (E (m)->enemy)->classname.bits ());
	// sprintf("%g navmesh steps; the far grunt %s", nsteps, stt2_m2 == world ? "none" : (far ? "heard it" : "Idle, didn't hear"))));
	t2 = QI (F (OFS_RETURN));
	if (G->stt2_m2 == G->world)
	{
		ternary_77531 = qstr::none.id ();
	}
	else
	{
		if (far_ != 0.0f)
		{
			ternary_77532 = qstr::heard_it.id ();
		}
		else
		{
			ternary_77532 = qstr::idle_didn_t_hear.id ();
		}
		ternary_77531 = ternary_77532;
	}
	bi::sprintf (qstr::g_navmesh_steps_the_far_grunt, nsteps, ternary_77531);
	qc::VR_STT2_Report (Str (nm), t0, Str (QI (bi::strcat (Str (t2), Str (QI (F (OFS_RETURN)))).bits ())));
	// stt4_nt = 0;
	G->stt4_nt = 0.0f;
	// VR_STT4_NoiseTrial(p, stt4_trial + 1);
	qc::VR_STT4_NoiseTrial (p, G->stt4_trial + 1.0f);
	// };
}

// vr_stealth_test4.qc:717
void VR_STT4_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT4_Frame);
	float t2 = F (80712); // (read before written on a path: the VM's slot)
	float t, ternary_77506, saw, heard, want, k, a, k_77532, gave, aheadWay, gave2, t0;
	int p, m, ternary, ternary_77507, ternary_77508, name, ternary_77513, ternary_77514, ternary_77515, ternary_77516,
	    ternary_77517, os, c, ternary_77528;
	glm::vec3 mid, want_77522, v, side, w, ternary_77536, ternary_77539, ternary_77542, v0, v1;
	// entity p = stt2_p;
	p = G->stt2_p.ofs ();
	// float t = time - stt2_t0;
	t = G->time - G->stt2_t0;
	// entity m = stt2_m1;
	m = G->stt2_m1.ofs ();
	// if(stt2_step == 120)
	if (G->stt2_step == 120.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// stt2_dir = VR_STT4_ClearAxis(p.origin, 320);
			G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
			// if(stt2_dir == '0 0 0')
			if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// VR_STT2_Report("seethrough_wall", FALSE, "no room");
				qc::VR_STT2_Report (qstr::seethrough_wall, G->cVR_OffHand, qstr::no_room);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// cvar_set("vr_stealth_share_near", "0");
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			// cvar_set("vr_stealth_share_view", "0");
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			// cvar_set("vr_stealth_light_force", "128");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			// cvar_set("vr_stealth_seethrough", "1");
			bi::cvar_set (qstr::vr_stealth_seethrough, qstr::n1);
			// stt2_m1 = VR_STT2_Spawn(p.origin + stt2_dir * 300 + '0 0 8', vectoyaw(-stt2_dir), 0);
			v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
			// stt4_wall = spawn();
			G->stt4_wall = Ent (bi::spawn ().ofs ());
			// stt4_wall.classname = "stealthtest_wall";
			G->stt4_wall.set (&qfields::classname, qstr::stealthtest_wall);
			// stt4_wall.solid = SOLID_BSP;
			G->stt4_wall.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// stt4_wall.movetype = MOVETYPE_PUSH;
			G->stt4_wall.set (&qfields::movetype, G->AID_PLASMA_);
			// setmodel(stt4_wall, stt2_dir_y != 0 ? "*29" : "*10");
			if (G->stt2_dir.y != 0.0f)
			{
				ternary = qstr::n29.id ();
			}
			else
			{
				ternary = qstr::n10.id ();
			}
			bi::setmodel (G->stt4_wall, Str (ternary));
			// stt4_alpha = 0;
			G->stt4_alpha = 0.0f;
			// stt2_v = 0;
			G->stt2_v = 0.0f;
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage >= 1 && stt2_stage <= 5)
		if ((G->stt2_stage >= 1.0f) && (G->stt2_stage <= 5.0f))
		{
			// if(t < 0.1)
			if (t < 0.100000001f)
			{
				// vector mid = (p.origin + p.view_ofs + m.origin + m.view_ofs) * 0.5;
				v0 = E (p)->origin + E (p)->view_ofs;
				v0 = v0 + E (m)->origin;
				mid = (v0 + E (m)->view_ofs) * 0.5f;
				// setorigin(stt4_wall, mid - (stt4_wall.mins + stt4_wall.maxs) * 0.5);
				bi::setorigin (G->stt4_wall, mid - ((E (G->stt4_wall)->mins + E (G->stt4_wall)->maxs) * 0.5f));
				// stt4_wall.alpha = (stt2_stage == 2 || stt2_stage == 3) ? 0.5 : 0;
				if ((G->stt2_stage == 2.0f) || (G->stt2_stage == 3.0f))
				{
					ternary_77506 = 0.5f;
				}
				else
				{
					ternary_77506 = 0.0f;
				}
				G->stt4_wall.set (&qfields::alpha, ternary_77506);
				// cvar_set("vr_stealth_seethrough", stt2_stage == 3 ? "0" : "1");
				if (G->stt2_stage == 3.0f)
				{
					ternary_77507 = qstr::n0.id ();
				}
				else
				{
					ternary_77507 = qstr::n1.id ();
				}
				bi::cvar_set (qstr::vr_stealth_seethrough, Str (ternary_77507));
				// cvar_set("vr_stealth_test_fence", stt2_stage == 4 ? "tech0 key01" : "");
				if (G->stt2_stage == 4.0f)
				{
					ternary_77508 = qstr::tech0_key01.id ();
				}
				else
				{
					ternary_77508 = qstr::empty.id ();
				}
				bi::cvar_set (qstr::vr_stealth_test_fence, Str (ternary_77508));
				// VR_STT2_Calm(m, m.angles_y);
				qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
				// stt2_w = 0;
				G->stt2_w = 0.0f;
				// return;
				return;
			}
			// if(t >= 0.5 && !stt2_w)
			if ((t >= 0.5f) && (!G->stt2_w))
			{
				// stt2_w = 1;
				G->stt2_w = 1.0f;
				// stt2_x = m.stl_heard;
				G->stt2_x = E (m)->stl_heard;
				// VR_Stealth_Noise(p.origin, vlen(m.origin + m.view_ofs - p.origin) * 1.15, world, STL_N_PROP);
				v0 = E (m)->origin + E (m)->view_ofs;
				t0 = qbi::vlen (v0 - E (p)->origin) * 1.14999998f;
				qc::VR_Stealth_Noise (E (p)->origin, t0, G->world, G->VR_ATT_DAGGER_);
			}
			// if(t < 3)
			if (t < 3.0f)
			{
				// return;
				return;
			}
			// float saw = VR_STT4_Saw(m);
			saw = qc::VR_STT4_Saw (Ent (m));
			// float heard = m.stl_heard > stt2_x;
			heard = E (m)->stl_heard > G->stt2_x;
			// float want = stt2_stage == 2 || stt2_stage == 4;
			want = (G->stt2_stage == 2.0f) || (G->stt2_stage == 4.0f);
			// string name = stt2_stage == 1 ? "seethrough_opaque" : (stt2_stage == 2 ? "seethrough_alpha" :
			if (G->stt2_stage == 1.0f)
			{
				ternary_77513 = qstr::seethrough_opaque.id ();
			}
			else
			{
				if (G->stt2_stage == 2.0f)
				{
					ternary_77514 = qstr::seethrough_alpha.id ();
					// (stt2_stage == 3 ? "seethrough_off" : (stt2_stage == 4 ? "seethrough_fence" : "seethrough_nofence")));
				}
				else
				{
					if (G->stt2_stage == 3.0f)
					{
						ternary_77515 = qstr::seethrough_off.id ();
					}
					else
					{
						if (G->stt2_stage == 4.0f)
						{
							ternary_77516 = qstr::seethrough_fence.id ();
						}
						else
						{
							ternary_77516 = qstr::seethrough_nofence.id ();
						}
						ternary_77515 = ternary_77516;
					}
					ternary_77514 = ternary_77515;
				}
				ternary_77513 = ternary_77514;
			}
			name = ternary_77513;
			// VR_STT2_Report(name, saw == want && heard == want, sprintf("meter %.2f state %g hostile %g heard %g (want %g)",
			t0 = (saw == want) && (heard == want);
			// m.stl_meter, m.stl_state, m.enemy != world, heard, want));
			bi::sprintf (qstr::meter_2f_state_g_hostile_g,
			             E (m)->stl_meter,
			             E (m)->stl_state,
			             float (E (m)->enemy != G->world),
			             heard,
			             want);
			qc::VR_STT2_Report (Str (name), t0, Str (QI (F (OFS_RETURN))));
			// VR_STT2_Stage(stt2_stage + 1);
			qc::VR_STT2_Stage (G->stt2_stage + 1.0f);
			// return;
			return;
		}
		// bprint("stealthtest: seethrough done\n");
		bi::bprint (qstr::stealthtest_seethrough_done_nl);
		// VR_STT4_End();
		qc::VR_STT4_End ();
		// return;
		return;
	}
	// if(stt2_step == 124)
	if (G->stt2_step == 124.0f)
	{
		// if(stt2_stage == 0 || stt2_stage == 2)
		if ((G->stt2_stage == 0.0f) || (G->stt2_stage == 2.0f))
		{
			// cvar_set("vr_stealth_light_force", "128");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			// cvar_set("vr_ai_props", stt2_stage == 0 ? "1" : "0");
			if (G->stt2_stage == 0.0f)
			{
				ternary_77517 = qstr::n1.id ();
			}
			else
			{
				ternary_77517 = qstr::n0.id ();
			}
			bi::cvar_set (qstr::vr_ai_props, Str (ternary_77517));
			// VR_STT2_RemoveAll();
			qc::VR_STT2_RemoveAll ();
			// setorigin(p, '-1030 530 24');
			bi::setorigin (Ent (p), glm::vec3 (-1030.0f, 530.0f, 24.0f));
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// stt2_phome = p.origin;
			G->stt2_phome = E (p)->origin;
			// VR_STT4_Crates();
			qc::VR_STT4_Crates ();
			// for(float k = -2; k <= 2; k++)
			k = -2.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k <= 2.0f))
					break;
				// entity os = self;
				os = G->self.ofs ();
				// entity c = spawn();
				c = bi::spawn ().ofs ();
				// c.origin = '-1290 530 40' + '0 44 0' * k;
				Ent (c).set (&qfields::origin, glm::vec3 (-1290.0f, 530.0f, 40.0f) + (glm::vec3 (0.0f, 44.0f, 0.0f) * k));
				// c.spawnflags = 1;
				Ent (c).set (&qfields::spawnflags, 1.0f);
				// c.classname = "stealthtest_crate";
				Ent (c).set (&qfields::classname, qstr::stealthtest_crate);
				// self = c;
				G->self = Ent (c);
				// vr_crate();
				qc::vr_crate ();
				// self = os;
				G->self = Ent (os);
				// }
				k = k + 1.0f;
			}
			// stt2_m1 = VR_STT2_Spawn('-1540 530 32', 0, 5);
			G->stt2_m1 = qc::VR_STT2_Spawn (glm::vec3 (-1540.0f, 530.0f, 32.0f), 0.0f, 5.0f);
			// if(!stt2_m1)
			if (!G->stt2_m1)
			{
				// VR_STT2_Report("props", FALSE, "no knight");
				qc::VR_STT2_Report (qstr::props, G->cVR_OffHand, qstr::no_knight);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// stt2_m1.health = 5000;
			G->stt2_m1.set (&qfields::health, 5000.0f);
			// stt2_v = 99999;
			G->stt2_v = 99999.0f;
			// VR_STT2_Stage(stt2_stage + 1);
			qc::VR_STT2_Stage (G->stt2_stage + 1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1 || stt2_stage == 3)
		if ((G->stt2_stage == 1.0f) || (G->stt2_stage == 3.0f))
		{
			// if(t < 0.1)
			if (t < 0.100000001f)
			{
				// VR_Stealth_Spot(m, p);
				qc::VR_Stealth_Spot (Ent (m), Ent (p));
				// return;
				return;
			}
			// stt2_v = min(stt2_v, vlen(m.origin - p.origin));
			G->stt2_v = qbi::min_ (G->stt2_v, qbi::vlen (E (m)->origin - E (p)->origin));
			// if(stt2_v > 80 && t < 15)
			if ((G->stt2_v > 80.0f) && (t < 15.0f))
			{
				// return;
				return;
			}
			// if(stt2_stage == 1)
			if (G->stt2_stage == 1.0f)
			{
				// VR_STT2_Report("props_round", stt2_v <= 80 && t < 6, sprintf("vr_ai_props 1: the knight came within %.0f units in %.1f s",
				t0 = (G->stt2_v <= 80.0f) && (t < 6.0f);
				// stt2_v, t));
				bi::sprintf (qstr::vr_ai_props_1_the_knight, G->stt2_v, t);
				qc::VR_STT2_Report (qstr::props_round, t0, Str (QI (F (OFS_RETURN))));
				// else
				// stt2_v, t));
			}
			else
			{
				bi::bprint (bi::sprintf (qstr::stealthtest_props_quake_vr_ai_props, G->stt2_v, t));
				// VR_STT2_Stage(stt2_stage + 1);
			}
			qc::VR_STT2_Stage (G->stt2_stage + 1.0f);
			// if(stt2_stage == 4)
			if (G->stt2_stage == 4.0f)
			{
				// bprint("stealthtest: props done\n");
				bi::bprint (qstr::stealthtest_props_done_nl);
				// cvar_set("vr_ai_props", "1");
				bi::cvar_set (qstr::vr_ai_props, qstr::n1);
				// VR_STT4_Crates();
				qc::VR_STT4_Crates ();
				// VR_STT4_End();
				qc::VR_STT4_End ();
			}
			// return;
			return;
		}
		// VR_STT4_End();
		qc::VR_STT4_End ();
		// return;
		return;
	}
	// if(stt2_step == 123)
	if (G->stt2_step == 123.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// stt2_dir = VR_STT4_ClearAxis(p.origin, 320);
			G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
			// if(stt2_dir == '0 0 0')
			if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// VR_STT2_Report("dog_steps", FALSE, "no room");
				qc::VR_STT2_Report (qstr::dog_steps, G->cVR_OffHand, qstr::no_room);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// cvar_set("vr_stealth_light_force", "128");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			// stt2_m1 = VR_STT2_Spawn(p.origin + stt2_dir * 300 + '0 0 8', vectoyaw(-stt2_dir), 7);
			v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 7.0f);
			// if(!stt2_m1)
			if (!G->stt2_m1)
			{
				// VR_STT2_Report("dog_steps", FALSE, "no dog");
				qc::VR_STT2_Report (qstr::dog_steps, G->cVR_OffHand, qstr::no_dog);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// stt2_m1.health = 5000; // (his blows don't land: he only runs)
			G->stt2_m1.set (&qfields::health, 5000.0f);
			// VR_Stealth_Spot(stt2_m1, p);
			qc::VR_Stealth_Spot (G->stt2_m1, Ent (p));
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1)
		if (G->stt2_stage == 1.0f)
		{
			// if(t < 30)
			if (t < 30.0f)
			{
				// float a = t * 200;
				a = t * 200.0f;
				// vector want = stt2_phome + '1 0 0' * (140 * cos(a * (3.14159 / 180))) + '0 1 0' * (140 * sin(a * (3.14159 / 180)));
				t0 = 140.0f * qbi::cos (a * 0.0174532793f);
				v0 = G->stt2_phome + (glm::vec3 (1.0f, 0.0f, 0.0f) * t0);
				t0 = 140.0f * qbi::sin (a * 0.0174532793f);
				want_77522 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
				// vector v = '-1 0 0' * sin(a * (3.14159 / 180)) + '0 1 0' * cos(a * (3.14159 / 180));
				v0 = glm::vec3 (-1.0f, 0.0f, 0.0f) * qbi::sin (a * 0.0174532793f);
				v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cos (a * 0.0174532793f);
				v = v0 + v1;
				// v = v * 250 + (want - p.origin) * 4;
				v = (v * 250.0f) + ((want_77522 - E (p)->origin) * 4.0f);
				// v_z = p.velocity_z;
				v.z = E (p)->velocity.z;
				// p.velocity = v;
				Ent (p).set (&qfields::velocity, v);
				// return;
				return;
			}
			// bprint(sprintf("stealthtest: dog_steps the dog %s, %.0f units off\n", stt2_m1.health > 0 ? "alive" : "dead",
			if (E (G->stt2_m1)->health > 0.0f)
			{
				ternary_77528 = qstr::alive.id ();
			}
			else
			{
				ternary_77528 = qstr::dead.id ();
				// vlen(stt2_m1.origin - p.origin)));
			}
			F (OFS_RETURN) = qbi::vlen (E (G->stt2_m1)->origin - E (p)->origin);
			bi::bprint (bi::sprintf (qstr::stealthtest_dog_steps_the_dog_s, ternary_77528, F (OFS_RETURN)));
			// bprint("stealthtest: dogs done\n");
			bi::bprint (qstr::stealthtest_dogs_done_nl);
			// VR_STT4_End();
			qc::VR_STT4_End ();
			// return;
			return;
		}
		// VR_STT4_End();
		qc::VR_STT4_End ();
		// return;
		return;
	}
	// if(stt2_step == 125)
	if (G->stt2_step == 125.0f)
	{
		// VR_STT4_TrailNav(p, m, t);
		qc::VR_STT4_TrailNav (Ent (p), Ent (m), t);
		// return;
		return;
	}
	// if(stt2_step == 126)
	if (G->stt2_step == 126.0f)
	{
		// VR_STT4_Corner(p, m, t);
		qc::VR_STT4_Corner (Ent (p), Ent (m), t);
		// return;
		return;
	}
	// if(stt2_step == 127)
	if (G->stt2_step == 127.0f)
	{
		// VR_STT4_Noises(p, m, t);
		qc::VR_STT4_Noises (Ent (p), Ent (m), t);
		// return;
		return;
	}
	// if(stt2_step == 122)
	if (G->stt2_step == 122.0f)
	{
		// if(stt2_stage == 0)
		if (G->stt2_stage == 0.0f)
		{
			// stt2_dir = VR_STT4_ClearAxis(p.origin, 320);
			G->stt2_dir = qc::VR_STT4_ClearAxis (E (p)->origin, 320.0f);
			// if(stt2_dir == '0 0 0')
			if (qveq (G->stt2_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// VR_STT2_Report("hunt", FALSE, "no room");
				qc::VR_STT2_Report (qstr::hunt, G->cVR_OffHand, qstr::no_room);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// cvar_set("vr_stealth_share_near", "0");
			bi::cvar_set (qstr::vr_stealth_share_near, qstr::n0);
			// cvar_set("vr_stealth_share_view", "0");
			bi::cvar_set (qstr::vr_stealth_share_view, qstr::n0);
			// cvar_set("vr_stealth_light_force", "128");
			bi::cvar_set (qstr::vr_stealth_light_force, qstr::n128);
			// cvar_set("vr_stealth_lose_time", "8");
			bi::cvar_set (qstr::vr_stealth_lose_time, qstr::n8);
			// cvar_set("vr_stealth_lose_far", "0");
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n0);
			// cvar_set("vr_stealth_chase_trail", "1");
			bi::cvar_set (qstr::vr_stealth_chase_trail, qstr::n1);
			// cvar_set("vr_stealth_chase_predict", "1.5");
			bi::cvar_set (qstr::vr_stealth_chase_predict, qstr::n1_5);
			// stt2_m1 = VR_STT2_Spawn(p.origin + stt2_dir * 300 + '0 0 8', vectoyaw(-stt2_dir), 0);
			v0 = (E (p)->origin + (G->stt2_dir * 300.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
			G->stt2_m1 = qc::VR_STT2_Spawn (v0, bi::vectoyaw (glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir), 0.0f);
			// vector side = '-1 0 0' * stt2_dir_y + '0 1 0' * stt2_dir_x;
			side = (glm::vec3 (-1.0f, 0.0f, 0.0f) * G->stt2_dir.y) + (glm::vec3 (0.0f, 1.0f, 0.0f) * G->stt2_dir.x);
			// stt4_side = '0 0 0';
			G->stt4_side = glm::vec3 (0.0f, 0.0f, 0.0f);
			// for(float k = 0; k < 4 && stt4_side == '0 0 0'; k++)
			k_77532 = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((k_77532 < 4.0f) && qveq (G->stt4_side, glm::vec3 (0.0f, 0.0f, 0.0f))))
					break;
				// vector w = k == 0 ? side : (k == 1 ? -side : (k == 2 ? -stt2_dir : stt2_dir));
				if (k_77532 == 0.0f)
				{
					ternary_77536 = side;
				}
				else
				{
					if (k_77532 == 1.0f)
					{
						ternary_77539 = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
					}
					else
					{
						if (k_77532 == 2.0f)
						{
							ternary_77542 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->stt2_dir;
						}
						else
						{
							ternary_77542 = G->stt2_dir;
						}
						ternary_77539 = ternary_77542;
					}
					ternary_77536 = ternary_77539;
				}
				w = ternary_77536;
				// tracebox(p.origin, '-16 -16 -16', '16 16 32', p.origin + w * 200, TRUE, p);
				bi::tracebox (E (p)->origin,
				              glm::vec3 (-16.0f, -16.0f, -16.0f),
				              glm::vec3 (16.0f, 16.0f, 32.0f),
				              E (p)->origin + (w * 200.0f),
				              G->TRUE_,
				              Ent (p));
				// if(trace_fraction >= 1)
				if (G->trace_fraction >= 1.0f)
				{
					// stt4_side = w;
					G->stt4_side = w;
				}
				// }
				k_77532 = k_77532 + 1.0f;
			}
			// if(stt4_side == '0 0 0')
			if (qveq (G->stt4_side, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// VR_STT2_Report("hunt", FALSE, "no room to dart");
				qc::VR_STT2_Report (qstr::hunt, G->cVR_OffHand, qstr::no_room_to_dart);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// VR_STT2_Stage(1);
			qc::VR_STT2_Stage (1.0f);
			// return;
			return;
		}
		// if(stt2_stage == 1)
		if (G->stt2_stage == 1.0f)
		{
			// if(t < 0.1)
			if (t < 0.100000001f)
			{
				// VR_STT2_Calm(m, m.angles_y);
				qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
				// VR_Stealth_Spot(m, p);
				qc::VR_Stealth_Spot (Ent (m), Ent (p));
				// return;
				return;
			}
			// if(t < 1.4)
			if (t < 1.39999998f)
			{
				// if(t >= 1)
				if (t >= 1.0f)
				{
					// p.velocity = stt4_side * 300;
					Ent (p).set (&qfields::velocity, G->stt4_side * 300.0f);
				}
				// return;
				return;
			}
			// stt2_at = p.origin;
			G->stt2_at = E (p)->origin;
			// if(m.enemy != p || VR_STT4_Hide(p, 256) == '0 0 0')
			t0 = E (m)->enemy.ofs () != p;
			if (!QI (t0))
			{
				t2 = qveq (qc::VR_STT4_Hide (Ent (p), 256.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			if (t0 || t2)
			{
				// VR_STT2_Report("hunt", FALSE, sprintf("not hunting him (enemy %s) or no place out of sight", m.enemy.classname));
				bi::sprintf (qstr::not_hunting_him_enemy_s_or, E (E (m)->enemy)->classname.bits ());
				qc::VR_STT2_Report (qstr::hunt, G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// stt4_hid = time;
			G->stt4_hid = G->time;
			// stt4_trail = 0;
			G->stt4_trail = 0.0f;
			// stt4_near = 99999;
			G->stt4_near = 99999.0f;
			// stt4_ahead = '0 0 0';
			G->stt4_ahead = glm::vec3 (0.0f, 0.0f, 0.0f);
			// VR_STT2_Stage(2);
			qc::VR_STT2_Stage (2.0f);
			// return;
			return;
		}
		// if(stt2_stage == 2)
		if (G->stt2_stage == 2.0f)
		{
			// if(m.enemy == p)
			if (E (m)->enemy.ofs () == p)
			{
				// if(m.stl_trail > stt4_trail)
				if (E (m)->stl_trail > G->stt4_trail)
				{
					// stt4_trail = m.stl_trail;
					G->stt4_trail = E (m)->stl_trail;
					// if(stt4_trail == 2)
					if (G->stt4_trail == 2.0f)
					{
						// stt4_ahead = m.stl_marker.origin;
						G->stt4_ahead = E (E (m)->stl_marker)->origin;
					}
					// stt4_near = min(stt4_near, vlen((m.origin - m.stl_lost_at) - '0 0 1' * (m.origin_z - m.stl_lost_at_z)));
				}
				v0 = E (m)->origin - E (m)->stl_lost_at;
				G->stt4_near = qbi::min_ (G->stt4_near,
				                          qbi::vlen (v0 - (glm::vec3 (0.0f, 0.0f, 1.0f) *
				                                           (E (m)->origin.z - E (m)->stl_lost_at.z))));
				// if(t < 20)
				if (t < 20.0f)
				{
					// return;
					return;
				}
				// float gave = time - m.stl_lost_time;
			}
			gave = G->time - E (m)->stl_lost_time;
			// float aheadWay = (stt4_ahead - m.stl_lost_at) * stt4_side;
			aheadWay = qdot (G->stt4_ahead - E (m)->stl_lost_at, G->stt4_side);
			// VR_STT2_Report("hunt_trail", stt4_near < 64 && stt4_trail >= 2 && aheadWay > 150,
			t0 = (G->stt4_near < 64.0f) && (G->stt4_trail >= 2.0f);
			t0 = t0 && (aheadWay > 150.0f);
			// stt4_near, stt4_trail, aheadWay));
			bi::sprintf (qstr::came_within_0f_of_where_it_2, G->stt4_near, G->stt4_trail, aheadWay);
			qc::VR_STT2_Report (qstr::hunt_trail, t0, Str (QI (F (OFS_RETURN))));
			// VR_STT2_Report("hunt_gives_up", m.enemy == world && gave > 7.6 && gave < 8.6 && m.stl_state == STL_ALERT,
			t0 = (E (m)->enemy == G->world) && (gave > 7.5999999f);
			t2 = gave < 8.60000038f;
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = E (m)->stl_state == G->TRUE_;
			}
			t0 = t0 && t2;
			// sprintf("gave up %.2f s after it last saw him (8), state %g", gave, m.stl_state));
			bi::sprintf (qstr::gave_up_2f_s_after_it_2, gave, E (m)->stl_state);
			qc::VR_STT2_Report (qstr::hunt_gives_up, t0, Str (QI (F (OFS_RETURN))));
			// VR_STT4_Unhide(p);
			qc::VR_STT4_Unhide (Ent (p));
			// cvar_set("vr_stealth_lose_far", "600");
			bi::cvar_set (qstr::vr_stealth_lose_far, qstr::n600);
			// VR_STT2_Stage(3);
			qc::VR_STT2_Stage (3.0f);
			// return;
			return;
		}
		// if(stt2_stage == 3)
		if (G->stt2_stage == 3.0f)
		{
			// if(t < 0.1)
			if (t < 0.100000001f)
			{
				// VR_STT2_Calm(m, m.angles_y);
				qc::VR_STT2_Calm (Ent (m), E (m)->angles.y);
				// VR_Stealth_Spot(m, p);
				qc::VR_Stealth_Spot (Ent (m), Ent (p));
				// return;
				return;
			}
			// if(t < 1)
			if (t < 1.0f)
			{
				// return;
				return;
			}
			// if(m.enemy != p || VR_STT4_Hide(p, 900) == '0 0 0')
			t0 = E (m)->enemy.ofs () != p;
			if (!QI (t0))
			{
				t2 = qveq (qc::VR_STT4_Hide (Ent (p), 900.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			if (t0 || t2)
			{
				// VR_STT2_Report("hunt_far", FALSE, "not hunting him or no place far out of sight");
				qc::VR_STT2_Report (qstr::hunt_far, G->cVR_OffHand, qstr::not_hunting_him_or_no_place);
				// VR_STT4_End();
				qc::VR_STT4_End ();
				// return;
				return;
			}
			// VR_STT2_Stage(4);
			qc::VR_STT2_Stage (4.0f);
			// return;
			return;
		}
		// if(stt2_stage == 4)
		if (G->stt2_stage == 4.0f)
		{
			// if(m.enemy == p && t < 10)
			if ((E (m)->enemy.ofs () == p) && (t < 10.0f))
			{
				// return;
				return;
			}
			// float gave2 = time - m.stl_lost_time;
			gave2 = G->time - E (m)->stl_lost_time;
			// VR_STT2_Report("hunt_far", m.enemy == world && gave2 > 1.6 && gave2 < 2.6,
			t0 = (E (m)->enemy == G->world) && (gave2 > 1.60000002f);
			t0 = t0 && (gave2 < 2.5999999f);
			// sprintf("him %.0f units off: gave up %.2f s after it last saw him (2)", vlen(p.origin - m.origin), gave2));
			F (OFS_RETURN) = qbi::vlen (E (p)->origin - E (m)->origin);
			bi::sprintf (qstr::him_0f_units_off_gave_up, F (OFS_RETURN), gave2);
			qc::VR_STT2_Report (qstr::hunt_far, t0, Str (QI (F (OFS_RETURN))));
			// bprint("stealthtest: hunt done\n");
			bi::bprint (qstr::stealthtest_hunt_done_nl);
			// VR_STT4_End();
			qc::VR_STT4_End ();
			// return;
			return;
		}
		// VR_STT4_End();
		qc::VR_STT4_End ();
		// return;
		return;
	}
	// VR_STT4_End();
	qc::VR_STT4_End ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT4_Hide ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT4_Hide (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_STT4_Crates ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_Crates ();
	QCPP_DONEG ();
}
void VR_STT4_Unhide ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_Unhide (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_STT4_ClearAxis ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT4_ClearAxis (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_STT4_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_End ();
	QCPP_DONEG ();
}
void VR_STT4_Saw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT4_Saw (Ent (I (OFS_PARM0)));
}
void VR_STT4_Hidden ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT4_Hidden (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_STT4_Beyond ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT4_Beyond (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_STT4_TrailNav ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_TrailNav (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_STT4_Floor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT4_Floor (QV (OFS_PARM0), F (OFS_PARM1));
}
void VR_STT4_Seed ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT4_Seed (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_STT4_CornerFind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT4_CornerFind ();
}
void VR_STT4_CornerScene ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT4_CornerScene (Str (I (OFS_PARM0)));
}
void VR_STT4_CornerReady ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT4_CornerReady (Str (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_STT4_Corner ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_Corner (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_STT4_NoiseTrial ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_NoiseTrial (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_STT4_Noises ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_Noises (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_STT4_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT4_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
