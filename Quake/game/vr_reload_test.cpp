// vr_reload_test.cpp -- the game code of QuakeC's vr_reload_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_reload.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_reload_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_mpwpnhands.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int vr_mag_seated0 = 1856;
} // namespace fld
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
constexpr int SUB_Remove = 881;
} // namespace fnum
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_reload_test.qc:19
void VR_Reload_Check (float xOk, Str xWhat)
{
	QCPP_FN (VR_Reload_Check);
	if (xOk != 0.0f)
	{
		qc::VR_Test_Count (1.0f);
		bi::bprint (bi::sprintf (QS ("reload: PASS %s\n"), xWhat));
		return;
	}
	qc::VR_Test_Count (0.0f);
	bi::bprint (bi::sprintf (QS ("reload: FAIL %s\n"), xWhat));
}

// vr_reload_test.qc:33
Str VR_Reload_TestHeld (Ent self, float xHand)
{
	QCPP_FN (VR_Reload_TestHeld);
	int r = qc::VR_Carry_Held (self, xHand).ofs ();
	if (r == G->world.ofs ())
	{
		return QS ("nothing");
	}
	if (qc::VR_Reload_IsRound (Ent (r)) != 0.0f)
	{
		return bi::sprintf (QS ("a round of %g"), E (r)->vr_ammo_count);
	}
	return E (r)->classname;
}

// vr_reload_test.qc:49
void VR_Reload_TestReport (Ent self)
{
	QCPP_FN (VR_Reload_TestReport);
	int ternary_77505;
	float loose = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	int e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	while (frame.turn () && e)
	{
		loose = loose + (E (e)->carry_player == G->world ? 1.0f : 0.0f);
		// e = find(e, classname, VR_RELOAD_CLASS);
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	}
	int t0 = QI (qbi::cvar_hget (G->cvarh_vr_reload_mode));
	float t90 = qc::VR_Reload_Immersive ();
	bi::bprint (bi::sprintf (QS ("reload: mode %g (immersive %g), shells %g nails %g cells %g, %g lying about\n"),
	                         t0,
	                         t90,
	                         self->ammo_shells,
	                         self->ammo_nails,
	                         self->ammo_cells,
	                         loose));
	t0 = QI (qc::VRIsWeaponReloadingEnabled (self));
	bi::bprint (bi::sprintf (QS ("reload: the player reloads %g (flatscreen %g)\n"), t0, qc::VR_FlatPlay (self)));
	// (Hipnotic's proximity mines out: a pouch's proximity grenade let go of armed is one)
	float mines = 0.0f;
	e = bi::find (G->world, fld::classname, QS ("proximity_grenade")).ofs ();
	while (frame.turn () && e)
	{
		mines = mines + 1.0f;
		e = bi::find (Ent (e), fld::classname, QS ("proximity_grenade")).ofs ();
	}
	float t92 = qc::VR_Reload_TestLoose ();
	bi::bprint (
	    bi::sprintf (QS ("reload: rockets %g multi-rockets %g, %g rounds lying about (pouch kind %g count %g), %g mines, health %g\n"),
	                 self->ammo_rockets,
	                 self->ammo_multi_rockets,
	                 t92,
	                 self->vr_pouch_kind,
	                 self->vr_pouch_count,
	                 mines,
	                 self->health));
	// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
	float f = (self->weaponflags * 0.0f) + self->weaponflags2;
	// string ssg = VRGetEntWeapon(self, cVR_OffHand) == WID_SUPER_SHOTGUN ? sprintf("reload: the super shotgun open %g spent %g\n",
	if (((self->weapon * 0.0f) + self->weapon2) == WID_SUPER_SHOTGUN)
	{
		int t6 = QI (!(!(float)((int)f & (int)qk::QVR_WPNFLAG_SSG_OPEN)));
		float t93 = qc::VR_Reload_SsgSpentOf (f);
		ternary_77505 = QI (bi::sprintf (QS ("reload: the super shotgun open %g spent %g\n"), t6, t93).bits ());
	}
	else
	{
		ternary_77505 = QS ("").id ();
	}
	int ssg = ternary_77505;
	int t9 = QI ((self->weapon * 0.0f) + self->weapon2);
	float t94 = qc::VRGetEntWeaponClip (self, qk::cVR_OffHand);
	float t10 = !(float)((int)f & (int)qk::QVR_WPNFLAG_NOMAG);
	float t11 = t94;
	bi::bprint (bi::sprintf (QS ("reload: off hand weapon %g clip %g mag %g holds %s | "),
	                         t9,
	                         t11,
	                         t10,
	                         qc::VR_Reload_TestHeld (self, qk::cVR_OffHand).bits ()));
	float t12 = self->weapon + (self->weapon2 * 0.0f);
	t11 = qc::VRGetEntWeaponClip (self, qk::cVR_MainHand);
	float t15 = qc::VR_Reload_TestHeld (self, qk::cVR_MainHand).bits ();
	bi::bprint (
	    bi::sprintf (QS ("main hand weapon %g clip %g holds %s, main mag %g\n"),
	                 t12,
	                 t11,
	                 t15,
	                 float (!(float)((int)(self->weaponflags + (self->weaponflags2 * 0.0f)) & (int)qk::QVR_WPNFLAG_NOMAG))));
	bi::bprint (Str (ssg));
}

// vr_reload_test.qc:87
void VR_Reload_TestSetup (Ent self)
{
	QCPP_FN (VR_Reload_TestSetup);
	// if(VRGetEntWeapon(self, cVR_OffHand) != WID_SHOTGUN)
	if (((self->weapon * 0.0f) + self->weapon2) != WID_SHOTGUN)
	{
		qc::VR_WeaponUtil_EntAddWeapon (self, WID_SHOTGUN);
		qc::VRGiveEntWeapon (self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f, 0.0f);
	}
	int held = qc::VR_Carry_Held (self, qk::cVR_MainHand).ofs ();
	if (held != G->world.ofs ())
	{
		qc::VR_Hand_Release (self, qk::cVR_MainHand, QS ("test"));
		Ent (held).set (&qfields::carry_player, G->world);
		bi::remove (Ent (held));
	}
	// if(VRGetEntWeapon(self, cVR_MainHand) != WID_FIST)
	if ((self->weapon + (self->weapon2 * 0.0f)) != WID_FIST)
	{
		// VRGiveEntWeapon(self, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (self, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	}
}

// vr_reload_test.qc:108
Ent VR_Reload_TestTakeMag (float xLeft, float xCount, Str xWhat)
{
	QCPP_FN (VR_Reload_TestTakeMag);
	qc::VR_Reload_Take (qk::cVR_MainHand);
	int r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	float count = (r != G->world.ofs ()) && E (r)->vr_ammo_wid ? E (r)->vr_ammo_count : -1.0f;
	float left = r != G->world.ofs () ? qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, E (r)->vr_ammo_aid) : -1.0f;
	float t0 = (left == xLeft) && (count == xCount);
	bi::sprintf (QS ("%s: %g left (want %g), a magazine of %g in the hand (want %g)"), xWhat, left, xLeft, count, xCount);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	return Ent (r);
}

// vr_reload_test.qc:120
Ent VR_Reload_TestTake (float xShells, float xCount, Str xWhat)
{
	QCPP_FN (VR_Reload_TestTake);
	const Ent self = game::self ();
	qc::VR_Reload_Take (qk::cVR_MainHand);
	int r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	float count = r != G->world.ofs () && qc::VR_Reload_IsRound (Ent (r)) ? E (r)->vr_ammo_count : 0.0f;
	float t0 = (self->ammo_shells == xShells) && (count == xCount);
	bi::sprintf (QS ("%s: %g shells left (want %g), a round of %g in the hand (want %g)"),
	             xWhat,
	             self->ammo_shells,
	             xShells,
	             count,
	             xCount);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	return Ent (r);
}

// vr_reload_test.qc:132
float VR_Reload_TestLoose ()
{
	QCPP_FN (VR_Reload_TestLoose);
	float ternary;
	float n = 0.0f;
	int e = qc::VR_Reload_NextRound (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->carry_player == G->world)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		e = qc::VR_Reload_NextRound (Ent (e)).ofs ();
	}
	return n;
}

