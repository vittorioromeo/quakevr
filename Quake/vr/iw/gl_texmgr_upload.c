// QVR: how TexMgr_Upload32 hands a 2D texture's levels to the GL (vr_tex_upload; ROUND26 "texupload").
// Wholly Quake VR's, a block of gl_texmgr.c, which includes this file before GL_TexImage (it uses its statics:
// active_gltextures, GL_DeleteTexture, GL_Bind). Not compiled on its own (Quake/vr/iw/README.md).
//
// 0: glTexImage2D a level (Ironwail's way: each call may make the driver resize the texture's storage).
// 1: one glTexStorage2D (the whole chain at once, immutable), then glTexSubImage2D a level.
// 2: as 1, the levels copied into a pixel buffer object as they are made, all sent from it at the texture's end.
// The same texels and the same sampling either way (vr_tex_upload_check reads every level back). An immutable texture
// can't be specified again: one met again (a reused name) gets a new name first; every reload path (gamma, colours,
// vid_restart, gl_compress_textures) already deletes the old name and makes a new one.

#define TEXUPLOAD_MAXLEVELS 32

typedef struct
{
	int		mode;		// this texture's: 0 glTexImage2D, 1 storage + glTexSubImage2D, 2 storage + the buffer
	GLuint	pbo;		// mode 2's pixel buffer (kept between textures; orphaned at each)
	byte	*mapped;	// ... mapped while a texture's levels are copied in
	size_t	size, used;
	int		count;		// ... the levels copied in
	struct { int level, w, h; size_t offset; } levels[TEXUPLOAD_MAXLEVELS];
	double	gl;			// seconds in the GL's calls for this texture (vr_startup_times)
	int		storage, buffered, plain; // the session's textures each way (vr_tex_upload_check)
	int		renamed;	// ... of them met immutable already: given a new name (vr_tex_upload_check)
} texupload_t;

static texupload_t texmgr_upload; // seat-shared: the texture manager's (one GL context, the main thread)

/*
================
TexMgr_StorageFormat -- QVR: the sized format glTexStorage2D takes for an upload's internal format (the one the
driver picks for the unsized ones); 0: none (a compressed format: uploaded the old way)
================
*/
static GLenum TexMgr_StorageFormat (GLint internalformat)
{
	switch (internalformat)
	{
	case GL_RGB:	return GL_RGB8;
	case GL_RGBA:	return GL_RGBA8;
	case GL_RGB8:
	case GL_RGBA8:
	case GL_RG8:	return (GLenum) internalformat;
	default:		return 0;
	}
}

/*
================
TexMgr_UploadBegin -- QVR: TexMgr_Upload32's texture (bound, its size final) about to be uploaded: its storage made
at once (vr_tex_upload 1, 2), the buffer mapped (2)
================
*/
static void TexMgr_UploadBegin (gltexture_t *glt, GLint internalformat)
{
	texupload_t *u = &texmgr_upload;
	GLenum sized = TexMgr_StorageFormat (internalformat);
	int levels = 1, w = glt->width, h = glt->height;
	GLint immutable = 0;
	double t = Sys_DoubleTime ();

	u->mode = glt->target == GL_TEXTURE_2D && sized ? CLAMP (0, VR_TexUploadMode (), 2) : 0;
	u->gl = 0.0;
	u->count = 0;
	u->used = 0;
	// A name met again (TEXPREF_OVERWRITE's reuse: the scrap, a changed CRC) made immutable earlier: a new one, in every
	// way (vr_tex_upload 0's glTexImage2D on it failed: the scrap kept its old texels after a switch from 1 to 0;
	// ROUND26 "tqcheck"). Callers make its bindless handle after. Asked only once a texture was made immutable.
	if (glt->target == GL_TEXTURE_2D && (u->storage || u->buffered))
	{
		glGetTexParameteriv (GL_TEXTURE_2D, GL_TEXTURE_IMMUTABLE_FORMAT, &immutable);
		if (immutable)
		{
			GL_DeleteTexture (glt);
			glGenTextures (1, &glt->texnum);
			u->renamed++;
			GL_Bind (GL_TEXTURE0, glt);
		}
	}
	if (!u->mode)
	{
		u->plain++;
		u->gl += Sys_DoubleTime () - t;
		return;
	}
	if (glt->flags & TEXPREF_MIPMAP)
		while (w > 1 || h > 1)
		{
			w = q_max (w >> 1, 1);
			h = q_max (h >> 1, 1);
			levels++;
		}
	GL_TexStorage2DFunc (GL_TEXTURE_2D, levels, sized, glt->width, glt->height);
	if (u->mode == 2)
	{
		size_t total = 0;
		w = glt->width;
		h = glt->height;
		for (;;)
		{
			total += (size_t) w * h * 4;
			if ((w == 1 && h == 1) || !(glt->flags & TEXPREF_MIPMAP))
				break;
			w = q_max (w >> 1, 1);
			h = q_max (h >> 1, 1);
		}
		if (!u->pbo)
			GL_GenBuffersFunc (1, &u->pbo);
		GL_BindBufferFunc (GL_PIXEL_UNPACK_BUFFER, u->pbo);
		GL_BufferDataFunc (GL_PIXEL_UNPACK_BUFFER, (GLsizeiptr) total, NULL, GL_STREAM_DRAW); // (orphaned: the last texture's copy may still be in flight)
		u->mapped = (byte *) GL_MapBufferRangeFunc (GL_PIXEL_UNPACK_BUFFER, 0, (GLsizeiptr) total, GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT);
		GL_BindBufferFunc (GL_PIXEL_UNPACK_BUFFER, 0); // (a mapped buffer stays mapped unbound: other uploads read client memory)
		u->size = total;
		if (!u->mapped)
			u->mode = 1; // (no mapping: straight from memory)
	}
	if (u->mode == 2)
		u->buffered++;
	else
		u->storage++;
	u->gl += Sys_DoubleTime () - t;
}

