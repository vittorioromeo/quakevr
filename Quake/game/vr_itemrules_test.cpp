// vr_itemrules_test.cpp -- the game code of QuakeC's vr_itemrules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr_util.h"
#include "gview/vr_itemrules_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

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
constexpr int itemTouch = 8334;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_crucial {61015}; // "ad_crucial"
constexpr game::StrImm ad_crucial_s_lift1_and_its {61016}; // "ad_crucial's lift1 and its super shotgun (map %s)"
constexpr game::StrImm another_player_s_spawn_doesn_t {61004}; // "another player's spawn doesn't hold him: he fired (magazi..."
constexpr game::StrImm at_full_health {60977}; // "at full health"
constexpr game::StrImm at_full_health_a_honey_secret {60982}; // "at full health (a Honey secret)"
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


// vr_itemrules_test.qc:14
void VR_ITT_Use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Use);
	G->vr_itt_fired = G->vr_itt_fired + 1.0f;
}

// vr_itemrules_test.qc:20
Ent VR_ITT_Spawn (Str xClass, glm::vec3 xAt, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Spawn);
	int oldself = G->self.ofs ();
	int it = bi::spawn ().ofs ();
	bi::setorigin (Ent (it), xAt);
	Ent (it).set (&qfields::classname, xClass);
	Ent (it).set (&qfields::spawnflags, xFlags);
	Ent (it).set (&qfields::target, qstr::vr_itt_target);
	G->self = Ent (it);
	if (QCPP_SEQ (xClass, qstr::item_health))
	{
		qc::item_health (game::self ());
	}
	else if (QCPP_SEQ (xClass, qstr::item_shells))
	{
		qc::item_shells (game::self ());
	}
	else if (QCPP_SEQ (xClass, qstr::item_key1))
	{
		qc::item_key1 (game::self ());
		// else if(xClass == ITEM_NAME_ARMOR1) { item_armor1(); }
	}
	else if (QCPP_SEQ (xClass, G->ITEM_NAME_ARMOR1_))
	{
		qc::item_armor1 (game::self ());
	}
	else
	{
		qc::weapon_supershotgun (game::self ());
	}
	qc::VRPlaceItemNow ();
	G->self = Ent (oldself);
	return Ent (it);
}

// vr_itemrules_test.qc:40
void VR_ITT_Touch (Ent p, Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Touch);
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	p.set (&qfields::touchinghand, qk::cVR_MainHand);
	xItem.set (&qfields::handtouch_hand, qk::cVR_MainHand);
	xItem.set (&qfields::handtouch_ent, p);
	G->other = p;
	G->self = xItem;
	qc::itemTouch ();
	G->self = Ent (oldself);
	G->other = Ent (oldother);
}

// vr_itemrules_test.qc:55
void VR_ITT_Set (Ent p, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Set);
	float ternary, ternary_77503, ternary_77504, ternary_77505;
	float k = G->vr_itt_case;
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
		return;
	}
	if (k == 1.0f)
	{
		if (xStep != 0.0f)
		{
			ternary_77503 = 0.0f;
		}
		else
		{
			ternary_77503 = qc::VR_MaxAmmo (p, qk::AID_SHELLS);
		}
		p.set (&qfields::ammo_shells, ternary_77503);
		return;
	}
	if (k == 2.0f)
	{
		if (xStep != 0.0f)
		{
			qc::VR_ItemUtil_EntDelItem (p, qk::IID_KEY1);
			return;
		}
		qc::VR_ItemUtil_EntAddItem (p, qk::IID_KEY1);
		return;
	}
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
		return;
	}
	qc::VRSetMainHandGrabbingBit (p, xStep);
}

