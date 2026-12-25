#pragma once
#include "vr_hand_part.hpp"
#include "vr_held.hpp"
namespace qvr::carry2h
{
struct Frame;
struct Hold;
} // namespace qvr::carry2h
namespace qvr::grip
{
struct Place;
struct HandFrame;
} // namespace qvr::grip
namespace qvr::gripfit
{
struct DrawnOverlap;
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
using SkewerVisit = bool (*)(const SkewerDrawn&, const qmodel_t*);
struct Queries
{
    bool (&inHand)(int seat, int ent, int hand, const qmodel_t* model, glm::vec3& pos, glm::mat3& rot);
    bool (&reposition)(int ent, grip::Place&);
    bool (&slack)(int ent, glm::vec3& pos, glm::quat& turn);
    bool (&both)(int ent, carry2h::Hold&);
    void (&constrain)(int seat, int ent, carry2h::Frame& to, const carry2h::Frame* from);
    void (&visitSkewers)(int seat, int entity, int count, SkewerVisit);
    // Local diagnostics use the physical contacts, never a delayed render transform.
    bool (&physical)(int seat, int ent, int hand, bool brush, Physical&);
    bool (&contact)(int ent, const za::Vector<glm::vec4>& spheres, float limit, FistContact&);
    bool (&handle)(int ent, glm::vec3& a, glm::vec3& b);
    const CarryProbe& (&carryProbe)(int hand);
    bool (&takeFrame)(int ent, grip::HandFrame&);
    bool (&overlap)(int                               ent,
                    const za::Vector<glm::vec4>&      points,
                    const za::Vector<view::HandPart>& parts,
                    gripfit::DrawnOverlap&);
};
// QVR_SVC_HELDPLACE (MP B27): [byte hands: 1 off, 2 main] then each one's [short entity][short3 place * 64: forward,
// left, up][short3 its forward * 32767][short3 its left * 32767], in the server's hand. Integers: nothing a corrupt or
// hostile one can make infinite.
inline constexpr float placeScale = 64.f;
inline constexpr float axisScale  = 32767.f;
} // namespace qvr::held
