// QVR (splitprof): a texture's other images kept aside, keyed, to be swapped back in without an upload.
// gl_texmgr.c includes this file after its statics (one translation unit: the same statics). Not compiled on its own
// (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).
//
// Splitscreen seats each have their own iron sights' colour (vr_sights.cpp: VR_SightsApply before each seat's view):
// the sighted weapons' skins were uploaded again at every seat's pass, two passes a frame with 2 seats, some 44
// textures each (their palette, edge fill, normal maps read from the disk cache, mips): ~13 ms a frame (360 fps in single
// player down to 56). TexMgr_SwapImagesNamed keeps each texture's image for the colour it leaves (its key) and takes
// back the one for the colour it goes to: an upload only the first time a colour is seen. Any other reload of the texture,
// its filtering changed, its freeing or the GL objects' deletion (vid_restart) drop what it kept aside.

#define TEXVARIANTS 256 // images kept aside in all (2-4 seats: 1-3 other colours of each sighted skin)
#define TEXVARIANTS_EACH 3 // at most this many of one texture: one for each other seat's colour (MAX_SPLITSEATS - 1)

typedef struct
{
	gltexture_t		*glt; // NULL: a free slot
	unsigned int	key;
	unsigned int	stamp; // when it was kept aside (the oldest of a texture's goes first)
	GLuint			texnum;
	GLuint64		bindless_handle;
	unsigned short	width, height;
	textureflags_t	flags;
	byte			normalmap_kind;
	float			puddles[4]; // (normalmap_puddles)
} texvariant_t;

// (all seat-shared: the one texture manager's, every seat's images in it)
static texvariant_t	texmgr_variants[TEXVARIANTS]; // seat-shared: the texture manager's (every seat's colours' images)
static int			texmgr_variantcount; // seat-shared: slots in use
static unsigned int	texmgr_variantstamp; // seat-shared: the texture manager's
static unsigned int	texmgr_variantkey[MAX_GLTEXTURES]; // seat-shared: the key of the image each texture holds now (0: none known)
static qboolean		texmgr_variantreload; // seat-shared: TexMgr_SwapImagesNamed's own upload (what it keeps aside stays)
static unsigned int	texmgr_variantuploads, texmgr_variantswaps; // seat-shared: (TexMgr_VariantStats: the uploads made, the images swapped back)

// TexMgr_SwapImagesNamed's textures (those its prefixes name), found again when a texture is made or freed
#define TEXSWAPLIST 512
static gltexture_t		*texmgr_swaplist[TEXSWAPLIST]; // seat-shared: the texture manager's
static int				texmgr_swapnum; // seat-shared: (the same)
static const char *const *texmgr_swapprefixes; // seat-shared: the prefixes it was found for
static int				texmgr_swapcount; // seat-shared: numgltextures then
static unsigned int		texmgr_swapfrees; // seat-shared: texmgr_frees then

static void GL_DeleteTexture (gltexture_t *texture);

static void TexMgr_VariantDelete (texvariant_t *v)
{
	if (v->bindless_handle)
		GL_MakeTextureHandleNonResidentARBFunc (v->bindless_handle);
	if (v->texnum)
		GL_DeleteNativeTexture (v->texnum);
	memset (v, 0, sizeof (*v));
	texmgr_variantcount--;
}

// Everything kept aside for `glt` dropped (it is freed, uploaded again another way, or its filtering changed).
static void TexMgr_VariantsDrop (gltexture_t *glt)
{
	int i;
	for (i = 0; i < TEXVARIANTS && texmgr_variantcount > 0; i++)
		if (texmgr_variants[i].glt == glt)
			TexMgr_VariantDelete (&texmgr_variants[i]);
}

// All of them dropped, no image's key known (the GL objects deleted: vid_restart).
static void TexMgr_VariantsDropAll (void)
{
	int i;
	for (i = 0; i < TEXVARIANTS && texmgr_variantcount > 0; i++)
		if (texmgr_variants[i].glt)
			TexMgr_VariantDelete (&texmgr_variants[i]);
	memset (texmgr_variantkey, 0, sizeof (texmgr_variantkey));
}

