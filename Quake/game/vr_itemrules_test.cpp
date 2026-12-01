// vr_itemrules_test.cpp -- the game code of QuakeC's vr_itemrules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr_util.h"
#include "gview/vr_itemrules_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int VR_TEST_LOUD_ = 617;
constexpr int self = 28;
constexpr int FALSE_ = 616;
constexpr int return_ = 1;
constexpr int parm2 = 10;
constexpr int vr_ammobox_rolled_map = 5422;
constexpr int vr_ammobox_roller = 5424;
constexpr int world = 30;
constexpr int parm3 = 13;
constexpr int v_forward = 59;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int target = 90;
constexpr int targetname = 91;
constexpr int vr_ammobox_rolls = 1084;
constexpr int origin = 10;
constexpr int v_angle_y = 71;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ITT_Use = 4593;
constexpr int VR_ITT_Spawn = 4594;
constexpr int VR_ITT_Touch = 4595;
constexpr int VR_ITT_Set = 4596;
constexpr int VR_ITT_Case = 4597;
constexpr int VR_ItemTargetsTest_Run = 4598;
constexpr int VR_CtfParmsTest_Run = 4600;
constexpr int VR_RDT_Clip = 4601;
constexpr int VR_ReadyTest_Start = 4602;
constexpr int VR_ReadyTest_Frame = 4603;
constexpr int VR_MjolnirModelTest_Run = 4604;
constexpr int VR_CLTest_Wait = 4605;
constexpr int VR_CrucialLiftTest_Run = 4606;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_crucial {61015}; // "ad_crucial"
constexpr game::StrImm ad_crucial_s_lift1_and_its {61016}; // "ad_crucial's lift1 and its super shotgun (map %s)"
constexpr game::StrImm another_player_s_spawn_doesn_t {61004}; // "another player's spawn doesn't hold him: he fired (magazi..."
constexpr game::StrImm at_full_health {60977}; // "at full health"
constexpr game::StrImm at_full_health_a_honey_secret {60982}; // "at full health (a Honey secret)"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm by_a_hand_that_doesn_t {60981}; // "by a hand that doesn't grip"
constexpr game::StrImm crucial_lift {61012}; // "crucial_lift"
constexpr game::StrImm ctfparms {60994}; // "ctfparms"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_plat {61014}; // "func_plat"
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm his_own_spawn_holds_him_he {61006}; // "his own spawn holds him: he didn't fire (magazine %g -> %g)"
constexpr game::StrImm his_spawn_set_his_own_vr {61000}; // "his spawn set his own vr_readytime (%g, now %g)"
constexpr game::StrImm holding_mjolnir_model_index_g_player {61008}; // "holding Mjolnir: model index %g (player.mdl's %g)"
constexpr game::StrImm in_pain_holding_mjolnir_model_index {61009}; // "in pain holding Mjolnir: model index %g"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_key1 {56869}; // "item_key1"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm itemtargets {60974}; // "itemtargets"
constexpr game::StrImm itemtargets_honey_s_extensions_off_here {
    60983}; // "itemtargets: (Honey's extensions off here: the secret cas..."
constexpr game::StrImm its_pickup_sent_the_lift_down {61019}; // "its pickup sent the lift down (state %g)"
constexpr game::StrImm lift1 {61013}; // "lift1"
constexpr game::StrImm mjolnirmodel {61007}; // "mjolnirmodel"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm readytime {60999}; // "readytime"
constexpr game::StrImm s_a_secret_not_taken_is {60971}; // "%s: a secret not taken is not found (%g, was %g)"
constexpr game::StrImm s_its_pickup_goes_through_itemtouch {60969}; // "%s: its pickup goes through itemTouch"
constexpr game::StrImm s_taken_s_its_target_fired {60972}; // "%s taken: %s, its target fired %g times (1)"
constexpr game::StrImm s_the_secret_taken_is_found {60973}; // "%s: the secret taken is found (%g, was %g)"
constexpr game::StrImm s_touched_s_not_taken_s {60970}; // "%s touched %s: not taken (%s), its target fired %g times (0)"
constexpr game::StrImm still_there {58205}; // "still there"
constexpr game::StrImm teamplay {51114}; // "teamplay"
constexpr game::StrImm the_lift_came_down_state_g {61010}; // "the lift came down: state %g (%g: its bottom), its top at..."
constexpr game::StrImm the_lift_waits_raised_and_locked {61017}; // "the lift waits raised and locked for its target (state %g..."
constexpr game::StrImm the_loadout_is_a_new_game {60996}; // "the loadout is a new game's (hand %g, holsters %g %g)"
constexpr game::StrImm the_main_hand_is_empty_for {60976}; // "the main hand is empty (for the weapon's grip)"
constexpr game::StrImm the_map_s_super_shotgun_taken {61018}; // "the map's super shotgun taken"
constexpr game::StrImm the_next_weapon_id_is_kept {60998}; // "the next weapon id is kept (parm49 %g, %g)"
constexpr game::StrImm the_shotgun_is_loaded_again_g {61005}; // "the shotgun is loaded again (%g)"
constexpr game::StrImm the_team_is_kept_parm22_g {60997}; // "the team is kept (parm22 %g)"
constexpr game::StrImm the_weapons_flags_magazines_and_ids {60995}; // "the weapons' flags, magazines and ids are a new game's (w..."
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm under_red_armour {60980}; // "under red armour"
constexpr game::StrImm vr_cltest_wait {61020}; // "vr_cltest_wait"
constexpr game::StrImm vr_itt_counter {60975}; // "vr_itt_counter"
constexpr game::StrImm vr_itt_target {60968}; // "vr_itt_target"
constexpr game::StrImm vr_mock_button_main_trigger_0 {61003}; // "vr_mock_button main trigger 0\n"
constexpr game::StrImm vr_mock_button_main_trigger_1 {61002}; // "vr_mock_button main trigger 1\n"
constexpr game::StrImm vr_rdt_other {61001}; // "vr_rdt_other"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
constexpr game::StrImm with_shells_at_the_cap {60978}; // "with shells at the cap"
constexpr game::StrImm with_the_key_held {60979}; // "with the key held"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_itemrules_test.qc:145
void ArrayGet_names (float __indexg)
{
	QCPP_ENTERF (24928);
	constexpr int l_names = 77502;
	// string names[8] = { "item_shells", "item_spikes", "item_rockets", "item_cells", "item_lava_spikes",
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_names);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_names + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_names + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_names + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_names + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_names + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_names + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (l_names + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (l_names + 7);
	return;
}


