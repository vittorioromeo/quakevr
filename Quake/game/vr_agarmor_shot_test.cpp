// vr_agarmor_shot_test.cpp -- the game code of QuakeC's vr_agarmor_shot_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr_agarmor.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/vr_agarmor_shot_test.h"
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
constexpr int VR_ARS_NoPain = 4424;
constexpr int VR_ARS_Body = 4425;
constexpr int VR_ARS_Still = 4426;
constexpr int VR_ARS_Pool = 4427;
constexpr int VR_ARS_Meets = 4428;
constexpr int VR_ARS_Line = 4429;
constexpr int VR_ARS_WeaponName = 4430;
constexpr int VR_ARS_Fire = 4432;
constexpr int VR_ARS_End = 4433;
constexpr int VR_ARS_PartsVel = 4434;
constexpr int VR_ARS_Frame = 4435;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_clear_line_to_most_plates {60466}; // "a clear line to most plates' faces (%g of 40 without)"
constexpr game::StrImm a_plate_in_the_fist_has {60474}; // "a plate in the fist has a prop's blow (Melee Damage x %g,..."
constexpr game::StrImm a_plate_s_debris_made {60473}; // "a plate's debris made"
constexpr game::StrImm agarmor_shot_test {60462}; // "agarmor shot test"
constexpr game::StrImm agarmor_shot_test_asked_now_g {60458}; // "agarmor shot test:   asked now %g, from the face %g; the ..."
constexpr game::StrImm agarmor_shot_test_fail_kind_g {60454}; // "agarmor shot test: FAIL kind %g piece %g %s: the body too..."
constexpr game::StrImm agarmor_shot_test_g_projectiles_missed {
    60465}; // "agarmor shot test: %g projectiles missed the body; %.1f s..."
constexpr game::StrImm agarmor_shot_test_g_shots_g {60464}; // "agarmor shot test: %g shots, %g let damage through; %g pl..."
constexpr game::StrImm agarmor_shot_test_its_face_moved {60459}; // "agarmor shot test:   its face moved %v by its hit's frame..."
constexpr game::StrImm agarmor_shot_test_kind_g_piece {60453}; // "agarmor shot test: kind %g piece %g %s: missed the body (..."
constexpr game::StrImm agarmor_shot_test_kind_g_piece_2 {60461}; // "agarmor shot test: kind %g piece %g: no clear line to its..."
constexpr game::StrImm agarmor_shot_test_kind_g_piece_3 {60463}; // "agarmor shot test: kind %g piece %g %s: never landed (giv..."
constexpr game::StrImm agarmor_shot_test_kind_g_s {60460}; // "agarmor shot test: kind %g (%s) at %.1f s\n"
constexpr game::StrImm agarmor_shot_test_the_parts_gain {60471}; // "agarmor shot test: the parts' gain: bare %.1f u/s, armour..."
constexpr game::StrImm elsewhere {60456}; // "elsewhere"
constexpr game::StrImm its_normal_v_met_s_1f {60451}; // "its normal %v met %s %.1f from it"
constexpr game::StrImm killed_health_g {60468}; // "killed (health %g)"
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm melee_dmg {54355}; // "melee_dmg"
constexpr game::StrImm most_projectiles_met_the_body_g {60467}; // "most projectiles met the body (%g missed)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm on_it {58507}; // "on it"
constexpr game::StrImm pellet {60452}; // "pellet"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm revolver {58166}; // "revolver"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm s_projectile_met_s_at_v {60457}; // "%s projectile met %s at %v, %.1f along the line, its flig..."
constexpr game::StrImm s_shot_asked_g_its_piece {60455}; // "%s shot asked %g, its piece %g, %s at %v;"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm shot_g_the_push_s_scale {60470}; // "shot %g: the push's scale %g (%g)"
constexpr game::StrImm the_armoured_thigh_s_plate_took {60472}; // "the armoured thigh's plate took the slug"
constexpr game::StrImm the_thrown_plate_hurt_the_grunt {60475}; // "the thrown plate hurt the grunt (%g, else timed out)"
constexpr game::StrImm timed_out_the_ragdoll_at_rest {60469}; // "timed out: the ragdoll at rest (shot %g)"
constexpr game::StrImm vr_agarmor_debris_time {51188}; // "vr_agarmor_debris_time"
constexpr game::StrImm vr_agarmor_rule {51196}; // "vr_agarmor_rule"
constexpr game::StrImm vr_ar_debris {57979}; // "vr_ar_debris"
constexpr game::StrImm vr_hit_react {52433}; // "vr_hit_react"
constexpr game::StrImm vr_ragdoll_active {52843}; // "vr_ragdoll_active"
constexpr game::StrImm vr_shot_push {53089}; // "vr_shot_push"
constexpr game::StrImm vr_shot_push_speed {53093}; // "vr_shot_push_speed"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_agarmor_shot_test.qc:44
void VR_ARS_NoPain (Ent, float)
{
	const FnFrame frame (fnum::VR_ARS_NoPain);
	// void(entity attacker, float damage) VR_ARS_NoPain = {};
}

// vr_agarmor_shot_test.qc:47
Ent VR_ARS_Body (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Body);
	int ternary, ternary_77501, ternary_77502;
	// return i == 0 ? vr_ars_e0 : i == 1 ? vr_ars_e1 : i == 2 ? vr_ars_e2 : vr_ars_e3;
	if (i == 0.0f)
	{
		ternary = G->vr_ars_e0.ofs ();
		return Ent (ternary);
	}
	if (i == 1.0f)
	{
		ternary_77501 = G->vr_ars_e1.ofs ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = G->vr_ars_e2.ofs ();
		}
		else
		{
			ternary_77502 = G->vr_ars_e3.ofs ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Ent (ternary);
}

// vr_agarmor_shot_test.qc:53
void VR_ARS_Still (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Still);
	// e.think = SUB_Null;
	e.set (&qfields::think, game::Fn (fnum::SUB_Null));
	// e.nextthink = 0;
	e.set (&qfields::nextthink, 0.0f);
	// e.th_pain = VR_ARS_NoPain;
	e.set (&qfields::th_pain, game::Fn (fnum::VR_ARS_NoPain));
	// e.health = 1000;
	e.set (&qfields::health, 1000.0f);
	// e.takedamage = DAMAGE_AIM;
	e.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// e.flags = e.flags | FL_MONSTER;
	e.set (&qfields::flags, (float)((int)E (e)->flags | (int)qk::FL_MONSTER));
	// };
}

// vr_agarmor_shot_test.qc:65
float VR_ARS_Pool (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Pool);
	// float i, s = 0;
	float s = 0.0f;
	// for(i = 0; i < VR_AR_PIECES; i++)
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		// s = s + e.vr_ar_hp[i];
		float t0 = QCPP_LOADF (e, game::at (G->vr_ar_hp, i));
		s = s + t0;
		// }
		i = i + 1.0f;
	}
	// return s;
	return s;
}

