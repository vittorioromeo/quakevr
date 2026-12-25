// A block over 128 bytes: the same words, another place.
QVR_BLOCK
{
    vec4 Weights[16];
    mat3 Turn;
    float Steps[3];
    QVR_TEX Source_;
};
#define Source QVR_2D(Source_)

layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 out_color;

void main()
{
    vec3 sum = vec3(0.0);
    for (int i = 0; i < 16; i++)
        sum += Weights[i].z * texture(Source, in_uv + Weights[i].xy * Steps[i % 3]).rgb;
    out_color = vec4(Turn * sum, 1.0);
}
