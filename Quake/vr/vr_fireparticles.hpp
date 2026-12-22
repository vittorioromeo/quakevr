// Additional rising tongues of fire over the game's low-poly flame models.
#pragma once
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
namespace qvr
{
class WorldStep;
}

namespace qvr::fireparticles
{
void frame(const WorldStep& step);
// `lean`: the wind's on its flame (vr_flamewobble.hpp), which its tongues rise along.
void emitTorch(int entity, const glm::vec3& at, float scale, const glm::vec2& lean);
void clear();
void registerCommands();
} // namespace qvr::fireparticles
