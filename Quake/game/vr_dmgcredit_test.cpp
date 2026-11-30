// vr_dmgcredit_test.cpp -- the game code of QuakeC's vr_dmgcredit_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_dmgcredit_test.h"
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
constexpr int attack_finished = 475;
} // namespace fld
namespace qb
{
constexpr int nextent = 41;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DCTest_Wid = 19792;
constexpr int VR_DCTest_Flags = 19793;
constexpr int VR_DCTest_Name = 19794;
constexpr int VR_DCTest_Expect = 19795;
constexpr int VR_DCTest_Last = 19796;
constexpr int VR_DCTest_Available = 19797;
constexpr int VR_DCTest_TargetPain = 19798;
constexpr int VR_DCTest_TargetDie = 19799;
constexpr int VR_DCTest_ClearShots = 19800;
constexpr int VR_DCTest_Place = 19801;
constexpr int VR_DCTest_Fire = 19802;
constexpr int VR_DCTest_Hit = 19803;
constexpr int VR_DCTest_Think = 19804;
constexpr int VR_DCTest_Frame = 19805;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_dmgcredit_test.qc:31
float VR_DCTest_Wid (float i)
{
	const FnFrame frame (fnum::VR_DCTest_Wid, 2);
	// if(i == 0)  { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1)  { return WID_SUPER_SHOTGUN; }
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2)  { return WID_NAILGUN; }
	if (i == 2.0f)
	{
		return 6.0f;
	}
	// if(i == 3)  { return WID_SUPER_NAILGUN; }
	if (i == 3.0f)
	{
		return 7.0f;
	}
	// if(i == 4)  { return WID_GRENADE_LAUNCHER; }
	if (i == 4.0f)
	{
		return 8.0f;
	}
	// if(i == 5)  { return WID_ROCKET_LAUNCHER; }
	if (i == 5.0f)
	{
		return 10.0f;
	}
	// if(i == 6)  { return WID_LIGHTNING; }
	if (i == 6.0f)
	{
		return 11.0f;
	}
	// if(i == 7)  { return WID_LASER_CANNON; }
	if (i == 7.0f)
	{
		return 12.0f;
	}
	// if(i == 8)  { return WID_PROXIMITY_GUN; }
	if (i == 8.0f)
	{
		return 9.0f;
	}
	// if(i == 9)  { return WID_NAILGUN; }          // lava nails
	if (i == 9.0f)
	{
		return 6.0f;
	}
	// if(i == 10) { return WID_SUPER_NAILGUN; }    // lava super nails
	if (i == 10.0f)
	{
		return 7.0f;
	}
	// if(i == 11) { return WID_GRENADE_LAUNCHER; } // multi grenades
	if (i == 11.0f)
	{
		return 8.0f;
	}
	// if(i == 12) { return WID_ROCKET_LAUNCHER; }  // multi rockets
	if (i == 12.0f)
	{
		return 10.0f;
	}
	// if(i == 13) { return WID_LIGHTNING; }        // plasma
	if (i == 13.0f)
	{
		return 11.0f;
	}
	// if(i == 14) { return WID_GRUNTGUN; }
	if (i == 14.0f)
	{
		return 15.0f;
	}
	// if(i == 15) { return WID_ENFRIFLE; }
	if (i == 15.0f)
	{
		return 16.0f;
	}
	// if(i == 16) { return WID_ADROCKET; }
	if (i == 16.0f)
	{
		return 20.0f;
	}
	// if(i == 17) { return WID_ADGRENADE; }
	if (i == 17.0f)
	{
		return 21.0f;
	}
	// if(i == 18) { return WID_ADPLASMA; }
	if (i == 18.0f)
	{
		return 22.0f;
	}
	// if(i == 19) { return WID_ADDEFENDER; }
	if (i == 19.0f)
	{
		return 23.0f;
	}
	// if(i == 20) { return WID_AXE; }              // thrown
	if (i == 20.0f)
	{
		return 2.0f;
	}
	// return WID_LASER_CANNON;                     // thrown
	return 12.0f;
}

