// vr_hullleaves.cpp -- a brush model's convex solid regions: see vr_hullleaves.hpp.
#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include "common.h"
#include "mathlib.h"
#include "modelgen.h"
#include "gl_model.h"
#include "vr_hullleaves.hpp"

namespace qvr::hullleaves
{
namespace
{
void walk(const hull_t& hull, int num, za::Vector<HalfSpace>& path, za::Vector<za::Vector<HalfSpace>>& out, int depth)
{
    if (num < 0)
    {
        if (num == CONTENTS_SOLID)
        {
            out.pushBack(path);
        }
        return;
    }
    if (depth > 100 || num > hull.lastclipnode)
    {
        return;
    }
    const mclipnode_t& node  = hull.clipnodes[num];
    const mplane_t&    plane = hull.planes[node.planenum];
    const glm::dvec3   n{plane.normal[0], plane.normal[1], plane.normal[2]};
    path.pushBack(HalfSpace{-n, -static_cast<double>(plane.dist)}); // in front: dot(n, p) >= dist
    walk(hull, node.children[0], path, out, depth + 1);
    path.back() = HalfSpace{n, static_cast<double>(plane.dist)}; // behind
    walk(hull, node.children[1], path, out, depth + 1);
    path.popBack();
}
} // namespace

void solidLeaves(const qmodel_s* model, za::Vector<za::Vector<HalfSpace>>& out)
{
    out.clear();
    const hull_t& hull = model->hulls[0];
    if (!hull.clipnodes || !hull.planes)
    {
        return;
    }
    za::Vector<HalfSpace> path;
    for (int i = 0; i < 3; i++)
    {
        glm::dvec3 n{0.0};
        n[i] = 1.0;
        path.pushBack(HalfSpace{n, static_cast<double>(model->maxs[i]) + 1.0});
        path.pushBack(HalfSpace{-n, -static_cast<double>(model->mins[i]) + 1.0});
    }
    walk(hull, hull.firstclipnode, path, out, 0);
}

} // namespace qvr::hullleaves
