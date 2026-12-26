// One view into the picture: the texels whose direction lies in it. Its axes in the picture's space (x ahead, y right,
// z up); the distance is along the texel's ray, from the view's depth (reversed Z).
layout(binding = 0) uniform sampler2D Colour;
layout(binding = 1) uniform sampler2D Depth;
layout(location = 0) uniform vec4 Ahead; // w: the picture's side
layout(location = 1) uniform vec4 Right; // w: the near plane
layout(location = 2) uniform vec4 Up;    // w: the far plane
layout(location = 0) out vec4 Out;
void main()
{
    vec2 p = gl_FragCoord.xy / Ahead.w * 2.0 - 1.0;
    float l = dot(p, p);
    if(l > 1.0) // (outside the half sphere: its edge drawn out, for the filtering)
    {
        p /= sqrt(l);
        l = 1.0;
    }
    vec3 d = vec3(1.0 - l, p * sqrt(2.0 - l));
    vec3 e = vec3(dot(d, Ahead.xyz), dot(d, Right.xyz), dot(d, Up.xyz));
    if(e.x <= 0.0 || any(greaterThan(abs(e.yz), vec2(e.x * 1.0005))))
        discard;
    vec2 uv = e.yz / e.x * 0.5 + 0.5;
    ivec2 size = textureSize(Colour, 0), last = size - 1;
    vec2 t = uv * vec2(size) - 0.5;
    ivec2 i = ivec2(floor(t));
    vec2 f = t - vec2(i);
    vec3 a = texelFetch(Colour, clamp(i, ivec2(0), last), 0).rgb;
    vec3 b = texelFetch(Colour, clamp(i + ivec2(1, 0), ivec2(0), last), 0).rgb;
    vec3 c = texelFetch(Colour, clamp(i + ivec2(0, 1), ivec2(0), last), 0).rgb;
    vec3 g = texelFetch(Colour, clamp(i + ivec2(1, 1), ivec2(0), last), 0).rgb;
    float z = texelFetch(Depth, clamp(ivec2(uv * vec2(size)), ivec2(0), last), 0).r;
    float ahead = Up.w * Right.w / ((Up.w - Right.w) * z + Right.w);
    Out = vec4(max(mix(mix(a, b, f.x), mix(c, g, f.x), f.y), vec3(0.0)), min(ahead / e.x, 60000.0));
}