// vr_dmgcredit_test.qc:56
float VR_DCTest_Flags (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Flags, 4);
	float ternary;
	// float(float i) VR_DCTest_Flags = { return (i >= 9 && i <= 13) ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0; };
	if ((i >= 9.0f) && (i <= 13.0f))
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_dmgcredit_test.qc:59
int VR_DCTest_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Name, 2);
	// if(i == 0)  { return "shotgun"; }
	if (i == 0.0f)
	{
		return QSTR(58864, "shotgun");
	}
	// if(i == 1)  { return "super shotgun"; }
	if (i == 1.0f)
	{
		return QSTR(58865, "super shotgun");
	}
	// if(i == 2)  { return "nails"; }
	if (i == 2.0f)
	{
		return QSTR(54057, "nails");
	}
	// if(i == 3)  { return "super nails"; }
	if (i == 3.0f)
	{
		return QSTR(58868, "super nails");
	}
	// if(i == 4)  { return "grenade"; }
	if (i == 4.0f)
	{
		return QSTR(53559, "grenade");
	}
	// if(i == 5)  { return "rocket"; }
	if (i == 5.0f)
	{
		return QSTR(53558, "rocket");
	}
	// if(i == 6)  { return "lightning"; }
	if (i == 6.0f)
	{
		return QSTR(55236, "lightning");
	}
	// if(i == 7)  { return "laser cannon"; }
	if (i == 7.0f)
	{
		return QSTR(71100, "laser cannon");
	}
	// if(i == 8)  { return "proximity grenade"; }
	if (i == 8.0f)
	{
		return QSTR(54682, "proximity grenade");
	}
	// if(i == 9)  { return "lava nails"; }
	if (i == 9.0f)
	{
		return QSTR(54060, "lava nails");
	}
	// if(i == 10) { return "lava super nails"; }
	if (i == 10.0f)
	{
		return QSTR(71101, "lava super nails");
	}
	// if(i == 11) { return "multi grenades"; }
	if (i == 11.0f)
	{
		return QSTR(71102, "multi grenades");
	}
	// if(i == 12) { return "multi rockets"; }
	if (i == 12.0f)
	{
		return QSTR(54061, "multi rockets");
	}
	// if(i == 13) { return "plasma"; }
	if (i == 13.0f)
	{
		return QSTR(53560, "plasma");
	}
	// if(i == 14) { return "grunt's shotgun"; }
	if (i == 14.0f)
	{
		return QSTR(71103, "grunt's shotgun");
	}
	// if(i == 15) { return "enforcer's rifle"; }
	if (i == 15.0f)
	{
		return QSTR(58099, "enforcer's rifle");
	}
	// if(i == 16) { return "AD rocket soldier's launcher"; }
	if (i == 16.0f)
	{
		return QSTR(71104, "AD rocket soldier's launcher");
	}
	// if(i == 17) { return "AD grenade soldier's launcher"; }
	if (i == 17.0f)
	{
		return QSTR(71105, "AD grenade soldier's launcher");
	}
	// if(i == 18) { return "AD plasma rifle"; }
	if (i == 18.0f)
	{
		return QSTR(71106, "AD plasma rifle");
	}
	// if(i == 19) { return "AD defender's shotgun"; }
	if (i == 19.0f)
	{
		return QSTR(71107, "AD defender's shotgun");
	}
	// if(i == 20) { return "thrown axe"; }
	if (i == 20.0f)
	{
		return QSTR(71108, "thrown axe");
	}
	// return "thrown laser cannon";
	return QSTR(71109, "thrown laser cannon");
}

