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
	e.set (&qfields::think, game::Fn (fnum::SUB_Null));
	e.set (&qfields::nextthink, 0.0f);
	e.set (&qfields::th_pain, game::Fn (fnum::VR_ARS_NoPain));
	e.set (&qfields::health, 1000.0f);
	e.set (&qfields::takedamage, qk::DAMAGE_AIM);
	e.set (&qfields::flags, (float)((int)E (e)->flags | (int)qk::FL_MONSTER));
}

// vr_agarmor_shot_test.qc:65
float VR_ARS_Pool (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Pool);
	float s = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		float t0 = QCPP_LOADF (e, game::at (G->vr_ar_hp, i));
		s = s + t0;
		i = i + 1.0f;
	}
	return s;
}

// vr_agarmor_shot_test.qc:84
float VR_ARS_Meets (Ent e, float i, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Meets);
	glm::vec3 ternary, v0;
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
	float t3 = (dir.y * su.z) - (dir.z * su.y);
	float t4 = (dir.z * su.x) - (dir.x * su.z);
	v0.x = t3;
	v0.y = t4;
	v0.z = (dir.x * su.y) - (dir.y * su.x);
	glm::vec3 sw = v0;
	float j = 0.0f;
	while (frame.turn () && (j < 5.0f))
	{
		glm::vec3 off = j == 0.0f
		                    ? glm::vec3 (0.0f, 0.0f, 0.0f)
		                    : (j == 1.0f ? su * 0.5f : (j == 2.0f ? su * -0.5f : (j == 3.0f ? sw * 0.5f : sw * -0.5f)));
		if (bi::ragdollbone (e, at + off, qk::QVR_ARMOR_SHOT, dir) != i)
		{
			return 0.0f;
		}
		j = j + 1.0f;
	}
	return 1.0f;
}

