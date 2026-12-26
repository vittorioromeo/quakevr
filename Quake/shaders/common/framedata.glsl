#include "common/stereo_views.glsl" // single-pass stereo: each view's ViewProj and EyePos (multiview twins only)
layout(std140, binding=0) uniform FrameDataUBO
{
#ifdef QVR_MULTIVIEW
	mat4	ViewProjMono;
#else
	mat4	ViewProj;
#endif
	vec4	Fog;
	vec4	SkyFog;
	vec3	WindDir;
	float	WindPhase;
	float	ScreenDither;
	float	TextureDither;
	float	ShadowBias; // QVR: vr/vr_lighting.cpp
	float	DlightAngle; // QVR
#ifdef QVR_MULTIVIEW
	vec3	EyePosMono;
#else
	vec3	EyePos;
#endif
	float	Time;
	float	ZLogScale;
	float	ZLogBias;
	uint	NumLights;
// the frame data's Quake VR fields (lights, liquids, detail, tone)
	uint	ShadowFlags; // QVR
	vec4	LightTweak; // QVR: lightmap contrast, the normal maps' share of the baked light, specular intensity, normal map strength
	vec4	Parallax; // QVR: parallax mapping: depth in units (0 off), the distance it ends at, the most steps; w specular anti-aliasing (vr_specular_aa, 0 off)
	vec4	Parallax2; // QVR: ... x the steps refining the hit (vr_parallax_refine), y z the cosines its grazing fade starts and ends at (vr_parallax_grazing; 0 0: none), w 1: the hits' depth written (vr_parallax_depth_write)
	vec4	Water; // QVR: liquids (vr/vr_water.cpp): waves, fresnel, refraction (0: no scene to read), glints
	vec4	Water2; // QVR: lava glow, caustics (0 off), the eye in a liquid (1), unused
	vec4	CausticsOrigin; // QVR: xyz where the liquid volume (LiquidVolume) starts, in the world; w its cell size
	vec4	CausticsScale; // QVR: xyz one over its size in units; w 1: the scene's distances to refract by and for the foam (LiquidDepth)
	vec4	Detail; // QVR: detail textures (vr/vr_detail.cpp): strength (0 off), the distance they start fading, where gone, the fine octave's scale (0 none)
	vec4	SceneTone; // QVR: x the brightest the world and models write (1: Quake's clamp; more in the eyes' float scene with vr_tonemap: vr/vr_tonemap.cpp), yzw the force grab glow's colour (vr/vr_fgfx.cpp)
	vec4	Water3; // QVR: x shoreline foam (vr/vr_water.cpp: vr_water_foam, 0 off), y the ripples' slopes in the shading, times their shape's (vr_water_ripple_normal), zw unused
	vec4	RetroLight[6]; // QVR: retro lighting (vr/vr_retrolight.h; all 0: off)
	vec4	Ripple; // QVR: splash ripples (vr/vr_water.cpp: vr_water_ripples): x how many, y their rings' speed (units/s), z the wave number, w the share of them in the geometry
	vec4	RippleAt[32]; // QVR: ... each's centre (xy), the surface's height (z), its age in seconds (w)
	vec4	RippleAmp[8]; // QVR: ... each's height now, in units (four a vec4)
	vec4	DecalClock; // QVR: the decals on the world (vr/vr_decals.cpp, QVR_DECAL_FUNCTIONS): x now on their clock, y vr_decal_life, z 1 on (0: none, or drawn as meshes), w the decals' retro textures set (vr_retro.h; 0 none)
	vec4	WaterCube; // QVR: water reflections (vr/vr_envmap.cpp: vr_water_reflections): the water cube's centre (xyz), strength (w, 0 off)
	vec4	WaterCube2; // QVR: ... the height of the surface it is for, how far from its centre it fades out, its sharpest mip level read, its last
	vec4	PortalPlane[8]; // QVR: teleporters (vr/vr_portals.cpp: vr_portals): the side shown in this view, its plane (normal, distance)
	vec4	PortalMin[8]; // QVR: ... its box (xyz), how much of the view through it is shown (w, 0 none)
	vec4	PortalMax[8]; // QVR: ... its box (xyz)
	vec4	PortalUV; // QVR: scene viewport to portal composite pixels
	vec4	TeleportLook; // QVR: starry surface size and opacity
	vec4	AmbientLight; // QVR: the baked light's own fill light (vr/vr_lighting.cpp: vr_ambient_light): x is the share of Quake's full light added to the lightmap before its contrast (0 none); y the ceiling of the baked light (vr_light_cap, in Quake's full light; 0 none), z how softly it is reached (0 hard .. 1 soft), w unused
	vec4	PermDecals; // QVR: the permanent decals' layer (vr/vr_permdecals.cpp, QVR_PERMDECAL_FUNCTIONS): x 1 on (0 none; 2 Quake's own textures drawn nearest, 3 every texture: TexMgr_NearestKind), y its atlas's slots a row, z one over its side in texels
	vec4	Parallax3; // QVR: parallax mapping, more: x where the surface's polygon sits in the relief (0 its top, 1 its bottom: the world's); y the depth write's split
	vec4	DecalCarve; // QVR: the carved decals (vr/vr_decals.cpp, QVR_DECAL_FUNCTIONS' CarveAt): x the depth's multiplier (0 off), y the rim's, z the most steps a ray takes, w the distance past which they are flat
	vec4	Foam[3]; // QVR: the shoreline foam's look, each liquid's (vr/vr_water.cpp foamLook, LiquidFoam; 0 water, 1 lava, 2 slime): x its opacity (0 off), y how finely it is broken up, z how far it reaches (times), w its wavy edge (units, 0 off)
	vec4	FoamColor[3]; // QVR: ... its colour (rgb); the three w's: where the moon is, the water's glints' light (vr_water.cpp moonGlint, z 0: none)
	vec4	FoamBreath[3]; // QVR: ... its breathing: x how much the band grows and shrinks (a share of its width, 0 none), y how fast, z how unevenly along the shore, w unused
	vec4	BloodInfo; // QVR: blood in the liquids (vr/vr_water.cpp: vr_water_blood; LiquidBlood): x how many clouds (0 none); y how much the marks' blood follows the textures' relief (BloodRelief, 0 off); zw unused
	vec4	BloodAt[16]; // QVR: ... each's centre (xy), the surface's height (z), its radius now (w)
	vec4	BloodAmp[4]; // QVR: ... each's strength now (four a vec4)
	vec4	SceneViewport; // QVR: the scene's viewport in its targets' pixels (x, y, width, height: R_SceneViewport; under dynamic resolution a part of larger targets, vr/vr_stereo.hpp ViewSize)
	vec4	LightmapScale; // QVR (brushgrow): the world vertices' lightmap coordinates times xy: the texture's size now (a growth in place makes it taller), zw unused
	vec4	CarveLook[8]; // QVR: carvetex (8: QVR_GEOMOD_LOOKS), the carved insides' tuned looks (vr/vr_geomod_rock.cpp): x saturation, y colour scale, z colour offset, w uv scale; a call's QVR_CF_LOOK names its row
	vec4	GatePicture[3]; // QVR: the hub gate's picture (vr/vr_gatepicture.cpp; LiquidGatePicture): its eye (xyz), how much of it shows (w, 0 none); the gate's box
	vec4	Wind[6]; // QVR: the map's gusts of wind (vr/vr_wind.cpp VR_WindFrame says each number; QVR_WIND_GLSL)
	vec4	Flash[3]; // QVR: lightning (vr/vr_lightning.cpp VR_LightningFrame says each number; vr_glsl_flash.h)
	vec4	Bolt[31]; // QVR: ... its bolt's pieces, on the plane a unit away its way: from, to (QVR_BOLT_SEGMENTS)
// the frame data's Quake VR fields (lights, liquids, detail, tone)
	vec4	BloodSheen; // QVR: wet/glossy blood decal sheen (vr/vr_decals.cpp VR_BloodSheenFrame): x min, y max, z dry seconds, w enabled
};

vec3 ApplyFog(vec3 clr, vec3 p)
{
	float fog = exp2(-Fog.w * dot(p, p));
	fog = clamp(fog, 0.0, 1.0);
	return mix(Fog.rgb, clr, fog);
}

#include "common/scene_tone.glsl" // the scene's colours clamped, or rolled off straight into the eye's image (vr/vr_glsl.h)
