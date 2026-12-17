#include "vr_disarm_view.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "q_limits.h"
#include "protocol.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "vr_anchor.hpp"
#include "vr_render.hpp"
#include "vr_rig2.hpp"

namespace qvr::disarmview
{
bool connectedImpl()
{
    return cls.state == ca_connected;
}
bool skinnedImpl(int num)
{
    return num > 0 && num < cl.num_entities && rig2::sourceModel(&cl_entities[num]) != nullptr;
}
// The weapon `p`'s vertices as the renderer draws its client entity (its matrix, its posed vertices), world.
[[nodiscard]] bool renderedVerticesImpl(int num, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!connected() || num <= 0 || num >= cl.num_entities || !cl_entities[num].model ||
        cl_entities[num].model->type != mod_alias)
    {
        return false;
    }
    const entity_t& e   = cl_entities[num];
    const auto*     hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    if (!hdr->indexes || !hdr->meshdesc)
    {
        return false;
    }
    float m[16];
    render::entityMatrix(e, false, ENTSCALE_DEFAULT, glm::vec3{0.f}, m);
    // (its triangles' corners only: a model may carry vertices no triangle uses, never drawn, e.g. 53 of
    // v_nailpistol.mdl's 1270 and 98 of v_shot.mdl's, up to 0.1 outside the drawn ones' hull; corners shared by several
    // triangles counted once each time, which changes neither the most outside nor the box)
    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    for (int i = 0; i < hdr->numindexes; i++)
    {
        const glm::vec3 b = anchor::posedVertex(e, mesh[indexes[i]].vertindex, 0.f);
        out.pushBack({m[0] * b.x + m[4] * b.y + m[8] * b.z + m[12],
                      m[1] * b.x + m[5] * b.y + m[9] * b.z + m[13],
                      m[2] * b.x + m[6] * b.y + m[10] * b.z + m[14]});
    }
    return !out.empty();
}

} // namespace qvr::disarmview
