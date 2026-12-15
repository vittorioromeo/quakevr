#pragma once
#include <glm/vec3.hpp>
namespace qvr::walljump
{
constexpr int dustEntShift  = 6; // WallDust's count: the motes in the low 6 bits, the kicker's entity over them
constexpr int dustMotesMask = (1 << dustEntShift) - 1;

struct Effects
{
    int       clientKicks{0}; // QVR_SVC_WALLKICK read by the client
    int       dusts{0};       // puffs made (the client's)
    glm::vec3 dustAt{0.f};    // the last one's origin
    glm::vec3 dustFoot{0.f};  // ... the drawn foot's planted point (dustFromFoot)
    bool      dustFromFoot{false};
    glm::vec3 dustN{0.f};     // ... the wall's facing
    float     dustWall{-1.f}; // ... its distance to the wall's face (a trace's; -1: none found)
};

struct TestView
{
    int            seat;
    bool           signedOn;
    double         elapsed;
    const Effects& effects;
};
float legProgress();
bool  footGap(const glm::vec3& hip, const glm::vec3& normal, const glm::vec3& target, float& gap);
bool  drawnHeight(int entity, float& z);
void  hostedTests(const TestView&);
int   commandSeat();
} // namespace qvr::walljump
