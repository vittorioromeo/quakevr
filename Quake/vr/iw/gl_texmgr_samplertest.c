// QVR: vr_tex_sampler_test: the sampler of every texture flag under every gl_texturemode and vr_texture_smooth.
// Wholly Quake VR's, a block of gl_texmgr.c, which includes this file after TexMgr_NewTexture (it uses its statics).
// Not compiled on its own (Quake/vr/iw/README.md).
//
// Two readings of the same texture are compared: what OpenGL's texture parameters were set to (TexMgr_SetFilterModes as
// it was before the port, written out in SamplerWas), and what TexMgr_SamplerOf's sum means to the core (SamplerIs, the
// rules of qvk.h). That the core's samplers do what they mean: -vkselftest samples with each; that the settings reach
// the core: vr_vk_samplers (textures_check.py samplers).

typedef struct
{
	qboolean	mag, min;	// linear
	int			mips;		// 0: level 0 alone, 1 the nearest level, 2 between two
	qboolean	tuned;		// the settings' anisotropy and LOD bias
	qboolean	clamp;
} samplerstate_t;

static samplerstate_t SamplerWas (unsigned flags, int mode, qboolean smooth)
{
	samplerstate_t s = {0};
	if (flags & TEXPREF_NEAREST) // GL_NEAREST, GL_NEAREST
		;
	else if (flags & TEXPREF_LINEAR) // GL_LINEAR, with mipmaps GL_LINEAR_MIPMAP_LINEAR
	{
		s.mag = s.min = true;
		s.mips = flags & TEXPREF_MIPMAP ? 2 : 0;
	}
	else if (flags & TEXPREF_MIPMAP) // the mode's two filters, the anisotropy, the bias
	{
		if (smooth)
			mode = 5;
		s.mag = s.min = mode >= 3;
		s.mips = mode % 3;
		s.tuned = true;
	}
	else // the mode's magnification for both
		s.mag = s.min = mode >= 3;
	s.clamp = (flags & (TEXPREF_CLAMP | TEXPREF_CUBEMAP)) != 0; // (GL_TEXTURE_CUBE_MAP_SEAMLESS: a cube's edges never wrapped)
	return s;
}

static samplerstate_t SamplerIs (qvk_sampler sum, int mode)
{
	samplerstate_t s = {0};
	const qboolean mipped = (sum & (QVK_MIP_NEAREST | QVK_MIP_LINEAR)) != 0;
	s.mag = s.min = sum & QVK_BY_MODE ? mode >= 3 : (sum & QVK_LINEAR) != 0;
	s.mips = !mipped ? 0 : sum & QVK_BY_MODE ? mode % 3 : sum & QVK_MIP_LINEAR ? 2 : 1;
	s.tuned = (sum & QVK_TUNED) != 0;
	s.clamp = !(sum & QVK_REPEAT);
	return s;
}

static const struct
{
	unsigned	flags;
	const char *name;
} samplerrows[] = {
	{TEXPREF_NONE, "none"},
	{TEXPREF_NEAREST, "NEAREST"},
	{TEXPREF_LINEAR, "LINEAR"},
	{TEXPREF_MIPMAP, "MIPMAP"},
	{TEXPREF_MIPMAP | TEXPREF_LINEAR, "MIPMAP LINEAR"},
	{TEXPREF_CLAMP, "CLAMP"},
	{TEXPREF_NEAREST | TEXPREF_CLAMP, "NEAREST CLAMP"},
	{TEXPREF_LINEAR | TEXPREF_CLAMP, "LINEAR CLAMP"},
	{TEXPREF_MIPMAP | TEXPREF_CLAMP, "MIPMAP CLAMP"},
	{TEXPREF_CUBEMAP, "CUBEMAP"},
	{TEXPREF_CUBEMAP | TEXPREF_LINEAR, "CUBEMAP LINEAR"},
	{TEXPREF_CUBEMAP | TEXPREF_MIPMAP, "CUBEMAP MIPMAP"},
	{TEXPREF_CUBEMAP | TEXPREF_MIPMAP | TEXPREF_LINEAR, "CUBEMAP MIPMAP LINEAR"},
	{TEXPREF_ARRAY, "ARRAY"},
	{TEXPREF_ARRAY | TEXPREF_NEAREST | TEXPREF_CLAMP, "ARRAY NEAREST CLAMP"},
	{TEXPREF_ARRAY | TEXPREF_MIPMAP, "ARRAY MIPMAP"},
};

/*
================
TexMgr_SamplerTest_f -- QVR: vr_tex_sampler_test
================
*/
void TexMgr_SamplerTest_f (void)
{
	// (none of these changes how a texture is sampled)
	const unsigned others = TEXPREF_ALPHA | TEXPREF_PAD | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_FULLBRIGHT | TEXPREF_NOBRIGHT |
		TEXPREF_CONCHARS | TEXPREF_BINDLESS | TEXPREF_ALPHABRIGHT | TEXPREF_ALPHAPIXELS | TEXPREF_UNCOMPRESSED;
	const int	wassmooth = gl_texfilter_smooth;
	gltexture_t	*glt = TexMgr_NewTexture ();
	int			r, mode, smooth, kind, passed = 0, failed = 0;

	for (r = 0; r < countof (samplerrows); r++)
	{
		char sums[128] = "";
		for (smooth = 0; smooth < 3; smooth++)
			for (kind = 0; kind < 3; kind++) // Quake's own, an image file, a normal map
			{
				qvk_sampler sum;
				glt->flags = (textureflags_t) samplerrows[r].flags;
				glt->source_format = kind == 1 ? SRC_RGBA : SRC_INDEXED;
				glt->source_offset = 0;
				q_strlcpy (glt->source_file, kind == 1 ? "textures/test" : "", sizeof (glt->source_file));
				normalmap_kind[glt - gltextures_base] = kind == 2 ? NORMALMAP_SHADING : NORMALMAP_NONE;
				gl_texfilter_smooth = smooth;
				sum = TexMgr_SamplerOf (glt);
				q_strlcat (sums, va (" %x", sum), sizeof (sums));
				glt->flags = (textureflags_t) (samplerrows[r].flags | others);
				failed += TexMgr_SamplerOf (glt) != sum;
				for (mode = 0; mode < NUM_GLMODES; mode++)
				{
					const samplerstate_t was = SamplerWas (samplerrows[r].flags, mode, smooth == 2 || (smooth == 1 && kind)), is = SamplerIs (sum, mode);
					const qboolean same = was.mag == is.mag && was.min == is.min && was.mips == is.mips && was.tuned == is.tuned && was.clamp == is.clamp;
					passed += same;
					failed += !same;
					if (!same)
						Con_Printf ("vr_tex_sampler_test: FAIL %s, %s, smooth %d, kind %d: sampler %x\n", samplerrows[r].name, glmodes[mode].name, smooth, kind, sum);
				}
			}
		Con_Printf ("  %s:%s\n", samplerrows[r].name, sums);
	}
	gl_texfilter_smooth = wassmooth;
	glt->flags = TEXPREF_NONE;
	TexMgr_FreeTexture (glt);
	Con_Printf ("vr_tex_sampler_test: %d passed, %d failed\n", passed, failed);
}
