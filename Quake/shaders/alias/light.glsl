// wounds, normal maps, occlusion, the model's light
#ifdef QVR_APLAIN_NOWOUNDS // (the plain form: QVR_ALIAS_FS_PLAIN)
	Wounds wounds = Wounds(0.0, 0.0, 0.0, result.rgb, 0.0, 0.0, vec3(0.0), vec2(0.0));
#else
	Wounds wounds = WoundsAt(uv, result.rgb); // QVR: wounds painted on the model (vr/vr_wounds.cpp)
#endif
	vec4 tone = instances[in_instance].SkinTone;
	vec4 glove = instances[in_instance].Glove;
	vec4 nails = instances[in_instance].Nails; // QVR: painted nails (vr_nails): the polish's colour, w 1 + its gloss (0 none)
	vec2 leatherSlope = vec2(0.0); // QVR: a glove's leather (GloveLeather): its relief, its cover, its sheen
	vec2 gloveUV = uv, gloveDx = duvdx, gloveDy = duvdy; // QVR: where its painted layer is read (a cuff's: its rows mapped onto the cuff's own)
	float leatherCover = 0.0, leatherGloss = 0.0;
	float nailCover = 0.0; // QVR: the polish's cover (for its smooth coat and gloss: NailGloss)
#ifndef QVR_APLAIN_NOSKIN
	if (tone.w > 0.0 || glove.w > 0.0 || nails.w > 0.0) // QVR: skin only (vr_skin_tone): the skin's share of the look toned, painted blood/char keep their colour,
	{ // their soft edges blending in (no untoned ring); gloves (vr_gloves) over it, the skin toned where they leave it bare
		float skinShare = (1.0 - wounds.burn) * (1.0 - wounds.blood * instances[in_instance].WoundSide.w);
		vec4 mask = textureGrad(SkinMaskTex, uv, duvdx, duvdy);
		float gmode = mod(glove.w, 4.0), gpaint = mod(floor(glove.w * 0.25), 4.0); // Glove.w: the channel, 4 times the painted layer's (vr_render.cpp glovePaintFlags),
		bool gretro = glove.w > 15.5; // 16 times Quake's look's (vr_glove_retro)
		float gm = gmode > 1.5 ? mask.b : gmode > 0.5 ? mask.g : 0.0; // make_skin_masks.py: 0.55 at the edge, 1 a hem inside
		float cover = smoothstep(0.3, 0.5, gm), hem = clamp((gm - 0.55) / 0.45, 0.0, 1.0);
		vec2 ts = vec2(textureSize(SkinMaskTex, 0));
		vec4 mx = vec4(0.5), my = vec4(0.5);
		vec2 dhem = vec2(0.0);
		if (glove.w > 0.0 && gm > 0.3)
		{
			mx = textureGrad(SkinMaskTex, uv + vec2(1.0 / ts.x, 0.0), duvdx, duvdy);
			my = textureGrad(SkinMaskTex, uv + vec2(0.0, 1.0 / ts.y), duvdx, duvdy);
			dhem = (gmode > 1.5 ? vec2(mx.b, my.b) : vec2(mx.g, my.g)) - gm;
			dhem = hem > 0.0 && hem < 1.0 ? dhem / 0.45 : vec2(0.0);
		}
		vec4 cuff = instances[in_instance].GloveCuff;
		bool grainPainted = gpaint > 0.5; // (a cuff: the hand's leather's grain, as its painted layer is on or off)
		vec2 grainTs = ts;
		if (glove.w > 0.0 && cuff.x > 0.0 && uv.x < cuff.x && uv.y < cuff.w) // a bare forearm's cuff, by the skin's rows
		{
			grainTs = ts * vec2(0.84, 1.08); // its grain as fine as the hand's (~1.3 texels a mm; the arm's ~1.55 round, 1.2 along)
			float fw = max(abs(duvdx.y), abs(duvdy.y)) + 1e-6;
			cover = smoothstep(-fw, fw, uv.y - cuff.y);
			hem = clamp((uv.y - cuff.y) / (cuff.z - cuff.y), 0.0, 1.0);
			dhem = vec2(0.0, hem > 0.0 && hem < 1.0 ? 1.0 / ((cuff.z - cuff.y) * ts.y) : 0.0);
			mask.a = mx.a = my.a = 0.5; // plain leather
			// its own painted layer (Glove.w's 4s 2 or 3: make_glove_paint.py paint_cuff, the hand's palm's leather carried
			// on up it, the same where the lip lies over the hand): the cuff's rows (u 0..x, v y..w) its whole texture
			gpaint = gpaint > 1.5 ? gpaint - 1.0 : 0.0;
			vec2 cs = vec2(1.0 / cuff.x, 1.0 / (cuff.w - cuff.y));
			gloveUV = (uv - vec2(0.0, cuff.y)) * cs;
			gloveDx = duvdx * cs;
			gloveDy = duvdy * cs;
		}
		if (gloveShell && mask.r > 0.5) // a glove's shell (vr_handrig.cpp gloveShells): leather all of it (its cut and its wall
			cover = 1.0; // just off the mask's edge too: no skin-coloured lip), but where the skin's own blood shows through
		cover *= step(0.5, glove.w);
		vec3 toned = tone.w > 0.0 ? result.rgb * mix(vec3(1.0), tone.rgb, mask.r * (1.0 - cover)) : result.rgb;
		if (!gloveShell && instances[in_instance].GloveShell.x > 0.0) // the skin by a glove's shell's edge in its shadow
		{ // (~2.5 mm: the mask's coarser mip; a cuff's by its row)
			vec2 gl = textureLod(SkinMaskTex, uv, 2.0).gb;
			float near = cuff.x > 0.0 && uv.x < cuff.x && uv.y < cuff.w ? 1.0 - clamp((cuff.y - uv.y) / 0.0015, 0.0, 1.0) :
				smoothstep(0.0, 0.3, gmode > 1.5 ? gl.y : gl.x);
			toned *= 1.0 - 0.45 * near * (1.0 - cover);
		}
		if (nails.w > 0.0 && !gloveShell) // QVR: painted nails (vr_nails; make_nail_mask.py: the plates, a soft edge): the polish's
		{ // colour, not toned (the skin round it is), the nail's own painted shading kept a little (0.44: its plate's mean); a glove over it hides it
			float nm = textureGrad(NailTex, uv, duvdx, duvdy).r * (1.0 - cover);
			if (nm > 0.0)
			{
				float shade = mix(1.0, clamp(dot(result.rgb, vec3(0.299, 0.587, 0.114)) / 0.44, 0.6, 1.4), 0.5);
				toned = mix(toned, nails.rgb * shade, nm);
				nailCover = nm * skinShare;
			}
		}
		vec3 leather = glove.rgb;
		if (cover > 0.0) // its own relief, none of the skin's painted detail (GloveLeather)
		{
			vec3 paint = vec3(0.5);
			float wear = 0.0;
			// Quake's look (vr_glove_retro): the leather's texels (the painted layer's, else the skin's: the hand's or the
			// forearm's, about as fine) as blocks, each one colour on Quake's steps (LeatherSteps), while a texel is a pixel
			// or more; smaller, plain mipmapping
			vec2 gts = gpaint > 0.5 ? vec2(textureSize(GloveTex, 0)) : vec2(textureSize(Tex, 0));
			vec2 guv = gpaint > 0.5 ? gloveUV : uv, gdx = gpaint > 0.5 ? gloveDx : duvdx, gdy = gpaint > 0.5 ? gloveDy : duvdy;
			vec2 gtexel = floor(guv * gts);
			float gblocks = gretro ? 1.0 - smoothstep(0.5, 1.0, max(length(gdx * gts), length(gdy * gts))) : 0.0;
			if (gpaint > 0.5) // QVR: its painted leather (vr_glove_paint; make_glove_paint.py): RGB its detail times the colour
			{ // (0.5 as it is), A its wear; its relief (the normal map below) in place of the mask's seams (the painted ones over them)
				vec4 gp = textureGrad(GloveTex, guv, gdx, gdy);
				if (gblocks > 0.0) // its texel's own (whatever the filtering)
					gp = mix(gp, textureLod(GloveTex, (gtexel + 0.5) / gts, 0.0), gblocks);
				paint = gp.rgb; // (all of it over the wrist too: the cuff's own the same leather there: armseams2)
				wear = max(gp.a, 0.4 * (1.0 - hem)); // (the hem's edge rubbed too)
				mask.a = mx.a = my.a = 0.5;
			}
			// worn: paler, greyer, matte (a black glove's scuffs grey, a brown one's tan)
			float lum = dot(glove.rgb, vec3(0.299, 0.587, 0.114));
			vec3 worn = mix(vec3(lum), glove.rgb, 0.45) * 1.6 + vec3(0.075, 0.068, 0.06);
			leather = mix(glove.rgb, worn, wear) * paint * 2.0;
			leather *= GloveLeather(uv, duvdx, duvdy, grainTs, mask.a, mx.a, my.a, hem, dhem, grainPainted, gretro, gtexel, leatherSlope, leatherGloss);
			leather = LeatherSteps(leather, gtexel, gblocks);
			leatherGloss *= 1.0 - 0.7 * wear;
			leatherCover = cover * skinShare;
		}
		wounds.look += skinShare * (mix(toned, leather, cover) - result.rgb);
	}
