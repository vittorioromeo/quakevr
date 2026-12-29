// Both paths describe the same hand. A local view can also supply exact world-space placement.
#pragma once
#include "vr_heldpose.hpp"
namespace qvr::heldpose
{
// A reliable first sample contains all groups. Subsequent samples replace
// complete groups of six values, in encode order, atomically per hand.
constexpr int commandVersion = 4; // (2: flagMag, B6b; 3: the carried grip, the leaving flip and slot, B11c)
constexpr int valueCount     = 66;
constexpr int groupSize      = 6;
constexpr int allGroups      = (1 << (valueCount / groupSize)) - 1;
static_assert(valueCount % groupSize == 0);
constexpr int groupBit(int field)
{
    return 1 << (field / groupSize);
}
constexpr int outOfEntityField = 58;
// An ent number can exceed the hand coordinate limit even on small maps.
// Positive range checks also reject NaN and infinity before decoding to integers.
[[nodiscard]] constexpr bool validField(int index, float value, int maxEdicts)
{
    if (index == outOfEntityField)
        return value >= 0.f && value < static_cast<float>(maxEdicts);
    return value >= -256.f && value <= 256.f;
}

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
bool acceptLocal(int slot, const Placement& pose);
void printServer();
void serverCommands();
void printGround(const Spot& spot, int nearest, int choice, float cosine, const glm::vec3& hand, const glm::vec3& rot);
void printHand(const char* prefix, int ent, int hand, const Hand& h, const glm::vec3* spots);
void encode(const Hand& h, float v[valueCount]);
[[nodiscard]] Hand decode(const float v[valueCount]);
} // namespace qvr::heldpose
