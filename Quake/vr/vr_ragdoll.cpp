// Client rendering and publication of ragdoll poses. Skeletons are built in vr_ragdoll_rigs.cpp.
#include "vr_hand_seat_test.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_svstatus.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcpy.hpp"
#include "Zancle/Base/Strncpy.hpp"
#include "Zancle/Math/Lround.hpp"
#include "vr_engine_render.hpp"
#include "vr_ragdoll_view.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_hand_observations.hpp"
#include "vr_ragdoll_skin.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_netragdoll.hpp"
#include "vr_ragdoll_internal.hpp"
#include "vr_ragpose.hpp"
#include "vr_tracy.h"
#include "vr_api_render.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "vr_agarmor.hpp"
#include "vr_shoulderjoin.hpp"
#include "vr_agarms.hpp"
#include "vr_hitreact.hpp"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_drawnpose.hpp"
#include "vr_grasp.hpp"
#include "vr_hands.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_rig2.hpp"
#include "vr_entlists.hpp"
#include "vr_region_shared.h"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_proto.h"


using namespace qvr;
using namespace qvr::ragdoll::detail;

namespace qvr::ragdoll::detail
{
mem::Cache<DrawState> draw{"ragdolls drawn", mem::MapChange};
} // namespace qvr::ragdoll::detail