// glt's image kept aside under its key (deleted when its key is unknown), glt left without one.
static void TexMgr_VariantStash (gltexture_t *glt)
{
	unsigned int key = texmgr_variantkey[glt - gltextures_base];
	texvariant_t *slot = NULL, *oldest = NULL, *v;
	int i, mine = 0;
	if (!key || !glt->texnum)
	{
		GL_DeleteTexture (glt);
		return;
	}
	for (i = 0; i < TEXVARIANTS; i++)
	{
		v = &texmgr_variants[i];
		if (!v->glt)
		{
			if (!slot)
				slot = v;
			continue;
		}
		if (v->glt == glt)
		{
			mine++;
			if (!oldest || v->stamp - oldest->stamp > 0x80000000u) // (wrapping: the earlier stamp)
				oldest = v;
		}
	}
	if (mine >= TEXVARIANTS_EACH || !slot)
	{
		if (!oldest) // the pool full of other textures': this one isn't kept
		{
			GL_DeleteTexture (glt);
			return;
		}
		TexMgr_VariantDelete (oldest);
		slot = oldest;
	}
	slot->glt = glt;
	slot->key = key;
	slot->stamp = ++texmgr_variantstamp;
	slot->texnum = glt->texnum;
	slot->bindless_handle = glt->bindless_handle;
	slot->width = glt->width;
	slot->height = glt->height;
	slot->flags = glt->flags;
	slot->normalmap_kind = normalmap_kind[glt - gltextures_base];
	memcpy (slot->puddles, normalmap_puddles[glt - gltextures_base], sizeof (slot->puddles));
	texmgr_variantcount++;
	glt->texnum = 0;
	glt->bindless_handle = 0;
	texmgr_variantkey[glt - gltextures_base] = 0;
}

// glt's image for `key` taken out of the pool into `out` if one was kept aside (before the image glt leaves is kept
// aside: with 4 seats its 3 others fill its share, and the one wanted would go first).
static qboolean TexMgr_VariantPop (gltexture_t *glt, unsigned int key, texvariant_t *out)
{
	int i;
	for (i = 0; i < TEXVARIANTS; i++)
	{
		texvariant_t *v = &texmgr_variants[i];
		if (v->glt != glt || v->key != key)
			continue;
		*out = *v;
		memset (v, 0, sizeof (*v));
		texmgr_variantcount--;
		return true;
	}
	return false;
}

// That image glt's (it has none: TexMgr_VariantStash took it).
static void TexMgr_VariantApply (gltexture_t *glt, const texvariant_t *v)
{
	glt->texnum = v->texnum;
	glt->bindless_handle = v->bindless_handle;
	glt->width = v->width;
	glt->height = v->height;
	glt->flags = v->flags;
	normalmap_kind[glt - gltextures_base] = v->normalmap_kind;
	memcpy (normalmap_puddles[glt - gltextures_base], v->puddles, sizeof (v->puddles));
	texmgr_variantkey[glt - gltextures_base] = v->key;
}

// (vr_seat_opts_test) the uploads TexMgr_SwapImagesNamed made and the images it swapped back in so far; the images kept
// aside now, and the textures whose image has a key (each sighted skin, once a seat's pass gave it its colour).
void TexMgr_VariantStats (unsigned int *uploads, unsigned int *swaps, int *kept, int *keyed)
{
	int i;
	*uploads = texmgr_variantuploads;
	*swaps = texmgr_variantswaps;
	*kept = texmgr_variantcount;
	*keyed = 0;
	for (i = 0; i < MAX_GLTEXTURES; i++)
		*keyed += texmgr_variantkey[i] != 0;
}

// (vr_seat_mixed_test, sightmixed) the RGBA bytes of image `texnum` of glt (the one it holds, or one kept aside for it)
// into `out` (`size` bytes at most), its size in *w, *h; false when glt has no such image or it doesn't fit.
qboolean TexMgr_VariantRead (gltexture_t *glt, unsigned int texnum, byte *out, int size, int *w, int *h)
{
	GLint gw = 0, gh = 0;
	int i;
	qboolean known = texnum && glt->texnum == texnum;
	for (i = 0; i < TEXVARIANTS && !known; i++)
		known = texmgr_variants[i].glt == glt && texmgr_variants[i].texnum == texnum;
	if (!known || glt->target != GL_TEXTURE_2D)
		return false;
	GL_BindNative (GL_TEXTURE0, GL_TEXTURE_2D, texnum);
	glGetTexLevelParameteriv (GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &gw);
	glGetTexLevelParameteriv (GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &gh);
	*w = gw;
	*h = gh;
	if (gw <= 0 || gh <= 0 || gw * gh * 4 > size)
		return false;
	VR_GLGetTexImage (GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, out); // (its ES form under -glescompat)
	return true;
}
