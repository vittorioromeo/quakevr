// A block larger than the particle uniforms, with an unset array field after 1 KiB.
QVR_BLOCK
{
    vec4 Values[80];
    QVR_TEX Fallback_;
    QVR_TEX Source_;
    uint Which;
};
layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 out_color;

void main()
{
    uint at = uint(QVR_FRAGCOORD.x);
    out_color = at < 16u ? Values[at] : texelFetch(QVR_2D(Source_), ivec2(0), 0) + vec4(float(Which));
    out_color.rgb += texelFetch(QVR_ARRAY(Fallback_), ivec3(0), 0).rgb;
}