// vr_itemrules_test.qc:65
void VR_ITT_Case (Ent p, Str xClass, Str xWhat, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ITT_Case);
	bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	int it = qc::VR_ITT_Spawn (xClass, E (p)->origin + (G->v_forward * 64.0f), xFlags).ofs ();
	float t0 = (E (it)->handtouch == game::Fn (fnum::itemTouch)) || (E (it)->carry_use == game::Fn (fnum::itemTouch));
	bi::sprintf (qstr::s_its_pickup_goes_through_itemtouch, xClass);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float secrets = G->found_secrets;
	G->vr_itt_fired = 0.0f;
	qc::VR_ITT_Set (p, 0.0f);
	qc::VR_ITT_Touch (p, Ent (it));
	t0 = QCPP_SNE (E (it)->model, G->string_null) && (G->vr_itt_fired == 0.0f);
	bi::sprintf (qstr::s_touched_s_not_taken_s,
	             xClass,
	             xWhat,
	             QI (QCPP_SNE (E (it)->model, G->string_null)) ? qstr::still_there.id () : qstr::gone.id (),
	             G->vr_itt_fired);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if ((float)((int)xFlags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET) != 0.0f)
	{
		t0 = G->found_secrets == secrets;
		bi::sprintf (qstr::s_a_secret_not_taken_is, xClass, G->found_secrets, secrets);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	qc::VR_ITT_Set (p, 1.0f);
	qc::VR_ITT_Touch (p, Ent (it));
	t0 = QCPP_SEQ (E (it)->model, G->string_null) && (G->vr_itt_fired == 1.0f);
	bi::sprintf (qstr::s_taken_s_its_target_fired,
	             xClass,
	             QCPP_SEQ (E (it)->model, G->string_null) ? qstr::gone.id () : qstr::still_there.id (),
	             G->vr_itt_fired);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if ((float)((int)xFlags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET) != 0.0f)
	{
		t0 = G->found_secrets == (secrets + 1.0f);
		bi::sprintf (qstr::s_the_secret_taken_is_found, xClass, G->found_secrets, secrets);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	G->vr_itt_case = G->vr_itt_case + 1.0f;
}

// vr_itemrules_test.qc:96
void VR_ItemTargetsTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemTargetsTest_Run);
	qc::VR_Test_BeginFlags (qstr::itemtargets, qk::VR_TEST_LOUD);
	int p = G->self.ofs ();
	int counter = bi::spawn ().ofs ();
	Ent (counter).set (&qfields::classname, qstr::vr_itt_counter);
	Ent (counter).set (&qfields::targetname, qstr::vr_itt_target);
	Ent (counter).set (&qfields::use, game::Fn (fnum::VR_ITT_Use));
	float oldHealth = E (p)->health;
	float oldShells = E (p)->ammo_shells;
	float oldType = E (p)->armortype;
	float oldArmor = E (p)->armorvalue;
	float hadKey = qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_KEY1);
	qc::VR_Test_Check (qc::VRIsHandEmpty (Ent (p), qk::cVR_MainHand), qstr::the_main_hand_is_empty_for);
	G->vr_itt_case = 0.0f;
	qc::VR_ITT_Case (Ent (p), qstr::item_health, qstr::at_full_health, 0.0f);
	qc::VR_ITT_Case (Ent (p), qstr::item_shells, qstr::with_shells_at_the_cap, 0.0f);
	qc::VR_ITT_Case (Ent (p), qstr::item_key1, qstr::with_the_key_held, 0.0f);
	// VR_ITT_Case(p, ITEM_NAME_ARMOR1, "under red armour", 0);
	qc::VR_ITT_Case (Ent (p), Str (G->ITEM_NAME_ARMOR1_), qstr::under_red_armour, 0.0f);
	qc::VR_ITT_Case (Ent (p), qstr::weapon_supershotgun, qstr::by_a_hand_that_doesn_t, 0.0f);
	qc::VRSetMainHandGrabbingBit (Ent (p), 0.0f);
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		G->vr_itt_case = 0.0f;
		qc::VR_ITT_Case (Ent (p), qstr::item_health, qstr::at_full_health_a_honey_secret, qk::HONEY_SPAWNFLAG_ITEM_SECRET);
	}
	else
	{
		qc::VR_Test_Print (qstr::itemtargets_honey_s_extensions_off_here);
	}
	bi::remove (Ent (counter));
	qc::VRSetEntWeapon (Ent (p), qk::cVR_MainHand, WID_FIST);
	Ent (p).set (&qfields::health, oldHealth);
	Ent (p).set (&qfields::ammo_shells, oldShells);
	Ent (p).set (&qfields::armortype, oldType);
	Ent (p).set (&qfields::armorvalue, oldArmor);
	if (hadKey != 0.0f)
	{
		qc::VR_ItemUtil_EntAddItem (Ent (p), qk::IID_KEY1);
	}
	else
	{
		qc::VR_ItemUtil_EntDelItem (Ent (p), qk::IID_KEY1);
	}
	qc::VR_Test_Verdict ();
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
	QCPP_CALL (335798, 2, game::entry<qc::VR_Test_BeginFlags>);
	I (l_p) = I (g::self);
	QCPP_BUILTIN (335800, 0, 13); // spawn
	I (l_probe) = I (l_return);
	I (l_ok) = I (g::VR_TEST_LOUD_);
	I (l_names) = I (51081); // "item_shells"
	I (l_names + 1) = I (51082); // "item_spikes"
	I (l_names + 2) = I (51083); // "item_rockets"
	I (l_names + 3) = I (51087); // "item_cells"
	I (l_names + 4) = I (51084); // "item_lava_spikes"
	I (l_names + 5) = I (51085); // "item_multi_rockets"
	I (l_names + 6) = I (51086); // "item_plasma"
	I (l_names + 7) = I (54263); // "item_health"
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8294) = F (l_i) < 8.0f;
		if (!I (l_locked_8294))
			break;
		I (g::parm0) = I (l_i);
		I (OFS_RETURN) = I (l_names + game::arrayIndex (F (OFS_PARM0), 8));
		I (l_locked_8294) = QCPP_ADDRESS (I (l_probe), fld::classname, 335816);
		QCPP_STOREP (I (l_locked_8294), I (l_return));
		I (g::parm0) = I (l_probe);
		QCPP_CALL (335819, 1, game::entry<qc::IsAmmoBox>);
		F (l_locked_8294) = F (l_i) < 7.0f;
		F (l_locked_8294) = F (l_return) != F (l_locked_8294);
		if (I (l_locked_8294))
		{
			I (l_ok) = I (g::FALSE_);
			I (g::parm0) = I (l_i);
			I (OFS_RETURN) = I (l_names + game::arrayIndex (F (OFS_PARM0), 8));
			I (g::parm0) = I (l_probe);
			I (l_locked_8294) = I (g::return_);
			QCPP_CALL (335828, 1, game::entry<qc::IsAmmoBox>);
			I (g::parm0) = PR_SetEngineString ("ammoroll: IsAmmoBox(%s) is %g\n");
			I (g::parm1) = I (l_locked_8294);
			I (g::parm2) = I (l_return);
			QCPP_BUILTIN (335832, 3, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_CALL (335834, 1, game::entry<qc::VR_Test_Print>);
		}
		F (l_i) = F (l_i) + 1.0f;
	}
	I (g::parm0) = I (l_probe);
	QCPP_BUILTIN (335838, 1, 14); // remove
	I (g::parm0) = I (l_ok);
	I (g::parm1) = PR_SetEngineString (
	    "the seven ammo boxes (Rogue's lava nails, multi-rockets and plasma too) are ammo boxes, health isn't");
	QCPP_CALL (335841, 2, game::entry<qc::VR_Test_Check>);
	I (g::parm0) = I (g::vr_ammobox_rolled_map);
	I (g::parm1) = PR_SetEngineString ("the map's roll ran (the first PutClientInServer)");
	QCPP_CALL (335844, 2, game::entry<qc::VR_Test_Check>);
	F (l_locked_8294) = I (g::vr_ammobox_roller) == I (l_p);
	I (g::parm1) = QCPP_LOAD (I (g::vr_ammobox_roller), fld::classname);
	I (g::parm0) = PR_SetEngineString ("the last roll was against the player (%s)");
	QCPP_BUILTIN (335848, 2, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335851, 2, game::entry<qc::VR_Test_Check>);
	F (l_boxes) = 0.0f;
	F (l_once) = 0.0f;
	I (g::parm0) = I (g::world);
	QCPP_BUILTIN (335855, 1, 41); // nextent
	I (l_e) = I (l_return);
	for (;;)
	{
		if (!I (l_e))
			break;
		I (g::parm0) = I (l_e);
		QCPP_CALL (335859, 1, game::entry<qc::IsAmmoBox>);
		F (l_locked_8294) = F (l_return) != 0.0f;
		if (I (l_locked_8294))
		{
			F (l_boxes) = F (l_boxes) + 1.0f;
			I (l_locked_8294) = QCPP_LOAD (I (l_e), fld::vr_ammobox_rolls);
			F (l_locked_8294) = F (l_locked_8294) == 1.0f;
			if (I (l_locked_8294))
			{
				F (l_once) = F (l_once) + 1.0f;
			}
			else
			{
				I (g::parm1) = QCPP_LOAD (I (l_e), fld::classname);
				QCPP_LOADV (g::parm2, I (l_e), fld::origin);
				I (g::parm3) = QCPP_LOAD (I (l_e), fld::vr_ammobox_rolls);
				I (g::parm0) = PR_SetEngineString ("ammoroll: %s at %v rolled %g times\n");
				QCPP_BUILTIN (335872, 4, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_CALL (335874, 1, game::entry<qc::VR_Test_Print>);
			}
		}
		I (g::parm0) = I (l_e);
		QCPP_BUILTIN (335876, 1, 41); // nextent
		I (l_e) = I (l_return);
	}
	F (l_locked_8294) = F (l_boxes) > 0.0f;
	F (86159) = F (l_once) == F (l_boxes);
	F (l_locked_8294) = F (l_locked_8294) && F (86159);
	I (g::parm0) = PR_SetEngineString ("each of the map's %g ammo boxes rolled exactly once (%g)");
	I (g::parm1) = I (l_boxes);
	I (g::parm2) = I (l_once);
	QCPP_BUILTIN (335885, 3, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335888, 2, game::entry<qc::VR_Test_Check>);
	I (g::vr_ammobox_roller) = I (g::world);
	I (l_locked_8294) = QCPP_LOAD (I (l_p), fld::v_angle_y);
	QCPP_MULFV (g::parm0, l_locked_8294, 53614);
	QCPP_BUILTIN (335892, 1, 2); // makevectors
	I (l_oldself) = I (g::self);
	QCPP_BUILTIN (335894, 0, 13); // spawn
	I (l_box) = I (l_return);
	QCPP_LOADV (86059, I (l_p), fld::origin);
	QCPP_MULVF (86091, g::v_forward, 623);
	QCPP_VADD (86059, 86059, 86091);
	I (g::parm0) = I (l_box);
	QCPP_VSTORE (g::parm1, 86059);
	QCPP_BUILTIN (335901, 2, 3); // setorigin
	I (l_locked_8294) = QCPP_ADDRESS (I (l_box), fld::classname, 335902);
	QCPP_STOREP (I (l_locked_8294), I (51081)); // "item_shells"
	I (g::self) = I (l_box);
	QCPP_CALL (335905, 0, game::entrySelf<qc::item_shells>);
	QCPP_CALL (335906, 0, game::entry<qc::VRPlaceItemNow>);
	I (g::self) = I (l_oldself);
	I (l_locked_8294) = QCPP_LOAD (I (l_box), fld::vr_ammobox_rolls);
	F (l_locked_8294) = F (l_locked_8294) == 1.0f;
	F (86159) = I (g::vr_ammobox_roller) == I (l_p);
	F (l_locked_8294) = F (l_locked_8294) && F (86159);
	I (g::parm1) = QCPP_LOAD (I (l_box), fld::vr_ammobox_rolls);
	I (g::parm2) = QCPP_LOAD (I (g::vr_ammobox_roller), fld::classname);
	I (g::parm0) = PR_SetEngineString ("a box placed now rolled once at its placement (%g), against the player (%s)");
	QCPP_BUILTIN (335915, 3, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335918, 2, game::entry<qc::VR_Test_Check>);
	// (a coop respawn's PutClientInServer)
	I (g::parm0) = I (l_p);
	QCPP_CALL (335920, 1, game::entry<qc::SpawnAllAmmoBoxWeapons>);
	F (l_again) = 0.0f;
	I (g::parm0) = I (g::world);
	QCPP_BUILTIN (335923, 1, 41); // nextent
	I (l_e2) = I (l_return);
	for (;;)
	{
		if (!I (l_e2))
			break;
		I (g::parm0) = I (l_e2);
		QCPP_CALL (335927, 1, game::entry<qc::IsAmmoBox>);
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
		I (g::parm0) = I (l_e2);
		QCPP_BUILTIN (335937, 1, 41); // nextent
		I (l_e2) = I (l_return);
	}
	F (l_locked_8294) = F (l_again) == 0.0f;
	I (g::parm0) = PR_SetEngineString ("the map's roll asked again rolls nothing (%g boxes rolled more than once)");
	I (g::parm1) = I (l_again);
	QCPP_BUILTIN (335943, 2, 65); // sprintf
	I (g::parm0) = I (l_locked_8294);
	I (g::parm1) = I (l_return);
	QCPP_CALL (335946, 2, game::entry<qc::VR_Test_Check>);
	I (g::parm0) = I (l_box);
	QCPP_BUILTIN (335948, 1, 14); // remove
	QCPP_CALL (335949, 0, game::entry<qc::VR_Test_Verdict>);
	QCPP_RETURN (0, 335950);
	return;
}

