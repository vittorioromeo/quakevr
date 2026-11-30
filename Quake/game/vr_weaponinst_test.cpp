// vr_weaponinst_test.cpp -- the game code of QuakeC's vr_weaponinst_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_weaponinst_test.h"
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
constexpr int weapon = 50;
constexpr int weaponflags = 124;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int strcat = 9630;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WeaponInst_TestDesc = 3848;
constexpr int VR_WeaponInst_TestList = 3849;
constexpr int VR_WeaponInst_Test = 3850;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_weaponinst_test.qc:17
int VR_WeaponInst_TestDesc (int xInst, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponInst_TestDesc, 2);
	// if(xWid == WID_FIST)
	if (xWid == 0.0f)
	{
		// return "-";
		return QSTR(58150, "-");
	}
	// return sprintf("weapon %g #%g clip %g", xWid, xInst.wi_uid, xInst.wi_clip);
	return QBUILTINI(qb::sprintf, QSTR(53482, "weapon %g #%g clip %g"), xWid, E(xInst)->wi_uid, E(xInst)->wi_clip);
}

// vr_weaponinst_test.qc:26
void VR_WeaponInst_TestList ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponInst_TestList, 3);
	const Ent self = game::self ();
	float t1 = F(83820); // (read before written on a path: the VM's slot)
	float hs, records, t0;
	int t2 = I(83821); // (read before written on a path: the VM's slot)
	int t3 = I(83822); // (read before written on a path: the VM's slot)
	int s, e;
	// if(self.vr_weapon_load_until > 0)
	if (self->vr_weapon_load_until > 0.0f)
	{
		// max(0, self.vr_weapon_load_until - time),
		F(OFS_RETURN) = qbi::max_(0.0f, self->vr_weapon_load_until - G->time);
		// self.vr_weapon_load_main != world && self.vr_weapon_load_main == self.weaponinst,
		t0 = self->vr_weapon_load_main != G->world;
		t1 = F(OFS_RETURN);
		if (QI(t0))
		{
			t3 = self->weaponinst.ofs ();
			t2 = QI(self->vr_weapon_load_main.ofs () == t3);
		}
		t0 = t0 && QF(t2);
		// self.vr_weapon_load_off != world && self.vr_weapon_load_off == self.weaponinst2));
		t2 = QI(self->vr_weapon_load_off != G->world);
		if (t2)
		{
			t3 = QI(self->vr_weapon_load_off == self->weaponinst2);
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58477, "weapon load grace: time %.3f, %.3f s left, main original %g ..."), G->time, t1, t0, float(QF(t2) && QF(t3))));
	}
	// string s = sprintf("weaponinst: main %s | off %s", VR_WeaponInst_TestDesc(self.weaponinst, self.weapon),
	I(OFS_RETURN) = qc::VR_WeaponInst_TestDesc(QI(self->weaponinst.bits ()), self->weapon);
	// VR_WeaponInst_TestDesc(self.weaponinst2, self.weapon2));
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_WeaponInst_TestDesc(QI(self->weaponinst2.bits ()), self->weapon2);
	s = QBUILTINI(qb::sprintf, QSTR(58478, "weaponinst: main %s | off %s"), t0, F(OFS_RETURN));
	// for(hs = QVR_HS_LEFT_SHOULDER_HOLSTER; hs <= QVR_HS_RIGHT_UPPER_HOLSTER; hs++)
	hs = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	for (;;)
	{
		frame.loop (2);
		if (!(hs <= G->QVR_HS_RIGHT_UPPER_HOLSTER_)) break;
		// if(hs != QVR_HS_HAND_SWITCH && getHolsterWeapon(hs) != WID_FIST)
		t0 = hs != G->AID_PLASMA_;
		if (QI(t0))
		{
			t1 = qc::getHolsterWeapon(hs) != 0.0f;
		}
		if (t0 && t1)
		{
			// s = strcat(s, sprintf(" | holster %g %s", hs, VR_WeaponInst_TestDesc(VRGetEntHolsterWeaponInst(self, hs),
			I(OFS_RETURN) = qc::VRGetEntHolsterWeaponInst(G->self.ofs (), hs);
			// getHolsterWeapon(hs))));
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::getHolsterWeapon(hs);
			I(OFS_RETURN) = qc::VR_WeaponInst_TestDesc(QI(t0), F(OFS_RETURN));
			QBUILTIN(qb::sprintf, QSTR(58479, " | holster %g %s"), hs, F(OFS_RETURN));
			s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		}
		// }
		hs = hs + 1.0f;
	}
	// float records = 0;
	records = 0.0f;
	// entity e = find(world, classname, "weapon_inst");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53470, "weapon_inst"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// records++;
		records = records + 1.0f;
		// e = find(e, classname, "weapon_inst");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53470, "weapon_inst"));
	}
	// }
	// e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(vlen(e.origin - self.origin) < 512)
		t0 = qbi::vlen(E(e)->origin - self->origin) < 512.0f;
		if (QI(t0))
		{
			// s = strcat(s, sprintf(" | lying %s %.0fu", VR_WeaponInst_TestDesc(e.weaponinst, e.weapon), vlen(e.origin - self.origin)));
			I(OFS_RETURN) = qc::VR_WeaponInst_TestDesc(QI(E(e)->weaponinst.bits ()), E(e)->weapon);
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qbi::vlen(E(e)->origin - self->origin);
			QBUILTIN(qb::sprintf, QSTR(58480, " | lying %s %.0fu"), t0, F(OFS_RETURN));
			s = QBUILTINI(qb::strcat, s, F(OFS_RETURN));
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// bprint(sprintf("%s | records %g\n", s, records));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58481, "%s | records %g\n"), s, records));
	// };
}

