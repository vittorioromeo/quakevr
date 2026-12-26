#version 460
// VARIANT mixed: -DMIXED
#extension GL_GOOGLE_include_directive : require
#include "probe_rules_table.glsl"

layout(location = 0) flat in uint chosen;
layout(location = 0) out vec4 result;

void main()
{
#ifdef MIXED
    result = textureLod(QVR_2D_MIXED(chosen), vec2(0.5), 0.0);
#else
    result = textureLod(QVR_2D(chosen), vec2(0.5), 0.0);
#endif
}
