// Listen-server avatar observations and test fixtures. No edict escapes the server.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::ledges
{
class Map;
}
namespace qvr::avatarhost
{
bool               sliding(int entity);
const ledges::Map* ledgeMap(int seat);
int                clearField();
void               place(int seat, const glm::vec3& origin);
int                faceObserver(int seat, int other, float yaw);
} // namespace qvr::avatarhost
