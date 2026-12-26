QVR_BLOCK
{
	vec4 Eye;       // xyz, w the trails' clock (real seconds)
	vec4 Params;    // x strength, y the scene's distances (1) or none (0)
	vec4 Viewport;  // the scene's, in the framebuffer's pixels
	vec4 CopyRect;  // the part copied, in the viewport's pixels (x0, y0, x1, y1)
	vec2 CopySize;  // the copy's size, in the viewport's pixels (vr_haze.cpp copyScene)
	QVR_TEX Scene_;     // the copy (vr_haze.cpp copyScene)
};
#define Scene QVR_ARRAY(Scene_)
