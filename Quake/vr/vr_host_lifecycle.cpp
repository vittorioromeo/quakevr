#include "vr_solo.hpp"
#include "vr_interactive_fixtures.hpp"
#include "vr_pushfloat_test.hpp"
#include "vr_magholster_test.hpp"
#include "vr_lootbeams_hosted.hpp"
#include "vr_shootlights.hpp"
#include "vr_footsteps.hpp"
#include "vr_srvrandom.hpp"
#include "vr_studio_world.hpp"
#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "vr_config.hpp"
#include "vr_trace_hosted.hpp"
#include "vr_local_motion.hpp"
#include "vr_flatkick_marker.hpp"
#include "vr_seat_observations.hpp"
#include "vr_prepare_hosted.hpp"
#include "vr_jobs.hpp"
#include "vr_ragtool.hpp"
#include "vr_arenadirector.hpp"
#include "vr_loadouts.hpp"
#include "vr_arenawaves.hpp"
#include "vr_armourdata.hpp"
#include "vr_restocktest.hpp"
#include "vr_meleeaudit.hpp"
#include "vr_meleetell.hpp"
#include "vr_adguns.hpp"
#include "vr_admelee.hpp"
#include "vr_adweapons.hpp"
#include "vr_box3d.hpp"
#include "vr_weapons.hpp"
#include "vr_props.hpp"
#include "vr_mdldequant.hpp"
#include "vr_diskcache.hpp"
#include "vr_edictindex.hpp"
#include "vr_findradius.hpp"
#include "vr_propthink.hpp"
#include "vr_monsterdata.hpp"
#include "vr_mgroups.hpp"
#include "vr_fatigue.hpp"
#include "vr_toolgun.hpp"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_worldcells.hpp"
#include "vr_carvesupport.hpp"
#include "vr_geomodtex.hpp"
#include "vr_geomod_water.hpp"
#include "vr_geomodledge_test.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_carveperf.hpp"
#include "vr_ladders.hpp"
#include "vr_geomodprotect_test.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_carveislands_test.hpp"
#include "vr_voicerelay.hpp"
#include "vr_closequarters.hpp"
#include "vr_rangerhead.hpp"
#include "vr_climbrope.hpp"
#include "vr_hull.hpp"
#include "vr_posture_queries.hpp"
#include "vr_nav.hpp"
#include "vr_navfollow.hpp"
#include "vr_unstick.hpp"
#include "vr_server.hpp"
#include "vr_carry2h.hpp"
#include "vr_grasp.hpp"
#include "vr_handrig.hpp"
#include "vr_physics.hpp"
#include "vr_hitmodel.hpp"
#include "vr_mem.hpp"
#include "vr_anchor.hpp"
#include "vr_portals.hpp"
#include "vr_ragtest.hpp"
#include "vr_ragdoll.hpp"
#include "vr_alloccount.hpp"
#include "vr_hosterror.hpp"
#include "vr_runsetup.hpp"
#include "vr_profile.hpp"
#include "vr_ad.hpp"
#include "vr_rules.hpp"
#include "vr_cheats.hpp"
#include "vr_blowline.hpp"
#include "vr_mapstyle.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_replay.hpp"
#include "vr_geomod_diag.hpp"
#include "vr_scenario.hpp"
#include "vr_scenario_view.hpp"
#include "vr_kickcancel.hpp"
#include "vr_timescale.hpp"
#include "vr_agpose.hpp"
#include "vr_beastarmour_layout.hpp"
#include "vr_bench_hosted.hpp"
#include "vr_explosiondebris_detail.hpp"
#include "vr_humlook_hosted.hpp"
#include "vr_mapcheck_files.hpp"
#include "vr_meleeroom_internal.hpp"
#include "vr_weaponwheel_pick.hpp"
#include "vr_campaign_files.hpp"
#include "cmd.h"
#include "host.h"

