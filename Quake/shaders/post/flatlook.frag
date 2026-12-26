// The view's copy (Scene, at 0,0) back into the window's target at Rect.xy, the glow added, graded and vignetted. The
// colours are Quake's as shown (gamma-encoded; the window's own gamma and contrast come after, in GL_PostProcess).
// Tone mapping (vr_flat_tonemap: Tone.x 1, a float scene up to tonemap::sceneMax): the eyes' curve with their knee and
// white point rolls the top off, once: at the grade's exposure in the grade, at 1 in what the grade's strength blends
// from. Without it (Quake's clamp: an 8-bit scene) the grade's own roll-off of what its exposure pushes past 1.
// The grade: exposure (its top rolled off by the eyes' tone curve, QvrTonemap); shadows (a black point raised: crushed;
// or the blacks lifted); an S curve about mid grey of slope `contrast` there, black and white kept; a split tone by
// brightness (highlights towards amber, shadows towards blue, luma about kept); saturation about the luma; all of it
// blended in by its strength. The vignette darkens the corners, its edge the screen's shape (the middles of the sides
// get the part of it the size reaches). The zoom aim's visor look (Visor.x > 0: vr_flat_zoom_visor while a gun with no
// sights zooms; flatsight::zoomVisor): the lens's edge, red and blue a pixel or two apart (more as it engages: Visor.y,
// 1 falling to 0), darkened towards the visor's cool tint and lined like its panels (vr_flat_visor_crt's scanlines);
// four thin corner brackets round the middle; as it engages, a scan line sweeping down and a shimmer of lines.
layout(binding = 0) uniform sampler2D Scene;
layout(binding = 1) uniform sampler2D Glow;
layout(location = 0) uniform vec4 Grade;  // strength (0: none), warmth, saturation, contrast
layout(location = 1) uniform vec4 Grade2; // shadows, exposure, vignette (0: none), vignette size
layout(location = 2) uniform vec4 Rect;   // the view's corner in the target, 1 / its width, 1 / its height
layout(location = 3) uniform float GlowOn; // 1: Glow added (the strength in it)
layout(location = 4) uniform vec4 Tone;    // the float scene tone-mapped (vr_flat_tonemap) up to this (1; HDR output: its peak, >= 1), 0: clamped; knee, white point, HDR's emissive boost
layout(location = 5) uniform vec4 Visor;   // the zoom aim's visor look: strength (0: none), shimmer (1 engaging .. 0), -, width / height
layout(location = 0) out vec4 Out;
#include "common/tone.glsl"

