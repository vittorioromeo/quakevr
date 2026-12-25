// vr_animsmooth.cpp -- smoother monster animations (r_lerpmodels 3; archive/ROUND22.md, "Smoother animations"), drawn by the
// client only: the server's frames, their times and every gameplay test stay as they are.
//
// Quake's frame lerp (r_lerpmodels 1, FitzQuake's) moves each vertex in a straight line from the last pose to the new one
// over the frame's tenth of a second: a limb swinging through a big angle shrinks mid-swing (its chord), and the speed
// changes at once at every frame. Here, between the same two poses:
// - A, the timing: each vertex goes along a cubic spline through four poses, the lerp's two, the one before them (the lerp
//   that ended where this one starts: entity_t's animpose0, R_AnimHistoryPush) and the one expected after (the next frame
//   of its animation by the frames' names and the progs' loops (vr_mdldequant.cpp's runs: also the jumps and loops of
//   frames named by numbers alone), or the one seen after it last time: a loop's first), its tangents the
//   non-uniform Catmull-Rom ones by the frames' times (the speed carried through each frame; vr_anim_smooth_tension 1
//   eases to rest at each). The four poses' weights are the instance's (InstanceData's Smooth, SmoothW).
// - B, the limbs (a monster with a ragdoll rig: vr_ragdoll.cpp's): each bone's rigid motion between the poses (its fit to
//   each frame, Rig::poseRot / posePos) turned along the same spline in rotation, its joint carried by its parent, less
//   the chord that motion's spline would draw (the same weights): a swing (3x4, per bone and instance) added to each
//   vertex's place in its bone's rest pose. A vertex then goes round its joint at full length, its own residual from the
//   fit blended along the spline. A bone fitted badly in any of the four poses (vr_anim_smooth_rig_error, or folded away:
//   the grunt's dropped gun) or turning more than 150 degrees isn't swung; a vertex far off its bone swings less.
// At a pose itself (the lerp's start, its end, a frame held) nothing of this is drawn: the instance is drawn as
// r_lerpmodels 1 draws it, its vertices exactly the frame's.
// C, the rebuild (vr_anim_smooth_rebuild; any r_lerpmodels, every frame, at the poses too): a rigged monster's vertices
// from its skeleton, so the file's rounding (a byte a 255th of the model's size, per frame) doesn't show. Made once a
// model (rigData): its bones refitted to every pose as drawn (dequantised: vr_mdldequant.cpp; the stored fits follow
// the rounding), each vertex's place on its bone the mean of its poses' places taken back by those fits, its normal
// so, and its share by how far the poses are from it (vr_anim_smooth_rebuild_error; a model with under half its
// vertices rebuilt fully isn't rebuilt). Each instance: its bones' refitted keys along its spline (or Quake's blend),
// 9 rows a bone (rebuildRows; their share the fits of the lerp's two poses, blended: a pose fitted badly isn't
// rebuilt, faded across the lerps round it), and the shader moves each vertex (and normal) from where A and B put it to
// its bone's place by both shares (RigRebuild). The loops' seams are the dequantised poses' (smoothed round the loop).
// Your weapons are never smoothed (their flashes, mounts and shells follow Quake's blend: vr_anchor.cpp), nor skeletal
// models (IQM, a ragdoll's skinned model). What the game tests against a model's shape (vr_hitmodel.cpp, vr_modelcollide.cpp)
// keeps Quake's blend: the drawn shape between frames is a few units off it at most mid-swing (vr_anim_smooth_check).
// What is drawn on the body (the beasts' armour) reads the drawn shape itself: drawnPoints, the same memo and rows as
// the draw (archive/ROUND26.md "armourrebuild").

#include "q_types.h"
#include "vr_animsmooth_internal.hpp"
#include "vr_geom.hpp"
#include "vr_agarms.hpp"
#include "vr_aglegs.hpp"
#include "vr_hitreact.hpp"
#include "vr_jobs.hpp"
#include "q_limits.h"
#include "sys.h"
#include "zone.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strnlen.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "vr_engine_render.hpp"
#include "vr_animsmooth.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_rigseq.hpp"
#include "vr_rigstudio.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_render.h"

#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>


using namespace qvr;

namespace qvr::animsmooth::detail
{
mem::ClientMetrics<Stats> stats;
mem::Cache<SmoothDebug>   smoothDebug{"anim smooth debug", mem::MapChange};
} // namespace qvr::animsmooth::detail

