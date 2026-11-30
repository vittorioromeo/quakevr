// vr_reload_test.cpp -- the game code of QuakeC's vr_reload_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_reload.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_reload_test.h"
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
constexpr int vr_mag_seated0 = 1856;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int vectoangles = 44;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int loadportof = 205;
constexpr int shapenearest = 204;
constexpr int makevectors = 2;
constexpr int makeforward = 200;
constexpr int localcmd = 39;
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Reload_Check = 1490;
constexpr int VR_Reload_TestHeld = 1491;
constexpr int VR_Reload_TestReport = 1492;
constexpr int VR_Reload_TestSetup = 1493;
constexpr int VR_Reload_TestTakeMag = 1494;
constexpr int VR_Reload_TestTake = 1495;
constexpr int VR_Reload_TestLoose = 1496;
constexpr int VR_Reload_SsgSelfTest = 1497;
constexpr int VR_Reload_MagSelfTest = 1498;
constexpr int VR_Reload_SelfTest = 1499;
constexpr int VR_Reload_TestLoosePlace = 1500;
constexpr int VR_Reload_TestLooseReport = 1501;
constexpr int VR_Reload_TestLyingGun = 1502;
constexpr int VR_Reload_TestLying = 1503;
constexpr int VR_Reload_TestBoxNearest = 1504;
constexpr int VR_Reload_TestSegDist = 1505;
constexpr int VR_Reload_TestHeldShape = 1506;
constexpr int VR_Reload_TestHeldAt = 1507;
constexpr int VR_Reload_TestReinsert = 1508;
constexpr int VR_Reload_TestMagNailsLayout = 1511;
constexpr int VR_Reload_MagNailsLayout = 1512;
constexpr int VR_Reload_TestMagForceGrab = 1514;
constexpr int VR_Reload_TestPouchCatchWatch = 1515;
constexpr int VR_Reload_TestPouchCatchNext = 1516;
constexpr int VR_Reload_TestPouchCatchEject = 1517;
constexpr int VR_Reload_TestPouchCatch = 1518;
constexpr int VR_Reload_TestStartGun = 1519;
constexpr int VR_Reload_Test = 1520;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_reload_test.qc:19
void VR_Reload_Check (float xOk, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Check, 2);
	// if(xOk)
	if (xOk != 0.0f)
	{
		// VR_Test_Count(TRUE);
		qc::VR_Test_Count(G->TRUE_);
		// bprint(sprintf("reload: PASS %s\n", xWhat));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54840, "reload: PASS %s\n"), xWhat));
		// };
		return;
	}
	// VR_Test_Count(FALSE);
	qc::VR_Test_Count(G->cVR_OffHand);
	// bprint(sprintf("reload: FAIL %s\n", xWhat));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54841, "reload: FAIL %s\n"), xWhat));
	// };
}

// vr_reload_test.qc:33
int VR_Reload_TestHeld (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestHeld, 3);
	float t0;
	int r;
	// entity r = VR_Carry_Held(self, xHand);
	r = qc::VR_Carry_Held(G->self.ofs (), xHand);
	// if(r == world)
	if (r == G->world.ofs ())
	{
		// return "nothing";
		return QSTR(54842, "nothing");
	}
	// if(VR_Reload_IsRound(r))
	t0 = qc::VR_Reload_IsRound(r) != 0.0f;
	if (QI(t0))
	{
		// return sprintf("a round of %g", r.vr_ammo_count);
		return QBUILTINI(qb::sprintf, QSTR(54843, "a round of %g"), E(r)->vr_ammo_count);
	}
	// return r.classname;
	return E(r)->classname.id ();
}

// vr_reload_test.qc:49
void VR_Reload_TestReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestReport, 5);
	const Ent self = game::self ();
	float loose, ternary, mines, f, t2, t5, t8, t10, t11, t12, t13, t15;
	int e, ssg, ternary_77505, t0, t6, t9;
	// float loose = 0;
	loose = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	e = QBUILTINI(qb::find, G->world, fld::classname, G->VR_RELOAD_CLASS_);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// loose = loose + (e.carry_player == world ? 1 : 0);
		if (E(e)->carry_player == G->world)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		loose = loose + ternary;
		// e = find(e, classname, VR_RELOAD_CLASS);
		e = QBUILTINI(qb::find, e, fld::classname, G->VR_RELOAD_CLASS_);
	}
	// }
	// cvar_hget(cvarh_vr_reload_mode), VR_Reload_Immersive(), self.ammo_shells, self.ammo_nails, self.ammo_cells, loose));
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_reload_mode));
	F(OFS_RETURN) = qc::VR_Reload_Immersive();
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54844, "reload: mode %g (immersive %g), shells %g nails %g cells %g,..."), t0, F(OFS_RETURN), self->ammo_shells, self->ammo_nails, self->ammo_cells, loose));
	// bprint(sprintf("reload: the player reloads %g (flatscreen %g)\n", VRIsWeaponReloadingEnabled(self), VR_FlatPlay(self)));
	F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabled(G->self.ofs ());
	t0 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qc::VR_FlatPlay(G->self.ofs ());
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54845, "reload: the player reloads %g (flatscreen %g)\n"), t0, F(OFS_RETURN)));
	// float mines = 0; // (Hipnotic's proximity mines out: a pouch's proximity grenade let go of armed is one)
	mines = 0.0f;
	// e = find(world, classname, "proximity_grenade");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54665, "proximity_grenade"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// mines++;
		mines = mines + 1.0f;
		// e = find(e, classname, "proximity_grenade");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(54665, "proximity_grenade"));
	}
	// }
	// self.ammo_rockets, self.ammo_multi_rockets, VR_Reload_TestLoose(), self.vr_pouch_kind, self.vr_pouch_count, mines,
	F(OFS_RETURN) = qc::VR_Reload_TestLoose();
	// self.health));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54846, "reload: rockets %g multi-rockets %g, %g rounds lying about (..."), self->ammo_rockets, self->ammo_multi_rockets, F(OFS_RETURN), self->vr_pouch_kind, self->vr_pouch_count, mines, self->health));
	// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t2 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t2;
	// string ssg = VRGetEntWeapon(self, cVR_OffHand) == WID_SUPER_SHOTGUN ? sprintf("reload: the super shotgun open %g spent %g\n",
	t5 = self->weapon2;
	if (((self->weapon * 0.0f) + t5) == 5.0f)
	{
		// !!(f & QVR_WPNFLAG_SSG_OPEN), VR_Reload_SsgSpentOf(f)) : "";
		t6 = QI(!(!(float)((int)f & (int)G->FL_MONSTER_)));
		F(OFS_RETURN) = qc::VR_Reload_SsgSpentOf(f);
		t6 = QI(QBUILTINF(qb::sprintf, QSTR(54847, "reload: the super shotgun open %g spent %g\n"), t6, F(OFS_RETURN)));
		ternary_77505 = t6;
	}
	else
	{
		ternary_77505 = QSTR(53425, "");
	}
	ssg = ternary_77505;
	// VRGetEntWeapon(self, cVR_OffHand), VRGetEntWeaponClip(self, cVR_OffHand),
	t8 = self->weapon2;
	t9 = QI((self->weapon * 0.0f) + t8);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	// !(f & QVR_WPNFLAG_NOMAG), VR_Reload_TestHeld(cVR_OffHand)));
	t10 = !(float)((int)f & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t11 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_Reload_TestHeld(G->cVR_OffHand);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54848, "reload: off hand weapon %g clip %g mag %g holds %s | "), t9, t11, t10, F(OFS_RETURN)));
	// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeaponClip(self, cVR_MainHand), VR_Reload_TestHeld(cVR_MainHand),
	t9 = QI(self->weapon);
	t12 = QF(t9) + (self->weapon2 * 0.0f);
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
	t11 = F(OFS_RETURN);
	// !(VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_NOMAG)));
	t15 = QF(qc::VR_Reload_TestHeld(G->TRUE_));
	t13 = self->weaponflags;
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54849, "main hand weapon %g clip %g holds %s, main mag %g\n"), t12, t11, t15, float(!(float)((int)(t13 + (self->weaponflags2 * 0.0f)) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))));
	// bprint(ssg);
	QBUILTIN(qb::bprint, ssg);
	// };
}

// vr_reload_test.qc:87
void VR_Reload_TestSetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestSetup, 7);
	const Ent self = game::self ();
	float t2;
	int held, t3;
	// if(VRGetEntWeapon(self, cVR_OffHand) != WID_SHOTGUN)
	t2 = self->weapon2;
	if (((self->weapon * 0.0f) + t2) != 4.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(self, WID_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 4.0f);
		// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	}
	// entity held = VR_Carry_Held(self, cVR_MainHand);
	held = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// if(held != world)
	if (held != G->world.ofs ())
	{
		// VR_Hand_Release(self, cVR_MainHand, "test");
		qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54850, "test"));
		// held.carry_player = world;
		Ent (held).set (&qfields::carry_player, G->world);
		// remove(held);
		QBUILTIN(qb::remove, held);
	}
	// if(VRGetEntWeapon(self, cVR_MainHand) != WID_FIST)
	t3 = QI(self->weapon);
	if ((QF(t3) + (self->weapon2 * 0.0f)) != 0.0f)
	{
		// VRGiveEntWeapon(self, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->TRUE_, 0.0f, 0.0f, 0.0f);
	}
	// };
}

// vr_reload_test.qc:108
int VR_Reload_TestTakeMag (float xLeft, float xCount, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestTakeMag, 2);
	float count, ternary, left, ternary_77506, t0;
	int r;
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take(G->TRUE_);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// float count = (r != world && r.vr_ammo_wid) ? r.vr_ammo_count : -1;
	if ((r != G->world.ofs ()) && E(r)->vr_ammo_wid)
	{
		ternary = E(r)->vr_ammo_count;
	}
	else
	{
		ternary = -1.0f;
	}
	count = ternary;
	// float left = r != world ? VR_AmmoUtil_GetAmmoCountByAmmoId(self, r.vr_ammo_aid) : -1;
	if (r != G->world.ofs ())
	{
		t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), E(r)->vr_ammo_aid);
		ternary_77506 = t0;
	}
	else
	{
		ternary_77506 = -1.0f;
	}
	left = ternary_77506;
	// VR_Reload_Check(left == xLeft && count == xCount,
	t0 = (left == xLeft) && (count == xCount);
	// sprintf("%s: %g left (want %g), a magazine of %g in the hand (want %g)", xWhat, left, xLeft, count, xCount));
	QBUILTIN(qb::sprintf, QSTR(54851, "%s: %g left (want %g), a magazine of %g in the hand (want %g..."), xWhat, left, xLeft, count, xCount);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// return r;
	return r;
}

// vr_reload_test.qc:120
int VR_Reload_TestTake (float xShells, float xCount, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestTake, 2);
	const Ent self = game::self ();
	float count, ternary, t0;
	int r;
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take(G->TRUE_);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// float count = (r != world && VR_Reload_IsRound(r)) ? r.vr_ammo_count : 0;
	if (r != G->world.ofs () && qc::VR_Reload_IsRound(r))
	{
		ternary = E(r)->vr_ammo_count;
	}
	else
	{
		ternary = 0.0f;
	}
	count = ternary;
	// VR_Reload_Check(self.ammo_shells == xShells && count == xCount,
	t0 = (self->ammo_shells == xShells) && (count == xCount);
	// count, xCount));
	QBUILTIN(qb::sprintf, QSTR(54852, "%s: %g shells left (want %g), a round of %g in the hand (wan..."), xWhat, self->ammo_shells, xShells, count, xCount);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// return r;
	return r;
}

// vr_reload_test.qc:132
float VR_Reload_TestLoose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLoose, 3);
	float n, ternary;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = VR_Reload_NextRound(world);
	e = qc::VR_Reload_NextRound(G->world.ofs ());
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + (e.carry_player == world ? 1 : 0);
		if (E(e)->carry_player == G->world)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// e = VR_Reload_NextRound(e);
		e = qc::VR_Reload_NextRound(e);
	}
	// }
	// return n;
	return n;
}

