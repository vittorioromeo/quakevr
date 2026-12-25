layout(location=0) in vec3 in_disc;

layout(location=0) out vec4 out_fragcolor;

void main()
{
	float d = 1.0 - smoothstep(0.0, 1.0, length(in_disc.xy));
	out_fragcolor = vec4(vec3(1.0 - 0.22 * in_disc.z * d * d), 1.0);
}
