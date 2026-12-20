#pragma once
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include <glm/vec3.hpp>
struct qmodel_s;
namespace qvr::carvesupport
{
inline constexpr int mostPoints = 4;
struct Item
{
    glm::vec3 origin{0.f};
    bool      wall{false};
    glm::vec3 into{0.f}; // the way into its support
    glm::vec3 points[mostPoints]{};
    int       pointCount{0};
    glm::vec3 lo{0.f}, hi{0.f}; // the points' bounds
    bool      gone{false};
    bool      served{false}; // the server's game told it is gone
    bool      puff{false};   // it went in play (not a load's or a replica's boxes set at once): seat 0's smoke and hiss
    int       soundVolume{-1}; // its ambient sound's volume while silenced (-1: not silenced)
};

// The server consumes each transition once, even when a client refreshed first.
struct Changes
{
    za::Vector<Item> items;
    int              burning{-1};
};
#ifndef QVR_CLIENT_TU
Changes* takeChanges();
void     report(int spots);
#endif
void applyToSeats(const qmodel_s* world, za::U32 grid, za::U32 serial, za::Vector<Item>& items);
enum class StaticFlame
{
    Missing,
    Shown,
    Hidden
};
StaticFlame staticAt(const glm::vec3& at);
int         soundsAt(const glm::vec3& at);
bool        lightOutAt(const glm::vec3& at);
} // namespace qvr::carvesupport
