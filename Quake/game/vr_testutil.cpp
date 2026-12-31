// vr_testutil.cpp -- the game code of QuakeC's vr_testutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/items.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "gview/vr_testutil.h"
#include "game_fields.h"
#include "game_ent.h"
#include "cvar.h"
#include "host.h"

#ifdef QVR_TESTS
	#include "vr_test_result.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// Grab through the normal hand contact path under either pickup rule. A body overlap
// deliberately leaves a physical weapon on the map.
void VR_Test_GrabWeapon (Ent player, Ent pickup, float hand)
{
	QCPP_VM ();
	const game::SelfScope scope (pickup);
	const Ent other = G->other;
	const auto taken = G->item_taken;
	const float touching = player->touchinghand;
	const float bits = player->vrbits0;
	const float grab = hand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_GRABBING : qk::QVR_VRBITS0_OFFHAND_GRABBING;
	player.set (&qfields::touchinghand, hand);
	player.set (&qfields::vrbits0, float (int (bits) | int (grab)));
	G->other = player;
	qc::weapon_touch ();
	G->other = other;
	G->item_taken = taken;
	player.set (&qfields::vrbits0, bits);
	player.set (&qfields::touchinghand, touching);
}

// vr_testutil.qc:18
void VR_Test_Begin (Str tag)
{
	QCPP_FN (VR_Test_Begin);
	G->vr_test_tag = tag;
	G->vr_test_pass = 0.0f;
	G->vr_test_fail = 0.0f;
	G->vr_test_flags = 0.0f;
	// (a test inside another given up: forgotten)
	G->vr_test_nested = 0.0f;
}

// vr_testutil.qc:36
void VR_Test_BeginFlags (Str tag, float flags)
{
	QCPP_FN (VR_Test_BeginFlags);
	qc::VR_Test_Begin (tag);
	G->vr_test_flags = flags;
}

// vr_testutil.qc:43
void VR_Test_Print (Str s)
{
	QCPP_FN (VR_Test_Print);
	if ((float)((int)G->vr_test_flags & (int)qk::VR_TEST_LOUD) != 0.0f)
	{
		bi::bprint (s);
		return;
	}
	// if(vr_test_flags & VR_TEST_LOUD) bprint(s); else dprint(s);
	bi::dprint (s);
}

// vr_testutil.qc:49
void VR_Test_Check (float ok, Str what)
{
	QCPP_FN (VR_Test_Check);
	int ternary;
	if (ok != 0.0f)
	{
		G->vr_test_pass = G->vr_test_pass + 1.0f;
	}
	else
	{
		G->vr_test_fail = G->vr_test_fail + 1.0f;
	}
	if (!ok || !(float)((int)G->vr_test_flags & (int)qk::VR_TEST_QUIET))
	{
		if (ok != 0.0f)
		{
			ternary = QS ("PASS").id ();
		}
		else
		{
			ternary = QS ("FAIL").id ();
		}
		qc::VR_Test_Print (Str (QI (bi::sprintf (QS ("%s: %s %s\n"), G->vr_test_tag, ternary, what).bits ())));
	}
}

// vr_testutil.qc:57
void VR_Test_Count (float ok)
{
	QCPP_FN (VR_Test_Count);
	if (ok != 0.0f)
	{
		G->vr_test_pass = G->vr_test_pass + 1.0f;
		return;
	}
	G->vr_test_fail = G->vr_test_fail + 1.0f;
}

// vr_testutil.qc:64
void VR_Test_Verdict ()
{
	QCPP_FN (VR_Test_Verdict);
	if (const int unknown = VR_QC_SettingsUnknown ())
	{
		G->vr_test_fail += 1.0f;
		bi::bprint (
		    bi::sprintf (QS ("%s: FAIL %g name(s) read by bi::setting are no setting (\"which is no setting\" lines)\n"),
		                 G->vr_test_tag,
		                 (float)unknown));
	}
	int line = bi::sprintf (QS ("%s: %g passed, %g failed"), G->vr_test_tag, G->vr_test_pass, G->vr_test_fail).id ();
	if ((float)((int)G->vr_test_flags & (int)qk::VR_TEST_ECHO) != 0.0f)
	{
		bi::localcmd (bi::sprintf (QS ("echo \"%s\"\n"), line));
		return;
	}
	// (a quiet test's verdict shows without developer prints too: a run's end is always seen)
	if (!((int)G->vr_test_flags & 1) && !developer.value)
	{
		bi::bprint (bi::strcat (Str (line), QS ("\n")));
		return;
	}
	qc::VR_Test_Print (Str (QI (bi::strcat (Str (line), QS ("\n")).bits ())));
}