// vr_reload_test.qc:147
void VR_Reload_SsgSelfTest ()
{
	QCPP_FN (VR_Reload_SsgSelfTest);
	const Ent self = game::self ();
	bi::cvar_set (QS ("vr_reload_ssg_break"), QS ("1"));
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_SUPER_SHOTGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 2.0f);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VR_Reload_AmmoChanged (G->self);
	qc::VR_Reload_Check (float (qc::VR_Reload_ManualFor (WID_SUPER_SHOTGUN) &&
	                            (qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand) == qk::AID_SHELLS) &&
	                            !qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_OffHand)),
	                     QS ("immersive: the super shotgun loads by hand (shut)"));
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	qc::VR_Reload_SsgFired (self, qk::cVR_OffHand, 2.0f);
	// VR_Reload_Check(VR_Reload_SsgSpentOf(VRGetEntWeaponFlags(self, cVR_OffHand)) == 2 && self.ammo_shells == 10,
	qc::VR_Reload_Check (float ((qc::VR_Reload_SsgSpentOf ((self->weaponflags * 0.0f) + self->weaponflags2) == 2.0f) &&
	                            (self->ammo_shells == 10.0f)),
	                     QS ("both barrels fired: two spent shells stay in (no reload)"));
	int r = qc::VR_Reload_TestTake (8.0f, 2.0f, QS ("the super shotgun: always a taped pair")).ofs ();
	qc::VR_Reload_Check (float (!qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)) &&
	                            (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f) && E (r)->vr_ammo_full),
	                     QS ("shut, its chambers take nothing (the can't click)"));
	Ent (r).set (&qfields::vr_ammo_full, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 1.0f);
	// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
	float f = (self->weaponflags * 0.0f) + self->weaponflags2;
	qc::VRSetEntWeaponFlags (G->self,
	                         qk::cVR_OffHand,
	                         (float)((int)(f - (float)((int)f & (int)qk::QVR_WPNFLAG_SSG_SPENT)) |
	                                 (int)qk::QVR_WPNFLAG_SSG_SPENT_ONE));
	float loose = qc::VR_Reload_TestLoose ();
	qc::VR_Reload_SsgBreak (G->self, qk::cVR_OffHand, QS ("the test"));
	// f = VRGetEntWeaponFlags(self, cVR_OffHand);
	f = (self->weaponflags * 0.0f) + self->weaponflags2;
	int t9 = QI (qc::VR_Reload_SsgIsOpen (G->self, 0.0f) && (qc::VR_Reload_SsgSpentOf (f) == 0.0f) &&
	             (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f) &&
	             (qc::VR_Reload_TestLoose () == (loose + 1.0f)));
	F (OFS_RETURN) = qc::VR_Reload_TestLoose ();
	bi::sprintf (QS ("broken open: open, empty, the live shell thrown out (%g lying about, want %g)"),
	             F (OFS_RETURN),
	             loose + 1.0f);
	qc::VR_Reload_Check (QF (t9), Str (QI (F (OFS_RETURN))));
	t9 = QI (qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)));
	float t10 = (QF (t9) != 0.0f) && (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f);
	t9 = QI (QF (t9) && t10);
	if (t9)
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t10 = I (OFS_RETURN) == G->world.ofs ();
	}
	qc::VR_Reload_Check (float (QF (t9) && t10), QS ("open, the pair in the chambers: both loaded"));
	qc::VR_Reload_SsgClose (G->self, qk::cVR_OffHand, QS ("the test"));
	qc::VR_Reload_Check (float (!qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_OffHand) &&
	                            (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f)),
	                     QS ("closed: two loaded"));
	// f = VRGetEntWeaponFlags(self, cVR_OffHand);
	f = (self->weaponflags * 0.0f) + self->weaponflags2;
	qc::VRSetEntWeaponFlags (G->self, qk::cVR_OffHand, (float)((int)f | (int)qk::QVR_WPNFLAG_SSG_OPEN));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 1.0f);
	r = qc::VR_Reload_TestTake (7.0f, 1.0f, QS ("one chamber loaded: the pouch gives a single shell")).ofs ();
	qc::VR_Reload_Check (float (qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)) &&
	                            (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f)),
	                     QS ("the single shell into the free chamber: both loaded"));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 1.0f);
	// r = VR_Reload_MakeRound(0, AID_SHELLS, 2, VRGetEntHandPos(self, cVR_MainHand), VRGetEntHandRot(self, cVR_MainHand));
	glm::vec3 v6 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	r = qc::VR_Reload_MakeRound (0.0f, qk::AID_SHELLS, 2.0f, v6, (self->handrot * 1.0f) + (self->offhandrot * 0.0f)).ofs ();
	G->vr_carry_quiet = 1.0f;
	qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (r));
	G->vr_carry_quiet = 0.0f;
	int t12 = QI (!qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)) &&
	              (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f) && (E (r)->vr_ammo_count == 1.0f) &&
	              (qc::VR_Carry_Held (G->self, 1.0f).ofs () == r));
	bi::sprintf (QS ("one chamber free, a pair: one in, the other stays in the hand (a round of %g)"), E (r)->vr_ammo_count);
	qc::VR_Reload_Check (QF (t12), Str (QI (F (OFS_RETURN))));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	qc::VR_Reload_SsgClose (G->self, qk::cVR_OffHand, QS ("the test"));
	bi::cvar_set (QS ("vr_reload_ssg_break"), QS ("0"));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f);
	// VR_Reload_Check(!VR_Reload_ManualFor(WID_SUPER_SHOTGUN) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t12 = QI (!qc::VR_Reload_ManualFor (5.0f) && (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f) &&
	          (self->ammo_shells == 8.0f));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("Break Open off: it reloads as before (magazine %g, %g shells; want 2, 8)"),
	             F (OFS_RETURN),
	             self->ammo_shells);
	qc::VR_Reload_Check (QF (t12), Str (QI (F (OFS_RETURN))));
	qc::VRSetEntWeaponFlags (G->self, qk::cVR_OffHand, 0.0f);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f, 0.0f);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VR_Reload_AmmoChanged (G->self);
}

// vr_reload_test.qc:218
void VR_Reload_MagSelfTest ()
{
	QCPP_FN (VR_Reload_MagSelfTest);
	const Ent self = game::self ();
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f, 24.0f);
	self.set (&qfields::ammo_nails, 50.0f);
	// VR_Reload_Check(VR_Reload_MagIn(self, cVR_OffHand) && VR_Reload_ManualFor(WID_NAILGUN),
	int t0 = QI (qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand));
	if (QF (t0) != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Reload_ManualFor (6.0f);
	}
	qc::VR_Reload_Check (float (QF (t0) && F (OFS_RETURN)), QS ("nailgun: a magazine in, loaded by hand"));
	// entity r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', -1, "test");
	int r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, QS ("test")).ofs ();
	// (VRGetEntWeaponFlags(self, cVR_OffHand) & QVR_WPNFLAG_NOMAG) && r.classname == VR_RELOAD_MAGCLASS &&
	// r.vr_ammo_count == 24 && r.vr_ammo_wid == WID_NAILGUN && r.model == "progs/vr_mag_nail.mdl",
	t0 = QI (!qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand) &&
	         (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f) &&
	         (float)((int)((self->weaponflags * 0.0f) + self->weaponflags2) & (int)qk::QVR_WPNFLAG_NOMAG) &&
	         QCPP_SEQ (E (r)->classname, G->VR_RELOAD_MAGCLASS_) && (E (r)->vr_ammo_count == 24.0f) &&
	         (E (r)->vr_ammo_wid == 6.0f) && QCPP_SEQ (E (r)->model, QS ("progs/vr_mag_nail.mdl")));
	bi::sprintf (QS ("ejected: the gun empty, no magazine; a magazine of %g lying about"), E (r)->vr_ammo_count);
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VR_Reload_Check (qc::VR_Forcegrab_IsEligible (Ent (r)), QS ("the ejected magazine can be force grabbed"));
	bi::remove (Ent (r));
	r = qc::VR_Reload_TestTakeMag (26.0f, 24.0f, QS ("take a magazine")).ofs ();
	t0 = QI (qc::VR_Reload_MagAtWell (qk::cVR_MainHand, Ent (r)));
	int t4 = QI (QF (t0) != 0.0f);
	if (t4)
	{
		F (OFS_RETURN) = qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand);
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		t4 = QI (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		int t90 = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t4 = QI (t90 == G->world.ofs ());
	}
	t0 = QI (QF (t0) && QF (t4));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("seated: the gun holds %g (want 24), the hand empty"), F (OFS_RETURN));
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 10.0f);
	// r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', cVR_MainHand, "test pull");
	r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), qk::cVR_MainHand, QS ("test pull")).ofs ();
	qc::VR_Reload_Check (float ((qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r) &&
	                            (E (r)->vr_ammo_count == 10.0f)),
	                     QS ("pulled out into the hand: 10 in it"));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	t0 = QI (self->ammo_nails == 36.0f);
	bi::sprintf (QS ("a part-used magazine put back: %g nails (want 36)"), self->ammo_nails);
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	self.set (&qfields::ammo_nails, 5.0f);
	r = qc::VR_Reload_TestTakeMag (0.0f, 5.0f, QS ("the reserve short: a magazine of 5")).ofs ();
	qc::VR_Reload_Check (float (qc::VR_Reload_MagAtWell (qk::cVR_MainHand, Ent (r)) &&
	                            (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 5.0f)),
	                     QS ("seated: 5"));
	self.set (&qfields::ammo_nails, 30.0f);
	r = qc::VR_Reload_TestTakeMag (6.0f, 24.0f, QS ("take a magazine for the bump")).ofs ();
	// (seated a while ago: a hit just after one seats does nothing)
	QSETF (G->self, fld::vr_mag_seated0, 135645, G->time - 1.0f);
	// (its top at the well)
	self.set (&qfields::offloadportpos, qc::VR_Reload_MagRef (Ent (r)));
	qc::VR_Reload_HitFrame (qk::cVR_OffHand);
	qc::VR_Reload_Check (float (!qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r)) &&
	                            (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 5.0f) &&
	                            (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r)),
	                     QS ("too slow for a bump: nothing changes"));
	// (the main hand meets the gun at 3 m/s; the engine sets it again next frame)
	self.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 3.0f));
	qc::VR_Reload_HitFrame (qk::cVR_OffHand);
	self.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_Reload_Check (float (!qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand) &&
	                            (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f) &&
	                            (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r)),
	                     QS ("a hard bump only knocks the old one out (the new one still in the hand)"));
	qc::VR_Reload_Check (float (!qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r)) &&
	                            !qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand)),
	                     QS ("not seated in the same touch"));
	// (taken away from the well)
	self.set (&qfields::offloadportpos, qc::VR_Reload_MagRef (Ent (r)) + glm::vec3 (0.0f, 0.0f, 40.0f));
	qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
	// (and back)
	self.set (&qfields::offloadportpos, qc::VR_Reload_MagRef (Ent (r)));
	t0 = QI (qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r)));
	t4 = QI ((QF (t0) != 0.0f) && (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f));
	t0 = QI (QF (t0) && QF (t4));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("brought back to the well: seated (the gun holds %g, want 24)"), F (OFS_RETURN));
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	int old = G->world.ofs ();
	// entity e = find(world, classname, VR_RELOAD_MAGCLASS);
	int e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	while (frame.turn () && e)
	{
		t0 = QI (E (e)->carry_player == G->world);
		if (t0)
		{
			t4 = QI (E (e)->vr_ammo_count == 5.0f);
		}
		if (QF (t0) && QF (t4))
		{
			old = e;
		}
		// e = find(e, classname, VR_RELOAD_MAGCLASS);
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	qc::VR_Reload_Check (float (old != G->world.ofs ()), QS ("the old magazine (5) knocked out, lying about"));
	if (old)
	{
		bi::remove (Ent (old));
	}
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_SUPER_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SUPER_NAILGUN, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	self.set (&qfields::ammo_nails, 100.0f);
	r = qc::VR_Reload_TestTakeMag (64.0f, 36.0f, QS ("super nailgun: a magazine of 36")).ofs ();
	qc::VR_Reload_Check (float (QCPP_SEQ (E (r)->model, QS ("progs/vr_mag_snail.mdl"))), QS ("its own magazine"));
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	qc::VR_Reload_Check (float (!qc::VR_Reload_MagFits (G->self, qk::cVR_OffHand, Ent (r))),
	                     QS ("it doesn't fit the nailgun"));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_LIGHTNING);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_LIGHTNING, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	self.set (&qfields::ammo_cells, 40.0f);
	r = qc::VR_Reload_TestTakeMag (4.0f, 36.0f, QS ("thunderbolt: a cell of 36")).ofs ();
	t0 = QI ((E (r)->vr_ammo_aid == qk::AID_CELLS) && QCPP_SEQ (E (r)->model, QS ("progs/vr_mag_light.mdl")));
	if (t0)
	{
		// VR_Reload_MagAtWell(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 36,
		F (OFS_RETURN) = qc::VR_Reload_MagAtWell (qk::cVR_MainHand, Ent (r));
	}
	qc::VR_Reload_Check (float (QF (t0) && F (OFS_RETURN) && (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 36.0f)),
	                     QS ("the cell seated: 36 cells in the thunderbolt"));
}

