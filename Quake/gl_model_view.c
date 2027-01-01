/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// models.c -- model loading and caching

// models are the only shared resource between a client and server running
// on the same machine.

// Local presentation for gl_model.c. Upload before releasing the file that owns the source pixels.
#include "q_stdinc.h"
#include <ctype.h>
#include "sys.h"
#include "q_limits.h"
#include "common.h"
#include "zone.h"
#include "strl_fn.h"
#include "console.h"
#include "client.h"
#include "gl_model_view.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "image.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_modelmetadata.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_render.h"

#ifndef MOD_STEP
#define MOD_STEP(what, statement) do { VR_TRACY_SCOPE (what); statement; } while (0)
#endif

static void TranslateSkins (void)
{
	const clientseat_t *seat = CL_SeatNetOf (CL_SeatIndex ());
	if (seat->cstatic.state == ca_connected && seat->cstatic.signon == SIGNONS)
		for (int i = 0; i < seat->cstate.maxclients; i++)
			R_TranslateNewPlayerSkin (i);
}

static void PrefetchTextures (qmodel_t *loadmodel, dmiptexlump_t *m, int nummiptex)
{
	char mapname[MAX_OSPATH];
	miptex_t *mt;
	int i;
	char (*names)[17] = (char (*)[17]) VR_HeapMalloc (nummiptex * sizeof (*names));
	const char **namelist = (const char **) VR_HeapMalloc (nummiptex * sizeof (*namelist));
	int *kinds = (int *) VR_HeapMalloc (nummiptex * sizeof (*kinds));
	for (i=0 ; i<nummiptex ; i++)
	{
		int ofs = LittleLong (m->dataofs[i]);
		names[i][0] = 0;
		namelist[i] = names[i];
		kinds[i] = 0;
		if (ofs == -1)
			continue;
		mt = (miptex_t *)((byte *)m + ofs);
		if (!LittleLong (mt->width) || !LittleLong (mt->height))
			continue;
		memcpy (names[i], mt->name, 16);
		names[i][16] = 0;
		if (names[i][0])
		{
			int type = Mod_TextureTypeFromName (names[i]);
			kinds[i] = type == TEXTYPE_SKY ? 0 : TEXTYPE_ISLIQUID (type) ? 1 : 2;
		}
	}
	COM_StripExtension (loadmodel->name + 5, mapname, sizeof(mapname));
	MOD_STEP ("textures: prefetch begin", VR_TexturePrefetchBegin (mapname, namelist, kinds, nummiptex));
	VR_HeapFree (kinds);
	VR_HeapFree (namelist);
	VR_HeapFree (names);
}

