// The glass's blur: one Kawase pass, four bilinear taps P.z texels out diagonally (a texel: P.xy).
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform vec4 P;
layout(location = 0) out vec4 Out;
void main()
{
    vec2 uv = gl_FragCoord.xy * P.xy;
    vec2 o = P.xy * P.z;
    Out = 0.25 * (texture(Src, uv + o) + texture(Src, uv - o) + texture(Src, uv + vec2(o.x, -o.y)) +
        texture(Src, uv + vec2(-o.x, o.y)));
}
