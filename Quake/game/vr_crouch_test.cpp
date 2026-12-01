// vr_crouch_test.cpp -- the game code of QuakeC's vr_crouch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/weapons.h"
#include "gview/vr_crouch_test.h"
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
	float n, yaw, health0, armor0, aim, i, took, eye, ternary, ternary_77535, t0;
	int player, oldself, grunt;
	glm::vec3 fwd, from, at, dir, src, d, flat, to;
	// float n = cvar_hget(cvarh_vr_crouch_test);
	n = qbi::cvar_hget (G->cvarh_vr_crouch_test);
	// entity player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(player == world)
	if (player == G->world.ofs ())
	{
		// return;
		return;
	}
	// float yaw = player.v_viewangle_y;
	yaw = E (player)->v_viewangle.y;
	// makevectors('0 1 0' * yaw);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector from = player.origin + '0 0 16';
	from = E (player)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// traceline(from, from + fwd * 280, TRUE, player);
	bi::traceline (from, from + (fwd * 280.0f), G->TRUE_, Ent (player));
	// vector at = trace_endpos - fwd * 32 - '0 0 16';
	at = (G->trace_endpos - (fwd * 32.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity grunt = VR_Test_Spawn(player, 0, at, -1);
	grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// if(!grunt)
	if (!grunt)
	{
		// bprint("crouchtest: no grunt\n");
		bi::bprint (qstr::crouchtest_no_grunt_nl);
		// return;
		return;
	}
	// grunt.angles_y = yaw + 180;
	QSETF (grunt, fld::angles_y, 323372, yaw + 180.0f);
	// float health0 = player.health, armor0 = player.armorvalue;
	health0 = E (player)->health;
	armor0 = E (player)->armorvalue;
	// player.health = 10000;
	Ent (player).set (&qfields::health, 10000.0f);
	// player.armorvalue = 0;
	Ent (player).set (&qfields::armorvalue, 0.0f);
	// float aim = 0;
	aim = 0.0f;
	// self = grunt;
	G->self = Ent (grunt);
	// self.enemy = player;
	game::self ().set (&qfields::enemy, Ent (player));
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// vector dir = normalize(player.origin - self.origin); // army_fire's aim (without its lead)
		dir = qbi::normalize (E (player)->origin - E (G->self)->origin);
		// vector src = self.origin + v_forward * 10;
		src = E (G->self)->origin + (G->v_forward * 10.0f);
		// src_z = self.absmin_z + self.size_z * 0.7;
		src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
		// vector d = VR_Crate_ShotAim(src, dir, player);
		d = qc::VR_Crate_ShotAim (src, dir, Ent (player));
		// vector flat = d;
		flat = d;
		// flat_z = 0;
		flat.z = 0.0f;
		// vector to = player.origin - src;
		to = E (player)->origin - src;
		// to_z = 0;
		to.z = 0.0f;
		// aim = src_z + d_z * vlen(to) / max(0.001, vlen(flat)) - player.absmin_z;
		t0 = d.z * qbi::vlen (to);
		t0 = t0 / qbi::max_ (0.00100000005f, qbi::vlen (flat));
		aim = (src.z + t0) - E (player)->absmin.z;
		// EnemyFireBullets(1, dir, '0 0 0');
		qc::EnemyFireBullets (1.0f, dir, glm::vec3 (0.0f, 0.0f, 0.0f));
		// }
		i = i + 1.0f;
	}
	// self = oldself;
	G->self = Ent (oldself);
	// float took = 10000 - player.health;
	took = 10000.0f - E (player)->health;
	// player.health = health0;
	Ent (player).set (&qfields::health, health0);
	// player.armorvalue = armor0;
	Ent (player).set (&qfields::armorvalue, armor0);
	// remove(grunt);
	bi::remove (Ent (grunt));
	// float eye = player.headpos == '0 0 0' ? 0 : player.headpos_z - player.absmin_z;
	if (qveq (E (player)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = E (player)->headpos.z - E (player)->absmin.z;
	}
	eye = ternary;
	// VRHasBit(player.vrbits0, QVR_VRBITS0_CROUCHED) ? 1 : 0, eye, aim, took, n));
	if (!((!(float)((int)E (player)->vrbits0 & (int)8388608.0f)) != 0.0f))
	{
		ternary_77535 = 1.0f;
	}
	else
	{
		ternary_77535 = 0.0f;
	}
	bi::bprint (bi::sprintf (qstr::crouchtest_crouched_g_eye_1f_aim, ternary_77535, eye, aim, took, n));
	// };
}

// vr_crouch_test.qc:65
void VR_CrouchTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrouchTest_Frame);
	float t0;
	// if(!cvar_hget(cvarh_vr_crouch_test))
	t0 = qbi::cvar_hget (G->cvarh_vr_crouch_test);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// VR_CrouchTest_Run();
	qc::VR_CrouchTest_Run ();
	// cvar_set("vr_crouch_test", "0");
	bi::cvar_set (qstr::vr_crouch_test, qstr::n0);
	// };
}