const vec3 VisorTint = vec3(0.55, 0.95, 1.0);
void main()
{
    vec2 p = gl_FragCoord.xy - Rect.xy;
    vec2 uv = p * Rect.zw;
    vec3 c = texelFetch(Scene, ivec2(p), 0).rgb;
    vec2 q = vec2(0.0);
    float edge = 0.0;
    if (Visor.x > 0.0)
    {
        q = (uv * 2.0 - 1.0) * vec2(Visor.w, 1.0); // the screen's height 2, 0 at the middle
        edge = smoothstep(0.45, 1.0, length(q) / length(vec2(Visor.w, 1.0))); // 1 in the corners
        float f = (1.5 * edge + 4.0 * Visor.y * (0.3 + edge)) * Visor.x;      // the fringe, pixels
        if (f > 0.05)
        {
            vec2 dir = normalize(uv * 2.0 - 1.0 + vec2(1e-4));
            ivec2 lim = ivec2(1.0 / Rect.zw) - 1;
            c.r = texelFetch(Scene, clamp(ivec2(p + dir * f), ivec2(0), lim), 0).r;
            c.b = texelFetch(Scene, clamp(ivec2(p - dir * f), ivec2(0), lim), 0).b;
        }
    }
    if (GlowOn > 0.0)
        c += texture(Glow, uv).rgb;
    float hi = max(Tone.x, 1.0); // the curve's top: 1, or HDR output's peak (the same curve under it: the SDR picture's colours)
    vec3 c0 = vec3(0.0);
    if (Grade.x < 1.0)
        c0 = Tone.x > 0.0 ? QvrTonemapTo(max(c, 0.0), Tone.yz, hi) : clamp(c, 0.0, 1.0); // as shown without the grade
    if (Grade.x > 0.0)
    {
        vec2 kw = Tone.x > 0.0 ? vec2(Tone.y, max(Tone.z, 1.25 * Grade2.y)) : vec2(0.7, max(1.5, 1.25 * Grade2.y));
        vec3 g = QvrTonemapTo(max(c, 0.0) * Grade2.y, kw, hi); // brightened, its top rolled off
        vec3 past = max(g - 1.0, 0.0); // (HDR: what is past 1 kept through the grade's curves)
        g = clamp(g, 0.0, 1.0);
        float s = Grade2.x * 0.08;
        g = s < 0.0 ? max(g + s, 0.0) / (1.0 + s) : g + s * (1.0 - g);
        if (abs(Grade.w - 1.0) > 1e-4)
        {
            const float pivot = 0.45;
            bvec3 above = greaterThanEqual(g, vec3(pivot));
            vec3 base = mix(g * (1.0 / pivot), max((1.0 - g) * (1.0 / (1.0 - pivot)), 0.0), above);
            vec3 pw = pow(base, vec3(Grade.w));
            g = mix(pivot * pw, 1.0 - (1.0 - pivot) * pw, above);
        }
        g += past;
        float l = dot(g, vec3(0.2126, 0.7152, 0.0722));
        vec3 tint = mix(vec3(0.95, 0.99, 1.07), vec3(1.09, 1.0, 0.86), smoothstep(0.15, 0.7, l));
        g *= mix(vec3(1.0), tint, Grade.y);
        l = dot(g, vec3(0.2126, 0.7152, 0.0722));
        g = max(mix(vec3(l), g, Grade.z), 0.0);
        c0 = Grade.x < 1.0 ? mix(c0, g, Grade.x) : g;
    }
    if (Tone.w > 0.0) // HDR's emissive boost: the scene's brightest (lamps, flashes, explosions) brighter still
        c0 *= 1.0 + Tone.w * smoothstep(0.7, 1.5, max(c0.r, max(c0.g, c0.b)));
    c = c0;
    if (Grade2.z > 0.0)
    {
        vec2 v = uv * 2.0 - 1.0;
        float d = dot(v, v) * 0.5; // 1 in the corners, 0.5 at the sides' middles
        c *= 1.0 - Grade2.z * smoothstep(1.0 - Grade2.w, 1.0, d);
    }
    if (Visor.x > 0.0)
    {
        float lines = 0.5 + 0.5 * sin(gl_FragCoord.y * 1.5708); // a line every 4 pixels
        c = mix(c, c * vec3(0.72, 0.9, 1.0), edge * 0.6 * Visor.x);
        c *= 1.0 - edge * 0.25 * Visor.x * lines;
        // The frame: four corner brackets round the middle, a pixel and a bit thick.
        float px = 2.0 * Rect.w;
        vec2 a = abs(q);
        const vec2 box = vec2(0.5, 0.34);
        const float arm = 0.08;
        float onX = 1.0 - smoothstep(0.6 * px, 1.4 * px, abs(a.x - box.x));
        float onY = 1.0 - smoothstep(0.6 * px, 1.4 * px, abs(a.y - box.y));
        float frame = max(onX * step(box.y - arm, a.y) * step(a.y, box.y + px),
                          onY * step(box.x - arm, a.x) * step(a.x, box.x + px));
        c = mix(c, VisorTint, frame * 0.7 * Visor.x);
        if (Visor.y > 0.0)
        {
            c += VisorTint * (0.2 * Visor.x * Visor.y) * exp(-abs(uv.y - Visor.y) * 60.0); // the scan, top to bottom
            c *= 1.0 + 0.08 * Visor.x * Visor.y * sin(gl_FragCoord.y * 0.7 + Visor.y * 30.0);
        }
    }
    Out = vec4(c, 1.0);
}
