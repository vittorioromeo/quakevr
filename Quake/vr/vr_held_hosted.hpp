#pragma once
#include "vr_held.hpp"
namespace qvr::carry2h
{
struct Frame;
}
namespace qvr::held
{
struct SkewerDrawn
{
    int       ent{0};
    int       hand{0};
    glm::vec3 pos{0.f}; // its origin in the server's hand's frame
    glm::mat3 rot{1.f}; // its axes there
};

constexpr int skewerDrawnMost = 16;
struct CarryProbe
{
    double                time{-1.0};
    glm::vec3             corners[8]{};
    glm::vec3             at{0.f}, nearest{0.f};
    float                 distance{0.f}, reach{0.f};
    za::Vector<glm::vec4> fist;         // the fist tested (world), if it was
    int                   touching{-1}; // its sphere that touches
};

struct Physical
{
    glm::vec3 origin{}, handPos{}, handAngles{}, offset{};
    glm::mat3 rot{1.f};
    float     speed{}, height{};
    bool      hasOffset{};
};
bool physical(int seat, int ent, int hand, bool brush, Physical& state);
bool contact(int ent, const za::Vector<glm::vec4>& spheres, float limit, FistContact& out);
bool handle(int ent, glm::vec3& a, glm::vec3& b);
bool available(int ent);
bool serverInHand(int seat, int ent, int h, const qmodel_t* model, glm::vec3& pos, glm::mat3& rot);
void localBodyFrame(int seat, int num, carry2h::Frame& to);
using SkewerVisit = bool (*)(const SkewerDrawn&, const qmodel_t*);
void              visitSkewers(int seat, int entity, int count, SkewerVisit visit);
const CarryProbe& carryProbe(int hand);
// QVR_SVC_HELDPLACE (MP B27): [byte hands: 1 off, 2 main] then each one's [short entity][short3 place * 64: forward,
// left, up][short3 its forward * 32767][short3 its left * 32767], in the server's hand. Integers: nothing a corrupt or
// hostile one can make infinite.
inline constexpr float placeScale = 64.f;
inline constexpr float axisScale  = 32767.f;
} // namespace qvr::held
