// vr_pickup_test.cpp -- the game code of QuakeC's vr_pickup_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/hip.h"
#include "decls/items.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_pickup_test.h"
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
constexpr int tipname = 653;
constexpr int contents_name = 692;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int drawnbounds = 202;
constexpr int nextent = 41;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int traceline = 15;
constexpr int findradius = 20;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int makeforward = 200;
constexpr int find = 17;
constexpr int viewmessage = 271;
constexpr int dprint = 22;
constexpr int localcmd = 39;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PickupTest_Weapon = 3658;
constexpr int VR_PickupTest_SpawnFunc = 3659;
constexpr int VR_PickupTest_Print = 3660;
constexpr int VR_PickupTest_Report = 3661;
constexpr int VR_PickupTest_Row = 3662;
constexpr int VR_PickupTest_EnemyGun = 3663;
constexpr int VR_PickupTest_EnemyGuns = 3664;
constexpr int VR_PickupTest_Take = 3665;
constexpr int VR_PickupTest_View = 3666;
constexpr int VR_PickupTest_Lying = 3667;
constexpr int VR_PickupTest_Watch = 3668;
constexpr int VR_PickupTest_Float = 3669;
constexpr int VR_FgBusyTest_Busy = 3670;
constexpr int VR_FgBusyTest_Offer = 3671;
constexpr int VR_FgBusyTest_Weapons = 3672;
constexpr int VR_FgBusyTest_Run = 3673;
constexpr int VR_ClassTest_Name = 3674;
constexpr int VR_ClassTest_Wid = 3675;
constexpr int VR_ClassTest_Spawn = 3676;
constexpr int VR_ClassTest_Take = 3677;
constexpr int VR_ClassTest_Fire = 3678;
constexpr int VR_ClassTest_Run = 3679;
constexpr int VR_ClassTest_SaveSpawn = 3680;
constexpr int VR_ClassTest_SaveTake = 3681;
constexpr int VR_KeyTipTest_Start = 3682;
constexpr int VR_KeyTipTest_Frame = 3683;
constexpr int VR_TutPitTest_Start = 3684;
constexpr int VR_TutPitTest_Frame = 3685;
constexpr int VR_PalmRestTest_Start = 3686;
constexpr int VR_PalmRestTest_To = 3687;
constexpr int VR_PalmRestTest_Frame = 3688;
constexpr int VR_PalmGrabTest_To = 3689;
constexpr int VR_PalmGrabTest_Off = 3690;
constexpr int VR_PalmGrabTest_Steer = 3691;
constexpr int VR_PalmGrabTest_Gun = 3692;
constexpr int VR_PalmGrabTest_Start = 3693;
constexpr int VR_PalmGrabTest_End = 3694;
constexpr int VR_PalmGrabTest_Frame = 3695;
constexpr int VR_PickupTest_Frame = 3696;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_pickup_test.qc:22
float VR_PickupTest_Weapon (float i)
{
	const FnFrame frame (fnum::VR_PickupTest_Weapon, 2);
	// if(i == 0) { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) { return WID_SUPER_SHOTGUN; }
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) { return WID_NAILGUN; }
	if (i == 2.0f)
	{
		return 6.0f;
	}
	// if(i == 3) { return WID_SUPER_NAILGUN; }
	if (i == 3.0f)
	{
		return 7.0f;
	}
	// if(i == 4) { return WID_GRENADE_LAUNCHER; }
	if (i == 4.0f)
	{
		return 8.0f;
	}
	// if(i == 5) { return WID_ROCKET_LAUNCHER; }
	if (i == 5.0f)
	{
		return 10.0f;
	}
	// if(i == 6) { return WID_LIGHTNING; }
	if (i == 6.0f)
	{
		return 11.0f;
	}
	// if(i == 7) { return WID_MJOLNIR; }
	if (i == 7.0f)
	{
		return 3.0f;
	}
	// if(i == 8) { return WID_LASER_CANNON; }
	if (i == 8.0f)
	{
		return 12.0f;
	}
	// return WID_PROXIMITY_GUN;
	return 9.0f;
}

// vr_pickup_test.qc:37
void VR_PickupTest_SpawnFunc (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_SpawnFunc, 2);
	const Ent self = game::self ();
	// if(wid == WID_SHOTGUN)               { self.classname = "weapon_shotgun"; weapon_shotgun(); }
	if (wid == 4.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54093, "weapon_shotgun")));
		qc::weapon_shotgun();
		// };
		return;
	}
	// else if(wid == WID_SUPER_SHOTGUN)    { self.classname = "weapon_supershotgun"; weapon_supershotgun(); }
	if (wid == 5.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54096, "weapon_supershotgun")));
		qc::weapon_supershotgun();
		// };
		return;
	}
	// else if(wid == WID_NAILGUN)          { self.classname = "weapon_nailgun"; weapon_nailgun(); }
	if (wid == 6.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54099, "weapon_nailgun")));
		qc::weapon_nailgun();
		// };
		return;
	}
	// else if(wid == WID_SUPER_NAILGUN)    { self.classname = "weapon_supernailgun"; weapon_supernailgun(); }
	if (wid == 7.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54103, "weapon_supernailgun")));
		qc::weapon_supernailgun();
		// };
		return;
	}
	// else if(wid == WID_GRENADE_LAUNCHER) { self.classname = "weapon_grenadelauncher"; weapon_grenadelauncher(); }
	if (wid == 8.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54107, "weapon_grenadelauncher")));
		qc::weapon_grenadelauncher();
		// };
		return;
	}
	// else if(wid == WID_ROCKET_LAUNCHER)  { self.classname = "weapon_rocketlauncher"; weapon_rocketlauncher(); }
	if (wid == 10.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54113, "weapon_rocketlauncher")));
		qc::weapon_rocketlauncher();
		// };
		return;
	}
	// else if(wid == WID_LIGHTNING)        { self.classname = "weapon_lightning"; weapon_lightning(); }
	if (wid == 11.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54118, "weapon_lightning")));
		qc::weapon_lightning();
		// };
		return;
	}
	// else if(wid == WID_MJOLNIR)          { self.classname = "weapon_mjolnir"; weapon_mjolnir(); }
	if (wid == 3.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54089, "weapon_mjolnir")));
		qc::weapon_mjolnir();
		// };
		return;
	}
	// else if(wid == WID_LASER_CANNON)     { self.classname = "weapon_laser_gun"; weapon_laser_gun(); }
	if (wid == 12.0f)
	{
		self.set (&qfields::classname, game::Str (QSTR(54122, "weapon_laser_gun")));
		qc::weapon_laser_gun();
		// };
		return;
	}
	// else                                 { self.classname = "weapon_proximity_gun"; weapon_proximity_gun(); }
	self.set (&qfields::classname, game::Str (QSTR(54111, "weapon_proximity_gun")));
	qc::weapon_proximity_gun();
	// };
}

// vr_pickup_test.qc:51
void VR_PickupTest_Print (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Print, 8);
	glm::vec3 v0;
	// e.vr_pickup_obj, e.origin));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58197, "pickuptest: %s %s spin %g rigid %g obj %g at %v"), E(e)->classname.bits (), E(e)->model.bits (), E(e)->vr_pickup_spin, E(e)->vr_rigid, E(e)->vr_pickup_obj, E(e)->origin));
	// bprint(sprintf(" scale %v box %v .. %v mid %g", e.model_scale, e.mins, e.maxs, e.vr_pickup_mid));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58198, " scale %v box %v .. %v mid %g"), E(e)->model_scale, E(e)->mins, E(e)->maxs, E(e)->vr_pickup_mid));
	// bprint(sprintf(" offset %v drawn %v .. %v\n", e.model_offset, drawnbounds(e, 0), drawnbounds(e, 1)));
	QBUILTIN(qb::drawnbounds, e, 0.0f);
	v0 = QV(OFS_RETURN);
	QBUILTIN(qb::drawnbounds, e, 1.0f);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58199, " offset %v drawn %v .. %v\n"), E(e)->model_offset, v0, QV(OFS_RETURN)));
	// };
}

// vr_pickup_test.qc:59
void VR_PickupTest_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Report, 2);
	int e;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_pickuptest)
		if (E(e)->vr_pickuptest != 0.0f)
		{
			// VR_PickupTest_Print(e);
			qc::VR_PickupTest_Print(e);
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_pickup_test.qc:73
void VR_PickupTest_Row ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Row, 3);
	float n, i, k, wid, row, inRow, t0;
	int player, pickup, dropped, r;
	glm::vec3 fwd, right, side, ahead, dropAt, v0, v1;
	// makevectors(self.v_angle_y * '0 1 0');
	QBUILTIN(qb::makevectors, E(G->self)->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// entity player = self;
	player = G->self.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_PICKUPTEST_COUNT; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->MOVETYPE_BOUNCE_)) break;
		// if(VR_Pack_WeaponAvailable(VR_PickupTest_Weapon(i))) { n = n + 1; }
		t0 = qc::VR_Pack_WeaponAvailable(qc::VR_PickupTest_Weapon(i)) != 0.0f;
		if (QI(t0))
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// float k = 0;
	k = 0.0f;
	// for(i = 0; i < VR_PICKUPTEST_COUNT; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->MOVETYPE_BOUNCE_)) break;
		// float wid = VR_PickupTest_Weapon(i);
		wid = qc::VR_PickupTest_Weapon(i);
		// if(!VR_Pack_WeaponAvailable(wid))
		t0 = qc::VR_Pack_WeaponAvailable(wid);
		if (!QI(t0))
		{
			// continue;
			// float row = floor(k / 5);
		}
		else
		{
			row = qbi::floor(k / 5.0f);
			// float inRow = min(5, n - row * 5);
			inRow = qbi::min_(5.0f, n - (row * 5.0f));
			// vector side = right * ((k - row * 5 - (inRow - 1) * 0.5) * 72);
			side = right * (((k - (row * 5.0f)) - ((inRow - 1.0f) * 0.5f)) * 72.0f);
			// vector ahead = fwd * (100 + row * 100);
			ahead = fwd * (100.0f + (row * 100.0f));
			// k = k + 1;
			k = k + 1.0f;
			// entity pickup = spawn();
			pickup = QBUILTINI(qb::spawn);
			// setorigin(pickup, player.origin + ahead + side - right * 12);
			QBUILTIN(qb::setorigin, pickup, ((E(player)->origin + ahead) + side) - (right * 12.0f));
			// pickup.angles = '0 1 0' * player.v_angle_y;
			v0 = glm::vec3(0.0f, 1.0f, 0.0f) * E(player)->v_angle.y;
			Ent (pickup).set (&qfields::angles, v0);
			// self = pickup;
			G->self = Ent (pickup);
			// VR_PickupTest_SpawnFunc(wid);
			qc::VR_PickupTest_SpawnFunc(wid);
			// self = player;
			G->self = Ent (player);
			// pickup.vr_pickuptest = k;
			Ent (pickup).set (&qfields::vr_pickuptest, k);
			// vector dropAt = player.origin + ahead + side + right * 14;
			dropAt = ((E(player)->origin + ahead) + side) + (right * 14.0f);
			// traceline(dropAt, dropAt - '0 0 256', TRUE, player);
			QBUILTIN(qb::traceline, dropAt, dropAt - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, player);
			// entity dropped = CreateThrownWeapon(world, wid, 0, WeaponInst_New(WeaponIdToBaseClipSize(wid)),
			I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(wid));
			// trace_endpos + '0 0 12', '0 1 0' * player.v_angle_y, '0 0 0', '0 0 0', FALSE, FALSE,
			v0 = G->trace_endpos + glm::vec3(0.0f, 0.0f, 12.0f);
			v1 = glm::vec3(0.0f, 1.0f, 0.0f) * E(player)->v_angle.y;
			// WeaponIdToThrowDamage(wid));
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::WeaponIdToThrowDamage(wid);
			F(54559) = G->cVR_OffHand;
			F(54562) = G->cVR_OffHand;
			F(54605) = F(OFS_RETURN);
			dropped = QCALLI(qc::CreateThrownWeapon, G->world, wid, 0.0f, t0, v0, v1, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
			// dropped.vr_pickuptest = k;
			Ent (dropped).set (&qfields::vr_pickuptest, k);
			// }
		}
		i = i + 1.0f;
	}
	// n, cvar_hget(cvarh_vr_pickup_prop_models)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_pickup_prop_models);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58200, "pickuptest: 1 %g weapon pickups ahead, each with the same we..."), n, F(OFS_RETURN)));
	// vr_pickuptest_view = 0;
	G->vr_pickuptest_view = 0.0f;
	// entity r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.think = VR_PickupTest_Report;
	Ent (r).set (&qfields::think, G->VR_PickupTest_Report);
	// r.nextthink = time + 1;
	Ent (r).set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// vr_pickup_test.qc:131
