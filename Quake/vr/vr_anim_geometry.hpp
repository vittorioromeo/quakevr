#pragma once
#include "vr_animsmooth.hpp"
#include "vr_model_fwd.hpp"
#include "vr_mem.hpp"
#include "vr_rigpose.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
namespace qvr::animsmooth::detail
{
// A model's animation data for the smoothing, made when it is first drawn smoothed.
struct SmoothModel
{
    int numFrames{0};
    int numPoses{0};
    za::Vector<za::I16> next; // per frame: the frame its animation goes on to by the names (-1: none known, -2: a framegroup)
    za::Vector<za::I16> prev;  // ... and comes from (vr_anim_smooth_pin's default first key)
    za::Vector<za::I16> seen;  // ... the frame seen after it most (-1 none): where the names don't say (a loop's end)
    za::Vector<za::U8>  votes; // ... how sure that is (each time it is seen again: up, another: down, replaced at 0)
    za::Vector<za::U8>  namedNext;   // each numbered successor is reliable; anonymous frames learn their loops
    za::Vector<za::I16> frameOfPose; // per pose: its frame (-1: a framegroup's)
    // B: the rig, if it has one (and it fits the model).
    bool                rigTried{false};
    const ragdoll::Rig* rig{nullptr};
    float               rigError{-1.f}; // the vr_anim_smooth_rig_error the data below was made with
    za::Vector<za::U32> unfit;          // per pose: the bones (bits) fitted worse than rigError, or folded away, in it
    // per VBO vertex, restStride vec4s: its rest place (units), its bone + half its share of the swing; its rebuild place
    // (the mean of its places on its bone over the poses that bone fits: units, pose 0's frame) and share; its normal so
    za::Vector<glm::vec4> rest;
    glm::vec3             invScale{1.f};                // the poses' bytes per unit
    glm::vec3             origin{0.f};                  // the poses' byte 0 (units)
    int                   swungVerts{0}, fadedVerts{0}; // vertices swung fully, partly (vr_anim_smooth_info)
    // The rebuild (vr_anim_smooth_rebuild): made with this vr_anim_smooth_rebuild_error, its vertices rebuilt fully,
    // partly, their fits' rms (median, 90th percentile, most: units); off for the model if too few are.
    float rebuildError{-1.f};
    int   rebuildDequant{-1}; // whether the poses were dequantised yet when it was made
    int   rebuildBlend{-1};   // the vr_anim_smooth_rebuild_blend it was made with (1: two-bone vertices)
    int   blendedVerts{0};    // vertices rebuilt from two bones (rest row 2's w: the second bone + half its weight)
    za::Vector<za::U32> rebuildUnfit; // per pose: the bones (bits) not rebuilt in it (unfit; with the blend: by their refits)
    za::Vector<rigpose::Rigid> rebuildKeys; // [pose * numBones + bone]: the bones refitted to the drawn (dequantised) poses
    int   rebuiltVerts{0}, rebuildFaded{0};
    float rebuildMedian{0.f}, rebuildP90{0.f}, rebuildMost{0.f};
    bool  rebuildOk{false};
    bool  restUploaded{false}; // `rest` is in the model's restBuffers buffer (VR_AnimSmoothBuffers)
    bool  armSkin{false}; // its rest data has arm skin rows (vr_agarms): each instance's kicks then carry its arm rows
    bool  legSkin{false}; // ... and leg skin rows (vr_aglegs): its leg rows after the arm rows
    za::Vector<int> vboOfVert; // per .mdl vertex: its first VBO vertex (its rest rows), -1 none (drawnPoints'; made when first read)
    // (hitbox9) serverBox's data. Each pose's box of its vertices (poseVertex: lo, hi; made when first asked, again
    // when the dequant comes); each bone's range of its vertices' rest places (the swing's input) and rebuild places
    // (as its vertices' first or second bone), 4 a bone: rest lo, hi, rebuild lo, hi (lo > hi: none); made from `rest`.
    za::U32               restMade{0}; // rigRest's makings (counted: the bones' ranges are of one)
    za::Vector<glm::vec3> poseBox;
    za::Vector<za::U8>    poseBoxMade;
    int                   poseBoxDequant{-1};
    za::Vector<glm::vec3> boneBox;
    za::U32               boneBoxRest{0};   // the restMade they are of (0: not made)
    bool                  boneBoxOk{false}; // every vertex's bones in the rig and its shares within 0..1: else no box
    float                 swingMost{0.f};   // the most swing share ((rest row 0's w - bone) * 2)
};

[[nodiscard]] inline za::SizeT heldBytes(const SmoothModel& m)
{
    return mem::heldBytes(m.next) + mem::heldBytes(m.prev) + mem::heldBytes(m.seen) + mem::heldBytes(m.votes) +
           mem::heldBytes(m.frameOfPose) + mem::heldBytes(m.namedNext) + mem::heldBytes(m.unfit) + mem::heldBytes(m.rest) +
           mem::heldBytes(m.rebuildKeys) + mem::heldBytes(m.rebuildUnfit) + mem::heldBytes(m.vboOfVert) +
           mem::heldBytes(m.poseBox) + mem::heldBytes(m.poseBoxMade) + mem::heldBytes(m.boneBox);
}

[[nodiscard]] SmoothModel& modelData(const qmodel_t* model, const aliashdr_t* hdr);
// (gemrev4, vr_anim_smooth_server_test) Whether serverBox's rows are kept for a next serverPoints of its lerp.
[[nodiscard]] bool serverRowsHeld();

// The models' data (their slots: a game dir change; a model reload makes the VR models again).
struct SmoothCache
{
    ankerl::unordered_dense::map<const qmodel_t*, za::UniquePtr<SmoothModel>> models;
    auto                                                                      members()
    {
        return mem::list(models);
    }
};
extern mem::Cache<SmoothCache> smoothCache;

inline constexpr int restStride = 4; // SmoothModel::rest's vec4s per vertex (the shader's SmoothRest; the fourth: an
                                     // armed humanoid's arm skin, vr_agarms.cpp)
bool              rigData(SmoothModel& m, qmodel_t* model, const aliashdr_t* hdr);
[[nodiscard]] int framePose(const aliashdr_t* hdr, int frame);

inline constexpr float maxTurn = 0.2588190f; // cos(150 / 2 degrees): a bone turning further between the lerp's poses isn't swung
bool swings(const SmoothModel&     m,
            const int              poses[4],
            const rigpose::Spline& s,
            glm::vec4*             out,
            int                    stride = 3,
            rigpose::Rigid*        nowOut = nullptr,

            za::U32 want = ~0u); // (want: only these bones' rows, with their parents: rigpose::wantWithParents)
inline constexpr int   rebuildRowsPerBone = 9;
void                   rebuildRows(const SmoothModel&     m,
                                   const int              poses[4],
                                   const rigpose::Spline& s,
                                   float                  blend,
                                   bool                   swing,
                                   glm::vec4*             out,
                                   za::U32                want = ~0u);
glm::vec3              drawnVertex(const SmoothModel* m,
                                   const aliashdr_t*  hdr,
                                   int                i,
                                   const int          poses[4],
                                   const float        weights[4],
                                   const glm::vec4*   rows,
                                   bool               rebuild);
const za::Vector<int>& vboOfVert(SmoothModel& m, const aliashdr_t* hdr);
// The bones whose rows drawnVertex reads for the .mdl vertices `verts`, with their parents (all ones: every bone).
[[nodiscard]] za::U32 pointBones(SmoothModel& m, const aliashdr_t* hdr, const int* verts, int n, bool rebuild);
int                   nextPose(const SmoothModel& m, const aliashdr_t* hdr, int pose);
} // namespace qvr::animsmooth::detail