// vr_weaponinst_test.qc:65
void VR_WeaponInst_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponInst_Test, 2);
	float t4 = F(77510); // (read before written on a path: the VM's slot)
	float t12 = F(77518); // (read before written on a path: the VM's slot)
	float step, slot, hand, ternary, bestDist, t0, t2, t9, t13, t15, t16, t18;
	int best, e;
	bool t19;
	// float step = cvar_hget(cvarh_vr_test_weaponinst);
	step = qbi::cvar_hget(G->cvarh_vr_test_weaponinst);
	// float slot = cvar_hget(cvarh_vr_test_weaponinst_slot);
	slot = qbi::cvar_hget(G->cvarh_vr_test_weaponinst_slot);
	// if(!slot)
	if (!QI(slot))
	{
		// slot = QVR_HS_RIGHT_HIP_HOLSTER;
		slot = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(step == 1)
	if (step == 1.0f)
	{
		// if(VRIsHandWeaponless(self, cVR_MainHand) || getHolsterWeapon(slot) != WID_FIST)
		t0 = E(G->self)->weapon;
		t4 = (t0 + (E(G->self)->weapon2 * 0.0f)) == 0.0f;
		t2 = t4 != 0.0f;
		if (!QI(t2))
		{
			t2 = qc::getHolsterWeapon(slot) != 0.0f;
		}
		if (t4 || t2)
		{
			// bprint("weaponinst test: no weapon in the main hand, or the holster is full\n");
			QBUILTIN(qb::bprint, QSTR(58482, "weaponinst test: no weapon in the main hand, or the holster ..."));
			// return;
			return;
		}
		// VRHolsterHandWeapon(self, cVR_MainHand, slot);
		qc::VRHolsterHandWeapon(G->self.ofs (), G->TRUE_, slot);
		// else if(step == 2)
	}
	else if (step == 2.0f)
	{
		// if(!VRIsHandEmpty(self, cVR_MainHand) || getHolsterWeapon(slot) == WID_FIST)
		t2 = !qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_);
		if (!QI(t2))
		{
			t4 = qc::getHolsterWeapon(slot) == 0.0f;
		}
		if (t2 || t4)
		{
			// bprint("weaponinst test: the main hand isn't empty, or the holster is\n");
			QBUILTIN(qb::bprint, QSTR(58483, "weaponinst test: the main hand isn't empty, or the holster i..."));
			// return;
			return;
		}
		// VRDrawHolsterWeapon(self, cVR_MainHand, slot);
		qc::VRDrawHolsterWeapon(G->self.ofs (), G->TRUE_, slot);
		// else if(step == 3 || step == 9)
	}
	else if ((step == 3.0f) || (step == 9.0f))
	{
		// float hand = step == 3 ? cVR_MainHand : cVR_OffHand;
		if (step == 3.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// DropWeaponInHand(self, hand, VRGetEntWeapon(self, hand), VRGetEntWeaponFlags(self, hand));
		t9 = (E(G->self)->weapon * (hand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (hand == G->cVR_OffHand));
		qc::DropWeaponInHand(G->self.ofs (), hand, t9, (E(G->self)->weaponflags * (hand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (hand == G->cVR_OffHand)));
		// else if(step == 4)
	}
	else if (step == 4.0f)
	{
		// entity best = world;
		best = G->world.ofs ();
		// float bestDist = 999999;
		bestDist = 999999.0f;
		// entity e = find(world, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(vlen(e.origin - self.origin) < bestDist)
			t9 = qbi::vlen(E(e)->origin - E(G->self)->origin) < bestDist;
			if (QI(t9))
			{
				// best = e;
				best = e;
				// bestDist = vlen(e.origin - self.origin);
				bestDist = qbi::vlen(E(e)->origin - E(G->self)->origin);
			}
			// e = find(e, classname, "thrown_weapon");
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// }
		// if(!best || !VRIsHandEmpty(self, cVR_MainHand))
		if (QCPP_ENOT(best) || !qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_))
		{
			// bprint("weaponinst test: no weapon lying about, or the main hand isn't empty\n");
			QBUILTIN(qb::bprint, QSTR(58484, "weaponinst test: no weapon lying about, or the main hand isn..."));
			// return;
			return;
		}
		// wpnthrow_handtouch_impl(cVR_MainHand, best, self, &self.weapon, &self.weaponflags);
		t9 = QF(QCPP_ADDRESS(G->self, fld::weapon, 260886));
		t12 = QF(QCPP_ADDRESS(G->self, fld::weaponflags, 260887));
		qc::wpnthrow_handtouch_impl(G->TRUE_, best, G->self.ofs (), QI(t9), QI(t12));
		// else if(step == 5 || step == 7)
	}
	else if ((step == 5.0f) || (step == 7.0f))
	{
		// if(VRIsHandWeaponless(self, cVR_MainHand) || !VRIsHandEmpty(self, cVR_OffHand))
		t9 = E(G->self)->weapon;
		t15 = (t9 + (E(G->self)->weapon2 * 0.0f)) == 0.0f;
		t13 = t15 != 0.0f;
		if (!QI(t13))
		{
			t13 = !qc::VRIsHandEmpty(G->self.ofs (), G->cVR_OffHand);
		}
		if (t15 || t13)
		{
			// bprint("weaponinst test: no weapon in the main hand, or the off hand isn't empty\n");
			QBUILTIN(qb::bprint, QSTR(58485, "weaponinst test: no weapon in the main hand, or the off hand..."));
			// return;
			return;
		}
		// if(step == 5) VRHandOffWeapon(self, cVR_MainHand);
		if (step == 5.0f)
		{
			qc::VRHandOffWeapon(G->self.ofs (), G->TRUE_);
			// else          VRSwitchWeaponHands(self, cVR_MainHand);
		}
		else
		{
			qc::VRSwitchWeaponHands(G->self.ofs (), G->TRUE_);
			// else if(step == 6 || step == 8)
		}
	}
	else if ((step == 6.0f) || (step == 8.0f))
	{
		// if(VRIsHandWeaponless(self, cVR_OffHand) || !VRIsHandEmpty(self, cVR_MainHand))
		t16 = E(G->self)->weapon2;
		t18 = ((E(G->self)->weapon * 0.0f) + t16) == 0.0f;
		t19 = t18 != 0.0f;
		if (!t19)
		{
			t19 = !qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_);
		}
		if (t18 || t19)
		{
			// bprint("weaponinst test: no weapon in the off hand, or the main hand isn't empty\n");
			QBUILTIN(qb::bprint, QSTR(58486, "weaponinst test: no weapon in the off hand, or the main hand..."));
			// return;
			return;
		}
		// if(step == 6) VRTakeCarriedWeapon(self, cVR_MainHand);
		if (step == 6.0f)
		{
			qc::VRTakeCarriedWeapon(G->self.ofs (), G->TRUE_);
			// else          VRSwitchWeaponHands(self, cVR_OffHand);
		}
		else
		{
			qc::VRSwitchWeaponHands(G->self.ofs (), G->cVR_OffHand);
			// VR_WeaponInst_TestList();
		}
	}
	qc::VR_WeaponInst_TestList();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WeaponInst_TestDesc ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_WeaponInst_TestDesc (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_WeaponInst_TestList ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponInst_TestList ();
	QCPP_DONEG();
}
void VR_WeaponInst_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponInst_Test ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
