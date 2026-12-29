// Shared movement services. The compiler builds against either the
// authoritative map or its remote replica. Live player queries are local.
#pragma once
#include "vr_hull.hpp"
#include "vr_slide_hosted.hpp"

namespace qvr::pmove
{
struct Body;
struct Input;
} // namespace qvr::pmove
namespace qvr::climb
{
struct TakeMemory;
struct TakeRules;
#ifdef QVR_SERVER_TU
void worldGrips(pmove::Body&, TakeMemory&, const TakeRules&, const pmove::Input&, float metresToUnits);
#endif
} // namespace qvr::climb
namespace qvr::hull
{
struct Posture
{
    LocalHold hold;
    bool      valid{}, prone{}, held{};
};
struct BodyQueries
{
    Posture (*posture)(int seat);
    bool (*mayRise)(int seat);
    bool (*cast)(qmodel_t* world, qmodel_t* model, float width, float height, const float* start, const float* end, trace_t& trace);
    float (*crouchHeight)(const qmodel_t* world, float eye);
    slide::Sample (*slideSample)(int seat);
    bool (*slideFlags)(int seat, bool& on, bool& airborne);
    // Uses the same ledge search and grip construction as authoritative movement.
    // The supplied body owns the trace provider, grip state and replay memory. No live player or slot lookup.
    void (*worldGrips)(pmove::Body&, climb::TakeMemory&, const climb::TakeRules&, const pmove::Input&, float metresToUnits);
};

// Upper bits of the existing integer MOVESTATE stat. The top is only
// for drawing (quarter units). Collision uses exact prediction rules.
inline constexpr int hasPosture = 1 << 16, proneBit = 1 << 17, heldBit = 1 << 18, hiddenBit = 1 << 19;
inline constexpr int holdShift = 20, topShift = 22, topMask = 511;

#ifdef QVR_SERVER_TU
[[nodiscard]] int postureBits(int entity);
void              registerBodyQueries();
#else
[[nodiscard]] const BodyQueries& bodyQueries();
#endif
#ifndef QVR_CLIENT_TU
void attachBodyQueries(const BodyQueries&);
#endif
} // namespace qvr::hull
