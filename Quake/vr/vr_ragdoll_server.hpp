#pragma once

#include "vr_ragdoll.hpp"

namespace qvr::ragdoll::server
{
// A listen client consumes the same pose immediately, before the next simulation step.
// Only the view uses local hand masks. Remote recipients get their own hands in the snapshot.
struct View
{
    void (*pose)(int num, const NetPose& step, int localHands);
    void (*still)(int num, const NetPose& step, double time);
    void (*remove)(int num);
    void (*clear)();
};
void        attach(const View& view);
const View* listenView();
#ifdef QVR_SERVER_TU
// The server's ragdolls as the client draws them (a listen server's: vr_box3d.cpp publishes after each step). Each
// bone's body in the world: p_world = rot * (scale * p_rest) + pos (units); the bones from `bodies` on have none
// (hidden). `time`: the server time of the message that follows the step (the client draws it between the last two
// steps at its cl.time, as it lerps the props: vr_ragdoll_smooth). `heldBy`: each local seat's hands holding a limb
// (per seat, bit 0 the off hand, 1 the main): their places now are kept, the drawn ragdoll follows them between steps
// (vr_ragdoll_held_local). `cut`: the bones cut off (bits: its head, archive/ROUND21.md "Decapitation"), their vertices
// drawn at the neck. `bleeds`: its limbs flung fast leave blood trails (vr_ragdoll_blood): a corpse's, or a live one's
// that has bled (box3d::limbsBleed; a shove alone draws no blood).
void publish(int              num,
             const Rig*       rig,
             int              bodies,
             const glm::quat* rot,
             const glm::vec3* pos,
             float            scale,
             double           time,
             int              heldBy,
             za::U32          cut,
             bool             bleeds,
             bool             looseCorpse);
// The same pose as its last publish at a later step's `time` (box3d: a ragdoll asleep, unchanged): drawn still, and its
// next real publish lerps from it as from any step before (no snap when it wakes). False: nothing to carry on (publish).
[[nodiscard]] bool republish(int num, const Rig* rig, double time);
void               unpublish(int num);
[[nodiscard]] bool published(int num); // edict `num` has a ragdoll published (drawn with it, not its animation)
void               unpublishAll();

// Physics, local rendering and diagnostics always see the current step. Only
// remote snapshots can reuse a previous pose for an unheld corpse.
[[nodiscard]] bool serverPose(int num, NetPose& out);
[[nodiscard]] bool snapshotPose(int num, NetPose& out);
[[nodiscard]] bool testSnapshotRest();
[[nodiscard]] bool skinnedVertices(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals = nullptr);
#endif
} // namespace qvr::ragdoll::server