namespace
{

using namespace animsmooth::detail;

// Each model's rest data on the GPU (SmoothModel::rest), uploaded when it is made (and again when
// vr_anim_smooth_rig_error remakes it): a buffer per model slot, kept (not with smoothCache: its GL buffer would be
// lost), made again when the slot's data is new or another size.
struct RestBuffer
{
    GLuint     buf{0};
    GLsizeiptr size{0};
};
struct RestBuffers
{
    ankerl::unordered_dense::map<const qmodel_t*, RestBuffer> models;
    auto                                                      members()
    {
        return mem::list(models);
    }
};
mem::Cache<RestBuffers> restBuffers{"anim smooth rest", mem::Never};

// The swings of the instances in the batch being filled (channel 0: R_DrawAliasModel_Real's batches; 1: a wound paint's
// one instance), 3 rows per bone, bound with it (VR_AnimSmoothBind). Filled from a batch's first instance on (the
// renderer's thread); meaningless past the draw.
struct SmoothBatches
{
    za::Vector<glm::vec4> swing0;
    za::Vector<glm::vec4> swing1;
    za::Vector<glm::vec4> kept; // channel 0's rows of the first eye's instances, for the second eye's (VR_AnimSmoothKeep)
    auto members()
    {
        return mem::list(swing0, swing1, kept);
    }
};
mem::Scratch<SmoothBatches> batches{"anim smooth"};

[[nodiscard]] za::Vector<glm::vec4>& swingsOf(int channel)
{
    return channel ? batches.swing1 : batches.swing0;
}


// What an entity's spline was last worked out for, and what came of it: drawn again so (the other eye, each shadow
// map's light, the next frame paused) it is copied. By the entity (the renderer's thread; a map change frees it, and a
// model reload: the rig it was swung by is made again).
struct Key
{
    int   poses[4]{-1, -1, -1, -1};
    float span[3]{0.f, 0.f, 0.f};
    float blend{-1.f};
    float tension{-1.f};
    float rigError{-2.f}; // (-1: not swung)
    int   mode{-1};       // 0 the spline; 1 the spline, rebuilt; 2 Quake's blend, rebuilt
    float rebuildError{-2.f};
    // The model whose rig made the rows: an entity drawn with another model on the same poses (the toolgun's ghost, a
    // temp entity's slot taken by another choice; an edict reused) must not take the last one's bones.
    const qmodel_t*    model{nullptr};
    [[nodiscard]] bool operator==(const Key& o) const
    {
        return !ZA_MEMCMP(poses, o.poses, sizeof(poses)) && !ZA_MEMCMP(span, o.span, sizeof(span)) &&
               blend == o.blend && tension == o.tension && rigError == o.rigError && mode == o.mode &&
               rebuildError == o.rebuildError && model == o.model;
    }
};
struct Memo
{
    Key             key;
    float           learnt{-1.f};     // the lerp (its start) whose frames were learnt (SmoothModel::seen)
    float           aheadStart{-1.f}; // the lerp (its start, its pose) whose frame expected after is `ahead`
    int             aheadFrom{-1};
    int             ahead{0};
    rigpose::Spline spline;
    bool            swung{false};
    int             numRows{0};
    glm::vec4       rows[rebuildRowsPerBone * ragdoll::maxBones]{};
};
struct SmoothMemos
{
    ankerl::unordered_dense::map<const entity_t*, Memo> entities;
    auto                                                members()
    {
        return mem::list(entities);
    }
};
mem::Cache<SmoothMemos> memos{"anim smooth entities", mem::MapChange | mem::ModelReload};
Memo                    onceMemo; // seat-shared: drawnPoints' `once` rows, meaningless past the call


[[nodiscard]] bool pinned(const entity_t* e)
{
    return smoothDebug.pin.ent >= 0 && smoothDebug.pin.ent < cl.num_entities && e == &cl_entities[smoothDebug.pin.ent];
}

// What the shader adds to a VBO vertex for a hit reaction's kick (RigKick: `kick` 3 rows a bone, after the rebuild).
[[nodiscard]] glm::vec3 kickOf(const SmoothModel& m, int i, const glm::vec4* kick)
{
    if (static_cast<za::SizeT>(i + 1) * restStride > m.rest.size())
    {
        return glm::vec3{0.f};
    }
    const glm::vec4* r   = m.rest.data() + static_cast<za::SizeT>(i) * restStride;
    const glm::vec4* row = kick + 3 * static_cast<int>(za::floor(r[0].w));
    const glm::vec4  q{r[0].x, r[0].y, r[0].z, 1.f};
    return glm::vec3{glm::dot(row[0], q), glm::dot(row[1], q), glm::dot(row[2], q)};
}

} // namespace