// vr_itemrules_test.qc:202
void VR_CtfParmsTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CtfParmsTest_Run);
	qc::VR_Test_BeginFlags (qstr::ctfparms, qk::VR_TEST_LOUD);
	int p = G->self.ofs ();
	float oldTeamplay = qbi::cvar_hget (G->cvarh_teamplay);
	Ent (p).set (&qfields::weaponflags, 1.0f);
	Ent (p).set (&qfields::weaponflags2, 1.0f);
	Ent (p).set (&qfields::holsterweaponflags2, 1.0f);
	// (the axe's record; the holsters' ids are theirs)
	if (E (p)->holsterweaponinst2)
	{
		E (p)->holsterweaponinst2.set (&qfields::wi_clip, 7.0f);
	}
	Ent (p).set (&qfields::steam, 2.0f);
	bi::cvar_set (qstr::teamplay, Str (QI (bi::ftos (qk::TEAM_CTF).bits ())));
	qc::SetChangeParms ();
	bi::cvar_set (qstr::teamplay, Str (QI (bi::ftos (oldTeamplay).bits ())));
	float bad = 0.0f;
	if (((((((G->parm23 || G->parm24) || G->parm25) || G->parm26) || G->parm27) || G->parm28) || G->parm29) || G->parm30)
	{
		bad = bad + 1.0f;
	}
	if ((((((G->parm31 || G->parm32) || G->parm33) || G->parm34) || G->parm35) || G->parm37) || G->parm38)
	{
		bad = bad + 2.0f;
	}
	if (((((((G->parm41 || G->parm42) || G->parm43) || G->parm44) || G->parm45) || G->parm46) || G->parm47) || G->parm48)
	{
		bad = bad + 4.0f;
	}
	int t0 = QI (bad == 0.0f);
	bi::sprintf (qstr::the_weapons_flags_magazines_and_ids, bad);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(parm8 == WID_FIST && parm14 == WID_SHOTGUN && parm13 == WID_AXE,
	t0 = QI ((G->parm8 == 0.0f) && (G->parm14 == 4.0f) && (G->parm13 == 2.0f));
	bi::sprintf (qstr::the_loadout_is_a_new_game, G->parm8, G->parm13, G->parm14);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	t0 = QI (G->parm22 == 2.0f);
	bi::sprintf (qstr::the_team_is_kept_parm22_g, G->parm22);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	t0 = QI (G->parm49 == G->qvr_weaponinst_next);
	bi::sprintf (qstr::the_next_weapon_id_is_kept, G->parm49, G->qvr_weaponinst_next);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
}

