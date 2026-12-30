#include "common/framedata.glsl"

layout(location = 0) flat in vec4 vColor;
#ifdef RAIN_SPLASH
layout(location = 1) in vec3 vRing;
#endif
layout(location = 0) out vec4 Out;
void main()
{
#ifdef RAIN_SPLASH
    if (vRing.z > 0.0)
    {
        // two soft crests, as the real ripples' (vr/vr_water.cpp), the inner one weaker
        float d = length(vRing.xy);
        if (d > 1.0)
            discard;
        vec2 u = (d - vRing.z * vec2(1.0, 0.5)) / vec2(0.11, 0.09);
        float crest = exp(-u.x * u.x) + 0.5 * exp(-u.y * u.y);
        if (crest < 0.04)
            discard;
        Out = vColor * crest;
        return;
    }
#endif
    Out = vColor;
}
