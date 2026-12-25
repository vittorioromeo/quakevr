#include "q_types.h"
#include "edict.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "mathlib.h"
#include "glquake.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "vr_rigpose.hpp"
// vr_drawnpose.cpp -- where an entity's body is drawn now (vr_drawnpose.hpp).

#include "vr_drawnpose.hpp"
#include "vr_hitreact.hpp"
#include "vr_hitreact_internal.hpp"
#include "glm/fwd.hpp"
#include "vr_api_render.h"
#include "vr_mem.hpp"
#include "vr_ragdoll.hpp"
#include "vr_render.hpp"
#include "vr_rig2.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"


#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace qvr::drawnpose
{

namespace
{

[[nodiscard]] bool visibleEntity(int num)
{
    return cls.state == ca_connected && cl_entities && num > 0 && num < cl.num_entities;
}

// Where client entity `num` alive on the authored rig is drawn: its model space (the bones', the skinned copy's) to the
// world (its move's lerp; as vr_modelcollide.cpp places its skinned copy: the copy's scale 1, its origin 0). False: no
// model, or a degenerate one.
[[nodiscard]] bool livePlacement(int num, glm::mat4& m)
{
    const entity_t& e = cl_entities[num];
    if (!e.model)
    {
        return false;
    }
    float           yaw = 0.f;
    const glm::vec3 o   = hitreact_detail::drawnOrigin(&e, &yaw);
    float           m16[16];
    vec3_t          origin{o.x, o.y, o.z}, angles{e.angles[0], yaw, e.angles[2]};
    R_EntityMatrix(m16, origin, angles, e.scale);
    VR_AliasPreTransform(&e, m16);
    VR_AliasPostTransform(&e, m16);
    m = glm::make_mat4(m16);
    const glm::mat3 a{m};
    return glm::length(a[0]) >= 1e-6f && glm::determinant(a) > 0.f;
}

// armedMesh's results by entity (the main thread: the server's QC and the client's frame): what made them (rig2::liveKey's
// publish and rig generation, the placement) and the world vertices (normals: when they were asked for). A frame asks
// for the same armed humanoid's body many times (each melee sweep's line, each shot, the arms' checks: archive/PERF_1102.md).
struct MeshKey
{
    int                num{0};
    za::U32            serial{0};
    int                generation{-1};
    glm::mat4          m{1.f};
    [[nodiscard]] bool operator==(const MeshKey& o) const
    {
        return num == o.num && serial == o.serial && generation == o.generation && !ZA_MEMCMP(&m, &o.m, sizeof(m));
    }
};
struct MeshMemo
{
    MeshKey               key;
    bool                  hasNormals{false};
    za::U32               build{0}; // (armedMesh's `build`: lastBuild when made)
    za::Vector<glm::vec3> pos, nor;
};
[[nodiscard]] za::SizeT heldBytes(const MeshMemo& x) // (vr_mem.hpp)
{
    return mem::heldBytes(x.pos) + mem::heldBytes(x.nor);
}
struct ArmedMeshes
{
    za::Vector<MeshMemo> memos; // (one an entity: its last)
    auto                 members()
    {
        return mem::list(memos);
    }
};
// seat-shared: a cache of the shared models (and its counter, its scratch)
mem::Cache<ArmedMeshes> armedMeshes{"drawn pose armed meshes", mem::MapChange | mem::ModelReload};
constexpr za::SizeT     maxMeshMemos = 256; // (past it: all begun again)
// seat-shared: a cache of the shared models (and its counter, its scratch)
za::U32 lastBuild = 0; // the memos' makings counted (never 0 again: a wrap skips it)
// A body made with no key (rig2::liveKey: none): made here, the caller copies it or reads it until the next call.
struct UnkeyedMesh
{
    za::Vector<glm::vec3> pos, nor;
    auto                  members()
    {
        return mem::list(pos, nor);
    }
};
// seat-shared: a cache of the shared models (and its counter, its scratch)
mem::Scratch<UnkeyedMesh> unkeyedMesh{"drawn pose unkeyed mesh"};

// armedBox's by entity number: a body's sure box (world) as published and placed (its key; asked for by every line).
struct BoxMemo
{
    MeshKey   key;
    bool      ok{false};
    glm::vec3 lo{0.f}, hi{0.f};
    za::SizeT count{0};
};
struct ArmedBoxes
{
    za::Vector<BoxMemo> byNum;
    auto                members()
    {
        return mem::list(byNum);
    }
};
// seat-shared: a cache of the shared models
mem::Cache<ArmedBoxes> armedBoxes{"drawn pose armed boxes", mem::MapChange | mem::ModelReload};

// Whether entity num is drawn as armedMesh says: an armed humanoid alive (armedBody's first part).
[[nodiscard]] bool armedAlive(int num);

// Whether entity num is drawn as armedMesh says (an armed humanoid alive on the authored rig); `memo`: its body made
// already for this publish and placement (a frame's melee sweeps, shots and arm checks ask for the same body dozens of
// times: the same vertices again), else null; `keyed`: whether `key` may keep it.
[[nodiscard]] bool armedBody(int num, bool normals, MeshKey& key, bool& keyed, const MeshMemo*& memo);

// Entity num's body as armedMesh makes it: the memo's (made into it if not yet), else unkeyedMesh's. False: none.
[[nodiscard]] bool armedVertices(int                           num,
                                 bool                          normals,
                                 const za::Vector<glm::vec3>*& pos,
                                 const za::Vector<glm::vec3>*& nor,
                                 za::U32&                      build);
} // namespace

static za::U32 newBuild()
{
    lastBuild = lastBuild + 1u == 0u ? 1u : lastBuild + 1u;
    return lastBuild;
}

Source boneImpl(int num, int b, rigpose::Rigid& out, float& scale)
{
    if (!visibleEntity(num) || b < 0)
    {
        return Source::None;
    }
    // A ragdoll (dead, or an active one: a stagger, a shove's fall, a tug): its part as drawn.
    if (glm::quat rot; ragdoll::drawnPart(num, b, rot, out.pos, scale))
    {
        out.rot = rot;
        return Source::Ragdoll;
    }
    // Alive on the authored rig: its bone as last drawn (model space), placed as the client draws the entity.
    glm::quat brot;
    glm::vec3 bpos;
    glm::mat4 m;
    if (!rig2::drawnBone(num, b, brot, bpos) || !livePlacement(num, m))
    {
        return Source::None;
    }
    const glm::mat3 a{m};
    const float     s = glm::length(a[0]);
    out.rot           = glm::normalize(glm::quat_cast(a * (1.f / s)) * brot);
    out.pos           = a * bpos + glm::vec3{m[3]};
    scale             = s;
    return Source::Live;
}

bool seenImpl(int num, Seen& out)
{
    out                = Seen{};
    const entity_t* at = visibleEntity(num) ? &cl_entities[num] : nullptr;
    if (!at || !at->model)
    {
        return false;
    }
    const entity_t& e = *at;
    render::drawnPlace(e, out.origin, out.angles);
    const qmodel_t* live = rig2::sourceModel(&e);
    const qmodel_t* dead = ragdoll::sourceModel(&e);
    const auto*     rig  = e.model->type == mod_alias
                               ? ragdoll::rigFor(const_cast<qmodel_t*>(live   ? live
                                                                       : dead ? dead
                                                                              : e.model))
                               : nullptr;
    if (!rig)
    {
        return true;
    }
    const auto named = [rig](const char* name)
    {
        for (int b = 0; b < rig->numBones; b++)
        {
            if (!ZA_STRCMP(rig->bones[b].name, name))
            {
                return b;
            }
        }
        return -1;
    };
    const int      head = rig->head >= 0 ? rig->head : named("head");
    rigpose::Rigid h;
    float          scale = 1.f;
    if (head < 0 || boneImpl(num, head, h, scale) == Source::None ||
        boneImpl(num, named("chest"), out.chest, scale) == Source::None)
    {
        return true;
    }
    out.body = true;
    if (const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(live ? live : e.model)));
        hdr && e.frame >= 0 && e.frame < hdr->numframes)
    {
        q_strlcpy(out.frame, hdr->frames[e.frame].name, sizeof(out.frame));
    }
    out.headAt   = h.pos + h.rot * (scale * 0.5f * (rig->bones[head].pivot + rig->bones[head].end));
    out.headFw   = h.rot * glm::vec3{1.f, 0.f, 0.f};
    out.headLeft = h.rot * glm::vec3{0.f, 1.f, 0.f};
    out.feet     = true;
    if (rig2::LegsOff legs; rig2::legsOff(num, legs))
    {
        out.legsOff = legs.most;
        out.from    = legs.from;
        out.to      = legs.to;
    }
    for (int side = 0; side < 2; side++)
    {
        const int      foot  = named(side == 0 ? "foot_r" : "foot_l");
        const int      thigh = named(side == 0 ? "thigh_r" : "thigh_l"), shin = named(side == 0 ? "shin_r" : "shin_l");
        rigpose::Rigid f, t, s;
        if (foot < 0 || rig->bones[foot].points.empty() || boneImpl(num, foot, f, scale) == Source::None ||
            boneImpl(num, thigh, t, scale) == Source::None || boneImpl(num, shin, s, scale) == Source::None)
        {
            out.feet = false;
            break;
        }
        glm::vec3 lo = rig->bones[foot].points[0], hi = lo;
        for (const glm::vec3& p : rig->bones[foot].points)
        {
            lo = glm::min(lo, p);
            hi = glm::max(hi, p);
        }
        out.sole[side]  = f.pos + f.rot * (scale * glm::vec3{0.5f * (lo.x + hi.x), 0.5f * (lo.y + hi.y), lo.z});
        out.hip[side]   = t.pos + t.rot * (scale * rig->bones[thigh].pivot);
        out.knee[side]  = s.pos + s.rot * (scale * rig->bones[shin].pivot);
        out.ankle[side] = f.pos + f.rot * (scale * rig->bones[foot].pivot);
    }
    return true;
}