// vr_itemrules_test.qc:235
float VR_RDT_Clip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RDT_Clip);
	// float() VR_RDT_Clip = { return VRGetEntWeaponClip(VR_Player(), cVR_MainHand); };
	return qc::VRGetEntWeaponClip (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())), qk::cVR_MainHand);
}

// vr_itemrules_test.qc:238
void VR_ReadyTest_Start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ReadyTest_Start);
	qc::VR_Test_BeginFlags (qstr::readytime, qk::VR_TEST_LOUD);
	int p = self.ofs ();
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_SHOTGUN, 0.0f, qc::WeaponIdToBaseClipSize (WID_SHOTGUN));
	F (OFS_RETURN) = qbi::max_ (E (p)->ammo_shells, 25.0f);
	Ent (p).set (&qfields::ammo_shells, F (OFS_RETURN));
	int t0 = QI ((E (p)->vr_readytime > 0.0f) && (E (p)->vr_readytime <= G->time));
	bi::sprintf (qstr::his_spawn_set_his_own_vr, E (p)->vr_readytime, G->time);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	G->vr_rdt_other = Ent (bi::spawn ().ofs ());
	G->vr_rdt_other.set (&qfields::classname, qstr::vr_rdt_other);
	// (another player just spawned)
	G->vr_rdt_other.set (&qfields::vr_readytime, G->time + 30.0f);
	G->vr_rdt_clip = qc::VR_RDT_Clip ();
	bi::localcmd (qstr::vr_mock_button_main_trigger_1);
	G->vr_rdt_frames = 0.0f;
	G->vr_rdt_step = 1.0f;
}

