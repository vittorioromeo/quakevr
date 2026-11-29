#ifdef QVR_TESTS
// vr_testutil.qc -- the QC tests' shared tally (CODE_STYLE.md, "Canonical helpers"; TESTING.md). A test starts with
// VR_Test_Begin("<tag>"), counts each check with VR_Test_Check(ok, what) (a `<tag>: PASS|FAIL <what>` line) and ends
// with its verdict line (VR_Test_Verdict: `<tag>: <p> passed, <f> failed`, the form run.sh -QuitOn and
// run_baseline.py read). One test runs at a time: the tally is the running test's.

string vr_test_tag;  // the running test's line prefix ("nailtest")
float vr_test_pass;  // its checks passed so far
float vr_test_fail;  // and failed
float vr_test_flags; // VR_TEST_LOUD, VR_TEST_QUIET (VR_Test_BeginFlags)
float VR_TEST_LOUD = 1;  // lines broadcast (bprint: seen with developer 0, as the armed grunts' tests print)
float VR_TEST_QUIET = 2; // a pass prints no line (tests with very many checks: only the failures and the verdict)
float VR_TEST_ECHO = 4;  // the verdict line echoed to the console (VR_Test_Verdict: a test that ends just after a load)
float vr_test_nested;    // an inner test counting (VR_Test_Nest): VR_Test_Unnest puts the outer one back

// A test (or one of its parts) starts: its tag, the tally cleared.
void(string tag) VR_Test_Begin =
{
    vr_test_tag = tag;
    vr_test_pass = 0;
    vr_test_fail = 0;
    vr_test_flags = 0;
    vr_test_nested = FALSE; // (a test inside another given up: forgotten)
    if(vr_cvar_handles_bad > 0)
    {
        // A cvar handle names no cvar or tunable (vr_cvars.qc VR_CVar_Make; its "cvar_hmake: unknown" lines): every
        // test fails until it is fixed.
        vr_test_fail = 1;
        bprint(sprintf("%s: FAIL %g cvar handle(s) name no cvar or tunable (\"cvar_hmake: unknown\" lines)\n", tag,
            vr_cvar_handles_bad));
    }
};

// The same with print modes (VR_TEST_LOUD | VR_TEST_QUIET).
void(string tag, float flags) VR_Test_BeginFlags =
{
    VR_Test_Begin(tag);
    vr_test_flags = flags;
};

// A line of the running test's (developer 1, or broadcast with VR_TEST_LOUD).
void(string s) VR_Test_Print =
{
    if(vr_test_flags & VR_TEST_LOUD) bprint(s); else dprint(s);
};

// One check: counted, and its line printed (developer 1).
void(float ok, string what) VR_Test_Check =
{
    if(ok) vr_test_pass++; else vr_test_fail++;
    if(!ok || !(vr_test_flags & VR_TEST_QUIET))
        VR_Test_Print(sprintf("%s: %s %s\n", vr_test_tag, ok ? "PASS" : "FAIL", what));
};

// One check counted, its line the test's own (an older test's line format, kept for the scripts that read it).
void(float ok) VR_Test_Count =
{
    if(ok) vr_test_pass++; else vr_test_fail++;
};

// The test's verdict line. VR_TEST_ECHO: the console's `echo`, seen with developer 0 and whatever the client's state (a
// broadcast reaches only a client that has begun: one just after a load has not; a dprint needs developer 1).
void() VR_Test_Verdict =
{
    string line = sprintf("%s: %g passed, %g failed", vr_test_tag, vr_test_pass, vr_test_fail);
    if(vr_test_flags & VR_TEST_ECHO) localcmd(sprintf("echo \"%s\"\n", line));
    else VR_Test_Print(strcat(line, "\n"));
};

// A part's verdict line, for a test of several parts: `<tag>: <part> <p> passed, <f> failed` ("mg3test: caps 3 passed,
// 0 failed"; part "every weapon:" gives "agtest: every weapon: 3 passed, 0 failed").
void(string part) VR_Test_VerdictPart =
{
    VR_Test_Print(sprintf("%s: %s %g passed, %g failed\n", vr_test_tag, part, vr_test_pass, vr_test_fail));
};

