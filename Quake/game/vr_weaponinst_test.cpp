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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int weapon = 50;
constexpr int weaponflags = 124;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WeaponInst_TestDesc = 3848;
constexpr int VR_WeaponInst_TestList = 3849;
constexpr int VR_WeaponInst_Test = 3850;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_weaponinst_test.qc:17
Str VR_WeaponInst_TestDesc (Ent xInst, float xWid)
{
	QCPP_FN (VR_WeaponInst_TestDesc);
	if (xWid == WID_FIST)
	{
		return QS ("-");
	}
	return bi::sprintf (QS ("weapon %g #%g clip %g"), xWid, E (xInst)->wi_uid, E (xInst)->wi_clip);
}

// vr_weaponinst_test.qc:26
void VR_WeaponInst_TestList (Ent self)
{
	QCPP_FN (VR_WeaponInst_TestList);
	float t1 = F (83820); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I (83821); // (read before written on a path: the VM's slot)
	int t3;
	if (self->vr_weapon_load_until > 0.0f)
	{
		float t90 = qbi::max_ (0.0f, self->vr_weapon_load_until - G->time);
		t0 = self->vr_weapon_load_main != G->world;
		t1 = t90;
		if (QI (t0))
		{
			t2 = QI (self->vr_weapon_load_main.ofs () == self->weaponinst.ofs ());
		}
		t0 = t0 && QF (t2);
		t2 = QI (self->vr_weapon_load_off != G->world);
		if (t2)
		{
			t3 = QI (self->vr_weapon_load_off == self->weaponinst2);
		}
		bi::bprint (bi::sprintf (QS ("weapon load grace: time %.3f, %.3f s left, main original %g off original %g\n"),
		                         G->time,
		                         t1,
		                         t0,
		                         float (QF (t2) && QF (t3))));
	}
	t0 = qc::VR_WeaponInst_TestDesc (self->weaponinst, self->weapon).bits ();
	int t91 = qc::VR_WeaponInst_TestDesc (self->weaponinst2, self->weapon2).id ();
	int s = bi::sprintf (QS ("weaponinst: main %s | off %s"), t0, QF (t91)).id ();
	float hs = qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	while (frame.turn () && (hs <= qk::QVR_HS_RIGHT_UPPER_HOLSTER))
	{
		// if(hs != QVR_HS_HAND_SWITCH && getHolsterWeapon(hs) != WID_FIST)
		t0 = hs != qk::QVR_HS_HAND_SWITCH;
		if (QI (t0))
		{
			t1 = qc::getHolsterWeapon (self, hs) != 0.0f;
		}
		if (t0 && t1)
		{
			t0 = qc::VRGetEntHolsterWeaponInst (self, hs).bits ();
			float t92 = qc::getHolsterWeapon (self, hs);
			I (OFS_RETURN) = qc::VR_WeaponInst_TestDesc (Ent (QI (t0)), t92).id ();
			bi::sprintf (QS (" | holster %g %s"), hs, F (OFS_RETURN));
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		}
		hs = hs + 1.0f;
	}
	float records = 0.0f;
	int e = bi::find (G->world, fld::classname, QS ("weapon_inst")).ofs ();
	while (frame.turn () && e)
	{
		records = records + 1.0f;
		e = bi::find (Ent (e), fld::classname, QS ("weapon_inst")).ofs ();
	}
	e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
	while (frame.turn () && e)
	{
		if (qbi::vlen (E (e)->origin - self->origin) < 512.0f)
		{
			t0 = qc::VR_WeaponInst_TestDesc (E (e)->weaponinst, E (e)->weapon).bits ();
			F (OFS_RETURN) = qbi::vlen (E (e)->origin - self->origin);
			bi::sprintf (QS (" | lying %s %.0fu"), t0, F (OFS_RETURN));
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		}
		e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
	}
	bi::bprint (bi::sprintf (QS ("%s | records %g\n"), s, records));
}

