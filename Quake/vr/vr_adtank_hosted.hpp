#pragma once
#include <glm/vec3.hpp>
#include "vr_adguns.hpp"
namespace qvr
{
class SeatCtx;
}

namespace qvr::adtank
{
constexpr float worldReach = 1500.f; // units: a pair farther from the eyes has no hose
constexpr int   stubMax    = 8;
// The armed monsters' back tanks (QC vr_adtankworn.qc; a listen server's), found each frame (relinkWorn): the tank, its
// gun as held, its wearer (edict numbers).
struct Worn
{
    int tank{0}, gun{0}, wearer{0};
};
constexpr int             wornMax = 16;
[[nodiscard]] inline bool fuelled(int variant)
{
    return variant == adguns::Pyro || variant == adguns::Fumigator;
}

struct Link
{
    int   tank{}, gun{}, wearer{};
    float length{}; // positive for a fuel hose, negative for a flail chain
};
void clearLinks(const SeatCtx& ctx); // its client's state cleared: no hoses
void receiveLink(const Link& link, bool present);
struct Attachment
{
    Worn      ids;
    glm::vec3 offset, angles;
    float     wearerYaw;
};
int crossLocalHose(int seatIndex, int tank, int gun, const glm::vec3& p0, const glm::vec3& p1, float radius, glm::vec3& at, float& share);
int  wornAttachments(int limit, Attachment (&out)[wornMax]);
int  nearestStubs(const glm::vec3& eye, int limit, int (&nums)[stubMax]);
bool hoseCutEdict(int num);
void serverCounts(int& tanks, int& guns, int& paired, int& orphans, int& bare);
} // namespace qvr::adtank
