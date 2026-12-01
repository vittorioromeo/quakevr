// vr_haze.hpp -- heat haze: the air shimmering over lava, round explosions and over flames.
//
// What is behind hot air is drawn bent: after the translucent pass (VR_DrawHeatHaze, gl_rmain.c), the part of the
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

namespace qvr::haze
{


// VR stopped (stereo::releaseTargets): the copies of the scene freed (made again at their next use).
void releaseTargets();

// The scene's colour under (x0, y0) .. (x1, y1) of `viewport` (the scene's, VR_SceneTarget) copied (resolved) to the
// same place (from the viewport's corner) in a texture of the scene targets' allocated size, kept for this view's slot
// (the eyes', the spectator camera's), for a pass that bends what is behind it: the heat haze, bullet time's trails
// (vr_bttrails.cpp). 0: none; `copySize` its texture's size. The scene's framebuffer bound again after (R_SetupGL).
[[nodiscard]] unsigned copyScene(
    unsigned  sceneFbo,
    unsigned  color,
    int       samples,
    const int viewport[4],
    int       x0,
    int       y0,
    int       x1,
    int       y1,
    float     copySize[2]);

} // namespace qvr::haze
