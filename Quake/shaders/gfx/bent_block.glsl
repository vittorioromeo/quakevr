QVR_BLOCK
{
	mat4 Mvps[2]; // each eye's
	vec4 Eyes[2];
	vec4 Fog; // rgb, density (the frame's)
	vec4 Counts; // the mesh's first vec4, its vertices, the curve's first vec4, its samples (whole)
	vec3 Light;
	vec2 Along;   // period, scale
	float Tone;
	int HasFullbright;
	QVR_TEX Skin_;
	QVR_TEX Fullbright_;
};
#define MVP Mvps[QVR_VIEW]
#define Eye Eyes[QVR_VIEW].xyz
#define Skin QVR_2D(Skin_)
#define Fullbright QVR_2D(Fullbright_)
