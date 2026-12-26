// A hash of a 2D point to [0, 1) (Dave Hoskins' hash12): the grass's and the moss's texel noise, as `name`(p).
float QVR_HASH12_NAME(vec2 p)
{
	vec3 p3 = fract(vec3(p.xyx) * 0.1031);
	p3 += dot(p3, p3.yzx + 33.33);
	return fract((p3.x + p3.y) * p3.z);
}
