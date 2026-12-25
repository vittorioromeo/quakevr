// Premultiplied: over the scene as the particles themselves would have been. Each texel is the scene's pixels 2x, 2y
// .. 2x + 1, 2y + 1 (the scene's viewport halved).
layout(binding = 0) uniform sampler2D Half;
layout(location = 0) uniform vec2 Scale;
layout(location = 1) uniform vec4 Drawn; // the drawn part's texels' centres in Half's uv (lo xy, hi xy): as clamp-to-edge
out vec4 result;
void main()
{
    result = texture(Half, clamp(gl_FragCoord.xy * Scale, Drawn.xy, Drawn.zw));
    if(result == vec4(0.0))
        discard;
}