// vr_itemrules_test.qc:255
void VR_ReadyTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ReadyTest_Frame);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	G->vr_rdt_frames = G->vr_rdt_frames + 1.0f;
	if ((G->vr_rdt_step == 1.0f) && (G->vr_rdt_frames >= 20.0f))
	{
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
		float t90 = qc::VR_RDT_Clip ();
		t0 = t90 < G->vr_rdt_clip;
		F (OFS_RETURN) = qc::VR_RDT_Clip ();
		bi::sprintf (qstr::another_player_s_spawn_doesn_t, G->vr_rdt_clip, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_rdt_step = 2.0f;
		G->vr_rdt_frames = 0.0f;
		return;
	}
	if ((G->vr_rdt_step == 2.0f) && (G->vr_rdt_frames >= 40.0f))
	{
		// (his own spawn)
		Ent (p).set (&qfields::vr_readytime, G->time + 30.0f);
		// (loaded again)
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (WID_SHOTGUN);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_SHOTGUN, 0.0f, F (OFS_RETURN));
		G->vr_rdt_clip = qc::VR_RDT_Clip ();
		t0 = G->vr_rdt_clip > 0.0f;
		bi::sprintf (qstr::the_shotgun_is_loaded_again_g, G->vr_rdt_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_mock_button_main_trigger_1);
		G->vr_rdt_step = 3.0f;
		G->vr_rdt_frames = 0.0f;
		return;
	}
	if ((G->vr_rdt_step == 3.0f) && (G->vr_rdt_frames >= 20.0f))
	{
		bi::localcmd (qstr::vr_mock_button_main_trigger_0);
		float t91 = qc::VR_RDT_Clip ();
		t0 = t91 == G->vr_rdt_clip;
		F (OFS_RETURN) = qc::VR_RDT_Clip ();
		bi::sprintf (qstr::his_own_spawn_holds_him_he, G->vr_rdt_clip, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::vr_readytime, G->time);
		bi::remove (G->vr_rdt_other);
		G->vr_rdt_step = 0.0f;
		qc::VR_Test_Verdict ();
	}
}