/*
================
TexMgr_UploadLevel -- QVR: a 2D level of TexMgr_Upload32's texture (GL_TexImage's), the way TexMgr_UploadBegin chose;
false: the old way (glTexImage2D)
================
*/
static qboolean TexMgr_UploadLevel (GLint level, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *pixels)
{
	texupload_t *u = &texmgr_upload;
	size_t bytes = (size_t) width * height * 4;
	if (!u->mode)
		return false;
	if (u->mode == 1 || type != GL_UNSIGNED_BYTE || u->count == TEXUPLOAD_MAXLEVELS || u->used + bytes > u->size)
	{
		glTexSubImage2D (GL_TEXTURE_2D, level, 0, 0, width, height, format, type, pixels);
		return true;
	}
	memcpy (u->mapped + u->used, pixels, bytes);
	u->levels[u->count].level = level;
	u->levels[u->count].w = width;
	u->levels[u->count].h = height;
	u->levels[u->count].offset = u->used;
	u->count++;
	u->used += bytes;
	return true;
}

/*
================
TexMgr_UploadEnd -- QVR: TexMgr_Upload32's texture done: the buffer's levels sent (vr_tex_upload 2); the GL's time
counted (vr_startup_times)
================
*/
static void TexMgr_UploadEnd (void)
{
	texupload_t *u = &texmgr_upload;
	if (u->mode == 2)
	{
		double t = Sys_DoubleTime ();
		int i;
		GL_BindBufferFunc (GL_PIXEL_UNPACK_BUFFER, u->pbo);
		GL_UnmapBufferFunc (GL_PIXEL_UNPACK_BUFFER);
		u->mapped = NULL;
		for (i = 0; i < u->count; i++)
			glTexSubImage2D (GL_TEXTURE_2D, u->levels[i].level, 0, 0, u->levels[i].w, u->levels[i].h, GL_RGBA, GL_UNSIGNED_BYTE, (const GLvoid *) u->levels[i].offset);
		GL_BindBufferFunc (GL_PIXEL_UNPACK_BUFFER, 0);
		u->gl += Sys_DoubleTime () - t;
	}
	u->mode = 0;
	VR_TimeAdd ("textures' uploads (the GL's calls)", u->gl);
}

/*
================
TexMgr_UploadCheck_f -- QVR: vr_tex_upload_check [list]: every 2D texture's levels read back from the GL and hashed
(FNV-1a 64 over its name, each level's size, internal format and texels; an order-free sum), with its sampling state
(its levels' count, base and max level): two runs' sums equal = the same textures. `list`: a line each.
The levels sampling can reach: a texture without TEXPREF_MIPMAP is drawn with a filter without mips (its own or its
bindless sampler's: TexMgr_SetFilterModes), its base level only. The levels a driver reports past it are counted
("unsampled") but not hashed: the Quest's Adreno reports a whole chain of sizes for some mutable textures given only
their level 0 (vr_tex_upload 0: 1708 more levels in e1m1, never specified, never sampled; ROUND26 "tqcheck").
================
*/
extern qboolean scrap_dirty; // (gl_draw.c: the 2D pics' atlas, uploaded at its next draw when changed)
void Scrap_Upload (void);