// vr_agarmor_shot_test.qc:84
float VR_ARS_Meets (Ent e, float i, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Meets);
	glm::vec3 ternary, v0;
	// vector su = fabs(dir_z) < 0.9 ? normalize([dir_y, -dir_x, 0]) : normalize([0, dir_z, -dir_y]);
	if (qbi::fabs (dir.z) < 0.899999976f)
	{
		v0.x = dir.y;
		v0.y = 0.0f - dir.x;
		v0.z = 0.0f;
		v0 = qbi::normalize (v0);
		ternary = v0;
	}
	else
	{
		v0.x = 0.0f;
		v0.y = dir.z;
		v0.z = 0.0f - dir.y;
		ternary = qbi::normalize (v0);
	}
	glm::vec3 su = ternary;
	// vector sw = [dir_y * su_z - dir_z * su_y, dir_z * su_x - dir_x * su_z, dir_x * su_y - dir_y * su_x];
	float t3 = (dir.y * su.z) - (dir.z * su.y);
	float t4 = (dir.z * su.x) - (dir.x * su.z);
	v0.x = t3;
	v0.y = t4;
	v0.z = (dir.x * su.y) - (dir.y * su.x);
	glm::vec3 sw = v0;
	// for(j = 0; j < 5; j++)
	float j = 0.0f;
	while (frame.turn () && (j < 5.0f))
	{
		// vector off = j == 0 ? '0 0 0' : j == 1 ? su * 0.5 : j == 2 ? su * -0.5 : j == 3 ? sw * 0.5 : sw * -0.5;
		glm::vec3 off = j == 0.0f
		                    ? glm::vec3 (0.0f, 0.0f, 0.0f)
		                    : (j == 1.0f ? su * 0.5f : (j == 2.0f ? su * -0.5f : (j == 3.0f ? sw * 0.5f : sw * -0.5f)));
		// if(ragdollbone(e, at + off, QVR_ARMOR_SHOT, dir) != i)
		if (bi::ragdollbone (e, at + off, qk::QVR_ARMOR_SHOT, dir) != i)
		{
			// return FALSE;
			return 0.0f;
		}
		// }
		j = j + 1.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_agarmor_shot_test.qc:105
glm::vec3 VR_ARS_Line (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Line);
	float t90;
	glm::vec3 ternary, out, ternary_77552, ternary_77555, v0;
	// vector nrm = limbpiece(e, i, 15);
	glm::vec3 nrm = bi::limbpiece (e, i, 15.0f);
	// makevectors([0, e.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (e)->angles.y);
	// entity pl = VR_Player();
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vector tu = fabs(nrm_z) < 0.9 ? normalize([nrm_y, -nrm_x, 0]) : normalize([0, nrm_z, -nrm_y]); // (nrm x up, nrm x x)
	if (qbi::fabs (nrm.z) < 0.899999976f)
	{
		v0.x = nrm.y;
		v0.y = 0.0f - nrm.x;
		v0.z = 0.0f;
		v0 = qbi::normalize (v0);
		ternary = v0;
	}
	else
	{
		v0.x = 0.0f;
		v0.y = nrm.z;
		v0.z = 0.0f - nrm.y;
		ternary = qbi::normalize (v0);
	}
	glm::vec3 tu = ternary;
	// vector tw = [nrm_y * tu_z - nrm_z * tu_y, nrm_z * tu_x - nrm_x * tu_z, nrm_x * tu_y - nrm_y * tu_x];
	float t0 = (nrm.y * tu.z) - (nrm.z * tu.y);
	float t8 = (nrm.z * tu.x) - (nrm.x * tu.z);
	v0.x = t0;
	v0.y = t8;
	v0.z = (nrm.x * tu.y) - (nrm.y * tu.x);
	glm::vec3 tw = v0;
	// vector mid = limbpiece(e, i, 14), lo = limbpiece(e, i, 12), hi = limbpiece(e, i, 13);
	glm::vec3 mid = bi::limbpiece (e, i, 14.0f);
	glm::vec3 lo = bi::limbpiece (e, i, 12.0f);
	glm::vec3 hi = bi::limbpiece (e, i, 13.0f);
	// for(k = 0; k < 115; k++)
	float k = 0.0f;
	while (frame.turn () && (k < 115.0f))
	{
		// float pt = floor(k / 23);
		float pt = qbi::floor (k / 23.0f);
		// vector at = pt == 0 ? mid : pt == 1 ? (mid + lo) * 0.5 : pt == 2 ? (mid + hi) * 0.5 : pt == 3 ? lo : hi;
		glm::vec3 at = pt == 0.0f
		                   ? mid
		                   : (pt == 1.0f ? (mid + lo) * 0.5f : (pt == 2.0f ? (mid + hi) * 0.5f : (pt == 3.0f ? lo : hi)));
		// vr_ars_lineat = at;
		G->vr_ars_lineat = at;
		// vector radial = at - e.origin;
		glm::vec3 radial = at - E (e)->origin;
		// radial_z = 0;
		radial.z = 0.0f;
		// radial = normalize(radial);
		radial = qbi::normalize (radial);
		// float kk = k - floor(k / 23) * 23;
		float kk = k - (qbi::floor (k / 23.0f) * 23.0f);
		// if(kk >= 1 && kk <= 16)
		if ((kk >= 1.0f) && (kk <= 16.0f))
		{
			// float az = (kk - 1) * 45 * 0.0174533, tilt = (kk <= 8 ? 25 : 40) * 0.0174533; // (radians)
			float az = ((kk - 1.0f) * 45.0f) * 0.0174532998f;
			float tilt = (kk <= 8.0f ? 25.0f : 40.0f) * 0.0174532998f;
			// out = nrm * cos(tilt) + (tu * cos(az) + tw * sin(az)) * sin(tilt);
			out = (nrm * qbi::cos (tilt)) + (((tu * qbi::cos (az)) + (tw * qbi::sin (az))) * qbi::sin (tilt));
			// else
			// float k2 = kk == 0 ? 0 : kk - 16;
		}
		else
		{
			float k2 = kk == 0.0f ? 0.0f : kk - 16.0f;
			// out = k2 == 0 ? nrm : k2 == 1 ? radial : k2 == 2 ? v_forward : k2 == 3 ? v_right : k2 == 4 ? -v_right : k2 == 5 ? '0 0 1' : -v_forward;
			if (k2 == 0.0f)
			{
				ternary_77552 = nrm;
			}
			else
			{
				if (k2 == 1.0f)
				{
					ternary_77555 = radial;
				}
				else
				{
					ternary_77555 = k2 == 2.0f
					                    ? G->v_forward
					                    : (k2 == 3.0f
					                           ? G->v_right
					                           : (k2 == 4.0f ? glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right
					                                         : (k2 == 5.0f ? glm::vec3 (0.0f, 0.0f, 1.0f)
					                                                       : glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward)));
				}
				ternary_77552 = ternary_77555;
			}
			out = ternary_77552;
			// if(out * nrm < 0.7)
		}
		if (qdot (out, nrm) < 0.699999988f)
		{
			// continue;
			// traceline(at + out * 56, at, TRUE, pl); // (nomonsters)
		}
		else
		{
			bi::traceline (at + (out * 56.0f), at, 1.0f, Ent (pl));
			// float wayClear = (!trace_startsolid && (trace_fraction == 1));
			float wayClear = (!G->trace_startsolid) && float (G->trace_fraction == 1.0f);
			// traceline(at + out * 56, at - out * 8, MOVE_HITMODEL, pl);
			bi::traceline (at + (out * 56.0f), at - (out * 8.0f), MOVE_HITMODEL, Ent (pl));
			// if(wayClear && (trace_ent == e) && (vlen(trace_endpos - at) < 3.5) && VR_ARS_Meets(e, i, at, -out))
			t0 = wayClear && (G->trace_ent == e) && (qbi::vlen (G->trace_endpos - at) < 3.5f);
			if (QI (t0))
			{
				t90 = qc::VR_ARS_Meets (e, i, at, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
			}
			if (t0 && t90)
			{
				// return out;
				return out;
			}
			// if(k == 0)
			if (k == 0.0f)
			{
				// vr_ars_why = sprintf("its normal %v met %s %.1f from it", nrm, trace_ent.classname, vlen(trace_endpos - at));
				G->vr_ars_why = game::Str (
				    bi::sprintf (qstr::its_normal_v_met_s_1f,
				                 nrm,
				                 E (G->trace_ent)->classname.bits (),
				                 qbi::vlen (G->trace_endpos - at))
				        .id ());
			}
			// }
		}
		k = k + 1.0f;
	}
	// vr_ars_lineat = limbpiece(e, i, 14);
	G->vr_ars_lineat = bi::limbpiece (e, i, 14.0f);
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// Test 11's line to plate `i` of a ragdoll `e`: VR_ARS_Line's, but met by the plate query alone (VR_ARS_Meets: the
// shots' own query, the line and four beside it) with no wall or floor on it. (A MOVE_HITMODEL trace passes a ragdoll
// by: VR_ARS_Line's every line to a lying grunt "met worldspawn".) Its face's middle along its normal, then that tilted
// 25 and 40 degrees eight ways round; vr_ars_lineat the point; '0 0 0' none.
glm::vec3 VR_ARS_RagLine (Ent e, float i, Ent pl)
{
	QCPP_VM ();
	const glm::vec3 nrm = bi::limbpiece (e, i, 15.0f);
	const glm::vec3 at = bi::limbpiece (e, i, 14.0f);
	G->vr_ars_lineat = at;
	if (qdot (nrm, nrm) < 0.5f)
	{
		return glm::vec3 (0.0f);
	}
	const glm::vec3 tu = qbi::fabs (nrm.z) < 0.9f ? qbi::normalize (glm::vec3 (nrm.y, -nrm.x, 0.0f))
	                                              : qbi::normalize (glm::vec3 (0.0f, nrm.z, -nrm.y));
	const glm::vec3 tw (nrm.y * tu.z - nrm.z * tu.y, nrm.z * tu.x - nrm.x * tu.z, nrm.x * tu.y - nrm.y * tu.x);
	for (int k = 0; k < 17; k++)
	{
		const float az = static_cast<float> (k - 1) * 45.0f * 0.0174533f;
		const float tilt = (k == 0 ? 0.0f : k <= 8 ? 25.0f : 40.0f) * 0.0174533f;
		const glm::vec3 out = nrm * qbi::cos (tilt) + (tu * qbi::cos (az) + tw * qbi::sin (az)) * qbi::sin (tilt);
		bi::traceline (at + (out * 56.0f), at, 1.0f, pl); // (nomonsters)
		if (!G->trace_startsolid && G->trace_fraction == 1.0f && qc::VR_ARS_Meets (e, i, at, -out) != 0.0f)
		{
			return out;
		}
	}
	return glm::vec3 (0.0f);
}

// vr_agarmor_shot_test.qc:160
Str VR_ARS_WeaponName (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_WeaponName);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return w == 0 ? "pellet" : w == 1 ? "revolver" : w == 2 ? "nail" : w == 3 ? "plasma" : "rocket";
	if (w == 0.0f)
	{
		ternary = qstr::pellet.id ();
		return Str (ternary);
	}
	if (w == 1.0f)
	{
		ternary_77501 = qstr::revolver.id ();
	}
	else
	{
		if (w == 2.0f)
		{
			ternary_77502 = qstr::nail.id ();
		}
		else
		{
			if (w == 3.0f)
			{
				ternary_77503 = qstr::plasma.id ();
			}
			else
			{
				ternary_77503 = qstr::rocket.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_agarmor_shot_test.qc:166
void VR_ARS_Judge ()
{
	QCPP_ENTERF (4431);
	// entity e = vr_ars_targ;
	int e = G->vr_ars_targ.ofs ();
	// float b = floor(vr_ars_n / 50), i = floor(vr_ars_n / 5) - b * 10, w = vr_ars_n - floor(vr_ars_n / 5) * 5;
	float b = qbi::floor (G->vr_ars_n / 50.0f);
	float i = qbi::floor (G->vr_ars_n / 5.0f) - (b * 10.0f);
	float w = G->vr_ars_n - (qbi::floor (G->vr_ars_n / 5.0f) * 5.0f);
	// float took = vr_ars_h0 - e.health;
	float took = G->vr_ars_h0 - E (e)->health;
	// float plates = vr_ars_hp0 - VR_ARS_Pool(e);
	float t90 = qc::VR_ARS_Pool (Ent (e));
	float plates = G->vr_ars_hp0 - t90;
	// float ok = (took <= 0) && ((plates > 0) || (e.vr_ar_mask != vr_ars_m0));
	float ok = took <= 0.0f && (plates > 0.0f || E (e)->vr_ar_mask != G->vr_ars_m0);
	// if(!ok && w >= 2 && vr_proj_target != e)
	if ((!ok) && (w >= 2.0f) && (G->vr_proj_target.ofs () != e))
	{
		// vr_ars_missed = vr_ars_missed + 1;
		G->vr_ars_missed = G->vr_ars_missed + 1.0f;
		// b, i, VR_ARS_WeaponName(w), vr_proj_target.classname, took, plates));
		int t91 = qc::VR_ARS_WeaponName (w).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_kind_g_piece, b, i, QF (t91), E (G->vr_proj_target)->classname.bits (), took, plates)
		        .bits ())));
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!ok)
	if (!QI (ok))
	{
		// vr_ars_fails = vr_ars_fails + 1;
		G->vr_ars_fails = G->vr_ars_fails + 1.0f;
		// VR_Test_Count(FALSE);
		qc::VR_Test_Count (0.0f);
		// b, i, VR_ARS_WeaponName(w), took, plates, vr_ars_m0, e.vr_ar_mask);
		I (OFS_RETURN) = qc::VR_ARS_WeaponName (w).id ();
		int head = bi::sprintf (qstr::agarmor_shot_test_fail_kind_g,
		                        b,
		                        i,
		                        F (OFS_RETURN),
		                        took,
		                        plates,
		                        G->vr_ars_m0,
		                        E (e)->vr_ar_mask)
		               .id ();
		// head = sprintf("%s shot asked %g, its piece %g, %s at %v;", head, vr_ar_shots - vr_ars_shots0, vr_ar_shot_piece,
		// (vr_ar_shot_ent == e) ? "on it" : "elsewhere", vr_ar_shot_at - vr_ars_at);
		head = bi::sprintf (qstr::s_shot_asked_g_its_piece,
		                    head,
		                    G->vr_ar_shots - G->vr_ars_shots0,
		                    G->vr_ar_shot_piece,
		                    G->vr_ar_shot_ent.ofs () == e ? qstr::on_it.id () : qstr::elsewhere.id (),
		                    G->vr_ar_shot_at - G->vr_ars_at)
		           .id ();
		// vr_proj_target.classname, vr_proj_at - vr_ars_at, (vr_proj_at - vr_ars_at) * vr_ars_dir, vr_ar_fly_from - vr_ars_at));
		float t0 = qdot (G->vr_proj_at - G->vr_ars_at, G->vr_ars_dir);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_projectile_met_s_at_v,
		                 head,
		                 E (G->vr_proj_target)->classname.bits (),
		                 G->vr_proj_at - G->vr_ars_at,
		                 t0,
		                 G->vr_ar_fly_from - G->vr_ars_at)
		        .bits ())));
		// ragdollbone(e, vr_proj_at, QVR_ARMOR_SHOT, vr_proj_dir),
		// ragdollbone(e, vr_ars_at, QVR_ARMOR_SHOT, vr_ars_dir), e.origin - vr_ars_org, vr_ars_pre - vr_ars_org,
		t0 = bi::ragdollbone (Ent (e), G->vr_proj_at, qk::QVR_ARMOR_SHOT, G->vr_proj_dir);
		bi::ragdollbone (Ent (e), G->vr_ars_at, qk::QVR_ARMOR_SHOT, G->vr_ars_dir);
		// e.velocity, e.movetype, e.flags));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_asked_now_g,
		                 t0,
		                 F (OFS_RETURN),
		                 E (e)->origin - G->vr_ars_org,
		                 G->vr_ars_pre - G->vr_ars_org,
		                 E (e)->velocity,
		                 E (e)->movetype,
		                 E (e)->flags)
		        .bits ())));
		// vr_ars_fc - vr_ars_fc0, limbpiece(e, i, 14) - vr_ars_fc0, e.frame));
		glm::vec3 v0 = G->vr_ars_fc - G->vr_ars_fc0;
		bi::limbpiece (Ent (e), i, 14.0f);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_its_face_moved, v0, QV (OFS_RETURN) - G->vr_ars_fc0, E (e)->frame).bits ())));
		// };
		QCPP_LEAVE ();
		return;
	}
	// VR_Test_Count(TRUE);
	qc::VR_Test_Count (1.0f);
	// };
	QCPP_LEAVE ();
	return;
}