// vr_agarmor_shot_test.qc:105
glm::vec3 VR_ARS_Line (Ent e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Line);
	float t90;
	glm::vec3 ternary, out, ternary_77552, ternary_77555, v0;
	glm::vec3 nrm = bi::limbpiece (e, i, 15.0f);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (e)->angles.y);
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// (nrm x up, nrm x x)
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
	float t0 = (nrm.y * tu.z) - (nrm.z * tu.y);
	float t8 = (nrm.z * tu.x) - (nrm.x * tu.z);
	v0.x = t0;
	v0.y = t8;
	v0.z = (nrm.x * tu.y) - (nrm.y * tu.x);
	glm::vec3 tw = v0;
	glm::vec3 mid = bi::limbpiece (e, i, 14.0f);
	glm::vec3 lo = bi::limbpiece (e, i, 12.0f);
	glm::vec3 hi = bi::limbpiece (e, i, 13.0f);
	float k = 0.0f;
	while (frame.turn () && (k < 115.0f))
	{
		float pt = qbi::floor (k / 23.0f);
		glm::vec3 at = pt == 0.0f
		                   ? mid
		                   : (pt == 1.0f ? (mid + lo) * 0.5f : (pt == 2.0f ? (mid + hi) * 0.5f : (pt == 3.0f ? lo : hi)));
		G->vr_ars_lineat = at;
		glm::vec3 radial = at - E (e)->origin;
		radial.z = 0.0f;
		radial = qbi::normalize (radial);
		float kk = k - (qbi::floor (k / 23.0f) * 23.0f);
		if ((kk >= 1.0f) && (kk <= 16.0f))
		{
			// (radians)
			float az = ((kk - 1.0f) * 45.0f) * 0.0174532998f;
			float tilt = (kk <= 8.0f ? 25.0f : 40.0f) * 0.0174532998f;
			out = (nrm * qbi::cos (tilt)) + (((tu * qbi::cos (az)) + (tw * qbi::sin (az))) * qbi::sin (tilt));
		}
		else
		{
			float k2 = kk == 0.0f ? 0.0f : kk - 16.0f;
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
		}
		if (qdot (out, nrm) < 0.699999988f)
		{
			// (nomonsters)
		}
		else
		{
			bi::traceline (at + (out * 56.0f), at, 1.0f, Ent (pl));
			float wayClear = (!G->trace_startsolid) && float (G->trace_fraction == 1.0f);
			bi::traceline (at + (out * 56.0f), at - (out * 8.0f), MOVE_HITMODEL, Ent (pl));
			t0 = wayClear && (G->trace_ent == e) && (qbi::vlen (G->trace_endpos - at) < 3.5f);
			if (QI (t0))
			{
				t90 = qc::VR_ARS_Meets (e, i, at, glm::vec3 (0.0f, 0.0f, 0.0f) - out);
			}
			if (t0 && t90)
			{
				return out;
			}
			if (k == 0.0f)
			{
				G->vr_ars_why = game::Str (
				    bi::sprintf (qstr::its_normal_v_met_s_1f,
				                 nrm,
				                 E (G->trace_ent)->classname.bits (),
				                 qbi::vlen (G->trace_endpos - at))
				        .id ());
			}
		}
		k = k + 1.0f;
	}
	G->vr_ars_lineat = bi::limbpiece (e, i, 14.0f);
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
	int e = G->vr_ars_targ.ofs ();
	float b = qbi::floor (G->vr_ars_n / 50.0f);
	float i = qbi::floor (G->vr_ars_n / 5.0f) - (b * 10.0f);
	float w = G->vr_ars_n - (qbi::floor (G->vr_ars_n / 5.0f) * 5.0f);
	float took = G->vr_ars_h0 - E (e)->health;
	float t90 = qc::VR_ARS_Pool (Ent (e));
	float plates = G->vr_ars_hp0 - t90;
	float ok = took <= 0.0f && (plates > 0.0f || E (e)->vr_ar_mask != G->vr_ars_m0);
	if ((!ok) && (w >= 2.0f) && (G->vr_proj_target.ofs () != e))
	{
		G->vr_ars_missed = G->vr_ars_missed + 1.0f;
		int t91 = qc::VR_ARS_WeaponName (w).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_kind_g_piece, b, i, QF (t91), E (G->vr_proj_target)->classname.bits (), took, plates)
		        .bits ())));
		QCPP_LEAVE ();
		return;
	}
	if (!QI (ok))
	{
		G->vr_ars_fails = G->vr_ars_fails + 1.0f;
		qc::VR_Test_Count (0.0f);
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
		head = bi::sprintf (qstr::s_shot_asked_g_its_piece,
		                    head,
		                    G->vr_ar_shots - G->vr_ars_shots0,
		                    G->vr_ar_shot_piece,
		                    G->vr_ar_shot_ent.ofs () == e ? qstr::on_it.id () : qstr::elsewhere.id (),
		                    G->vr_ar_shot_at - G->vr_ars_at)
		           .id ();
		float t0 = qdot (G->vr_proj_at - G->vr_ars_at, G->vr_ars_dir);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_projectile_met_s_at_v,
		                 head,
		                 E (G->vr_proj_target)->classname.bits (),
		                 G->vr_proj_at - G->vr_ars_at,
		                 t0,
		                 G->vr_ar_fly_from - G->vr_ars_at)
		        .bits ())));
		t0 = bi::ragdollbone (Ent (e), G->vr_proj_at, qk::QVR_ARMOR_SHOT, G->vr_proj_dir);
		bi::ragdollbone (Ent (e), G->vr_ars_at, qk::QVR_ARMOR_SHOT, G->vr_ars_dir);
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
		glm::vec3 v0 = G->vr_ars_fc - G->vr_ars_fc0;
		bi::limbpiece (Ent (e), i, 14.0f);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_its_face_moved, v0, QV (OFS_RETURN) - G->vr_ars_fc0, E (e)->frame).bits ())));
		QCPP_LEAVE ();
		return;
	}
	qc::VR_Test_Count (1.0f);
	QCPP_LEAVE ();
	return;
}