// vr_dmgcredit_test.qc:85
float VR_DCTest_Expect (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Expect, 2);
	float wid;
	bool t0;
	// float wid = VR_DCTest_Wid(i);
	wid = qc::VR_DCTest_Wid(i);
	// if(wid == WID_SHOTGUN || wid == WID_GRUNTGUN)                         { return IT_SHOTGUN; }
	if ((wid == 4.0f) || (wid == 15.0f))
	{
		return G->TRUE_;
	}
	// if(wid == WID_SUPER_SHOTGUN || wid == WID_ADDEFENDER)                 { return IT_SUPER_SHOTGUN; }
	if ((wid == 5.0f) || (wid == 23.0f))
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(wid == WID_NAILGUN)                                                { return IT_NAILGUN; }
	if (wid == 6.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(wid == WID_SUPER_NAILGUN)                                          { return IT_SUPER_NAILGUN; }
	if (wid == 7.0f)
	{
		return G->FL_CLIENT_;
	}
	// if(wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADGRENADE) { return IT_GRENADE_LAUNCHER; }
	t0 = (wid == 8.0f) || (wid == 9.0f);
	if (t0 || (wid == 21.0f))
	{
		return G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	// if(wid == WID_ROCKET_LAUNCHER || wid == WID_ADROCKET)                 { return IT_ROCKET_LAUNCHER; }
	if ((wid == 10.0f) || (wid == 20.0f))
	{
		return G->FL_MONSTER_;
	}
	// if(wid == WID_LIGHTNING || wid == WID_ADPLASMA)                       { return IT_LIGHTNING; }
	if ((wid == 11.0f) || (wid == 22.0f))
	{
		return G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// if(wid == WID_LASER_CANNON || wid == WID_ENFRIFLE)                    { return IT_LASER_CANNON; }
	if ((wid == 12.0f) || (wid == 16.0f))
	{
		return G->IT_LASER_CANNON_;
	}
	// return IT_AXE;
	return G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
}

// vr_dmgcredit_test.qc:99
float VR_DCTest_Last (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Last, 2);
	float ternary;
	// float(float i) VR_DCTest_Last = { return VR_DCTest_Expect(i) == IT_AXE ? IT_SHOTGUN : IT_AXE; };
	F(OFS_RETURN) = qc::VR_DCTest_Expect(i);
	if (F(OFS_RETURN) == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	return ternary;
}

// vr_dmgcredit_test.qc:103
float VR_DCTest_Available (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Available, 1);
	// if(!vr_pack_refreshed) { VR_Pack_Refresh(); }
	if (!QI(G->vr_pack_refreshed))
	{
		qc::VR_Pack_Refresh();
	}
	// if(i == 9 || i == 10) { return vr_have_lava; }
	if ((i == 9.0f) || (i == 10.0f))
	{
		return G->vr_have_lava;
	}
	// if(i == 12) { return vr_have_multirockets; }
	if (i == 12.0f)
	{
		return G->vr_have_multirockets;
	}
	// if(i == 13) { return vr_have_plasma; }
	if (i == 13.0f)
	{
		return G->vr_have_plasma;
	}
	// return VR_Pack_WeaponAvailable(VR_DCTest_Wid(i));
	return qc::VR_Pack_WeaponAvailable(qc::VR_DCTest_Wid(i));
}

// vr_dmgcredit_test.qc:112
void VR_DCTest_TargetPain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_TargetPain, 3);
	// vr_dctest_hit = TRUE;
	G->vr_dctest_hit = G->TRUE_;
	// vr_dctest_by = damage_inflictor.classname;
	G->vr_dctest_by = E(G->damage_inflictor)->classname;
	// };
}

// vr_dmgcredit_test.qc:116
void VR_DCTest_TargetDie ()
{
	const FnFrame frame (fnum::VR_DCTest_TargetDie, 3);
	const Ent self = game::self ();
	// void() VR_DCTest_TargetDie = { self.health = 100000; };
	self.set (&qfields::health, 100000.0f);
}

