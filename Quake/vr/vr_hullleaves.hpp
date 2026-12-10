// vr_hullleaves.hpp -- a brush model's convex solid regions: its hull 0's solid leaves, each as half-spaces (the one
// walk of a model's clipnodes: Box3D's mover hulls, vr_box3d_mesh.cpp; a door's pieces, vr_geomoddoors_frac.cpp).

#pragma once

#include "Zancle/Container/Vector.hpp"

#include <glm/vec3.hpp>

struct qmodel_s;

namespace qvr::hullleaves
{

// The points p with dot(n, p) <= d.
struct HalfSpace
{
    glm::dvec3 n;
    double     d;
};

// The first boundPlanes half-spaces of each region: the model's bounds a unit out (they close the leaves open to the
// outside); the rest its BSP's planes from the root down.
inline constexpr int boundPlanes = 6;

// The solid leaves of `model`'s hull 0 (the drawn brushes' space, split by its BSP) into `out`, one region each
// (cleared first; none if the model has no clipnodes). Reads the model alone: safe on the job pool.
void solidLeaves(const qmodel_s* model, za::Vector<za::Vector<HalfSpace>>& out);

} // namespace qvr::hullleaves