// vr_agarmor_shot_test.qc:208
float VR_ARS_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Fire);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn ())
	{
		if (!(G->vr_ars_n < 200.0f))
		{
			return 0.0f;
		}
		float b = qbi::floor (G->vr_ars_n / 50.0f);
		float i = qbi::floor (G->vr_ars_n / 5.0f) - (b * 10.0f);
		float w = G->vr_ars_n - (qbi::floor (G->vr_ars_n / 5.0f) * 5.0f);
		if (b != G->vr_ars_kind)
		{
			if ((G->vr_ars_e0 != G->world) && (E (G->vr_ars_e0)->modelindex != 0.0f))
			{
				bi::remove (G->vr_ars_e0);
			}
			G->vr_ars_e0 = qc::VR_ART_SpawnKind (Ent (p), 0.0f, b, b == 3.0f ? 180.0f : 160.0f);
			qc::VR_ARS_Still (G->vr_ars_e0);
			G->vr_ars_org = E (G->vr_ars_e0)->origin;
			G->vr_ars_kind = b;
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::agarmor_shot_test_kind_g_s, b, E (G->vr_ars_e0)->classname.bits (), G->time - G->vr_ars_t0)
			        .bits ())));
			// (the last kind's last projectile, gone, is not this shot's)
			G->vr_ars_proj = G->world;
			// (no projectile: the next frame fires)
			return 1.0f;
		}
		int e = G->vr_ars_e0.ofs ();
		Ent (e).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		{
			const SelfScope selfScope {Ent (e)};
			bi::droptofloor ();
		}
		Ent (e).set (&qfields::flags, (float)((int)E (e)->flags | (int)qk::FL_ONGROUND));
		G->vr_ars_pre = E (e)->origin;
		G->vr_ars_org = G->vr_ars_pre;
		int deb = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
		while (frame.turn () && (deb != G->world.ofs ()))
		{
			int debNext = bi::find (Ent (deb), fld::classname, qstr::vr_ar_debris).ofs ();
			bi::remove (Ent (deb));
			deb = debNext;
		}
		qc::VR_AgArmor_Give (Ent (e), 3.0f, 1023.0f);
		qc::VR_ARS_Still (Ent (e));
		glm::vec3 fc = bi::limbpiece (Ent (e), i, 14.0f);
		if (G->vr_ars_settle_n != G->vr_ars_n)
		{
			G->vr_ars_settle_n = G->vr_ars_n;
			G->vr_ars_settle = G->time + 1.0f;
			G->vr_ars_fc = fc;
			return 1.0f;
		}
		if ((qbi::vlen (fc - G->vr_ars_fc) > 0.00999999978f) && (G->time < G->vr_ars_settle))
		{
			G->vr_ars_fc = fc;
			return 1.0f;
		}
		glm::vec3 out = qc::VR_ARS_Line (Ent (e), i);
		if (qveq (out, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			if (w == 0.0f)
			{
				G->vr_ars_noline = G->vr_ars_noline + 1.0f;
				qc::VR_Test_Print (
				    Str (QI (bi::sprintf (qstr::agarmor_shot_test_kind_g_piece_2, b, i, G->vr_ars_why).bits ())));
			}
			G->vr_ars_n = G->vr_ars_n + 1.0f;
			continue;
		}
		// (the face point VR_ARS_Line found a clear line to)
		glm::vec3 at = G->vr_ars_lineat;
		G->vr_ars_at = at;
		G->vr_ars_fc = bi::limbpiece (Ent (e), i, 14.0f);
		G->vr_ars_fc0 = QV (OFS_RETURN);
		G->vr_ars_dir = glm::vec3 (0.0f, 0.0f, 0.0f) - out;
		G->vr_ars_targ = Ent (e);
		G->vr_ars_h0 = E (e)->health;
		G->vr_ars_hp0 = qc::VR_ARS_Pool (Ent (e));
		G->vr_ars_m0 = E (e)->vr_ar_mask;
		G->vr_ars_shots0 = G->vr_ar_shots;
		G->vr_ar_shot_ent = G->world;
		G->vr_proj_target = G->world;
		G->vr_ars_proj = G->world;
		{
			const SelfScope selfScope2 {Ent (p)};
			if (w <= 1.0f)
			{
				G->vr_pellet_damage = w == 0.0f ? 4.0f : 35.0f;
				qc::FireBulletsImpl (1.0f,
				                     glm::vec3 (0.0f, 0.0f, 0.0f) - out,
				                     glm::vec3 (0.0f, 0.0f, 0.0f),
				                     at + (out * 48.0f),
				                     96.0f,
				                     0.0f);
				G->vr_pellet_damage = G->vr_ars_pdmg;
			}
			else if (w == 2.0f)
			{
				G->vr_ars_proj = qc::launch_spike (at + (out * 44.0f), glm::vec3 (0.0f, 0.0f, 0.0f) - out);
			}
			else if (w == 3.0f)
			{
				G->vr_ars_proj = qc::launch_plasma (game::self (), at + (out * 44.0f), glm::vec3 (0.0f, 0.0f, 0.0f) - out);
				const SelfScope selfScope3 (G->vr_ars_proj);
				qc::PlasmaLaunch (game::self ());
			}
			else
			{
				G->vr_ars_proj = qc::VR_LaunchRocket (Ent (p), at + (out * 44.0f), glm::vec3 (0.0f, 0.0f, 0.0f) - out);
			}
		}
		// (a projectile that never lands: given up, a miss)
		G->vr_ars_until = G->time + 2.0f;
		if (!(G->vr_ars_proj == G->world))
			break;
		qc::VR_ARS_Judge ();
		G->vr_ars_n = G->vr_ars_n + 1.0f;
	}
	// (hitscan: judged at once; the next shot this frame too)
	return 1.0f;
	return 0.0f;
}

