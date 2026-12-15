// Both paths describe the same hand. A local view can also supply exact world-space placement.
#pragma once
#include "vr_heldpose.hpp"
namespace qvr::heldpose
{
// "vr_heldpose <version> <hand> <valueCount values>" (encode's order); another version's or count's is ignored.
constexpr int commandVersion = 3; // (2: flagMag, B6b; 3: the carried grip, the leaving flip and slot, B11c)
constexpr int valueCount     = 66;
// One hand's ground spot (B3f): the weapon entity it is near a hotspot of (0 none) and that hotspot.
struct Spot
{
    int entity{0};
    int index{-1};
};

struct Placement
{
    Hand     hands[2];
    bool     has[2]{};
    Spot     ground[2];
    int      presses{};
    Holsters holsters;
};
void acceptLocal(int slot, const Placement& pose);
void printServer();
void serverCommands();
void printGround(const Spot& spot, int nearest, int choice, float cosine, const glm::vec3& hand, const glm::vec3& rot);
void printHand(const char* prefix, int ent, int hand, const Hand& h, const glm::vec3* spots);
void encode(const Hand& h, float v[valueCount]);
[[nodiscard]] Hand decode(const float v[valueCount]);
} // namespace qvr::heldpose
