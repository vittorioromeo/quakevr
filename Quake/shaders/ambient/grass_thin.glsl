// The far grass (vr_grass.cpp, "Far grass"): a blade's size at `dist` (0: not there), from its rank (0..1, in its seed:
// seedWithRank): past GrassThin.x fewer and fewer ranks stand, each blade shrinking into the ground at its own
// distance, always the same one; `wide`: how much wider the ones left are, to cover the ground as the near ones do. The
// last of them end one by one too, over the outer fifth of the reach.
float GrassSize(float seed, float dist, out float wide)
{
	float rank = fract(seed * 1024.0);
	float share = pow(GrassThin.x / max(dist, 1.0), GrassThin.y);
	wide = clamp(1.175 / max(share, 0.001), 1.0, GrassThin.z);
	float maxDist = GrassParams0.z;
	float fadeStart = GrassParams1.x;
	float end = mix(fadeStart, maxDist, 0.4 + 0.6 * fract(seed * 37.31));
	return smoothstep(0.0, 0.35, share / max(rank, 0.0001) - 1.0) * (1.0 - smoothstep(end - 0.4 * (maxDist - fadeStart), end, dist));
}
