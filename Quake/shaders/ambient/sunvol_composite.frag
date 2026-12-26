QVR_BLOCK
{
	vec4 InvViewport;
	vec2 Last;
	QVR_TEX HalfSun_;
};
#define HalfSun QVR_ARRAY(HalfSun_)
layout(location = 0) out vec4 Out;
void main()
{
    vec2 uv = (QVR_FRAGCOORD.xy - InvViewport.xy) * InvViewport.zw;
    Out = vec4(texture(HalfSun, vec3(min(uv, Last), QVR_VIEW)).rgb, 0.0);
}
