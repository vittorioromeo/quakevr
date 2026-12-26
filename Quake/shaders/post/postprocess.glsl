// the eyes' bloom (vr_bloom.cpp), under-water view (vr/vr_water.cpp), tone curve, grade and dither (vr/vr_tonemap.cpp)
QVR_BLOCK
{
	vec4 Params;
	vec4 WaterParams[2]; // QVR: time, wobble and blur (of the height; both 0: not under water)
	vec4 WaterProj[2]; // QVR: the projection: ndc x = x + y * left / forward, ndc y = z + w * up / forward
	vec4 Tone; // QVR: exposure (0: no tone curve), the curve's knee and white point, the grade's strength (0: none)
	vec4 Dither; // QVR: the eye's last dither: amplitude (0: none), the right eye's own noise (1), frame offset (0: fixed), the second eye's own of a pass of both (1)
	vec4 SlowLook; // QVR: bullet time's look (vr/vr_bullettime.cpp): strength (0: none), desaturation, vignette; w: the comfort vignette (vr_input.cpp)
	vec4 VisorRect; // QVR: ... the view's rectangle it covers (x, y, w, h; w 0: none)
	vec4 PostView; // QVR: the view's drawn size (xy, pixels: its targets may be larger, dynamic resolution's ceiling: vr/vr_stereo.hpp ViewSize), zw its lower left corner in the target (0 but the in-tile pass's part of an image: vr_eye_rect_place)
	vec4 BloomMap; // QVR: QvrViewUV's map of the glow (vr/vr_bloom.cpp)
	vec4 SceneMap; // QVR: ... of the scene's colours (WaterScene)
	vec4 WaterTile; // QVR: splitscreen (uwseat): the seat's tile this draw warps in (x, y, w, h, pixels; w 0: the whole view)
	vec3 WaterFwd[2]; // QVR: the eye's axes in the world
	vec3 WaterLeft[2]; // QVR
	vec3 WaterUp[2]; // QVR
	vec3 SlowTint; // QVR: ... its tint
	float BloomStrength; // QVR
	QVR_TEX GammaTexture_;
	QVR_TEX PaletteLUT_;
	QVR_TEX BloomTexture_; // QVR: an eye's glow (vr_bloom.cpp)
	QVR_TEX WaterScene_; // QVR: GammaTexture read smoothly, under water (vr/vr_water.cpp)
	QVR_TEX GradeLUT_; // QVR: the eye's colour grade (vr_grade; vr/vr_tonemap.cpp)
	QVR_TEX VisorMask_; // QVR: the flat-screen visor's layer (vr/vr_visor.cpp): its alpha left out of bullet time's look
};
#define GammaTexture QVR_ARRAY(GammaTexture_)
#define PaletteLUT QVR_U3D(PaletteLUT_)
#define BloomTexture QVR_ARRAY(BloomTexture_)
#define WaterScene QVR_ARRAY(WaterScene_)
#define VisorMask QVR_2D(VisorMask_)

#include "common/tone.glsl"
#include "common/view_uv.glsl"
