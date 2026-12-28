// vr_crouch_test.cpp -- the game code of QuakeC's vr_crouch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/weapons.h"
#include "gview/vr_crouch_test.h"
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
constexpr int VR_CrouchTest_Run = 4436;
constexpr int VR_CrouchTest_Frame = 4437;
constexpr int VR_SphitTest_Run = 4438;
constexpr int VR_SphitTest_RemoveWall = 4439;
constexpr int VR_SphitTest_Lean = 4440;
constexpr int VR_SphitTest_Wall = 4441;
constexpr int VR_SphitDps_End = 4442;
constexpr int VR_SphitDps_Frame = 4443;
constexpr int VR_SphitTest_Frame = 4444;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crouchtest_crouched_g_eye_1f_aim {60477}; // "crouchtest: crouched %g eye %.1f aim %.1f damage %g from ..."
constexpr game::StrImm crouchtest_no_grunt_nl {60476}; // "crouchtest: no grunt\n"
constexpr game::StrImm hidden_behind_the_wall_takes_nothing {60497}; // "hidden behind the wall takes nothing"
constexpr game::StrImm leaning_from_cover_is_shot_at {60496}; // "leaning from cover is shot at"
constexpr game::StrImm leaning_from_cover_takes_less_than {60495}; // "leaning from cover takes less than standing in the open"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {60482}; // "*1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm sphit_hits_g_of_g_nl {60480}; // "sphit: hits %g of %g\n"
constexpr game::StrImm sphit_no_grunt_nl {60478}; // "sphit: no grunt\n"
constexpr game::StrImm sphitlean {60494}; // "sphitlean"
constexpr game::StrImm sphitlean_case_g_dps_2f_damage {60491}; // "sphitlean: case %g dps %.2f (damage %g in %g s, %g shots ..."
constexpr game::StrImm sphitlean_case_g_head_1f_right {60499}; // "sphitlean: case %g head %.1f right; points showing %g of 7\n"
constexpr game::StrImm sphitlean_dps_open_2f_lean_2f {60493}; // "sphitlean: dps open %.2f lean %.2f hidden %.2f (lean %.0f..."
constexpr game::StrImm sphitlean_edge_g_hits_g_of {60490}; // "sphitlean: edge %g hits %g of %g (head %.1f right %.1f up..."
constexpr game::StrImm sphitlean_no_grunt_nl {60486}; // "sphitlean: no grunt\n"
constexpr game::StrImm sphitwall {60481}; // "sphitwall"
constexpr game::StrImm vr_crouch_test {51793}; // "vr_crouch_test"
constexpr game::StrImm vr_mock_hand_head_0_1 {60492}; // "vr_mock_hand head 0 1.6 0\n"
constexpr game::StrImm vr_mock_hand_head_0_3 {60498}; // "vr_mock_hand head 0.3 1.6 0\n"
constexpr game::StrImm vr_sphit_test {53201}; // "vr_sphit_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_crouch_test.qc:11
void VR_CrouchTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrouchTest_Run);
	float n = qbi::cvar_hget (G->cvarh_vr_crouch_test);
	int player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (player == G->world.ofs ())
	{
		return;
	}
	float yaw = E (player)->v_viewangle.y;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 from = E (player)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::traceline (from, from + (fwd * 280.0f), 1.0f, Ent (player));
	glm::vec3 at = (G->trace_endpos - (fwd * 32.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	int oldself = G->self.ofs ();
	int grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	G->self = Ent (oldself);
	if (!grunt)
	{
		bi::bprint (qstr::crouchtest_no_grunt_nl);
		return;
	}
	QSETF (grunt, fld::angles_y, 323372, yaw + 180.0f);
	float health0 = E (player)->health;
	float armor0 = E (player)->armorvalue;
	Ent (player).set (&qfields::health, 10000.0f);
	Ent (player).set (&qfields::armorvalue, 0.0f);
	float aim = 0.0f;
	G->self = Ent (grunt);
	game::self ().set (&qfields::enemy, Ent (player));
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		bi::makevectors (E (G->self)->angles);
		// army_fire's aim (without its lead)
		glm::vec3 dir = qbi::normalize (E (player)->origin - E (G->self)->origin);
		glm::vec3 src = E (G->self)->origin + (G->v_forward * 10.0f);
		src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
		glm::vec3 d = qc::VR_Crate_ShotAim (src, dir, Ent (player));
		glm::vec3 flat = d;
		flat.z = 0.0f;
		glm::vec3 to = E (player)->origin - src;
		to.z = 0.0f;
		aim = (src.z + ((d.z * qbi::vlen (to)) / qbi::max_ (0.00100000005f, qbi::vlen (flat)))) - E (player)->absmin.z;
		qc::EnemyFireBullets (1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f));
		i = i + 1.0f;
	}
	G->self = Ent (oldself);
	float took = 10000.0f - E (player)->health;
	Ent (player).set (&qfields::health, health0);
	Ent (player).set (&qfields::armorvalue, armor0);
	bi::remove (Ent (grunt));
	float ternary = qveq (E (player)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f))
	                    ? 0.0f
	                    : E (player)->headpos.z - E (player)->absmin.z;
	float eye = ternary;
	// VRHasBit(player.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0, eye, aim, took, n));
	bi::bprint (bi::sprintf (qstr::crouchtest_crouched_g_eye_1f_aim,
	                         !((!(float)((int)E (player)->vrbits0 & (int)8388608.0f)) != 0.0f) ? 1.0f : 0.0f,
	                         eye,
	                         aim,
	                         took,
	                         n));
}

