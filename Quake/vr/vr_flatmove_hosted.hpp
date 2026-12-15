#pragma once
#include "vr_slide.hpp"
namespace qvr::flatmove::probe
{
struct Player
{
    int          seat{};
    bool         valid{}, ground{}, crouched{}, held{}, prone{};
    glm::vec3    origin{}, velocity{}, mins{}, maxs{};
    float        forward{};
    float        waterlevel{}, stamina{}, part{};
    slide::Slide slide{};
    int          ladders{}, mantles{}, ropes{}, freeHands{}, ropeHands{}, refused{};
    bool         attached{};
    bool         climbing{}, mantling{}, onRope{};
    explicit     operator bool() const
    {
        return valid;
    }
};
Player sample(int seat);
float  floorAt(int seat, float x, float y, float from);
bool   spawnRope(glm::vec3 at);
void   steadyRope(glm::vec3 at);

void place(int seat, glm::vec3 at, bool remember = false, bool water = false);
void boost(int seat, float x);
struct Target
{
    glm::vec3 origin{};
    float     down{};
    bool      valid{};
};
int    find(const char* klass, float x, float y);
Target target(int num);
void   lean(int seat, glm::vec3 r, glm::vec3 f, float full, float headZ, bool& hit, bool& missStraight);
struct Sweep
{
    float fraction{}, z{}, normalZ{};
    bool  solid{}, mover{};
};
Sweep sweep(int seat, const float* from, const float* to, bool movers = false);
bool  grip(int seat, int hand, glm::vec3& at);
} // namespace qvr::flatmove::probe
