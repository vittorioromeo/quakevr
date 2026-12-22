#include "vr_coopmarkers_hosted.hpp"
#include "cmd.h"
#include "vr_poselineup_probe.hpp"
#include "vr_humstudio_lineup.hpp"
#include "vr_deathstudio_scene.hpp"
#include "vr_rigseq_internal.hpp"
#include "vr_rigstudio_hosted.hpp"
#include "vr_rigstudio_grid.hpp"
#include "vr_rigstudio_scene.hpp"
#include "vr_studio_world.hpp"
#include "vr_wave_catalog.hpp"
#include "vr_relight_hosted.hpp"
#include "vr_scene_fixture.hpp"
#include "vr_progs.hpp"
#include <glm/geometric.hpp>
namespace qvr::fixture
{
// The monster nearest you on the server, living or dead (its entity number, 0: none), and where it is.
[[nodiscard]] int nearestMonster(int seat, const bool alive, glm::vec3& at)
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const edict_t*        me   = progs::loopbackPlayer(seat);
    int                   best = 0;
    float                 bestD{1e9f};
    for (int i = 1; me && i < qcvm->num_edicts; ++i)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || (e->v.health > 0.f) != alive || !e->v.modelindex)
        {
            continue;
        }
        const glm::vec3 p{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        const float     d = glm::length(p - glm::vec3{me->v.origin[0], me->v.origin[1], me->v.origin[2]});
        if (d < bestD)
        {
            bestD = d;
            best  = i;
            at    = p;
        }
    }
    return best;
}

void launchPlayer(int seat, float up)
{
    progs::ServerVm vm;
    edict_t*        pl = progs::loopbackPlayer(seat);
    if (!pl)
    {
        return;
    }
    pl->v.movetype = MOVETYPE_WALK;
    if (up <= 0.f)
    {
        return; // (walking only: you come down on the floor and stand on it)
    }
    pl->v.velocity[2] = up;
    pl->v.flags       = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
}


void damageFlash(int seat, int amount)
{
    if (auto* player = progs::loopbackPlayer(seat))
    {
        const progs::ServerVm vm;
        player->v.dmg_take += static_cast<float>(amount);
        player->v.dmg_inflictor = EDICT_TO_PROG(player);
    }
}
} // namespace qvr::fixture

void qvr::studio::registerWorld()
{
    namespace rig  = rigstudio::scene;
    namespace grid = rigstudio::grid;
    install(
        {{rig::previewPoint,
          rig::findStage,
          rig::protect,
          rig::valid,
          rig::angle,
          rig::census,
          rig::spawn,
          rig::hold,
          rigstudio::readStrikeTiming,
          rigstudio::readSubjectPlacement},
         {grid::spawn, grid::remove, grid::hold, grid::countStandIns, grid::sweepStrays},
         {deathstudio::tick,
          deathstudio::selectPoint,
          deathstudio::endWatch,
          deathstudio::deathKind,
          deathstudio::focus,
          deathstudio::drawPhysics},
         humlook::arrangeLineup,
         rigseq::reportServer,
         {rig::crowdForTest,
          fixture::launchPlayer,
          fixture::nearestMonster,
          fixture::damageFlash,
          coopmarkers::hosted::playerAt,
          coopmarkers::hosted::fits,
          coopmarkers::hosted::sightFraction,
          coopmarkers::hosted::pin,
          coopmarkers::hosted::setTeamRow,
          poselineup::observeLineup},
         {wavecatalog::refresh, wavecatalog::playback, relight::saveForReload, relight::savedForReload}});
    Cmd_AddCommand("vr_rigseq_play", [] { rigseq::playCommand(Cmd_LocalSeat()); });
    Cmd_AddCommand("vr_rigseq_stop", [] { rigseq::stopCommand(Cmd_LocalSeat()); });
}