// vr_crouch_test.qc:65
void VR_CrouchTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrouchTest_Frame);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_crouch_test)))
	{
		return;
	}
	qc::VR_CrouchTest_Run ();
	bi::cvar_set (qstr::vr_crouch_test, qstr::n0);
}

// vr_crouch_test.qc:78
void VR_SphitTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Run);
	int player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (player == G->world.ofs ())
	{
		return;
	}
	float yaw = E (player)->v_viewangle.y;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 from = E (player)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::traceline (from, from + (fwd * 280.0f), 1.0f, Ent (player));
	glm::vec3 at = (G->trace_endpos - (fwd * 32.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	int oldself = G->self.ofs ();
	int grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	G->self = Ent (oldself);
	if (!grunt)
	{
		bi::bprint (qstr::sphit_no_grunt_nl);
		return;
	}
	QSETF (grunt, fld::angles_y, 323512, yaw + 180.0f);
	float health0 = E (player)->health;
	float armor0 = E (player)->armorvalue;
	float hits = 0.0f;
	float shots = 0.0f;
	G->self = Ent (grunt);
	game::self ().set (&qfields::enemy, Ent (player));
	bi::makevectors (E (G->self)->angles);
	glm::vec3 side = G->v_right;
	float dy = -24.0f;
	while (frame.turn () && (dy <= 24.0f))
	{
		float dz = -24.0f;
		while (frame.turn () && (dz <= 40.0f))
		{
			Ent (player).set (&qfields::health, 10000.0f);
			Ent (player).set (&qfields::armorvalue, 0.0f);
			bi::makevectors (E (G->self)->angles);
			glm::vec3 src = E (G->self)->origin + (G->v_forward * 10.0f);
			src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
			glm::vec3 aimat = E (player)->origin + (side * dy);
			aimat.z = aimat.z + dz;
			qc::EnemyFireBullets (1.0f, qbi::normalize (aimat - src), glm::vec3 (0.0f, 0.0f, 0.0f));
			if (E (player)->health < 10000.0f)
			{
				hits = hits + 1.0f;
			}
			shots = shots + 1.0f;
			dz = dz + 4.0f;
		}
		dy = dy + 3.0f;
	}
	G->self = Ent (oldself);
	Ent (player).set (&qfields::health, health0);
	Ent (player).set (&qfields::armorvalue, armor0);
	bi::remove (Ent (grunt));
	bi::bprint (bi::sprintf (qstr::sphit_hits_g_of_g_nl, hits, shots));
}

// vr_crouch_test.qc:137
void VR_SphitTest_RemoveWall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_RemoveWall);
	int w = bi::find (G->world, fld::classname, qstr::sphitwall).ofs ();
	while (frame.turn () && w)
	{
		bi::remove (Ent (w));
		w = bi::find (Ent (w), fld::classname, qstr::sphitwall).ofs ();
	}
}

