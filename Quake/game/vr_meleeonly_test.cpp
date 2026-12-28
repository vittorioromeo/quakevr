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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MOT_Name = 4588;
constexpr int VR_MOT_Make = 4589;
constexpr int VR_MOT_Offer = 4590;
constexpr int VR_MOT_Eligible = 4591;
constexpr int VR_MeleeOnlyTest_Run = 4592;
constexpr int PlaceItem = 803;
constexpr int VR_PickupObj_Place = 828;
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
	if (k == 0.0f)
	{
		return qstr::a_grunt_s_dropped_burst_rifle;
	}
	if (k == 1.0f)
	{
		return qstr::a_map_s_shotgun_pickup;
	}
	if (k == 2.0f)
	{
		return qstr::a_crate_s_flare_gun;
	}
	if (k == 3.0f)
	{
		return qstr::a_box_of_shells;
	}
	if (k == 4.0f)
	{
		return qstr::an_axe_lying_about;
	}
	return qstr::a_dagger_lying_about;
}

// vr_meleeonly_test.qc:24
Ent VR_MOT_Make (Ent pl, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Make);
	bi::makevectors (E (pl)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 at = E (pl)->origin + (G->v_forward * 32.0f);
	int w = G->world.ofs ();
	if ((k == 0.0f) || (k == 4.0f) || (k == 5.0f))
	{
		float wid = k == 0.0f ? WID_GRUNTGUN : (k == 4.0f ? WID_AXE : WID_SWORD);
		float fl = k == 5.0f ? qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER) : 0.0f;
		int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (wid)).ofs ();
		// FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		return Ent (QCALLI (qc::CreateThrownWeapon,
		                    pl,
		                    wid,
		                    fl,
		                    QF (t90),
		                    at,
		                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                    glm::vec3 (0.0f, 0.0f, 0.0f),
		                    glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	if (k == 2.0f)
	{
		return qc::VR_FlareGun_Spawn (pl,
		                              at,
		                              glm::vec3 (0.0f, 0.0f, 90.0f),
		                              glm::vec3 (0.0f, 0.0f, 0.0f),
		                              qc::VR_FlareGun_Barrels ());
	}
	int oself = G->self.ofs ();
	w = bi::spawn ().ofs ();
	bi::setorigin (Ent (w), at + glm::vec3 (0.0f, 0.0f, 8.0f));
	G->self = Ent (w);
	if (k == 1.0f)
	{
		qc::VR_PickupTest_SpawnFunc (game::self (), WID_SHOTGUN);
	}
	else
	{
		Ent (w).set (&qfields::classname, qstr::item_shells);
		qc::item_shells (game::self ());
	}
	if (E (w)->think == game::Fn (fnum::PlaceItem))
	{
		// (placed now, not 0.2 s later)
		QCALLD (E (w)->think);
	}
	if (E (w)->think2 == game::Fn (fnum::VR_PickupObj_Place))
	{
		// (made an object now: Item Pickup Mode's)
		QCALLD (E (w)->think2);
	}
	G->self = Ent (oself);
	return Ent (w);
}

