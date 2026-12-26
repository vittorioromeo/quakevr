// A block over 128 bytes.
QVR_BLOCK
{
    vec4 Values[16];
    QVR_TEX Source_;
    uint Which;
};
layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 out_color;

void main()
{
    uint at = uint(QVR_FRAGCOORD.x);
    out_color = at < 16u ? Values[at] : texelFetch(QVR_2D(Source_), ivec2(0), 0) + vec4(float(Which));
}
