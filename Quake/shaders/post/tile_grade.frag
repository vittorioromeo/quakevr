// =============
// VR_InTileFragmentGLSL -- QVR
//
// The in-tile pass's fragment shader (vr/vr_tonemap.cpp drawInTile): over an eye drawn straight into its swapchain
// image, the post-process's steps after the tone curve (bullet time's look, the comfort vignette, the grade, the dither),
// each pixel read where the scene left it (GL_EXT_shader_framebuffer_fetch: in the tile, on a tiler). The post-process's
// own uniforms and snippets (vr/vr_glsl.h), so both look the same.
// =============
#extension GL_EXT_shader_framebuffer_fetch : require
#include "common/noise.glsl"
#include "post/postprocess.glsl"
layout(location=0) inout vec4 out_fragcolor; // (the pixel as the scene left it)

void main()
{
	vec2 pp_size = PostView.xy;
#include "post/grade_dither.glsl"
	out_fragcolor.a = 1.0;
}
