// Three buffers of the draw's own.
#include "rect.glsl"
QVR_BUFFER(0) readonly buffer TestFirst { vec4 First[]; };
QVR_BUFFER(4) readonly buffer TestSecond { vec4 Other[]; };
QVR_BUFFER(15) readonly buffer TestThird { vec4 Third[]; };
layout(location = 0) out vec4 out_color;

void main()
{
    uint at = Which >> 8;
    out_color = Color + First[at] + Other[at] * 2.0 + Third[at] * 4.0;
}
