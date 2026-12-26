// ambient light shafts and dust motes (vr/vr_amb_shafts.cpp, vr/vr_amb_motes.cpp; ambshafts): drawn in
// each eye's translucent pass (the frame data's ViewProj and EyePos); multiview twins made and checked.
#include "common/framedata.glsl"

layout(location = 0) in vec4 InPos;
layout(location = 1) in vec4 InNormal;
layout(location = 2) in vec4 InColor;
layout(location = 3) in vec4 InExtra;
layout(location = 1) uniform vec4 Eye; // w: the clock (s);        // xyz, w the clock (s)
layout(location = 4) uniform vec4 GlowParams; // x size, y pulled toward the eye (of its radius)
layout(location = 8) uniform vec4 Styles[16]; // the light styles' levels (1: 'm')
layout(location = 0) out vec3 vWorld;
layout(location = 1) out vec4 vAlong;  // x along, y around, z kind, w end fade start
layout(location = 2) out vec3 vColor;
layout(location = 3) out vec3 vNormal;
layout(location = 4) out vec4 vGlow;   // xy the glow's corner, z softness share
void main()
{
    float kind = InNormal.w;
    vec3 p = InPos.xyz;
    vec2 corner = vec2(0.0);
    float level = 1.0;
    if (InExtra.x >= 0.0)
    {
        int s = int(InExtra.x);
        level = Styles[s >> 2][s & 3];
    }
    if (kind > 1.5)
    {
        corner = vec2(InPos.w, InColor.w);
        vec3 d = EyePos - p;
        float len = length(d);
        vec3 fwd = len > 0.001 ? d / len : vec3(1.0, 0.0, 0.0);
        vec3 right = normalize(cross(abs(fwd.z) > 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0), fwd));
        vec3 up = cross(fwd, right);
        float r = InExtra.z * GlowParams.x;
        p += fwd * min(r * GlowParams.y, len * 0.5) + (right * corner.x + up * corner.y) * r;
        if (InExtra.w > 0.0)
            level *= 0.86 + 0.14 * sin(Eye.w * 9.0 + InExtra.w * 37.0) * sin(Eye.w * 3.7 + InExtra.w * 11.0);
    }
    vWorld = p;
    vAlong = vec4(InPos.w, InColor.w, kind, InExtra.w);
    vColor = InColor.rgb * level;
    vNormal = InNormal.xyz;
    vGlow = vec4(corner, InExtra.y, 0.0);
    gl_Position = ViewProj * vec4(p, 1.0);
}
