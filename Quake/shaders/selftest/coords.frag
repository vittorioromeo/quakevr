// Where a pixel is, by GL's rows, flipped or not.
#include "rect.glsl"
layout(location = 0) out vec4 out_color;

void main()
{
    out_color = vec4(QVR_FRAGCOORD.xy, QVR_DFDY(QVR_FRAGCOORD.y), float(QVR_VIEW));
}
