// The glass's blur: one Kawase pass, four bilinear taps P.z texels out diagonally (a texel: P.xy).
QVR_BLOCK
{
	vec4 P;
	QVR_TEX Src_;
};
#define Src QVR_2D(Src_)
layout(location = 0) out vec4 Out;
void main()
{
    vec2 uv = QVR_FRAGCOORD.xy * P.xy;
    vec2 o = P.xy * P.z;
    Out = 0.25 * (texture(Src, uv + o) + texture(Src, uv - o) + texture(Src, uv + vec2(o.x, -o.y)) +
        texture(Src, uv + vec2(-o.x, o.y)));
}
