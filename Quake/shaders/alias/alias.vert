#include "common/constants.glsl"
// LAYERED: a shadow map's casters drawn once into all their faces (vr/vr_lighting.cpp, vr_shadow_layered)
#include "alias/instances.glsl"
#if LAYERED // QVR: each draw's instance (low 16 bits) and face (the rest), the faces' view-projections
QVR_BUFFER(7) readonly buffer FaceBuffer
{
	mat4	FaceViewProj[6];
	uint	FaceDraws[];
};
// Grouped draws start after two mesh offsets. Direct fallback draws start at zero.
#define ALIAS_INSTANCE_ID int(FaceDraws[gl_InstanceIndex] & 0xFFFFu)
#define ALIAS_VERTEX_ID (gl_VertexIndex - gl_BaseVertex)
#define ALIAS_POSE_BASE (gl_BaseInstance == 0 ? BatchPoseBase : FaceDraws[gl_BaseInstance - 2])
#define ALIAS_FRAC_BASE (gl_BaseInstance == 0 ? BatchFracBase : FaceDraws[gl_BaseInstance - 1])
#else
#define ALIAS_INSTANCE_ID QVR_INSTANCE
#define ALIAS_VERTEX_ID (gl_VertexIndex - BatchBaseVertex) // QVR (questopt5-12): the model's own vertex (drawn by base vertex)
#define ALIAS_POSE_BASE BatchPoseBase
#define ALIAS_FRAC_BASE BatchFracBase
#endif
invariant gl_Position; // QVR: the models' depth pre-pass (glprogs.alias_depth) gives the very same depths

struct PoseVertex
{
	vec3 pos;
	vec3 nor;
	float ao;
};

#if POSEVERTTYPE == 1 // PV_IQM (Skeletal)
	layout(location=0) in vec3 in_pos;
	layout(location=1) in vec4 in_nor;
	layout(location=2) in vec2 in_uv;
	layout(location=3) in vec4 in_weights;
	layout(location=4) in uvec4 in_indices;

	QVR_BUFFER(2) readonly buffer PoseBuffer
	{
		mat3x4 BonePoses[];
	};

	vec3 bind_pos; // QVR: in_pos, a bare forearm's hand's end inside the arm folded in (QVR_ALIAS_VS_HANDFOLD)
	PoseVertex GetPoseVertex(uint pose)
	{
		mat3x4 blendmat = BonePoses[pose + uint(in_indices.x)] * in_weights.x; // GLSL ES: no implicit int to uint conversion
		blendmat += BonePoses[pose + uint(in_indices.y)] * in_weights.y;
		if (in_weights.z + in_weights.w > 0.0)
		{
			blendmat += BonePoses[pose + uint(in_indices.z)] * in_weights.z; // GLSL ES: no implicit int to uint conversion
			blendmat += BonePoses[pose + uint(in_indices.w)] * in_weights.w;
		}
		mat4x3 anim = transpose(blendmat);
		// Ragdoll occlusion is negated in the fourth byte of the bind normal.
		return PoseVertex((anim * vec4(bind_pos, 1.0)).xyz, (anim * vec4(in_nor.xyz, 0.0)).xyz, in_nor.w < 0.0 ? -in_nor.w : 1.0);
	}

#else // PV_QUAKE1 || PV_MD3
	layout (location = 0) in vec2 in_uv;

	QVR_BUFFER(2) readonly buffer BlendShapeBuffer
	{
		uvec2 PackedPosNor[];
	};
#if POSEVERTTYPE == 0 // QVR: each pose's vertex dequantised (vr/vr_mdldequant.cpp): its offset from the stored bytes, in steps (zero: the bytes)
	QVR_BUFFER(11) readonly buffer PoseFracBuffer
	{
		uint PoseFrac[];
	};
	vec3 Dequantised (vec3 pos, uint index) // (none: the bytes exactly, the same instructions after as before)
	{
		uint frac = PoseFrac[ALIAS_FRAC_BASE + index];
		return frac == 0u ? pos : pos + unpackSnorm4x8(frac).xyz * 0.5;
	}
