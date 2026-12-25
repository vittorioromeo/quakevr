// QvrFireLight: the light a burning piece's texel adds (the same in the dark and by day). `above`: how far the fire's
// line has passed the texel, in the piece's lengths (under 0: still to come); `rim`: 1 on the piece's edges and its
// end, 0 in its middle (the char glows there longest); `fire`: QvrFireClock's; `f1`, `f2`: the texel's two hashes;
// `flick`: its flicker now, 0.4..1; `glow`: the Burning Glow setting times how alight the piece is. The line bright and
// uneven by texel (yellow at its hottest, orange, deep red as it cools); behind it the edges glow, cooling with the
// distance; then about a fifth of the texels stay as embers, each out at its own moment.
// QvrFireRim: a ribbon's `rim` from where the texel is across it (-1..1) and along it (0 root..1 tip).
vec3 QvrFireLight(float above, float rim, vec2 fire, float f1, float f2, float flick, float glow)
{
	float passed = step(0.0, above);
	float line = exp(-abs(above) * (above > 0.0 ? 7.0 : 14.0)) * (0.5 + 1.1 * f1);
	float glowing = passed * exp(-above * 2.2) * (0.12 + 0.7 * rim) * fire.y * fire.y;
	float ember = passed * step(0.8, f2) * smoothstep(0.0, 0.2, fire.y - 0.8 * f1) * (0.35 + 0.3 * flick);
	float heat = ((line + glowing) * flick + ember) * smoothstep(0.0, 0.06, fire.x);
	vec3 hot = mix(vec3(0.85, 0.11, 0.015), vec3(1.0, 0.42, 0.06), smoothstep(0.15, 0.6, heat));
	hot = mix(hot, vec3(1.0, 0.8, 0.34), smoothstep(0.75, 1.4, heat));
	return hot * (heat * glow * 1.5);
}
float QvrFireRim(float across, float along)
{
	return max(smoothstep(0.3, 0.75, abs(across)), smoothstep(0.62, 0.95, along));
}