bool armedMeshImpl(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build)
{
    const za::Vector<glm::vec3>* pos  = nullptr;
    const za::Vector<glm::vec3>* nor  = nullptr;
    za::U32                      made = 0u;
    const bool                   ok   = armedVertices(num, normals != nullptr, pos, nor, made);
    if (build)
    {
        *build = made;
    }
    if (!ok)
    {
        return false;
    }
    out = *pos;
    if (normals)
    {
        *normals = *nor;
    }
    return true;
}

bool armedMeshViewImpl(int num, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build)
{
    const za::Vector<glm::vec3>* p = nullptr;
    const za::Vector<glm::vec3>* n = nullptr;
    if (!armedVertices(num, true, p, n, build))
    {
        return false;
    }
    pos   = p->data();
    nor   = n->data();
    count = za::min(p->size(), n->size());
    return true;
}

bool armedBoxImpl(int num, glm::vec3& lo, glm::vec3& hi, za::SizeT& count)
{
    MeshKey key;
    if (!armedAlive(num) || !rig2::liveKey(num, key.serial, key.generation) || !livePlacement(num, key.m))
    {
        return false;
    }
    key.num                    = num;
    za::Vector<BoxMemo>& boxes = armedBoxes.byNum;
    if (boxes.size() <= static_cast<za::SizeT>(num))
    {
        boxes.resize(static_cast<za::SizeT>(num) + 1u);
    }
    BoxMemo& b = boxes[static_cast<za::SizeT>(num)];
    if (!(b.key == key))
    {
        b.key = key;
        b.ok  = rig2::liveBox(num, b.lo, b.hi, b.count);
        if (b.ok)
        {
            const glm::mat3 a{key.m};
            const glm::vec3 c = a * ((b.lo + b.hi) * 0.5f) + glm::vec3{key.m[3]}, e = (b.hi - b.lo) * 0.5f;
            const glm::vec3 half = glm::abs(a[0]) * e.x + glm::abs(a[1]) * e.y + glm::abs(a[2]) * e.z;
            b.lo                 = c - half;
            b.hi                 = c + half;
        }
    }
    lo    = b.lo;
    hi    = b.hi;
    count = b.count;
    return b.ok;
}