#endif

	PoseVertex GetPoseVertex (uint pose)
	{
		uvec2 data = PackedPosNor[ALIAS_POSE_BASE + pose + uint(ALIAS_VERTEX_ID)]; // the alias mesh pools' batches (BatchPoseBase, questopt5-12)
#if POSEVERTTYPE == 2 // PV_MD3
		PoseVertex ret;
		ret.pos = vec3((ivec3(data.xxy >> uvec3(0, 16, 0)) & 65535) - 32768);
		vec2 spherical = vec2((data.yy >> uvec2(16, 24)) & 255u) * (2.0 * 3.14159265 / 255.0); // GLSL ES: no implicit int to uint conversion
		float sinlat = sin(spherical.x);
		float coslat = cos(spherical.x);
		float sinlng = sin(spherical.y);
		float coslng = cos(spherical.y);
		ret.nor.x = coslng * sinlat;
		ret.nor.y = sinlng * sinlat;
		ret.nor.z = coslat;
		ret.ao = 1.0;
		return ret;
#else // PV_QUAKE1
		// Pose occlusion is the fourth position byte, except on muzzle flashes (gl_mesh.c).
		float ao = (data.y & 0x80000000u) != 0u ? 1.0 : float(data.x >> 24) * (1.0 / 255.0);
		return PoseVertex(Dequantised(vec3((data.xxx >> uvec3(0, 8, 16)) & 255u), pose + uint(ALIAS_VERTEX_ID)), unpackSnorm4x8(data.y).xyz, ao); // QVR: dequantised
#endif // POSEVERTTYPE
	}

#endif // POSEVERTTYPE check

#include "alias/vertex_functions.glsl" // the recoil steadied (ZeroBlend), the poses' occlusion
#include "alias/dents.glsl" // flesh dents (vr/vr_dents.cpp)
#include "common/flatfov_point.glsl" // flatscreen play's model FOV (FlatFovPoint)
// C4y (QUEST_OPTIMISATIONS.md 6ze): the models' plain forms lit at their vertices (MODEL_VERTEX_LIGHT,
// vr_gl_alias_vlight; the ES profile only, with no shadows or dynamic occlusion; retro lighting keeps its levels, not
// its blocks): the model's own light times its ambient cube and its occlusion, plus the dynamic lights (the plain
// loop's falloff and angle, every light tested by its reach; no sheen), worked out per vertex as Quake lit its models,
// not per pixel. A probe (vr_gl_alias_vlight 0): the early-return probes put ~1.8 ms of a fight's 3.3 ms of the models'
// shading in the per-pixel light, but this cut gained nothing (the same 8.37 ms with every solid model plain). The
// declarations (after the instance buffer).
#include "common/framedata.glsl"
#include "lighting/lights.glsl"
#if !QVR_DEPTH_ONLY && !WOUNDPAINT
layout(location=14) out vec3 out_vlight;
layout(location=15) out vec3 out_vdyn;
vec3 VertexLights(vec3 pos, vec3 n)
{
	vec3 total = vec3(0.);
	if ((ShadowFlags & 8u) == 0u)
		return total;
	bool darkplaces = (QVR_SETTINGS & QVR_NO_DLIGHT_FALLOFF) == 0u && (ShadowFlags & 16u) != 0u;
	float unit = (ShadowFlags & 32u) != 0u ? 1.0 / 128.0 : BatchFog.w < 0. ? 2.0 / 200.0 : 1.0 / 200.0;
	float angleScale = darkplaces ? 1.0 : 2.0;
	uint count = min(NumLights, 64u);
	for (uint k = 0u; k < count; k++)
	{
		if (Lights[k].shadow.w != 0.)
			continue;
		vec4 po = vec4(Lights[k].origin, Lights[k].radius);
		vec3 tl = po.xyz - pos;
		float d2 = dot(tl, tl);
		if (d2 >= po.w * po.w)
			continue;
		float inv = inversesqrt(max(d2, 1e-12));
		vec3 dir = tl * inv;
		float d = d2 * inv;
		vec4 sp = Lights[k].spot;
// DarkPlacesAtten, SpotCone
		float lit = (darkplaces ? clamp((1.0 - d / max(po.w, 1.0)) * 2.0 / (1.0 + (d / max(po.w, 1.0)) * (d / max(po.w, 1.0))), 0.0, 1.0) : (po.w - d) * unit) * (1.0 - smoothstep(0.0, 1.0, sp.w + dot(sp.xyz, dir)));
		if (lit <= 0.)
			continue;
		float amb = darkplaces ? Lights[k].minlight : 0.3;
		total += lit * mix(1.0, amb + (1.0 - amb) * angleScale * max(dot(n, dir), 0.0), DlightAngle) * Lights[k].color;
	}
	return total;
}
float r_avertexnormal_dot(vec3 vertexnormal, vec3 dir) // from MH
{
	float d = dot(vertexnormal, dir);
	if (d < 0.0)
		return 1.0 + d * (13.0 / 44.0);
	else
		return 1.0 + d;
}
#endif

