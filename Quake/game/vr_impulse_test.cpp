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
#include "vr/vr_weapon_ids.h"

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
constexpr int VR_TestImpulse = 3302;
constexpr int SUB_Remove = 881;
constexpr int VR_Carry_Handtouch = 1073;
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
	// QVR test: the weapons moved, and what has which (vr_weaponinst_test.qc)
	if (E (G->self)->impulse == 120.0f)
	{
		qc::VR_WeaponInst_Test ();
		game::self ().set (&qfields::impulse, 0.0f);
		return 1.0f;
	}
	// QVR test: immersive reloading's steps (vr_reload_test.qc)
	if (E (G->self)->impulse == 125.0f)
	{
		qc::VR_Reload_Test ();
		game::self ().set (&qfields::impulse, 0.0f);
		return 1.0f;
	}
	// QVR: a backpack of your ammo ahead (physics tests)
	if (E (G->self)->impulse == 243.0f)
	{
		playerOrigin = E (G->self)->origin;
		bi::makevectors (E (G->self)->v_angle);
		game::self ().set (&qfields::origin, (playerOrigin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		qc::DropBackpack (game::self ());
		game::self ().set (&qfields::origin, playerOrigin);
	}
	// QVR: a grunt 64 units ahead (shove and ledge tests)
	if (E (G->self)->impulse == 244.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_angle.y);
		gruntAt = E (G->self)->origin + (G->v_forward * 64.0f);
		player = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, qstr::monster_army);
		bi::setorigin (G->self, gruntAt);
		gruntFacing = qbi::cvar_hget (G->cvarh_vr_test_spawn_facing);
		t0 = (gruntFacing == 1.0f) || (gruntFacing == 2.0f);
		t0 = t0 || (gruntFacing == 4.0f);
		t1 = gruntFacing == 5.0f;
		if (t0 || t1)
		{
			F (OFS_RETURN) = qc::VR_TestSpawn_FacingYaw (Ent (player));
			QSETF (G->self, fld::angles_y, 222675, F (OFS_RETURN));
		}
		else if (gruntFacing != 3.0f)
		{
			t1 = QF (QCPP_ADDRESS (G->self, fld::angles_y, 222682));
			QCPP_STOREP (QI (t1), QI (E (player)->v_angle.y + 180.0f));
		}
		qc::monster_army ();
		G->self = Ent (player);
	}
	// QVR: precise hit detection's test (VR_Test_Hits)
	if (E (G->self)->impulse == 238.0f)
	{
		qc::VR_Test_Hits (game::self ());
	}
	// QVR: and with nails (VR_Test_Missiles),
	if (E (G->self)->impulse == 237.0f)
	{
		qc::VR_Test_Missiles (0.0f);
	}
	// rockets,
	if (E (G->self)->impulse == 236.0f)
	{
		qc::VR_Test_Missiles (1.0f);
	}
	// a nail with the grappling hook's class,
	if (E (G->self)->impulse == 234.0f)
	{
		qc::VR_Test_Missiles (2.0f);
	}
	// and what they touched
	if (E (G->self)->impulse == 235.0f)
	{
		qc::VR_Test_MissilesReport ();
	}
	// QVR test: the chainsaws in your hands nearly empty (vr_chainsaw.qc)
	if (E (G->self)->impulse == 227.0f)
	{
		qc::VR_Chainsaw_Impulse (game::self (), 1.0f);
	}
	// QVR test: the chainsaw lying nearest you into an empty hand
	if (E (G->self)->impulse == 229.0f)
	{
		qc::VR_Chainsaw_TakeNearest ();
	}
	// QVR test: a sword's blade (126) or a crowbar (127) in the main hand strikes the wall or floor the view looks a
	t0 = E (G->self)->impulse == 126.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 127.0f;
	}
	if (t0 || t1)
	{
		bi::makevectors (E (G->self)->v_angle);
		eye = E (G->self)->origin + E (G->self)->view_ofs;
		b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
		if (E (G->self)->impulse == 126.0f)
		{
			ternary = qk::VR_MTHING_SWORD;
		}
		else
		{
			ternary = qk::VR_MTHING_CROWBAR;
		}
		Ent (b).set (&qfields::mh_thing, ternary);
		Ent (b).set (&qfields::mh_kind, qk::VR_MKIND_SLASH);
		Ent (b).set (&qfields::mh_c_blunt, 0.0f);
		across = G->v_right;
		bi::traceline (eye, eye + (G->v_forward * 512.0f), 1.0f, G->self);
		G->v_forward = across;
		qc::VRSetMeleeHitSoundPlayed (game::self (), qk::cVR_MainHand, 0.0f);
		qc::VR_Melee_WallMark (game::self (), qk::cVR_MainHand, 20.0f, 0.0f);
		bi::bprint (
		    bi::sprintf (qstr::melee_mark_test_the_main_hand, E (b)->mh_thing, G->trace_endpos, G->trace_plane_normal));
	}
	// QVR test: the crowbar lying nearest you into an empty hand
	if (E (G->self)->impulse == 216.0f)
	{
		qc::VR_Crowbar_TakeNearest ();
	}
	// QVR test: a crowbar dropped ahead of you (VR_Crowbar_Spawn)
	if (E (G->self)->impulse == 217.0f)
	{
		qc::VR_Crowbar_SpawnAhead (game::self ());
	}
	// QVR test: the enemy gun lying nearest you into an empty hand
	if (E (G->self)->impulse == 212.0f)
	{
		qc::VR_EnemyGuns_TakeNearest ();
	}
	// QVR test: the enemy guns in your hands left with one shot
	if (E (G->self)->impulse == 214.0f)
	{
		qc::VR_EnemyGuns_Impulse (game::self (), 1.0f);
	}
	// QVR test: Mjolnir in the main hand strikes its lightning now
	if (E (G->self)->impulse == 215.0f)
	{
		// if(VRGetEntWeapon(self, cVR_MainHand) == WID_MJOLNIR && self.ammo_cells >= 15)
		t0 = E (G->self)->weapon;
		t3 = t0 + (E (G->self)->weapon2 * 0.0f);
		t2 = t3 == WID_MJOLNIR;
		if (QI (t2))
		{
			t3 = E (G->self)->ammo_cells >= 15.0f;
		}
		if (t2 && t3)
		{
			qc::HIP_FireMjolnirLightning (qk::cVR_MainHand,
			                              (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f));
			// VRGetEntWeapon(self, cVR_MainHand), self.ammo_cells));
		}
		else
		{
			t2 = E (G->self)->weapon;
			t5 = t2 + (E (G->self)->weapon2 * 0.0f);
			bi::bprint (bi::sprintf (qstr::impulse_215_no_mjolnir_in_the, t5, E (G->self)->ammo_cells));
			// QVR test: the chainsaws in your hands dropped (running: they run on)
		}
	}
	if (E (G->self)->impulse == 220.0f)
	{
		qc::VR_Chainsaw_DropAll (game::self ());
	}
	// QVR test: the chainsaws in your hands started (no cord pulled)
	if (E (G->self)->impulse == 230.0f)
	{
		qc::VR_Chainsaw_StartAll (game::self ());
	}
	// QVR test: the nearest prop flung at a monster or you (VR_Test_Fling)
	if (E (G->self)->impulse == 232.0f)
	{
		qc::VR_Test_Fling (game::self ());
	}
	// QVR test: a two-handed throw's sparing of blows (VR_Throw_Test2H)
	if (E (G->self)->impulse == 204.0f)
	{
		qc::VR_Throw_Test2H (game::self ());
	}
	// QVR test: the nearest prop thrown up as yours (VR_Throw_TestUp)
	if (E (G->self)->impulse == 222.0f)
	{
		qc::VR_Throw_TestUp (game::self ());
	}
	// QVR test: an empty hand takes the nearest grappling gun lying about
	if (E (G->self)->impulse == 231.0f)
	{
		qc::VR_Grapple_TestTake ();
	}
	// QVR test: you touch what the hooks are in (a pickup is taken)
	if (E (G->self)->impulse == 233.0f)
	{
		qc::VR_Grapple_TestTouch ();
	}
	// QVR test: an axe thrown ahead (vr_test_axe; vr_axestick.qc)
	if (E (G->self)->impulse == 209.0f)
	{
		qc::VR_AxeStick_TestThrow ();
	}
	// QVR test: your main hand on the nearest stuck axe's handle
	if (E (G->self)->impulse == 207.0f)
	{
		qc::VR_AxeStick_TestReach (game::self ());
	}
	// QVR test: crate cover (a crate to crouch behind, a grunt beyond)
	if (E (G->self)->impulse == 223.0f)
	{
		qc::VR_Test_CrateCover ();
	}
	// QVR test: whether the crate cover test's grunt sees you
	if (E (G->self)->impulse == 224.0f)
	{
		qc::VR_Test_CrateCoverReport ();
	}
	// QVR: a monster or a box ahead, facing you (vr_test_spawn; weapons against models)
	if (E (G->self)->impulse == 241.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		v3 = E (G->self)->origin;
		spawnAt = v3 + (G->v_forward * qbi::cvar_hget (G->cvarh_vr_test_spawn_dist));
		spawnKind = qbi::cvar_hget (G->cvarh_vr_test_spawn);
		spawnPlayer = G->self.ofs ();
		spawned = G->world.ofs ();
		if ((spawnKind == 105.0f) || (spawnKind == 106.0f))
		{
			// (on the floor)
			bi::traceline (spawnAt, spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
			spawnAt = G->trace_endpos;
		}
		if (spawnKind == 105.0f)
		{
			spawned = qc::VR_Test_Spawn (Ent (spawnPlayer), 1.0f, spawnAt, -1.0f).ofs ();
			if (spawned)
			{
				Ent (spawned).set (&qfields::takedamage, qk::DAMAGE_AIM);
				qc::T_Damage (Ent (spawned), G->world, G->world, E (spawned)->health + 200.0f);
				bi::setorigin (Ent (spawned), spawnAt + glm::vec3 (0.0f, 0.0f, 1.0f));
				Ent (spawned).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				Ent (spawned).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				bi::dprint (bi::sprintf (qstr::test_spawn_s_s_head_at,
				                         E (spawned)->classname.bits (),
				                         E (spawned)->origin,
				                         E (spawned)->mins,
				                         E (spawned)->maxs,
				                         E (spawned)->vr_gib));
			}
			spawned = G->world.ofs ();
		}
		else if (spawnKind == 106.0f)
		{
			G->self = Ent (bi::spawn ().ofs ());
			bi::setorigin (G->self, spawnAt + glm::vec3 (0.0f, 0.0f, 1.0f));
			qc::ThrowGib (game::self (), qstr::progs_gib1_mdl, -10.0f);
			lying = bi::find (G->world, fld::classname, qstr::empty).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!lying)
					break;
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
					Ent (lying).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					Ent (lying).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					bi::dprint (
					    bi::sprintf (qstr::test_spawn_a_gib_at_v, E (lying)->origin, E (lying)->mins, E (lying)->maxs));
				}
				lying = bi::find (Ent (lying), fld::classname, qstr::empty).ofs ();
			}
			bi::remove (G->self);
			G->self = Ent (spawnPlayer);
		}
		else if ((spawnKind >= 107.0f) && (spawnKind <= 109.0f))
		{
			// (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f), spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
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
		}
		else if ((spawnKind >= 120.0f) && (spawnKind <= 124.0f))
		{
			// (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f), spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
			spawned = qc::VR_Crate_ClimbTestSpawn (G->trace_endpos, E (spawnPlayer)->v_viewangle.y, spawnKind - 119.0f).ofs ();
		}
		else if ((spawnKind == 111.0f) || (spawnKind == 112.0f))
		{
			// (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f),
			               spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f),
			               1.0f,
			               Ent (spawnPlayer));
			G->self = Ent (bi::spawn ().ofs ());
			v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spawnPlayer)->v_viewangle.y + 90.0f);
			game::self ().set (&qfields::angles, v3);
			if (spawnKind == 112.0f)
			{
				ternary_77523 = 1.0f;
			}
			else
			{
				ternary_77523 = 0.0f;
			}
			game::self ().set (&qfields::spawnflags, ternary_77523);
			bi::setorigin (G->self, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 20.0f));
			qc::vr_barrel (game::self ());
			spawned = G->self.ofs ();
			G->self = Ent (spawnPlayer);
		}
		else if ((spawnKind == 114.0f) || (spawnKind == 115.0f))
		{
			G->self = Ent (bi::spawn ().ofs ());
			bi::setorigin (G->self, spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f));
			if (spawnKind == 114.0f)
			{
				bi::setmodel (G->self, qstr::progs_vr_plank1_mdl);
				qc::VR_CratePiece_Setup (G->self);
			}
			else
			{
				game::self ().set (&qfields::model, qstr::progs_vr_brick1_mdl);
				qc::vr_debris_piece (game::self ());
			}
			spawned = G->self.ofs ();
			G->self = Ent (spawnPlayer);
		}
		else if (spawnKind == 116.0f)
		{
			// (on the floor)
			bi::traceline (spawnAt + glm::vec3 (0.0f, 0.0f, 8.0f),
			               spawnAt - glm::vec3 (0.0f, 0.0f, 256.0f),
			               1.0f,
			               Ent (spawnPlayer));
			G->self = Ent (bi::spawn ().ofs ());
			bi::setorigin (G->self, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 16.0f));
			v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spawnPlayer)->v_viewangle.y + 90.0f);
			game::self ().set (&qfields::angles, v3);
			qc::VR_PickupTest_SpawnFunc (game::self (), WID_SUPER_SHOTGUN);
			bi::dprint (bi::sprintf (qstr::test_spawn_s_at_v_nl, E (G->self)->classname.bits (), E (G->self)->origin));
			spawned = G->self.ofs ();
			G->self = Ent (spawnPlayer);
		}
		else if (spawnKind == 110.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (spawnPlayer)->v_viewangle.y);
			pieceIndex = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(pieceIndex < 9.0f))
					break;
				if (pieceIndex < 5.0f)
				{
					ternary_77526 = 0.0f;
				}
				else
				{
					ternary_77526 = 1.0f;
				}
				pieceRow = ternary_77526;
				if (pieceRow != 0.0f)
				{
					ternary_77528 = (pieceIndex - 5.0f) - 1.5f;
				}
				else
				{
					ternary_77528 = pieceIndex - 2.0f;
				}
				pieceCol = ternary_77528;
				G->self = Ent (bi::spawn ().ofs ());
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
				if (pieceRow != 0.0f)
				{
					ternary_77530 = pieceIndex - 5.0f;
				}
				else
				{
					ternary_77530 = pieceIndex;
				}
				game::self ().set (&qfields::skin, ternary_77530);
				v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * ((E (spawnPlayer)->v_viewangle.y + 90.0f) + (pieceIndex * 37.0f));
				game::self ().set (&qfields::angles, v3);
				bi::setorigin (G->self,
				               ((spawnAt + ((G->v_right * pieceCol) * 12.0f)) + ((G->v_forward * pieceRow) * 14.0f)) +
				                   glm::vec3 (0.0f, 0.0f, 8.0f));
				qc::vr_debris_piece (game::self ());
				pieceIndex = pieceIndex + 1.0f;
			}
			G->self = Ent (spawnPlayer);
			// (AD support: 200.. AD's monsters, by the dispenser below)
		}
		else if ((spawnKind >= 100.0f) && (spawnKind < 200.0f))
		{
			G->self = Ent (bi::spawn ().ofs ());
			// a box's origin is its corner: its middle there
			bi::setorigin (G->self, spawnAt - glm::vec3 (16.0f, 16.0f, 0.0f));
			switch (qcpp_case (spawnKind))
			{
				case 100:
					qc::item_health (game::self ());
					// 40 kg (grappling hook tests)
					break;
				case 102:
					qc::misc_explobox (game::self ());
					// 25 kg
					break;
				case 103:
					qc::misc_explobox2 (game::self ());
					// one that never blows up (shot pushes)
					break;
				case 104:
					qc::misc_explobox (game::self ());
					game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
					// the silver key (taken at a holster: vr_collect_fx tests)
					break;
				case 113:
					game::self ().set (&qfields::classname, qstr::item_key1);
					qc::item_key1 (game::self ());
					break;
				default:
					qc::item_shells (game::self ());
					// (its final size from the first frame)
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
				G->self = G->world;
			}
			spawned = G->self.ofs ();
			spawnYaw = qbi::cvar_hget (G->cvarh_vr_test_spawn_yaw);
			spawnTilt = qbi::cvar_hget (G->cvarh_vr_test_spawn_tilt);
			if ((spawnYaw != 0.0f) || (spawnTilt != 0.0f))
			{
				spawnMid = (E (G->self)->mins + E (G->self)->maxs) * 0.5f;
				spawnAt2 = E (G->self)->origin + spawnMid;
				spawnFloor = E (G->self)->origin.z + E (G->self)->mins.z;
				qc::VR_Carry_Loose (G->self);
				v3 = (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spawnPlayer)->v_viewangle.y + spawnYaw)) +
				     (glm::vec3 (0.0f, 0.0f, 1.0f) * spawnTilt);
				game::self ().set (&qfields::angles, v3);
				spawnTurned = spawnAt2 - bi::modelpoint (G->self, E (G->self)->angles, spawnMid);
				spawnLow = 999999.0f;
				c = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(c < 8.0f))
						break;
					corner = E (G->self)->mins;
					if ((float)((int)c & (int)1.0f) != 0.0f)
					{
						corner.x = E (G->self)->maxs.x;
					}
					if ((float)((int)c & (int)2.0f) != 0.0f)
					{
						corner.y = E (G->self)->maxs.y;
					}
					if ((float)((int)c & (int)4.0f) != 0.0f)
					{
						corner.z = E (G->self)->maxs.z;
					}
					corner = bi::modelpoint (G->self, E (G->self)->angles, corner);
					spawnLow = qbi::min_ (spawnLow, spawnTurned.z + corner.z);
					c = c + 1.0f;
				}
				spawnTurned.z = ((spawnTurned.z + spawnFloor) + 0.5f) - spawnLow;
				bi::setorigin (G->self, spawnTurned);
				game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				v3 = E (G->self)->origin;
				v3 = v3 + bi::modelpoint (G->self, E (G->self)->angles, spawnMid);
				bi::dprint (bi::sprintf (qstr::test_spawn_s_turned_v_at,
				                         E (G->self)->classname.bits (),
				                         E (G->self)->angles,
				                         E (G->self)->origin,
				                         v3));
			}
		}
		else
		{
			spawnFacing = qbi::cvar_hget (G->cvarh_vr_test_spawn_facing);
			// (given before its spawn function: its ideal_yaw too)
			spawnFaceYaw = qc::VR_TestSpawn_FacingYaw (Ent (spawnPlayer));
			spawned = qc::VR_Test_Spawn (Ent (spawnPlayer), spawnKind, spawnAt, spawnFaceYaw).ofs ();
			if (spawned)
			{
				if (spawnFaceYaw >= 0.0f)
				{
					QSETF (spawned, fld::angles_y, 223328, spawnFaceYaw);
				}
				else if (spawnFacing != 3.0f)
				{
					QSETF (spawned, fld::angles_y, 223335, E (spawnPlayer)->v_viewangle.y + 180.0f);
				}
			}
		}
		G->self = Ent (spawnPlayer);
		t5 = spawnKind < 100.0f;
		t4 = (spawned != G->world.ofs ()) && t5;
		if (QI (t4))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_spawn_dead);
		}
		if (t4 && F (OFS_RETURN))
		{
			// (walkmonster_start gives it a moment later)
			Ent (spawned).set (&qfields::takedamage, qk::DAMAGE_AIM);
			if (qbi::cvar_hget (G->cvarh_vr_test_spawn_dead) == 3.0f && !qbi::cvar_hget (G->cvarh_vr_ragdoll))
			{
				bi::cvar_set (qstr::vr_ragdoll, qstr::n1);
				bi::dprint (qstr::vr_test_spawn_dead_3_ragdolls);
			}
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
		t5 = spawnKind >= 100.0f;
		t4 = (spawned != G->world.ofs ()) && t5;
		if (QI (t4))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_spawn_hold);
		}
		if (t4 && F (OFS_RETURN))
		{
			t4 = E (spawned)->handtouch == game::Fn (fnum::VR_Carry_Handtouch);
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
				qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (spawned));
			}
			else
			{
				bi::bprint (bi::sprintf (qstr::test_spawn_s_not_put_in, E (spawned)->classname.bits ()));
				// QVR: a gib in the empty off hand (held gib tests)
			}
		}
	}
	if (E (G->self)->impulse == 245.0f)
	{
		qc::ThrowGib (game::self (), qstr::progs_gib1_mdl, -10.0f);
		gib = bi::find (G->world, fld::classname, qstr::empty).ofs ();
		newest = G->world.ofs ();
		for (;;)
		{
			frame.loop ();
			if (!gib)
				break;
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
				newest = gib;
			}
			gib = bi::find (Ent (gib), fld::classname, qstr::empty).ofs ();
		}
		if (newest != G->world.ofs () && qc::VRIsHandEmpty (G->self, qk::cVR_OffHand))
		{
			// setorigin(newest, VRGetHandPos(cVR_OffHand));
			bi::setorigin (Ent (newest), (E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f));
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
	t4 = E (G->self)->impulse == 252.0f && qc::VRIsHandEmpty (G->self, testHeldHand);
	if (QI (t4))
	{
		t5 = qbi::cvar_hget (G->cvarh_vr_test_held_pick) >= 9.0f;
	}
	if (t4 && t5)
	{
		qc::VR_Test_HeldProp (qbi::floor (qbi::cvar_hget (G->cvarh_vr_test_held_pick)), testHeldHand);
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
			t4 = qbi::cvar_hget (G->cvarh_vr_test_held_pick) >= 0.0f;
			if (QI (t4))
			{
				// (vr_test_held_pick: one model only)
				G->vr_test_held_kind = qbi::floor (qbi::cvar_hget (G->cvarh_vr_test_held_pick));
			}
			testModel = qstr::progs_gib1_mdl.id ();
			switch (qcpp_case (G->vr_test_held_kind))
			{
				case 1:
					testModel = qstr::progs_h_player_mdl.id ();
					break;
				case 2:
					testModel = qstr::progs_gib2_mdl.id ();
					break;
				case 3:
					testModel = qstr::progs_gib3_mdl.id ();
					break;
				case 4:
					testModel = qstr::progs_h_guard_mdl.id ();
					break;
				case 5:
					testModel = qstr::progs_h_ogre_mdl.id ();
					break;
				case 6:
					testModel = qstr::progs_h_knight_mdl.id ();
					break;
				case 7:
					testModel = qstr::progs_h_zombie_mdl.id ();
					break;
				case 8:
					testModel = qstr::progs_h_demon_mdl.id ();
					break;
			}
			if (G->vr_test_held_kind >= 8.0f)
			{
				ternary_77556 = 0.0f;
			}
			else
			{
				ternary_77556 = G->vr_test_held_kind + 1.0f;
			}
			G->vr_test_held_kind = ternary_77556;
			testGib = bi::spawn ().ofs ();
			bi::setmodel (Ent (testGib), Str (testModel));
			Ent (testGib).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			Ent (testGib).set (&qfields::solid, qk::SOLID_NOT);
			Ent (testGib).set (&qfields::think, game::Fn (fnum::SUB_Remove));
			Ent (testGib).set (&qfields::nextthink, G->time + 60.0f);
			qc::VR_MakeGibGrabbable (Ent (testGib));
			t4 = qbi::cvar_hget (G->cvarh_vr_test_held_destroy) != 0.0f;
			if (QI (t4))
			{
				// (a head 1.5)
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
			bi::setorigin (Ent (testGib),
			               (E (G->self)->handpos * float (testHeldHand != 0.0f)) +
			                   (E (G->self)->offhandpos * float (testHeldHand == 0.0f)));
			qc::VR_Carry_Start (G->self, testHeldHand, Ent (testGib));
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
	}
	t5 = E (G->self)->impulse == 246.0f;
	if (!QI (t5))
	{
		t10 = E (G->self)->impulse == 247.0f;
	}
	if (t5 || t10)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		QSETV (OFS_RETURN, qc::VRGetHeadPos (G->self));
		aim = (QV (OFS_RETURN) + (G->v_forward * 16.0f)) - glm::vec3 (0.0f, 0.0f, 10.0f);
		side = qbi::cvar_hget (G->cvarh_vr_test_projectile_side) * 0.0174532998f;
		v12 = G->v_forward * qbi::cos (side);
		away = v12 - (G->v_right * qbi::sin (side));
		shooter = bi::spawn ().ofs ();
		Ent (shooter).set (&qfields::classname, qstr::monster_test_shooter);
		Ent (shooter).set (&qfields::flags, qk::FL_MONSTER);
		Ent (shooter).set (&qfields::enemy, G->self);
		bi::setorigin (Ent (shooter), aim + (away * 300.0f));
		Ent (shooter).set (&qfields::angles, bi::vectoangles (away * -1.0f));
		Ent (shooter).set (&qfields::think, game::Fn (fnum::SUB_Remove));
		Ent (shooter).set (&qfields::nextthink, G->time + 6.0f);
		player_77568 = G->self.ofs ();
		kind = 0.0f;
		if (E (player_77568)->impulse == 246.0f)
		{
			kind = qbi::cvar_hget (G->cvarh_vr_test_projectile);
		}
		dir = qbi::normalize (aim - E (shooter)->origin);
		G->self = Ent (shooter);
		shot = G->world.ofs ();
		switch (qcpp_case (kind))
		{
			case 1:
				shot = qc::LaunchLaser (game::self (), E (shooter)->origin, dir).ofs ();
				break;
			case 2:
				shot = qc::launch_spike (E (shooter)->origin, dir).ofs ();
				Ent (shot).set (&qfields::velocity, dir * 600.0f);
				Ent (shot).set (&qfields::classname, qstr::wizspike);
				bi::setmodel (Ent (shot), qstr::progs_w_spike_mdl);
				bi::setsize (Ent (shot), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				break;
			case 3:
				// (it fires from 10 units above itself)
				bi::setorigin (Ent (shooter), E (shooter)->origin - glm::vec3 (0.0f, 0.0f, 10.0f));
				qc::ShalMissile (game::self ());
				break;
			default:
				if ((kind == 4.0f) || (kind == 5.0f))
				{
					if (kind == 4.0f)
					{
						qc::OgreFireGrenade (game::self ());
					}
					else
					{
						bi::makevectors (E (shooter)->angles);
						// (from its origin)
						qc::ZombieFireGrenade (game::self (), glm::vec3 (0.0f, 0.0f, 24.0f));
					}
					shot = bi::nextent (G->world).ofs ();
					for (;;)
					{
						frame.loop ();
						if (!shot)
							goto s223760;
						if (E (shot)->owner.ofs () == shooter)
						{
							// (at your face)
							QSETV (OFS_RETURN,
							       qc::VR_Lob_Velocity (E (shot)->origin, aim, qk::VR_LOB_SPEED, Ent (shooter)));
							Ent (shot).set (&qfields::velocity, QV (OFS_RETURN));
							Ent (shot).set (&qfields::vr_gren_lastvel, E (shot)->velocity);
							goto s223760;
						}
						shot = bi::nextent (Ent (shot)).ofs ();
					}
				}
				shot = qc::launch_spike (E (shooter)->origin, dir).ofs ();
				if (E (player_77568)->impulse == 246.0f)
				{
					ternary_77574 = 600.0f;
				}
				else
				{
					ternary_77574 = 300.0f;
				}
				Ent (shot).set (&qfields::velocity, dir * ternary_77574);
				Ent (shot).set (&qfields::classname, qstr::knightspike);
				break;
		}
	s223760:
		G->self = Ent (player_77568);
		bi::dprint (bi::sprintf (qstr::test_projectile_g_from_v_at, kind, E (shooter)->origin, aim));
	}
	if (E (G->self)->impulse == 210.0f)
	{
		qc::VR_GrenShot_TestShoot ();
	}
	if (E (G->self)->impulse == 211.0f)
	{
		qc::VR_GrenShot_TestDud ();
	}
	if (E (G->self)->impulse == 240.0f)
	{
		lobber = G->world.ofs ();
		lobberDist = 4000.0f;
		RadiusList inRange (E (G->self)->origin, 4000.0f);
		near_ = inRange.next ();
		for (;;)
		{
			frame.loop ();
			if (!near_)
				break;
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
				t10 = QCPP_SEQ (bi::substring (E (near_)->classname, 0.0f, 12.0f).id (), qstr::monster_ogre);
				if (!QI (t10))
				{
					t11 = QI (QCPP_SEQ (E (near_)->classname, qstr::monster_zombie));
				}
				t10 = t10 || QF (t11);
			}
			if (t5 && t10)
			{
				lobber = near_;
				lobberDist = qbi::vlen (E (near_)->origin - E (G->self)->origin);
			}
			near_ = inRange.next ();
		}
		if (lobber != G->world.ofs ())
		{
			lobPlayer = G->self.ofs ();
			G->self = Ent (lobber);
			game::self ().set (&qfields::enemy, Ent (lobPlayer));
			bi::vectoyaw (E (lobPlayer)->origin - E (G->self)->origin);
			QSETF (G->self, fld::angles_y, 223830, F (OFS_RETURN));
			bi::dprint (bi::sprintf (qstr::test_s_at_v_throws_at,
			                         E (G->self)->classname.bits (),
			                         E (G->self)->origin,
			                         E (lobPlayer)->origin));
			bi::makevectors (E (G->self)->angles);
			if (QCPP_SEQ (E (G->self)->classname, qstr::monster_zombie))
			{
				qc::ZombieFireGrenade (game::self (), glm::vec3 (-10.0f, -22.0f, 30.0f));
			}
			else
			{
				lobFlags = E (G->self)->spawnflags;
				t5 = qbi::cvar_hget (G->cvarh_vr_test_projectile) == 6.0f;
				if (QI (t5))
				{
					// (a multi-grenade)
					game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::OGRE_BOSS));
				}
				qc::OgreFireGrenade (game::self ());
				game::self ().set (&qfields::spawnflags, lobFlags);
			}
			G->self = Ent (lobPlayer);
		}
		// QVR: the monster spawned last punched in the face: teeth (vr_teeth.qc)
	}
	if (E (G->self)->impulse == 198.0f)
	{
		qc::VR_Teeth_Test ();
	}
	// QVR: the nearest melee monster strikes you now (parry tests; vr_melee.qc)
	if (E (G->self)->impulse == 242.0f)
	{
		qc::VR_Parry_TestBlow ();
	}
	// QVR: a knight 64 units ahead (parry tests)
	if (E (G->self)->impulse == 248.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		knightAt = E (G->self)->origin + (G->v_forward * 64.0f);
		knightPlayer = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, qstr::monster_knight);
		bi::setorigin (G->self, knightAt);
		QSETF (G->self, fld::angles_y, 223887, E (knightPlayer)->v_viewangle.y + 180.0f);
		// (the stock knight: these tests are its)
		G->vr_agr_hold = G->vr_agr_hold + 1.0f;
		qc::monster_knight ();
		G->vr_agr_hold = G->vr_agr_hold - 1.0f;
		G->self = Ent (knightPlayer);
	}
	// QVR: shove the nearest monster (enemy shove tests; vr_enemyshove.qc)
	if (E (G->self)->impulse == 219.0f)
	{
		qc::VR_EnemyShove_TestShoveNearest ();
	}
	// QVR: a blast at your feet in 3 s (knocked off a hold; vr_enemyshove.qc)
	if (E (G->self)->impulse == 221.0f)
	{
		qc::VR_Climb_TestBlast (game::self ());
	}
	// QVR: does the pose parry a blow from ahead? (developer 1)
	if (E (G->self)->impulse == 249.0f)
	{
		qc::VR_Parry_Probe (game::self ());
	}
	// QVR: an armour 24 units ahead: green, yellow, red in turn (wearable armour tests)
	if (E (G->self)->impulse == 250.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		armorAt = E (G->self)->origin + (G->v_forward * 24.0f);
		armorPlayer = G->self.ofs ();
		armorKind = G->vr_test_armor_kind;
		if (armorKind >= 2.0f)
		{
			ternary_77589 = 0.0f;
		}
		else
		{
			ternary_77589 = armorKind + 1.0f;
		}
		G->vr_test_armor_kind = ternary_77589;
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, armorAt);
		QSETF (G->self, fld::angles_y, 223929, E (armorPlayer)->v_viewangle.y + 90.0f);
		if (armorKind == 0.0f)
		{
			// self.classname = ITEM_NAME_ARMOR1;
			game::self ().set (&qfields::classname, game::Str (G->ITEM_NAME_ARMOR1_));
			qc::item_armor1 (game::self ());
		}
		else if (armorKind == 1.0f)
		{
			// self.classname = ITEM_NAME_ARMOR2;
			game::self ().set (&qfields::classname, game::Str (G->ITEM_NAME_ARMOR2_));
			qc::item_armor2 (game::self ());
			// self.classname = ITEM_NAME_ARMORINV;
		}
		else
		{
			game::self ().set (&qfields::classname, game::Str (G->ITEM_NAME_ARMORINV_));
			qc::item_armorInv (game::self ());
		}
		bi::dprint (qstr::test);
		bi::dprint (E (G->self)->classname);
		bi::dprint (qstr::at);
		bi::dprint (bi::vtos (armorAt));
		bi::dprint (qstr::head);
		bi::dprint (bi::vtos (qc::VRGetHeadPos (Ent (armorPlayer))));
		bi::dprint (qstr::yaw);
		bi::dprint (bi::ftos (E (armorPlayer)->v_viewangle.y));
		bi::dprint (qstr::hands);
		bi::dprint (bi::vtos (E (armorPlayer)->offhandpos));
		bi::dprint (qstr::space);
		bi::dprint (bi::vtos (E (armorPlayer)->handpos));
		bi::dprint (qstr::nl);
		G->vr_test_armor_last = G->self;
		G->self = Ent (armorPlayer);
	}
	if ((E (G->self)->impulse == 251.0f) && (G->vr_test_armor_last != G->world))
	{
		G->vr_test_armor_last.set (&qfields::wait, 3.0f);
	}
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
