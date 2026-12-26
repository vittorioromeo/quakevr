layout(location = 0) uniform int Level;
layout(binding = 0) uniform sampler2D Depth;
layout(location = 0) out uvec4 Bits;
void main()
{
    Bits = uvec4(floatBitsToUint(texelFetch(Depth, ivec2(gl_FragCoord.xy), Level).r), 0u, 0u, 0u);
}
