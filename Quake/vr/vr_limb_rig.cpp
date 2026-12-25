// vr_limb_rig.cpp -- the ragdoll rig of a cut-off limb's model ("<monster>.mdl#limb<bone>", vr_limbmodel.cpp): the
// bones the cut took off its monster's rig, with their joints, limits, hulls and skin weights, in the limb model's own
// space. See docs/vr-port/archive/ROUND29.md, "limbsys".

#include "q_types.h"
#include <glm/vec3.hpp>
#include "gl_model.h"
#include "vr_derived_models.hpp"
#include "vr_limbmodel.hpp"
#include "vr_asset_cache.hpp"
#include "strl_fn.h"
#include "vr_ragdoll.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::ragdoll
{
namespace
{
struct LimbRig
{
    char               name[MAX_QPATH]{};
    qmodel_t*          model{nullptr};
    za::UniquePtr<Rig> rig; // null: one rigid piece (a head, a limb of one bone)
};
struct LimbRigs
{
    za::Vector<LimbRig> made; // (kept for the game: drawn and simulated pieces point to their rigs)
    auto                members()
    {
        return mem::list(made);
    }
};
mem::AssetCache<LimbRigs> limbRigs{"limb rigs"};

[[nodiscard]] za::UniquePtr<Rig> makeLimbRig(qmodel_t* model)
{
    limbmodel::Piece piece;
    if (!derivedModels::limbPiece(model->name, piece) || piece.bone == piece.rig->head)
    {
        return nullptr;
    }
    const Rig&         base = *piece.rig;
    za::UniquePtr<Rig> made = za::makeUnique<Rig>();
    Rig&               rig  = *made;
    int                to[maxBones];
    const glm::vec3    mid = limbMiddle(base, piece.bones);
    for (int b = 0; b < base.numBones; b++)
    {
        to[b] = -1;
        if (!(piece.bones & (1u << b)) || base.bones[b].joint == Joint::Loose)
        {
            continue;
        }
        const int n = rig.numBones++;
        to[b]       = n;
        Bone& bone  = rig.bones[n];
        bone        = base.bones[b];
        bone.source = b;
        bone.pivot -= mid;
        bone.end -= mid;
        for (glm::vec3& p : bone.points)
        {
            p -= mid;
        }
        // (a parent comes before its children; the cut one has none: the piece's root)
        int up = base.bones[b].parent;
        while (up >= 0 && to[up] < 0)
        {
            up = base.bones[up].parent;
        }
        bone.parent = n == 0 ? -1 : up >= 0 ? to[up] : 0;
    }
    if (rig.numBones < 2 || piece.source.empty())
    {
        return nullptr;
    }
    rig.model    = model;
    rig.piece    = true;
    rig.numVerts = static_cast<int>(piece.source.size());
    rig.vertBone.resize(piece.source.size());
    rig.weights.resize(piece.source.size());
    for (za::SizeT v = 0; v < piece.source.size(); v++)
    {
        VertWeights& w   = rig.weights[v];
        const int    src = piece.source[v];
        if (src >= 0 && static_cast<za::SizeT>(src) < base.weights.size())
        {
            // (its share on the body it was cut from goes to the piece's own bones)
            float sum = 0.f;
            for (int i = 0; i < base.weights[static_cast<za::SizeT>(src)].n; i++)
            {
                const VertWeights& from = base.weights[static_cast<za::SizeT>(src)];
                if (to[from.bone[i]] >= 0 && from.w[i] > 0.f)
                {
                    w.bone[w.n] = static_cast<za::U8>(to[from.bone[i]]);
                    w.w[w.n++]  = from.w[i];
                    sum += from.w[i];
                }
            }
            for (int i = 0; i < w.n; i++)
            {
                w.w[i] /= sum;
            }
        }
        if (w.n == 0)
        {
            const int b = src >= 0 ? to[base.vertBone[static_cast<za::SizeT>(src)]] : 0; // (the cap's middle: the cut bone)
            w.n       = 1;
            w.bone[0] = static_cast<za::U8>(b < 0 ? 0 : b);
            w.w[0]    = 1.f;
        }
        rig.vertBone[v] = w.bone[0];
    }
    rig.numPoses = 1;
    rig.poseRot.resize(static_cast<za::SizeT>(rig.numBones), glm::quat{1.f, 0.f, 0.f, 0.f});
    rig.posePos.resize(static_cast<za::SizeT>(rig.numBones), glm::vec3{0.f});
    rig.poseHidden.resize(static_cast<za::SizeT>(rig.numBones), za::U8{0});
    return made;
}
} // namespace

const Rig* limbRigFor(qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    auto& made = limbRigs.made;
    for (const LimbRig& l : made)
    {
        if (l.model == model && !ZA_STRCMP(l.name, model->name))
        {
            return l.rig.get();
        }
    }
    const char* tag = ZA_STRSTR(model->name, limbmodel::suffix);
    if (!tag || ZA_STRCHR(tag + 1, '#')) // (not its "#rag" skinned copy)
    {
        return nullptr;
    }
    LimbRig l;
    q_strlcpy(l.name, model->name, sizeof(l.name));
    l.model = model;
    l.rig   = makeLimbRig(model);
    made.pushBack(ZA_MOVE(l));
    return made.back().rig.get();
}
} // namespace qvr::ragdoll