// vr_reload_test.qc:303
void VR_Reload_SelfTest ()
{
	QCPP_FN (VR_Reload_SelfTest);
	const Ent self = game::self ();
	float mode, pairs, ssgBreak, k, t0, t1;
	int r;
	qc::VR_Test_BeginFlags (QS ("reload"), qk::VR_TEST_LOUD);
	mode = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	pairs = qbi::cvar_hget (G->cvarh_vr_reload_shell_pairs);
	ssgBreak = bi::hostpref (G->cvarh_vr_reload_ssg_break);
	bi::cvar_set (QS ("vr_reload_mode"), QS ("3"));
	bi::cvar_set (QS ("vr_reload_shell_pairs"), QS ("0"));
	// (phases 1 and 2: the super shotgun as before; its own section below)
	bi::cvar_set (QS ("vr_reload_ssg_break"), QS ("0"));
	qc::VR_Reload_TestSetup (self);
	// VR_Reload_Check(VR_Reload_Immersive() && VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_SUPER_SHOTGUN),
	t0 = qc::VR_Reload_Immersive ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Reload_ManualFor (4.0f);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = !qc::VR_Reload_ManualFor (5.0f);
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("immersive: the shotgun loads by hand, the super shotgun does not"));
	F (OFS_RETURN) = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
	qc::VR_Reload_Check (float (F (OFS_RETURN) == qk::AID_SHELLS), QS ("the pouch gives shells for the off hand's shotgun"));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_shells, 20.0f);
	qc::VR_Reload_AmmoChanged (G->self);
	r = qc::VR_Reload_TestTake (19.0f, 1.0f, QS ("take")).ofs ();
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 19.0f;
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("load: magazine %g (want 1), the hand empty, 19 shells"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 7.0f))
			break;
		qc::VR_Reload_Take (qk::cVR_MainHand);
		r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		if (r != G->world.ofs ())
		{
			qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
		}
		k = k + 1.0f;
	}
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 12.0f;
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("loaded until full: magazine %g (want 8), %g shells (want 12)"), F (OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	r = qc::VR_Reload_TestTake (11.0f, 1.0f, QS ("take with the gun full")).ofs ();
	t0 = !qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r;
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("the full gun takes nothing: the shell stays in the hand"));
	t0 = qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->ammo_shells == 12.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	bi::sprintf (QS ("put back: %g shells (want 12), the hand empty"), self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	r = qc::VR_Reload_TestTake (11.0f, 1.0f, QS ("take to drop")).ofs ();
	qc::VR_Carry_Release (qk::cVR_MainHand, Ent (r));
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == world && r.classname == VR_RELOAD_CLASS &&
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	t0 = I (OFS_RETURN) == G->world.ofs ();
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (r)->classname, G->VR_RELOAD_CLASS_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (r)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 11.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (r)->flags & (int)qk::FL_FORCEGRABBABLE);
	}
	t0 = (t0 && t1) && E (r)->solid != qk::SOLID_NOT;
	bi::sprintf (QS ("dropped: lying about (force grabbable), %g shells (want 11: it is out of the pouch)"),
	             self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Reload_Check (qc::VR_Forcegrab_IsEligible (Ent (r)), QS ("the force grab finds it eligible"));
	qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (r));
	qc::VR_Reload_Check (float (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r), QS ("taken again by hand"));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	t0 = self->ammo_shells == 12.0f;
	bi::sprintf (QS ("and put back: %g shells (want 12)"), self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_reload_shell_pairs"), QS ("1"));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 7.0f);
	r = qc::VR_Reload_TestTake (11.0f, 1.0f, QS ("one place left in the tube: a single shell, not a pair")).ofs ();
	// VR_Reload_Check(r.model == VR_RELOAD_SHELL, "the single shell's model");
	qc::VR_Reload_Check (float (QCPP_SEQ (E (r)->model, G->VR_RELOAD_SHELL_)), QS ("the single shell's model"));
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("the single shell into the gun with one place: magazine %g (want 8)"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	self.set (&qfields::ammo_shells, 12.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 6.0f);
	r = qc::VR_Reload_TestTake (10.0f, 2.0f, QS ("take a taped pair")).ofs ();
	// VR_Reload_Check(r.model == VR_RELOAD_PAIR, "the pair's model");
	qc::VR_Reload_Check (float (QCPP_SEQ (E (r)->model, G->VR_RELOAD_PAIR_)), QS ("the pair's model"));
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("a pair into a gun with two places: magazine %g (want 8), the hand empty"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	r = qc::VR_Reload_TestTake (8.0f, 2.0f, QS ("a pair with two places")).ofs ();
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 7.0f);
	t0 = !qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// r.vr_ammo_count == 1 && r.model == VR_RELOAD_SHELL,
		t1 = E (r)->vr_ammo_count == 1.0f;
	}
	t0 = (t0 && t1) && QCPP_SEQ (E (r)->model, G->VR_RELOAD_SHELL_);
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("a pair into a gun with one place: magazine %g (want 8), one shell left in the hand"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	t0 = self->ammo_shells == 9.0f;
	bi::sprintf (QS ("the pair's other shell put back: %g shells (want 9)"), self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	self.set (&qfields::ammo_shells, 11.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	r = qc::VR_Reload_TestTake (9.0f, 2.0f, QS ("another pair")).ofs ();
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f;
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("both into the gun: magazine %g (want 2)"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	self.set (&qfields::ammo_shells, 1.0f);
	r = qc::VR_Reload_TestTake (0.0f, 1.0f, QS ("one shell left: a single one, not a pair")).ofs ();
	qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	bi::cvar_set (QS ("vr_reload_shell_pairs"), QS ("0"));
	qc::VR_Reload_TestTake (0.0f, 0.0f, QS ("the empty pouch gives nothing"));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_SUPER_SHOTGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 0.0f);
	r = qc::VR_Reload_TestTake (9.0f, 1.0f, QS ("the super shotgun: shells all the same")).ofs ();
	t0 = !qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("the super shotgun doesn't take them by hand"));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f, 0.0f);
	self.set (&qfields::ammo_nails, 30.0f);
	qc::VR_Reload_PlayerFrame ();
	t0 = self->vr_pouch_kind == 2.0f;
	if (QI (t0))
	{
		t1 = self->vr_pouch_count == 30.0f;
	}
	t0 = t0 && t1;
	bi::sprintf (QS ("the pouch shows nailgun magazines (kind %g, want 2), 30 nails (%g)"),
	             self->vr_pouch_kind,
	             self->vr_pouch_count);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	qc::VR_Reload_PlayerFrame ();
	r = qc::VR_Reload_TestTakeMag (6.0f, 24.0f, QS ("empty hands: the last kind, a nailgun magazine")).ofs ();
	qc::VR_Reload_Check (float (E (r)->vr_ammo_wid == WID_NAILGUN), QS ("a nailgun's magazine"));
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_AXE, 0.0f, 0.0f);
	qc::VR_Reload_PlayerFrame ();
	r = qc::VR_Reload_TestTakeMag (6.0f, 24.0f, QS ("an axe in the other hand: the last kind still")).ofs ();
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 0.0f);
	qc::VR_Reload_PlayerFrame ();
	t0 = self->vr_pouch_kind == 1.0f;
	if (QI (t0))
	{
		t1 = self->vr_pouch_count == 10.0f;
	}
	t0 = t0 && t1;
	bi::sprintf (QS ("back to shells: kind %g, %g shells"), self->vr_pouch_kind, self->vr_pouch_count);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	qc::VR_Reload_PlayerFrame ();
	r = qc::VR_Reload_TestTake (9.0f, 1.0f, QS ("empty hands after the super shotgun: a shell")).ofs ();
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VR_Reload_MagSelfTest ();
	qc::VR_Reload_SsgSelfTest ();
	bi::cvar_set (QS ("vr_reload_ssg_break"), QS ("0"));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f, 0.0f);
	bi::cvar_set (QS ("vr_reload_mode"), QS ("2"));
	t0 = !qc::VR_Reload_ManualFor (WID_SHOTGUN);
	if (QI (t0))
	{
		t1 = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand) < 0.0f;
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("hip holsters: the shotgun doesn't load by hand"));
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 2.0f;
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("hip holsters: the holster reload fills it (magazine %g, %g shells; want 8, 2)"),
	             F (OFS_RETURN),
	             self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	{
		// noreloadbtn (his words 2026-12-03: "We want the simple reload mode to basically require the players to bring
		// their weapons to their holsters to reload them ... there should be no manual reload button whatsoever"): the
		// hand's frame (DoHandImpl) with both grips held and the off hand's old reload bit (1 << 6) set, as a reload
		// button held did: away from any holster nothing reloads; at the left hip holster it does; Immersive's shotgun
		// never (loaded by hand).
		const float bitsWas = self->vrbits0;
		const float held = 2.0f + 4.0f + 8.0f + 16.0f + 64.0f; // both grips held and before, the old reload bit
		const auto handAt = [&] (float hotspot)
		{
			self.set (&qfields::vrbits0, held);
			qc::VRSetEntWeaponClip (G->self, 0.0f, 0.0f);
			self.set (&qfields::ammo_shells, 10.0f);
			qc::DoHandImpl (G->self, 0.0f, 4.0f, 0.0f, 0.0f, hotspot, 0.0f);
			self.set (&qfields::vrbits0, bitsWas);
		};
		handAt (0.0f);
		qc::VR_Reload_Check (float (qc::VRGetEntWeaponClip (G->self, 0.0f) == 0.0f && self->ammo_shells == 10.0f &&
		                            self->weapon2 == 4.0f),
		                     Str::engine ("simple: the old reload button's bit held away from a holster reloads nothing"));
		handAt (5.0f);
		qc::VR_Reload_Check (float (qc::VRGetEntWeaponClip (G->self, 0.0f) == 8.0f && self->ammo_shells == 2.0f),
		                     Str::engine ("simple: the shotgun held at the left hip holster reloads"));
		bi::cvar_set (QS ("vr_reload_mode"), QS ("3"));
		handAt (5.0f);
		qc::VR_Reload_Check (float (qc::VRGetEntWeaponClip (G->self, 0.0f) == 0.0f && self->ammo_shells == 10.0f),
		                     Str::engine ("immersive: the shotgun at the hip holster with the old bit held stays empty"));
	}
	bi::cvar_set (QS ("vr_reload_mode"), QS ("3"));
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 10.0f;
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("immersive: no holster or button reload for the shotgun"));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 0.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("immersive: the super shotgun reloads as before (magazine %g, want 2)"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_nails, 50.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	if (QI (t0))
	{
		t1 = self->ammo_nails == 50.0f;
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("immersive: no holster or button reload for the nailgun (magazines)"));
	bi::cvar_set (QS ("vr_reload_mode"), QS ("2"));
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f;
	if (QI (t0))
	{
		t1 = !qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand);
	}
	t0 = t0 && t1;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("hip holsters: the nailgun reloads at a holster as before (magazine %g, want 24), no magazines"),
	             F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_reload_mode"), QS ("0"));
	t0 = !qc::VRIsWeaponReloadingEnabledFor (self, G->self, qk::cVR_OffHand);
	if (QI (t0))
	{
		t1 = !qc::VR_Reload_Immersive ();
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("off: no magazines"));
	bi::cvar_set (QS ("vr_reload_mode"), QS ("2"));
	bi::cvar_set (QS ("vr_reload_mode_shot"), QS ("3"));
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_NAILGUN) && VR_Reload_Immersive(),
	t0 = qc::VR_Reload_ManualFor (WID_SHOTGUN);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Reload_ManualFor (6.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Reload_Immersive ();
	}
	qc::VR_Reload_Check (float (t0 && F (OFS_RETURN)),
	                     QS ("override: the shotgun (3) loads by hand, the nailgun follows the global (2)"));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_nails, 50.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f;
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("override: the nailgun reloads at the hip (magazine %g, want 24)"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_shells, 10.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 10.0f;
	}
	qc::VR_Reload_Check (float (t0 && t1), QS ("override: no holster reload for the shotgun (by hand)"));
	bi::cvar_set (QS ("vr_reload_mode"), QS ("3"));
	bi::cvar_set (QS ("vr_reload_mode_shot"), QS ("-1"));
	bi::cvar_set (QS ("vr_reload_mode_nail"), QS ("2"));
	bi::cvar_set (QS ("vr_reload_mode_sshot"), QS ("0"));
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_NAILGUN) && !VRIsWeaponReloadingEnabledForWeapon(self, WID_SUPER_SHOTGUN),
	t0 = qc::VR_Reload_ManualFor (WID_SHOTGUN);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Reload_ManualFor (6.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VRIsWeaponReloadingEnabledForWeapon (G->self, 5.0f);
	}
	qc::VR_Reload_Check (float (t0 && t1),
	                     QS ("override: global 3, the shotgun follows it, the nailgun (2) at the hip, the super shotgun (0) off"));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, 0.0f);
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f && !qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand);
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (QS ("override: the nailgun (2) reloads at the hip, no magazine (magazine %g)"), F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_reload_mode_nail"), QS ("-1"));
	bi::cvar_set (QS ("vr_reload_mode_sshot"), QS ("-1"));
	bi::cvar_set (QS ("vr_reload_mode"), QS ("0"));
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SHOTGUN, 0.0f, 0.0f);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	self.set (&qfields::ammo_shells, 20.0f);
	qc::VR_Reload_AmmoChanged (G->self);
	bi::cvar_set (QS ("vr_reload_mode"), Str (QI (bi::ftos (mode).bits ())));
	bi::cvar_set (QS ("vr_reload_shell_pairs"), Str (QI (bi::ftos (pairs).bits ())));
	bi::cvar_set (QS ("vr_reload_ssg_break"), Str (QI (bi::ftos (ssgBreak).bits ())));
	qc::VR_Test_Verdict ();
}