// vr_weaponinst_test.qc:65
void VR_WeaponInst_Test ()
{
	QCPP_FN (VR_WeaponInst_Test);
	float t9;
	float step = qbi::cvar_hget (G->cvarh_vr_test_weaponinst);
	float slot = qbi::cvar_hget (G->cvarh_vr_test_weaponinst_slot);
	if (!QI (slot))
	{
		slot = qk::QVR_HS_RIGHT_HIP_HOLSTER;
	}
	if (step == 1.0f)
	{
		// if(VRIsHandWeaponless(self, cVR_MainHand) || getHolsterWeapon(slot) != WID_FIST)
		float t0 = E (G->self)->weapon;
		if (((t0 + (E (G->self)->weapon2 * 0.0f)) == 0.0f) || (qc::getHolsterWeapon (game::self (), slot) != WID_FIST))
		{
			bi::bprint (QS ("weaponinst test: no weapon in the main hand, or the holster is full\n"));
			return;
		}
		qc::VRHolsterHandWeapon (game::self (), G->self, qk::cVR_MainHand, slot);
	}
	else if (step == 2.0f)
	{
		if (!qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) || (qc::getHolsterWeapon (game::self (), slot) == WID_FIST))
		{
			bi::bprint (QS ("weaponinst test: the main hand isn't empty, or the holster is\n"));
			return;
		}
		qc::VRDrawHolsterWeapon (game::self (), G->self, qk::cVR_MainHand, slot);
	}
	else if ((step == 3.0f) || (step == 9.0f))
	{
		float hand = step == 3.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		t9 = (E (G->self)->weapon * (hand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (hand == qk::cVR_OffHand));
		qc::DropWeaponInHand (game::self (),
		                      G->self,
		                      hand,
		                      t9,
		                      (E (G->self)->weaponflags * (hand != qk::cVR_OffHand)) +
		                          (E (G->self)->weaponflags2 * (hand == qk::cVR_OffHand)));
	}
	else if (step == 4.0f)
	{
		int best = G->world.ofs ();
		float bestDist = 999999.0f;
		int e = bi::find (G->world, fld::classname, QS ("thrown_weapon")).ofs ();
		while (frame.turn () && e)
		{
			if (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist)
			{
				best = e;
				bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
			}
			e = bi::find (Ent (e), fld::classname, QS ("thrown_weapon")).ofs ();
		}
		if (QCPP_ENOT (best) || !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand))
		{
			bi::bprint (QS ("weaponinst test: no weapon lying about, or the main hand isn't empty\n"));
			return;
		}
		t9 = QF (QCPP_ADDRESS (G->self, fld::weapon, 260886));
		float t12 = QF (QCPP_ADDRESS (G->self, fld::weaponflags, 260887));
		qc::wpnthrow_handtouch_impl (qk::cVR_MainHand, best, G->self.ofs (), QI (t9), QI (t12));
	}
	else if ((step == 5.0f) || (step == 7.0f))
	{
		// if(VRIsHandWeaponless(self, cVR_MainHand) || !VRIsHandEmpty(self, cVR_OffHand))
		t9 = E (G->self)->weapon;
		if (((t9 + (E (G->self)->weapon2 * 0.0f)) == 0.0f) || !qc::VRIsHandEmpty (G->self, qk::cVR_OffHand))
		{
			bi::bprint (QS ("weaponinst test: no weapon in the main hand, or the off hand isn't empty\n"));
			return;
		}
		if (step == 5.0f)
		{
			qc::VRHandOffWeapon (game::self (), G->self, qk::cVR_MainHand);
		}
		else
		{
			qc::VRSwitchWeaponHands (G->self, qk::cVR_MainHand);
		}
	}
	else if ((step == 6.0f) || (step == 8.0f))
	{
		// if(VRIsHandWeaponless(self, cVR_OffHand) || !VRIsHandEmpty(self, cVR_MainHand))
		float t16 = E (G->self)->weapon2;
		if ((((E (G->self)->weapon * 0.0f) + t16) == 0.0f) || !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand))
		{
			bi::bprint (QS ("weaponinst test: no weapon in the off hand, or the main hand isn't empty\n"));
			return;
		}
		if (step == 6.0f)
		{
			qc::VRTakeCarriedWeapon (game::self (), G->self, qk::cVR_MainHand);
		}
		else
		{
			qc::VRSwitchWeaponHands (G->self, qk::cVR_OffHand);
		}
	}
	qc::VR_WeaponInst_TestList (game::self ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
