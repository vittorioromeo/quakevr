// vr_stumpjet.hpp -- the thick jet of blood out of a neck's or a limb's stump, spurting with the dying heart
// (QC VR_Decap_FountainThink sends each stump's strength 20 times a second: vr_stumppulse.h). A chain of points thrown
// from the cut as its ragdoll is drawn, drawn as soft ribbons (vr_lines.cpp) that part into strands as they fly, each
// piece marking the floor or the wall where and when it lands (vr_bloodflow.cpp's pools and runs). Off with the blood
// streams (vr_gore_streams 0) or no gore: the spray of particles alone, as before. Fixed storage.

#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class SeatCtx;
}

namespace qvr::stumpjet
{

// gore::EventStump: entity `ent`'s ragdoll, cut at joint `bone` (-1 the neck), pours at `strength` (0..1) now.
void word(int ent, int bone, float strength);

// Each seat's pass, the ragdolls posed (vr_view.cpp): the jets moved and landed in the frame's first (`runs`), drawn.
void frame(const SeatCtx& ctx, bool runs);

} // namespace qvr::stumpjet
