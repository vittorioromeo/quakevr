// vr_grasssurf.hpp -- the grass's read-only face helpers (vr_vegetation.cpp and vr_grass.cpp), shared with the ambient
// effects that grow on the world's faces (vr_amb_moss.cpp): a face's texture, outward normal, polygon, texel colour and
// baked light.
#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include <glm/vec3.hpp>

struct msurface_s;
struct qmodel_s;
struct texture_s;

namespace qvr::grass
{
enum class SurfaceKind : za::U8
{
    None,
    LandGrass,      // mossy/grassy/turf/earth textures: sprouts on land AND underwater
    UnderwaterOnly, // riverbed/seabed stone/sand/mud textures: sprouts ONLY when submerged in CONTENTS_WATER
    Grout,          // tiled and brick floors: small weeds in the grout lines (land only)
};

[[nodiscard]] SurfaceKind classifyTextureName(const char* name);

namespace surf
{

// The face's texture (its texinfo's), nullptr if none.
[[nodiscard]] const texture_s* texture(const qmodel_s* model, const msurface_s* s);
// Turf by its name and marks, even without a rendered grass map.
[[nodiscard]] bool turf(const texture_s* tx);
// Its plane's normal, out of the solid (SURF_PLANEBACK flipped).
[[nodiscard]] glm::vec3 outwardNormal(const msurface_s* s);
// Corner i in face order, for 0 <= i < numedges.
[[nodiscard]] glm::vec3 corner(const qmodel_s* model, const msurface_s* s, int i);
// Its polygon's corners, in order.
void polygon(const qmodel_s* model, const msurface_s* s, za::Vector<glm::vec3>& out);
// The colour (0..1) of its texture's texel at `pos` (the 8-bit miptex through the palette); false if none.
[[nodiscard]] bool texel(const qmodel_s* model, const msurface_s* s, const glm::vec3& pos, glm::vec3& rgb);
// Its baked light at `pos` (bilinear, every style at its level 1, .lit colour), and its styles packed as the grass's
// (each style * 256 + its share of the light, 0-255; grassshade).
[[nodiscard]] glm::vec3 light(const msurface_s* s, const glm::vec3& pos, za::U16 styles[4]);

} // namespace surf
} // namespace qvr::grass
