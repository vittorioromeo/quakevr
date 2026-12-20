#pragma once
#include "vr_toolgun_local.hpp"

namespace qvr::toolgun::local
{
// Installed once by the engine. A listen seat can sample its server's
// current simulation before the next snapshot. No edicts cross this API.
struct Queries
{
    int (*resolved)(int num);
    int (*partAt)(int num, const glm::vec3& grab);
    const char* (*entityName)(int num);
    double (*hostedTime)();
    glm::vec3 (*jointNormal)(const Aim&);
    void (*hostedAim)(int seat, Aim&, vec3_t start, vec3_t end, float range);
    bool (*hostedEntity)(int num, EntityRead&);
    bool (*hostedProp)(int num, PropRead&);
    void (*hostedLook)(int seat, const Selection&, const glm::vec3&, const glm::vec3&, GhostLook&);
    void (*hostedLadder)(const glm::vec3&, const glm::vec3&, float, glm::vec3&, float&, bool&);
    void (*armedGhostRefresh)(const Selection&, ArmedGhost&);

    bool (*wouldTrap)(const glm::vec3&, const glm::vec3&, bool report);
    void (*refreshRoster)();
    const char* (*weaponModel)(int code);
};

// The console tests also need host fixtures. Never dispatch these over the wire.
struct Diagnostics
{
    void (*traceFrame)(const SpawnView& view, int seat);
    void (*spawnTrace)(const SpawnView& view, int selected);
    void (*checkSpawns)(const SpawnView& view);
    void (*reportDrag)(int seat, const Drag&);
    bool (*ropeTestIn)(int seat);
    const char* (*ropeTestMap)();
    void (*removeTestRope)(int seat, int num);
    int (*findTestRope)(const char* klass, const glm::vec3& top, const glm::vec3& end, int* count);
    bool (*testRopeEnds)(int num, bool& pole, glm::vec3& origin, glm::vec3& ropeEnd);
    bool (*testRopeGrab)(const glm::vec3&, int);
    int (*entryOf)(int num);
    bool (*holdsToolgun)(int seat);
    bool (*crate)(int n, glm::vec3& out);
    int (*findCrate)(glm::vec3 ahead);
    void (*grabCheck)(bool (*check)(bool, const char*));
    int (*findRail)(int ladder);
    glm::vec3 (*aimAhead)(int seat);
    void (*putAway)(int seat);
    int (*heldBySeat)(int seat);
    bool (*pinned)(int num);

    int (*served)(toolact::Op);
    int (*refused)();
};

[[nodiscard]] const Queries&     queries();
[[nodiscard]] const Diagnostics& diagnostics();
#ifdef QVR_SERVER_TU
void install(const Queries&, const Diagnostics&);
#endif
} // namespace qvr::toolgun::local
