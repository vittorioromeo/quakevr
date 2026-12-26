#pragma once

// The sky's light shafts as a baked sun volume (shafts3): at a map's load the world's BSP is walked from the sun
// through a grid in the sun's own space (columns along the sun; ericw-tools' rule: air below sky is lit, below solid
// dark), the light spread slice by slice down the columns by the sun's angular size (soft, widening shafts), faded
// where the sky is wide open (a courtyard), kept in a small R8 3D texture; each eye draws one full-screen ray march of
// it, clipped to the opaque scene's distances: the same lit air from every direction and in both eyes. Drawn by
// vr_amb_shafts.cpp (its translucent pass); the only sky shafts since shaftsold (the old prisms removed). The dust
// motes sit in its lit air (moteBricks, bindTexture: vr_amb_motes.cpp). docs/vr-port/archive/ROUND26.md "shafts3", "shaftsold".

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/Span.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "vk/qvk.h"

struct qmodel_s;

namespace qvr::ambshafts::sunvol
{

struct Stats
{
    int       nu{0}, nv{0}, nw{0};    // the grid (across the sun, across, along it)
    float     cellU{0.f}, cellW{0.f}; // units: a cell across, along
    double    bakeMs{0.0};
    double    columnsMs{0.0}; // (of it: the columns' walks, the light down the slices; pcprof)
    double    lightMs{0.0};
    za::U64   hash{0};                  // the baked texels'
    int       litCells{0};              // cells with any light (after the open-sky fade)
    int       skyCells{0}, airCells{0}; // the columns' cells where the sun gets in, and open air
    int       skyLeaves{0};             // the BSP's sky leaves
    float     megabytes{0.f};
    float     workMegabytes{0.f}; // the bake's working rows (freed after it: workKeptBytes 0)
    bool      hasBest{false};
    glm::vec3 best{0.f};       // the middle of the strongest shaft (its column's most light: Go to a Sun Shaft)
    float     bestLength{0.f}; // units of full light along that column
    int       moteBricks{0};   // the world's MOTE_BRICK cubes with a shaft's light (the motes' places)
    float litBoxShare{0.f}; // the box round the lit cells (the march's clip, vr_amb_shafts_clip) as a share of the grid
};

// The dust motes' places (shaftsold): the world's MOTE_BRICK-unit cubes holding a cell of at least MOTE_LIGHT_MIN
// light (a shaft's, not the open sky's haze), in brick units (floor(p / MOTE_BRICK)), in a fixed order.
inline constexpr float                   MOTE_BRICK     = 128.f;
inline constexpr float                   MOTE_LIGHT_MIN = 0.1f;
[[nodiscard]] za::Span<const glm::ivec3> moteBricks();

// Binds the volume's texture to unit 9 (uploaded first if need be) and gives the world-to-texture rows (u, v, w: xyz
// the row, w the offset; 0..1 inside). False: no volume.
bool bindTexture(glm::vec4 rows[3]);

// Bake the volume for this map and sun way (unit, the way the light travels: down). nullptr frees it.
void                       bake(const qmodel_s* m, const glm::vec3& sun);
void                       release(); // the CPU and GPU copies
[[nodiscard]] bool         ready();
[[nodiscard]] const Stats& stats();
[[nodiscard]] za::SizeT    workKeptBytes(); // the bake's working rows' memory held now (0 between bakes)

// The baked light at a world point (0..1; 0 outside the grid): tests, the goto.
[[nodiscard]] float sample(const glm::vec3& p);

// One eye's draw (the translucent pass): returns whether it drew. `color` the light's (brightness folded in),
// `far` units: no light past it, `distances` the opaque scene's (water::opaqueSceneDistances); `noise` 0..1 the
// drifting dust in the light (Dust Noise), `drift` its speed (u/s, Dust Drift Speed), `clock` seconds.
bool draw(const glm::vec3& color, float far, qvk_tex distances, float noise, float drift, float clock);

} // namespace qvr::ambshafts::sunvol