namespace
{

void traceDraw(const entity_t*   e,
               const aliashdr_t* hdr,
               int               pose1,
               int               pose2,
               float             blend,
               int               on,
               const int         smooth[4],
               const float       weights[4])
{
    auto& trace = smoothDebug.trace;
    if (trace.ent < 0 || e != &cl_entities[trace.ent] || cl.time == trace.lastTime ||
        hdr->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return;
    }
    trace.lastTime = cl.time;
    const glm::vec3    scale{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    const int          count   = hdr->numverts_vbo;
    const auto         mit     = smoothCache.models.find(e->model);
    const SmoothModel* m       = mit != smoothCache.models.end() ? mit->second.get() : nullptr;
    const bool         rebuild = on && smooth[2] < 0;
    const glm::vec4* rows = on && smooth[2] != 0 ? batches.swing0.data() + (rebuild ? -smooth[2] - 1 : smooth[2] - 1) : nullptr;
    const float b        = pose1 == pose2 ? 0.f : blend;
    const int   poses[4] = {on ? smooth[0] : pose1, pose1, pose2, on ? smooth[1] : pose2};
    const float lerp[4]  = {0.f, 1.f - b, b, 0.f};
    trace.keys[2]        = trace.keys[1];
    trace.keys[1]        = trace.keys[0];
    trace.keys[0] = Trace::Keys{cl.time, e->frame, {poses[0], poses[1], poses[2], poses[3]}, blend, {0.f, 0.f, 0.f, 0.f}};
    for (int k = 0; k < 4; k++)
    {
        trace.keys[0].w[k] = on ? weights[k] : lerp[k];
    }
    trace.prev2 = trace.prev;
    trace.prev  = trace.now;
    trace.now.resize(static_cast<za::SizeT>(count));
    for (int i = 0; i < count; i++)
    {
        trace.now[static_cast<za::SizeT>(i)] = drawnVertex(m, hdr, i, poses, on ? weights : lerp, rows, rebuild) * scale;
    }
    if (++trace.filled >= 3 && trace.prev2.size() == trace.now.size())
    {
        float sum = 0.f, most = 0.f;
        for (za::SizeT i = 0; i < trace.now.size(); i++)
        {
            const glm::vec3 d = trace.now[i] - 2.f * trace.prev[i] + trace.prev2[i];
            const float     a = za::sqrt(glm::dot(d, d));
            sum += a;
            most = za::max(most, a);
        }
        trace.accel.pushBack(sum / static_cast<float>(za::max<za::SizeT>(trace.now.size(), 1)));
        trace.peak.pushBack(most);
        if (trace.joltLog > 0.f && most > trace.joltLog)
        {
            Con_Printf("animsmooth: jolt %.3f at %.4f\n", most, cl.time);
            for (int k = 2; k >= 0; k--)
            {
                const Trace::Keys& q = trace.keys[k];
                Con_Printf("animsmooth:   t %.4f frame %d keys %d %d %d %d blend %.3f w %.3f %.3f %.3f %.3f\n",
                           q.time,
                           q.frame,
                           q.poses[0],
                           q.poses[1],
                           q.poses[2],
                           q.poses[3],
                           q.blend,
                           q.w[0],
                           q.w[1],
                           q.w[2],
                           q.w[3]);
            }
        }
    }
    if (--trace.framesLeft > 0)
    {
        return;
    }
    // The frames' changes of speed, sorted: their median, 95th percentile and most (the jolts at the frames' ends)
    za::Vector<float> a = trace.accel, p = trace.peak;
    za::quickSort(a.begin(), a.end());
    za::quickSort(p.begin(), p.end());
    const auto pct = [](const za::Vector<float>& v, float f)
    { return v.empty() ? 0.f : v[static_cast<za::SizeT>(f * static_cast<float>(v.size() - 1))]; };
    Con_Printf(
        "animsmooth: trace ent %d (%s, r_lerpmodels %g): %d frames; speed change a frame, the vertices' mean: median "
        "%.3f, p95 %.3f, most %.3f; one vertex's most: p95 %.3f, most %.3f units\n",
        trace.ent,
        e->model->name,
        r_lerpmodels.value,
        static_cast<int>(a.size()),
        pct(a, 0.5f),
        pct(a, 0.95f),
        pct(a, 1.f),
        pct(p, 0.95f),
        pct(p, 1.f));
    trace = Trace{};
}

void keysOf(const entity_t* e, const aliashdr_t* hdr, SmoothModel& m, Memo& memo, int pose1, int pose2, int poses[4], float span[3]);

// The entity's smoothing for this lerp (its memo: the spline's four keys and weights, its swing or rebuild rows), made
// when its key changed since it was last drawn or read; null: drawn as Quake's blend (not smoothed, not rebuilt). The
// draw's (smoothInstance) and the armour's (drawnPoints: the same rows, whichever comes first in the frame).
// `once` given: rows not made yet are made for those `onceN` vertices alone, into onceMemo.
[[nodiscard]] const Memo* instanceMemo(
    const entity_t*   e,
    const aliashdr_t* hdr,
    int               pose1,
    int               pose2,
    float             blend,
    int               zeroblend,
    const int*        once  = nullptr,
    int               onceN = 0)
{
    if (!e->model || hdr->poseverttype == aliashdr_t::PV_IQM)
    {
        return nullptr;
    }
    // (not your weapons: their muzzle flashes, mounts and shells follow the gun's vertices by Quake's blend:
    // vr_anchor.cpp, the steadied recoil's reference vertex)
    if (zeroblend || VR_IsViewEntity(e))
    {
        return nullptr;
    }
    if (pose1 < 0 || pose1 >= hdr->numposes || pose2 < 0 || pose2 >= hdr->numposes)
    {
        return nullptr;
    }
    const bool splined   = r_lerpmodels.value == 3.f && pose1 != pose2 && blend > 0.f && blend < 1.f &&
                           !(cls.demoplayback && cls.demospeed < 0.f);
    const bool rebuildOn = vr_anim_smooth_rebuild.value != 0.f && hdr->poseverttype == aliashdr_t::PV_QUAKE1;
    if (!splined && !rebuildOn)
    {
        return nullptr;
    }
    SmoothModel& m       = modelData(e->model, hdr);
    const bool   rebuild = rebuildOn && rigData(m, e->model, hdr) && m.rebuildOk;
    if (!splined && !rebuild)
    {
        return nullptr;
    }
    Memo&      memo = memos.entities[e];
    Memo&      made = once ? onceMemo : memo;
    const auto want = [&] { return once ? pointBones(m, hdr, once, onceN, rebuild) : ~0u; };
    if (!splined)
    {
        // Rebuilt on Quake's blend (any Model Animation but Smooth mid-frame; at a frame itself, Smooth's too): the
        // bones' fits turned from the lerp's first pose to its second, each vertex on its bone
        const float b        = pose1 == pose2 ? 0.f : za::clamp(blend, 0.f, 1.f);
        const int   poses[4] = {pose1, pose1, pose2, pose2};
        const Key key{{poses[0], poses[1], poses[2], poses[3]}, {0.f, 0.f, 0.f}, b, -1.f, m.rigError, 2, m.rebuildError, e->model};
        if (!(memo.key == key))
        {
            made.key           = key;
            made.spline        = rigpose::Spline{};
            made.spline.w[1]   = 1.f - b;
            made.spline.w[2]   = b;
            made.spline.rot[1] = b;
            rebuildRows(m, poses, made.spline, b, false, made.rows, want());
            made.swung   = true;
            made.numRows = rebuildRowsPerBone * m.rig->numBones;
            stats.rebuilt++;
            return &made;
        }
        return &memo;
    }

    // The four keys and their times
    int   poses[4];
    float span[3];
    keysOf(e, hdr, m, memo, pose1, pose2, poses, span);
    const float tension = za::clamp(vr_anim_smooth_tension.value, 0.f, 1.f);
    const bool  rigged  = vr_anim_smooth_rig.value != 0.f && rigData(m, e->model, hdr);
    const Key   key{{poses[0], poses[1], poses[2], poses[3]},
                    {span[0], span[1], span[2]},
                    blend,
                    tension,
                    rigged ? m.rigError : -1.f,
                    rebuild ? 1 : 0,
                    rebuild ? m.rebuildError : -1.f,
                    e->model};
    if (!(memo.key == key))
    {
        // Not drawn so yet (another view, another light: the same)
        made.key    = key;
        made.spline = rigpose::spline(blend, span, tension);
        if (rebuild)
        {
            rebuildRows(m, poses, made.spline, blend, rigged, made.rows, want());
            made.swung   = true;
            made.numRows = rebuildRowsPerBone * m.rig->numBones;
            stats.rebuilt++;
        }
        else
        {
            made.swung   = rigged && swings(m, poses, made.spline, made.rows, 3, nullptr, want());
            made.numRows = rigged ? 3 * m.rig->numBones : 0;
        }
        stats.splines++;
        stats.history += poses[0] != poses[1] ? 1 : 0;
        stats.ahead += poses[3] != poses[2] ? 1 : 0;
        stats.swung += made.swung ? 1 : 0;
        return &made;
    }
    return &memo;
}

[[nodiscard]] int smoothInstance(
    const entity_t* e,
    const void*     aliashdr,
    int             pose1,
    int             pose2,
    float           blend,
    int             zeroblend,
    int             batchindex,
    int             channel,
    int             smooth[4],
    float           weights[4])
{
    za::Vector<glm::vec4>& swing = swingsOf(channel);
    if (batchindex == 0)
    {
        swing.clear();
    }
    const Memo* memo = instanceMemo(e, static_cast<const aliashdr_t*>(aliashdr), pose1, pose2, blend, zeroblend);
    if (!memo)
    {
        return 0;
    }
    // (Quake's blend rebuilt: its keys pose1, pose1, pose2, pose2)
    smooth[0] = memo->key.poses[0];
    smooth[1] = memo->key.poses[3];
    smooth[2] = 0;
    smooth[3] = 1;
    for (int i = 0; i < 4; i++)
    {
        weights[i] = memo->spline.w[i];
    }
    if (memo->swung)
    {
        // B: the limbs' swings, or C: the rebuild's rows
        const za::SizeT at = swing.size();
        swing.resize(at + static_cast<za::SizeT>(memo->numRows));
        ZA_MEMCPY(static_cast<void*>(swing.data() + at),
                  memo->rows,
                  sizeof(glm::vec4) * static_cast<za::SizeT>(memo->numRows));
        smooth[2] = memo->key.mode != 0 ? -1 - static_cast<int>(at) : 1 + static_cast<int>(at);
    }
    return 1;
}

// The spline's four keys and their spans for an entity's lerp (pose1 -> pose2): the one before (its history), the one
// expected after (its animation's next, or learnt); smoothInstance's, and vr_rig2.cpp's live drawing's (splineOf).
void keysOf(const entity_t* e, const aliashdr_t* hdr, SmoothModel& m, Memo& memo, int pose1, int pose2, int poses[4], float span[3])
{
    poses[0] = poses[1] = pose1;
    poses[2] = poses[3] = pose2;
    span[0] = span[1] = span[2] = pinSpan;
    if (pinned(e))
    {
        poses[0] = framePose(hdr, smoothDebug.pin.frame[0]);
        poses[3] = framePose(hdr, smoothDebug.pin.frame[3]);
    }
    else
    {
        const int frame = za::clamp(e->frame, 0, hdr->numframes - 1);
        float     d1    = (e->lerpflags & LERP_FINISH) && hdr->frames[frame].numposes == 1
                              ? R_FrameLerpFinish(e) - e->lerpstart
                              : e->lerptime;
        d1              = d1 > 0.001f ? d1 : 0.1f;
        span[1] = span[2] = d1;
        span[0]           = d1;
        if (e->animfrom == pose1 && e->animspan0 > 0.f && e->animpose0 >= 0 && e->animpose0 < hdr->numposes)
        {
            poses[0] = e->animpose0;
            span[0]  = za::clamp(e->animspan0, d1 * 0.5f, d1 * 2.f);
        }
        // (learnt once a lerp: the frame seen after its first, where the names don't say; a vote against what was
        // seen before, an interruption, a pain, doesn't replace it at once)
        const int f1 = m.frameOfPose[static_cast<za::SizeT>(pose1)], f2 = m.frameOfPose[static_cast<za::SizeT>(pose2)];
        if (f1 >= 0 && f2 >= 0 && e->animfrom == pose1 && memo.learnt != e->lerpstart)
        {
            memo.learnt    = e->lerpstart;
            za::I16& seen  = m.seen[static_cast<za::SizeT>(f1)];
            za::U8&  votes = m.votes[static_cast<za::SizeT>(f1)];
            if (seen == f2)
            {
                votes = static_cast<za::U8>(za::min(votes + 1, 3));
            }
            else if (votes > 0)
            {
                votes--;
            }
            else
            {
                seen  = static_cast<za::I16>(f2);
                votes = 1;
            }
        }
        // (the frame expected after, kept for the lerp: what is learnt meanwhile changes the next one's, not this one's)
        if (memo.aheadStart != e->lerpstart || memo.aheadFrom != pose2)
        {
            int next = nextPose(m, hdr, pose2);
            if (f2 >= 0)
            {
                const auto f    = static_cast<za::SizeT>(f2);
                const int  seen = m.seen[f];
                if (seen >= 0 && (m.next[f] == -1 || !m.namedNext[f]))
                    next = hdr->frames[seen].firstpose;
            }
            memo.aheadStart = e->lerpstart;
            memo.aheadFrom  = pose2;
            memo.ahead      = next >= 0 && next < hdr->numposes ? next : pose2;
        }
        poses[3] = memo.ahead;
    }
}

// The Rig Studio's subject under the Pose Keys tool (rigqol: his 11-30 words, the overlays follow the pose): its bones as
// this draw poses them (the frames' lerp, then the bone turns: a strike's body, the legs, kicks), handed to the studio.
void studioDrawn(const entity_t* e, int pose1, int pose2, float blend)
{
    const ragdoll::Rig* rig = ragdoll::rigFor(e->model);
    if (!rig || rig->numBones <= 0 || rig->numBones > ragdoll::maxBones || pose1 < 0 || pose2 < 0 ||
        pose1 >= rig->numPoses || pose2 >= rig->numPoses)
    {
        return;
    }
    const float    b = pose1 == pose2 ? 0.f : za::clamp(blend, 0.f, 1.f);
    rigpose::Rigid posed[ragdoll::maxBones], kick[ragdoll::maxBones];
    for (int i = 0; i < rig->numBones; i++)
    {
        const rigpose::Rigid k1 = rigpose::key(*rig, pose1, i), k2 = rigpose::key(*rig, pose2, i);
        posed[i].rot = glm::slerp(k1.rot, k2.rot, b);
        posed[i].pos = glm::mix(k1.pos, k2.pos, b);
    }
    const bool turned = hitreact::bonesWanted(e) && hitreact::boneTurns(e, *rig, posed, kick);
    rigstudio::drawn(e, rig->numBones, posed, turned ? kick : nullptr);
}

// Hit reactions (vr_hitreact.cpp; vr_hit_react 1): a rigged monster's bones kicked, whatever Model Animation is: 3 rows
// a bone after its swings, each the bone's kick less no kick (the delta its posed vertices take, from their rest
// places), added whole by the shader (RigKick; Smooth.w 2 + their first row). Not smoothed (`on` 0), it is drawn on
// Quake's blend's own weights, exactly as it would be.
[[nodiscard]] int kickInstance(
    const entity_t* e,
    const void*     aliashdr,
    int             pose1,
    int             pose2,
    float           blend,
    int             zeroblend,
    int             channel,
    int             on,
    int             smooth[4],
    float           weights[4])
{
    const auto* hdr = static_cast<const aliashdr_t*>(aliashdr);
    if (e->model && rigstudio::wantsDrawn(e))
    {
        studioDrawn(e, pose1, pose2, zeroblend ? 0.f : blend); // (the Rig Studio's overlays on the pose drawn: rigqol)
    }
    // (an armed grunt's arms on its weapon's grips too: hitreact::armsWanted)
    if (zeroblend || !e->model || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || VR_IsViewEntity(e) || pose1 < 0 ||
        pose1 >= hdr->numposes || pose2 < 0 || pose2 >= hdr->numposes || (!hitreact::bonesWanted(e) && !rigseq::wants(e)))
    {
        return on;
    }
    SmoothModel& m = modelData(e->model, hdr);
    if (!rigData(m, e->model, hdr))
    {
        if (vr_agrunt_ik_debug.value >= 3.f)
        {
            const ragdoll::Rig* r = ragdoll::rigFor(e->model);
            Con_Printf("agik kick: no rig (%s: rig %d, its vertices %d poses %d bones %d; the model's %d %d, next surface %d)\n",
                       e->model->name,
                       r ? 1 : 0,
                       r ? r->numVerts : -1,
                       r ? r->numPoses : -1,
                       r ? r->numBones : -1,
                       hdr->numverts,
                       hdr->numposes,
                       Mod_NextSurface(const_cast<aliashdr_t*>(hdr)) ? 1 : 0);
        }
        return on;
    }
    const ragdoll::Rig& rig = *m.rig;
    // The bones as drawn, near enough (the lerp's poses blended: a kick's turn is small)
    const float    b = pose1 == pose2 ? 0.f : za::clamp(blend, 0.f, 1.f);
    rigpose::Rigid posed[ragdoll::maxBones];
    for (int i = 0; i < rig.numBones; i++)
    {
        const rigpose::Rigid k1 = rigpose::key(rig, pose1, i), k2 = rigpose::key(rig, pose2, i);
        posed[i].rot = glm::slerp(k1.rot, k2.rot, b);
        posed[i].pos = glm::mix(k1.pos, k2.pos, b);
    }
    rigpose::Rigid kick[ragdoll::maxBones];
    const bool     turned = hitreact::boneTurns(e, rig, posed, kick);
    if (!turned)
    {
        for (int i = 0; i < rig.numBones; i++)
        {
            kick[i] = rigpose::Rigid{};
        }
    }
    // The Rig Studio's animations (vr_rigseq.cpp: a sequence QC started, the files' override tracks, the studio's pose)
    // under the turns; none: as before.
    const bool layered = rigseq::wants(e) && rigseq::layer(e, rig, hdr, pose1, pose2, b, posed, kick);
    if (!turned && !layered)
    {
        return on;
    }
    za::Vector<glm::vec4>& swing = swingsOf(channel);
    const za::SizeT        at    = swing.size();
    swing.resize(at + static_cast<za::SizeT>(
                          3 * rig.numBones + (m.armSkin ? agarms::blockRows : 0) + (m.legSkin ? aglegs::blockRows : 0)));
    if (m.armSkin)
    {
        // An armed humanoid's arm rows after its bones' (its rest data's fourth row says where: vr_agarms.cpp).
        (void)agarms::rows(e, hdr, swing.data() + at + static_cast<za::SizeT>(3 * rig.numBones));
    }
    if (m.legSkin)
    {
        // ... its leg rows after them (vr_aglegs.cpp).
        aglegs::rows(e, hdr, swing.data() + at + static_cast<za::SizeT>(3 * rig.numBones + agarms::blockRows));
    }
    for (int i = 0; i < rig.numBones; i++)
    {
        // p = R rest + t posed; kicked K p + k: the delta (K - I)(R rest + t) + k
        const glm::mat3 a    = glm::mat3_cast(kick[i].rot) - glm::mat3{1.f};
        const glm::mat3 r    = a * glm::mat3_cast(posed[i].rot);
        const glm::vec3 t    = a * posed[i].pos + kick[i].pos;
        glm::vec4*      rows = swing.data() + at + static_cast<za::SizeT>(3 * i);
        for (int row = 0; row < 3; row++)
        {
            rows[row] = glm::vec4{r[0][row], r[1][row], r[2][row], t[row]} * m.invScale[row];
        }
    }
    if (!on)
    {
        smooth[0]  = pose1;
        smooth[1]  = pose2;
        smooth[2]  = 0;
        weights[0] = 0.f;
        weights[1] = 1.f - blend;
        weights[2] = blend;
        weights[3] = 0.f;
    }
    smooth[3] = 2 + static_cast<int>(at);
    return 1;
}

} // namespace

bool animsmooth::splineOf(const entity_s* e,
                          const void*     aliashdr,
                          int             pose1,
                          int             pose2,
                          float           blend,
                          int             poses[4],
                          float           w[4],
                          float           rot[3])
{
    const auto* hdr = static_cast<const aliashdr_t*>(aliashdr);
    if (!e || !e->model || !hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || r_lerpmodels.value != 3.f ||
        pose1 == pose2 || blend <= 0.f || blend >= 1.f || (cls.demoplayback && cls.demospeed < 0.f) || pose1 < 0 ||
        pose2 < 0 || pose1 >= hdr->numposes || pose2 >= hdr->numposes)
    {
        return false;
    }
    SmoothModel& m    = modelData(e->model, hdr);
    Memo&        memo = memos.entities[e];
    float        span[3];
    keysOf(e, hdr, m, memo, pose1, pose2, poses, span);
    const rigpose::Spline s = rigpose::spline(blend, span, za::clamp(vr_anim_smooth_tension.value, 0.f, 1.f));
    for (int i = 0; i < 4; i++)
    {
        w[i] = s.w[i];
    }
    for (int i = 0; i < 3; i++)
    {
        rot[i] = s.rot[i];
    }
    return true;
}

bool animsmooth::drawnPoints(const entity_s* e, int pose1, int pose2, float blend, const int* verts, int n, glm::vec3* out, bool once)
{
    if (!e || !e->model || e->model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || pose1 < 0 || pose2 < 0 || pose1 >= hdr->numposes ||
        pose2 >= hdr->numposes)
    {
        return false;
    }
    for (int i = 0; i < n; i++)
    {
        if (verts[i] < 0 || verts[i] >= hdr->numverts)
        {
            return false;
        }
    }
    const double t0 = Sys_DoubleTime();
    stats.pointCalls++;
    stats.points += n;
    // The draw's own memo (its key the same this frame: the draw then reuses what is made here, or this what it made)
    const Memo*            memo     = instanceMemo(e, hdr, pose1, pose2, blend, 0, once ? verts : nullptr, n);
    SmoothModel*           m        = memo && memo->swung ? &modelData(e->model, hdr) : nullptr;
    const float            b        = pose1 == pose2 ? 0.f : blend;
    const int              quake[4] = {pose1, pose1, pose2, pose2};
    const float            lerp[4]  = {0.f, 1.f - b, b, 0.f};
    const int*             poses    = memo ? memo->key.poses : quake;
    const float*           w        = memo ? memo->spline.w : lerp;
    const glm::vec4*       rows     = m ? memo->rows : nullptr;
    const bool             rebuild  = memo && memo->key.mode != 0;
    const za::Vector<int>* vbo      = m ? &vboOfVert(*m, hdr) : nullptr;
    for (int i = 0; i < n; i++)
    {
        const int v  = verts[i];
        const int vi = vbo ? (*vbo)[static_cast<za::SizeT>(v)] : -1;
        if (vi >= 0)
        {
            out[i] = drawnVertex(m, hdr, vi, poses, w, rows, rebuild);
            continue;
        }
        glm::vec3 p{0.f};
        for (int k = 0; k < 4; k++)
        {
            p += w[k] == 0.f ? glm::vec3{0.f} : w[k] * mdldequant::poseVertex(hdr, poses[k], v);
        }
        out[i] = p;
    }
    stats.pointSeconds += Sys_DoubleTime() - t0;
    return true;
}


const za::Vector<glm::vec4>& animsmooth::batchSwings()
{
    return batches.swing0;
}

void animsmooth::captureDraws(const entity_s* e)
{
    smoothDebug.capture     = Capture{};
    smoothDebug.capture.ent = e;
}

bool animsmooth::capturedPoints(double time, const int* verts, int n, glm::vec3* out)
{
    const Capture& c = smoothDebug.capture;
    if (!c.ent || !c.model || c.time != time)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(c.model)));
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return false;
    }
    SmoothModel&           m       = modelData(c.model, hdr);
    const za::Vector<int>& vbo     = vboOfVert(m, hdr);
    const bool             rebuild = c.on && c.smooth[2] < 0;
    const glm::vec4* rows = c.on && c.smooth[2] != 0 ? c.rows.data() + (rebuild ? -c.smooth[2] - 1 : c.smooth[2] - 1) : nullptr;
    const glm::vec4* kick = c.on && c.smooth[3] > 1 && !m.armSkin && !m.legSkin ? c.rows.data() + (c.smooth[3] - 2) : nullptr;
    const float b        = c.pose1 == c.pose2 ? 0.f : c.blend;
    const int   poses[4] = {c.on ? c.smooth[0] : c.pose1, c.pose1, c.pose2, c.on ? c.smooth[1] : c.pose2};
    const float lerp[4]  = {0.f, 1.f - b, b, 0.f};
    for (int i = 0; i < n; i++)
    {
        const int v = verts[i];
        if (v < 0 || v >= hdr->numverts)
        {
            return false;
        }
        const int vi = vbo[static_cast<za::SizeT>(v)];
        if (vi < 0)
        {
            // (on no triangle: never drawn; its poses blended, as drawnPoints has it)
            out[i] = glm::vec3{0.f};
            for (int k = 0; k < 4; k++)
            {
                const float wk = c.on ? c.weights[k] : lerp[k];
                out[i] += wk == 0.f ? glm::vec3{0.f} : wk * mdldequant::poseVertex(hdr, poses[k], v);
            }
            continue;
        }
        out[i] = drawnVertex(&m, hdr, vi, poses, c.on ? c.weights : lerp, rows, rebuild) +
                 (kick ? kickOf(m, vi, kick) : glm::vec3{0.f});
    }
    return true;
}

