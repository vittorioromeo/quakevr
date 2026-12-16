#include "vr_box3d_diag_view.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_view.hpp"
#include "vr_hands.hpp"
#include "vr_api_render.h"
#include "modelgen.h"
#include "gl_model.h"
#include "mathlib.h"
#include "glquake.h"
#include "Zancle/Math/Sqrt.hpp"
namespace qvr::physicsview
{
float scaleImpl(int num)
{
    const auto ctx = seat::currentCtx({});
    if (num <= 0 || num >= ctx.client().num_entities || !ctx.entities())
        return 0.f;
    float drawn = 0.f;
    if (ctx.entities()[num].model)
    {
        const entity_t& ce = ctx.entities()[num];
        vec3_t          o, a{-ce.angles[0], ce.angles[1], ce.angles[2]};
        VectorCopy(ce.origin, o);
        float m[16];
        R_EntityMatrix(m, o, a, ce.scale);
        VR_BrushTransform(&ce, m);
        drawn = za::sqrt(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    }

    return drawn;
}
Head headImpl()
{
    const auto& hs = hands::current();
    Head        out{hs.valid, hs.head, hs.headAngles};
    glm::vec3   up;
    if (hs.valid)
        hands::angleVectors({0.f, hs.headAngles.y, 0.f}, out.forward, out.right, up);
    return out;
}
bool heldVerticesImpl(int h, const qmodel_s* model, za::FunctionRef<void(glm::vec3)> emit)
{
    if (const view::ViewEntity* ve = view::heldWeapon(h); ve && ve->ent.model == model)
    {
        const auto* hdr   = static_cast<const aliashdr_t*>(Mod_Extradata(ve->ent.model));
        const auto* verts = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes) +
                            hdr->frames[0].firstpose * hdr->numverts;
        for (int k = 0; k < hdr->numverts; k++)
        {
            const glm::vec3 m{hdr->scale_origin[0] + hdr->scale[0] * verts[k].v[0],
                              hdr->scale_origin[1] + hdr->scale[1] * verts[k].v[1],
                              hdr->scale_origin[2] + hdr->scale[2] * verts[k].v[2]};
            emit(view::modelPoint(*ve, m));
        }
        return true;
    }
    return false;
}
} // namespace qvr::physicsview