static void UploadTexture (qmodel_t *loadmodel, texture_t *tx, int pixels, const char *source, size_t fileOffset)
{
	char texturename[64], filename[MAX_OSPATH], mapname[MAX_OSPATH];
	int mark, fwidth, fheight;
	byte *data;
	enum srcformat fmt;
	src_offset_t offset = (src_offset_t)fileOffset;
	if (!source)
	{
		VR_MapTexFill (loadmodel->name, tx->name, tx->width, tx->height, (byte *)(tx+1));
		source = "";
		offset = (src_offset_t)(tx+1);
	}
	int tweakscope = TexMgr_SetTweakScope (VR_TexTweakId (tx->name)); // QVR (textweaks): the textures made for it take its look
	if (tx->type == TEXTYPE_SKY)
	{
		if (loadmodel->bspversion == BSPVERSION_QUAKE64)
			Sky_LoadTextureQ64 (loadmodel, tx);
		else
			Sky_LoadTexture (loadmodel, tx);
	}
	else if (TEXTYPE_ISLIQUID (tx->type))
	{
		//external textures -- first look in "textures/mapname/" then look in "textures/"
		mark = Hunk_LowMark();
		COM_StripExtension (loadmodel->name + 5, mapname, sizeof(mapname));
		q_snprintf (filename, sizeof(filename), "textures/%s/#%s", mapname, tx->name+1); //this also replaces the '*' with a '#'
		data = Image_LoadImage (filename, &fwidth, &fheight, &fmt);
		if (!data)
		{
			q_snprintf (filename, sizeof(filename), "textures/#%s", tx->name+1);
			data = Image_LoadImage (filename, &fwidth, &fheight, &fmt);
		}

		//now load whatever we found
		if (data) //load external image
		{
			q_strlcpy (texturename, filename, sizeof(texturename));
			tx->gltexture = TexMgr_LoadImage (loadmodel, texturename, fwidth, fheight,
				fmt, data, filename, 0, TEXPREF_MIPMAP | TEXPREF_BINDLESS);
		}
		else // QVR: the BSP texture (source and offset above, including the stripped case)
		{
			q_snprintf (texturename, sizeof(texturename), "%s:%s", loadmodel->name, tx->name);
			tx->gltexture = TexMgr_LoadImage (loadmodel, texturename, tx->width, tx->height, // QVR: source and offset above
				SRC_INDEXED, (byte *)(tx+1), source, offset, TEXPREF_MIPMAP | TEXPREF_BINDLESS);
		}
	}
	else //regular texture
	{
		int	extraflags = TEXPREF_BINDLESS;
		if (tx->type == TEXTYPE_CUTOUT)
			extraflags |= TEXPREF_ALPHA | TEXPREF_UNCOMPRESSED;

		//external textures -- first look in "textures/mapname/" then look in "textures/"
		mark = Hunk_LowMark ();
		COM_StripExtension (loadmodel->name + 5, mapname, sizeof(mapname));
		q_snprintf (filename, sizeof(filename), "textures/%s/%s", mapname, tx->name);
		data = Image_LoadImage (filename, &fwidth, &fheight, &fmt);
		if (!data)
		{
			q_snprintf (filename, sizeof(filename), "textures/%s", tx->name);
			data = Image_LoadImage (filename, &fwidth, &fheight, &fmt);
		}

		//now load whatever we found
		if (data) //load external image
		{
			char filename2[MAX_OSPATH];
			int extmaps; MOD_STEP ("texture: external pack's maps found", extmaps = VR_ExtMapsPrepare (loadmodel, tx->name, data, fmt, fwidth, fheight)); // QVR: an external pack's maps fit it (vr/vr_extmaps.cpp)
			byte *pristine = VR_NormalMapSource (data, fmt, fwidth, fheight); // QVR: the upload mipmaps an RGBA image in place: the normal map needs it whole
			tx->gltexture = TexMgr_LoadImage (loadmodel, filename, fwidth, fheight,
				fmt, data, filename, 0, TEXPREF_MIPMAP | extraflags );
			MOD_STEP ("texture: normal map (companion, authored or made)", VR_LoadNormalMap (tx->gltexture, filename, NULL, pristine, fmt, tx->width, NORMALMAP_HEIGHTS)); // QVR

			//now try to load glow/luma image from the same place
			Hunk_FreeToLowMark (mark);
			q_snprintf (filename2, sizeof(filename2), "%s_glow", filename);
			data = Image_LoadImage (filename2, &fwidth, &fheight, &fmt);
			if (!data)
			{
				q_snprintf (filename2, sizeof(filename2), "%s_luma", filename);
				data = Image_LoadImage (filename2, &fwidth, &fheight, &fmt);
			}

			if (data)
				tx->fullbright = TexMgr_LoadImage (loadmodel, filename2, fwidth, fheight,
					fmt, data, filename2, 0, TEXPREF_MIPMAP | extraflags );
			Hunk_FreeToLowMark (mark);
			if (extmaps) // QVR: its normal, specular and (if it has none) glow maps
				MOD_STEP ("texture: external pack's maps attached", VR_ExtMapsAttach (tx, loadmodel, tx->fullbright != NULL));
		}
		else //use the texture from the bsp file
		{
			qboolean fullbrights = Mod_CheckFullbrights ((byte *)(tx+1), pixels); // QVR: kept for the external maps
			int extmaps; MOD_STEP ("texture: external pack's maps found", extmaps = VR_ExtMapsPrepare (loadmodel, tx->name, (byte *)(tx+1), SRC_INDEXED, tx->width, tx->height)); // QVR: before the normal map (vr_pbr asks whether the pack's is complete)
			q_snprintf (texturename, sizeof(texturename), "%s:%s", loadmodel->name, tx->name);
			if (fullbrights) // QVR: was Mod_CheckFullbrights ((byte *)(tx+1), pixels): computed above, kept for the external maps
			{
				if (tx->type != TEXTYPE_CUTOUT)
				{
					tx->gltexture = TexMgr_LoadImage (loadmodel, texturename, tx->width, tx->height,
						SRC_INDEXED, (byte *)(tx+1), source, offset, TEXPREF_MIPMAP | TEXPREF_ALPHABRIGHT | extraflags); // QVR: source
				}
				else
				{
					tx->gltexture = TexMgr_LoadImage (loadmodel, texturename, tx->width, tx->height,
						SRC_INDEXED, (byte *)(tx+1), source, offset, TEXPREF_MIPMAP | TEXPREF_NOBRIGHT | extraflags); // QVR: source
					q_snprintf (texturename, sizeof(texturename), "%s:%s_glow", loadmodel->name, tx->name);
					tx->fullbright = TexMgr_LoadImage (loadmodel, texturename, tx->width, tx->height,
						SRC_INDEXED, (byte *)(tx+1), source, offset, TEXPREF_MIPMAP | TEXPREF_FULLBRIGHT | extraflags); // QVR: source
				}
			}
			else
			{
				tx->gltexture = TexMgr_LoadImage (loadmodel, texturename, tx->width, tx->height,
					SRC_INDEXED, (byte *)(tx+1), source, offset, TEXPREF_MIPMAP | extraflags); // QVR: source
			}
			// QVR BEGIN: a made map's heights only if drawn smooth (the shifts would bend its texels), but for the
			// ammo and health boxes (the expansions' have no replacement textures), whose depth is a texel or
			// two (else marked flat: only the wet ground's water reads them, VR_PuddleHeights); authored and companion maps keep theirs. Authored _norm/_bump files beside the texture's
			// name only with content companions on (vr_pbr; off: the made map alone, no lookups, as before)
			q_snprintf (filename, sizeof(filename), "textures/%s/%s", mapname, tx->name); // QVR
			q_snprintf (texturename, sizeof(texturename), "textures/%s", tx->name); // QVR
			MOD_STEP ("texture: normal map (companion, authored or made)", VR_LoadNormalMap (tx->gltexture, VR_PBREnabled () ? filename : NULL, VR_PBREnabled () ? texturename : NULL,
				(byte *)(tx+1), SRC_INDEXED, tx->width,
				TexMgr_IndexedSmooth () || VR_ModelHasTrait (loadmodel, VR_MODEL_TRAIT_AmmoBoxInsensitive) ? NORMALMAP_HEIGHTS : VR_PuddleHeights ()));
			if (extmaps) // QVR: an external pack's maps (vr/vr_extmaps.cpp)
				MOD_STEP ("texture: external pack's maps attached", VR_ExtMapsAttach (tx, loadmodel, fullbrights));
			// QVR END
		}
		Hunk_FreeToLowMark (mark);
	}
	TexMgr_SetTweakScope (tweakscope); // QVR (textweaks)
}