// vr_reload_test.qc:147
void VR_Reload_SsgSelfTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgSelfTest, 3);
	const Ent self = game::self ();
	float t4 = F(77518); // (read before written on a path: the VM's slot)
	float f, loose, t1, t2, t5, t8, t10, t11, t13;
	int r, t0, t3, t9, t12;
	glm::vec3 v6;
	// cvar_set("vr_reload_ssg_break", "1");
	QBUILTIN(qb::cvar_set, QSTR(52982, "vr_reload_ssg_break"), QSTR(54853, "1"));
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 5.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 2);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 2.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SUPER_SHOTGUN) && VR_Reload_AmmoFor(self, cVR_OffHand) == AID_SHELLS &&
	t0 = QI(qc::VR_Reload_ManualFor(5.0f));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_Reload_AmmoFor(G->self.ofs (), G->cVR_OffHand);
		t1 = F(OFS_RETURN) == G->TRUE_;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// !VR_Reload_SsgIsOpen(self, cVR_OffHand), "immersive: the super shotgun loads by hand (shut)");
		t1 = !qc::VR_Reload_SsgIsOpen(G->self.ofs (), G->cVR_OffHand);
	}
	qc::VR_Reload_Check(float(QF(t0) && t1), QSTR(54854, "immersive: the super shotgun loads by hand (shut)"));
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// VR_Reload_SsgFired(cVR_OffHand, 2);
	qc::VR_Reload_SsgFired(G->cVR_OffHand, 2.0f);
	// VR_Reload_Check(VR_Reload_SsgSpentOf(VRGetEntWeaponFlags(self, cVR_OffHand)) == 2 && self.ammo_shells == 10,
	t2 = self->weaponflags2;
	t3 = QI(qc::VR_Reload_SsgSpentOf((self->weaponflags * 0.0f) + t2) == 2.0f);
	if (t3)
	{
		t4 = self->ammo_shells == 10.0f;
	}
	// "both barrels fired: two spent shells stay in (no reload)");
	qc::VR_Reload_Check(float(QF(t3) && t4), QSTR(54855, "both barrels fired: two spent shells stay in (no reload)"));
	// r = VR_Reload_TestTake(8, 2, "the super shotgun: always a taped pair");
	r = qc::VR_Reload_TestTake(8.0f, 2.0f, QSTR(54856, "the super shotgun: always a taped pair"));
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 0 && r.vr_ammo_full,
	t3 = QI(!qc::VR_Reload_Load(G->TRUE_, r));
	if (t3)
	{
		t4 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	}
	t3 = QI(QF(t3) && t4);
	// "shut, its chambers take nothing (the can't click)");
	qc::VR_Reload_Check(float(QF(t3) && E(r)->vr_ammo_full), QSTR(54857, "shut, its chambers take nothing (the can't click)"));
	// r.vr_ammo_full = FALSE;
	Ent (r).set (&qfields::vr_ammo_full, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 1);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 1.0f);
	// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t5 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t5;
	// VRSetEntWeaponFlags(self, cVR_OffHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | QVR_WPNFLAG_SSG_SPENT_ONE);
	qc::VRSetEntWeaponFlags(G->self.ofs (), G->cVR_OffHand, (float)((int)(f - (float)((int)f & (int)G->QVR_WPNFLAG_SSG_SPENT_)) | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// float loose = VR_Reload_TestLoose();
	loose = qc::VR_Reload_TestLoose();
	// VR_Reload_SsgBreak(self, cVR_OffHand, "the test");
	qc::VR_Reload_SsgBreak(G->self.ofs (), G->cVR_OffHand, QSTR(54858, "the test"));
	// f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t8 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t8;
	// VR_Reload_Check(VR_Reload_SsgIsOpen(self, cVR_OffHand) && VR_Reload_SsgSpentOf(f) == 0 &&
	t9 = QI(qc::VR_Reload_SsgIsOpen(G->self.ofs (), G->cVR_OffHand));
	t10 = QF(t9) != 0.0f;
	if (QI(t10))
	{
		t10 = qc::VR_Reload_SsgSpentOf(f) == 0.0f;
	}
	t9 = QI(QF(t9) && t10);
	if (t9)
	{
		// VRGetEntWeaponClip(self, cVR_OffHand) == 0 && VR_Reload_TestLoose() == loose + 1,
		t10 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	}
	t9 = QI(QF(t9) && t10);
	if (t9)
	{
		F(OFS_RETURN) = qc::VR_Reload_TestLoose();
		t10 = F(OFS_RETURN) == (loose + 1.0f);
	}
	t9 = QI(QF(t9) && t10);
	// sprintf("broken open: open, empty, the live shell thrown out (%g lying about, want %g)", VR_Reload_TestLoose(),
	F(OFS_RETURN) = qc::VR_Reload_TestLoose();
	// loose + 1));
	QBUILTIN(qb::sprintf, QSTR(54859, "broken open: open, empty, the live shell thrown out (%g lyin..."), F(OFS_RETURN), loose + 1.0f);
	qc::VR_Reload_Check(QF(t9), QI(F(OFS_RETURN)));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t9 = QI(qc::VR_Reload_Load(G->TRUE_, r));
	t10 = QF(t9) != 0.0f;
	if (QI(t10))
	{
		t10 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	}
	t9 = QI(QF(t9) && t10);
	if (t9)
	{
		// VR_Carry_Held(self, cVR_MainHand) == world, "open, the pair in the chambers: both loaded");
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		t10 = I(OFS_RETURN) == G->world.ofs ();
	}
	qc::VR_Reload_Check(float(QF(t9) && t10), QSTR(54860, "open, the pair in the chambers: both loaded"));
	// VR_Reload_SsgClose(self, cVR_OffHand, "the test");
	qc::VR_Reload_SsgClose(G->self.ofs (), G->cVR_OffHand, QSTR(54858, "the test"));
	// VR_Reload_Check(!VR_Reload_SsgIsOpen(self, cVR_OffHand) && VRGetEntWeaponClip(self, cVR_OffHand) == 2,
	t9 = QI(!qc::VR_Reload_SsgIsOpen(G->self.ofs (), G->cVR_OffHand));
	if (t9)
	{
		t10 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	}
	// "closed: two loaded");
	qc::VR_Reload_Check(float(QF(t9) && t10), QSTR(54861, "closed: two loaded"));
	// f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t11 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t11;
	// VRSetEntWeaponFlags(self, cVR_OffHand, f | QVR_WPNFLAG_SSG_OPEN);
	qc::VRSetEntWeaponFlags(G->self.ofs (), G->cVR_OffHand, (float)((int)f | (int)G->FL_MONSTER_));
	// VRSetEntWeaponClip(self, cVR_OffHand, 1);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 1.0f);
	// r = VR_Reload_TestTake(7, 1, "one chamber loaded: the pouch gives a single shell");
	r = qc::VR_Reload_TestTake(7.0f, 1.0f, QSTR(54862, "one chamber loaded: the pouch gives a single shell"));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2,
	t12 = QI(qc::VR_Reload_Load(G->TRUE_, r));
	t13 = QF(t12) != 0.0f;
	if (QI(t13))
	{
		t13 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	}
	// "the single shell into the free chamber: both loaded");
	qc::VR_Reload_Check(float(QF(t12) && t13), QSTR(54863, "the single shell into the free chamber: both loaded"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 1);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 1.0f);
	// r = VR_Reload_MakeRound(0, AID_SHELLS, 2, VRGetEntHandPos(self, cVR_MainHand), VRGetEntHandRot(self, cVR_MainHand));
	v6 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	r = qc::VR_Reload_MakeRound(0.0f, G->TRUE_, 2.0f, v6, (self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vr_carry_quiet = TRUE;
	G->vr_carry_quiet = G->TRUE_;
	// VR_Carry_Start(self, cVR_MainHand, r);
	qc::VR_Carry_Start(G->self.ofs (), G->TRUE_, r);
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = G->cVR_OffHand;
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t12 = QI(!qc::VR_Reload_Load(G->TRUE_, r));
	if (t12)
	{
		t13 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	}
	t12 = QI(QF(t12) && t13);
	if (t12)
	{
		// r.vr_ammo_count == 1 && VR_Carry_Held(self, cVR_MainHand) == r,
		t13 = E(r)->vr_ammo_count == 1.0f;
	}
	t12 = QI(QF(t12) && t13);
	if (t12)
	{
		t13 = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r;
	}
	t12 = QI(QF(t12) && t13);
	// sprintf("one chamber free, a pair: one in, the other stays in the hand (a round of %g)", r.vr_ammo_count));
	QBUILTIN(qb::sprintf, QSTR(54864, "one chamber free, a pair: one in, the other stays in the han..."), E(r)->vr_ammo_count);
	qc::VR_Reload_Check(QF(t12), QI(F(OFS_RETURN)));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VR_Reload_SsgClose(self, cVR_OffHand, "the test");
	qc::VR_Reload_SsgClose(G->self.ofs (), G->cVR_OffHand, QSTR(54858, "the test"));
	// cvar_set("vr_reload_ssg_break", "0");
	QBUILTIN(qb::cvar_set, QSTR(52982, "vr_reload_ssg_break"), QSTR(53525, "0"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f);
	// VR_Reload_Check(!VR_Reload_ManualFor(WID_SUPER_SHOTGUN) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t12 = QI(!qc::VR_Reload_ManualFor(5.0f));
	if (t12)
	{
		t13 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	}
	t12 = QI(QF(t12) && t13);
	if (t12)
	{
		// self.ammo_shells == 8, sprintf("Break Open off: it reloads as before (magazine %g, %g shells; want 2, 8)",
		t13 = self->ammo_shells == 8.0f;
	}
	t12 = QI(QF(t12) && t13);
	// VRGetEntWeaponClip(self, cVR_OffHand), self.ammo_shells));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54865, "Break Open off: it reloads as before (magazine %g, %g shells..."), F(OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check(QF(t12), QI(F(OFS_RETURN)));
	// VRSetEntWeaponFlags(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponFlags(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// };
}

// vr_reload_test.qc:218
void VR_Reload_MagSelfTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagSelfTest, 3);
	const Ent self = game::self ();
	float t1, t3;
	int t4 = I(80284); // (read before written on a path: the VM's slot)
	int r, old, e, t0;
	glm::vec3 v0;
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 24);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f, 24.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// VR_Reload_Check(VR_Reload_MagIn(self, cVR_OffHand) && VR_Reload_ManualFor(WID_NAILGUN),
	t0 = QI(qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_Reload_ManualFor(6.0f);
	}
	// "nailgun: a magazine in, loaded by hand");
	qc::VR_Reload_Check(float(QF(t0) && F(OFS_RETURN)), QSTR(54866, "nailgun: a magazine in, loaded by hand"));
	// entity r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', -1, "test");
	r = qc::VR_Reload_Eject(G->self.ofs (), G->cVR_OffHand, glm::vec3(0.0f, 0.0f, 0.0f), -1.0f, QSTR(54850, "test"));
	// VR_Reload_Check(!VR_Reload_MagIn(self, cVR_OffHand) && VRGetEntWeaponClip(self, cVR_OffHand) == 0 &&
	t0 = QI(!qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand));
	if (t0)
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		// (VRGetEntWeaponFlags(self, cVR_OffHand) & QVR_WPNFLAG_NOMAG) && r.classname == VR_RELOAD_MAGCLASS &&
		t3 = self->weaponflags2;
		t4 = QI((float)((int)((self->weaponflags * 0.0f) + t3) & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		t4 = QI(QCPP_SEQ(E(r)->classname, G->VR_RELOAD_MAGCLASS_));
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		// r.vr_ammo_count == 24 && r.vr_ammo_wid == WID_NAILGUN && r.model == "progs/vr_mag_nail.mdl",
		t4 = QI(E(r)->vr_ammo_count == 24.0f);
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		t4 = QI(E(r)->vr_ammo_wid == 6.0f);
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		t4 = QI(QCPP_SEQ(E(r)->model, QSTR(54696, "progs/vr_mag_nail.mdl")));
	}
	t0 = QI(QF(t0) && QF(t4));
	// sprintf("ejected: the gun empty, no magazine; a magazine of %g lying about", r.vr_ammo_count));
	QBUILTIN(qb::sprintf, QSTR(54867, "ejected: the gun empty, no magazine; a magazine of %g lying ..."), E(r)->vr_ammo_count);
	qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
	// VR_Reload_Check(VR_Forcegrab_IsEligible(r), "the ejected magazine can be force grabbed");
	qc::VR_Reload_Check(qc::VR_Forcegrab_IsEligible(r), QSTR(54868, "the ejected magazine can be force grabbed"));
	// remove(r);
	QBUILTIN(qb::remove, r);
	// r = VR_Reload_TestTakeMag(26, 24, "take a magazine");
	r = qc::VR_Reload_TestTakeMag(26.0f, 24.0f, QSTR(54869, "take a magazine"));
	// VR_Reload_Check(VR_Reload_MagAtWell(cVR_MainHand, r) && VR_Reload_MagIn(self, cVR_OffHand) &&
	t0 = QI(qc::VR_Reload_MagAtWell(G->TRUE_, r));
	t4 = QI(QF(t0) != 0.0f);
	if (t4)
	{
		F(OFS_RETURN) = qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand);
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		// VRGetEntWeaponClip(self, cVR_OffHand) == 24 && VR_Carry_Held(self, cVR_MainHand) == world,
		t4 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 24.0f);
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		t4 = QI(I(OFS_RETURN) == G->world.ofs ());
	}
	t0 = QI(QF(t0) && QF(t4));
	// sprintf("seated: the gun holds %g (want 24), the hand empty", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54870, "seated: the gun holds %g (want 24), the hand empty"), F(OFS_RETURN));
	qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
	// VRSetEntWeaponClip(self, cVR_OffHand, 10);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 10.0f);
	// r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', cVR_MainHand, "test pull");
	r = qc::VR_Reload_Eject(G->self.ofs (), G->cVR_OffHand, glm::vec3(0.0f, 0.0f, 0.0f), G->TRUE_, QSTR(54871, "test pull"));
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == r && r.vr_ammo_count == 10, "pulled out into the hand: 10 in it");
	t0 = QI(qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r);
	if (t0)
	{
		t4 = QI(E(r)->vr_ammo_count == 10.0f);
	}
	qc::VR_Reload_Check(float(QF(t0) && QF(t4)), QSTR(54872, "pulled out into the hand: 10 in it"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VR_Reload_Check(self.ammo_nails == 36, sprintf("a part-used magazine put back: %g nails (want 36)", self.ammo_nails));
	t0 = QI(self->ammo_nails == 36.0f);
	QBUILTIN(qb::sprintf, QSTR(54873, "a part-used magazine put back: %g nails (want 36)"), self->ammo_nails);
	qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
	// self.ammo_nails = 5;
	self.set (&qfields::ammo_nails, 5.0f);
	// r = VR_Reload_TestTakeMag(0, 5, "the reserve short: a magazine of 5");
	r = qc::VR_Reload_TestTakeMag(0.0f, 5.0f, QSTR(54874, "the reserve short: a magazine of 5"));
	// VR_Reload_Check(VR_Reload_MagAtWell(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 5, "seated: 5");
	t0 = QI(qc::VR_Reload_MagAtWell(G->TRUE_, r));
	t4 = QI(QF(t0) != 0.0f);
	if (t4)
	{
		t4 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 5.0f);
	}
	qc::VR_Reload_Check(float(QF(t0) && QF(t4)), QSTR(54875, "seated: 5"));
	// self.ammo_nails = 30;
	self.set (&qfields::ammo_nails, 30.0f);
	// r = VR_Reload_TestTakeMag(6, 24, "take a magazine for the bump");
	r = qc::VR_Reload_TestTakeMag(6.0f, 24.0f, QSTR(54876, "take a magazine for the bump"));
	// self.vr_mag_seated0 = time - 1; // (seated a while ago: a hit just after one seats does nothing)
	t4 = QCPP_ADDRESS(G->self, fld::vr_mag_seated0, 135645);
	QCPP_STOREP(t4, QI(G->time - 1.0f));
	// self.offloadportpos = VR_Reload_MagRef(r); // (its top at the well)
	QSETV(OFS_RETURN, qc::VR_Reload_MagRef(r));
	self.set (&qfields::offloadportpos, QV(OFS_RETURN));
	// VR_Reload_HitFrame(cVR_OffHand);
	qc::VR_Reload_HitFrame(G->cVR_OffHand);
	// VR_Reload_Check(!VR_Reload_HeldFrame(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 5 &&
	t0 = QI(!qc::VR_Reload_HeldFrame(G->TRUE_, r));
	if (t0)
	{
		t4 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 5.0f);
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		// VR_Carry_Held(self, cVR_MainHand) == r, "too slow for a bump: nothing changes");
		t4 = QI(qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r);
	}
	qc::VR_Reload_Check(float(QF(t0) && QF(t4)), QSTR(54877, "too slow for a bump: nothing changes"));
	// self.handvel = '0 0 3'; // (the main hand meets the gun at 3 m/s; the engine sets it again next frame)
	self.set (&qfields::handvel, glm::vec3(0.0f, 0.0f, 3.0f));
	// VR_Reload_HitFrame(cVR_OffHand);
	qc::VR_Reload_HitFrame(G->cVR_OffHand);
	// self.handvel = '0 0 0';
	self.set (&qfields::handvel, glm::vec3(0.0f, 0.0f, 0.0f));
	// VR_Reload_Check(!VR_Reload_MagIn(self, cVR_OffHand) && VRGetEntWeaponClip(self, cVR_OffHand) == 0 &&
	t0 = QI(!qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand));
	if (t0)
	{
		t4 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f);
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		// VR_Carry_Held(self, cVR_MainHand) == r, "a hard bump only knocks the old one out (the new one still in the hand)");
		t4 = QI(qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r);
	}
	qc::VR_Reload_Check(float(QF(t0) && QF(t4)), QSTR(54881, "a hard bump only knocks the old one out (the new one still i..."));
	// VR_Reload_Check(!VR_Reload_HeldFrame(cVR_MainHand, r) && !VR_Reload_MagIn(self, cVR_OffHand),
	t0 = QI(!qc::VR_Reload_HeldFrame(G->TRUE_, r));
	if (t0)
	{
		t4 = QI(!qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand));
	}
	// "not seated in the same touch");
	qc::VR_Reload_Check(float(QF(t0) && QF(t4)), QSTR(54882, "not seated in the same touch"));
	// self.offloadportpos = VR_Reload_MagRef(r) + '0 0 40'; // (taken away from the well)
	v0 = qc::VR_Reload_MagRef(r) + glm::vec3(0.0f, 0.0f, 40.0f);
	self.set (&qfields::offloadportpos, v0);
	// VR_Reload_HeldFrame(cVR_MainHand, r);
	qc::VR_Reload_HeldFrame(G->TRUE_, r);
	// self.offloadportpos = VR_Reload_MagRef(r); // (and back)
	QSETV(OFS_RETURN, qc::VR_Reload_MagRef(r));
	self.set (&qfields::offloadportpos, QV(OFS_RETURN));
	// VR_Reload_Check(VR_Reload_HeldFrame(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 24,
	t0 = QI(qc::VR_Reload_HeldFrame(G->TRUE_, r));
	t4 = QI(QF(t0) != 0.0f);
	if (t4)
	{
		t4 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 24.0f);
	}
	t0 = QI(QF(t0) && QF(t4));
	// sprintf("brought back to the well: seated (the gun holds %g, want 24)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54883, "brought back to the well: seated (the gun holds %g, want 24)"), F(OFS_RETURN));
	qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
	// entity old = world;
	old = G->world.ofs ();
	// entity e = find(world, classname, VR_RELOAD_MAGCLASS);
	e = QBUILTINI(qb::find, G->world, fld::classname, G->VR_RELOAD_MAGCLASS_);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.carry_player == world && e.vr_ammo_count == 5)
		t0 = QI(E(e)->carry_player == G->world);
		if (t0)
		{
			t4 = QI(E(e)->vr_ammo_count == 5.0f);
		}
		if (QF(t0) && QF(t4))
		{
			// old = e;
			old = e;
		}
		// e = find(e, classname, VR_RELOAD_MAGCLASS);
		e = QBUILTINI(qb::find, e, fld::classname, G->VR_RELOAD_MAGCLASS_);
	}
	// }
	// VR_Reload_Check(old != world, "the old magazine (5) knocked out, lying about");
	qc::VR_Reload_Check(float(old != G->world.ofs ()), QSTR(54884, "the old magazine (5) knocked out, lying about"));
	// if(old)
	if (old)
	{
		// remove(old);
		QBUILTIN(qb::remove, old);
	}
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 7.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 7.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
	// self.ammo_nails = 100;
	self.set (&qfields::ammo_nails, 100.0f);
	// r = VR_Reload_TestTakeMag(64, 36, "super nailgun: a magazine of 36");
	r = qc::VR_Reload_TestTakeMag(64.0f, 36.0f, QSTR(54885, "super nailgun: a magazine of 36"));
	// VR_Reload_Check(r.model == "progs/vr_mag_snail.mdl", "its own magazine");
	qc::VR_Reload_Check(float(QCPP_SEQ(E(r)->model, QSTR(54697, "progs/vr_mag_snail.mdl"))), QSTR(54886, "its own magazine"));
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
	// VR_Reload_Check(!VR_Reload_MagFits(self, cVR_OffHand, r), "it doesn't fit the nailgun");
	qc::VR_Reload_Check(float(!qc::VR_Reload_MagFits(G->self.ofs (), G->cVR_OffHand, r)), QSTR(54887, "it doesn't fit the nailgun"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VR_WeaponUtil_EntAddWeapon(self, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 11.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_LIGHTNING, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 11.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
	// self.ammo_cells = 40;
	self.set (&qfields::ammo_cells, 40.0f);
	// r = VR_Reload_TestTakeMag(4, 36, "thunderbolt: a cell of 36");
	r = qc::VR_Reload_TestTakeMag(4.0f, 36.0f, QSTR(54888, "thunderbolt: a cell of 36"));
	// VR_Reload_Check(r.vr_ammo_aid == AID_CELLS && r.model == "progs/vr_mag_light.mdl" &&
	t0 = QI(E(r)->vr_ammo_aid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (t0)
	{
		t4 = QI(QCPP_SEQ(E(r)->model, QSTR(54698, "progs/vr_mag_light.mdl")));
	}
	t0 = QI(QF(t0) && QF(t4));
	if (t0)
	{
		// VR_Reload_MagAtWell(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 36,
		F(OFS_RETURN) = qc::VR_Reload_MagAtWell(G->TRUE_, r);
	}
	t0 = QI(QF(t0) && F(OFS_RETURN));
	if (t0)
	{
		t4 = QI(qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 36.0f);
	}
	// "the cell seated: 36 cells in the thunderbolt");
	qc::VR_Reload_Check(float(QF(t0) && QF(t4)), QSTR(54889, "the cell seated: 36 cells in the thunderbolt"));
	// };
}

// vr_reload_test.qc:303
void VR_Reload_SelfTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SelfTest, 3);
	const Ent self = game::self ();
	float mode, pairs, ssgBreak, k, t0, t1;
	int r;
	// VR_Test_BeginFlags("reload", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(54733, "reload"), G->TRUE_);
	// float mode = cvar_hget(cvarh_vr_reload_mode);
	mode = qbi::cvar_hget(G->cvarh_vr_reload_mode);
	// float pairs = cvar_hget(cvarh_vr_reload_shell_pairs);
	pairs = qbi::cvar_hget(G->cvarh_vr_reload_shell_pairs);
	// float ssgBreak = cvar_hget(cvarh_vr_reload_ssg_break);
	ssgBreak = qbi::cvar_hget(G->cvarh_vr_reload_ssg_break);
	// cvar_set("vr_reload_mode", "3");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54890, "3"));
	// cvar_set("vr_reload_shell_pairs", "0");
	QBUILTIN(qb::cvar_set, QSTR(52980, "vr_reload_shell_pairs"), QSTR(53525, "0"));
	// cvar_set("vr_reload_ssg_break", "0"); // (phases 1 and 2: the super shotgun as before; its own section below)
	QBUILTIN(qb::cvar_set, QSTR(52982, "vr_reload_ssg_break"), QSTR(53525, "0"));
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup();
	// VR_Reload_Check(VR_Reload_Immersive() && VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_SUPER_SHOTGUN),
	t0 = qc::VR_Reload_Immersive();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_Reload_ManualFor(4.0f);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = !qc::VR_Reload_ManualFor(5.0f);
	}
	// "immersive: the shotgun loads by hand, the super shotgun does not");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54891, "immersive: the shotgun loads by hand, the super shotgun does..."));
	// VR_Reload_Check(VR_Reload_AmmoFor(self, cVR_OffHand) == AID_SHELLS, "the pouch gives shells for the off hand's shotgun");
	F(OFS_RETURN) = qc::VR_Reload_AmmoFor(G->self.ofs (), G->cVR_OffHand);
	qc::VR_Reload_Check(float(F(OFS_RETURN) == G->TRUE_), QSTR(54892, "the pouch gives shells for the off hand's shotgun"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_shells = 20;
	self.set (&qfields::ammo_shells, 20.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// r = VR_Reload_TestTake(19, 1, "take");
	r = qc::VR_Reload_TestTake(19.0f, 1.0f, QSTR(54893, "take"));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 1 &&
	t0 = qc::VR_Reload_Load(G->TRUE_, r);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == world && self.ammo_shells == 19,
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		t1 = I(OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = self->ammo_shells == 19.0f;
	}
	t0 = t0 && t1;
	// sprintf("load: magazine %g (want 1), the hand empty, 19 shells", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54894, "load: magazine %g (want 1), the hand empty, 19 shells"), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// for(k = 0; k < 7; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 7.0f)) break;
		// VR_Reload_Take(cVR_MainHand);
		qc::VR_Reload_Take(G->TRUE_);
		// r = VR_Carry_Held(self, cVR_MainHand);
		r = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		// if(r != world)
		if (r != G->world.ofs ())
		{
			// VR_Reload_Load(cVR_MainHand, r);
			qc::VR_Reload_Load(G->TRUE_, r);
		}
		// }
		k = k + 1.0f;
	}
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 8 && self.ammo_shells == 12,
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 8.0f;
	if (QI(t0))
	{
		t1 = self->ammo_shells == 12.0f;
	}
	t0 = t0 && t1;
	// sprintf("loaded until full: magazine %g (want 8), %g shells (want 12)", VRGetEntWeaponClip(self, cVR_OffHand),
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	// self.ammo_shells));
	QBUILTIN(qb::sprintf, QSTR(54895, "loaded until full: magazine %g (want 8), %g shells (want 12)"), F(OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// r = VR_Reload_TestTake(11, 1, "take with the gun full");
	r = qc::VR_Reload_TestTake(11.0f, 1.0f, QSTR(54896, "take with the gun full"));
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8 &&
	t0 = !qc::VR_Reload_Load(G->TRUE_, r);
	if (QI(t0))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == r,
		t1 = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r;
	}
	// "the full gun takes nothing: the shell stays in the hand");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54897, "the full gun takes nothing: the shell stays in the hand"));
	// VR_Reload_Check(VR_Reload_Refund(self, r, cVR_MainHand) && self.ammo_shells == 12 &&
	t0 = qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = self->ammo_shells == 12.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == world,
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		t1 = I(OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	// sprintf("put back: %g shells (want 12), the hand empty", self.ammo_shells));
	QBUILTIN(qb::sprintf, QSTR(54898, "put back: %g shells (want 12), the hand empty"), self->ammo_shells);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// r = VR_Reload_TestTake(11, 1, "take to drop");
	r = qc::VR_Reload_TestTake(11.0f, 1.0f, QSTR(54899, "take to drop"));
	// VR_Carry_Release(cVR_MainHand, r);
	qc::VR_Carry_Release(G->TRUE_, r);
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == world && r.classname == VR_RELOAD_CLASS &&
	I(OFS_RETURN) = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	t0 = I(OFS_RETURN) == G->world.ofs ();
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(r)->classname, G->VR_RELOAD_CLASS_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// r.carry_player == world && self.ammo_shells == 11 && (r.flags & FL_FORCEGRABBABLE) && r.solid != SOLID_NOT,
		t1 = E(r)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = self->ammo_shells == 11.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = (float)((int)E(r)->flags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = (t0 && t1) && E(r)->solid != G->cVR_OffHand;
	// sprintf("dropped: lying about (force grabbable), %g shells (want 11: it is out of the pouch)", self.ammo_shells));
	QBUILTIN(qb::sprintf, QSTR(54900, "dropped: lying about (force grabbable), %g shells (want 11: ..."), self->ammo_shells);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VR_Reload_Check(VR_Forcegrab_IsEligible(r), "the force grab finds it eligible");
	qc::VR_Reload_Check(qc::VR_Forcegrab_IsEligible(r), QSTR(54901, "the force grab finds it eligible"));
	// VR_Carry_Start(self, cVR_MainHand, r);
	qc::VR_Carry_Start(G->self.ofs (), G->TRUE_, r);
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == r, "taken again by hand");
	qc::VR_Reload_Check(float(qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r), QSTR(54902, "taken again by hand"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VR_Reload_Check(self.ammo_shells == 12, sprintf("and put back: %g shells (want 12)", self.ammo_shells));
	t0 = self->ammo_shells == 12.0f;
	QBUILTIN(qb::sprintf, QSTR(54903, "and put back: %g shells (want 12)"), self->ammo_shells);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_reload_shell_pairs", "1");
	QBUILTIN(qb::cvar_set, QSTR(52980, "vr_reload_shell_pairs"), QSTR(54853, "1"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 7);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 7.0f);
	// r = VR_Reload_TestTake(11, 1, "one place left in the tube: a single shell, not a pair");
	r = qc::VR_Reload_TestTake(11.0f, 1.0f, QSTR(54904, "one place left in the tube: a single shell, not a pair"));
	// VR_Reload_Check(r.model == VR_RELOAD_SHELL, "the single shell's model");
	qc::VR_Reload_Check(float(QCPP_SEQ(E(r)->model, G->VR_RELOAD_SHELL_)), QSTR(54905, "the single shell's model"));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8,
	t0 = qc::VR_Reload_Load(G->TRUE_, r);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	// sprintf("the single shell into the gun with one place: magazine %g (want 8)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54906, "the single shell into the gun with one place: magazine %g (w..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// self.ammo_shells = 12;
	self.set (&qfields::ammo_shells, 12.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 6);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 6.0f);
	// r = VR_Reload_TestTake(10, 2, "take a taped pair");
	r = qc::VR_Reload_TestTake(10.0f, 2.0f, QSTR(54907, "take a taped pair"));
	// VR_Reload_Check(r.model == VR_RELOAD_PAIR, "the pair's model");
	qc::VR_Reload_Check(float(QCPP_SEQ(E(r)->model, G->VR_RELOAD_PAIR_)), QSTR(54908, "the pair's model"));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8 &&
	t0 = qc::VR_Reload_Load(G->TRUE_, r);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == world,
		I(OFS_RETURN) = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		t1 = I(OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	// sprintf("a pair into a gun with two places: magazine %g (want 8), the hand empty", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54909, "a pair into a gun with two places: magazine %g (want 8), the..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// r = VR_Reload_TestTake(8, 2, "a pair with two places");
	r = qc::VR_Reload_TestTake(8.0f, 2.0f, QSTR(54910, "a pair with two places"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 7);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 7.0f);
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8 &&
	t0 = !qc::VR_Reload_Load(G->TRUE_, r);
	if (QI(t0))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// r.vr_ammo_count == 1 && r.model == VR_RELOAD_SHELL,
		t1 = E(r)->vr_ammo_count == 1.0f;
	}
	t0 = (t0 && t1) && QCPP_SEQ(E(r)->model, G->VR_RELOAD_SHELL_);
	// VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54911, "a pair into a gun with one place: magazine %g (want 8), one ..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VR_Reload_Check(self.ammo_shells == 9, sprintf("the pair's other shell put back: %g shells (want 9)", self.ammo_shells));
	t0 = self->ammo_shells == 9.0f;
	QBUILTIN(qb::sprintf, QSTR(54912, "the pair's other shell put back: %g shells (want 9)"), self->ammo_shells);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// self.ammo_shells = 11;
	self.set (&qfields::ammo_shells, 11.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// r = VR_Reload_TestTake(9, 2, "another pair");
	r = qc::VR_Reload_TestTake(9.0f, 2.0f, QSTR(54913, "another pair"));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2,
	t0 = qc::VR_Reload_Load(G->TRUE_, r);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	}
	t0 = t0 && t1;
	// sprintf("both into the gun: magazine %g (want 2)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54914, "both into the gun: magazine %g (want 2)"), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// self.ammo_shells = 1;
	self.set (&qfields::ammo_shells, 1.0f);
	// r = VR_Reload_TestTake(0, 1, "one shell left: a single one, not a pair");
	r = qc::VR_Reload_TestTake(0.0f, 1.0f, QSTR(54915, "one shell left: a single one, not a pair"));
	// VR_Reload_Load(cVR_MainHand, r);
	qc::VR_Reload_Load(G->TRUE_, r);
	// cvar_set("vr_reload_shell_pairs", "0");
	QBUILTIN(qb::cvar_set, QSTR(52980, "vr_reload_shell_pairs"), QSTR(53525, "0"));
	// VR_Reload_TestTake(0, 0, "the empty pouch gives nothing");
	qc::VR_Reload_TestTake(0.0f, 0.0f, QSTR(54916, "the empty pouch gives nothing"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 5.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// r = VR_Reload_TestTake(9, 1, "the super shotgun: shells all the same");
	r = qc::VR_Reload_TestTake(9.0f, 1.0f, QSTR(54917, "the super shotgun: shells all the same"));
	// VR_Reload_Check(!VR_Reload_HeldFrame(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 0,
	t0 = !qc::VR_Reload_HeldFrame(G->TRUE_, r);
	if (QI(t0))
	{
		t1 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	}
	// "the super shotgun doesn't take them by hand");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54918, "the super shotgun doesn't take them by hand"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// self.ammo_nails = 30;
	self.set (&qfields::ammo_nails, 30.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// VR_Reload_Check(self.vr_pouch_kind == 2 && self.vr_pouch_count == 30,
	t0 = self->vr_pouch_kind == 2.0f;
	if (QI(t0))
	{
		t1 = self->vr_pouch_count == 30.0f;
	}
	t0 = t0 && t1;
	// self.vr_pouch_count));
	QBUILTIN(qb::sprintf, QSTR(54919, "the pouch shows nailgun magazines (kind %g, want 2), 30 nail..."), self->vr_pouch_kind, self->vr_pouch_count);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// r = VR_Reload_TestTakeMag(6, 24, "empty hands: the last kind, a nailgun magazine");
	r = qc::VR_Reload_TestTakeMag(6.0f, 24.0f, QSTR(54920, "empty hands: the last kind, a nailgun magazine"));
	// VR_Reload_Check(r.vr_ammo_wid == WID_NAILGUN, "a nailgun's magazine");
	qc::VR_Reload_Check(float(E(r)->vr_ammo_wid == 6.0f), QSTR(54921, "a nailgun's magazine"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_AXE, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 2.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// r = VR_Reload_TestTakeMag(6, 24, "an axe in the other hand: the last kind still");
	r = qc::VR_Reload_TestTakeMag(6.0f, 24.0f, QSTR(54922, "an axe in the other hand: the last kind still"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// VR_Reload_Check(self.vr_pouch_kind == 1 && self.vr_pouch_count == 10, sprintf("back to shells: kind %g, %g shells",
	t0 = self->vr_pouch_kind == 1.0f;
	if (QI(t0))
	{
		t1 = self->vr_pouch_count == 10.0f;
	}
	t0 = t0 && t1;
	// self.vr_pouch_kind, self.vr_pouch_count));
	QBUILTIN(qb::sprintf, QSTR(54923, "back to shells: kind %g, %g shells"), self->vr_pouch_kind, self->vr_pouch_count);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// r = VR_Reload_TestTake(9, 1, "empty hands after the super shotgun: a shell");
	r = qc::VR_Reload_TestTake(9.0f, 1.0f, QSTR(54924, "empty hands after the super shotgun: a shell"));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_Reload_MagSelfTest();
	qc::VR_Reload_MagSelfTest();
	// VR_Reload_SsgSelfTest();
	qc::VR_Reload_SsgSelfTest();
	// cvar_set("vr_reload_ssg_break", "0");
	QBUILTIN(qb::cvar_set, QSTR(52982, "vr_reload_ssg_break"), QSTR(53525, "0"));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// cvar_set("vr_reload_mode", "2");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54925, "2"));
	// VR_Reload_Check(!VR_Reload_ManualFor(WID_SHOTGUN) && VR_Reload_AmmoFor(self, cVR_OffHand) < 0,
	t0 = !qc::VR_Reload_ManualFor(4.0f);
	if (QI(t0))
	{
		t1 = qc::VR_Reload_AmmoFor(G->self.ofs (), G->cVR_OffHand) < 0.0f;
	}
	// "hip holsters: the shotgun doesn't load by hand");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54926, "hip holsters: the shotgun doesn't load by hand"));
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SHOTGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 8 && self.ammo_shells == 2,
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 8.0f;
	if (QI(t0))
	{
		t1 = self->ammo_shells == 2.0f;
	}
	t0 = t0 && t1;
	// VRGetEntWeaponClip(self, cVR_OffHand), self.ammo_shells));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54927, "hip holsters: the holster reload fills it (magazine %g, %g s..."), F(OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_reload_mode", "3");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54890, "3"));
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SHOTGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 0 && self.ammo_shells == 10,
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	if (QI(t0))
	{
		t1 = self->ammo_shells == 10.0f;
	}
	// "immersive: no holster or button reload for the shotgun");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54928, "immersive: no holster or button reload for the shotgun"));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 5.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 2, sprintf("immersive: the super shotgun reloads as "
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 2.0f;
	// "before (magazine %g, want 2)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54929, "immersive: the super shotgun reloads as before (magazine %g,..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 0 && self.ammo_nails == 50,
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	if (QI(t0))
	{
		t1 = self->ammo_nails == 50.0f;
	}
	// "immersive: no holster or button reload for the nailgun (magazines)");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54930, "immersive: no holster or button reload for the nailgun (maga..."));
	// cvar_set("vr_reload_mode", "2");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54925, "2"));
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 24 && !VR_Reload_MagIn(self, cVR_OffHand),
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 24.0f;
	if (QI(t0))
	{
		t1 = !qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand);
	}
	t0 = t0 && t1;
	// VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54931, "hip holsters: the nailgun reloads at a holster as before (ma..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_reload_mode", "0");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(53525, "0"));
	// VR_Reload_Check(!VRIsWeaponReloadingEnabledFor(self, cVR_OffHand) && !VR_Reload_Immersive(), "off: no magazines");
	t0 = !qc::VRIsWeaponReloadingEnabledFor(G->self.ofs (), G->cVR_OffHand);
	if (QI(t0))
	{
		t1 = !qc::VR_Reload_Immersive();
	}
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54932, "off: no magazines"));
	// cvar_set("vr_reload_mode", "2");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54925, "2"));
	// cvar_set("vr_reload_mode_shot", "3");
	QBUILTIN(qb::cvar_set, QSTR(52942, "vr_reload_mode_shot"), QSTR(54890, "3"));
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_NAILGUN) && VR_Reload_Immersive(),
	t0 = qc::VR_Reload_ManualFor(4.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_Reload_ManualFor(6.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Reload_Immersive();
	}
	// "override: the shotgun (3) loads by hand, the nailgun follows the global (2)");
	qc::VR_Reload_Check(float(t0 && F(OFS_RETURN)), QSTR(54933, "override: the shotgun (3) loads by hand, the nailgun follows..."));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 24, sprintf("override: the nailgun reloads at the hip "
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 24.0f;
	// "(magazine %g, want 24)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54934, "override: the nailgun reloads at the hip (magazine %g, want ..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SHOTGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 0 && self.ammo_shells == 10,
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 0.0f;
	if (QI(t0))
	{
		t1 = self->ammo_shells == 10.0f;
	}
	// "override: no holster reload for the shotgun (by hand)");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54935, "override: no holster reload for the shotgun (by hand)"));
	// cvar_set("vr_reload_mode", "3");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(54890, "3"));
	// cvar_set("vr_reload_mode_shot", "-1");
	QBUILTIN(qb::cvar_set, QSTR(52942, "vr_reload_mode_shot"), QSTR(54936, "-1"));
	// cvar_set("vr_reload_mode_nail", "2");
	QBUILTIN(qb::cvar_set, QSTR(52937, "vr_reload_mode_nail"), QSTR(54925, "2"));
	// cvar_set("vr_reload_mode_sshot", "0");
	QBUILTIN(qb::cvar_set, QSTR(52944, "vr_reload_mode_sshot"), QSTR(53525, "0"));
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_NAILGUN) && !VRIsWeaponReloadingEnabledForWeapon(self, WID_SUPER_SHOTGUN),
	t0 = qc::VR_Reload_ManualFor(4.0f);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !qc::VR_Reload_ManualFor(6.0f);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::VRIsWeaponReloadingEnabledForWeapon(G->self.ofs (), 5.0f);
	}
	// "override: global 3, the shotgun follows it, the nailgun (2) at the hip, the super shotgun (0) off");
	qc::VR_Reload_Check(float(t0 && t1), QSTR(54937, "override: global 3, the shotgun follows it, the nailgun (2) ..."));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 24 && !VR_Reload_MagIn(self, cVR_OffHand),
	t0 = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand) == 24.0f && !qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand);
	// sprintf("override: the nailgun (2) reloads at the hip, no magazine (magazine %g)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
	QBUILTIN(qb::sprintf, QSTR(54938, "override: the nailgun (2) reloads at the hip, no magazine (m..."), F(OFS_RETURN));
	qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
	// cvar_set("vr_reload_mode_nail", "-1");
	QBUILTIN(qb::cvar_set, QSTR(52937, "vr_reload_mode_nail"), QSTR(54936, "-1"));
	// cvar_set("vr_reload_mode_sshot", "-1");
	QBUILTIN(qb::cvar_set, QSTR(52944, "vr_reload_mode_sshot"), QSTR(54936, "-1"));
	// cvar_set("vr_reload_mode", "0");
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), QSTR(53525, "0"));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
	// self.ammo_shells = 20;
	self.set (&qfields::ammo_shells, 20.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// cvar_set("vr_reload_mode", ftos(mode));
	QBUILTIN(qb::ftos, mode);
	QBUILTIN(qb::cvar_set, QSTR(52933, "vr_reload_mode"), F(OFS_RETURN));
	// cvar_set("vr_reload_shell_pairs", ftos(pairs));
	QBUILTIN(qb::ftos, pairs);
	QBUILTIN(qb::cvar_set, QSTR(52980, "vr_reload_shell_pairs"), F(OFS_RETURN));
	// cvar_set("vr_reload_ssg_break", ftos(ssgBreak));
	QBUILTIN(qb::ftos, ssgBreak);
	QBUILTIN(qb::cvar_set, QSTR(52982, "vr_reload_ssg_break"), F(OFS_RETURN));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_reload_test.qc:522
void VR_Reload_TestLoosePlace (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLoosePlace, 8);
	const Ent self = game::self ();
	float t6 = F(80287); // (read before written on a path: the VM's slot)
	float w, aid, wid, ternary, front, ternary_77505, n, ternary_77507, lies, t2;
	int r, t3;
	glm::vec3 axis, face, port, perp, ternary_77520, ang, at, ref, v0, v1;
	// float w = VRGetEntWeapon(self, cVR_OffHand);
	t2 = self->weapon2;
	w = (self->weapon * 0.0f) + t2;
	// float aid = VR_Reload_AmmoFor(self, cVR_OffHand);
	aid = qc::VR_Reload_AmmoFor(G->self.ofs (), G->cVR_OffHand);
	// if(aid < 0 || self.offloadportaxis == '0 0 0')
	t3 = QI(aid < 0.0f);
	if (!t3)
	{
		t6 = qveq(self->offloadportaxis, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	if (QF(t3) || t6)
	{
		// bprint("reload: the off hand holds no gun that loads by hand (or no load point from the engine)\n");
		QBUILTIN(qb::bprint, QSTR(54939, "reload: the off hand holds no gun that loads by hand (or no ..."));
		// return;
		return;
	}
	// float wid = VR_Reload_UsesMag(w) ? w : 0;
	t3 = QI(qc::VR_Reload_UsesMag(w) != 0.0f);
	if (t3)
	{
		ternary = w;
	}
	else
	{
		ternary = 0.0f;
	}
	wid = ternary;
	// float front = VR_Reload_IsFront(w) ? w : 0;
	t3 = QI(qc::VR_Reload_IsFront(w) != 0.0f);
	if (t3)
	{
		ternary_77505 = w;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	front = ternary_77505;
	// float n = w == WID_SUPER_SHOTGUN ? 2 : 1;
	if (w == 5.0f)
	{
		ternary_77507 = 2.0f;
	}
	else
	{
		ternary_77507 = 1.0f;
	}
	n = ternary_77507;
	// if(wid)
	if (wid != 0.0f)
	{
		// n = min(WeaponIdToBaseClipSize(w), VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(w);
		t3 = QI(F(OFS_RETURN));
		F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
		n = qbi::min_(QF(t3), F(OFS_RETURN));
	}
	// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, -n);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), aid, 0.0f - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// vector axis = self.offloadportaxis;
	axis = self->offloadportaxis;
	// vector face = self.offloadportface;
	face = self->offloadportface;
	// vector port = self.offloadportpos;
	port = self->offloadportpos;
	// vector perp = '0 0 0';
	perp = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(xHow == 1)
	if (xHow == 1.0f)
	{
		// perp = VR_Cross(axis, face);
		perp = qc::VR_Cross(axis, face);
		// if(vlen(perp) < 0.2)
		t3 = QI(qbi::vlen(perp) < 0.200000003f);
		if (t3)
		{
			// perp = VR_Cross(axis, '0 0 1');
			perp = qc::VR_Cross(axis, glm::vec3(0.0f, 0.0f, 1.0f));
		}
		// if(vlen(perp) < 0.2)
		t3 = QI(qbi::vlen(perp) < 0.200000003f);
		if (t3)
		{
			// perp = VR_Cross(axis, '1 0 0');
			perp = qc::VR_Cross(axis, glm::vec3(1.0f, 0.0f, 0.0f));
		}
		// axis = normalize(perp);
		axis = qbi::normalize(perp);
	}
	// if(xHow == 4)
	if (xHow == 4.0f)
	{
		// axis = axis * -1;
		axis = axis * -1.0f;
	}
	// if(xHow == 2)
	if (xHow == 2.0f)
	{
		// axis_z = 0;
		axis.z = 0.0f;
		// axis = wid ? '0 0 1' : normalize(axis);
		if (wid != 0.0f)
		{
			ternary_77520 = glm::vec3(0.0f, 0.0f, 1.0f);
		}
		else
		{
			ternary_77520 = qbi::normalize(axis);
		}
		axis = ternary_77520;
	}
	// vector ang = vectoangles(axis);
	ang = QBUILTINV(qb::vectoangles, axis);
	// if(wid)
	if (wid != 0.0f)
	{
		// ang_x = ang_x - 90; // (a magazine's feed end is its +z)
		ang.x = ang.x - 90.0f;
	}
	// vector at = port + face * 8;
	at = port + (face * 8.0f);
	// if(xHow == 1)
	switch (qcpp_case(xHow))
	{
	case 1:
		// at = port + face; // (right at the load point, still: only the way it lies keeps it out)
		at = port + face;
		// else if(xHow == 2)
		break;
	case 2:
		// traceline(port, port - '0 0 300', TRUE, self);
		QBUILTIN(qb::traceline, port, port - glm::vec3(0.0f, 0.0f, 300.0f), G->TRUE_, G->self);
		// at = trace_endpos + '0 0 4';
		at = G->trace_endpos + glm::vec3(0.0f, 0.0f, 4.0f);
		// else if(xHow == 3)
		break;
	case 3:
		// at = port + '0 0 8';
		at = port + glm::vec3(0.0f, 0.0f, 8.0f);
		break;
	}
	// if(xHow == 4)
	if (xHow == 4.0f)
	{
		// at = port + face * 8;
		at = port + (face * 8.0f);
	}
	// vr_reload_make_front = front;
	G->vr_reload_make_front = front;
	// entity r = VR_Reload_MakeRound(wid, aid, n, at, ang);
	r = qc::VR_Reload_MakeRound(wid, aid, n, at, ang);
	// if((wid && xHow != 2) || front)
	if ((wid && (xHow != 2.0f)) || front)
	{
		// setorigin(r, r.origin + (at - VR_Reload_RoundRef(r))); // (placed by its top, its butt)
		v0 = E(r)->origin;
		v1 = at - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v0 + v1);
	}
	// if(xHow == 0 || xHow == 4)
	if ((xHow == 0.0f) || (xHow == 4.0f))
	{
		// r.velocity = face * -200;
		Ent (r).set (&qfields::velocity, face * -200.0f);
	}
	// r.flags = r.flags - (r.flags & FL_ONGROUND);
	t3 = QI(E(r)->flags - (float)((int)E(r)->flags & (int)G->FL_ONGROUND_));
	Ent (r).set (&qfields::flags, QF(t3));
	// vector ref = VR_Reload_RoundRef(r);
	ref = qc::VR_Reload_RoundRef(r);
	// float lies = VR_Reload_RoundAxis(r) * self.offloadportaxis;
	QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
	lies = qdot(QV(OFS_RETURN), self->offloadportaxis);
	// VR_Reload_Desc(r), xHow, vlen(ref - port), lies));
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	t3 = QI(F(OFS_RETURN));
	F(OFS_RETURN) = qbi::vlen(ref - port);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54947, "reload: %s placed loose (way %g): %.1f units from the load p..."), t3, xHow, F(OFS_RETURN), lies));
	// };
}

// vr_reload_test.qc:608
void VR_Reload_TestLooseReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLooseReport, 2);
	const Ent self = game::self ();
	float t1, t2;
	int r, t0;
	glm::vec3 ref, ternary, v0;
	// entity r = VR_Reload_NextRound(world);
	r = qc::VR_Reload_NextRound(G->world.ofs ());
	// while(r)
	for (;;)
	{
		frame.loop (1);
		if (!r) break;
		// if(r.carry_player == world)
		if (E(r)->carry_player == G->world)
		{
			// vector ref = r.vr_ammo_wid ? VR_Reload_MagRef(r) : r.origin;
			if (E(r)->vr_ammo_wid != 0.0f)
			{
				v0 = qc::VR_Reload_MagRef(r);
				ternary = v0;
			}
			else
			{
				ternary = E(r)->origin;
			}
			ref = ternary;
			// "its axis, passing %g\n", VR_Reload_Desc(r), vlen(ref - self.offloadportpos),
			I(OFS_RETURN) = qc::VR_Reload_Desc(r);
			t0 = QI(F(OFS_RETURN));
			F(OFS_RETURN) = qbi::vlen(ref - self->offloadportpos);
			// (ref - self.offloadportpos) * self.offloadportface, VR_Reload_RoundAxis(r) * self.offloadportaxis,
			t1 = qdot(ref - self->offloadportpos, self->offloadportface);
			t2 = F(OFS_RETURN);
			QSETV(OFS_RETURN, qc::VR_Reload_RoundAxis(r));
			// r.vr_ammo_pass));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54948, "reload: loose %s %.1f units from the load point (%.1f out of..."), t0, t2, t1, qdot(QV(OFS_RETURN), self->offloadportaxis), E(r)->vr_ammo_pass));
		}
		// r = VR_Reload_NextRound(r);
		r = qc::VR_Reload_NextRound(r);
	}
	// }
	// self.offloadportaxis, self.offloadportface));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54949, "reload: the off hand's load point %v, its axis %v, its openi..."), self->offloadportpos, self->offloadportaxis, self->offloadportface));
	// };
}

// vr_reload_test.qc:634
int VR_Reload_TestLyingGun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLyingGun, 6);
	const Ent self = game::self ();
	float t1 = F(80287); // (read before written on a path: the VM's slot)
	float bestDist, ssgOpen, ternary, t0;
	int best, g_;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity g = find(world, classname, "thrown_weapon"); g; g = find(g, classname, "thrown_weapon"))
	g_ = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!g_) break;
		// float ssgOpen = g.weapon == WID_SUPER_SHOTGUN && (g.weaponflags & QVR_WPNFLAG_SSG_OPEN);
		t0 = E(g_)->weapon == 5.0f;
		if (QI(t0))
		{
			t1 = (float)((int)E(g_)->weaponflags & (int)G->FL_MONSTER_);
		}
		ssgOpen = t0 && t1;
		// if(VR_Reload_PropAmmoFor(g) >= 0 && loadportof(g, ssgOpen ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0) &&
		t0 = qc::VR_Reload_PropAmmoFor(g_) >= 0.0f;
		if (QI(t0))
		{
			t1 = ssgOpen != 0.0f;
			if (QI(t1))
			{
				t1 = qbi::cvar_hget(G->cvarh_vr_reload_ssg_open_angle);
				ternary = t1;
			}
			else
			{
				ternary = 0.0f;
			}
			QBUILTIN(qb::loadportof, g_, ternary);
		}
		t0 = t0 && F(OFS_RETURN);
		if (QI(t0))
		{
			// vlen(g.origin - self.origin) < bestDist)
			t1 = qbi::vlen(E(g_)->origin - self->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = g;
			best = g_;
			// bestDist = vlen(g.origin - self.origin);
			bestDist = qbi::vlen(E(g_)->origin - self->origin);
		}
		// }
		g_ = QBUILTINI(qb::find, g_, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return best;
	return best;
}

// vr_reload_test.qc:651
void VR_Reload_TestLying (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLying, 2);
	const Ent self = game::self ();
	float t9 = F(80293); // (read before written on a path: the VM's slot)
	float ow, w, aid, wid, ternary, n, ternary_77515, ternary_77525, ternary_77526, t2, t5;
	int g_, e, h, r, ternary_77528, ternary_77529, t6;
	glm::vec3 inMag, hang, axis, ang, at, v0, v1;
	// if(xStep == 20)
	if (xStep == 20.0f)
	{
		// float ow = VRGetEntWeapon(self, cVR_OffHand);
		t2 = self->weapon2;
		ow = (self->weapon * 0.0f) + t2;
		// DropWeaponInHand(self, cVR_OffHand, ow, VRGetEntWeaponFlags(self, cVR_OffHand));
		t5 = self->weaponflags2;
		qc::DropWeaponInHand(G->self.ofs (), G->cVR_OffHand, ow, (self->weaponflags * 0.0f) + t5);
		// bprint(sprintf("reload: the off hand's gun (%g) let go of\n", ow));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54950, "reload: the off hand's gun (%g) let go of\n"), ow));
		// return;
		return;
	}
	// entity g = VR_Reload_TestLyingGun();
	g_ = qc::VR_Reload_TestLyingGun();
	// if(!g)
	if (!g_)
	{
		// bprint("reload: no gun lying about that loads by hand\n");
		QBUILTIN(qb::bprint, QSTR(54951, "reload: no gun lying about that loads by hand\n"));
		// return;
		return;
	}
	// if(xStep == 27)
	if (xStep == 27.0f)
	{
		// vector inMag = g.loadportpos - g.loadportaxis * 1.8;
		inMag = E(g_)->loadportpos - (E(g_)->loadportaxis * 1.79999995f);
		// vlen(shapenearest(g, inMag, inMag) - inMag), !(g.weaponflags & QVR_WPNFLAG_NOMAG)));
		F(OFS_RETURN) = qbi::vlen(QBUILTINV(qb::shapenearest, g_, inMag, inMag) - inMag);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54952, "reload: the lying %s's body %g units from a point in its mag..."), E(g_)->netname.bits (), F(OFS_RETURN), float(!(float)((int)E(g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))));
		// return;
		return;
	}
	// if(xStep == 23)
	if (xStep == 23.0f)
	{
		// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// bprint(sprintf("reload: lying %s (%g): clip %g mag %g open %g, ", e.netname, e.weapon, e.weaponinst.wi_clip,
			// !(e.weaponflags & QVR_WPNFLAG_NOMAG), (e.weaponflags & QVR_WPNFLAG_SSG_OPEN) != 0));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54953, "reload: lying %s (%g): clip %g mag %g open %g, "), E(e)->netname.bits (), E(e)->weapon, E(E(e)->weaponinst)->wi_clip, float(!(float)((int)E(e)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)), float((float)((int)E(e)->weaponflags & (int)G->FL_MONSTER_) != 0.0f)));
			// bprint(sprintf("load point %v (way in %v, opening %v)\n", e.loadportpos, e.loadportaxis, e.loadportface));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54954, "load point %v (way in %v, opening %v)\n"), E(e)->loadportpos, E(e)->loadportaxis, E(e)->loadportface));
			// }
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// return;
		return;
	}
	// if(xStep == 22)
	if (xStep == 22.0f)
	{
		// entity h = VR_Carry_Held(self, cVR_MainHand);
		h = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
		// if(!h && VRIsHandEmpty(self, cVR_MainHand))
		t6 = QI(QCPP_ENOT(h));
		if (t6)
		{
			F(OFS_RETURN) = qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_);
		}
		if (QF(t6) && F(OFS_RETURN))
		{
			// VR_Reload_Take(cVR_MainHand); // (the pouch's last kind: run the step again to place it)
			qc::VR_Reload_Take(G->TRUE_);
			// bprint("reload: the main hand took a round from the pouch\n");
			QBUILTIN(qb::bprint, QSTR(54955, "reload: the main hand took a round from the pouch\n"));
			// return;
			return;
		}
		// if(!h || !VR_Reload_IsRound(h))
		t6 = QI(QCPP_ENOT(h));
		if (!t6)
		{
			t9 = !qc::VR_Reload_IsRound(h);
		}
		if (QF(t6) || t9)
		{
			// bprint("reload: the main hand holds no round\n");
			QBUILTIN(qb::bprint, QSTR(54956, "reload: the main hand holds no round\n"));
			// return;
			return;
		}
		// vector hang = vectoangles(g.loadportaxis);
		hang = QBUILTINV(qb::vectoangles, E(g_)->loadportaxis);
		// if(h.vr_ammo_wid)
		if (E(h)->vr_ammo_wid != 0.0f)
		{
			// hang_x = hang_x - 90; // (a magazine's feed end is its +z)
			hang.x = hang.x - 90.0f;
		}
		// h.angles = hang;
		Ent (h).set (&qfields::angles, hang);
		// setorigin(h, h.origin + (g.loadportpos - VR_Reload_RoundRef(h)));
		v0 = E(h)->origin;
		v1 = E(g_)->loadportpos;
		v1 = v1 - qc::VR_Reload_RoundRef(h);
		QBUILTIN(qb::setorigin, h, v0 + v1);
		// bprint(sprintf("reload: %s held at the lying %s's load point\n", VR_Reload_Desc(h), g.netname));
		I(OFS_RETURN) = qc::VR_Reload_Desc(h);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54957, "reload: %s held at the lying %s's load point\n"), F(OFS_RETURN), E(g_)->netname.bits ()));
		// VR_Reload_PropRound(g, h); // (this frame: the carry puts it back in the hand after)
		qc::VR_Reload_PropRound(g_, h);
		// return;
		return;
	}
	// float w = g.weapon;
	w = E(g_)->weapon;
	// float aid = VR_Reload_PropAmmoFor(g);
	aid = qc::VR_Reload_PropAmmoFor(g_);
	// float wid = VR_Reload_UsesMag(w) ? w : 0;
	t6 = QI(qc::VR_Reload_UsesMag(w) != 0.0f);
	if (t6)
	{
		ternary = w;
	}
	else
	{
		ternary = 0.0f;
	}
	wid = ternary;
	// float n = w == WID_SUPER_SHOTGUN ? 2 : 1;
	if (w == 5.0f)
	{
		ternary_77515 = 2.0f;
	}
	else
	{
		ternary_77515 = 1.0f;
	}
	n = ternary_77515;
	// if(wid)
	if (wid != 0.0f)
	{
		// n = min(WeaponIdToBaseClipSize(w), VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(w);
		t6 = QI(F(OFS_RETURN));
		F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self.ofs (), aid);
		n = qbi::min_(QF(t6), F(OFS_RETURN));
	}
	// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, -n);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), aid, 0.0f - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// vector axis = g.loadportaxis;
	axis = E(g_)->loadportaxis;
	// if(xStep == 24)
	if (xStep == 24.0f)
	{
		// axis = VR_Cross(axis, g.loadportface);
		axis = qc::VR_Cross(axis, E(g_)->loadportface);
		// if(vlen(axis) < 0.2)
		t6 = QI(qbi::vlen(axis) < 0.200000003f);
		if (t6)
		{
			// axis = VR_Cross(g.loadportaxis, '0 0 1');
			axis = qc::VR_Cross(E(g_)->loadportaxis, glm::vec3(0.0f, 0.0f, 1.0f));
		}
		// axis = normalize(axis);
		axis = qbi::normalize(axis);
	}
	// vector ang = vectoangles(axis);
	ang = QBUILTINV(qb::vectoangles, axis);
	// if(wid)
	if (wid != 0.0f)
	{
		// ang_x = ang_x - 90;
		ang.x = ang.x - 90.0f;
	}
	// vector at = g.loadportpos + g.loadportface * (xStep == 24 ? 1 : 8);
	v0 = E(g_)->loadportpos;
	v1 = E(g_)->loadportface;
	if (xStep == 24.0f)
	{
		ternary_77525 = 1.0f;
	}
	else
	{
		ternary_77525 = 8.0f;
	}
	at = v0 + (v1 * ternary_77525);
	// if(xStep == 26)
	if (xStep == 26.0f)
	{
		// at = g.loadportpos + '0 0 6';
		at = E(g_)->loadportpos + glm::vec3(0.0f, 0.0f, 6.0f);
	}
	// vr_reload_make_front = VR_Reload_IsFront(w) ? w : 0;
	t6 = QI(qc::VR_Reload_IsFront(w) != 0.0f);
	if (t6)
	{
		ternary_77526 = w;
	}
	else
	{
		ternary_77526 = 0.0f;
	}
	G->vr_reload_make_front = ternary_77526;
	// entity r = VR_Reload_MakeRound(wid, aid, n, at, ang);
	r = qc::VR_Reload_MakeRound(wid, aid, n, at, ang);
	// setorigin(r, r.origin + (at - VR_Reload_RoundRef(r)));
	v0 = E(r)->origin;
	v1 = at - qc::VR_Reload_RoundRef(r);
	QBUILTIN(qb::setorigin, r, v0 + v1);
	// if(xStep == 21)
	if (xStep == 21.0f)
	{
		// r.velocity = g.loadportface * -200;
		Ent (r).set (&qfields::velocity, E(g_)->loadportface * -200.0f);
	}
	// r.flags = r.flags - (r.flags & FL_ONGROUND);
	t6 = QI(E(r)->flags - (float)((int)E(r)->flags & (int)G->FL_ONGROUND_));
	Ent (r).set (&qfields::flags, QF(t6));
	// bprint(sprintf("reload: %s placed loose at the lying %s (%s)\n", VR_Reload_Desc(r), g.netname,
	I(OFS_RETURN) = qc::VR_Reload_Desc(r);
	// xStep == 21 ? "tossed in" : xStep == 26 ? "dropped from above" : "sideways"));
	t9 = F(OFS_RETURN);
	if (xStep == 21.0f)
	{
		ternary_77528 = QSTR(54962, "tossed in");
	}
	else
	{
		if (xStep == 26.0f)
		{
			ternary_77529 = QSTR(54963, "dropped from above");
		}
		else
		{
			ternary_77529 = QSTR(54964, "sideways");
		}
		ternary_77528 = ternary_77529;
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54961, "reload: %s placed loose at the lying %s (%s)\n"), t9, E(g_)->netname.bits (), ternary_77528));
	// };
}

