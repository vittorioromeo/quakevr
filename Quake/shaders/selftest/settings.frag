// Two bits of the settings word, as a program that asks for them sees them.
#include "rect.glsl"
layout(location = 0) out vec4 out_color;

void main()
{
    out_color = vec4((QVR_SETTINGS & QVR_NO_CARVE) != 0u ? 1.0 : 0.0, (QVR_SETTINGS & QVR_NO_AO) != 0u ? 1.0 : 0.0, 0.0, 1.0);
}