// vr_itemrules_test.qc:293
void VR_MjolnirModelTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MjolnirModelTest_Run);
	qc::VR_Test_BeginFlags (qstr::mjolnirmodel, qk::VR_TEST_LOUD);
	int p = G->self.ofs ();
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_MJOLNIR, 0.0f, 0.0f);
	Ent (p).set (&qfields::weapon, WID_MJOLNIR);
	qc::CheckPowerups (game::self ());
	int t0 = QI ((E (p)->modelindex != 0.0f) && (E (p)->modelindex == G->modelindex_player));
	bi::sprintf (qstr::holding_mjolnir_model_index_g_player, E (p)->modelindex, G->modelindex_player);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	float hadHealth = E (p)->health;
	Ent (p).set (&qfields::pain_finished, 0.0f);
	qc::player_pain (game::self (), G->world, 1.0f);
	QCALLD (E (p)->think);
	t0 = QI (E (p)->modelindex == G->modelindex_player);
	bi::sprintf (qstr::in_pain_holding_mjolnir_model_index, E (p)->modelindex);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	Ent (p).set (&qfields::health, hadHealth);
	qc::VRSetEntWeapon (Ent (p), qk::cVR_MainHand, WID_FIST);
	Ent (p).set (&qfields::weapon, WID_FIST);
	qc::VR_Test_Verdict ();
}