// vr_reload_test.qc:755
glm::vec3 VR_Reload_TestBoxNearest (int e, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestBoxNearest, 9);
	float bestDist, i, t12;
	glm::vec3 lo, hi, best, p, q;
	// vector lo = e.origin + e.mins;
	lo = E(e)->origin + E(e)->mins;
	// vector hi = e.origin + e.maxs;
	hi = E(e)->origin + E(e)->maxs;
	// vector best = e.origin;
	best = E(e)->origin;
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(float i = 0; i <= 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i <= 8.0f)) break;
		// vector p = xA + (xB - xA) * (i / 8);
		p = xA + ((xB - xA) * (i / 8.0f));
		// vector q = p;
		q = p;
		// q_x = max(lo_x, min(hi_x, p_x));
		q.x = qbi::max_(lo.x, qbi::min_(hi.x, p.x));
		// q_y = max(lo_y, min(hi_y, p_y));
		q.y = qbi::max_(lo.y, qbi::min_(hi.y, p.y));
		// q_z = max(lo_z, min(hi_z, p_z));
		q.z = qbi::max_(lo.z, qbi::min_(hi.z, p.z));
		// if(vlen(q - p) < bestDist)
		t12 = qbi::vlen(q - p) < bestDist;
		if (QI(t12))
		{
			// bestDist = vlen(q - p);
			bestDist = qbi::vlen(q - p);
			// best = q;
			best = q;
		}
		// }
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload_test.qc:777
float VR_Reload_TestSegDist (glm::vec3 xA, glm::vec3 xB, glm::vec3 xP)
{
	const FnFrame frame (fnum::VR_Reload_TestSegDist, 9);
	float t, t0;
	// float t = max(0, min(1, ((xP - xA) * (xB - xA)) / max(0.001, (xB - xA) * (xB - xA))));
	t0 = qdot(xP - xA, xB - xA);
	t0 = t0 / qbi::max_(0.00100000005f, qdot(xB - xA, xB - xA));
	t = qbi::max_(0.0f, qbi::min_(1.0f, t0));
	// return vlen(xA + (xB - xA) * t - xP);
	return qbi::vlen((xA + ((xB - xA) * t)) - xP);
}

