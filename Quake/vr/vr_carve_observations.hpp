// Render observations for the carve tests. No client state crosses the boundary.
#pragma once
#include <glm/vec3.hpp>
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
Shadows shadows();
bool    received(int entity);
// Borrowed for immediate visibility checks, invalidated by the next PVS query.
const unsigned char* craterVis(const glm::vec3& eye);
void                 printView();
bool                 playerFits(const glm::vec3& p);
int                  drawn(int num); // -1 when the client has no such model
unsigned             dropped(Kind kind);
void near(Kind kind, const glm::vec3& origin, float radius, int& all, int& shown, glm::vec3* first = nullptr);
} // namespace qvr::carveobs