// vr_reload_test.qc:522
void VR_Reload_TestLoosePlace (float xHow)
{
	QCPP_FN (VR_Reload_TestLoosePlace);
	const Ent self = game::self ();
	int t3;
	// float w = VRGetEntWeapon(self, cVR_OffHand);
	float w = (self->weapon * 0.0f) + self->weapon2;
	float aid = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
	if ((aid < 0.0f) || qveq (self->offloadportaxis, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::bprint (QS ("reload: the off hand holds no gun that loads by hand (or no load point from the engine)\n"));
		return;
	}
	float wid = qc::VR_Reload_UsesMag (w) != 0.0f ? w : 0.0f;
	float front = qc::VR_Reload_IsFront (game::self (), w) != 0.0f ? w : 0.0f;
	float n = w == WID_SUPER_SHOTGUN ? 2.0f : 1.0f;
	if (wid != 0.0f)
	{
		t3 = QI (qc::WeaponIdToBaseClipSize (w));
		n = qbi::min_ (QF (t3), qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid));
	}
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, aid, 0.0f - n);
	qc::VR_Reload_AmmoChanged (G->self);
	glm::vec3 axis = self->offloadportaxis;
	glm::vec3 face = self->offloadportface;
	glm::vec3 port = self->offloadportpos;
	glm::vec3 perp = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (xHow == 1.0f)
	{
		perp = qc::VR_Cross (axis, face);
		if (qbi::vlen (perp) < 0.200000003f)
		{
			perp = qc::VR_Cross (axis, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		if (qbi::vlen (perp) < 0.200000003f)
		{
			perp = qc::VR_Cross (axis, glm::vec3 (1.0f, 0.0f, 0.0f));
		}
		axis = qbi::normalize (perp);
	}
	if (xHow == 4.0f)
	{
		axis = axis * -1.0f;
	}
	if (xHow == 2.0f)
	{
		axis.z = 0.0f;
		axis = wid != 0.0f ? glm::vec3 (0.0f, 0.0f, 1.0f) : qbi::normalize (axis);
	}
	glm::vec3 ang = bi::vectoangles (axis);
	if (wid != 0.0f)
	{
		// (a magazine's feed end is its +z)
		ang.x = ang.x - 90.0f;
	}
	glm::vec3 at = port + (face * 8.0f);
	switch (qcpp_case (xHow))
	{
		case 1:
			// (right at the load point, still: only the way it lies keeps it out)
			at = port + face;
			break;
		case 2:
			bi::traceline (port, port - glm::vec3 (0.0f, 0.0f, 300.0f), 1.0f, G->self);
			at = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f);
			break;
		case 3:
			at = port + glm::vec3 (0.0f, 0.0f, 8.0f);
			break;
	}
	if (xHow == 4.0f)
	{
		at = port + (face * 8.0f);
	}
	G->vr_reload_make_front = front;
	int r = qc::VR_Reload_MakeRound (wid, aid, n, at, ang).ofs ();
	if ((wid && (xHow != 2.0f)) || front)
	{
		// (placed by its top, its butt)
		glm::vec3 v0 = E (r)->origin;
		bi::setorigin (Ent (r), v0 + (at - qc::VR_Reload_RoundRef (Ent (r))));
	}
	if ((xHow == 0.0f) || (xHow == 4.0f))
	{
		Ent (r).set (&qfields::velocity, face * -200.0f);
	}
	Ent (r).set (&qfields::flags, E (r)->flags - (float)((int)E (r)->flags & (int)qk::FL_ONGROUND));
	glm::vec3 ref = qc::VR_Reload_RoundRef (Ent (r));
	QSETV (OFS_RETURN, qc::VR_Reload_RoundAxis (Ent (r)));
	float lies = qdot (QV (OFS_RETURN), self->offloadportaxis);
	t3 = QI (qc::VR_Reload_Desc (Ent (r)).bits ());
	bi::bprint (
	    bi::sprintf (QS ("reload: %s placed loose (way %g): %.1f units from the load point, lying %.2f along its axis\n"),
	                 t3,
	                 xHow,
	                 qbi::vlen (ref - port),
	                 lies));
}

// vr_reload_test.qc:608
void VR_Reload_TestLooseReport (Ent self)
{
	QCPP_FN (VR_Reload_TestLooseReport);
	int r = qc::VR_Reload_NextRound (G->world).ofs ();
	while (frame.turn () && r)
	{
		if (E (r)->carry_player == G->world)
		{
			glm::vec3 ref = E (r)->vr_ammo_wid != 0.0f ? qc::VR_Reload_MagRef (Ent (r)) : E (r)->origin;
			int t0 = QI (qc::VR_Reload_Desc (Ent (r)).bits ());
			float t90 = qbi::vlen (ref - self->offloadportpos);
			float t1 = qdot (ref - self->offloadportpos, self->offloadportface);
			float t2 = t90;
			QSETV (OFS_RETURN, qc::VR_Reload_RoundAxis (Ent (r)));
			bi::bprint (
			    bi::sprintf (QS ("reload: loose %s %.1f units from the load point (%.1f out of its opening), lying %.2f along its axis, passing %g\n"),
			                 t0,
			                 t2,
			                 t1,
			                 qdot (QV (OFS_RETURN), self->offloadportaxis),
			                 E (r)->vr_ammo_pass));
		}
		r = qc::VR_Reload_NextRound (Ent (r)).ofs ();
	}
	bi::bprint (bi::sprintf (QS ("reload: the off hand's load point %v, its axis %v, its opening facing %v\n"),
	                         self->offloadportpos,
	                         self->offloadportaxis,
	                         self->offloadportface));
}

// vr_reload_test.qc:634
Ent VR_Reload_TestLyingGun (Ent self)
{
	QCPP_FN (VR_Reload_TestLyingGun);
	float t1 = F (80287); // (read before written on a path: the VM's slot)
	float ternary;
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int g_ = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && g_)
	{
		float t0 = E (g_)->weapon == WID_SUPER_SHOTGUN;
		if (QI (t0))
		{
			t1 = (float)((int)E (g_)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN);
		}
		float ssgOpen = t0 && t1;
		t0 = qc::VR_Reload_PropAmmoFor (Ent (g_)) >= 0.0f;
		if (QI (t0))
		{
			t1 = ssgOpen != 0.0f;
			if (QI (t1))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle);
				ternary = t1;
			}
			else
			{
				ternary = 0.0f;
			}
			bi::loadportof (Ent (g_), ternary);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			t1 = qbi::vlen (E (g_)->origin - self->origin) < bestDist;
		}
		if (t0 && t1)
		{
			best = g_;
			bestDist = qbi::vlen (E (g_)->origin - self->origin);
		}
		g_ = bi::find (Ent (g_), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	return Ent (best);
}