// vr_agarmor_shot_test.qc:208
float VR_ARS_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Fire);
	// entity p = VR_Player();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(vr_ars_n < 200)
	while (frame.turn ())
	{
		if (!(G->vr_ars_n < 200.0f))
		{
			return 0.0f;
		}
		// float b = floor(vr_ars_n / 50), i = floor(vr_ars_n / 5) - b * 10, w = vr_ars_n - floor(vr_ars_n / 5) * 5;
		float b = qbi::floor (G->vr_ars_n / 50.0f);
		float i = qbi::floor (G->vr_ars_n / 5.0f) - (b * 10.0f);
		float w = G->vr_ars_n - (qbi::floor (G->vr_ars_n / 5.0f) * 5.0f);
		// if(b != vr_ars_kind)
		if (b != G->vr_ars_kind)
		{
			// if(vr_ars_e0 != world && vr_ars_e0.modelindex != 0)
			if ((G->vr_ars_e0 != G->world) && (E (G->vr_ars_e0)->modelindex != 0.0f))
			{
				// remove(vr_ars_e0);
				bi::remove (G->vr_ars_e0);
			}
			// vr_ars_e0 = VR_ART_SpawnKind(p, 0, b, b == 3 ? 180 : 160);
			G->vr_ars_e0 = qc::VR_ART_SpawnKind (Ent (p), 0.0f, b, b == 3.0f ? 180.0f : 160.0f);
			// VR_ARS_Still(vr_ars_e0);
			qc::VR_ARS_Still (G->vr_ars_e0);
			// vr_ars_org = vr_ars_e0.origin;
			G->vr_ars_org = E (G->vr_ars_e0)->origin;
			// vr_ars_kind = b;
			G->vr_ars_kind = b;
			// VR_Test_Print(sprintf("agarmor shot test: kind %g (%s) at %.1f s\n", b, vr_ars_e0.classname, time - vr_ars_t0));
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::agarmor_shot_test_kind_g_s, b, E (G->vr_ars_e0)->classname.bits (), G->time - G->vr_ars_t0)
			        .bits ())));
			// vr_ars_proj = world; // (the last kind's last projectile, gone, is not this shot's)
			G->vr_ars_proj = G->world;
			// return TRUE; // (no projectile: the next frame fires)
			return 1.0f;
		}
		// entity e = vr_ars_e0;
		int e = G->vr_ars_e0.ofs ();
		// e.velocity = '0 0 0';
		Ent (e).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// entity oldself0 = self;
		// self = e;
		{
			const SelfScope selfScope {Ent (e)};
			// droptofloor();
			bi::droptofloor ();
			// self = oldself0;
		}
		// e.flags = e.flags | FL_ONGROUND;
		Ent (e).set (&qfields::flags, (float)((int)E (e)->flags | (int)qk::FL_ONGROUND));
		// vr_ars_org = vr_ars_pre = e.origin;
		G->vr_ars_pre = E (e)->origin;
		G->vr_ars_org = G->vr_ars_pre;
		// entity deb = find(world, classname, "vr_ar_debris");
		int deb = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
		// while(deb != world)
		while (frame.turn () && (deb != G->world.ofs ()))
		{
			// entity debNext = find(deb, classname, "vr_ar_debris");
			int debNext = bi::find (Ent (deb), fld::classname, qstr::vr_ar_debris).ofs ();
			// remove(deb);
			bi::remove (Ent (deb));
			// deb = debNext;
			deb = debNext;
		}
		// }
		// VR_AgArmor_Give(e, 3, 1023);
		qc::VR_AgArmor_Give (Ent (e), 3.0f, 1023.0f);
		// VR_ARS_Still(e);
		qc::VR_ARS_Still (Ent (e));
		// vector fc = limbpiece(e, i, 14);
		glm::vec3 fc = bi::limbpiece (Ent (e), i, 14.0f);
		// if(vr_ars_settle_n != vr_ars_n)
		if (G->vr_ars_settle_n != G->vr_ars_n)
		{
			// vr_ars_settle_n = vr_ars_n;
			G->vr_ars_settle_n = G->vr_ars_n;
			// vr_ars_settle = time + 1;
			G->vr_ars_settle = G->time + 1.0f;
			// vr_ars_fc = fc;
			G->vr_ars_fc = fc;
			// return TRUE;
			return 1.0f;
		}
		// if((vlen(fc - vr_ars_fc) > 0.01) && (time < vr_ars_settle))
		if ((qbi::vlen (fc - G->vr_ars_fc) > 0.00999999978f) && (G->time < G->vr_ars_settle))
		{
			// vr_ars_fc = fc;
			G->vr_ars_fc = fc;
			// return TRUE;
			return 1.0f;
		}
		// vector out = VR_ARS_Line(e, i);
		glm::vec3 out = qc::VR_ARS_Line (Ent (e), i);
		// if(out == '0 0 0')
		if (qveq (out, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// if(w == 0)
			if (w == 0.0f)
			{
				// vr_ars_noline = vr_ars_noline + 1;
				G->vr_ars_noline = G->vr_ars_noline + 1.0f;
				// vr_ars_why));
				qc::VR_Test_Print (
				    Str (QI (bi::sprintf (qstr::agarmor_shot_test_kind_g_piece_2, b, i, G->vr_ars_why).bits ())));
			}
			// vr_ars_n = vr_ars_n + 1;
			G->vr_ars_n = G->vr_ars_n + 1.0f;
			// continue;
			continue;
		}
		// vector at = vr_ars_lineat; // (the face point VR_ARS_Line found a clear line to)
		glm::vec3 at = G->vr_ars_lineat;
		// vr_ars_at = at;
		G->vr_ars_at = at;
		// vr_ars_fc0 = vr_ars_fc = limbpiece(e, i, 14);
		G->vr_ars_fc = bi::limbpiece (Ent (e), i, 14.0f);
		G->vr_ars_fc0 = QV (OFS_RETURN);
		// vr_ars_dir = -out;
		G->vr_ars_dir = glm::vec3 (0.0f, 0.0f, 0.0f) - out;
		// vr_ars_targ = e;
		G->vr_ars_targ = Ent (e);
		// vr_ars_h0 = e.health;
		G->vr_ars_h0 = E (e)->health;
		// vr_ars_hp0 = VR_ARS_Pool(e);
		G->vr_ars_hp0 = qc::VR_ARS_Pool (Ent (e));
		// vr_ars_m0 = e.vr_ar_mask;
		G->vr_ars_m0 = E (e)->vr_ar_mask;
		// vr_ars_shots0 = vr_ar_shots;
		G->vr_ars_shots0 = G->vr_ar_shots;
		// vr_ar_shot_ent = world;
		G->vr_ar_shot_ent = G->world;
		// vr_proj_target = world;
		G->vr_proj_target = G->world;
		// vr_ars_proj = world;
		G->vr_ars_proj = G->world;
		// entity oldself = self;
		// self = p;
		{
			const SelfScope selfScope2 {Ent (p)};
			// if(w <= 1)
			if (w <= 1.0f)
			{
				// vr_pellet_damage = w == 0 ? 4 : 35;
				G->vr_pellet_damage = w == 0.0f ? 4.0f : 35.0f;
				// FireBulletsImpl(1, -out, '0 0 0', at + out * 48, 96, 0);
				qc::FireBulletsImpl (1.0f,
				                     glm::vec3 (0.0f, 0.0f, 0.0f) - out,
				                     glm::vec3 (0.0f, 0.0f, 0.0f),
				                     at + (out * 48.0f),
				                     96.0f,
				                     0.0f);
				// vr_pellet_damage = vr_ars_pdmg;
				G->vr_pellet_damage = G->vr_ars_pdmg;
				// else if(w == 2)
			}
			else if (w == 2.0f)
			{
				// vr_ars_proj = launch_spike(at + out * 44, -out);
				G->vr_ars_proj = qc::launch_spike (at + (out * 44.0f), glm::vec3 (0.0f, 0.0f, 0.0f) - out);
				// else if(w == 3)
			}
			else if (w == 3.0f)
			{
				// vr_ars_proj = launch_plasma(at + out * 44, -out);
				G->vr_ars_proj = qc::launch_plasma (game::self (), at + (out * 44.0f), glm::vec3 (0.0f, 0.0f, 0.0f) - out);
				// entity launcher = self;
				// self = vr_ars_proj;
				const SelfScope selfScope3 (G->vr_ars_proj);
				// PlasmaLaunch();
				qc::PlasmaLaunch (game::self ());
				// self = launcher;
				// else
				// vr_ars_proj = VR_LaunchRocket(p, at + out * 44, -out);
			}
			else
			{
				G->vr_ars_proj = qc::VR_LaunchRocket (Ent (p), at + (out * 44.0f), glm::vec3 (0.0f, 0.0f, 0.0f) - out);
				// self = oldself;
			}
		}
		// vr_ars_until = time + 2; // (a projectile that never lands: given up, a miss)
		G->vr_ars_until = G->time + 2.0f;
		// if(vr_ars_proj == world)
		if (!(G->vr_ars_proj == G->world))
			break;
		// VR_ARS_Judge();
		qc::VR_ARS_Judge ();
		// vr_ars_n = vr_ars_n + 1;
		G->vr_ars_n = G->vr_ars_n + 1.0f;
	}
	// continue; // (hitscan: judged at once; the next shot this frame too)
	// return TRUE;
	return 1.0f;
	// return FALSE;
	return 0.0f;
}