void TexMgr_UploadCheck_f (void)
{
	gltexture_t *glt;
	qboolean list = Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "list");
	unsigned long long sum = 0, statesum = 0;
	int textures = 0, levels = 0, immutables = 0, unsampled = 0;
	byte *buffer = NULL;
	size_t buffersize = 0;
	int mark;

	// What will be drawn: the skins' normal maps made on jobs uploaded, the scrap's new pics sent (its next 2D draw
	// would: a load's wall-clock plaque draws it in one run and not in another; ROUND26 "tqcheck")
	VR_LoadJobsJoin ();
	if (scrap_dirty)
		Scrap_Upload ();
	mark = Hunk_LowMark ();
	for (glt = active_gltextures; glt; glt = glt->next)
	{
		unsigned long long h = 14695981039346656037ull, s = 14695981039346656037ull;
		GLint immutable = 0, base = 0, maxlevel = 0, level, n = 0, format0 = 0, past = 0;
		const char *c;
		if (glt->target != GL_TEXTURE_2D || !glt->texnum)
			continue;
		GL_Bind (GL_TEXTURE0, glt);
		for (c = glt->name; *c; c++)
			h = (h ^ (byte) *c) * 1099511628211ull;
		for (level = 0; level < TEXUPLOAD_MAXLEVELS; level++)
		{
			GLint head[2] = {0, 0}, format = 0;
			GLenum sized;
			size_t bytes, i;
			glGetTexLevelParameteriv (GL_TEXTURE_2D, level, GL_TEXTURE_WIDTH, &head[0]);
			glGetTexLevelParameteriv (GL_TEXTURE_2D, level, GL_TEXTURE_HEIGHT, &head[1]);
			glGetTexLevelParameteriv (GL_TEXTURE_2D, level, GL_TEXTURE_INTERNAL_FORMAT, &format);
			if (head[0] <= 0 || head[1] <= 0)
				break;
			if (level && !(glt->flags & TEXPREF_MIPMAP)) // past the base level of a texture drawn without mips
			{
				past++;
				continue;
			}
			sized = TexMgr_StorageFormat (format); // (the format sampled: an unsized one's sized form, as the storage's)
			if (sized)
				format = (GLint) sized;
			if (!level)
				format0 = format;
			for (i = 0; i < sizeof (format); i++)
				s = (s ^ ((const byte *) &format)[i]) * 1099511628211ull;
			bytes = (size_t) head[0] * head[1] * 4;
			if (bytes > buffersize)
			{
				Hunk_FreeToLowMark (mark);
				buffer = (byte *) Hunk_Alloc (bytes);
				buffersize = bytes;
			}
			VR_GLGetTexImage (GL_TEXTURE_2D, level, GL_RGBA, GL_UNSIGNED_BYTE, buffer);
			for (i = 0; i < sizeof (head); i++)
				h = (h ^ ((const byte *) head)[i]) * 1099511628211ull;
			for (i = 0; i < bytes; i++)
				h = (h ^ buffer[i]) * 1099511628211ull;
			n++;
		}
		glGetTexParameteriv (GL_TEXTURE_2D, GL_TEXTURE_IMMUTABLE_FORMAT, &immutable);
		glGetTexParameteriv (GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, &base);
		glGetTexParameteriv (GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, &maxlevel);
		{
			GLint state[3] = {n, base, maxlevel};
			size_t i;
			for (i = 0; i < sizeof (state); i++)
				s = (s ^ ((const byte *) state)[i]) * 1099511628211ull;
		}
		if (list)
			Con_Printf ("  %s: %d levels %016llx format %04x state %016llx%s%s\n", glt->name, n, h, format0, s,
				immutable ? " (immutable)" : "", past ? va (" (+%d unsampled)", past) : "");
		sum += h;
		statesum += s;
		textures++;
		levels += n;
		unsampled += past;
		immutables += immutable != 0;
	}
	Hunk_FreeToLowMark (mark);
	Con_Printf ("vr_tex_upload_check (vr_tex_upload %d): %d textures, %d levels, texels %016llx, sampling %016llx; "
		"%d immutable; %d unsampled levels not read; uploaded %d plain, %d storage, %d buffered (%d renamed)\n", VR_TexUploadMode (),
		textures, levels, sum, statesum, immutables, unsampled, texmgr_upload.plain, texmgr_upload.storage, texmgr_upload.buffered, texmgr_upload.renamed);
}
