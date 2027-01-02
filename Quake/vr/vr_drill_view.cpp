#include "vr_seat_observations.hpp"
#include "vr_drill_internal.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_drill.hpp"
#include "vr_drillfx.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_avatar.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_hands.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_mpavatar.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
namespace qvr::drill
{
namespace
{

constexpr float boreLatch = 0.5f; // bitFree: seconds the bit stays let into the walls after it last spun (a let-up)
// The model's bit (models_src/drill/README.md): its axis at z -3, from the sleeve at x 40.4 to the tip at 69.4.
constexpr glm::vec3 modelBitRoot{40.4f, 0.f, -3.f};
constexpr glm::vec3 modelBitTip{69.4f, 0.f, -3.f};
int                 driven[maxPlayers + 1][2]{}; // seat-shared: host frame by remote player and hand
struct DrillSeat
{
    ViewStats view;
    double    boreSeen[2]{-1e9, -1e9};
    double    debrisTime{-1.0};
};

[[nodiscard]] DrillSeat& local()
{
    return seat::part<DrillSeat>(seat::current(), seat::Part::Drill);
}

constexpr int flatRestFrames = 36; // (Stats: the crosshair's point at rest this many client frames, half a second)
} // namespace
ViewStats& viewStats()
{
    return local().view;
}
void observeCarveImpl(int seat, const glm::vec3& centre)
{
    if (seat < 0 || seat != CL_SeatIndex())
        return;
    auto& counts = viewStats();
    // (the crosshair's point at rest: on a new one, his fresh hole's bottom, the aim still eases, and how far it
    // has come by the next sphere is the carve's time on the pool: 0.1 to 1.7 units off at the floor, 3.1 once)
    if (counts.measureFlatAim && flatplay::active() && counts.flatSteady > flatRestFrames)
    {
        glm::vec3 org, ray;
        flatplay::crosshairRay(hands::current(), geom::vec(cl.viewangles), org, ray);
        counts.rayAlong = glm::dot(centre - org, ray);
        counts.rayOff   = glm::length((centre - org) - ray * counts.rayAlong);
        counts.raySpheres++;
    }
}
float bitFree(int hand, float handToTip)
{
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    auto&                   boreSeen = local().boreSeen;
    const view::ViewEntity* ve       = view::heldWeapon(hand);
    const bool              saw      = ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VChainsaw);
    if (!saw && (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill)))
    {
        boreSeen[hand] = -1e9;
        return 0.f;
    }
    const double now   = cl.time;
    const int    flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    if (vr_drill_penetrate.value == 0.f)
    {
        boreSeen[hand] = -1e9;
        return 0.f; // (held out of the walls as any weapon)
    }
    if (saw)
    {
        // The server sets the contact bit only for wood. Keep the housing out and do not latch
        // penetration when sliding the chain off a board onto another material.
        boreSeen[hand] = -1e9;
        return (flags & flagChain) && (flags & flagBore) ? handToTip * sawBladeShare : 0.f;
    }
    if (flags & (flagChain | flagBore))
    {
        boreSeen[hand] = now;
    }
    else if (flatplay::active() || now < boreSeen[hand] || now - boreSeen[hand] > static_cast<double>(boreLatch))
    {
        boreSeen[hand] = -1e9; // (a map's or a load's clock gone back: forgotten)
        return 0.f;
    }
    const float bit = bitLength(handToTip);
    // (drillflat, his flat note 2026-12-12: "Maybe also allow a higher amount of drill penetration".)
    return flatplay::active() ? za::max(bit, za::clamp(vr_drill_flat_penetrate.value, 0.f, 0.95f) * handToTip) : bit;
}

bool toolHeld(int hand)
{
    const qmodel_t* m = hand == 0 || hand == 1 ? weapons::heldModel(hand) : nullptr;
    return m && (modelmeta::is(m, modelmeta::Id::VDrill) || modelmeta::is(m, modelmeta::Id::VChainsaw));
}

bool toolRunning(int hand)
{
    const int flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return (flags & flagChain) != 0 && toolHeld(hand);
}

bool running(int hand)
{
    return toolRunning(hand) && held(hand);
}

bool held(int hand)
{
    const qmodel_t* m = hand == 0 || hand == 1 ? weapons::heldModel(hand) : nullptr;
    return m && modelmeta::is(m, modelmeta::Id::VDrill);
}

