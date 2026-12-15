// Live monster observations and pose adjustments belong to the server.
#include "vr_meleetell.hpp"
#include "common.h"
#include "server.h"
#include "vr_agarms.hpp"
#include "vr_hitmodel.hpp"
#include "vr_shared_world.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::meleetell
{
namespace
{
// The studio's: its subject's noted fit (watch, note).
struct Noted
{
    int       ent{0}; // the watched humanoid's edict number (0: none)
    glm::vec3 scale{1.f}, shift{0.f};
    float     dz{0.f};
    glm::vec3 hand{0.f};
    int       wc{0};
    bool      has{false};
};
seat::SharedWorld<Noted, seat::Replication::Authoritative> observation{"melee pose observation"};
} // namespace
void note(const edict_t* g, int wc, const glm::vec3& fitScale, const glm::vec3& fitShift, float dz, const glm::vec3& hand)
{
    auto& watched = observation.get();
    if (watched.ent > 0 && g && sv.active && NUM_FOR_EDICT(const_cast<edict_t*>(g)) == watched.ent)
    {
        watched = Noted{watched.ent, fitScale, fitShift, dz, hand, wc, true};
    }
}

void watch(int edictNum)
{
    auto& watched = observation.get();
    if (edictNum != watched.ent)
    {
        watched     = Noted{};
        watched.ent = edictNum;
    }
}

bool noted(int edictNum, int& wc, glm::vec3& fitScale, glm::vec3& fitShift, float& dz, glm::vec3& hand)
{
    auto& watched = observation.get();
    if (edictNum != watched.ent || !watched.has)
    {
        return false;
    }
    fitScale = watched.scale;
    fitShift = watched.shift;
    dz       = watched.dz;
    hand     = watched.hand;
    wc       = watched.wc;
    return true;
}

glm::vec3 drawnLag(edict_t* g)
{
    glm::vec3 origin{0.f}, angles{0.f};
    return !(agarms::oldWays() & 16) && hitmodel::drawnPlace(g, origin, angles)
               ? origin - glm::vec3{g->v.origin[0], g->v.origin[1], g->v.origin[2]}
               : glm::vec3{0.f};
}

glm::vec3 turnShift(edict_t* g, const glm::vec3& handL)
{
    glm::vec3 origin{0.f}, angles{0.f};
    if ((agarms::oldWays() & 16) || !hitmodel::drawnPlace(g, origin, angles))
    {
        return glm::vec3{0.f};
    }
    constexpr float rad = 3.14159265f / 180.f;
    const float     ys  = g->v.angles[1] * rad;
    const float     cs = za::cos(ys), sn = za::sin(ys);
    const glm::vec3 lagW = origin - glm::vec3{g->v.origin[0], g->v.origin[1], g->v.origin[2]};
    const glm::vec3 q    = handL - glm::vec3{lagW.x * cs + lagW.y * sn, lagW.y * cs - lagW.x * sn, lagW.z};
    float           dy   = angles.y - g->v.angles[1];
    dy                   = dy - 360.f * za::floor((dy + 180.f) / 360.f);
    const float cd = za::cos(dy * rad), sd = za::sin(dy * rad);
    // (the anchor on the drawn body: q turned back by the yaw's lag)
    return handL - glm::vec3{q.x * cd + q.y * sd, q.y * cd - q.x * sd, q.z};
}

} // namespace qvr::meleetell