// vr_reload_test.qc:651
void VR_Reload_TestLying (float xStep)
{
	QCPP_FN (VR_Reload_TestLying);
	const Ent self = game::self ();
	glm::vec3 v0;
	if (xStep == 20.0f)
	{
		// float ow = VRGetEntWeapon(self, cVR_OffHand);
		float ow = (self->weapon * 0.0f) + self->weapon2;
		qc::DropWeaponInHand (self, G->self, qk::cVR_OffHand, ow, (self->weaponflags * 0.0f) + self->weaponflags2);
		bi::bprint (bi::sprintf (QS ("reload: the off hand's gun (%g) let go of\n"), ow));
		return;
	}
	int g_ = qc::VR_Reload_TestLyingGun (self).ofs ();
	if (!g_)
	{
		bi::bprint (QS ("reload: no gun lying about that loads by hand\n"));
		return;
	}
	if (xStep == 27.0f)
	{
		glm::vec3 inMag = E (g_)->loadportpos - (E (g_)->loadportaxis * 1.79999995f);
		float t90 = qbi::vlen (bi::shapenearest (Ent (g_), inMag, inMag) - inMag);
		bi::bprint (bi::sprintf (QS ("reload: the lying %s's body %g units from a point in its magazine (mag %g)\n"),
		                         E (g_)->netname.bits (),
		                         t90,
		                         float (!(float)((int)E (g_)->weaponflags & (int)qk::QVR_WPNFLAG_NOMAG))));
		return;
	}
	if (xStep == 23.0f)
	{
		int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn () && e)
		{
			bi::bprint (bi::sprintf (QS ("reload: lying %s (%g): clip %g mag %g open %g, "),
			                         E (e)->netname.bits (),
			                         E (e)->weapon,
			                         E (E (e)->weaponinst)->wi_clip,
			                         float (!(float)((int)E (e)->weaponflags & (int)qk::QVR_WPNFLAG_NOMAG)),
			                         float ((float)((int)E (e)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN) != 0.0f)));
			bi::bprint (bi::sprintf (QS ("load point %v (way in %v, opening %v)\n"),
			                         E (e)->loadportpos,
			                         E (e)->loadportaxis,
			                         E (e)->loadportface));
			e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		}
		return;
	}
	if (xStep == 22.0f)
	{
		int h = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		if (QCPP_ENOT (h) && qc::VRIsHandEmpty (G->self, qk::cVR_MainHand))
		{
			// (the pouch's last kind: run the step again to place it)
			qc::VR_Reload_Take (qk::cVR_MainHand);
			bi::bprint (QS ("reload: the main hand took a round from the pouch\n"));
			return;
		}
		if (QCPP_ENOT (h) || !qc::VR_Reload_IsRound (Ent (h)))
		{
			bi::bprint (QS ("reload: the main hand holds no round\n"));
			return;
		}
		glm::vec3 hang = bi::vectoangles (E (g_)->loadportaxis);
		if (E (h)->vr_ammo_wid != 0.0f)
		{
			// (a magazine's feed end is its +z)
			hang.x = hang.x - 90.0f;
		}
		Ent (h).set (&qfields::angles, hang);
		v0 = E (h)->origin;
		glm::vec3 v1 = E (g_)->loadportpos;
		bi::setorigin (Ent (h), v0 + (v1 - qc::VR_Reload_RoundRef (Ent (h))));
		int t92 = qc::VR_Reload_Desc (Ent (h)).id ();
		bi::bprint (bi::sprintf (QS ("reload: %s held at the lying %s's load point\n"), QF (t92), E (g_)->netname.bits ()));
		// (sysweap2: a round in a hand loads by the one free-gun loader, the in-hand code with that gun on the other hand)
		qc::reloadFreeLoad (1.0f, Ent (h));
		return;
	}
	float w = E (g_)->weapon;
	float aid = qc::VR_Reload_PropAmmoFor (Ent (g_));
	float wid = qc::VR_Reload_UsesMag (w) != 0.0f ? w : 0.0f;
	float n = w == WID_SUPER_SHOTGUN ? 2.0f : 1.0f;
	if (wid != 0.0f)
	{
		int t6 = QI (qc::WeaponIdToBaseClipSize (w));
		n = qbi::min_ (QF (t6), qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid));
	}
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, aid, 0.0f - n);
	qc::VR_Reload_AmmoChanged (G->self);
	glm::vec3 axis = E (g_)->loadportaxis;
	if (xStep == 24.0f)
	{
		axis = qc::VR_Cross (axis, E (g_)->loadportface);
		if (qbi::vlen (axis) < 0.200000003f)
		{
			axis = qc::VR_Cross (E (g_)->loadportaxis, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		axis = qbi::normalize (axis);
	}
	glm::vec3 ang = bi::vectoangles (axis);
	if (wid != 0.0f)
	{
		ang.x = ang.x - 90.0f;
	}
	glm::vec3 at = E (g_)->loadportpos + (E (g_)->loadportface * (xStep == 24.0f ? 1.0f : 8.0f));
	if (xStep == 26.0f)
	{
		at = E (g_)->loadportpos + glm::vec3 (0.0f, 0.0f, 6.0f);
	}
	G->vr_reload_make_front = qc::VR_Reload_IsFront (game::self (), w) != 0.0f ? w : 0.0f;
	int r = qc::VR_Reload_MakeRound (wid, aid, n, at, ang).ofs ();
	v0 = E (r)->origin;
	bi::setorigin (Ent (r), v0 + (at - qc::VR_Reload_RoundRef (Ent (r))));
	if (xStep == 21.0f)
	{
		Ent (r).set (&qfields::velocity, E (g_)->loadportface * -200.0f);
	}
	Ent (r).set (&qfields::flags, E (r)->flags - (float)((int)E (r)->flags & (int)qk::FL_ONGROUND));
	float t9 = qc::VR_Reload_Desc (Ent (r)).bits ();
	bi::bprint (bi::sprintf (QS ("reload: %s placed loose at the lying %s (%s)\n"),
	                         t9,
	                         E (g_)->netname.bits (),
	                         xStep == 21.0f ? QS ("tossed in").id ()
	                                        : (xStep == 26.0f ? QS ("dropped from above").id () : QS ("sideways").id ())));
}

// vr_reload_test.qc:755
glm::vec3 VR_Reload_TestBoxNearest (Ent e, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_FN (VR_Reload_TestBoxNearest);
	glm::vec3 lo = E (e)->origin + E (e)->mins;
	glm::vec3 hi = E (e)->origin + E (e)->maxs;
	glm::vec3 best = E (e)->origin;
	float bestDist = 100000.0f;
	float i = 0.0f;
	while (frame.turn () && (i <= 8.0f))
	{
		glm::vec3 p = xA + ((xB - xA) * (i / 8.0f));
		glm::vec3 q = p;
		q.x = qbi::max_ (lo.x, qbi::min_ (hi.x, p.x));
		q.y = qbi::max_ (lo.y, qbi::min_ (hi.y, p.y));
		q.z = qbi::max_ (lo.z, qbi::min_ (hi.z, p.z));
		if (qbi::vlen (q - p) < bestDist)
		{
			bestDist = qbi::vlen (q - p);
			best = q;
		}
		i = i + 1.0f;
	}
	return best;
}

// vr_reload_test.qc:777
float VR_Reload_TestSegDist (glm::vec3 xA, glm::vec3 xB, glm::vec3 xP)
{
	const FnFrame frame (fnum::VR_Reload_TestSegDist);
	float t0 = qdot (xP - xA, xB - xA);
	float t = qbi::max_ (0.0f, qbi::min_ (1.0f, t0 / qbi::max_ (0.00100000005f, qdot (xB - xA, xB - xA))));
	return qbi::vlen ((xA + ((xB - xA) * t)) - xP);
}

// vr_reload_test.qc:783
void VR_Reload_TestHeldShape (Ent self)
{
	QCPP_FN (VR_Reload_TestHeldShape);
	int held = qc::VR_Carry_Held (self, qk::cVR_MainHand).ofs ();
	if (!held)
	{
		bi::bprint (QS ("reload: the main hand holds no prop\n"));
		return;
	}
	glm::vec3 m0 = self->offloadportpos;
	glm::vec3 m1 = m0;
	// if(VR_Reload_HasMagBox(self, cVR_OffHand))
	if (qc::VR_Reload_HasMagBox (self, 0.0f) != 0.0f)
	{
		glm::vec3 v0 = qc::VR_Reload_MagBoxPos (self, qk::cVR_OffHand);
		m0 = v0 - qc::VR_Reload_MagBoxUp (self, qk::cVR_OffHand);
		v0 = qc::VR_Reload_MagBoxPos (self, qk::cVR_OffHand);
		m1 = v0 + qc::VR_Reload_MagBoxUp (self, qk::cVR_OffHand);
	}
	bi::shapenearest (Ent (held), m0, m1);
	float magShape = qc::VR_Reload_MagDist (self, qk::cVR_OffHand, QV (OFS_RETURN));
	QSETV (OFS_RETURN, qc::VR_Reload_TestBoxNearest (Ent (held), m0, m1));
	float magBox = qc::VR_Reload_MagDist (self, qk::cVR_OffHand, QV (OFS_RETURN));
	glm::vec3 b = self->offloadportpos;
	glm::vec3 m = self->offmuzzlepos;
	glm::vec3 p0 = b + ((m - b) * 0.600000024f);
	float barrelShape = qc::VR_Reload_TestSegDist (p0, m, bi::shapenearest (Ent (held), p0, m));
	float barrelBox = qc::VR_Reload_TestSegDist (p0, m, qc::VR_Reload_TestBoxNearest (Ent (held), p0, m));
	bi::bprint (
	    bi::sprintf (QS ("reload: the held %s from the magazine: shape %.2f box %.2f; from the barrels' front: shape %.2f box %.2f\n"),
	                 E (held)->model.bits (),
	                 magShape,
	                 magBox,
	                 barrelShape,
	                 barrelBox));
}

// vr_reload_test.qc:814
void VR_Reload_TestHeldAt (float xRight)
{
	QCPP_FN (VR_Reload_TestHeldAt);
	const Ent self = game::self ();
	float ternary;
	int ternary_77510, ternary_77511;
	int r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	if (((r == G->world.ofs ()) || !qc::VR_Reload_IsRound (Ent (r))) ||
	    qveq (self->offloadportaxis, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::bprint (QS ("reload: the main hand holds no round (or the off hand no gun with a load point)\n"));
		return;
	}
	glm::vec3 v0 = self->offloadportaxis;
	if (xRight != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	glm::vec3 axis = v0 * ternary;
	glm::vec3 ang = bi::vectoangles (axis);
	// if(r.vr_ammo_wid || r.model == VR_RELOAD_MULTI)
	if (E (r)->vr_ammo_wid || QCPP_SEQ (E (r)->model, G->VR_RELOAD_MULTI_))
	{
		// (a magazine's feed end is its +z; the multi-grenade's nose, progs/mervup.mdl's top)
		ang.x = ang.x - 90.0f;
	}
	Ent (r).set (&qfields::angles, ang);
	v0 = E (r)->origin;
	glm::vec3 v1 = self->offloadportpos;
	v1 = v1 - qc::VR_Reload_RoundRef (Ent (r));
	bi::setorigin (Ent (r), v0 + v1);
	Ent (r).set (&qfields::vr_ammo_full, 0.0f);
	int what = qc::VR_Reload_Desc (Ent (r)).id ();
	float gone = qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
	if (xRight != 0.0f)
	{
		ternary_77510 = QS ("the right way").id ();
	}
	else
	{
		ternary_77510 = QS ("the wrong way round").id ();
	}
	if (gone != 0.0f)
	{
		ternary_77511 = QS ("loaded").id ();
	}
	else
	{
		ternary_77511 = QS ("not loaded").id ();
	}
	bi::bprint (bi::sprintf (QS ("reload: %s held at the load point %s: %s\n"), what, ternary_77510, ternary_77511));
}

// vr_reload_test.qc:838
void VR_Reload_TestReinsert ()
{
	QCPP_FN (VR_Reload_TestReinsert);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	float old = qbi::cvar_hget (G->cvarh_vr_reload_reinsert_clearance);
	float oldTime = qbi::cvar_hget (G->cvarh_vr_reload_reinsert_time);
	qc::VR_Test_BeginFlags (QS ("reload reinsertion"), qk::VR_TEST_LOUD);
	qc::VR_Reload_TestSetup (self);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILGUN, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	self.set (&qfields::ammo_nails, 100.0f);
	qc::VR_Reload_PlayerFrame ();
	qc::VR_Reload_Take (qk::cVR_MainHand);
	int r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	if (r == G->world.ofs ())
	{
		bi::bprint (QS ("reload: FAIL reinsertion test needs immersive reloading\n"));
		return;
	}
	self.set (&qfields::offloadportpos, self->origin + glm::vec3 (0.0f, 0.0f, 80.0f));
	float k = 0.0f;
	while (frame.turn () && (k < 4.0f))
	{
		float extra = k == 0.0f ? -2.0f : (k == 1.0f ? 0.0f : (k == 2.0f ? 4.0f : 10.0f));
		bi::cvar_set (QS ("vr_reload_reinsert_clearance"), Str (QI (bi::ftos (extra).bits ())));
		// float reach = VR_Reload_PortRadius(WID_NAILGUN) + VR_Reload_MagRadius(r.vr_ammo_wid);
		F (OFS_RETURN) = qc::VR_Reload_PortRadius (6.0f);
		t0 = QI (F (OFS_RETURN));
		float reach = QF (t0) + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
		float boundary = reach + qbi::max_ (0.0f, extra);
		glm::vec3 desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary - 0.00999999978f));
		v0 = E (r)->origin + desired;
		bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
		Ent (r).set (&qfields::vr_ammo_fresh, 1.0f);
		// (just out: Reinsertion Delay not gone)
		Ent (r).set (&qfields::vr_ammo_fresh_at, G->time);
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		bi::sprintf (QS ("clearance %g: held just inside stays fresh"), extra);
		qc::VR_Reload_Check (E (r)->vr_ammo_fresh, Str (QI (F (OFS_RETURN))));
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary + 0.00999999978f));
		v0 = E (r)->origin + desired;
		bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		t0 = QI (!E (r)->vr_ammo_fresh);
		bi::sprintf (QS ("clearance %g: held just outside rearms"), extra);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_contact_leniency)));
		t0 = QI (QF (t0) * qc::VRMetersToUnits ());
		float lenient = QF (t0) / 100.0f;
		boundary = (reach + (2.0f * lenient)) + qbi::max_ (0.0f, extra);
		Ent (r).set (&qfields::vr_ammo_fresh_from, G->self);
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_eject_cooldown));
		Ent (r).set (&qfields::vr_ammo_fresh_at, (G->time - F (OFS_RETURN)) - 1.0f);
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary - 0.00999999978f));
		v0 = E (r)->origin + desired;
		bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
		t0 = QI (!qc::VR_Reload_FreshLeft (self, Ent (r)));
		bi::sprintf (QS ("clearance %g: loose inside stays fresh"), extra);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary + 0.00999999978f));
		v0 = E (r)->origin + desired;
		bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
		F (OFS_RETURN) = qc::VR_Reload_FreshLeft (self, Ent (r));
		t0 = QI (F (OFS_RETURN));
		bi::sprintf (QS ("clearance %g: loose outside rearms"), extra);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		k = k + 1.0f;
	}
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_SUPER_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_SUPER_NAILGUN, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	self.set (&qfields::loadportpos, self->offloadportpos + glm::vec3 (120.0f, 0.0f, 0.0f));
	v0 = E (r)->origin + self->loadportpos;
	bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
	qc::VR_Reload_Check (float (!qc::VR_Reload_FreshLeft (self, Ent (r))),
	                     QS ("loose: clearing one gun cannot rearm inside the other gun"));
	bi::setorigin (Ent (r), E (r)->origin + glm::vec3 (0.0f, 0.0f, 120.0f));
	Ent (r).set (&qfields::vr_ammo_fresh_at, G->time + 1.0f);
	qc::VR_Reload_Check (float (!qc::VR_Reload_FreshLeft (self, Ent (r))),
	                     QS ("loose: spatial clearance does not bypass eject cooldown"));
	bi::cvar_set (QS ("vr_reload_reinsert_clearance"), QS ("4"));
	// float reach2 = VR_Reload_PortRadius(WID_NAILGUN) + VR_Reload_MagRadius(r.vr_ammo_wid);
	F (OFS_RETURN) = qc::VR_Reload_PortRadius (6.0f);
	t0 = QI (F (OFS_RETURN));
	float reach2 = QF (t0) + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
	v0 = E (r)->origin + self->offloadportpos;
	v0 = v0 + (glm::vec3 (1.0f, 0.0f, 0.0f) * (reach2 + 2.0f));
	bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
	float j = 0.0f;
	while (frame.turn () && (j < 3.0f))
	{
		float delay = j == 2.0f ? 0.0f : 0.25f;
		float ago = j == 0.0f ? 0.200000003f : 0.300000012f;
		// (not ftos: one decimal, 0.25 -> 0.2)
		bi::sprintf (QS ("%g"), delay);
		bi::cvar_set (QS ("vr_reload_reinsert_time"), Str (QI (F (OFS_RETURN))));
		Ent (r).set (&qfields::vr_ammo_fresh, 1.0f);
		Ent (r).set (&qfields::vr_ammo_fresh_at, G->time - ago);
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		float rearmed = !E (r)->vr_ammo_fresh;
		t0 = QI (rearmed == (j == 1.0f));
		bi::sprintf (QS ("delay %g, out %g s ago, kept close: %s"),
		             delay,
		             ago,
		             rearmed != 0.0f ? QS ("may seat").id () : QS ("stays fresh").id ());
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		j = j + 1.0f;
	}
	bi::sprintf (QS ("%g"), oldTime);
	bi::cvar_set (QS ("vr_reload_reinsert_time"), Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_reload_reinsert_clearance"), Str (QI (bi::ftos (old).bits ())));
	qc::VR_Hand_Release (G->self, qk::cVR_MainHand, QS ("test"));
	Ent (r).set (&qfields::carry_player, G->world);
	bi::remove (Ent (r));
	qc::VR_Test_Verdict ();
}

