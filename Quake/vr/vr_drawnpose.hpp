#pragma once
// vr_drawnpose.hpp -- where an entity's body is drawn now: the one query the game asks for a bone of a body drawn on a
// rig (archive/ROUND23.md, "Drawn pose: worn backpacks and disarm volumes"). The game used to read the animation frame
// (the .mdl's vertex pose, hitmodel's) or the entity's origin and angles, while the body is drawn otherwise: a live
// grunt on the authored rig with the Rig Studio's takes (bending to take a weapon), its arms' IK and its hit reactions;
// a ragdoll (an active one too) by its parts. Its users: the worn backpack (agarmor::packWhere), the held weapons of an
// armed humanoid (hitreact::drawnWeapon: the disarm volumes and a ragdoll's weapon, QC VR_AG_RagProp), an armed
// humanoid's body as drawn (armedMesh: the precise hits, vr_hitmodel.cpp).

#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "vr_rigpose.hpp"
#include "Zancle/Container/Vector.hpp"

struct edict_s;

namespace qvr::drawnpose
{

// Where the bone came from.
enum class Source : int
{
    None    = 0, // not drawn lately (a dedicated server, out of view, no rig): the caller's own (the frame's)
    Ragdoll = 1, // its ragdoll's part as drawn (ragdoll::drawnPart: between the physics steps, moved with the hands)
    Live    = 2, // the authored rig's bones as drawn lately (rig2::drawnBone), placed as the client draws the entity
};

// Entity `ent`'s rig bone `bone` as drawn now: a rest point p (its model's rest space, units) is drawn in the world at
// out.pos + out.rot * (scale * p). The bone's index is its rig's (the authored rig's are its ragdoll's parts too).
// Main thread; a listen server's own view (the client's drawing of the last frame or this one).
[[nodiscard]] Source bone(int num, int bone, rigpose::Rigid& out, float& scale);
[[nodiscard]] Source bone(edict_s* ent, int bone, rigpose::Rigid& out, float& scale);

// Armed humanoid `ent` (hitreact::armsWanted: its arms posed on its weapons) alive on the authored rig as drawn lately: its
// .mdl's vertices (the .mdl's order) skinned with the bones it is drawn with (rig2::liveVertices), placed as bone() places
// them (world), and their normals turned likewise (`normals`: world, unit length). Not a ragdoll's (ragdoll::
// skinnedVertices). False: not drawn so lately (the caller's own: the frame's). The precise hits on its body (hitmodel:
// shots, blows and holds meet the body as drawn: aiming, guarding, swinging, staggered, not its animation frame).
// `build`: which making of the vertices these are (the same number: the same vertices and normals; 0: made for this call
// alone), for what callers keep made from them (hitmodel's triangle hierarchy).
[[nodiscard]] bool armedMesh(edict_s* ent, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build = nullptr);
// The same by its entity number (the client's own code, outside the server's VM: the blood streams).
[[nodiscard]] bool armedMesh(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build = nullptr);
// `count` of those vertices alone (a blood stream's three corners), placed in the world; false too if it has no such vertex.
[[nodiscard]] bool armedPoints(int num, const int* vertices, int count, glm::vec3* out);
// The same with its normals, not copied (hitmodel: a frame's traces ask for the same body hundreds of times,
// archive/PERF_1102.md): `pos` and `nor` (`count` of each) are good until the next armedMesh or armedMeshView call.
[[nodiscard]] bool armedMeshView(int num, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build);
[[nodiscard]] bool armedMeshView(edict_s* ent, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build);
// A box (world) sure to hold every vertex armedMeshView would give, with no vertex made (rig2::liveBox), and their
// `count`. False: none known (armedMeshView may still have the body). For a line that passes far from it.
[[nodiscard]] bool armedBox(int num, glm::vec3& lo, glm::vec3& hi, za::SizeT& count);
[[nodiscard]] bool armedBox(edict_s* ent, glm::vec3& lo, glm::vec3& hi, za::SizeT& count);

// What is drawn of an entity now, for the checks that hold the drawn body to account (vr_agbodypose_test.cpp): its own
// place (any entity: a worn tank, a pack), and an armed humanoid's or a ragdoll's head, chest and feet (world).
struct Seen
{
    glm::vec3 origin{0.f}, angles{0.f};                                    // the entity's (as drawn between its moves)
    bool      body{false};                                                 // its bones known: the rest too
    glm::vec3 headAt{0.f}, headFw{1.f, 0.f, 0.f}, headLeft{0.f, 1.f, 0.f}; // the head's middle, where it looks, its left
    rigpose::Rigid chest;                                                  // the chest bone (rest space to the world)
    char           frame[16]{};                                            // its animation frame's name
    bool           feet{false};
    glm::vec3      sole[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // under each foot's middle: right, left
    glm::vec3      hip[2]{glm::vec3{0.f}, glm::vec3{0.f}};  // its legs' joints: right, left,
    glm::vec3      knee[2]{glm::vec3{0.f}, glm::vec3{0.f}}, ankle[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float          legsOff{-1.f};    // how far its leg bones are off its frames' own (rig2::legsOff; -1: not known),
    int            from{-1}, to{-1}; // ... the frames it is drawn between
};
[[nodiscard]] bool seen(int num, Seen& out);

} // namespace qvr::drawnpose
