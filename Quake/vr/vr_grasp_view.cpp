#include "q_types.h"
#include "mathlib.h"
#include "vr_grasp.hpp"
#include "vr_render.hpp"
#include "vr_api_render.h"
namespace qvr::grasp
{
glm::mat4 shapeToWorld(const entity_t& e, bool mirrored)
{
    float m[16];
    if (e.model && e.model->type == mod_brush)
    {
        vec3_t origin, angles{-e.angles[0], e.angles[1], e.angles[2]};
        VectorCopy(e.origin, origin);
        R_EntityMatrix(m, origin, angles, e.scale);
        VR_BrushTransform(&e, m);
    }
    else if (const qmodel_t* bent = bentModel(e); bent && bent != e.model)
    {
        entity_t own = e; // (a cut-off limb: its skinned copy's vertices are not in its own model's coordinates)
        own.model    = const_cast<qmodel_t*>(bent);
        render::entityMatrix(own, mirrored, e.scale, glm::vec3{0.f}, m);
    }
    else
    {
        render::entityMatrix(e, mirrored, e.scale, glm::vec3{0.f}, m);
    }
    glm::mat4 r;
    for (int c = 0; c < 16; c++)
    {
        r[c / 4][c % 4] = m[c];
    }
    return r;
}

bool worldTriangles(const entity_t& e, bool mirrored, int frame, za::Vector<Triangle>& out)
{
    out.clear();
    const Shape* shape = shapeOf(e, frame);
    if (!shape)
    {
        return false;
    }
    const glm::mat4 m = shapeToWorld(e, mirrored);
    for (const Triangle& t : shape->tris)
    {
        out.pushBack({{glm::vec3{m * glm::vec4{t.p[0], 1.f}},
                       glm::vec3{m * glm::vec4{t.p[1], 1.f}},
                       glm::vec3{m * glm::vec4{t.p[2], 1.f}}}});
    }
    return !out.empty();
}

} // namespace qvr::grasp