float VR_PickupTest_EnemyGun (float i)
{
	const FnFrame frame (fnum::VR_PickupTest_EnemyGun, 2);
	// if(i == 0) { return WID_GRUNTGUN; }
	if (i == 0.0f)
	{
		return 15.0f;
	}
	// if(i == 1) { return WID_ENFRIFLE; }
	if (i == 1.0f)
	{
		return 16.0f;
	}
	// if(i == 2) { return WID_SWORD; }     // (a knight's)
	if (i == 2.0f)
	{
		return 13.0f;
	}
	// if(i == 3) { return WID_SWORD; }     // (a hell knight's: flags below)
	if (i == 3.0f)
	{
		return 13.0f;
	}
	// if(i == 4) { return WID_CHAINSAW; }
	if (i == 4.0f)
	{
		return 14.0f;
	}
	// if(i == 5) { return WID_AXE; }
	if (i == 5.0f)
	{
		return 2.0f;
	}
	// if(i == 6) { return WID_SHOTGUN; }
	if (i == 6.0f)
	{
		return 4.0f;
	}
	// if(i == 7) { return WID_SUPER_SHOTGUN; }
	if (i == 7.0f)
	{
		return 5.0f;
	}
	// if(i == 8) { return WID_NAILGUN; }
	if (i == 8.0f)
	{
		return 6.0f;
	}
	// if(i == 9) { return WID_SUPER_NAILGUN; }
	if (i == 9.0f)
	{
		return 7.0f;
	}
	// if(i == 10) { return WID_GRENADE_LAUNCHER; }
	if (i == 10.0f)
	{
		return 8.0f;
	}
	// if(i == 11) { return WID_PROXIMITY_GUN; }
	if (i == 11.0f)
	{
		return 9.0f;
	}
	// if(i == 12) { return WID_ROCKET_LAUNCHER; }
	if (i == 12.0f)
	{
		return 10.0f;
	}
	// if(i == 13) { return WID_LIGHTNING; }
	if (i == 13.0f)
	{
		return 11.0f;
	}
	// if(i == 14) { return WID_LASER_CANNON; }
	if (i == 14.0f)
	{
		return 12.0f;
	}
	// return WID_MJOLNIR;
	return 3.0f;
}

// vr_pickup_test.qc:151
void VR_PickupTest_EnemyGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_EnemyGuns, 3);
	const Ent self = game::self ();
	float n, i, wid, row, wflags, t0;
	int player, dropped;
	glm::vec3 fwd, right, at, v0, v1;
	// makevectors(self.v_angle_y * '0 1 0');
	QBUILTIN(qb::makevectors, self->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// entity player = self;
	player = G->self.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_PICKUPTEST_ENEMYGUNS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)) break;
		// float wid = VR_PickupTest_EnemyGun(i);
		wid = qc::VR_PickupTest_EnemyGun(i);
		// if(!VR_Pack_WeaponAvailable(wid))
		t0 = qc::VR_Pack_WeaponAvailable(wid);
		if (!QI(t0))
		{
			// continue;
			// float row = floor(n / 4);
		}
		else
		{
			row = qbi::floor(n / 4.0f);
			// vector at = player.origin + fwd * (80 + row * 60) + right * ((n - row * 4 - 1.5) * 40);
			v0 = E(player)->origin + (fwd * (80.0f + (row * 60.0f)));
			at = v0 + (right * (((n - (row * 4.0f)) - 1.5f) * 40.0f));
			// traceline(at, at - '0 0 256', TRUE, player);
			QBUILTIN(qb::traceline, at, at - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, player);
			// float wflags = 0;
			wflags = 0.0f;
			// if(i == 3)
			if (i == 3.0f)
			{
				// wflags = QVR_WPNFLAG_USE_SECONDARY_AMMO;
				wflags = G->TRUE_;
			}
			// WeaponInst_New(WeaponIdToBaseClipSize(wid)), trace_endpos + '0 0 16', '0 1 0' * player.v_angle_y,
			I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(wid));
			v0 = G->trace_endpos + glm::vec3(0.0f, 0.0f, 16.0f);
			v1 = glm::vec3(0.0f, 1.0f, 0.0f) * E(player)->v_angle.y;
			// '0 0 0', '0 0 0', FALSE, FALSE, WeaponIdToThrowDamage(wid));
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::WeaponIdToThrowDamage(wid);
			F(54559) = G->cVR_OffHand;
			F(54562) = G->cVR_OffHand;
			F(54605) = F(OFS_RETURN);
			dropped = QCALLI(qc::CreateThrownWeapon, G->world, wid, wflags, t0, v0, v1, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
			// if(dropped)
			if (dropped)
			{
				// n = n + 1;
				n = n + 1.0f;
			}
			// }
		}
		i = i + 1.0f;
	}
	// bprint(sprintf("pickuptest: 4 %g enemy weapons dropped ahead\n", n));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58201, "pickuptest: 4 %g enemy weapons dropped ahead\n"), n));
	// };
}

// vr_pickup_test.qc:186
void VR_PickupTest_Take ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Take, 4);
	float t2 = F(77513); // (read before written on a path: the VM's slot)
	float bestDist, hand, ternary, ternary_77504, oldCatching, wid, t4, t5, t7;
	int t1 = I(77512); // (read before written on a path: the VM's slot)
	int best, e, ternary_77505, oldSelf, oldOther, ternary_77510, t0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.model != string_null && (e.think2 == weapon_item_think || e.vr_pickup_obj == QVR_PICKUPOBJ_WEAPON) &&
		t0 = QI(QCPP_SNE(E(e)->model, G->string_null));
		if (t0)
		{
			t1 = QI(E(e)->think2 == G->weapon_item_think);
			if (!t1)
			{
				t2 = E(e)->vr_pickup_obj == G->VR_ATT_DAGGER_;
			}
			t1 = QI(QF(t1) || t2);
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			// vlen(e.origin - self.origin) < bestDist)
			t1 = QI(qbi::vlen(E(e)->origin - E(G->self)->origin) < bestDist);
		}
		if (QF(t0) && QF(t1))
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen(E(e)->origin - E(G->self)->origin);
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	t0 = QI(qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_) != 0.0f);
	if (t0)
	{
		ternary = G->TRUE_;
	}
	else
	{
		t0 = QI(qc::VRIsHandEmpty(G->self.ofs (), G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			ternary_77504 = G->cVR_OffHand;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		ternary = ternary_77504;
	}
	hand = ternary;
	// if(best == world || hand < 0)
	if ((best == G->world.ofs ()) || (hand < 0.0f))
	{
		// bprint("pickuptest: 2 no weapon pickup in the map, or no empty hand\n");
		QBUILTIN(qb::bprint, QSTR(58202, "pickuptest: 2 no weapon pickup in the map, or no empty hand\n"));
		// return;
		return;
	}
	// hand == cVR_MainHand ? "main" : "off"));
	if (hand == G->TRUE_)
	{
		ternary_77505 = QSTR(53500, "main");
	}
	else
	{
		ternary_77505 = QSTR(53501, "off");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58203, "pickuptest: 2 taking %s (%s) %g units away into the %s hand\n"), E(best)->classname.bits (), E(best)->model.bits (), bestDist, ternary_77505));
	// VR_PickupTest_Print(best);
	qc::VR_PickupTest_Print(best);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = hand;
	game::self ().set (&qfields::touchinghand, hand);
	// best.handtouch_hand = hand;
	Ent (best).set (&qfields::handtouch_hand, hand);
	// best.handtouch_ent = self;
	Ent (best).set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = best;
	G->self = Ent (best);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// best.handtouch();
	QCALLD(E(best)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// float wid = VRGetEntWeapon(self, hand);
	wid = (E(G->self)->weapon * (hand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (hand == G->cVR_OffHand));
	// WeaponIdToWeaponName(wid), VRGetEntWeaponClip(self, hand),
	I(OFS_RETURN) = qc::WeaponIdToWeaponName(wid);
	t4 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), hand);
	// VR_AmmoUtil_GetAmmoCountByAmmoId(self, WeaponIdToAmmoId(wid, 0)),
	t5 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToAmmoId(wid, 0.0f);
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), F(OFS_RETURN));
	// best.model == string_null ? "taken" : "still there"));
	t7 = F(OFS_RETURN);
	if (QCPP_SEQ(E(best)->model, G->string_null))
	{
		ternary_77510 = QSTR(57365, "taken");
	}
	else
	{
		ternary_77510 = QSTR(58205, "still there");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58204, "pickuptest: 2 the hand holds weapon %g (%s), magazine %g, am..."), wid, t4, t5, t7, ternary_77510));
	// };
}

// vr_pickup_test.qc:231
void VR_PickupTest_View ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_View, 3);
	const Ent self = game::self ();
	float t1;
	int t2 = I(83252); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 at, v0;
	// vr_pickuptest_view = vr_pickuptest_view + 1;
	G->vr_pickuptest_view = G->vr_pickuptest_view + 1.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_pickuptest == vr_pickuptest_view && e.classname != "thrown_weapon")
		t1 = E(e)->vr_pickuptest == G->vr_pickuptest_view;
		if (QI(t1))
		{
			t2 = QI(QCPP_SNE(E(e)->classname, QSTR(53762, "thrown_weapon")));
		}
		if (t1 && QF(t2))
		{
			// makevectors(self.v_angle_y * '0 1 0');
			QBUILTIN(qb::makevectors, self->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
			// vector at = e.origin + v_right * 12 - v_forward * 44;
			v0 = E(e)->origin + (G->v_right * 12.0f);
			at = v0 - (G->v_forward * 44.0f);
			// at_z = self.origin_z;
			at.z = self->origin.z;
			// setorigin(self, at);
			QBUILTIN(qb::setorigin, G->self, at);
			// self.velocity = '0 0 0';
			self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// e.origin, self.origin));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58206, "pickuptest: 3 pair %g (%s at %v) before you, at %v\n"), G->vr_pickuptest_view, E(e)->classname.bits (), E(e)->origin, self->origin));
			// return;
			return;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// bprint(sprintf("pickuptest: 3 no pair %g\n", vr_pickuptest_view));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58207, "pickuptest: 3 no pair %g\n"), G->vr_pickuptest_view));
	// vr_pickuptest_view = 0;
	G->vr_pickuptest_view = 0.0f;
	// };
}

// vr_pickup_test.qc:257
void VR_PickupTest_Lying (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Lying, 4);
	float n, lo;
	int e, ternary, t0;
	// float n = 0;
	n = 0.0f;
	// for(entity e = findradius(p.origin, 400); e; e = e.chain)
	e = QBUILTINI(qb::findradius, E(p)->origin, 400.0f);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.classname != "thrown_weapon")
		if (QI(QCPP_SNE(E(e)->classname, QSTR(53762, "thrown_weapon"))))
		{
			// continue;
			// n = n + 1;
		}
		else
		{
			n = n + 1.0f;
			// float lo = e.origin_z + VR_WeaponGrabbable_Lowest(e); // (its drawn box turned as it lies: buttons.qc)
			t0 = QI(E(e)->origin.z);
			lo = QF(t0) + qc::VR_WeaponGrabbable_Lowest(e);
			// traceline(e.origin, e.origin - '0 0 128', TRUE, e);
			QBUILTIN(qb::traceline, E(e)->origin, E(e)->origin - glm::vec3(0.0f, 0.0f, 128.0f), G->TRUE_, e);
			// trace_endpos_z, trace_startsolid ? " (its origin in the level)" : ""));
			if (G->trace_startsolid != 0.0f)
			{
				ternary = QSTR(58209, " (its origin in the level)");
			}
			else
			{
				ternary = QSTR(53425, "");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58208, "pickuptest: lying %g at %v vel %v lowest %.1f floor %.1f%s\n"), E(e)->weapon, E(e)->origin, E(e)->velocity, lo, G->trace_endpos.z, ternary));
			// }
		}
		e = E(e)->chain.ofs ();
	}
	// bprint(sprintf("pickuptest: %g weapons lying near\n", n));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58210, "pickuptest: %g weapons lying near\n"), n));
	// };
}

// vr_pickup_test.qc:280
void VR_PickupTest_Watch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Watch, 5);
	const Ent self = game::self ();
	float st, ternary;
	int t1 = I(83252); // (read before written on a path: the VM's slot)
	int e, ternary_77502, ternary_77503, t0;
	// entity e = self.vr_pickuptest_watched;
	e = self->vr_pickuptest_watched.ofs ();
	// float st = 3; // taken
	st = 3.0f;
	// if(e.model != string_null && e.classname == "weapon_supershotgun")
	t0 = QI(QCPP_SNE(E(e)->model, G->string_null));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(54096, "weapon_supershotgun")));
	}
	if (QF(t0) && QF(t1))
	{
		// st = VR_Carry_Hanging(e) ? 1 : 2;
		t0 = QI(qc::VR_Carry_Hanging(e) != 0.0f);
		if (t0)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		st = ternary;
	}
	// if(st != self.vr_pickuptest_state)
	if (st != self->vr_pickuptest_state)
	{
		// st == 1 ? "hanging" : st == 2 ? "knocked loose" : "taken", e.origin_z));
		if (st == 1.0f)
		{
			ternary_77502 = QSTR(58212, "hanging");
		}
		else
		{
			if (st == 2.0f)
			{
				ternary_77503 = QSTR(58213, "knocked loose");
			}
			else
			{
				ternary_77503 = QSTR(57365, "taken");
			}
			ternary_77502 = ternary_77503;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58211, "floatgrab: %.2f s: watched: %s, z %.1f\n"), G->time, ternary_77502, E(e)->origin.z));
		// self.vr_pickuptest_state = st;
		self.set (&qfields::vr_pickuptest_state, st);
	}
	// if(st == 3 || time - self.ltime > 30)
	t0 = QI(st == 3.0f);
	if (!t0)
	{
		t1 = QI((G->time - self->ltime) > 30.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// };
}

// vr_pickup_test.qc:302
void VR_PickupTest_Float ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Float, 3);
	int player, pickup, w;
	glm::vec3 v0;
	// makevectors(self.v_angle_y * '0 1 0');
	QBUILTIN(qb::makevectors, E(G->self)->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
	// entity player = self;
	player = G->self.ofs ();
	// entity pickup = spawn();
	pickup = QBUILTINI(qb::spawn);
	// setorigin(pickup, player.origin + v_forward * 40);
	QBUILTIN(qb::setorigin, pickup, E(player)->origin + (G->v_forward * 40.0f));
	// pickup.angles = '0 1 0' * player.v_angle_y;
	v0 = glm::vec3(0.0f, 1.0f, 0.0f) * E(player)->v_angle.y;
	Ent (pickup).set (&qfields::angles, v0);
	// self = pickup;
	G->self = Ent (pickup);
	// VR_PickupTest_SpawnFunc(WID_SUPER_SHOTGUN);
	qc::VR_PickupTest_SpawnFunc(5.0f);
	// self = player;
	G->self = Ent (player);
	// pickup.vr_pickuptest = 1;
	Ent (pickup).set (&qfields::vr_pickuptest, 1.0f);
	// entity w = spawn();
	w = QBUILTINI(qb::spawn);
	// w.vr_pickuptest_watched = pickup;
	Ent (w).set (&qfields::vr_pickuptest_watched, Ent (pickup));
	// w.ltime = time;
	Ent (w).set (&qfields::ltime, G->time);
	// w.think = VR_PickupTest_Watch;
	Ent (w).set (&qfields::think, G->VR_PickupTest_Watch);
	// w.nextthink = time + 1; // (placed and floated 0.3 s after its spawn function)
	Ent (w).set (&qfields::nextthink, G->time + 1.0f);
	// bprint("pickuptest: 6 a super shotgun pickup 40 units ahead\n");
	QBUILTIN(qb::bprint, QSTR(58214, "pickuptest: 6 a super shotgun pickup 40 units ahead\n"));
	// };
}

