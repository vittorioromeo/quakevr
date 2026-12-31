#pragma once

// vr_ragdoll_internal.hpp -- what vr_ragdoll.cpp (see vr_ragdoll.hpp) shares with its diagnostics, vr_ragdoll_diag.cpp.
// Internal: included by those two alone. What was the file's anonymous namespace and both use is namespace
// ragdoll::detail: its types and variables here (each variable one object: inline), its functions declared here
// and defined in the file that owns them.

#include "q_types.h"
#include "client_seat.h"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "client.h"
#include "gl_model.h"
#include "vr_modelmetadata.hpp"
#include "vr_ragdoll.hpp"
#include "vr_tracy.h"
#include "vr_api_render.h"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_diskcache.hpp"
#include "vr_hands.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"


using namespace qvr;

namespace qvr::ragdoll::detail
{

struct Published
{
    const Rig* rig{nullptr};
    int        entity{0}, trailFrame{-1};
    int        bodies{0}; // the bones from this on are hidden
    za::U32    cut{0};    // the bones cut off (its head: archive/ROUND21.md, "Decapitation"), drawn at the neck
    bool  bleeds{true};   // its limbs flung fast leave blood trails (publish's `bleeds`: not an unwounded live one's)
    float scale{1.f};
    bool  drawn{false}; // the client has drawn it (its first frame: compared with the animated mesh, vr_debug_ragdoll)
    // The part of an alias frame still to play when physics took over.
    struct
    {
        double    start{};
        int       from{}, to{};
        float     blend{}, duration{}, weight{};
        glm::quat turn{};
        glm::vec3 origin{};
    } animation;
    qmodel_t* skinned{nullptr}; // its skinned model as last found (skinnedOf: checked before each use, found again if stale)
    za::Array<glm::quat, maxBones> rot{};
    za::Array<glm::vec3, maxBones> pos{};
    // The step before (drawn between the two, as the client lerps a prop between the server's last two messages), and
    // the server times of the messages after each (prevTime == time: no step before, the latest drawn).
    za::Array<glm::quat, maxBones> prevRot{};
    za::Array<glm::vec3, maxBones> prevPos{};
    double                         time{0.0}, prevTime{0.0};
    bool still{false}; // republished (box3d: asleep): the step before is the same pose (copied once)
    bool net{false};   // a remote server's (publishNet): drawn at netDraw.clock, not cl.time
    // The local seats' hands on its limbs at each step (bit 0 the off hand, 1 the main; their places as the client
    // had them then: vr_ragdoll_held_local).
    int                                      heldBy{0}, prevHeldBy{0};
    za::Array<glm::vec3, 2 * MAX_SPLITSEATS> hand{}, prevHand{};
    int                                      drawnSeat{-1};
    int                                      heldMask(int seat) const
    {
        return (heldBy >> (seat * 2)) & 3;
    }
    // A cut-off limb's drawn mesh as the hands on it last had it made (pieceMesh): its parts' turns then, and its count.
    za::Array<glm::quat, maxBones> meshRot{};
    int                            meshRoot{-1}, meshSerial{0};
    // As drawn this frame (swapModels; drawnFrame: host_framecount).
    za::Array<glm::quat, maxBones> drawRot{};
    za::Array<glm::vec3, maxBones> drawPos{};
    int                            drawnFrame{-1};
    // A step came since (localPose): drawn again, from it. The server's thinks ask for this frame's pose before it steps
    // (a worn tank placed on its wearer's back): every second 144 Hz frame then showed the wearer's last one again.
    bool      stepped{false};
    float     drawBlend{1.f}; // between the steps (0 the one before .. 1 the latest)
    glm::vec3 drawLead{0.f};  // moved with the holding hands (units)
    // A tug's held arm drawn longer (drawnPose: box3d::RagdollHold::stretch), per local hand (QC's: 0 the off hand): the
    // factor used, the drawn held point's distance from the hold's target with it and without it (units; QC test 19).
    float tugK[2]{1.f, 1.f};
    float tugGap[2]{0.f, 0.f}, tugGap0[2]{0.f, 0.f};
    // questopt5-10: the skinning matrices last drawn (Swapped::skin) and their serial: a new one (poseSerials) whenever
    // they differ from the frame before's (the renderer keeps a posed box while it holds: r_alias.c R_AliasPosedBox)
    za::Array<float, maxBones * 12> lastSkin{};
    int                             lastBones{-1};
    za::U32                         poseSerial{0};
};

struct Swapped
{
    int                             num{0};
    qmodel_t*                       original{nullptr};
    qmodel_t*                       skinned{nullptr};
    glm::vec3                       ref{0.f};
    bool                            piece{false}; // a cut-off limb (Rig::piece): its bones in the entity's space
    int                             bones{0};
    za::Array<float, maxBones * 12> skin{};
    // The entity's animation lerp, kept while the skinned model (one pose) is drawn: R_SetupAliasFrame would otherwise
    // lerp from the corpse's pose index (past the skinned model's bones: its limbs grew from nothing).
    short previousPose{0}, currentPose{0};
    float lerpStart{0.f}, lerpTime{0.f};
    byte  lerpFlags{0};
    // vr_debug_ragdoll_look: 1 its skinned model at the entity's own matrix (its bones' rest), 2 its .mdl in pose 0, 3
    // hidden (0: drawn as a ragdoll); its frame and alpha put back.
    int     look{0};
    int     frame{0};
    byte    alpha{0};
    za::U32 serial{0}; // its skin's (Published::poseSerial; bonePoses)
};

struct DrawState
{
    // Sparse edict numbers map to dense pose slots. Slot zero is the absent pose.
    za::Vector<za::SizeT> byNum;
    za::Vector<Published> poses;

    Published& pose(int num)
    {
        return poses[byNum[static_cast<za::SizeT>(num)]];
    }

    Published& acquire(int num)
    {
        const auto key = static_cast<za::SizeT>(num);
        if (key >= byNum.size())
            byNum.resize(key + 32, 0);
        if (!byNum[key])
        {
            if (poses.empty())
                poses.emplaceBack();
            byNum[key] = poses.size();
            poses.emplaceBack();
            poses.back().entity = num;
        }
        return pose(num);
    }

    void releasePose(int num)
    {
        auto& index = byNum[static_cast<za::SizeT>(num)];
        if (!index)
            return;
        if (index != poses.size() - 1)
        {
            poses[index]                                       = poses.back();
            byNum[static_cast<za::SizeT>(poses[index].entity)] = index;
        }
        poses.popBack();
        index = 0;
    }
    // this frame's (swapModels .. restoreModels), each seat's (split12: its client world's entities, swapped and put
    // back in its own frame: one list had seat 2's swap or restore act on seat 1's entities, its ragdolls drawn standing)
    za::Array<za::Vector<Swapped>, MAX_SPLITSEATS> swapped;
};

extern mem::Cache<DrawState>              draw;
[[nodiscard]] inline za::Vector<Swapped>& swappedHere() // the current seat's (DrawState::swapped)
{
    return draw.swapped[CL_SeatIndex()];
}


void drawnPose(int num);
void recordMotion(); // vr_drawn_motion_test's frame (vr_ragdoll_diag.cpp)

} // namespace qvr::ragdoll::detail