// vr_itemrules_test.qc:14
void VR_ITT_Use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Use);
	// vr_itt_fired = vr_itt_fired + 1;
	G->vr_itt_fired = G->vr_itt_fired + 1.0f;
	// };
}

// vr_itemrules_test.qc:20
Ent VR_ITT_Spawn (Str xClass, glm::vec3 xAt, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Spawn);
	int oldself, it;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity it = spawn();
	it = bi::spawn ().ofs ();
	// setorigin(it, xAt);
	bi::setorigin (Ent (it), xAt);
	// it.classname = xClass;
	Ent (it).set (&qfields::classname, xClass);
	// it.spawnflags = xFlags;
	Ent (it).set (&qfields::spawnflags, xFlags);
	// it.target = "vr_itt_target";
	Ent (it).set (&qfields::target, qstr::vr_itt_target);
	// self = it;
	G->self = Ent (it);
	// if(xClass == "item_health") { item_health(); }
	if (QCPP_SEQ (xClass, qstr::item_health))
	{
		qc::item_health (game::self ());
		// else if(xClass == "item_shells") { item_shells(); }
	}
	else if (QCPP_SEQ (xClass, qstr::item_shells))
	{
		qc::item_shells (game::self ());
		// else if(xClass == "item_key1") { item_key1(); }
	}
	else if (QCPP_SEQ (xClass, qstr::item_key1))
	{
		qc::item_key1 (game::self ());
		// else if(xClass == ITEM_NAME_ARMOR1) { item_armor1(); }
	}
	else if (QCPP_SEQ (xClass, G->ITEM_NAME_ARMOR1_))
	{
		qc::item_armor1 (game::self ());
		// else { weapon_supershotgun(); }
	}
	else
	{
		qc::weapon_supershotgun (game::self ());
		// VRPlaceItemNow();
	}
	qc::VRPlaceItemNow ();
	// self = oldself;
	G->self = Ent (oldself);
	// return it;
	return Ent (it);
}

// vr_itemrules_test.qc:40
void VR_ITT_Touch (Ent p, Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Touch);
	int oldself, oldother;
	// entity oldself = self, oldother = other;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	// p.touchinghand = cVR_MainHand;
	p.set (&qfields::touchinghand, G->TRUE_);
	// xItem.handtouch_hand = cVR_MainHand;
	xItem.set (&qfields::handtouch_hand, G->TRUE_);
	// xItem.handtouch_ent = p;
	xItem.set (&qfields::handtouch_ent, p);
	// other = p;
	G->other = p;
	// self = xItem;
	G->self = xItem;
	// itemTouch();
	qc::itemTouch ();
	// self = oldself;
	G->self = Ent (oldself);
	// other = oldother;
	G->other = Ent (oldother);
	// };
}

// vr_itemrules_test.qc:55
void VR_ITT_Set (Ent p, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Set);
	float k, ternary, ternary_77503, ternary_77504, ternary_77505;
	// float k = vr_itt_case;
	k = G->vr_itt_case;
	// if(k == 0) { p.health = xStep ? 50 : p.max_health; }
	if (k == 0.0f)
	{
		if (xStep != 0.0f)
		{
			ternary = 50.0f;
		}
		else
		{
			ternary = E (p)->max_health;
		}
		p.set (&qfields::health, ternary);
		// };
		return;
	}
	// else if(k == 1) { p.ammo_shells = xStep ? 0 : VR_MaxAmmo(p, AID_SHELLS); }
	if (k == 1.0f)
	{
		if (xStep != 0.0f)
		{
			ternary_77503 = 0.0f;
		}
		else
		{
			ternary_77503 = qc::VR_MaxAmmo (p, G->TRUE_);
		}
		p.set (&qfields::ammo_shells, ternary_77503);
		// };
		return;
	}
	// else if(k == 2) { if(xStep) { VR_ItemUtil_EntDelItem(p, IID_KEY1); } else { VR_ItemUtil_EntAddItem(p, IID_KEY1); } }
	if (k == 2.0f)
	{
		if (xStep != 0.0f)
		{
			qc::VR_ItemUtil_EntDelItem (p, G->AID_LAVA_NAILS_);
			return;
		}
		qc::VR_ItemUtil_EntAddItem (p, G->AID_LAVA_NAILS_);
		// };
		return;
	}
	// else if(k == 3) { p.armortype = xStep ? 0 : 0.8; p.armorvalue = xStep ? 0 : 200; }
	if (k == 3.0f)
	{
		if (xStep != 0.0f)
		{
			ternary_77504 = 0.0f;
		}
		else
		{
			ternary_77504 = 0.800000012f;
		}
		p.set (&qfields::armortype, ternary_77504);
		if (xStep != 0.0f)
		{
			ternary_77505 = 0.0f;
		}
		else
		{
			ternary_77505 = 200.0f;
		}
		p.set (&qfields::armorvalue, ternary_77505);
		// };
		return;
	}
	// else { VRSetMainHandGrabbingBit(p, xStep); }
	qc::VRSetMainHandGrabbingBit (p, xStep);
	// };
}