namespace
{
using ragdoll::Bone;
using ragdoll::Joint;
using ragdoll::maxBones;
using ragdoll::Rig;

constexpr const char* skinnedSuffix = "#rag";

// ----------------------------------------------------------------------------
// What the server publishes (its ragdolls' bones in the world) and what the client swapped for a frame. The main thread.

constexpr float ragdollTeleport = 100.f; // units a part moves in a step: a jump, not lerped (CL_RelinkEntities')
constexpr float heldLeadMost    = 24.f;  // units: the most a held ragdoll is drawn ahead of its step towards the hand

// The death view's (Immersive: hideHeadOf): the ragdoll drawn headless, the camera in its head (0 none).
int hiddenHeadNum[MAX_SPLITSEATS]{};

// vr_knockdown_debug 2 (Combat > Knockdowns, Print Rolls: "And Get-Ups' Motion"): a get-up as the client draws it,
// frame by frame from the moment the monster starts getting up (its ragdoll blended into its animation, then its
// animation): how fast its vertices move (units a second: the frames' lengths vary), the fastest frame against the mean
// (a jump), the frames that went back on the one before (a pose shown again: the jitter) and the frame its animated
// model is drawn again (the switch: its speed against the frames' before). vr_knockdown_debug 3: each frame's.
struct GetupWatch
{
    int    num{0};                // the entity (0 none)
    double from{0.0}, until{0.0}; // the server times it is followed from and to
    int    frames{0}, moving{0};
    float  sumSpeed{0.f}, maxSpeed{0.f}, recentSpeed{0.f}, switchRatio{0.f};
    int    maxAt{0}, backs{0}, switchAt{-1};
    bool   skinned{false}; // drawn as a ragdoll last frame
    double startTime{0.0}, lastTime{0.0};
};
GetupWatch getupWatch;

struct GetupPoints
{
    za::Vector<glm::vec3> last, step, now;
    auto                  members()
    {
        return mem::list(last, step, now);
    }
};
mem::Cache<GetupPoints> getupPoints{"get-up motion", mem::MapChange};

// The client's buffers (its drawing: the main thread).
struct DrawScratch
{
    za::Vector<glm::vec3> animated, skinned;
    za::Vector<int>       poses; // (fillAO)
    auto                  members()
    {
        return mem::list(animated, skinned, poses);
    }
};
mem::Scratch<DrawScratch> drawScratch{"ragdolls drawn"};

// The skinned model's own occlusion (the shaders' PoseAO): its .mdl's baked one (vr_ao.cpp: per pose and vertex) over its
// death animations' poses, negated in each vertex's normal's 4th byte (0: none). False if not baked yet (it is then queued).
bool fillAO(const Rig& rig, iqmvert_t* verts, int numVerts)
{
    auto*                src = const_cast<qmodel_t*>(rig.model);
    const auto*          sh  = static_cast<const aliashdr_t*>(Mod_Extradata(src));
    const unsigned char* vis = sh ? VR_AliasVertexAO(src, sh) : nullptr;
    if (!vis)
    {
        return false;
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    // (Over its death animations' poses: what a ragdoll's limbs are like, nearer its poses than all the model's: 0.05
    // from a death's and a lying pose's on average, all its poses' 0.10-0.12, the rest pose's 0.15.)
    za::Vector<int>& poses = drawScratch.poses;
    poses.clear();
    for (int d = 0; d < rig.deaths; d++)
    {
        for (int f = rig.deathFirst[d]; f <= rig.deathLast[d]; f++)
        {
            poses.pushBack(ragdoll::poseOfFrame(rig.model, f));
        }
    }
    if (poses.empty())
    {
        poses.pushBack(0);
    }
    for (int v = 0; v < numVerts; v++)
    {
        const int s   = desc[v].vertindex;
        float     sum = 0.f;
        for (const int p : poses)
        {
            sum += static_cast<float>(
                vis[static_cast<za::SizeT>(p) * static_cast<za::SizeT>(sh->numverts) + static_cast<za::SizeT>(s)]);
        }
        const float ao   = sum / (255.f * static_cast<float>(poses.size()));
        verts[v].norm[3] = static_cast<za::I8>(-za::clamp(static_cast<int>(ao * 127.f + 0.5f), 1, 127));
    }
    return true;
}

// The skinned model `skinned` of `rig` given its occlusion once it is baked (made before it was: the map's first ragdoll
// as the map starts), looked for at most once a second for each model (one model's look doesn't hold back another's).
struct AOLook
{
    const qmodel_t* skinned{nullptr};
    double          at{-1.0};
};
za::Vector<AOLook> aoLooks; // (one per skinned model looked for)
void               catchUpAO(qmodel_t* skinned, const Rig& rig)
{
    auto* hdr   = static_cast<aliashdr_t*>(Mod_Extradata(skinned));
    auto* verts = hdr ? reinterpret_cast<iqmvert_t*>(reinterpret_cast<byte*>(hdr) + hdr->vertexes) : nullptr;
    if (!verts || hdr->numverts_vbo <= 0 || verts[0].norm[3] < 0)
    {
        return;
    }
    AOLook* look = nullptr;
    for (AOLook& l : aoLooks)
    {
        look = l.skinned == skinned ? &l : look;
    }
    if (!look)
    {
        aoLooks.pushBack(AOLook{skinned, -1.0});
        look = &aoLooks.back();
    }
    if (realtime - look->at < 1.0 && realtime >= look->at)
    {
        return;
    }
    look->at = realtime;
    if (fillAO(rig, verts, hdr->numverts_vbo))
    {
        RMesh_DeleteVertexBuffer(skinned);
        RMesh_LoadVertexBuffer(skinned, hdr);
    }
}

// The poses (and the blend between them) the animated model of `e` would be drawn with now: R_SetupAliasFrame's,
// without changing the entity.
void animatedPoses(const entity_t* e, const aliashdr_t* hdr, int& pose1, int& pose2, float& blend)
{
    const int frame   = za::clamp(e->frame, 0, za::max(hdr->numframes - 1, 0));
    const int posenum = hdr->frames[frame].firstpose;
    if (!r_lerpmodels.value || (e->lerpflags & LERP_RESETANIM))
    {
        pose1 = pose2 = posenum;
        blend         = 1.f;
        return;
    }
    if (e->currentpose != posenum)
    {
        pose1 = pose2 = e->currentpose; // (a new frame's lerp starts from where it was)
        blend         = 0.f;
        return;
    }
    const float span = (e->lerpflags & LERP_FINISH) ? R_FrameLerpFinish(e) - e->lerpstart : e->lerptime;
    blend            = span > 0.f ? za::clamp(static_cast<float>(cl.time - e->lerpstart) / span, 0.f, 1.f) : 1.f;
    pose1            = blend >= 1.f ? e->currentpose : e->previouspose;
    pose2            = e->currentpose;
}

// The animated model's lerp of `e` kept up with its frame while its skinned model is drawn (R_SetupAliasFrame's, which
// doesn't run for it then): a knocked-down monster's get-up plays its frames under the blend from its ragdoll
// (vr_box3d.cpp updateRecoveries), and drawn again it goes on from them. (Not kept, it went on from the frame it was
// knocked down in, a standing one, to its get-up's: a jump of 20 units and back, the get-up's jitter.)
void trackPose(entity_t* e)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    if (!hdr || hdr->numframes <= 0)
    {
        return;
    }
    const maliasframedesc_t& f       = hdr->frames[za::clamp(e->frame, 0, hdr->numframes - 1)];
    int                      posenum = f.firstpose;
    if (f.numposes > 1 && f.interval > 0.f)
    {
        posenum += static_cast<int>(cl.time / static_cast<double>(f.interval)) % f.numposes;
    }
    if (e->lerpflags & (LERP_RESETANIM | LERP_RESETANIM2))
    {
        if (e->currentpose == posenum && !(e->lerpflags & LERP_RESETANIM))
        {
            return; // (RESETANIM2: as R_SetupAliasFrame, waits for the pose to change)
        }
        e->lerpstart      = 0.f;
        e->animlerpfinish = 0.f;
        e->previouspose = e->currentpose = static_cast<short>(posenum);
        e->lerpflags &= static_cast<byte>(~((e->lerpflags & LERP_RESETANIM) ? LERP_RESETANIM : LERP_RESETANIM2));
        return;
    }
    if (e->currentpose != posenum)
    {
        e->lerpstart      = static_cast<float>(cl.time);
        e->animlerpfinish = (e->lerpflags & LERP_FINISH) ? e->lerpfinish : 0.f;
        e->previouspose   = e->currentpose;
        e->currentpose    = static_cast<short>(posenum);
    }
}

// A listen server can already have moved the origin to the new pelvis in this message.
void animationBase(const entity_t* e, vec3_t origin, vec3_t angles, bool now)
{
    const bool moved = !now && e->msgtime == cl.mtime[0];
    VectorCopy(moved ? e->msg_origins[1] : e->origin, origin);
    VectorCopy(moved ? e->msg_angles[1] : e->angles, angles);
}

// The animated model of `e` as it would be drawn now (its lerp; its place last frame; the .mdl's vertices in the
// world), for comparing a ragdoll's first frame with it (vr_debug_ragdoll).
void animatedVertices(const entity_t* e, za::Vector<glm::vec3>& out, int& pose1, int& pose2, float& blend, bool now = false)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    animatedPoses(e, hdr, pose1, pose2, blend);
    float  m16[16];
    vec3_t origin, angles;
    animationBase(e, origin, angles, now);
    if (now && r_lerpmove.value && (e->lerpflags & LERP_MOVESTEP) && !(e->lerpflags & LERP_RESETMOVE))
    {
        // (A monster's steps lerped as R_SetupEntityTransform does, without changing the entity.)
        const bool changed = !VectorCompare(e->origin, e->currentorigin) || !VectorCompare(e->angles, e->currentangles);
        const float t      = changed ? 0.f : R_MoveLerpBlend(e);
        vec3_t      start, startA;
        R_MoveLerpStart(e, start, startA); // (a move starting: where the last one is drawn)
        const float* from  = changed ? start : e->previousorigin;
        const float* to    = e->currentorigin;
        const float* fromA = changed ? startA : e->previousangles;
        const float* toA   = e->currentangles;
        for (int i = 0; i < 3; i++)
        {
            float d   = toA[i] - fromA[i];
            d         = d > 180.f ? d - 360.f : d < -180.f ? d + 360.f : d;
            origin[i] = from[i] + (to[i] - from[i]) * t;
            angles[i] = fromA[i] + d * t;
        }
    }
    R_EntityMatrix(m16, origin, angles, e->scale);
    ApplyTranslation(m16, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
    ApplyScale(m16, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
    glm::mat4 m;
    for (int c = 0; c < 4; c++)
    {
        m[c] = glm::vec4{m16[c * 4], m16[c * 4 + 1], m16[c * 4 + 2], m16[c * 4 + 3]};
    }
    const auto*       base = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const trivertx_t* v1   = base + static_cast<za::SizeT>(pose1) * static_cast<za::SizeT>(hdr->numverts);
    const trivertx_t* v2   = base + static_cast<za::SizeT>(pose2) * static_cast<za::SizeT>(hdr->numverts);
    out.resize(static_cast<za::SizeT>(hdr->numverts));
    for (int i = 0; i < hdr->numverts; i++)
    {
        const glm::vec3 a{v1[i].v[0], v1[i].v[1], v1[i].v[2]}, b{v2[i].v[0], v2[i].v[1], v2[i].v[2]};
        out[static_cast<za::SizeT>(i)] = glm::vec3{m * glm::vec4{a + (b - a) * blend, 1.f}};
    }
}

using ragdoll::Neck;
using ragdoll::neckShrink;
constexpr float stumpReach = 1.25f; // a stump's flesh reaches this many times its limb's thickness round its joint (stumpLook)

// The number of client entity `e` (-1: a view, static or temporary one).
[[nodiscard]] int numOf(const entity_t* e)
{
    const int num = cl_entities && e >= cl_entities ? static_cast<int>(e - cl_entities) : -1;
    return num < cl_max_edicts ? num : -1;
}

[[nodiscard]] const Swapped* swappedOf(const entity_t* e)
{
    if (swappedHere().empty() || numOf(e) < 0)
    {
        return nullptr; // not a client entity (the view entities, the static and temporary ones): none of them (the
                        // shadow casters and the alias batches ask for every model, several times a light)
    }
    // questopt5-10: found by halves (swapModels lists them in order of their number; this is asked several times a
    // model in each pass: a walk of the list was every ragdoll's for each); r_perf_off 16384: walked
    const za::Vector<Swapped>& list = swappedHere();
    const int                  num  = numOf(e);
    if (r_perf_mask & 16384)
    {
        for (const Swapped& s : list)
        {
            if (s.num == num)
            {
                return &s;
            }
        }
        return nullptr;
    }
    za::SizeT lo = 0, hi = list.size();
    while (lo < hi)
    {
        const za::SizeT mid = lo + (hi - lo) / 2;
        if (list[mid].num < num)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    return lo < list.size() && list[lo].num == num ? &list[lo] : nullptr;
}

} // namespace

namespace qvr::ragdoll
{

namespace
{
// A remote server's ragdolls on its client (publishNet): any published (swapModels draws them without a server of its
// own), and the clock they are drawn at this frame (the interpolation buffer's).
struct NetDraw
{
    bool   any{false};
    double clock{0.0};
};
NetDraw netDraw;
} // namespace

namespace
{
void localPose(int num, const NetPose& step, int heldBy)
{
    const Rig*   rig    = step.rig;
    const int    bodies = step.bodies;
    const auto*  rot    = step.rot;
    const auto*  pos    = step.pos;
    const double time   = step.time;
    if (rig && rig->authored)
    {
        rig2::notePublished(num, *rig, bodies, rot); // (vr_rig2_record ragdoll)
    }
    Published& p = draw.acquire(num);
    // The step before kept to draw from: not for a new one, one whose parts changed (his shotgun dropped), one a step
    // repeated (a second publish before the message: its creation), or one not published for a while.
    bool keep = p.rig == rig && p.bodies == bodies && time > p.time && time - p.time < 0.1;
    for (int b = 0; keep && b < bodies; b++)
    {
        keep = glm::distance(pos[b], p.pos[static_cast<za::SizeT>(b)]) <
               ragdollTeleport; // (as CL_RelinkEntities: a jump not lerped)
    }
    if (p.rig != rig)
    {
        p.drawn      = false; // (a new one)
        p.drawnFrame = -1;
    }
    if (keep)
    {
        p.prevRot    = p.rot;
        p.prevPos    = p.pos;
        p.prevTime   = p.time;
        p.prevHeldBy = p.heldBy;
        if (p.heldBy)
            p.prevHand = p.hand;
    }
    else if (!(p.rig == rig && time == p.time))
    {
        p.prevTime   = time;
        p.prevHeldBy = 0;
    }
    p.rig    = rig;
    p.still  = false;
    p.bodies = bodies;
    p.cut    = step.cut;
    p.bleeds = step.bleeds;
    p.scale  = step.scale;
    p.net    = false;
    p.time   = time;
    for (int b = 0; b < bodies; b++)
    {
        p.rot[static_cast<za::SizeT>(b)] = rot[b];
        p.pos[static_cast<za::SizeT>(b)] = pos[b];
    }
    if (p.prevTime == time)
    {
        p.prevRot = p.rot;
        p.prevPos = p.pos;
    }
    // Only holders need a client sample. Keep the two hand histories of different
    // seats independent, even when both grabbed the same body.
    p.heldBy = 0;
    if (heldBy)
        seat::forEachLocalSeat([&](const SeatCtx& ctx)
        {
            const int first = 2 * ctx.index();
            const int mask  = heldBy & (3 << first);
            if (!mask)
                return;
            const seat::Scope   scope{ctx.mutableSeat()};
            const hands::State& hs = hands::current();
            if (!hs.valid)
                return;
            p.heldBy |= mask;
            for (int h = 0; h < 2; h++)
                p.hand[static_cast<za::SizeT>(first + h)] = hs.pos[h];
        });
}

void localStill(int num, const NetPose& step, double time)
{
    // A view reset can drop its history while the server keeps an asleep body.
    if (!published(num) || draw.pose(num).rig != step.rig)
    {
        NetPose first = step;
        first.time    = time;
        localPose(num, first, 0);
        return;
    }
    Published& p = draw.pose(num);
    // publish's keep with the same pose again: the step before is the last one (its pose copied once: after that they
    // are the same), the hands none.
    if (!p.still)
    {
        p.prevRot    = p.rot;
        p.prevPos    = p.pos;
        p.prevHeldBy = 0;

        p.still = true;
    }
    p.prevTime = p.time;
    p.time     = time;
}
} // namespace

bool published(int num)
{
    return num > 0 && num < static_cast<int>(draw.byNum.size()) && draw.pose(num).rig != nullptr;
}

void unpublish(int num)
{
    if (num >= 0 && num < static_cast<int>(draw.byNum.size()))
    {
        draw.releasePose(num);
    }
}

void unpublishAll()
{
    draw.byNum.clear();
    draw.poses.clear();
    for (int& hidden : hiddenHeadNum)
        hidden = 0;
    netDraw.any = false;
}

void attachLocalView()
{
    server::attach({localPose, localStill, unpublish, unpublishAll});
}

void publishNet(int num, const NetPose& older, const NetPose& newer, double clock)
{
    if (num <= 0 || !newer.rig || newer.bodies <= 0 || newer.bodies > maxBones || older.rig != newer.rig ||
        older.bodies != newer.bodies)
    {
        return;
    }
    Published& p = draw.acquire(num);
    if (p.rig != newer.rig)
    {
        p.drawn      = false;
        p.drawnFrame = -1;
    }
    p.rig      = newer.rig;
    p.net      = true;
    p.still    = false;
    p.bodies   = newer.bodies;
    p.cut      = clock < newer.time ? older.cut : newer.cut;
    p.bleeds   = newer.bleeds;
    p.scale    = newer.scale;
    p.prevTime = older.time;
    p.time     = newer.time;
    // (ragsync2) His own hands on it: led with them since these poses (leadWithHands), as the listen host's.
    const int first = 2 * CL_SeatIndex();
    p.heldBy        = hands::current().valid ? (newer.heldBy & 3) << first : 0;
    p.prevHeldBy    = (older.heldBy & 3) << first;
    for (int h = 0; h < 2; h++)
    {
        const auto i  = static_cast<za::SizeT>(first + h);
        p.hand[i]     = newer.hand[h];
        p.prevHand[i] = older.hand[h];
    }
    for (int b = 0; b < newer.bodies; b++)
    {
        const za::SizeT i = static_cast<za::SizeT>(b);
        p.prevRot[i]      = older.rot[b];
        p.prevPos[i]      = older.pos[b];
        p.rot[i]          = newer.rot[b];
        p.pos[i]          = newer.pos[b];
    }
    p.drawnFrame  = p.drawnFrame == host_framecount ? -1 : p.drawnFrame; // (drawn again with these)
    netDraw.clock = clock;
    netDraw.any   = true;
}

namespace
{

// Ragdoll `num`'s pose as drawn this frame (once a frame): between its last two steps at the client's time, as
// CL_RelinkEntities lerps a prop between the server's last two messages (vr_ragdoll_smooth); held by the local player's
// hands, moved with them since those steps (vr_ragdoll_held_local: a held prop is drawn in the hand each frame).

// An upper arm by its name (the active ragdolls' limb chains' rule: vr_ragactive.cpp's).
[[nodiscard]] bool upperArmBone(const char* n)
{
    return ZA_STRNCMP(n, "upperarm_", 9) == 0 || ZA_STRNCMP(n, "arm_", 4) == 0;
}

// A tug-of-war's held arm drawn longer (his note 2026-11-01: "a tunable IK stretch multiplier that applies to the
// forearm/upper arm of an enemy only during a tug of war, to make the weapon look a bit more attached to the enemy"):
// the physical tug's arms are ragdoll limbs, so the posed arms' IK stretch (agpose::stretch times
// vr_agrunt_tug_ik_stretch, QC VR_AGK_TugStretch) is laid on its drawn pose instead, the physics untouched. As the
// posed arms stretch (agarms::Placed::stretch): the upper arm stays on its shoulder S, each joint below it drawn k
// times as far from S along the arm (the forearm moved by (k - 1)(elbow - S), the hand by (k - 1)(wrist - S); a forearm
// with no hand of its own carries it: moved by (k - 1)(its far end - S)), k as much as brings the held point nearest
// the hold's target (your hand), at most the hold's stretch (eased in and out with the tug by the QC). Everything that
// reads the drawn pose (the drawn weapon on its hand, the disarm hulls, the hand drawn on the limb) follows it.
void stretchTugArms(int num, Published& p, int seatIndex)
{
    for (int h = 0; h < 2; h++)
    {
        p.tugK[h]   = 1.f;
        p.tugGap[h] = p.tugGap0[h] = 0.f;
    }
    if (cls.state != ca_connected || !p.rig || (!svstatus::local().active && !p.heldBy))
    {
        return;
    }
    const Rig& rig   = *p.rig;
    za::U32    moved = 0; // (two hands on one arm: stretched once)
    for (int h = 0; h < 2; h++)
    {
        box3d::RagdollHold hold;
        const bool         hasHold = svstatus::local().active ? localpose::host().hands.body(seatIndex, h, hold)
                                                              : netrag::grip(seatIndex, h, hold);
        if (!hasHold || hold.num != num || !hold.tug || hold.stretch <= 1.f || hold.part < 0 || hold.part >= p.bodies ||
            hold.part >= rig.numBones)
        {
            continue;
        }
        // The held arm's chain from the held part up to its upper arm: [held (hand or forearm), (forearm), upper arm].
        int chain[3]{-1, -1, -1};
        int n     = 0;
        int upper = -1;
        for (int b = hold.part; b >= 0 && n < 3; b = rig.bones[b].parent)
        {
            chain[n++] = b;
            if (upperArmBone(rig.bones[b].name))
            {
                upper = b;
                break;
            }
        }
        if (upper < 0 || n < 2 || (p.cut & ((1u << chain[0]) | (1u << chain[1]))) || (moved & (1u << chain[0])))
        {
            continue; // (not an arm's, the upper arm itself, cut, or stretched already)
        }
        const auto drawnAt = [&](int b, const glm::vec3& rest)
        { return p.drawRot[static_cast<za::SizeT>(b)] * (rest * p.scale) + p.drawPos[static_cast<za::SizeT>(b)]; };
        const glm::vec3 shoulder = drawnAt(upper, rig.bones[upper].pivot);
        const int       fore     = chain[n - 2];
        const int       hand     = n == 3 ? chain[0] : -1;
        const glm::vec3 foreMove = (hand >= 0 ? drawnAt(fore, rig.bones[fore].pivot) : drawnAt(fore, rig.bones[fore].end)) -
                                   shoulder;
        const glm::vec3 handMove = hand >= 0 ? drawnAt(hand, rig.bones[hand].pivot) - shoulder : foreMove;
        const glm::vec3 held     = p.drawRot[static_cast<za::SizeT>(hold.part)] * hold.at +
                                   p.drawPos[static_cast<za::SizeT>(hold.part)];
        const glm::vec3 target   = hold.target + p.drawLead;
        const float     vv       = glm::dot(handMove, handMove);
        const float k = vv > 1e-4f ? 1.f + za::clamp(glm::dot(target - held, handMove) / vv, 0.f, hold.stretch - 1.f) : 1.f;
        p.tugK[h]    = k;
        p.tugGap0[h] = glm::distance(held, target);
        p.tugGap[h]  = glm::distance(held + handMove * (k - 1.f), target);
        if (k <= 1.f)
        {
            continue;
        }
        // The forearm, the hand and every part on them (by their nearest of the two up their parents).
        for (int b = 0; b < p.bodies && b < rig.numBones; b++)
        {
            int a = b;
            while (a >= 0 && a != fore && a != hand && a != upper)
            {
                a = rig.bones[a].parent;
            }
            if (a == fore || (a == hand && hand >= 0))
            {
                p.drawPos[static_cast<za::SizeT>(b)] += (a == fore ? foreMove : handMove) * (k - 1.f);
                moved |= 1u << b;
            }
        }
    }
}

// Each holding hand's place now from where it was as the drawn steps were (the same blend): the ragdoll moved by their
// mean, so the limb in the hand moves with it at the frame rate. (The client's own places, then and now: the server's
// hand and the drawn one differ by a constant offset that cancels.)
void leadWithHands(Published& p, float f, int seat, const hands::State& hs)
{
    if (!p.heldMask(seat) || !hs.valid)
    {
        return;
    }
    glm::vec3 lead{0.f};
    int       n = 0;
    for (int h = 0; h < 2; h++)
    {
        const int  bit = localHandMask(seat, h);
        const auto i   = static_cast<za::SizeT>(2 * seat + h);
        if (p.heldBy & bit)
        {
            const glm::vec3 then = (p.prevHeldBy & bit) ? glm::mix(p.prevHand[i], p.hand[i], f) : p.hand[i];
            lead += hs.pos[h] - then;
            n++;
        }
    }
    lead /= static_cast<float>(n);
    if (glm::length(lead) > heldLeadMost)
    {
        return; // (a jump: a teleport, the hand taken back)
    }
    p.drawLead = lead;
    for (int b = 0; b < p.bodies; b++)
    {
        p.drawPos[static_cast<za::SizeT>(b)] += lead;
    }
}
} // namespace
#ifndef QVR_NO_TESTS
bool checkSeatLead(const SeatCtx& first, const SeatCtx& second)
{
    Published    p{};
    hands::State hs{};
    hs.valid                                          = true;
    hs.pos[0]                                         = {10.f, 0.f, 0.f};
    p.heldBy                                          = localHandMask(first.index(), 0);
    p.hand[static_cast<za::SizeT>(first.index() * 2)] = {6.f, 0.f, 0.f};
    leadWithHands(p, 0.5f, second.index(), hs);
    if (p.drawLead != glm::vec3{0.f})
        return false;
    p.heldBy |= localHandMask(second.index(), 0);
    p.hand[static_cast<za::SizeT>(second.index() * 2)] = {12.f, 0.f, 0.f};
    leadWithHands(p, 0.5f, second.index(), hs);
    if (p.drawLead.x != -2.f)
        return false;
    leadWithHands(p, 0.5f, first.index(), hs);
    return p.drawLead.x == 4.f;
}
#endif
namespace detail
{
double drawTime(const Published& p)
{
    return p.net ? netDraw.clock : cl.time;
}

void startAnimationBlend(Published& p, const entity_t* e)
{
    auto& a    = p.animation;
    a.duration = a.weight = 0.f;
    if (p.rig->piece || p.rig->authored || !r_lerpmodels.value || agarms::active(e))
        return;
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    if (!hdr || hdr->numframes <= 0)
        return;
    animatedPoses(e, hdr, a.from, a.to, a.blend);
    if (a.blend >= 1.f || (a.from == a.to && a.blend > 0.f))
        return;
    vec3_t origin, angles;
    animationBase(e, origin, angles, false);
    float m[16];
    R_EntityMatrix(m, origin, angles, ENTSCALE_DEFAULT);
    a.origin = {origin[0], origin[1], origin[2]};
    if (glm::distance(p.pos[0], a.origin) >= ragdollTeleport)
        return;
    a.turn       = glm::quat_cast(glm::mat3{m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]});
    a.start      = drawTime(p);
    a.duration   = za::clamp(e->lerptime * (1.f - a.blend), 0.05f, 0.1f);
    p.drawnFrame = -1;
}

// Let the last visible pose finish its transition into the moving body. The client
// can still be near the start of a swing when the server takes the new frame.
void finishAnimation(Published& p, double now)
{
    auto& a = p.animation;
    if (a.duration <= 0.f)
        return;
    const float t = static_cast<float>(now - a.start) / a.duration;
    if (t < 0.f || t >= 1.f)
    {
        a.duration = a.weight = 0.f;
        return;
    }
    a.weight = a.from != a.to ? 1.f - t : 0.f;
    for (int b = 0; b < p.bodies; ++b)
    {
        const auto i = static_cast<za::SizeT>(b);
        glm::quat  r0, r1;
        glm::vec3  x0, x1;
        bonePose(*p.rig, a.from, b, r0, x0);
        bonePose(*p.rig, a.to, b, r1, x1);
        const auto&     bone  = p.rig->bones[b];
        const glm::quat local = glm::slerp(r0, r1, a.blend);
        const glm::quat r     = a.turn * local;
        const glm::vec3 x = a.origin + a.turn * (ragpose::blendOrigin(bone.pivot, r0, x0, r1, x1, a.blend, local) * p.scale);
        const glm::quat turn = glm::slerp(r, p.drawRot[i], t);
        p.drawPos[i] = ragpose::blendOrigin(p.rig->bones[b].pivot * p.scale, r, x, p.drawRot[i], p.drawPos[i], t, turn);
        p.drawRot[i] = turn;
    }
}

// Alias interpolation moves each vertex linearly. Match its shortening about the
// joint, too, then fade it out. Keep the basis nonsingular even for a half turn.
glm::mat3 aliasCorrection(const Published& p, int b)
{
    const auto& a = p.animation;
    glm::quat   from, to;
    glm::vec3   unused;
    bonePose(*p.rig, a.from, b, from, unused);
    bonePose(*p.rig, a.to, b, to, unused);
    const glm::quat local   = glm::slerp(from, to, a.blend);
    const glm::mat3 linear  = glm::mat3_cast(from) * (1.f - a.blend) + glm::mat3_cast(to) * a.blend;
    const glm::mat3 stretch = glm::mat3_cast(glm::conjugate(local)) * linear - glm::mat3{1.f};
    return glm::mat3_cast(p.drawRot[static_cast<za::SizeT>(b)]) * stretch * (za::min(a.weight, 0.999f) * p.scale);
}

void drawnPose(int num)
{
    Published& p         = draw.pose(num);
    const int  seatIndex = CL_SeatIndex();
    if (p.drawnFrame == host_framecount && p.drawnSeat == seatIndex)
    {
        return;
    }
    p.drawnSeat      = seatIndex;
    p.drawnFrame     = host_framecount;
    p.drawLead       = glm::vec3{0.f};
    float        f   = 1.f;
    const double now = drawTime(p);
    if ((p.net || (vr_ragdoll_smooth.value != 0.f && !cl_nolerp.value)) && p.time > p.prevTime)
    {
        f = za::clamp(static_cast<float>((now - p.prevTime) / (p.time - p.prevTime)), 0.f, 1.f);
    }
    p.drawBlend = f;
    for (int b = 0; b < p.bodies; b++)
    {
        const za::SizeT i = static_cast<za::SizeT>(b);
        if (f >= 1.f || f <= 0.f)
        {
            p.drawPos[i] = f >= 1.f ? p.pos[i] : p.prevPos[i];
            p.drawRot[i] = f >= 1.f ? p.rot[i] : p.prevRot[i];
            continue;
        }
        const glm::vec3 pivot = p.rig->bones[b].pivot * p.scale;
        p.drawRot[i]          = glm::slerp(p.prevRot[i], p.rot[i], f);
        p.drawPos[i] = ragpose::blendOrigin(pivot, p.prevRot[i], p.prevPos[i], p.rot[i], p.pos[i], f, p.drawRot[i]);
    }
    if (p.drawn)
        finishAnimation(p, now);
    if (!p.rig->piece && p.trailFrame != p.drawnFrame)
    {
        p.trailFrame = p.drawnFrame; // one trail for this pose across all seat draws
        // Its limbs' ends: blood trails when flung (vr_ragdoll_blood), a corpse's or a wounded one's (not shoved down unhurt).
        for (int b = 0; b < p.bodies; b++) // (a cut-off limb's trail: its model's EF_GIB)
        {
            const Bone& bone = p.rig->bones[b];
            if (bone.joint != Joint::Loose && bone.parent >= 0 && !(p.cut & (1u << b)))
            {
                decals::limbTrail(num * maxBones + b,
                                  p.drawRot[static_cast<za::SizeT>(b)] * (bone.end * p.scale) +
                                      p.drawPos[static_cast<za::SizeT>(b)],
                                  p.bleeds);
            }
        }
    }
    if (vr_ragdoll_held_local.value != 0.f && p.heldBy)
        leadWithHands(p, f, seatIndex, hands::current());
    stretchTugArms(num, p, seatIndex);
}
} // namespace detail
namespace
{

void reportGetup()
{
    GetupWatch& g = getupWatch;
    if (g.moving > 0)
    {
        const float mean = g.sumSpeed / static_cast<float>(g.moving);
        Con_Printf(
            "knockdown: %d get-up drawn: %d frames over %.2f s, %.0f units/s, the fastest %.0f (%.1fx, frame %d), %d frames "
            "back on the one before; the animated model from frame %d (%.1fx the frames' before)\n",
            g.num,
            g.frames,
            g.lastTime - g.startTime,
            mean,
            g.maxSpeed,
            mean > 0.f ? g.maxSpeed / mean : 0.f,
            g.maxAt,
            g.backs,
            g.switchAt,
            g.switchRatio);
    }
    g = GetupWatch{};
}

// A frame of the get-up followed (vr_knockdown_debug 2), after the swaps: its vertices as drawn now.
void recordGetup()
{
    GetupWatch& g = getupWatch;
    if (g.num <= 0)
    {
        return;
    }
    if (g.num >= cl.num_entities || !svstatus::local().active || cl.mtime[0] > g.until ||
        cl.mtime[0] < g.from - 1.0) // (or a new map)
    {
        reportGetup();
        return;
    }
    entity_t* e       = &cl_entities[g.num];
    bool      swapped = false;
    for (const Swapped& s : swappedHere())
    {
        swapped = swapped || s.num == g.num;
    }
    GetupPoints& pts   = getupPoints;
    int          pose1 = 0, pose2 = 0;
    float        blend = 1.f;
    if (swapped ? !skinnedVertices(g.num, pts.now, nullptr, true) : !e->model || e->model->type != mod_alias)
    {
        return;
    }
    if (!swapped)
    {
        animatedVertices(e, pts.now, pose1, pose2, blend, true);
    }
    const double dt   = cl.time - g.lastTime;
    const bool   same = g.frames > 0 && pts.last.size() == pts.now.size() && dt > 0.0;
    if (g.frames > 0 && !same)
    {
        return; // (no time passed: a frame drawn twice)
    }
    const bool hadStep = same && pts.step.size() == pts.now.size() && g.frames > 1;
    float      step = 0.f, back = 0.f, along = 0.f;
    pts.step.resize(pts.now.size());
    for (za::SizeT v = 0; v < pts.now.size(); v++)
    {
        const glm::vec3 d = same ? pts.now[v] - pts.last[v] : glm::vec3{0.f};
        step += glm::length(d);
        if (hadStep)
        {
            back += za::max(-glm::dot(d, pts.step[v]), 0.f);
            along += glm::length(d) * glm::length(pts.step[v]);
        }
        pts.step[v] = d;
    }
    step /= static_cast<float>(za::max(static_cast<int>(pts.now.size()), 1));
    const float speed     = same ? step / static_cast<float>(dt) : 0.f;
    const float backShare = along > 1e-6f ? back / along : 0.f;
    if (g.frames == 0)
    {
        g.startTime = cl.time;
    }
    if (!swapped && g.skinned && g.switchAt < 0)
    {
        g.switchAt    = g.frames;
        g.switchRatio = g.recentSpeed > 0.f ? speed / g.recentSpeed : 0.f;
    }
    g.skinned = swapped;
    if (same)
    {
        g.sumSpeed += speed;
        g.moving++;
        if (speed > g.maxSpeed)
        {
            g.maxSpeed = speed;
            g.maxAt    = g.frames;
        }
        g.backs += backShare > 0.5f && step > 0.05f;
        g.recentSpeed = g.recentSpeed > 0.f ? g.recentSpeed + (speed - g.recentSpeed) * 0.2f : speed;
    }
    if (vr_knockdown_debug.value >= 3.f)
    {
        glm::vec3 mid{0.f};
        for (const glm::vec3& v : pts.now)
        {
            mid += v / static_cast<float>(pts.now.size());
        }
        Con_Printf(
            "knockdown: %d get-up frame %d: cl.time %.4f, %s, frame %d (poses %d..%d at %.2f), %.0f units/s, %.2f back, "
            "middle %.1f %.1f %.1f\n",
            g.num,
            g.frames,
            cl.time,
            swapped ? "ragdoll" : "animated",
            e->frame,
            pose1,
            pose2,
            blend,
            speed,
            backShare,
            mid.x,
            mid.y,
            mid.z);
    }
    pts.last   = pts.now;
    g.lastTime = cl.time;
    g.frames++;
}

} // namespace

void watchGetupImpl(int num, double from, double until)
{
    if (getupWatch.num > 0)
    {
        reportGetup();
    }
    getupWatch       = GetupWatch{};
    getupWatch.num   = num;
    getupWatch.from  = from;
    getupWatch.until = until;
    getupPoints.last.clear();
    getupPoints.step.clear();
}

namespace
{
// The skinned model ("<model>#rag") of `p`: the one found last while it still is (loaded, its data still cached, its
// name; view::viewModel's check: Mod_ClearAll, an evicted alias, a campaign switch's reused slot), else Mod_ForName's
// (which loads it again). No name built and no model-table scan per drawn ragdoll per frame.
[[nodiscard]] qmodel_t* skinnedOf(Published& p)
{
    if (p.rig->authored)
    {
        return rig2::skinnedFor(p.rig->model); // "<model>#rig2": its blended skin (made again after a rig file's edit)
    }
    const char*     base = p.rig->model->name;
    const za::SizeT len  = ZA_STRLEN(base);
    qmodel_t*       m    = p.skinned;
    if (m && !m->needload && m->type == mod_alias && Cache_Check(&m->cache) && !ZA_STRNCMP(m->name, base, len) &&
        !ZA_STRCMP(m->name + len, skinnedSuffix))
    {
        return m;
    }
    char name[MAX_QPATH];
    q_snprintf(name, sizeof(name), "%s%s", base, skinnedSuffix);
    p.skinned = Mod_ForName(name, false);
    return p.skinned;
}
// vr_debug_ragdoll_gun: ragdoll `num`'s held weapon (its loose bone) against its hand as drawn, every 0.25 s of the
// client's time: the weapon's middle from the middle of the part nearest it in the rest pose (where its hand holds it),
// beside that distance in the rest pose. The weapon follows the hand: the two stay close; it stays behind: they part.
// Not drawn with the body (hidden: no loose body made): said so.
double gunCheckNext = 0.0;
void   gunCheck(int num, const Published& p)
{
    const Rig& rig   = *p.rig;
    int        loose = -1;
    for (int b = 0; b < rig.numBones; b++)
    {
        loose = rig.bones[b].joint == Joint::Loose ? b : loose;
    }
    if (loose < 0)
    {
        return;
    }
    const auto* hdr  = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    const auto* tv   = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const auto  rest = [&](int v)
    {
        const trivertx_t& t = tv[v];
        return glm::vec3{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                         t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                         t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
    };
    glm::vec3 gunRest{0.f};
    int       gunVerts = 0;
    for (int v = 0; v < rig.numVerts; v++)
    {
        if (rig.vertBone[static_cast<za::SizeT>(v)] == loose)
        {
            gunRest += rest(v);
            gunVerts++;
        }
    }
    if (gunVerts == 0)
    {
        return;
    }
    gunRest /= static_cast<float>(gunVerts);
    int   hand  = -1;
    float handD = 1e30f;
    for (int v = 0; v < rig.numVerts; v++)
    {
        const int b = rig.vertBone[static_cast<za::SizeT>(v)];
        if (b != loose && glm::distance(rest(v), gunRest) < handD)
        {
            handD = glm::distance(rest(v), gunRest);
            hand  = b;
        }
    }
    if (hand < 0)
    {
        return;
    }
    if (loose >= p.bodies)
    {
        Con_Printf("gun: %d its %s hidden (no loose body)\n", num, rig.bones[loose].name);
        return;
    }
    za::Vector<glm::vec3>& drawn = drawScratch.skinned;
    if (!skinnedVertices(num, drawn, nullptr, true))
    {
        return;
    }
    glm::vec3 gun{0.f}, gunR{0.f}, part{0.f}, partR{0.f};
    int       partVerts = 0;
    for (int v = 0; v < rig.numVerts; v++)
    {
        const int b = rig.vertBone[static_cast<za::SizeT>(v)];
        if (b == loose)
        {
            gun += drawn[static_cast<za::SizeT>(v)];
            gunR += rest(v);
        }
        else if (b == hand)
        {
            part += drawn[static_cast<za::SizeT>(v)];
            partR += rest(v);
            partVerts++;
        }
    }
    const float n = static_cast<float>(gunVerts), m = static_cast<float>(za::max(partVerts, 1));
    Con_Printf("gun: %d its %s %.1f units from its %s (the rest pose's %.1f)\n",
               num,
               rig.bones[loose].name,
               glm::distance(gun / n, part / m),
               rig.bones[hand].name,
               glm::distance(gunR / n, partR / m) * p.scale);
}
bool drawInfoPending = false; // vr_ragdoll_draw_info: printed as the ragdolls are next swapped in (drawn)

// vr_ragdoll_draw_info: each ragdoll drawn now, the renderer's own data for it (VR_AliasInstance: its light, occlusion
// group, wounds, retro textures and lighting...) as its skinned copy beside its .mdl's in the same place: each value
// that tells them apart (the stumps' are the ragdoll's own).
void printDrawInfo()
{
    int printed = 0;
    for (const Swapped& s : swappedHere())
    {
        entity_t* e = &cl_entities[s.num];
        if (e->model != s.skinned)
        {
            continue;
        }
        vraliasinstance_t inst[2];
        for (int k = 0; k < 2; k++)
        {
            qmodel_t* m   = k == 0 ? s.original : s.skinned;
            auto*     hdr = static_cast<aliashdr_t*>(Mod_Extradata(m));
            float     matrix[16];
            for (int i = 0; i < 16; i++)
            {
                matrix[i] = i % 5 == 0 ? (k == 0 && i < 15 ? hdr->scale[i / 5] : 1.f) : 0.f; // (the .mdl's quantised steps)
            }
            e->model = m;
            VR_AliasInstance(e, matrix, hdr, 1, &inst[k]);
        }
        e->model = s.skinned;
        Con_Printf("ragdoll draw: entity %d, %s drawn as %s (look %d)\n", s.num, s.original->name, s.skinned->name, s.look);
        int differ = 0;
        for (int k = 0; k < 2; k++)
        {
            const auto*        h    = static_cast<const aliashdr_t*>(Mod_Extradata(k == 0 ? s.original : s.skinned));
            const int          skin = e->skinnum >= 0 && e->skinnum < h->numskins ? e->skinnum : 0;
            const gltexture_t* t    = h->gltextures[skin][0];
            const gltexture_t* f    = h->fbtextures[skin][0];
            Con_Printf("  %s skin %d: %s %dx%d, fullbright %s\n",
                       k == 0 ? ".mdl" : "copy",
                       skin,
                       t ? t->name : "-",
                       t ? t->width : 0,
                       t ? t->height : 0,
                       f ? f->name : "-");
        }
        const auto* h0 = static_cast<const aliashdr_t*>(Mod_Extradata(s.original));
        const auto* h1 = static_cast<const aliashdr_t*>(Mod_Extradata(s.skinned));
        if (ZA_MEMCMP(h0->gltextures, h1->gltextures, sizeof(h0->gltextures)) != 0 ||
            ZA_MEMCMP(h0->fbtextures, h1->fbtextures, sizeof(h0->fbtextures)) != 0)
        {
            differ++;
            Con_Printf("  skins: the copy's textures are not its .mdl's now\n");
        }
        const auto field = [&](const char* name, const float* a, const float* b, int n)
        {
            bool same = true;
            for (int i = 0; i < n; i++)
            {
                same = same && za::abs(a[i] - b[i]) <= 1e-4f * za::max(1.f, za::abs(a[i]));
            }
            if (same)
            {
                return;
            }
            differ++;
            Con_Printf("  %s:", name);
            for (int i = 0; i < n; i++)
            {
                Con_Printf(" %g/%g", a[i], b[i]);
            }
            Con_Printf("  (.mdl/copy)\n");
        };
#define QVR_RAG_FIELD(f) field(#f, &inst[0].f[0], &inst[1].f[0], static_cast<int>(sizeof(inst[0].f) / sizeof(float)))
        QVR_RAG_FIELD(lightdir);
        QVR_RAG_FIELD(glow);
        field("ambient", &inst[0].ambient[0][0], &inst[1].ambient[0][0], 24);
        QVR_RAG_FIELD(surface);
        QVR_RAG_FIELD(ao);
        QVR_RAG_FIELD(wound);
        QVR_RAG_FIELD(woundside);
        QVR_RAG_FIELD(retro);
        QVR_RAG_FIELD(retropart);
        QVR_RAG_FIELD(skintint);
        QVR_RAG_FIELD(skintone);
        QVR_RAG_FIELD(hotblade);
        QVR_RAG_FIELD(glove);
        QVR_RAG_FIELD(dent);
        QVR_RAG_FIELD(dentscale);
        QVR_RAG_FIELD(gloveshell);
        QVR_RAG_FIELD(stump);
        QVR_RAG_FIELD(nails);
        field("recolor", &inst[0].recolor[0][0], &inst[1].recolor[0][0], 16);
#undef QVR_RAG_FIELD
        Con_Printf("  %d of the instance's values differ (its occlusion group %g/%g, retro textures' set %g/%g)\n",
                   differ,
                   inst[0].ao[0],
                   inst[1].ao[0],
                   inst[0].retro[0],
                   inst[1].retro[0]);
        printed++;
    }
    Con_Printf("ragdoll draw: %d ragdoll(s) compared\n", printed);
}

} // namespace

void drawInfo_f()
{
    drawInfoPending = true;
}

void swapModels()
{
    const bool gunChecks = vr_debug_ragdoll_gun.value != 0.f && cl.time >= gunCheckNext;
    if (gunChecks)
    {
        gunCheckNext = cl.time + 0.25;
    }
    // split18: last frame's swaps put back first, never dropped: a splitscreen seat's client (no restore of its own
    // before it read the server, CL_ReadFromServer's was seat 1's) kept the skinned model on a frame with no update for
    // the entity, unlisted, so it was drawn in its rest pose every other frame at high frame rates
    restoreModels();
    if ((!svstatus::local().active && !netDraw.any) || cls.state != ca_connected) // (a remote server's: vr_netragdoll.cpp)
    {
        return;
    }
    recordMotion();
    for (const int num : entlists::here(ENTLIST_MODEL))
    {
        if (num >= static_cast<int>(draw.byNum.size()))
        {
            break;
        }
        Published& p = draw.pose(num);
        entity_t*  e = &cl_entities[num];
        if (!p.rig || e->model != p.rig->model)
        {
            continue; // (the client shows something else: a head, a gib, nothing yet)
        }
        qmodel_t* skinned = skinnedOf(p);
        if (!skinned || skinned->type != mod_alias)
        {
            continue;
        }
        if (!p.rig->authored)
        {
            catchUpAO(skinned, *p.rig); // (the authored rig's copy: its own, rig2::skinnedFor)
        }
        if (!p.drawn)
        {
            p.drawn = true;
            startAnimationBlend(p, e);
            if (vr_debug_ragdoll.value && !p.rig->piece)
            {
                // Its first frame drawn against what the animated model would have drawn now: the switch unseen.
                int   pose1 = 0, pose2 = 0;
                float blend = 0.f;
                animatedVertices(e, drawScratch.animated, pose1, pose2, blend);
                drawnPose(num);
                if (skinnedVertices(num, drawScratch.skinned, nullptr, true) &&
                    drawScratch.skinned.size() == drawScratch.animated.size())
                {
                    // (Its drawn vertices: not a hidden bone's, collapsed in both: the shotgun he dropped.)
                    float                      sum = 0.f, most = 0.f;
                    int                        n = 0;
                    za::Array<float, maxBones> boneMost{}; // (each bone's worst: which part the switch shows)
                    for (za::SizeT i = 0; i < drawScratch.skinned.size(); i++)
                    {
                        if (p.rig->vertBone[i] >= p.bodies || (p.cut & (1u << p.rig->vertBone[i])))
                        {
                            continue;
                        }
                        const float d = glm::distance(drawScratch.skinned[i], drawScratch.animated[i]);
                        sum += d * d;
                        most                         = za::max(most, d);
                        boneMost[p.rig->vertBone[i]] = za::max(boneMost[p.rig->vertBone[i]], d);
                        n++;
                    }
                    int worst = 0;
                    for (int b = 0; b < p.rig->numBones && b < maxBones; b++)
                    {
                        worst = boneMost[static_cast<za::SizeT>(b)] > boneMost[static_cast<za::SizeT>(worst)] ? b : worst;
                    }
                    Con_Printf(
                        "ragdoll: %d first drawn: the animated mesh (poses %d..%d at %.2f, frame %d) to the ragdoll's: "
                        "%.2f units rms, %.2f at most (%d vertices; the most on %s)\n",
                        num,
                        pose1,
                        pose2,
                        blend,
                        e->frame,
                        za::sqrt(sum / static_cast<float>(za::max(n, 1))),
                        most,
                        n,
                        p.rig->bones[worst].name);
                }
            }
        }
        drawnPose(num);
        if (gunChecks)
        {
            gunCheck(num, p);
        }
        trackPose(e);
        Swapped s;
        s.num                    = num;
        s.original               = e->model;
        s.previousPose           = e->previouspose;
        s.currentPose            = e->currentpose;
        s.lerpStart              = e->lerpstart;
        s.lerpTime               = e->lerptime;
        s.lerpFlags              = e->lerpflags;
        s.skinned                = skinned;
        s.ref                    = p.rig->piece ? glm::vec3{0.f} : p.drawPos[0];
        s.piece                  = p.rig->piece;
        s.bones                  = p.rig->numBones;
        const za::U32 viewHidden = num == hiddenHeadNum[CL_SeatIndex()] ? headBones(*p.rig)
                                                                        : 0u; // (the death view's camera in it)
        for (int b = 0; b < s.bones; b++)
        {
            // (A hidden bone: all its vertices at the pelvis, its triangles gone; a cut-off one's at the neck.)
            const bool cut   = b < p.bodies && (p.cut & (1u << b)) && !(viewHidden & (1u << b));
            const bool shown = b < p.bodies && !cut && !(viewHidden & (1u << b));
            glm::mat3  r     = shown ? glm::mat3_cast(p.drawRot[static_cast<za::SizeT>(b)]) * p.scale : glm::mat3{0.f};
            glm::vec3  t     = shown ? p.drawPos[static_cast<za::SizeT>(b)] - s.ref : glm::vec3{0.f};
            if (shown && p.animation.weight > 0.f)
            {
                const glm::mat3 d = aliasCorrection(p, b);
                r += d;
                t -= d * p.rig->bones[b].pivot;
            }
            if (cut)
            {
                const Neck n = neckOf(*p.rig, p.cut, p.scale, b, p.drawRot.data(), p.drawPos.data());
                r            = glm::mat3_cast(n.rot) * (p.scale * neckShrink);
                t            = n.at - r * n.pivot - s.ref;
            }
            if (s.piece) // (in the entity's own space: where it is drawn, a hand's or a blade's place too)
            {
                glm::quat rot;
                glm::vec3 pos;
                (void)piecePart(num, e->frame, b, rot, pos);
                r = glm::mat3_cast(rot);
                t = pos / p.scale;
            }
            float* out = &s.skin[static_cast<za::SizeT>(b * 12)];
            for (int row = 0; row < 3; row++)
            {
                out[row * 4 + 0] = r[0][row];
                out[row * 4 + 1] = r[1][row];
                out[row * 4 + 2] = r[2][row];
                out[row * 4 + 3] = t[row];
            }
        }
        s.look  = za::clamp(static_cast<int>(vr_debug_ragdoll_look.value), 0, 3);
        s.frame = e->frame;
        s.alpha = e->alpha;
        if (s.look == 1)
        {
            // Its skinned model in its rest pose (every bone's matrix the identity) at the entity's own matrix
            // (drawMatrix: none): where the .mdl's pose 0 is drawn (look 2).
            for (int b = 0; b < s.bones; b++)
            {
                for (int i = 0; i < 12; i++)
                {
                    s.skin[static_cast<za::SizeT>(b * 12 + i)] = i % 5 == 0 ? 1.f : 0.f;
                }
            }
        }
        // questopt5-10: its pose's serial, a new one whenever the matrices differ from the last drawn (a still body
        // keeps its own: the renderer keeps its posed box, R_AliasPosedBox)
        const za::SizeT skinBytes = static_cast<za::SizeT>(s.bones) * 12 * sizeof(float);
        if (s.bones != p.lastBones || ZA_MEMCMP(s.skin.data(), p.lastSkin.data(), skinBytes) != 0)
        {
            p.poseSerial = VR_NewPoseSerial();
            p.lastBones  = s.bones;
            ZA_MEMCPY(p.lastSkin.data(), s.skin.data(), skinBytes);
        }
        s.serial = p.poseSerial;
        if (s.look >= 2)
        {
            // The .mdl itself in pose 0 (frame 0, no lerp), or nothing drawn (3): the look to compare with.
            e->frame        = 0;
            e->previouspose = e->currentpose = 0;
            e->lerpflags |= LERP_RESETANIM;
            e->alpha = s.look == 3 ? static_cast<byte>(ENTALPHA_ZERO) : e->alpha;
            swappedHere().pushBack(s);
            continue;
        }
        e->model        = skinned;
        e->previouspose = e->currentpose = 0; // (its one pose: no lerp from the corpse's)
        e->lerpflags &= static_cast<byte>(~(LERP_RESETANIM | LERP_RESETANIM2));
        swappedHere().pushBack(s);
    }
    recordGetup();
    if (drawInfoPending)
    {
        drawInfoPending = false;
        printDrawInfo();
    }
}

#ifdef QVR_TRACY
void tracyPlots()
{
    int count = 0, bodies = 0;
    for (const auto& p : draw.poses)
        if (p.rig)
        {
            ++count;
            bodies += p.bodies;
        }
    VR_TracyPlot("Published ragdolls", count);
    VR_TracyPlot("Published ragdoll bodies", bodies);
}
#endif
qmodel_t* ownModel(const entity_t& e)
{
    const Swapped* s = swappedOf(&e);
    return s && e.model == s->skinned ? s->original : e.model;
}

void restoreModels()
{
    for (const Swapped& s : swappedHere())
    {
        entity_t* e = &cl_entities[s.num];
        if (s.look >= 2 && e->model == s.original)
        {
            e->frame        = s.frame;
            e->alpha        = s.alpha;
            e->previouspose = s.previousPose;
            e->currentpose  = s.currentPose;
            e->lerpstart    = s.lerpStart;
            e->lerptime     = s.lerpTime;
            e->lerpflags    = s.lerpFlags;
        }
        else if (e->model == s.skinned)
        {
            e->model        = s.original;
            e->previouspose = s.previousPose;
            e->currentpose  = s.currentPose;
            e->lerpstart    = s.lerpStart;
            e->lerptime     = s.lerpTime;
            e->lerpflags    = s.lerpFlags;
        }
    }
    swappedHere().clear();
}

const qmodel_t* sourceModel(const entity_t* e)
{
    const Swapped* s = swappedOf(e);
    return s && e->model == s->skinned ? s->original : nullptr;
}

int bonePoses(const entity_t* e, const float** matrices, za::U32* serial)
{
    const Swapped* s = swappedOf(e);
    if (!s || e->model != s->skinned)
    {
        return 0;
    }
    if (matrices)
    {
        *matrices = s->skin.data();
    }
    if (serial)
    {
        *serial = s->serial;
    }
    return s->bones;
}

void stumpLook(const entity_t* e, float out[4])
{
    const Swapped* s = swappedOf(e);
    stumpLook(s && e->model == s->skinned ? s->num : -1, out);
}

const Rig* stumpLook(int num, float out[4])
{
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (!published(num))
    {
        return nullptr;
    }
    const Published& p = draw.pose(num);
    if (!p.cut)
    {
        return nullptr;
    }
    // Each cut bone's thickness at its cut: its rest vertices' mean distance from its axis, over the third of it by its
    // joint (the parent's ring the cone closes; StumpFlesh in shaders/alias/functions.glsl). Their mean, a little past it.
    za::U32 bits = 0;
    float   sum  = 0.f;
    int     n    = 0;
    for (int b = 0; b < za::min(p.bodies, 24); b++)
    {
        if (!(p.cut & (1u << b)))
        {
            continue;
        }
        bits |= 1u << b;
        const Bone&     bone  = p.rig->bones[b];
        const glm::vec3 along = bone.end - bone.pivot;
        const float     len   = glm::length(along);
        float           r     = 0.f;
        int             k     = 0;
        if (len > 1e-3f)
        {
            const glm::vec3 axis = along / len;
            for (const glm::vec3& q : bone.points)
            {
                const float t = glm::dot(q - bone.pivot, axis);
                if (t >= 0.f && t <= len * 0.35f)
                {
                    r += glm::length(q - bone.pivot - axis * t);
                    k++;
                }
            }
        }
        sum += k > 0 ? r / static_cast<float>(k) : za::max(bone.capsule, len * 0.25f);
        n++;
    }
    out[0] = static_cast<float>(bits);
    out[1] = za::max(stumpReach * sum / static_cast<float>(za::max(n, 1)) * p.scale, 0.5f);
    return p.rig;
}

bool drawnBox(const entity_t* e, glm::vec3& centre, glm::vec3 axes[3], glm::vec3& half)
{
    const Swapped* s = swappedOf(e);
    if (!s || e->model != s->skinned || s->look == 1 || s->num >= static_cast<int>(draw.byNum.size()))
    {
        return false; // (vr_debug_ragdoll_look 1: drawn at rest where the entity stands, its .mdl's frame box)
    }
    const Published& p = draw.pose(s->num);
    if (!p.rig || p.bodies <= 0)
    {
        return false;
    }
    // Its bones' ends as drawn, each with its capsule's radius (its thickness; a quarter of its length without one).
    za::Array<glm::vec4, maxBones * 2> points{};
    int                                n = 0;
    glm::vec3                          mid{0.f};
    for (int b = 0; b < p.bodies && b < p.rig->numBones; b++)
    {
        if (p.cut & (1u << b))
        {
            continue;
        }
        const Bone&      bone = p.rig->bones[b];
        const glm::quat& r    = p.drawRot[static_cast<za::SizeT>(b)];
        const glm::vec3& t    = p.drawPos[static_cast<za::SizeT>(b)];
        const float radius = (bone.capsule > 0.f ? bone.capsule : 0.25f * glm::distance(bone.pivot, bone.end)) * p.scale;
        for (const glm::vec3& at : {bone.pivot, bone.end})
        {
            const glm::vec3 w                   = r * (at * p.scale) + t;
            points[static_cast<za::SizeT>(n++)] = glm::vec4{w, radius};
            mid += w;
        }
    }
    if (n < 2)
    {
        return false;
    }
    mid /= static_cast<float>(n);
    // Its length: from the end farthest from its middle to the end farthest from that; then across it, level, and up.
    const auto farthest = [&](const glm::vec3& from)
    {
        int best = 0;
        for (int i = 1; i < n; i++)
        {
            best = glm::distance(glm::vec3{points[static_cast<za::SizeT>(i)]}, from) >
                           glm::distance(glm::vec3{points[static_cast<za::SizeT>(best)]}, from)
                       ? i
                       : best;
        }
        return glm::vec3{points[static_cast<za::SizeT>(best)]};
    };
    const glm::vec3 a = farthest(mid), b = farthest(a);
    glm::vec3       length = b - a;
    length.z = 0.f; // (level: a body lying or slumped is long along the floor; the box stands on it as the monster's)
    axes[0]  = glm::length(length) > 1e-3f ? glm::normalize(length) : glm::vec3{1.f, 0.f, 0.f};
    axes[2]  = glm::vec3{0.f, 0.f, 1.f};
    axes[1]  = glm::cross(axes[2], axes[0]);
    glm::vec3 lo{1e30f}, hi{-1e30f};
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 w{points[static_cast<za::SizeT>(i)]};
        for (int k = 0; k < 3; k++)
        {
            const float d = glm::dot(w - mid, axes[k]);
            lo[k]         = za::min(lo[k], d - points[static_cast<za::SizeT>(i)].w);
            hi[k]         = za::max(hi[k], d + points[static_cast<za::SizeT>(i)].w);
        }
    }
    centre = mid + axes[0] * ((lo[0] + hi[0]) * 0.5f) + axes[1] * ((lo[1] + hi[1]) * 0.5f) +
             axes[2] * ((lo[2] + hi[2]) * 0.5f);
    half   = (hi - lo) * 0.5f;
    return true;
}

bool drawMatrix(const entity_t* e, float matrix[16])
{
    const Swapped* s = swappedOf(e);
    if (!s || e->model != s->skinned || s->look == 1 || s->piece)
    {
        return false; // (a cut-off limb's and) (vr_debug_ragdoll_look 1: the entity's own matrix)
    }
    for (int i = 0; i < 16; i++)
    {
        matrix[i] = i % 5 == 0 ? 1.f : 0.f;
    }
    matrix[12] = s->ref.x;
    matrix[13] = s->ref.y;
    matrix[14] = s->ref.z;
    return true;
}

bool skinnedVertices(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, bool drawn, const za::Vector<int>* only)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.pose(num).rig)
    {
        return false;
    }
    const Published& p       = draw.pose(num);
    const bool       asDrawn = drawn && p.drawnSeat == CL_SeatIndex() && p.drawnFrame >= 0 &&
                               host_framecount - p.drawnFrame <= 1; // (this frame's or the last's)
    const auto&      rots    = asDrawn ? p.drawRot : p.rot;
    const auto&      poss    = asDrawn ? p.drawPos : p.pos;
    const NetPose    pose{p.rig, p.bodies, p.cut, p.bleeds, p.scale, p.time, rots.data(), poss.data()};
    if (asDrawn && p.animation.weight > 0.f)
    {
        za::Array<glm::mat3, maxBones> correction;
        for (int b = 0; b < p.bodies; ++b)
            correction[static_cast<za::SizeT>(b)] = aliasCorrection(p, b);
        return skin(pose, out, normals, correction.data(), only);
    }
    return skin(pose, out, normals, nullptr, only);
}

