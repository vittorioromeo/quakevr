layout(location = 0) uniform vec4 Colour;
layout(location = 1) uniform float Depth;
layout(location = 0) out vec4 Out;
void main()
{
    Out = Colour;
    gl_FragDepth = Depth;
}
