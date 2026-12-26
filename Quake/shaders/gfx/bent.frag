// As the alias models' (gl_shaders.h): an ALPHABRIGHT skin's lit texels (alpha 1) times the light, its fullbright ones
// (alpha 0) as they are, a fullbright texture added; clamped to the scene's brightest (vr_tonemap), fogged.
#include "gfx/bent_block.glsl"
layout(location = 0) in vec2 uv;
layout(location=1) in vec3 fromEye;
layout(location = 0) out vec4 result;
void main()
{
    vec4 c = texture(Skin, uv);
    vec3 rgb = mix(c.rgb, c.rgb * Light, c.a);
    if(HasFullbright != 0)
        rgb += texture(Fullbright, uv).rgb;
    rgb = clamp(rgb, vec3(0.0), vec3(Tone));
    float fog = clamp(exp2(-abs(Fog.w) * dot(fromEye, fromEye)), 0.0, 1.0);
    result = vec4(mix(Fog.rgb, rgb, fog), 1.0);
}
