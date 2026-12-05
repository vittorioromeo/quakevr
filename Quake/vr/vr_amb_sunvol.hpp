#pragma once

// The sky's light shafts as a baked sun volume (shafts3): at a map's load the world's BSP is walked from the sun
// through a grid in the sun's own space (columns along the sun; ericw-tools' rule: air below sky is lit, below solid
// dark), the light spread slice by slice down the columns by the sun's angular size (soft, widening shafts), faded where
// the sky is wide open (a courtyard), kept in a small R8 3D texture; each eye draws one full-screen ray march of it,
// clipped to the opaque scene's distances: the same lit air from every direction and in both eyes.
// Drawn by vr_amb_shafts.cpp (its translucent pass, Sky: Shaft Look); docs/vr-port/ROUND26.md "shafts3".

#include "Zancle/Base/IntTypes.hpp"

#include <glm/vec3.hpp>

struct qmodel_s;

namespace qvr::ambshafts::sunvol
{

struct Stats
{
    int       nu{0}, nv{0}, nw{0};    // the grid (across the sun, across, along it)
    float     cellU{0.f}, cellW{0.f}; // units: a cell across, along
    double    bakeMs{0.0};
    za::U64   hash{0};                  // the baked texels'
    int       litCells{0};              // cells with any light (after the open-sky fade)
    int       skyCells{0}, airCells{0}; // the columns' cells where the sun gets in, and open air
    int       skyLeaves{0};             // the BSP's sky leaves
    float     megabytes{0.f};
    bool      hasBest{false};
    glm::vec3 best{0.f};       // the middle of the strongest shaft (its column's most light: Go to a Sun Shaft)
    float     bestLength{0.f}; // units of full light along that column
};

// Bake the volume for this map and sun way (unit, the way the light travels: down). nullptr frees it.
void                       bake(const qmodel_s* m, const glm::vec3& sun);
void                       release(); // the CPU and GPU copies
[[nodiscard]] bool         ready();
[[nodiscard]] const Stats& stats();

// The baked light at a world point (0..1; 0 outside the grid): tests, the goto.
[[nodiscard]] float sample(const glm::vec3& p);

// One eye's draw (the translucent pass): returns whether it drew. `color` the light's (brightness folded in),
// `far` units: no light past it, `distances` the opaque scene's (water::opaqueSceneDistances).
bool draw(const glm::vec3& color, float far, unsigned distances);

} // namespace qvr::ambshafts::sunvol