// vr_dmgcredit_test.qc:120
void VR_DCTest_ClearShots (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_ClearShots, 2);
	float t2 = F(86981); // (read before written on a path: the VM's slot)
	int e, n, t0, t1;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity n = nextent(e);
		n = QBUILTINI(qb::nextent, e);
		// if(e.owner == p && e.touch && e.touch != SUB_Null &&!(e.flags & FL_CLIENT) &&
		t1 = E(e)->touch.num ();
		t0 = QI((E(e)->owner.ofs () == p) && QF(t1));
		if (t0)
		{
			t1 = QI(E(e)->touch != G->SUB_Null);
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(!(float)((int)E(e)->flags & (int)G->FL_CLIENT_));
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			// (e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_BOUNCE || e.movetype == MOVETYPE_FLY ||
			t1 = QI(E(e)->movetype == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			if (!t1)
			{
				t2 = E(e)->movetype == G->MOVETYPE_BOUNCE_;
			}
			t1 = QI(QF(t1) || t2);
			if (!t1)
			{
				t2 = E(e)->movetype == G->AID_LAVA_NAILS_;
			}
			t1 = QI(QF(t1) || t2);
			if (!t1)
			{
				// e.movetype == MOVETYPE_TOSS || e.movetype == MOVETYPE_BOUNCEMISSILE))
				t2 = E(e)->movetype == G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			t1 = QI(QF(t1) || t2);
			if (!t1)
			{
				t2 = E(e)->movetype == G->IID_WETSUIT_;
			}
			t1 = QI(QF(t1) || t2);
		}
		if (QF(t0) && QF(t1))
		{
			// remove(e);
			QBUILTIN(qb::remove, e);
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_dmgcredit_test.qc:137
void VR_DCTest_Place (float xDist, float xItems)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Place, 3);
	const Ent self = game::self ();
	int t;
	glm::vec3 from, dir, v3;
	// entity t = vr_dctest_target;
	t = G->vr_dctest_target.ofs ();
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.classname = "vr_dmgcredit_target";
		Ent (t).set (&qfields::classname, game::Str (QSTR(71110, "vr_dmgcredit_target")));
		// t.solid = SOLID_SLIDEBOX;
		Ent (t).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// t.movetype = MOVETYPE_NONE;
		Ent (t).set (&qfields::movetype, 0.0f);
		// t.takedamage = DAMAGE_AIM;
		Ent (t).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// t.th_pain = VR_DCTest_TargetPain;
		Ent (t).set (&qfields::th_pain, G->VR_DCTest_TargetPain);
		// t.th_die = VR_DCTest_TargetDie;
		Ent (t).set (&qfields::th_die, G->VR_DCTest_TargetDie);
		// setmodel(t, "progs/player.mdl");
		QBUILTIN(qb::setmodel, t, QSTR(55482, "progs/player.mdl"));
		// setsize(t, '-16 -16 -24', '16 16 32');
		QBUILTIN(qb::setsize, t, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
		// vr_dctest_target = t;
		G->vr_dctest_target = Ent (t);
	}
	// t.health = 100000;
	Ent (t).set (&qfields::health, 100000.0f);
	// t.flags = FL_SPECIFICDAMAGE; // (not a monster: the monsters' hooks would want its AI)
	Ent (t).set (&qfields::flags, G->QVR_VRBITS0_HANDSTRACKED_);
	// t.items = xItems;
	Ent (t).set (&qfields::items, xItems);
	// vector from = VRGetMuzzlePos(cVR_MainHand);
	from = (self->muzzlepos * 1.0f) + (self->offmuzzlepos * 0.0f);
	// vector dir = VRGetWeaponFireRotFwd(cVR_MainHand);
	dir = qc::VRGetWeaponFireRotFwd(G->TRUE_);
	// traceline(from, from + dir * (xDist + 40), TRUE, self); // (no monsters; short of the wall or floor it points at)
	QBUILTIN(qb::traceline, from, from + (dir * (xDist + 40.0f)), G->TRUE_, G->self);
	// setorigin(t, from + dir * max(48, (xDist + 40) * trace_fraction - 40) - '0 0 4');
	v3 = dir * qbi::max_(48.0f, ((xDist + 40.0f) * G->trace_fraction) - 40.0f);
	QBUILTIN(qb::setorigin, t, (from + v3) - glm::vec3(0.0f, 0.0f, 4.0f));
	// };
}

// vr_dmgcredit_test.qc:163
void VR_DCTest_Fire (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Fire, 3);
	float h, wid, trigger, t0;
	glm::vec3 dir, v3, v4, v5;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// float wid = VR_DCTest_Wid(i);
	wid = qc::VR_DCTest_Wid(i);
	// if(i >= 20)
	if (i >= 20.0f)
	{
		// vector dir = VRGetWeaponFireRotFwd(h);
		dir = qc::VRGetWeaponFireRotFwd(h);
		// CreateThrownWeapon(self, wid, 0, WeaponInst_New(WeaponIdToBaseClipSize(wid)), VRGetMuzzlePos(h),
		t0 = QF(qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(wid)));
		v4 = (E(G->self)->muzzlepos * float(h != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(h == G->cVR_OffHand));
		// vectoangles(dir), dir * 700, '0 0 0', FALSE, TRUE, WeaponIdToThrowDamage(wid));
		QBUILTIN(qb::vectoangles, dir);
		v3 = dir * 700.0f;
		v5 = QV(OFS_RETURN);
		F(OFS_RETURN) = qc::WeaponIdToThrowDamage(wid);
		F(54559) = G->cVR_OffHand;
		F(54562) = G->TRUE_;
		F(54605) = F(OFS_RETURN);
		QCALL(qc::CreateThrownWeapon, G->self, wid, 0.0f, t0, v4, v5, v3, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// if(VR_IsADGun(wid)) { VR_ADGun_Ensure(wid); }
	t0 = qc::VR_IsADGun(wid) != 0.0f;
	if (QI(t0))
	{
		qc::VR_ADGun_Ensure(wid);
	}
	// VR_WeaponUtil_EntAddWeapon(self, wid);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), wid);
	// VRGiveEntWeapon(self, h, wid, VR_DCTest_Flags(i), WeaponIdToBaseClipSize(wid));
	F(OFS_RETURN) = qc::VR_DCTest_Flags(i);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(wid);
	qc::VRGiveEntWeapon(G->self.ofs (), h, wid, t0, F(OFS_RETURN));
	// self.ammo_shells = self.ammo_nails = self.ammo_rockets = self.ammo_cells = 100;
	game::self ().set (&qfields::ammo_cells, 100.0f);
	game::self ().set (&qfields::ammo_rockets, 100.0f);
	game::self ().set (&qfields::ammo_nails, 100.0f);
	game::self ().set (&qfields::ammo_shells, 100.0f);
	// self.ammo_lava_nails = self.ammo_multi_rockets = self.ammo_plasma = 100;
	game::self ().set (&qfields::ammo_plasma, 100.0f);
	game::self ().set (&qfields::ammo_multi_rockets, 100.0f);
	game::self ().set (&qfields::ammo_lava_nails, 100.0f);
	// W_SetCurrentAmmoFor(h);
	qc::W_SetCurrentAmmoFor(h);
	// VRSetAttackFinished(h, 0);
	qc::VRSetAttackFinished(h, 0.0f);
	// if(wid == WID_GRUNTGUN || wid == WID_ENFRIFLE || VR_IsADGun(wid)) { VR_EnemyGun_Attack(h, wid, 0, &self.attack_finished); }
	t0 = (wid == 15.0f) || (wid == 16.0f);
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_IsADGun(wid);
	}
	if (t0 || F(OFS_RETURN))
	{
		t0 = QF(QCPP_ADDRESS(G->self, fld::attack_finished, 645003));
		qc::VR_EnemyGun_Attack(h, wid, 0.0f, QI(t0));
		// };
		return;
	}
	// else if(i == 0)  { W_FireShotgun(h); }
	if (i == 0.0f)
	{
		qc::W_FireShotgun(h);
		// };
		return;
	}
	// else if(i == 1)  { W_FireSuperShotgun(h); }
	if (i == 1.0f)
	{
		qc::W_FireSuperShotgun(h);
		// };
		return;
	}
	// else if(i == 2)  { W_FireSpikes(h, 0); }
	if (i == 2.0f)
	{
		qc::W_FireSpikes(h, 0.0f);
		// };
		return;
	}
	// else if(i == 3)  { W_FireSuperSpikes(h); }
	if (i == 3.0f)
	{
		qc::W_FireSuperSpikes(h);
		// };
		return;
	}
	// else if(i == 4)  { W_FireGrenade(h); }
	if (i == 4.0f)
	{
		qc::W_FireGrenade(h);
		// };
		return;
	}
	// else if(i == 5)  { W_FireRocket(h); }
	if (i == 5.0f)
	{
		qc::W_FireRocket(h);
		// };
		return;
	}
	// else if(i == 6)  { W_FireLightning(h); }
	if (i == 6.0f)
	{
		qc::W_FireLightning(h);
		// };
		return;
	}
	// else if(i == 7) // (its trigger held: it fires only then)
	if (i == 7.0f)
	{
		// float trigger = self.button0;
		trigger = E(G->self)->button0;
		// self.button0 = 1;
		game::self ().set (&qfields::button0, 1.0f);
		// HIP_FireLaser(h, 0);
		qc::HIP_FireLaser(h, 0.0f);
		// self.button0 = trigger;
		game::self ().set (&qfields::button0, trigger);
		// };
		return;
	}
	// else if(i == 8)  { W_FireProximityGrenade(h); }
	if (i == 8.0f)
	{
		qc::W_FireProximityGrenade(h);
		// };
		return;
	}
	// else if(i == 9)  { W_FireLavaSpikes(h, 0); }
	if (i == 9.0f)
	{
		qc::W_FireLavaSpikes(h, 0.0f);
		// };
		return;
	}
	// else if(i == 10) { W_FireSuperLavaSpikes(h); }
	if (i == 10.0f)
	{
		qc::W_FireSuperLavaSpikes(h);
		// };
		return;
	}
	// else if(i == 11) { W_FireMultiGrenade(h); }
	if (i == 11.0f)
	{
		qc::W_FireMultiGrenade(h);
		// };
		return;
	}
	// else if(i == 12) { W_FireMultiRocket(h); }
	if (i == 12.0f)
	{
		qc::W_FireMultiRocket(h);
		// };
		return;
	}
	// else if(i == 13) { W_FirePlasma(h); }
	if (i == 13.0f)
	{
		qc::W_FirePlasma(h);
	}
	// };
}

// vr_dmgcredit_test.qc:203
int VR_DCTest_Hit (float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Hit, 2);
	int ternary;
	// string(float b) VR_DCTest_Hit = { return b ? "hit" : "refused"; };
	if (b != 0.0f)
	{
		ternary = QSTR(53771, "hit");
		return ternary;
	}
	ternary = QSTR(60959, "refused");
	return ternary;
}

