// vr_testutil.cpp -- the game code of QuakeC's vr_testutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int dprint = 22;
constexpr int localcmd = 39;
constexpr int strcat = 9630;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Test_Begin = 540;
constexpr int VR_Test_BeginFlags = 541;
constexpr int VR_Test_Print = 542;
constexpr int VR_Test_Check = 543;
constexpr int VR_Test_Count = 544;
constexpr int VR_Test_Verdict = 545;
constexpr int VR_Test_VerdictPart = 546;
constexpr int VR_Test_Nest = 547;
constexpr int VR_Test_Unnest = 548;
constexpr int VR_Test_Spawn = 549;
constexpr int VR_TestsFrame = 550;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_testutil.qc:18
void VR_Test_Begin (int tag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Begin, 7);
	// vr_test_tag = tag;
	G->vr_test_tag = game::Str (tag);
	// vr_test_pass = 0;
	G->vr_test_pass = 0.0f;
	// vr_test_fail = 0;
	G->vr_test_fail = 0.0f;
	// vr_test_flags = 0;
	G->vr_test_flags = 0.0f;
	// vr_test_nested = FALSE; // (a test inside another given up: forgotten)
	G->vr_test_nested = G->cVR_OffHand;
	// if(vr_cvar_handles_bad > 0)
	if (G->vr_cvar_handles_bad > 0.0f)
	{
		// vr_test_fail = 1;
		G->vr_test_fail = 1.0f;
		// vr_cvar_handles_bad));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53504, "%s: FAIL %g cvar handle(s) name no cvar or tunable (\"cvar_hm..."), tag, G->vr_cvar_handles_bad));
	}
	// };
}

// vr_testutil.qc:36
void VR_Test_BeginFlags (int tag, float flags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_BeginFlags, 2);
	// VR_Test_Begin(tag);
	qc::VR_Test_Begin(tag);
	// vr_test_flags = flags;
	G->vr_test_flags = flags;
	// };
}

// vr_testutil.qc:43
void VR_Test_Print (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Print, 3);
	// if(vr_test_flags & VR_TEST_LOUD) bprint(s); else dprint(s);
	if ((float)((int)G->vr_test_flags & (int)G->TRUE_) != 0.0f)
	{
		QBUILTIN(qb::bprint, s);
		// };
		return;
	}
	// if(vr_test_flags & VR_TEST_LOUD) bprint(s); else dprint(s);
	QBUILTIN(qb::dprint, s);
	// };
}

// vr_testutil.qc:49
void VR_Test_Check (float ok, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Check, 2);
	int ternary;
	// if(ok) vr_test_pass++; else vr_test_fail++;
	if (ok != 0.0f)
	{
		G->vr_test_pass = G->vr_test_pass + 1.0f;
	}
	else
	{
		G->vr_test_fail = G->vr_test_fail + 1.0f;
		// if(!ok || !(vr_test_flags & VR_TEST_QUIET))
	}
	if (!ok || !(float)((int)G->vr_test_flags & (int)G->VR_ATT_DAGGER_))
	{
		// VR_Test_Print(sprintf("%s: %s %s\n", vr_test_tag, ok ? "PASS" : "FAIL", what));
		if (ok != 0.0f)
		{
			ternary = QSTR(53506, "PASS");
		}
		else
		{
			ternary = QSTR(53507, "FAIL");
		}
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(53505, "%s: %s %s\n"), G->vr_test_tag, ternary, what)));
	}
	// };
}

// vr_testutil.qc:57
void VR_Test_Count (float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Count, 2);
	// if(ok) vr_test_pass++; else vr_test_fail++;
	if (ok != 0.0f)
	{
		G->vr_test_pass = G->vr_test_pass + 1.0f;
		// };
		return;
	}
	// if(ok) vr_test_pass++; else vr_test_fail++;
	G->vr_test_fail = G->vr_test_fail + 1.0f;
	// };
}