// vr_pickup_test.qc:328
void VR_FgBusyTest_Busy (int xThing, float xKind, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Busy, 5);
	const Ent self = game::self ();
	float h, t0;
	int t1 = I(83252); // (read before written on a path: the VM's slot)
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set(h, G->world.ofs (), G->cVR_OffHand);
	// VR_Hand_Busy(self, h, xKind, world, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, xKind, G->world.ofs (), QSTR(54850, "test"));
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame(h);
	// VR_Test_Check(!self.offhand_fglocked && self.offhand_fgtarget != xThing, sprintf("busy with %s: no lock-on", xWhat));
	t0 = !self->offhand_fglocked;
	if (QI(t0))
	{
		t1 = QI(self->offhand_fgtarget.ofs () != xThing);
	}
	t0 = t0 && QF(t1);
	QBUILTIN(qb::sprintf, QSTR(58215, "busy with %s: no lock-on"), xWhat);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Hand_Unbusy(self, h, xKind, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, xKind, QSTR(54850, "test"));
	// };
}

// vr_pickup_test.qc:342
float VR_FgBusyTest_Offer (float xHow, float xBusy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Offer, 6);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float h, bits, grabT, relT, took, t0, t2, t5, t7, t11;
	int pl, oldOther, w, g_;
	glm::vec3 at;
	// float h = cVR_OffHand;
	h = 0.0f;
	// entity pl = self;
	pl = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// makevectors(pl.v_angle_y * '0 1 0');
	QBUILTIN(qb::makevectors, E(pl)->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
	// vector at = pl.origin + v_forward * 32;
	at = E(pl)->origin + (G->v_forward * 32.0f);
	// entity w = world;
	w = G->world.ofs ();
	// entity g = world;
	g_ = G->world.ofs ();
	// if(xHow == 3)
	if (xHow == 3.0f)
	{
		// g = nextent(world);
		g_ = QBUILTINI(qb::nextent, G->world);
		// while(g != world && !(g.vr_ag && g.vr_ag_prop && g.health > 0 && !g.vr_ag_tug_pl))
		for (;;)
		{
			frame.loop (2);
			t0 = g_ != G->world.ofs ();
			if (QI(t0))
			{
				t1 = E(g_)->vr_ag;
				t2 = E(g_)->vr_ag_prop.bits ();
				t1 = t1 && t2;
				if (QI(t1))
				{
					t2 = E(g_)->health > 0.0f;
				}
				t1 = t1 && t2;
				if (QI(t1))
				{
					t2 = QCPP_ENOT(E(g_)->vr_ag_tug_pl);
				}
				t1 = !(t1 && t2);
			}
			if (!(t0 && t1)) break;
			// g = nextent(g);
			g_ = QBUILTINI(qb::nextent, g_);
		}
		// }
		// if(g == world)
		if (g_ == G->world.ofs ())
		{
			// return FALSE;
			return 0.0f;
		}
		// w = g.vr_ag_prop;
		w = E(g_)->vr_ag_prop.ofs ();
		// else if(xHow == 2)
	}
	else if (xHow == 2.0f)
	{
		// w = CreateThrownWeapon(pl, WID_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_NAILGUN)), at, '0 0 0',
		I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(6.0f));
		// '0 0 0', '0 0 0', FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
		F(54559) = G->cVR_OffHand;
		F(54562) = G->cVR_OffHand;
		F(54605) = 0.0f;
		w = QCALLI(qc::CreateThrownWeapon, pl, 6.0f, 0.0f, F(OFS_RETURN), at, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// else
		// w = spawn();
	}
	else
	{
		w = QBUILTINI(qb::spawn);
		// setorigin(w, at);
		QBUILTIN(qb::setorigin, w, at);
		// self = w;
		G->self = Ent (w);
		// VR_PickupTest_SpawnFunc(WID_SUPER_SHOTGUN);
		qc::VR_PickupTest_SpawnFunc(5.0f);
		// self = pl;
		G->self = Ent (pl);
		// if(w == world)
	}
	if (w == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float bits = pl.vrbits0;
	bits = E(pl)->vrbits0;
	// float grabT = pl.offhand_lastgrabtime;
	grabT = E(pl)->offhand_lastgrabtime;
	// float relT = pl.offhand_lastreleasetime;
	relT = E(pl)->offhand_lastreleasetime;
	// pl.vrbits0 = (pl.vrbits0 | QVR_VRBITS0_OFFHAND_GRABBING) - (pl.vrbits0 & QVR_VRBITS0_OFFHAND_PREVGRABBING);
	t0 = (float)((int)E(pl)->vrbits0 | (int)G->VR_ATT_DAGGER_) - (float)((int)E(pl)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	Ent (pl).set (&qfields::vrbits0, t0);
	// pl.offhand_lastgrabtime = time; // (the grab started now: VR_HandGrabUtil_StartedHandGrabbing)
	Ent (pl).set (&qfields::offhand_lastgrabtime, G->time);
	// pl.offhand_lastreleasetime = time - 1;
	Ent (pl).set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
	// pl.touchinghand = h;
	Ent (pl).set (&qfields::touchinghand, h);
	// w.handtouch_ent = pl;
	Ent (w).set (&qfields::handtouch_ent, Ent (pl));
	// w.handtouch_hand = h;
	Ent (w).set (&qfields::handtouch_hand, h);
	// if(xBusy)
	if (xBusy != 0.0f)
	{
		// VR_Hand_Busy(pl, h, VR_HOLD_FLASHLIGHT, world, "test");
		qc::VR_Hand_Busy(pl, h, G->AID_PLASMA_, G->world.ofs (), QSTR(54850, "test"));
	}
	// if(xHow == 3)
	if (xHow == 3.0f)
	{
		// VR_AG_HandGrab(w, pl, h);
		qc::VR_AG_HandGrab(w, pl, h);
		// else if(xHow == 2)
	}
	else if (xHow == 2.0f)
	{
		// wpnthrow_handtouch_ent_hand(w, h);
		qc::wpnthrow_handtouch_ent_hand(w, h);
		// else
		// self = w;
	}
	else
	{
		G->self = Ent (w);
		// other = pl;
		G->other = Ent (pl);
		// weapon_touch();
		qc::weapon_touch();
		// self = pl;
	}
	G->self = Ent (pl);
	// other = oldOther;
	G->other = Ent (oldOther);
	// if(xBusy)
	if (xBusy != 0.0f)
	{
		// VR_Hand_Unbusy(pl, h, VR_HOLD_FLASHLIGHT, "test");
		qc::VR_Hand_Unbusy(pl, h, G->AID_PLASMA_, QSTR(54850, "test"));
	}
	// float took = !VRIsHandWeaponless(pl, h) || (g != world && g.vr_ag_tug_pl == pl);
	t5 = E(pl)->weapon2 * (h == G->cVR_OffHand);
	t7 = ((E(pl)->weapon * (h != G->cVR_OffHand)) + t5) == 0.0f;
	took = !t7 || (g_ != G->world.ofs () && E(g_)->vr_ag_tug_pl.ofs () == pl);
	// if(g != world && g.vr_ag_tug_pl == pl)
	if (g_ != G->world.ofs () && E(g_)->vr_ag_tug_pl.ofs () == pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd(g_, G->cVR_OffHand, QSTR(54850, "test"));
	}
	// if(!VRIsHandWeaponless(pl, h))
	t11 = E(pl)->weapon2 * (h == G->cVR_OffHand);
	if (!(((E(pl)->weapon * (h != G->cVR_OffHand)) + t11) == 0.0f))
	{
		// VRSetHandEmpty(pl, h);
		qc::VRSetHandEmpty(pl, h);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo();
		// else if(xHow == 1 && w.model != string_null)
	}
	else
	{
		if (xHow == 1.0f && QCPP_SNE(E(w)->model, G->string_null))
		{
			// remove(w); // (refused: not left lying about)
			QBUILTIN(qb::remove, w);
			// else if(xHow == 2)
		}
		else if (xHow == 2.0f)
		{
			// remove(w); // (refused: still here; a catch removes it)
			QBUILTIN(qb::remove, w);
		}
		// pl.vrbits0 = bits;
	}
	Ent (pl).set (&qfields::vrbits0, bits);
	// pl.offhand_lastgrabtime = grabT;
	Ent (pl).set (&qfields::offhand_lastgrabtime, grabT);
	// pl.offhand_lastreleasetime = relT;
	Ent (pl).set (&qfields::offhand_lastreleasetime, relT);
	// return took;
	return took;
}

// vr_pickup_test.qc:438
void VR_FgBusyTest_Weapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Weapons, 2);
	float speed, i, t0;
	int s, ternary, ternary_77503;
	// float speed = cvar_hget(cvarh_vr_agrunt_grab_speed);
	speed = qbi::cvar_hget(G->cvarh_vr_agrunt_grab_speed);
	// cvar_set("vr_agrunt_grab_speed", "0"); // (any speed: the mock hand's and the grunt's own drift aside)
	QBUILTIN(qb::cvar_set, QSTR(51287, "vr_agrunt_grab_speed"), QSTR(53525, "0"));
	// for(float i = 1; i <= 3; ++i)
	i = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i <= 3.0f)) break;
		// string s = i == 1 ? "a weapon lying" : i == 2 ? "a thrown weapon" : "a grunt's weapon";
		if (i == 1.0f)
		{
			ternary = QSTR(58216, "a weapon lying");
		}
		else
		{
			if (i == 2.0f)
			{
				ternary_77503 = QSTR(58217, "a thrown weapon");
			}
			else
			{
				ternary_77503 = QSTR(58218, "a grunt's weapon");
			}
			ternary = ternary_77503;
		}
		s = ternary;
		// VR_Test_Check(!VR_FgBusyTest_Offer(i, TRUE), sprintf("the flashlight hand refuses %s", s));
		t0 = !qc::VR_FgBusyTest_Offer(i, G->TRUE_);
		QBUILTIN(qb::sprintf, QSTR(58219, "the flashlight hand refuses %s"), s);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_FgBusyTest_Offer(i, FALSE), sprintf("the free hand takes %s", s));
		F(OFS_RETURN) = qc::VR_FgBusyTest_Offer(i, G->cVR_OffHand);
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::sprintf, QSTR(58220, "the free hand takes %s"), s);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// }
		i = i + 1.0f;
	}
	// cvar_set("vr_agrunt_grab_speed", ftos(speed));
	QBUILTIN(qb::ftos, speed);
	QBUILTIN(qb::cvar_set, QSTR(51287, "vr_agrunt_grab_speed"), F(OFS_RETURN));
	// };
}