// vr_dmgcredit_test.qc:206
void VR_DCTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Think, 8);
	float i, wid, dist, ternary, clip, own, last, credited, ok, t0;
	int p, oldSelf, ternary_77510, t1;
	glm::vec3 v3, v4;
	// entity p = vr_dctest_player;
	p = G->vr_dctest_player.ofs ();
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// float i = vr_dctest_index;
	i = G->vr_dctest_index;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if(vr_dctest_ticks == 0) // (where it started, a blast's push undone; the hands there by the next tick)
	if (G->vr_dctest_ticks == 0.0f)
	{
		// setorigin(p, vr_dctest_home);
		QBUILTIN(qb::setorigin, p, G->vr_dctest_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VR_DCTest_ClearShots(p);
		qc::VR_DCTest_ClearShots(p);
		// else if(vr_dctest_ticks == 1)
	}
	else if (G->vr_dctest_ticks == 1.0f)
	{
		// self = p;
		G->self = Ent (p);
		// float wid = VR_DCTest_Wid(i);
		wid = qc::VR_DCTest_Wid(i);
		// float dist = 120;
		dist = 120.0f;
		// if(wid == WID_ROCKET_LAUNCHER || wid == WID_ADROCKET) { dist = 200; }
		if ((wid == 10.0f) || (wid == 20.0f))
		{
			dist = 200.0f;
			// else if(wid == WID_GRENADE_LAUNCHER || wid == WID_ADGRENADE || wid == WID_PROXIMITY_GUN) { dist = 72; }
		}
		else
		{
			t0 = (wid == 8.0f) || (wid == 21.0f);
			if (t0 || (wid == 9.0f))
			{
				dist = 72.0f;
			}
			// VR_DCTest_Place(dist, vr_dctest_pass ? VR_DCTest_Last(i) : VR_DCTest_Expect(i));
		}
		if (G->vr_dctest_pass != 0.0f)
		{
			t0 = qc::VR_DCTest_Last(i);
			ternary = t0;
		}
		else
		{
			ternary = qc::VR_DCTest_Expect(i);
		}
		qc::VR_DCTest_Place(dist, ternary);
		// p.damage_weapon = VR_DCTest_Last(i); // (the last blow another weapon's)
		F(OFS_RETURN) = qc::VR_DCTest_Last(i);
		Ent (p).set (&qfields::damage_weapon, F(OFS_RETURN));
		// vr_dctest_hit = FALSE;
		G->vr_dctest_hit = G->cVR_OffHand;
		// if(!vr_dctest_pass) { vr_dctest_by = ""; } // (what struck it in either pass)
		if (!QI(G->vr_dctest_pass))
		{
			G->vr_dctest_by = game::Str (QSTR(53425, ""));
		}
		// float clip = VRGetEntWeaponClip(p, cVR_MainHand);
		clip = qc::VRGetEntWeaponClip(p, G->TRUE_);
		// VR_DCTest_Fire(i);
		qc::VR_DCTest_Fire(i);
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("dmgcredit: %s pass %g: muzzle %v aim %v target %v, clip %g -> %g\n", VR_DCTest_Name(i),
			// vr_dctest_pass, VRGetMuzzlePos(cVR_MainHand), VRGetWeaponFireRotFwd(cVR_MainHand),
			t0 = QF(qc::VR_DCTest_Name(i));
			v4 = (E(G->self)->muzzlepos * 1.0f) + (E(G->self)->offmuzzlepos * 0.0f);
			QSETV(OFS_RETURN, qc::VRGetWeaponFireRotFwd(G->TRUE_));
			// vr_dctest_target.origin, clip, VRGetEntWeaponClip(p, cVR_MainHand)));
			v3 = QV(OFS_RETURN);
			F(OFS_RETURN) = qc::VRGetEntWeaponClip(p, G->TRUE_);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(71111, "dmgcredit: %s pass %g: muzzle %v aim %v target %v, clip %g -..."), t0, G->vr_dctest_pass, v4, v3, E(G->vr_dctest_target)->origin, clip, F(OFS_RETURN)));
		}
		// self = oldSelf;
		G->self = Ent (oldSelf);
	}
	// vr_dctest_ticks = vr_dctest_ticks + 1;
	G->vr_dctest_ticks = G->vr_dctest_ticks + 1.0f;
	// if(vr_dctest_ticks < 30) // (3 s: a grenade's fuse)
	if (G->vr_dctest_ticks < 30.0f)
	{
		// return;
		return;
	}
	// vr_dctest_ticks = 0;
	G->vr_dctest_ticks = 0.0f;
	// if(vr_dctest_pass == 0)
	if (G->vr_dctest_pass == 0.0f)
	{
		// vr_dctest_ownhit = vr_dctest_hit;
		G->vr_dctest_ownhit = G->vr_dctest_hit;
		// vr_dctest_pass = 1;
		G->vr_dctest_pass = 1.0f;
		// return;
		return;
	}
	// float own = VR_DCTest_Expect(i), last = VR_DCTest_Last(i);
	own = qc::VR_DCTest_Expect(i);
	last = qc::VR_DCTest_Last(i);
	// float credited = -1; // (-1: neither or both: not one weapon)
	credited = -1.0f;
	// if(vr_dctest_ownhit && !vr_dctest_hit) { credited = own; }
	if (G->vr_dctest_ownhit && (!G->vr_dctest_hit))
	{
		credited = own;
		// else if(!vr_dctest_ownhit && vr_dctest_hit) { credited = last; }
	}
	else if ((!G->vr_dctest_ownhit) && G->vr_dctest_hit)
	{
		credited = last;
		// else if(!vr_dctest_ownhit && !vr_dctest_hit) { credited = 0; }
	}
	else if ((!G->vr_dctest_ownhit) && (!G->vr_dctest_hit))
	{
		credited = 0.0f;
	}
	// float ok = credited == own;
	ok = credited == own;
	// bprint(sprintf("dmgcredit: %s: own %g %s, last %g %s", VR_DCTest_Name(i), own, VR_DCTest_Hit(vr_dctest_ownhit), last,
	I(OFS_RETURN) = qc::VR_DCTest_Name(i);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_DCTest_Hit(G->vr_dctest_ownhit);
	// VR_DCTest_Hit(vr_dctest_hit)));
	t1 = QI(F(OFS_RETURN));
	I(OFS_RETURN) = qc::VR_DCTest_Hit(G->vr_dctest_hit);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71112, "dmgcredit: %s: own %g %s, last %g %s"), t0, own, t1, last, F(OFS_RETURN)));
	// bprint(sprintf(" (by %s): credited %g: %s\n", vr_dctest_by, credited, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary_77510 = QSTR(53506, "PASS");
	}
	else
	{
		ternary_77510 = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71113, " (by %s): credited %g: %s\n"), G->vr_dctest_by, credited, ternary_77510));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// vr_dctest_pass = 0;
	G->vr_dctest_pass = 0.0f;
	// vr_dctest_index = vr_dctest_index + 1;
	G->vr_dctest_index = G->vr_dctest_index + 1.0f;
	// while(vr_dctest_index < vr_dctest_end && !VR_DCTest_Available(vr_dctest_index))
	for (;;)
	{
		frame.loop (2);
		t0 = G->vr_dctest_index < G->vr_dctest_end;
		if (QI(t0))
		{
			t1 = QI(!qc::VR_DCTest_Available(G->vr_dctest_index));
		}
		if (!(t0 && QF(t1))) break;
		// bprint(sprintf("dmgcredit: %s: not there, skipped\n", VR_DCTest_Name(vr_dctest_index)));
		I(OFS_RETURN) = qc::VR_DCTest_Name(G->vr_dctest_index);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71114, "dmgcredit: %s: not there, skipped\n"), F(OFS_RETURN)));
		// vr_dctest_index = vr_dctest_index + 1;
		G->vr_dctest_index = G->vr_dctest_index + 1.0f;
	}
	// }
	// if(vr_dctest_index >= vr_dctest_end)
	if (G->vr_dctest_index >= G->vr_dctest_end)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// VR_DCTest_ClearShots(p);
		qc::VR_DCTest_ClearShots(p);
		// p.flags = p.flags - (p.flags & FL_GODMODE) + vr_dctest_godmode;
		t0 = (E(p)->flags - (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)) + G->vr_dctest_godmode;
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_weapon_grip_mode", ftos(vr_dctest_grip));
		QBUILTIN(qb::ftos, G->vr_dctest_grip);
		QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), F(OFS_RETURN));
		// remove(vr_dctest_target);
		QBUILTIN(qb::remove, G->vr_dctest_target);
		// vr_dctest_target = world;
		G->vr_dctest_target = G->world;
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
}