#endif
	result.rgb = wounds.look;
#ifndef QVR_APLAIN_NOSTUMP
	if (in_stump.w < 1.1) // QVR: a cut-off limb's stump (StumpFlesh): the cone closing it and round it, its edge ragged
	{
		vec3 sc = in_stump.xyz * 2.5;
		float cover = step(in_stump.w, 0.75 + 0.35 * StumpRand(ivec3(floor(sc)) + ivec3(9, 4, 2)));
		result.rgb = mix(result.rgb, StumpFlesh(sc, in_stump.w), cover);
		wounds.gloss = mix(wounds.gloss, 0.25, cover); // (wet, not glazed)
		wounds.flatten = max(wounds.flatten, cover);
	}
#endif
	if (wounds.wet > 0.0 && instances[in_instance].GloveShell.w < 1.5) // QVR: the wet coat (vr/vr_wounds.cpp wetCoat): all of the look a little darker,
	{ // evenly (not a fullbright texel's: unlit); w 2 (a brain chunk's own wetness: VR_AliasWetCoat) only shines
		float wetDark = 0.3 * min(wounds.wet, 2.0);
#if !ALPHATEST
		wetDark *= result.a;
#endif
		result.rgb *= 1.0 - wetDark;
		wounds.flatten = max(wounds.flatten, 0.35 * min(wounds.wet, 1.0)); // the film fills the bumps a little
	}
