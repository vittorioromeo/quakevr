#pragma once
#include "vr_avatar_calibration.hpp"
#include <glm/fwd.hpp>
namespace qvr
{
struct VrDrawnHand;
namespace heldpose
{
struct Placement;
}
namespace ragdoll
{
struct Rig;
}
} // namespace qvr

namespace qvr::mpavatar
{
struct Standing;
}
namespace qvr::mpavatar::calibration
{
// "vr_avatarcal <version> <the fields>": another version's is ignored (5: holstersync; 6: mpsync's voice)
constexpr int calCommandVersion = 7;
constexpr int calHeight = 0, calArm = 2, calScale = 3, calBody = 12, calBuild = 13, calBracers = 14, calPauldrons = 15,
              calUpper = 16, calTweakUpper = 18, calShoulders = 20, calRise = 23, calSwing = 24, calSitting = 29,
              calFlatHeight = 30, calPauldronStyle = 31, calPauldronSize = 32, calPauldronFollow = 33,
              calPauldronOffset = 34;

struct Field
{
    const char* name;
    float       scale;
    int         lo, hi;
};
extern const Field calFields[numCalFields];
#if defined(QVR_SERVER_TU)
[[nodiscard]] bool contactBody(int slot, int& build, float& scale);
#endif
[[nodiscard]] float bodyScale(const Calibration* c, bool flat);
int                 clampValue(int, int);
bool                publishLocal(int slot, const heldpose::Placement& pose);
constexpr int       defaultBodyBuild = 1;
void                accept(int slot, const Calibration& value, bool flat, float relayInterval, Standing stance);
void                print(const char*, int, const Calibration&);
void                printVec(const char*, const glm::vec3&);
void                printCurls(const char*, const VrDrawnHand&);
void                printHosted();
void                printSlots();
void                avatarcal_f();
bool                isDollRig(const ragdoll::Rig* rig);
const ragdoll::Rig* fitRig(const ragdoll::Rig*, const Calibration*, float, int);
} // namespace qvr::mpavatar::calibration
