// Interactive test probes. Only the client binds renderer and input implementations.
#pragma once
#if !defined(QVR_INTERACTIVE_TEST_TU)
    #error "Carve observations require an interactive test"
#endif
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Zancle/Base/IntTypes.hpp"
struct texture_s;
namespace qvr
{
namespace ambient
{
struct GridRelightStats;
struct GridRelightCheck;
} // namespace ambient
namespace avatar
{
struct Skeleton;
}
namespace carvesupport
{
enum class StaticFlame;
}
namespace drill
{
struct ViewStats;
}
namespace drillfx
{
struct Stats;
}
namespace geomodtrace
{
struct Wall;
}
namespace shootlights
{
struct Counts;
}
namespace testkit
{
struct Tally;
}
namespace water
{
struct FloodMeshStats;
struct FloodLightCheck;
struct VolumeCheck;
} // namespace water
namespace worldrelight
{
struct Stats;
}
} // namespace qvr
namespace qvr::brushes
{
struct SlotLightCheck;
}
namespace qvr::brushlight
{
struct LightView;
}
namespace qvr::carveobs
{
enum class Kind
{
    Moss,
    Web
};
struct Shadows
{
    int lights, redraws;
};
// Registered once before the console tests. The host can inspect the results
// or drive the fixture without importing client state or an entire renderer.
struct View
{
    Shadows (*shadows)();
    bool (*received)(int);
    const unsigned char* (*craterVis)(const glm::vec3&); // borrowed until next PVS query
    double (*camera)(int seat, glm::dvec3& origin, glm::dvec3& direction);
    bool (*playerFits)(const glm::vec3&);
    int (*drawn)(int); // -1 when the client has no such model
    unsigned (*dropped)(Kind);
    void (*near)(Kind, const glm::vec3&, float, int&, int&, glm::vec3*);
    brushes::SlotLightCheck (*checkSlotLight)(bool);
    bool (*faceLight)(int, int, double&, bool&);
    bool (*rebakeCheck)(int&, int&, unsigned&);
    bool (*surfaceHolds)(const void*, const void*, const glm::dvec3&, double);
    void (*setLate)(int);
    void (*lateCounts)(int&, int&);
    bool (*lightInfo)(int, glm::dvec3&, double&, int&);
    int (*pending)();
    int (*lightCount)();
    bool (*lightView)(int, brushlight::LightView&);
    double (*lightShareAt)(int, const glm::dvec3&, const glm::dvec3&);
    void (*setOutsideSkip)(bool);
    glm::dvec3 (*minlightBytes)();
    void (*setMinlight)(const glm::dvec3&);

    struct Actors
    {
        bool (&clearedGrip)(int ent, int side, glm::vec3& out);
        bool (&drawnHandTurn)(int ent, int side, glm::quat& rot);
        bool (&drawnWrist)(int ent, int side, glm::vec3& out);
        bool (&poseStretch)(int ent, float& by);
        bool (&shieldHeadClear)(int ent, float& drawn, float& uncorrected);
        bool (&drawnBodyAnySeat)(int ent, avatar::Skeleton& out, glm::vec3& placedAt);
        bool (&drawnWeapon)(int ent, int side, glm::vec3& butt, glm::vec3& muzzle, glm::vec3& hand);
    } actors;
    struct Drill
    {
        int (&drillPits)();
        bool (&bit)(bool axis, glm::vec3& grip, glm::vec3& tip);
        void (&crosshair)(glm::vec3& org, glm::vec3& dir);
        bool (&flat)();
        void (&held)(testkit::Tally& t, const char* name, float weapon, int flags);
        void (&measure)(testkit::Tally& t, const char* name, bool sb, const glm::vec3& hand, const glm::vec3& tip);
        bool (&pit)(float& radius, float& depth, float& spin);
        bool (&viewTest)(testkit::Tally& t, const char* name, const char* phase, int& fxCarves);
        float (&wallOffset)();
        bool (&running)(int hand);
        drill::ViewStats& (&viewStats)();
        drillfx::Stats& (&stats)();
        void (&setMockEyeCameras)(bool on, const glm::vec3* at, const float* pitchDeg, const float* yawDeg);
    } drill;
    struct Lighting
    {
        bool (&gridRelightIdle)();
        bool (&gridRelightJobsRunning)();
        void (&gridRelightResetStats)();
        const ambient::GridRelightStats& (&gridRelightStats)();
        ambient::GridRelightCheck (&gridRelightVerify)();
        float (&playSpaceYaw)();
        bool (&busy)();
        int (&fixtureOf)(int light, glm::dvec3& centre, glm::dvec3& normal);
        bool (&modelLight)(int kind, int monster, glm::vec3& out);
        bool (&clientBroken)(int i);
        double (&clientDarkArea)(int i);
        const shootlights::Counts& (&counts)();
        double (&lightDim)(int light);
        double (&lightGain)(int light);
        void (&lightsOfLamp)(int i, int* out, int max, int& n);
    } lighting;
    struct Relight
    {
        za::U64 (&hash)();
        bool (&idle)();
        bool (&probe)(const glm::vec3& p, const glm::vec3& normal, glm::vec3& now, glm::vec3& compiled, glm::vec3& shown, int* style);
        void (&resetStats)();
        const worldrelight::Stats& (&stats)();
        void (&sync)();
    } relight;
    struct Grass
    {
        void (&carveCheck)(int& chunks, int& blades, int& gone, int& differ);
        unsigned long long (&carvedBackBlades)();
        void (&carvedBlades)(const glm::vec3& p, float rMin, float rMax, int& all, int& shown);
        unsigned long long (&carvedDroppedBlades)();
        bool (&chunkLive)(const glm::vec3& p);
        void (&hovering)(const glm::vec3& at, float radius, int& near, int& lying, int& over);
        za::U32 (&refloored)();
        int (&sweep)(const glm::vec3& a0, const glm::vec3& b0, const glm::vec3& a1, const glm::vec3& b1, const glm::vec3& vel);
        bool (&landSpot)(glm::vec3& out);
    } grass;
    struct Water
    {
        water::FloodLightCheck (&floodLightCheck)();
        water::FloodMeshStats (&floodMeshStats)();
        bool (&meshHoldsFloodRise)(int rise);
        void (&setFloodDiagnostics)(bool enabled);
        water::VolumeCheck (&volumeCheck)();
        void (&volumeCheckStart)(bool on);
    } water;
    struct Carve
    {
        bool (&lightOutAt)(const glm::vec3& at);
        int (&soundsAt)(const glm::vec3& at);
        carvesupport::StaticFlame (&staticAt)(const glm::vec3& at);
        bool (&dumpBuiltins)(const char* path);
        ::texture_s* (&rockTexture)(const char* name);
        void (&clientSites)(testkit::Tally& all, const geomodtrace::Wall& w, const char* only);
        void (&clientTool)(testkit::Tally& all, const geomodtrace::Wall& w);
        int (&countFor)(const char* texture, float radius);
        int (&liveCount)();
        int (&movingCount)();
        int (&thrownCount)();
    } carve;
};
const View& view();
} // namespace qvr::carveobs