static qboolean NoVis (void)
{
	return r_novis.value != 0.f;
}

static qboolean
nameInList(const char *list, const char *name)
{
	const char *s;
	char tmp[MAX_QPATH];
	int i;

	s = list;

	while (*s)
	{
		// make a copy until the next comma or end of string
		i = 0;
		while (*s && *s != ',')
		{
			if (i < MAX_QPATH - 1)
				tmp[i++] = *s;
			s++;
		}
		tmp[i] = '\0';
		//compare it to the model name
		if (!strcmp(name, tmp))
		{
			return true;
		}
		//search forwards to the next comma or end of string
		while (*s && *s == ',')
			s++;
	}
	return false;
}


static void ModelFlags (qmodel_t *mod)
{
	extern cvar_t r_nolerp_list, r_noshadow_list;
	// nolerp flag
	if (nameInList(r_nolerp_list.string, mod->name))
		mod->flags |= MOD_NOLERP;

	// noshadow flag
	if (nameInList(r_noshadow_list.string, mod->name))
		mod->flags |= MOD_NOSHADOW;

}

static void UploadSprite (qmodel_t *loadmodel, mspriteframe_t *pspriteframe, int framenum, byte *pixels, const byte *base)
{
	char name[64];
	src_offset_t offset;
	const int width = pspriteframe->width, height = pspriteframe->height;
	//johnfitz -- image might be padded
	pspriteframe->smax = (float)width/(float)TexMgr_PadConditional(width);
	pspriteframe->tmax = (float)height/(float)TexMgr_PadConditional(height);
	//johnfitz

	q_snprintf (name, sizeof(name), "%s:frame%i", loadmodel->name, framenum);
	offset = (src_offset_t)(pixels - base); //johnfitz
	pspriteframe->gltexture =
		TexMgr_LoadImage (loadmodel, name, width, height, SRC_INDEXED,
				  pixels, loadmodel->name, offset,
				  TEXPREF_PAD | TEXPREF_ALPHA | TEXPREF_NOPICMIP); //johnfitz -- TexMgr
}

// QVR BEGIN: Mod_SharedSkins (startupfast2)
/*
=================
Mod_SharedSkins -- QVR: the loaded model whose skins are the loading one's (VR_SharedSkinsSource: an armed humanoid's
plate, made from vragarmor.mdl's file; a monster's cut limb), when its skins match in number, size and kind: its textures
(and their normal maps) serve instead of uploading the same ones again; else NULL. The textures stay its own: freed
with it (Mod_ReloadAliasModel reloads the models sharing them).
=================
*/
static const aliashdr_t *Mod_SharedSkins (qmodel_t *loadmodel, qmodel_t *loadskinsource, const aliashdr_t *pheader)
{
	const aliashdr_t *src;
	const int numskins = pheader->numskins;
	int i;

	VR_SkinsBegin ();
	if (!loadskinsource || loadskinsource == loadmodel || loadskinsource->needload || loadskinsource->type != mod_alias ||
		(loadskinsource->flags & MF_HOLEY) != (loadmodel->flags & MF_HOLEY))
		return NULL;
	src = (const aliashdr_t *) Cache_Check (&loadskinsource->cache);
	if (!src || src->numskins != numskins || src->skinwidth != pheader->skinwidth || src->skinheight != pheader->skinheight)
		return NULL;
	for (i = 0; i < numskins; i++)
		if (!src->gltextures[i][0] || src->gltextures[i][0]->owner != loadskinsource)
			return NULL;
	return src;
}
// QVR END


