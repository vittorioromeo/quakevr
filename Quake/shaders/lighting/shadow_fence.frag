// Match the single-sample alpha test used by the world pass, including the texture's mip coverage.
#include "lighting/shadow_fence.glsl"
layout(location = 0) in vec2 in_uv;
void main()
{
    if (texture(QVR_2D(Mask_), in_uv).a < 0.666)
        discard;
}
