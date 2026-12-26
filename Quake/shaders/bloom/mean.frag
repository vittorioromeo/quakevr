// How much of the view glows: the brightest channel of the smallest level, averaged over an 8 x 8
// grid of its drawn part (one texel, once per eye).
QVR_BLOCK
{
	vec4 Params; // xy: the source's drawn part over its texture (1 1 when whole)
	QVR_TEX Source_;
};
#define Source QVR_ARRAY(Source_)
layout(location = 0) out vec4 Out;
void main()
{
    float sum = 0.0;
    for(int y = 0; y < 8; y++)
        for(int x = 0; x < 8; x++)
        {
            vec3 s = texture(Source, vec3(((vec2(x, y) + 0.5) * 0.125) * Params.xy, QVR_VIEW)).rgb;
            sum += max(s.r, max(s.g, s.b));
        }
    Out = vec4(clamp(sum * (1.0 / 64.0), 0.0, 1e4), 0.0, 0.0, 1.0);
}
