#if POSEVERTTYPE == 1 || POSEVERTTYPE == 2
vec3 ZeroBlend(vec3 pos, InstanceData inst) { return pos; }
#else
// QVR: the recoil steadied (vr/vr_render.cpp): the pose blended towards frame 0 (Padding: the zero pose times the
// vertex count, the blend * 255 in the top byte). A muzzle flash's vertex (the top bit of its normal's 4th byte,
// gl_mesh.c) keeps the flash's size: moved only as far as the gun vertex it rides on (its 4th bytes) is steadied.
vec3 PackedPos(uint index)
{
	return Dequantised(vec3((PackedPosNor[BatchPoseBase + index].xxx >> uvec3(0, 8, 16)) & 255u), index); // dequantised (vr_mdldequant.cpp)
}
vec3 ZeroBlend(vec3 pos, InstanceData inst)
{
	if (inst.Padding == 0)
		return pos;
	uint zero = uint(inst.Padding) & 0xFFFFFFu;
	float blend = float(uint(inst.Padding) >> 24) / 255.0;
	uvec2 z = PackedPosNor[BatchPoseBase + zero + uint(ALIAS_VERTEX_ID)];
	if ((z.y & 0x80000000u) == 0u)
		return mix(pos, PackedPos(zero + uint(ALIAS_VERTEX_ID)), blend);
	uint ref = (z.x >> 24) | ((z.y >> 16) & 0x7F00u);
	vec3 gun = mix(PackedPos(uint(inst.Pose1) + ref), PackedPos(uint(inst.Pose2) + ref), inst.Blend);
	return pos - (gun - PackedPos(zero + ref)) * blend;
}
#endif

#if POSEVERTTYPE == 1 // PV_IQM
int HeaviestBone() // QVR: the vertex's bone of the most weight (its side's, vr/vr_wounds.cpp; its part's, vr/vr_retro.cpp)
{
	int bone = in_indices.x;
	float most = in_weights.x;
	if (in_weights.y > most) { bone = in_indices.y; most = in_weights.y; }
	if (in_weights.z > most) { bone = in_indices.z; most = in_weights.z; }
	if (in_weights.w > most) { bone = in_indices.w; }
	return bone;
}
#endif

