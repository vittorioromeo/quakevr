#pragma once
#include "vr_agpose.hpp"
namespace qvr::agpose
{
// Only the optional export annotations need values from loaded game code.
using GlobalVector = bool (*)(const char*, glm::vec3&);
void formatDump(za::String& out, GlobalVector readVector);
void dumpCommand(GlobalVector readVector);
void registerPoseData();
} // namespace qvr::agpose
