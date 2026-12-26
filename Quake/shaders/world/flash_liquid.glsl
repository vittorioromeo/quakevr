vec3 QvrLiquidFlash(vec3 c, vec3 p, vec3 n)
{
#ifndef QVR_QUEST
	if (Flash[0].w > 0.0)
	{
		vec3 v = normalize(EyePos - p);
		float flat_on = 1.0 - min(abs(dot(v, n)), 1.0);
		float glint = pow(max(dot(reflect(-v, n), Flash[1].xyz), 0.0), 20.0);
		vec3 more = Flash[0].rgb * QvrFlashOpen(p) * (c * 1.4 + 0.04 + 0.4 * flat_on * flat_on * flat_on + 0.7 * glint);
		c = max(c, min(c + more, vec3(0.8)));
	}
#endif
	return c;
}
