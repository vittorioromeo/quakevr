// Server fixtures for the two local players in vr_seat_sync_test.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::seatsync
{
struct Info
{
    char  name[64]{"(free)"}, model[128]{"(free)"};
    float health{}, type{-1.f}, mask{-1.f};
};
struct Debris
{
    int       entity;
    glm::vec3 origin;
};
inline constexpr int maxDebrisSeen = 96;
// Only diagnostic and test drivers need these synchronous local host operations.
struct Fixture
{
    bool (&alive)(int num);
    void (&armDecap)(int num);
    bool (&armLimb)(int num);
    int (&botEnt)();
    int (&debris)(int& cursor, Debris (&out)[maxDebrisSeen]);
    bool (&debrisAt)(int num, glm::vec3& origin);
    void (&fireFrom)(bool rocket);
    bool (&gibbed)(int num);
    Info (&info)(int num);
    void (&knockdown)(int num);
    int (&missile)(int seat);
    int (&serverMask)(int num);
    int (&spawnGrunt)(float ahead, float side);
};
#ifdef QVR_SERVER_TU
extern const Fixture serverFixture;
#endif
} // namespace qvr::seatsync
