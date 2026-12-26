#include "post/picture_block.glsl"
layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 Out;

void main()
{
	Out = textureLod(Picture, in_uv, 0.0) * Tint;
}
