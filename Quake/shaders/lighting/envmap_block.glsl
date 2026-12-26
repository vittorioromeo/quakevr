#include "common/constants.glsl"
QVR_BLOCK
{
	mat4 FaceViewProj; // the cube's face's
	vec3 Centre;
	vec2 LightmapScale; // brushgrow: the vertices' lightmap coordinates to the texture now (R_LightmapVScale)
	float Contrast;
	float Ambient; // QVR: the room's own fill light (vr_ambient_light), as in the world shader
	int Textured; // 0: the colours (the weapons' cube); 1: the textures, 2: and a fullbright one
	float Styles[MAX_LIGHTSTYLES];
	QVR_TEX LMTex_;
	QVR_TEX Tex_;
	QVR_TEX FullbrightTex_;
};
#define LMTex QVR_2D(LMTex_)
#define Tex QVR_2D(Tex_)
#define FullbrightTex QVR_2D(FullbrightTex_)