static void UploadSkin (qmodel_t *model, aliashdr_t *hdr, const aliashdr_t *shared,
                        int i, int frame, byte *pixels, size_t offset)
{
	char name[MAX_QPATH], glow[MAX_QPATH];
	const int w = hdr->skinwidth, h = hdr->skinheight;
	const int slot = frame < 0 ? 0 : frame & 3;
	const unsigned flags = TEXPREF_PAD | ((model->flags & MF_HOLEY) ? TEXPREF_ALPHA | TEXPREF_UNCOMPRESSED : 0);
	gltexture_t **base = hdr->gltextures[i], **fb = hdr->fbtextures[i];
	if (shared)
	{
		memcpy (base, shared->gltextures[i], sizeof (hdr->gltextures[i]));
		memcpy (fb, shared->fbtextures[i], sizeof (hdr->fbtextures[i]));
		return;
	}
	if (frame < 0)
		q_snprintf (name, sizeof (name), "%s:frame%i", model->name, i);
	else
		q_snprintf (name, sizeof (name), "%s:frame%i_%i", model->name, i, frame);

	const qboolean bright = Mod_CheckFullbrights (pixels, w*h);
	const qboolean split = bright && (flags & TEXPREF_ALPHA);
	const unsigned extra = !bright ? 0 : split ? TEXPREF_NOBRIGHT : TEXPREF_ALPHABRIGHT;
	base[slot] = TexMgr_LoadImage (model, name, w, h, SRC_INDEXED, pixels, model->name, offset, flags | extra);
	fb[slot] = NULL;
	if (split)
	{
		q_snprintf (glow, sizeof (glow), "%s_glow", name);
		fb[slot] = TexMgr_LoadImage (model, glow, w, h, SRC_INDEXED, pixels, model->name, offset, flags | TEXPREF_FULLBRIGHT);
	}
	VR_ExternalSkin (model, hdr, &base[slot], &fb[slot], flags, pixels, w*h, offset, i, frame);
	if (frame < 0)
	{
		base[3] = base[2] = base[1] = base[0];
		fb[3] = fb[2] = fb[1] = fb[0];
	}
}

#include "vr/iw/gl_model_skins.c"

static qmodel_t *SkinOwner (const aliashdr_t *hdr)
{
	return hdr->gltextures[0][0] ? hdr->gltextures[0][0]->owner : NULL;
}

// QVR (modknown): the players' coloured skins first: the player's model owns them and playertextures points at them
// (made again with the next map's colours)
static void ReleaseOwnersTextures (qboolean (*match) (const qmodel_t *owner))
{
	R_FreePlayerTextures ();
	TexMgr_FreeTexturesForOwners (match);
}

const model_view_t gl_model_view = {
	.skinOwner = SkinOwner,
	.md5Skins = Mod_LoadMD5Skins,
	.md3Skins = Mod_LoadMD3Skins,
	.skin = UploadSkin,
	.beginSkins = Mod_SharedSkins,
	.skinNormals = VR_LoadSkinNormalMaps,
	.skinEdges = VR_SkinEdgesModel,
	.padSkin = TexMgr_PadConditional,
	.gloveShells = VR_ModelReplacementExtend,
	.synthetic = VR_SyntheticModel,
	.skinSource = VR_SharedSkinsSource,
	.sprite = UploadSprite,
	.modelFlags = ModelFlags,
	.noVis = NoVis,
	.pump = VR_LoadPump,
	.uploadMesh = RMesh_LoadVertexBuffer,
	.releaseBuffers = RMesh_DeleteVertexBuffers,
	.releaseBuffer = RMesh_DeleteVertexBuffer,
	.releaseTextures = TexMgr_FreeTexturesForOwner,
	.releaseOwnersTextures = ReleaseOwnersTextures,
	.translateSkins = TranslateSkins,
	.prefetch = PrefetchTextures,
	.upload = UploadTexture,
	.endPrefetch = VR_TexturePrefetchEnd,
	.animate = VR_AnimSurfaces,
	.clamp = VR_ItemTextureClamp,
};