// vr_pickup_test.qc:451
void VR_FgBusyTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FgBusyTest_Run, 4);
	float t1 = F(77515); // (read before written on a path: the VM's slot)
	float h, trig, t0, t2, t3;
	int e;
	glm::vec3 was, v6, v7;
	// float h = cVR_OffHand;
	h = 0.0f;
	// VR_Test_BeginFlags("fgbusy test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(58221, "fgbusy test"), G->TRUE_);
	// VR_Test_Check(VR_Hand_Free(self, h, 0), "the off hand is free to start");
	qc::VR_Test_Check(qc::VR_Hand_Free(G->self.ofs (), h, 0.0f), QSTR(58222, "the off hand is free to start"));
	// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, G->FL_CLIENT_, G->world.ofs (), QSTR(54850, "test"));
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && !VR_Hand_Free(self, h, VR_HANDFREE_LOCKED | VR_HANDFREE_FOE) &&
	t0 = !qc::VR_Hand_Free(G->self.ofs (), h, 0.0f);
	if (QI(t0))
	{
		t1 = !qc::VR_Hand_Free(G->self.ofs (), h, 6.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Hand_Free(self, h, VR_HANDFREE_BUSY), "busy: refused, but where a busy hand may (the water climb)");
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), h, G->TRUE_);
	}
	qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(58223, "busy: refused, but where a busy hand may (the water climb)"));
	// VR_Test_Check(VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP), "on a gun's fore-end: the hand-off takes it");
	qc::VR_Test_Check(qc::VR_Hand_Free(G->self.ofs (), h, G->FL_CLIENT_), QSTR(58224, "on a gun's fore-end: the hand-off takes it"));
	// VR_Hand_Unbusy(self, h, VR_HOLD_SSGGRIP, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, G->FL_CLIENT_, QSTR(54850, "test"));
	// VR_Hand_Busy(self, h, VR_HOLD_FLASHLIGHT, world, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, G->AID_PLASMA_, G->world.ofs (), QSTR(54850, "test"));
	// VR_Test_Check(!VR_Hand_Free(self, h, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED), "the flashlight: no hand-off");
	qc::VR_Test_Check(float(!qc::VR_Hand_Free(G->self.ofs (), h, 12.0f)), QSTR(58225, "the flashlight: no hand-off"));
	// VR_Hand_Unbusy(self, h, VR_HOLD_FLASHLIGHT, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, G->AID_PLASMA_, QSTR(54850, "test"));
	// VR_FgBusyTest_Weapons();
	qc::VR_FgBusyTest_Weapons();
	// VR_Hand_Busy(self, h, VR_HOLD_FOE, world, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, G->QVR_HS_RIGHT_HIP_HOLSTER_, G->world.ofs (), QSTR(54850, "test"));
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && VR_Hand_Free(self, h, VR_HANDFREE_FOE), "holding an enemy: the hand-over only");
	t0 = !qc::VR_Hand_Free(G->self.ofs (), h, 0.0f);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), h, G->VR_ATT_DAGGER_);
	}
	qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(58226, "holding an enemy: the hand-over only"));
	// VR_Hand_Unbusy(self, h, VR_HOLD_FOE, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, G->QVR_HS_RIGHT_HIP_HOLSTER_, QSTR(54850, "test"));
	// self.offhand_fglocked = TRUE;
	game::self ().set (&qfields::offhand_fglocked, G->TRUE_);
	// VR_Test_Check(!VR_Hand_Free(self, h, 0) && VR_Hand_Free(self, h, VR_HANDFREE_LOCKED), "locked on: the force grab's own");
	t0 = !qc::VR_Hand_Free(G->self.ofs (), h, 0.0f);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Hand_Free(G->self.ofs (), h, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(58227, "locked on: the force grab's own"));
	// self.offhand_fglocked = FALSE;
	game::self ().set (&qfields::offhand_fglocked, 0.0f);
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e != world && !VR_Forcegrab_IsEligible(e))
	for (;;)
	{
		frame.loop (2);
		t0 = e != G->world.ofs ();
		if (QI(t0))
		{
			t1 = !qc::VR_Forcegrab_IsEligible(e);
		}
		if (!(t0 && t1)) break;
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// if(e == world || !cvar_hget(cvarh_vr_forcegrab_mode))
	if (e == G->world.ofs () || !qbi::cvar_hget(G->cvarh_vr_forcegrab_mode))
	{
		// VR_Test_Check(FALSE, "a thing to force grab on the level (and vr_forcegrab_mode 1)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(58228, "a thing to force grab on the level (and vr_forcegrab_mode 1)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// vector was = e.origin;
	was = E(e)->origin;
	// makeforward(VRGetHandRot(h));
	QBUILTIN(qb::makeforward, (E(G->self)->handrot * float(h != G->cVR_OffHand)) + (E(G->self)->offhandrot * float(h == G->cVR_OffHand)));
	// setorigin(e, VRGetHandPos(h) + v_forward * 64 - (VR_Forcegrab_Centre(e) - e.origin)); // (its middle on the aim)
	v7 = (E(G->self)->handpos * float(h != G->cVR_OffHand)) + (E(G->self)->offhandpos * float(h == G->cVR_OffHand));
	v6 = v7 + (G->v_forward * 64.0f);
	QSETV(OFS_RETURN, qc::VR_Forcegrab_Centre(e));
	QBUILTIN(qb::setorigin, e, v6 - (QV(OFS_RETURN) - E(e)->origin));
	// float trig = self.button3;
	trig = E(G->self)->button3;
	// self.button3 = 1; // (the off hand's trigger held)
	game::self ().set (&qfields::button3, 1.0f);
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set(h, G->world.ofs (), G->cVR_OffHand);
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame(h);
	// VR_Test_Check(self.offhand_fglocked && self.offhand_fgtarget == e, sprintf("free: locks on to the %s", e.classname));
	t2 = E(G->self)->offhand_fglocked;
	t3 = t2 != 0.0f;
	if (QI(t3))
	{
		t3 = E(G->self)->offhand_fgtarget.ofs () == e;
	}
	t2 = t2 && t3;
	QBUILTIN(qb::sprintf, QSTR(58229, "free: locks on to the %s"), E(e)->classname.bits ());
	qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
	// VR_Hand_Busy(self, h, VR_HOLD_SSGGRIP, world, "test");
	qc::VR_Hand_Busy(G->self.ofs (), h, G->FL_CLIENT_, G->world.ofs (), QSTR(54850, "test"));
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame(h);
	// VR_Test_Check(!self.offhand_fglocked, "locked on, then busy: lets go");
	qc::VR_Test_Check(float(!E(G->self)->offhand_fglocked), QSTR(58230, "locked on, then busy: lets go"));
	// VR_Hand_Unbusy(self, h, VR_HOLD_SSGGRIP, "test");
	qc::VR_Hand_Unbusy(G->self.ofs (), h, G->FL_CLIENT_, QSTR(54850, "test"));
	// VR_FgBusyTest_Busy(e, VR_HOLD_FLASHLIGHT, "the flashlight");
	qc::VR_FgBusyTest_Busy(e, G->AID_PLASMA_, QSTR(58231, "the flashlight"));
	// VR_FgBusyTest_Busy(e, VR_HOLD_SSGGRIP, "a gun's fore-end");
	qc::VR_FgBusyTest_Busy(e, G->FL_CLIENT_, QSTR(58232, "a gun's fore-end"));
	// VR_FgBusyTest_Busy(e, VR_HOLD_MAGREHOLD, "a seated magazine");
	qc::VR_FgBusyTest_Busy(e, G->QVR_HS_RIGHT_UPPER_HOLSTER_, QSTR(58233, "a seated magazine"));
	// VR_FgBusyTest_Busy(e, VR_HOLD_TUG, "a tug");
	qc::VR_FgBusyTest_Busy(e, G->MOVETYPE_BOUNCE_, QSTR(58234, "a tug"));
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set(h, G->world.ofs (), G->cVR_OffHand);
	// VR_Forcegrab_HandFrame(h);
	qc::VR_Forcegrab_HandFrame(h);
	// VR_Test_Check(self.offhand_fglocked && self.offhand_fgtarget == e, "free again: locks on again");
	t2 = E(G->self)->offhand_fglocked;
	t3 = t2 != 0.0f;
	if (QI(t3))
	{
		t3 = E(G->self)->offhand_fgtarget.ofs () == e;
	}
	qc::VR_Test_Check(float(t2 && t3), QSTR(58235, "free again: locks on again"));
	// VR_Forcegrab_Set(h, world, FALSE);
	qc::VR_Forcegrab_Set(h, G->world.ofs (), G->cVR_OffHand);
	// self.button3 = trig;
	game::self ().set (&qfields::button3, trig);
	// setorigin(e, was);
	QBUILTIN(qb::setorigin, e, was);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_pickup_test.qc:511
int VR_ClassTest_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Name, 2);
	// if(i == 0) { return "weapon_axe"; }
	if (i == 0.0f)
	{
		return QSTR(54086, "weapon_axe");
	}
	// if(i == 1) { return "weapon_knight_sword"; }
	if (i == 1.0f)
	{
		return QSTR(54125, "weapon_knight_sword");
	}
	// if(i == 2) { return "weapon_hknight_sword"; }
	if (i == 2.0f)
	{
		return QSTR(58236, "weapon_hknight_sword");
	}
	// if(i == 3) { return "weapon_chainsaw"; }
	if (i == 3.0f)
	{
		return QSTR(54128, "weapon_chainsaw");
	}
	// if(i == 4) { return "weapon_gruntgun"; }
	if (i == 4.0f)
	{
		return QSTR(54130, "weapon_gruntgun");
	}
	// return "weapon_enfrifle";
	return QSTR(54133, "weapon_enfrifle");
}

// vr_pickup_test.qc:521
float VR_ClassTest_Wid (float i)
{
	const FnFrame frame (fnum::VR_ClassTest_Wid, 2);
	// if(i == 0) { return WID_AXE; }
	if (i == 0.0f)
	{
		return 2.0f;
	}
	// if(i <= 2) { return WID_SWORD; }
	if (i <= 2.0f)
	{
		return 13.0f;
	}
	// if(i == 3) { return WID_CHAINSAW; }
	if (i == 3.0f)
	{
		return 14.0f;
	}
	// if(i == 4) { return WID_GRUNTGUN; }
	if (i == 4.0f)
	{
		return 15.0f;
	}
	// return WID_ENFRIFLE;
	return 16.0f;
}

// vr_pickup_test.qc:533
int VR_ClassTest_Spawn (int c, glm::vec3 at, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Spawn, 1);
	float t1 = F(83264); // (read before written on a path: the VM's slot)
	int e, oself, w, t0;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = c;
	Ent (e).set (&qfields::classname, game::Str (c));
	// setorigin(e, at);
	QBUILTIN(qb::setorigin, e, at);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// if(c == "weapon_axe")           { weapon_axe(); }
	if (QCPP_SEQ(c, QSTR(54086, "weapon_axe")))
	{
		qc::weapon_axe();
		// else if(c == "weapon_knight_sword")  { weapon_knight_sword(); }
	}
	else if (QCPP_SEQ(c, QSTR(54125, "weapon_knight_sword")))
	{
		qc::weapon_knight_sword();
		// else if(c == "weapon_hknight_sword") { weapon_hknight_sword(); }
	}
	else if (QCPP_SEQ(c, QSTR(58236, "weapon_hknight_sword")))
	{
		qc::weapon_hknight_sword();
		// else if(c == "weapon_chainsaw")      { weapon_chainsaw(); }
	}
	else if (QCPP_SEQ(c, QSTR(54128, "weapon_chainsaw")))
	{
		qc::weapon_chainsaw();
		// else if(c == "weapon_gruntgun")      { weapon_gruntgun(); }
	}
	else if (QCPP_SEQ(c, QSTR(54130, "weapon_gruntgun")))
	{
		qc::weapon_gruntgun();
		// else                                 { weapon_enfrifle(); }
	}
	else
	{
		qc::weapon_enfrifle();
		// self = oself;
	}
	G->self = Ent (oself);
	// vr_classtest_spawner = e;
	G->vr_classtest_spawner = Ent (e);
	// entity w = nextent(world);
	w = QBUILTINI(qb::nextent, G->world);
	// while(w)
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(w != self && w.weapon == wid && w.handtouch && vlen(w.origin - at) < 48)
		t0 = QI(w != G->self.ofs ());
		if (t0)
		{
			t1 = E(w)->weapon == wid;
		}
		t0 = QI(QF(t0) && t1);
		t1 = E(w)->handtouch.bits ();
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = qbi::vlen(E(w)->origin - at) < 48.0f;
		}
		if (QF(t0) && t1)
		{
			// return w;
			return w;
		}
		// w = nextent(w);
		w = QBUILTINI(qb::nextent, w);
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_pickup_test.qc:561
void VR_ClassTest_Take (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Take, 4);
	float oldCatching;
	int oldSelf, oldOther;
	// VRSetEntWeapon(self, cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon(G->self.ofs (), G->TRUE_, 0.0f);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = cVR_MainHand;
	game::self ().set (&qfields::touchinghand, G->TRUE_);
	// w.handtouch_hand = cVR_MainHand;
	Ent (w).set (&qfields::handtouch_hand, G->TRUE_);
	// w.handtouch_ent = self;
	Ent (w).set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = w;
	G->self = Ent (w);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// w.handtouch();
	QCALLD(E(w)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// };
}

// vr_pickup_test.qc:581
float VR_ClassTest_Fire (int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Fire, 3);
	float clip, clipAfter, fired;
	// float clip = VRGetEntWeaponClip(self, cVR_MainHand);
	clip = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// W_Attack();
	qc::W_Attack();
	// float clipAfter = VRGetEntWeaponClip(self, cVR_MainHand);
	clipAfter = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
	// float fired = self.attack_finished > time || clipAfter < clip;
	fired = (E(G->self)->attack_finished > G->time) || (clipAfter < clip);
	// self.attack_finished - time));
	QBUILTIN(qb::sprintf, QSTR(58237, "%s fires: magazine %g -> %g, attack_finished %g ahead"), what, clip, clipAfter, E(G->self)->attack_finished - G->time);
	qc::VR_Test_Check(fired, QI(F(OFS_RETURN)));
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// return fired;
	return fired;
}

