#pragma once
#include <glm/vec3.hpp>
#include "vr_adguns.hpp"
#include "vr_rigpose.hpp"
#include "edict.h"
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
    // Its place on its wearer's chest bone, in that bone's rest space (wornPlace's; chest -1: not known, by the above).
    int            chest{-1};
    rigpose::Rigid rest;
};
// A worn backpack (the game's vr_wornpack.cpp) or tank on its wearer's chest bone, as an Attachment's.
struct WornThing
{
    int            num{0}, wearer{0}, chest{-1};
    rigpose::Rigid rest;
};
constexpr int packMax = 64;
// Entity `num`'s place on its wearer's back as a remote server sent it; nullptr: not worn, or no place known.
void receiveWorn(int num, const WornThing* place);
// The server's: where the worn tank or pack `e` sits on its wearer's chest bone (a tank's as wornPlace last had it).
[[nodiscard]] bool wornRest(edict_t* e, WornThing& out);
// The place of the worn tank `t` on `m`'s back (the game, each frame): its model's back's middle in its standing pose,
// by the anchors `lo` and `hi` (two vertices each, their middles low and high on the back) and its kind's fit (Combat >
// Worn Backpacks), then carried by its chest bone as its body is drawn now, else as its frame poses it (as
// agarmor::packWhere). `packed`: it wears a pack of its own model on its back too (the enforcer's: its tank behind
// that). Remembered for the clients' drawing (wornAttachments). False: no rig for it.
[[nodiscard]] bool wornPlace(edict_t*         t,
                             edict_t*         m,
                             const glm::vec3& lo,
                             const glm::vec3& hi,
                             bool             packed,
                             glm::vec3&       origin,
                             glm::vec3&       angles);
int crossLocalHose(int seatIndex, int tank, int gun, const glm::vec3& p0, const glm::vec3& p1, float radius, glm::vec3& at, float& share);
int  wornAttachments(int limit, Attachment (&out)[wornMax]);
int  wornPacks(int limit, WornThing (&out)[packMax]);
int  nearestStubs(const glm::vec3& eye, int limit, int (&nums)[stubMax]);
bool hoseCutEdict(int num);
void serverCounts(int& tanks, int& guns, int& paired, int& orphans, int& bare);
} // namespace qvr::adtank
