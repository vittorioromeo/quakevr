// vr_meleeonly_test.cpp -- the game code of QuakeC's vr_meleeonly_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_meleeonly_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MOT_Name = 4588;
constexpr int VR_MOT_Make = 4589;
constexpr int VR_MOT_Offer = 4590;
constexpr int VR_MOT_Eligible = 4591;
constexpr int VR_MeleeOnlyTest_Run = 4592;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_box_of_shells {60955}; // "a box of shells"
constexpr game::StrImm a_crate_s_flare_gun {60954}; // "a crate's flare gun"
constexpr game::StrImm a_dagger_lying_about {60957}; // "a dagger lying about"
constexpr game::StrImm a_grunt_s_dropped_burst_rifle {60952}; // "a grunt's dropped burst rifle"
constexpr game::StrImm a_map_s_shotgun_pickup {60953}; // "a map's shotgun pickup"
constexpr game::StrImm an_axe_lying_about {60956}; // "an axe lying about"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm melee_only_s_force_grab_s {60960}; // "melee only: %s, force grab %s"
constexpr game::StrImm melee_only_s_force_grab_s_2 {60962}; // "melee only: %s, force grab's catch %s"
constexpr game::StrImm melee_only_s_hand_grab_s {60961}; // "melee only: %s, hand grab %s"
constexpr game::StrImm melee_only_s_walked_over_refused {60963}; // "melee only: %s, walked over: refused"
constexpr game::StrImm melee_only_the_burst_rifle_and {60964}; // "melee only: the burst rifle and the flare gun only click,..."
constexpr game::StrImm meleeonly {60958}; // "meleeonly"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm off_s_force_grab_taken {60965}; // "off: %s, force grab taken"
constexpr game::StrImm off_s_hand_grab_taken {60966}; // "off: %s, hand grab taken"
constexpr game::StrImm off_s_walked_over_taken {60967}; // "off: %s, walked over: taken"
constexpr game::StrImm refused {60959}; // "refused"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_carry {51691}; // "vr_carry"
constexpr game::StrImm vr_run_meleeonly {53060}; // "vr_run_meleeonly"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_meleeonly_test.qc:13
Str VR_MOT_Name (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Name);
	// if(k == 0) { return "a grunt's dropped burst rifle"; }
	if (k == 0.0f)
	{
		return qstr::a_grunt_s_dropped_burst_rifle;
	}
	// if(k == 1) { return "a map's shotgun pickup"; }
	if (k == 1.0f)
	{
		return qstr::a_map_s_shotgun_pickup;
	}
	// if(k == 2) { return "a crate's flare gun"; }
	if (k == 2.0f)
	{
		return qstr::a_crate_s_flare_gun;
	}
	// if(k == 3) { return "a box of shells"; }
	if (k == 3.0f)
	{
		return qstr::a_box_of_shells;
	}
	// if(k == 4) { return "an axe lying about"; }
	if (k == 4.0f)
	{
		return qstr::an_axe_lying_about;
	}
	// return "a dagger lying about";
	return qstr::a_dagger_lying_about;
}