// vr_crouch_test.qc:145
void VR_SphitTest_Lean (float edge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Lean);
	int player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (player == G->world.ofs ())
	{
		return;
	}
	float k = 0.0f;
	while (frame.turn () && (k < 6.0f))
	{
		int wall = bi::spawn ().ofs ();
		Ent (wall).set (&qfields::classname, qstr::sphitwall);
		bi::setmodel (Ent (wall), qstr::n1);
		Ent (wall).set (&qfields::solid, qk::SOLID_BSP);
		Ent (wall).set (&qfields::movetype, qk::MOVETYPE_PUSH);
		glm::vec3 o = E (player)->origin;
		o.x = ((E (player)->origin.x + edge) - E (wall)->maxs.x) - (48.0f * k);
		o.y = (E (player)->origin.y + 60.0f) - E (wall)->mins.y;
		o.z = (E (player)->origin.z - 24.0f) - E (wall)->mins.z;
		bi::setorigin (Ent (wall), o);
		k = k + 1.0f;
	}
	glm::vec3 at = E (player)->origin + glm::vec3 (0.0f, 280.0f, 0.0f);
	at.z = E (player)->origin.z - 24.0f;
	int oldself = G->self.ofs ();
	int grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	G->self = Ent (oldself);
	if (!grunt)
	{
		qc::VR_SphitTest_RemoveWall ();
		bi::bprint (qstr::sphitlean_no_grunt_nl);
		return;
	}
	QSETF (grunt, fld::angles_y, 323650, 270.0f);
	G->self = Ent (grunt);
	game::self ().set (&qfields::enemy, Ent (player));
	float sees = qc::visible (game::self (), Ent (player));
	float health0 = E (player)->health;
	float armor0 = E (player)->armorvalue;
	float hits = 0.0f;
	float shots = 0.0f;
	float dx = -24.0f;
	while (frame.turn () && (dx <= 24.0f))
	{
		float dz = -24.0f;
		while (frame.turn () && (dz <= 40.0f))
		{
			Ent (player).set (&qfields::health, 10000.0f);
			Ent (player).set (&qfields::armorvalue, 0.0f);
			glm::vec3 src = E (G->self)->origin + glm::vec3 (0.0f, -10.0f, 0.0f);
			src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
			glm::vec3 aimat = E (player)->origin + (glm::vec3 (1.0f, 0.0f, 0.0f) * dx);
			aimat.z = aimat.z + dz;
			qc::EnemyFireBullets (1.0f, qbi::normalize (aimat - src), glm::vec3 (0.0f, 0.0f, 0.0f));
			if (E (player)->health < 10000.0f)
			{
				hits = hits + 1.0f;
			}
			shots = shots + 1.0f;
			dz = dz + 4.0f;
		}
		dx = dx + 3.0f;
	}
	G->self = Ent (oldself);
	Ent (player).set (&qfields::health, health0);
	Ent (player).set (&qfields::armorvalue, armor0);
	bi::remove (Ent (grunt));
	qc::VR_SphitTest_RemoveWall ();
	float t6 = E (player)->headpos.x - E (player)->origin.x;
	bi::bprint (
	    bi::sprintf (qstr::sphitlean_edge_g_hits_g_of, edge, hits, shots, t6, E (player)->headpos.z - E (player)->origin.z, sees));
}