// vr_pickup_test.qc:596
void VR_ClassTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_Run, 3);
	float i, wid, flags, held, t0, t2;
	int c, w;
	// VR_Test_BeginFlags("classtest", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(58238, "classtest"), G->TRUE_);
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// for(float i = 0; i < VR_CLASSTEST_COUNT; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// string c = VR_ClassTest_Name(i);
		c = qc::VR_ClassTest_Name(i);
		// float wid = VR_ClassTest_Wid(i);
		wid = qc::VR_ClassTest_Wid(i);
		// entity w = VR_ClassTest_Spawn(c, self.origin + v_forward * 40 + '0 0 8', wid);
		w = qc::VR_ClassTest_Spawn(c, (E(G->self)->origin + (G->v_forward * 40.0f)) + glm::vec3(0.0f, 0.0f, 8.0f), wid);
		// VR_Test_Check(w != world, sprintf("%s spawns a weapon %g lying ahead", c, wid));
		t0 = w != G->world.ofs ();
		QBUILTIN(qb::sprintf, QSTR(58239, "%s spawns a weapon %g lying ahead"), c, wid);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_classtest_spawner.modelindex == 0, sprintf("%s: its spawner draws nothing (modelindex %g)", c,
		t0 = E(G->vr_classtest_spawner)->modelindex == 0.0f;
		// vr_classtest_spawner.modelindex));
		QBUILTIN(qb::sprintf, QSTR(58240, "%s: its spawner draws nothing (modelindex %g)"), c, E(G->vr_classtest_spawner)->modelindex);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// continue;
			// float flags = w.weaponflags;
		}
		else
		{
			flags = E(w)->weaponflags;
			// VR_ClassTest_Take(w);
			qc::VR_ClassTest_Take(w);
			// float held = VRGetEntWeapon(self, cVR_MainHand);
			t0 = E(G->self)->weapon;
			held = t0 + (E(G->self)->weapon2 * 0.0f);
			// VR_Test_Check(held == wid, sprintf("%s picked up: the main hand holds %g (%s)", c, held, WeaponIdToWeaponName(held)));
			t2 = held == wid;
			I(OFS_RETURN) = qc::WeaponIdToWeaponName(held);
			QBUILTIN(qb::sprintf, QSTR(58241, "%s picked up: the main hand holds %g (%s)"), c, held, F(OFS_RETURN));
			qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			// if(i == 2)
			if (i == 2.0f)
			{
				// VR_Test_Check(flags & QVR_WPNFLAG_USE_SECONDARY_AMMO, sprintf("%s: the hell knight's sword (flags %g)", c, flags));
				t2 = (float)((int)flags & (int)G->TRUE_);
				QBUILTIN(qb::sprintf, QSTR(58242, "%s: the hell knight's sword (flags %g)"), c, flags);
				qc::VR_Test_Check(t2, QI(F(OFS_RETURN)));
			}
			// if(wid == WID_GRUNTGUN || wid == WID_ENFRIFLE)
			if ((wid == 15.0f) || (wid == 16.0f))
			{
				// VR_ClassTest_Fire(c); // (the melee weapons strike by their swing, not the trigger: nothing to fire)
				qc::VR_ClassTest_Fire(c);
			}
			// VRSetEntWeapon(self, cVR_MainHand, WID_FIST);
			qc::VRSetEntWeapon(G->self.ofs (), G->TRUE_, 0.0f);
			// }
		}
		i = i + 1.0f;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_pickup_test.qc:632
void VR_ClassTest_SaveSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_SaveSpawn, 2);
	const Ent self = game::self ();
	int w, ternary;
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, self->v_angle);
	// entity w = VR_ClassTest_Spawn("weapon_gruntgun", self.origin + v_forward * 40 + '0 0 8', WID_GRUNTGUN);
	w = qc::VR_ClassTest_Spawn(QSTR(54130, "weapon_gruntgun"), (self->origin + (G->v_forward * 40.0f)) + glm::vec3(0.0f, 0.0f, 8.0f), 15.0f);
	// bprint(sprintf("classsave: weapon_gruntgun %s\n", w != world ? "lying ahead" : "missing"));
	if (w != G->world.ofs ())
	{
		ternary = QSTR(58244, "lying ahead");
	}
	else
	{
		ternary = QSTR(58245, "missing");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58243, "classsave: weapon_gruntgun %s\n"), ternary));
	// };
}

// vr_pickup_test.qc:639
void VR_ClassTest_SaveTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClassTest_SaveTake, 3);
	float t1 = F(77502); // (read before written on a path: the VM's slot)
	float t2 = F(77503); // (read before written on a path: the VM's slot)
	float t0;
	int best, w;
	// VR_Test_BeginFlags("classsave", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(58246, "classsave"), G->TRUE_);
	// entity best = world;
	best = G->world.ofs ();
	// entity w = nextent(world);
	w = QBUILTINI(qb::nextent, G->world);
	// while(w)
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(w != self && w.weapon == WID_GRUNTGUN && w.handtouch &&
		t0 = w != G->self.ofs () && E(w)->weapon == 15.0f;
		t1 = E(w)->handtouch.bits ();
		t0 = t0 && t1;
		if (QI(t0))
		{
			// (best == world || vlen(w.origin - self.origin) < vlen(best.origin - self.origin)))
			t1 = best == G->world.ofs ();
			if (!QI(t1))
			{
				t2 = qbi::vlen(E(w)->origin - E(G->self)->origin);
				t2 = t2 < qbi::vlen(E(best)->origin - E(G->self)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = w;
			best = w;
		}
		// w = nextent(w);
		w = QBUILTINI(qb::nextent, w);
	}
	// }
	// VR_Test_Check(best != world, "the grunt's gun is still lying there after the load");
	qc::VR_Test_Check(float(best != G->world.ofs ()), QSTR(58247, "the grunt's gun is still lying there after the load"));
	// if(best != world)
	if (best != G->world.ofs ())
	{
		// VR_ClassTest_Take(best);
		qc::VR_ClassTest_Take(best);
		// VR_Test_Check(VRGetEntWeapon(self, cVR_MainHand) == WID_GRUNTGUN, "and is picked up into the main hand");
		t0 = E(G->self)->weapon;
		qc::VR_Test_Check(float((t0 + (E(G->self)->weapon2 * 0.0f)) == 15.0f), QSTR(58248, "and is picked up into the main hand"));
		// VR_ClassTest_Fire("weapon_gruntgun");
		qc::VR_ClassTest_Fire(QSTR(54130, "weapon_gruntgun"));
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_pickup_test.qc:674
void VR_KeyTipTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KeyTipTest_Start, 3);
	int crate;
	glm::vec3 at;
	// VR_Test_BeginFlags("keytip test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(58249, "keytip test"), G->TRUE_);
	// keytip_tip = find(world, tipname, "t2_key_held");
	G->keytip_tip = Ent (QBUILTINI(qb::find, G->world, fld::tipname, QSTR(58250, "t2_key_held")));
	// entity crate = find(world, contents_name, "r6_key");
	crate = QBUILTINI(qb::find, G->world, fld::contents_name, QSTR(58251, "r6_key"));
	// if(keytip_tip == world || crate == world)
	if ((G->keytip_tip == G->world) || (crate == G->world.ofs ()))
	{
		// VR_Test_Check(FALSE, "the tutorial's keycard crate and its tip t2_key_held (map vrtutorial)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(58252, "the tutorial's keycard crate and its tip t2_key_held (map vr..."));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// VR_Test_Check(!keytip_tip.tip_on, "its tip waits before the card is out");
	qc::VR_Test_Check(float(!E(G->keytip_tip)->tip_on), QSTR(58253, "its tip waits before the card is out"));
	// viewmessage(self, "", 0); // (the welcome off the view: no tip shows while it is up)
	QBUILTIN(qb::viewmessage, G->self, QSTR(53425, ""), 0.0f);
	// vector at = crate.origin;
	at = E(crate)->origin;
	// at_y = at_y - 96; // (south of it, facing it)
	at.y = at.y - 96.0f;
	// at_z = crate.absmin_z + 25;
	at.z = E(crate)->absmin.z + 25.0f;
	// setorigin(self, at);
	QBUILTIN(qb::setorigin, G->self, at);
	// self.angles = '0 90 0';
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 90.0f, 0.0f));
	// self.fixangle = TRUE;
	game::self ().set (&qfields::fixangle, G->TRUE_);
	// T_Damage(crate, self, self, crate.health + 100);
	qc::T_Damage(crate, G->self.ofs (), G->self.ofs (), E(crate)->health + 100.0f);
	// keytip_step = 1;
	G->keytip_step = 1.0f;
	// keytip_frames = 0;
	G->keytip_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:699
void VR_KeyTipTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KeyTipTest_Frame, 1);
	float flat, t0, t1;
	int kself;
	glm::vec3 v4;
	// if(!keytip_step)
	if (!QI(G->keytip_step))
	{
		// return;
		return;
	}
	// keytip_frames++;
	G->keytip_frames = G->keytip_frames + 1.0f;
	// if(keytip_frames > 360)
	if (G->keytip_frames > 360.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in step %g", keytip_step));
		QBUILTIN(qb::sprintf, QSTR(58257, "timed out in step %g"), G->keytip_step);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// keytip_step = 0;
		G->keytip_step = 0.0f;
		// return;
		return;
	}
	// float flat = VR_FlatPlay(self);
	flat = qc::VR_FlatPlay(G->self.ofs ());
	// if(keytip_step == 1)
	if (G->keytip_step == 1.0f)
	{
		// keytip_key = find(world, targetname, "r6_key");
		G->keytip_key = Ent (QBUILTINI(qb::find, G->world, fld::targetname, QSTR(58251, "r6_key")));
		// if(keytip_key == world)
		if (G->keytip_key == G->world)
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_key.classname == "item_key1", "the crate's card has its contents_name (r6_key)");
		qc::VR_Test_Check(float(QCPP_SEQ(E(G->keytip_key)->classname, QSTR(56869, "item_key1"))), QSTR(58258, "the crate's card has its contents_name (r6_key)"));
		// VR_Test_Check(!keytip_tip.tip_on, "the card lying out: its tip still waits");
		qc::VR_Test_Check(float(!E(G->keytip_tip)->tip_on), QSTR(58259, "the card lying out: its tip still waits"));
		// if(flat && keytip_key.handtouch != VR_Carry_Handtouch)
		t0 = flat != 0.0f;
		if (QI(t0))
		{
			t0 = E(G->keytip_key)->handtouch != G->VR_Carry_Handtouch;
		}
		if (flat && t0)
		{
			// dprint("keytip test: flat play: the card is taken by touch\n");
			QBUILTIN(qb::dprint, QSTR(58260, "keytip test: flat play: the card is taken by touch\n"));
			// entity kself = self;
			kself = G->self.ofs ();
			// other = self;
			G->other = G->self;
			// self = keytip_key;
			G->self = G->keytip_key;
			// self.handtouch();
			QCALLD(E(G->self)->handtouch);
			// self = kself;
			G->self = Ent (kself);
			// keytip_step = 2;
			G->keytip_step = 2.0f;
			// keytip_frames = 0;
			G->keytip_frames = 0.0f;
			// return;
			return;
		}
		// setorigin(keytip_key, VRGetHandPos(cVR_MainHand) - (keytip_key.mins + keytip_key.maxs) * 0.5);
		v4 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
		QBUILTIN(qb::setorigin, G->keytip_key, v4 - ((E(G->keytip_key)->mins + E(G->keytip_key)->maxs) * 0.5f));
		// VR_Carry_Start(self, cVR_MainHand, keytip_key);
		qc::VR_Carry_Start(G->self.ofs (), G->TRUE_, G->keytip_key.ofs ());
		// keytip_step = 2;
		G->keytip_step = 2.0f;
		// keytip_frames = 0;
		G->keytip_frames = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 2 && flat)
	if ((G->keytip_step == 2.0f) && flat)
	{
		// if(keytip_key.model != string_null)
		if (QI(QCPP_SNE(E(G->keytip_key)->model, G->string_null)))
		{
			// return;
			return;
		}
		// VR_Test_Check(self.items & IT_KEY1, "flat play: the card taken at once (E or a touch)");
		qc::VR_Test_Check((float)((int)E(G->self)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_), QSTR(58261, "flat play: the card taken at once (E or a touch)"));
		// VR_Test_Check(!keytip_tip.tip_on, "flat play: its tip never let out");
		qc::VR_Test_Check(float(!E(G->keytip_tip)->tip_on), QSTR(58262, "flat play: its tip never let out"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// keytip_step = 0;
		G->keytip_step = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 2)
	if (G->keytip_step == 2.0f)
	{
		// if(!keytip_tip.tip_on)
		if (!QI(E(G->keytip_tip)->tip_on))
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_key.tip_grabbed && keytip_key.carry_player == self && keytip_frames <= 2,
		t0 = E(G->keytip_key)->tip_grabbed;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->keytip_key)->carry_player == G->self;
		}
		t0 = t0 && t1;
		// "held in the main hand: its tip let out at once");
		qc::VR_Test_Check(float(t0 && float(G->keytip_frames <= 2.0f)), QSTR(58263, "held in the main hand: its tip let out at once"));
		// keytip_step = 3;
		G->keytip_step = 3.0f;
		// keytip_frames = 0;
		G->keytip_frames = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 3)
	if (G->keytip_step == 3.0f)
	{
		// if(keytip_frames == 60)
		if (G->keytip_frames == 60.0f)
		{
			// localcmd("screenshot\n");
			QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		}
		// if(keytip_frames < 66)
		if (G->keytip_frames < 66.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_key.carry_player == self, "still held");
		qc::VR_Test_Check(float(E(G->keytip_key)->carry_player == G->self), QSTR(58265, "still held"));
		// VR_PickupObj_Holster(cVR_MainHand, keytip_key);
		qc::VR_PickupObj_Holster(G->TRUE_, G->keytip_key.ofs ());
		// VR_Test_Check(self.items & IT_KEY1, "let go of at a holster: kept");
		qc::VR_Test_Check((float)((int)E(G->self)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_), QSTR(58266, "let go of at a holster: kept"));
		// VR_Test_Check(keytip_key.model == string_null, "the card gone (its tip with it)");
		qc::VR_Test_Check(float(QCPP_SEQ(E(G->keytip_key)->model, G->string_null)), QSTR(58267, "the card gone (its tip with it)"));
		// keytip_step = 4;
		G->keytip_step = 4.0f;
		// keytip_frames = 0;
		G->keytip_frames = 0.0f;
		// return;
		return;
	}
	// if(keytip_step == 4)
	if (G->keytip_step == 4.0f)
	{
		// if(keytip_frames == 45) // (its panel faded: 0.4 s)
		if (G->keytip_frames == 45.0f)
		{
			// localcmd("screenshot\n");
			QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		}
		// if(keytip_frames < 50)
		if (G->keytip_frames < 50.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(keytip_tip.tip_on, "its tip stays let out (shown once: tips_seen)");
		qc::VR_Test_Check(E(G->keytip_tip)->tip_on, QSTR(58268, "its tip stays let out (shown once: tips_seen)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// keytip_step = 0;
		G->keytip_step = 0.0f;
	}
	// };
}

// vr_pickup_test.qc:810
void VR_TutPitTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TutPitTest_Start, 3);
	float t0, t1;
	int spiker, lobber, oself, spike, nade, e;
	// VR_Test_BeginFlags("tutpit test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(58269, "tutpit test"), G->TRUE_);
	// VR_Test_Check(!deathmatch && !coop && !cvar_hget(cvarh_teamplay), sprintf("a single-player game (deathmatch %g, "
	t1 = !G->coop;
	t0 = ((!G->deathmatch) && t1) && !qbi::cvar_hget(G->cvarh_teamplay);
	// "coop %g, teamplay %g)", deathmatch, coop, cvar_hget(cvarh_teamplay)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_teamplay);
	QBUILTIN(qb::sprintf, QSTR(58270, "a single-player game (deathmatch %g, coop %g, teamplay %g)"), G->deathmatch, G->coop, F(OFS_RETURN));
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity spiker = find(world, targetname, "r13_spike");
	spiker = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(58271, "r13_spike"));
	// entity lobber = find(world, targetname, "r13_grenade");
	lobber = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(58272, "r13_grenade"));
	// if(mapname != "vrtutorial" || spiker == world || lobber == world)
	t0 = QCPP_SNE(G->mapname, QSTR(54064, "vrtutorial")) || (spiker == G->world.ofs ());
	t1 = lobber == G->world.ofs ();
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, "lesson 13's shooters r13_spike and r13_grenade (map vrtutorial)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(58273, "lesson 13's shooters r13_spike and r13_grenade (map vrtutori..."));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// setorigin(self, '2304 -560 -120'); // (west of the pit, in the shooters' line)
	QBUILTIN(qb::setorigin, G->self, glm::vec3(2304.0f, -560.0f, -120.0f));
	// entity oself = self;
	oself = G->self.ofs ();
	// activator = self;
	G->activator = G->self;
	// self = spiker;
	G->self = Ent (spiker);
	// self.use();
	QCALLD(E(G->self)->use);
	// self = lobber;
	G->self = Ent (lobber);
	// self.use();
	QCALLD(E(G->self)->use);
	// self = oself;
	G->self = Ent (oself);
	// entity spike = world;
	spike = G->world.ofs ();
	// entity nade = world;
	nade = G->world.ofs ();
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e != world)
	for (;;)
	{
		frame.loop (2);
		if (!(e != G->world.ofs ())) break;
		// if(e.owner == spiker && e.classname == "spike")
		t0 = E(e)->owner.ofs () == spiker;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(e)->classname, QSTR(55218, "spike"));
		}
		if (t0 && t1)
		{
			// spike = e;
			spike = e;
		}
		// if(e.owner == lobber && e.classname == "ogre_grenade")
		t0 = E(e)->owner.ofs () == lobber;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(e)->classname, QSTR(56879, "ogre_grenade"));
		}
		if (t0 && t1)
		{
			// nade = e;
			nade = e;
		}
		// e = nextent(e);
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// VR_Test_Check(spike != world && VR_Deflect_IsProjectile(spike), "the SPIKE shooter's spike can be batted back "
	t0 = spike != G->world.ofs ();
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Deflect_IsProjectile(spike);
	}
	// "(an enemy's shot: VR_Deflect_IsProjectile)");
	qc::VR_Test_Check(float(t0 && F(OFS_RETURN)), QSTR(58277, "the SPIKE shooter's spike can be batted back (an enemy's sho..."));
	// VR_Test_Check(nade != world && nade.vr_grenade, "the GRENADE shooter's grenade can be caught or batted (a VR grenade)");
	qc::VR_Test_Check(float(float(nade != G->world.ofs ()) && E(nade)->vr_grenade), QSTR(58278, "the GRENADE shooter's grenade can be caught or batted (a VR ..."));
	// if(spike != world)
	if (spike != G->world.ofs ())
	{
		// remove(spike);
		QBUILTIN(qb::remove, spike);
	}
	// if(nade != world)
	if (nade != G->world.ofs ())
	{
		// remove(nade);
		QBUILTIN(qb::remove, nade);
	}
	// setorigin(self, '2544 -780 -200');
	QBUILTIN(qb::setorigin, G->self, glm::vec3(2544.0f, -780.0f, -200.0f));
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// tutpit_step = 1;
	G->tutpit_step = 1.0f;
	// tutpit_frames = 0;
	G->tutpit_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:865