// vr_agarmor_shot_test.qc:332
void VR_ARS_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_End);
	float t1 = F (85777); // (read before written on a path: the VM's slot)
	float t0;
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_ars_rule).bits ())));
	bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_ars_dtime).bits ())));
	G->vr_pellet_damage = G->vr_ars_pdmg;
	if (G->vr_ars_busy == 11.0f)
	{
		bi::cvar_set (qstr::vr_ragdoll_active, Str (QI (bi::ftos (G->vr_ars_ragact).bits ())));
		bi::cvar_set (qstr::vr_shot_push, Str (QI (bi::ftos (G->vr_ars_push).bits ())));
		bi::tune_set (qstr::vr_shot_push_speed, Str (QI (bi::ftos (G->vr_ars_pspeed).bits ())));
	}
	if (G->vr_ars_busy == 10.0f)
	{
		bi::cvar_set (qstr::vr_hit_react, Str (QI (bi::ftos (G->vr_ars_react).bits ())));
		int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
		t0 = (E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_GODMODE)) + G->vr_ars_god;
		t1 = QF (QCPP_ADDRESS (pl, fld::flags, 322834));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		int e = qc::VR_ARS_Body (i).ofs ();
		t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = E (e)->modelindex != 0.0f;
		}
		if (t0 && t1)
		{
			bi::remove (Ent (e));
		}
		i = i + 1.0f;
	}
	G->vr_ars_e3 = G->world;
	G->vr_ars_e2 = G->world;
	G->vr_ars_e1 = G->world;
	G->vr_ars_e0 = G->world;
	G->vr_ars_busy = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_agarmor_shot_test.qc:366
