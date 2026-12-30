// The sky's colour `c` the way `d` (a world direction): its clouds lit, most round the strike (light added to
// what is neither dark nor bright: the moon and the stars shine no more than they did), and the bolt on it, in squares
// as coarse as the sky's own texels. After FRAMEDATA_BUFFER.
vec3 QvrSkyFlash(vec3 c, vec3 d)
{
	if (Flash[1].w <= 0.0)
		return c;
	d = normalize(d);
	float at = max(dot(d, Flash[1].xyz), 0.0);
	float glow = min(Flash[1].w * (0.3 + 0.35 * at + 0.9 * at * at * at * at * at * at), 0.9);
	float own = dot(c, vec3(0.3, 0.59, 0.11));
	float cloud = own * (1.0 - smoothstep(0.12, 0.42, own));
	c += vec3(0.62, 0.7, 0.95) * (glow * (0.14 * (1.0 - smoothstep(0.2, 0.5, own)) + 3.6 * cloud));
	float w = dot(d.xy, Flash[2].xy);
	if (Flash[2].z <= 0.0 || w < 0.3)
		return c;
	vec2 p = vec2(dot(d.xy, vec2(Flash[2].y, -Flash[2].x)), d.z) / w;
	p = (floor(p * 320.0) + 0.5) / 320.0;
	if (abs(p.x) > 0.9 || p.y > 1.1)
		return c;
	// Both brightness curves decrease with distance. Only the closest segment of
	// each width contributes to their maxima.
	vec2 nearest = vec2(1e9);
	for (int i = 0; i < 31; i++) // QVR_BOLT_SEGMENTS
	{
		vec2 a = Bolt[i].xy, ab = Bolt[i].zw - a, ap = p - a;
		vec2 delta = ap - ab * clamp(dot(ap, ab) / max(dot(ab, ab), 1e-8), 0.0, 1.0);
		float d2 = dot(delta, delta);
		if (i < 16)
			nearest.x = min(nearest.x, d2);
		else
			nearest.y = min(nearest.y, d2);
	}
	vec2 off = sqrt(nearest);
	const vec2 strength = vec2(1.0, 0.55);
	const vec2 width = 0.0016 * strength;
	vec2 line = strength * (1.0 - smoothstep(width, width + 0.0022, off));
	vec2 light = strength * exp(-off * 34.0);
	float core = max(line.x, line.y), halo = max(light.x, light.y);
	return mix(c + vec3(0.35, 0.42, 0.75) * (halo * 0.4 * Flash[2].z), vec3(0.95, 0.97, 1.0), core * Flash[2].z);
}