// vr_testutil.qc:64
void VR_Test_Verdict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Verdict, 5);
	int line;
	// string line = sprintf("%s: %g passed, %g failed", vr_test_tag, vr_test_pass, vr_test_fail);
	line = QBUILTINI(qb::sprintf, QSTR(53508, "%s: %g passed, %g failed"), G->vr_test_tag, G->vr_test_pass, G->vr_test_fail);
	// if(vr_test_flags & VR_TEST_ECHO) localcmd(sprintf("echo \"%s\"\n", line));
	if ((float)((int)G->vr_test_flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(53509, "echo \"%s\"\n"), line));
		// };
		return;
	}
	// else VR_Test_Print(strcat(line, "\n"));
	qc::VR_Test_Print(QI(QBUILTINF(qb::strcat, line, QSTR(53510, "\n"))));
	// };
}

// vr_testutil.qc:73
void VR_Test_VerdictPart (int part)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_VerdictPart, 6);
	// VR_Test_Print(sprintf("%s: %s %g passed, %g failed\n", vr_test_tag, part, vr_test_pass, vr_test_fail));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(53511, "%s: %s %g passed, %g failed\n"), G->vr_test_tag, part, G->vr_test_pass, G->vr_test_fail)));
	// };
}

// vr_testutil.qc:82
void VR_Test_Nest (int tag, float flags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Nest, 7);
	// vr_test_outer_tag = vr_test_tag;
	G->vr_test_outer_tag = G->vr_test_tag;
	// vr_test_outer_pass = vr_test_pass;
	G->vr_test_outer_pass = G->vr_test_pass;
	// vr_test_outer_fail = vr_test_fail;
	G->vr_test_outer_fail = G->vr_test_fail;
	// vr_test_outer_flags = vr_test_flags;
	G->vr_test_outer_flags = G->vr_test_flags;
	// VR_Test_BeginFlags(tag, flags);
	qc::VR_Test_BeginFlags(tag, flags);
	// vr_test_nested = TRUE;
	G->vr_test_nested = G->TRUE_;
	// };
}

// vr_testutil.qc:92
void VR_Test_Unnest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Unnest, 1);
	// if(!vr_test_nested)
	if (!QI(G->vr_test_nested))
	{
		// return;
		return;
	}
	// vr_test_nested = FALSE;
	G->vr_test_nested = G->cVR_OffHand;
	// vr_test_tag = vr_test_outer_tag;
	G->vr_test_tag = G->vr_test_outer_tag;
	// vr_test_pass = vr_test_outer_pass;
	G->vr_test_pass = G->vr_test_outer_pass;
	// vr_test_fail = vr_test_outer_fail;
	G->vr_test_fail = G->vr_test_outer_fail;
	// vr_test_flags = vr_test_outer_flags;
	G->vr_test_flags = G->vr_test_outer_flags;
	// };
}

// vr_testutil.qc:110
int VR_Test_Spawn (int player, float kind, glm::vec3 at, float yaw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Test_Spawn, 2);
	int oldself, dispenser, made, ternary;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity dispenser = spawn();
	dispenser = QBUILTINI(qb::spawn);
	// dispenser.weapon = kind;
	Ent (dispenser).set (&qfields::weapon, kind);
	// setorigin(dispenser, at);
	QBUILTIN(qb::setorigin, dispenser, at);
	// if(yaw >= 0)
	if (yaw >= 0.0f)
	{
		// dispenser.angles_y = yaw;
		QSETF(dispenser, fld::angles_y, 85352, yaw);
	}
	// self = dispenser;
	G->self = Ent (dispenser);
	// activator = player;
	G->activator = Ent (player);
	// vr_agr_hold = vr_agr_hold + 1; // (a tool's spawn: the plain monster, never its armed replacement: vr_armedrepl.qc)
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// func_enemy_dispenser_use();
	qc::func_enemy_dispenser_use();
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// entity made = self;
	made = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// remove(dispenser);
	QBUILTIN(qb::remove, dispenser);
	// return made == dispenser ? world : made;
	if (made == dispenser)
	{
		ternary = G->world.ofs ();
		return ternary;
	}
	ternary = made;
	return ternary;
}