bool animsmooth::rigged(const entity_s* e)
{
    if (!e || !e->model || e->model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    return hdr && hdr->poseverttype == aliashdr_t::PV_QUAKE1 && rigData(modelData(e->model, hdr), e->model, hdr);
}

void animsmooth::prepare()
{
    prepareModels(cl.model_precache);
}


extern "C" int VR_AnimSmoothRows(int channel)
{
    return static_cast<int>(swingsOf(channel).size());
}

extern "C" void VR_AnimSmoothKeepClear(void)
{
    batches.kept.clear();
}

extern "C" int VR_AnimSmoothKeep(int channel, int first, int count)
{
    const za::Vector<glm::vec4>& swing = swingsOf(channel);
    if (smoothDebug.trace.ent >= 0 || first < 0 || count < 0 || static_cast<za::SizeT>(first + count) > swing.size())
    {
        return -1; // (vr_anim_smooth_trace follows each draw: none skipped)
    }
    za::Vector<glm::vec4>& kept = batches.kept;
    const za::SizeT        at   = kept.size();
    kept.resize(at + static_cast<za::SizeT>(count));
    if (count)
    {
        ZA_MEMCPY(static_cast<void*>(kept.data() + at),
                  swing.data() + first,
                  sizeof(glm::vec4) * static_cast<za::SizeT>(count));
    }
    return static_cast<int>(at);
}

extern "C" int VR_AnimSmoothReplay(int channel, int kept, int count, int newbatch)
{
    za::Vector<glm::vec4>& swing = swingsOf(channel);
    if (newbatch)
    {
        swing.clear();
    }
    const za::SizeT at = swing.size();
    if (count > 0)
    {
        swing.resize(at + static_cast<za::SizeT>(count));
        ZA_MEMCPY(static_cast<void*>(swing.data() + at),
                  batches.kept.data() + kept,
                  sizeof(glm::vec4) * static_cast<za::SizeT>(count));
    }
    return static_cast<int>(at);
}

extern "C" int VR_AnimSmooth(
    const entity_t* e,
    const void*     aliashdr,
    int             pose1,
    int             pose2,
    float           blend,
    int             zeroblend,
    int             batchindex,
    int             channel,
    int             smooth[4],
    float           weights[4])
{
    const double t0 = Sys_DoubleTime();
    int          on = smoothInstance(e, aliashdr, pose1, pose2, blend, zeroblend, batchindex, channel, smooth, weights);
    on              = kickInstance(e, aliashdr, pose1, pose2, blend, zeroblend, channel, on, smooth, weights);
    if (smoothDebug.capture.ent == e && channel == 0 && smoothDebug.capture.time != cl.time)
    {
        // (vr_drawnlerp_watch: what this draw hands the shader, for capturedPoints)
        Capture& c                        = smoothDebug.capture;
        c.model                           = e->model;
        c.time                            = cl.time;
        c.on                              = on;
        c.pose1                           = pose1;
        c.pose2                           = pose2;
        c.blend                           = blend;
        const za::Vector<glm::vec4>& rows = swingsOf(channel);
        c.rows.resize(rows.size());
        if (!rows.empty())
        {
            ZA_MEMCPY(static_cast<void*>(c.rows.data()), rows.data(), sizeof(glm::vec4) * rows.size());
        }
        for (int i = 0; i < 4 && on; i++)
        {
            c.smooth[i]  = smooth[i];
            c.weights[i] = weights[i];
        }
    }
    stats.calls++;
    stats.seconds += Sys_DoubleTime() - t0;
    if (smoothDebug.trace.ent >= 0 && channel == 0)
    {
        traceDraw(e, static_cast<const aliashdr_t*>(aliashdr), pose1, pose2, blend, on, smooth, weights);
    }
    return on;
}

extern "C" void VR_AnimSmoothBind(const entity_t* e, int channel)
{
    za::Vector<glm::vec4>& swing = swingsOf(channel);
    if (swing.empty() || !e || !e->model)
    {
        return;
    }
    const auto it = smoothCache.models.find(e->model);
    if (it == smoothCache.models.end() || !it->second || it->second->rest.empty())
    {
        return;
    }
    SmoothModel&     m        = *it->second;
    const GLsizeiptr restSize = static_cast<GLsizeiptr>(m.rest.size() * sizeof(glm::vec4));
    RestBuffer&      rest     = restBuffers.models[e->model];
    if (!m.restUploaded || !rest.buf || rest.size != restSize)
    {
        if (rest.buf)
        {
            GL_DeleteBuffer(rest.buf);
        }
        rest.buf       = GL_CreateBuffer(GL_SHADER_STORAGE_BUFFER,
                                         GL_STATIC_DRAW,
                                         "vr anim smooth rest",
                                         static_cast<za::SizeT>(restSize),
                                         m.rest.data());
        rest.size      = restSize;
        m.restUploaded = true;
    }
    GLuint           swingBuf;
    GLbyte*          swingOfs;
    const GLsizeiptr swingSize = static_cast<GLsizeiptr>(swing.size() * sizeof(glm::vec4));
    GL_Upload(GL_SHADER_STORAGE_BUFFER, swing.data(), static_cast<za::SizeT>(swingSize), &swingBuf, &swingOfs);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 8, rest.buf, 0, restSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 9, swingBuf, reinterpret_cast<GLintptr>(swingOfs), swingSize);
}

// R_SetupAliasFrame's end: a pinned entity's lerp (vr_anim_smooth_pin); false if it isn't the pinned one.
extern "C" int VR_AnimSmoothPinned(const entity_t* e, const void* aliashdr, short* pose1, short* pose2, float* blend)
{
    if (rigstudio::pinned(e, aliashdr, pose1, pose2, blend))
    {
        return 1; // (the Rig Studio's subject: drawn at its timeline's frame)
    }
    if (!pinned(e))
    {
        return 0;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(aliashdr);
    *pose1          = static_cast<short>(framePose(hdr, smoothDebug.pin.frame[1]));
    *pose2          = static_cast<short>(framePose(hdr, smoothDebug.pin.frame[2]));
    *blend          = smoothDebug.pin.blend;
    return 1;
}

namespace qvr::animsmooth
{

void registerCommands()
{
    registerDiagCommands(); // vr_anim_smooth_pin, _info, _check, _trace (vr_animsmooth_diag.cpp)
}

} // namespace qvr::animsmooth