#ifdef QVR_APLAIN_NODENTS // (the plain form)
	Dented dent = Dented(0.0, 0.0, 0.0, 1e9, vec3(0.0));
#else
	Dented dent = DentsAt(); // QVR: flesh dents (vr/vr_dents.cpp): raw flesh in the crater, a bloody rim round it
#endif
	if (dent.cover + dent.rim > 0.0)
	{
		result.rgb = mix(result.rgb, vec3(0.19, 0.012, 0.011) * (0.7 + 0.6 * dot(result.rgb, vec3(0.3, 0.59, 0.11))), dent.rim * 0.85);
		result.rgb = mix(result.rgb, DentFlesh(in_restpos, dent.t), dent.cover);
		wounds.blood = max(wounds.blood, max(dent.cover, dent.rim));
		wounds.gloss = max(wounds.gloss, 0.6 * dent.cover + 0.45 * dent.rim);
#if !ALPHATEST
		result.a = mix(result.a, 1.0, max(dent.cover, dent.rim)); // (not a fullbright texel's: lit)
#endif
	}
#if ALPHATEST
	vec3 emissive = vec3(0.); // QVR
#else
	vec3 emissive = result.rgb * (1.0 - result.a); // QVR: fullbright texels, unlit (ALPHABRIGHT skins keep them in the alpha)
#endif
#ifdef QVR_PROBE_ALOOKEND // vr_gles_define's probe (C4m): the models' shader ended after their look (skin, wounds, dents)
	out_fragcolor = vec4(result.rgb * in_color.rgb, 1.0);
	return;
#endif
	// QVR: the normal bent by the skin's normal map (vr_normalmaps), for the model's own light and the dynamic lights
	vec3 n = normalize(in_nor);
#ifdef QVR_APLAIN_NOBUMP
	const float bumpk = 0.0;
#else
	float bumpk = instances[in_instance].AO.z * (1.0 - seamFlat); // QVR: its normal map's strength: a made one's LightTweak.w, an authored one's own (vr_normalmap_authored); none in the wrist's shared look (QVR_ALIAS_FS_SKINTINT)
