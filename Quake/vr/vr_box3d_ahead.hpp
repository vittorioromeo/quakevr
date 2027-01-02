// vr_box3d_ahead.hpp -- the convex pieces' hulls: made here from their planes, for a carve's new pieces on the job that
// makes their models, and handed to the server's sync, which gives them to the pieces' body (vr_box3d_mesh.cpp).

#pragma once

#include "vr_hullleaves.hpp"

#include <glm/fwd.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "Zancle/Container/Vector.hpp"

#include <box3d/math_functions.h>

struct b3HullData;

namespace box3d::ahead
{

using qvr::hullleaves::HalfSpace;
using HullCorners = za::SmallVector<b3Vec3, 16>;

// A convex piece's corners in metres (`m2u` units each), its hull (null: under four corners), and its planes' key.
[[nodiscard]] HullCorners corners(za::Span<const HalfSpace> planes, float m2u);
[[nodiscard]] b3HullData* makeHull(za::Span<const glm::dvec4> planes, float m2u);
[[nodiscard]] za::U64     planesKey(za::Span<const glm::dvec4> planes);

struct Hull
{
    za::U64     key; // planesKey
    b3HullData* hull;
};

// The units a metre of the world they are made for (0: no world, none are). begin: another world, or none; the hulls
// not taken are freed.
void begin(float m2u);

// The hull of a world piece a carve is about to make (its planes, outward, in the world), worked out on the job that
// makes its model: the group's body takes it instead of making it in the server's tick. Any thread; nothing without a
// world.
void prepare(za::Span<const glm::dvec4> planes);

// Those handed over so far, the caller's now; false: none.
[[nodiscard]] bool take(za::Vector<Hull>& out);

} // namespace box3d::ahead