// vr_reload_test.qc:923
void VR_Reload_TestMagNails ()
{
	QCPP_ENTERF (1509);
	qc::VR_Test_BeginFlags (QS ("reload magnails"), qk::VR_TEST_LOUD);
	qc::VR_Reload_TestSetup (game::self ());
	float i = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(i < 4.0f))
			break;
		float w = i == 0.0f ? WID_NAILPISTOL : (i == 1.0f ? WID_NAILGUN : (i == 2.0f ? WID_SUPER_NAILGUN : WID_LIGHTNING));
		qc::VR_WeaponUtil_EntAddWeapon (G->self, w);
		float full = qc::WeaponIdToBaseClipSize (w);
		float k = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k < 3.0f))
				break;
			float n = k == 0.0f ? 0.0f : (k == 1.0f ? 1.0f : full);
			float want = w == WID_LIGHTNING ? 0.0f : 2.0f - k;
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, w, 0.0f, n);
			// entity r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', cVR_MainHand, "test nails");
			int r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), qk::cVR_MainHand, QS ("test nails"))
			            .ofs ();
			float held = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r;
			float inHand = E (r)->frame;
			// (as letting go anywhere: step 3)
			qc::VR_Carry_Release (qk::cVR_MainHand, Ent (r));
			float t0 = held && (inHand == want) && (E (r)->frame == want) && (E (r)->vr_ammo_count == n);
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (w).id ();
			bi::sprintf (QS ("%s's magazine of %g: in the hand frame %g, let go of %g (want %g)"),
			             F (OFS_RETURN),
			             n,
			             inHand,
			             E (r)->frame,
			             want);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::remove (Ent (r));
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, w, 0.0f, n);
			// r = VR_Reload_Eject(self, cVR_OffHand, '0 0 -40', -1, "test nails");
			r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, -40.0f), -1.0f, QS ("test nails")).ofs ();
			t0 = E (r)->frame == want;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (w).id ();
			bi::sprintf (QS ("%s's magazine of %g ejected loose: frame %g (want %g)"), F (OFS_RETURN), n, E (r)->frame, want);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::remove (Ent (r));
			k = k + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_Reload_TestSetup (game::self ());
	qc::VR_Test_Verdict ();
	QCPP_LEAVE ();
	return;
}

// vr_reload_test.qc:962
void VR_Reload_MagNailsLayAt (glm::vec3 xAt, float xYaw)
{
	QCPP_ENTERF (1510);
	bi::makevectors (xYaw * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 fwd = G->v_forward;
	glm::vec3 right = G->v_right;
	float i = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(i < 3.0f))
			break;
		float w = i == 0.0f ? WID_NAILPISTOL : (i == 1.0f ? WID_NAILGUN : WID_SUPER_NAILGUN);
		float k = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k < 3.0f))
				break;
			float n = k == 0.0f ? qc::WeaponIdToBaseClipSize (w) : 1.0f - (k - 1.0f);
			glm::vec3 v0 = (xAt + ((right * (i - 1.0f)) * 10.0f)) + ((fwd * k) * 8.0f);
			int r = qc::VR_Reload_MakeRound (w, qk::AID_NAILS, n, v0, xYaw * glm::vec3 (0.0f, 1.0f, 0.0f)).ofs ();
			int t90 = qc::WeaponIdToWeaponName (w).id ();
			bi::bprint (bi::sprintf (QS ("reload: laid out a %s magazine of %g (frame %g)\n"), QF (t90), n, E (r)->frame));
			k = k + 1.0f;
		}
		i = i + 1.0f;
	}
	QCPP_LEAVE ();
	return;
}

// vr_reload_test.qc:984
void VR_Reload_TestMagNailsLayout (Ent self)
{
	QCPP_FN (VR_Reload_TestMagNailsLayout);
	bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	qc::VR_Reload_MagNailsLayAt ((self->origin + (G->v_forward * 36.0f)) + glm::vec3 (0.0f, 0.0f, -12.0f), self->v_angle.y);
}

