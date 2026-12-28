// vr_weaponinst_test.cpp -- the game code of QuakeC's vr_weaponinst_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WeaponInst_TestDesc = 3848;
constexpr int VR_WeaponInst_TestList = 3849;
constexpr int VR_WeaponInst_Test = 3850;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm holster_g_s {58479}; // " | holster %g %s"
constexpr game::StrImm lying_s_0fu {58480}; // " | lying %s %.0fu"
constexpr game::StrImm s_records_g_nl {58481}; // "%s | records %g\n"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm weapon_g_g_clip_g {53482}; // "weapon %g #%g clip %g"
constexpr game::StrImm weapon_inst {53470}; // "weapon_inst"
constexpr game::StrImm weapon_load_grace_time_3f_3f {58477}; // "weapon load grace: time %.3f, %.3f s left, main original ..."
constexpr game::StrImm weaponinst_main_s_off_s {58478}; // "weaponinst: main %s | off %s"
constexpr game::StrImm weaponinst_test_no_weapon_in_the {58482}; // "weaponinst test: no weapon in the main hand, or the holst..."
constexpr game::StrImm weaponinst_test_no_weapon_in_the_2 {58485}; // "weaponinst test: no weapon in the main hand, or the off h..."
constexpr game::StrImm weaponinst_test_no_weapon_in_the_3 {58486}; // "weaponinst test: no weapon in the off hand, or the main h..."
constexpr game::StrImm weaponinst_test_no_weapon_lying_about {58484}; // "weaponinst test: no weapon lying about, or the main hand ..."
constexpr game::StrImm weaponinst_test_the_main_hand_isn {58483}; // "weaponinst test: the main hand isn't empty, or the holste..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_weaponinst_test.qc:17
Str VR_WeaponInst_TestDesc (Ent xInst, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponInst_TestDesc);
	// if(xWid == WID_FIST)
	if (xWid == 0.0f)
	{
		// return "-";
		return qstr::dash;
	}
	// return sprintf("weapon %g #%g clip %g", xWid, xInst.wi_uid, xInst.wi_clip);
	return bi::sprintf (qstr::weapon_g_g_clip_g, xWid, E (xInst)->wi_uid, E (xInst)->wi_clip);
}

// vr_weaponinst_test.qc:26
void VR_WeaponInst_TestList (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponInst_TestList);
	float t1 = F (83820); // (read before written on a path: the VM's slot)
	float hs, records, t0;
	int t2 = I (83821); // (read before written on a path: the VM's slot)
	int t3 = I (83822); // (read before written on a path: the VM's slot)
	int s, e;
	// if(self.vr_weapon_load_until > 0)
	if (self->vr_weapon_load_until > 0.0f)
	{
		// max(0, self.vr_weapon_load_until - time),
		F (OFS_RETURN) = qbi::max_ (0.0f, self->vr_weapon_load_until - G->time);
		// self.vr_weapon_load_main != world && self.vr_weapon_load_main == self.weaponinst,
		t0 = self->vr_weapon_load_main != G->world;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t3 = self->weaponinst.ofs ();
			t2 = QI (self->vr_weapon_load_main.ofs () == t3);
		}
		t0 = t0 && QF (t2);
		// self.vr_weapon_load_off != world && self.vr_weapon_load_off == self.weaponinst2));
		t2 = QI (self->vr_weapon_load_off != G->world);
		if (t2)
		{
			t3 = QI (self->vr_weapon_load_off == self->weaponinst2);
		}
		bi::bprint (bi::sprintf (qstr::weapon_load_grace_time_3f_3f, G->time, t1, t0, float (QF (t2) && QF (t3))));
	}
	// string s = sprintf("weaponinst: main %s | off %s", VR_WeaponInst_TestDesc(self.weaponinst, self.weapon),
	// VR_WeaponInst_TestDesc(self.weaponinst2, self.weapon2));
	t0 = qc::VR_WeaponInst_TestDesc (self->weaponinst, self->weapon).bits ();
	I (OFS_RETURN) = qc::VR_WeaponInst_TestDesc (self->weaponinst2, self->weapon2).id ();
	s = bi::sprintf (qstr::weaponinst_main_s_off_s, t0, F (OFS_RETURN)).id ();
	// for(hs = QVR_HS_LEFT_SHOULDER_HOLSTER; hs <= QVR_HS_RIGHT_UPPER_HOLSTER; hs++)
	hs = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	for (;;)
	{
		frame.loop ();
		if (!(hs <= qk::QVR_HS_RIGHT_UPPER_HOLSTER))
			break;
		// if(hs != QVR_HS_HAND_SWITCH && getHolsterWeapon(hs) != WID_FIST)
		t0 = hs != qk::QVR_HS_HAND_SWITCH;
		if (QI (t0))
		{
			t1 = qc::getHolsterWeapon (self, hs) != 0.0f;
		}
		if (t0 && t1)
		{
			// s = strcat(s, sprintf(" | holster %g %s", hs, VR_WeaponInst_TestDesc(VRGetEntHolsterWeaponInst(self, hs),
			// getHolsterWeapon(hs))));
			t0 = qc::VRGetEntHolsterWeaponInst (self, hs).bits ();
			F (OFS_RETURN) = qc::getHolsterWeapon (self, hs);
			I (OFS_RETURN) = qc::VR_WeaponInst_TestDesc (Ent (QI (t0)), F (OFS_RETURN)).id ();
			bi::sprintf (qstr::holster_g_s, hs, F (OFS_RETURN));
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		}
		// }
		hs = hs + 1.0f;
	}
	// float records = 0;
	records = 0.0f;
	// entity e = find(world, classname, "weapon_inst");
	e = bi::find (G->world, fld::classname, qstr::weapon_inst).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// records++;
		records = records + 1.0f;
		// e = find(e, classname, "weapon_inst");
		e = bi::find (Ent (e), fld::classname, qstr::weapon_inst).ofs ();
	}
	// }
	// e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(vlen(e.origin - self.origin) < 512)
		t0 = qbi::vlen (E (e)->origin - self->origin) < 512.0f;
		if (QI (t0))
		{
			// s = strcat(s, sprintf(" | lying %s %.0fu", VR_WeaponInst_TestDesc(e.weaponinst, e.weapon), vlen(e.origin - self.origin)));
			t0 = qc::VR_WeaponInst_TestDesc (E (e)->weaponinst, E (e)->weapon).bits ();
			F (OFS_RETURN) = qbi::vlen (E (e)->origin - self->origin);
			bi::sprintf (qstr::lying_s_0fu, t0, F (OFS_RETURN));
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// bprint(sprintf("%s | records %g\n", s, records));
	bi::bprint (bi::sprintf (qstr::s_records_g_nl, s, records));
	// };
}