// vr_itemrules_test.qc:65
void VR_ITT_Case (Ent p, Str xClass, Str xWhat, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Case);
	float secrets, t0;
	int t1 = I (86159); // (read before written on a path: the VM's slot)
	int it, ternary, ternary_77506;
	// makevectors(p.v_angle_y * '0 1 0');
	bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// entity it = VR_ITT_Spawn(xClass, p.origin + v_forward * 64, xFlags);
	it = qc::VR_ITT_Spawn (xClass, E (p)->origin + (G->v_forward * 64.0f), xFlags).ofs ();
	// VR_Test_Check(it.handtouch == itemTouch || it.carry_use == itemTouch,
	t0 = E (it)->handtouch == G->itemTouch;
	if (!QI (t0))
	{
		t1 = QI (E (it)->carry_use == G->itemTouch);
	}
	t0 = t0 || QF (t1);
	// sprintf("%s: its pickup goes through itemTouch", xClass));
	bi::sprintf (qstr::s_its_pickup_goes_through_itemtouch, xClass);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// float secrets = found_secrets;
	secrets = G->found_secrets;
	// vr_itt_fired = 0;
	G->vr_itt_fired = 0.0f;
	// VR_ITT_Set(p, 0);
	qc::VR_ITT_Set (p, 0.0f);
	// VR_ITT_Touch(p, it);
	qc::VR_ITT_Touch (p, Ent (it));
	// VR_Test_Check(it.model != string_null && vr_itt_fired == 0,
	t0 = QCPP_SNE (E (it)->model, G->string_null) && (G->vr_itt_fired == 0.0f);
	// it.model != string_null ? "still there" : "gone", vr_itt_fired));
	if (QI (QCPP_SNE (E (it)->model, G->string_null)))
	{
		ternary = qstr::still_there.id ();
	}
	else
	{
		ternary = qstr::gone.id ();
	}
	bi::sprintf (qstr::s_touched_s_not_taken_s, xClass, xWhat, ternary, G->vr_itt_fired);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(xFlags & HONEY_SPAWNFLAG_ITEM_SECRET)
	if ((float)((int)xFlags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// VR_Test_Check(found_secrets == secrets, sprintf("%s: a secret not taken is not found (%g, was %g)", xClass,
		t0 = G->found_secrets == secrets;
		// found_secrets, secrets));
		bi::sprintf (qstr::s_a_secret_not_taken_is, xClass, G->found_secrets, secrets);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// VR_ITT_Set(p, 1);
	qc::VR_ITT_Set (p, 1.0f);
	// VR_ITT_Touch(p, it);
	qc::VR_ITT_Touch (p, Ent (it));
	// VR_Test_Check(it.model == string_null && vr_itt_fired == 1,
	t0 = QCPP_SEQ (E (it)->model, G->string_null) && (G->vr_itt_fired == 1.0f);
	// sprintf("%s taken: %s, its target fired %g times (1)", xClass, it.model == string_null ? "gone" : "still there",
	if (QCPP_SEQ (E (it)->model, G->string_null))
	{
		ternary_77506 = qstr::gone.id ();
	}
	else
	{
		ternary_77506 = qstr::still_there.id ();
		// vr_itt_fired));
	}
	bi::sprintf (qstr::s_taken_s_its_target_fired, xClass, ternary_77506, G->vr_itt_fired);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(xFlags & HONEY_SPAWNFLAG_ITEM_SECRET)
	if ((float)((int)xFlags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// VR_Test_Check(found_secrets == secrets + 1, sprintf("%s: the secret taken is found (%g, was %g)", xClass,
		t0 = G->found_secrets == (secrets + 1.0f);
		// found_secrets, secrets));
		bi::sprintf (qstr::s_the_secret_taken_is_found, xClass, G->found_secrets, secrets);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// vr_itt_case = vr_itt_case + 1;
	G->vr_itt_case = G->vr_itt_case + 1.0f;
	// };
}

// vr_itemrules_test.qc:96
void VR_ItemTargetsTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemTargetsTest_Run);
	float oldHealth, oldShells, oldType, oldArmor, hadKey;
	int p, counter, t0;
	// VR_Test_BeginFlags("itemtargets", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::itemtargets, G->TRUE_);
	// entity p = self;
	p = G->self.ofs ();
	// entity counter = spawn();
	counter = bi::spawn ().ofs ();
	// counter.classname = "vr_itt_counter";
	Ent (counter).set (&qfields::classname, qstr::vr_itt_counter);
	// counter.targetname = "vr_itt_target";
	Ent (counter).set (&qfields::targetname, qstr::vr_itt_target);
	// counter.use = VR_ITT_Use;
	Ent (counter).set (&qfields::use, G->VR_ITT_Use);
	// float oldHealth = p.health, oldShells = p.ammo_shells, oldType = p.armortype, oldArmor = p.armorvalue;
	oldHealth = E (p)->health;
	oldShells = E (p)->ammo_shells;
	oldType = E (p)->armortype;
	oldArmor = E (p)->armorvalue;
	// float hadKey = VR_ItemUtil_EntHasItem(p, IID_KEY1);
	hadKey = qc::VR_ItemUtil_EntHasItem (Ent (p), G->AID_LAVA_NAILS_);
	// VR_Test_Check(VRIsHandEmpty(p, cVR_MainHand), "the main hand is empty (for the weapon's grip)");
	qc::VR_Test_Check (qc::VRIsHandEmpty (Ent (p), G->TRUE_), qstr::the_main_hand_is_empty_for);
	// vr_itt_case = 0;
	G->vr_itt_case = 0.0f;
	// VR_ITT_Case(p, "item_health", "at full health", 0);
	qc::VR_ITT_Case (Ent (p), qstr::item_health, qstr::at_full_health, 0.0f);
	// VR_ITT_Case(p, "item_shells", "with shells at the cap", 0);
	qc::VR_ITT_Case (Ent (p), qstr::item_shells, qstr::with_shells_at_the_cap, 0.0f);
	// VR_ITT_Case(p, "item_key1", "with the key held", 0);
	qc::VR_ITT_Case (Ent (p), qstr::item_key1, qstr::with_the_key_held, 0.0f);
	// VR_ITT_Case(p, ITEM_NAME_ARMOR1, "under red armour", 0);
	qc::VR_ITT_Case (Ent (p), Str (G->ITEM_NAME_ARMOR1_), qstr::under_red_armour, 0.0f);
	// VR_ITT_Case(p, "weapon_supershotgun", "by a hand that doesn't grip", 0);
	qc::VR_ITT_Case (Ent (p), qstr::weapon_supershotgun, qstr::by_a_hand_that_doesn_t, 0.0f);
	// VRSetMainHandGrabbingBit(p, FALSE);
	qc::VRSetMainHandGrabbingBit (Ent (p), G->cVR_OffHand);
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = QI (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f);
	if (t0)
	{
		// vr_itt_case = 0;
		G->vr_itt_case = 0.0f;
		// VR_ITT_Case(p, "item_health", "at full health (a Honey secret)", HONEY_SPAWNFLAG_ITEM_SECRET);
		qc::VR_ITT_Case (Ent (p), qstr::item_health, qstr::at_full_health_a_honey_secret, G->VR_HANDGUARD_MAIN_);
		// else
		// VR_Test_Print("itemtargets: (Honey's extensions off here: the secret case not run)\n");
	}
	else
	{
		qc::VR_Test_Print (qstr::itemtargets_honey_s_extensions_off_here);
		// remove(counter);
	}
	bi::remove (Ent (counter));
	// VRSetEntWeapon(p, cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon (Ent (p), G->TRUE_, 0.0f);
	// p.health = oldHealth;
	Ent (p).set (&qfields::health, oldHealth);
	// p.ammo_shells = oldShells;
	Ent (p).set (&qfields::ammo_shells, oldShells);
	// p.armortype = oldType;
	Ent (p).set (&qfields::armortype, oldType);
	// p.armorvalue = oldArmor;
	Ent (p).set (&qfields::armorvalue, oldArmor);
	// if(hadKey) { VR_ItemUtil_EntAddItem(p, IID_KEY1); } else { VR_ItemUtil_EntDelItem(p, IID_KEY1); }
	if (hadKey != 0.0f)
	{
		qc::VR_ItemUtil_EntAddItem (Ent (p), G->AID_LAVA_NAILS_);
	}
	else
	{
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->AID_LAVA_NAILS_);
		// VR_Test_Verdict();
	}
	qc::VR_Test_Verdict ();
	// };
}

