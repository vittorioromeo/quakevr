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
Info info(int num);
struct Debris
{
    int       entity;
    glm::vec3 origin;
};
inline constexpr int maxDebrisSeen = 96;
int                  debris(int& cursor, Debris (&out)[maxDebrisSeen]);
bool                 debrisAt(int num, glm::vec3& origin);
int                  missile(int seat);
int                  botEnt();
void                 armDecap(int num);
int                  spawnGrunt(float ahead, float side);
bool                 gibbed(int num);
bool                 alive(int num);
void                 knockdown(int num);
bool                 armLimb(int num);
void                 fireFrom(bool rocket);
int                  serverMask(int num);
} // namespace qvr::seatsync