// vr_agarmor_shot_test.qc:332
void VR_ARS_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_End);
	float t1 = F (85777); // (read before written on a path: the VM's slot)
	float t0;
	// cvar_set("vr_agarmor_rule", ftos(vr_ars_rule));
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_ars_rule).bits ())));
	// cvar_set("vr_agarmor_debris_time", ftos(vr_ars_dtime));
	bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_ars_dtime).bits ())));
	// vr_pellet_damage = vr_ars_pdmg;
	G->vr_pellet_damage = G->vr_ars_pdmg;
	// if(vr_ars_busy == 11)
	if (G->vr_ars_busy == 11.0f)
	{
		// cvar_set("vr_ragdoll_active", ftos(vr_ars_ragact));
		bi::cvar_set (qstr::vr_ragdoll_active, Str (QI (bi::ftos (G->vr_ars_ragact).bits ())));
		// cvar_set("vr_shot_push", ftos(vr_ars_push));
		bi::cvar_set (qstr::vr_shot_push, Str (QI (bi::ftos (G->vr_ars_push).bits ())));
		// cvar_set("vr_shot_push_speed", ftos(vr_ars_pspeed));
		bi::tune_set (qstr::vr_shot_push_speed, Str (QI (bi::ftos (G->vr_ars_pspeed).bits ())));
	}
	// if(vr_ars_busy == 10)
	if (G->vr_ars_busy == 10.0f)
	{
		// cvar_set("vr_hit_react", ftos(vr_ars_react));
		bi::cvar_set (qstr::vr_hit_react, Str (QI (bi::ftos (G->vr_ars_react).bits ())));
		// entity pl = VR_Player();
		int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// pl.flags = pl.flags - (pl.flags & FL_GODMODE) + vr_ars_god;
		t0 = (E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_GODMODE)) + G->vr_ars_god;
		t1 = QF (QCPP_ADDRESS (pl, fld::flags, 322834));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	// for(i = 0; i < 4; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		// entity e = VR_ARS_Body(i);
		int e = qc::VR_ARS_Body (i).ofs ();
		// if(e != world && e.modelindex != 0)
		t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = E (e)->modelindex != 0.0f;
		}
		if (t0 && t1)
		{
			// remove(e);
			bi::remove (Ent (e));
		}
		// }
		i = i + 1.0f;
	}
	// vr_ars_e0 = vr_ars_e1 = vr_ars_e2 = vr_ars_e3 = world;
	G->vr_ars_e3 = G->world;
	G->vr_ars_e2 = G->world;
	G->vr_ars_e1 = G->world;
	G->vr_ars_e0 = G->world;
	// vr_ars_busy = 0;
	G->vr_ars_busy = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_agarmor_shot_test.qc:366
