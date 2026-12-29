// vr_bloom.hpp -- glow around bright things (vr_bloom): lamps, fullbright buttons and panels,
// muzzle flashes and explosions. Each eye's scene is reduced to a quarter, keeping what is brighter
// than vr_bloom_threshold (white and coloured light weighted apart), then halved twice more
// (dual-filter taps) and brought back up to the quarter (3 x 3 tent taps), each level adding its own
// glow on the way: a tight halo from the quarter, a wide soft glow from the smallest. How much of
// the view glows (one texel, from the smallest level) weakens it (vr_bloom_adapt). The result is
// added by the eye's post-processing (VR_PostDraw), so there is no pass at the scene's full size:
// six small passes an eye (or both eyes' in one), all at a sixteenth of the pixels or less, the
// result added by one bilinear tap (archive/ROUND22.md, "Cheaper bloom": once four levels and four taps).

#pragma once

#include "vk/qvk.h"

#include <glm/vec4.hpp>

struct r_view_s;

namespace qvr::bloom
{

// Makes the glow of an eye's (or both eyes') or the spectator camera's finished scene, v.composite, into v.bloom (0:
// none): VR_Bloom_Between, or once the tint and the warp are over it (stereo::finishScene). Each eye's and the spectator's stays until its own next one.
void make(r_view_s& v);

// How the glow of a view whose drawn part is width x height is read (common/view_uv.glsl): the post-process's BloomMap,
// the mirror's.
[[nodiscard]] glm::vec4 map(qvk_image glow, int width, int height);

// Flatscreen play's window (vr_flatlook.cpp): the glow of `scene` (width x height, sampled bilinearly) at `strength`
// (vr_bloom's other settings), in its own chain (a quarter of the scene's size, the strength in it), 0 for none. The
// eyes' are untouched.
[[nodiscard]] qvk_image makeFlat(int seatIndex, qvk_tex scene, int width, int height, float strength);

// VR stopped (stereo::releaseTargets): the eyes' and the spectator camera's chains freed (made again at their next use).
void releaseTargets();
void trimFlat(unsigned idle);

} // namespace qvr::bloom
