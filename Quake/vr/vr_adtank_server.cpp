#include "vr_adtank.hpp"
#include "vr_hose_geometry.hpp"
#include "vr_adtank_hosted.hpp"
#include <glm/geometric.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_edictindex.hpp"
#include "vr_entclass.hpp"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
#include "vr_server.hpp"
#include "vr_box3d.hpp"
#include "vr_trace_server.hpp"
#include "vr_held.hpp"
#include "vr_units.hpp"
#include "cvars/vr_cvars_adgun.hpp"
#include "Zancle/Base/Strcmp.hpp"
namespace qvr::adtank
{
// Validate the live pair before consulting any local mesh from the last frame.
int crossHose(int seatIndex, int tank, const glm::vec3& p0, const glm::vec3& p1, float radius, glm::vec3& at, float& share)
{
    const int link = progs::fields().vr_fuellink;
    if (!sv.active || tank <= svs.maxclients || link < 0)
        return -2;
    auto* t = progs::edictAt(tank);
    if (!t || !t->v.modelindex || !entclass::is(t, entclass::Kind::VrFueltank))
        return -2;
    const int ofs = progs::fieldInt(t, link);
    if (!ofs)
        return -2;
    auto* gun = PROG_TO_EDICT(ofs);
    if (gun->free || !gun->v.modelindex || progs::fieldInt(gun, link) != EDICT_TO_PROG(t) ||
        !entclass::is(gun, entclass::Kind::ThrownWeapon))
        return -2;
    if (seatIndex >= 0 && server::localContacts())
    {
        const int drawn = crossLocalHose(seatIndex, tank, NUM_FOR_EDICT(gun), p0, p1, radius, at, share);
        if (drawn != -2)
            return drawn;
    }
    glm::vec3 port, dir;
    if (!gun->v.model || !adguns::hoseInlet(adguns::variantOf(PR_GetString(gun->v.model)), port, dir))
        return -2;
    const auto socket = [](edict_t* e, const glm::vec3& local)
    { return held::axesFromAngles(e->v.angles, false) * held::drawnModelPoint(e, local); };
    const auto  outOffset = socket(t, adguns::tankOutlet()), inOffset = socket(gun, port);
    const auto  outlet = geom::vec(t->v.origin) + outOffset, inlet = geom::vec(gun->v.origin) + inOffset;
    const float scale = units::metresToUnits();
    float       rope  = za::max(0.1f, vr_adgun_tank_rope.value) * scale;
    box3d::forEachFuelRope([&](int g, int n, float length, bool)
    {
        if (n == tank && g == NUM_FOR_EDICT(gun))
            rope = length;
    });
    const float length = (rope + glm::length(outOffset) + glm::length(inOffset)) * 1.02f;
    glm::vec3   points[hoseNodes];
    tether(points, outlet, inlet, length, hoseRadiusM * scale, [](const glm::vec3& a, const glm::vec3& b) {
        return worldtrace::serverLine(a, b);
    });
    return crossLine(points, p0, p1, radius + hoseRadiusM * scale, at, share);
}
// The server's tanks and fuelled guns lying about (a listen server's; vr_adgun_hose_info): how many of each, how many
// paired (each naming the other), the tanks without their gun, the guns without a tank.
void serverCounts(int& tanks, int& guns, int& paired, int& orphans, int& bare)
{
    tanks = guns = paired = orphans = bare = 0;
    const int link                         = progs::fields().vr_fuellink;
    if (!sv.active || link < 0)
    {
        return;
    }
    progs::ServerVm serverVm;
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        const auto k    = entclass::kind(e);
        const bool tank = k == entclass::Kind::VrFueltank;
        const bool gun  = k == entclass::Kind::ThrownWeapon && e->v.model &&
                          adguns::variantOf(PR_GetString(e->v.model)) >= 0 &&
                          fuelled(adguns::variantOf(PR_GetString(e->v.model)));
        if (!tank && !gun)
        {
            return;
        }
        const int  ofs    = progs::fieldInt(e, link);
        edict_t*   other  = ofs ? PROG_TO_EDICT(ofs) : nullptr;
        const bool mutual = other && !other->free && progs::fieldInt(other, link) == EDICT_TO_PROG(e) &&
                            entclass::is(other, tank ? entclass::Kind::ThrownWeapon : entclass::Kind::VrFueltank);
        if (tank)
        {
            tanks++;
            paired += mutual ? 1 : 0;
            orphans += mutual ? 0 : 1;
        }
        else
        {
            guns++;
            bare += mutual ? 0 : 1;
        }
    });
}
// Whether server edict `num` is a cut piece (its stub drawn; a cut tank is no gun's tank: the pickup's flight skips it).
[[nodiscard]] bool hoseCutEdict(int num)
{
    const int cut = progs::fields().vr_hosecut;
    if (!sv.active || cut < 0 || num <= svs.maxclients || num >= sv.qcvm.num_edicts)
    {
        return false;
    }
    progs::ServerVm serverVm;
    edict_t*        e     = EDICT_NUM(num);
    const bool      isCut = !e->free && progs::fieldFloat(e, cut) > 0.f;
    return isCut;
}


