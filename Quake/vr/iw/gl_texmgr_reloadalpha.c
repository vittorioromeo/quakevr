// QVR: the alpha-tested textures reloaded, their mips made again (vr_alpha_coverage).
// Moved as it was out of gl_texmgr.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
================
TexMgr_ReloadAlphaTested -- QVR: reloads the alpha-tested textures, their mips made again (vr_alpha_coverage changed)
================
*/
void TexMgr_ReloadAlphaTested (void)
{
	gltexture_t *glt;

	VR_LoadJobsJoin ();
	in_reload_images = true; // no texture freed under the walk
	for (glt = active_gltextures; glt; glt = glt->next)
		if (TexMgr_AlphaTested (glt))
			TexMgr_ReloadImage (glt, -1, -1);
	in_reload_images = false;
}

/*
================
TexMgr_FileTextureHashes -- QVR: each 2D texture read from a file or a lump (what a reload makes again from its
source), its name and its first level's texels (as RGBA) hashed (FNV-1a), passed to `fn`; returns how many
(vr_classic_roundtrip_test: a settings round trip's reloads must leave them as they were)
================
*/
int TexMgr_FileTextureHashes (void (*fn) (void *ctx, const char *name, unsigned hash), void *ctx)
{
	gltexture_t	*glt;
	int			n = 0;

	for (glt = active_gltextures; glt; glt = glt->next)
	{
		int mark, i, size;
		unsigned hash = 2166136261u;
		byte *texels;
		if (!glt->texnum || !glt->source_file[0] || glt->source_format == SRC_LIGHTMAP || (glt->flags & (TEXPREF_CUBEMAP | TEXPREF_ARRAY)))
			continue;
		size = glt->width * glt->height * 4;
		mark = Hunk_LowMark ();
		texels = (byte *) Hunk_Alloc (size);
		if (TexMgr_ReadLevel (glt, 0, 0, texels))
		{
			for (i = 0; i < size; i++)
				hash = (hash ^ texels[i]) * 16777619u;
			fn (ctx, glt->name, hash);
			n++;
		}
		Hunk_FreeToLowMark (mark);
	}
	return n;
}