// vr_crouch_test.qc:78
void VR_SphitTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Run);
	float yaw, health0, armor0, hits, shots, dy, dz;
	int player, oldself, grunt;
	glm::vec3 fwd, from, at, side, src, aimat;
	// entity player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(player == world)
	if (player == G->world.ofs ())
	{
		// return;
		return;
	}
	// float yaw = player.v_viewangle_y;
	yaw = E (player)->v_viewangle.y;
	// makevectors('0 1 0' * yaw);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector from = player.origin + '0 0 16';
	from = E (player)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// traceline(from, from + fwd * 280, TRUE, player);
	bi::traceline (from, from + (fwd * 280.0f), G->TRUE_, Ent (player));
	// vector at = trace_endpos - fwd * 32 - '0 0 16';
	at = (G->trace_endpos - (fwd * 32.0f)) - glm::vec3 (0.0f, 0.0f, 16.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity grunt = VR_Test_Spawn(player, 0, at, -1);
	grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// if(!grunt)
	if (!grunt)
	{
		// bprint("sphit: no grunt\n");
		bi::bprint (qstr::sphit_no_grunt_nl);
		// return;
		return;
	}
	// grunt.angles_y = yaw + 180;
	QSETF (grunt, fld::angles_y, 323512, yaw + 180.0f);
	// float health0 = player.health, armor0 = player.armorvalue;
	health0 = E (player)->health;
	armor0 = E (player)->armorvalue;
	// float hits = 0, shots = 0;
	hits = 0.0f;
	shots = 0.0f;
	// self = grunt;
	G->self = Ent (grunt);
	// self.enemy = player;
	game::self ().set (&qfields::enemy, Ent (player));
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// vector side = v_right;
	side = G->v_right;
	// for(float dy = -24; dy <= 24; dy = dy + 3)
	dy = -24.0f;
	for (;;)
	{
		frame.loop ();
		if (!(dy <= 24.0f))
			break;
		// for(float dz = -24; dz <= 40; dz = dz + 4)
		dz = -24.0f;
		for (;;)
		{
			frame.loop ();
			if (!(dz <= 40.0f))
				break;
			// player.health = 10000;
			Ent (player).set (&qfields::health, 10000.0f);
			// player.armorvalue = 0;
			Ent (player).set (&qfields::armorvalue, 0.0f);
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// vector src = self.origin + v_forward * 10;
			src = E (G->self)->origin + (G->v_forward * 10.0f);
			// src_z = self.absmin_z + self.size_z * 0.7;
			src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
			// vector aimat = player.origin + side * dy;
			aimat = E (player)->origin + (side * dy);
			// aimat_z = aimat_z + dz;
			aimat.z = aimat.z + dz;
			// EnemyFireBullets(1, normalize(aimat - src), '0 0 0');
			qc::EnemyFireBullets (1.0f, qbi::normalize (aimat - src), glm::vec3 (0.0f, 0.0f, 0.0f));
			// if(player.health < 10000)
			if (E (player)->health < 10000.0f)
			{
				// hits = hits + 1;
				hits = hits + 1.0f;
			}
			// shots = shots + 1;
			shots = shots + 1.0f;
			// }
			dz = dz + 4.0f;
		}
		// }
		dy = dy + 3.0f;
	}
	// self = oldself;
	G->self = Ent (oldself);
	// player.health = health0;
	Ent (player).set (&qfields::health, health0);
	// player.armorvalue = armor0;
	Ent (player).set (&qfields::armorvalue, armor0);
	// remove(grunt);
	bi::remove (Ent (grunt));
	// bprint(sprintf("sphit: hits %g of %g\n", hits, shots));
	bi::bprint (bi::sprintf (qstr::sphit_hits_g_of_g_nl, hits, shots));
	// };
}

