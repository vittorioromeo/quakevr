// vr_growthbodies.hpp -- the bodies that push growth aside, one list for the hanging moss (vr_amb_moss.cpp) and the
// trees' boughs (vr_treeboughs.cpp): you, the other players, the monsters and things seen, the physics props and the
// ragdolls' limbs. Your hands and what they hold are grass::grasshands::visitPoints'.
#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "The bodies seen belong to the client"
#endif

#include "Zancle/Vocabulary/FunctionRef.hpp"

#include <glm/vec3.hpp>

namespace qvr
{
class SeatCtx;
}

namespace qvr::growth
{

inline constexpr float PLAYER_RADIUS = 16.f; // a player's (the monsters' are in the same measure: their models' half width)

struct Body
{
    glm::vec3 foot{0.f}; // its lowest point
    float     top{0.f};  // the world z of its highest
    float     radius{0.f};
    glm::vec3 velocity{0.f};
    bool      prop{false}; // a physics body (its own measured radius)
};

// Every body in this view (the physics ones within `reach` of the eye).
void visitBodies(const SeatCtx& ctx, float reach, za::FunctionRef<void(const Body&)> fn);

// The same for a simulation all local seats share (the trees' boughs, stepped once a frame in `ctx`'s view): every
// local seat's view on ctx's map, ctx's first, each body told once (an entity by its number, the first view that
// has it; a physics body by the first eye within `reach`). One seat in play: visitBodies.
struct SeatsVisit
{
    int views{0};  // the views visited
    int shared{0}; // bodies passed over as told already (an earlier view had them)
};
SeatsVisit visitSeatsBodies(const SeatCtx& ctx, float reach, za::FunctionRef<void(const Body&)> fn);

} // namespace qvr::growth