void VR_TutPitTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TutPitTest_Frame, 4);
	const Ent self = game::self ();
	float t1 = F(83286); // (read before written on a path: the VM's slot)
	float t0;
	// tutpit_frames++;
	G->tutpit_frames = G->tutpit_frames + 1.0f;
	// if(self.health <= 0 || self.deadflag != DEAD_NO)
	t0 = self->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = self->deadflag != G->cVR_OffHand;
	}
	if (t0 || t1)
	{
		// VR_Test_Check(tutpit_frames <= 72, sprintf("dead %g frames (%.2f s) after the drop into the pit (at most 72)",
		t0 = G->tutpit_frames <= 72.0f;
		// tutpit_frames, tutpit_frames / 72));
		QBUILTIN(qb::sprintf, QSTR(58282, "dead %g frames (%.2f s) after the drop into the pit (at most..."), G->tutpit_frames, G->tutpit_frames / 72.0f);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// tutpit_step = 0;
		G->tutpit_step = 0.0f;
		// return;
		return;
	}
	// if(tutpit_frames > 72 * 20)
	if (G->tutpit_frames > 1440.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: alive 20 s in the pit (health %g, at %v)", self.health, self.origin));
		QBUILTIN(qb::sprintf, QSTR(58284, "timed out: alive 20 s in the pit (health %g, at %v)"), self->health, self->origin);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// tutpit_step = 0;
		G->tutpit_step = 0.0f;
	}
	// };
}

// vr_pickup_test.qc:893
void VR_PalmRestTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_Start, 3);
	// VR_Test_BeginFlags("palmrest test", VR_TEST_LOUD);
	I(OFS_PARM0) = QSTR(58285, "palmrest test");
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(248843, 2, qct::VR_Test_BeginFlags);
	// localcmd("vr_mock_hand main 0.1 1.0 -0.35 0 0 -90; vr_mock_button main grip 1\n");
	I(OFS_PARM0) = QSTR(58286, "vr_mock_hand main 0.1 1.0 -0.35 0 0 -90; vr_mock_button main...");
	QCPP_BUILTIN(248845, 1, 39); // localcmd
	// palmrest_step = 1;
	G->palmrest_step = 1.0f;
	// palmrest_frames = 0;
	G->palmrest_frames = 0.0f;
	// palmrest_gun = world;
	G->palmrest_gun = G->world;
	// };
}

// vr_pickup_test.qc:902
void VR_PalmRestTest_To (float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_To, 3);
	// palmrest_step = to;
	G->palmrest_step = to;
	// palmrest_frames = 0;
	G->palmrest_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:909
void VR_PalmRestTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmRestTest_Frame, 1);
	const Ent self = game::self ();
	float t1 = F(83286); // (read before written on a path: the VM's slot)
	float t10 = F(83304); // (read before written on a path: the VM's slot)
	float least, ternary, ternary_77502, t0, t4;
	int e;
	// if(!palmrest_step)
	if (!QI(G->palmrest_step))
	{
		// return;
		return;
	}
	// palmrest_frames++;
	G->palmrest_frames = G->palmrest_frames + 1.0f;
	// if(palmrest_frames > 360)
	if (G->palmrest_frames > 360.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in step %g", palmrest_step));
		QBUILTIN(qb::sprintf, QSTR(58257, "timed out in step %g"), G->palmrest_step);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// localcmd("vr_mock_button main grip 0\n");
		QBUILTIN(qb::localcmd, QSTR(58287, "vr_mock_button main grip 0\n"));
		// palmrest_step = 0;
		G->palmrest_step = 0.0f;
		// return;
		return;
	}
	// if(palmrest_step == 1)
	if (G->palmrest_step == 1.0f)
	{
		// if(palmrest_frames == 36 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand))
		t0 = G->palmrest_frames == 36.0f;
		if (QI(t0))
		{
			t1 = self->vrbits0;
			t4 = !(!(float)((int)t1 & (int)G->FL_CLIENT_));
			t10 = t4 + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
		}
		if (t0 && t10)
		{
			// localcmd("impulse 154\n");
			QBUILTIN(qb::localcmd, QSTR(58288, "impulse 154\n"));
		}
		// if(palmrest_frames > 36 && self.weapon == WID_SHOTGUN)
		t0 = G->palmrest_frames > 36.0f;
		if (QI(t0))
		{
			t1 = self->weapon == 4.0f;
		}
		if (t0 && t1)
		{
			// VR_PalmRestTest_To(2);
			qc::VR_PalmRestTest_To(2.0f);
		}
		// return;
		return;
	}
	// if(palmrest_step == 2)
	if (G->palmrest_step == 2.0f)
	{
		// if(palmrest_frames < 36)
		if (G->palmrest_frames < 36.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(self.weapon == WID_SHOTGUN, "the given shotgun in the gripping main hand");
		qc::VR_Test_Check(float(self->weapon == 4.0f), QSTR(58289, "the given shotgun in the gripping main hand"));
		// localcmd("vr_mock_button main grip 0\n");
		QBUILTIN(qb::localcmd, QSTR(58287, "vr_mock_button main grip 0\n"));
		// VR_PalmRestTest_To(3);
		qc::VR_PalmRestTest_To(3.0f);
		// return;
		return;
	}
	// if(palmrest_step == 3)
	if (G->palmrest_step == 3.0f)
	{
		// if(palmrest_frames < 72)
		if (G->palmrest_frames < 72.0f)
		{
			// return;
			return;
		}
		// float least = 999999;
		least = 999999.0f;
		// entity e = find(world, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		// while(e != world)
		for (;;)
		{
			frame.loop (2);
			if (!(e != G->world.ofs ())) break;
			// if(vlen(e.origin - self.handpos) < least)
			t0 = qbi::vlen(E(e)->origin - self->handpos) < least;
			if (QI(t0))
			{
				// least = vlen(e.origin - self.handpos);
				least = qbi::vlen(E(e)->origin - self->handpos);
				// palmrest_gun = e;
				G->palmrest_gun = Ent (e);
			}
			// e = find(e, classname, "thrown_weapon");
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// }
		// VR_Test_Check(self.weapon != WID_SHOTGUN && palmrest_gun != world, "let go of: out of the hand");
		t1 = G->palmrest_gun != G->world;
		qc::VR_Test_Check(float(float(self->weapon != 4.0f) && t1), QSTR(58290, "let go of: out of the hand"));
		// VR_Test_Check(palmrest_gun != world && palmrest_gun.origin_z < self.absmin_z + 12,
		t0 = G->palmrest_gun != G->world && E(G->palmrest_gun)->origin.z < (self->absmin.z + 12.0f);
		// palmrest_gun != world ? self.handpos_z - palmrest_gun.origin_z : 0,
		if (G->palmrest_gun != G->world)
		{
			ternary = self->handpos.z - E(G->palmrest_gun)->origin.z;
		}
		else
		{
			ternary = 0.0f;
			// palmrest_gun != world ? palmrest_gun.origin_z - self.absmin_z : 0));
		}
		if (G->palmrest_gun != G->world)
		{
			ternary_77502 = E(G->palmrest_gun)->origin.z - self->absmin.z;
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(58291, "it passes through the open hand to the floor (%.1f units bel..."), ternary, ternary_77502);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// palmrest_step = 0;
		G->palmrest_step = 0.0f;
	}
	// };
}

// vr_pickup_test.qc:993
void VR_PalmGrabTest_To (float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_To, 3);
	// palmgrab_step = to;
	G->palmgrab_step = to;
	// palmgrab_frames = 0;
	G->palmgrab_frames = 0.0f;
	// };
}

// vr_pickup_test.qc:1000
void VR_PalmGrabTest_Off (float grip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Off, 6);
	// palmgrab_trk_z, grip));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58292, "vr_mock_hand off %g %g %g 69 0 0; vr_mock_button off grip %g..."), G->palmgrab_trk.x, G->palmgrab_trk.y, G->palmgrab_trk.z, grip));
	// };
}