// vr_meleeonly_test.qc:67
float VR_MOT_Offer (Ent pl, float k, float how)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Offer);
	float h = qk::cVR_OffHand;
	int oldOther = G->other.ofs ();
	int oself = G->self.ofs ();
	if (!(((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f))
	{
		qc::VRSetHandEmpty (pl, h);
	}
	pl.set (&qfields::ammo_shells, 0.0f);
	int w = qc::VR_MOT_Make (pl, k).ofs ();
	if ((w == G->world.ofs ()) || QCPP_SEQ (E (w)->model, G->string_null))
	{
		return 0.0f;
	}
	float bits = E (pl)->vrbits0;
	float grabT = E (pl)->offhand_lastgrabtime;
	float relT = E (pl)->offhand_lastreleasetime;
	float oldHand = E (pl)->touchinghand;
	float catching = G->forcegrabCatching;
	if (how == 1.0f)
	{
		float t4 = (float)((int)E (pl)->vrbits0 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING) -
		           (float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING);
		pl.set (&qfields::vrbits0, t4);
		// (the grab started now: VR_HandGrabUtil_StartedHandGrabbing)
		pl.set (&qfields::offhand_lastgrabtime, G->time);
		pl.set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
	}
	G->forcegrabCatching = how == 2.0f;
	pl.set (&qfields::touchinghand, how == 3.0f ? qk::cVR_FakeHand : h);
	Ent (w).set (&qfields::handtouch_ent, pl);
	Ent (w).set (&qfields::handtouch_hand, h);
	G->self = Ent (w);
	G->other = pl;
	if (how == 3.0f)
	{
		float carry = qbi::cvar_hget (G->cvarh_vr_carry);
		bi::cvar_set (qstr::vr_carry, qstr::n0);
		// (the body's touch: the engine's, with the fake hand)
		if (E (w)->handtouch)
		{
			QCALLD (E (w)->handtouch);
		}
		bi::cvar_set (qstr::vr_carry, Str (QI (bi::ftos (carry).bits ())));
	}
	else if (QCPP_SEQ (E (w)->classname, qstr::thrown_weapon))
	{
		qc::wpnthrow_handtouch_ent_hand (Ent (w), h);
	}
	else if (E (w)->handtouch)
	{
		QCALLD (E (w)->handtouch);
	}
	G->self = Ent (oself);
	G->other = Ent (oldOther);
	G->forcegrabCatching = catching;
	pl.set (&qfields::touchinghand, oldHand);
	pl.set (&qfields::vrbits0, bits);
	pl.set (&qfields::offhand_lastgrabtime, grabT);
	pl.set (&qfields::offhand_lastreleasetime, relT);
	float inHand = !(((E (pl)->weapon * (h != qk::cVR_OffHand)) + (E (pl)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f);
	float held = QCPP_SNE (E (w)->model, G->string_null) && (E (w)->carry_player == pl);
	float took = (inHand || held || QCPP_SEQ (E (w)->model, G->string_null)) || E (pl)->ammo_shells > 0.0f;
	if (held != 0.0f)
	{
		qc::VR_Hand_Release (pl, h, qstr::test);
	}
	if (inHand != 0.0f)
	{
		qc::VRSetHandEmpty (pl, h);
		G->self = pl;
		qc::W_SetCurrentAmmo (game::self ());
		G->self = Ent (oself);
	}
	if (QI (QCPP_SNE (E (w)->model, G->string_null)))
	{
		Ent (w).set (&qfields::carry_player, G->world);
		bi::remove (Ent (w));
	}
	pl.set (&qfields::ammo_shells, 0.0f);
	return took;
}

// vr_meleeonly_test.qc:146
float VR_MOT_Eligible (Ent pl, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MOT_Eligible);
	int w = qc::VR_MOT_Make (pl, k).ofs ();
	if ((w == G->world.ofs ()) || QCPP_SEQ (E (w)->model, G->string_null))
	{
		return 0.0f;
	}
	float ok = qc::VR_Forcegrab_IsEligible (Ent (w));
	bi::remove (Ent (w));
	return ok;
}

// vr_meleeonly_test.qc:158
void VR_MeleeOnlyTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeOnlyTest_Run);
	int t6;
	int pl = G->self.ofs ();
	qc::VR_Test_BeginFlags (qstr::meleeonly, qk::VR_TEST_LOUD);
	float was = qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	// float holds = VRGetEntWeapon(pl, cVR_OffHand);
	float holds = (E (pl)->weapon * 0.0f) + E (pl)->weapon2;
	// float holdFlags = VRGetEntWeaponFlags(pl, cVR_OffHand);
	float holdFlags = (E (pl)->weaponflags * 0.0f) + E (pl)->weaponflags2;
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n1);
	float k = 0.0f;
	while (frame.turn () && (k < qk::VR_MOT_KINDS))
	{
		float melee = k >= 4.0f;
		int s = qc::VR_MOT_Name (k).id ();
		int want = melee != 0.0f ? qstr::taken.id () : qstr::refused.id ();
		t6 = QI (qc::VR_MOT_Eligible (Ent (pl), k) == melee);
		bi::sprintf (qstr::melee_only_s_force_grab_s, s, want);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		t6 = QI (qc::VR_MOT_Offer (Ent (pl), k, 1.0f) == melee);
		bi::sprintf (qstr::melee_only_s_hand_grab_s, s, want);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		t6 = QI (qc::VR_MOT_Offer (Ent (pl), k, 2.0f) == melee);
		bi::sprintf (qstr::melee_only_s_force_grab_s_2, s, want);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		if ((k == 1.0f) || (k == 3.0f))
		{
			t6 = QI (!qc::VR_MOT_Offer (Ent (pl), k, 3.0f));
			bi::sprintf (qstr::melee_only_s_walked_over_refused, s);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		}
		k = k + 1.0f;
	}
	// VR_Test_Check(VR_Run_RefusesFire(WID_GRUNTGUN) && VR_Run_RefusesFire(WID_FLAREGUN) && !VR_Run_RefusesFire(WID_SWORD),
	t6 = QI (qc::VR_Run_RefusesFire (15.0f));
	if (QF (t6) != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Run_RefusesFire (30.0f);
	}
	qc::VR_Test_Check (float (QF (t6) && F (OFS_RETURN) && !qc::VR_Run_RefusesFire (13.0f)),
	                   qstr::melee_only_the_burst_rifle_and);
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n0);
	float j = 0.0f;
	while (frame.turn () && (j < 4.0f))
	{
		int t = qc::VR_MOT_Name (j).id ();
		F (OFS_RETURN) = qc::VR_MOT_Eligible (Ent (pl), j);
		t6 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::off_s_force_grab_taken, t);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		F (OFS_RETURN) = qc::VR_MOT_Offer (Ent (pl), j, 1.0f);
		t6 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::off_s_hand_grab_taken, t);
		qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		if ((j == 1.0f) || (j == 3.0f))
		{
			F (OFS_RETURN) = qc::VR_MOT_Offer (Ent (pl), j, 3.0f);
			t6 = QI (F (OFS_RETURN));
			bi::sprintf (qstr::off_s_walked_over_taken, t);
			qc::VR_Test_Check (QF (t6), Str (QI (F (OFS_RETURN))));
		}
		j = j + 1.0f;
	}
	bi::cvar_set (qstr::vr_run_meleeonly, Str (QI (bi::ftos (was).bits ())));
	// if(holds != VRGetEntWeapon(pl, cVR_OffHand))
	if (holds != ((E (pl)->weapon * 0.0f) + E (pl)->weapon2))
	{
		qc::VRSetEntWeapon (Ent (pl), qk::cVR_OffHand, holds);
		qc::VRSetEntWeaponFlags (Ent (pl), qk::cVR_OffHand, holdFlags);
	}
	qc::VR_Test_Verdict ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
