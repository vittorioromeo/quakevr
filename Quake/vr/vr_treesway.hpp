// vr_treesway.hpp -- the boughs of the map's trees sway in its wind (vr_wind.hpp): cut-out (`{`) faces of a brush entity
// whose texture is named as leaves (bough, twig, branch, leaf, fern, foliage).
//
// - A bough is the faces that share one texture placement (as the map's generator or a mapper lays a picture on a brush):
//   its root is their vertex nearest the picture's foot. It turns about that root as a whole: nothing opens at the
//   trunk, and its faces stay together.
// - Told to the vertices as the brush models' buffer is made: the liquids' two numbers, which no such face uses
//   (glvert_t: swellpin below 0, the bough's number plus how freely it swings, under 1; centre, its root). Higher over
//   the ground swings more. The number: what your hands, blades and fire do to a bough (vr_treeboughs.hpp).
// - Moved in the vertex shader of the cut-outs alone (world_vertex_shader, MODE alpha test): opaque surfaces, their depth
//   pre-pass and every other program are as they were, and a map without boughs doesn't even read the two numbers.
//   Only where it is drawn moves: it is lit, holed (a bough blown off) and shadowed where it hangs at rest, so the baked
//   shadows, the dynamic ones and the holes keep to it.
// - No sway on the Quest: its time goes on the trees as they are (2026-12-19: the hub's hills, 2.8 ms of 14.8 the
//   pines'). Its vertices are told, but the two numbers are read only while a bough is touched, cut or burnt
//   (vr_treeboughs.hpp); until then the cut-outs are drawn with what they had.
#pragma once

#include "Zancle/Vocabulary/Span.hpp"

#include <glm/vec3.hpp>

struct qmodel_s;

namespace qvr::treesway
{

struct Stats
{
    int   boughs{0}, faces{0};
    float ms{0.f};
};
[[nodiscard]] const Stats& stats();

inline constexpr int MOST_BOUGHS = 1024; // numbered: the rest only sway (the last number: "one of the rest")

struct Bough
{
    glm::vec3 root{0.f}, tip{0.f};
    float     foot{-1e30f}, head{1e30f}; // the picture's, as far as the faces reach
    float     swing{1.f};
};
// The map's boughs by number (empty: none).
[[nodiscard]] za::Span<const Bough> boughs();
// The bough `face` of the world model `m` is of (-1: none), and the first face that can be one.
[[nodiscard]] int boughOf(const qmodel_s& m, int face);
[[nodiscard]] int firstFace();

} // namespace qvr::treesway
