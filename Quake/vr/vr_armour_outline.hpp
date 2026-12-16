#pragma once

#include <glm/fwd.hpp>
struct edict_s;

namespace qvr
{
// The editor consumes each posed triangle synchronously. The host retains no view state.
using ArmourTriangle = void(const glm::vec3* vertices, float width, const glm::vec4& colour);
namespace agarmor::detail
{
struct StudioView;
void debugHosted(const StudioView&, bool all, ArmourTriangle* emit);
} // namespace agarmor::detail
namespace beastarmour
{
void outline(edict_s*, int pieces, bool sleeve, int part, ArmourTriangle* emit);
}
} // namespace qvr