// vr_reload_test.qc:783
void VR_Reload_TestHeldShape ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestHeldShape, 3);
	const Ent self = game::self ();
	float magShape, magBox, barrelShape, barrelBox;
	int held;
	glm::vec3 m0, m1, b, m, p0, v0;
	bool t0;
	// entity held = VR_Carry_Held(self, cVR_MainHand);
	held = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// if(!held)
	if (!held)
	{
		// bprint("reload: the main hand holds no prop\n");
		QBUILTIN(qb::bprint, QSTR(54965, "reload: the main hand holds no prop\n"));
		// return;
		return;
	}
	// vector m0 = self.offloadportpos;
	m0 = self->offloadportpos;
	// vector m1 = m0;
	m1 = m0;
	// if(VR_Reload_HasMagBox(self, cVR_OffHand))
	t0 = qc::VR_Reload_HasMagBox(G->self.ofs (), G->cVR_OffHand) != 0.0f;
	if (t0)
	{
		// m0 = VR_Reload_MagBoxPos(self, cVR_OffHand) - VR_Reload_MagBoxUp(self, cVR_OffHand);
		QSETV(OFS_RETURN, qc::VR_Reload_MagBoxPos(G->self.ofs (), G->cVR_OffHand));
		v0 = QV(OFS_RETURN);
		m0 = v0 - qc::VR_Reload_MagBoxUp(G->self.ofs (), G->cVR_OffHand);
		// m1 = VR_Reload_MagBoxPos(self, cVR_OffHand) + VR_Reload_MagBoxUp(self, cVR_OffHand);
		QSETV(OFS_RETURN, qc::VR_Reload_MagBoxPos(G->self.ofs (), G->cVR_OffHand));
		v0 = QV(OFS_RETURN);
		m1 = v0 + qc::VR_Reload_MagBoxUp(G->self.ofs (), G->cVR_OffHand);
	}
	// float magShape = VR_Reload_MagDist(self, cVR_OffHand, shapenearest(held, m0, m1));
	QBUILTIN(qb::shapenearest, held, m0, m1);
	magShape = qc::VR_Reload_MagDist(G->self.ofs (), G->cVR_OffHand, QV(OFS_RETURN));
	// float magBox = VR_Reload_MagDist(self, cVR_OffHand, VR_Reload_TestBoxNearest(held, m0, m1));
	QSETV(OFS_RETURN, qc::VR_Reload_TestBoxNearest(held, m0, m1));
	magBox = qc::VR_Reload_MagDist(G->self.ofs (), G->cVR_OffHand, QV(OFS_RETURN));
	// vector b = self.offloadportpos;
	b = self->offloadportpos;
	// vector m = self.offmuzzlepos;
	m = self->offmuzzlepos;
	// vector p0 = b + (m - b) * 0.6;
	p0 = b + ((m - b) * 0.600000024f);
	// float barrelShape = VR_Reload_TestSegDist(p0, m, shapenearest(held, p0, m));
	QBUILTIN(qb::shapenearest, held, p0, m);
	barrelShape = qc::VR_Reload_TestSegDist(p0, m, QV(OFS_RETURN));
	// float barrelBox = VR_Reload_TestSegDist(p0, m, VR_Reload_TestBoxNearest(held, p0, m));
	QSETV(OFS_RETURN, qc::VR_Reload_TestBoxNearest(held, p0, m));
	barrelBox = qc::VR_Reload_TestSegDist(p0, m, QV(OFS_RETURN));
	// "%.2f\n", held.model, magShape, magBox, barrelShape, barrelBox));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54966, "reload: the held %s from the magazine: shape %.2f box %.2f; ..."), E(held)->model.bits (), magShape, magBox, barrelShape, barrelBox));
	// };
}

