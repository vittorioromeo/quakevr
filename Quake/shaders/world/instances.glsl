struct Instance
{
	vec4	mat[3];
	float	alpha;
	float	glow; // QVR: the force grab glow (vr/vr_fgfx.cpp)
	float	parallax; // QVR: parallax mapping's depth in units (0 off)
	float	aoself; // QVR: its own dynamic occlusion group (vr/vr_ao.cpp; 0 none)
	vec4	wound; // QVR: a held prop's blood (vr/vr_wounds.cpp, BoxWounds): x its box mask's layer + 1 (0 none), yz its size in texels, w the blood's opacity
	vec4	woundbox; // QVR: xyz its box's centre (the model's frame), w 1 / its largest side
	vec4	retro; // QVR: retro textures (vr_retro.h): x its set (0 none)
	vec4	portalclip; // QVR: split brush prop
	vec4	prevmat[3]; // QVR: its matrix one frame ago (temporal AA's motion vectors: vr/vr_temporal.cpp)
};

#ifndef QVR_NO_CALL_BLOCKS
layout(std430, binding=2) restrict readonly buffer InstanceBuffer
{
	Instance instance_data[];
};
#endif

vec3 Transform(vec3 p, Instance instance)
{
	mat4x3 world = transpose(mat3x4(instance.mat[0], instance.mat[1], instance.mat[2]));
	return mat3(world[0], world[1], world[2]) * p + world[3];
}

// temporal AA: where an instance was a frame ago (TransformPrev)
vec3 TransformPrev(vec3 p, Instance instance) // QVR
{
	mat4x3 world = transpose(mat3x4(instance.prevmat[0], instance.prevmat[1], instance.prevmat[2]));
	return mat3(world[0], world[1], world[2]) * p + world[3];
}