bool drawnBleeds(int num)
{
    return num >= 0 && num < static_cast<int>(draw.byNum.size()) && draw.pose(num).rig && draw.pose(num).bleeds;
}

bool drawnPart(int num, int part, glm::quat& rot, glm::vec3& pos, float& scale, const Rig** rig)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.pose(num).rig || part < 0 ||
        part >= draw.pose(num).bodies)
    {
        return false;
    }
    // As drawn this frame (drawnPose: between the steps, moved with the holding hands; made now if not drawn yet).
    drawnPose(num);
    const Published& p = draw.pose(num);
    if (rig)
    {
        *rig = p.rig;
    }
    rot   = p.drawRot[static_cast<za::SizeT>(part)];
    pos   = p.drawPos[static_cast<za::SizeT>(part)];
    scale = p.scale;
    return true;
}

bool piecePart(int num, int root, int part, glm::quat& rot, glm::vec3& pos)
{
    rot = glm::quat{1.f, 0.f, 0.f, 0.f};
    pos = glm::vec3{0.f};
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()))
    {
        return false;
    }
    const Published& p = draw.pose(num);
    if (!p.rig || !p.rig->piece || root < 0 || root >= p.bodies || part < 0 || part >= p.bodies)
    {
        return false;
    }
    drawnPose(num);
    const glm::quat back = glm::inverse(p.drawRot[static_cast<za::SizeT>(root)]);
    rot                  = glm::normalize(back * p.drawRot[static_cast<za::SizeT>(part)]);
    pos                  = back * (p.drawPos[static_cast<za::SizeT>(part)] - p.drawPos[static_cast<za::SizeT>(root)]);
    return true;
}

