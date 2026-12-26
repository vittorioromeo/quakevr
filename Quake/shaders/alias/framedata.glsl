// the frame data the alias shaders read (vr/vr_lighting.cpp); its own names, since the alias
// instance buffer has a ViewProj, Fog, EyePos and ScreenDither of its own.
#include "common/stereo_views.glsl"
layout(std140, binding=0) uniform FrameDataUBO
{
#ifdef QVR_MULTIVIEW
	mat4	FrameViewProjMono;
#else
	mat4	FrameViewProj;
#endif
	vec4	FrameFog;
	vec4	FrameSkyFog;
	vec3	FrameWindDir;
	float	FrameWindPhase;
	float	FrameScreenDither;
	float	FrameTextureDither;
	float	ShadowBias;
	float	DlightAngle;
#ifdef QVR_MULTIVIEW
	vec3	FrameEyePosMono;
#else
	vec3	FrameEyePos;
#endif
	float	FrameTime;
	float	ZLogScale;
	float	ZLogBias;
	uint	NumLights;
	uint	ShadowFlags;
	vec4	LightTweak;
	vec4	Parallax;
	vec4	Parallax2;
	vec4	FrameWater; // QVR: the rest as FRAMEDATA_BUFFER's, up to SceneTone
	vec4	FrameWater2;
	vec4	FrameCausticsOrigin;
	vec4	FrameCausticsScale;
	vec4	FrameDetail;
	vec4	SceneTone; // QVR: x the brightest models write (vr/vr_tonemap.cpp), yzw the force grab glow's colour
	vec4	FrameWater3; // QVR: zw your own wounds' relief, burns' and blood's (vr/vr_wounds.cpp: vr_wounds_bump_burns, vr_wounds_bump_blood)
	vec4	RetroLight[6]; // QVR: retro lighting (vr/vr_retrolight.h), as FRAMEDATA_BUFFER's
	vec4	FrameRipple; // QVR: as FRAMEDATA_BUFFER's, up to the teleporters shown (QVR_BEHIND_SHOWN_GATE)
	vec4	FrameRippleAt[32];
	vec4	FrameRippleAmp[8];
	vec4	FrameDecalClock;
	vec4	FrameWaterCube;
	vec4	FrameWaterCube2;
	vec4	FramePortalPlane[8];
	vec4	FramePortalMin[8];
	vec4	FramePortalMax[8];
};

#include "common/scene_tone.glsl"