// vr_itemrules_test.qc:140
void VR_AmmoRollTest_Run ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 4599);
	constexpr int l_p = 77499;
	constexpr int l_probe = 77500;
	constexpr int l_return = 1;
	constexpr int l_ok = 77501;
	constexpr int l_names = 77502;
	constexpr int l_i = 77510;
	constexpr int l_locked_8294 = 77518;
	constexpr int l_boxes = 77511;
	constexpr int l_once = 77512;
	constexpr int l_e = 77513;
	constexpr int l_oldself = 77514;
	constexpr int l_box = 77515;
	constexpr int l_again = 77516;
	constexpr int l_e2 = 77517;
	// VR_Test_BeginFlags("ammoroll", VR_TEST_LOUD);
	I (g::parm0) = PR_SetEngineString ("ammoroll");
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (335798, 2, qct::VR_Test_BeginFlags);
	// entity p = self;
	I (l_p) = I (g::self);
	// entity probe = spawn();
	QCPP_BUILTIN (335800, 0, 13); // spawn
	I (l_probe) = I (l_return);
	// float ok = TRUE;
	I (l_ok) = I (g::VR_TEST_LOUD_);
	// string names[8] = { "item_shells", "item_spikes", "item_rockets", "item_cells", "item_lava_spikes",
	I (l_names) = I (51081); // "item_shells"
	I (l_names + 1) = I (51082); // "item_spikes"
	I (l_names + 2) = I (51083); // "item_rockets"
	I (l_names + 3) = I (51087); // "item_cells"
	I (l_names + 4) = I (51084); // "item_lava_spikes"
	// "item_multi_rockets", "item_plasma", "item_health" };
	I (l_names + 5) = I (51085); // "item_multi_rockets"
	I (l_names + 6) = I (51086); // "item_plasma"
	I (l_names + 7) = I (54263); // "item_health"
	// for(float i = 0; i < 8; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8294) = F (l_i) < 8.0f;
		if (!I (l_locked_8294))
			break;
		// probe.classname = names[i];
		I (g::parm0) = I (l_i);
		QCPP_CALL (335815, 1, qct::ArrayGet_names);
		I (l_locked_8294) = QCPP_ADDRESS (I (l_probe), fld::classname, 335816);
		QCPP_STOREP (I (l_locked_8294), I (l_return));
		// if(IsAmmoBox(probe) != (i < 7))
		I (g::parm0) = I (l_probe);
		QCPP_CALL (335819, 1, qct::IsAmmoBox);
		F (l_locked_8294) = F (l_i) < 7.0f;
		F (l_locked_8294) = F (l_return) != F (l_locked_8294);
		if (I (l_locked_8294))
		{
			// ok = FALSE;
			I (l_ok) = I (g::FALSE_);
			// VR_Test_Print(sprintf("ammoroll: IsAmmoBox(%s) is %g\n", names[i], IsAmmoBox(probe)));
			I (g::parm0) = I (l_i);
			QCPP_CALL (335825, 1, qct::ArrayGet_names);
			I (g::parm0) = I (l_probe);
			I (l_locked_8294) = I (g::return_);
			QCPP_CALL (335828, 1, qct::IsAmmoBox);
			I (g::parm0) = PR_SetEngineString ("ammoroll: IsAmmoBox(%s) is %g\n");
			I (g::parm1) = I (l_locked_8294);
			I (g::parm2) = I (l_return);
			QCPP_BUILTIN (335832, 3, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_CALL (335834, 1, qct::VR_Test_Print);
		}
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// remove(probe);
	I (g::parm0) = I (l_probe);
	QCPP_BUILTIN (335838, 1, 14); // remove
	// VR_Test_Check(ok, "the seven ammo boxes (Rogue's lava nails, multi-rockets and plasma too) are ammo boxes, health isn't");
	I (g::parm0) = I (l_ok);
	I (g::parm1) = PR_SetEngineString (
	    "the seven ammo boxes (Rogue's lava nails, multi-rockets and plasma too) are ammo boxes, health isn't");
	QCPP_CALL (335841, 2, qct::VR_Test_Check);
	// VR_Test_Check(vr_ammobox_rolled_map, "the map's roll ran (the first PutClientInServer)");
	I (g::parm0) = I (g::vr_ammobox_rolled_map);
	I (g::parm1) = PR_SetEngineString ("the map's roll ran (the first PutClientInServer)");
	QCPP_CALL (335844, 2, qct::VR_Test_Check);
	// VR_Test_Check(vr_ammobox_roller == p, sprintf("the last roll was against the player (%s)", vr_ammobox_roller.classname));
	F (l_locked_8294) = I (g::vr_ammobox_roller) == I (l_p);
	I (g::parm1) = QCPP_LOAD (I (g::vr_ammobox_roller), fld::classname);
	I (g::parm0) = PR_SetEngineString ("the last roll was against the player (%s)");
	QCPP_BUILTIN (335848, 2, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335851, 2, qct::VR_Test_Check);
	// float boxes = 0, once = 0;
	F (l_boxes) = 0.0f;
	F (l_once) = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	I (g::parm0) = I (g::world);
	QCPP_BUILTIN (335855, 1, 41); // nextent
	I (l_e) = I (l_return);
	for (;;)
	{
		if (!I (l_e))
			break;
		// if(IsAmmoBox(e))
		I (g::parm0) = I (l_e);
		QCPP_CALL (335859, 1, qct::IsAmmoBox);
		F (l_locked_8294) = F (l_return) != 0.0f;
		if (I (l_locked_8294))
		{
			// boxes = boxes + 1;
			F (l_boxes) = F (l_boxes) + 1.0f;
			// if(e.vr_ammobox_rolls == 1) { once = once + 1; }
			I (l_locked_8294) = QCPP_LOAD (I (l_e), fld::vr_ammobox_rolls);
			F (l_locked_8294) = F (l_locked_8294) == 1.0f;
			if (I (l_locked_8294))
			{
				F (l_once) = F (l_once) + 1.0f;
				// else { VR_Test_Print(sprintf("ammoroll: %s at %v rolled %g times\n", e.classname, e.origin, e.vr_ammobox_rolls)); }
			}
			else
			{
				I (g::parm1) = QCPP_LOAD (I (l_e), fld::classname);
				QCPP_LOADV (g::parm2, I (l_e), fld::origin);
				I (g::parm3) = QCPP_LOAD (I (l_e), fld::vr_ammobox_rolls);
				I (g::parm0) = PR_SetEngineString ("ammoroll: %s at %v rolled %g times\n");
				QCPP_BUILTIN (335872, 4, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_CALL (335874, 1, qct::VR_Test_Print);
				// }
			}
		}
		I (g::parm0) = I (l_e);
		QCPP_BUILTIN (335876, 1, 41); // nextent
		I (l_e) = I (l_return);
	}
	// VR_Test_Check(boxes > 0 && once == boxes, sprintf("each of the map's %g ammo boxes rolled exactly once (%g)", boxes, once));
	F (l_locked_8294) = F (l_boxes) > 0.0f;
	F (86159) = F (l_once) == F (l_boxes);
	F (l_locked_8294) = F (l_locked_8294) && F (86159);
	I (g::parm0) = PR_SetEngineString ("each of the map's %g ammo boxes rolled exactly once (%g)");
	I (g::parm1) = I (l_boxes);
	I (g::parm2) = I (l_once);
	QCPP_BUILTIN (335885, 3, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335888, 2, qct::VR_Test_Check);
	// vr_ammobox_roller = world;
	I (g::vr_ammobox_roller) = I (g::world);
	// makevectors(p.v_angle_y * '0 1 0');
	I (l_locked_8294) = QCPP_LOAD (I (l_p), fld::v_angle_y);
	QCPP_MULFV (g::parm0, l_locked_8294, 53614);
	QCPP_BUILTIN (335892, 1, 2); // makevectors
	// entity oldself = self;
	I (l_oldself) = I (g::self);
	// entity box = spawn();
	QCPP_BUILTIN (335894, 0, 13); // spawn
	I (l_box) = I (l_return);
	// setorigin(box, p.origin + v_forward * 64);
	QCPP_LOADV (86059, I (l_p), fld::origin);
	QCPP_MULVF (86091, g::v_forward, 623);
	QCPP_VADD (86059, 86059, 86091);
	I (g::parm0) = I (l_box);
	QCPP_VSTORE (g::parm1, 86059);
	QCPP_BUILTIN (335901, 2, 3); // setorigin
	// box.classname = "item_shells";
	I (l_locked_8294) = QCPP_ADDRESS (I (l_box), fld::classname, 335902);
	QCPP_STOREP (I (l_locked_8294), I (51081)); // "item_shells"
	// self = box;
	I (g::self) = I (l_box);
	// item_shells();
	QCPP_CALL (335905, 0, qct::item_shells);
	// VRPlaceItemNow();
	QCPP_CALL (335906, 0, qct::VRPlaceItemNow);
	// self = oldself;
	I (g::self) = I (l_oldself);
	// VR_Test_Check(box.vr_ammobox_rolls == 1 && vr_ammobox_roller == p,
	I (l_locked_8294) = QCPP_LOAD (I (l_box), fld::vr_ammobox_rolls);
	F (l_locked_8294) = F (l_locked_8294) == 1.0f;
	F (86159) = I (g::vr_ammobox_roller) == I (l_p);
	F (l_locked_8294) = F (l_locked_8294) && F (86159);
	// vr_ammobox_roller.classname));
	I (g::parm1) = QCPP_LOAD (I (l_box), fld::vr_ammobox_rolls);
	I (g::parm2) = QCPP_LOAD (I (g::vr_ammobox_roller), fld::classname);
	I (g::parm0) = PR_SetEngineString ("a box placed now rolled once at its placement (%g), against the player (%s)");
	QCPP_BUILTIN (335915, 3, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335918, 2, qct::VR_Test_Check);
	// SpawnAllAmmoBoxWeapons(p); // (a coop respawn's PutClientInServer)
	I (g::parm0) = I (l_p);
	QCPP_CALL (335920, 1, qct::SpawnAllAmmoBoxWeapons);
	// float again = 0;
	F (l_again) = 0.0f;
	// for(entity e2 = nextent(world); e2; e2 = nextent(e2))
	I (g::parm0) = I (g::world);
	QCPP_BUILTIN (335923, 1, 41); // nextent
	I (l_e2) = I (l_return);
	for (;;)
	{
		if (!I (l_e2))
			break;
		// if(IsAmmoBox(e2) && e2.vr_ammobox_rolls != 1) { again = again + 1; }
		I (g::parm0) = I (l_e2);
		QCPP_CALL (335927, 1, qct::IsAmmoBox);
		I (l_locked_8294) = I (g::return_);
		F (86159) = F (l_locked_8294) != 0.0f;
		if (I (86159))
		{
			I (86159) = QCPP_LOAD (I (l_e2), fld::vr_ammobox_rolls);
			F (86159) = F (86159) != 1.0f;
		}
		F (l_locked_8294) = F (l_locked_8294) && F (86159);
		if (I (l_locked_8294))
		{
			F (l_again) = F (l_again) + 1.0f;
		}
		// }
		I (g::parm0) = I (l_e2);
		QCPP_BUILTIN (335937, 1, 41); // nextent
		I (l_e2) = I (l_return);
	}
	// VR_Test_Check(again == 0, sprintf("the map's roll asked again rolls nothing (%g boxes rolled more than once)", again));
	F (l_locked_8294) = F (l_again) == 0.0f;
	I (g::parm0) = PR_SetEngineString ("the map's roll asked again rolls nothing (%g boxes rolled more than once)");
	I (g::parm1) = I (l_again);
	QCPP_BUILTIN (335943, 2, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335946, 2, qct::VR_Test_Check);
	// remove(box);
	I (g::parm0) = I (l_box);
	QCPP_BUILTIN (335948, 1, 14); // remove
	// VR_Test_Verdict();
	QCPP_CALL (335949, 0, qct::VR_Test_Verdict);
	// };
	QCPP_RETURN (0, 335950);
	return;
}

// vr_itemrules_test.qc:202
void VR_CtfParmsTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CtfParmsTest_Run);
	float oldTeamplay, bad;
	int p, t0;
	// VR_Test_BeginFlags("ctfparms", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::ctfparms, G->TRUE_);
	// entity p = self;
	p = G->self.ofs ();
	// float oldTeamplay = cvar_hget(cvarh_teamplay);
	oldTeamplay = qbi::cvar_hget (G->cvarh_teamplay);
	// p.weaponflags = 1; p.weaponflags2 = 1; p.holsterweaponflags2 = 1;
	Ent (p).set (&qfields::weaponflags, 1.0f);
	Ent (p).set (&qfields::weaponflags2, 1.0f);
	Ent (p).set (&qfields::holsterweaponflags2, 1.0f);
	// if(p.holsterweaponinst2) { p.holsterweaponinst2.wi_clip = 7; } // (the axe's record; the holsters' ids are theirs)
	if (E (p)->holsterweaponinst2)
	{
		E (p)->holsterweaponinst2.set (&qfields::wi_clip, 7.0f);
	}
	// p.steam = 2;
	Ent (p).set (&qfields::steam, 2.0f);
	// cvar_set("teamplay", ftos(TEAM_CTF));
	bi::cvar_set (qstr::teamplay, Str (QI (bi::ftos (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_).bits ())));
	// SetChangeParms();
	qc::SetChangeParms ();
	// cvar_set("teamplay", ftos(oldTeamplay));
	bi::cvar_set (qstr::teamplay, Str (QI (bi::ftos (oldTeamplay).bits ())));
	// float bad = 0;
	bad = 0.0f;
	// if(parm23 || parm24 || parm25 || parm26 || parm27 || parm28 || parm29 || parm30) { bad = bad + 1; }
	if (((((((G->parm23 || G->parm24) || G->parm25) || G->parm26) || G->parm27) || G->parm28) || G->parm29) || G->parm30)
	{
		bad = bad + 1.0f;
	}
	// if(parm31 || parm32 || parm33 || parm34 || parm35 || parm37 || parm38) { bad = bad + 2; }
	if ((((((G->parm31 || G->parm32) || G->parm33) || G->parm34) || G->parm35) || G->parm37) || G->parm38)
	{
		bad = bad + 2.0f;
	}
	// if(parm41 || parm42 || parm43 || parm44 || parm45 || parm46 || parm47 || parm48) { bad = bad + 4; }
	if (((((((G->parm41 || G->parm42) || G->parm43) || G->parm44) || G->parm45) || G->parm46) || G->parm47) || G->parm48)
	{
		bad = bad + 4.0f;
	}
	// VR_Test_Check(bad == 0, sprintf("the weapons' flags, magazines and ids are a new game's (wrong groups %g)", bad));
	t0 = QI (bad == 0.0f);
	bi::sprintf (qstr::the_weapons_flags_magazines_and_ids, bad);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(parm8 == WID_FIST && parm14 == WID_SHOTGUN && parm13 == WID_AXE,
	t0 = QI ((G->parm8 == 0.0f) && (G->parm14 == 4.0f));
	t0 = QI (QF (t0) && (G->parm13 == 2.0f));
	// sprintf("the loadout is a new game's (hand %g, holsters %g %g)", parm8, parm13, parm14));
	bi::sprintf (qstr::the_loadout_is_a_new_game, G->parm8, G->parm13, G->parm14);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(parm22 == 2, sprintf("the team is kept (parm22 %g)", parm22));
	t0 = QI (G->parm22 == 2.0f);
	bi::sprintf (qstr::the_team_is_kept_parm22_g, G->parm22);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(parm49 == qvr_weaponinst_next, sprintf("the next weapon id is kept (parm49 %g, %g)", parm49,
	t0 = QI (G->parm49 == G->qvr_weaponinst_next);
	// qvr_weaponinst_next));
	bi::sprintf (qstr::the_next_weapon_id_is_kept, G->parm49, G->qvr_weaponinst_next);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_itemrules_test.qc:235
float VR_RDT_Clip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RDT_Clip);
	// float() VR_RDT_Clip = { return VRGetEntWeaponClip(VR_Player(), cVR_MainHand); };
	return qc::VRGetEntWeaponClip (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())), G->TRUE_);
}

