// graded (vr_grade) and dithered into the 8-bit image (after QVR_POSTPROCESS_WATER_BLOOM: its pp_size)
	if (SlowLook.x > 0.0) // QVR: bullet time's look: the colour drained towards grey, tinted, the edges darkened
	{
		vec2 sv = (QVR_FRAGCOORD.xy - PostView.zw) / pp_size * 2.0 - 1.0;
		float luma = dot(out_fragcolor.rgb, vec3(0.299, 0.587, 0.114));
		vec3 c = mix(out_fragcolor.rgb, vec3(luma), SlowLook.x * SlowLook.y);
		c *= mix(vec3(1.0), SlowTint, SlowLook.x);
		c *= 1.0 - SlowLook.x * SlowLook.z * smoothstep(0.35, 1.7, dot(sv, sv));
		if (VisorRect.z > 0.0) // QVR: the flat-screen visor's panels keep their colours (vr_flat_visor_no_bt_tint)
		{
			vec2 vu = (QVR_FRAGCOORD.xy - VisorRect.xy) / VisorRect.zw;
			if (all(greaterThanEqual(vu, vec2(0.0))) && all(lessThan(vu, vec2(1.0))))
				c = mix(c, out_fragcolor.rgb, textureLod(VisorMask, vu, 0.0).a);
		}
		out_fragcolor.rgb = c;
	}
	if (SlowLook.w > 0.0) // QVR: the comfort vignette (vr_comfort_vignette): the edges darkened while the sticks move or
	{ // turn you, the clear middle narrower the stronger it is
		vec2 cv = (QVR_FRAGCOORD.xy - PostView.zw) / pp_size * 2.0 - 1.0;
		float r0 = mix(2.0, 0.1, SlowLook.w);
		out_fragcolor.rgb *= 1.0 - smoothstep(r0, r0 + 0.6, dot(cv, cv));
	}
	if (Tone.w > 0.0) // QVR: graded (vr_grade)
		out_fragcolor.rgb = QvrGrade(GradeLUT_, out_fragcolor.rgb, Tone.w);
	if (Dither.x > 0.0) // QVR: dithered last, into the 8-bit image: triangular noise, 1/255 either way, from two hashes
	{ // (no pattern; the eyes' own, unrelated, so they don't fuse into a layer seen "in the lens"); less on black
		vec2 p = floor(QVR_FRAGCOORD.xy) + (Dither.y + Dither.w * float(QVR_VIEW)) * vec2(1733.0, 911.0) + Dither.z * vec2(193.0, 97.0);
		float n = whitenoise01(p) + whitenoise01(p + vec2(57.0, 113.0)) - 1.0;
		float m = max(out_fragcolor.r, max(out_fragcolor.g, out_fragcolor.b));
		out_fragcolor.rgb += n * Dither.x * clamp(m * 255.0, 0.0, 1.0);
	}