extern "C" void VR_RegisterContinue(void);
extern "C" void VR_FileCacheRegisterCommands(void);
extern "C" void VR_ModelCacheClear_f(void);
extern "C" void VR_DiskPackTest_f(void);
extern "C" void VR_SvProfRegister(void);
extern "C" void VR_QCCpp_Init(void);
#ifndef QVR_NO_TESTS
namespace qvr::playerhit
{
void contactTest_f();
}
namespace qvr::outside
{
void test_f();
}
    #ifndef QVR_DEDICATED
namespace qvr::physbugs
{
void toolsTest_f();
}
    #endif
#endif
namespace qvr::held
{
void fistContactTest_f();
}
namespace qvr::grip
{
void scanPlace_f();
}

namespace qvr::gameplaypresets
{
void classicDropCheckCmd();
}

extern "C" void VR_ServerInit()
{
    using namespace qvr;
    VR_TimeInit();        // vr_startup_times, vr_walltime
    VR_SimdTestInit();    // vr_simd_test
    VR_AndroidInit();     // vr_android_test
    VR_DiagnosticsInit(); // vr_diagnostics_status
    VR_LogsInit();        // bugreport, vr_logs_status
    jobs::start();        // the game's thread pool (vr_jobs.hpp), first: the systems below post to it
    registerCvars();
    hull::registerBodyQueries();
    solo::registerHost();
    localmotion::registerHost();
    worldtrace::registerHost();
    seatobs::registerFixtures();
#ifndef QVR_DEDICATED
    interactive::registerTests();
#endif
    prepare::registerCacheJobs();
    if (!isDedicated)
    {
        arenawaves::registerCommands();
        shootlights::registerCommands();
        seat::registerSpreadCommands();
        pushfloat::init();
        magholstertest::init();
        srvrandom::registerCommands();
        footsteps::registerCommands();
        lootbeams::initTests();
        Cmd_AddCommand("vr_classic_drop_check", gameplaypresets::classicDropCheckCmd);
        flatkick::jumpTestInit();      // vr_flat_kick_jump_test (Debug > Tests; jumpkick)
        flatkick::disarmTestInit();    // vr_flat_kick_disarm_test (Debug > Tests; kickmelee)
        flatkick::tiltTestInit();      // vr_flat_kick_tilt_test (Debug > Tests; kickaim)
        flatkick::stompTestInit();     // vr_flat_kick_stomp_test (Debug > Tests; kickstomp)
        flatkick::spotTestInit();      // vr_flat_kick_spot_test (Debug > Tests; kickspot)
        flatkick::restaggerTestInit(); // vr_flat_restagger_test (Debug > Tests; stagger2)
    }
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_breach_test", geomodx::breachTest);
    Cmd_AddCommand("vr_contact_test", playerhit::contactTest_f);
    Cmd_AddCommand("vr_outside_test", outside::test_f);
    #ifndef QVR_DEDICATED
    Cmd_AddCommand("vr_physbugs_tools_test", physbugs::toolsTest_f);
    #endif
#endif
    catalog::publishPackStatus();

    ragtool::init();
    arenadirector::registerCommands();
    loadouts::registerCommands();
    loadouts::registerServerCommands();
    armourdata::init();
    restocktest::init();
    meleeaudit::init();
    meleetell::init();
    VR_RegisterContinue();
    Cmd_AddCommand("vr_adgun_models", adguns::info_f);
    mapstyle::registerCommands();
    Cmd_AddCommand("vr_admelee_models", admelee::info_f);
    Cmd_AddCommand("vr_flail_info", box3d::flailInfo_f);
    Cmd_AddCommand("vr_adgun_variants", adguns::variants_f);
    Cmd_AddCommand("vr_adweapon_models", adweapons::info_f);
    Cmd_AddCommand("vr_wofs_dump", weapons::dump_f);
    Cmd_AddCommand("vr_prop_dump", props::dump_f);
    Cmd_AddCommand("vr_prop_heads", props::heads_f);
    VR_FileCacheRegisterCommands();
    jobs::registerCommands();
    mdldequant::registerCommands();
    if (isDedicated)
    {
        Cmd_AddCommand("vr_cache_info", diskcache::info_f);
    }
    Cmd_AddCommand("vr_model_cache_clear", VR_ModelCacheClear_f);
    Cmd_AddCommand("vr_disk_pack_test", VR_DiskPackTest_f);
    Cmd_AddCommand("vr_disk_cache_test", VR_DiskCacheTest_f);
    blowline::registerCommands();
    edictindex::registerCommands();
    findradius::registerCommands();
    propthink::registerCommands();
    VR_SvProfRegister();
    weapons::registerCvars();
    props::registerCvars();
    monsterdata::registerCvars();
    mgroups::registerCvars();
    fatigue::registerCommands();
    mgroups::registerCommands();

    toolgun::registerCommands();
    brushes::registerCommands();
    deform::registerCommands();
    cells::registerCommands();
    carvesupport::registerCommands();
    geomodnet::registerSender();
    geomodtex::registerCommands();
    geomodwater::registerCommands();
    geomodledge::registerCommands();
    geomoddoors::registerCommands();
    if (isDedicated)
    {
        Cmd_AddCommand("vr_geomod_dump", [] { geomod::dump(nullptr); });
        Cmd_AddCommand("vr_geomodx_dump", [] { geomod::dumpBlasts(-1); });
    }
    carveperf::registerCommands();
    ladders::registerCommands();
    geomodprotect::registerCommands();
    carveislandstest::registerCommands();
    box3d::init();
    studio::registerWorld();
    scenario::registerRunner();
    voicechat::serverInit();
    closequarters::init();
    rangerhead::init();
    Cmd_AddCommand("vr_body_head_info", rangerhead::info_f);
    climbrope::init();
    hull::init();
    nav::init();
    navfollow::init();
    unstick::init();
    server::init();
    Cmd_AddCommand("vr_carry_load_test", carry2h::loadTest_f);
    Cmd_AddCommand("vr_carry_drag_test", carry2h::dragTest_f);
    Cmd_AddCommand("vr_carry2h_grip_test", carry2h::gripTest_f);
    Cmd_AddCommand("vr_grasp_spheres", grasp::spheres_f);
    Cmd_AddCommand("vr_hand_rig_info", handrig::info_f);
    Cmd_AddCommand("vr_prop_touch_stats", physics::propTouchStats_f);
    Cmd_AddCommand("vr_test_handcontact", physics::testHandContact_f);
    Cmd_AddCommand("vr_agrunt_grab_bench", physics::grabBench_f);
    Cmd_AddCommand("vr_fistcontact_test", held::fistContactTest_f);
    Cmd_AddCommand("vr_gripscan", grip::scanPlace_f);
    hitmodel::registerDiagCommands();
    mem::registerDiagCommands();
    anchor::registerCommands();
    portals::registerCommands();
    ragtest::registerCommands();
    Cmd_AddCommand("vr_ragdoll_rig_sweep", ragdoll::rigSweep_f);
    Cmd_AddCommand("vr_ragdoll_rig_spans", ragdoll::rigSpans_f);
    Cmd_AddCommand("vr_ragdoll_rig_hulls_test", ragdoll::rigHullsTest_f);
    allocsites::registerCommands();
    hosterror::registerCommands();
    runsetup::init();
    profile::init();
    ad::registerCommands();
    rules::registerCommands();
    cheats::registerCommands();
    agpose::registerCommands();
    beastarmour::layout::registerChecks();
    bench::registerServerCommands();
    explosiondebris::registerServerCommands();
    humlook::registerAttributes();
    mapcheck::registerServer();
    meleeroom::registerServerCommands();
    weaponwheel::registerPick();
    VR_QCCpp_Init();
}

extern "C" void VR_ServerShutdown()
{
    qvr::blastcarve::shutdown(); // (before the pool and the brushes go)
    qvr::hull::finishLoads();
    qvr::box3d::finishLoads();
    VR_TexCacheFinishWrites();
    qvr::jobs::shutdown();
}