// vr_crouch_test.qc:229
void VR_SphitTest_Wall (Ent player, float edge, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Wall);
	float k = 0.0f;
	while (frame.turn () && (k < 6.0f))
	{
		int wall = bi::spawn ().ofs ();
		Ent (wall).set (&qfields::classname, qstr::sphitwall);
		bi::setmodel (Ent (wall), qstr::n1);
		Ent (wall).set (&qfields::solid, qk::SOLID_BSP);
		Ent (wall).set (&qfields::movetype, qk::MOVETYPE_PUSH);
		glm::vec3 o = E (player)->origin;
		o.x = ((E (player)->origin.x + edge) - E (wall)->maxs.x) - (48.0f * k);
		o.y = (E (player)->origin.y + ahead) - E (wall)->mins.y;
		o.z = (E (player)->origin.z - 24.0f) - E (wall)->mins.z;
		bi::setorigin (Ent (wall), o);
		k = k + 1.0f;
	}
}

// vr_crouch_test.qc:246
void VR_SphitDps_End (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitDps_End);
	float ternary;
	if (G->vr_sphitdps_grunt)
	{
		bi::remove (G->vr_sphitdps_grunt);
		G->vr_sphitdps_grunt = G->world;
	}
	qc::VR_SphitTest_RemoveWall ();
	float dps = G->vr_sphitdps_dmg / qk::VR_SPHITDPS_SECS;
	bi::bprint (bi::sprintf (qstr::sphitlean_case_g_dps_2f_damage,
	                         G->vr_sphitdps_case,
	                         dps,
	                         G->vr_sphitdps_dmg,
	                         qk::VR_SPHITDPS_SECS,
	                         G->vr_lean_reaims - G->vr_sphitdps_reaims0));
	if (G->vr_sphitdps_case == 1.0f)
	{
		G->vr_sphitdps_open = dps;
	}
	else if (G->vr_sphitdps_case == 2.0f)
	{
		G->vr_sphitdps_lean = dps;
	}
	else
	{
		G->vr_sphitdps_hidden = dps;
	}
	G->vr_sphitdps_case = G->vr_sphitdps_case + 1.0f;
	G->vr_sphitdps_frame = 0.0f;
	if (G->vr_sphitdps_case <= 3.0f)
	{
		return;
	}
	G->vr_sphitdps_case = 0.0f;
	bi::localcmd (qstr::vr_mock_hand_head_0_1);
	if (G->vr_sphitdps_open > 0.0f)
	{
		ternary = (100.0f * G->vr_sphitdps_lean) / G->vr_sphitdps_open;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::bprint (
	    bi::sprintf (qstr::sphitlean_dps_open_2f_lean_2f, G->vr_sphitdps_open, G->vr_sphitdps_lean, G->vr_sphitdps_hidden, ternary));
	qc::VR_Test_BeginFlags (qstr::sphitlean, qk::VR_TEST_LOUD);
	qc::VR_Test_Check (float (G->vr_sphitdps_open > G->vr_sphitdps_lean), qstr::leaning_from_cover_takes_less_than);
	qc::VR_Test_Check (float (G->vr_sphitdps_lean > 0.0f), qstr::leaning_from_cover_is_shot_at);
	qc::VR_Test_Check (float (G->vr_sphitdps_hidden == 0.0f), qstr::hidden_behind_the_wall_takes_nothing);
	qc::VR_Test_Verdict ();
}