// vr_crouch_test.qc:137
void VR_SphitTest_RemoveWall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_RemoveWall);
	int w;
	// for(entity w = find(world, classname, "sphitwall"); w; w = find(w, classname, "sphitwall"))
	w = bi::find (G->world, fld::classname, qstr::sphitwall).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!w)
			break;
		// remove(w);
		bi::remove (Ent (w));
		// }
		w = bi::find (Ent (w), fld::classname, qstr::sphitwall).ofs ();
	}
	// };
}

// vr_crouch_test.qc:145
void VR_SphitTest_Lean (float edge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Lean);
	float k, sees, health0, armor0, hits, shots, dx, dz, t6;
	int player, wall, oldself, grunt;
	glm::vec3 o, at, src, aimat;
	// entity player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(player == world)
	if (player == G->world.ofs ())
	{
		// return;
		return;
	}
	// for(float k = 0; k < 6; k = k + 1)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 6.0f))
			break;
		// entity wall = spawn();
		wall = bi::spawn ().ofs ();
		// wall.classname = "sphitwall";
		Ent (wall).set (&qfields::classname, qstr::sphitwall);
		// setmodel(wall, "*1");
		bi::setmodel (Ent (wall), qstr::n1);
		// wall.solid = SOLID_BSP;
		Ent (wall).set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// wall.movetype = MOVETYPE_PUSH;
		Ent (wall).set (&qfields::movetype, G->AID_PLASMA_);
		// vector o = player.origin;
		o = E (player)->origin;
		// o_x = player.origin_x + edge - wall.maxs_x - 48 * k;
		t6 = (E (player)->origin.x + edge) - E (wall)->maxs.x;
		o.x = t6 - (48.0f * k);
		// o_y = player.origin_y + 60 - wall.mins_y;
		o.y = (E (player)->origin.y + 60.0f) - E (wall)->mins.y;
		// o_z = player.origin_z - 24 - wall.mins_z;
		o.z = (E (player)->origin.z - 24.0f) - E (wall)->mins.z;
		// setorigin(wall, o);
		bi::setorigin (Ent (wall), o);
		// }
		k = k + 1.0f;
	}
	// vector at = player.origin + '0 280 0';
	at = E (player)->origin + glm::vec3 (0.0f, 280.0f, 0.0f);
	// at_z = player.origin_z - 24;
	at.z = E (player)->origin.z - 24.0f;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity grunt = VR_Test_Spawn(player, 0, at, -1);
	grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, at, -1.0f).ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// if(!grunt)
	if (!grunt)
	{
		// VR_SphitTest_RemoveWall();
		qc::VR_SphitTest_RemoveWall ();
		// bprint("sphitlean: no grunt\n");
		bi::bprint (qstr::sphitlean_no_grunt_nl);
		// return;
		return;
	}
	// grunt.angles_y = 270;
	QSETF (grunt, fld::angles_y, 323650, 270.0f);
	// self = grunt;
	G->self = Ent (grunt);
	// self.enemy = player;
	game::self ().set (&qfields::enemy, Ent (player));
	// float sees = visible(player);
	sees = qc::visible (game::self (), Ent (player));
	// float health0 = player.health, armor0 = player.armorvalue;
	health0 = E (player)->health;
	armor0 = E (player)->armorvalue;
	// float hits = 0, shots = 0;
	hits = 0.0f;
	shots = 0.0f;
	// for(float dx = -24; dx <= 24; dx = dx + 3)
	dx = -24.0f;
	for (;;)
	{
		frame.loop ();
		if (!(dx <= 24.0f))
			break;
		// for(float dz = -24; dz <= 40; dz = dz + 4)
		dz = -24.0f;
		for (;;)
		{
			frame.loop ();
			if (!(dz <= 40.0f))
				break;
			// player.health = 10000;
			Ent (player).set (&qfields::health, 10000.0f);
			// player.armorvalue = 0;
			Ent (player).set (&qfields::armorvalue, 0.0f);
			// vector src = self.origin + '0 -10 0';
			src = E (G->self)->origin + glm::vec3 (0.0f, -10.0f, 0.0f);
			// src_z = self.absmin_z + self.size_z * 0.7;
			src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
			// vector aimat = player.origin + '1 0 0' * dx;
			aimat = E (player)->origin + (glm::vec3 (1.0f, 0.0f, 0.0f) * dx);
			// aimat_z = aimat_z + dz;
			aimat.z = aimat.z + dz;
			// EnemyFireBullets(1, normalize(aimat - src), '0 0 0');
			qc::EnemyFireBullets (1.0f, qbi::normalize (aimat - src), glm::vec3 (0.0f, 0.0f, 0.0f));
			// if(player.health < 10000)
			if (E (player)->health < 10000.0f)
			{
				// hits = hits + 1;
				hits = hits + 1.0f;
			}
			// shots = shots + 1;
			shots = shots + 1.0f;
			// }
			dz = dz + 4.0f;
		}
		// }
		dx = dx + 3.0f;
	}
	// self = oldself;
	G->self = Ent (oldself);
	// player.health = health0;
	Ent (player).set (&qfields::health, health0);
	// player.armorvalue = armor0;
	Ent (player).set (&qfields::armorvalue, armor0);
	// remove(grunt);
	bi::remove (Ent (grunt));
	// VR_SphitTest_RemoveWall();
	qc::VR_SphitTest_RemoveWall ();
	// player.headpos_x - player.origin_x, player.headpos_z - player.origin_z, sees));
	t6 = E (player)->headpos.x - E (player)->origin.x;
	bi::bprint (
	    bi::sprintf (qstr::sphitlean_edge_g_hits_g_of, edge, hits, shots, t6, E (player)->headpos.z - E (player)->origin.z, sees));
	// };
}

