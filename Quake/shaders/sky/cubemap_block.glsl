QVR_BLOCK
{
	int FirstCall; // (world/bindless.glsl's)
	QVR_TEX Skybox_;
};
#define DRAW_ID (FirstCall + gl_DrawID)
#define Skybox QVR_CUBE(Skybox_)