#if !QVR_DEPTH_ONLY
#if MODE == ALIASSHADER_NOPERSP // QVR: ES without the extension: w-multiplied
	layout(location=0) noperspective out vec2 out_texcoord;
#else
	layout(location=0) out vec2 out_texcoord;
#endif
layout(location=2) out vec3 out_pos;
// the alias vertex shader's Quake VR outputs
layout(location=3) out vec3 out_nor; // QVR: per-pixel dynamic lights (vr/vr_lighting.cpp)
#if !WOUNDPAINT
layout(location=1) out vec4 out_color;
layout(location=2, component=3) out float out_depth; // QVR
layout(location=4) noperspective out vec2 out_coord; // QVR
layout(location=7) flat out float out_glow; // QVR
layout(location=7, component=1) flat out float out_fbboost; // QVR
layout(location=7, component=2) flat out float out_pdepth; // QVR: parallax mapping
layout(location=8) flat out vec4 out_bumplight; // QVR: xyz towards the model's light (world), w how much the bumps shade it
layout(location=5) flat out int out_instance; // QVR: its directional ambient (Ambient) for the fragment shader
layout(location=10) out vec4 out_morphpos; // QVR: where in the model's pose (byte) space: a gun's morph (times the model's scale, Ambient[3..5].w: vr/vr_render.cpp), an incandescent blade's mask (HotBlade: vr/vr_hotblade.cpp); w a hot barrel's glow ramp along its rest pose (Barrel)
layout(location=7, component=3) flat out float out_morph; // QVR: and how far (Ambient[2].w; 0 not morphing)
layout(location=3, component=3) out float out_vao; // QVR: the model's own occlusion here (vr/vr_ao.cpp), times its strength: 1 none
layout(location=9) flat out float out_woundside; // QVR: 1 on its right side (its wound mask's other layer: vr/vr_wounds.cpp)
layout(location=9, component=1) flat out float out_retroset; // QVR: its retro textures' set (common/retro.glsl; your body's by part)
layout(location=11) out vec3 out_restpos; // QVR: flesh dents (vr/vr_dents.cpp): where in the model's rest pose (units; zero: no dents)
layout(location=12) out vec4 out_restnor; // QVR: ... its normal there, and its flesh (w: 0 a weapon)
// the alias vertex shader's Quake VR outputs
layout(location=13) out vec4 out_stump; // QVR: a ragdoll's stumps (StumpFlesh): xyz the rest pose's place (units), w how near a cut joint (1: inst.Stump.y; 2 none)
// The vertex's clip position a frame ago (0: it does not move by itself; the camera's motion comes from the depth).
layout(location=6) out vec4 out_prevclip;
#endif // !WOUNDPAINT
#endif // !QVR_DEPTH_ONLY
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp): each vertex's world position kept a frame
#if !LAYERED && !WOUNDPAINT
QVR_BUFFER(13) writeonly buffer MotionCurBuffer { vec4 MotionCur[]; };
QVR_BUFFER(14) readonly buffer MotionPrevBuffer { vec4 MotionPrev[]; };
#endif