// vr_reload_test.qc:814
void VR_Reload_TestHeldAt (float xRight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestHeldAt, 3);
	const Ent self = game::self ();
	float t2 = F(80293); // (read before written on a path: the VM's slot)
	float ternary, gone, t0;
	int r, what, ternary_77510, ternary_77511;
	glm::vec3 axis, ang, v0, v1;
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// if(r == world || !VR_Reload_IsRound(r) || self.offloadportaxis == '0 0 0')
	t0 = r == G->world.ofs ();
	if (!QI(t0))
	{
		t2 = !qc::VR_Reload_IsRound(r);
	}
	if ((t0 || t2) || qveq(self->offloadportaxis, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// bprint("reload: the main hand holds no round (or the off hand no gun with a load point)\n");
		QBUILTIN(qb::bprint, QSTR(54967, "reload: the main hand holds no round (or the off hand no gun..."));
		// return;
		return;
	}
	// vector axis = self.offloadportaxis * (xRight ? 1 : -1);
	v0 = self->offloadportaxis;
	if (xRight != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	axis = v0 * ternary;
	// vector ang = vectoangles(axis);
	ang = QBUILTINV(qb::vectoangles, axis);
	// if(r.vr_ammo_wid || r.model == VR_RELOAD_MULTI)
	t0 = E(r)->vr_ammo_wid;
	t2 = t0 != 0.0f;
	if (!QI(t2))
	{
		t2 = QCPP_SEQ(E(r)->model, G->VR_RELOAD_MULTI_);
	}
	if (t0 || t2)
	{
		// ang_x = ang_x - 90; // (a magazine's feed end is its +z; the multi-grenade's nose, progs/mervup.mdl's top)
		ang.x = ang.x - 90.0f;
	}
	// r.angles = ang;
	Ent (r).set (&qfields::angles, ang);
	// setorigin(r, r.origin + (self.offloadportpos - VR_Reload_RoundRef(r)));
	v0 = E(r)->origin;
	v1 = self->offloadportpos;
	v1 = v1 - qc::VR_Reload_RoundRef(r);
	QBUILTIN(qb::setorigin, r, v0 + v1);
	// r.vr_ammo_full = FALSE;
	Ent (r).set (&qfields::vr_ammo_full, 0.0f);
	// string what = VR_Reload_Desc(r);
	what = qc::VR_Reload_Desc(r);
	// float gone = VR_Reload_HeldFrame(cVR_MainHand, r);
	gone = qc::VR_Reload_HeldFrame(G->TRUE_, r);
	// bprint(sprintf("reload: %s held at the load point %s: %s\n", what, xRight ? "the right way" : "the wrong way round",
	if (xRight != 0.0f)
	{
		ternary_77510 = QSTR(54969, "the right way");
	}
	else
	{
		ternary_77510 = QSTR(54970, "the wrong way round");
		// gone ? "loaded" : "not loaded"));
	}
	if (gone != 0.0f)
	{
		ternary_77511 = QSTR(54971, "loaded");
	}
	else
	{
		ternary_77511 = QSTR(54972, "not loaded");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(54968, "reload: %s held at the load point %s: %s\n"), what, ternary_77510, ternary_77511));
	// };
}

