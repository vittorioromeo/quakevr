#include "common/framedata.glsl"

layout(binding = 8) uniform sampler2D Distances; // how far the opaque scene is along the view (half size)
layout(location = 1) uniform vec4 Eye; // w: the clock (s);      // xyz, w the clock (s)
layout(location = 2) uniform vec4 Params;   // x brightness, y the scene's distances (1) or none, z far, w noise
layout(location = 3) uniform vec4 Params2;  // x drift speed (u/s), y dither, z near fade (units), w softness (units)
layout(location = 0) in vec3 vWorld;
layout(location = 1) in vec4 vAlong;
layout(location = 2) in vec3 vColor;
layout(location = 3) in vec3 vNormal;
layout(location = 4) in vec4 vGlow;
layout(location = 0) out vec4 Out;

#include "ambient/noise.glsl"

float AmbSceneDistance(vec2 p) // along the view
{
    ivec2 last = min(textureSize(Distances, 0), ivec2((SceneViewport.xy + SceneViewport.zw + 1.0) * 0.5)) - 1;
    return texelFetch(Distances, clamp(ivec2(p * 0.5), ivec2(0), last), 0).r;
}

void main()
{
    vec3 toEye = EyePos - vWorld;
    float dist = length(toEye);
    float kind = vAlong.z;
    float f;
    if (kind > 1.5)
    {
        float r2 = dot(vGlow.xy, vGlow.xy);
        if (r2 >= 1.0)
            discard;
        f = 1.0 - r2;
        f *= f;
    }
    else
    {
        // Seen face-on a face stands for a long way through the lit air, edge-on for none: soft edges.
        float facing = abs(dot(normalize(vNormal), toEye / max(dist, 0.001)));
        f = facing * facing;
        if (kind < 0.5)
        {
            float t = clamp(vAlong.x, 0.0, 1.0);
            f *= smoothstep(0.0, 0.08, t) * (1.0 - smoothstep(vAlong.w, 1.0, t));
        }
    }
    f *= smoothstep(Params2.z * 0.2, Params2.z, dist);      // none at the eye (walking through a shaft)
    f *= 1.0 - smoothstep(Params.z * 0.75, Params.z, dist); // nor far off
    if (Params.w > 0.0)
    {
        // Dust drifting through the light: 3D value noise anchored in the world, drifting down and along.
        vec3 q = vWorld * (1.0 / 36.0) + vec3(0.3, 0.1, -1.0) * (Eye.w * Params2.x / 36.0);
        float n = AmbNoise(q) * 0.65 + AmbNoise(q * 2.6 + vec3(17.0)) * 0.35;
        f *= mix(1.0, 0.2 + 1.45 * n, Params.w);
    }
    if (Params.y > 0.5 && vGlow.z > 0.0 && Params2.w > 0.0)
    {
        float ahead = AmbSceneDistance(gl_FragCoord.xy) - 1.0 / gl_FragCoord.w;
        f *= clamp(ahead / (Params2.w * vGlow.z), 0.0, 1.0);
    }
    vec3 col = vColor * (f * Params.x);
    if (max(col.r, max(col.g, col.b)) < 0.0004)
        discard;
    col += (AmbHash(vec3(gl_FragCoord.xy, fract(Eye.w) * 97.0)) - 0.5) * (Params2.y / 255.0);
    Out = vec4(max(col, vec3(0.0)), 0.0); // (added: premultiplied, no alpha)
}