// vr_dmgcredit_test.qc:282
void VR_DCTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DCTest_Frame, 2);
	float ask, t0;
	int p, d;
	// float ask = cvar_hget(cvarh_vr_dmgcredit_test);
	ask = qbi::cvar_hget(G->cvarh_vr_dmgcredit_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_dmgcredit_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51937, "vr_dmgcredit_test"), QSTR(53525, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// vr_dctest_player = p;
	G->vr_dctest_player = Ent (p);
	// vr_dctest_pass = vr_dctest_ticks = 0;
	G->vr_dctest_ticks = 0.0f;
	G->vr_dctest_pass = 0.0f;
	// VR_Test_BeginFlags("dmgcredit", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(71115, "dmgcredit"), G->TRUE_);
	// vr_dctest_index = 0;
	G->vr_dctest_index = 0.0f;
	// vr_dctest_end = VR_DCTEST_COUNT;
	G->vr_dctest_end = G->VR_GUARD_NEAR_;
	// if(ask >= 100 && ask < 100 + VR_DCTEST_COUNT) // (one weapon's)
	if ((ask >= 100.0f) && (ask < 122.0f))
	{
		// vr_dctest_index = ask - 100;
		G->vr_dctest_index = ask - 100.0f;
		// vr_dctest_end = vr_dctest_index + 1;
		G->vr_dctest_end = G->vr_dctest_index + 1.0f;
	}
	// if(!VR_DCTest_Available(vr_dctest_index))
	t0 = qc::VR_DCTest_Available(G->vr_dctest_index);
	if (!QI(t0))
	{
		// bprint(sprintf("dmgcredit: %s: not there, skipped\n", VR_DCTest_Name(vr_dctest_index)));
		I(OFS_RETURN) = qc::VR_DCTest_Name(G->vr_dctest_index);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(71114, "dmgcredit: %s: not there, skipped\n"), F(OFS_RETURN)));
		// return;
		return;
	}
	// vr_dctest_home = p.origin;
	G->vr_dctest_home = E(p)->origin;
	// vr_dctest_godmode = p.flags & FL_GODMODE;
	G->vr_dctest_godmode = (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// vr_dctest_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
	G->vr_dctest_grip = qbi::cvar_hget(G->cvarh_vr_weapon_grip_mode);
	// cvar_set("vr_weapon_grip_mode", "1");
	QBUILTIN(qb::cvar_set, QSTR(53387, "vr_weapon_grip_mode"), QSTR(54853, "1"));
	// p.flags = p.flags | FL_GODMODE; // (the blasts at the target: the player unhurt)
	Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// entity d = spawn();
	d = QBUILTINI(qb::spawn);
	// d.classname = "vr_dmgcredit_test";
	Ent (d).set (&qfields::classname, game::Str (QSTR(51937, "vr_dmgcredit_test")));
	// d.think = VR_DCTest_Think;
	Ent (d).set (&qfields::think, G->VR_DCTest_Think);
	// d.nextthink = time + 0.1;
	Ent (d).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DCTest_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DCTest_Wid (F(OFS_PARM0));
}
void VR_DCTest_Flags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DCTest_Flags (F(OFS_PARM0));
}
void VR_DCTest_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DCTest_Name (F(OFS_PARM0));
}
void VR_DCTest_Expect ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DCTest_Expect (F(OFS_PARM0));
}
void VR_DCTest_Last ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DCTest_Last (F(OFS_PARM0));
}
void VR_DCTest_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DCTest_Available (F(OFS_PARM0));
}
void VR_DCTest_TargetPain ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_TargetPain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DCTest_TargetDie ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_TargetDie ();
	QCPP_DONEG();
}
void VR_DCTest_ClearShots ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_ClearShots (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DCTest_Place ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_Place (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DCTest_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_Fire (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DCTest_Hit ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DCTest_Hit (F(OFS_PARM0));
}
void VR_DCTest_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_Think ();
	QCPP_DONEG();
}
void VR_DCTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DCTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