// vr_reload_test.qc:838
void VR_Reload_TestReinsert ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestReinsert, 2);
	const Ent self = game::self ();
	float old, oldTime, k, extra, ternary, ternary_77505, ternary_77506, reach, boundary, lenient, reach2, j, delay, ternary_77516, ago, ternary_77518, rearmed;
	int r, ternary_77520, t0;
	glm::vec3 desired, v0;
	// float old = cvar_hget(cvarh_vr_reload_reinsert_clearance);
	old = qbi::cvar_hget(G->cvarh_vr_reload_reinsert_clearance);
	// float oldTime = cvar_hget(cvarh_vr_reload_reinsert_time);
	oldTime = qbi::cvar_hget(G->cvarh_vr_reload_reinsert_time);
	// VR_Test_BeginFlags("reload reinsertion", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(54973, "reload reinsertion"), G->TRUE_);
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup();
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 6.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
	// self.ammo_nails = 100;
	self.set (&qfields::ammo_nails, 100.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame();
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take(G->TRUE_);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// if(r == world)
	if (r == G->world.ofs ())
	{
		// bprint("reload: FAIL reinsertion test needs immersive reloading\n");
		QBUILTIN(qb::bprint, QSTR(54974, "reload: FAIL reinsertion test needs immersive reloading\n"));
		// return;
		return;
	}
	// self.offloadportpos = self.origin + '0 0 80';
	self.set (&qfields::offloadportpos, self->origin + glm::vec3(0.0f, 0.0f, 80.0f));
	// for(float k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 4.0f)) break;
		// float extra = k == 0 ? -2 : k == 1 ? 0 : k == 2 ? 4 : 10;
		if (k == 0.0f)
		{
			ternary = -2.0f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77505 = 0.0f;
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77506 = 4.0f;
				}
				else
				{
					ternary_77506 = 10.0f;
				}
				ternary_77505 = ternary_77506;
			}
			ternary = ternary_77505;
		}
		extra = ternary;
		// cvar_set("vr_reload_reinsert_clearance", ftos(extra));
		QBUILTIN(qb::ftos, extra);
		QBUILTIN(qb::cvar_set, QSTR(52978, "vr_reload_reinsert_clearance"), F(OFS_RETURN));
		// float reach = VR_Reload_PortRadius(WID_NAILGUN) + VR_Reload_MagRadius(r.vr_ammo_wid);
		F(OFS_RETURN) = qc::VR_Reload_PortRadius(6.0f);
		t0 = QI(F(OFS_RETURN));
		reach = QF(t0) + qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid);
		// float boundary = reach + max(0, extra);
		boundary = reach + qbi::max_(0.0f, extra);
		// vector desired = self.offloadportpos + '1 0 0' * (boundary - 0.01);
		desired = self->offloadportpos + (glm::vec3(1.0f, 0.0f, 0.0f) * (boundary - 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E(r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v0);
		// r.vr_ammo_fresh = TRUE;
		Ent (r).set (&qfields::vr_ammo_fresh, G->TRUE_);
		// r.vr_ammo_fresh_at = time; // (just out: Reinsertion Delay not gone)
		Ent (r).set (&qfields::vr_ammo_fresh_at, G->time);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame(G->TRUE_, r);
		// VR_Reload_Check(r.vr_ammo_fresh, sprintf("clearance %g: held just inside stays fresh", extra));
		QBUILTIN(qb::sprintf, QSTR(54978, "clearance %g: held just inside stays fresh"), extra);
		qc::VR_Reload_Check(E(r)->vr_ammo_fresh, QI(F(OFS_RETURN)));
		// desired = self.offloadportpos + '1 0 0' * (boundary + 0.01);
		desired = self->offloadportpos + (glm::vec3(1.0f, 0.0f, 0.0f) * (boundary + 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E(r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v0);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame(G->TRUE_, r);
		// VR_Reload_Check(!r.vr_ammo_fresh, sprintf("clearance %g: held just outside rearms", extra));
		t0 = QI(!E(r)->vr_ammo_fresh);
		QBUILTIN(qb::sprintf, QSTR(54979, "clearance %g: held just outside rearms"), extra);
		qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
		// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
		t0 = QI(qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_reload_contact_leniency)));
		t0 = QI(QF(t0) * qc::VRMetersToUnits());
		lenient = QF(t0) / 100.0f;
		// boundary = reach + 2 * lenient + max(0, extra);
		t0 = QI(reach + (2.0f * lenient));
		boundary = QF(t0) + qbi::max_(0.0f, extra);
		// r.vr_ammo_fresh_from = self;
		Ent (r).set (&qfields::vr_ammo_fresh_from, G->self);
		// r.vr_ammo_fresh_at = time - max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)) - 1;
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_reload_eject_cooldown);
		F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
		Ent (r).set (&qfields::vr_ammo_fresh_at, (G->time - F(OFS_RETURN)) - 1.0f);
		// desired = self.offloadportpos + '1 0 0' * (boundary - 0.01);
		desired = self->offloadportpos + (glm::vec3(1.0f, 0.0f, 0.0f) * (boundary - 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E(r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v0);
		// VR_Reload_Check(!VR_Reload_FreshLeft(r), sprintf("clearance %g: loose inside stays fresh", extra));
		t0 = QI(!qc::VR_Reload_FreshLeft(r));
		QBUILTIN(qb::sprintf, QSTR(54980, "clearance %g: loose inside stays fresh"), extra);
		qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
		// desired = self.offloadportpos + '1 0 0' * (boundary + 0.01);
		desired = self->offloadportpos + (glm::vec3(1.0f, 0.0f, 0.0f) * (boundary + 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E(r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef(r);
		QBUILTIN(qb::setorigin, r, v0);
		// VR_Reload_Check(VR_Reload_FreshLeft(r), sprintf("clearance %g: loose outside rearms", extra));
		F(OFS_RETURN) = qc::VR_Reload_FreshLeft(r);
		t0 = QI(F(OFS_RETURN));
		QBUILTIN(qb::sprintf, QSTR(54981, "clearance %g: loose outside rearms"), extra);
		qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
		// }
		k = k + 1.0f;
	}
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 7.0f);
	// VRGiveEntWeapon(self, cVR_MainHand, WID_SUPER_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon(G->self.ofs (), G->TRUE_, 7.0f, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, 0.0f);
	// self.loadportpos = self.offloadportpos + '120 0 0';
	self.set (&qfields::loadportpos, self->offloadportpos + glm::vec3(120.0f, 0.0f, 0.0f));
	// setorigin(r, r.origin + self.loadportpos - VR_Reload_RoundRef(r));
	v0 = E(r)->origin + self->loadportpos;
	v0 = v0 - qc::VR_Reload_RoundRef(r);
	QBUILTIN(qb::setorigin, r, v0);
	// VR_Reload_Check(!VR_Reload_FreshLeft(r), "loose: clearing one gun cannot rearm inside the other gun");
	qc::VR_Reload_Check(float(!qc::VR_Reload_FreshLeft(r)), QSTR(54985, "loose: clearing one gun cannot rearm inside the other gun"));
	// setorigin(r, r.origin + '0 0 120');
	QBUILTIN(qb::setorigin, r, E(r)->origin + glm::vec3(0.0f, 0.0f, 120.0f));
	// r.vr_ammo_fresh_at = time + 1;
	Ent (r).set (&qfields::vr_ammo_fresh_at, G->time + 1.0f);
	// VR_Reload_Check(!VR_Reload_FreshLeft(r), "loose: spatial clearance does not bypass eject cooldown");
	qc::VR_Reload_Check(float(!qc::VR_Reload_FreshLeft(r)), QSTR(54989, "loose: spatial clearance does not bypass eject cooldown"));
	// cvar_set("vr_reload_reinsert_clearance", "4");
	QBUILTIN(qb::cvar_set, QSTR(52978, "vr_reload_reinsert_clearance"), QSTR(54990, "4"));
	// float reach2 = VR_Reload_PortRadius(WID_NAILGUN) + VR_Reload_MagRadius(r.vr_ammo_wid);
	F(OFS_RETURN) = qc::VR_Reload_PortRadius(6.0f);
	t0 = QI(F(OFS_RETURN));
	reach2 = QF(t0) + qc::VR_Reload_MagRadius(E(r)->vr_ammo_wid);
	// setorigin(r, r.origin + self.offloadportpos + '1 0 0' * (reach2 + 2) - VR_Reload_RoundRef(r));
	v0 = E(r)->origin + self->offloadportpos;
	v0 = v0 + (glm::vec3(1.0f, 0.0f, 0.0f) * (reach2 + 2.0f));
	v0 = v0 - qc::VR_Reload_RoundRef(r);
	QBUILTIN(qb::setorigin, r, v0);
	// for(float j = 0; j < 3; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < 3.0f)) break;
		// float delay = j == 2 ? 0 : 0.25;
		if (j == 2.0f)
		{
			ternary_77516 = 0.0f;
		}
		else
		{
			ternary_77516 = 0.25f;
		}
		delay = ternary_77516;
		// float ago = j == 0 ? 0.2 : 0.3;
		if (j == 0.0f)
		{
			ternary_77518 = 0.200000003f;
		}
		else
		{
			ternary_77518 = 0.300000012f;
		}
		ago = ternary_77518;
		// cvar_set("vr_reload_reinsert_time", sprintf("%g", delay)); // (not ftos: one decimal, 0.25 -> 0.2)
		QBUILTIN(qb::sprintf, QSTR(54991, "%g"), delay);
		QBUILTIN(qb::cvar_set, QSTR(52979, "vr_reload_reinsert_time"), F(OFS_RETURN));
		// r.vr_ammo_fresh = TRUE;
		Ent (r).set (&qfields::vr_ammo_fresh, G->TRUE_);
		// r.vr_ammo_fresh_at = time - ago;
		Ent (r).set (&qfields::vr_ammo_fresh_at, G->time - ago);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame(G->TRUE_, r);
		// float rearmed = !r.vr_ammo_fresh;
		rearmed = !E(r)->vr_ammo_fresh;
		// VR_Reload_Check(rearmed == (j == 1), sprintf("delay %g, out %g s ago, kept close: %s", delay, ago,
		t0 = QI(rearmed == (j == 1.0f));
		// rearmed ? "may seat" : "stays fresh"));
		if (rearmed != 0.0f)
		{
			ternary_77520 = QSTR(54993, "may seat");
		}
		else
		{
			ternary_77520 = QSTR(54994, "stays fresh");
		}
		QBUILTIN(qb::sprintf, QSTR(54992, "delay %g, out %g s ago, kept close: %s"), delay, ago, ternary_77520);
		qc::VR_Reload_Check(QF(t0), QI(F(OFS_RETURN)));
		// }
		j = j + 1.0f;
	}
	// cvar_set("vr_reload_reinsert_time", sprintf("%g", oldTime));
	QBUILTIN(qb::sprintf, QSTR(54991, "%g"), oldTime);
	QBUILTIN(qb::cvar_set, QSTR(52979, "vr_reload_reinsert_time"), F(OFS_RETURN));
	// cvar_set("vr_reload_reinsert_clearance", ftos(old));
	QBUILTIN(qb::ftos, old);
	QBUILTIN(qb::cvar_set, QSTR(52978, "vr_reload_reinsert_clearance"), F(OFS_RETURN));
	// VR_Hand_Release(self, cVR_MainHand, "test");
	qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54850, "test"));
	// r.carry_player = world;
	Ent (r).set (&qfields::carry_player, G->world);
	// remove(r);
	QBUILTIN(qb::remove, r);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_reload_test.qc:923
void VR_Reload_TestMagNails ()
{
	QCPP_ENTERF(1509, 3);
	float t1 = F(80293); // (read before written on a path: the VM's slot)
	float i, w, ternary, ternary_77502, ternary_77503, full, k, n, ternary_77507, ternary_77508, want, ternary_77510, held, inHand, t0;
	int r;
	// VR_Test_BeginFlags("reload magnails", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(54995, "reload magnails"), G->TRUE_);
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup();
	// float i = 0;
	i = 0.0f;
	// while(i < 4)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < 4.0f)) break;
		// float w = i == 0 ? WID_NAILPISTOL : (i == 1 ? WID_NAILGUN : (i == 2 ? WID_SUPER_NAILGUN : WID_LIGHTNING));
		if (i == 0.0f)
		{
			ternary = 29.0f;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77502 = 6.0f;
			}
			else
			{
				if (i == 2.0f)
				{
					ternary_77503 = 7.0f;
				}
				else
				{
					ternary_77503 = 11.0f;
				}
				ternary_77502 = ternary_77503;
			}
			ternary = ternary_77502;
		}
		w = ternary;
		// VR_WeaponUtil_EntAddWeapon(self, w);
		qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), w);
		// float full = WeaponIdToBaseClipSize(w);
		full = qc::WeaponIdToBaseClipSize(w);
		// float k = 0;
		k = 0.0f;
		// while(k < 3)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(k < 3.0f)) break;
			// float n = k == 0 ? 0 : (k == 1 ? 1 : full);
			if (k == 0.0f)
			{
				ternary_77507 = 0.0f;
			}
			else
			{
				if (k == 1.0f)
				{
					ternary_77508 = 1.0f;
				}
				else
				{
					ternary_77508 = full;
				}
				ternary_77507 = ternary_77508;
			}
			n = ternary_77507;
			// float want = w == WID_LIGHTNING ? 0 : 2 - k;
			if (w == 11.0f)
			{
				ternary_77510 = 0.0f;
			}
			else
			{
				ternary_77510 = 2.0f - k;
			}
			want = ternary_77510;
			// VRGiveEntWeapon(self, cVR_OffHand, w, 0, n);
			qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, w, 0.0f, n);
			// entity r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', cVR_MainHand, "test nails");
			r = qc::VR_Reload_Eject(G->self.ofs (), G->cVR_OffHand, glm::vec3(0.0f, 0.0f, 0.0f), G->TRUE_, QSTR(54996, "test nails"));
			// float held = VR_Carry_Held(self, cVR_MainHand) == r;
			held = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == r;
			// float inHand = r.frame;
			inHand = E(r)->frame;
			// VR_Carry_Release(cVR_MainHand, r); // (as letting go anywhere: step 3)
			qc::VR_Carry_Release(G->TRUE_, r);
			// VR_Reload_Check(held && inHand == want && r.frame == want && r.vr_ammo_count == n,
			t0 = held && (inHand == want);
			if (QI(t0))
			{
				t1 = E(r)->frame == want;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(r)->vr_ammo_count == n;
			}
			t0 = t0 && t1;
			// sprintf("%s's magazine of %g: in the hand frame %g, let go of %g (want %g)", WeaponIdToWeaponName(w), n, inHand,
			I(OFS_RETURN) = qc::WeaponIdToWeaponName(w);
			// r.frame, want));
			QBUILTIN(qb::sprintf, QSTR(54997, "%s's magazine of %g: in the hand frame %g, let go of %g (wan..."), F(OFS_RETURN), n, inHand, E(r)->frame, want);
			qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
			// remove(r);
			QBUILTIN(qb::remove, r);
			// VRGiveEntWeapon(self, cVR_OffHand, w, 0, n);
			qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, w, 0.0f, n);
			// r = VR_Reload_Eject(self, cVR_OffHand, '0 0 -40', -1, "test nails");
			r = qc::VR_Reload_Eject(G->self.ofs (), G->cVR_OffHand, glm::vec3(0.0f, 0.0f, -40.0f), -1.0f, QSTR(54996, "test nails"));
			// VR_Reload_Check(r.frame == want, sprintf("%s's magazine of %g ejected loose: frame %g (want %g)",
			t0 = E(r)->frame == want;
			// WeaponIdToWeaponName(w), n, r.frame, want));
			I(OFS_RETURN) = qc::WeaponIdToWeaponName(w);
			QBUILTIN(qb::sprintf, QSTR(55001, "%s's magazine of %g ejected loose: frame %g (want %g)"), F(OFS_RETURN), n, E(r)->frame, want);
			qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
			// remove(r);
			QBUILTIN(qb::remove, r);
			// k++;
			k = k + 1.0f;
		}
		// }
		// i++;
		i = i + 1.0f;
	}
	// }
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup();
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
	QCPP_LEAVE(); return;
}

// vr_reload_test.qc:962
void VR_Reload_MagNailsLayAt (glm::vec3 xAt, float xYaw)
{
	QCPP_ENTERF(1510, 2);
	float i, w, ternary, ternary_77512, k, n, ternary_77515, t0;
	int r;
	glm::vec3 fwd, right, v0;
	// makevectors(xYaw * '0 1 0');
	QBUILTIN(qb::makevectors, xYaw * glm::vec3(0.0f, 1.0f, 0.0f));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// float i = 0;
	i = 0.0f;
	// while(i < 3)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < 3.0f)) break;
		// float w = i == 0 ? WID_NAILPISTOL : (i == 1 ? WID_NAILGUN : WID_SUPER_NAILGUN);
		if (i == 0.0f)
		{
			ternary = 29.0f;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77512 = 6.0f;
			}
			else
			{
				ternary_77512 = 7.0f;
			}
			ternary = ternary_77512;
		}
		w = ternary;
		// float k = 0;
		k = 0.0f;
		// while(k < 3)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(k < 3.0f)) break;
			// float n = k == 0 ? WeaponIdToBaseClipSize(w) : 1 - (k - 1);
			if (k == 0.0f)
			{
				t0 = qc::WeaponIdToBaseClipSize(w);
				ternary_77515 = t0;
			}
			else
			{
				ternary_77515 = 1.0f - (k - 1.0f);
			}
			n = ternary_77515;
			// entity r = VR_Reload_MakeRound(w, AID_NAILS, n, xAt + right * (i - 1) * 10 + fwd * k * 8, xYaw * '0 1 0');
			v0 = (xAt + ((right * (i - 1.0f)) * 10.0f)) + ((fwd * k) * 8.0f);
			r = qc::VR_Reload_MakeRound(w, G->VR_ATT_DAGGER_, n, v0, xYaw * glm::vec3(0.0f, 1.0f, 0.0f));
			// bprint(sprintf("reload: laid out a %s magazine of %g (frame %g)\n", WeaponIdToWeaponName(w), n, r.frame));
			I(OFS_RETURN) = qc::WeaponIdToWeaponName(w);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(55002, "reload: laid out a %s magazine of %g (frame %g)\n"), F(OFS_RETURN), n, E(r)->frame));
			// k++;
			k = k + 1.0f;
		}
		// }
		// i++;
		i = i + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_reload_test.qc:984
void VR_Reload_TestMagNailsLayout ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestMagNailsLayout, 3);
	const Ent self = game::self ();
	// makevectors(self.v_angle_y * '0 1 0');
	QBUILTIN(qb::makevectors, self->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
	// VR_Reload_MagNailsLayAt(self.origin + v_forward * 36 + '0 0 -12', self.v_angle_y);
	qc::VR_Reload_MagNailsLayAt((self->origin + (G->v_forward * 36.0f)) + glm::vec3(0.0f, 0.0f, -12.0f), self->v_angle.y);
	// };
}

// vr_reload_test.qc:993
void VR_Reload_MagNailsLayout ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagNailsLayout, 4);
	const Ent self = game::self ();
	float ternary;
	int p;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// VR_Reload_MagNailsLayAt(self.origin + '0 0 12', p ? p.v_angle_y : self.angles_y);
	v0 = self->origin + glm::vec3(0.0f, 0.0f, 12.0f);
	if (p)
	{
		ternary = E(p)->v_angle.y;
	}
	else
	{
		ternary = self->angles.y;
	}
	qc::VR_Reload_MagNailsLayAt(v0, ternary);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_reload_test.qc:1005
void VR_Reload_TestMagNailsLying ()
{
	QCPP_ENTERF(1513, 6);
	float n, wrong, want, ternary;
	int r;
	// float n = 0;
	n = 0.0f;
	// float wrong = 0;
	wrong = 0.0f;
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	r = QBUILTINI(qb::find, G->world, fld::classname, G->VR_RELOAD_MAGCLASS_);
	// while(r)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!r) break;
		// n++;
		n = n + 1.0f;
		// float want = VR_Reload_MagNailFrame(r.vr_ammo_wid, r.vr_ammo_count);
		want = qc::VR_Reload_MagNailFrame(E(r)->vr_ammo_wid, E(r)->vr_ammo_count);
		// wrong = wrong + (r.frame != want ? 1 : 0);
		if (E(r)->frame != want)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		wrong = wrong + ternary;
		// bprint(sprintf("reload: lying %s, %g rounds, frame %g (want %g)\n", r.model, r.vr_ammo_count, r.frame, want));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(55006, "reload: lying %s, %g rounds, frame %g (want %g)\n"), E(r)->model.bits (), E(r)->vr_ammo_count, E(r)->frame, want));
		// r = find(r, classname, VR_RELOAD_MAGCLASS);
		r = QBUILTINI(qb::find, r, fld::classname, G->VR_RELOAD_MAGCLASS_);
	}
	// }
	// bprint(sprintf("reload magnails lying: %g magazines, %g wrong\n", n, wrong));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(55007, "reload magnails lying: %g magazines, %g wrong\n"), n, wrong));
	// };
	QCPP_LEAVE(); return;
}

