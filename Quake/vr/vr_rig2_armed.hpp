// vr_rig2_armed.hpp -- an armed humanoid drawn on its authored rig in three steps (vr_rig2_game.cpp): what other
// entities share is read and claimed first (armedBegin, main thread, in the entities' order), then its bones are laid
// from its own data alone (armedPose, on any thread, beside the others'), then drawn (armedDraw, main thread).
// hitreact.cpp's relinkArms runs the middle one on the job pool right after its arms' solve.

#pragma once

#include "render.h"
#include "vr_agarms.hpp"
#include "vr_aglegs.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"

namespace qvr::rig2
{

struct ArmedPose
{
    // armedBegin's
    const Rig*      a{nullptr}; // (null: not drawn on an authored rig)
    const entity_t* e{nullptr};
    int             num{0};
    bool            keyedArms{false}, kneels{false};
    float           stands{0.f};
    aglegs::Placed  kneel;
    // armedPose's
    bool           done{false};
    rigpose::Rigid F[maxBones];
    rigpose::Rigid corr[2];
    Stretches      stretches;
    PosedLegs      own;
    ArmLaid        arms[2];
};

// `keyedArms`: the Rig Studio's animation has its arms (vr_rigseq.cpp): the arm bones as posed, not the solve's.
// `stands`: how far its feet stay where they stand on the floor and step (agfeet::standing; 0: its legs are its
// frames'). False: none to draw.
bool armedBegin(ArmedPose& p, const entity_t* e, const ragdoll::Rig& rig, bool keyedArms, float stands);
// Its bones `posed` and kicked as its arms' solve has them (`placed`), its arms and legs laid on.
void armedPose(ArmedPose&            p,
               const ragdoll::Rig&   rig,
               const rigpose::Rigid* posed,
               const rigpose::Rigid* kick,
               const agarms::Placed& placed);
// ... published for this frame's drawing; its weapons in `placed` carried by its hands as drawn.
void armedDraw(ArmedPose& p, const ragdoll::Rig& rig, agarms::Placed& placed, int pose1, int pose2, float blend);

} // namespace qvr::rig2
