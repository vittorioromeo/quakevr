layout(binding = 0) uniform sampler2D HalfSun;
layout(location = 0) uniform vec4 InvViewport;
layout(location = 0) out vec4 Out;
void main()
{
    vec2 uv = (gl_FragCoord.xy - InvViewport.xy) * InvViewport.zw;
    Out = vec4(texture(HalfSun, uv).rgb, 0.0);
}
