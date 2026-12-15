// Decoding prepared alias data is independent of the VM that identified the animation loops.
#include "q_types.h"
#include "vr_mdldequant.hpp"
#include "vr_mdl_vertices_internal.hpp"
#include "Zancle/Base/SizeT.hpp"
#include <glm/vec3.hpp>

namespace qvr::mdldequant
{
using detail::decode;
using detail::posesOf;

glm::vec3 poseVertex(const void* aliashdr, int pose, int vertex)
{
    const auto*       hdr = static_cast<const aliashdr_t*>(aliashdr);
    const za::SizeT   k   = static_cast<za::SizeT>(pose) * hdr->numverts + vertex;
    const trivertx_t& t   = posesOf(hdr)[k];
    glm::vec3         p{t.v[0], t.v[1], t.v[2]};
    if (hdr->dequant && hdr->dequantready)
    {
        const unsigned packed = reinterpret_cast<const unsigned*>(reinterpret_cast<const byte*>(hdr) + hdr->dequant)[k];
        p += glm::vec3{decode(packed, 0), decode(packed, 1), decode(packed, 2)};
    }
    return p;
}

glm::vec3 modelVertex(const void* aliashdr, int pose1, int pose2, float blend, int vertex)
{
    const auto*     hdr = static_cast<const aliashdr_t*>(aliashdr);
    const glm::vec3 scale{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    const glm::vec3 origin{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    const glm::vec3 pa = poseVertex(aliashdr, pose1, vertex) * scale + origin;
    if (pose2 == pose1 || blend == 0.f)
    {
        return pa;
    }
    const glm::vec3 pb = poseVertex(aliashdr, pose2, vertex) * scale + origin;
    return pa + (pb - pa) * blend;
}

void restVertex(const void* aliashdr, int meshVertex, float xyz[3], signed char normal[3])
{
    // (as GLMesh_LoadVertexBuffer uploads pose 0 and the alias shader moves it by PoseFrac)
    const auto* hdr = static_cast<const aliashdr_t*>(aliashdr);
    const int v = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc)[meshVertex].vertindex;
    const trivertx_t& t  = posesOf(hdr)[v];
    const bool        on = hdr->dequant && hdr->dequantready;
    const auto* frac = on ? reinterpret_cast<const unsigned*>(reinterpret_cast<const byte*>(hdr) + hdr->dequant) : nullptr;
    const unsigned smooth = frac ? frac[static_cast<za::SizeT>(hdr->numposes) * static_cast<za::SizeT>(hdr->numverts) +
                                        static_cast<za::SizeT>(v)]
                                 : 0u;
    for (int i = 0; i < 3; i++)
    {
        xyz[i] = (static_cast<float>(t.v[i]) + (frac ? decode(frac[v], i) : 0.f)) * hdr->scale[i] + hdr->scale_origin[i];
        normal[i] = frac ? static_cast<signed char>((smooth >> (8 * i)) & 255u)
                         : static_cast<signed char>(127.f * r_avertexnormals[t.lightnormalindex][i]);
    }
}
} // namespace qvr::mdldequant
