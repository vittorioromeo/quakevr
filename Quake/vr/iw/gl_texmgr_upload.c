// QVR: how TexMgr_Upload32 hands a texture's levels to the renderer.
// Wholly Quake VR's, a block of gl_texmgr.c, which includes this file before TexMgr_LoadImage32 (it uses its statics:
// active_gltextures, TexMgr_DeleteImage, TexMgr_ReadLevel). Not compiled on its own (Quake/vr/iw/README.md).
//
// One image with its whole chain, then a write a level. A texture uploaded again gets a new image: this frame may have
// drawn with the old one already. Only a map texture's look baked in place (texmgr_inplace) writes into the one it has.

typedef struct
{
	double		seconds;	// in the core's calls for this texture (vr_startup_times)
	qvk_format	format;		// its texels'
	byte		*pairs;		// a QVK_RG8 level's, taken out of the RGBA rows its next level is made from
	int			images, inplace; // the session's: made, written again in place (vr_tex_upload_check)
} texupload_t;

static texupload_t texmgr_upload; // seat-shared: the texture manager's (the main thread's)

/*
================
TexMgr_UploadBegin -- QVR: a texture (its size final) about to be uploaded: its image made. A QVK_RG8 one's levels go
through the hunk (the caller frees to its mark after the last)
================
*/
static void TexMgr_UploadBegin (gltexture_t *glt, qvk_format format)
{
	texupload_t *u = &texmgr_upload;
	double t = Sys_DoubleTime ();
	const qvk_image_desc desc = {.name = glt->name, .format = format,
		.kind = glt->flags & TEXPREF_CUBEMAP ? QVK_CUBE : glt->flags & TEXPREF_ARRAY ? QVK_2D_ARRAY : QVK_2D,
		.width = glt->width, .height = glt->height, .layers = glt->flags & TEXPREF_ARRAY ? glt->depth : 1,
		.levels = glt->flags & TEXPREF_MIPMAP ? -1 : 1};

	u->format = format;
	u->pairs = format == QVK_RG8 ? (byte *) Hunk_Alloc (glt->width * glt->height * 2) : NULL;
	if (texmgr_inplace && !qvk_image_ensure (&glt->image, &desc)) // textweaks: the same shape: whoever holds it keeps it
		u->inplace++;
	else
	{
		if (!texmgr_inplace)
		{
			TexMgr_DeleteImage (glt);
			glt->image = qvk_image_create (&desc);
		}
		texmgr_inplace = false; // (a new image's sampler and place: TexMgr_SetFilterModes)
		u->images++;
	}
	u->seconds = Sys_DoubleTime () - t;
}

/*
================
TexMgr_UploadLevel -- QVR: a level of it, width x height RGBA texels; of a cube map or an array `pixels` is an array of
pointers, a face or layer each
================
*/
static void TexMgr_UploadLevel (gltexture_t *glt, int level, int width, int height, const void *pixels)
{
	VR_TRACY_SCOPE ("Texture upload"); // QVR: the upload's profiler zone (Tracy)
	texupload_t *u = &texmgr_upload;
	const qvk_rect all = {0, 0, width, height};
	double t = Sys_DoubleTime ();

	if (glt->flags & (TEXPREF_CUBEMAP | TEXPREF_ARRAY))
	{
		const void *const *images = (const void *const *) pixels;
		const int layers = glt->flags & TEXPREF_CUBEMAP ? 6 : glt->depth;
		int i;
		for (i = 0; i < layers; i++)
			qvk_image_write (glt->image, level, i, all, images[i], width * 4);
	}
	else if (u->format == QVK_RG8)
	{
		const byte *in = (const byte *) pixels;
		const int n = width * height;
		int i;
		for (i = 0; i < n; i++)
		{
			u->pairs[2 * i] = in[4 * i];
			u->pairs[2 * i + 1] = in[4 * i + 1];
		}
		qvk_image_write (glt->image, level, 0, all, u->pairs, width * 2);
	}
	else
		qvk_image_write (glt->image, level, 0, all, pixels, width * 4);
	u->seconds += Sys_DoubleTime () - t;
}

/*
================
TexMgr_UploadEnd -- QVR: TexMgr_Upload32's texture done: the uploads' time counted (vr_startup_times)
================
*/
static void TexMgr_UploadEnd (void)
{
	VR_TimeAdd ("textures' uploads (the renderer's calls)", texmgr_upload.seconds);
}

/*
================
TexMgr_UploadCheck_f -- QVR: vr_tex_upload_check [list]: every 2D texture's levels read back from the GPU and hashed
(FNV-1a 64 over its name, each level's size and RGBA texels; an order-free sum): two runs' sums equal = the same
textures. `list`: a line each, with its sampler (qvk_sampler)
================
*/
extern qboolean scrap_dirty; // (gl_draw.c: the 2D pics' atlas, uploaded at its next draw when changed)
void Scrap_Upload (void);

void TexMgr_UploadCheck_f (void)
{
	gltexture_t *glt;
	qboolean list = Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "list");
	unsigned long long sum = 0;
	int textures = 0, levels = 0;

	// What will be drawn: the skins' normal maps made on jobs uploaded, the scrap's new pics sent (its next 2D draw
	// would: a load's wall-clock plaque draws it in one run and not in another; ROUND26 "tqcheck")
	VR_LoadJobsJoin ();
	if (scrap_dirty)
		Scrap_Upload ();
	for (glt = active_gltextures; glt; glt = glt->next)
	{
		unsigned long long h = 14695981039346656037ull;
		const int n = qvk_image_info (glt->image)->levels;
		const char *c;
		byte *buffer;
		int level;
		qboolean read = true;
		if ((glt->flags & (TEXPREF_CUBEMAP | TEXPREF_ARRAY)) || !glt->image.id)
			continue;
		buffer = (byte *) VR_HeapMalloc ((size_t) glt->width * glt->height * 4);
		if (!buffer)
			Sys_Error ("TexMgr_UploadCheck_f: out of memory (%dx%d)", glt->width, glt->height);
		for (c = glt->name; *c; c++)
			h = (h ^ (byte) *c) * 1099511628211ull;
		for (level = 0; level < n && read; level++)
		{
			const int size[2] = {q_max (glt->width >> level, 1), q_max (glt->height >> level, 1)};
			const size_t bytes = (size_t) size[0] * size[1] * 4;
			size_t i;
			read = TexMgr_ReadLevel (glt, level, 0, buffer);
			if (!read)
				break;
			for (i = 0; i < sizeof (size); i++)
				h = (h ^ ((const byte *) size)[i]) * 1099511628211ull;
			for (i = 0; i < bytes; i++)
				h = (h ^ buffer[i]) * 1099511628211ull;
		}
		VR_HeapFree (buffer);
		if (!read) // (said, and left out)
			continue;
		if (list)
			Con_Printf ("  %s: %d levels %016llx sampler %d\n", glt->name, n, h, TexMgr_SamplerOf (glt));
		sum += h;
		textures++;
		levels += n;
	}
	Con_Printf ("vr_tex_upload_check: %d textures, %d levels, texels %016llx; %d images made, %d written again in place\n",
		textures, levels, sum, texmgr_upload.images, texmgr_upload.inplace);
}