// vr_itemrules_test.qc:238
void VR_ReadyTest_Start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ReadyTest_Start);
	float t1 = F (86159); // (read before written on a path: the VM's slot)
	int p, t0;
	// VR_Test_BeginFlags("readytime", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::readytime, G->TRUE_);
	// entity p = self;
	p = self.ofs ();
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SHOTGUN));
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (4.0f);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 4.0f, 0.0f, F (OFS_RETURN));
	// p.ammo_shells = max(p.ammo_shells, 25);
	F (OFS_RETURN) = qbi::max_ (E (p)->ammo_shells, 25.0f);
	Ent (p).set (&qfields::ammo_shells, F (OFS_RETURN));
	// VR_Test_Check(p.vr_readytime > 0 && p.vr_readytime <= time,
	t0 = QI (E (p)->vr_readytime > 0.0f);
	if (t0)
	{
		t1 = E (p)->vr_readytime <= G->time;
	}
	t0 = QI (QF (t0) && t1);
	// sprintf("his spawn set his own vr_readytime (%g, now %g)", p.vr_readytime, time));
	bi::sprintf (qstr::his_spawn_set_his_own_vr, E (p)->vr_readytime, G->time);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// vr_rdt_other = spawn();
	G->vr_rdt_other = Ent (bi::spawn ().ofs ());
	// vr_rdt_other.classname = "vr_rdt_other";
	G->vr_rdt_other.set (&qfields::classname, qstr::vr_rdt_other);
	// vr_rdt_other.vr_readytime = time + 30; // (another player just spawned)
	G->vr_rdt_other.set (&qfields::vr_readytime, G->time + 30.0f);
	// vr_rdt_clip = VR_RDT_Clip();
	G->vr_rdt_clip = qc::VR_RDT_Clip ();
	// localcmd("vr_mock_button main trigger 1\n");
	bi::localcmd (qstr::vr_mock_button_main_trigger_1);
	// vr_rdt_frames = 0;
	G->vr_rdt_frames = 0.0f;
	// vr_rdt_step = 1;
	G->vr_rdt_step = 1.0f;
	// };
}

