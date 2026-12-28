// vr_impulse_test.cpp -- the game code of QuakeC's vr_impulse_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/player.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_impulse_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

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
constexpr int VR_TestImpulse = 3302;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hands {57620}; // ", hands "
constexpr game::StrImm head {57618}; // ", head "
constexpr game::StrImm impulse_215_no_mjolnir_in_the {57583}; // "impulse 215: no Mjolnir in the main hand (weapon %g), or ..."
constexpr game::StrImm in_the_main_hand_nl {57602}; // " in the main hand\n"
constexpr game::StrImm in_the_off_hand_nl {57603}; // " in the off hand\n"
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm melee_mark_test_the_main_hand {57579}; // "melee mark test: the main hand's thing %g struck %v (norm..."
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_test_shooter {57606}; // "monster_test_shooter"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_vr_brick1_mdl {55058}; // "progs/vr_brick1.mdl"
constexpr game::StrImm progs_vr_brick_d_mdl {57595}; // "progs/vr_brick%d.mdl"
constexpr game::StrImm progs_vr_plank1_mdl {55093}; // "progs/vr_plank1.mdl"
constexpr game::StrImm progs_vr_rock_d_mdl {57596}; // "progs/vr_rock%d.mdl"
constexpr game::StrImm progs_w_spike_mdl {53531}; // "progs/w_spike.mdl"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm test {57601}; // "test: "
constexpr game::StrImm test_projectile_g_from_v_at {57607}; // "test: projectile %g from %v at %v\n"
constexpr game::StrImm test_s_at_v_throws_at {57609}; // "test: %s at %v throws at you at %v\n"
constexpr game::StrImm test_spawn_a_gib_at_v {57593}; // "test spawn: a gib at %v, box %v .. %v\n"
constexpr game::StrImm test_spawn_s_at_v_nl {57594}; // "test spawn: %s at %v\n"
constexpr game::StrImm test_spawn_s_not_put_in {57599}; // "test spawn: %s not put in the main hand (not a carried pr..."
constexpr game::StrImm test_spawn_s_s_head_at {57592}; // "test spawn: %s's head at %v, box %v .. %v, gib %g\n"
constexpr game::StrImm test_spawn_s_turned_v_at {57597}; // "test spawn: %s turned %v at %v, its middle at %v\n"
constexpr game::StrImm vr_ragdoll {52842}; // "vr_ragdoll"
constexpr game::StrImm vr_test_spawn_dead_3_ragdolls {57598}; // "vr_test_spawn_dead 3: ragdolls on (vr_ragdoll 1)\n"
constexpr game::StrImm wizspike {55223}; // "wizspike"
constexpr game::StrImm yaw {57619}; // " yaw "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_impulse_test.qc:9
float VR_TestImpulse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestImpulse);
	float t1 = F (77600); // (read before written on a path: the VM's slot)
	float t5 = F (77613); // (read before written on a path: the VM's slot)
	float t10 = F (82555); // (read before written on a path: the VM's slot)
	float gruntFacing, ternary, spawnKind, ternary_77522, ternary_77523, pieceIndex, pieceRow, ternary_77526, pieceCol,
	    ternary_77528, ternary_77530, spawnYaw, spawnTilt, spawnFloor, spawnLow, c, spawnFacing, spawnFaceYaw,
	    ternary_77550, testHeldHand, ternary_77554, ternary_77556, ternary_77558, side, kind, ternary_77574, lobberDist,
	    lobFlags, armorKind, ternary_77589, t0, t2, t3, t4;
	int t11 = I (82583); // (read before written on a path: the VM's slot)
	int player, b, spawnPlayer, spawned, lying, ternary_77529, gib, newest, testModel, testGib, ternary_77559, shooter,
	    player_77568, shot, lobber, near_, lobPlayer, knightPlayer, armorPlayer;
	glm::vec3 playerOrigin, gruntAt, eye, across, spawnAt, spawnMid, spawnAt2, spawnTurned, corner, aim, away, dir,
	    knightAt, armorAt, v3, v7, v12;
	// if(self.impulse == 120) // QVR test: the weapons moved, and what has which (vr_weaponinst_test.qc)
	if (E (G->self)->impulse == 120.0f)
	{
		// VR_WeaponInst_Test();
		qc::VR_WeaponInst_Test ();
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// return TRUE;
		return 1.0f;
	}
	// if(self.impulse == 125) // QVR test: immersive reloading's steps (vr_reload_test.qc)
	if (E (G->self)->impulse == 125.0f)
	{
		// VR_Reload_Test();
		qc::VR_Reload_Test ();
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// return TRUE;
		return 1.0f;
	}
	// if(self.impulse == 243) // QVR: a backpack of your ammo ahead (physics tests)
	if (E (G->self)->impulse == 243.0f)
	{
		// vector playerOrigin = self.origin;
		playerOrigin = E (G->self)->origin;
		// makevectors(self.v_angle);
		bi::makevectors (E (G->self)->v_angle);
		// self.origin = playerOrigin + v_forward * 64 + '0 0 16';
		game::self ().set (&qfields::origin, (playerOrigin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		// DropBackpack();
		qc::DropBackpack (game::self ());
		// self.origin = playerOrigin;
		game::self ().set (&qfields::origin, playerOrigin);
	}
	// if(self.impulse == 244) // QVR: a grunt 64 units ahead (shove and ledge tests)
	if (E (G->self)->impulse == 244.0f)
	{
		// makevectors('0 1 0' * self.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_angle.y);
		// vector gruntAt = self.origin + v_forward * 64;
		gruntAt = E (G->self)->origin + (G->v_forward * 64.0f);
		// entity player = self;
		player = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "monster_army";
		game::self ().set (&qfields::classname, qstr::monster_army);
		// setorigin(self, gruntAt);
		bi::setorigin (G->self, gruntAt);
		// float gruntFacing = cvar_hget(cvarh_vr_test_spawn_facing);
		gruntFacing = qbi::cvar_hget (G->cvarh_vr_test_spawn_facing);
		// if(gruntFacing == 1 || gruntFacing == 2 || gruntFacing == 4 || gruntFacing == 5)
		t0 = (gruntFacing == 1.0f) || (gruntFacing == 2.0f);
		t0 = t0 || (gruntFacing == 4.0f);
		t1 = gruntFacing == 5.0f;
		if (t0 || t1)
		{
			// self.angles_y = VR_TestSpawn_FacingYaw(player);
			F (OFS_RETURN) = qc::VR_TestSpawn_FacingYaw (Ent (player));
			QSETF (G->self, fld::angles_y, 222675, F (OFS_RETURN));
			// else if(gruntFacing != 3)
		}
		else if (gruntFacing != 3.0f)
		{
			// self.angles_y = player.v_angle_y + 180;
			t1 = QF (QCPP_ADDRESS (G->self, fld::angles_y, 222682));
			QCPP_STOREP (QI (t1), QI (E (player)->v_angle.y + 180.0f));
		}
		// monster_army();
		qc::monster_army ();
		// self = player;
		G->self = Ent (player);
	}
	// if(self.impulse == 238) // QVR: precise hit detection's test (VR_Test_Hits)
	if (E (G->self)->impulse == 238.0f)
	{
		// VR_Test_Hits();
		qc::VR_Test_Hits (game::self ());
	}
	// if(self.impulse == 237) // QVR: and with nails (VR_Test_Missiles),
	if (E (G->self)->impulse == 237.0f)
	{
		// VR_Test_Missiles(FALSE);
		qc::VR_Test_Missiles (0.0f);
	}
	// if(self.impulse == 236) // rockets,
	if (E (G->self)->impulse == 236.0f)
	{
		// VR_Test_Missiles(TRUE);
		qc::VR_Test_Missiles (1.0f);
	}
	// if(self.impulse == 234) // a nail with the grappling hook's class,
	if (E (G->self)->impulse == 234.0f)
	{
		// VR_Test_Missiles(2);
		qc::VR_Test_Missiles (2.0f);
	}
	// if(self.impulse == 235) // and what they touched
	if (E (G->self)->impulse == 235.0f)
	{
		// VR_Test_MissilesReport();
		qc::VR_Test_MissilesReport ();
	}
	// if(self.impulse == 227) // QVR test: the chainsaws in your hands nearly empty (vr_chainsaw.qc)
	if (E (G->self)->impulse == 227.0f)
	{
		// VR_Chainsaw_Impulse(TRUE);
		qc::VR_Chainsaw_Impulse (game::self (), 1.0f);
	}
	// if(self.impulse == 229) // QVR test: the chainsaw lying nearest you into an empty hand
	if (E (G->self)->impulse == 229.0f)
	{
		// VR_Chainsaw_TakeNearest();
		qc::VR_Chainsaw_TakeNearest ();
	}
	// if(self.impulse == 126 || self.impulse == 127) // QVR test: a sword's blade (126) or a crowbar (127) in the main hand strikes the wall or floor the view looks a
	t0 = E (G->self)->impulse == 126.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 127.0f;
	}
	if (t0 || t1)
	{
		// makevectors(self.v_angle);
		bi::makevectors (E (G->self)->v_angle);
		// vector eye = self.origin + self.view_ofs;
		eye = E (G->self)->origin + E (G->self)->view_ofs;
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
		// b.mh_thing = self.impulse == 126 ? VR_MTHING_SWORD : VR_MTHING_CROWBAR;
		if (E (G->self)->impulse == 126.0f)
		{
			ternary = qk::VR_MTHING_SWORD;
		}
		else
		{
			ternary = qk::VR_MTHING_CROWBAR;
		}
		Ent (b).set (&qfields::mh_thing, ternary);
		// b.mh_kind = VR_MKIND_SLASH;
		Ent (b).set (&qfields::mh_kind, 0.0f);
		// b.mh_c_blunt = FALSE;
		Ent (b).set (&qfields::mh_c_blunt, 0.0f);
		// vector across = v_right;
		across = G->v_right;
		// traceline(eye, eye + v_forward * 512, TRUE, self);
		bi::traceline (eye, eye + (G->v_forward * 512.0f), 1.0f, G->self);
		// v_forward = across;
		G->v_forward = across;
		// VRSetMeleeHitSoundPlayed(cVR_MainHand, FALSE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), qk::cVR_MainHand, 0.0f);
		// VR_Melee_WallMark(cVR_MainHand, 20, FALSE);
		qc::VR_Melee_WallMark (game::self (), qk::cVR_MainHand, 20.0f, 0.0f);
		// bprint(sprintf("melee mark test: the main hand's thing %g struck %v (normal %v)\n", b.mh_thing, trace_endpos, trace_plane_normal));
		bi::bprint (
		    bi::sprintf (qstr::melee_mark_test_the_main_hand, E (b)->mh_thing, G->trace_endpos, G->trace_plane_normal));
	}
	// if(self.impulse == 216) // QVR test: the crowbar lying nearest you into an empty hand
	if (E (G->self)->impulse == 216.0f)
	{
		// VR_Crowbar_TakeNearest();
		qc::VR_Crowbar_TakeNearest ();
	}
	// if(self.impulse == 217) // QVR test: a crowbar dropped ahead of you (VR_Crowbar_Spawn)
	if (E (G->self)->impulse == 217.0f)
	{
		// VR_Crowbar_SpawnAhead();
		qc::VR_Crowbar_SpawnAhead (game::self ());
	}
	// if(self.impulse == 212) // QVR test: the enemy gun lying nearest you into an empty hand
	if (E (G->self)->impulse == 212.0f)
	{
		// VR_EnemyGuns_TakeNearest();
		qc::VR_EnemyGuns_TakeNearest ();
	}
	// if(self.impulse == 214) // QVR test: the enemy guns in your hands left with one shot
	if (E (G->self)->impulse == 214.0f)
	{
		// VR_EnemyGuns_Impulse(TRUE);
		qc::VR_EnemyGuns_Impulse (game::self (), 1.0f);
	}
	// if(self.impulse == 215) // QVR test: Mjolnir in the main hand strikes its lightning now
	if (E (G->self)->impulse == 215.0f)
	{
		// if(VRGetEntWeapon(self, cVR_MainHand) == WID_MJOLNIR && self.ammo_cells >= 15)
		t0 = E (G->self)->weapon;
		t3 = t0 + (E (G->self)->weapon2 * 0.0f);
		t2 = t3 == 3.0f;
		if (QI (t2))
		{
			t3 = E (G->self)->ammo_cells >= 15.0f;
		}
		if (t2 && t3)
		{
			// HIP_FireMjolnirLightning(cVR_MainHand, VRGetMuzzlePos(cVR_MainHand));
			qc::HIP_FireMjolnirLightning (qk::cVR_MainHand,
			                              (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f));
			// else
			// VRGetEntWeapon(self, cVR_MainHand), self.ammo_cells));
		}
		else
		{
			t2 = E (G->self)->weapon;
			t5 = t2 + (E (G->self)->weapon2 * 0.0f);
			bi::bprint (bi::sprintf (qstr::impulse_215_no_mjolnir_in_the, t5, E (G->self)->ammo_cells));
			// if(self.impulse == 220) // QVR test: the chainsaws in your hands dropped (running: they run on)
		}
	}
	if (E (G->self)->impulse == 220.0f)
	{
		// VR_Chainsaw_DropAll();
		qc::VR_Chainsaw_DropAll (game::self ());
	}
	// if(self.impulse == 230) // QVR test: the chainsaws in your hands started (no cord pulled)
	if (E (G->self)->impulse == 230.0f)
	{
		// VR_Chainsaw_StartAll();
		qc::VR_Chainsaw_StartAll (game::self ());
	}
	// if(self.impulse == 232) // QVR test: the nearest prop flung at a monster or you (VR_Test_Fling)
	if (E (G->self)->impulse == 232.0f)
	{
		// VR_Test_Fling();
		qc::VR_Test_Fling (game::self ());
	}
	// if(self.impulse == 204) // QVR test: a two-handed throw's sparing of blows (VR_Throw_Test2H)
	if (E (G->self)->impulse == 204.0f)
	{
		// VR_Throw_Test2H();
		qc::VR_Throw_Test2H (game::self ());
	}
	// if(self.impulse == 222) // QVR test: the nearest prop thrown up as yours (VR_Throw_TestUp)
	if (E (G->self)->impulse == 222.0f)
	{
		// VR_Throw_TestUp();
		qc::VR_Throw_TestUp (game::self ());
	}
	// if(self.impulse == 231) // QVR test: an empty hand takes the nearest grappling gun lying about
	if (E (G->self)->impulse == 231.0f)
	{
		// VR_Grapple_TestTake();
		qc::VR_Grapple_TestTake ();
	}
	// if(self.impulse == 233) // QVR test: you touch what the hooks are in (a pickup is taken)
	if (E (G->self)->impulse == 233.0f)
	{
		// VR_Grapple_TestTouch();
		qc::VR_Grapple_TestTouch ();
	}
	// if(self.impulse == 209) // QVR test: an axe thrown ahead (vr_test_axe; vr_axestick.qc)
	if (E (G->self)->impulse == 209.0f)
	{
		// VR_AxeStick_TestThrow();
		qc::VR_AxeStick_TestThrow ();
	}
	// if(self.impulse == 207) // QVR test: your main hand on the nearest stuck axe's handle
	if (E (G->self)->impulse == 207.0f)
	{
		// VR_AxeStick_TestReach();
		qc::VR_AxeStick_TestReach (game::self ());
	}
	// if(self.impulse == 223) // QVR test: crate cover (a crate to crouch behind, a grunt beyond)
	if (E (G->self)->impulse == 223.0f)
	{
		// VR_Test_CrateCover();
		qc::VR_Test_CrateCover ();
	}
	// if(self.impulse == 224) // QVR test: whether the crate cover test's grunt sees you
	if (E (G->self)->impulse == 224.0f)
	{
		// VR_Test_CrateCoverReport();
		qc::VR_Test_CrateCoverReport ();
	}
	// if(self.impulse == 241) // QVR: a monster or a box ahead, facing you (vr_test_spawn; weapons against models)
	if (E (G->self)->impulse == 241.0f)
	{
		// makevectors('0 1 0' * self.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		// vector spawnAt = self.origin + v_forward * cvar_hget(cvarh_vr_test_spawn_dist);
		v3 = E (G->self)->origin;
		spawnAt = v3 + (G->v_forward * qbi::cvar_hget (G->cvarh_vr_test_spawn_dist));
		// float spawnKind = cvar_hget(cvarh_vr_test_spawn);
		spawnKind = qbi::cvar_hget (G->cvarh_vr_test_spawn);
		// entity spawnPlayer = self;
		spawnPlayer = G->self.ofs ();
		// entity spawned = world;
		spawned = G->world.ofs ();
		// if(spawnKind == 105 || spawnKind == 106)
		if ((spawnKind == 105.0f) || (spawnKind == 106.0f))
		{
			// traceline(spawnAt, spawnAt - '0 0 256', TRUE, self); // (on the floor)
			bi::traceline (spawnAt, spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
			// spawnAt = trace_endpos;
			spawnAt = G->trace_endpos;
		}
		// if(spawnKind == 105)
		if (spawnKind == 105.0f)
		{
			// spawned = VR_Test_Spawn(spawnPlayer, 1, spawnAt, -1);
			spawned = qc::VR_Test_Spawn (Ent (spawnPlayer), 1.0f, spawnAt, -1.0f).ofs ();
			// if(spawned)
			if (spawned)
			{
				// spawned.takedamage = DAMAGE_AIM;
				Ent (spawned).set (&qfields::takedamage, qk::DAMAGE_AIM);
				// T_Damage(spawned, world, world, spawned.health + 200);
				qc::T_Damage (Ent (spawned), G->world, G->world, E (spawned)->health + 200.0f);
				// setorigin(spawned, spawnAt + '0 0 1');
				bi::setorigin (Ent (spawned), spawnAt + glm::vec3 (0.0f, 0.0f, 1.0f));
				// spawned.velocity = '0 0 0';
				Ent (spawned).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				// spawned.avelocity = '0 0 0';
				Ent (spawned).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				// spawned.mins, spawned.maxs, spawned.vr_gib));
				bi::dprint (bi::sprintf (qstr::test_spawn_s_s_head_at,
				                         E (spawned)->classname.bits (),
				                         E (spawned)->origin,
				                         E (spawned)->mins,
				                         E (spawned)->maxs,
				                         E (spawned)->vr_gib));
			}
			// spawned = world;
			spawned = G->world.ofs ();
			// else if(spawnKind == 106)
		}
		else if (spawnKind == 106.0f)
		{
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, spawnAt + '0 0 1');
			bi::setorigin (G->self, spawnAt + glm::vec3 (0.0f, 0.0f, 1.0f));
			// ThrowGib("progs/gib1.mdl", -10);
			qc::ThrowGib (game::self (), qstr::progs_gib1_mdl, -10.0f);
			// entity lying = find(world, classname, "");
			lying = bi::find (G->world, fld::classname, qstr::empty).ofs ();
			// while(lying)
			for (;;)
			{
				frame.loop ();
				if (!lying)
					break;
				// if(lying.vr_gib && lying.ltime == time && lying.carry_player == world && lying.origin == self.origin)
				t4 = E (lying)->vr_gib;
				t5 = t4 != 0.0f;
				if (QI (t5))
				{
					t5 = E (lying)->ltime == G->time;
				}
				t4 = t4 && t5;
				if (QI (t4))
				{
					t5 = E (lying)->carry_player == G->world;
				}
				t4 = t4 && t5;
				if (QI (t4))
				{
					t5 = qveq (E (lying)->origin, E (G->self)->origin);
				}
				if (t4 && t5)
				{
					// lying.velocity = '0 0 0';
					Ent (lying).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					// lying.avelocity = '0 0 0';
					Ent (lying).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					// dprint(sprintf("test spawn: a gib at %v, box %v .. %v\n", lying.origin, lying.mins, lying.maxs));
					bi::dprint (
					    bi::sprintf (qstr::test_spawn_a_gib_at_v, E (lying)->origin, E (lying)->mins, E (lying)->maxs));
				}
				// lying = find(lying, classname, "");
				lying = bi::find (Ent (lying), fld::classname, qstr::empty).ofs ();
			}
			// }
			// remove(self);
			bi::remove (G->self);
			// self = spawnPlayer;
			G->self = Ent (spawnPlayer);
			// else if(spawnKind >= 107 && spawnKind <= 109)
		}
		else if ((spawnKind >= 107.0f) && (spawnKind <= 109.0f))
		{
			// traceline(spawnAt + '0 0 8', spawnAt - '0 0 256', TRUE, self); // (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f), spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
			// spawned = VR_Crate_TestSpawn(trace_endpos, spawnKind == 107 ? 1 : 2, spawnPlayer.v_viewangle_y + 30, spawnKind == 109);
			if (spawnKind == 107.0f)
			{
				ternary_77522 = 1.0f;
			}
			else
			{
				ternary_77522 = 2.0f;
			}
			spawned = qc::VR_Crate_TestSpawn (G->trace_endpos,
			                                  ternary_77522,
			                                  E (spawnPlayer)->v_viewangle.y + 30.0f,
			                                  float (spawnKind == 109.0f))
			              .ofs ();
			// else if(spawnKind >= 120 && spawnKind <= 124)
		}
		else if ((spawnKind >= 120.0f) && (spawnKind <= 124.0f))
		{
			// traceline(spawnAt + '0 0 8', spawnAt - '0 0 256', TRUE, self); // (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f), spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
			// spawned = VR_Crate_ClimbTestSpawn(trace_endpos, spawnPlayer.v_viewangle_y, spawnKind - 119);
			spawned = qc::VR_Crate_ClimbTestSpawn (G->trace_endpos, E (spawnPlayer)->v_viewangle.y, spawnKind - 119.0f).ofs ();
			// else if(spawnKind == 111 || spawnKind == 112)
		}
		else if ((spawnKind == 111.0f) || (spawnKind == 112.0f))
		{
			// traceline(spawnAt + '0 0 8', spawnAt - '0 0 256', TRUE, spawnPlayer); // (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f),
			               spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f),
			               1.0f,
			               Ent (spawnPlayer));
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// self.angles = '0 1 0' * (spawnPlayer.v_viewangle_y + 90);
			v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spawnPlayer)->v_viewangle.y + 90.0f);
			game::self ().set (&qfields::angles, v3);
			// self.spawnflags = spawnKind == 112 ? 1 : 0;
			if (spawnKind == 112.0f)
			{
				ternary_77523 = 1.0f;
			}
			else
			{
				ternary_77523 = 0.0f;
			}
			game::self ().set (&qfields::spawnflags, ternary_77523);
			// setorigin(self, trace_endpos + '0 0 20');
			bi::setorigin (G->self, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 20.0f));
			// vr_barrel();
			qc::vr_barrel (game::self ());
			// spawned = self;
			spawned = G->self.ofs ();
			// self = spawnPlayer;
			G->self = Ent (spawnPlayer);
			// else if(spawnKind == 114 || spawnKind == 115)
		}
		else if ((spawnKind == 114.0f) || (spawnKind == 115.0f))
		{
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, spawnAt + '0 0 8');
			bi::setorigin (G->self, spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f));
			// if(spawnKind == 114)
			if (spawnKind == 114.0f)
			{
				// setmodel(self, "progs/vr_plank1.mdl");
				bi::setmodel (G->self, qstr::progs_vr_plank1_mdl);
				// VR_CratePiece_Setup(self);
				qc::VR_CratePiece_Setup (G->self);
				// else
				// self.model = "progs/vr_brick1.mdl";
			}
			else
			{
				game::self ().set (&qfields::model, qstr::progs_vr_brick1_mdl);
				// vr_debris_piece();
				qc::vr_debris_piece (game::self ());
				// spawned = self;
			}
			spawned = G->self.ofs ();
			// self = spawnPlayer;
			G->self = Ent (spawnPlayer);
			// else if(spawnKind == 116)
		}
		else if (spawnKind == 116.0f)
		{
			// traceline(spawnAt + '0 0 8', spawnAt - '0 0 256', TRUE, spawnPlayer); // (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f),
			               spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f),
			               1.0f,
			               Ent (spawnPlayer));
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, trace_endpos + '0 0 16');
			bi::setorigin (G->self, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 16.0f));
			// self.angles = '0 1 0' * (spawnPlayer.v_viewangle_y + 90);
			v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spawnPlayer)->v_viewangle.y + 90.0f);
			game::self ().set (&qfields::angles, v3);
			// VR_PickupTest_SpawnFunc(WID_SUPER_SHOTGUN);
			qc::VR_PickupTest_SpawnFunc (game::self (), 5.0f);
			// dprint(sprintf("test spawn: %s at %v\n", self.classname, self.origin));
			bi::dprint (bi::sprintf (qstr::test_spawn_s_at_v_nl, E (G->self)->classname.bits (), E (G->self)->origin));
			// spawned = self;
			spawned = G->self.ofs ();
			// self = spawnPlayer;
			G->self = Ent (spawnPlayer);
			// else if(spawnKind == 110)
		}
		else if (spawnKind == 110.0f)
		{
			// makevectors('0 1 0' * spawnPlayer.v_viewangle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (spawnPlayer)->v_viewangle.y);
			// for(float pieceIndex = 0; pieceIndex < 9; pieceIndex++)
			pieceIndex = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(pieceIndex < 9.0f))
					break;
				// float pieceRow = pieceIndex < 5 ? 0 : 1;
				if (pieceIndex < 5.0f)
				{
					ternary_77526 = 0.0f;
				}
				else
				{
					ternary_77526 = 1.0f;
				}
				pieceRow = ternary_77526;
				// float pieceCol = pieceRow ? pieceIndex - 5 - 1.5 : pieceIndex - 2;
				if (pieceRow != 0.0f)
				{
					ternary_77528 = (pieceIndex - 5.0f) - 1.5f;
				}
				else
				{
					ternary_77528 = pieceIndex - 2.0f;
				}
				pieceCol = ternary_77528;
				// self = spawn();
				G->self = Ent (bi::spawn ().ofs ());
				// self.model = pieceRow ? sprintf("progs/vr_brick%d.mdl", pieceIndex - 4) : sprintf("progs/vr_rock%d.mdl", pieceIndex + 1);
				if (pieceRow != 0.0f)
				{
					t4 = bi::sprintf (qstr::progs_vr_brick_d_mdl, pieceIndex - 4.0f).bits ();
					ternary_77529 = QI (t4);
				}
				else
				{
					ternary_77529 = bi::sprintf (qstr::progs_vr_rock_d_mdl, pieceIndex + 1.0f).id ();
				}
				game::self ().set (&qfields::model, game::Str (ternary_77529));
				// self.skin = pieceRow ? pieceIndex - 5 : pieceIndex;
				if (pieceRow != 0.0f)
				{
					ternary_77530 = pieceIndex - 5.0f;
				}
				else
				{
					ternary_77530 = pieceIndex;
				}
				game::self ().set (&qfields::skin, ternary_77530);
				// self.angles = '0 1 0' * (spawnPlayer.v_viewangle_y + 90 + pieceIndex * 37);
				v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * ((E (spawnPlayer)->v_viewangle.y + 90.0f) + (pieceIndex * 37.0f));
				game::self ().set (&qfields::angles, v3);
				// setorigin(self, spawnAt + v_right * pieceCol * 12 + v_forward * pieceRow * 14 + '0 0 8');
				bi::setorigin (G->self,
				               ((spawnAt + ((G->v_right * pieceCol) * 12.0f)) + ((G->v_forward * pieceRow) * 14.0f)) +
				                   glm::vec3 (0.0f, 0.0f, 8.0f));
				// vr_debris_piece();
				qc::vr_debris_piece (game::self ());
				// }
				pieceIndex = pieceIndex + 1.0f;
			}
			// self = spawnPlayer;
			G->self = Ent (spawnPlayer);
			// else if(spawnKind >= 100 && spawnKind < 200) // (AD support: 200.. AD's monsters, by the dispenser below)
		}
		else if ((spawnKind >= 100.0f) && (spawnKind < 200.0f))
		{
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, spawnAt - '16 16 0'); // a box's origin is its corner: its middle there
			bi::setorigin (G->self, spawnAt - glm::vec3 (16.0f, 16.0f, 0.0f));
			// if(spawnKind == 100)      { item_health(); }
			switch (qcpp_case (spawnKind))
			{
				case 100:
					qc::item_health (game::self ());
					// else if(spawnKind == 102) { misc_explobox(); }  // 40 kg (grappling hook tests)
					break;
				case 102:
					qc::misc_explobox (game::self ());
					// else if(spawnKind == 103) { misc_explobox2(); } // 25 kg
					break;
				case 103:
					qc::misc_explobox2 (game::self ());
					// else if(spawnKind == 104) { misc_explobox(); self.takedamage = DAMAGE_NO; } // one that never blows up (shot pushes)
					break;
				case 104:
					qc::misc_explobox (game::self ());
					game::self ().set (&qfields::takedamage, 0.0f);
					// else if(spawnKind == 113) { self.classname = "item_key1"; item_key1(); } // the silver key (taken at a holster: vr_collect_fx tests)
					break;
				case 113:
					game::self ().set (&qfields::classname, qstr::item_key1);
					qc::item_key1 (game::self ());
					// else                      { item_shells(); }
					break;
				default:
					qc::item_shells (game::self ());
					// if((spawnKind == 100 || spawnKind == 101 || spawnKind == 113) && !VRPlaceItemNow()) // (its final size from the first frame)
					break;
			}
			t4 = (spawnKind == 100.0f) || (spawnKind == 101.0f);
			t5 = spawnKind == 113.0f;
			t4 = t4 || t5;
			if (QI (t4))
			{
				t5 = !qc::VRPlaceItemNow ();
			}
			if (t4 && t5)
			{
				// self = world;
				G->self = G->world;
			}
			// spawned = self;
			spawned = G->self.ofs ();
			// float spawnYaw = cvar_hget(cvarh_vr_test_spawn_yaw);
			spawnYaw = qbi::cvar_hget (G->cvarh_vr_test_spawn_yaw);
			// float spawnTilt = cvar_hget(cvarh_vr_test_spawn_tilt);
			spawnTilt = qbi::cvar_hget (G->cvarh_vr_test_spawn_tilt);
			// if(spawnYaw != 0 || spawnTilt != 0)
			if ((spawnYaw != 0.0f) || (spawnTilt != 0.0f))
			{
				// vector spawnMid = (self.mins + self.maxs) * 0.5;
				spawnMid = (E (G->self)->mins + E (G->self)->maxs) * 0.5f;
				// vector spawnAt2 = self.origin + spawnMid;
				spawnAt2 = E (G->self)->origin + spawnMid;
				// float spawnFloor = self.origin_z + self.mins_z;
				spawnFloor = E (G->self)->origin.z + E (G->self)->mins.z;
				// VR_Carry_Loose(self);
				qc::VR_Carry_Loose (G->self);
				// self.angles = '0 1 0' * (spawnPlayer.v_viewangle_y + spawnYaw) + '0 0 1' * spawnTilt;
				v3 = (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spawnPlayer)->v_viewangle.y + spawnYaw)) +
				     (glm::vec3 (0.0f, 0.0f, 1.0f) * spawnTilt);
				game::self ().set (&qfields::angles, v3);
				// vector spawnTurned = spawnAt2 - modelpoint(self, self.angles, spawnMid);
				spawnTurned = spawnAt2 - bi::modelpoint (G->self, E (G->self)->angles, spawnMid);
				// float spawnLow = 999999;
				spawnLow = 999999.0f;
				// for(float c = 0; c < 8; c++)
				c = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(c < 8.0f))
						break;
					// vector corner = self.mins;
					corner = E (G->self)->mins;
					// if(c & 1) { corner_x = self.maxs_x; }
					if ((float)((int)c & (int)1.0f) != 0.0f)
					{
						corner.x = E (G->self)->maxs.x;
					}
					// if(c & 2) { corner_y = self.maxs_y; }
					if ((float)((int)c & (int)2.0f) != 0.0f)
					{
						corner.y = E (G->self)->maxs.y;
					}
					// if(c & 4) { corner_z = self.maxs_z; }
					if ((float)((int)c & (int)4.0f) != 0.0f)
					{
						corner.z = E (G->self)->maxs.z;
					}
					// corner = modelpoint(self, self.angles, corner);
					corner = bi::modelpoint (G->self, E (G->self)->angles, corner);
					// spawnLow = min(spawnLow, spawnTurned_z + corner_z);
					spawnLow = qbi::min_ (spawnLow, spawnTurned.z + corner.z);
					// }
					c = c + 1.0f;
				}
				// spawnTurned_z = spawnTurned_z + spawnFloor + 0.5 - spawnLow;
				spawnTurned.z = ((spawnTurned.z + spawnFloor) + 0.5f) - spawnLow;
				// setorigin(self, spawnTurned);
				bi::setorigin (G->self, spawnTurned);
				// self.velocity = '0 0 0';
				game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				// self.origin + modelpoint(self, self.angles, spawnMid)));
				v3 = E (G->self)->origin;
				v3 = v3 + bi::modelpoint (G->self, E (G->self)->angles, spawnMid);
				bi::dprint (bi::sprintf (qstr::test_spawn_s_turned_v_at,
				                         E (G->self)->classname.bits (),
				                         E (G->self)->angles,
				                         E (G->self)->origin,
				                         v3));
			}
			// else
			// float spawnFacing = cvar_hget(cvarh_vr_test_spawn_facing);
		}
		else
		{
			spawnFacing = qbi::cvar_hget (G->cvarh_vr_test_spawn_facing);
			// float spawnFaceYaw = VR_TestSpawn_FacingYaw(spawnPlayer); // (given before its spawn function: its ideal_yaw too)
			spawnFaceYaw = qc::VR_TestSpawn_FacingYaw (Ent (spawnPlayer));
			// spawned = VR_Test_Spawn(spawnPlayer, spawnKind, spawnAt, spawnFaceYaw);
			spawned = qc::VR_Test_Spawn (Ent (spawnPlayer), spawnKind, spawnAt, spawnFaceYaw).ofs ();
			// if(spawned)
			if (spawned)
			{
				// if(spawnFaceYaw >= 0)
				if (spawnFaceYaw >= 0.0f)
				{
					// spawned.angles_y = spawnFaceYaw;
					QSETF (spawned, fld::angles_y, 223328, spawnFaceYaw);
					// else if(spawnFacing != 3)
				}
				else if (spawnFacing != 3.0f)
				{
					// spawned.angles_y = spawnPlayer.v_viewangle_y + 180;
					QSETF (spawned, fld::angles_y, 223335, E (spawnPlayer)->v_viewangle.y + 180.0f);
				}
				// self = spawnPlayer;
			}
		}
		G->self = Ent (spawnPlayer);
		// if(spawned != world && spawnKind < 100 && cvar_hget(cvarh_vr_test_spawn_dead))
		t5 = spawnKind < 100.0f;
		t4 = (spawned != G->world.ofs ()) && t5;
		if (QI (t4))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_spawn_dead);
		}
		if (t4 && F (OFS_RETURN))
		{
			// spawned.takedamage = DAMAGE_AIM; // (walkmonster_start gives it a moment later)
			Ent (spawned).set (&qfields::takedamage, qk::DAMAGE_AIM);
			// if(cvar_hget(cvarh_vr_test_spawn_dead) == 3 && !cvar_hget(cvarh_vr_ragdoll))
			if (qbi::cvar_hget (G->cvarh_vr_test_spawn_dead) == 3.0f && !qbi::cvar_hget (G->cvarh_vr_ragdoll))
			{
				// cvar_set("vr_ragdoll", "1");
				bi::cvar_set (qstr::vr_ragdoll, qstr::n1);
				// dprint("vr_test_spawn_dead 3: ragdolls on (vr_ragdoll 1)\n");
				bi::dprint (qstr::vr_test_spawn_dead_3_ragdolls);
			}
			// T_Damage(spawned, world, world, spawned.health + (cvar_hget(cvarh_vr_test_spawn_dead) == 2 ? 100 : 1));
			t4 = E (spawned)->health;
			t5 = qbi::cvar_hget (G->cvarh_vr_test_spawn_dead) == 2.0f;
			if (QI (t5))
			{
				ternary_77550 = 100.0f;
			}
			else
			{
				ternary_77550 = 1.0f;
			}
			qc::T_Damage (Ent (spawned), G->world, G->world, t4 + ternary_77550);
		}
		// if(spawned != world && spawnKind >= 100 && cvar_hget(cvarh_vr_test_spawn_hold))
		t5 = spawnKind >= 100.0f;
		t4 = (spawned != G->world.ofs ()) && t5;
		if (QI (t4))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_spawn_hold);
		}
		if (t4 && F (OFS_RETURN))
		{
			// if(spawned.handtouch == VR_Carry_Handtouch && spawned.carry_player == world && VRIsHandEmpty(self, cVR_MainHand))
			t4 = E (spawned)->handtouch == G->VR_Carry_Handtouch;
			if (QI (t4))
			{
				t5 = E (spawned)->carry_player == G->world;
			}
			t4 = t4 && t5;
			if (QI (t4))
			{
				F (OFS_RETURN) = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
			}
			if (t4 && F (OFS_RETURN))
			{
				// setorigin(spawned, VRGetHandPos(cVR_MainHand) - (spawned.mins + spawned.maxs) * 0.5);
				v7 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
				bi::setorigin (Ent (spawned), v7 - ((E (spawned)->mins + E (spawned)->maxs) * 0.5f));
				// VR_Carry_Start(self, cVR_MainHand, spawned);
				qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (spawned));
				// else
				// bprint(sprintf("test spawn: %s not put in the main hand (not a carried prop, or the hand is full)\n", spawned.classname));
			}
			else
			{
				bi::bprint (bi::sprintf (qstr::test_spawn_s_not_put_in, E (spawned)->classname.bits ()));
				// if(self.impulse == 245) // QVR: a gib in the empty off hand (held gib tests)
			}
		}
	}
	if (E (G->self)->impulse == 245.0f)
	{
		// ThrowGib("progs/gib1.mdl", -10);
		qc::ThrowGib (game::self (), qstr::progs_gib1_mdl, -10.0f);
		// entity gib = find(world, classname, "");
		gib = bi::find (G->world, fld::classname, qstr::empty).ofs ();
		// entity newest = world;
		newest = G->world.ofs ();
		// while(gib)
		for (;;)
		{
			frame.loop ();
			if (!gib)
				break;
			// if(gib.vr_gib && gib.carry_player == world && gib.ltime == time && gib.model == "progs/gib1.mdl")
			t4 = E (gib)->vr_gib;
			t5 = t4 != 0.0f;
			if (QI (t5))
			{
				t5 = E (gib)->carry_player == G->world;
			}
			t4 = t4 && t5;
			if (QI (t4))
			{
				t5 = E (gib)->ltime == G->time;
			}
			t4 = t4 && t5;
			if (QI (t4))
			{
				t5 = QCPP_SEQ (E (gib)->model, qstr::progs_gib1_mdl);
			}
			if (t4 && t5)
			{
				// newest = gib;
				newest = gib;
			}
			// gib = find(gib, classname, "");
			gib = bi::find (Ent (gib), fld::classname, qstr::empty).ofs ();
		}
		// }
		// if(newest != world && VRIsHandEmpty(self, cVR_OffHand))
		if (newest != G->world.ofs () && qc::VRIsHandEmpty (G->self, qk::cVR_OffHand))
		{
			// setorigin(newest, VRGetHandPos(cVR_OffHand));
			bi::setorigin (Ent (newest), (E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f));
			// VR_Carry_Start(self, cVR_OffHand, newest);
			qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (newest));
		}
		// float testHeldHand = cvar_hget(cvarh_vr_test_held_hand) ? cVR_MainHand : cVR_OffHand;
	}
	t4 = qbi::cvar_hget (G->cvarh_vr_test_held_hand) != 0.0f;
	if (QI (t4))
	{
		ternary_77554 = qk::cVR_MainHand;
	}
	else
	{
		ternary_77554 = 0.0f;
	}
	testHeldHand = ternary_77554;
	// if(self.impulse == 252 && VRIsHandEmpty(self, testHeldHand) && cvar_hget(cvarh_vr_test_held_pick) >= 9)
	t4 = E (G->self)->impulse == 252.0f && qc::VRIsHandEmpty (G->self, testHeldHand);
	if (QI (t4))
	{
		t5 = qbi::cvar_hget (G->cvarh_vr_test_held_pick) >= 9.0f;
	}
	if (t4 && t5)
	{
		// VR_Test_HeldProp(floor(cvar_hget(cvarh_vr_test_held_pick)), testHeldHand);
		qc::VR_Test_HeldProp (qbi::floor (qbi::cvar_hget (G->cvarh_vr_test_held_pick)), testHeldHand);
		// else if(self.impulse == 252 && VRIsHandEmpty(self, testHeldHand))
	}
	else
	{
		t4 = E (G->self)->impulse == 252.0f;
		if (QI (t4))
		{
			F (OFS_RETURN) = qc::VRIsHandEmpty (G->self, testHeldHand);
		}
		if (t4 && F (OFS_RETURN))
		{
			// if(cvar_hget(cvarh_vr_test_held_pick) >= 0)
			t4 = qbi::cvar_hget (G->cvarh_vr_test_held_pick) >= 0.0f;
			if (QI (t4))
			{
				// vr_test_held_kind = floor(cvar_hget(cvarh_vr_test_held_pick)); // (vr_test_held_pick: one model only)
				G->vr_test_held_kind = qbi::floor (qbi::cvar_hget (G->cvarh_vr_test_held_pick));
			}
			// string testModel = "progs/gib1.mdl";
			testModel = qstr::progs_gib1_mdl.id ();
			// if(vr_test_held_kind == 1) testModel = "progs/h_player.mdl";
			switch (qcpp_case (G->vr_test_held_kind))
			{
				case 1:
					testModel = qstr::progs_h_player_mdl.id ();
					// else if(vr_test_held_kind == 2) testModel = "progs/gib2.mdl";
					break;
				case 2:
					testModel = qstr::progs_gib2_mdl.id ();
					// else if(vr_test_held_kind == 3) testModel = "progs/gib3.mdl";
					break;
				case 3:
					testModel = qstr::progs_gib3_mdl.id ();
					// else if(vr_test_held_kind == 4) testModel = "progs/h_guard.mdl";
					break;
				case 4:
					testModel = qstr::progs_h_guard_mdl.id ();
					// else if(vr_test_held_kind == 5) testModel = "progs/h_ogre.mdl";
					break;
				case 5:
					testModel = qstr::progs_h_ogre_mdl.id ();
					// else if(vr_test_held_kind == 6) testModel = "progs/h_knight.mdl";
					break;
				case 6:
					testModel = qstr::progs_h_knight_mdl.id ();
					// else if(vr_test_held_kind == 7) testModel = "progs/h_zombie.mdl";
					break;
				case 7:
					testModel = qstr::progs_h_zombie_mdl.id ();
					// else if(vr_test_held_kind == 8) testModel = "progs/h_demon.mdl";
					break;
				case 8:
					testModel = qstr::progs_h_demon_mdl.id ();
					break;
			}
			// vr_test_held_kind = vr_test_held_kind >= 8 ? 0 : vr_test_held_kind + 1;
			if (G->vr_test_held_kind >= 8.0f)
			{
				ternary_77556 = 0.0f;
			}
			else
			{
				ternary_77556 = G->vr_test_held_kind + 1.0f;
			}
			G->vr_test_held_kind = ternary_77556;
			// entity testGib = spawn();
			testGib = bi::spawn ().ofs ();
			// setmodel(testGib, testModel);
			bi::setmodel (Ent (testGib), Str (testModel));
			// testGib.movetype = MOVETYPE_BOUNCE;
			Ent (testGib).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			// testGib.solid = SOLID_NOT;
			Ent (testGib).set (&qfields::solid, 0.0f);
			// testGib.think = SUB_Remove;
			Ent (testGib).set (&qfields::think, G->SUB_Remove);
			// testGib.nextthink = time + 60;
			Ent (testGib).set (&qfields::nextthink, G->time + 60.0f);
			// VR_MakeGibGrabbable(testGib);
			qc::VR_MakeGibGrabbable (Ent (testGib));
			// if(cvar_hget(cvarh_vr_test_held_destroy))
			t4 = qbi::cvar_hget (G->cvarh_vr_test_held_destroy) != 0.0f;
			if (QI (t4))
			{
				// VR_Gib_MakeDestroyable(testGib, (testModel == "progs/gib1.mdl" || testModel == "progs/gib2.mdl" || testModel == "progs/gib3.mdl") ? 1 : 1.5); // (a head 1.5)
				t4 = QCPP_SEQ (testModel, qstr::progs_gib1_mdl) || QCPP_SEQ (testModel, qstr::progs_gib2_mdl);
				if (t4 || QCPP_SEQ (testModel, qstr::progs_gib3_mdl))
				{
					ternary_77558 = 1.0f;
				}
				else
				{
					ternary_77558 = 1.5f;
				}
				qc::VR_Gib_MakeDestroyable (Ent (testGib), ternary_77558);
			}
			// setorigin(testGib, VRGetHandPos(testHeldHand));
			bi::setorigin (Ent (testGib),
			               (E (G->self)->handpos * float (testHeldHand != 0.0f)) +
			                   (E (G->self)->offhandpos * float (testHeldHand == 0.0f)));
			// VR_Carry_Start(self, testHeldHand, testGib);
			qc::VR_Carry_Start (G->self, testHeldHand, Ent (testGib));
			// dprint("test: "); dprint(testModel); dprint(testHeldHand == cVR_MainHand ? " in the main hand\n" : " in the off hand\n");
			bi::dprint (qstr::test);
			bi::dprint (Str (testModel));
			if (testHeldHand == qk::cVR_MainHand)
			{
				ternary_77559 = qstr::in_the_main_hand_nl.id ();
			}
			else
			{
				ternary_77559 = qstr::in_the_off_hand_nl.id ();
			}
			bi::dprint (Str (ternary_77559));
		}
		// if((self.impulse == 246 || self.impulse == 247))
	}
	t5 = E (G->self)->impulse == 246.0f;
	if (!QI (t5))
	{
		t10 = E (G->self)->impulse == 247.0f;
	}
	if (t5 || t10)
	{
		// makevectors('0 1 0' * self.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		// vector aim = VRGetHeadPos(self) + v_forward * 16 - '0 0 10';
		QSETV (OFS_RETURN, qc::VRGetHeadPos (G->self));
		aim = (QV (OFS_RETURN) + (G->v_forward * 16.0f)) - glm::vec3 (0.0f, 0.0f, 10.0f);
		// float side = cvar_hget(cvarh_vr_test_projectile_side) * 0.0174533;
		side = qbi::cvar_hget (G->cvarh_vr_test_projectile_side) * 0.0174532998f;
		// vector away = v_forward * cos(side) - v_right * sin(side);
		v12 = G->v_forward * qbi::cos (side);
		away = v12 - (G->v_right * qbi::sin (side));
		// entity shooter = spawn();
		shooter = bi::spawn ().ofs ();
		// shooter.classname = "monster_test_shooter";
		Ent (shooter).set (&qfields::classname, qstr::monster_test_shooter);
		// shooter.flags = FL_MONSTER;
		Ent (shooter).set (&qfields::flags, qk::FL_MONSTER);
		// shooter.enemy = self;
		Ent (shooter).set (&qfields::enemy, G->self);
		// setorigin(shooter, aim + away * 300);
		bi::setorigin (Ent (shooter), aim + (away * 300.0f));
		// shooter.angles = vectoangles(away * -1);
		Ent (shooter).set (&qfields::angles, bi::vectoangles (away * -1.0f));
		// shooter.think = SUB_Remove;
		Ent (shooter).set (&qfields::think, G->SUB_Remove);
		// shooter.nextthink = time + 6;
		Ent (shooter).set (&qfields::nextthink, G->time + 6.0f);
		// entity player = self;
		player_77568 = G->self.ofs ();
		// float kind = 0;
		kind = 0.0f;
		// if(player.impulse == 246)
		if (E (player_77568)->impulse == 246.0f)
		{
			// kind = cvar_hget(cvarh_vr_test_projectile);
			kind = qbi::cvar_hget (G->cvarh_vr_test_projectile);
		}
		// vector dir = normalize(aim - shooter.origin);
		dir = qbi::normalize (aim - E (shooter)->origin);
		// self = shooter;
		G->self = Ent (shooter);
		// entity shot = world;
		shot = G->world.ofs ();
		// if(kind == 1)
		switch (qcpp_case (kind))
		{
			case 1:
				// shot = LaunchLaser(shooter.origin, dir);
				shot = qc::LaunchLaser (game::self (), E (shooter)->origin, dir).ofs ();
				// else if(kind == 2)
				break;
			case 2:
				// shot = launch_spike(shooter.origin, dir);
				shot = qc::launch_spike (E (shooter)->origin, dir).ofs ();
				// shot.velocity = dir * 600;
				Ent (shot).set (&qfields::velocity, dir * 600.0f);
				// shot.classname = "wizspike";
				Ent (shot).set (&qfields::classname, qstr::wizspike);
				// setmodel(shot, "progs/w_spike.mdl");
				bi::setmodel (Ent (shot), qstr::progs_w_spike_mdl);
				// setsize(shot, '0 0 0', '0 0 0');
				bi::setsize (Ent (shot), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				// else if(kind == 3)
				break;
			case 3:
				// setorigin(shooter, shooter.origin - '0 0 10'); // (it fires from 10 units above itself)
				bi::setorigin (Ent (shooter), E (shooter)->origin - glm::vec3 (0.0f, 0.0f, 10.0f));
				// ShalMissile();
				qc::ShalMissile (game::self ());
				// else if(kind == 4 || kind == 5)
				break;
			default:
				if ((kind == 4.0f) || (kind == 5.0f))
				{
					// if(kind == 4)
					if (kind == 4.0f)
					{
						// OgreFireGrenade();
						qc::OgreFireGrenade (game::self ());
						// else
						// makevectors(shooter.angles);
					}
					else
					{
						bi::makevectors (E (shooter)->angles);
						// ZombieFireGrenade('0 0 24'); // (from its origin)
						qc::ZombieFireGrenade (game::self (), glm::vec3 (0.0f, 0.0f, 24.0f));
						// for(shot = nextent(world); shot; shot = nextent(shot))
					}
					shot = bi::nextent (G->world).ofs ();
					for (;;)
					{
						frame.loop ();
						if (!shot)
							goto s223760;
						// if(shot.owner == shooter)
						if (E (shot)->owner.ofs () == shooter)
						{
							// shot.velocity = VR_Lob_Velocity(shot.origin, aim, VR_LOB_SPEED, shooter); // (at your face)
							QSETV (OFS_RETURN,
							       qc::VR_Lob_Velocity (E (shot)->origin, aim, qk::VR_LOB_SPEED, Ent (shooter)));
							Ent (shot).set (&qfields::velocity, QV (OFS_RETURN));
							// shot.vr_gren_lastvel = shot.velocity;
							Ent (shot).set (&qfields::vr_gren_lastvel, E (shot)->velocity);
							// break;
							goto s223760;
						}
						// }
						shot = bi::nextent (Ent (shot)).ofs ();
					}
				}
				// shot = launch_spike(shooter.origin, dir);
				shot = qc::launch_spike (E (shooter)->origin, dir).ofs ();
				// shot.velocity = dir * (player.impulse == 246 ? 600 : 300);
				if (E (player_77568)->impulse == 246.0f)
				{
					ternary_77574 = 600.0f;
				}
				else
				{
					ternary_77574 = 300.0f;
				}
				Ent (shot).set (&qfields::velocity, dir * ternary_77574);
				// shot.classname = "knightspike";
				Ent (shot).set (&qfields::classname, qstr::knightspike);
				// self = player;
				break;
		}
	s223760:
		G->self = Ent (player_77568);
		// dprint(sprintf("test: projectile %g from %v at %v\n", kind, shooter.origin, aim));
		bi::dprint (bi::sprintf (qstr::test_projectile_g_from_v_at, kind, E (shooter)->origin, aim));
	}
	// if(self.impulse == 210)
	if (E (G->self)->impulse == 210.0f)
	{
		// VR_GrenShot_TestShoot();
		qc::VR_GrenShot_TestShoot ();
	}
	// if(self.impulse == 211)
	if (E (G->self)->impulse == 211.0f)
	{
		// VR_GrenShot_TestDud();
		qc::VR_GrenShot_TestDud ();
	}
	// if(self.impulse == 240)
	if (E (G->self)->impulse == 240.0f)
	{
		// entity lobber = world;
		lobber = G->world.ofs ();
		// float lobberDist = 4000;
		lobberDist = 4000.0f;
		// for(entity near = findradius(self.origin, 4000); near; near = near.chain)
		RadiusList inRange (E (G->self)->origin, 4000.0f);
		near_ = inRange.next ();
		for (;;)
		{
			frame.loop ();
			if (!near_)
				break;
			// if((near.flags & FL_MONSTER) && near.health > 0 && vlen(near.origin - self.origin) < lobberDist &&
			t5 = (float)((int)E (near_)->flags & (int)qk::FL_MONSTER);
			t10 = t5 != 0.0f;
			if (QI (t10))
			{
				t10 = E (near_)->health > 0.0f;
			}
			t5 = t5 && t10;
			if (QI (t5))
			{
				t10 = qbi::vlen (E (near_)->origin - E (G->self)->origin) < lobberDist;
			}
			t5 = t5 && t10;
			if (QI (t5))
			{
				// (substring(near.classname, 0, 12) == "monster_ogre" || near.classname == "monster_zombie"))
				t10 = QCPP_SEQ (bi::substring (E (near_)->classname, 0.0f, 12.0f).id (), qstr::monster_ogre);
				if (!QI (t10))
				{
					t11 = QI (QCPP_SEQ (E (near_)->classname, qstr::monster_zombie));
				}
				t10 = t10 || QF (t11);
			}
			if (t5 && t10)
			{
				// lobber = near;
				lobber = near_;
				// lobberDist = vlen(near.origin - self.origin);
				lobberDist = qbi::vlen (E (near_)->origin - E (G->self)->origin);
			}
			// }
			near_ = inRange.next ();
		}
		// if(lobber != world)
		if (lobber != G->world.ofs ())
		{
			// entity lobPlayer = self;
			lobPlayer = G->self.ofs ();
			// self = lobber;
			G->self = Ent (lobber);
			// self.enemy = lobPlayer;
			game::self ().set (&qfields::enemy, Ent (lobPlayer));
			// self.angles_y = vectoyaw(lobPlayer.origin - self.origin);
			bi::vectoyaw (E (lobPlayer)->origin - E (G->self)->origin);
			QSETF (G->self, fld::angles_y, 223830, F (OFS_RETURN));
			// dprint(sprintf("test: %s at %v throws at you at %v\n", self.classname, self.origin, lobPlayer.origin));
			bi::dprint (bi::sprintf (qstr::test_s_at_v_throws_at,
			                         E (G->self)->classname.bits (),
			                         E (G->self)->origin,
			                         E (lobPlayer)->origin));
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// if(self.classname == "monster_zombie")
			if (QCPP_SEQ (E (G->self)->classname, qstr::monster_zombie))
			{
				// ZombieFireGrenade('-10 -22 30');
				qc::ZombieFireGrenade (game::self (), glm::vec3 (-10.0f, -22.0f, 30.0f));
				// else
				// float lobFlags = self.spawnflags;
			}
			else
			{
				lobFlags = E (G->self)->spawnflags;
				// if(cvar_hget(cvarh_vr_test_projectile) == 6)
				t5 = qbi::cvar_hget (G->cvarh_vr_test_projectile) == 6.0f;
				if (QI (t5))
				{
					// self.spawnflags = self.spawnflags | OGRE_BOSS; // (a multi-grenade)
					game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::OGRE_BOSS));
				}
				// OgreFireGrenade();
				qc::OgreFireGrenade (game::self ());
				// self.spawnflags = lobFlags;
				game::self ().set (&qfields::spawnflags, lobFlags);
				// self = lobPlayer;
			}
			G->self = Ent (lobPlayer);
		}
		// if(self.impulse == 198) // QVR: the monster spawned last punched in the face: teeth (vr_teeth.qc)
	}
	if (E (G->self)->impulse == 198.0f)
	{
		// VR_Teeth_Test();
		qc::VR_Teeth_Test ();
	}
	// if(self.impulse == 242) // QVR: the nearest melee monster strikes you now (parry tests; vr_melee.qc)
	if (E (G->self)->impulse == 242.0f)
	{
		// VR_Parry_TestBlow();
		qc::VR_Parry_TestBlow ();
	}
	// if(self.impulse == 248) // QVR: a knight 64 units ahead (parry tests)
	if (E (G->self)->impulse == 248.0f)
	{
		// makevectors('0 1 0' * self.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		// vector knightAt = self.origin + v_forward * 64;
		knightAt = E (G->self)->origin + (G->v_forward * 64.0f);
		// entity knightPlayer = self;
		knightPlayer = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "monster_knight";
		game::self ().set (&qfields::classname, qstr::monster_knight);
		// setorigin(self, knightAt);
		bi::setorigin (G->self, knightAt);
		// self.angles_y = knightPlayer.v_viewangle_y + 180;
		QSETF (G->self, fld::angles_y, 223887, E (knightPlayer)->v_viewangle.y + 180.0f);
		// vr_agr_hold = vr_agr_hold + 1; // (the stock knight: these tests are its)
		G->vr_agr_hold = G->vr_agr_hold + 1.0f;
		// monster_knight();
		qc::monster_knight ();
		// vr_agr_hold = vr_agr_hold - 1;
		G->vr_agr_hold = G->vr_agr_hold - 1.0f;
		// self = knightPlayer;
		G->self = Ent (knightPlayer);
	}
	// if(self.impulse == 219) // QVR: shove the nearest monster (enemy shove tests; vr_enemyshove.qc)
	if (E (G->self)->impulse == 219.0f)
	{
		// VR_EnemyShove_TestShoveNearest();
		qc::VR_EnemyShove_TestShoveNearest ();
	}
	// if(self.impulse == 221) // QVR: a blast at your feet in 3 s (knocked off a hold; vr_enemyshove.qc)
	if (E (G->self)->impulse == 221.0f)
	{
		// VR_Climb_TestBlast();
		qc::VR_Climb_TestBlast (game::self ());
	}
	// if(self.impulse == 249) // QVR: does the pose parry a blow from ahead? (developer 1)
	if (E (G->self)->impulse == 249.0f)
	{
		// VR_Parry_Probe();
		qc::VR_Parry_Probe (game::self ());
	}
	// if(self.impulse == 250) // QVR: an armour 24 units ahead: green, yellow, red in turn (wearable armour tests)
	if (E (G->self)->impulse == 250.0f)
	{
		// makevectors('0 1 0' * self.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		// vector armorAt = self.origin + v_forward * 24;
		armorAt = E (G->self)->origin + (G->v_forward * 24.0f);
		// entity armorPlayer = self;
		armorPlayer = G->self.ofs ();
		// float armorKind = vr_test_armor_kind;
		armorKind = G->vr_test_armor_kind;
		// vr_test_armor_kind = armorKind >= 2 ? 0 : armorKind + 1;
		if (armorKind >= 2.0f)
		{
			ternary_77589 = 0.0f;
		}
		else
		{
			ternary_77589 = armorKind + 1.0f;
		}
		G->vr_test_armor_kind = ternary_77589;
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// setorigin(self, armorAt);
		bi::setorigin (G->self, armorAt);
		// self.angles_y = armorPlayer.v_viewangle_y + 90;
		QSETF (G->self, fld::angles_y, 223929, E (armorPlayer)->v_viewangle.y + 90.0f);
		// if(armorKind == 0)
		if (armorKind == 0.0f)
		{
			// self.classname = ITEM_NAME_ARMOR1;
			game::self ().set (&qfields::classname, game::Str (G->ITEM_NAME_ARMOR1_));
			// item_armor1();
			qc::item_armor1 (game::self ());
			// else if(armorKind == 1)
		}
		else if (armorKind == 1.0f)
		{
			// self.classname = ITEM_NAME_ARMOR2;
			game::self ().set (&qfields::classname, game::Str (G->ITEM_NAME_ARMOR2_));
			// item_armor2();
			qc::item_armor2 (game::self ());
			// else
			// self.classname = ITEM_NAME_ARMORINV;
		}
		else
		{
			game::self ().set (&qfields::classname, game::Str (G->ITEM_NAME_ARMORINV_));
			// item_armorInv();
			qc::item_armorInv (game::self ());
			// dprint("test: "); dprint(self.classname); dprint(" at "); dprint(vtos(armorAt)); dprint(", head ");
		}
		bi::dprint (qstr::test);
		bi::dprint (E (G->self)->classname);
		bi::dprint (qstr::at);
		bi::dprint (bi::vtos (armorAt));
		bi::dprint (qstr::head);
		// dprint(vtos(VRGetHeadPos(armorPlayer))); dprint(" yaw "); dprint(ftos(armorPlayer.v_viewangle_y)); dprint(", hands ");
		bi::dprint (bi::vtos (qc::VRGetHeadPos (Ent (armorPlayer))));
		bi::dprint (qstr::yaw);
		bi::dprint (bi::ftos (E (armorPlayer)->v_viewangle.y));
		bi::dprint (qstr::hands);
		// dprint(vtos(armorPlayer.offhandpos)); dprint(" "); dprint(vtos(armorPlayer.handpos)); dprint("\n");
		bi::dprint (bi::vtos (E (armorPlayer)->offhandpos));
		bi::dprint (qstr::space);
		bi::dprint (bi::vtos (E (armorPlayer)->handpos));
		bi::dprint (qstr::nl);
		// vr_test_armor_last = self;
		G->vr_test_armor_last = G->self;
		// self = armorPlayer;
		G->self = Ent (armorPlayer);
	}
	// if(self.impulse == 251 && vr_test_armor_last != world)
	if ((E (G->self)->impulse == 251.0f) && (G->vr_test_armor_last != G->world))
	{
		// vr_test_armor_last.wait = 3;
		G->vr_test_armor_last.set (&qfields::wait, 3.0f);
	}
	// return FALSE;
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_TestImpulse ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TestImpulse ();
}
} // namespace qct

#endif // QVR_TESTS
