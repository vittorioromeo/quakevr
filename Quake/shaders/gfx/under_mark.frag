// A full-screen triangle (halfCompositeVs). Marks (the stencil bit) the pixels as opaque as Opaque.
layout(binding = 7) uniform sampler2D Under;
layout(location = 0) uniform float Opaque;
void main()
{
    if(texelFetch(Under, ivec2(gl_FragCoord.xy), 0).a < Opaque)
        discard;
}