// vr_pickup_test.qc:1007
void VR_PalmGrabTest_Steer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Steer, 3);
	const Ent self = game::self ();
	float t1;
	glm::vec3 e, v0;
	// makevectors([0, self.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * self->angles.y);
	// vector e = (palmgrab_mark - self.offhandpos) / VRMetersToUnits();
	v0 = G->palmgrab_mark - self->offhandpos;
	t1 = 1.0f / qc::VRMetersToUnits();
	e = v0 * t1;
	// palmgrab_trk_x += e * v_right;
	G->palmgrab_trk.x = G->palmgrab_trk.x + qdot(e, G->v_right);
	// palmgrab_trk_y += e_z;
	G->palmgrab_trk.y = G->palmgrab_trk.y + e.z;
	// palmgrab_trk_z -= e * v_forward;
	G->palmgrab_trk.z = G->palmgrab_trk.z - qdot(e, G->v_forward);
	// };
}

// vr_pickup_test.qc:1017
int VR_PalmGrabTest_Gun (glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Gun, 6);
	float least;
	int best, e;
	bool t0;
	// float least = 999999;
	least = 999999.0f;
	// entity best = world;
	best = G->world.ofs ();
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e != world)
	for (;;)
	{
		frame.loop (2);
		if (!(e != G->world.ofs ())) break;
		// if(vlen(e.origin - p) < least)
		t0 = qbi::vlen(E(e)->origin - p) < least;
		if (t0)
		{
			// least = vlen(e.origin - p);
			least = qbi::vlen(E(e)->origin - p);
			// best = e;
			best = e;
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// return best;
	return best;
}

// vr_pickup_test.qc:1034
void VR_PalmGrabTest_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Start, 3);
	const Ent self = game::self ();
	int e, next;
	// VR_Test_BeginFlags("palmgrab test", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(58293, "palmgrab test"), G->TRUE_);
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e != world) // (none other lying about: the one let go of is the one taken)
	for (;;)
	{
		frame.loop (2);
		if (!(e != G->world.ofs ())) break;
		// entity next = find(e, classname, "thrown_weapon");
		next = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// remove(e);
		QBUILTIN(qb::remove, e);
		// e = next;
		e = next;
	}
	// }
	// self.items = self.items | IT_SHOTGUN;
	self.set (&qfields::items, (float)((int)self->items | (int)G->TRUE_));
	// VRSetEntWeapon(self, cVR_OffHand, WID_FIST);
	qc::VRSetEntWeapon(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
	// palmgrab_gun = world;
	G->palmgrab_gun = G->world;
	// palmgrab_trk = '-0.35 0.9 -0.2';
	G->palmgrab_trk = glm::vec3(-0.349999994f, 0.899999976f, -0.200000003f);
	// localcmd("vr_test_handcontact 0 0; vr_mock_button main grip 1; vr_mock_hand main 0.1 0.35 -0.45 69 0 0\n");
	QBUILTIN(qb::localcmd, QSTR(58297, "vr_test_handcontact 0 0; vr_mock_button main grip 1; vr_mock..."));
	// VR_PalmGrabTest_Off(0);
	qc::VR_PalmGrabTest_Off(0.0f);
	// VR_PalmGrabTest_To(1);
	qc::VR_PalmGrabTest_To(1.0f);
	// };
}

// vr_pickup_test.qc:1054
void VR_PalmGrabTest_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_End, 2);
	// localcmd("vr_test_handcontact 0 0; vr_mock_button off grip 0; vr_mock_button main grip 0\n");
	I(OFS_PARM0) = QSTR(58298, "vr_test_handcontact 0 0; vr_mock_button off grip 0; vr_mock_...");
	QCPP_BUILTIN(249070, 1, 39); // localcmd
	// palmgrab_step = 0;
	G->palmgrab_step = 0.0f;
	// VR_Test_Verdict();
	QCPP_CALL(249072, 0, qct::VR_Test_Verdict);
	// };
}

// vr_pickup_test.qc:1062
void VR_PalmGrabTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PalmGrabTest_Frame, 3);
	const Ent self = game::self ();
	float t7 = F(83301); // (read before written on a path: the VM's slot)
	float t16 = F(83310); // (read before written on a path: the VM's slot)
	float offWeapon, carried, lies, ternary, off, t2, t5, t10;
	int t6;
	glm::vec3 ternary_77503, v0;
	// palmgrab_frames++;
	G->palmgrab_frames = G->palmgrab_frames + 1.0f;
	// if(palmgrab_frames > 600)
	if (G->palmgrab_frames > 600.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in step %g", palmgrab_step));
		QBUILTIN(qb::sprintf, QSTR(58257, "timed out in step %g"), G->palmgrab_step);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_PalmGrabTest_End();
		qc::VR_PalmGrabTest_End();
		// return;
		return;
	}
	// float offWeapon = VRGetEntWeapon(self, cVR_OffHand);
	t2 = self->weapon2;
	offWeapon = (self->weapon * 0.0f) + t2;
	// float carried = VRGetEntWeaponFlags(self, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED;
	t5 = self->weaponflags2;
	carried = (float)((int)((self->weaponflags * 0.0f) + t5) & (int)G->VR_ATT_DAGGER_);
	// if(palmgrab_step == 1)
	if (G->palmgrab_step == 1.0f)
	{
		// if(palmgrab_frames == 36 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand))
		t6 = QI(G->palmgrab_frames == 36.0f);
		if (t6)
		{
			t10 = !(!(float)((int)self->vrbits0 & (int)G->FL_CLIENT_));
			t16 = t10 + ((!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))) * 0.0f);
		}
		if (QF(t6) && t16)
		{
			// VRSetEntWeapon(self, cVR_MainHand, WID_SHOTGUN);
			qc::VRSetEntWeapon(G->self.ofs (), G->TRUE_, 4.0f);
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor(G->TRUE_);
		}
		// if(palmgrab_frames == 72)
		if (G->palmgrab_frames == 72.0f)
		{
			// localcmd("vr_mock_button main grip 0\n");
			QBUILTIN(qb::localcmd, QSTR(58287, "vr_mock_button main grip 0\n"));
		}
		// if(palmgrab_frames == 84)
		if (G->palmgrab_frames == 84.0f)
		{
			// localcmd("vr_mock_hand main 0.45 1.0 -0.2 0 0 0\n");
			QBUILTIN(qb::localcmd, QSTR(58299, "vr_mock_hand main 0.45 1.0 -0.2 0 0 0\n"));
			// VR_PalmGrabTest_To(2);
			qc::VR_PalmGrabTest_To(2.0f);
		}
		// return;
		return;
	}
	// if(palmgrab_step == 2)
	if (G->palmgrab_step == 2.0f)
	{
		// if(palmgrab_frames < 108)
		if (G->palmgrab_frames < 108.0f)
		{
			// return;
			return;
		}
		// palmgrab_gun = VR_PalmGrabTest_Gun(self.origin);
		G->palmgrab_gun = Ent (qc::VR_PalmGrabTest_Gun(self->origin));
		// float lies = palmgrab_gun != world && palmgrab_gun.origin_z < self.absmin_z + 12 &&
		t6 = QI(G->palmgrab_gun != G->world);
		if (t6)
		{
			t7 = E(G->palmgrab_gun)->origin.z < (self->absmin.z + 12.0f);
		}
		t6 = QI(QF(t6) && t7);
		if (t6)
		{
			// vlen(palmgrab_gun.velocity) < 1;
			t7 = qbi::vlen(E(G->palmgrab_gun)->velocity) < 1.0f;
		}
		lies = QF(t6) && t7;
		// palmgrab_gun != world ? palmgrab_gun.origin_z - self.absmin_z : -1));
		if (G->palmgrab_gun != G->world)
		{
			ternary = E(G->palmgrab_gun)->origin.z - self->absmin.z;
		}
		else
		{
			ternary = -1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(58300, "the shotgun let go of lies on the floor (%.1f over it)"), ternary);
		qc::VR_Test_Check(lies, QI(F(OFS_RETURN)));
		// if(!lies)
		if (!QI(lies))
		{
			// VR_PalmGrabTest_End();
			qc::VR_PalmGrabTest_End();
			// return;
			return;
		}
		// palmgrab_trk = '0.1 0.35 -0.45';
		G->palmgrab_trk = glm::vec3(0.100000001f, 0.349999994f, -0.449999988f);
		// VR_PalmGrabTest_To(3);
		qc::VR_PalmGrabTest_To(3.0f);
		// return;
		return;
	}
	// if(palmgrab_step == 3)
	if (G->palmgrab_step == 3.0f)
	{
		// if(palmgrab_frames == 1 || palmgrab_frames == 7 || palmgrab_frames == 13 || palmgrab_frames == 19)
		t6 = QI((G->palmgrab_frames == 1.0f) || (G->palmgrab_frames == 7.0f));
		t6 = QI(QF(t6) || (G->palmgrab_frames == 13.0f));
		if (QF(t6) || (G->palmgrab_frames == 19.0f))
		{
			// palmgrab_mark = palmgrab_gun.origin + (palmgrab_frames == 19 ? '0 0 1' : '0 0 8');
			v0 = E(G->palmgrab_gun)->origin;
			if (G->palmgrab_frames == 19.0f)
			{
				ternary_77503 = glm::vec3(0.0f, 0.0f, 1.0f);
			}
			else
			{
				ternary_77503 = glm::vec3(0.0f, 0.0f, 8.0f);
			}
			G->palmgrab_mark = v0 + ternary_77503;
			// if(palmgrab_frames > 1)
			if (G->palmgrab_frames > 1.0f)
			{
				// VR_PalmGrabTest_Steer();
				qc::VR_PalmGrabTest_Steer();
			}
			// VR_PalmGrabTest_Off(palmgrab_frames == 19);
			qc::VR_PalmGrabTest_Off(float(G->palmgrab_frames == 19.0f));
			// return;
			return;
		}
		// else if(palmgrab_frames == 30)
		if (G->palmgrab_frames == 30.0f)
		{
			// VR_Test_Check(offWeapon == WID_SHOTGUN && !carried, sprintf("(A) the hand closing on its handle takes it by "
			t6 = QI((offWeapon == 4.0f) && (!carried));
			// "the handle, in gun mode (off hand %g, carried %g)", offWeapon, carried));
			QBUILTIN(qb::sprintf, QSTR(58304, "(A) the hand closing on its handle takes it by the handle, i..."), offWeapon, carried);
			qc::VR_Test_Check(QF(t6), QI(F(OFS_RETURN)));
			// VR_PalmGrabTest_Off(0); // (let go of: it passes through the open hand to the floor)
			qc::VR_PalmGrabTest_Off(0.0f);
			// VR_PalmGrabTest_To(4);
			qc::VR_PalmGrabTest_To(4.0f);
		}
		// return;
		return;
	}
	// if(palmgrab_step == 4)
	if (G->palmgrab_step == 4.0f)
	{
		// if(palmgrab_frames == 108)
		if (G->palmgrab_frames == 108.0f)
		{
			// palmgrab_gun = VR_PalmGrabTest_Gun(self.offhandpos);
			G->palmgrab_gun = Ent (qc::VR_PalmGrabTest_Gun(self->offhandpos));
			// VR_Test_Check(palmgrab_gun != world && offWeapon != WID_SHOTGUN, "(A) let go of, it lies about again");
			qc::VR_Test_Check(float(float(G->palmgrab_gun != G->world) && float(offWeapon != 4.0f)), QSTR(58305, "(A) let go of, it lies about again"));
			// if(palmgrab_gun == world)
			if (G->palmgrab_gun == G->world)
			{
				// VR_PalmGrabTest_End();
				qc::VR_PalmGrabTest_End();
				// return;
				return;
			}
			// VR_PalmGrabTest_To(5);
			qc::VR_PalmGrabTest_To(5.0f);
		}
		// return;
		return;
	}
	// if(palmgrab_step == 5 || palmgrab_step == 6)
	if ((G->palmgrab_step == 5.0f) || (G->palmgrab_step == 6.0f))
	{
		// if(palmgrab_frames == 1 || palmgrab_frames == 10 || palmgrab_frames == 19)
		t6 = QI((G->palmgrab_frames == 1.0f) || (G->palmgrab_frames == 10.0f));
		t7 = G->palmgrab_frames == 19.0f;
		if (QF(t6) || t7)
		{
			// makevectors([0, palmgrab_gun.angles_y, 0]);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->palmgrab_gun)->angles.y);
			// palmgrab_mark = palmgrab_gun.origin + v_forward * 10 + '0 0 12';
			G->palmgrab_mark = (E(G->palmgrab_gun)->origin + (G->v_forward * 10.0f)) + glm::vec3(0.0f, 0.0f, 12.0f);
			// if(palmgrab_frames > 1)
			if (G->palmgrab_frames > 1.0f)
			{
				// VR_PalmGrabTest_Steer();
				qc::VR_PalmGrabTest_Steer();
			}
			// VR_PalmGrabTest_Off(0);
			qc::VR_PalmGrabTest_Off(0.0f);
			// if(palmgrab_frames == 19 && palmgrab_step == 6)
			if (!((G->palmgrab_frames == 19.0f) && (G->palmgrab_step == 6.0f))) goto s249298;
			// localcmd("vr_test_handcontact 0 1\n");
			QBUILTIN(qb::localcmd, QSTR(58306, "vr_test_handcontact 0 1\n"));
			// };
			return;
		}
		// else if(palmgrab_frames == 24)
		if (G->palmgrab_frames == 24.0f)
		{
			// VR_PalmGrabTest_Off(1);
			qc::VR_PalmGrabTest_Off(1.0f);
			// };
			return;
		}
		// else if(palmgrab_frames == 36)
		if (G->palmgrab_frames == 36.0f)
		{
			// float off = vlen(self.offhandpos - palmgrab_mark);
			off = qbi::vlen(self->offhandpos - G->palmgrab_mark);
			// if(palmgrab_step == 5)
			if (G->palmgrab_step == 5.0f)
			{
				// VR_Test_Check(offWeapon != WID_SHOTGUN && palmgrab_gun.classname == "thrown_weapon",
				t6 = QI(offWeapon != 4.0f);
				if (t6)
				{
					t7 = QCPP_SEQ(E(G->palmgrab_gun)->classname, QSTR(53762, "thrown_weapon"));
				}
				t6 = QI(QF(t6) && t7);
				// "its mark)", off));
				QBUILTIN(qb::sprintf, QSTR(58307, "(C) closing 12 units over its barrel, touching nothing, take..."), off);
				qc::VR_Test_Check(QF(t6), QI(F(OFS_RETURN)));
				// VR_PalmGrabTest_Off(0);
				qc::VR_PalmGrabTest_Off(0.0f);
				// VR_PalmGrabTest_To(6);
				qc::VR_PalmGrabTest_To(6.0f);
				// return;
				return;
			}
			// VR_Test_Check(offWeapon == WID_SHOTGUN && carried, sprintf("(B) the same, the gun against the hand: taken "
			t6 = QI((offWeapon == 4.0f) && carried);
			// offWeapon, carried, off));
			QBUILTIN(qb::sprintf, QSTR(58308, "(B) the same, the gun against the hand: taken as a prop wher..."), offWeapon, carried, off);
			qc::VR_Test_Check(QF(t6), QI(F(OFS_RETURN)));
			// VR_PalmGrabTest_End();
			qc::VR_PalmGrabTest_End();
		}
		// };
	}
