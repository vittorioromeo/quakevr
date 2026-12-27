// Synchronous reads of the local physics world. The solver owns the bodies.
// Remote views use snapshots for gameplay and have no local diagnostics.
#pragma once
#include "vr_box3d.hpp"
#include "vr_adtank_hosted.hpp"

namespace qvr::bodyview
{
struct Queries
{
    decltype(&box3d::isPinned)          isPinned;
    decltype(&box3d::toolJointCount)    toolJointCount;
    decltype(&box3d::forEachToolJoint)  forEachToolJoint;
    decltype(&box3d::forEachNearbyBody) forEachNearbyBody;
    decltype(&box3d::profileCounts)     profileCounts;
    decltype(&box3d::profileAwakeKinds) profileAwakeKinds;
    decltype(&box3d::activeKindNamed)   activeKindNamed;
    decltype(&box3d::ragdollFallStats)  ragdollFallStats;
    decltype(&box3d::debugDraw)         debugDraw;
    decltype(&box3d::legGap)            legGap;
    decltype(&box3d::legCorners)        legCorners;
    decltype(&box3d::activeRagdollDraw) activeRagdollDraw;
    decltype(&box3d::struggleDraw)      struggleDraw;
    decltype(&box3d::forEachFuelRope)   forEachFuelRope;
    decltype(&box3d::forEachFlailRope)  forEachFlailRope;
    decltype(&box3d::flailHead)         flailHead;
    decltype(&box3d::flailHeadAt)       flailHeadAt;
    int (*nearestProp)(int seat);
    decltype(&adtank::serverCounts)    serverCounts;
    decltype(&adtank::hoseCutEdict)    hoseCutEdict;
    decltype(&adtank::nearestStubs)    nearestStubs;
    decltype(&adtank::wornAttachments) wornAttachments;
    decltype(&adtank::wornPacks)       wornPacks;
};
#ifdef QVR_SERVER_TU
void install(const Queries&);
#endif
[[nodiscard]] const Queries& local();
} // namespace qvr::bodyview
