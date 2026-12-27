// The textures of an instance: they may differ inside a draw (QVR_MIXED_TEXTURES)
#define ALIAS_TEX_SKIN 0
#define ALIAS_TEX_FULLBRIGHT 1
#define ALIAS_TEX_NORMAL 2 // the normal map, its heights in a
#define ALIAS_TEX_SKINMASK 3 // make_skin_masks.py: where skin, gloves, seams are
#define ALIAS_TEX_GLOVE 4 // a glove's painted layer
#define ALIAS_TEX_GLOVEHEIGHT 5 // ... its relief
#define ALIAS_TEX_NAIL 6 // the painted nails' mask

struct InstanceData
{
	vec4	WorldMatrix[3];
	vec4	LightColor; // xyz=LightColor w=Alpha
	int		Pose1;
	int		Pose2;
	float	Blend;
	int		Padding;
	vec4	LightDir; // QVR: xyz towards the model's light, w how much it replaces the fixed direction
	vec4	Glow; // QVR: x the force grab glow (vr/vr_fgfx.cpp), y 1 + the bumps' strength on its own light (vr_normalmap_models), negative unless shaded on a par with the world (vr_model_light_parity), z the fullbright boost (vr/vr_emissive.cpp), w parallax mapping's depth in units
	vec4	Ambient[6]; // QVR: the light around it (vr/vr_ambient.cpp): xyz +X -X +Y -Y +Z -Z over the model's own, [0].w how much it applies, [1].w how much of the directional shading stays
	vec4	Surface; // QVR: rim light and reflections (vr/vr_envmap.cpp): x the rim light's strength, y the reflections', z the cube's mip level they read
	vec4	AO; // QVR: dynamic ambient occlusion (vr/vr_ao.cpp): x its own group (0 none), y how much of its baked per-vertex occlusion applies; z its normal map's strength
	vec4	Wound; // QVR: wounds painted on it (vr/vr_wounds.cpp): x its mask's layer + 1 (0 none), yz the mask's size in texels, w the time
	vec4	WoundSide; // QVR: (vr/vr_wounds.cpp) xy the bones of its right side (bits 0..23, 24..47, as whole numbers: your body's mask is one a side), z painting only side z - 1 (0: all; drawn, negative: -(the layer + 1) of the blood on yours not yours, chunky), w the blood's opacity
	vec4	Retro; // QVR: retro textures (common/retro.glsl): x its set (0 none), yz its skin's Quake size (0: the texture's own); w retro lighting's (lighting/retrolight.glsl): a Quake texel's share of the texture's (0: 1)
	vec4	PortalClip; // QVR: this instance's teleporter half
	vec4	RetroPart; // QVR: your body's parts by bone (vr/vr_retro.cpp bodyParts): xy the low bits of bones 0..23, 24..47, zw the high bits
	ivec4	Smooth; // QVR: r_lerpmodels 3 (vr/vr_animsmooth.cpp): x, y the first and fourth poses, z 1 + its bones' first row in SmoothSwing (0 none; -1 - it: rebuilt, vr_anim_smooth_rebuild), w 1 on (2 + its hit reaction's kicked bones' first row: vr/vr_hitreact.cpp)
	vec4	SmoothW; // QVR: ... the four poses' weights
	vec4	SkinTint; // QVR: bare forearms' ends tinted to the hand's skin (vr/vr_view.cpp skinTint): rgb times the skin, w how much (0 none)
	vec4	SkinTintRange; // QVR: ... where in the skin: x below this u, y from this v (none) to z (all), w below this v
	vec4	SkinTone; // QVR: skin-only tone, excludes painted wounds
	vec4	HotBlade; // QVR: an incandescent blade's glow only on its blade: xyz . pose + w, 0 at the blade's root to 1 (vr/vr_hotblade.cpp; zero: all of it)
	vec4	Glove; // QVR: gloves (vr/vr_view.cpp gloveLook): the leather's rgb, w the skin mask's channel (1 fingerless G, 2 full B; 0 none)
	vec4	GloveCuff; // QVR: ... a bare forearm's cuff: x below this u, from v y, its hem to v z, below v w (zero: none)
	vec4	Dent; // QVR: flesh dents (vr/vr_dents.cpp): x its rows' first in Dents, y their count (0 none), zw xy of its pose's origin in units
	vec4	DentScale; // QVR: ... its pose to units: xyz the scale, w z of the origin
	vec4	GloveShell; // QVR: a glove's shell (vr/vr_handrig.cpp gloveShells, vr_glove_thickness): x its thickness in the model's units (0: none drawn); y the painted leather's relief's strength (vr_glove_relief)
	vec4	Stump; // QVR: a ragdoll's stumps (vr/vr_ragdoll.cpp stumpLook): x its cut bones (bits 0..23), y how far round their joints the cut's flesh reaches (units; StumpFlesh)
	vec4	Nails; // QVR: painted nails (vr/vr_view.cpp nailLook): the polish's rgb, w 1 + its gloss (0 none; NailTex its mask)
	vec4	Barrel; // QVR: a hot gun barrel's glow (vr/vr_hotblade.cpp barrelInstance): x 1 (no mask) or 2 + its mask's first word in BarrelMasks (0: not a barrel), yz its ramp along the rest pose's x (x * y + z), w 1: the mask shown flat (painted)
	vec4	Recolor[4]; // QVR: an armed humanoid's recolour by its weapon (vr/vr_humlook.cpp): [0] the clothes' colour, its strength; [1] the pack's (a player's clothes, clothhue2: [2].y < 0, a hue shift: hue, saturation, lightness, the saturation's floor); [2] their lightness factors and tint shares (clothes xy, pack zw); [3] x 1 + its mask's first word in HumMasks (0: none), yz the mask's size, w the mask shown
	vec4	Elite; // QVR: the elite marker (vr/vr_humlook.cpp eliteGlow; ModelRimReflect): rgb its glow times its strength, w its rim power in halves (whole part) and half its fill share (fraction; zero: none)
	uint	Textures[8]; // its textures (QVR_TEX), in ALIAS_TEX_*'s order
	ivec4	Motion; // QVR: temporal AA (vr/vr_temporal.cpp): x its vertices' slot this frame in MotionCur, y last frame's in MotionPrev (-1 none), z 1: one of the player's own, drawn at the flatscreen model FOV
};

#include "common/stereo_views.glsl"
QVR_BUFFER(1) readonly buffer InstanceBuffer
{
	float	BatchDlightsFlat; // QVR (C5h): 1 the batch's dynamic lights added flat on the CPU (your body, vr_gl_alias_body 2): ModelDynamicLights skips them
	vec4	BatchFog; // (w negative: overbright models)
	float	BatchScreenDither;
	float	FlatFovScale; // QVR: flatscreen play's model FOV (vr/vr_flatplay.cpp modelFov): x and y's scale round the view axis, 0 none
	float	FlatFovNear;
	float	FlatFovFar;
	int		BatchBaseVertex; // QVR (questopt5-12): the draws' base vertex (gl_mesh.c's pools): off gl_VertexID, the model's own vertex
	uint	BatchPoseBase; // QVR (questopt5-12): its poses' first element in PackedPosNor (the whole pool bound: gl_mesh.c; 0: its own range)
	uint	BatchFracBase; // QVR (questopt5-12): ... and in PoseFrac
	InstanceData instances[];
};