#if WOUNDPAINT
#include "alias/wound_paint_block.glsl"
const vec4 ShadowClip = vec4(0.0);
#else
QVR_BLOCK
{
	vec4 ShadowClip; // QVR: enabled only for clipped shadow casters
};
#endif
void main()
{
	InstanceData inst = instances[ALIAS_INSTANCE_ID];
#if !QVR_DEPTH_ONLY
	out_texcoord = in_uv;
#endif
#if QVR_DEPTH_ONLY || WOUNDPAINT
	// Dents still deform the mesh, but these paths do not shade the dent.
	vec3 out_restpos;
	vec4 out_restnor;
#else
	out_glow = inst.Glow.x; // QVR
	out_fbboost = inst.Glow.z; // QVR
	out_pdepth = inst.Glow.w; // QVR: parallax mapping's depth (vr_parallax_models)
#endif
// a jointed hand on a bare forearm (vr/vr_view.cpp skinTint: SkinTint.w < 0): its end inside the arm (bind x below
// SkinTintRange.x) folded onto the wrist's middle line (SkinTintRange.yz), a cone within the arm however the wrist
// bends, never through its skin
#if POSEVERTTYPE == 1
	bind_pos = in_pos;
	if (inst.SkinTint.w < 0.0 && in_pos.x < inst.SkinTintRange.x)
		bind_pos.yz = inst.SkinTintRange.yz;
#endif // a bare forearm's hand's end inside the arm folded in (vr/vr_view.cpp skinTint)
	PoseVertex pose1 = GetPoseVertex(uint(inst.Pose1));
	PoseVertex pose2 = pose1;
	// A spline can still give Pose2 weight when the two-pose blend is zero.
	if (inst.Pose2 != inst.Pose1 && (inst.Blend != 0.0 || inst.Smooth.w != 0))
		pose2 = GetPoseVertex(uint(inst.Pose2));
	mat4x3 worldmatrix = transpose(mat3x4(inst.WorldMatrix[0], inst.WorldMatrix[1], inst.WorldMatrix[2]));
// r_lerpmodels 3: along a spline through four poses, the limbs swung round their joints
	vec3 lerpedPos = mix(pose1.pos, pose2.pos, inst.Blend);
// r_lerpmodels 3 (vr/vr_animsmooth.cpp): the vertex along a spline through four poses (the lerp's two, the one before and
// the one expected after: weights SmoothW, all on one pose at a pose itself), plus its bone's swing (a rigged monster's:
// limbs keep their length mid-frame); the normal along the same spline, given to both poses for the shading after.
#if POSEVERTTYPE != 1
	if (inst.Smooth.w != 0)
	{
		PoseVertex pose0 = GetPoseVertex(uint(inst.Smooth.x));
		PoseVertex pose3 = GetPoseVertex(uint(inst.Smooth.y));
		vec4 w = inst.SmoothW;
		lerpedPos = w.x * pose0.pos + w.y * pose1.pos + w.z * pose2.pos + w.w * pose3.pos;
		vec3 smoothnor = w.x * pose0.nor + w.y * pose1.nor + w.z * pose2.nor + w.w * pose3.nor;
#if POSEVERTTYPE == 0
		if (inst.Smooth.z > 0)
			lerpedPos += RigSwing(uint(inst.Smooth.z - 1));
		else if (inst.Smooth.z < 0)
			lerpedPos = RigRebuild(uint(-inst.Smooth.z - 1), lerpedPos, smoothnor);
		if (inst.Smooth.w > 1)
		{
			lerpedPos += RigKick(uint(inst.Smooth.w - 2));
			lerpedPos = RigArm(uint(inst.Smooth.w - 2), lerpedPos, smoothnor);
			lerpedPos = RigLeg(uint(inst.Smooth.w - 2), lerpedPos, smoothnor);
		}
#endif
		pose1.nor = smoothnor;
		pose2.nor = smoothnor;
	}
#endif // r_lerpmodels 3: along a spline through four poses, the limbs swung round their joints
// flesh dents (vr/vr_dents.cpp): each vertex measured in the rest pose (a .mdl's pose 0 in units; a skeletal model's
// bind pose: a ragdoll's is that same pose 0) and pushed in along its normal as drawn, after every pose, smoothing,
// rebuild and kick: the dents go with the body however it moves. Times the vertex's flesh (its model's table, from the
// body's header row before its dents: 0 a weapon, never dented or painted; out_restnor.w for the fragment shader).
	out_restpos = vec3(0.0);
	out_restnor = vec4(0.0);
	if (inst.Dent.y > 0.5)
	{
#if POSEVERTTYPE == 1
		PoseVertex rest = PoseVertex(in_pos, in_nor.xyz, 1.0);
#else
		PoseVertex rest = GetPoseVertex(0u);
#endif
		float flesh = 1.0;
		uint fleshAt = uint(Dents[uint(inst.Dent.x) - 1u].x);
		if (fleshAt > 0u)
		{
			uint fv = fleshAt - 1u + uint(ALIAS_VERTEX_ID);
			flesh = Dents[fv >> 2u][fv & 3u];
		}
		out_restpos = rest.pos * inst.DentScale.xyz + vec3(inst.Dent.zw, inst.DentScale.w);
		out_restnor = vec4(normalize(rest.nor), flesh);
		float dent_t;
		vec3 dent_g;
		float push = flesh > 0.0 ? flesh * DentDepth(out_restpos, out_restnor.xyz, uint(inst.Dent.x), uint(inst.Dent.y), 1.0, dent_t, dent_g) : 0.0;
		if (push > 0.0)
		{
			vec3 dn = mix(pose1.nor, pose2.nor, inst.Blend);
			lerpedPos -= dn * (push * inversesqrt(max(dot(dn, dn), 1e-6))) / inst.DentScale.xyz;
		}
	} // flesh dents (vr/vr_dents.cpp): pushed in round where the blows struck
	if (inst.GloveShell.x > 0.0 && in_uv.x >= 1.5) // QVR: a glove's shell (vr/vr_handrig.cpp gloveShells): its u + 2 (1 +
	{ // 15 times its share of the thickness): pushed out along its normal by that share; u 2 along for the fragments
		float mark = floor(in_uv.x * 0.5);
#if !QVR_DEPTH_ONLY
		out_texcoord.x = in_uv.x - 2.0 * mark + 2.0;
#endif
		vec3 sn = mix(pose1.nor, pose2.nor, inst.Blend);
		lerpedPos += sn * (inversesqrt(max(dot(sn, sn), 1e-8)) * inst.GloveShell.x * (mark - 1.0) * (1.0 / 15.0));
	}
	lerpedPos = ZeroBlend(lerpedPos, inst); // QVR: blend towards frame 0 (vr/vr_render.cpp)
	vec3 lerpedVert = (worldmatrix * vec4(lerpedPos, 1.0)).xyz;
	QVR_CLIP(0, dot(vec4(lerpedVert, 1.0), ShadowClip)); // QVR: virtual light exit plane
	QVR_CLIP(1, dot(vec4(lerpedVert, 1.0), inst.PortalClip)); // QVR: split model
#if WOUNDPAINT
	// The fragment only needs the skin coordinates, position and normal.
	out_pos = lerpedVert - EyePos;
	out_nor = mat3(worldmatrix) * mix(pose1.nor, pose2.nor, inst.Blend); // QVR
	float out_woundside;
#elif LAYERED // QVR: the face this draw is for
	uint face = FaceDraws[gl_InstanceIndex] >> 16;
	gl_Position = FaceViewProj[face] * vec4(lerpedVert, 1.0);
	gl_ViewportIndex = int(face);
#else
	bool flatfov = inst.Motion.z != 0 && FlatFovScale > 0.0; // QVR: flatscreen play's model FOV: only where it is drawn; its light, fog and motion keep the true place
	gl_Position = ViewProj * vec4(flatfov ? FlatFovPoint(lerpedVert, EyePos, vec3(ViewProj[0][3], ViewProj[1][3], ViewProj[2][3]), vec3(FlatFovScale, FlatFovNear, FlatFovFar)) : lerpedVert, 1.0);
#endif
// The plain depth pass has no fragment shader. Keep its exact position and clip distances above.
#if !QVR_DEPTH_ONLY && !WOUNDPAINT
	out_prevclip = vec4(0.0); // QVR: temporal AA (vr/vr_temporal.cpp): where this vertex was drawn a frame ago
#if !LAYERED
	// The eyes share world-space positions. In multiview only view 0 stores them.
	if ((QVR_SETTINGS & QVR_NO_MOTION) == 0u && QVR_VIEW == 0 && inst.Motion.x >= 0)
		MotionCur[inst.Motion.x + ALIAS_VERTEX_ID] = vec4(lerpedVert, 1.0);
	if (QVR_MOTION)
		out_prevclip = PrevViewProj * vec4(inst.Motion.y >= 0 ? MotionPrev[inst.Motion.y + ALIAS_VERTEX_ID].xyz : lerpedVert, 1.0);
#endif
	out_pos = lerpedVert - EyePos;
	out_nor = mat3(worldmatrix) * mix(pose1.nor, pose2.nor, inst.Blend); // QVR
	out_depth = gl_Position.w; // QVR
	vec4 lightclip = gl_Position; // QVR: the light tiles are read at its true place
#if !LAYERED
	if (flatfov)
		lightclip = ViewProj * vec4(lerpedVert, 1.0);
#endif
	out_coord = (lightclip.xy / lightclip.w * 0.5 + 0.5) * vec2(LIGHT_TILES_X, LIGHT_TILES_Y); // QVR
	// transform world X and Z axes to local space
	mat3 orientation = mat3(normalize(worldmatrix[0].xyz), normalize(worldmatrix[1].xyz), normalize(worldmatrix[2].xyz));
	orientation = transpose(orientation);
// the model's light direction and shade (vr_model_light_parity), its outputs
	vec3 lightdir = normalize(mix(vec3(0.70710678, 0.0, 0.70710678), inst.LightDir.xyz, inst.LightDir.w)); // QVR: vr/vr_modellight.cpp
	vec3 shadevector = orientation * lightdir;
	out_instance = ALIAS_INSTANCE_ID; // QVR: its instance (a layered shadow draw's: FaceDraws)
	out_morph = inst.Ambient[2].w; // QVR
	out_vao = inst.AO.y > 0. ? max(1.0 - inst.AO.y * (1.0 - mix(pose1.ao, pose2.ao, inst.Blend)), 0.0) : 1.0; // QVR
	out_morphpos = vec4(lerpedPos, 0.0); // QVR: the pose's space (Morph scales it to the model's units)
#if POSEVERTTYPE == 1
	if (inst.Ambient[2].w != 0.0) // QVR: a skeletal model morphing (your armour's plates): its rest pose, so the noise rides it
		out_morphpos.xyz = bind_pos;
#endif
	if (inst.Barrel.x > 0.5) // QVR: a hot gun barrel's glow ramp (vr/vr_hotblade.cpp barrelInstance) along its rest pose: the firing frames move the metal, the glow stays on it; along the pose's x, or (HotBlade xyz not zero: a barrel's fragment reads it not) along its grip-to-muzzle line
	{
#if POSEVERTTYPE == 0
		vec3 bpos = vec3(GetPoseVertex(0u).pos);
#else
		vec3 bpos = lerpedPos;
#endif
		out_morphpos.w = (inst.HotBlade.xyz != vec3(0.0) ? dot(bpos, inst.HotBlade.xyz) : bpos.x * inst.Barrel.y) + inst.Barrel.z;
	}
	float dirkeep = inst.Ambient[1].w; // QVR: the share of the directional shading the ambient cube leaves (1 without it)
	out_bumplight = vec4(lightdir, (abs(inst.Glow.y) - 1.0) * dirkeep); // QVR: Glow.y: +-(1 + the bumps' strength), + on a par with the world
	float dot1, dot2;
	if (inst.Glow.y > 0.) // QVR: on a par with the world (vr_model_light_parity): 0.6 .. 1.4 by the normal, on average the light given
	{
		dot1 = 1.0 + 0.4 * dot(pose1.nor, shadevector);
		dot2 = 1.0 + 0.4 * dot(pose2.nor, shadevector);
	}
	else
	{
		dot1 = r_avertexnormal_dot(pose1.nor, shadevector);
		dot2 = r_avertexnormal_dot(pose2.nor, shadevector);
	}
// the model's light direction and shade (vr_model_light_parity), its outputs
	float shade = mix(inst.Glow.y > 0. ? 1.0 : 1.18, mix(dot1, dot2, inst.Blend), dirkeep); // QVR: towards its average over the sphere
	out_color = clamp(inst.LightColor * vec4(vec3(shade), 1.0), 0.0, 1.0);
	uint overbright = floatBitsToUint(BatchFog.w) >> 31;
	out_color.rgb = ldexp(out_color.rgb, ivec3(overbright));
// the models' light worked out at the vertices (C4y)
// ... and the light (in main, once out_color and out_vao are set): ModelAmbient's cube (no bumps in these forms), the
// occlusion, the dynamic lights (QVR_ALIAS_FS_LIGHT reads it as the whole light)
	if ((QVR_SETTINGS & QVR_MODEL_VERTEX_LIGHT) != 0u)
	{
		vec3 vn = normalize(out_nor);
		vec3 vamb = vec3(1.0);
		if (inst.Ambient[0].w > 0.)
		{
			vec3 n2 = vn * vn;
			vec3 c = n2.x * inst.Ambient[vn.x >= 0. ? 0 : 1].xyz + n2.y * inst.Ambient[vn.y >= 0. ? 2 : 3].xyz + n2.z * inst.Ambient[vn.z >= 0. ? 4 : 5].xyz;
			vamb = mix(vec3(1.0), c, inst.Ambient[0].w);
		}
		float vvao = clamp(out_vao, 0.0, 1.0);
		out_vlight = out_color.rgb * vamb * vvao;
		out_vdyn = (QVR_SETTINGS & QVR_MODEL_NO_DLIGHTS) != 0u || BatchDlightsFlat > 0.5 ? vec3(0.0) : VertexLights(lerpedVert, vn) * sqrt(vvao); // (0: they are all in out_color, added on the CPU)
	}
	else
		out_vlight = out_vdyn = vec3(0.0);
	out_stump = vec4(0.0, 0.0, 0.0, 2.0); // QVR: a ragdoll's stumps (inst.Stump: vr/vr_ragdoll.cpp stumpLook): how near a joint cut
#if POSEVERTTYPE == 1
	if (inst.Stump.x > 0.5) // ... its bone's vertices shrunk to it (neckShrink): any of them there, this one's too
	{
		uint cuts = uint(inst.Stump.x) & 0xFFFFFFu;
		float near = 2.0;
		while (cuts != 0u)
		{
			uint c = uint(findLSB(cuts));
			cuts &= cuts - 1u;
			mat3x4 sb = BonePoses[uint(inst.Pose1) + c];
			float sk = length(vec3(sb[0].x, sb[1].x, sb[2].x));
			if (sk < 1e-6) // (a hidden bone's: all of it at nothing)
				continue;
			vec3 joint = (transpose(sb) * vec4(bind_pos, 1.0)).xyz;
			near = min(near, distance(lerpedPos, joint) / max(inst.Stump.y, 0.1));
		}
		out_stump = vec4(bind_pos, near);
	}
	else if (inst.SkinTint.w < 0.0) // a bare forearm's jointed hand: its rest pose's place (no stump: w 2), for the wrist's shared look (QVR_ALIAS_FS_SKINTINT)
		out_stump.xyz = bind_pos;
#endif // which side's wound mask it reads (your body's: one a side, vr/vr_wounds.cpp)
// the retro textures' set of a vertex (common/retro.glsl): the instance's; your body's (RetroPart set) the first of its
// parts' sets (Hands, Arms, Torso, Legs) plus its heaviest bone's part (2 bits: RetroPart.xy the low, .zw the high).
	out_retroset = inst.Retro.x;
#if POSEVERTTYPE == 1
	if (inst.Retro.x > 0.5 && dot(inst.RetroPart, vec4(1.0)) > 0.5)
	{
		int bone = HeaviestBone();
		uvec2 bits = bone < 24 ? uvec2(inst.RetroPart.xz) >> uint(bone) : bone < 48 ? uvec2(inst.RetroPart.yw) >> uint(bone - 24) : uvec2(0u);
		out_retroset += float(bits.x & 1u) + 2.0 * float(bits.y & 1u);
	}
#endif // its retro textures' set (your body's: by part, vr/vr_retro.cpp)
#endif // !QVR_DEPTH_ONLY && !WOUNDPAINT
#if !QVR_DEPTH_ONLY
// which side's wound mask a vertex reads (vr/vr_wounds.cpp): your body's arms and legs share their skin's texels,
// mirrored, so its mask is two layers, the left side's (with the middle's) and the right side's; a vertex's side is its
// heaviest bone's (InstanceData's WoundSide.xy: the right side's bones). A triangle's corners are all on one side.
	out_woundside = 0.0;
#if POSEVERTTYPE == 1
	if (inst.WoundSide.x + inst.WoundSide.y > 0.5)
	{
		int bone = HeaviestBone();
		uint bits = bone < 24 ? uint(inst.WoundSide.x) >> uint(bone) : bone < 48 ? uint(inst.WoundSide.y) >> uint(bone - 24) : 0u;
		out_woundside = float(bits & 1u);
	}
#endif
#if WOUNDPAINT // QVR: drawn into its wound mask (vr/vr_wounds.cpp), laid out by the skin's coordinates
	gl_Position = vec4(in_uv * 2.0 - 1.0, 0.0, 1.0);
	if (inst.WoundSide.z > 0.5 && abs(out_woundside - (inst.WoundSide.z - 1.0)) > 0.5) // the other side's: not in this layer
		gl_Position = vec4(4.0, 4.0, 0.0, 1.0);
#endif
#endif // !QVR_DEPTH_ONLY
}