glm::vec3 VR_ARS_PartsVel (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_PartsVel);
	// vector v = '0 0 0';
	glm::vec3 v = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(bone = 0; bone < 32; bone++)
	float bone = 0.0f;
	while (frame.turn () && (bone < 32.0f))
	{
		// v = v + limbplace(e, bone, 2);
		v = v + bi::limbplace (e, bone, 2.0f);
		// }
		bone = bone + 1.0f;
	}
	// return v;
	return v;
}

// vr_agarmor_shot_test.qc:377
void VR_ARS_Frame (float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Frame);
	float t0;
	glm::vec3 ternary, v0;
	// entity p = VR_Player();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(request)
	if (request != 0.0f)
	{
		// VR_Test_BeginFlags("agarmor shot test", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::agarmor_shot_test, qk::VR_TEST_LOUD);
		// vr_ars_rule = cvar_hget(cvarh_vr_agarmor_rule);
		G->vr_ars_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		// vr_ars_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
		G->vr_ars_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
		// vr_ars_pdmg = vr_pellet_damage;
		G->vr_ars_pdmg = G->vr_pellet_damage;
		// cvar_set("vr_agarmor_rule", "1");
		bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
		// cvar_set("vr_agarmor_debris_time", "0.5");
		bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n0_5);
		// vr_ars_busy = request;
		G->vr_ars_busy = request;
		// vr_ars_step = 0;
		G->vr_ars_step = 0.0f;
		// vr_ars_n = 0;
		G->vr_ars_n = 0.0f;
		// vr_ars_fails = 0;
		G->vr_ars_fails = 0.0f;
		// vr_ars_noline = 0;
		G->vr_ars_noline = 0.0f;
		// vr_ars_missed = 0;
		G->vr_ars_missed = 0.0f;
		// vr_ars_until = time + 8;
		G->vr_ars_until = G->time + 8.0f;
		// if(request == 10)
		if (request == 10.0f)
		{
			// vr_ars_kind = -1; // (VR_ARS_Fire spawns each kind in turn)
			G->vr_ars_kind = -1.0f;
			// vr_ars_settle_n = -1;
			G->vr_ars_settle_n = -1.0f;
			// vr_ars_react = cvar_hget(cvarh_vr_hit_react);
			G->vr_ars_react = qbi::cvar_hget (G->cvarh_vr_hit_react);
			// cvar_set("vr_hit_react", "0");
			bi::cvar_set (qstr::vr_hit_react, qstr::n0);
			// vr_ars_god = p.flags & FL_GODMODE;
			G->vr_ars_god = (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
			// p.flags = p.flags | FL_GODMODE;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
			// vr_ars_t0 = time;
			G->vr_ars_t0 = G->time;
			// return; // (their poses first drawn)
			return;
		}
		// else if(request == 11)
		if (request == 11.0f)
		{
			// vr_ars_e1 = VR_ART_SpawnKind(p, 60, 0, 120);
			G->vr_ars_e1 = qc::VR_ART_SpawnKind (Ent (p), 60.0f, 0.0f, 120.0f);
			// VR_AgArmor_Give(vr_ars_e1, 3, 1023); // (worn as it spawns, as a map's; off for its death: step 0)
			qc::VR_AgArmor_Give (G->vr_ars_e1, 3.0f, 1023.0f);
			// vr_ars_ragact = cvar_hget(cvarh_vr_ragdoll_active);
			G->vr_ars_ragact = qbi::cvar_hget (G->cvarh_vr_ragdoll_active);
			// cvar_set("vr_ragdoll_active", "0");
			bi::cvar_set (qstr::vr_ragdoll_active, qstr::n0);
			// vr_ars_push = cvar_hget(cvarh_vr_shot_push);
			G->vr_ars_push = qbi::cvar_hget (G->cvarh_vr_shot_push);
			// vr_ars_pspeed = cvar_hget(cvarh_vr_shot_push_speed);
			G->vr_ars_pspeed = qbi::cvar_hget (G->cvarh_vr_shot_push_speed);
			// cvar_set("vr_shot_push", ftos(max(1, vr_ars_push) * 100));
			bi::cvar_set (qstr::vr_shot_push, Str (QI (bi::ftos (qbi::max_ (1.0f, G->vr_ars_push) * 100.0f).bits ())));
			// cvar_set("vr_shot_push_speed", ftos(max(1, vr_ars_pspeed) * 100));
			bi::tune_set (qstr::vr_shot_push_speed,
			              Str (QI (bi::ftos (qbi::max_ (1.0f, G->vr_ars_pspeed) * 100.0f).bits ())));
			// vr_ars_until = time + 15;
			G->vr_ars_until = G->time + 15.0f;
			// return; // (their poses first drawn)
			return;
		}
		// vr_ars_e0 = VR_ART_SpawnKind(p, 0, 0, 96);
		G->vr_ars_e0 = qc::VR_ART_SpawnKind (Ent (p), 0.0f, 0.0f, 96.0f);
		// VR_ARS_Still(vr_ars_e0);
		qc::VR_ARS_Still (G->vr_ars_e0);
		// vr_ars_e0.health = 100;
		G->vr_ars_e0.set (&qfields::health, 100.0f);
		// return; // (their poses first drawn)
		return;
	}
	// if(vr_ars_busy == 10)
	if (G->vr_ars_busy == 10.0f)
	{
		// if(vr_ars_proj != world)
		if (G->vr_ars_proj != G->world)
		{
			// if((vr_proj_target == world) && (vr_ars_proj.modelindex != 0) && (time < vr_ars_until))
			if ((G->vr_proj_target == G->world) && (E (G->vr_ars_proj)->modelindex != 0.0f) && (G->time < G->vr_ars_until))
			{
				// vr_ars_pre = vr_ars_targ.origin;
				G->vr_ars_pre = E (G->vr_ars_targ)->origin;
				// vr_ars_fc = limbpiece(vr_ars_targ, floor(vr_ars_n / 5) - floor(vr_ars_n / 50) * 10, 14);
				G->vr_ars_fc = bi::limbpiece (G->vr_ars_targ,
				                              qbi::floor (G->vr_ars_n / 5.0f) - (qbi::floor (G->vr_ars_n / 50.0f) * 10.0f),
				                              14.0f);
				// return; // (in flight)
				return;
			}
			// if((vr_proj_target == world) && (vr_ars_proj.modelindex != 0))
			if ((G->vr_proj_target == G->world) && (E (G->vr_ars_proj)->modelindex != 0.0f))
			{
				// float gb = floor(vr_ars_n / 50), gi = floor(vr_ars_n / 5) - gb * 10;
				float gb = qbi::floor (G->vr_ars_n / 50.0f);
				float gi = qbi::floor (G->vr_ars_n / 5.0f) - (gb * 10.0f);
				// vr_ars_missed = vr_ars_missed + 1;
				G->vr_ars_missed = G->vr_ars_missed + 1.0f;
				// gb, gi, VR_ARS_WeaponName(vr_ars_n - floor(vr_ars_n / 5) * 5), vr_ars_proj.origin - vr_ars_at));
				I (OFS_RETURN) = qc::VR_ARS_WeaponName (G->vr_ars_n - (qbi::floor (G->vr_ars_n / 5.0f) * 5.0f)).id ();
				qc::VR_Test_Print (Str (QI (
				    bi::sprintf (qstr::agarmor_shot_test_kind_g_piece_3, gb, gi, F (OFS_RETURN), E (G->vr_ars_proj)->origin - G->vr_ars_at)
				        .bits ())));
				// remove(vr_ars_proj);
				bi::remove (G->vr_ars_proj);
				// else
				// VR_ARS_Judge();
			}
			else
			{
				qc::VR_ARS_Judge ();
				// vr_ars_n = vr_ars_n + 1;
			}
			G->vr_ars_n = G->vr_ars_n + 1.0f;
			// vr_ars_proj = world; // (judged: the next shot may wait for its pose to settle first)
			G->vr_ars_proj = G->world;
		}
		// if(VR_ARS_Fire())
		if (qc::VR_ARS_Fire () != 0.0f)
		{
			// return;
			return;
		}
		// vr_ars_n, vr_ars_fails, vr_ars_noline));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_g_shots_g, G->vr_ars_n, G->vr_ars_fails, G->vr_ars_noline).bits ())));
		// time - vr_ars_t0));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_g_projectiles_missed, G->vr_ars_missed, G->time - G->vr_ars_t0).bits ())));
		// VR_ART_Check(vr_ars_noline <= 4, sprintf("a clear line to most plates' faces (%g of 40 without)", vr_ars_noline));
		t0 = G->vr_ars_noline <= 4.0f;
		bi::sprintf (qstr::a_clear_line_to_most_plates, G->vr_ars_noline);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ART_Check(vr_ars_missed <= 12, sprintf("most projectiles met the body (%g missed)", vr_ars_missed));
		t0 = G->vr_ars_missed <= 12.0f;
		bi::sprintf (qstr::most_projectiles_met_the_body_g, G->vr_ars_missed);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ARS_End();
		qc::VR_ARS_End ();
		// return;
		return;
	}
	// if(vr_ars_busy == 11)
	if (G->vr_ars_busy == 11.0f)
	{
		// entity b = vr_ars_e1;
		int b = G->vr_ars_e1.ofs ();
		// if(vr_ars_step == 0)
		if (G->vr_ars_step == 0.0f)
		{
			// VR_AgArmor_Give(b, 0, 0);
			qc::VR_AgArmor_Give (Ent (b), 0.0f, 0.0f);
			// b.health = 1;
			Ent (b).set (&qfields::health, 1.0f);
			// T_Damage(b, p, p, 5);
			qc::T_Damage (Ent (b), Ent (p), Ent (p), 5.0f);
			// VR_ART_Check(b.health <= 0, sprintf("killed (health %g)", b.health));
			t0 = E (b)->health <= 0.0f;
			bi::sprintf (qstr::killed_health_g, E (b)->health);
			qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
			// vr_ars_step = 1;
			G->vr_ars_step = 1.0f;
			// return;
			return;
		}
		// if(vr_ars_step == 1)
		if (G->vr_ars_step == 1.0f)
		{
			// vector pb = limbpiece(b, 6, 14);
			glm::vec3 pb = bi::limbpiece (Ent (b), 6.0f, 14.0f);
			// vr_ars_bone1 = ragdollbone(b, pb);
			G->vr_ars_bone1 = bi::ragdollbone (Ent (b), pb);
			// float ready = isragdoll(b) && ((b.vr_corpse == 2) || b.vr_corpse_dying) && (vlen(limbplace(b, vr_ars_bone1, 2)) < 8);
			float ready = bi::isragdoll (Ent (b)) && ((E (b)->vr_corpse == 2.0f) || E (b)->vr_corpse_dying) &&
			              (qbi::vlen (bi::limbplace (Ent (b), G->vr_ars_bone1, 2.0f)) < 8.0f);
			// if(!ready && time < vr_ars_until)
			if ((!ready) && (G->time < G->vr_ars_until))
			{
				// return;
				return;
			}
			// if(!ready)
			if (!QI (ready))
			{
				// VR_ART_Check(FALSE, sprintf("timed out: the ragdoll at rest (shot %g)", vr_ars_n));
				bi::sprintf (qstr::timed_out_the_ragdoll_at_rest, G->vr_ars_n);
				qc::VR_ART_Check (0.0f, Str (QI (F (OFS_RETURN))));
				// VR_ARS_End();
				qc::VR_ARS_End ();
				// return;
				return;
			}
			// if(vr_ars_n == 1)
			if (G->vr_ars_n == 1.0f)
			{
				// VR_AgArmor_Give(b, 3, 1023); // (the second shot: its plates on, on its ragdoll)
				qc::VR_AgArmor_Give (Ent (b), 3.0f, 1023.0f);
				// if(cvar_hget(cvarh_vr_agarmor_debug))
				if (qbi::cvar_hget (G->cvarh_vr_agarmor_debug) != 0.0f)
				{
					// localcmd("screenshot\n"); // (the debug view on the ragdoll at rest: Debug > Show Armour Plates)
					bi::localcmd (qstr::screenshot_nl);
				}
				// vr_ars_dir = -VR_ARS_Line(b, 6);
			}
			// (armoured, the first plate with a clear line to its face: the left thigh's, else the right's, a shin's, the
			// cuirass... The ragdoll at sv_random_seed 1 lies on its left thigh plate (its face's normal down, into the
			// floor), so the level fallback's line met no plate: "the push's scale 1 (0.5)". Bare (shot 0) no line
			// meets a plate: the left thigh's face, level, as before)
			const float tryPieces[] = {6.0f, 7.0f, 8.0f, 9.0f, 0.0f, 4.0f, 5.0f, 2.0f, 3.0f};
			glm::vec3 lineOut (0.0f);
			glm::vec3 lineAt (0.0f);
			for (const float tp : tryPieces)
			{
				lineOut = qc::VR_ARS_RagLine (Ent (b), tp, Ent (p));
				lineAt = tp == 6.0f ? G->vr_ars_lineat : lineAt;
				if (G->vr_ars_n == 0.0f || !qveq (lineOut, glm::vec3 (0.0f)))
				{
					lineAt = G->vr_ars_lineat;
					break;
				}
			}
			G->vr_ars_dir = glm::vec3 (0.0f, 0.0f, 0.0f) - lineOut;
			// pb = vr_ars_lineat;
			pb = lineAt;
			// vr_ars_dir = vr_ars_dir == '0 0 0' ? normalize([pb_x - p.origin_x, pb_y - p.origin_y, 0]) : vr_ars_dir;
			if (qveq (G->vr_ars_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				v0.x = pb.x - E (p)->origin.x;
				v0.y = pb.y - E (p)->origin.y;
				v0.z = 0.0f;
				ternary = qbi::normalize (v0);
			}
			else
			{
				ternary = G->vr_ars_dir;
			}
			G->vr_ars_dir = ternary;
			// vr_ars_v1 = VR_ARS_PartsVel(b);
			G->vr_ars_v1 = qc::VR_ARS_PartsVel (Ent (b));
			// vr_ars_hp0 = VR_ARS_Pool(b);
			G->vr_ars_hp0 = qc::VR_ARS_Pool (Ent (b));
			// float sb = VR_AgArmor_PushScale(b, pb, vr_ars_dir);
			float sb = qc::VR_AgArmor_PushScale (Ent (b), pb, G->vr_ars_dir);
			// float want = vr_ars_n == 1 ? cvar_hget(cvarh_vr_agarmor_impulse) : 1;
			float want = G->vr_ars_n == 1.0f ? qbi::cvar_hget (G->cvarh_vr_agarmor_impulse) : 1.0f;
			// VR_ART_Check(sb == want, sprintf("shot %g: the push's scale %g (%g)", vr_ars_n, sb, want));
			t0 = sb == want;
			bi::sprintf (qstr::shot_g_the_push_s_scale, G->vr_ars_n, sb, want);
			qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
			// entity oldself = self;
			// self = p;
			{
				const SelfScope selfScope {Ent (p)};
				// vr_pellet_damage = 6;
				G->vr_pellet_damage = 6.0f;
				// FireBulletsImpl(1, vr_ars_dir, '0 0 0', pb - vr_ars_dir * 48, 96, 0);
				qc::FireBulletsImpl (1.0f, G->vr_ars_dir, glm::vec3 (0.0f, 0.0f, 0.0f), pb - (G->vr_ars_dir * 48.0f), 96.0f, 0.0f);
				// vr_pellet_damage = vr_ars_pdmg;
				G->vr_pellet_damage = G->vr_ars_pdmg;
				// self = oldself;
			}
			// vr_ars_step = 2;
			G->vr_ars_step = 2.0f;
			// return;
			return;
		}
		// float g = (VR_ARS_PartsVel(b) - vr_ars_v1) * vr_ars_dir;
		QSETV (OFS_RETURN, qc::VR_ARS_PartsVel (Ent (b)));
		float g_ = qdot (QV (OFS_RETURN) - G->vr_ars_v1, G->vr_ars_dir);
		// if(vr_ars_n == 0)
		if (G->vr_ars_n == 0.0f)
		{
			// vr_ars_h0 = g; // (the bare thigh's)
			G->vr_ars_h0 = g_;
			// vr_ars_n = 1;
			G->vr_ars_n = 1.0f;
			// vr_ars_step = 1;
			G->vr_ars_step = 1.0f;
			// vr_ars_until = time + 15;
			G->vr_ars_until = G->time + 15.0f;
			// return;
			return;
		}
		// float k = cvar_hget(cvarh_vr_agarmor_impulse);
		float k = qbi::cvar_hget (G->cvarh_vr_agarmor_impulse);
		// vr_ars_h0, g, g / max(0.01, vr_ars_h0), k, vr_ars_hp0 - VR_ARS_Pool(b)));
		t0 = g_ / qbi::max_ (0.00999999978f, G->vr_ars_h0);
		float t90 = qc::VR_ARS_Pool (Ent (b));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_the_parts_gain, G->vr_ars_h0, g_, t0, k, G->vr_ars_hp0 - t90).bits ())));
		// VR_ART_Check(vr_ars_hp0 - VR_ARS_Pool(b) > 0, "the armoured thigh's plate took the slug");
		float t91 = qc::VR_ARS_Pool (Ent (b));
		qc::VR_ART_Check (float ((G->vr_ars_hp0 - t91) > 0.0f), qstr::the_armoured_thigh_s_plate_took);
		// VR_ARS_End();
		qc::VR_ARS_End ();
		// return;
		return;
	}
	// entity g = vr_ars_e0;
	int g__77517 = G->vr_ars_e0.ofs ();
	// if(vr_ars_step == 0)
	if (G->vr_ars_step == 0.0f)
	{
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector from = p.origin + p.view_ofs;
		glm::vec3 from = E (p)->origin + E (p)->view_ofs;
		// vector to = (g.absmin + g.absmax) * 0.5;
		glm::vec3 to = (E (g__77517)->absmin + E (g__77517)->absmax) * 0.5f;
		// vr_ars_proj = VR_AgArmor_DebrisAt(g, 0, from + normalize(to - from) * 32, '0 0 0', '0 0 0');
		G->vr_ars_proj = qc::VR_AgArmor_DebrisAt (Ent (g__77517),
		                                          0.0f,
		                                          from + (qbi::normalize (to - from) * 32.0f),
		                                          glm::vec3 (0.0f, 0.0f, 0.0f),
		                                          glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(vr_ars_proj == world)
		if (G->vr_ars_proj == G->world)
		{
			// VR_ART_Check(FALSE, "a plate's debris made");
			qc::VR_ART_Check (0.0f, qstr::a_plate_s_debris_made);
			// VR_ARS_End();
			qc::VR_ARS_End ();
			// return;
			return;
		}
		// VR_ART_Check(propvalue(vr_ars_proj, "melee_dmg") > 0, sprintf("a plate in the fist has a prop's blow (Melee Damage x %g, %g kg)",
		t0 = bi::propvalue (G->vr_ars_proj, qstr::melee_dmg) > 0.0f;
		// propvalue(vr_ars_proj, "melee_dmg"), propvalue(vr_ars_proj, "mass")));
		int t1 = QI (bi::propvalue (G->vr_ars_proj, qstr::melee_dmg));
		bi::propvalue (G->vr_ars_proj, qstr::mass);
		bi::sprintf (qstr::a_plate_in_the_fist_has, t1, F (OFS_RETURN));
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity oldself2 = self;
		// self = p;
		{
			const SelfScope selfScope2 {Ent (p)};
			// VR_Carry_Throw(vr_ars_proj, normalize(to - from) * 700);
			qc::VR_Carry_Throw (game::self (), G->vr_ars_proj, qbi::normalize (to - from) * 700.0f);
			// self = oldself2;
		}
		// vr_ars_h0 = g.health;
		G->vr_ars_h0 = E (g__77517)->health;
		// vr_ars_step = 1;
		G->vr_ars_step = 1.0f;
		// vr_ars_until = time + 2;
		G->vr_ars_until = G->time + 2.0f;
		// return;
		return;
	}
	// if((g.health >= vr_ars_h0) && (time < vr_ars_until))
	if ((E (g__77517)->health >= G->vr_ars_h0) && (G->time < G->vr_ars_until))
	{
		// return;
		return;
	}
	// VR_ART_Check(g.health < vr_ars_h0, sprintf("the thrown plate hurt the grunt (%g, else timed out)", vr_ars_h0 - g.health));
	t0 = E (g__77517)->health < G->vr_ars_h0;
	bi::sprintf (qstr::the_thrown_plate_hurt_the_grunt, G->vr_ars_h0 - E (g__77517)->health);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ARS_End();
	qc::VR_ARS_End ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