// vr_crouch_test.qc:229
void VR_SphitTest_Wall (Ent player, float edge, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Wall);
	float k, t3;
	int wall;
	glm::vec3 o;
	// for(float k = 0; k < 6; k = k + 1)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 6.0f))
			break;
		// entity wall = spawn();
		wall = bi::spawn ().ofs ();
		// wall.classname = "sphitwall";
		Ent (wall).set (&qfields::classname, qstr::sphitwall);
		// setmodel(wall, "*1");
		bi::setmodel (Ent (wall), qstr::n1);
		// wall.solid = SOLID_BSP;
		Ent (wall).set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// wall.movetype = MOVETYPE_PUSH;
		Ent (wall).set (&qfields::movetype, G->AID_PLASMA_);
		// vector o = player.origin;
		o = E (player)->origin;
		// o_x = player.origin_x + edge - wall.maxs_x - 48 * k;
		t3 = (E (player)->origin.x + edge) - E (wall)->maxs.x;
		o.x = t3 - (48.0f * k);
		// o_y = player.origin_y + ahead - wall.mins_y;
		o.y = (E (player)->origin.y + ahead) - E (wall)->mins.y;
		// o_z = player.origin_z - 24 - wall.mins_z;
		o.z = (E (player)->origin.z - 24.0f) - E (wall)->mins.z;
		// setorigin(wall, o);
		bi::setorigin (Ent (wall), o);
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_crouch_test.qc:246
void VR_SphitDps_End (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitDps_End);
	float dps, ternary;
	// if(vr_sphitdps_grunt)
	if (G->vr_sphitdps_grunt)
	{
		// remove(vr_sphitdps_grunt);
		bi::remove (G->vr_sphitdps_grunt);
		// vr_sphitdps_grunt = world;
		G->vr_sphitdps_grunt = G->world;
	}
	// VR_SphitTest_RemoveWall();
	qc::VR_SphitTest_RemoveWall ();
	// float dps = vr_sphitdps_dmg / VR_SPHITDPS_SECS;
	dps = G->vr_sphitdps_dmg / G->VR_GREN_BOUNCE_;
	// vr_sphitdps_dmg, VR_SPHITDPS_SECS, vr_lean_reaims - vr_sphitdps_reaims0));
	bi::bprint (bi::sprintf (qstr::sphitlean_case_g_dps_2f_damage,
	                         G->vr_sphitdps_case,
	                         dps,
	                         G->vr_sphitdps_dmg,
	                         G->VR_GREN_BOUNCE_,
	                         G->vr_lean_reaims - G->vr_sphitdps_reaims0));
	// if(vr_sphitdps_case == 1) { vr_sphitdps_open = dps; }
	if (G->vr_sphitdps_case == 1.0f)
	{
		G->vr_sphitdps_open = dps;
		// else if(vr_sphitdps_case == 2) { vr_sphitdps_lean = dps; }
	}
	else if (G->vr_sphitdps_case == 2.0f)
	{
		G->vr_sphitdps_lean = dps;
		// else { vr_sphitdps_hidden = dps; }
	}
	else
	{
		G->vr_sphitdps_hidden = dps;
		// vr_sphitdps_case = vr_sphitdps_case + 1;
	}
	G->vr_sphitdps_case = G->vr_sphitdps_case + 1.0f;
	// vr_sphitdps_frame = 0;
	G->vr_sphitdps_frame = 0.0f;
	// if(vr_sphitdps_case <= 3)
	if (G->vr_sphitdps_case <= 3.0f)
	{
		// return;
		return;
	}
	// vr_sphitdps_case = 0;
	G->vr_sphitdps_case = 0.0f;
	// localcmd("vr_mock_hand head 0 1.6 0\n");
	bi::localcmd (qstr::vr_mock_hand_head_0_1);
	// vr_sphitdps_hidden, vr_sphitdps_open > 0 ? 100 * vr_sphitdps_lean / vr_sphitdps_open : 0));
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
	// VR_Test_BeginFlags("sphitlean", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::sphitlean, G->TRUE_);
	// VR_Test_Check(vr_sphitdps_open > vr_sphitdps_lean, "leaning from cover takes less than standing in the open");
	qc::VR_Test_Check (float (G->vr_sphitdps_open > G->vr_sphitdps_lean), qstr::leaning_from_cover_takes_less_than);
	// VR_Test_Check(vr_sphitdps_lean > 0, "leaning from cover is shot at");
	qc::VR_Test_Check (float (G->vr_sphitdps_lean > 0.0f), qstr::leaning_from_cover_is_shot_at);
	// VR_Test_Check(vr_sphitdps_hidden == 0, "hidden behind the wall takes nothing");
	qc::VR_Test_Check (float (G->vr_sphitdps_hidden == 0.0f), qstr::hidden_behind_the_wall_takes_nothing);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_crouch_test.qc:277