bool armedPointsImpl(int num, const int* vertices, int count, glm::vec3* out)
{
    MeshKey         key;
    bool            keyed = false;
    const MeshMemo* memo  = nullptr;
    if (!armedBody(num, false, key, keyed, memo))
    {
        return false;
    }
    if (memo)
    {
        for (int i = 0; i < count; i++)
        {
            if (vertices[i] < 0 || static_cast<za::SizeT>(vertices[i]) >= memo->pos.size())
            {
                return false;
            }
            out[i] = memo->pos[static_cast<za::SizeT>(vertices[i])];
        }
        return true;
    }
    glm::mat4 m;
    if (!rig2::livePoints(num, vertices, count, out) || !livePlacement(num, m))
    {
        return false;
    }
    const glm::mat3 a{m};
    const glm::vec3 t{m[3]};
    for (int i = 0; i < count; i++)
    {
        out[i] = a * out[i] + t;
    }
    return true;
}

namespace
{
bool armedAlive(int num)
{
    // (its own .mdl: while a frame draws it, between rig2::swapModels and restoreModels, cl_entities[num].model is its
    // skinned copy, armsWanted on which says no: Show Disarm Volumes drew its hand's hull from its animation frame
    // then, archive/ROUND23.md "The cyan hand hull off")
    if (!visibleEntity(num))
        return false;
    const qmodel_t* own = rig2::sourceModel(&cl_entities[num]);
    return !ragdoll::published(num) && hitreact::armsWantedAs(&cl_entities[num], own ? own : cl_entities[num].model);
}

bool armedBody(int num, bool normals, MeshKey& key, bool& keyed, const MeshMemo*& memo)
{
    keyed = false;
    memo  = nullptr;
    if (!armedAlive(num))
    {
        return false;
    }
    key.num = num;
    keyed   = rig2::liveKey(num, key.serial, key.generation) && livePlacement(num, key.m);
    if (keyed)
    {
        for (const MeshMemo& x : armedMeshes.memos)
        {
            if (x.key == key && (!normals || x.hasNormals))
            {
                memo = &x;
                break;
            }
        }
    }
    return true;
}

bool armedVertices(int num, bool normals, const za::Vector<glm::vec3>*& pos, const za::Vector<glm::vec3>*& nor, za::U32& build)
{
    build = 0u;
    glm::mat4       m;
    MeshKey         key;
    bool            keyed = false;
    const MeshMemo* made  = nullptr;
    if (!armedBody(num, normals, key, keyed, made))
    {
        return false;
    }
    if (made)
    {
        pos   = &made->pos;
        nor   = &made->nor;
        build = made->build;
        return true;
    }
    za::Vector<glm::vec3>&       out        = unkeyedMesh.pos;
    za::Vector<glm::vec3>* const normalsOut = normals ? &unkeyedMesh.nor : nullptr;
    if (!rig2::liveVertices(num, out, normalsOut) || !livePlacement(num, m))
    {
        return false;
    }
    const glm::mat3 a{m};
    const glm::vec3 t{m[3]};
    for (glm::vec3& v : out)
    {
        v = a * v + t;
    }
    if (normalsOut)
    {
        for (glm::vec3& n : *normalsOut)
        {
            const glm::vec3 w   = a * n;
            const float     len = glm::length(w);
            n                   = len > 1e-6f ? w / len : glm::vec3{0.f}; // (a collapsed bone's: none)
        }
    }
    if (keyed)
    {
        za::Vector<MeshMemo>& memos = armedMeshes.memos;
        MeshMemo*             memo  = nullptr;
        for (MeshMemo& x : memos)
        {
            memo = x.key.num == num ? &x : memo;
        }
        if (!memo)
        {
            if (memos.size() >= maxMeshMemos)
            {
                memos.clear(); // (entities gone: begun again)
            }
            memos.pushBack(MeshMemo{});
            memo = &memos.back();
        }
        memo->key        = key;
        memo->pos        = out;
        memo->hasNormals = normals;
        if (normals)
        {
            memo->nor = unkeyedMesh.nor;
        }
        memo->build = newBuild();
        build       = memo->build;
        pos         = &memo->pos;
        nor         = &memo->nor;
        return true;
    }
    pos = &out;
    nor = &unkeyedMesh.nor;
    return true;
}
} // namespace

} // namespace qvr::drawnpose
