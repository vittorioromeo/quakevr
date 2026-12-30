// The picture over the view: each pixel's ray turned into the picture's space (x ahead, y right, z up), the texel that
// way (equal areas: vr_gatepicture.cpp; in a headset followed to its distance, so each eye sees it in depth). Stepping:
// inside a growing circle round the gate, its rim glowing. Melting: dissolving in soft patches. An exit's black: the
// same circle, with sparks off its rim, over a fade. Premultiplied. A pass of both eyes: each has its own.
QVR_VIEW_IMAGE(QVR_VI_GATE_PICTURE) sampler2D GatePictureTex;
QVR_BLOCK
{
	vec4 Rect;     // the view in the target: x, y, 1 / w, 1 / h
	vec4 Glow;     // rgb the rim's, w the time
	vec4 Ahead[2]; // w: 1 the picture, 0 black
	vec4 Right[2]; // w: the sparks
	vec4 Up[2];    // w: how far it has dissolved (0: whole)
	vec4 Gate[2];  // xyz the gate's middle in the view (right, up, ahead), w the circle's angle
	vec4 Lens[2];  // -1..1 over the view to the tangents: scale, offset
	vec4 Head[2];  // xyz the eye off the picture's, w the fade over all the view
};
layout(location = 0) out vec4 Out;
float Hash(vec2 p)
{
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}
float Noise(vec2 p)
{
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(Hash(i), Hash(i + vec2(1.0, 0.0)), f.x), mix(Hash(i + vec2(0.0, 1.0)), Hash(i + vec2(1.0, 1.0)), f.x), f.y);
}
#include "common/gate_picture.glsl"

void main()
{
    vec2 at = ((QVR_FRAGCOORD.xy - Rect.xy) * Rect.zw * 2.0 - 1.0) * Lens[QVR_VIEW].xy + Lens[QVR_VIEW].zw;
    vec3 d = normalize(Ahead[QVR_VIEW].xyz + Right[QVR_VIEW].xyz * at.x + Up[QVR_VIEW].xyz * at.y);
    float spread = length(fwidth(d));
    vec3 c = vec3(0.0);
    if (Ahead[QVR_VIEW].w > 0.0)
    {
        float texelsPerRadian = float(textureSize(GatePictureTex, 0).x) * 0.354, b, k2;
        float lod = log2(max(spread * texelsPerRadian, 1.0));
        d = GatePictureMeet(Head[QVR_VIEW].xyz, d, texelsPerRadian, b, k2);
        d = d.x < 0.0 ? normalize(vec3(0.0, d.yz)) : d;
        c = textureLod(GatePictureTex, GatePictureAt(d), lod).rgb;
    }

    vec3 eye = normalize(vec3(at, 1.0));
    float away = acos(clamp(dot(eye, Gate[QVR_VIEW].xyz), -1.0, 1.0));
    vec2 round_ = eye.xy - Gate[QVR_VIEW].xy;
    float turn = atan(round_.y, round_.x);
    float waves = Ahead[QVR_VIEW].w > 0.0 ? 1.0 : clamp(Gate[QVR_VIEW].w * 2.5, 0.0, 1.0); // (an exit's opens from a point: round at first)
    float edge = Gate[QVR_VIEW].w + waves * (0.035 * sin(turn * 5.0 + Glow.w * 9.0) + 0.02 * sin(turn * 11.0 - Glow.w * 13.0));
    float shown = 1.0 - smoothstep(edge - 0.10, edge, away);
    float rim = exp(-abs(away - edge) * 9.0);

    if (Up[QVR_VIEW].w > 0.0)
    {
        float patches = Noise(d.yz * 5.0) * 0.65 + Noise(d.yz * 13.0 + 5.0) * 0.35;
        shown *= 1.0 - smoothstep(patches * 0.45, patches * 0.45 + 0.55, Up[QVR_VIEW].w);
    }
    shown = max(shown, Head[QVR_VIEW].w);

    // Sparks thrown off the rim: one a slice of it, each with its own speed, starting again as it dies.
    float sparks = 0.0;
    if (Right[QVR_VIEW].w > 0.0)
    {
        float slices = 72.0, slice = floor((turn / 6.2831853 + 0.5) * slices);
        float own = Hash(vec2(slice, 3.0)), life = fract(Glow.w * (1.1 + own) + Hash(vec2(slice, 11.0)));
        float across = ((turn / 6.2831853 + 0.5) * slices - slice - 0.3 - 0.4 * own) / slices * 6.2831853 * sin(min(away, 1.57));
        float along = away - edge - (0.05 + 0.30 * own) * life;
        sparks = exp(-across * across * 90000.0 - along * along * (along > 0.0 ? 40000.0 : 2500.0)) * (1.0 - life) * Right[QVR_VIEW].w;
    }
    Out = vec4(c * shown + Glow.rgb * rim * (1.0 - 0.6 * shown) + vec3(0.85, 0.6, 1.0) * sparks, shown);
}
