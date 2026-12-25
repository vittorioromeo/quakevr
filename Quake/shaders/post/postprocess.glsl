// the eyes' bloom (vr_bloom.cpp), under-water view (vr/vr_water.cpp), tone curve, grade and dither (vr/vr_tonemap.cpp)
layout(binding=2) uniform sampler2D BloomTexture; // QVR: an eye's glow (vr_bloom.cpp)
layout(location=1) uniform float BloomStrength; // QVR
layout(binding=6) uniform sampler2D WaterScene; // QVR: GammaTexture read smoothly, under water (vr/vr_water.cpp)
layout(location=2) uniform vec4 WaterParams; // QVR: time, wobble and blur (of the height; both 0: not under water)
layout(location=3) uniform vec4 WaterProj; // QVR: the projection: ndc x = x + y * left / forward, ndc y = z + w * up / forward
layout(location=4) uniform vec3 WaterFwd; // QVR: the eye's axes in the world
layout(location=5) uniform vec3 WaterLeft; // QVR
layout(location=6) uniform vec3 WaterUp; // QVR
layout(binding=3) uniform sampler3D GradeLUT; // QVR: the eye's colour grade (vr_grade; vr/vr_tonemap.cpp)
layout(location=7) uniform vec4 Tone; // QVR: exposure (0: no tone curve), the curve's knee and white point, the grade's strength (0: none)
layout(location=8) uniform vec4 Dither; // QVR: the eye's last dither: amplitude (0: none), the right eye's own noise (1), frame offset (0: fixed), unused
layout(location=9) uniform vec4 SlowLook; // QVR: bullet time's look (vr/vr_bullettime.cpp): strength (0: none), desaturation, vignette; w: the comfort vignette (vr_input.cpp)
layout(location=10) uniform vec3 SlowTint; // QVR: ... its tint
layout(binding=7) uniform sampler2D VisorMask; // QVR: the flat-screen visor's layer (vr/vr_visor.cpp): its alpha left out of bullet time's look
layout(location=11) uniform vec4 VisorRect; // QVR: ... the view's rectangle it covers (x, y, w, h; w 0: none)
layout(location=12) uniform vec4 PostView; // QVR: the view's drawn size (xy, pixels: its targets may be larger, dynamic resolution's ceiling: vr/vr_stereo.hpp ViewSize), zw its lower left corner in the target (0 but the in-tile pass's part of an image: vr_eye_rect_place)
layout(location=13) uniform vec4 BloomMap; // QVR: QvrViewUV's map of the glow (vr/vr_bloom.cpp)
layout(location=14) uniform vec4 SceneMap; // QVR: ... of the scene's colours (WaterScene)
layout(location=15) uniform vec4 WaterTile; // QVR: splitscreen (uwseat): the seat's tile this draw warps in (x, y, w, h, pixels; w 0: the whole view)

#include "common/tone.glsl"
#include "common/view_uv.glsl"
