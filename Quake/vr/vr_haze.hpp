// vr_haze.hpp -- heat haze: the air shimmering over lava, round explosions and over flames.
//
// What is behind hot air is drawn bent: after the translucent pass (VR_Haze_Draw, r_passes.h), the part of the
// scene the hot air covers on screen is copied (resolved, with multisampling), and invisible volumes are drawn over
// the scene with a shader that reads the copy a little off to the side. The volumes: a layer kLavaHeight units deep
// over every level lava face of the world (its top and, where the lava meets rock, its sides: vr_water.cpp's lava
// tops, made with the geometric waves' mesh), a sphere round each explosion growing and fading over most of a second
// (VR_HazeExplosion, cl_tent.c), and a tall ellipsoid over each flame model (progs/flame*.mdl) near the eye. The shader
// follows the view ray through the volume (the lava layer hotter near the surface, a sphere denser in its middle,
// stopped by the scene: vr_water.cpp's scene distances), and the bend is a shift in the world by a rising 3D noise at
// a point on that ray, projected: the same air in both eyes. What is in front of the hot air is not read into it (by
// the scene's distances), and the particles drawn after it stay sharp. vr_heat_haze (0 off .. 1).

#pragma once

#include "r_passes.h"

namespace qvr::haze
{

// Whether a pass that bends what is behind it has the scene's distances to stop at (r_view_t::wants_distances): not
// through a teleporter, whose depth is oblique. Without them the scene is taken for endlessly far.
[[nodiscard]] inline bool hasDistances(const r_view_t& v)
{
    return v.kind != R_VIEW_PORTAL;
}

// VR stopped (stereo::releaseTargets): the copies of the scene freed (made again at their next use).
void releaseTargets();

// The scene's colour under `box` of the view's area (from its corner), of each of its eyes, copied (resolved) to the
// same place in an image of the scene targets' allocated size, kept for this kind of view (the eyes, the window's), for
// a pass that bends what is behind it: the heat haze, bullet time's trails (vr_bttrails.cpp). Between the scene's
// passes. 0: none; `copySize` its size.
[[nodiscard]] qvk_tex copyScene(const r_view_t& v, const qvk_rect& box, float copySize[2]);

} // namespace qvr::haze