// vr_testutil.qc:73
void VR_Test_VerdictPart (Str part)
{
	QCPP_FN (VR_Test_VerdictPart);
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("%s: %s %g passed, %g failed\n"), G->vr_test_tag, part, G->vr_test_pass, G->vr_test_fail).bits ())));
}

// vr_testutil.qc:82
void VR_Test_Nest (Str tag, float flags)
{
	QCPP_FN (VR_Test_Nest);
	if (G->vr_test_nested)
	{
		// Only one persistent section fits in this VM. Keep reporting into
		// the current one and balance the extra Unnest without losing it.
		G->vr_test_nested += 1.f;
		qc::VR_Test_Check (0.f, QS ("overlapping multi-frame test sections"));
		return;
	}
	G->vr_test_outer_tag = G->vr_test_tag;
	G->vr_test_outer_pass = G->vr_test_pass;
	G->vr_test_outer_fail = G->vr_test_fail;
	G->vr_test_outer_flags = G->vr_test_flags;
	qc::VR_Test_BeginFlags (tag, flags);
	G->vr_test_nested = 1.0f;
}

// vr_testutil.qc:92
void VR_Test_Unnest ()
{
	QCPP_FN (VR_Test_Unnest);
	if (!QI (G->vr_test_nested))
	{
		return;
	}
	G->vr_test_nested -= 1.f;
	if (G->vr_test_nested)
		return;
	G->vr_test_tag = G->vr_test_outer_tag;
	// Restore the parent report without losing a nested suite's assertions.
	const auto result = game::mergeResults ({static_cast<int> (G->vr_test_outer_pass),
	                                         static_cast<int> (G->vr_test_outer_fail)},
	                                        {static_cast<int> (G->vr_test_pass), static_cast<int> (G->vr_test_fail)});
	G->vr_test_pass = result.passed;
	G->vr_test_fail = result.failed;
	G->vr_test_flags = G->vr_test_outer_flags;
}

// vr_testutil.qc:110
Ent VR_Test_Spawn (Ent player, float kind, glm::vec3 at, float yaw)
{
	QCPP_FN (VR_Test_Spawn);
	int ternary;
	int oldself = G->self.ofs ();
	int dispenser = bi::spawn ().ofs ();
	Ent (dispenser).set (&qfields::weapon, kind);
	bi::setorigin (Ent (dispenser), at);
	if (yaw >= 0.0f)
	{
		QSETF (dispenser, fld::angles_y, 85352, yaw);
	}
	G->self = Ent (dispenser);
	G->activator = player;
	// (a tool's spawn: the plain monster, never its armed replacement: vr_armedrepl.qc)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::func_enemy_dispenser_use ();
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	int made = G->self.ofs ();
	G->self = Ent (oldself);
	bi::remove (Ent (dispenser));
	if (made == dispenser)
	{
		ternary = G->world.ofs ();
		return Ent (ternary);
	}
	ternary = made;
	return Ent (ternary);
}

