// vr_gorestrands.hpp -- strings of gore (vr_gore_strands): a gib or a head pulled or falling off a wall or a ceiling it
// stuck to, or lifted out of a wet pool of blood, draws out a few sticky strands from where it lay. They sag, thin as
// they stretch, snap one by one, and their ends spring back and drip. Client side, from what it sees of the gibs
// (VR_GibTrail), so for gibs in anyone's hand. Fixed storage: at most 40 strands.

#pragma once

#include <glm/vec3.hpp>

typedef struct entity_s entity_t;

namespace qvr
{
class SeatCtx;
}

namespace qvr::gorestrands
{

// VR_GibTrail: gib `ent` (`e`) has come to rest at `at`: what it touches is remembered.
void rested(int ent, const entity_t& e, const glm::vec3& at);

// VR_GibTrail, each frame it is drawn, at `at`: pulled off what it rested on, its strands start.
void moved(int ent, const entity_t& e, const glm::vec3& at);

// Each seat's pass, the entities posed (vr_view.cpp): the strands moved and snapped in the frame's first (`runs`), drawn.
void frame(const SeatCtx& ctx, bool runs);

} // namespace qvr::gorestrands