// vr_itemrules_test.qc:255
void VR_ReadyTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ReadyTest_Frame);
	float t0;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vr_rdt_frames = vr_rdt_frames + 1;
	G->vr_rdt_frames = G->vr_rdt_frames + 1.0f;
	// if(vr_rdt_step == 1 && vr_rdt_frames >= 20)
	if ((G->vr_rdt_step == 1.0f) && (G->vr_rdt_frames >= 20.0f))
	{
		// localcmd("vr_mock_button main trigger 0\n");
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
		// VR_Test_Check(VR_RDT_Clip() < vr_rdt_clip, sprintf("another player's spawn doesn't hold him: he fired (magazine %g -> %g)",
		F (OFS_RETURN) = qc::VR_RDT_Clip ();
		t0 = F (OFS_RETURN) < G->vr_rdt_clip;
		// vr_rdt_clip, VR_RDT_Clip()));
		F (OFS_RETURN) = qc::VR_RDT_Clip ();
		bi::sprintf (qstr::another_player_s_spawn_doesn_t, G->vr_rdt_clip, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_rdt_step = 2;
		G->vr_rdt_step = 2.0f;
		// vr_rdt_frames = 0;
		G->vr_rdt_frames = 0.0f;
		// };
		return;
	}
	// else if(vr_rdt_step == 2 && vr_rdt_frames >= 40)
	if ((G->vr_rdt_step == 2.0f) && (G->vr_rdt_frames >= 40.0f))
	{
		// p.vr_readytime = time + 30; // (his own spawn)
		Ent (p).set (&qfields::vr_readytime, G->time + 30.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SHOTGUN)); // (loaded again)
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (4.0f);
		qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 4.0f, 0.0f, F (OFS_RETURN));
		// vr_rdt_clip = VR_RDT_Clip();
		G->vr_rdt_clip = qc::VR_RDT_Clip ();
		// VR_Test_Check(vr_rdt_clip > 0, sprintf("the shotgun is loaded again (%g)", vr_rdt_clip));
		t0 = G->vr_rdt_clip > 0.0f;
		bi::sprintf (qstr::the_shotgun_is_loaded_again_g, G->vr_rdt_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_mock_button main trigger 1\n");
		bi::localcmd (qstr::vr_mock_button_main_trigger_1);
		// vr_rdt_step = 3;
		G->vr_rdt_step = 3.0f;
		// vr_rdt_frames = 0;
		G->vr_rdt_frames = 0.0f;
		// };
		return;
	}
	// else if(vr_rdt_step == 3 && vr_rdt_frames >= 20)
	if ((G->vr_rdt_step == 3.0f) && (G->vr_rdt_frames >= 20.0f))
	{
		// localcmd("vr_mock_button main trigger 0\n");
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
		// VR_Test_Check(VR_RDT_Clip() == vr_rdt_clip, sprintf("his own spawn holds him: he didn't fire (magazine %g -> %g)",
		F (OFS_RETURN) = qc::VR_RDT_Clip ();
		t0 = F (OFS_RETURN) == G->vr_rdt_clip;
		// vr_rdt_clip, VR_RDT_Clip()));
		F (OFS_RETURN) = qc::VR_RDT_Clip ();
		bi::sprintf (qstr::his_own_spawn_holds_him_he, G->vr_rdt_clip, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.vr_readytime = time;
		Ent (p).set (&qfields::vr_readytime, G->time);
		// remove(vr_rdt_other);
		bi::remove (G->vr_rdt_other);
		// vr_rdt_step = 0;
		G->vr_rdt_step = 0.0f;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
	}
	// };
}