// vr_reload_test.qc:993
void VR_Reload_MagNailsLayout (Ent self)
{
	QCPP_FN (VR_Reload_MagNailsLayout);
	float ternary;
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	glm::vec3 v0 = self->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
	if (p)
	{
		ternary = E (p)->v_angle.y;
	}
	else
	{
		ternary = self->angles.y;
	}
	qc::VR_Reload_MagNailsLayAt (v0, ternary);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_reload_test.qc:1005
void VR_Reload_TestMagNailsLying ()
{
	QCPP_ENTERF (1513);
	float ternary;
	float n = 0.0f;
	float wrong = 0.0f;
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	int r = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	for (;;)
	{
		QCPP_LOOP ();
		if (!r)
			break;
		n = n + 1.0f;
		float want = qc::VR_Reload_MagNailFrame (E (r)->vr_ammo_wid, E (r)->vr_ammo_count);
		if (E (r)->frame != want)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		wrong = wrong + ternary;
		bi::bprint (bi::sprintf (QS ("reload: lying %s, %g rounds, frame %g (want %g)\n"),
		                         E (r)->model.bits (),
		                         E (r)->vr_ammo_count,
		                         E (r)->frame,
		                         want));
		// r = find(r, classname, VR_RELOAD_MAGCLASS);
		r = bi::find (Ent (r), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	bi::bprint (bi::sprintf (QS ("reload magnails lying: %g magazines, %g wrong\n"), n, wrong));
	QCPP_LEAVE ();
	return;
}

// vr_reload_test.qc:1026
void VR_Reload_TestMagForceGrab (Ent self)
{
	QCPP_FN (VR_Reload_TestMagForceGrab);
	qc::VR_Test_BeginFlags (QS ("reload magforcegrab"), qk::VR_TEST_LOUD);
	// makeforward(VRGetHandRot(cVR_MainHand));
	bi::makeforward ((self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector spot = VRGetHandPos(cVR_MainHand) + v_forward * 48;
	glm::vec3 spot = ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) + (G->v_forward * 48.0f);
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	int r = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	while (frame.turn () && r)
	{
		float eligible = qc::VR_Forcegrab_IsEligible (Ent (r));
		glm::vec3 was = E (r)->origin;
		bi::setorigin (Ent (r), spot);
		int picked = qc::VR_Forcegrab_FindTarget (self, qk::cVR_MainHand).ofs ();
		bi::setorigin (Ent (r), was);
		float want = E (r)->vr_ammo_count > 0.0f;
		float t0 = eligible == want && (picked == r) == want;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (r)->vr_ammo_wid).id ();
		bi::sprintf (QS ("%s magazine of %g lying: force grab %g, picked when aimed at %g (want %g)"),
		             F (OFS_RETURN),
		             E (r)->vr_ammo_count,
		             eligible,
		             float (picked == r),
		             want);
		qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
		// r = find(r, classname, VR_RELOAD_MAGCLASS);
		r = bi::find (Ent (r), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	qc::VR_Test_Verdict ();
}

// vr_reload_test.qc:1068
void VR_Reload_TestPouchCatchWatch ()
{
	QCPP_FN (VR_Reload_TestPouchCatchWatch);
	float t0;
	int p = E (G->self)->owner.ofs ();
	if (G->vr_rt_pc_settle > 0.0f)
	{
		G->vr_rt_pc_settle = G->vr_rt_pc_settle + -1.0f;
		if (G->vr_rt_pc_settle == 0.0f)
		{
			const SelfScope selfScope {Ent (p)};
			qc::VR_Reload_TestPouchCatchEject ();
		}
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	int r = G->vr_rt_pc_mag.ofs ();
	float c = G->vr_rt_pc_case;
	// (removed)
	float gone = !E (r)->modelindex;
	float past = !gone &&
	             (E (r)->origin.z < (E (p)->ammopouchpos.z - 12.0f) || (float)((int)E (r)->flags & (int)qk::FL_ONGROUND));
	float late = G->time > (G->vr_rt_pc_at + 3.0f);
	if (c == 5.0f)
	{
		past = 0.0f;
		// (held: a counted moment for the frames to see the hand has it)
		late = G->time > (G->vr_rt_pc_at + 0.200000003f);
	}
	if (!QI (gone))
	{
		F (OFS_RETURN) = qc::VR_Reload_PouchDist (Ent (p), E (r)->origin);
		G->vr_rt_pc_near = qbi::min_ (G->vr_rt_pc_near, F (OFS_RETURN));
		G->vr_rt_pc_vz = qbi::min_ (G->vr_rt_pc_vz, E (r)->velocity.z);
	}
	if ((!gone) && (!past) && !late)
	{
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	float now = E (p)->ammo_nails;
	switch (qcpp_case (c))
	{
		case 0:
			t0 = gone && (now == (G->vr_rt_pc_before + 24.0f));
			bi::sprintf (QS ("with rounds: into the pouch (gone %g), reserve %g -> %g; out %.1f from it, came within %.1f, fell at %.0f"),
			             gone,
			             G->vr_rt_pc_before,
			             now,
			             G->vr_rt_pc_from,
			             G->vr_rt_pc_near,
			             G->vr_rt_pc_vz);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			break;
		case 1:
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (QS ("empty: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			break;
		case 2:
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (QS ("option off: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::cvar_set (QS ("vr_reload_pouch_catch"), QS ("1"));
			break;
		case 3:
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (QS ("reserve full: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			break;
		case 4:
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (QS ("40 units aside: falls past (past %g), reserve %g -> %g"), past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			break;
		default:
			t0 = !gone && E (r)->vr_ammo_ejected_by == G->world;
			bi::sprintf (QS ("taken by a hand: no longer falling in (gone %g)"), gone);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			if (!gone && qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs () == r)
			{
				qc::VR_Hand_Release (Ent (p), qk::cVR_OffHand, QS ("test"));
			}
			break;
	}
	if (!QI (gone))
	{
		qc::VR_Carry_Forget (Ent (r));
		bi::remove (Ent (r));
	}
	G->vr_rt_pc_case = c + 1.0f;
	{
		const SelfScope selfScope2 {Ent (p)};
		qc::VR_Reload_TestPouchCatchNext ();
	}
	if (G->vr_rt_pc_watch != G->world)
	{
		G->vr_rt_pc_watch.set (&qfields::nextthink, G->time);
	}
}

// vr_reload_test.qc:1152
void VR_Reload_TestPouchCatchNext ()
{
	QCPP_FN (VR_Reload_TestPouchCatchNext);
	const Ent self = game::self ();
	float ternary_77501;
	float c = G->vr_rt_pc_case;
	if (c > 5.0f)
	{
		bi::remove (G->vr_rt_pc_watch);
		G->vr_rt_pc_watch = G->world;
		qc::VR_Test_Verdict ();
		return;
	}
	qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILGUN);
	qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_NAILGUN, 0.0f, c == 1.0f ? 0.0f : 24.0f);
	if (c == 3.0f)
	{
		float t90 = qc::WeaponIdToAmmoId (WID_NAILGUN, 0.0f);
		ternary_77501 = qc::VR_MaxAmmo (G->self, t90);
	}
	else
	{
		ternary_77501 = 50.0f;
	}
	self.set (&qfields::ammo_nails, ternary_77501);
	qc::VR_Reload_AmmoChanged (G->self);
	if (c == 2.0f)
	{
		bi::cvar_set (QS ("vr_reload_pouch_catch"), QS ("0"));
	}
	G->vr_rt_pc_before = self->ammo_nails;
	glm::vec3 above = (self->ammopouchpos + self->ammopouchz) + glm::vec3 (0.0f, 0.0f, 14.0f);
	if (c == 4.0f)
	{
		above = above + (qbi::normalize (self->ammopouchy) * 40.0f);
	}
	bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main %g %g %g\n"), above.x, above.y, above.z));
	G->vr_rt_pc_mag = G->world;
	// (frames for the mock hand to be there)
	G->vr_rt_pc_settle = 12.0f;
}

// vr_reload_test.qc:1182
void VR_Reload_TestPouchCatchEject ()
{
	QCPP_FN (VR_Reload_TestPouchCatchEject);
	const Ent self = game::self ();
	G->vr_rt_pc_at = G->time;
	G->vr_rt_pc_near = 999999.0f;
	G->vr_rt_pc_vz = 0.0f;
	int r = qc::VR_Reload_Eject (G->self, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, -1.0f), -1.0f, QS ("test")).ofs ();
	G->vr_rt_pc_mag = Ent (r);
	G->vr_rt_pc_from = qbi::vlen (E (r)->origin - self->ammopouchpos);
	if (G->vr_rt_pc_case == 5.0f)
	{
		// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
		qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (r));
	}
}

// vr_reload_test.qc:1197
void VR_Reload_TestPouchCatch ()
{
	QCPP_FN (VR_Reload_TestPouchCatch);
	const Ent self = game::self ();
	qc::VR_Test_BeginFlags (QS ("pouchcatch"), qk::VR_TEST_LOUD);
	qc::VR_Reload_Check (float (qvne (self->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f))), QS ("the pouch is reported"));
	G->vr_rt_pc_case = 0.0f;
	G->vr_rt_pc_watch = Ent (bi::spawn ().ofs ());
	G->vr_rt_pc_watch.set (&qfields::owner, G->self);
	G->vr_rt_pc_watch.set (&qfields::think, game::Fn (fnum::VR_Reload_TestPouchCatchWatch));
	G->vr_rt_pc_watch.set (&qfields::nextthink, G->time);
	qc::VR_Reload_TestPouchCatchNext ();
}

// vr_reload_test.qc:1216
void VR_Reload_TestStartGun (Ent self, float xStep)
{
	QCPP_FN (VR_Reload_TestStartGun);
	float t9;
	int p = self.ofs ();
	float full = qc::WeaponIdToBaseClipSize (WID_SHOTGUN);
	float reserve = 25.0f - full;
	qc::VR_Test_BeginFlags (QS ("startgun"), qk::VR_TEST_LOUD);
	float hw = qc::getHolsterWeapon (self, qk::QVR_HS_RIGHT_HIP_HOLSTER);
	int hinst = qc::VRGetEntHolsterWeaponInst (Ent (p), qk::QVR_HS_RIGHT_HIP_HOLSTER).ofs ();
	float hclip = hinst ? E (hinst)->wi_clip : -1.0f;
	// float mw = VRGetEntWeapon(p, cVR_MainHand);
	float mw = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	float mclip = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
	float t2 = qc::VR_FlatPlay (Ent (p));
	F (OFS_RETURN) = bi::clientpref (Ent (p), G->cvarh_vr_flat_holsters);
	qc::VR_Test_Print (
	    Str (QI (bi::sprintf (QS ("startgun: step %g: flat %g holsters %g; "), xStep, t2, F (OFS_RETURN)).bits ())));
	// mw, mclip, VRGetEntWeapon(p, cVR_OffHand), p.ammo_shells));
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("holster 3 weapon %g clip %g; main hand weapon %g clip %g; off hand weapon %g; shells %g\n"),
	                 hw,
	                 hclip,
	                 mw,
	                 mclip,
	                 (E (p)->weapon * 0.0f) + E (p)->weapon2,
	                 E (p)->ammo_shells)
	        .bits ())));
	if (xStep == 45.0f)
	{
		qc::VR_Test_Check (float (hw == WID_SHOTGUN), QS ("the right hip holster holds the shotgun"));
		int t5 = QI (hclip == full);
		bi::sprintf (QS ("its own magazine is full: %g of %g"), hclip, full);
		qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
		t5 = QI (E (p)->ammo_shells == reserve);
		bi::sprintf (QS ("the reserve holds the rest: %g shells (%g)"), E (p)->ammo_shells, reserve);
		qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VRIsHandWeaponless(p, cVR_MainHand) && VRIsHandWeaponless(p, cVR_OffHand), "both hands empty");
		qc::VR_Test_Check (float (((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f) &&
		                          (((E (p)->weapon * 0.0f) + E (p)->weapon2) == 0.0f)),
		                   QS ("both hands empty"));
		qc::VR_Test_VerdictPart (QS ("newgame:"));
		return;
	}
	if (xStep == 46.0f)
	{
		qc::VR_Test_Check (float (mw == WID_SHOTGUN), QS ("the main hand drew the shotgun"));
		t9 = mclip == full;
		bi::sprintf (QS ("drawn loaded: %g of %g"), mclip, full);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (hw == WID_FIST), QS ("the holster is empty"));
		t9 = E (p)->ammo_shells == reserve;
		bi::sprintf (QS ("the reserve as it was: %g shells"), E (p)->ammo_shells);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_VerdictPart (QS ("drawn:"));
		return;
	}
	if (xStep == 47.0f)
	{
		t9 = mw == WID_SHOTGUN && mclip == (full - 1.0f);
		bi::sprintf (QS ("one shot fired from the magazine: %g of %g"), mclip, full);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		t9 = E (p)->ammo_shells == reserve;
		bi::sprintf (QS ("the reserve as it was: %g shells"), E (p)->ammo_shells);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_VerdictPart (QS ("fired:"));
		return;
	}
	t9 = mw == WID_SHOTGUN && mclip == (full - 1.0f);
	bi::sprintf (QS ("the level change kept the magazine: %g of %g"), mclip, full);
	qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
	t9 = E (p)->ammo_shells == 25.0f;
	bi::sprintf (QS ("the reserve topped up to 25 as Quake's: %g shells"), E (p)->ammo_shells);
	qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_VerdictPart (QS ("changelevel:"));
}

// vr_reload_test.qc:1265
void VR_Reload_Test ()
{
	QCPP_FN (VR_Reload_Test);
	float t11 = F (77518); // (read before written on a path: the VM's slot)
	float t17 = F (77524); // (read before written on a path: the VM's slot)
	float step, w, mw, tw, ta, t0, t1, t2, t5, t8, t10, t13, t15, t18, t21, t24;
	int r, e, next, t6, t14, t16, t19;
	step = qbi::cvar_hget (G->cvarh_vr_reload_test);
	r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	if ((step >= 45.0f) && (step <= 48.0f))
	{
		qc::VR_Reload_TestStartGun (game::self (), step);
	}
	else if (step == 49.0f)
	{
		// (a holstered gun keeps its rounds: vr_holsterammo_test.qc)
		qc::VR_HolsterAmmo_Test ();
	}
	else if (step == 50.0f)
	{
		// (ammo type switch ejects old magazine first: vr_holsterammo_test.qc)
		qc::VR_AmmoSwitch_Test ();
	}
	else
	{
		t1 = step <= 55.0f;
		if ((step >= 51.0f) && t1)
		{
			// (the ammo follows the rounds loaded: vr_ammomags_test.qc)
			qc::VR_AmmoMags_Test ();
			// else if(step == 56)
		}
		else if (step == 56.0f)
		{
			// VR_PouchKinds_Test(); // (pouch: halves only with both kinds; the magazine reload's leniency)
			qc::VR_PouchKinds_Test ();
		}
		else if (step == 44.0f)
		{
			qc::VR_Reload_TestPouchCatch ();
		}
		else if (step == 1.0f)
		{
			t0 = r != G->world.ofs ();
			if (!QI (t0))
			{
				t1 = !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
			}
			if (t0 || t1)
			{
				bi::bprint (QS ("reload: the main hand isn't empty\n"));
			}
			else
			{
				t0 = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand) < 0.0f;
				if (QI (t0))
				{
					bi::bprint (QS ("reload: the off hand holds no gun that loads by hand (immersive reloading on?)\n"));
				}
				else
				{
					qc::VR_Reload_Take (qk::cVR_MainHand);
				}
			}
		}
		else
		{
			t0 = (step == 2.0f) || (step == 3.0f);
			t1 = step == 4.0f;
			if (t0 || t1)
			{
				t0 = r == G->world.ofs ();
				if (!QI (t0))
				{
					t1 = !qc::VR_Reload_IsRound (Ent (r));
				}
				if (t0 || t1)
				{
					bi::bprint (QS ("reload: the main hand holds no round\n"));
				}
				else if (step == 2.0f)
				{
					F (OFS_RETURN) = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
					if (F (OFS_RETURN) != E (r)->vr_ammo_aid)
					{
						bi::bprint (QS ("reload: the off hand holds no gun for it\n"));
					}
					else
					{
						qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
					}
				}
				else if (step == 3.0f)
				{
					qc::VR_Carry_Release (qk::cVR_MainHand, Ent (r));
				}
				else
				{
					qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
				}
			}
			else if (step == 5.0f)
			{
				// float w = VRGetEntWeapon(self, cVR_OffHand);
				t2 = E (G->self)->weapon2;
				w = (E (G->self)->weapon * 0.0f) + t2;
				if (w != WID_FIST)
				{
					// VR_AmmoUtil_AddAmmoCountByAmmoId(self, WeaponIdToAmmoId(w, VRGetEntWeaponFlags(self, cVR_OffHand)),
					t5 = E (G->self)->weaponflags2;
					F (OFS_RETURN) = qc::WeaponIdToAmmoId (w, (E (G->self)->weaponflags * 0.0f) + t5);
					t6 = QI (F (OFS_RETURN));
					F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
					qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, QF (t6), F (OFS_RETURN));
					qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
					qc::VR_Reload_AmmoChanged (G->self);
				}
			}
			else if (step == 30.0f)
			{
				// float mw = VRGetEntWeapon(self, cVR_MainHand);
				t6 = QI (E (G->self)->weapon);
				mw = QF (t6) + (E (G->self)->weapon2 * 0.0f);
				if (mw != WID_FIST)
				{
					// VR_AmmoUtil_AddAmmoCountByAmmoId(self, WeaponIdToAmmoId(mw, VRGetEntWeaponFlags(self, cVR_MainHand)),
					t8 = E (G->self)->weaponflags;
					t11 = t8 + (E (G->self)->weaponflags2 * 0.0f);
					F (OFS_RETURN) = qc::WeaponIdToAmmoId (mw, t11);
					t10 = F (OFS_RETURN);
					F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_MainHand);
					qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, t10, F (OFS_RETURN));
					qc::VRSetEntWeaponClip (G->self, qk::cVR_MainHand, 0.0f);
					qc::VR_Reload_AmmoChanged (G->self);
				}
				t10 = mw == WID_SUPER_SHOTGUN && qc::VR_Reload_ManualInHand (G->self, qk::cVR_MainHand);
				if (QI (t10))
				{
					t11 = !qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_MainHand);
				}
				if (t10 && t11)
				{
					qc::VR_Reload_SsgBreak (G->self, qk::cVR_MainHand, QS ("test step 30"));
				}
			}
			else if (step == 6.0f)
			{
				// if(VR_Reload_MagIn(self, cVR_OffHand))
				t10 = qc::VR_Reload_MagIn (G->self, 0.0f) != 0.0f;
				if (QI (t10))
				{
					// VR_Reload_Eject(self, cVR_OffHand, '0 0 -40', -1, "test step 6");
					qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, -40.0f), -1.0f, QS ("test step 6"));
				}
				else
				{
					bi::bprint (QS ("reload: the off hand's gun has no magazine in (immersive reloading on?)\n"));
				}
			}
			else if (step == 9.0f)
			{
				qc::VR_Reload_SelfTest ();
			}
			else if (step == 28.0f)
			{
				qc::VR_Reload_TestReinsert ();
			}
			else if (step == 40.0f)
			{
				qc::VR_Reload_TestMagNails ();
			}
			else if (step == 41.0f)
			{
				qc::VR_Reload_TestMagNailsLayout (game::self ());
			}
			else if (step == 42.0f)
			{
				qc::VR_Reload_TestMagNailsLying ();
			}
			else if (step == 43.0f)
			{
				qc::VR_Reload_TestMagForceGrab (game::self ());
			}
			else if ((step >= 10.0f) && (step <= 13.0f))
			{
				qc::VR_Reload_TestLoosePlace (step - 10.0f);
			}
			else if (step == 14.0f)
			{
				qc::VR_Reload_TestLooseReport (game::self ());
			}
			else
			{
				t10 = (step >= 20.0f) && (step <= 24.0f);
				t10 = t10 || (step == 26.0f);
				if (t10 || (step == 27.0f))
				{
					qc::VR_Reload_TestLying (step);
				}
				else if (step == 25.0f)
				{
					qc::VR_Reload_TestHeldShape (game::self ());
					// else if(step == 16 && VR_Reload_IsFront(VRGetEntWeapon(self, cVR_OffHand)))
				}
				else
				{
					t10 = step == 16.0f;
					if (QI (t10))
					{
						t13 = E (G->self)->weapon2;
						F (OFS_RETURN) = qc::VR_Reload_IsFront (G->self, (E (G->self)->weapon * 0.0f) + t13);
					}
					if (t10 && F (OFS_RETURN))
					{
						qc::VR_Reload_TestLoosePlace (4.0f);
					}
					else if ((step == 17.0f) || (step == 18.0f))
					{
						qc::VR_Reload_TestHeldAt (float (step == 17.0f));
					}
					else
					{
						if (step == 19.0f)
						{
							e = qc::VR_Reload_NextRound (G->world).ofs ();
							for (;;)
							{
								frame.loop ();
								if (!e)
									goto s138999;
								next = qc::VR_Reload_NextRound (Ent (e)).ofs ();
								t10 = E (e)->vr_ammo_front;
								t14 = QI (t10 != 0.0f);
								if (t14)
								{
									t14 = QI (E (e)->carry_player == G->world);
								}
								if (t10 && QF (t14))
								{
									I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (e)).id ();
									bi::bprint (bi::sprintf (QS ("reload: %s shot (shots meet it %g)\n"),
									                         F (OFS_RETURN),
									                         float (E (e)->takedamage != qk::DAMAGE_NO)));
									qc::T_Damage (Ent (e), G->self, G->self, 4.0f);
								}
								e = next;
							}
						}
						if (step == 15.0f)
						{
							// if(VRGetEntWeapon(self, cVR_OffHand) == WID_SUPER_SHOTGUN && !VR_Reload_SsgIsOpen(self, cVR_OffHand))
							t15 = E (G->self)->weapon2;
							t16 = QI (((E (G->self)->weapon * 0.0f) + t15) == 5.0f);
							if (t16)
							{
								t17 = !qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_OffHand);
							}
							if (QF (t16) && t17)
							{
								qc::VR_Reload_SsgBreak (G->self, qk::cVR_OffHand, QS ("test step 15"));
							}
							else
							{
								bi::bprint (
								    QS ("reload: the off hand holds no super shotgun shut (immersive reloading on?)\n"));
							}
						}
						else if (step == 16.0f)
						{
							// float tw = VRGetEntWeapon(self, cVR_OffHand);
							t18 = E (G->self)->weapon2;
							tw = (E (G->self)->weapon * 0.0f) + t18;
							// if(tw != WID_NAILGUN && tw != WID_SUPER_NAILGUN && tw != WID_LIGHTNING)
							t19 = QI ((tw != 6.0f) && (tw != 7.0f));
							if (QF (t19) && (tw != 11.0f))
							{
								bi::bprint (QS ("reload: the off hand holds no nailgun, super nailgun or thunderbolt\n"));
							}
							else
							{
								t21 = E (G->self)->weaponflags2;
								qc::VRSetEntWeaponFlags (G->self,
								                         qk::cVR_OffHand,
								                         (float)((int)((E (G->self)->weaponflags * 0.0f) + t21) |
								                                 (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO));
								// float ta = WeaponIdToAmmoId(tw, VRGetEntWeaponFlags(self, cVR_OffHand));
								t24 = E (G->self)->weaponflags2;
								ta = qc::WeaponIdToAmmoId (tw, (E (G->self)->weaponflags * 0.0f) + t24);
								qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, ta, 100.0f);
								qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
								qc::VR_Reload_AmmoChanged (G->self);
								bi::bprint (
								    bi::sprintf (QS ("reload: the off hand's gun on its other ammo (%g), its magazine spent\n"),
								                 ta));
							}
						}
					}
				}
			}
		}
	}
s138999:
	qc::VR_Reload_TestReport (game::self ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
