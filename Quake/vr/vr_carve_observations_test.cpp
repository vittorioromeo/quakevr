#include "vr_interactive_fixtures.hpp"
#include "vr_trace_client.hpp"
#include "vr_seat_ctx.hpp"
#include "mathlib.h"
#include "vr_carve_observations.hpp"
#include "vr_brushes.hpp"
#include "vr_brushlight.hpp"
#include "vr_geomodx_test.hpp"
#include "q_types.h"
#include "common.h"
#include "client.h"
#include "gl_model.h"
#include "console.h"
#include "cmd.h"
#include "vr_testkit.hpp"
#include "vr_api_render.h"
#include "vr_amb_moss.hpp"
#include "vr_amb_webs.hpp"
#include "vr_lighting.hpp"
#include "vr_ambient.hpp"
#include "vr_backend.hpp"
#include "vr_carvesupport_view.hpp"
#include "vr_decals.hpp"
#include "vr_drill.hpp"
#include "vr_drill_test_view.hpp"
#include "vr_drillfx.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodtrace_sites.hpp"
#include "vr_grass.hpp"
#include "vr_grasscut.hpp"
#include "vr_hands.hpp"
#include "vr_hitreact.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_model_observations.hpp"
#include "vr_mpavatar.hpp"
#include "vr_rubble.hpp"
#include "vr_aftermath.hpp"
#include "vr_shootlights.hpp"
#include "vr_water.hpp"
#include "vr_worldrelight.hpp"
namespace qvr::carveobs
{
namespace
{
za::U32 refloored()
{
    return grass::cut::stats().refloored;
}

bool received(int e)
{
    return e > 0 && e < cl.num_entities && cl_entities[e].model && cl_entities[e].msgtime == cl.mtime[0];
}
const unsigned char* craterVis(const glm::vec3& eye)
{
    auto* map = cl.worldmodel;
    if (!map)
        return nullptr;
    vec3_t      o{r_origin[0], r_origin[1], r_origin[2]};
    mleaf_t*    leaf  = Mod_PointInLeaf(o, map);
    const bool  solid = leaf->contents == CONTENTS_SOLID || leaf->contents == CONTENTS_SKY;
    const byte* vis   = VR_GeomodViewVis(solid ? nullptr : Mod_LeafPVS(leaf, map), o, map);
    Con_Printf("geomod: visclient -- the view at (%.0f %.0f %.0f), its leaf %s; the crater's eye (%.0f %.0f %.0f)\n",
               o[0],
               o[1],
               o[2],
               solid ? "solid" : "open",
               eye.x,
               eye.y,
               eye.z);
    return vis;
}
Shadows shadows()
{
    return {lighting::carvedShadowLights(), lighting::carvedShadowRedraws()};
}
unsigned dropped(Kind kind)
{
    return kind == Kind::Moss ? ambmoss::carvedStrandsDropped() : ambwebs::carvedWebsLeftOut();
}
void near(Kind kind, const glm::vec3& origin, float radius, int& all, int& shown, glm::vec3* first)
{
    if (kind == Kind::Moss)
        ambmoss::strandsNear(origin, radius, all, shown, first);
    else
        ambwebs::websNear(origin, radius, all, shown, first);
}
double camera(int seatIndex, glm::dvec3& origin, glm::dvec3& direction)
{
    double fov = 0;
    seat::forEachRenderView([&](int index, const refdef_t& cameraView)
    {
        if (index != seatIndex)
            return;
        vec3_t angles, fwd, right, up;
        VectorCopy(cameraView.viewangles, angles);
        AngleVectors(angles, fwd, right, up);
        origin    = {cameraView.vieworg[0], cameraView.vieworg[1], cameraView.vieworg[2]};
        direction = {fwd[0], fwd[1], fwd[2]};
        fov       = cameraView.fov_x;
    });
    return fov;
}
bool playerFits(const glm::vec3& p)
{
    const za::Optional<trace_t>
        tr = worldtrace::move(p, glm::vec3{-16.f, -16.f, -24.f}, glm::vec3{16.f, 16.f, 32.f}, p, MOVE_NOMONSTERS);
    return tr.hasValue() && !tr.value().startsolid && !tr.value().allsolid;
}
int drawn(int num)
{
    const entity_t* ce = num < cl.num_entities ? &cl_entities[num] : nullptr;
    if (ce && ce->model) // (the client's own: when it has been sent; the wall may be out of sight)
    {
        Con_Printf(
            "geomodents: the client's entity %d: model %s, origin (%.1f %.1f %.1f), angles (%.1f %.1f %.1f), "
            "frame %d, alpha %d\n",
            num,
            ce->model ? ce->model->name : "-",
            ce->origin[0],
            ce->origin[1],
            ce->origin[2],
            ce->angles[0],
            ce->angles[1],
            ce->angles[2],
            ce->frame,
            ce->alpha);
        return VR_GeomodCarvedBModel(ce);
    }
    return -1;
}
// Client fixtures use the same chunk pool and the same once-per-world clock in every view.
QVR_DEBUG_CMD void rubbleTest()
{
    const char*           phase = Cmd_Argv(1);
    testkit::Tally        t;
    constexpr const char* tag = "rubble_test";
    if (!q_strcasecmp(phase, "clear"))
    {
        rubble::clear();
    }
    else if (!q_strcasecmp(phase, "pile") && Cmd_Argc() == 7)
    {
        const glm::vec3 at{Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5))};
        const int       n = Q_atoi(Cmd_Argv(6));
        for (int i = 0; i < n && i < 1024; ++i)
        {
            const glm::vec3 p{static_cast<float>(i % 3) * 2.6f,
                              static_cast<float>((i / 9) % 4) * 4.f,
                              static_cast<float>(i / 3) * 0.13f};
            rubble::fling(Cmd_Argv(2), at + p, {0.f, 0.f, -16.f}, 0.9f, i * 271u + 1);
        }
        t.check(rubble::liveCount() > 0, tag, "pieces spawned");
    }
    else if (!q_strcasecmp(phase, "blast") && Cmd_Argc() == 5)
    {
        rubble::scatter({Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))});
    }
    else if (!q_strcasecmp(phase, "check"))
    {
        const auto a  = rubble::activity();
        const auto fx = aftermath::activity();
        Con_Printf("aftermath: %d mouths, %d events, %d flakes, %d glows, %d sounds, %d cracks, %d scorches\n",
                   fx.mouths,
                   fx.wakes,
                   fx.flakes,
                   fx.glows,
                   fx.sounds,
                   fx.cracks,
                   fx.scorches);
        const int live = rubble::liveCount(), moving = rubble::movingCount();
        Con_Printf("rubble: %d pieces, %d moving, %d stacked, %d rolled, %d scattered, %d dropped, %d footsteps\n",
                   live,
                   moving,
                   a.stacked,
                   a.rolled,
                   a.scattered,
                   a.dropped,
                   a.footsteps);
        const int   values[] = {live, live, moving, a.stacked, a.rolled, a.scattered, a.dropped, a.footsteps};
        const char* what[] =
            {"minimum live", "maximum live", "maximum moving", "stacked", "rolled", "scattered", "dropped", "footsteps"};
        for (int i = 0; i < 8 && i + 2 < Cmd_Argc(); ++i)
        {
            const int v = Q_atoi(Cmd_Argv(i + 2));
            t.check(i == 1 || i == 2 ? values[i] <= v : values[i] >= v, tag, what[i]);
        }
        t.check(moving <= live, tag, "moving is a subset");
    }
    else
    {
        t.check(false, tag, "clear | pile <texture> <position> <count> | blast <position> | check [limits]");
    }
    t.verdict(tag);
}
} // namespace
void registerView()
{
    Cmd_AddCommand("vr_rubble_test", rubbleTest);
    static constexpr View probes{
        shadows,
        received,
        craterVis,
        camera,
        playerFits,
        drawn,
        dropped,
        near,
        brushes::checkSlotLight,
        brushes::faceLight,
        brushes::rebakeCheck,
        brushlight::surfaceHolds,
        brushlight::setLate,
        brushlight::lateCounts,
        brushlight::lightInfo,
        brushlight::pending,
        brushlight::lightCount,
        brushlight::lightView,
        brushlight::lightShareAt,
        brushlight::setOutsideSkip,
        brushlight::minlightBytes,
        brushlight::setMinlight,
        {
            .clearedGrip      = hitreact::clearedGrip,
            .drawnHandTurn    = hitreact::drawnHandTurn,
            .drawnWrist       = hitreact::drawnWrist,
            .poseStretch      = hitreact::poseStretch,
            .shieldHeadClear  = hitreact::shieldHeadClear,
            .drawnBodyAnySeat = mpavatar::drawnBodyAnySeat,
            .drawnWeapon      = mpavatar::drawnWeapon,
        },
        {
            .drillPits         = decals::drillPits,
            .bit               = drill::probe::bit,
            .crosshair         = drill::probe::crosshair,
            .flat              = drill::probe::flat,
            .held              = drill::probe::held,
            .measure           = drill::probe::measure,
            .pit               = drill::probe::pit,
            .viewTest          = drill::probe::viewTest,
            .wallOffset        = drill::probe::wallOffset,
            .running           = drill::running,
            .viewStats         = drill::viewStats,
            .stats             = drillfx::stats,
            .setMockEyeCameras = setMockEyeCameras,
        },
        {
            .gridRelightIdle        = ambient::gridRelightIdle,
            .gridRelightJobsRunning = ambient::gridRelightJobsRunning,
            .gridRelightResetStats  = ambient::gridRelightResetStats,
            .gridRelightStats       = ambient::gridRelightStats,
            .gridRelightVerify      = ambient::gridRelightVerify,
            .playSpaceYaw           = hands::playSpaceYaw,
            .busy                   = lightfixtures::busy,
            .fixtureOf              = lightfixtures::fixtureOf,
            .modelLight             = modelobs::modelLight,
            .clientBroken           = shootlights::clientBroken,
            .clientDarkArea         = shootlights::clientDarkArea,
            .counts                 = shootlights::counts,
            .lightDim               = shootlights::lightDim,
            .lightGain              = shootlights::lightGain,
            .lightsOfLamp           = shootlights::lightsOfLamp,
        },
        {
            .hash       = worldrelight::hash,
            .idle       = worldrelight::idle,
            .probe      = worldrelight::probe,
            .resetStats = worldrelight::resetStats,
            .stats      = worldrelight::stats,
            .sync       = worldrelight::sync,
        },
        {
            .carveCheck          = grass::carveCheck,
            .carvedBackBlades    = grass::carvedBackBlades,
            .carvedBlades        = grass::carvedBlades,
            .carvedDroppedBlades = grass::carvedDroppedBlades,
            .chunkLive           = grass::chunkLive,
            .hovering            = grass::cut::hovering,
            .refloored           = refloored,
            .sweep               = grass::cut::sweep,
            .landSpot            = grass::landSpot,
        },
        {
            .floodLightCheck     = water::floodLightCheck,
            .floodMeshStats      = water::floodMeshStats,
            .meshHoldsFloodRise  = water::meshHoldsFloodRise,
            .setFloodDiagnostics = water::setFloodDiagnostics,
            .volumeCheck         = water::volumeCheck,
            .volumeCheckStart    = water::volumeCheckStart,
        },
        {
            .lightOutAt   = carvesupport::lightOutAt,
            .soundsAt     = carvesupport::soundsAt,
            .staticAt     = carvesupport::staticAt,
            .dumpBuiltins = geomod::dumpBuiltins,
            .rockTexture  = geomod::rockTexture,
            .clientSites  = geomodtrace::clientSites,
            .clientTool   = geomodtrace::clientTool,
            .countFor     = rubble::countFor,
            .liveCount    = rubble::liveCount,
            .movingCount  = rubble::movingCount,
            .thrownCount  = rubble::thrownCount,
        },
    };
    interactive::tests().start(probes);
}
} // namespace qvr::carveobs