// vr_meleeonly_test.qc:24
Ent VR_MOT_Make (Ent pl, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Make);
	float wid, ternary, ternary_77507, fl, ternary_77509, t0;
	int w, oself;
	glm::vec3 at;
	// makevectors(pl.v_angle_y * '0 1 0');
	bi::makevectors (E (pl)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector at = pl.origin + v_forward * 32;
	at = E (pl)->origin + (G->v_forward * 32.0f);
	// entity w = world;
	w = G->world.ofs ();
	// if(k == 0 || k == 4 || k == 5)
	t0 = (k == 0.0f) || (k == 4.0f);
	if (t0 || (k == 5.0f))
	{
		// float wid = k == 0 ? WID_GRUNTGUN : (k == 4 ? WID_AXE : WID_SWORD);
		if (k == 0.0f)
		{
			ternary = 15.0f;
		}
		else
		{
			if (k == 4.0f)
			{
				ternary_77507 = 2.0f;
			}
			else
			{
				ternary_77507 = 13.0f;
			}
			ternary = ternary_77507;
		}
		wid = ternary;
		// float fl = k == 5 ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0;
		if (k == 5.0f)
		{
			t0 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
			ternary_77509 = t0;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		fl = ternary_77509;
		// return CreateThrownWeapon(pl, wid, fl, WeaponInst_New(WeaponIdToBaseClipSize(wid)), at, '0 0 0', '0 0 0', '0 0 0',
		I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
		// FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		return Ent (QCALLI (qc::CreateThrownWeapon,
		                    pl,
		                    wid,
		                    fl,
		                    F (OFS_RETURN),
		                    at,
		                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                    glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	// if(k == 2)
	if (k == 2.0f)
	{
		// return VR_FlareGun_Spawn(pl, at, '0 0 90', '0 0 0', VR_FlareGun_Barrels());
		return qc::VR_FlareGun_Spawn (pl,
		                              at,
		                              glm::vec3 (0.0f, 0.0f, 90.0f),
		                              glm::vec3 (0.0f, 0.0f, 0.0f),
		                              qc::VR_FlareGun_Barrels ());
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// w = spawn();
	w = bi::spawn ().ofs ();
	// setorigin(w, at + '0 0 8');
	bi::setorigin (Ent (w), at + glm::vec3 (0.0f, 0.0f, 8.0f));
	// self = w;
	G->self = Ent (w);
	// if(k == 1)
	if (k == 1.0f)
	{
		// VR_PickupTest_SpawnFunc(WID_SHOTGUN);
		qc::VR_PickupTest_SpawnFunc (game::self (), 4.0f);
		// else
		// w.classname = "item_shells";
	}
	else
	{
		Ent (w).set (&qfields::classname, qstr::item_shells);
		// item_shells();
		qc::item_shells (game::self ());
		// if(w.think == PlaceItem)
	}
	if (E (w)->think == G->PlaceItem)
	{
		// w.think(); // (placed now, not 0.2 s later)
		QCALLD (E (w)->think);
	}
	// if(w.think2 == VR_PickupObj_Place)
	if (E (w)->think2 == G->VR_PickupObj_Place)
	{
		// w.think2(); // (made an object now: Item Pickup Mode's)
		QCALLD (E (w)->think2);
	}
	// self = oself;
	G->self = Ent (oself);
	// return w;
	return Ent (w);
}

// vr_meleeonly_test.qc:67
float VR_MOT_Offer (Ent pl, float k, float how)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Offer);
	float h, bits, grabT, relT, oldHand, catching, ternary, carry, inHand, held, took, t4, t5, t10, t11;
	int oldOther, oself, w;
	// float h = cVR_OffHand;
	h = 0.0f;
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// entity oself = self;
	oself = G->self.ofs ();
	// if(!VRIsHandWeaponless(pl, h))
	t5 = E (pl)->weapon2 * (h == qk::cVR_OffHand);
	if (!(((E (pl)->weapon * (h != qk::cVR_OffHand)) + t5) == 0.0f))
	{
		// VRSetHandEmpty(pl, h);
		qc::VRSetHandEmpty (pl, h);
	}
	// pl.ammo_shells = 0;
	pl.set (&qfields::ammo_shells, 0.0f);
	// entity w = VR_MOT_Make(pl, k);
	w = qc::VR_MOT_Make (pl, k).ofs ();
	// if(w == world || w.model == string_null)
	t4 = w == G->world.ofs ();
	if (!QI (t4))
	{
		t5 = QCPP_SEQ (E (w)->model, G->string_null);
	}
	if (t4 || t5)
	{
		// return FALSE;
		return 0.0f;
	}
	// float bits = pl.vrbits0;
	bits = E (pl)->vrbits0;
	// float grabT = pl.offhand_lastgrabtime;
	grabT = E (pl)->offhand_lastgrabtime;
	// float relT = pl.offhand_lastreleasetime;
	relT = E (pl)->offhand_lastreleasetime;
	// float oldHand = pl.touchinghand;
	oldHand = E (pl)->touchinghand;
	// float catching = forcegrabCatching;
	catching = G->forcegrabCatching;
	// if(how == 1)
	if (how == 1.0f)
	{
		// pl.vrbits0 = (pl.vrbits0 | QVR_VRBITS0_OFFHAND_GRABBING) - (pl.vrbits0 & QVR_VRBITS0_OFFHAND_PREVGRABBING);
		t4 = (float)((int)E (pl)->vrbits0 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING) -
		     (float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING);
		pl.set (&qfields::vrbits0, t4);
		// pl.offhand_lastgrabtime = time; // (the grab started now: VR_HandGrabUtil_StartedHandGrabbing)
		pl.set (&qfields::offhand_lastgrabtime, G->time);
		// pl.offhand_lastreleasetime = time - 1;
		pl.set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
	}
	// forcegrabCatching = how == 2;
	G->forcegrabCatching = how == 2.0f;
	// pl.touchinghand = how == 3 ? cVR_FakeHand : h;
	if (how == 3.0f)
	{
		ternary = qk::cVR_FakeHand;
	}
	else
	{
		ternary = h;
	}
	pl.set (&qfields::touchinghand, ternary);
	// w.handtouch_ent = pl;
	Ent (w).set (&qfields::handtouch_ent, pl);
	// w.handtouch_hand = h;
	Ent (w).set (&qfields::handtouch_hand, h);
	// self = w;
	G->self = Ent (w);
	// other = pl;
	G->other = pl;
	// if(how == 3)
	if (how == 3.0f)
	{
		// float carry = cvar_hget(cvarh_vr_carry);
		carry = qbi::cvar_hget (G->cvarh_vr_carry);
		// cvar_set("vr_carry", "0");
		bi::cvar_set (qstr::vr_carry, qstr::n0);
		// if(w.handtouch) { w.handtouch(); } // (the body's touch: the engine's, with the fake hand)
		if (E (w)->handtouch)
		{
			QCALLD (E (w)->handtouch);
		}
		// cvar_set("vr_carry", ftos(carry));
		bi::cvar_set (qstr::vr_carry, Str (QI (bi::ftos (carry).bits ())));
		// else if(w.classname == "thrown_weapon")
	}
	else if (QCPP_SEQ (E (w)->classname, qstr::thrown_weapon))
	{
		// wpnthrow_handtouch_ent_hand(w, h);
		qc::wpnthrow_handtouch_ent_hand (Ent (w), h);
		// else if(w.handtouch)
	}
	else if (E (w)->handtouch)
	{
		// w.handtouch();
		QCALLD (E (w)->handtouch);
	}
	// self = oself;
	G->self = Ent (oself);
	// other = oldOther;
	G->other = Ent (oldOther);
	// forcegrabCatching = catching;
	G->forcegrabCatching = catching;
	// pl.touchinghand = oldHand;
	pl.set (&qfields::touchinghand, oldHand);
	// pl.vrbits0 = bits;
	pl.set (&qfields::vrbits0, bits);
	// pl.offhand_lastgrabtime = grabT;
	pl.set (&qfields::offhand_lastgrabtime, grabT);
	// pl.offhand_lastreleasetime = relT;
	pl.set (&qfields::offhand_lastreleasetime, relT);
	// float inHand = !VRIsHandWeaponless(pl, h);
	t11 = E (pl)->weapon2 * (h == qk::cVR_OffHand);
	inHand = !(((E (pl)->weapon * (h != qk::cVR_OffHand)) + t11) == 0.0f);
	// float held = w.model != string_null && w.carry_player == pl;
	t10 = QCPP_SNE (E (w)->model, G->string_null);
	if (QI (t10))
	{
		t11 = E (w)->carry_player == pl;
	}
	held = t10 && t11;
	// float took = inHand || held || w.model == string_null || pl.ammo_shells > 0;
	t10 = inHand || held;
	if (!QI (t10))
	{
		t11 = QCPP_SEQ (E (w)->model, G->string_null);
	}
	took = (t10 || t11) || E (pl)->ammo_shells > 0.0f;
	// if(held)
	if (held != 0.0f)
	{
		// VR_Hand_Release(pl, h, "test");
		qc::VR_Hand_Release (pl, h, qstr::test);
	}
	// if(inHand)
	if (inHand != 0.0f)
	{
		// VRSetHandEmpty(pl, h);
		qc::VRSetHandEmpty (pl, h);
		// self = pl;
		G->self = pl;
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// self = oself;
		G->self = Ent (oself);
	}
	// if(w.model != string_null)
	if (QI (QCPP_SNE (E (w)->model, G->string_null)))
	{
		// w.carry_player = world;
		Ent (w).set (&qfields::carry_player, G->world);
		// remove(w);
		bi::remove (Ent (w));
	}
	// pl.ammo_shells = 0;
	pl.set (&qfields::ammo_shells, 0.0f);
	// return took;
	return took;
}

// vr_meleeonly_test.qc:146
float VR_MOT_Eligible (Ent pl, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Eligible);
	float ok;
	int t1 = I (86149); // (read before written on a path: the VM's slot)
	int w;
	bool t0;
	// entity w = VR_MOT_Make(pl, k);
	w = qc::VR_MOT_Make (pl, k).ofs ();
	// if(w == world || w.model == string_null)
	t0 = w == G->world.ofs ();
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (w)->model, G->string_null));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// float ok = VR_Forcegrab_IsEligible(w);
	ok = qc::VR_Forcegrab_IsEligible (Ent (w));
	// remove(w);
	bi::remove (Ent (w));
	// return ok;
	return ok;
}