bool pieceMesh(const entity_t& e, int& num, int& serial, const qmodel_t*& model, za::Vector<grasp::Triangle>* out)
{
    num = numOf(&e);
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()))
    {
        return false;
    }
    Published& p = draw.pose(num);
    if (!p.rig || !p.rig->piece || e.frame < 0 || e.frame >= p.bodies)
    {
        return false;
    }
    za::Array<glm::quat, maxBones> rot{};
    za::Array<glm::vec3, maxBones> pos{};
    float same = 1.f, still = 1.f; // (|dot| of the most turned part since the mesh, since a step)
    for (int b = 0; b < p.bodies; b++)
    {
        const auto i = static_cast<za::SizeT>(b);
        (void)piecePart(num, e.frame, b, rot[i], pos[i]);
        same  = za::min(same, za::fabs(glm::dot(rot[i], p.meshRot[i])));
        still = za::min(still, za::fabs(glm::dot(p.rot[i], p.prevRot[i])));
    }
    const float far = 0.98481f, near = 0.99939f, rest = 0.99999f; // (the cosines of half of 20, 4 and 0.5 degrees)
    if (!p.meshSerial || p.meshRoot != e.frame || same < far || (same < near && still > rest))
    {
        p.meshRot  = rot;
        p.meshRoot = e.frame;
        p.meshSerial++;
    }
    serial = p.meshSerial;
    model  = p.rig->model;
    if (out)
    {
        const auto*     hdr     = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
        const auto*     base    = reinterpret_cast<const byte*>(hdr);
        const auto*     mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
        const auto*     indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
        const glm::vec3 size{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
        const glm::vec3 from{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
        mdldequant::prepare(model);
        const auto vertex = [&](int i)
        {
            const int          v = mesh[indexes[i]].vertindex;
            const glm::vec3    r = mdldequant::poseVertex(hdr, 0, v) * size + from;
            const VertWeights& w = p.rig->weights[static_cast<za::SizeT>(v)];
            glm::vec3          at{0.f};
            for (int k = 0; k < w.n; k++)
            {
                at += w.w[k] * (rot[w.bone[k]] * r + pos[w.bone[k]] / p.scale);
            }
            return (at - from) / size; // (raw, as a model's own vertices)
        };
        out->clear();
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
        {
            out->pushBack({{vertex(i), vertex(i + 1), vertex(i + 2)}});
        }
    }
    return true;
}

bool drawnTugStretchImpl(int num, int hand, float& factor, float& gap, float& gapWithout)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.pose(num).rig || hand < 0 || hand > 1)
    {
        return false;
    }
    drawnPose(num);
    const Published& p = draw.pose(num);
    factor             = p.tugK[hand];
    gap                = p.tugGap[hand];
    gapWithout         = p.tugGap0[hand];
    return true;
}