// vr_itemrules_test.qc:320
void VR_CLTest_Wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CLTest_Wait);
	int lift = self->enemy.ofs ();
	if (E (lift)->state != qk::STATE_BOTTOM && G->time < self->ltime)
	{
		self.set (&qfields::nextthink, G->time);
		return;
	}
	float t0 = E (lift)->state == qk::STATE_BOTTOM;
	bi::sprintf (qstr::the_lift_came_down_state_g,
	             E (lift)->state,
	             qk::STATE_BOTTOM,
	             E (lift)->absmax.z,
	             E (lift)->state == qk::STATE_BOTTOM ? qstr::empty.id () : qstr::timed_out.id ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (self);
	qc::VR_Test_Verdict ();
}

// vr_itemrules_test.qc:334
void VR_CrucialLiftTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrucialLiftTest_Run);
	int t0 = I (77503); // (read before written on a path: the VM's slot)
	qc::VR_Test_BeginFlags (qstr::crucial_lift, qk::VR_TEST_LOUD);
	int p = G->self.ofs ();
	int lift = bi::find (G->world, fld::targetname, qstr::lift1).ofs ();
	while (frame.turn ())
	{
		if (lift)
		{
			t0 = QI (QCPP_SNE (E (lift)->classname, qstr::func_plat));
		}
		t0 = QI (QF (lift) && QF (t0));
		if (!t0)
			break;
		lift = bi::find (Ent (lift), fld::targetname, qstr::lift1).ofs ();
	}
	int gun = bi::find (G->world, fld::target, qstr::lift1).ofs ();
	while (frame.turn ())
	{
		if (gun)
		{
			t0 = QI (QCPP_SNE (E (gun)->classname, qstr::weapon_supershotgun));
		}
		t0 = QI (QF (gun) && QF (t0));
		if (!t0)
			break;
		gun = bi::find (Ent (gun), fld::target, qstr::lift1).ofs ();
	}
	if (QCPP_SNE (G->mapname, qstr::ad_crucial) || QCPP_ENOT (lift) || QCPP_ENOT (gun))
	{
		bi::sprintf (qstr::ad_crucial_s_lift1_and_its, G->mapname);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		return;
	}
	t0 = QI (E (lift)->state == qk::ad_STATE_DISABLED);
	bi::sprintf (qstr::the_lift_waits_raised_and_locked, E (lift)->state, E (lift)->absmax.z);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VRSetMainHandGrabbingBit (Ent (p), 1.0f);
	qc::VR_ITT_Touch (Ent (p), Ent (gun));
	qc::VRSetMainHandGrabbingBit (Ent (p), 0.0f);
	t0 = QI (QCPP_SEQ (E (gun)->model, G->string_null));
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), WID_SUPER_SHOTGUN);
	}
	qc::VR_Test_Check (float (QF (t0) && F (OFS_RETURN)), qstr::the_map_s_super_shotgun_taken);
	t0 = QI (E (lift)->state == qk::STATE_DOWN);
	bi::sprintf (qstr::its_pickup_sent_the_lift_down, E (lift)->state);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	int w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, qstr::vr_cltest_wait);
	Ent (w).set (&qfields::enemy, Ent (lift));
	Ent (w).set (&qfields::ltime, G->time + 10.0f);
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_CLTest_Wait));
	Ent (w).set (&qfields::nextthink, G->time);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