s249298:
}

// vr_pickup_test.qc:1197
void VR_PickupTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PickupTest_Frame, 1);
	float t1 = F(83301); // (read before written on a path: the VM's slot)
	float ask;
	int kp, kself, pself, pgself, tself, p, tpself, oself;
	bool t0;
	// VR_LMTest_Frame(); // (its next step, once a load's first frames ran)
	qc::VR_LMTest_Frame();
	// VR_SLTest_Frame();
	qc::VR_SLTest_Frame();
	// if(keytip_step)
	if (G->keytip_step != 0.0f)
	{
		// entity kp = VR_Player();
		kp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// entity kself = self;
		kself = G->self.ofs ();
		// self = kp;
		G->self = Ent (kp);
		// if(kp != world)
		if (kp != G->world.ofs ())
		{
			// VR_KeyTipTest_Frame();
			qc::VR_KeyTipTest_Frame();
		}
		// self = kself;
		G->self = Ent (kself);
	}
	// if(palmrest_step && VR_Player() != world)
	t0 = G->palmrest_step != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t0 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (G->palmrest_step && t0)
	{
		// entity pself = self;
		pself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// VR_PalmRestTest_Frame();
		qc::VR_PalmRestTest_Frame();
		// self = pself;
		G->self = Ent (pself);
	}
	// if(palmgrab_step && VR_Player() != world)
	t0 = G->palmgrab_step != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t0 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (G->palmgrab_step && t0)
	{
		// entity pgself = self;
		pgself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// VR_PalmGrabTest_Frame();
		qc::VR_PalmGrabTest_Frame();
		// self = pgself;
		G->self = Ent (pgself);
	}
	// if(vr_rdt_step && VR_Player() != world)
	t0 = G->vr_rdt_step != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t0 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (G->vr_rdt_step && t0)
	{
		// VR_ReadyTest_Frame();
		qc::VR_ReadyTest_Frame();
	}
	// if(tutpit_step && VR_Player() != world)
	t0 = G->tutpit_step != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t0 = I(OFS_RETURN) != G->world.ofs ();
	}
	if (G->tutpit_step && t0)
	{
		// entity tself = self;
		tself = G->self.ofs ();
		// self = VR_Player();
		G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// VR_TutPitTest_Frame();
		qc::VR_TutPitTest_Frame();
		// self = tself;
		G->self = Ent (tself);
	}
	// float ask = cvar_hget(cvarh_vr_pickup_test);
	ask = qbi::cvar_hget(G->cvarh_vr_pickup_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// if(ask == 16 && VR_Player() == world)
	t0 = ask == 16.0f;
	if (t0)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		t1 = I(OFS_RETURN) == G->world.ofs ();
	}
	if (t0 && t1)
	{
		// return; // (asked with `vr_scenario`'s map: kept until the player is in)
		return;
	}
	// cvar_set("vr_pickup_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(52780, "vr_pickup_test"), QSTR(53525, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(ask == 25)
	if (ask == 25.0f)
	{
		// if(p == world)
		if (p == G->world.ofs ())
		{
			// return;
			return;
		}
		// entity tpself = self;
		tpself = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_TutPitTest_Start();
		qc::VR_TutPitTest_Start();
		// self = tpself;
		G->self = Ent (tpself);
		// return;
		return;
	}
	// if(p == world || deathmatch || coop)
	if (((p == G->world.ofs ()) || G->deathmatch) || G->coop)
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(ask == 1)
	switch (qcpp_case(ask))
	{
	case 1:
		// VR_PickupTest_Row();
		qc::VR_PickupTest_Row();
		// else if(ask == 2)
		break;
	case 2:
		// VR_PickupTest_Take();
		qc::VR_PickupTest_Take();
		// else if(ask == 3)
		break;
	case 3:
		// VR_PickupTest_View();
		qc::VR_PickupTest_View();
		// else if(ask == 4)
		break;
	case 4:
		// VR_PickupTest_EnemyGuns();
		qc::VR_PickupTest_EnemyGuns();
		// else if(ask == 5)
		break;
	case 5:
		// VR_PickupTest_Lying(p);
		qc::VR_PickupTest_Lying(p);
		// else if(ask == 6)
		break;
	case 6:
		// VR_PickupTest_Float();
		qc::VR_PickupTest_Float();
		// else if(ask == 7)
		break;
	case 7:
		// VR_SlotTest_Run(); // (vr_axestick_test.qc: the hand slot's busy kinds)
		qc::VR_SlotTest_Run();
		// else if(ask == 8)
		break;
	case 8:
		// VR_FgBusyTest_Run(); // (the force grab refuses a busy hand: VR_Hand_Free)
		qc::VR_FgBusyTest_Run();
		// else if(ask == 9)
		break;
	case 9:
		// VR_ClassTest_Run(); // the weapon_* classnames (buttons.qc VR_WeaponClass_Spawn)
		qc::VR_ClassTest_Run();
		// else if(ask == 10)
		break;
	case 10:
		// VR_ClassTest_SaveSpawn();
		qc::VR_ClassTest_SaveSpawn();
		// else if(ask == 11)
		break;
	case 11:
		// VR_ClassTest_SaveTake();
		qc::VR_ClassTest_SaveTake();
		// else if(ask == 12)
		break;
	case 12:
		// VR_LMTest_Start();
		qc::VR_LMTest_Start();
		// else if(ask == 13)
		break;
	case 13:
		// VR_KeyTipTest_Start(); // (the tutorial's keycard tip; VR_KeyTipTest_Frame runs it on)
		qc::VR_KeyTipTest_Start();
		// else if(ask == 14)
		break;
	case 14:
		// VR_MeleeOnlyTest_Run(); // (Melee Only's refusals: vr_meleeonly_test.qc)
		qc::VR_MeleeOnlyTest_Run();
		// else if(ask == 15)
		break;
	case 15:
		// VR_MeleeOnlyBotTest_Run(); // (bots under Melee Only: vr_meleeonly_bot_test.qc)
		qc::VR_MeleeOnlyBotTest_Run();
		// else if(ask == 16)
		break;
	case 16:
		// VR_SLTest_Start(); // (a Test scene through a save and a load: vr_saveload_test.qc; VR_SLTest_Frame runs it on)
		qc::VR_SLTest_Start();
		// else if(ask == 17)
		break;
	case 17:
		// VR_PalmGrabTest_Start(); // (a gun resting on the open off palm taken by closing it; VR_PalmGrabTest_Frame runs it on)
		qc::VR_PalmGrabTest_Start();
		// else if(ask == 18)
		break;
	case 18:
		// VR_PalmRestTest_Start(); // (a gun on the open palm taken back by closing the hand; VR_PalmRestTest_Frame runs it on)
		qc::VR_PalmRestTest_Start();
		// else if(ask == 19)
		break;
	case 19:
		// VR_ItemTargetsTest_Run(); // (an item's targets fire only when it is taken: vr_itemrules_test.qc)
		qc::VR_ItemTargetsTest_Run();
		// else if(ask == 20)
		break;
	case 20:
		// VR_AmmoRollTest_Run(); // (the ammo boxes' weapon roll: once a box, against the player: vr_itemrules_test.qc)
		qc::VR_AmmoRollTest_Run();
		// else if(ask == 21)
		break;
	case 21:
		// VR_CtfParmsTest_Run(); // (CTF's level change carries nothing: vr_itemrules_test.qc)
		qc::VR_CtfParmsTest_Run();
		// else if(ask == 22)
		break;
	case 22:
		// VR_ReadyTest_Start(); // (each player's readiness his own: vr_itemrules_test.qc; VR_ReadyTest_Frame runs it on)
		qc::VR_ReadyTest_Start();
		// else if(ask == 23)
		break;
	case 23:
		// VR_MjolnirModelTest_Run(); // (a player holding Mjolnir is player.mdl: vr_itemrules_test.qc)
		qc::VR_MjolnirModelTest_Run();
		// else if(ask == 24)
		break;
	case 24:
		// VR_CrucialLiftTest_Run(); // (ad_crucial's raised lift lowered by its super shotgun's pickup: vr_itemrules_test.qc)
		qc::VR_CrucialLiftTest_Run();
		break;
	}
	// self = oself;
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PickupTest_Weapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PickupTest_Weapon (F(OFS_PARM0));
}
void VR_PickupTest_SpawnFunc ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_SpawnFunc (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PickupTest_Print ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PickupTest_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Report ();
	QCPP_DONEG();
}
void VR_PickupTest_Row ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Row ();
	QCPP_DONEG();
}
void VR_PickupTest_EnemyGun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PickupTest_EnemyGun (F(OFS_PARM0));
}
void VR_PickupTest_EnemyGuns ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_EnemyGuns ();
	QCPP_DONEG();
}
void VR_PickupTest_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Take ();
	QCPP_DONEG();
}
void VR_PickupTest_View ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_View ();
	QCPP_DONEG();
}
void VR_PickupTest_Lying ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Lying (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PickupTest_Watch ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Watch ();
	QCPP_DONEG();
}
void VR_PickupTest_Float ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Float ();
	QCPP_DONEG();
}
void VR_FgBusyTest_Busy ()
{
	float *const qg = qcvm->globals;
	qc::VR_FgBusyTest_Busy (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_FgBusyTest_Offer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FgBusyTest_Offer (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_FgBusyTest_Weapons ()
{
	float *const qg = qcvm->globals;
	qc::VR_FgBusyTest_Weapons ();
	QCPP_DONEG();
}
void VR_FgBusyTest_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_FgBusyTest_Run ();
	QCPP_DONEG();
}
void VR_ClassTest_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ClassTest_Name (F(OFS_PARM0));
}
void VR_ClassTest_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ClassTest_Wid (F(OFS_PARM0));
}
void VR_ClassTest_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ClassTest_Spawn (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
}
void VR_ClassTest_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_ClassTest_Take (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ClassTest_Fire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ClassTest_Fire (I(OFS_PARM0));
}
void VR_ClassTest_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_ClassTest_Run ();
	QCPP_DONEG();
}
void VR_ClassTest_SaveSpawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_ClassTest_SaveSpawn ();
	QCPP_DONEG();
}
void VR_ClassTest_SaveTake ()
{
	float *const qg = qcvm->globals;
	qc::VR_ClassTest_SaveTake ();
	QCPP_DONEG();
}
void VR_KeyTipTest_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_KeyTipTest_Start ();
	QCPP_DONEG();
}
void VR_KeyTipTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_KeyTipTest_Frame ();
	QCPP_DONEG();
}
void VR_TutPitTest_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_TutPitTest_Start ();
	QCPP_DONEG();
}
void VR_TutPitTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_TutPitTest_Frame ();
	QCPP_DONEG();
}
void VR_PalmRestTest_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmRestTest_Start ();
	QCPP_DONEG();
}
void VR_PalmRestTest_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmRestTest_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PalmRestTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmRestTest_Frame ();
	QCPP_DONEG();
}
void VR_PalmGrabTest_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmGrabTest_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PalmGrabTest_Off ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Off (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PalmGrabTest_Steer ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Steer ();
	QCPP_DONEG();
}
void VR_PalmGrabTest_Gun ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PalmGrabTest_Gun (QV(OFS_PARM0));
}
void VR_PalmGrabTest_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Start ();
	QCPP_DONEG();
}
void VR_PalmGrabTest_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmGrabTest_End ();
	QCPP_DONEG();
}
void VR_PalmGrabTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PalmGrabTest_Frame ();
	QCPP_DONEG();
}
void VR_PickupTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
