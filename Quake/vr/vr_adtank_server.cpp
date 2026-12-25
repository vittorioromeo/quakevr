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
#include "vr_agarmor.hpp"
#include "vr_drawnpose.hpp"
#include "vr_hitmodel.hpp"
#include "vr_mdldequant.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_geom_closest.hpp"
#include "vr_shared_world.hpp"
#include "gl_model.h"
#include "host.h"
#include "mathlib.h"
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Zancle/Container/Array.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::adtank
{
namespace
{
// Whether a map runs here whose game has the field at `ofs`.
[[nodiscard]] bool serving(int ofs)
{
    return sv.active && ofs >= 0;
}

// Each worn tank's place on its wearer's chest bone, as wornPlace last had it (this server's own).
struct WornRest
{
    int            tank{0}, wearer{0}, chest{-1};
    int            frame{-1}; // host_framecount it was placed on
    rigpose::Rigid rest;
};
seat::SharedWorld<za::Array<WornRest, wornMax>, seat::Replication::Authoritative> wornRests{"worn tanks' places"};

struct TankFit
{
    const cvar_t &back, &side;
    float         up, pitch, yaw, roll;
};

// `m`'s chest bone as its frame poses it, placed where it stands (a body not drawn: out of view, a dedicated server).
[[nodiscard]] rigpose::Rigid chestByFrame(edict_t* m, const ragdoll::Rig& rig, const qmodel_t* model, int chest, float scale)
{
    const int            pose = ragdoll::poseOfFrame(model, static_cast<int>(m->v.frame));
    const rigpose::Rigid k    = rigpose::key(rig, pose >= 0 && pose < rig.numPoses ? pose : 0, chest);
    const glm::quat      yaw  = glm::angleAxis(glm::radians(m->v.angles[1]), glm::vec3{0.f, 0.f, 1.f});
    return {yaw * k.rot, geom::vec(m->v.origin) + yaw * (scale * k.pos)};
}
} // namespace

bool wornPlace(edict_t* t, edict_t* m, const glm::vec3& lo, const glm::vec3& hi, bool packed, glm::vec3& origin, glm::vec3& angles)
{
    qmodel_t*           model = m->v.model ? Mod_ForName(PR_GetString(m->v.model), false) : nullptr;
    const ragdoll::Rig* rig   = model && model->type == mod_alias ? ragdoll::rigFor(model) : nullptr;
    const int           chest = rig ? agarmor::packBone(m) : -1;
    const void*         hdr   = chest >= 0 ? Mod_Extradata(model) : nullptr;
    if (!hdr || chest >= rig->numBones)
    {
        return false;
    }
    // Its back in its standing pose (the model's units; world units are over its scale).
    const float s    = za::max(hitmodel::drawnScale(m), 0.01f);
    const auto  back = [&](const glm::vec3& pair)
    {
        return 0.5f * (mdldequant::modelVertex(hdr, 0, 0, 0.f, static_cast<int>(pair.x)) +
                       mdldequant::modelVertex(hdr, 0, 0, 0.f, static_cast<int>(pair.y)));
    };
    const glm::vec3 low = back(lo), high = back(hi), mid = 0.5f * (low + high), fw{1.f, 0.f, 0.f};
    glm::vec3       up = geom::safeNormalize(high - low, glm::vec3{0.f, 0.f, 1.f}, 1e-6f);
    up                 = up.z < 0.3f ? glm::vec3{0.f, 0.f, 1.f} : up;
    const glm::vec3 f = glm::normalize(fw - up * glm::dot(fw, up)), rt = glm::cross(f, up);
    // Its kind's fit: out from the back, to its right, up, then its turn.
    const int            kind   = static_cast<int>(progs::fieldFloatOr(m, progs::fields().vr_ag_kind, 0.f));
    const TankFit        fit    = kind == 1 ? TankFit{vr_adgun_tank_worn_enforcer_back,
                                                      vr_adgun_tank_worn_enforcer_side,
                                                      vr_adgun_tank_worn_enforcer_up.value,
                                                      vr_adgun_tank_worn_enforcer_pitch.value,
                                                      vr_adgun_tank_worn_enforcer_yaw.value,
                                                      vr_adgun_tank_worn_enforcer_roll.value}
                                  : kind == 6
                                      ? TankFit{vr_adgun_tank_worn_ogre_back,
                                                vr_adgun_tank_worn_ogre_side,
                                                vr_adgun_tank_worn_ogre_up.value,
                                                vr_adgun_tank_worn_ogre_pitch.value,
                                                vr_adgun_tank_worn_ogre_yaw.value,
                                                vr_adgun_tank_worn_ogre_roll.value}
                                      : TankFit{vr_adgun_tank_worn_back, vr_adgun_tank_worn_side, 0.f, 0.f, 0.f, 0.f};
    const rigpose::Rigid stand  = rigpose::key(*rig, 0, chest);
    float                behind = 0.06f * units::metresToUnits() + 1.f; // (world units)
    glm::vec3            po, pmid, phalf;
    glm::mat3            pa;
    if (kind == 1 && packed && agarmor::packRest(m, po, pa, pmid, phalf))
    {
        // (enftank: its pack's back face behind the back's middle, the tank's front half beyond it, half a unit between)
        const float packBack = glm::dot(mid - rigpose::apply(stand, po), fw) - (pmid.x - phalf.x);
        behind               = za::max(behind, packBack * s + t->v.maxs[0] + 0.5f);
    }
    const glm::vec3 at = mid + (up * fit.up + rt * fit.side.value - fw * (behind + fit.back.value)) / s;
    vec3_t          dir{f.x, f.y, f.z}, a;
    VectorAngles(dir, a); // (its pitch down positive; an alias model's up)
    const float     turn[3]{-a[0] + fit.pitch, a[1] + fit.yaw, fit.roll};
    const glm::quat undo = glm::inverse(stand.rot);
    rigpose::Rigid  rest;
    rest.rot = glm::normalize(undo * glm::quat_cast(held::axesFromAngles(turn, false)));
    rest.pos = undo * (at - stand.pos);
    // As its body is drawn now, else as its frame poses it.
    rigpose::Rigid bone;
    float          scale = s;
    if (drawnpose::bone(m, chest, bone, scale) == drawnpose::Source::None)
    {
        scale = s;
        bone  = chestByFrame(m, *rig, model, chest, scale);
    }
    origin = bone.pos + bone.rot * (scale * rest.pos);
    held::anglesFromAxes(glm::mat3_cast(bone.rot * rest.rot), &angles[0], false);
    WornRest* slot = &wornRests.get()[0];
    const int num  = NUM_FOR_EDICT(t);
    for (WornRest& w : wornRests.get())
    {
        if (w.tank == num)
        {
            slot = &w;
            break;
        }
        slot = w.frame < slot->frame ? &w : slot; // (the one longest unused)
    }
    *slot = {num, NUM_FOR_EDICT(m), chest, host_framecount, rest};
    return true;
}

bool wornRest(edict_t* e, WornThing& out)
{
    const int num = NUM_FOR_EDICT(e);
    if (e->free || !e->v.modelindex)
    {
        return false;
    }
    if (entclass::is(e, entclass::Kind::VrFueltankWorn))
    {
        const int wearer = e->v.owner ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.owner)) : 0;
        for (const WornRest& w : wornRests.get())
        {
            if (w.tank == num && w.wearer == wearer && w.chest >= 0 && w.frame > host_framecount - 72)
            {
                out = {num, wearer, w.chest, w.rest};
                return true;
            }
        }
        return false;
    }
    // (1 on a living one, 2 on a dead one; 3 off)
    const float state = progs::fieldFloatOr(e, progs::fields().vr_wp_state, 0.f);
    if ((state != 1.f && state != 2.f) || progs::fields().vr_wp_wearer < 0)
    {
        return false;
    }
    const int ofs    = progs::fieldInt(e, progs::fields().vr_wp_wearer);
    const int wearer = ofs ? NUM_FOR_EDICT(PROG_TO_EDICT(ofs)) : 0;
    edict_t*  m      = wearer > 0 ? progs::edictAt(wearer) : nullptr;
    glm::vec3 at, mid, half;
    glm::mat3 axes;
    const int chest = m ? agarmor::packBone(m) : -1;
    if (chest < 0 || !agarmor::packRest(m, at, axes, mid, half))
    {
        return false;
    }
    out = {num, wearer, chest, {glm::quat_cast(axes), at}};
    return true;
}

int wornPacks(int limit, WornThing (&out)[packMax])
{
    int n = 0;
    if (!serving(progs::fields().vr_wp_wearer))
    {
        return 0;
    }
    progs::ServerVm serverVm;
    for (int k = edictindex::nextClassname(svs.maxclients, "vr_wornpack"); k > 0 && n < packMax;
         k     = edictindex::nextClassname(k, "vr_wornpack"))
    {
        if (k < limit && wornRest(EDICT_NUM(k), out[n]) && out[n].wearer < limit)
        {
            n++;
        }
    }
    return n;
}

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
    if (!sv.active)
        return;
    const int link = progs::fields().vr_fuellink;
    if (link < 0)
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
    if (!serving(link))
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
        Attachment& a = out[wornCount++];
        a = {{n, gun, wearer}, geom::vec(e->v.origin) - geom::vec(m->v.origin), geom::vec(e->v.angles), m->v.angles[1]};
        if (WornThing w; wornRest(e, w))
        {
            a.chest = w.chest;
            a.rest  = w.rest;
        }
    }
    return wornCount;
}
} // namespace qvr::adtank
