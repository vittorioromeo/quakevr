// shafts3: the sky's shafts as a baked sun volume (vr/vr_amb_sunvol.cpp), one full-screen ray march an eye: the view ray
// from the eye to the opaque scene (its distances, half size), clipped to the volume's box, sampled in dithered steps.
#include "common/framedata.glsl"

layout(location = 0) out vec3 vRay; // to a point at one view depth (linear across the screen)
void main()
{
    vec2 p = vec2(float((gl_VertexIndex << 1) & 2), float(gl_VertexIndex & 2)) * 2.0 - 1.0;
    vec4 h = inverse(ViewProj) * vec4(p, 0.5, 1.0);
    vRay = h.xyz / h.w - EyePos;
    gl_Position = vec4(p, 0.0, 1.0);
}