// A test run inside another (the armed grunts' harness, `agtest`, runs `agshot`): the outer test's tag, print modes
// and tally kept aside while the inner one counts (one level), and put back by VR_Test_Unnest.
string vr_test_outer_tag;
float vr_test_outer_pass, vr_test_outer_fail, vr_test_outer_flags;
void(string tag, float flags) VR_Test_Nest =
{
    vr_test_outer_tag = vr_test_tag;
    vr_test_outer_pass = vr_test_pass;
    vr_test_outer_fail = vr_test_fail;
    vr_test_outer_flags = vr_test_flags;
    VR_Test_BeginFlags(tag, flags);
    vr_test_nested = TRUE;
};

void() VR_Test_Unnest =
{
    if(!vr_test_nested)
    {
        return;
    }
    vr_test_nested = FALSE;
    vr_test_tag = vr_test_outer_tag;
    vr_test_pass = vr_test_outer_pass;
    vr_test_fail = vr_test_outer_fail;
    vr_test_flags = vr_test_outer_flags;
};

// The tests' one monster spawner (design review 7): what the firing range's dispenser makes of `kind` (its numbers:
// 0 a grunt, 50 Chthon, 200.. AD's monsters; buttons.qc, func_enemy_dispenser) at `at`, for `player` (its activator;
// world: none). `yaw` >= 0: the dispenser turned so before it spawns (its ideal_yaw too); -1: its own way. world:
// nothing made. Impulse 241 (vr_test_spawn: the Debug menu's spawner) and the tests' spawn helpers call it.
void() func_enemy_dispenser_use;
entity(entity player, float kind, vector at, float yaw) VR_Test_Spawn =
{
    entity oldself = self;
    entity dispenser = spawn();
    dispenser.weapon = kind;
    setorigin(dispenser, at);
    if(yaw >= 0)
    {
        dispenser.angles_y = yaw;
    }
    self = dispenser;
    activator = player;
    vr_agr_hold = vr_agr_hold + 1; // (a tool's spawn: the plain monster, never its armed replacement: vr_armedrepl.qc)
    func_enemy_dispenser_use();
    vr_agr_hold = vr_agr_hold - 1;
    entity made = self;
    self = oldself;
    remove(dispenser);
    return made == dispenser ? world : made;
};
// The tests' frames (StartFrame's last step, in this order): each reads its request cvar and runs or checks its case.
// (Tests always built: VR_DeadAnim_TestFrame, VR_KdTrig_Frame, stay in StartFrame.)
void() VR_TestsFrame =
{
    MG_TestFrame();
    MG_TriggerTestFrame();
    MG1_H_TestFrame();
    MGH_TestFrame();
    MG3_TestFrame();
    VR_MonstersTest_Frame(); // vr_test_monsters (vr_monsters_test.qc)
    VR_MeleeArcTest_Frame(); // vr_test_meleearc (vr_meleearc_test.qc)
    VR_AimConeTest_Frame(); // vr_test_aimcone (vr_aimcone_test.qc)
    MG3_WeaponsTestFrame(); // vr_mg3_wtest (vr_mg3_weapons_test.qc)
    VR_NailPistol_TestFrame(); // vr_np_test (vr_nailpistol_test.qc)
    VR_MagSlide_TestFrame(); // vr_magslide_test (vr_magslide_test.qc)
    VR_NailTest_Frame(); // vr_nail_test (vr_nail_test.qc)
    VR_FlareGun_TestFrame(); // vr_flare_test (vr_flaregun_test.qc)
    VR_AmmoColor_TestFrame(); // vr_ammocolor_test (vr_ammocolor_test.qc)
    VR_Revolver_TestFrame(); // vr_rv_test (vr_revolver_test.qc)
    MG3_MonstersTestFrame(); // vr_mg3_mtest (vr_mg3_monsters_test.qc)
    AD_MonstersTestFrame(); // AD support: vr_ad_mtest (vr_ad_monsters_test.qc)
    MG3_BestiaryTestFrame(); // vr_mg3_btest (vr_mg3_bestiary_test.qc)
    MG3_ShubTestFrame(); // vr_mg3_shubtest (vr_mg3_shub_test.qc)
    MG3_ChthonTestFrame(); // vr_mg3_ctest (vr_mg3_chthon_test.qc)
    VR_Embed_TestFrame(); // VR: embedded blades (vr_embed_test, vr_embed_test.qc)
    VR_PP_TestFrame(); // VR: the armour plates on the player (vr_pp_test, vr_playerplates_test.qc)
    VR_SmallGib_TestFrame(); // VR: the small gibs' tests (vr_smallgibs_test, vr_smallgibs_test.qc)
    VR_GibProps_TestFrame(); // VR: every monster's head and gibs as props (vr_gibprops_test, vr_gibprops_test.qc)
    VR_PropImp_TestFrame(); // VR: the props' impact rule (vr_prop_impact_test, vr_propimpact_test.qc)
    VR_TestKill_Frame(); // VR: the nearest live monster killed by a shot struck where asked (vr_test_kill <n>, combat.qc)
    VR_TestHurt_Frame(); // VR: the nearest live monster hurt by a shot of the player's (vr_test_hurt <damage>, combat_test.qc)
    VR_TestHit_Frame(); // VR: the nearest live monster struck where asked, never killed (vr_test_hit <n>, vr_hitreact.qc)
    VR_DropCapTest_Frame(); // VR: the cap on dropped enemy weapons' test (vr_dropcap_test, vr_dropcap_test.qc)
    VR_AgArmor_TestFrame(); // VR: armour on armed humanoids' test (vr_agarmor_test, vr_agarmor_test.qc)
    VR_WornPack_TestFrame(); // VR: worn backpacks' test (vr_wornpack_test, vr_wornpack_test.qc)
    VR_Rag1108_TestFrame(); // VR: the 11-08 round's ragdoll fixes (vr_rag1108_test, vr_rag1108_test.qc)
    VR_RagSmash_TestFrame(); // VR: a ragdoll smashed into a wall: its sound and blood (vr_ragsmash_test, vr_ragsmash_test.qc)
    VR_CrushTest_Frame(); // VR: ragdolls crushed by doors (vr_crush_test, vr_crush_test.qc)
    VR_Footstep_TestFrame(); // VR: the enemies' footsteps' test (vr_footstep_test, vr_footstep_test.qc)
    VR_SphitTest_Frame(); // VR: the player's body-shape hit rate (vr_sphit_test, vr_crouch_test.qc)
    VR_CrouchTest_Frame(); // VR: the crouched box's shots test (vr_crouch_test, vr_crouch_test.qc)
    VR_SelfShotTest_Frame(); // VR: shooting yourself (vr_selfshot_test, vr_selfshot_test.qc)
    VR_V1116Test_Frame(); // VR: his 11-16 notes: looping sounds stopped, no wet shine on the never wet (vr_v1116_test, vr_v1116_test.qc)
    VR_PlayerDisarmTest_Frame(); // VR: the player disarmed (vr_pd_test, vr_playerdisarm_test.qc)
    VR_DMRulesTest_Frame(); // VR: deathmatch's rules with VR weapons and bots (vr_dm_test, vr_dmrules_test.qc)
    VR_BotsTest_Frame(); // VR: bots from his 2026-11-21 notes (vr_dm_test 13-15, vr_bots_test.qc)
    VR_BotGrabTest_Frame(); // VR: the disarm grab at a bot's or a player's drawn weapon (vr_dm_test 16-18, vr_botgrab_test.qc)
    VR_BotNavTest_Frame(); // VR: bots on the navmesh beside their waypoints (vr_dm_test 19-20, vr_botnav_test.qc)
    VR_DeathDropTest_Frame(); // VR: a dying player's and bot's weapons dropped as they were (vr_dm_test 21, vr_deathdrop_test.qc)
    VR_SpawnLoopTest_Frame(); // VR: spawns on a map with no deathmatch start, Dwell's (vr_dm_test 22, vr_spawnloop_test.qc)
    VR_AttachMPTest_Frame(); // VR: the bayonet in multiplayer: one given, every record's attachment reported (vr_dm_test 25-27, vr_attach_test.qc)
    VR_ProjInheritTest_Frame(); // VR: what projectiles keep of your motion (vr_projinherit_test, vr_projinherit_test.qc)
    VR_GrenFuseTest_Frame(); // VR: one fuse for every grenade, the launched ones' countdown (vr_grenfuse_test, vr_grenfuse_test.qc)
    VR_FlatKeysTest_Frame(); // VR: the flatscreen keys seen by the game code (vr_flatkeys_test, vr_flatkeys_test.qc)
    VR_FlatItemsTest_Frame(); // VR: pickups in flat-screen play (vr_flatitems_test, vr_flatitems_test.qc)
    VR_FlatGateTest_Frame(); // VR: a flat-screen walk through a teleporter (vr_flatgate_test, vr_flatgate_test.qc)
    VR_FlatMoveTest_Frame(); // VR: flat-screen crouch speed and swimming (vr_flatmove_test, vr_flatmove_test.qc)
    VR_FlatBloodTest_Frame(); // VR: blood at point blank (vr_flatblood_test, vr_flatblood_test.qc)
    VR_FlatSwapTest_Frame(); // VR: the flat-screen swap key with two-handed weapons and carried things (vr_flatswap_test, vr_flatswap_test.qc)
    VR_RunTest_Frame(); // VR: the run mutators Randomized Pickups and Ironman (vr_runpickups_test, vr_ironman_test: vr_run_test.qc)
    VR_Decap_TestFrame(); // VR: decapitation's tests (vr_decap_test, vr_decap.qc)
    VR_Melee_SweepTestFrame(); // VR: the swept blade's test (vr_melee_sweep_test, vr_melee_sweep_test.qc)
    VR_Limb_TestFrame(); // VR: limb gore's tests (vr_limb_test, vr_limbs_test.qc)
    VR_PickupTest_Frame(); // VR: the weapon pickups' tests (vr_pickup_test, vr_pickup_test.qc)
    VR_DCTest_Frame(); // VR: the weapons' damage credit test (vr_dmgcredit_test, vr_dmgcredit_test.qc)
    VR_AGTest_Frame(); // VR: the armed grunts' tests (vr_agrunt_test, vr_armedgrunt_test.qc)
    VR_AGTune_TestFrame(); // VR: the armed humanoids' tuning (vr_agtune_test, vr_agtune_test.qc)
    VR_Dummy_TestFrame(); // VR: the training dummy's tests (vr_dummy_test, vr_dummy.qc)
    VR_ImpTest_Frame(); // VR: every hit ladder on every material (vr_impact_qc_test, vr_impacts_test.qc)
    VR_Burn_TestFrame(); // VR: the burning tests (vr_burn_test, vr_burning.qc)
    VR_SysTest_Frame(); // VR: the shared systems' tests and dumps (vr_systems_test, vr_systems_test.qc)
    VR_HotBlade_TestFrame(); // VR: the incandescent blades' tests (vr_hotblade_test, vr_hotblade.qc)
    VR_Clash_TestFrame(); // VR: your two weapons clashing (vr_clash_test, vr_ownclash_test.qc)
    VR_Shock_TestFrame(); // VR: lightning's lasting shock's test (vr_shock_hit_test, vr_shock.qc)
    VR_BurnMark_TestFrame(); // VR: lightning's burns on the wall (vr_burnmark_test, vr_burnmark_test.qc)
    VR_WaterZap_TestFrame(); // VR: lightning electrifying water (vr_waterzap_test, vr_waterzap_test.qc)
    VR_ShockArcs_TestFrame(); // VR: struck by lightning, the arcs on your arms (vr_shockarcs_test, vr_shockarcs_test.qc)
    VR_DentsTest_Frame(); // VR: every hit dents, the damage paths' test (vr_dents_test, vr_dents_test.qc)
    VR_ARENA_Test_Frame(); // VR: the Survival Arena's tests (vr_arena_test, vr_arena_test.qc)
    VR_ARENA_PERKS_Test_Frame(); // VR: the Survival Arena's perk tests (vr_arena_perks_test, vr_arena_perks_test.qc)
};
#endif