#endif
	vec3 bumped = bumpk > 0. && (in_bumplight.w > 0. || NumLights > 0u || instances[in_instance].Ambient[0].w > 0.) ? BumpedNormalK(NormalTex, uv, duvdx, duvdy, dpdx, dpdy, n, bumpk) : n;
	if (leatherCover > 0.) // QVR: a glove's leather: the skin's bumps (creases, nails) under it gone, its own relief instead:
	{ // its painted relief's normal map (vr_glove_relief; vr_render.cpp gloveHeightToNormals: one tap, mipmapped) and its grain
		float relief = instances[in_instance].GloveShell.y; // (over the wrist too: armseams2)
		vec3 lb = relief > 0.0 ? GloveBump(gloveUV, gloveDx, gloveDy, dpdx, dpdy, n, relief) : n;
		bumped = WoundBump(normalize(mix(bumped, lb, leatherCover)), leatherSlope * leatherCover, duvdx, duvdy, dpdx, dpdy);
	}
	if (gloveShell) // QVR: a glove's shell's wall (vr_handrig.cpp gloveShells; its vertices' normals the skin's): lit as
	{ // the side it is (the facet's normal), darker (the leather's cut edge)
		vec3 ng = normalize(cross(dpdx, dpdy));
		ng = dot(ng, in_pos) > 0.0 ? -ng : ng;
		float wall = smoothstep(0.55, 0.8, 1.0 - abs(dot(ng, n)));
		bumped = normalize(mix(bumped, ng, wall));
		result.rgb *= 1.0 - 0.3 * wall;
	}
	if (nailCover > 0.0) // QVR: painted nails: the polish a smooth coat over the nail's bumps
		bumped = normalize(mix(bumped, n, 0.8 * nailCover));
	if (wounds.flatten > 0.) // QVR: blood and water fill the bumps
		bumped = normalize(mix(bumped, n, wounds.flatten));
	if (wounds.slope != vec2(0.)) // QVR: your own wounds' relief (the fine masks): char crusted, blood sunk in
		bumped = WoundBump(bumped, wounds.slope, duvdx, duvdy, dpdx, dpdy);
	if (dent.depth > 0.0) // QVR: a flesh dent's bowl in the light (the mesh's own push is coarse: Quake's meshes are)
		bumped = DentBump(normalize(mix(bumped, n, dent.cover)), dent.grad, drdx, drdy, dpdx, dpdy);
#if defined(QVR_ALIAS_LEAN) // questspikes3: no sheen in the lean form
#elif ALPHATEST
	SpecularAA(0.0); // QVR: the normal map's spread only (no derivatives after the discard)
#elif defined(QVR_PROBE_ANOSPECAA) // vr_gles_define's probe (C4m)
	SpecularAA(0.0);
#else
	SpecularAA(Parallax.w > 0. ? NormalSpread(bumped) : 0.0); // QVR: the sheen's lobe widened by the bumps and curves under the pixel (vr_specular_aa)
#endif
	QVR_MP vec3 skin = result.rgb; // QVR: for the rim light and reflections
	QVR_MP vec3 spec; // QVR
	// QVR: ambient occlusion (vr/vr_ao.cpp): the model's own and that of what moves near it darken its own light;
	// dynamic lights get half of its own (in the log: its square root), shadows stand for the rest
	// (in_vao clamped: under foveated rendering's coarse shading a fragment's inputs are interpolated at its block's
	// centre, which can be past the triangle's edge, where in_vao runs on below 0: sqrt gave NaN, drawn white)
	float vao = clamp(in_vao, 0.0, 1.0);
#ifdef QVR_APLAIN_VLIGHT // C4y: the plain forms' light worked out at the vertices (QVR_ALIAS_VS_VLIGHT)
	QVR_MP vec3 own_light = in_vlight;
#else
	float occlusion = vao * DynamicAO(in_pos + EyePos, AONormal(n, in_bumplight.xyz), instances[in_instance].AO.x, in_coord, in_depth);
#ifdef QVR_PROBE_AAMB // vr_gles_define's probe (C4m): the model's own light the vertex light alone
	QVR_MP vec3 own_light = in_color.rgb;
#else
	QVR_MP vec3 own_light = in_color.rgb * ModelBumpShade(n, bumped) * ModelAmbient(n, bumped) * occlusion; // QVR
#endif
#endif
	if (dent.depth > 0.0) // QVR: a dent's bowl shaded by the model's light whatever the bumps' share of it: its far wall lit, its near one dark
		own_light *= max(1.0 + 1.2 * dot(bumped - n * dot(bumped, n), in_bumplight.xyz * inversesqrt(max(dot(in_bumplight.xyz, in_bumplight.xyz), 1e-6))), 0.3);
#if defined(QVR_APLAIN_VLIGHT)
	QVR_MP vec3 dyn_light = in_vdyn; // (C4y: no sheen from them)
	spec = vec3(0.0);
#else
	float own_shade; // QVR: the map lights' shadows of moving things on its own light (propshadow): the model's light
	vec3 own_baked = instances[in_instance].LightColor.rgb * (Fog.w < 0. ? 2.0 : 1.0); // as given (not the vertex's shade, which dims it)
	QVR_MP vec3 dyn_light = ModelDynamicLights(n, bumped, own_baked, own_shade, spec) * sqrt(vao); // QVR
	own_light *= own_shade;
#endif
	if (RetroLight[5].z > 0.) // QVR: retro lighting's levels (vr_retrolight.h; no derivatives after the discard)
	{
#if ALPHATEST
		RetroLightModel(own_light, dyn_light, false);
#else
		RetroLightModel(own_light, dyn_light, true);
#endif
	}
	QVR_MP vec3 light = own_light + dyn_light; // QVR