bool partShown(int num, int part)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()))
    {
        return false;
    }
    const Published& p = draw.pose(num);
    return p.rig && part >= 0 && part < p.bodies && !(p.cut & (1u << part));
}

void boneTriangles(const Rig& rig, int bone, za::Vector<glm::vec3>& out)
{
    out.clear();
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    if (!hdr || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc)
    {
        return;
    }
    const auto* tv = reinterpret_cast<const trivertx_t*>(
        reinterpret_cast<const byte*>(hdr) + hdr->vertexes); // the rest pose (0)
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        int  c[3];
        bool on = false;
        for (int k = 0; k < 3; k++)
        {
            c[k] = desc[idx[i + k]].vertindex;
            on   = on || (c[k] < rig.numVerts && rig.vertBone[static_cast<za::SizeT>(c[k])] == bone);
        }
        if (!on || c[0] == c[1] || c[1] == c[2] || c[0] == c[2])
        {
            continue;
        }
        for (const int v : c)
        {
            const trivertx_t& t = tv[v];
            out.pushBack(glm::vec3{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                                   t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                                   t.v[2] * hdr->scale[2] + hdr->scale_origin[2]});
        }
    }
}

void hideHeadOf(int num)
{
    hiddenHeadNum[CL_SeatIndex()] = num;
}