void VR_SphitDps_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitDps_Frame);
	float t0, t1;
	int player, ternary, oldself;
	// entity player = VR_Player();
	player = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!vr_sphitdps_case || player == world)
	if ((!G->vr_sphitdps_case) || (player == G->world.ofs ()))
	{
		// return;
		return;
	}
	// if(vr_sphitdps_frame == 0)
	if (G->vr_sphitdps_frame == 0.0f)
	{
		// localcmd(vr_sphitdps_case == 2 ? "vr_mock_hand head 0.3 1.6 0\n" : "vr_mock_hand head 0 1.6 0\n");
		if (G->vr_sphitdps_case == 2.0f)
		{
			ternary = qstr::vr_mock_hand_head_0_3.id ();
		}
		else
		{
			ternary = qstr::vr_mock_hand_head_0_1.id ();
		}
		bi::localcmd (Str (ternary));
		// vr_sphitdps_reaims0 = vr_lean_reaims;
		G->vr_sphitdps_reaims0 = G->vr_lean_reaims;
	}
	// vr_sphitdps_frame = vr_sphitdps_frame + 1;
	G->vr_sphitdps_frame = G->vr_sphitdps_frame + 1.0f;
	// if(vr_sphitdps_frame < VR_SPHITDPS_SETTLE)
	if (G->vr_sphitdps_frame < G->IID_EMPATHY_SHIELDS_)
	{
		// return;
		return;
	}
	// if(vr_sphitdps_frame == VR_SPHITDPS_SETTLE)
	if (G->vr_sphitdps_frame == G->IID_EMPATHY_SHIELDS_)
	{
		// if(vr_sphitdps_case >= 2)
		if (G->vr_sphitdps_case >= 2.0f)
		{
			// VR_SphitTest_Wall(player, VR_SPHITDPS_EDGE, 20);
			qc::VR_SphitTest_Wall (Ent (player), G->QVR_HS_RIGHT_UPPER_HOLSTER_, 20.0f);
		}
		// vr_sphitdps_spot = player.origin + '0 280 0';
		G->vr_sphitdps_spot = E (player)->origin + glm::vec3 (0.0f, 280.0f, 0.0f);
		// vr_sphitdps_spot_z = player.origin_z - 24;
		G->vr_sphitdps_spot.z = E (player)->origin.z - 24.0f;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// vr_sphitdps_grunt = VR_Test_Spawn(player, 0, vr_sphitdps_spot, 270);
		G->vr_sphitdps_grunt = qc::VR_Test_Spawn (Ent (player), 0.0f, G->vr_sphitdps_spot, 270.0f);
		// self = oldself;
		G->self = Ent (oldself);
		// if(!vr_sphitdps_grunt)
		if (!G->vr_sphitdps_grunt)
		{
			// bprint("sphitlean: no grunt\n");
			bi::bprint (qstr::sphitlean_no_grunt_nl);
			// vr_sphitdps_case = 3;
			G->vr_sphitdps_case = 3.0f;
			// VR_SphitDps_End(player);
			qc::VR_SphitDps_End (Ent (player));
			// return;
			return;
		}
		// vr_sphitdps_spot = vr_sphitdps_grunt.origin;
		G->vr_sphitdps_spot = E (G->vr_sphitdps_grunt)->origin;
		// self = vr_sphitdps_grunt;
		G->self = G->vr_sphitdps_grunt;
		// self.enemy = player;
		game::self ().set (&qfields::enemy, Ent (player));
		// FoundTarget();
		qc::FoundTarget (game::self ());
		// self = oldself;
		G->self = Ent (oldself);
		// player.health = 1000;
		Ent (player).set (&qfields::health, 1000.0f);
		// player.armorvalue = 0;
		Ent (player).set (&qfields::armorvalue, 0.0f);
		// vr_sphitdps_dmg = 0;
		G->vr_sphitdps_dmg = 0.0f;
		// vr_sphitdps_t0 = time;
		G->vr_sphitdps_t0 = G->time;
		// vr_sphitdps_grunt.vr_lean_seen = -10;
		G->vr_sphitdps_grunt.set (&qfields::vr_lean_seen, -10.0f);
		// (playerbodypoint(player, 0) - player.origin) * '1 0 0', 7 * VR_Lean_Scan(vr_sphitdps_grunt, player,
		bi::playerbodypoint (Ent (player), 0.0f);
		t0 = qdot (QV (OFS_RETURN) - E (player)->origin, glm::vec3 (1.0f, 0.0f, 0.0f));
		// vr_sphitdps_grunt.origin + vr_sphitdps_grunt.view_ofs)));
		t1 = 7.0f * qc::VR_Lean_Scan (G->vr_sphitdps_grunt,
		                              Ent (player),
		                              E (G->vr_sphitdps_grunt)->origin + E (G->vr_sphitdps_grunt)->view_ofs);
		bi::bprint (bi::sprintf (qstr::sphitlean_case_g_head_1f_right, G->vr_sphitdps_case, t0, t1));
		// return;
		return;
	}
	// if(vr_sphitdps_grunt)
	if (G->vr_sphitdps_grunt)
	{
		// setorigin(vr_sphitdps_grunt, vr_sphitdps_spot);
		bi::setorigin (G->vr_sphitdps_grunt, G->vr_sphitdps_spot);
		// vr_sphitdps_grunt.velocity = '0 0 0';
		G->vr_sphitdps_grunt.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if(player.health < 1000)
	if (E (player)->health < 1000.0f)
	{
		// vr_sphitdps_dmg = vr_sphitdps_dmg + 1000 - player.health;
		G->vr_sphitdps_dmg = (G->vr_sphitdps_dmg + 1000.0f) - E (player)->health;
		// player.health = 1000;
		Ent (player).set (&qfields::health, 1000.0f);
	}
	// if(time - vr_sphitdps_t0 >= VR_SPHITDPS_SECS ||!vr_sphitdps_grunt || vr_sphitdps_grunt.health <= 0)
	t1 = QCPP_ENOT (G->vr_sphitdps_grunt);
	if ((((G->time - G->vr_sphitdps_t0) >= G->VR_GREN_BOUNCE_) || t1) || E (G->vr_sphitdps_grunt)->health <= 0.0f)
	{
		// VR_SphitDps_End(player);
		qc::VR_SphitDps_End (Ent (player));
	}
	// };
}

