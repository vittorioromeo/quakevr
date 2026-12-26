QVR_BLOCK
{
	float Time;
	vec4 Params;
	vec4 Center;
	vec4 Radii;
	vec4 Viewport;  // the scene's, in the framebuffer's pixels
	vec4 CopyRect;  // the part copied, in the viewport's pixels (x0, y0, x1, y1)
	vec2 CopySize;  // the viewport's pixels the copy's width and height stand for (its texture's)
	QVR_TEX Scene_;     // the copy (unit 6: linear, clamped)
};
#define Scene QVR_ARRAY(Scene_)
