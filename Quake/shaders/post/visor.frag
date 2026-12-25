// One panel's pixels (scissored to where it can be). Each view pixel's layer point (layerOf: the lens and the zoom
// undone; ceil(ss / 2)^2 of them, each a bilinear tap: at ss 2 the mean of the 2 x 2 texels it covers), each depth's
// slot read there less its sway, composited back to front (premultiplied) and faded. Over what the panels cover, dark
// lines every Scan.y pixels drifting by Scan.z, and a faint bright band rolling down at Scan.w. Under it, where the
// mounts are (the shapes' slot), the view behind blurred (Glass), bent by a ripple through the glass and towards the
// mounts' edges like a lens rim, drained of colour and tinted. Where the shapes' b is 0 (nothing of the panel can be
// there: most of its box), nothing. SlotC.w 1: the panels' alpha alone (bullet time's mask: no glass).
layout(binding = 0) uniform sampler2D Atlas;
layout(binding = 1) uniform sampler2D Glass;
layout(location = 0) uniform vec4 Rect;    // the view's corner in the target, its width and height
layout(location = 1) uniform vec4 Scan;    // strength, period (pixels), drift (pixels), the band's height (pixels from the bottom)
layout(location = 2) uniform vec4 GlassP;  // on (0: no glass), its bend (pixels), its tint, its colour drained
layout(location = 3) uniform vec4 GlassC;  // the tint's colour, how far in from the mounts' edges they bend it (pixels)
layout(location = 4) uniform vec4 Lens;    // the layer's width and height (the view's), the lens (k), the zoom
layout(location = 5) uniform vec4 Box;     // the panel's box in the layer (pixels, y down: x, y, w, h)
layout(location = 6) uniform vec4 SlotA;   // its slots' corners in the atlas (texels: the box's bottom left): the back plate's, the face's
layout(location = 7) uniform vec4 SlotB;   // the contents', what lies over them (glint, glows, frame)
layout(location = 8) uniform vec4 SlotC;   // the glass's shapes' (r the back plate, g the face), the contents' and over's texels a layer pixel (the rest: 1), 1: alpha only
layout(location = 9) uniform vec4 ShiftA;  // the sway (layer pixels): the back plate's, the contents'
layout(location = 10) uniform vec4 ShiftB; // the face's (and what lies over it), the mount's fade, the contents' fade
layout(location = 11) uniform float InkScan; // the scanlines' strength over the contents' ink, times Scan.x (vr_flat_visor_ink_crt)
layout(location = 12) uniform vec4 Pop;      // the panel grown from its middle (layer pixels: x, y) by 1 / z (the centre print's pop in; 1 the rest)
layout(location = 13) uniform vec4 Tear;     // the boot's glitch: rows torn sideways by at most x pixels (0: none), its seed, the colour fringes' (pixels), the bands' height (pixels)
layout(location = 0) out vec4 Out;
vec2 layerOf(vec2 v)
{
    vec2 n = vec2(v.x / Lens.x * 2.0 - 1.0, 1.0 - v.y / Lens.y * 2.0);
    n *= 1.0 + Lens.z * (dot(n, n) - 1.0);
    vec2 mid = 0.5 * Lens.xy;
    vec2 q = mid + (vec2((n.x + 1.0) * mid.x, (1.0 - n.y) * mid.y) - mid) / Lens.w;
    return Pop.xy + (q - Pop.xy) * Pop.z;
}
vec2 invAtlas;
vec4 slot(vec2 corner, vec2 q, float scale)
{
    vec2 t = vec2(q.x - Box.x, Box.y + Box.w - q.y);
    if (any(lessThan(t, vec2(-1.0))) || any(greaterThan(t, Box.zw + 1.0)))
        return vec4(0.0);
    return textureLod(Atlas, (corner + t * scale) * invAtlas, 0.0);
}
// The panel's shapes at q (the glass's coverage: main's, the face over the back plate): their gradient's, both read
// with the face's sway, one tap (exact at rest, a few pixels off for the back plate's edges while it lags)
float shapesNear(vec2 q)
{
    vec2 s = slot(SlotC.xy, q - ShiftB.xy, 1.0).rg;
    return s.g + (1.0 - s.g) * s.r;
}
// The panel's colour at view pixel v (n x n taps), its contents' coverage summed into ink.
vec4 panelAt(vec2 v, int n, inout float ink)
{
    vec4 c = vec4(0.0);
    for (int j = 0; j < n; j++)
        for (int i = 0; i < n; i++)
        {
            vec2 q = layerOf(v + (vec2(i, j) + 0.5) / float(n) - 0.5);
            vec4 s = slot(SlotA.xy, q - ShiftA.xy, 1.0) * ShiftB.z;
            vec4 f = slot(SlotA.zw, q - ShiftB.xy, 1.0) * ShiftB.z;
            s = f + (1.0 - f.a) * s;
            f = slot(SlotB.xy, q - ShiftA.zw, SlotC.z) * ShiftB.w;
            ink += f.a;
            s = f + (1.0 - f.a) * s;
            f = slot(SlotB.zw, q - ShiftB.xy, SlotC.z) * ShiftB.z;
            c += f + (1.0 - f.a) * s;
        }
    return c / float(n * n);
}
void main()
{
    invAtlas = 1.0 / vec2(textureSize(Atlas, 0));
    vec2 p = gl_FragCoord.xy - Rect.xy;
    if (Tear.x > 0.0)
    {
        // The boot's glitch: some bands of rows torn sideways, each its own way.
        float h = fract(sin(floor(p.y / Tear.w) * 12.9898 + Tear.y) * 43758.5453);
        p.x += h > 0.62 ? (h - 0.81) * 5.2 * Tear.x : 0.0;
    }
    vec2 v = vec2(p.x, Rect.w - p.y); // (view pixels, y down)
    vec2 here = layerOf(v);
    vec4 shape = slot(SlotC.xy, here - ShiftB.xy, 1.0); // (b: anything here; g: the face, shapes()'s, kept for the glass)
    if (shape.b <= 0.0)
        discard; // (nothing of the panel can be here)
    int n = (int(SlotC.z) + 1) / 2;
    float ink = 0.0; // (the contents' coverage: their glyphs keep most of their light under the scanlines)
    vec4 c = panelAt(v, n, ink);
    if (Tear.z > 0.0)
    {
        // And its colour fringes: the red read one way, the blue the other.
        float unused = 0.0;
        vec4 r = panelAt(v + vec2(Tear.z, 0.0), n, unused);
        vec4 b = panelAt(v - vec2(Tear.z, 0.0), n, unused);
        c = vec4(r.r, c.g, b.b, max(c.a, max(r.a, b.a)));
    }
    if (SlotC.w > 0.5)
    {
        Out = c;
        return;
    }
    if (Scan.x > 0.0 && c.a > 0.0)
    {
        float lines = 0.5 + 0.5 * cos((p.y + Scan.z) * 6.2831853 / Scan.y);
        float d = (p.y - Scan.w) / (0.05 * Rect.w);
        float band = exp(-d * d);
        float k = Scan.x * mix(1.0, InkScan, clamp(ink / float(n * n), 0.0, 1.0));
        c.rgb *= (1.0 - 0.6 * k * lines) * (1.0 + 1.2 * k * band);
    }
    if (GlassP.x > 0.0)
    {
        vec2 q = here;
        float m = ShiftB.z * (shape.g + (1.0 - shape.g) * slot(SlotC.xy, q - ShiftA.xy, 1.0).r); // the face (read above) over the back plate
        if (m > 0.0)
        {
            float e = GlassC.w / Lens.w;
            vec2 g = ShiftB.z * vec2(shapesNear(q + vec2(e, 0.0)) - shapesNear(q - vec2(e, 0.0)),
                shapesNear(q - vec2(0.0, e)) - shapesNear(q + vec2(0.0, e)));
            vec2 size = Rect.zw;
            vec2 uv = p / size;
            vec2 r = p * (1080.0 / Rect.w);
            vec2 ripple = vec2(sin(r.y * 0.071 + 1.3 * sin(r.x * 0.023)), sin(r.x * 0.064 + 1.7 * sin(r.y * 0.029)));
            vec3 b = texture(Glass, uv + GlassP.y * (2.0 * ripple - 8.0 * g) / size).rgb;
            float luma = dot(b, vec3(0.299, 0.587, 0.114));
            b = mix(b, vec3(luma), GlassP.w);
            b = mix(b, luma * GlassC.rgb, GlassP.z);
            c.rgb += (1.0 - c.a) * m * b;
            c.a += (1.0 - c.a) * m;
        }
    }
    Out = c;
}