// vr_meleeonly_test.qc:158
void VR_MeleeOnlyTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeOnlyTest_Run);
	float was, holds, holdFlags, k, melee, j, t2, t5, t7, t8;
	int pl, s, want, ternary, t, t6;
	// entity pl = self;
	pl = G->self.ofs ();
	// VR_Test_BeginFlags("meleeonly", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::meleeonly, qk::VR_TEST_LOUD);
	// float was = cvar_hget(cvarh_vr_run_meleeonly);
	was = qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	// float holds = VRGetEntWeapon(pl, cVR_OffHand);
	t2 = E (pl)->weapon2;
	holds = (E (pl)->weapon * 0.0f) + t2;
	// float holdFlags = VRGetEntWeaponFlags(pl, cVR_OffHand);
	t5 = E (pl)->weaponflags2;
	holdFlags = (E (pl)->weaponflags * 0.0f) + t5;
	// cvar_set("vr_run_meleeonly", "1");
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n1);
	// for(float k = 0; k < VR_MOT_KINDS; ++k)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < qk::VR_MOT_KINDS))
			break;
		// float melee = k >= 4;
		melee = k >= 4.0f;
		// string s = VR_MOT_Name(k);
		s = qc::VR_MOT_Name (k).id ();
		// string want = melee ? "taken" : "refused";
		if (melee != 0.0f)
		{
			ternary = qstr::taken.id ();
		}
		else
		{
			ternary = qstr::refused.id ();
		}
		want = ternary;
		// VR_Test_Check(VR_MOT_Eligible(pl, k) == melee, sprintf("melee only: %s, force grab %s", s, want));
		t6 = QI (qc::VR_MOT_Eligible (Ent (pl), k) == melee);
		bi::sprintf (qstr::melee_only_s_force_grab_s, s, want);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_MOT_Offer(pl, k, 1) == melee, sprintf("melee only: %s, hand grab %s", s, want));
		t6 = QI (qc::VR_MOT_Offer (Ent (pl), k, 1.0f) == melee);
		bi::sprintf (qstr::melee_only_s_hand_grab_s, s, want);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_MOT_Offer(pl, k, 2) == melee, sprintf("melee only: %s, force grab's catch %s", s, want));
		t6 = QI (qc::VR_MOT_Offer (Ent (pl), k, 2.0f) == melee);
		bi::sprintf (qstr::melee_only_s_force_grab_s_2, s, want);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		// if(k == 1 || k == 3)
		if ((k == 1.0f) || (k == 3.0f))
		{
			// VR_Test_Check(!VR_MOT_Offer(pl, k, 3), sprintf("melee only: %s, walked over: refused", s));
			t6 = QI (!qc::VR_MOT_Offer (Ent (pl), k, 3.0f));
			bi::sprintf (qstr::melee_only_s_walked_over_refused, s);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		}
		// }
		k = k + 1.0f;
	}
	// VR_Test_Check(VR_Run_RefusesFire(WID_GRUNTGUN) && VR_Run_RefusesFire(WID_FLAREGUN) && !VR_Run_RefusesFire(WID_SWORD),
	t6 = QI (qc::VR_Run_RefusesFire (15.0f));
	t7 = QF (t6) != 0.0f;
	if (QI (t7))
	{
		F (OFS_RETURN) = qc::VR_Run_RefusesFire (30.0f);
	}
	t6 = QI (QF (t6) && F (OFS_RETURN));
	if (t6)
	{
		t7 = !qc::VR_Run_RefusesFire (13.0f);
	}
	// "melee only: the burst rifle and the flare gun only click, the sword strikes");
	qc::VR_Test_Check (float (QF (t6) && t7), qstr::melee_only_the_burst_rifle_and);
	// cvar_set("vr_run_meleeonly", "0");
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n0);
	// for(float j = 0; j < 4; ++j)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < 4.0f))
			break;
		// string t = VR_MOT_Name(j);
		t = qc::VR_MOT_Name (j).id ();
		// VR_Test_Check(VR_MOT_Eligible(pl, j), sprintf("off: %s, force grab taken", t));
		F (OFS_RETURN) = qc::VR_MOT_Eligible (Ent (pl), j);
		t6 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::off_s_force_grab_taken, t);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_MOT_Offer(pl, j, 1), sprintf("off: %s, hand grab taken", t));
		F (OFS_RETURN) = qc::VR_MOT_Offer (Ent (pl), j, 1.0f);
		t6 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::off_s_hand_grab_taken, t);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		// if(j == 1 || j == 3)
		if ((j == 1.0f) || (j == 3.0f))
		{
			// VR_Test_Check(VR_MOT_Offer(pl, j, 3), sprintf("off: %s, walked over: taken", t));
			F (OFS_RETURN) = qc::VR_MOT_Offer (Ent (pl), j, 3.0f);
			t6 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::off_s_walked_over_taken, t);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		}
		// }
		j = j + 1.0f;
	}
	// cvar_set("vr_run_meleeonly", ftos(was));
	bi::cvar_set (qstr::vr_run_meleeonly, Str (QI (bi::ftos (was).bits ())));
	// if(holds != VRGetEntWeapon(pl, cVR_OffHand))
	t8 = E (pl)->weapon2;
	if (holds != ((E (pl)->weapon * 0.0f) + t8))
	{
		// VRSetEntWeapon(pl, cVR_OffHand, holds);
		qc::VRSetEntWeapon (Ent (pl), qk::cVR_OffHand, holds);
		// VRSetEntWeaponFlags(pl, cVR_OffHand, holdFlags);
		qc::VRSetEntWeaponFlags (Ent (pl), qk::cVR_OffHand, holdFlags);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MOT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_MOT_Name (F (OFS_PARM0)).id ();
}
void VR_MOT_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_MOT_Make (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_MOT_Offer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MOT_Offer (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_MOT_Eligible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MOT_Eligible (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_MeleeOnlyTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeOnlyTest_Run ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
