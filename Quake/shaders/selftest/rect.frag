// Its colours: one target or three.
#include "rect.glsl"
layout(location = 0) out vec4 out_color;
#if TARGETS
layout(location = 1) out vec4 out_color1;
layout(location = 2) out vec4 out_color2;
#endif

void main()
{
    out_color = Color + Second * float(QVR_VIEW);
#if TARGETS
    out_color1 = Color1;
    out_color2 = Color2;
#endif
}
