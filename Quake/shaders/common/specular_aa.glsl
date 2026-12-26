// specular anti-aliasing (vr_specular_aa; see SpecLobe in LIGHT_BUFFER), fragment shaders only. NormalSpread: the
// variance of the normal n over the pixel from its screen derivatives (Kaplanyan and Tokuyoshi: a pixel's filter of
// variance 0.25 over its change per pixel, at most 0.09). SpecularAA: the pixel's lobe from it (0 where there are no
// derivatives: after a discard) and the normal map's (BumpSpread).
float NormalSpread(vec3 n)
{
	vec3 dx = dFdx(n), dy = QVR_DFDY(n);
	return min(0.25 * (dot(dx, dx) + dot(dy, dy)), 0.09);
}
void SpecularAA(float spread)
{
	float p = 1.0 / (1.0 / 32.0 + (spread + BumpSpread) * Parallax.w);
	SpecLobe = vec2(p, (p + 1.0) / 33.0);
}