// vr_crouch_test.qc:344
void VR_SphitTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SphitTest_Frame);
	float e, t0;
	// VR_SphitDps_Frame();
	qc::VR_SphitDps_Frame ();
	// if(!cvar_hget(cvarh_vr_sphit_test))
	t0 = qbi::cvar_hget (G->cvarh_vr_sphit_test);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_sphit_test) == 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_sphit_test) == 2.0f;
	if (QI (t0))
	{
		// for(float e = -16; e <= 16; e = e + 8)
		e = -16.0f;
		for (;;)
		{
			frame.loop ();
			if (!(e <= 16.0f))
				break;
			// VR_SphitTest_Lean(e);
			qc::VR_SphitTest_Lean (e);
			// }
			e = e + 8.0f;
		}
		// cvar_set("vr_sphit_test", "0");
		bi::cvar_set (qstr::vr_sphit_test, qstr::n0);
		// vr_sphitdps_case = 1; // (then the damage per second: VR_SphitDps_Frame)
		G->vr_sphitdps_case = 1.0f;
		// vr_sphitdps_frame = 0;
		G->vr_sphitdps_frame = 0.0f;
		// return;
		return;
	}
	// VR_SphitTest_Run();
	qc::VR_SphitTest_Run ();
	// cvar_set("vr_sphit_test", "0");
	bi::cvar_set (qstr::vr_sphit_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_CrouchTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_CrouchTest_Run ();
	QCPP_DONEG ();
}
void VR_CrouchTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_CrouchTest_Frame ();
	QCPP_DONEG ();
}
void VR_SphitTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitTest_Run ();
	QCPP_DONEG ();
}
void VR_SphitTest_RemoveWall ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitTest_RemoveWall ();
	QCPP_DONEG ();
}
void VR_SphitTest_Lean ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitTest_Lean (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_SphitTest_Wall ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitTest_Wall (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_SphitDps_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitDps_End (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SphitDps_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitDps_Frame ();
	QCPP_DONEG ();
}
void VR_SphitTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_SphitTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