bool headHidden(int num)
{
    return num > 0 && num == hiddenHeadNum[CL_SeatIndex()];
}

} // namespace qvr::ragdoll

// ----------------------------------------------------------------------------
// The skinned model ("<model>#rag"), made as Mod_LoadModel loads it: the .mdl's rest pose as a skeletal (IQM-style)
// mesh, each vertex on its bone, the bones' bind pose the rest pose itself; every frame shows its one pose. The skins
// are the .mdl's (its textures, not copies).
extern "C" int VR_SyntheticModel(qmodel_t* mod)
{
    if (rig2::makeSkinnedModel(mod))
    {
        return true; // "<model>#rig2": the authored rig's skinned body (vr_rig2.cpp)
    }
    if (shoulderjoin::makeModel(mod))
    {
        return true; // "<body>#shoulder": the player body's shoulder joins (vr_shoulderjoin.cpp)
    }
    if (agarmor::makeModel(mod))
    {
        return true; // "<model>#armor": its armour shells (vr_agarmor.cpp)
    }
    const za::SizeT len = ZA_STRLEN(mod->name), suffix = ZA_STRLEN(skinnedSuffix);
    if (len <= suffix || !modelmeta::has(mod, modelmeta::Trait::Ragdoll))
    {
        return false;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, mod->name, za::min(sizeof(base), len - suffix + 1));
    qmodel_t*  src = Mod_ForName(base, false);
    const Rig* rig = src ? ragdoll::derivedRigFor(src) : nullptr;
    if (src && !rig)
    {
        rig = ragdoll::limbRigFor(src); // (a cut-off limb's)
    }
    // (an authored rig's ragdoll: "#rig2", vr_rig2.cpp)
    if (!rig)
    {
        return false;
    }
    const auto* sh       = static_cast<const aliashdr_t*>(Mod_Extradata(src));
    const int   numVerts = sh->numverts_vbo, numIndexes = sh->numindexes, numBones = rig->numBones,
                numFrames = za::max(sh->numframes, 1);

    const int       start   = Hunk_LowMark();
    const za::SizeT hdrSize = sizeof(aliashdr_t) + sizeof(maliasframedesc_t) * static_cast<za::SizeT>(numFrames - 1);
    auto*           hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(hdrSize)));
    auto*           bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numBones));
    auto*           bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*           poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*           verts   = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    auto* indexes = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));

    hdr->ident    = sh->ident;
    hdr->version  = sh->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = sh->boundingradius;
    hdr->numskins                                 = sh->numskins;
    hdr->skinwidth                                = sh->skinwidth;
    hdr->skinheight                               = sh->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = sh->numtris;
    hdr->numframes                                = numFrames;
    hdr->synctype                                 = sh->synctype;
    hdr->flags                                    = sh->flags;
    hdr->size                                     = sh->size;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numBones;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    for (int f = 0; f < numFrames; f++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): numframes >= 1 (Mod_LoadAliasModel's)
        hdr->frames[f]           = sh->frames[za::min(f, sh->numframes - 1)];
        hdr->frames[f].firstpose = 0;
        hdr->frames[f].numposes  = 1;
    }
    ZA_MEMCPY(hdr->gltextures, sh->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, sh->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the source's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = sh->texels[i]
                             ? reinterpret_cast<const byte*>(sh) + sh->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    for (int b = 0; b < numBones; b++)
    {
        q_strlcpy(bones[b].name, rig->bones[b].name, sizeof(bones[b].name));
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    mdldequant::prepare(src); // (its dequantised offsets now if it isn't drawn yet: restVertex)
    for (int v = 0; v < numVerts; v++)
    {
        iqmvert_t& o = verts[v];
        // Shaded as the .mdl's rest pose is drawn (its dequantised place, its smoothed normal), as the monster was alive.
        signed char n[3];
        mdldequant::restVertex(sh, v, o.xyz, n);
        for (int i = 0; i < 3; i++)
        {
            o.norm[i] = static_cast<za::I8>(n[i]);
        }
        o.norm[3] = 0;
        o.st[0] = (static_cast<float>(desc[v].st[0]) + 0.5f) / static_cast<float>(TexMgr_PadConditional(sh->skinwidth));
        o.st[1] = (static_cast<float>(desc[v].st[1]) + 0.5f) / static_cast<float>(TexMgr_PadConditional(sh->skinheight));
        o.weight[0] = 255;
        o.weight[1] = o.weight[2] = o.weight[3] = 0;
        o.idx[0]                                = rig->vertBone[desc[v].vertindex];
        o.idx[1] = o.idx[2] = o.idx[3] = 0;
        if (rig->piece)
        {
            const ragdoll::VertWeights& w    = rig->weights[desc[v].vertindex];
            int                         left = 255;
            for (int i = w.n - 1; i >= 0; i--) // (the heaviest has what rounding leaves)
            {
                o.idx[i]    = w.bone[i];
                o.weight[i] = static_cast<byte>(i == 0 ? left : za::min(left, static_cast<int>(w.w[i] * 255.f + 0.5f)));
                left -= o.weight[i];
            }
        }
    }
    (void)fillAO(*rig, verts, numVerts); // (else later: catchUpAO)
    ZA_MEMCPY(indexes,
              reinterpret_cast<const byte*>(sh) + sh->indexes,
              sizeof(unsigned short) * static_cast<za::SizeT>(numIndexes));
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(indexes) - reinterpret_cast<byte*>(hdr);

    if (mod->meshvbo.id)
    {
        RMesh_DeleteVertexBuffer(mod); // (made again: its cache was given back)
    }
    RMesh_LoadVertexBuffer(mod, hdr);
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = numFrames;
    mod->synctype  = src->synctype;
    mod->flags     = src->flags;
    mod->path_id   = src->path_id;
    // Its bounds: everything it can reach lying about (the renderer doesn't cull a posed entity by them).
    for (int i = 0; i < 3; i++)
    {
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -64.f;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = 64.f;
    }
    Hunk_MoveToCache(start, &mod->cache, hdr, mod->name); // its hunk blocks, without a copy (archive/ROUND25.md, "nohunk")
    Con_DPrintf("ragdoll: %s made (%d vertices, %d bones)\n", mod->name, numVerts, numBones);
    return true;
}

void qvr::netrag::swapFrame(const SeatCtx& ctx)
{
    netrag::clientFrame(ctx); // (a remote server's ragdolls: their poses around this frame's clock, vr_netragdoll.cpp)
    ragdoll::swapModels();    // (the authored rig's: VR_Rig2Swap, after the armed ones' arms are solved)
    netrag::logFrame(ctx);    // (vr_mp_bodylog)
    rig2::advanceLerps();     // (the live grunts' frame lerps, as drawing their .mdl would)
}

extern "C" void VR_Rig2Swap(void)
{
    rig2::liveAll();      // (the live grunts not drawn by their arms' solve, vr_rig2_game.cpp)
    agarmor::benchPose(); // (vr_agarmor_bend: the armoured bodies' elbows and knees bent, debug)
    rig2::swapModels();   // (and the Rig Studio's subject on the authored rig: vr_rig2.cpp)
    agarmor::relink();    // (their armour, drawn with their bones: vr_agarmor.cpp)
}

extern "C" void VR_Rig2Restore(void)
{
    rig2::restoreModels(); // (once drawn: code between frames, the console's, the Rig Studio's, sees their own models)
    rig2::motionSample();  // (vr_rig2_motion_test: the meshes as just drawn)
}

extern "C" void VR_RagdollRestore(void)
{
    ragdoll::restoreModels();
    rig2::restoreModels();
}