// vr_testutil.qc:132
void VR_TestsFrame ()
{
	QCPP_FN (VR_TestsFrame);
	qc::MG_TestFrame ();
	qc::MG_TriggerTestFrame ();
	qc::MG1_H_TestFrame ();
	qc::MGH_TestFrame ();
	qc::MG3_TestFrame ();
	// vr_test_monsters (vr_monsters_test.qc)
	qc::VR_MonstersTest_Frame ();
	// vr_test_meleearc (vr_meleearc_test.qc)
	qc::VR_MeleeArcTest_Frame ();
	// vr_test_aimcone (vr_aimcone_test.qc)
	qc::VR_AimConeTest_Frame ();
	// vr_mg3_wtest (vr_mg3_weapons_test.qc)
	qc::MG3_WeaponsTestFrame ();
	// vr_np_test (vr_nailpistol_test.qc)
	qc::VR_NailPistol_TestFrame ();
	// vr_magslide_test (vr_magslide_test.qc)
	qc::VR_MagSlide_TestFrame ();
	// vr_nail_test (vr_nail_test.qc)
	qc::VR_NailTest_Frame ();
	// vr_flare_test (vr_flaregun_test.qc)
	qc::VR_FlareGun_TestFrame ();
	// vr_ammocolor_test (vr_ammocolor_test.qc)
	qc::VR_AmmoColor_TestFrame ();
	// vr_rv_test (vr_revolver_test.qc)
	qc::VR_Revolver_TestFrame ();
	// vr_mg3_mtest (vr_mg3_monsters_test.qc)
	qc::MG3_MonstersTestFrame ();
	// AD support: vr_ad_mtest (vr_ad_monsters_test.qc)
	qc::AD_MonstersTestFrame ();
	// vr_mg3_btest (vr_mg3_bestiary_test.qc)
	qc::MG3_BestiaryTestFrame ();
	// vr_mg3_shubtest (vr_mg3_shub_test.qc)
	qc::MG3_ShubTestFrame ();
	// vr_mg3_ctest (vr_mg3_chthon_test.qc)
	qc::MG3_ChthonTestFrame ();
	// VR: embedded blades (vr_embed_test, vr_embed_test.qc)
	qc::VR_Embed_TestFrame ();
	// VR: the armour plates on the player (vr_pp_test, vr_playerplates_test.qc)
	qc::VR_PP_TestFrame ();
	// VR: the small gibs' tests (vr_smallgibs_test, vr_smallgibs_test.qc)
	qc::VR_SmallGib_TestFrame ();
	// VR: every monster's head and gibs as props (vr_gibprops_test, vr_gibprops_test.qc)
	qc::VR_GibProps_TestFrame ();
	// VR: the props' impact rule (vr_prop_impact_test, vr_propimpact_test.qc)
	qc::VR_PropImp_TestFrame ();
	// VR: the nearest live monster killed by a shot struck where asked (vr_test_kill <n>, combat.qc)
	qc::VR_TestKill_Frame ();
	// VR: the nearest live monster hurt by a shot of the player's (vr_test_hurt <damage>, combat_test.qc)
	qc::VR_TestHurt_Frame ();
	// VR: the nearest live monster struck where asked, never killed (vr_test_hit <n>, vr_hitreact.qc)
	qc::VR_TestHit_Frame ();
	// VR: the cap on dropped enemy weapons' test (vr_dropcap_test, vr_dropcap_test.qc)
	qc::VR_DropCapTest_Frame ();
	// VR: armour on armed humanoids' test (vr_agarmor_test, vr_agarmor_test.qc)
	qc::VR_AgArmor_TestFrame ();
	// VR: worn backpacks' test (vr_wornpack_test, vr_wornpack_test.qc)
	qc::VR_WornPack_TestFrame ();
	// VR: the 11-08 round's ragdoll fixes (vr_rag1108_test, vr_rag1108_test.qc)
	qc::VR_Rag1108_TestFrame ();
	// VR: a ragdoll smashed into a wall: its sound and blood (vr_ragsmash_test, vr_ragsmash_test.qc)
	qc::VR_RagSmash_TestFrame ();
	// VR: ragdolls crushed by doors (vr_crush_test, vr_crush_test.qc)
	qc::VR_CrushTest_Frame ();
	// VR: the enemies' footsteps' test (vr_footstep_test, vr_footstep_test.qc)
	qc::VR_Footstep_TestFrame ();
	// VR: the player's body-shape hit rate (vr_sphit_test, vr_crouch_test.qc)
	qc::VR_SphitTest_Frame ();
	// VR: the crouched box's shots test (vr_crouch_test, vr_crouch_test.qc)
	qc::VR_CrouchTest_Frame ();
	// VR: shooting yourself (vr_selfshot_test, vr_selfshot_test.qc)
	qc::VR_SelfShotTest_Frame ();
	// VR: his 11-16 notes: looping sounds stopped, no wet shine on the never wet (vr_v1116_test, vr_v1116_test.qc)
	qc::VR_V1116Test_Frame ();
	// VR: the player disarmed (vr_pd_test, vr_playerdisarm_test.qc)
	qc::VR_PlayerDisarmTest_Frame ();
	// VR: deathmatch's rules with VR weapons and bots (vr_dm_test, vr_dmrules_test.qc)
	qc::VR_DMRulesTest_Frame ();
	// VR: bots from his 2026-11-21 notes (vr_dm_test 13-15, vr_bots_test.qc)
	qc::VR_BotsTest_Frame ();
	// VR: the disarm grab at a bot's or a player's drawn weapon (vr_dm_test 16-18, vr_botgrab_test.qc)
	qc::VR_BotGrabTest_Frame ();
	// VR: bots on the navmesh beside their waypoints (vr_dm_test 19-20, vr_botnav_test.qc)
	qc::VR_BotNavTest_Frame ();
	// VR: a dying player's and bot's weapons dropped as they were (vr_dm_test 21, vr_deathdrop_test.qc)
	qc::VR_DeathDropTest_Frame ();
	// VR: spawns on a map with no deathmatch start, Dwell's (vr_dm_test 22, vr_spawnloop_test.qc)
	qc::VR_SpawnLoopTest_Frame ();
	// VR: the bayonet in multiplayer: one given, every record's attachment reported (vr_dm_test 25-27, vr_attach_test.qc)
	qc::VR_AttachMPTest_Frame ();
	// VR: what projectiles keep of your motion (vr_projinherit_test, vr_projinherit_test.qc)
	qc::VR_ProjInheritTest_Frame ();
	// VR: one fuse for every grenade, the launched ones' countdown (vr_grenfuse_test, vr_grenfuse_test.qc)
	qc::VR_GrenFuseTest_Frame ();
	// VR: the physics review's item and gib bugs (vr_physbugs_items_test, vr_physbugs_items_test.cpp)
	qc::VR_PhysbugsItemsTest_Frame ();
	// VR: the flatscreen keys seen by the game code (vr_flatkeys_test, vr_flatkeys_test.qc)
	qc::VR_FlatKeysTest_Frame ();
	// VR: pickups in flat-screen play (vr_flatitems_test, vr_flatitems_test.qc)
	qc::VR_FlatItemsTest_Frame ();
	// VR: a flat-screen walk through a teleporter (vr_flatgate_test, vr_flatgate_test.qc)
	qc::VR_FlatGateTest_Frame ();
	// VR: flat-screen crouch speed and swimming (vr_flatmove_test, vr_flatmove_test.qc)
	qc::VR_FlatMoveTest_Frame ();
	// VR: blood at point blank (vr_flatblood_test, vr_flatblood_test.qc)
	qc::VR_FlatBloodTest_Frame ();
	// VR: the flat-screen swap key with two-handed weapons and carried things (vr_flatswap_test, vr_flatswap_test.qc)
	qc::VR_FlatSwapTest_Frame ();
	// VR: the run mutators Randomized Pickups and Ironman (vr_runpickups_test, vr_ironman_test: vr_run_test.qc)
	qc::VR_RunTest_Frame ();
	// VR: decapitation's tests (vr_decap_test, vr_decap.qc)
	qc::VR_Decap_TestFrame ();
	// VR: the swept blade's test (vr_melee_sweep_test, vr_melee_sweep_test.qc)
	qc::VR_Melee_SweepTestFrame ();
	// VR: limb gore's tests (vr_limb_test, vr_limbs_test.qc)
	qc::VR_Limb_TestFrame ();
	// VR: the weapon pickups' tests (vr_pickup_test, vr_pickup_test.qc)
	qc::VR_PickupTest_Frame ();
	// VR: the weapons' damage credit test (vr_dmgcredit_test, vr_dmgcredit_test.qc)
	qc::VR_DCTest_Frame ();
	// VR: the armed grunts' tests (vr_agrunt_test, vr_armedgrunt_test.qc)
	qc::VR_AGTest_Frame ();
	// VR: the armed humanoids' tuning (vr_agtune_test, vr_agtune_test.qc)
	qc::VR_AGTune_TestFrame ();
	// VR: the training dummy's tests (vr_dummy_test, vr_dummy.qc)
	qc::VR_Dummy_TestFrame ();
	// VR: every hit ladder on every material (vr_impact_qc_test, vr_impacts_test.qc)
	qc::VR_ImpTest_Frame ();
	// VR: the burning tests (vr_burn_test, vr_burning.qc)
	qc::VR_Burn_TestFrame ();
	// VR: the shared systems' tests and dumps (vr_systems_test, vr_systems_test.qc)
	qc::VR_SysTest_Frame ();
	// VR: the incandescent blades' tests (vr_hotblade_test, vr_hotblade.qc)
	qc::VR_HotBlade_TestFrame ();
	// VR: your two weapons clashing (vr_clash_test, vr_ownclash_test.qc)
	qc::VR_Clash_TestFrame ();
	// VR: lightning's lasting shock's test (vr_shock_hit_test, vr_shock.qc)
	qc::VR_Shock_TestFrame ();
	// VR: lightning's burns on the wall (vr_burnmark_test, vr_burnmark_test.qc)
	qc::VR_BurnMark_TestFrame ();
	// VR: lightning electrifying water (vr_waterzap_test, vr_waterzap_test.qc)
	qc::VR_WaterZap_TestFrame ();
	// VR: struck by lightning, the arcs on your arms (vr_shockarcs_test, vr_shockarcs_test.qc)
	qc::VR_ShockArcs_TestFrame ();
	// VR: every hit dents, the damage paths' test (vr_dents_test, vr_dents_test.qc)
	qc::VR_DentsTest_Frame ();
	// VR: the Survival Arena's tests (vr_arena_test, vr_arena_test.qc)
	qc::VR_ARENA_Test_Frame ();
	// VR: the Survival Arena's perk tests (vr_arena_perks_test, vr_arena_perks_test.qc)
	qc::VR_ARENA_PERKS_Test_Frame ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