// vr_testutil.qc:132
void VR_TestsFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TestsFrame, 1);
	// MG_TestFrame();
	QCPP_CALL(85369, 0, qct::MG_TestFrame);
	// MG_TriggerTestFrame();
	QCPP_CALL(85370, 0, qct::MG_TriggerTestFrame);
	// MG1_H_TestFrame();
	QCPP_CALL(85371, 0, qct::MG1_H_TestFrame);
	// MGH_TestFrame();
	QCPP_CALL(85372, 0, qct::MGH_TestFrame);
	// MG3_TestFrame();
	QCPP_CALL(85373, 0, qct::MG3_TestFrame);
	// VR_MonstersTest_Frame(); // vr_test_monsters (vr_monsters_test.qc)
	QCPP_CALL(85374, 0, qct::VR_MonstersTest_Frame);
	// VR_MeleeArcTest_Frame(); // vr_test_meleearc (vr_meleearc_test.qc)
	QCPP_CALL(85375, 0, qct::VR_MeleeArcTest_Frame);
	// VR_AimConeTest_Frame(); // vr_test_aimcone (vr_aimcone_test.qc)
	QCPP_CALL(85376, 0, qct::VR_AimConeTest_Frame);
	// MG3_WeaponsTestFrame(); // vr_mg3_wtest (vr_mg3_weapons_test.qc)
	QCPP_CALL(85377, 0, qct::MG3_WeaponsTestFrame);
	// VR_NailPistol_TestFrame(); // vr_np_test (vr_nailpistol_test.qc)
	QCPP_CALL(85378, 0, qct::VR_NailPistol_TestFrame);
	// VR_MagSlide_TestFrame(); // vr_magslide_test (vr_magslide_test.qc)
	QCPP_CALL(85379, 0, qct::VR_MagSlide_TestFrame);
	// VR_NailTest_Frame(); // vr_nail_test (vr_nail_test.qc)
	QCPP_CALL(85380, 0, qct::VR_NailTest_Frame);
	// VR_FlareGun_TestFrame(); // vr_flare_test (vr_flaregun_test.qc)
	QCPP_CALL(85381, 0, qct::VR_FlareGun_TestFrame);
	// VR_AmmoColor_TestFrame(); // vr_ammocolor_test (vr_ammocolor_test.qc)
	QCPP_CALL(85382, 0, qct::VR_AmmoColor_TestFrame);
	// VR_Revolver_TestFrame(); // vr_rv_test (vr_revolver_test.qc)
	QCPP_CALL(85383, 0, qct::VR_Revolver_TestFrame);
	// MG3_MonstersTestFrame(); // vr_mg3_mtest (vr_mg3_monsters_test.qc)
	QCPP_CALL(85384, 0, qct::MG3_MonstersTestFrame);
	// AD_MonstersTestFrame(); // AD support: vr_ad_mtest (vr_ad_monsters_test.qc)
	QCPP_CALL(85385, 0, qct::AD_MonstersTestFrame);
	// MG3_BestiaryTestFrame(); // vr_mg3_btest (vr_mg3_bestiary_test.qc)
	QCPP_CALL(85386, 0, qct::MG3_BestiaryTestFrame);
	// MG3_ShubTestFrame(); // vr_mg3_shubtest (vr_mg3_shub_test.qc)
	QCPP_CALL(85387, 0, qct::MG3_ShubTestFrame);
	// MG3_ChthonTestFrame(); // vr_mg3_ctest (vr_mg3_chthon_test.qc)
	QCPP_CALL(85388, 0, qct::MG3_ChthonTestFrame);
	// VR_Embed_TestFrame(); // VR: embedded blades (vr_embed_test, vr_embed_test.qc)
	QCPP_CALL(85389, 0, qct::VR_Embed_TestFrame);
	// VR_PP_TestFrame(); // VR: the armour plates on the player (vr_pp_test, vr_playerplates_test.qc)
	QCPP_CALL(85390, 0, qct::VR_PP_TestFrame);
	// VR_SmallGib_TestFrame(); // VR: the small gibs' tests (vr_smallgibs_test, vr_smallgibs_test.qc)
	QCPP_CALL(85391, 0, qct::VR_SmallGib_TestFrame);
	// VR_GibProps_TestFrame(); // VR: every monster's head and gibs as props (vr_gibprops_test, vr_gibprops_test.qc)
	QCPP_CALL(85392, 0, qct::VR_GibProps_TestFrame);
	// VR_PropImp_TestFrame(); // VR: the props' impact rule (vr_prop_impact_test, vr_propimpact_test.qc)
	QCPP_CALL(85393, 0, qct::VR_PropImp_TestFrame);
	// VR_TestKill_Frame(); // VR: the nearest live monster killed by a shot struck where asked (vr_test_kill <n>, combat.qc)
	QCPP_CALL(85394, 0, qct::VR_TestKill_Frame);
	// VR_TestHurt_Frame(); // VR: the nearest live monster hurt by a shot of the player's (vr_test_hurt <damage>, combat_test.qc)
	QCPP_CALL(85395, 0, qct::VR_TestHurt_Frame);
	// VR_TestHit_Frame(); // VR: the nearest live monster struck where asked, never killed (vr_test_hit <n>, vr_hitreact.qc)
	QCPP_CALL(85396, 0, qct::VR_TestHit_Frame);
	// VR_DropCapTest_Frame(); // VR: the cap on dropped enemy weapons' test (vr_dropcap_test, vr_dropcap_test.qc)
	QCPP_CALL(85397, 0, qct::VR_DropCapTest_Frame);
	// VR_AgArmor_TestFrame(); // VR: armour on armed humanoids' test (vr_agarmor_test, vr_agarmor_test.qc)
	QCPP_CALL(85398, 0, qct::VR_AgArmor_TestFrame);
	// VR_WornPack_TestFrame(); // VR: worn backpacks' test (vr_wornpack_test, vr_wornpack_test.qc)
	QCPP_CALL(85399, 0, qct::VR_WornPack_TestFrame);
	// VR_Rag1108_TestFrame(); // VR: the 11-08 round's ragdoll fixes (vr_rag1108_test, vr_rag1108_test.qc)
	QCPP_CALL(85400, 0, qct::VR_Rag1108_TestFrame);
	// VR_RagSmash_TestFrame(); // VR: a ragdoll smashed into a wall: its sound and blood (vr_ragsmash_test, vr_ragsmash_test.qc)
	QCPP_CALL(85401, 0, qct::VR_RagSmash_TestFrame);
	// VR_CrushTest_Frame(); // VR: ragdolls crushed by doors (vr_crush_test, vr_crush_test.qc)
	QCPP_CALL(85402, 0, qct::VR_CrushTest_Frame);
	// VR_Footstep_TestFrame(); // VR: the enemies' footsteps' test (vr_footstep_test, vr_footstep_test.qc)
	QCPP_CALL(85403, 0, qct::VR_Footstep_TestFrame);
	// VR_SphitTest_Frame(); // VR: the player's body-shape hit rate (vr_sphit_test, vr_crouch_test.qc)
	QCPP_CALL(85404, 0, qct::VR_SphitTest_Frame);
	// VR_CrouchTest_Frame(); // VR: the crouched box's shots test (vr_crouch_test, vr_crouch_test.qc)
	QCPP_CALL(85405, 0, qct::VR_CrouchTest_Frame);
	// VR_SelfShotTest_Frame(); // VR: shooting yourself (vr_selfshot_test, vr_selfshot_test.qc)
	QCPP_CALL(85406, 0, qct::VR_SelfShotTest_Frame);
	// VR_V1116Test_Frame(); // VR: his 11-16 notes: looping sounds stopped, no wet shine on the never wet (vr_v1116_test, vr_v1116_test.qc)
	QCPP_CALL(85407, 0, qct::VR_V1116Test_Frame);
	// VR_PlayerDisarmTest_Frame(); // VR: the player disarmed (vr_pd_test, vr_playerdisarm_test.qc)
	QCPP_CALL(85408, 0, qct::VR_PlayerDisarmTest_Frame);
	// VR_DMRulesTest_Frame(); // VR: deathmatch's rules with VR weapons and bots (vr_dm_test, vr_dmrules_test.qc)
	QCPP_CALL(85409, 0, qct::VR_DMRulesTest_Frame);
	// VR_BotsTest_Frame(); // VR: bots from his 2026-11-21 notes (vr_dm_test 13-15, vr_bots_test.qc)
	QCPP_CALL(85410, 0, qct::VR_BotsTest_Frame);
	// VR_BotGrabTest_Frame(); // VR: the disarm grab at a bot's or a player's drawn weapon (vr_dm_test 16-18, vr_botgrab_test.qc)
	QCPP_CALL(85411, 0, qct::VR_BotGrabTest_Frame);
	// VR_BotNavTest_Frame(); // VR: bots on the navmesh beside their waypoints (vr_dm_test 19-20, vr_botnav_test.qc)
	QCPP_CALL(85412, 0, qct::VR_BotNavTest_Frame);
	// VR_DeathDropTest_Frame(); // VR: a dying player's and bot's weapons dropped as they were (vr_dm_test 21, vr_deathdrop_test.qc)
	QCPP_CALL(85413, 0, qct::VR_DeathDropTest_Frame);
	// VR_SpawnLoopTest_Frame(); // VR: spawns on a map with no deathmatch start, Dwell's (vr_dm_test 22, vr_spawnloop_test.qc)
	QCPP_CALL(85414, 0, qct::VR_SpawnLoopTest_Frame);
	// VR_AttachMPTest_Frame(); // VR: the bayonet in multiplayer: one given, every record's attachment reported (vr_dm_test 25-27, vr_attach_test.qc)
	QCPP_CALL(85415, 0, qct::VR_AttachMPTest_Frame);
	// VR_ProjInheritTest_Frame(); // VR: what projectiles keep of your motion (vr_projinherit_test, vr_projinherit_test.qc)
	QCPP_CALL(85416, 0, qct::VR_ProjInheritTest_Frame);
	// VR_GrenFuseTest_Frame(); // VR: one fuse for every grenade, the launched ones' countdown (vr_grenfuse_test, vr_grenfuse_test.qc)
	QCPP_CALL(85417, 0, qct::VR_GrenFuseTest_Frame);
	// VR_FlatKeysTest_Frame(); // VR: the flatscreen keys seen by the game code (vr_flatkeys_test, vr_flatkeys_test.qc)
	QCPP_CALL(85418, 0, qct::VR_FlatKeysTest_Frame);
	// VR_FlatItemsTest_Frame(); // VR: pickups in flat-screen play (vr_flatitems_test, vr_flatitems_test.qc)
	QCPP_CALL(85419, 0, qct::VR_FlatItemsTest_Frame);
	// VR_FlatGateTest_Frame(); // VR: a flat-screen walk through a teleporter (vr_flatgate_test, vr_flatgate_test.qc)
	QCPP_CALL(85420, 0, qct::VR_FlatGateTest_Frame);
	// VR_FlatMoveTest_Frame(); // VR: flat-screen crouch speed and swimming (vr_flatmove_test, vr_flatmove_test.qc)
	QCPP_CALL(85421, 0, qct::VR_FlatMoveTest_Frame);
	// VR_FlatBloodTest_Frame(); // VR: blood at point blank (vr_flatblood_test, vr_flatblood_test.qc)
	QCPP_CALL(85422, 0, qct::VR_FlatBloodTest_Frame);
	// VR_FlatSwapTest_Frame(); // VR: the flat-screen swap key with two-handed weapons and carried things (vr_flatswap_test, vr_flatswap_test.qc)
	QCPP_CALL(85423, 0, qct::VR_FlatSwapTest_Frame);
	// VR_RunTest_Frame(); // VR: the run mutators Randomized Pickups and Ironman (vr_runpickups_test, vr_ironman_test: vr_run_test.qc)
	QCPP_CALL(85424, 0, qct::VR_RunTest_Frame);
	// VR_Decap_TestFrame(); // VR: decapitation's tests (vr_decap_test, vr_decap.qc)
	QCPP_CALL(85425, 0, qct::VR_Decap_TestFrame);
	// VR_Melee_SweepTestFrame(); // VR: the swept blade's test (vr_melee_sweep_test, vr_melee_sweep_test.qc)
	QCPP_CALL(85426, 0, qct::VR_Melee_SweepTestFrame);
	// VR_Limb_TestFrame(); // VR: limb gore's tests (vr_limb_test, vr_limbs_test.qc)
	QCPP_CALL(85427, 0, qct::VR_Limb_TestFrame);
	// VR_PickupTest_Frame(); // VR: the weapon pickups' tests (vr_pickup_test, vr_pickup_test.qc)
	QCPP_CALL(85428, 0, qct::VR_PickupTest_Frame);
	// VR_DCTest_Frame(); // VR: the weapons' damage credit test (vr_dmgcredit_test, vr_dmgcredit_test.qc)
	QCPP_CALL(85429, 0, qct::VR_DCTest_Frame);
	// VR_AGTest_Frame(); // VR: the armed grunts' tests (vr_agrunt_test, vr_armedgrunt_test.qc)
	QCPP_CALL(85430, 0, qct::VR_AGTest_Frame);
	// VR_AGTune_TestFrame(); // VR: the armed humanoids' tuning (vr_agtune_test, vr_agtune_test.qc)
	QCPP_CALL(85431, 0, qct::VR_AGTune_TestFrame);
	// VR_Dummy_TestFrame(); // VR: the training dummy's tests (vr_dummy_test, vr_dummy.qc)
	QCPP_CALL(85432, 0, qct::VR_Dummy_TestFrame);
	// VR_ImpTest_Frame(); // VR: every hit ladder on every material (vr_impact_qc_test, vr_impacts_test.qc)
	QCPP_CALL(85433, 0, qct::VR_ImpTest_Frame);
	// VR_Burn_TestFrame(); // VR: the burning tests (vr_burn_test, vr_burning.qc)
	QCPP_CALL(85434, 0, qct::VR_Burn_TestFrame);
	// VR_SysTest_Frame(); // VR: the shared systems' tests and dumps (vr_systems_test, vr_systems_test.qc)
	QCPP_CALL(85435, 0, qct::VR_SysTest_Frame);
	// VR_HotBlade_TestFrame(); // VR: the incandescent blades' tests (vr_hotblade_test, vr_hotblade.qc)
	QCPP_CALL(85436, 0, qct::VR_HotBlade_TestFrame);
	// VR_Clash_TestFrame(); // VR: your two weapons clashing (vr_clash_test, vr_ownclash_test.qc)
	QCPP_CALL(85437, 0, qct::VR_Clash_TestFrame);
	// VR_Shock_TestFrame(); // VR: lightning's lasting shock's test (vr_shock_hit_test, vr_shock.qc)
	QCPP_CALL(85438, 0, qct::VR_Shock_TestFrame);
	// VR_BurnMark_TestFrame(); // VR: lightning's burns on the wall (vr_burnmark_test, vr_burnmark_test.qc)
	QCPP_CALL(85439, 0, qct::VR_BurnMark_TestFrame);
	// VR_WaterZap_TestFrame(); // VR: lightning electrifying water (vr_waterzap_test, vr_waterzap_test.qc)
	QCPP_CALL(85440, 0, qct::VR_WaterZap_TestFrame);
	// VR_ShockArcs_TestFrame(); // VR: struck by lightning, the arcs on your arms (vr_shockarcs_test, vr_shockarcs_test.qc)
	QCPP_CALL(85441, 0, qct::VR_ShockArcs_TestFrame);
	// VR_DentsTest_Frame(); // VR: every hit dents, the damage paths' test (vr_dents_test, vr_dents_test.qc)
	QCPP_CALL(85442, 0, qct::VR_DentsTest_Frame);
	// VR_ARENA_Test_Frame(); // VR: the Survival Arena's tests (vr_arena_test, vr_arena_test.qc)
	QCPP_CALL(85443, 0, qct::VR_ARENA_Test_Frame);
	// VR_ARENA_PERKS_Test_Frame(); // VR: the Survival Arena's perk tests (vr_arena_perks_test, vr_arena_perks_test.qc)
	QCPP_CALL(85444, 0, qct::VR_ARENA_PERKS_Test_Frame);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Test_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Begin (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Test_BeginFlags ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_BeginFlags (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Test_Print ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Test_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Check (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Test_Count ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Count (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Test_Verdict ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Verdict ();
	QCPP_DONEG();
}
void VR_Test_VerdictPart ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_VerdictPart (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Test_Nest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Nest (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Test_Unnest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Test_Unnest ();
	QCPP_DONEG();
}
void VR_Test_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Test_Spawn (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void VR_TestsFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_TestsFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
