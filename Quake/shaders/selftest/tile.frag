// What the steps before left in the tile. READS: 0 the colour, 1 the depth, 2 both.
#include "rect.glsl"
layout(location = 0) out vec4 out_color;

void main()
{
    vec4 color = vec4(0.0);
#if READS != 1
    color += subpassLoad(QvrTileColor) * Color;
#endif
#if READS != 0
    color += subpassLoad(QvrTileDepth).r * Color1;
#endif
    out_color = color;
}
