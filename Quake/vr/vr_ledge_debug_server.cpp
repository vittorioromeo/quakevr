#include "vr_progs.hpp"
#include "vr_ledge_debug.hpp"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include <glm/geometric.hpp>
namespace qvr::ledges
{
void collectMovers(za::Vector<Mover>& out)
{
    out.clear();
    if (!sv.active)
        return;
    const progs::ServerVm vm;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t*  ent   = EDICT_NUM(i);
        const int index = static_cast<int>(ent->v.modelindex);
        if (ent->free || static_cast<int>(ent->v.solid) != SOLID_BSP || index <= 0 || index >= MAX_MODELS)
        {
            continue;
        }
        if (sv.models[index])
            out.pushBack(Mover{sv.models[index], geom::vec(ent->v.origin)});
    }
}
void collectProps(const glm::vec3& eye, float range, Map& props, za::Vector<int>& nums)
{
    props.edges.clear();
    props.samples.clear();
    nums.clear();
    if (!sv.active)
        return;
    const progs::ServerVm vm;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        box3d::ClimbBody body;
        if (const box3d::ClimbShape* shape = box3d::climbShape(i, body);
            shape && glm::distance(body.origin, eye) < range + 64.f)
        {
            propLedges(i, *shape, body, eye - glm::vec3{range}, eye + glm::vec3{range}, props, nums);
        }
    }
}


extern const Fixture serverFixture{collectMovers, collectProps};
} // namespace qvr::ledges
