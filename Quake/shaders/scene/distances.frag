#ifdef MULTISAMPLED
layout(binding = 0) uniform sampler2DMS Depth;
#define DEPTH_SIZE textureSize(Depth)
#else
layout(binding = 0) uniform sampler2D Depth;
#define DEPTH_SIZE textureSize(Depth, 0)
#endif
layout(location = 0) uniform vec3 Proj; // clip z = x * w + y; z 1: depth is clip z (reversed Z), 0: (clip z + 1) / 2
layout(location = 0) out float Out;
void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy) * 2;
    ivec2 last = DEPTH_SIZE - 1;
    float a = texelFetch(Depth, min(p, last), 0).r;
    float b = texelFetch(Depth, min(p + ivec2(1, 0), last), 0).r;
    float c = texelFetch(Depth, min(p + ivec2(0, 1), last), 0).r;
    float d = texelFetch(Depth, min(p + ivec2(1, 1), last), 0).r;
    float z = Proj.z > 0.5 ? max(max(a, b), max(c, d)) : min(min(a, b), min(c, d)) * 2.0 - 1.0;
    Out = Proj.y / (z - Proj.x);
}
