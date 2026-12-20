#pragma once
#include <glm/vec3.hpp>
struct qmodel_s;
namespace qvr::testkit
{
struct Tally;
}
namespace qvr::audio
{
// The interactive audio test owns its simulation. Only the server can carve or trace the wall.
struct TestWall
{
    glm::vec3 at{0.f};     // on its near surface
    glm::vec3 normal{0.f}; // out of it, towards the player
    glm::vec3 side{0.f};   // the intact spot: at + side
    float     thick{0.f};
};

using CarveBlast = bool (*)(const glm::vec3&, double);
using CarveTrace = bool (*)(const glm::vec3&, const glm::vec3&);
using CarveProbe = void (*)(testkit::Tally&, qmodel_s*, const TestWall&, CarveBlast, CarveTrace);
void       runCarveProbe(testkit::Tally&, qmodel_s*, const TestWall&, CarveBlast, CarveTrace);
CarveProbe carveProbe();
} // namespace qvr::audio
