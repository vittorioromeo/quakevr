#if BINDLESS
	#extension GL_ARB_shader_draw_parameters : require
	#define DRAW_ID			gl_DrawIDARB
#else
	layout(location=0) uniform int DrawID;
	#define DRAW_ID			DrawID
#endif
#ifdef QVR_PROBE_DRAWID0 // vr_gles_define's probe (vr/vr_glsafe.cpp): every call as the first
	#undef DRAW_ID
	#define DRAW_ID			0
#endif
