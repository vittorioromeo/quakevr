// Both the renderer and authoritative hit tests skin exactly the pose supplied by the caller.
#include "q_defs.h"
#include "gl_model.h"
#include "vr_ragdoll_skin.hpp"
#include "modelgen.h"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::ragdoll
{
Neck neckOf(const Rig& rig, za::U32 cut, float scale, int b, const glm::quat* rots, const glm::vec3* poss)
{
    int root = b;
    while (rig.bones[root].parent >= 0 && (cut & (1u << rig.bones[root].parent)))
    {
        root = rig.bones[root].parent; // (the jaw: its head's neck)
    }
    const int parent = za::max(rig.bones[root].parent, 0);
    Neck      n;
    n.rot   = rots[static_cast<za::SizeT>(parent)];
    n.pivot = rig.bones[root].pivot;
    n.at    = n.rot * (n.pivot * scale) + poss[static_cast<za::SizeT>(parent)];
    return n;
}

bool skin(const NetPose&         p,
          za::Vector<glm::vec3>& out,
          za::Vector<glm::vec3>* normals,
          const glm::mat3*       aliasCorrection,
          const za::Vector<int>* only)
{
    const Rig&  rig  = *p.rig;
    const auto* rots = p.rot;
    const auto* poss = p.pos;
    const auto* hdr  = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    const auto* tv   = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    out.resize(static_cast<za::SizeT>(rig.numVerts));
    if (normals)
    {
        normals->resize(static_cast<za::SizeT>(rig.numVerts));
    }
    za::Array<Neck, maxBones> necks{}; // (each cut bone's, once: not once per vertex)
    for (int b = 0; b < p.bodies && p.cut; b++)
    {
        if (p.cut & (1u << b))
        {
            necks[static_cast<za::SizeT>(b)] = neckOf(rig, p.cut, p.scale, b, rots, poss);
        }
    }
    const int count = only ? static_cast<int>(only->size()) : rig.numVerts;
    for (int index = 0; index < count; index++)
    {
        const int v = only ? (*only)[static_cast<za::SizeT>(index)] : index;
        if (only && (v < 0 || v >= rig.numVerts))
            continue;
        const trivertx_t& t = tv[v]; // the rest pose (0)
        const glm::vec3   r{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                            t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                            t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
        const int         b     = rig.vertBone[static_cast<za::SizeT>(v)];
        const bool        cut   = b < p.bodies && (p.cut & (1u << b)); // (its head cut off: at the neck)
        const Neck&       neck  = necks[static_cast<za::SizeT>(cut ? b : 0)];
        const auto        place = [&](int bone)
        {
            const bool  c  = bone < p.bodies && (p.cut & (1u << bone));
            const Neck& nk = necks[static_cast<za::SizeT>(c ? bone : 0)];
            return c ? nk.at + nk.rot * ((r - nk.pivot) * (p.scale * neckShrink))
                   : bone < p.bodies
                       ? rots[static_cast<za::SizeT>(bone)] * (r * p.scale) + poss[static_cast<za::SizeT>(bone)]
                       : poss[0];
        };
        out[static_cast<za::SizeT>(v)] = place(b);
        if (aliasCorrection && !cut && b < p.bodies)
            out[static_cast<za::SizeT>(v)] += aliasCorrection[b] * (r - rig.bones[b].pivot);
        if ((rig.authored || rig.piece) && v < static_cast<int>(rig.weights.size()))
        {
            // (the authored rig's blend, as its skinned copy draws it: a cut bone's share at the neck, a hidden one's
            // at the pelvis)
            const ragdoll::VertWeights& w = rig.weights[static_cast<za::SizeT>(v)];
            if (w.n > 1)
            {
                glm::vec3 at{0.f};
                for (int i = 0; i < w.n; i++)
                {
                    at += w.w[i] * place(w.bone[i]);
                }
                out[static_cast<za::SizeT>(v)] = at;
            }
        }
        if (normals)
        {
            const glm::vec3 n{r_avertexnormals[t.lightnormalindex][0],
                              r_avertexnormals[t.lightnormalindex][1],
                              r_avertexnormals[t.lightnormalindex][2]};
            (*normals)[static_cast<za::SizeT>(v)] = cut            ? neck.rot * n
                                                    : b < p.bodies ? rots[static_cast<za::SizeT>(b)] * n
                                                                   : glm::vec3{0.f};
            if (aliasCorrection && !cut && b < p.bodies && p.scale > 0.f)
            {
                glm::vec3& normal = (*normals)[static_cast<za::SizeT>(v)];
                normal            = glm::normalize(normal + aliasCorrection[b] * n / p.scale);
            }
        }
    }
    return true;
}

} // namespace qvr::ragdoll
