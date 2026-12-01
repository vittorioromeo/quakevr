// QVR: vr_fog_check, the fog's test (round 22, "AD flicker").
// Moved as it was out of gl_fog.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=============
Fog_Check_f

QVR: vr_fog_check: the fog set at once (time 0) at a thousand client clock values, and a fade with the
clock a little before its start: the fog drawn must be the one set (finite, never NaN) and a fade's share
stay within 0..1. Prints "fogcheck: N passed, M failed (K clocks rounded up)" (round 22, "AD flicker").
The fog and the clock are put back.
=============
*/
static void Fog_Check_f (void)
{
	const float sd = fog_density, sr = fog_red, sg = fog_green, sb = fog_blue;
	const float od = old_density, or_ = old_red, og = old_green, ob = old_blue, ft = fade_time, fd = fade_done;
	const double st = cl.time;
	int i, passed = 0, failed = 0, roundedUp = 0;
	float d, *c;

	for (i = 0; i < 1000; i++)
	{
		cl.time = 61.0 + i * 0.0137;
		Fog_Update (0.04f, 0.37f, 0.36f, 0.43f, 0.f);
		roundedUp += fade_done > cl.time;
		d = Fog_GetDensity ();
		c = Fog_GetColor ();
		if (d == 0.04f && fabsf (c[0] - 0.37f) < 0.01f && fabsf (c[2] - 0.43f) < 0.01f)
			passed++;
		else if (failed++ < 5)
			Con_Printf ("fogcheck: FAIL at cl.time %.6f: density %g colour %g %g %g\n", cl.time, d, c[0], c[1], c[2]);
	}
	// a fade over 1 s from that fog to a thicker one, the clock then 0.1 s before the fade began
	cl.time = 70.0;
	Fog_Update (0.04f, 0.37f, 0.36f, 0.43f, 0.f);
	cl.time = 71.0;
	Fog_Update (0.2f, 0.37f, 0.36f, 0.43f, 1.f);
	cl.time = 70.9;
	d = Fog_GetDensity ();
	if (d >= 0.04f - 1e-6f && d <= 0.04f + 1e-6f)
		passed++;
	else
	{
		failed++;
		Con_Printf ("fogcheck: FAIL the clock before a fade: density %g (want 0.04)\n", d);
	}
	cl.time = 71.5;
	d = Fog_GetDensity ();
	if (d > 0.11f && d < 0.13f)
		passed++;
	else
	{
		failed++;
		Con_Printf ("fogcheck: FAIL half way through a fade: density %g (want 0.12)\n", d);
	}

	fog_density = sd; fog_red = sr; fog_green = sg; fog_blue = sb;
	old_density = od; old_red = or_; old_green = og; old_blue = ob; fade_time = ft; fade_done = fd;
	cl.time = st;
	Con_Printf ("fogcheck: %d passed, %d failed (%d of 1000 clocks rounded up past the fog's time)\n", passed, failed, roundedUp);
}
