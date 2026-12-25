#include "common/framedata.glsl"

layout(location = 0) in vec4 vColor;
layout(location = 0) out vec4 Out;
void main()
{
    Out = vColor; // (a solid square, as Quake's particles)
}