#if POSEVERTTYPE == 0 // PV_QUAKE1
// QVR: r_lerpmodels 3's limbs (vr/vr_animsmooth.cpp): each vertex's place in its rig's rest pose (model units), its bone
// plus half how much it swings with it (0..0.5: its fit's residual), and each instance's bones' swings (3 rows each: the
// bone's rigid motion between the poses less its chord, in the poses' units), added to the spline's place.
layout(std430, binding=8) restrict readonly buffer SmoothRestBuffer { vec4 SmoothRest[]; };
layout(std430, binding=9) restrict readonly buffer SmoothSwingBuffer { vec4 SmoothSwing[]; };
vec3 RigSwing(uint base)
{
	vec4 r = SmoothRest[4u * uint(ALIAS_VERTEX_ID)];
	float bone = floor(r.w);
	uint i = base + uint(bone) * 3u;
	vec4 p = vec4(r.xyz, 1.0);
	return (r.w - bone) * 2.0 * vec3(dot(SmoothSwing[i], p), dot(SmoothSwing[i + 1u], p), dot(SmoothSwing[i + 2u], p));
}
// QVR: a living monster's hit reaction (vr/vr_hitreact.cpp): its bones' kicks (3 rows each, after its swings), every
// vertex moved whole with its bone.
vec3 RigKick(uint base)
{
	vec4 r = SmoothRest[4u * uint(ALIAS_VERTEX_ID)];
	uint i = base + uint(floor(r.w)) * 3u;
	vec4 p = vec4(r.xyz, 1.0);
	return vec3(dot(SmoothSwing[i], p), dot(SmoothSwing[i + 1u], p), dot(SmoothSwing[i + 2u], p));
}
// QVR: an armed humanoid's arms (vr/vr_agarms.cpp, vr_agarms): its vertex weighed between its arm's bones (the rest
// row's fourth: x 1 + side * 4 + its bone and its blend to the next, y its share of the body as animated, z its rest
// normal packed, w its arm rows' offset from `base`), each bone a turn and a move of the rest place (model units; the
// rows: origin and on-share, 1 / scale, six bones' quaternion and move, the four joints' rest places, the chest, the
// shoulders' rest places, the clavicles' quaternion and move; w's fraction its clavicle's share). Two bones are
// blended about their joint (the turns interpolated: no gap, no shrinking), the hand rigid.
vec3 QvrQRot(vec4 q, vec3 v) { return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + q.w * v); }
vec3 QvrOctNormal(float pk)
{
	float a = floor(pk / 4096.0);
	vec2 e = vec2(a, pk - a * 4096.0) * (2.0 / 4095.0) - 1.0;
	vec3 n = vec3(e, 1.0 - abs(e.x) - abs(e.y));
	float t = max(-n.z, 0.0);
	n.x += n.x >= 0.0 ? -t : t;
	n.y += n.y >= 0.0 ? -t : t;
	return normalize(n);
}
vec3 RigArm(uint base, vec3 pos, inout vec3 nor)
{
	vec4 s = SmoothRest[4u * uint(ALIAS_VERTEX_ID) + 3u];
	if (s.x < 0.5 || s.x > 8.5)
		return pos;
	uint b = base + uint(s.w);
	vec4 info = SmoothSwing[b];
	if (info.w <= 0.0)
		return pos;
	float code = s.x - 1.0;
	float side = floor(code * 0.25);
	float c = code - side * 4.0;
	float bone = min(floor(c), 2.0);
	float f = c - bone;
	uint k = uint(side * 3.0 + bone);
	vec4 qa = SmoothSwing[b + 2u + 2u * k];
	vec3 ta = SmoothSwing[b + 3u + 2u * k].xyz;
	vec3 r = SmoothRest[4u * uint(ALIAS_VERTEX_ID)].xyz;
	vec3 n0 = QvrOctNormal(s.z);
	vec3 p;
	vec3 n;
	// y: 2 * round(frame share * 1000) + body share. The body near the arms moves as the chest, not as its frames
	// (which swing the shoulders with the animation's arms); further off, more as its frames.
	float fq = floor(s.y * 0.5);
	float body = 1.0 - (1.0 - (s.y - 2.0 * fq)) * info.w;
	vec3 invS = SmoothSwing[b + 1u].xyz;
	vec4 qc = SmoothSwing[b + 18u];
	vec3 framed = pos / invS + info.xyz;
	vec3 chest = QvrQRot(qc, r) + SmoothSwing[b + 19u].xyz;
	// the shoulder's top on its clavicle by w's fraction (vr_agarms_clavicle; rows 22.. each side's turn and move)
	float kc = fract(s.w) * (1.0 / 0.99);
	if (kc > 0.001)
	{
		vec4 qk = SmoothSwing[b + 22u + 2u * uint(side)];
		if (dot(qk, qc) < 0.0)
			qk = -qk;
		chest = mix(chest, QvrQRot(qk, r) + SmoothSwing[b + 23u + 2u * uint(side)].xyz, kc);
		qc = normalize(mix(qc, qk, kc));
	}
	vec3 bodyAt = mix(framed, chest + (fq * 0.001) * (framed - chest), info.w);
	if (body >= 0.9995)
		return (bodyAt - info.xyz) * invS;
	// the IK stretch (the upper arm's move row's w: the stretch - 1; vr_agarms.cpp stretchedRest): the rest place
	// stretched along the upper arm about the shoulder and the forearm about the elbow, the blend's joint on its bone
	vec3 rs = r;
	vec3 jOff = vec3(0.0);
	float sg = SmoothSwing[b + 3u + 6u * uint(side)].w;
	if (sg != 0.0 && bone < 1.5)
	{
		vec3 S0 = SmoothSwing[b + 20u + uint(side)].xyz;
		vec3 E0 = SmoothSwing[b + 14u + uint(side * 2.0)].xyz;
		vec3 W0 = SmoothSwing[b + 15u + uint(side * 2.0)].xyz;
		float lu = length(E0 - S0);
		float lf = length(W0 - E0);
		vec3 u0 = (E0 - S0) / max(lu, 1e-4);
		vec3 f0 = (W0 - E0) / max(lf, 1e-4);
		float tf = clamp(dot(r - E0, f0), 0.0, lf);
		if (bone < 0.5)
		{
			float tu = clamp(dot(r - S0, u0), 0.0, lu);
			rs = r + sg * ((tu + (lu - tu) * f) * u0 + (f * tf) * f0);
			jOff = (sg * lu) * u0;
		}
		else
		{
			rs = r + (sg * (tf + (lf - tf) * f)) * f0;
			jOff = (sg * lf) * f0;
		}
	}
	if (bone < 0.5 && f < 0.0005 && body > 0.0005)
	{
		// the shoulder: the upper arm's turn and the chest's blended about the shoulder (no flap as the arm rises), plus
		// the body's own move off the chest by the body's share
		if (dot(qc, qa) < 0.0)
			qa = -qa;
		vec4 q = normalize(mix(qa, qc, body));
		vec3 s0 = SmoothSwing[b + 20u + uint(side)].xyz;
		p = QvrQRot(q, rs - s0) + QvrQRot(qa, s0) + ta + body * (bodyAt - chest);
		nor = mix(QvrQRot(q, n0) * max(length(nor), 1e-3), nor, body);
		return (p - info.xyz) * invS;
	}
	if (f > 0.0005 && bone < 1.5)
	{
		vec4 qb = SmoothSwing[b + 4u + 2u * k];
		if (dot(qa, qb) < 0.0)
			qb = -qb;
		vec4 q = normalize(mix(qa, qb, f));
		vec3 j0 = SmoothSwing[b + 14u + uint(side * 2.0 + bone)].xyz + jOff;
		p = QvrQRot(q, rs - j0) + QvrQRot(qa, j0) + ta;
		n = QvrQRot(q, n0);
	}
	else
	{
		p = QvrQRot(qa, rs) + ta;
		n = QvrQRot(qa, n0);
	}
	nor = mix(n * max(length(nor), 1e-3), nor, body);
	return (mix(p, bodyAt, body) - info.xyz) * invS;
}
// QVR: an armed humanoid's legs in a crouch (vr/vr_aglegs.cpp, vr_aglegs): its vertex weighed between its leg's bones
// (the rest row's fourth: x 9 + side * 4 + its bone (thigh, shin, foot) and its blend to the next, y its hip's share on
// the pelvis, z its rest normal packed, w its leg rows' offset from `base`), each bone a turn and a move of the rest
// place (model units; the rows: origin and on-share, 1 / scale, six bones' quaternion and move, the knees' and ankles'
// rest places, the pelvis as drawn, the hips' rest places). Blended about their joint, the foot rigid.
vec3 RigLeg(uint base, vec3 pos, inout vec3 nor)
{
	vec4 s = SmoothRest[4u * uint(ALIAS_VERTEX_ID) + 3u];
	if (s.x < 8.5)
		return pos;
	uint b = base + uint(s.w);
	vec4 info = SmoothSwing[b];
	if (info.w <= 0.0)
		return pos;
	float code = s.x - 9.0;
	float side = floor(code * 0.25);
	float c = code - side * 4.0;
	float bone = min(floor(c), 2.0);
	float f = c - bone;
	uint k = uint(side * 3.0 + bone);
	vec4 qa = SmoothSwing[b + 2u + 2u * k];
	vec3 ta = SmoothSwing[b + 3u + 2u * k].xyz;
	vec3 r = SmoothRest[4u * uint(ALIAS_VERTEX_ID)].xyz;
	vec3 invS = SmoothSwing[b + 1u].xyz;
	vec3 framed = pos / invS + info.xyz;
	vec4 q = qa;
	vec3 j = vec3(0.0);
	if (f > 0.0005 && bone < 1.5)
	{
		vec4 qb = SmoothSwing[b + 4u + 2u * k];
		if (dot(qa, qb) < 0.0)
			qb = -qb;
		q = normalize(mix(qa, qb, f));
		j = SmoothSwing[b + 14u + uint(side * 2.0 + bone)].xyz;
	}
	else if (bone < 0.5 && s.y > 0.0005)
	{
		vec4 qp = SmoothSwing[b + 18u];
		if (dot(qa, qp) < 0.0)
			qp = -qp;
		q = normalize(mix(qa, qp, s.y));
		j = SmoothSwing[b + 20u + uint(side)].xyz;
	}
	vec3 p = QvrQRot(q, r - j) + QvrQRot(qa, j) + ta;
	nor = mix(nor, QvrQRot(q, QvrOctNormal(s.z)) * max(length(nor), 1e-3), info.w);
	return (mix(framed, p, info.w) - info.xyz) * invS;
}
// QVR: vr_anim_smooth_rebuild: 9 rows a bone (its swing, its motion now from its rest place to the poses' bytes, its
// turn with its share in the first's w); each vertex's rebuild place on its bone (units) and share, its normal so: the
// vertex (and normal) moved from the spline's (`pos`, swung) to its bone's by both shares.
vec3 RigRebuild(uint base, vec3 pos, inout vec3 nor)
{
	uint v = 4u * uint(ALIAS_VERTEX_ID);
	vec4 r = SmoothRest[v];
	float bone = floor(r.w);
	uint i = base + uint(bone) * 9u;
	vec4 p = vec4(r.xyz, 1.0);
	pos += (r.w - bone) * 2.0 * vec3(dot(SmoothSwing[i], p), dot(SmoothSwing[i + 1u], p), dot(SmoothSwing[i + 2u], p));
	vec4 q = SmoothRest[v + 1u];
	float k = q.w * SmoothSwing[i + 6u].w;
	if (k > 0.0)
	{
		vec4 c = vec4(q.xyz, 1.0);
		vec4 nr = SmoothRest[v + 2u];
		vec3 n = nr.xyz;
		vec3 bp = vec3(dot(SmoothSwing[i + 3u], c), dot(SmoothSwing[i + 4u], c), dot(SmoothSwing[i + 5u], c));
		vec3 bn = vec3(dot(SmoothSwing[i + 6u].xyz, n), dot(SmoothSwing[i + 7u].xyz, n), dot(SmoothSwing[i + 8u].xyz, n));
		// a joint's vertex (vr_anim_smooth_rebuild_blend): row 2's w its second bone + half that bone's weight
		if (nr.w > 0.0)
		{
			float b2 = floor(nr.w);
			uint j = base + uint(b2) * 9u;
			float w2 = (nr.w - b2) * 2.0;
			k *= SmoothSwing[j + 6u].w;
			bp = mix(bp, vec3(dot(SmoothSwing[j + 3u], c), dot(SmoothSwing[j + 4u], c), dot(SmoothSwing[j + 5u], c)), w2);
			bn = mix(bn, vec3(dot(SmoothSwing[j + 6u].xyz, n), dot(SmoothSwing[j + 7u].xyz, n), dot(SmoothSwing[j + 8u].xyz, n)), w2);
		}
		pos = mix(pos, bp, k);
		nor = mix(nor, bn, k);
	}
	return pos;
}

// QVR: the model's own occlusion at this vertex in a pose (vr/vr_ao.cpp: 1 open), in its position's 4th byte
// (gl_mesh.c); a muzzle flash's vertex keeps its gun vertex there (the flag in its normal's 4th byte): none.
float PoseAO(uint pose)
{
	uvec2 data = PackedPosNor[BatchPoseBase + pose + uint(ALIAS_VERTEX_ID)];
	return (data.y & 0x80000000u) != 0u ? 1.0 : float(data.x >> 24) * (1.0 / 255.0);
}
#elif POSEVERTTYPE == 1 // PV_IQM
// QVR: a ragdoll's skinned model's occlusion (vr/vr_ragdoll.cpp: its .mdl's over all its poses), negated in its normal's
// 4th byte; 0 (every other skeletal model): none.
float PoseAO(uint pose) { return in_nor.w < 0.0 ? -in_nor.w : 1.0; }
#else
float PoseAO(uint pose) { return 1.0; }
#endif
