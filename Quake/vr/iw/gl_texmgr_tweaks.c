// QVR: a map texture's look baked into its texels (textweaks; vr/vr_textweaks.hpp).
// Wholly Quake VR's, a block of gl_texmgr.c, which includes this file after TexMgr_ReloadImage (it uses its statics).
// Not compiled on its own (Quake/vr/iw/README.md).
//
// Each texture made while Mod_LoadTextures loads a map texture (the texture, its fullbright image, its normal maps, the
// sky's two layers) is tagged with that texture's number (texmgr_tweak; 0: any other). The upload asks for the number's
// look: the colours in TexMgr_LoadImage32, the normal map's slopes and heights in TexMgr_Upload32.

/*
================
TexMgr_SetTweakScope -- QVR (textweaks): the textures made from now on are tagged `id` (0: none); returns the last one
================
*/
int TexMgr_SetTweakScope (int id)
{
	int was = texmgr_tweakscope;
	texmgr_tweakscope = id;
	return was;
}

/*
================
TexMgr_TweakOf -- QVR (textweaks): a texture's tag (0: none)
================
*/
int TexMgr_TweakOf (const gltexture_t *glt)
{
	return glt && gltextures_base ? texmgr_tweak[glt - gltextures_base] : 0;
}

/*
================
TexMgr_TweakOwnNormalMap -- QVR (textweaks): `base`'s normal map its own, so that its relief can change alone: an authored
file's map may serve several textures (TexMgr_ShareNormalMap). A shared one is copied (not uploaded yet: the caller does)
================
*/
static void TexMgr_TweakOwnNormalMap (gltexture_t *base, int id)
{
	gltexture_t *nm = normalmap_of[base - gltextures_base], *own, *glt, *other = NULL;
	char name[sizeof (nm->name)];

	if (!nm)
		return;
	for (glt = active_gltextures; glt && !other; glt = glt->next)
		if (normalmap_of[glt - gltextures_base] == nm && texmgr_tweak[glt - gltextures_base] != id)
			other = glt;
	if (!other)
	{
		texmgr_tweak[nm - gltextures_base] = (unsigned short) id;
		return;
	}
	if (texmgr_tweak[nm - gltextures_base] == id)
		texmgr_tweak[nm - gltextures_base] = texmgr_tweak[other - gltextures_base]; // (the others': their reliefs are alike)
	if (numgltextures >= MAX_GLTEXTURES)
		return;
	own = TexMgr_NewTexture (); // (its name's the new one's, its tag `id` below)
	q_strlcpy (name, nm->name, sizeof (name));
	own->owner = nm->owner;
	own->target = nm->target;
	q_strlcpy (own->name, name, sizeof (own->name));
	own->width = own->source_width = nm->source_width;
	own->height = own->source_height = nm->source_height;
	own->depth = nm->depth;
	own->compression = nm->compression;
	own->flags = nm->flags;
	own->shirt = own->pants = -1;
	q_strlcpy (own->source_file, nm->source_file, sizeof (own->source_file));
	own->source_offset = nm->source_offset;
	own->source_format = nm->source_format;
	own->source_crc = nm->source_crc;
	own->bindless_handle = 0;
	normalmap_kind[own - gltextures_base] = normalmap_kind[nm - gltextures_base];
	normalmap_worldwidth[own - gltextures_base] = normalmap_worldwidth[nm - gltextures_base];
	normalmap_generated[own - gltextures_base] = normalmap_generated[nm - gltextures_base];
	memcpy (normalmap_puddles[own - gltextures_base], normalmap_puddles[nm - gltextures_base], sizeof (normalmap_puddles[0])); // (until its own upload)
	texmgr_tweak[own - gltextures_base] = (unsigned short) id;
	normalmap_of[base - gltextures_base] = own;
}

/*
================
TexMgr_RebakeTweak -- QVR (textweaks): the textures tagged `id` uploaded again with their new look, in place (the same
GL texture and bindless handle: nothing that holds them changes): their colours, their normal maps, or both
================
*/
void TexMgr_RebakeTweak (int id, qboolean colours, qboolean relief)
{
	gltexture_t *glt;

	if (!id || isDedicated || !gltextures_base)
		return;
	VR_LoadJobsJoin (); // (a normal map on a job uploaded first)
	in_reload_images = true; // no texture freed under the walks (see TexMgr_ReloadImages)
	if (relief)
		for (glt = active_gltextures; glt; glt = glt->next) // (one made on the way goes in front: not met)
			if (texmgr_tweak[glt - gltextures_base] == id && normalmap_kind[glt - gltextures_base] == NORMALMAP_NONE)
				TexMgr_TweakOwnNormalMap (glt, id);
	for (glt = active_gltextures; glt; glt = glt->next)
	{
		qboolean normalmap = normalmap_kind[glt - gltextures_base] != NORMALMAP_NONE;
		if (texmgr_tweak[glt - gltextures_base] != id || !(normalmap ? relief : colours))
			continue;
		texmgr_inplace = true;
		TexMgr_ReloadImage (glt, -1, -1);
		texmgr_inplace = false;
		VR_WorldArraysTexture (glt); // (the bound path's array copy: vr/vr_worldarrays.cpp)
	}
	in_reload_images = false;
}
