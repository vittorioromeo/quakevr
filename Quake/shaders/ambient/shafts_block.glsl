QVR_BLOCK
{
	vec4 Eye; // w: the clock (s);      // xyz, w the clock (s)
	vec4 Params;   // x brightness, y the scene's distances (1) or none, z far, w noise
	vec4 Params2;  // x drift speed (u/s), y dither, z near fade (units), w softness (units)
	vec4 GlowParams; // x size, y pulled toward the eye (of its radius)
	vec4 Styles[16]; // the light styles' levels (1: 'm')
};
