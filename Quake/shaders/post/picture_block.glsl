QVR_BLOCK
{
	vec4 Place; // where it goes, in the target: x0, y0, x1, y1 from 0 to 1, y up as in GL
	vec4 Part;  // which part of the picture, the same
	vec4 Tint;
	QVR_TEX Picture_;
};
#define Picture QVR_2D(Picture_)
