// The pixel's own colour and depth, in a chain's later step.
layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 out_color;

void main()
{
    out_color = subpassLoad(QvrTileColor) * (1.0 - subpassLoad(QvrTileDepth).r) + vec4(in_uv, 0.0, 0.0);
}
