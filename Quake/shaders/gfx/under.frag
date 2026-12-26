// The particles composited (premultiplied, with their coverage in alpha) over the scene.
layout(binding = 7) uniform sampler2D Under;
out vec4 result;
void main()
{
    result = texelFetch(Under, ivec2(gl_FragCoord.xy), 0);
    if(result == vec4(0.0))
        discard;
}
