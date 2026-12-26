// Work: the loop's iterations a pixel; Zero: 0 (a uniform, so the compiler can't drop the loop). Alpha 0 over alpha
// blending: no pixel changes.
QVR_BLOCK
{
	float Work;
	float Zero;
};
layout(location = 0) out vec4 out_color;
void main()
{
    float a = QVR_FRAGCOORD.x * 0.001, b = QVR_FRAGCOORD.y * 0.001;
    for (float i = 0.0; i < Work; i += 1.0)
    {
        a = fract(sin(a * 12.9898 + b) * 43758.5453);
        b = a + b * 0.5;
    }
    out_color = vec4(a, b, a + b, a * b) * Zero;
}