glm::vec3 VR_ARS_PartsVel (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_PartsVel);
	glm::vec3 v = glm::vec3 (0.0f, 0.0f, 0.0f);
	float bone = 0.0f;
	while (frame.turn () && (bone < 32.0f))
	{
		v = v + bi::limbplace (e, bone, 2.0f);
		bone = bone + 1.0f;
	}
	return v;
}

// vr_agarmor_shot_test.qc:377
void VR_ARS_Frame (float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Frame);
	float t0;
	glm::vec3 ternary, v0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (request != 0.0f)
	{
		qc::VR_Test_BeginFlags (qstr::agarmor_shot_test, qk::VR_TEST_LOUD);
		G->vr_ars_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		G->vr_ars_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
		G->vr_ars_pdmg = G->vr_pellet_damage;
		bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
		bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n0_5);
		G->vr_ars_busy = request;
		G->vr_ars_step = 0.0f;
		G->vr_ars_n = 0.0f;
		G->vr_ars_fails = 0.0f;
		G->vr_ars_noline = 0.0f;
		G->vr_ars_missed = 0.0f;
		G->vr_ars_until = G->time + 8.0f;
		if (request == 10.0f)
		{
			// (VR_ARS_Fire spawns each kind in turn)
			G->vr_ars_kind = -1.0f;
			G->vr_ars_settle_n = -1.0f;
			G->vr_ars_react = qbi::cvar_hget (G->cvarh_vr_hit_react);
			bi::cvar_set (qstr::vr_hit_react, qstr::n0);
			G->vr_ars_god = (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
			G->vr_ars_t0 = G->time;
			// (their poses first drawn)
			return;
		}
		if (request == 11.0f)
		{
			G->vr_ars_e1 = qc::VR_ART_SpawnKind (Ent (p), 60.0f, 0.0f, 120.0f);
			// (worn as it spawns, as a map's; off for its death: step 0)
			qc::VR_AgArmor_Give (G->vr_ars_e1, 3.0f, 1023.0f);
			G->vr_ars_ragact = qbi::cvar_hget (G->cvarh_vr_ragdoll_active);
			bi::cvar_set (qstr::vr_ragdoll_active, qstr::n0);
			G->vr_ars_push = qbi::cvar_hget (G->cvarh_vr_shot_push);
			G->vr_ars_pspeed = qbi::cvar_hget (G->cvarh_vr_shot_push_speed);
			bi::cvar_set (qstr::vr_shot_push, Str (QI (bi::ftos (qbi::max_ (1.0f, G->vr_ars_push) * 100.0f).bits ())));
			bi::tune_set (qstr::vr_shot_push_speed,
			              Str (QI (bi::ftos (qbi::max_ (1.0f, G->vr_ars_pspeed) * 100.0f).bits ())));
			G->vr_ars_until = G->time + 15.0f;
			// (their poses first drawn)
			return;
		}
		G->vr_ars_e0 = qc::VR_ART_SpawnKind (Ent (p), 0.0f, 0.0f, 96.0f);
		qc::VR_ARS_Still (G->vr_ars_e0);
		G->vr_ars_e0.set (&qfields::health, 100.0f);
		// (their poses first drawn)
		return;
	}
	if (G->vr_ars_busy == 10.0f)
	{
		if (G->vr_ars_proj != G->world)
		{
			if ((G->vr_proj_target == G->world) && (E (G->vr_ars_proj)->modelindex != 0.0f) && (G->time < G->vr_ars_until))
			{
				G->vr_ars_pre = E (G->vr_ars_targ)->origin;
				G->vr_ars_fc = bi::limbpiece (G->vr_ars_targ,
				                              qbi::floor (G->vr_ars_n / 5.0f) - (qbi::floor (G->vr_ars_n / 50.0f) * 10.0f),
				                              14.0f);
				// (in flight)
				return;
			}
			if ((G->vr_proj_target == G->world) && (E (G->vr_ars_proj)->modelindex != 0.0f))
			{
				float gb = qbi::floor (G->vr_ars_n / 50.0f);
				float gi = qbi::floor (G->vr_ars_n / 5.0f) - (gb * 10.0f);
				G->vr_ars_missed = G->vr_ars_missed + 1.0f;
				I (OFS_RETURN) = qc::VR_ARS_WeaponName (G->vr_ars_n - (qbi::floor (G->vr_ars_n / 5.0f) * 5.0f)).id ();
				qc::VR_Test_Print (Str (QI (
				    bi::sprintf (qstr::agarmor_shot_test_kind_g_piece_3, gb, gi, F (OFS_RETURN), E (G->vr_ars_proj)->origin - G->vr_ars_at)
				        .bits ())));
				bi::remove (G->vr_ars_proj);
			}
			else
			{
				qc::VR_ARS_Judge ();
			}
			G->vr_ars_n = G->vr_ars_n + 1.0f;
			// (judged: the next shot may wait for its pose to settle first)
			G->vr_ars_proj = G->world;
		}
		if (qc::VR_ARS_Fire () != 0.0f)
		{
			return;
		}
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_g_shots_g, G->vr_ars_n, G->vr_ars_fails, G->vr_ars_noline).bits ())));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_g_projectiles_missed, G->vr_ars_missed, G->time - G->vr_ars_t0).bits ())));
		t0 = G->vr_ars_noline <= 4.0f;
		bi::sprintf (qstr::a_clear_line_to_most_plates, G->vr_ars_noline);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->vr_ars_missed <= 12.0f;
		bi::sprintf (qstr::most_projectiles_met_the_body_g, G->vr_ars_missed);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_ARS_End ();
		return;
	}
	if (G->vr_ars_busy == 11.0f)
	{
		int b = G->vr_ars_e1.ofs ();
		if (G->vr_ars_step == 0.0f)
		{
			qc::VR_AgArmor_Give (Ent (b), 0.0f, 0.0f);
			Ent (b).set (&qfields::health, 1.0f);
			qc::T_Damage (Ent (b), Ent (p), Ent (p), 5.0f);
			t0 = E (b)->health <= 0.0f;
			bi::sprintf (qstr::killed_health_g, E (b)->health);
			qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
			G->vr_ars_step = 1.0f;
			return;
		}
		if (G->vr_ars_step == 1.0f)
		{
			glm::vec3 pb = bi::limbpiece (Ent (b), 6.0f, 14.0f);
			G->vr_ars_bone1 = bi::ragdollbone (Ent (b), pb);
			float ready = bi::isragdoll (Ent (b)) && ((E (b)->vr_corpse == 2.0f) || E (b)->vr_corpse_dying) &&
			              (qbi::vlen (bi::limbplace (Ent (b), G->vr_ars_bone1, 2.0f)) < 8.0f);
			if ((!ready) && (G->time < G->vr_ars_until))
			{
				return;
			}
			if (!QI (ready))
			{
				bi::sprintf (qstr::timed_out_the_ragdoll_at_rest, G->vr_ars_n);
				qc::VR_ART_Check (0.0f, Str (QI (F (OFS_RETURN))));
				qc::VR_ARS_End ();
				return;
			}
			if (G->vr_ars_n == 1.0f)
			{
				// (the second shot: its plates on, on its ragdoll)
				qc::VR_AgArmor_Give (Ent (b), 3.0f, 1023.0f);
				if (qbi::cvar_hget (G->cvarh_vr_agarmor_debug) != 0.0f)
				{
					// (the debug view on the ragdoll at rest: Debug > Show Armour Plates)
					bi::localcmd (qstr::screenshot_nl);
				}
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
			pb = lineAt;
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
			G->vr_ars_v1 = qc::VR_ARS_PartsVel (Ent (b));
			G->vr_ars_hp0 = qc::VR_ARS_Pool (Ent (b));
			float sb = qc::VR_AgArmor_PushScale (Ent (b), pb, G->vr_ars_dir);
			float want = G->vr_ars_n == 1.0f ? qbi::cvar_hget (G->cvarh_vr_agarmor_impulse) : 1.0f;
			t0 = sb == want;
			bi::sprintf (qstr::shot_g_the_push_s_scale, G->vr_ars_n, sb, want);
			qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
			{
				const SelfScope selfScope {Ent (p)};
				G->vr_pellet_damage = 6.0f;
				qc::FireBulletsImpl (1.0f, G->vr_ars_dir, glm::vec3 (0.0f, 0.0f, 0.0f), pb - (G->vr_ars_dir * 48.0f), 96.0f, 0.0f);
				G->vr_pellet_damage = G->vr_ars_pdmg;
			}
			G->vr_ars_step = 2.0f;
			return;
		}
		QSETV (OFS_RETURN, qc::VR_ARS_PartsVel (Ent (b)));
		float g_ = qdot (QV (OFS_RETURN) - G->vr_ars_v1, G->vr_ars_dir);
		if (G->vr_ars_n == 0.0f)
		{
			// (the bare thigh's)
			G->vr_ars_h0 = g_;
			G->vr_ars_n = 1.0f;
			G->vr_ars_step = 1.0f;
			G->vr_ars_until = G->time + 15.0f;
			return;
		}
		float k = qbi::cvar_hget (G->cvarh_vr_agarmor_impulse);
		t0 = g_ / qbi::max_ (0.00999999978f, G->vr_ars_h0);
		float t90 = qc::VR_ARS_Pool (Ent (b));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::agarmor_shot_test_the_parts_gain, G->vr_ars_h0, g_, t0, k, G->vr_ars_hp0 - t90).bits ())));
		float t91 = qc::VR_ARS_Pool (Ent (b));
		qc::VR_ART_Check (float ((G->vr_ars_hp0 - t91) > 0.0f), qstr::the_armoured_thigh_s_plate_took);
		qc::VR_ARS_End ();
		return;
	}
	int g__77517 = G->vr_ars_e0.ofs ();
	if (G->vr_ars_step == 0.0f)
	{
		bi::makevectors (E (p)->angles);
		glm::vec3 from = E (p)->origin + E (p)->view_ofs;
		glm::vec3 to = (E (g__77517)->absmin + E (g__77517)->absmax) * 0.5f;
		G->vr_ars_proj = qc::VR_AgArmor_DebrisAt (Ent (g__77517),
		                                          0.0f,
		                                          from + (qbi::normalize (to - from) * 32.0f),
		                                          glm::vec3 (0.0f, 0.0f, 0.0f),
		                                          glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->vr_ars_proj == G->world)
		{
			qc::VR_ART_Check (0.0f, qstr::a_plate_s_debris_made);
			qc::VR_ARS_End ();
			return;
		}
		t0 = bi::propvalue (G->vr_ars_proj, qstr::melee_dmg) > 0.0f;
		int t1 = QI (bi::propvalue (G->vr_ars_proj, qstr::melee_dmg));
		bi::propvalue (G->vr_ars_proj, qstr::mass);
		bi::sprintf (qstr::a_plate_in_the_fist_has, t1, F (OFS_RETURN));
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		{
			const SelfScope selfScope2 {Ent (p)};
			qc::VR_Carry_Throw (game::self (), G->vr_ars_proj, qbi::normalize (to - from) * 700.0f);
		}
		G->vr_ars_h0 = E (g__77517)->health;
		G->vr_ars_step = 1.0f;
		G->vr_ars_until = G->time + 2.0f;
		return;
	}
	if ((E (g__77517)->health >= G->vr_ars_h0) && (G->time < G->vr_ars_until))
	{
		return;
	}
	t0 = E (g__77517)->health < G->vr_ars_h0;
	bi::sprintf (qstr::the_thrown_plate_hurt_the_grunt, G->vr_ars_h0 - E (g__77517)->health);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ARS_End ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
