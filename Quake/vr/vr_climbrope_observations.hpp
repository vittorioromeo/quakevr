#pragma once
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Zancle/Container/Vector.hpp"
#include "vr_testkit.hpp"
namespace qvr::avatar
{
struct Shoulder;
struct ForearmFrame;
struct Skeleton;
} // namespace qvr::avatar
namespace qvr::climbrope::observation
{
struct Replica
{
    za::Vector<glm::vec3> p;
    float                 thickness{1.5f};
    bool                  chain{false};
    bool                  modelled{false}; // (sysprefs2) drawn by another entity's model: not drawn here
    int       builtFrame{-1}; // (idlecost) host_framecount its rings were last built for (in the first view it is in)
    glm::vec3 face[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    za::Vector<glm::vec3> builtCarried;
    za::Vector<glm::vec3> builtSmooth;     // (ropecut) its drawn curve then (fistCurve's), for vr_rope_touch_test
    double                builtTime{-1.0}; // the client time it was built at
};
// (idlecost) The client's ropes this frame: built (their rings made and uploaded) and drawn (views x ropes), culled
// (views x ropes out of view or too far); vr_rope_idle_test reads them.
struct DrawStats
{
    int    frame{-1};
    int    built{0}, drawn{0}, culled{0};
    double ms{0.0}; // drawOpaque's time, every view's (the GPU's own: the profiler's "climbable ropes draw")
};
struct RopeWrap
{
    float thumb{1e9f}, fingers{1e9f}, meet{-1e9f}, tipOff{0.f}, along{1e9f}, thick{0.f};
    float sunk{-1e9f}; // (ropes14) the thumb's joints' deepest under its surface (units; below 0: all outside it)
};
constexpr const char* wallTestName = "vr_rope_wall_test";

struct Links
{
    // (chainlinkanchor) Drawn chain link consistency over the undisturbed vs swinging/colliding Beat 1 chain.
    za::Vector<float> linkSeed0, linkRust0, linkGrime0;
    float             linkPitch{0.f};
    int               linkFrames{0}, linkIdFlips{0};
    float             linkTopDriftMost{0.f};
    testkit::Tally    tally;
};
struct Slam
{
    // (chainbunch3) As the client draws it while watched: its links' middles one to the next over their pitch (a chain),
    // and each piece's drawn material (the links' or braid's rest coordinate, braidNodes) over its drawn length.
    float drawnLinkLo{1e9f}, drawnLinkHi{0.f}, drawnShareLo{1e9f}, drawnShareHi{0.f};
    int   drawnFrames{0};
};
struct DrawnGrip
{
    float     curl[5][3]{};
    glm::quat thumb{1.f, 0.f, 0.f, 0.f};
    bool      held{false};
    glm::vec3 heldAt{0.f}, heldUp{0.f};
};


float carryAngle();
// Synchronous diagnostics only. References require every probe at registration.
struct RopeView
{
    const Replica* (&replica)(int num);
    int (&batchCount)(int num);
    int (&replicaCount)();
    void (&printReplicas)();
    void (&appendShown)(za::Vector<glm::vec3>&);
    float (&palmGap)(const glm::vec3&);
    const DrawStats& (&frameStats)();
    void (&wallTestSampleLinks)(Links&, int, bool);
    void (&wallTestChainLinks)(Links&);
    bool (&slamSampleDrawn)(Slam&, int);
    float (&touchTestBraid)(int num);
    int (&monkeyHands)(float&, float&, float&);
    bool (&holstersOnHips)(float&, float&);
    int (&ropeArms)(float&, float&, float* elbowSide);
    float (&handsSink)(int&, const char*&, float&);
    int (&ropeWraps)(RopeWrap&);
    float (&pulled)(int hand);
    bool (&channel)(int, glm::vec3&, glm::vec3&);
    bool (&grip)(int, DrawnGrip&);
    bool (&signedOn)();
    int (&testSeat)();
    glm::vec3 (&bodyOrigin)();
    float (&yaw)();
    double (&viewTime)();
    int (&climbBits)();
    glm::vec3 (&eye)();
    glm::vec3 (&angles)();
    void (&steer)(float pitch, float yaw);
    void (&steerYaw)(float);
    void (&levelRoll)();
    float (&armWristGap)(int hand);
    bool (&away)();
    bool (&carriedLine)(int hand, glm::vec3& at, glm::vec3& up, float& thickness);
    float (&clientRopeDistance)(const glm::vec3& p);
    float (&drawnAlong)(int hand);
    bool (&drawnBack)(int hand, glm::vec3& back, glm::vec3* front);
    bool (&drawnPalm)(int hand, glm::vec3& palm);
    float (&drawnShare)(int hand);
    bool (&forearmFrame)(int hand, float along, avatar::ForearmFrame& out);
    bool (&gripLine)(int hand, glm::vec3& at, glm::vec3& up, float& thickness, float& weight);
    bool (&mantleTestRunning)();
    float (&orbitYaw)();
    float (&ropeHandPitch)(int hand);
    bool (&ropeLine)(int hand, glm::vec3& at, glm::vec3& up, float& thickness, float& weight);
    void (&shake)(int hand, glm::vec3& pos, glm::vec3& angles);
    bool (&shoulder)(int side, avatar::Shoulder& out);
    bool (&skeleton)(avatar::Skeleton& out);
};
const RopeView* localRopes();
} // namespace qvr::climbrope::observation
