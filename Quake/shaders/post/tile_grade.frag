// =============
// The direct path's finish (vr/vr_tonemap.cpp VR_Finish_Draw): over an eye drawn straight into its swapchain image, the
// post-process's steps after the tone curve (bullet time's look, the comfort vignette, the grade, the dither), each pixel
// read where the scene left it (the chain's later step reads it: in the tile, on a tiler). The scene in a float image of
// the tile's: the tone curve too, which its own shaders do else. The post-process's own block and snippets, so both look
// the same.
// =============
#include "common/noise.glsl"
#include "post/postprocess.glsl"
layout(location=0) out vec4 out_fragcolor;

void main()
{
	out_fragcolor = subpassLoad(QvrTileColor); // (the pixel as the scene left it)
	vec2 pp_size = PostView.xy;
	if (Tone.x > 0.0)
		out_fragcolor.rgb = QvrTonemap(out_fragcolor.rgb * Tone.x, Tone.yz);
#include "post/grade_dither.glsl"
	out_fragcolor.a = 1.0;
}