// vr_itemrules_test.qc:293
void VR_MjolnirModelTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MjolnirModelTest_Run);
	float t1 = F (86159); // (read before written on a path: the VM's slot)
	float hadHealth;
	int p, t0;
	// VR_Test_BeginFlags("mjolnirmodel", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::mjolnirmodel, G->TRUE_);
	// entity p = self;
	p = G->self.ofs ();
	// VRGiveEntWeapon(p, cVR_MainHand, WID_MJOLNIR, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 3.0f, 0.0f, 0.0f);
	// p.weapon = WID_MJOLNIR;
	Ent (p).set (&qfields::weapon, 3.0f);
	// CheckPowerups();
	qc::CheckPowerups (game::self ());
	// VR_Test_Check(p.modelindex != 0 && p.modelindex == modelindex_player,
	t0 = QI (E (p)->modelindex != 0.0f);
	if (t0)
	{
		t1 = E (p)->modelindex == G->modelindex_player;
	}
	t0 = QI (QF (t0) && t1);
	// sprintf("holding Mjolnir: model index %g (player.mdl's %g)", p.modelindex, modelindex_player));
	bi::sprintf (qstr::holding_mjolnir_model_index_g_player, E (p)->modelindex, G->modelindex_player);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// float hadHealth = p.health;
	hadHealth = E (p)->health;
	// p.pain_finished = 0;
	Ent (p).set (&qfields::pain_finished, 0.0f);
	// player_pain(world, 1);
	qc::player_pain (game::self (), G->world, 1.0f);
	// p.think();
	QCALLD (E (p)->think);
	// VR_Test_Check(p.modelindex == modelindex_player, sprintf("in pain holding Mjolnir: model index %g", p.modelindex));
	t0 = QI (E (p)->modelindex == G->modelindex_player);
	bi::sprintf (qstr::in_pain_holding_mjolnir_model_index, E (p)->modelindex);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// p.health = hadHealth;
	Ent (p).set (&qfields::health, hadHealth);
	// VRSetEntWeapon(p, cVR_MainHand, WID_FIST);
	qc::VRSetEntWeapon (Ent (p), G->TRUE_, 0.0f);
	// p.weapon = WID_FIST;
	Ent (p).set (&qfields::weapon, 0.0f);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_itemrules_test.qc:320
