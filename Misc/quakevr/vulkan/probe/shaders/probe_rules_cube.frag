#version 460
// A cube map looked up in a direction for each pixel. (The GL ES program of probe_rules_gles.hpp has the same text.)
layout(set = 0, binding = 0) uniform samplerCube cube;

layout(location = 0) out vec4 result;

void main()
{
    const ivec2 p = ivec2(gl_FragCoord.xy);
    const vec3  d = vec3(p.x * 7 % 17 - 8, p.y * 5 % 19 - 9, (p.x + p.y * 3) % 13 - 6) + vec3(0.3, 0.2, 0.1);
    result        = textureLod(cube, d, 0.0);
}
