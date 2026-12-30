vec2 GatePictureAt(vec3 d)
{
	return d.yz / sqrt(1.0 + max(d.x, 0.0)) * 0.5 + 0.5;
}
float GatePictureFar(vec3 d)
{
	ivec2 size = textureSize(GatePictureTex, 0);
	return texelFetch(GatePictureTex, clamp(ivec2(GatePictureAt(d) * vec2(size)), ivec2(0), size - 1), 0).a;
}
// The way from the picture's eye to what a ray meets (r, from o off that eye). k2: the ray's distance from the eye,
// squared; b: how far along it (from o, backwards) it is nearest.
vec3 GatePictureMeet(vec3 o, vec3 r, float texelsPerRadian, out float b, out float k2)
{
	b = dot(o, r);
	k2 = max(dot(o, o) - b * b, 0.); // the ray at q = 1 / its distance from the eye: o q + r (sqrt(1 - k2 q q) - b q)
	float q0 = 1.0 / max(length(o), 40.0);
	int steps = clamp(int(sqrt(k2) * q0 * texelsPerRadian / 6.0) + 2, 3, 48);
	float q = q0, last = q0;
	vec3 seen = r, dir = r;
	bool behind = false;
	for (int i = 1; i <= steps; ++i)
	{
		q = q0 * (1.0 - float(i) / float(steps));
		dir = o * q + r * (sqrt(max(1.0 - k2 * q * q, 0.0)) - b * q);
		bool met = i == steps || GatePictureFar(dir) * q <= 1.0;
		if (met && !behind)
		{
			float near = last, beyond = q;
			for (int j = 0; j < 6; ++j)
			{
				float mid = 0.5 * (near + beyond);
				vec3 d = o * mid + r * (sqrt(max(1.0 - k2 * mid * mid, 0.0)) - b * mid);
				if (GatePictureFar(d) * mid <= 1.0)
					beyond = mid;
				else
					near = mid;
			}
			dir = o * beyond + r * (sqrt(max(1.0 - k2 * beyond * beyond, 0.0)) - b * beyond);
			seen = o * near + r * (sqrt(max(1.0 - k2 * near * near, 0.0)) - b * near);
			if (GatePictureFar(dir) * beyond > 0.9 || i == steps)
				break;
			behind = true;
		}
		else if (!met)
			behind = false;
		if (i == steps)
			dir = seen;
		last = q;
	}
	return dir;
}
