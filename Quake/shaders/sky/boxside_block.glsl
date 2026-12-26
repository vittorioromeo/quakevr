QVR_BLOCK
{
	vec4 BoxFog; // QVR: was Fog
	float BoxDither; // QVR: was ScreenDither
	QVR_TEX Tex_;
};
#define Tex QVR_2D(Tex_)