namespace
{

// drillfeel (vr_drill_test arms): flat play's arms this frame as drawn, whatever the main hand holds.
void measureArms(ViewStats& counts)
{
    constexpr float open = 0.05f; // units: a wrist off its arm's end by more is seen
    if (counts.sweepAt < counts.sweepFrames)
    {
        counts.sweepAt++;
        const float at   = static_cast<float>(counts.sweepAt) / static_cast<float>(counts.sweepFrames);
        cl.viewangles[0] = glm::mix(counts.sweepFrom, counts.sweepTo, at);
    }
    if (counts.armSkip > 0)
    {
        counts.armSkip--;
        return;
    }
    const bool on = twohand::helping(HAND_OFF);
    counts.armFrames++;
    counts.armOn = counts.armOn || on;
    counts.armLost += counts.armOn && !on ? 1 : 0;
    for (int h = 0; h < 2; h++)
    {
        const float stretch = avatar::armStretched(1 - h), gap = avatar::armWristGap(1 - h);
        if (stretch > counts.armStretch[h])
        {
            counts.armStretch[h] = stretch;
            counts.armPitch[h]   = cl.viewangles[0];
        }
        counts.armSum[h] += stretch;
        counts.armGap[h] = za::max(counts.armGap[h], gap);
        counts.armOpen[h] += gap > open ? 1 : 0;
    }
    const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
    if (ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
    {
        const glm::vec3 a = view::modelPoint(*ve, modelBitRoot), b = view::modelPoint(*ve, modelBitTip);
        const glm::vec3 p   = flatsight::crosshairHit(hands::current(), geom::vec(cl.viewangles));
        const glm::vec3 way = glm::normalize(b - a);
        const float     off = glm::length((p - a) - way * glm::dot(p - a, way));
        counts.armAimOff    = za::max(counts.armAimOff, off);
        counts.armAimSum += off;
        const glm::vec3 eye = geom::vec(r_refdef.vieworg);
        counts.armTip       = za::max(counts.armTip, glm::distance(b, eye));
        counts.armPoint     = glm::distance(p, eye);
    }
}

} // namespace

void viewFrame()
{
    auto& counts = viewStats();
    QVR_PROFILE("drill fx");
    double&      debrisTime = local().debrisTime;
    const double now        = cl.time;
    const float dt = debrisTime < 0.0 || now < debrisTime ? 0.f : static_cast<float>(za::clamp(now - debrisTime, 0.0, 0.1));
    debrisTime = now;
    if (counts.measureFlatArms && flatplay::active() && dt > 0.f)
    {
        measureArms(counts);
    }
    // Your hands' drills: their grinding's effects, their bits' heat and smoke (vr_drillfx.cpp).
    for (int h = 0; h < 2; h++)
    {
        const view::ViewEntity* ve = view::heldWeapon(h);
        const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
        if (ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
        {
            (void)drillfx::grind(drillfx::Grinder{ve, flags, h, 0, h}, (flags & flagBore) != 0, dt);
            // drillflat (vr_drill_test flataim): flat play's drill against the crosshair, its other hand on its bar.
            if (counts.measureFlatAim && flatplay::active() && dt > 0.f)
            {
                const glm::vec3 a = view::modelPoint(*ve, modelBitRoot), b = view::modelPoint(*ve, modelBitTip);
                const glm::vec3 p   = flatsight::crosshairHit(hands::current(), geom::vec(cl.viewangles));
                const glm::vec3 way = glm::normalize(b - a);
                const glm::vec3 was{counts.flatPoint[0], counts.flatPoint[1], counts.flatPoint[2]};
                counts.flatSteady   = glm::distance(p, was) < 1.f ? counts.flatSteady + 1 : 0;
                counts.flatPoint[0] = p.x;
                counts.flatPoint[1] = p.y;
                counts.flatPoint[2] = p.z;
                if (counts.flatSteady > flatRestFrames)
                {
                    counts.flatFrames++;
                    const glm::vec3 off = (p - a) - way * glm::dot(p - a, way);
                    counts.flatOffSum[0] += off.x;
                    counts.flatOffSum[1] += off.y;
                    counts.flatOffSum[2] += off.z;
                    counts.flatOff = glm::length(
                                         glm::vec3{counts.flatOffSum[0], counts.flatOffSum[1], counts.flatOffSum[2]}) /
                                     static_cast<float>(counts.flatFrames);
                }
                const bool on       = twohand::helping(1 - h);
                counts.flatGripSeen = counts.flatGripSeen || on;
                counts.flatGripLost += counts.flatGripSeen && !on ? 1 : 0;
            }
        }
    }
    // The other players' drills (multiplayer): their copies' bits, their flags as the server sends them (his avatar's
    // guns' looks), so the sparks, dust and chips fly out of the holes they bore here too, and their bits heat.
    // The first seat that sees each remote hand drives its shared effects this frame.
    for (int e = 1; e <= cl.maxclients && e <= maxPlayers; e++)
    {
        const mpavatar::Avatar* av = e != cl.viewentity && seat::localSeatOf(e) < 0 ? mpavatar::of(e) : nullptr;
        for (int h = 0; h < 2; h++)
        {
            if (!av || !av->valid || driven[e][h] == host_framecount || !av->look[h].has(VrGunLook::gunBit))
            {
                continue;
            }
            const view::ViewEntity* ve = mpavatar::drawnWeapon(e, h);
            if (!ve || !ve->ent.model || !modelmeta::is(ve->ent.model, modelmeta::Id::VDrill))
            {
                continue;
            }
            const int  flags = static_cast<int>(av->look[h].flags);
            const bool bores = (flags & flagDrill) && (flags & flagBore);
            counts.remoteBoring += bores;
            driven[e][h] = host_framecount;
            counts.remoteDebris += drillfx::grind(drillfx::Grinder{ve, flags, 2 + e * 2 + h, e, h}, bores, dt);
        }
    }
    drillfx::endFrame(dt);
}

} // namespace qvr::drill
