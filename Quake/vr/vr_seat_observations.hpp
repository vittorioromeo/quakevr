#pragma once
#include <glm/vec3.hpp>
struct qmodel_s;
namespace qvr::seatobs
{
struct Identity
{
    int  entity{};
    int  colors{};
    char name[32]{};
};
// Shared test operations where a client seat and a server slot are distinct.
bool signedOn(int seat);
int  seatLimit();
int  commandSeat();
void aim(int seat, float yaw, float pitch);
bool drawnPose(int seat, int entity, const qmodel_s* model, float (&origin)[3], float (&angles)[3]);
void requestJoin(int pad, bool desk);
bool playing();
bool slotActive(int slot);
bool sameWorld(const qmodel_s* world);
struct Mode
{
    float deathmatch, coop;
};
Mode mode();
struct Spawn
{
    float     health{-1.f}, dead{-1.f};
    glm::vec3 origin{};
    float     distance{};
};
Spawn spawn(int seat);
int   spawned(Spawn* out);
void  knock(int seat);
void  buzz(int seat);
void  hit(int seat, int attacker);
void  damageEntity(int num, int attacker, float amount);
void  setSpeed(int seat, float speed);
bool  boreBy(int seat);
void  protect(int seat);
void  place(int seat, glm::vec3 pos, bool stop);
void  setShoulder(int seat, float weapon, float flags, float* previous = nullptr);
int   moveType(int seat);
void  setNoclip(int seat, bool enabled);
void  walk(int seat);
bool  onRungs(int seat);
bool  teleport(int seat, glm::vec3& target);
void  setHealth(int seat, float h);
void  maintainHealth(int seat);
int   findGrunt();
void  gibGrunt(int grunt);
struct Player
{
    float    origin[3]{}, velocity[3]{}, mins[3]{}, maxs[3]{}, angles[3]{}, view_ofs[3]{}, v_angle[3]{}, ammo_rockets{};
    float    health{}, ammo_nails{}, ammo_shells{}, items{}, weapon{};
    bool     god{}, present{}, grounded{}, walking{}, action{};
    explicit operator bool() const
    {
        return present;
    }
};
Player               player(int seat);
int                  hostSlot();
inline constexpr int deskFields = 39;
bool                 deskMove(int seat, float (&out)[deskFields]);
bool                 toolsUse(int seat);
bool                 spawnPickup(const glm::vec3& at);
int                  clip(int seat);
float                movement(int seat);
float                forwardMove(int seat);
float                speed(int seat);
void                 setInventory(int seat, float health, float nails);
void                 placeBeside(int anchor, int visitor);
bool                 obituary(int from, int to);
bool                 enterExit(int seat);
void                 printGear();
Identity             identity(int seat);
bool                 localHands(int seat, int entity);
float                shells(int seat);
bool                 lamp(int seat, float& distance);
bool                 sendLookMessages();
} // namespace qvr::seatobs
