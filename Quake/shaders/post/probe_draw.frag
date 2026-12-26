QVR_BLOCK
{
	vec4 Colour;
	float Depth;
};
layout(location = 0) out vec4 Out;
void main()
{
    Out = Colour;
    gl_FragDepth = Depth;
}