int nearestStubs(const glm::vec3& eye, int limit, int (&nums)[stubMax])
{
    const int cut = progs::fields().vr_hosecut;
    float     dists[stubMax];
    int       count = 0;
    if (sv.active && cut >= 0)
    {
        progs::ServerVm serverVm;
        // (the cut pieces only: the edict index's .vr_hosecut, the edicts it is not 0 on)
        for (int n = edictindex::nextNonzero(svs.maxclients, cut); n > 0 && n < limit; n = edictindex::nextNonzero(n, cut))
        {
            edict_t* e = EDICT_NUM(n);
            if (e->free || !e->v.modelindex || progs::fieldFloat(e, cut) <= 0.f)
            {
                continue;
            }
            const float d = glm::distance(eye, geom::vec(e->v.origin));
            if (d > worldReach)
            {
                continue;
            }
            int at = count < stubMax ? count++ : -1;
            if (at < 0)
            {
                int farthest = 0;
                for (int k = 1; k < stubMax; k++)
                {
                    farthest = dists[k] > dists[farthest] ? k : farthest;
                }
                at = dists[farthest] > d ? farthest : -1;
            }
            if (at >= 0)
            {
                nums[at]  = n;
                dists[at] = d;
            }
        }
    }

    return count;
}
int wornAttachments(int limit, Attachment (&out)[wornMax])
{
    int       wornCount = 0;
    const int link      = progs::fields().vr_fuellink;
    if (!sv.active || link < 0)
    {
        return 0;
    }
    progs::ServerVm serverVm;
    // (the worn tanks only: the edict index's classnames)
    for (int n = edictindex::nextClassname(svs.maxclients, "vr_fueltank_worn"); n > 0 && wornCount < wornMax;
         n     = edictindex::nextClassname(n, "vr_fueltank_worn"))
    {
        edict_t* e = EDICT_NUM(n);
        if (e->free || !e->v.modelindex || !entclass::is(e, entclass::Kind::VrFueltankWorn))
        {
            continue;
        }
        const int wearer = e->v.owner ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.owner)) : 0;
        const int ofs    = progs::fieldInt(e, link);
        const int gun    = ofs ? NUM_FOR_EDICT(PROG_TO_EDICT(ofs)) : 0;
        if (wearer <= 0 || wearer >= limit || n >= limit)
        {
            continue;
        }

        const auto* m = progs::edictAt(wearer);
        if (!m)
            continue;
        out[wornCount++] = {{n, gun, wearer},
                            geom::vec(e->v.origin) - geom::vec(m->v.origin),
                            geom::vec(e->v.angles),
                            m->v.angles[1]};
    }
    return wornCount;
}
} // namespace qvr::adtank
