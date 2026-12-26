// How many times a fragment shader runs.
#include "rect.glsl"
QVR_BUFFER(3) buffer TestCounts { uint Counts[]; };
layout(location = 0) out vec4 out_color;

void main()
{
    atomicAdd(Counts[Which >> 8], 1u);
    out_color = Color;
}
