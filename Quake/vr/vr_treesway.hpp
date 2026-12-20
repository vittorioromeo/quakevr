// vr_treesway.hpp -- the boughs of the map's trees sway in its wind (vr_wind.hpp): cut-out (`{`) faces of a brush entity
// whose texture is named as leaves (bough, twig, branch, leaf, fern, foliage).
//
// - A bough is the faces that share one texture placement (as the map's generator or a mapper lays a picture on a brush):
//   its root is their vertex nearest the picture's foot. It turns about that root as a whole: nothing opens at the
//   trunk, and its faces stay together.
// - Told to the vertices as the brush models' buffer is made: the liquids' two numbers, which no such face uses
//   (glvert_t: swellpin below 0, how freely it swings; centre, its root). Higher over the ground swings more.
// - Moved in the vertex shader of the cut-outs alone (world_vertex_shader, MODE alpha test): opaque surfaces, their depth
//   pre-pass and every other program are as they were, and a map without boughs doesn't even read the two numbers.
//   Only where it is drawn moves: it is lit, holed (a bough blown off) and shadowed where it hangs at rest, so the baked
//   shadows, the dynamic ones and the holes keep to it.
// - Not on the Quest: its time goes on the trees as they are (2026-12-19: the hub's hills, 2.8 ms of 14.8 the pines').
//   No line of it is in that build's shaders, no vertex is told, and the cut-outs are drawn with what they had.
#pragma once

struct qmodel_s;

namespace qvr::treesway
{

struct Stats
{
    int   boughs{0}, faces{0};
    float ms{0.f};
};
[[nodiscard]] const Stats& stats();

} // namespace qvr::treesway
