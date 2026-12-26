// QVR: texture checksums (TexMgr_Imagehash_f).
// Moved as it was out of gl_texmgr.c, which includes this file at the same place (one translation unit: the
// same statics). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===============
TexMgr_Imagehash_f -- QVR: a checksum of every loaded texture as the GPU holds it (level 0 read back as RGBA, FNV-1a
64), one line each in <gamedir>/imagehash.txt ("hash width height depth name") and their sum (order-free) in the
console: two runs (e.g. a texture pack's TGA and PNG files) drew the same pixels when the files match
===============
*/
static void TexMgr_Imagehash_f (void)
{
	const char *filter = Cmd_Argc () >= 2 ? Cmd_Argv (1) : NULL;
	char path[MAX_OSPATH];
	FILE *out;
	gltexture_t *glt;
	unsigned long long total = 0;
	int count = 0;
	VR_LoadJobsJoin (); // QVR: the skins' normal maps made on jobs uploaded first (vr/vr_normalmaps.cpp)

	q_snprintf (path, sizeof (path), "%s/imagehash.txt", com_gamedir);
	out = fopen (path, "w");
	if (!out)
	{
		Con_Printf ("imagehash: can't write %s\n", path);
		return;
	}
	for (glt = active_gltextures; glt; glt = glt->next)
	{
		int layers = (glt->flags & TEXPREF_CUBEMAP) ? 6 : q_max (glt->depth, 1); // (a cube's faces, an array's layers, one after another)
		size_t layerbytes = (size_t) glt->width * glt->height * 4;
		unsigned long long h = 14695981039346656037ULL;
		byte *buffer;
		const char *c;
		size_t i;
		int l;
		qboolean read = true;

		if (!glt->image.id || (filter && !q_strcasestr (glt->name, filter)))
			continue;
		buffer = (byte *) VR_HeapMalloc (layerbytes);
		if (!buffer)
			Sys_Error ("TexMgr_Imagehash_f: out of memory (%dx%dx%d)", glt->width, glt->height, glt->depth);
		for (l = 0; l < layers && read; l++)
		{
			read = TexMgr_ReadLevel (glt, 0, l, buffer);
			for (i = 0; i < layerbytes && read; i++)
				h = (h ^ buffer[i]) * 1099511628211ULL;
		}
		VR_HeapFree (buffer);
		if (!read) // (said; no line: a file that lacks it isn't the other run's)
			continue;
		fprintf (out, "%016llx %d %d %d %s\n", h, glt->width, glt->height, glt->depth, glt->name);
		for (c = glt->name; *c; c++)
			h = (h ^ (byte) *c) * 1099511628211ULL;
		total += h;
		count++;
	}
	fclose (out);
	Con_Printf ("imagehash: %d textures, sum %016llx, to %s\n", count, total, path);
}
