// the recoil steadied (ZeroBlend), the poses' occlusion
// flesh dents (vr/vr_dents.cpp): a body's dents, 3 rows each from its instance's Dent.x: the centre in the model's rest
// pose (units) and the radius; the struck surface's rest normal and the depth; a blade's long axis and how drawn out
// along it (1 round). Each pushes in as a smooth bowl (1 - t^2)^2 (t its distance in radii, squashed along the axis),
// only where the surface faces its own (an arm lying on the chest in the rest pose isn't dented with it); the deepest
// counts. Read by the alias vertex shader (the vertices pushed in) and fragment shader (the crater, its bowl's light).
QVR_BUFFER(12) readonly buffer DentBuffer { vec4 Dents[]; };
// How far the dents push in at rest point p (rest normal rn); t the nearest one's distance in its radii (out to
// `reach` of them, shrunk where the surface turns away), g the depth's gradient (rest space).
float DentDepth(vec3 p, vec3 rn, uint first, uint count, float reach, out float t, out vec3 g)
{
	float best = 0.0;
	t = 1e9;
	g = vec3(0.0);
	for (uint k = 0u; k < count; k++)
	{
		uint i = first + 3u * k;
		vec4 m = Dents[i + 1u];
		float face = smoothstep(-0.1, 0.45, dot(rn, m.xyz));
		if (face <= 0.0)
			continue;
		vec4 c = Dents[i], a = Dents[i + 2u];
		vec3 d = p - c.xyz;
		float squash = 1.0 - 1.0 / max(a.w, 1.0);
		vec3 q = d - a.xyz * (dot(d, a.xyz) * squash);
		float rr = c.w * c.w;
		float off = dot(q, m.xyz); // off its surface (in front of it, behind it): flattened, a gun held before the chest left out
		float t2 = (dot(q, q) + 3.0 * off * off) / rr;
		if (t2 >= reach * reach)
			continue;
		t = min(t, sqrt(t2) / face);
		if (t2 < 1.0)
		{
			float k1 = 1.0 - t2;
			float h = m.w * face * k1 * k1;
			if (h > best)
			{
				best = h;
				g = (-4.0 * m.w * face * k1 / rr) * (q - a.xyz * (dot(q, a.xyz) * squash) + 3.0 * off * m.xyz);
			}
		}
	}
	return best;
}