// vr_crouch_test.qc:277
void VR_SphitDps_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitDps_Frame);
	int player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if ((!G->vr_sphitdps_case) || (player == G->world.ofs ()))
	{
		return;
	}
	if (G->vr_sphitdps_frame == 0.0f)
	{
		bi::localcmd (
		    Str (G->vr_sphitdps_case == 2.0f ? qstr::vr_mock_hand_head_0_3.id () : qstr::vr_mock_hand_head_0_1.id ()));
		G->vr_sphitdps_reaims0 = G->vr_lean_reaims;
	}
	G->vr_sphitdps_frame = G->vr_sphitdps_frame + 1.0f;
	if (G->vr_sphitdps_frame < qk::VR_SPHITDPS_SETTLE)
	{
		return;
	}
	if (G->vr_sphitdps_frame == qk::VR_SPHITDPS_SETTLE)
	{
		if (G->vr_sphitdps_case >= 2.0f)
		{
			qc::VR_SphitTest_Wall (Ent (player), qk::VR_SPHITDPS_EDGE, 20.0f);
		}
		G->vr_sphitdps_spot = E (player)->origin + glm::vec3 (0.0f, 280.0f, 0.0f);
		G->vr_sphitdps_spot.z = E (player)->origin.z - 24.0f;
		int oldself = G->self.ofs ();
		G->vr_sphitdps_grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, G->vr_sphitdps_spot, 270.0f);
		G->self = Ent (oldself);
		if (!G->vr_sphitdps_grunt)
		{
			bi::bprint (qstr::sphitlean_no_grunt_nl);
			G->vr_sphitdps_case = 3.0f;
			qc::VR_SphitDps_End (Ent (player));
			return;
		}
		G->vr_sphitdps_spot = E (G->vr_sphitdps_grunt)->origin;
		G->self = G->vr_sphitdps_grunt;
		game::self ().set (&qfields::enemy, Ent (player));
		qc::FoundTarget (game::self ());
		G->self = Ent (oldself);
		Ent (player).set (&qfields::health, 1000.0f);
		Ent (player).set (&qfields::armorvalue, 0.0f);
		G->vr_sphitdps_dmg = 0.0f;
		G->vr_sphitdps_t0 = G->time;
		G->vr_sphitdps_grunt.set (&qfields::vr_lean_seen, -10.0f);
		bi::playerbodypoint (Ent (player), 0.0f);
		float t0 = qdot (QV (OFS_RETURN) - E (player)->origin, glm::vec3 (1.0f, 0.0f, 0.0f));
		float t1 = 7.0f * qc::VR_Lean_Scan (G->vr_sphitdps_grunt,
		                                    Ent (player),
		                                    E (G->vr_sphitdps_grunt)->origin + E (G->vr_sphitdps_grunt)->view_ofs);
		bi::bprint (bi::sprintf (qstr::sphitlean_case_g_head_1f_right, G->vr_sphitdps_case, t0, t1));
		return;
	}
	if (G->vr_sphitdps_grunt)
	{
		bi::setorigin (G->vr_sphitdps_grunt, G->vr_sphitdps_spot);
		G->vr_sphitdps_grunt.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (E (player)->health < 1000.0f)
	{
		G->vr_sphitdps_dmg = (G->vr_sphitdps_dmg + 1000.0f) - E (player)->health;
		Ent (player).set (&qfields::health, 1000.0f);
	}
	if ((((G->time - G->vr_sphitdps_t0) >= qk::VR_SPHITDPS_SECS) || QCPP_ENOT (G->vr_sphitdps_grunt)) ||
	    E (G->vr_sphitdps_grunt)->health <= 0.0f)
	{
		qc::VR_SphitDps_End (Ent (player));
	}
}

// vr_crouch_test.qc:344
void VR_SphitTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Frame);
	qc::VR_SphitDps_Frame ();
	if (!QI (qbi::cvar_hget (G->cvarh_vr_sphit_test)))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_sphit_test) == 2.0f)
	{
		float e = -16.0f;
		while (frame.turn () && (e <= 16.0f))
		{
			qc::VR_SphitTest_Lean (e);
			e = e + 8.0f;
		}
		bi::cvar_set (qstr::vr_sphit_test, qstr::n0);
		// (then the damage per second: VR_SphitDps_Frame)
		G->vr_sphitdps_case = 1.0f;
		G->vr_sphitdps_frame = 0.0f;
		return;
	}
	qc::VR_SphitTest_Run ();
	bi::cvar_set (qstr::vr_sphit_test, qstr::n0);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