// vr_reload_test.qc:1026
void VR_Reload_TestMagForceGrab ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestMagForceGrab, 3);
	const Ent self = game::self ();
	float t1 = F(80293); // (read before written on a path: the VM's slot)
	float eligible, want, t0;
	int r, picked;
	glm::vec3 spot, was, v7;
	// VR_Test_BeginFlags("reload magforcegrab", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(55008, "reload magforcegrab"), G->TRUE_);
	// makeforward(VRGetHandRot(cVR_MainHand));
	QBUILTIN(qb::makeforward, (self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector spot = VRGetHandPos(cVR_MainHand) + v_forward * 48;
	v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	spot = v7 + (G->v_forward * 48.0f);
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	r = QBUILTINI(qb::find, G->world, fld::classname, G->VR_RELOAD_MAGCLASS_);
	// while(r)
	for (;;)
	{
		frame.loop (1);
		if (!r) break;
		// float eligible = VR_Forcegrab_IsEligible(r);
		eligible = qc::VR_Forcegrab_IsEligible(r);
		// vector was = r.origin;
		was = E(r)->origin;
		// setorigin(r, spot);
		QBUILTIN(qb::setorigin, r, spot);
		// entity picked = VR_Forcegrab_FindTarget(cVR_MainHand);
		picked = qc::VR_Forcegrab_FindTarget(G->TRUE_);
		// setorigin(r, was);
		QBUILTIN(qb::setorigin, r, was);
		// float want = r.vr_ammo_count > 0;
		want = E(r)->vr_ammo_count > 0.0f;
		// VR_Reload_Check(eligible == want && (picked == r) == want, sprintf("%s magazine of %g lying: force grab %g, "
		t0 = eligible == want && (picked == r) == want;
		// "picked when aimed at %g (want %g)", WeaponIdToWeaponName(r.vr_ammo_wid), r.vr_ammo_count, eligible,
		I(OFS_RETURN) = qc::WeaponIdToWeaponName(E(r)->vr_ammo_wid);
		// picked == r, want));
		t1 = picked == r;
		QBUILTIN(qb::sprintf, QSTR(55009, "%s magazine of %g lying: force grab %g, picked when aimed at..."), F(OFS_RETURN), E(r)->vr_ammo_count, eligible, t1, want);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// r = find(r, classname, VR_RELOAD_MAGCLASS);
		r = QBUILTINI(qb::find, r, fld::classname, G->VR_RELOAD_MAGCLASS_);
	}
	// }
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_reload_test.qc:1068
void VR_Reload_TestPouchCatchWatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatchWatch, 3);
	float t1 = F(80293); // (read before written on a path: the VM's slot)
	float c, gone, past, late, now, t0, t2;
	int p, w, r, os;
	// entity p = self.owner;
	p = E(G->self)->owner.ofs ();
	// if(vr_rt_pc_settle > 0)
	if (G->vr_rt_pc_settle > 0.0f)
	{
		// vr_rt_pc_settle--;
		G->vr_rt_pc_settle = G->vr_rt_pc_settle + -1.0f;
		// if(vr_rt_pc_settle == 0)
		if (G->vr_rt_pc_settle == 0.0f)
		{
			// entity w = self;
			w = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// VR_Reload_TestPouchCatchEject();
			qc::VR_Reload_TestPouchCatchEject();
			// self = w;
			G->self = Ent (w);
		}
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// entity r = vr_rt_pc_mag;
	r = G->vr_rt_pc_mag.ofs ();
	// float c = vr_rt_pc_case;
	c = G->vr_rt_pc_case;
	// float gone = !r.modelindex; // (removed)
	gone = !E(r)->modelindex;
	// float past = !gone && (r.origin_z < p.ammopouchpos_z - 12 || (r.flags & FL_ONGROUND));
	t0 = !gone;
	if (QI(t0))
	{
		t2 = E(p)->ammopouchpos.z - 12.0f;
		t1 = E(r)->origin.z < t2 || (float)((int)E(r)->flags & (int)G->FL_ONGROUND_);
	}
	past = t0 && t1;
	// float late = time > vr_rt_pc_at + 3;
	late = G->time > (G->vr_rt_pc_at + 3.0f);
	// if(c == 5)
	if (c == 5.0f)
	{
		// past = FALSE;
		past = G->cVR_OffHand;
		// late = time > vr_rt_pc_at + 0.2; // (held: a counted moment for the frames to see the hand has it)
		late = G->time > (G->vr_rt_pc_at + 0.200000003f);
	}
	// if(!gone)
	if (!QI(gone))
	{
		// vr_rt_pc_near = min(vr_rt_pc_near, VR_Reload_PouchDist(p, r.origin));
		F(OFS_RETURN) = qc::VR_Reload_PouchDist(p, E(r)->origin);
		G->vr_rt_pc_near = qbi::min_(G->vr_rt_pc_near, F(OFS_RETURN));
		// vr_rt_pc_vz = min(vr_rt_pc_vz, r.velocity_z);
		G->vr_rt_pc_vz = qbi::min_(G->vr_rt_pc_vz, E(r)->velocity.z);
	}
	// if(!gone && !past && !late)
	t0 = (!gone) && (!past);
	t1 = !late;
	if (t0 && t1)
	{
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float now = p.ammo_nails;
	now = E(p)->ammo_nails;
	// if(c == 0)
	switch (qcpp_case(c))
	{
	case 0:
		// VR_Reload_Check(gone && now == vr_rt_pc_before + 24, sprintf("with rounds: into the pouch (gone %g), reserve %g -> %g; "
		t0 = gone != 0.0f;
		if (QI(t0))
		{
			t0 = now == (G->vr_rt_pc_before + 24.0f);
		}
		t0 = gone && t0;
		// "out %.1f from it, came within %.1f, fell at %.0f", gone, vr_rt_pc_before, now, vr_rt_pc_from, vr_rt_pc_near, vr_rt_pc_vz));
		QBUILTIN(qb::sprintf, QSTR(55010, "with rounds: into the pouch (gone %g), reserve %g -> %g; out..."), gone, G->vr_rt_pc_before, now, G->vr_rt_pc_from, G->vr_rt_pc_near, G->vr_rt_pc_vz);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// else if(c == 1)
		break;
	case 1:
		// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("empty: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
		t0 = past && (now == G->vr_rt_pc_before);
		QBUILTIN(qb::sprintf, QSTR(55011, "empty: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// else if(c == 2)
		break;
	case 2:
		// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("option off: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
		t0 = past && (now == G->vr_rt_pc_before);
		QBUILTIN(qb::sprintf, QSTR(55012, "option off: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// cvar_set("vr_reload_pouch_catch", "1");
		QBUILTIN(qb::cvar_set, QSTR(52959, "vr_reload_pouch_catch"), QSTR(54853, "1"));
		// else if(c == 3)
		break;
	case 3:
		// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("reserve full: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
		t0 = past && (now == G->vr_rt_pc_before);
		QBUILTIN(qb::sprintf, QSTR(55013, "reserve full: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// else if(c == 4)
		break;
	case 4:
		// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("40 units aside: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
		t0 = past && (now == G->vr_rt_pc_before);
		QBUILTIN(qb::sprintf, QSTR(55014, "40 units aside: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// else
		// VR_Reload_Check(!gone && r.vr_ammo_ejected_by == world, sprintf("taken by a hand: no longer falling in (gone %g)", gone));
		break;
	default:
		t0 = !gone && E(r)->vr_ammo_ejected_by == G->world;
		QBUILTIN(qb::sprintf, QSTR(55015, "taken by a hand: no longer falling in (gone %g)"), gone);
		qc::VR_Reload_Check(t0, QI(F(OFS_RETURN)));
		// if(!gone && VR_Carry_Held(p, cVR_OffHand) == r)
		if (!gone && qc::VR_Carry_Held(p, G->cVR_OffHand) == r)
		{
			// VR_Hand_Release(p, cVR_OffHand, "test");
			qc::VR_Hand_Release(p, G->cVR_OffHand, QSTR(54850, "test"));
		}
		// if(!gone)
		break;
	}
	if (!QI(gone))
	{
		// VR_Carry_Forget(r);
		qc::VR_Carry_Forget(r);
		// remove(r);
		QBUILTIN(qb::remove, r);
	}
	// vr_rt_pc_case = c + 1;
	G->vr_rt_pc_case = c + 1.0f;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VR_Reload_TestPouchCatchNext();
	qc::VR_Reload_TestPouchCatchNext();
	// self = os;
	G->self = Ent (os);
	// if(vr_rt_pc_watch != world)
	if (G->vr_rt_pc_watch != G->world)
	{
		// vr_rt_pc_watch.nextthink = time;
		Ent (G->vr_rt_pc_watch).set (&qfields::nextthink, G->time);
	}
	// };
}

// vr_reload_test.qc:1152
void VR_Reload_TestPouchCatchNext ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatchNext, 3);
	const Ent self = game::self ();
	float c, ternary, ternary_77501, t3;
	glm::vec3 above, v0;
	// float c = vr_rt_pc_case;
	c = G->vr_rt_pc_case;
	// if(c > 5)
	if (c > 5.0f)
	{
		// remove(vr_rt_pc_watch);
		QBUILTIN(qb::remove, G->vr_rt_pc_watch);
		// vr_rt_pc_watch = world;
		G->vr_rt_pc_watch = G->world;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), 6.0f);
	// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILGUN, 0, c == 1 ? 0 : 24);
	if (c == 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 24.0f;
	}
	qc::VRGiveEntWeapon(G->self.ofs (), G->TRUE_, 6.0f, 0.0f, ternary);
	// self.ammo_nails = c == 3 ? VR_MaxAmmo(self, WeaponIdToAmmoId(WID_NAILGUN, 0)) : 50;
	if (c == 3.0f)
	{
		F(OFS_RETURN) = qc::WeaponIdToAmmoId(6.0f, 0.0f);
		t3 = qc::VR_MaxAmmo(G->self.ofs (), F(OFS_RETURN));
		ternary_77501 = t3;
	}
	else
	{
		ternary_77501 = 50.0f;
	}
	self.set (&qfields::ammo_nails, ternary_77501);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged(G->self.ofs ());
	// if(c == 2)
	if (c == 2.0f)
	{
		// cvar_set("vr_reload_pouch_catch", "0");
		QBUILTIN(qb::cvar_set, QSTR(52959, "vr_reload_pouch_catch"), QSTR(53525, "0"));
	}
	// vr_rt_pc_before = self.ammo_nails;
	G->vr_rt_pc_before = self->ammo_nails;
	// vector above = self.ammopouchpos + self.ammopouchz + '0 0 14';
	above = (self->ammopouchpos + self->ammopouchz) + glm::vec3(0.0f, 0.0f, 14.0f);
	// if(c == 4)
	if (c == 4.0f)
	{
		// above = above + normalize(self.ammopouchy) * 40;
		v0 = qbi::normalize(self->ammopouchy) * 40.0f;
		above = above + v0;
	}
	// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", above_x, above_y, above_z));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(55019, "vr_mock_hand_to main %g %g %g\n"), above.x, above.y, above.z));
	// vr_rt_pc_mag = world;
	G->vr_rt_pc_mag = G->world;
	// vr_rt_pc_settle = 12; // (frames for the mock hand to be there)
	G->vr_rt_pc_settle = 12.0f;
	// };
}

// vr_reload_test.qc:1182
void VR_Reload_TestPouchCatchEject ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatchEject, 9);
	const Ent self = game::self ();
	int r;
	// vr_rt_pc_at = time;
	G->vr_rt_pc_at = G->time;
	// vr_rt_pc_near = 999999;
	G->vr_rt_pc_near = 999999.0f;
	// vr_rt_pc_vz = 0;
	G->vr_rt_pc_vz = 0.0f;
	// entity r = VR_Reload_Eject(self, cVR_MainHand, '0 0 -1', -1, "test");
	r = qc::VR_Reload_Eject(G->self.ofs (), G->TRUE_, glm::vec3(0.0f, 0.0f, -1.0f), -1.0f, QSTR(54850, "test"));
	// vr_rt_pc_mag = r;
	G->vr_rt_pc_mag = Ent (r);
	// vr_rt_pc_from = vlen(r.origin - self.ammopouchpos);
	G->vr_rt_pc_from = qbi::vlen(E(r)->origin - self->ammopouchpos);
	// if(vr_rt_pc_case == 5)
	if (G->vr_rt_pc_case == 5.0f)
	{
		// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon(G->self.ofs (), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
		// VR_Carry_Start(self, cVR_OffHand, r);
		qc::VR_Carry_Start(G->self.ofs (), G->cVR_OffHand, r);
	}
	// };
}

// vr_reload_test.qc:1197
void VR_Reload_TestPouchCatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatch, 3);
	const Ent self = game::self ();
	// VR_Test_BeginFlags("pouchcatch", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(55020, "pouchcatch"), G->TRUE_);
	// VR_Reload_Check(self.ammopouchz != '0 0 0', "the pouch is reported");
	qc::VR_Reload_Check(float(qvne(self->ammopouchz, glm::vec3(0.0f, 0.0f, 0.0f))), QSTR(55021, "the pouch is reported"));
	// vr_rt_pc_case = 0;
	G->vr_rt_pc_case = 0.0f;
	// vr_rt_pc_watch = spawn();
	G->vr_rt_pc_watch = Ent (QBUILTINI(qb::spawn));
	// vr_rt_pc_watch.owner = self;
	Ent (G->vr_rt_pc_watch).set (&qfields::owner, G->self);
	// vr_rt_pc_watch.think = VR_Reload_TestPouchCatchWatch;
	Ent (G->vr_rt_pc_watch).set (&qfields::think, G->VR_Reload_TestPouchCatchWatch);
	// vr_rt_pc_watch.nextthink = time;
	Ent (G->vr_rt_pc_watch).set (&qfields::nextthink, G->time);
	// VR_Reload_TestPouchCatchNext();
	qc::VR_Reload_TestPouchCatchNext();
	// };
}

// vr_reload_test.qc:1216
void VR_Reload_TestStartGun (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestStartGun, 3);
	float t13 = F(80320); // (read before written on a path: the VM's slot)
	float full, reserve, hw, hclip, ternary, mw, mclip, t0, t2, t4, t9, t11;
	int p, hinst, t5;
	// entity p = self;
	p = G->self.ofs ();
	// float full = WeaponIdToBaseClipSize(WID_SHOTGUN);
	full = qc::WeaponIdToBaseClipSize(4.0f);
	// float reserve = 25 - full;
	reserve = 25.0f - full;
	// VR_Test_BeginFlags("startgun", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(55022, "startgun"), G->TRUE_);
	// float hw = getHolsterWeapon(QVR_HS_RIGHT_HIP_HOLSTER);
	hw = qc::getHolsterWeapon(G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// entity hinst = VRGetEntHolsterWeaponInst(p, QVR_HS_RIGHT_HIP_HOLSTER);
	hinst = qc::VRGetEntHolsterWeaponInst(p, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// float hclip = hinst ? hinst.wi_clip : -1;
	if (hinst)
	{
		ternary = E(hinst)->wi_clip;
	}
	else
	{
		ternary = -1.0f;
	}
	hclip = ternary;
	// float mw = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E(p)->weapon;
	mw = t0 + (E(p)->weapon2 * 0.0f);
	// float mclip = VRGetEntWeaponClip(p, cVR_MainHand);
	mclip = qc::VRGetEntWeaponClip(p, G->TRUE_);
	// VR_Test_Print(sprintf("startgun: step %g: flat %g holsters %g; ", xStep, VR_FlatPlay(p), cvar_hget(cvarh_vr_flat_holsters)));
	F(OFS_RETURN) = qc::VR_FlatPlay(p);
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_holsters);
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(55023, "startgun: step %g: flat %g holsters %g; "), xStep, t2, F(OFS_RETURN))));
	// mw, mclip, VRGetEntWeapon(p, cVR_OffHand), p.ammo_shells));
	t4 = E(p)->weapon2;
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(55024, "holster 3 weapon %g clip %g; main hand weapon %g clip %g; of..."), hw, hclip, mw, mclip, (E(p)->weapon * 0.0f) + t4, E(p)->ammo_shells)));
	// if(xStep == 45)
	if (xStep == 45.0f)
	{
		// VR_Test_Check(hw == WID_SHOTGUN, "the right hip holster holds the shotgun");
		qc::VR_Test_Check(float(hw == 4.0f), QSTR(55025, "the right hip holster holds the shotgun"));
		// VR_Test_Check(hclip == full, sprintf("its own magazine is full: %g of %g", hclip, full));
		t5 = QI(hclip == full);
		QBUILTIN(qb::sprintf, QSTR(55026, "its own magazine is full: %g of %g"), hclip, full);
		qc::VR_Test_Check(QF(t5), QI(F(OFS_RETURN)));
		// VR_Test_Check(p.ammo_shells == reserve, sprintf("the reserve holds the rest: %g shells (%g)", p.ammo_shells, reserve));
		t5 = QI(E(p)->ammo_shells == reserve);
		QBUILTIN(qb::sprintf, QSTR(55027, "the reserve holds the rest: %g shells (%g)"), E(p)->ammo_shells, reserve);
		qc::VR_Test_Check(QF(t5), QI(F(OFS_RETURN)));
		// VR_Test_Check(VRIsHandWeaponless(p, cVR_MainHand) && VRIsHandWeaponless(p, cVR_OffHand), "both hands empty");
		t5 = QI(E(p)->weapon);
		t9 = (QF(t5) + (E(p)->weapon2 * 0.0f)) == 0.0f;
		if (t9 != 0.0f)
		{
			t11 = E(p)->weapon2;
			t13 = ((E(p)->weapon * 0.0f) + t11) == 0.0f;
		}
		qc::VR_Test_Check(float(t9 && t13), QSTR(55028, "both hands empty"));
		// VR_Test_VerdictPart("newgame:");
		qc::VR_Test_VerdictPart(QSTR(55029, "newgame:"));
		// };
		return;
	}
	// else if(xStep == 46)
	if (xStep == 46.0f)
	{
		// VR_Test_Check(mw == WID_SHOTGUN, "the main hand drew the shotgun");
		qc::VR_Test_Check(float(mw == 4.0f), QSTR(55030, "the main hand drew the shotgun"));
		// VR_Test_Check(mclip == full, sprintf("drawn loaded: %g of %g", mclip, full));
		t9 = mclip == full;
		QBUILTIN(qb::sprintf, QSTR(55031, "drawn loaded: %g of %g"), mclip, full);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_Test_Check(hw == WID_FIST, "the holster is empty");
		qc::VR_Test_Check(float(hw == 0.0f), QSTR(55032, "the holster is empty"));
		// VR_Test_Check(p.ammo_shells == reserve, sprintf("the reserve as it was: %g shells", p.ammo_shells));
		t9 = E(p)->ammo_shells == reserve;
		QBUILTIN(qb::sprintf, QSTR(55033, "the reserve as it was: %g shells"), E(p)->ammo_shells);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_Test_VerdictPart("drawn:");
		qc::VR_Test_VerdictPart(QSTR(55034, "drawn:"));
		// };
		return;
	}
	// else if(xStep == 47)
	if (xStep == 47.0f)
	{
		// VR_Test_Check(mw == WID_SHOTGUN && mclip == full - 1, sprintf("one shot fired from the magazine: %g of %g", mclip, full));
		t9 = mw == 4.0f && mclip == (full - 1.0f);
		QBUILTIN(qb::sprintf, QSTR(55035, "one shot fired from the magazine: %g of %g"), mclip, full);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_Test_Check(p.ammo_shells == reserve, sprintf("the reserve as it was: %g shells", p.ammo_shells));
		t9 = E(p)->ammo_shells == reserve;
		QBUILTIN(qb::sprintf, QSTR(55033, "the reserve as it was: %g shells"), E(p)->ammo_shells);
		qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
		// VR_Test_VerdictPart("fired:");
		qc::VR_Test_VerdictPart(QSTR(55036, "fired:"));
		// };
		return;
	}
	// VR_Test_Check(mw == WID_SHOTGUN && mclip == full - 1, sprintf("the level change kept the magazine: %g of %g", mclip, full));
	t9 = mw == 4.0f && mclip == (full - 1.0f);
	QBUILTIN(qb::sprintf, QSTR(55037, "the level change kept the magazine: %g of %g"), mclip, full);
	qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
	// VR_Test_Check(p.ammo_shells == 25, sprintf("the reserve topped up to 25 as Quake's: %g shells", p.ammo_shells));
	t9 = E(p)->ammo_shells == 25.0f;
	QBUILTIN(qb::sprintf, QSTR(55038, "the reserve topped up to 25 as Quake's: %g shells"), E(p)->ammo_shells);
	qc::VR_Test_Check(t9, QI(F(OFS_RETURN)));
	// VR_Test_VerdictPart("changelevel:");
	qc::VR_Test_VerdictPart(QSTR(55039, "changelevel:"));
	// };
}

