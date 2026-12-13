// vr_skyholes.hpp -- skylight: a roof holed to the sky throws a soft light into the room (a prototype: ROUND28,
// "skylight2").
//
// The sun's own patch comes through a holed roof already (the relight's sun line), a hundred units off the hole; what
// the eye misses is the soft light a real opening throws in (the sky's, and the sun patch's bounce). One light a hole
// stands for it: at the opening's middle just under the roof, its strength from the open area and the map's
// "_sunlight2" and "_sunlight", their colour, falling by the square of the way (what a patch of sky that size gives),
// never over a share of what the open yard gets and nothing past its reach. It sits in the map's light list
// (brushlight's slots), so the world's relight, the crater pieces' bake and the models' light all use it.
//
// - Found from the carved boxes alone (as the fixtures' state): over each box's footprint, every 16 units, the way
//   straight up from just under the box -- in the compiled world's open space, shut as compiled, the sky now -- is an
//   open column. Columns side by side are one hole; holes with near middles share a light; the widest few are kept.
//   The same on every client, seat and load (nothing of its own sent or saved). Walls holed to the yard give none.
// - A map without sun or sky keys (id's): none, unless vr_skyhole_default gives its sky a value.
#pragma once

#include "vr_lightfixtures.hpp"

#include "Zancle/Container/Vector.hpp"

namespace qvr::skyholes
{

// Forget the holes (a new world, a reset of the relight): found again at the next update.
void reset();
// Main thread, the bake and the relight stopped (vr_worldrelight.cpp's frame, after the fixtures'): when the carved
// world or a setting changed, the holes found again and their lights set (brushlight::setSkyLight); the lights
// changed appended to `switched` (the map's light indices); true if any.
bool update(za::Vector<int>& switched);
// The lights lit now (their place and reach: the relight keeps the surfaces in it relit), and where one stood until
// the last update (its surfaces lit once more without it).
[[nodiscard]] const za::Vector<lightfixtures::Off>& lights();
[[nodiscard]] const za::Vector<lightfixtures::Off>& vacated();
// vr_light_fixtures' last lines: the holes, their lights, what finding them cost.
void print();

} // namespace qvr::skyholes