void VR_CLTest_Wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CLTest_Wait);
	float t0;
	int lift, ternary;
	// entity lift = self.enemy;
	lift = self->enemy.ofs ();
	// if(lift.state != STATE_BOTTOM && time < self.ltime)
	if (E (lift)->state != G->TRUE_ && G->time < self->ltime)
	{
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// VR_Test_Check(lift.state == STATE_BOTTOM, sprintf("the lift came down: state %g (%g: its bottom), its top at z %g%s",
	t0 = E (lift)->state == G->TRUE_;
	// lift.state, STATE_BOTTOM, lift.absmax_z, lift.state == STATE_BOTTOM ? "" : " (timed out)"));
	if (E (lift)->state == G->TRUE_)
	{
		ternary = qstr::empty.id ();
	}
	else
	{
		ternary = qstr::timed_out.id ();
	}
	bi::sprintf (qstr::the_lift_came_down_state_g, E (lift)->state, G->TRUE_, E (lift)->absmax.z, ternary);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(self);
	bi::remove (self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_itemrules_test.qc:334
void VR_CrucialLiftTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrucialLiftTest_Run);
	int t0 = I (77503); // (read before written on a path: the VM's slot)
	int p, lift, gun, w;
	// VR_Test_BeginFlags("crucial_lift", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::crucial_lift, G->TRUE_);
	// entity p = self;
	p = G->self.ofs ();
	// entity lift = find(world, targetname, "lift1");
	lift = bi::find (G->world, fld::targetname, qstr::lift1).ofs ();
	// while(lift && lift.classname != "func_plat")
	for (;;)
	{
		frame.loop ();
		if (lift)
		{
			t0 = QI (QCPP_SNE (E (lift)->classname, qstr::func_plat));
		}
		t0 = QI (QF (lift) && QF (t0));
		if (!t0)
			break;
		// lift = find(lift, targetname, "lift1");
		lift = bi::find (Ent (lift), fld::targetname, qstr::lift1).ofs ();
	}
	// }
	// entity gun = find(world, target, "lift1");
	gun = bi::find (G->world, fld::target, qstr::lift1).ofs ();
	// while(gun && gun.classname != "weapon_supershotgun")
	for (;;)
	{
		frame.loop ();
		if (gun)
		{
			t0 = QI (QCPP_SNE (E (gun)->classname, qstr::weapon_supershotgun));
		}
		t0 = QI (QF (gun) && QF (t0));
		if (!t0)
			break;
		// gun = find(gun, target, "lift1");
		gun = bi::find (Ent (gun), fld::target, qstr::lift1).ofs ();
	}
	// }
	// if(mapname != "ad_crucial" || !lift || !gun)
	t0 = QI (QCPP_SNE (G->mapname, qstr::ad_crucial) || QCPP_ENOT (lift));
	if (QF (t0) || QCPP_ENOT (gun))
	{
		// VR_Test_Check(FALSE, sprintf("ad_crucial's lift1 and its super shotgun (map %s)", mapname));
		bi::sprintf (qstr::ad_crucial_s_lift1_and_its, G->mapname);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// VR_Test_Check(lift.state == ad_STATE_DISABLED, sprintf("the lift waits raised and locked for its target (state %g, top z %g)",
	t0 = QI (E (lift)->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// lift.state, lift.absmax_z));
	bi::sprintf (qstr::the_lift_waits_raised_and_locked, E (lift)->state, E (lift)->absmax.z);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VRSetMainHandGrabbingBit(p, TRUE);
	qc::VRSetMainHandGrabbingBit (Ent (p), G->TRUE_);
	// VR_ITT_Touch(p, gun);
	qc::VR_ITT_Touch (Ent (p), Ent (gun));
	// VRSetMainHandGrabbingBit(p, FALSE);
	qc::VRSetMainHandGrabbingBit (Ent (p), G->cVR_OffHand);
	// VR_Test_Check(gun.model == string_null && VR_WeaponUtil_EntHasWeapon(p, WID_SUPER_SHOTGUN),
	t0 = QI (QCPP_SEQ (E (gun)->model, G->string_null));
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 5.0f);
	}
	// "the map's super shotgun taken");
	qc::VR_Test_Check (float (QF (t0) && F (OFS_RETURN)), qstr::the_map_s_super_shotgun_taken);
	// VR_Test_Check(lift.state == STATE_DOWN, sprintf("its pickup sent the lift down (state %g)", lift.state));
	t0 = QI (E (lift)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	bi::sprintf (qstr::its_pickup_sent_the_lift_down, E (lift)->state);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// entity w = spawn();
	w = bi::spawn ().ofs ();
	// w.classname = "vr_cltest_wait";
	Ent (w).set (&qfields::classname, qstr::vr_cltest_wait);
	// w.enemy = lift;
	Ent (w).set (&qfields::enemy, Ent (lift));
	// w.ltime = time + 10;
	Ent (w).set (&qfields::ltime, G->time + 10.0f);
	// w.think = VR_CLTest_Wait;
	Ent (w).set (&qfields::think, G->VR_CLTest_Wait);
	// w.nextthink = time;
	Ent (w).set (&qfields::nextthink, G->time);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_names ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_names (F (OFS_PARM0));
}
void VR_ITT_Use ()
{
	float* const qg = qcvm->globals;
	qc::VR_ITT_Use ();
	QCPP_DONEG ();
}
void VR_ITT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ITT_Spawn (Str (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_ITT_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ITT_Touch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ITT_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_ITT_Set (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ITT_Case ()
{
	float* const qg = qcvm->globals;
	qc::VR_ITT_Case (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_ItemTargetsTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemTargetsTest_Run ();
	QCPP_DONEG ();
}
void VR_AmmoRollTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoRollTest_Run ();
	QCPP_DONEG ();
}
void VR_CtfParmsTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_CtfParmsTest_Run ();
	QCPP_DONEG ();
}
void VR_RDT_Clip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RDT_Clip ();
}
void VR_ReadyTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_ReadyTest_Start (game::self ());
	QCPP_DONEG ();
}
void VR_ReadyTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ReadyTest_Frame ();
	QCPP_DONEG ();
}
void VR_MjolnirModelTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_MjolnirModelTest_Run ();
	QCPP_DONEG ();
}
void VR_CLTest_Wait ()
{
	float* const qg = qcvm->globals;
	qc::VR_CLTest_Wait (game::self ());
	QCPP_DONEG ();
}
void VR_CrucialLiftTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_CrucialLiftTest_Run ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
