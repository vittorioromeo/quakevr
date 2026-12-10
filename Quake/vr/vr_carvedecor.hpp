// vr_carvedecor.hpp -- what grows on the world's faces goes with them when the carved world takes them (geomodphys;
// DEFORMATION.md "Path 3", ROUND28 "geomodphys"). The grass (vr_grass.cpp) and the hanging moss (vr_amb_moss.cpp) are
// grown from the map's own faces; a carve (vr_geomod.hpp) promotes the world in a box to runtime brushes and cuts the
// crater out of them, so a blade or a strand whose face was cut away hung in the air. Each asks here, client side,
// whether the solid under its root is still there: only a root inside a carved box is looked at (elsewhere the map is
// as compiled), and there the world's contents with the carve and its pieces (VR_GeomodPointContents, SV_PointContents'
// own) are read a little way into the face. Untouched grass stays; a crater's floor grows none (its pieces are not the
// world's faces). The checks run again when the boxes or the brushes change (Watch: the crater's cut comes a few
// frames after its box).
#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "vr_worldcells.hpp" // (the decor's subscribers: what changed where)

namespace qvr::carvedecor
{

// Whether any carved box meets lo..hi (none: nothing to check).
[[nodiscard]] bool boxesMeet(const glm::vec3& lo, const glm::vec3& hi);

// Whether the solid a root at `root` grows from (`into`: the way into its face, a unit vector) is gone: the root inside
// a carved box and the point `depth` units into the face not solid.
[[nodiscard]] bool supportGone(const glm::vec3& root, const glm::vec3& into, float depth = 2.f);

// A user's view of the carve: changed() true once after the boxes or the brushes changed (and while there are boxes).
struct Watch
{
    unsigned version{0};
    za::U32  serial{0};
    int      boxes{0};
};
[[nodiscard]] bool changed(Watch& w);

} // namespace qvr::carvedecor
