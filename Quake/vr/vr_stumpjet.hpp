// vr_stumpjet.hpp -- the thick jet of blood out of a neck's or a limb's stump, spurting with the dying heart
// (QC VR_Decap_FountainThink sends each stump's strength 20 times a second: vr_stumppulse.h). A chain of points thrown
// from the cut as its ragdoll is drawn, drawn as soft ribbons (vr_lines.cpp) that part into strands as they fly, each
// piece marking the floor or the wall where and when it lands (vr_bloodflow.cpp's pools and runs). Off with the blood
// streams (vr_gore_streams 0) or no gore: the spray of particles alone, as before. Fixed storage.
// A cut-off limb's (or head's) cut end pours the same way, less and weaker, wherever the limb is: in a hand, flying,
// lying (QC VR_Limb_EndFountainThink sends its strength, vr_limbs_end_stream_time s long).

#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class WorldStep;
}

namespace qvr::stumpjet
{

// gore::EventStump: entity `ent`'s ragdoll, cut at joint `bone` (-1 the neck), pours at `strength` (0..1) now.
void word(int ent, int bone, float strength);

// gore::EventLimbEnd: the limb that is entity `ent`, cut at `end` (its model's space), pours at `strength` (0..1) now.
void limbWord(int ent, const glm::vec3& end, float strength);

// vr_limb_streams: each limb pouring, where its blood starts and which way it goes against the limb as drawn; the cost.
void info_f();

// A drawn frame, the ragdolls posed (vr_view.cpp): the jets moved and landed; then drawn into each seat's scene.
void step(const WorldStep& now);
void draw();

} // namespace qvr::stumpjet
