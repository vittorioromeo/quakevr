#pragma once
#include "vr_mpavatar.hpp"
namespace qvr::mpavatar::calibration
{
// "vr_avatarcal <version> <the fields>": another version's is ignored (5: holstersync; 6: mpsync's voice)
constexpr int calCommandVersion = 7;
constexpr int calHeight = 0, calArm = 2, calScale = 3, calBody = 12, calBuild = 13, calBracers = 14, calPauldrons = 15,
              calUpper = 16, calTweakUpper = 18, calShoulders = 20, calRise = 23, calSwing = 24, calSitting = 29,
              calFlatHeight = 30, calPauldronStyle = 31, calPauldronSize = 32, calPauldronFollow = 33,
              calPauldronOffset = 34;

int                 clampValue(int, int);
Calibration         localSettings();
bool                localSeated();
bool                localFlat();
int                 defaultBuild();
void                print(const char*, int, const Calibration&);
void                printVec(const char*, const glm::vec3&);
void                printCurls(const char*, const VrDrawnHand&);
void                printHosted();
void                printSlots();
void                avatarcal_f();
const ragdoll::Rig* fitRig(const ragdoll::Rig*, const Calibration*, float, int);
} // namespace qvr::mpavatar::calibration