// vr_weaponinst_test.qc:65
void VR_WeaponInst_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponInst_Test);
	float t4 = F (77510); // (read before written on a path: the VM's slot)
	float t12 = F (77518); // (read before written on a path: the VM's slot)
	float step, slot, hand, ternary, bestDist, t0, t2, t9, t13, t15, t16, t18;
	int best, e;
	bool t19;
	// float step = cvar_hget(cvarh_vr_test_weaponinst);
	step = qbi::cvar_hget (G->cvarh_vr_test_weaponinst);
	// float slot = cvar_hget(cvarh_vr_test_weaponinst_slot);
	slot = qbi::cvar_hget (G->cvarh_vr_test_weaponinst_slot);
	// if(!slot)
	if (!QI (slot))
	{
		// slot = QVR_HS_RIGHT_HIP_HOLSTER;
		slot = qk::QVR_HS_RIGHT_HIP_HOLSTER;
	}
	// if(step == 1)
	if (step == 1.0f)
	{
		// if(VRIsHandWeaponless(self, cVR_MainHand) || getHolsterWeapon(slot) != WID_FIST)
		t0 = E (G->self)->weapon;
		t4 = (t0 + (E (G->self)->weapon2 * 0.0f)) == 0.0f;
		t2 = t4 != 0.0f;
		if (!QI (t2))
		{
			t2 = qc::getHolsterWeapon (game::self (), slot) != 0.0f;
		}
		if (t4 || t2)
		{
			// bprint("weaponinst test: no weapon in the main hand, or the holster is full\n");
			bi::bprint (qstr::weaponinst_test_no_weapon_in_the);
			// return;
			return;
		}
		// VRHolsterHandWeapon(self, cVR_MainHand, slot);
		qc::VRHolsterHandWeapon (game::self (), G->self, qk::cVR_MainHand, slot);
		// else if(step == 2)
	}
	else if (step == 2.0f)
	{
		// if(!VRIsHandEmpty(self, cVR_MainHand) || getHolsterWeapon(slot) == WID_FIST)
		t2 = !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
		if (!QI (t2))
		{
			t4 = qc::getHolsterWeapon (game::self (), slot) == 0.0f;
		}
		if (t2 || t4)
		{
			// bprint("weaponinst test: the main hand isn't empty, or the holster is\n");
			bi::bprint (qstr::weaponinst_test_the_main_hand_isn);
			// return;
			return;
		}
		// VRDrawHolsterWeapon(self, cVR_MainHand, slot);
		qc::VRDrawHolsterWeapon (game::self (), G->self, qk::cVR_MainHand, slot);
		// else if(step == 3 || step == 9)
	}
	else if ((step == 3.0f) || (step == 9.0f))
	{
		// float hand = step == 3 ? cVR_MainHand : cVR_OffHand;
		if (step == 3.0f)
		{
			ternary = qk::cVR_MainHand;
		}
		else
		{
			ternary = qk::cVR_OffHand;
		}
		hand = ternary;
		// DropWeaponInHand(self, hand, VRGetEntWeapon(self, hand), VRGetEntWeaponFlags(self, hand));
		t9 = (E (G->self)->weapon * (hand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (hand == qk::cVR_OffHand));
		qc::DropWeaponInHand (game::self (),
		                      G->self,
		                      hand,
		                      t9,
		                      (E (G->self)->weaponflags * (hand != qk::cVR_OffHand)) +
		                          (E (G->self)->weaponflags2 * (hand == qk::cVR_OffHand)));
		// else if(step == 4)
	}
	else if (step == 4.0f)
	{
		// entity best = world;
		best = G->world.ofs ();
		// float bestDist = 999999;
		bestDist = 999999.0f;
		// entity e = find(world, classname, "thrown_weapon");
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(vlen(e.origin - self.origin) < bestDist)
			t9 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
			if (QI (t9))
			{
				// best = e;
				best = e;
				// bestDist = vlen(e.origin - self.origin);
				bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
			}
			// e = find(e, classname, "thrown_weapon");
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// }
		// if(!best || !VRIsHandEmpty(self, cVR_MainHand))
		if (QCPP_ENOT (best) || !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand))
		{
			// bprint("weaponinst test: no weapon lying about, or the main hand isn't empty\n");
			bi::bprint (qstr::weaponinst_test_no_weapon_lying_about);
			// return;
			return;
		}
		// wpnthrow_handtouch_impl(cVR_MainHand, best, self, &self.weapon, &self.weaponflags);
		t9 = QF (QCPP_ADDRESS (G->self, fld::weapon, 260886));
		t12 = QF (QCPP_ADDRESS (G->self, fld::weaponflags, 260887));
		qc::wpnthrow_handtouch_impl (qk::cVR_MainHand, best, G->self.ofs (), QI (t9), QI (t12));
		// else if(step == 5 || step == 7)
	}
	else if ((step == 5.0f) || (step == 7.0f))
	{
		// if(VRIsHandWeaponless(self, cVR_MainHand) || !VRIsHandEmpty(self, cVR_OffHand))
		t9 = E (G->self)->weapon;
		t15 = (t9 + (E (G->self)->weapon2 * 0.0f)) == 0.0f;
		t13 = t15 != 0.0f;
		if (!QI (t13))
		{
			t13 = !qc::VRIsHandEmpty (G->self, 0.0f);
		}
		if (t15 || t13)
		{
			// bprint("weaponinst test: no weapon in the main hand, or the off hand isn't empty\n");
			bi::bprint (qstr::weaponinst_test_no_weapon_in_the_2);
			// return;
			return;
		}
		// if(step == 5) VRHandOffWeapon(self, cVR_MainHand);
		if (step == 5.0f)
		{
			qc::VRHandOffWeapon (game::self (), G->self, qk::cVR_MainHand);
			// else          VRSwitchWeaponHands(self, cVR_MainHand);
		}
		else
		{
			qc::VRSwitchWeaponHands (G->self, qk::cVR_MainHand);
			// else if(step == 6 || step == 8)
		}
	}
	else if ((step == 6.0f) || (step == 8.0f))
	{
		// if(VRIsHandWeaponless(self, cVR_OffHand) || !VRIsHandEmpty(self, cVR_MainHand))
		t16 = E (G->self)->weapon2;
		t18 = ((E (G->self)->weapon * 0.0f) + t16) == 0.0f;
		t19 = t18 != 0.0f;
		if (!t19)
		{
			t19 = !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
		}
		if (t18 || t19)
		{
			// bprint("weaponinst test: no weapon in the off hand, or the main hand isn't empty\n");
			bi::bprint (qstr::weaponinst_test_no_weapon_in_the_3);
			// return;
			return;
		}
		// if(step == 6) VRTakeCarriedWeapon(self, cVR_MainHand);
		if (step == 6.0f)
		{
			qc::VRTakeCarriedWeapon (game::self (), G->self, qk::cVR_MainHand);
			// else          VRSwitchWeaponHands(self, cVR_OffHand);
		}
		else
		{
			qc::VRSwitchWeaponHands (G->self, qk::cVR_OffHand);
			// VR_WeaponInst_TestList();
		}
	}
	qc::VR_WeaponInst_TestList (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_WeaponInst_TestDesc ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_WeaponInst_TestDesc (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_WeaponInst_TestList ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponInst_TestList (game::self ());
	QCPP_DONEG ();
}
void VR_WeaponInst_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponInst_Test ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