// vr_reload_test.qc:1265
void VR_Reload_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Test, 2);
	float t11 = F(77518); // (read before written on a path: the VM's slot)
	float t17 = F(77524); // (read before written on a path: the VM's slot)
	float step, w, mw, tw, ta, t0, t1, t2, t5, t8, t10, t13, t15, t18, t21, t24;
	int r, e, next, t6, t14, t16, t19;
	// float step = cvar_hget(cvarh_vr_reload_test);
	step = qbi::cvar_hget(G->cvarh_vr_reload_test);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_);
	// if(step >= 45 && step <= 48)
	if ((step >= 45.0f) && (step <= 48.0f))
	{
		// VR_Reload_TestStartGun(step);
		qc::VR_Reload_TestStartGun(step);
		// else if(step == 49)
	}
	else if (step == 49.0f)
	{
		// VR_HolsterAmmo_Test(); // (a holstered gun keeps its rounds: vr_holsterammo_test.qc)
		qc::VR_HolsterAmmo_Test();
		// else if(step == 50)
	}
	else if (step == 50.0f)
	{
		// VR_AmmoSwitch_Test(); // (ammo type switch ejects old magazine first: vr_holsterammo_test.qc)
		qc::VR_AmmoSwitch_Test();
		// else if(step >= 51 && step <= 55)
	}
	else
	{
		t1 = step <= 55.0f;
		if ((step >= 51.0f) && t1)
		{
			// VR_AmmoMags_Test(); // (the ammo follows the rounds loaded: vr_ammomags_test.qc)
			qc::VR_AmmoMags_Test();
			// else if(step == 56)
		}
		else if (step == 56.0f)
		{
			// VR_PouchKinds_Test(); // (pouch: halves only with both kinds; the magazine reload's leniency)
			qc::VR_PouchKinds_Test();
			// else if(step == 44)
		}
		else if (step == 44.0f)
		{
			// VR_Reload_TestPouchCatch();
			qc::VR_Reload_TestPouchCatch();
			// else if(step == 1)
		}
		else if (step == 1.0f)
		{
			// if(r != world || !VRIsHandEmpty(self, cVR_MainHand))
			t0 = r != G->world.ofs ();
			if (!QI(t0))
			{
				t1 = !qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_);
			}
			if (t0 || t1)
			{
				// bprint("reload: the main hand isn't empty\n");
				QBUILTIN(qb::bprint, QSTR(55040, "reload: the main hand isn't empty\n"));
				// else if(VR_Reload_AmmoFor(self, cVR_OffHand) < 0)
			}
			else
			{
				t0 = qc::VR_Reload_AmmoFor(G->self.ofs (), G->cVR_OffHand) < 0.0f;
				if (QI(t0))
				{
					// bprint("reload: the off hand holds no gun that loads by hand (immersive reloading on?)\n");
					QBUILTIN(qb::bprint, QSTR(55041, "reload: the off hand holds no gun that loads by hand (immers..."));
					// else
					// VR_Reload_Take(cVR_MainHand);
				}
				else
				{
					qc::VR_Reload_Take(G->TRUE_);
					// else if(step == 2 || step == 3 || step == 4)
				}
			}
		}
		else
		{
			t0 = (step == 2.0f) || (step == 3.0f);
			t1 = step == 4.0f;
			if (t0 || t1)
			{
				// if(r == world || !VR_Reload_IsRound(r))
				t0 = r == G->world.ofs ();
				if (!QI(t0))
				{
					t1 = !qc::VR_Reload_IsRound(r);
				}
				if (t0 || t1)
				{
					// bprint("reload: the main hand holds no round\n");
					QBUILTIN(qb::bprint, QSTR(54956, "reload: the main hand holds no round\n"));
					// else if(step == 2)
				}
				else if (step == 2.0f)
				{
					// if(VR_Reload_AmmoFor(self, cVR_OffHand) != r.vr_ammo_aid)
					F(OFS_RETURN) = qc::VR_Reload_AmmoFor(G->self.ofs (), G->cVR_OffHand);
					if (F(OFS_RETURN) != E(r)->vr_ammo_aid)
					{
						// bprint("reload: the off hand holds no gun for it\n");
						QBUILTIN(qb::bprint, QSTR(55042, "reload: the off hand holds no gun for it\n"));
						// else
						// VR_Reload_Load(cVR_MainHand, r);
					}
					else
					{
						qc::VR_Reload_Load(G->TRUE_, r);
						// else if(step == 3)
					}
				}
				else if (step == 3.0f)
				{
					// VR_Carry_Release(cVR_MainHand, r);
					qc::VR_Carry_Release(G->TRUE_, r);
					// else
					// VR_Reload_Refund(self, r, cVR_MainHand);
				}
				else
				{
					qc::VR_Reload_Refund(G->self.ofs (), r, G->TRUE_);
					// else if(step == 5)
				}
			}
			else if (step == 5.0f)
			{
				// float w = VRGetEntWeapon(self, cVR_OffHand);
				t2 = E(G->self)->weapon2;
				w = (E(G->self)->weapon * 0.0f) + t2;
				// if(w != WID_FIST)
				if (w != 0.0f)
				{
					// VR_AmmoUtil_AddAmmoCountByAmmoId(self, WeaponIdToAmmoId(w, VRGetEntWeaponFlags(self, cVR_OffHand)),
					t5 = E(G->self)->weaponflags2;
					F(OFS_RETURN) = qc::WeaponIdToAmmoId(w, (E(G->self)->weaponflags * 0.0f) + t5);
					// VRGetEntWeaponClip(self, cVR_OffHand));
					t6 = QI(F(OFS_RETURN));
					F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->cVR_OffHand);
					qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), QF(t6), F(OFS_RETURN));
					// VRSetEntWeaponClip(self, cVR_OffHand, 0);
					qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
					// VR_Reload_AmmoChanged(self);
					qc::VR_Reload_AmmoChanged(G->self.ofs ());
				}
				// else if(step == 30)
			}
			else if (step == 30.0f)
			{
				// float mw = VRGetEntWeapon(self, cVR_MainHand);
				t6 = QI(E(G->self)->weapon);
				mw = QF(t6) + (E(G->self)->weapon2 * 0.0f);
				// if(mw != WID_FIST)
				if (mw != 0.0f)
				{
					// VR_AmmoUtil_AddAmmoCountByAmmoId(self, WeaponIdToAmmoId(mw, VRGetEntWeaponFlags(self, cVR_MainHand)),
					t8 = E(G->self)->weaponflags;
					t11 = t8 + (E(G->self)->weaponflags2 * 0.0f);
					F(OFS_RETURN) = qc::WeaponIdToAmmoId(mw, t11);
					// VRGetEntWeaponClip(self, cVR_MainHand));
					t10 = F(OFS_RETURN);
					F(OFS_RETURN) = qc::VRGetEntWeaponClip(G->self.ofs (), G->TRUE_);
					qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), t10, F(OFS_RETURN));
					// VRSetEntWeaponClip(self, cVR_MainHand, 0);
					qc::VRSetEntWeaponClip(G->self.ofs (), G->TRUE_, 0.0f);
					// VR_Reload_AmmoChanged(self);
					qc::VR_Reload_AmmoChanged(G->self.ofs ());
				}
				// if(mw == WID_SUPER_SHOTGUN && VR_Reload_ManualInHand(self, cVR_MainHand) && !VR_Reload_SsgIsOpen(self, cVR_MainHand))
				t10 = mw == 5.0f && qc::VR_Reload_ManualInHand(G->self.ofs (), G->TRUE_);
				if (QI(t10))
				{
					t11 = !qc::VR_Reload_SsgIsOpen(G->self.ofs (), G->TRUE_);
				}
				if (t10 && t11)
				{
					// VR_Reload_SsgBreak(self, cVR_MainHand, "test step 30");
					qc::VR_Reload_SsgBreak(G->self.ofs (), G->TRUE_, QSTR(55043, "test step 30"));
				}
				// else if(step == 6)
			}
			else if (step == 6.0f)
			{
				// if(VR_Reload_MagIn(self, cVR_OffHand))
				t10 = qc::VR_Reload_MagIn(G->self.ofs (), G->cVR_OffHand) != 0.0f;
				if (QI(t10))
				{
					// VR_Reload_Eject(self, cVR_OffHand, '0 0 -40', -1, "test step 6");
					qc::VR_Reload_Eject(G->self.ofs (), G->cVR_OffHand, glm::vec3(0.0f, 0.0f, -40.0f), -1.0f, QSTR(55044, "test step 6"));
					// else
					// bprint("reload: the off hand's gun has no magazine in (immersive reloading on?)\n");
				}
				else
				{
					QBUILTIN(qb::bprint, QSTR(55045, "reload: the off hand's gun has no magazine in (immersive rel..."));
					// else if(step == 9)
				}
			}
			else if (step == 9.0f)
			{
				// VR_Reload_SelfTest();
				qc::VR_Reload_SelfTest();
				// else if(step == 28)
			}
			else if (step == 28.0f)
			{
				// VR_Reload_TestReinsert();
				qc::VR_Reload_TestReinsert();
				// else if(step == 40)
			}
			else if (step == 40.0f)
			{
				// VR_Reload_TestMagNails();
				qc::VR_Reload_TestMagNails();
				// else if(step == 41)
			}
			else if (step == 41.0f)
			{
				// VR_Reload_TestMagNailsLayout();
				qc::VR_Reload_TestMagNailsLayout();
				// else if(step == 42)
			}
			else if (step == 42.0f)
			{
				// VR_Reload_TestMagNailsLying();
				qc::VR_Reload_TestMagNailsLying();
				// else if(step == 43)
			}
			else if (step == 43.0f)
			{
				// VR_Reload_TestMagForceGrab();
				qc::VR_Reload_TestMagForceGrab();
				// else if(step >= 10 && step <= 13)
			}
			else if ((step >= 10.0f) && (step <= 13.0f))
			{
				// VR_Reload_TestLoosePlace(step - 10);
				qc::VR_Reload_TestLoosePlace(step - 10.0f);
				// else if(step == 14)
			}
			else if (step == 14.0f)
			{
				// VR_Reload_TestLooseReport();
				qc::VR_Reload_TestLooseReport();
				// else if((step >= 20 && step <= 24) || step == 26 || step == 27)
			}
			else
			{
				t10 = (step >= 20.0f) && (step <= 24.0f);
				t10 = t10 || (step == 26.0f);
				if (t10 || (step == 27.0f))
				{
					// VR_Reload_TestLying(step);
					qc::VR_Reload_TestLying(step);
					// else if(step == 25)
				}
				else if (step == 25.0f)
				{
					// VR_Reload_TestHeldShape();
					qc::VR_Reload_TestHeldShape();
					// else if(step == 16 && VR_Reload_IsFront(VRGetEntWeapon(self, cVR_OffHand)))
				}
				else
				{
					t10 = step == 16.0f;
					if (QI(t10))
					{
						t13 = E(G->self)->weapon2;
						F(OFS_RETURN) = qc::VR_Reload_IsFront((E(G->self)->weapon * 0.0f) + t13);
					}
					if (t10 && F(OFS_RETURN))
					{
						// VR_Reload_TestLoosePlace(4);
						qc::VR_Reload_TestLoosePlace(4.0f);
						// else if(step == 17 || step == 18)
					}
					else if ((step == 17.0f) || (step == 18.0f))
					{
						// VR_Reload_TestHeldAt(step == 17);
						qc::VR_Reload_TestHeldAt(float(step == 17.0f));
						// else if(step == 19)
					}
					else
					{
						if (step == 19.0f)
						{
							// entity e = VR_Reload_NextRound(world);
							e = qc::VR_Reload_NextRound(G->world.ofs ());
							// while(e)
							for (;;)
							{
								frame.loop (1);
								if (!e) goto s138999;
								// entity next = VR_Reload_NextRound(e);
								next = qc::VR_Reload_NextRound(e);
								// if(e.vr_ammo_front && e.carry_player == world)
								t10 = E(e)->vr_ammo_front;
								t14 = QI(t10 != 0.0f);
								if (t14)
								{
									t14 = QI(E(e)->carry_player == G->world);
								}
								if (t10 && QF(t14))
								{
									// bprint(sprintf("reload: %s shot (shots meet it %g)\n", VR_Reload_Desc(e), e.takedamage != DAMAGE_NO));
									I(OFS_RETURN) = qc::VR_Reload_Desc(e);
									QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(55046, "reload: %s shot (shots meet it %g)\n"), F(OFS_RETURN), float(E(e)->takedamage != G->cVR_OffHand)));
									// T_Damage(e, self, self, 4);
									qc::T_Damage(e, G->self.ofs (), G->self.ofs (), 4.0f);
								}
								// e = next;
								e = next;
							}
							// }
						}
						// else if(step == 15)
						if (step == 15.0f)
						{
							// if(VRGetEntWeapon(self, cVR_OffHand) == WID_SUPER_SHOTGUN && !VR_Reload_SsgIsOpen(self, cVR_OffHand))
							t15 = E(G->self)->weapon2;
							t16 = QI(((E(G->self)->weapon * 0.0f) + t15) == 5.0f);
							if (t16)
							{
								t17 = !qc::VR_Reload_SsgIsOpen(G->self.ofs (), G->cVR_OffHand);
							}
							if (QF(t16) && t17)
							{
								// VR_Reload_SsgBreak(self, cVR_OffHand, "test step 15");
								qc::VR_Reload_SsgBreak(G->self.ofs (), G->cVR_OffHand, QSTR(55047, "test step 15"));
								// else
								// bprint("reload: the off hand holds no super shotgun shut (immersive reloading on?)\n");
							}
							else
							{
								QBUILTIN(qb::bprint, QSTR(55048, "reload: the off hand holds no super shotgun shut (immersive ..."));
								// else if(step == 16)
							}
						}
						else if (step == 16.0f)
						{
							// float tw = VRGetEntWeapon(self, cVR_OffHand);
							t18 = E(G->self)->weapon2;
							tw = (E(G->self)->weapon * 0.0f) + t18;
							// if(tw != WID_NAILGUN && tw != WID_SUPER_NAILGUN && tw != WID_LIGHTNING)
							t19 = QI((tw != 6.0f) && (tw != 7.0f));
							if (QF(t19) && (tw != 11.0f))
							{
								// bprint("reload: the off hand holds no nailgun, super nailgun or thunderbolt\n");
								QBUILTIN(qb::bprint, QSTR(55049, "reload: the off hand holds no nailgun, super nailgun or thun..."));
								// else
								// VRSetEntWeaponFlags(self, cVR_OffHand, VRGetEntWeaponFlags(self, cVR_OffHand) | QVR_WPNFLAG_USE_SECONDARY_AMMO);
							}
							else
							{
								t21 = E(G->self)->weaponflags2;
								qc::VRSetEntWeaponFlags(G->self.ofs (), G->cVR_OffHand, (float)((int)((E(G->self)->weaponflags * 0.0f) + t21) | (int)G->TRUE_));
								// float ta = WeaponIdToAmmoId(tw, VRGetEntWeaponFlags(self, cVR_OffHand));
								t24 = E(G->self)->weaponflags2;
								ta = qc::WeaponIdToAmmoId(tw, (E(G->self)->weaponflags * 0.0f) + t24);
								// VR_AmmoUtil_AddAmmoCountByAmmoId(self, ta, 100);
								qc::VR_AmmoUtil_AddAmmoCountByAmmoId(G->self.ofs (), ta, 100.0f);
								// VRSetEntWeaponClip(self, cVR_OffHand, 0);
								qc::VRSetEntWeaponClip(G->self.ofs (), G->cVR_OffHand, 0.0f);
								// VR_Reload_AmmoChanged(self);
								qc::VR_Reload_AmmoChanged(G->self.ofs ());
								// bprint(sprintf("reload: the off hand's gun on its other ammo (%g), its magazine spent\n", ta));
								QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(55050, "reload: the off hand's gun on its other ammo (%g), its magaz..."), ta));
								// VR_Reload_TestReport();
							}
						}
					}
				}
			}
		}
	}
s138999:
	qc::VR_Reload_TestReport();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Reload_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Check (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_TestHeld ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_TestHeld (F(OFS_PARM0));
}
void VR_Reload_TestReport ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestReport ();
	QCPP_DONEG();
}
void VR_Reload_TestSetup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestSetup ();
	QCPP_DONEG();
}
void VR_Reload_TestTakeMag ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_TestTakeMag (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Reload_TestTake ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_TestTake (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Reload_TestLoose ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_TestLoose ();
}
void VR_Reload_SsgSelfTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SsgSelfTest ();
	QCPP_DONEG();
}
void VR_Reload_MagSelfTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagSelfTest ();
	QCPP_DONEG();
}
void VR_Reload_SelfTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_SelfTest ();
	QCPP_DONEG();
}
void VR_Reload_TestLoosePlace ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestLoosePlace (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_TestLooseReport ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestLooseReport ();
	QCPP_DONEG();
}
void VR_Reload_TestLyingGun ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Reload_TestLyingGun ();
}
void VR_Reload_TestLying ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestLying (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_TestBoxNearest ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_TestBoxNearest (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_Reload_TestSegDist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Reload_TestSegDist (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_Reload_TestHeldShape ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestHeldShape ();
	QCPP_DONEG();
}
void VR_Reload_TestHeldAt ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestHeldAt (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_TestReinsert ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestReinsert ();
	QCPP_DONEG();
}
void VR_Reload_TestMagNails ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestMagNails ();
	QCPP_DONEG();
}
void VR_Reload_MagNailsLayAt ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagNailsLayAt (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Reload_TestMagNailsLayout ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestMagNailsLayout ();
	QCPP_DONEG();
}
void VR_Reload_MagNailsLayout ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_MagNailsLayout ();
	QCPP_DONEG();
}
void VR_Reload_TestMagNailsLying ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestMagNailsLying ();
	QCPP_DONEG();
}
void VR_Reload_TestMagForceGrab ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestMagForceGrab ();
	QCPP_DONEG();
}
void VR_Reload_TestPouchCatchWatch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatchWatch ();
	QCPP_DONEG();
}
void VR_Reload_TestPouchCatchNext ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatchNext ();
	QCPP_DONEG();
}
void VR_Reload_TestPouchCatchEject ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatchEject ();
	QCPP_DONEG();
}
void VR_Reload_TestPouchCatch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatch ();
	QCPP_DONEG();
}
void VR_Reload_TestStartGun ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_TestStartGun (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Reload_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_Reload_Test ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
