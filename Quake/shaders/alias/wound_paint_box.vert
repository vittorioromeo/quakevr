// a brush model drawn into its box mask (BoxWounds; vr/vr_wounds.cpp): no vertices, 36 (two triangles a side of its
// box, gl_VertexID), each side over its cell, with where it is in the world and its normal for the wound paint's
// fragment shader (QVR_WOUND_PAINT_FS). The box's sides stand for its surfaces (an item's box is its box).
layout(location=81) uniform vec4 BoxWorld[3]; // its world matrix (transposed 4x3, as the world's Instance.mat)
layout(location=84) uniform vec4 BoxCentre; // xyz its box's centre (the model's frame), w its largest side
layout(location=85) uniform vec4 BoxHalf; // xyz half its sides

layout(location=0) out vec2 out_texcoord;
layout(location=2) out vec3 out_pos;
layout(location=3) out vec3 out_nor;

void main()
{
	const vec2 corner[6] = vec2[6](vec2(0.0, 0.0), vec2(1.0, 0.0), vec2(1.0, 1.0), vec2(0.0, 0.0), vec2(1.0, 1.0), vec2(0.0, 1.0));
	int r = gl_VertexID / 6;
	vec2 uv = corner[gl_VertexID % 6];
	int a = r / 2;
	float s = (r % 2) == 0 ? 1.0 : -1.0;
	vec2 w = (uv - 0.5) * BoxCentre.w;
	vec3 q = a == 0 ? vec3(s * BoxHalf.x, w) : a == 1 ? vec3(w.x, s * BoxHalf.y, w.y) : vec3(w, s * BoxHalf.z);
	vec3 nrm = a == 0 ? vec3(s, 0.0, 0.0) : a == 1 ? vec3(0.0, s, 0.0) : vec3(0.0, 0.0, s);
	mat4x3 world = transpose(mat3x4(BoxWorld[0], BoxWorld[1], BoxWorld[2]));
	mat3 rot = mat3(world[0], world[1], world[2]);
	out_pos = rot * (BoxCentre.xyz + q) + world[3];
	out_nor = normalize(rot * nrm);
	out_texcoord = uv;
	vec2 c = (vec2(float(r % 3), float(r / 3)) + uv) / vec2(3.0, 2.0);
	gl_Position = vec4(c * 2.0 - 1.0, 0.0, 1.0);
} // a held brush model's blood: its box drawn into its mask (vr/vr_wounds.cpp)
