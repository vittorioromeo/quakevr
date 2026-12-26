/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

//gl_texmgr.c -- fitzquake's texture manager. manages opengl texture images

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#ifdef USE_SSE2
#include <emmintrin.h> // (its SSE2 paths)
#endif
#include "cvar.h"
#include "cmd.h"
#include "crc.h"
#include "console.h"
#include "render.h"
#include "view.h"
#include "sbar.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "image.h"
#include "vr/vr_profile.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "SDL_assert.h"
#include "vk/qvk.h"
#include "qvk_programs.h"
#include "vr/vr_tracy.h"
// QVR END
#include "glquake.h"
// QVR BEGIN: includes (the VR modules' C API)
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_palette.h" // QVR: shared CPU palette
#include "vr/vr_api_proto.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END

cvar_t			r_softemu = {"r_softemu", "0", CVAR_ARCHIVE};
cvar_t			r_softemu_metric = {"r_softemu_metric", "-1", CVAR_ARCHIVE};
cvar_t			r_softemu_lightmap_banding = {"r_softemu_lightmap_banding", "-1", CVAR_ARCHIVE};
cvar_t			r_softemu_mdl_warp = {"r_softemu_mdl_warp", "-1", CVAR_ARCHIVE};
cvar_t			r_softemu_dither_screen = {"r_softemu_dither_screen", "1.0", CVAR_ARCHIVE};
cvar_t			r_softemu_dither_texture = {"r_softemu_dither_texture", "1.0", CVAR_ARCHIVE};

static cvar_t	gl_max_size = {"gl_max_size", "0", CVAR_NONE};
static cvar_t	gl_picmip = {"gl_picmip", "0", CVAR_NONE};
cvar_t			gl_lodbias = {"gl_lodbias", "auto", CVAR_ARCHIVE };
cvar_t			gl_texturemode = {"gl_texturemode", "", CVAR_ARCHIVE};
cvar_t			gl_texture_anisotropy = {"gl_texture_anisotropy", "8", CVAR_ARCHIVE};
int				gl_max_texture_size; // QVR: Vulkan

static float	lodbias;
softemu_t		softemu;

// QVR: 16384 (was 4096; full: Sys_Error): models' skins stay loaded for the session, and Quake VR adds a normal map to
// each world texture and skin (vr_limits: the count)
#define	MAX_GLTEXTURES	16384
static int numgltextures;
// QVR BEGIN: the texture count's limits (vr_limits) and the frees counted (vr_render.cpp's skin mask cache)
int TexMgr_Count (void) { return numgltextures; } // QVR (vr_limits)
int TexMgr_Max (void) { return MAX_GLTEXTURES; }
static unsigned int texmgr_frees; // QVR: textures freed so far (vr_render.cpp's skin mask cache)
unsigned int TexMgr_FreeCount (void) { return texmgr_frees; }
// QVR END
static gltexture_t	*active_gltextures, *free_gltextures;
gltexture_t		*notexture, *nulltexture, *whitetexture, *greytexture, *blacktexture;

// QVR BEGIN: normal maps (TexMgr_LoadNormalMap), by the index of a texture in the array of them: a texture's normal map,
// and for a normal map what it is made from (and NORMALMAP_HEIGHTS) and the width of its texture in the world (for its depth).
static gltexture_t	*gltextures_base;
static gltexture_t	*normalmap_of[MAX_GLTEXTURES];
static byte			normalmap_kind[MAX_GLTEXTURES];
static unsigned short	normalmap_worldwidth[MAX_GLTEXTURES];
static float		normalmap_puddles[MAX_GLTEXTURES][4]; // QVR: the water's levels on a world normal map (VR_PuddleLevels); all 0: no heights
static const float	normalmap_nopuddles[4] = {0.f, 0.f, 0.f, 0.f}; // QVR
static byte			normalmap_generated[MAX_GLTEXTURES]; // QVR: its verified generated components (VR_PBRGeneratedFlags), for the draw's strengths
static gltexture_t	*flatnormaltexture;
static unsigned short	texmgr_tweak[MAX_GLTEXTURES]; // seat-shared: the textures are (textweaks: the map texture each was made for, its look's number, 0 none; vr/iw/gl_texmgr_tweaks.c)
static int			texmgr_tweakscope; // seat-shared: ... the textures made now are tagged so
static qboolean		texmgr_inplace; // seat-shared: ... a reload into the texture's own image, its number kept
// QVR END

unsigned int d_8to24table_opaque[256];			//standard palette with alpha 255 for all colors
unsigned int d_8to24table[256];					//standard palette, 255 is transparent
unsigned int d_8to24table_fbright[256];			//fullbright palette, 0-223 are black (for additive blending)
unsigned int d_8to24table_alphabright[256];		//palette with lighting mask in alpha channel (0=fullbright, 255=lit)
unsigned int d_8to24table_fbright_fence[256];	//fullbright palette, for fence textures
unsigned int d_8to24table_nobright[256];		//nobright palette, 224-255 are black (for additive blending)
unsigned int d_8to24table_nobright_fence[256];	//nobright palette, for fence textures
unsigned int d_8to24table_conchars[256];		//conchars palette, 0 and 255 are transparent

uint32_t is_fullbright[256/32];

// QVR BEGIN: Vulkan
/*
================
TexMgr_DeleteImage -- the texture without its image: what this frame has drawn with it still does
================
*/
static void TexMgr_DeleteImage (gltexture_t *glt)
{
	glt->texnum = 0;
	qvk_image_destroy (&glt->image);
}
#include "vr/iw/gl_texmgr_variants.c" // QVR (splitprof): a texture's other images kept aside, swapped back in (TexMgr_SwapImagesNamed)
// QVR END

/*
================================================================================

	COMMANDS

================================================================================
*/

const glmode_t glmodes[NUM_GLMODES] = // (qvk_sampler_settings' filtermode is a place in it) // QVR: Vulkan
{
// QVR BEGIN: Vulkan
	{false,	"GL_NEAREST",					"Classic"},
	{false,	"GL_NEAREST_MIPMAP_NEAREST",	"Classic"},
	{false,	"GL_NEAREST_MIPMAP_LINEAR",		"Classic"},
	{true,	"GL_LINEAR",					"Smooth"},
	{true,	"GL_LINEAR_MIPMAP_NEAREST",		"Smooth"},
	{true,	"GL_LINEAR_MIPMAP_LINEAR",		"Smooth"},
// QVR END
};
static int glmode_idx = 2; /* nearest with linear mips */

texfilter_t gl_texfilter; // QVR: Vulkan
// QVR BEGIN: the texture smoothing as applied (VR_TextureSmoothing)
static int gl_texfilter_smooth; // QVR: VR_TextureSmoothing () as applied

/*
===============
TexMgr_FilterSmooth -- QVR: whether a mipmapped texture is drawn smooth whatever gl_texturemode says. Replacement textures
(the .tga files in textures/ and the like, drawn several texels to a Quake texel) and normal maps are smooth, linear with
trilinear mipmaps (vr_texture_smooth 1), or every mipmapped texture is (2); Quake's own follow gl_texturemode.
===============
*/
static qboolean TexMgr_FilterSmooth (gltexture_t *glt)
{
	if (gl_texfilter_smooth <= 0)
		return false;
	return gl_texfilter_smooth >= 2 ||
		(glt->source_format == SRC_RGBA && glt->source_file[0] && !glt->source_offset) || // an image file
		(gltextures_base && normalmap_kind[glt - gltextures_base] != NORMALMAP_NONE);
}
// QVR END

/*
===============
TexMgr_DescribeTextureModes_f -- report available texturemodes // QVR: Vulkan
===============
*/
static void TexMgr_DescribeTextureModes_f (void) // QVR: Vulkan
{
	int i; // QVR: Vulkan
	for (i = 0; i < NUM_GLMODES; i++)
		Con_SafePrintf ("   %2i: %s\n", i + 1, glmodes[i].name); // QVR: Vulkan
	Con_Printf ("%i modes\n", i);
}

/*
===============
TexMgr_SamplerOf -- the sampler of a texture's flags: forced nearest or linear, else gl_texturemode's (QVK_BY_MODE, so // QVR: Vulkan
that a change of it changes no texture), or the smooth one of TexMgr_FilterMode
===============
*/
static qvk_sampler TexMgr_SamplerOf (gltexture_t *glt) // QVR: Vulkan
{
// QVR BEGIN: Vulkan
	const qboolean	mips = (glt->flags & TEXPREF_MIPMAP) != 0;
	const qvk_sampler wrap = glt->flags & (TEXPREF_CLAMP | TEXPREF_CUBEMAP) ? 0 : QVK_REPEAT;

	if (glt->flags & TEXPREF_NEAREST)
		return wrap | QVK_NEAREST;
	if (glt->flags & TEXPREF_LINEAR)
		return wrap | QVK_LINEAR | (mips ? QVK_MIP_LINEAR : 0); // QVR: with mipmaps, trilinear (vr_fontstyle.cpp's font)
	if (!mips)
		return wrap | QVK_BY_MODE;
	if (TexMgr_FilterSmooth (glt)) // QVR
		return wrap | QVK_LINEAR | QVK_MIP_LINEAR | QVK_TUNED;
	return wrap | QVK_BY_MODE | QVK_MIP_LINEAR | QVK_TUNED;
// QVR END
}

/*
===============
TexMgr_SetFilterModes -- the texture as shaders sample it: its image's place and its sampler // QVR: Vulkan
===============
*/
int texmgr_filter_serial; // QVR: TexMgr_SetFilterModes' calls (vr/vr_worldarrays.cpp: the arrays' filtering copied again)
static void TexMgr_SetFilterModes (gltexture_t *glt)
{
// QVR BEGIN: Vulkan
	texmgr_filter_serial++; // QVR
	if (texmgr_variantcount && !texmgr_variantreload) // QVR (splitprof): its images kept aside have the old filtering
		TexMgr_VariantsDrop (glt);
	glt->texnum = glt->image.id ? qvk_sample (glt->image, TexMgr_SamplerOf (glt)) : 0;
// QVR END
}

/*
===============
TexMgr_TextureMode_Completion_f -- tab completion for gl_texturemode
===============
*/
static void TexMgr_TextureMode_Completion_f (cvar_t *cvar, const char *partial)
{
	int i;

	for (i = 0; i < NUM_GLMODES; i++)
		Con_AddToTabList (glmodes[i].name, partial, NULL);
}

/*
===============
TexMgr_TextureMode_f -- called when gl_texturemode changes
===============
*/
static void TexMgr_TextureMode_f (cvar_t *var)
{
	int i;

	for (i = 0; i < NUM_GLMODES; i++)
	{
		if (!Q_strcmp (glmodes[i].name, gl_texturemode.string))
		{
			glmode_idx = i;
			return;
		}
	}

	for (i = 0; i < NUM_GLMODES; i++)
	{
		if (!q_strcasecmp (glmodes[i].name, gl_texturemode.string))
		{
			Cvar_SetQuick (&gl_texturemode, glmodes[i].name);
			return;
		}
	}

	i = atoi(gl_texturemode.string);
	if (i >= 1 && i <= NUM_GLMODES)
	{
		Cvar_SetQuick (&gl_texturemode, glmodes[i-1].name);
		return;
	}

	Con_Printf ("\"%s\" is not a valid texturemode\n", gl_texturemode.string);
	Cvar_SetQuick (&gl_texturemode, glmodes[glmode_idx].name);
}

/*
===============
TexMgr_Anisotropy_f -- called when gl_texture_anisotropy changes
===============
*/
void TexMgr_Anisotropy_f (cvar_t *var)
{
	if (!host_initialized)
		return;

	if (gl_texture_anisotropy.value < 1)
	{
		Cvar_SetQuick (&gl_texture_anisotropy, "1");
	}
	else if (gl_texture_anisotropy.value > gl_max_anisotropy)
	{
		Cvar_SetValueQuick (&gl_texture_anisotropy, gl_max_anisotropy);
	}
}

/*
===============
TexMgr_SoftEmu_f -- called when r_softemu changes
===============
*/
static void TexMgr_SoftEmu_f (cvar_t *var)
{
	softemu = (int)r_softemu.value;
	softemu = CLAMP (0, (int)softemu, SOFTEMU_NUMMODES - 1);
}

/*
===============
TexMgr_LodBias_f -- called when gl_lodbias changes
===============
*/
static void TexMgr_LodBias_f (cvar_t *var)
{
	extern cvar_t vid_fsaa, vid_fsaamode;

	lodbias = var->value;

	if (!q_strcasecmp (var->string, "auto"))
		lodbias = Q_log2 (vid_fsaa.value * vid_fsaamode.value) / -2.f;
}

/*
===============
TexMgr_ForceFilterUpdate

Forces an update the next time TexMgr_ApplySettings is called
===============
*/
static void TexMgr_ForceFilterUpdate (void)
{
	gl_texfilter.mode = -1;
	gl_texfilter.anisotropy = -1.f;
}

/*
===============
TexMgr_UsesFilterOverride
===============
*/
qboolean TexMgr_UsesFilterOverride (void)
{
	return softemu >= SOFTEMU_COARSE || r_softemu_lightmap_banding.value > 0.f;
}

// QVR BEGIN: the mipmapped textures drawn nearest (TexMgr_NearestKind)
/*
===============
TexMgr_NearestKind -- QVR: the mipmapped textures drawn nearest (gl_texturemode GL_NEAREST*, as TexMgr_FilterMode
picks): 0 none, 1 Quake's own (the image files and normal maps smooth: vr_texture_smooth 1), 2 every one
(vr/vr_permdecals.cpp: the permanent decals read on their texels)
===============
*/
int TexMgr_NearestKind (void)
{
	if (glmodes[gl_texfilter.mode].smooth || gl_texfilter_smooth >= 2)
		return 0;
	return gl_texfilter_smooth <= 0 ? 2 : 1;
}

// QVR END
// QVR BEGIN: the canvases' LOD bias (vr_menu_sharpen)
static float	canvasbias; // seat-shared: the panels'
static float	canvasbias_set; // seat-shared: ... as given to the core

/*
===============
TexMgr_SetCanvasBias -- QVR: the LOD bias of QVK_CANVAS_BIAS (a panel seen smaller than its pixels in the headset),
from the frame after the next TexMgr_ApplySettings on
===============
*/
void TexMgr_SetCanvasBias (float bias)
{
	canvasbias = bias;
}

// QVR END
/*
===============
TexMgr_ApplySettings -- called at the beginning of each frame
===============
*/
void TexMgr_ApplySettings (void)
{
	texfilter_t prev = gl_texfilter;
	gltexture_t	*glt;

	int			prevsmooth = gl_texfilter_smooth; // QVR

	gl_texfilter.mode		= glmode_idx;
	gl_texfilter.anisotropy	= CLAMP (1.f, gl_texture_anisotropy.value, gl_max_anisotropy);
	gl_texfilter.lodbias	= lodbias;
	gl_texfilter_smooth		= TexMgr_UsesFilterOverride () ? 0 : VR_TextureSmoothing (); // QVR

	// if softemu is either 2 & 3 or r_softemu_lightmap_banding is > 0 we override the filtering mode, unless it's GL_NEAREST
	if (gl_texfilter.mode != 0 && TexMgr_UsesFilterOverride ())
	{
		const float SOFTEMU_ANISOTROPY = 8.f;
		gl_texfilter.mode = 2; // nearest with linear mips
		if (gl_texfilter.anisotropy < SOFTEMU_ANISOTROPY)
			gl_texfilter.anisotropy = q_min (SOFTEMU_ANISOTROPY, gl_max_anisotropy);
	}

	if (gl_texfilter.mode		== prev.mode &&
		gl_texfilter.anisotropy	== prev.anisotropy &&
		gl_texfilter.lodbias	== prev.lodbias &&
		canvasbias				== canvasbias_set && // QVR
		gl_texfilter_smooth		== prevsmooth) // QVR
		return;

// QVR BEGIN: Vulkan
	{
		// QVR: (no bias on a tiler: the Quest's pictures never had one, OpenGL ES has none)
		const qboolean tiler = qvk_device ()->tiler;
		canvasbias_set = canvasbias;
		qvk_sampler_settings (gl_texfilter.mode, gl_texfilter.anisotropy, tiler ? 0.f : gl_texfilter.lodbias, tiler ? 0.f : canvasbias);
	}
// QVR END

	for (glt = active_gltextures; glt; glt = glt->next)
		TexMgr_SetFilterModes (glt);

	Sbar_Changed (); //sbar graphics need to be redrawn with new filter mode
}

/*
===============
TexMgr_Imagelist_Completion_f -- tab completion for imagelist/imagedump
===============
*/
static void TexMgr_Imagelist_Completion_f (const char *partial)
{
	gltexture_t	*glt;

	for (glt = active_gltextures; glt; glt = glt->next)
		Con_AddToTabList (glt->name, partial, NULL);
}

// QVR BEGIN: Vulkan
/*
===============
TexMgr_TexelBytes -- QVR: a texel's, for the memory counts (imagelist, vr_memstats): a normal map without heights has two
===============
*/
static int TexMgr_TexelBytes (const gltexture_t *glt)
{
	return qvk_image_info (glt->image)->format == QVK_RG8 ? 2 : 4;
}

// QVR END
/*
===============
TexMgr_Imagelist_f -- report loaded textures
===============
*/
static void TexMgr_Imagelist_f (void)
{
	double bytes = 0;
	double texels = 0;
	int count = 0;
	const char *filter = NULL;
	gltexture_t	*glt;

	if (Cmd_Argc () >= 2)
		filter = Cmd_Argv (1);

	for (glt = active_gltextures; glt; glt = glt->next)
	{
		char buf[MAX_QPATH];
		char mip = glt->flags & TEXPREF_MIPMAP ? 'm' : ' '; // QVR: Vulkan
		unsigned int layers = glt->flags & TEXPREF_CUBEMAP ? glt->depth * 6 : glt->depth;
		unsigned int s = glt->width * glt->height * layers;

		if (filter)
		{
			if (!q_strcasestr (glt->name, filter))
				continue;
			COM_TintSubstring (glt->name, filter, buf, sizeof (buf));
		}
		else
		{
			q_strlcpy (buf, glt->name, sizeof (buf));
		}

		if (layers > 1)
			Con_SafePrintf ("%3i x %4i x %4i %c %s\n", layers, glt->width, glt->height, mip, buf); // QVR: Vulkan
		else
			Con_SafePrintf ("      %4i x %4i %c %s\n", glt->width, glt->height, mip, buf); // QVR: Vulkan

		if (glt->flags & TEXPREF_MIPMAP)
			s = (s * 4 + 3) / 3;
		texels += s;
		bytes += s * TexMgr_TexelBytes (glt); // QVR: Vulkan
		count++;
	}

	if (filter)
		Con_Printf ("%i/%i textures containing '%s': %.1lf mpixels %1.1lf megabytes\n",
			count, numgltextures, filter, texels * 1e-6, bytes / 0x100000);
	else
		Con_Printf ("%i textures %.1lf mpixels %1.1lf megabytes\n",
			numgltextures, texels * 1e-6, bytes / 0x100000);
}
// QVR BEGIN: Vulkan
/*
===============
TexMgr_ReadLevel -- QVR: a level of a texture (of its face or layer) as the GPU holds it, as RGBA bytes: what a normal
map of two channels lacks reads as blue 0, alpha 255. false: it has no image
===============
*/
static qboolean TexMgr_ReadLevel (const gltexture_t *glt, int level, int layer, byte *out)
{
	const qvk_rect all = {0, 0, q_max (glt->width >> level, 1), q_max (glt->height >> level, 1)};
	return glt->image.id && qvk_read (glt->image, level, layer, all, QVK_RGBA8, out);
}
// QVR END
/*
===============
TexMgr_Imagedump_f -- dump all current textures to TGA files
===============
*/
static void TexMgr_Imagedump_f (void)
{
	char tganame[MAX_OSPATH], tempname[MAX_OSPATH], dirname[MAX_OSPATH];
	const char *reldirname = "imagedump";
	const char *filter = NULL;
	int count = 0;
	gltexture_t	*glt;
	byte *buffer;
	char *c;
	VR_LoadJobsJoin (); // QVR: the skins' normal maps made on jobs uploaded first (vr/vr_normalmaps.cpp)

	if (Cmd_Argc () >= 2)
		filter = Cmd_Argv (1);

	q_snprintf(dirname, sizeof(dirname), "%s/%s", com_gamedir, reldirname);

	//loop through textures // QVR: Vulkan
	for (glt = active_gltextures; glt; glt = glt->next)
	{
		int channels = (glt->flags & TEXPREF_HASALPHA) ? 4 : 3;
		int layers = glt->flags & TEXPREF_CUBEMAP ? 6 : glt->depth, layer, i; // QVR: Vulkan
		size_t texels = (size_t) glt->width * glt->height;

		if (!glt->image.id || (filter && !q_strcasestr (glt->name, filter))) // QVR: Vulkan
			continue;

		q_strlcpy (tempname, glt->name, sizeof(tempname));
		for (c = tempname; *c; ++c)
			if (*c == ':' || *c == '/' || *c == '*')
				*c = '_';

		buffer = (byte *) VR_HeapMalloc(texels * layers * 4); // QVR: the counted heap (vr_alloccount.h)
		if (!buffer)
// QVR BEGIN: Vulkan
			Sys_Error ("TexMgr_Imagedump_f: out of memory (%dx%dx%d)", glt->width, glt->height, layers);
		for (layer = 0; layer < layers; layer++)
			TexMgr_ReadLevel (glt, 0, layer, buffer + texels * 4 * layer);
		if (channels == 3)
			for (i = 1; i < (int) (texels * layers); i++)
				memmove (buffer + 3 * i, buffer + 4 * i, 3);
// QVR END

		if (glt->flags & TEXPREF_CUBEMAP)
		{
			const char *suf[6] = {"ft", "bk", "up", "dn", "rt", "lf"}; // QVR: Vulkan
			for (i = 0; i < 6; i++)
			{
				q_snprintf(tganame, sizeof(tganame), "imagedump/%s%s.tga", tempname, suf[i]);
				Image_WriteTGA (tganame, buffer + texels * channels * i, glt->width, glt->height, channels*8, true); // QVR: Vulkan
			}
		}
		else
		{
			q_snprintf(tganame, sizeof(tganame), "imagedump/%s.tga", tempname); // QVR: Vulkan
			Image_WriteTGA (tganame, buffer, glt->width, glt->height*glt->depth, channels*8, true);
		}

		VR_HeapFree (buffer); // QVR: the counted heap (vr_alloccount.h)
		count++;
	}

	if (filter)
		Con_SafePrintf ("dumped %i textures containing '%s' to ", count, filter);
	else
		Con_SafePrintf ("dumped %i textures to ", count);
	Con_LinkPrintf (va ("%s/", dirname), "%s", reldirname);
	Con_SafePrintf (".\n");
}

#include "vr/iw/gl_texmgr_imagehash.c" // QVR: texture checksums (TexMgr_Imagehash_f)
/*
===============
TexMgr_FrameUsage -- report texture memory usage for this frame
===============
*/
float TexMgr_FrameUsage (void)
{
	float mb;
	float texels = 0;
	gltexture_t	*glt;

	for (glt = active_gltextures; glt; glt = glt->next)
	{
		if (glt->visframe == r_framecount)
		{
			int faces = glt->flags & TEXPREF_CUBEMAP ? 6 : 1;
			if (glt->flags & TEXPREF_MIPMAP)
				texels += glt->width * glt->height * glt->depth * faces * (4.0f / 3.0f);
			else
				texels += (glt->width * glt->height * glt->depth * faces);
		}
	}

	mb = texels * 4.0f / 0x100000;
	return mb;
}

/*
================================================================================ // QVR: Vulkan

	TEXTURE MANAGER

================================================================================
*/

/*
================
TexMgr_FindTexture
================
*/
gltexture_t *TexMgr_FindTexture (qmodel_t *owner, const char *name)
{
	gltexture_t	*glt;

	if (name)
	{
		for (glt = active_gltextures; glt; glt = glt->next)
		{
			if (glt->owner == owner && !strcmp (glt->name, name))
				return glt;
		}
	}

	return NULL;
}

/*
================
TexMgr_NewTexture
================
*/
gltexture_t *TexMgr_NewTexture (void)
{
	gltexture_t *glt;

	if (numgltextures == MAX_GLTEXTURES)
		Sys_Error("numgltextures == MAX_GLTEXTURES\n");

	glt = free_gltextures;
	free_gltextures = glt->next;
	glt->next = active_gltextures;
	active_gltextures = glt;
	// QVR BEGIN: its normal map (none yet) and the map texture it is made for (textweaks)
	normalmap_of[glt - gltextures_base] = NULL; // QVR
	normalmap_kind[glt - gltextures_base] = NORMALMAP_NONE;
	normalmap_generated[glt - gltextures_base] = 0; // QVR
	memset (normalmap_puddles[glt - gltextures_base], 0, sizeof (normalmap_puddles[0])); // QVR
	texmgr_tweak[glt - gltextures_base] = (unsigned short) texmgr_tweakscope; // QVR (textweaks)
	// QVR END

	glt->image.id = 0; // (made at its upload)
	glt->texnum = 0;
	numgltextures++;
	return glt;
}

//ericw -- workaround for preventing TexMgr_FreeTexture during TexMgr_ReloadImages
static qboolean in_reload_images;

// QVR BEGIN: a skin's normal map made on a job (vr/vr_normalmaps.cpp "VR_SkinNormalsPost"): TexMgr_LoadNormalMap
// lets TexMgr_LoadImage32 post it (texmgr_normalasync), which then returns without uploading (texmgr_normalposted);
// TexMgr_CommitNormalMap uploads it at the join (main thread, all of it)
static qboolean texmgr_normalasync, texmgr_normalposted;
// QVR END

/*
================
TexMgr_FreeTexture
================
*/
void TexMgr_FreeTexture (gltexture_t *kill)
{
	gltexture_t *glt;

	if (in_reload_images)
		return;

	if (kill == NULL)
	{
		Con_Printf ("TexMgr_FreeTexture: NULL texture\n");
		return;
	}

	// QVR BEGIN: normal maps: a job's waited for and dropped with its texture
	VR_SkinNormalsForget (kill); // QVR: a normal map on a job for it, or it: waited for and dropped
	TexMgr_VariantsDrop (kill); // QVR (splitprof): its images kept aside go with it
	texmgr_variantkey[kill - gltextures_base] = 0; // QVR

	texmgr_frees++; // QVR
	VR_PBRForget (kill); // QVR: discard companion coverage records before this texture slot is reused
	// QVR: its normal map is freed with it (they have the same owner)
	normalmap_of[kill - gltextures_base] = NULL;
	normalmap_kind[kill - gltextures_base] = NORMALMAP_NONE;
	normalmap_generated[kill - gltextures_base] = 0;

	// QVR END
	if (active_gltextures == kill)
	{
		active_gltextures = kill->next;
		kill->next = free_gltextures;
		free_gltextures = kill;

		TexMgr_DeleteImage(kill); // QVR: Vulkan
		numgltextures--;
		return;
	}

	for (glt = active_gltextures; glt; glt = glt->next)
	{
		if (glt->next == kill)
		{
			glt->next = kill->next;
			kill->next = free_gltextures;
			free_gltextures = kill;

			TexMgr_DeleteImage(kill); // QVR: Vulkan
			numgltextures--;
			return;
		}
	}

	Con_Printf ("TexMgr_FreeTexture: not found\n");
}

/*
================
TexMgr_FreeTextures

compares each bit in "flags" to the one in glt->flags only if that bit is active in "mask"
================
*/
void TexMgr_FreeTextures (unsigned int flags, unsigned int mask)
{
	gltexture_t *glt, *next;

	for (glt = active_gltextures; glt; glt = next)
	{
		next = glt->next;
		if ((glt->flags & mask) == (flags & mask))
			TexMgr_FreeTexture (glt);
	}
}

/*
================
TexMgr_FreeTexturesForOwner
================
*/
void TexMgr_FreeTexturesForOwner (qmodel_t *owner)
{
	gltexture_t *glt, *next;

	for (glt = active_gltextures; glt; glt = next)
	{
		next = glt->next;
		if (glt && glt->owner == owner)
			TexMgr_FreeTexture (glt);
	}
}

// QVR BEGIN (modknown): those of every owner `match` accepts, in one walk (a map change letting hundreds of models go)
void TexMgr_FreeTexturesForOwners (qboolean (*match) (const qmodel_t *owner))
{
	gltexture_t *glt, *next;

	for (glt = active_gltextures; glt; glt = next)
	{
		next = glt->next;
		if (glt->owner && match (glt->owner))
			TexMgr_FreeTexture (glt);
	}
}
// QVR END

/*
================
TexMgr_DeleteTextureObjects
================
*/
void TexMgr_DeleteTextureObjects (void)
{
	gltexture_t *glt;

	TexMgr_VariantsDropAll (); // QVR (splitprof): the images kept aside too
	for (glt = active_gltextures; glt; glt = glt->next)
	{
		TexMgr_DeleteImage (glt); // QVR: Vulkan
	} // QVR: Vulkan
}

#include "vr/iw/gl_texmgr_samplertest.c" // QVR: vr_tex_sampler_test
/*
================================================================================

	INIT

================================================================================
*/

static void SetColor (uint32_t *dst, byte r, byte g, byte b, byte a)
{
	((byte*)dst)[0] = r;
	((byte*)dst)[1] = g;
	((byte*)dst)[2] = b;
	((byte*)dst)[3] = a;
}

/*
=================
TexMgr_LoadPalette -- johnfitz -- was VID_SetPalette, moved here, renamed, rewritten
=================
*/
void TexMgr_LoadPalette (void)
{
	// QVR BEGIN: the host reads the base palette once for models, relighting and textures
	const byte *pal = VR_BasePalette (), *src;
	byte *colormap;
	int i, j, mark, numfb;
	FILE *f;

	mark = Hunk_LowMark ();
	// QVR END
	COM_FOpenFile ("gfx/colormap.lmp", &f, NULL);
	if (!f)
		Sys_Error ("Couldn't load gfx/colormap.lmp");
	colormap = (byte *) Hunk_Alloc (256 * 64); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)
	if (fread (colormap, 256 * 64, 1, f) != 1)
		Sys_Error ("TexMgr_LoadPalette: colormap read error");
	fclose(f);

	//find fullbright colors
	memset (is_fullbright, 0, sizeof (is_fullbright));
	numfb = 0;
	src = pal;
	for (i = 0; i < 256; i++, src += 3)
	{
		if (!src[0] && !src[1] && !src[2])
			continue; // black can't be fullbright

		for (j = 1; j < 64; j++)
			if (colormap[i + j * 256] != colormap[i])
				break;

		if (j == 64) 
		{
			SetBit (is_fullbright, i);
			numfb++;
		}
	}
	if (developer.value)
		Con_SafePrintf ("Colormap has %d fullbright colors\n", numfb);

	//fill color tables
	src = pal;
	for (i = 0; i < 256; i++, src += 3)
	{
		SetColor (&d_8to24table_opaque[i], src[0], src[1], src[2], 255);
		if (GetBit (is_fullbright, i))
		{
			SetColor (&d_8to24table_alphabright[i],	src[0], src[1], src[2], 0);
			SetColor (&d_8to24table_fbright[i],		src[0], src[1], src[2], 255);
			SetColor (&d_8to24table_nobright[i],	0, 0, 0, 255);
		}
		else
		{
			SetColor (&d_8to24table_alphabright[i],	src[0], src[1], src[2], 255);
			SetColor (&d_8to24table_fbright[i],		0, 0, 0, 255);
			SetColor (&d_8to24table_nobright[i],	src[0], src[1], src[2], 255);
		}
	}

	memcpy(d_8to24table, d_8to24table_opaque, 256*4);
	((byte *) &d_8to24table[255]) [3] = 0; //standard palette, 255 is transparent

	//fullbright palette, for fence textures
	memcpy(d_8to24table_fbright_fence, d_8to24table_fbright, 256*4);
	d_8to24table_fbright_fence[255] = 0; // Alpha of zero.

	//nobright palette, for fence textures
	memcpy(d_8to24table_nobright_fence, d_8to24table_nobright, 256*4);
	d_8to24table_nobright_fence[255] = 0; // Alpha of zero.

	//conchars palette, 0 and 255 are transparent
	memcpy(d_8to24table_conchars, d_8to24table, 256*4);
	((byte *) &d_8to24table_conchars[0]) [3] = 0;

	Hunk_FreeToLowMark (mark);
}

/*
================
TexMgr_NewGame
================
*/
void TexMgr_NewGame (void)
{
	// QVR BEGIN: a campaign switch keeps its kept alias models' textures (vr_modelkeep.cpp)
	gltexture_t *glt, *next;

	//deletes all textures where TEXPREF_PERSIST is unset (QVR: but a campaign switch's kept alias models', vr_modelkeep.cpp)
	for (glt = active_gltextures; glt; glt = next)
	{
		next = glt->next;
		if (!(glt->flags & TEXPREF_PERSIST) && !VR_ModelKept (glt->owner))
			TexMgr_FreeTexture (glt);
	}
	// QVR END
	TexMgr_LoadPalette ();
}


/*
================
TexMgr_Init

must be called before any texture loading
================
*/
void TexMgr_Init (void)
{
	int i;
	static byte notexture_data[16] = {159,91,83,255,0,0,0,255,0,0,0,255,159,91,83,255}; //black and pink checker
	static byte nulltexture_data[16] = {127,191,255,255,0,0,0,255,0,0,0,255,127,191,255,255}; //black and blue checker
	static byte whitetexture_data[16] = {255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255}; //white
	static byte greytexture_data[16] = {127,127,127,255,127,127,127,255,127,127,127,255,127,127,127,255}; //50% grey
	static byte blacktexture_data[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; //black
	static byte flatnormal_data[16] = {128,128,255,255,128,128,255,255,128,128,255,255,128,128,255,255}; // QVR: a flat normal map
	extern texture_t *r_notexture_mip, *r_notexture_mip2;
	cmd_function_t	*cmd;

	// init texture list
	free_gltextures = (gltexture_t *) Hunk_AllocName (MAX_GLTEXTURES * sizeof(gltexture_t), "gltextures");
	gltextures_base = free_gltextures; // QVR
	active_gltextures = NULL;
	for (i = 0; i < MAX_GLTEXTURES - 1; i++)
		free_gltextures[i].next = &free_gltextures[i+1];
	free_gltextures[i].next = NULL;
	numgltextures = 0;

	// init texture filter
	TexMgr_ForceFilterUpdate ();
	TexMgr_ApplySettings ();

	// palette
	TexMgr_LoadPalette ();

	Cvar_RegisterVariable (&gl_max_size);
	Cvar_RegisterVariable (&gl_picmip);
	gl_texturemode.string = glmodes[glmode_idx].name;
	Cvar_RegisterVariable (&gl_texturemode);
	Cvar_SetCallback (&gl_texturemode, &TexMgr_TextureMode_f);
	Cvar_SetCompletion (&gl_texturemode, &TexMgr_TextureMode_Completion_f);
	Cvar_RegisterVariable (&gl_lodbias);
	Cvar_SetCallback (&gl_lodbias, TexMgr_LodBias_f);
	Cvar_RegisterVariable (&r_softemu);
	Cvar_SetCallback (&r_softemu, TexMgr_SoftEmu_f);
	Cvar_RegisterVariable (&r_softemu_lightmap_banding);
	Cvar_SetCallback (&r_softemu_lightmap_banding, TexMgr_SoftEmu_f);
	Cvar_RegisterVariable (&r_softemu_mdl_warp);
	Cvar_RegisterVariable (&r_softemu_dither_screen);
	Cvar_RegisterVariable (&r_softemu_dither_texture);
	Cmd_AddCommand ("gl_describetexturemodes", &TexMgr_DescribeTextureModes_f);
	cmd = Cmd_AddCommand ("imagelist", &TexMgr_Imagelist_f);
	if (cmd)
		cmd->completion = TexMgr_Imagelist_Completion_f;
	cmd = Cmd_AddCommand ("imagedump", &TexMgr_Imagedump_f);
// QVR BEGIN: Vulkan
	if (cmd)
		cmd->completion = TexMgr_Imagelist_Completion_f;
	Cmd_AddCommand ("vr_tex_sampler_test", &TexMgr_SamplerTest_f); // QVR: a test: each flag's sampler
	cmd = Cmd_AddCommand ("imagehash", &TexMgr_Imagehash_f); // QVR: loaded textures' checksums
// QVR END
	if (cmd)
		cmd->completion = TexMgr_Imagelist_Completion_f;

	// poll max size from hardware
	gl_max_texture_size = qvk_device ()->max_image; // QVR: Vulkan

	// load notexture images
	notexture = TexMgr_LoadImage (NULL, "notexture", 2, 2, SRC_RGBA, notexture_data, "", (src_offset_t)notexture_data, TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_BINDLESS);
	nulltexture = TexMgr_LoadImage (NULL, "nulltexture", 2, 2, SRC_RGBA, nulltexture_data, "", (src_offset_t)nulltexture_data, TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_BINDLESS);
	whitetexture = TexMgr_LoadImage (NULL, "whitetexture", 2, 2, SRC_RGBA, whitetexture_data, "", (src_offset_t)whitetexture_data, TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_BINDLESS);
	greytexture = TexMgr_LoadImage (NULL, "greytexture", 2, 2, SRC_RGBA, greytexture_data, "", (src_offset_t)greytexture_data, TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_BINDLESS);
	blacktexture = TexMgr_LoadImage (NULL, "blacktexture", 2, 2, SRC_RGBA, blacktexture_data, "", (src_offset_t)blacktexture_data, TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_BINDLESS);
	flatnormaltexture = TexMgr_LoadImage (NULL, "flatnormaltexture", 2, 2, SRC_RGBA, flatnormal_data, "", (src_offset_t)flatnormal_data, TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_BINDLESS | TEXPREF_UNCOMPRESSED); // QVR

	//have to assign these here becuase Mod_Init is called before TexMgr_Init
	r_notexture_mip->gltexture = r_notexture_mip2->gltexture = notexture;
}

/*
================================================================================

	IMAGE LOADING

================================================================================
*/

/*
================
TexMgr_Pad -- return smallest power of two greater than or equal to s
================
*/
int TexMgr_Pad (int s)
{
	int i;
	for (i = 1; i < s; i<<=1)
		;
	return i;
}

/*
===============
TexMgr_SafeTextureSize -- return a size with hardware and user prefs in mind
===============
*/
int TexMgr_SafeTextureSize (int s)
{
	int p = (int)gl_max_size.value;
	if (p > 0) {
		p = TexMgr_Pad(p);
		if (p < s) s = p;
	}
	s = CLAMP(1, s, gl_max_texture_size);
	return s;
}

/*
================
TexMgr_PadConditional -- only pad if a texture of that size would be padded. (used for tex coords)
================
*/
int TexMgr_PadConditional (int s)
{
	if (s < TexMgr_SafeTextureSize(s))
		return TexMgr_Pad(s);
	return s;
}

#include "vr/iw/gl_texmgr_mipmapodd.c" // QVR: odd-sized mip levels halved exactly, as GL sizes them (NPOT image files) (moved out as it was)
/*
================
TexMgr_MipMapW
================
*/
static unsigned *TexMgr_MipMapW (unsigned *data, int width, int height, int depth)
{
	int	i, size;
	byte	*out, *in;

	if (!data)
		return NULL;

	// QVR BEGIN: an odd width (an NPOT image file's): row by row (TexMgr_MipMapOdd)
	if (width & 1) // QVR: an odd width (an NPOT image file's): row by row, not as one stream of pairs (TexMgr_MipMapOdd)
	{
		TexMgr_MipMapOdd ((byte *) data, width, height * depth, 4, width * 4, (width >> 1) * 4, 4);
		return data;
	}

	// QVR END
	out = in = (byte *)data;
	size = ((width*height)>>1)*depth;

#ifdef USE_SSE2
	while (size >= 4)
	{
		__m128i v0, v1, v2, v3;

		v0 = _mm_loadu_si128 ((const __m128i *)in);
		v1 = _mm_loadu_si128 ((const __m128i *)in + 1);
		v0 = _mm_shuffle_epi32 (v0, _MM_SHUFFLE (3, 1, 2, 0));
		v1 = _mm_shuffle_epi32 (v1, _MM_SHUFFLE (3, 1, 2, 0));
		v2 = _mm_unpacklo_epi64 (v0, v1);
		v3 = _mm_unpackhi_epi64 (v0, v1);
		v0 = _mm_avg_epu8 (v2, v3);
		_mm_storeu_si128 ((__m128i *)out, v0);

		size -= 4;
		in += 32;
		out += 16;
	}
#endif

	for (i = 0; i < size; i++, out += 4, in += 8)
	{
		out[0] = (in[0] + in[4] + 1)>>1;
		out[1] = (in[1] + in[5] + 1)>>1;
		out[2] = (in[2] + in[6] + 1)>>1;
		out[3] = (in[3] + in[7] + 1)>>1;
	}

	return data;
}

/*
================
TexMgr_MipMapH
================
*/
static unsigned *TexMgr_MipMapH (unsigned *data, int width, int height, int depth)
{
	int	i, j;
	byte	*out, *in;

	if (!data)
		return NULL;

	// QVR BEGIN: an odd height: the exact box (TexMgr_MipMapOdd), not its last row dropped
	if (height & 1) // QVR: an odd height: the exact box (TexMgr_MipMapOdd), not its last row dropped; layer by layer
	{
		TexMgr_MipMapOdd ((byte *) data, height, depth, width * 4, width * height * 4, width * (height >> 1) * 4, width * 4);
		return data;
	}

	// QVR END
	out = in = (byte *)data;
	height>>=1;
	height*=depth;
	width<<=2;

	for (i = 0; i < height; i++, in += width)
	{
		j = 0;
#ifdef USE_SSE2
		while (j + 16 <= width)
		{
			__m128i v0, v1;

			v0 = _mm_loadu_si128 ((const __m128i *)in);
			v1 = _mm_loadu_si128 ((const __m128i *)(in + width));
			v0 = _mm_avg_epu8 (v0, v1);
			_mm_storeu_si128 ((__m128i *)out, v0);

			j += 16;
			in += 16;
			out += 16;
		}
#endif
		for (; j < width; j += 4, out += 4, in += 4)
		{
			out[0] = (in[0] + in[width+0] + 1)>>1;
			out[1] = (in[1] + in[width+1] + 1)>>1;
			out[2] = (in[2] + in[width+2] + 1)>>1;
			out[3] = (in[3] + in[width+3] + 1)>>1;
		}
	}

	return data;
}

/*
===============
TexMgr_AlphaEdgeFix

eliminate pink edges on sprites, etc.
operates in place on 32bit data
===============
*/
static void TexMgr_AlphaEdgeFix (byte *data, int width, int height)
{
	int	i, j, n = 0, b, c[3] = {0,0,0},
		lastrow, thisrow, nextrow,
		lastpix, thispix, nextpix;
	byte	*dest = data;

	if (!data)
		return;

	for (i = 0; i < height; i++)
	{
		lastrow = width * 4 * ((i == 0) ? height-1 : i-1);
		thisrow = width * 4 * i;
		nextrow = width * 4 * ((i == height-1) ? 0 : i+1);

		for (j = 0; j < width; j++, dest += 4)
		{
			if (dest[3]) //not transparent
				continue;

			lastpix = 4 * ((j == 0) ? width-1 : j-1);
			thispix = 4 * j;
			nextpix = 4 * ((j == width-1) ? 0 : j+1);

			b = lastrow + lastpix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = thisrow + lastpix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = nextrow + lastpix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = lastrow + thispix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = nextrow + thispix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = lastrow + nextpix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = thisrow + nextpix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}
			b = nextrow + nextpix; if (data[b+3]) {c[0] += data[b]; c[1] += data[b+1]; c[2] += data[b+2]; n++;}

			//average all non-transparent neighbors
			if (n)
			{
				dest[0] = (byte)(c[0]/n);
				dest[1] = (byte)(c[1]/n);
				dest[2] = (byte)(c[2]/n);

				n = c[0] = c[1] = c[2] = 0;
			}
		}
	}
}

/*
===============
TexMgr_PadEdgeFixW -- special case of AlphaEdgeFix for textures that only need it because they were padded

operates in place on 32bit data, and expects unpadded height and width values
===============
*/
static void TexMgr_PadEdgeFixW (byte *data, int width, int height)
{
	byte *src, *dst;
	int i, padw, padh;

	padw = TexMgr_PadConditional(width);
	padh = TexMgr_PadConditional(height);

	//copy last full column to first empty column, leaving alpha byte at zero
	src = data + (width - 1) * 4;
	for (i = 0; i < padh; i++)
	{
		src[4] = src[0];
		src[5] = src[1];
		src[6] = src[2];
		src += padw * 4;
	}

	//copy first full column to last empty column, leaving alpha byte at zero
	src = data;
	dst = data + (padw - 1) * 4;
	for (i = 0; i < padh; i++)
	{
		dst[0] = src[0];
		dst[1] = src[1];
		dst[2] = src[2];
		src += padw * 4;
		dst += padw * 4;
	}
}

/*
===============
TexMgr_PadEdgeFixH -- special case of AlphaEdgeFix for textures that only need it because they were padded

operates in place on 32bit data, and expects unpadded height and width values
===============
*/
static void TexMgr_PadEdgeFixH (byte *data, int width, int height)
{
	byte *src, *dst;
	int i, padw, padh;

	padw = TexMgr_PadConditional(width);
	padh = TexMgr_PadConditional(height);

	//copy last full row to first empty row, leaving alpha byte at zero
	dst = data + height * padw * 4;
	src = dst - padw * 4;
	for (i = 0; i < padw; i++)
	{
		dst[0] = src[0];
		dst[1] = src[1];
		dst[2] = src[2];
		src += 4;
		dst += 4;
	}

	//copy first full row to last empty row, leaving alpha byte at zero
	dst = data + (padh - 1) * padw * 4;
	src = data;
	for (i = 0; i < padw; i++)
	{
		dst[0] = src[0];
		dst[1] = src[1];
		dst[2] = src[2];
		src += 4;
		dst += 4;
	}
}

/*
================
TexMgr_8to32
================
*/
static unsigned *TexMgr_8to32 (byte *in, int pixels, unsigned int *usepal)
{
	int i;
	unsigned *out, *data;

	out = data = (unsigned *) Hunk_Alloc (pixels*4); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)

	for (i = 0; i < pixels; i++)
		*out++ = usepal[*in++];

	return data;
}

/*
================
TexMgr_PadImageW -- return image with width padded up to power-of-two dimentions
================
*/
static byte *TexMgr_PadImageW (byte *in, int width, int height, byte padbyte)
{
	int i, j, outwidth;
	byte *out, *data;

	if (width == TexMgr_Pad(width))
		return in;

	outwidth = TexMgr_Pad(width);

	out = data = (byte *) Hunk_Alloc(outwidth*height); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)

	for (i = 0; i < height; i++)
	{
		for (j = 0; j < width; j++)
			*out++ = *in++;
		for (  ; j < outwidth; j++)
			*out++ = padbyte;
	}

	return data;
}

/*
================
TexMgr_PadImageH -- return image with height padded up to power-of-two dimentions
================
*/
static byte *TexMgr_PadImageH (byte *in, int width, int height, byte padbyte)
{
	int i, srcpix, dstpix;
	byte *data, *out;

	if (height == TexMgr_Pad(height))
		return in;

	srcpix = width * height;
	dstpix = width * TexMgr_Pad(height);

	out = data = (byte *) Hunk_Alloc(dstpix); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)

	for (i = 0; i < srcpix; i++)
		*out++ = *in++;
	for (     ; i < dstpix; i++)
		*out++ = padbyte;

	return data;
}

#include "vr/iw/gl_texmgr_upload.c" // QVR: a texture's image and its levels
// QVR BEGIN: whether a texture is drawn alpha-tested (TexMgr_AlphaTested)
/*
================
TexMgr_AlphaTested -- QVR: whether a texture is drawn alpha-tested: the world's cutout ("{") textures and holey
models' skins (TEXPREF_ALPHA with TEXPREF_UNCOMPRESSED; mipmapped), not their glow textures
================
*/
static qboolean TexMgr_AlphaTested (gltexture_t *glt)
{
	const unsigned need = TEXPREF_MIPMAP | TEXPREF_ALPHA | TEXPREF_UNCOMPRESSED;
	return (glt->flags & need) == need && !(glt->flags & (TEXPREF_ALPHABRIGHT | TEXPREF_FULLBRIGHT | TEXPREF_ARRAY | TEXPREF_CUBEMAP | TEXPREF_LINEAR)) && // (LINEAR: 2D art drawn smooth, vr_fontstyle.cpp's)
		normalmap_kind[glt - gltextures_base] == NORMALMAP_NONE;
}


// QVR END
#include "vr/iw/gl_texmgr_mipjobs.c" // QVR: a texture's mip levels made by row bands on the job pool (vr_tex_mips_jobs)
/*
================
TexMgr_LoadImage32 -- handles 32bit source data
================
*/
static void TexMgr_Upload32 (gltexture_t *glt, unsigned *data, double t0, qboolean heightsOnly); // QVR: load timing passed on (vr_startup_times)

static void TexMgr_LoadImage32 (gltexture_t *glt, unsigned *data, qboolean heightsOnly) // QVR: CPU relief
{
	// QVR BEGIN: load timing (vr_startup_times)
	int	mipwidth, mipheight, picmip;
	int normalmap = NORMALMAP_TYPE (normalmap_kind[glt - gltextures_base]); // QVR
	double t0 = Sys_DoubleTime (); // QVR: load timing (vr_startup_times)

	if (glt->source_format == SRC_RGBA && !normalmap) // QVR: a full-colour weapon skin without its painted blood (vr_gore_clean_skins)
	{
		VR_GloveReliefNormals (glt->name, (byte *) data, glt->width, glt->height); // QVR: a glove's relief: its heights made normals (vr/vr_render.cpp), at each reload too
		data = (unsigned *) VR_CleanSkin (glt->name, (byte *) data, glt->width, glt->height, 4);
		data = (unsigned *) VR_SkinEdgeFill (glt->name, (byte *) data, glt->width, glt->height, 4); // QVR: its triangles' edge texels filled (vr_skin_edge_fill)
	}
	// QVR END

	// HASALPHA detection
	if (glt->flags & (TEXPREF_CUBEMAP|TEXPREF_ARRAY)) // QVR: `data` is an array of pointers there: its texels aren't looked at
		glt->flags |= TEXPREF_ALPHA | TEXPREF_ALPHAPIXELS;
	else if (glt->source_format == SRC_RGBA && !(glt->flags & TEXPREF_ALPHAPIXELS) && !normalmap) // QVR: normal maps are opaque
	{
		int num_pixels = glt->width * glt->height;
		byte* pixel_data = (byte*)data;

		for (int i = 0; i < num_pixels; i++)
		{
			if (pixel_data[i * 4 + 3] != 255)
			{
				glt->flags |= TEXPREF_ALPHA;
				glt->flags |= TEXPREF_ALPHAPIXELS;
				break;
			}
		}
	}

	// QVR BEGIN: a map texture's look (textweaks); a weapon's derived relief
	if (!normalmap && texmgr_tweak[glt - gltextures_base]) // QVR (textweaks): a map texture's own brightness, contrast and saturation, in its texels
		VR_TexTweakColours (texmgr_tweak[glt - gltextures_base], (byte *) data, glt->width * glt->height, glt->flags, glt->name);

	if (normalmap_kind[glt - gltextures_base] & NORMALMAP_RELIEF) // QVR: a derived weapon's relief, made from its skin (vr/vr_skinrelief.cpp)
		data = (unsigned *) VR_SkinRelief (glt, (byte *) data);
	// QVR END

	// mipmap down
	picmip = (glt->flags & TEXPREF_NOPICMIP) ? 0 : q_max((int)gl_picmip.value, 0);
	mipwidth = TexMgr_SafeTextureSize (glt->width >> picmip);
	mipheight = TexMgr_SafeTextureSize (glt->height >> picmip);
	if (normalmap == NORMALMAP_SHADING) // QVR: made at most NORMALMAP_MAXSIZE, and NORMALMAP_TEXELS a unit (vr/vr_normalmaps.cpp)
		VR_NormalMapMipSize (normalmap_worldwidth[glt - gltextures_base], &mipwidth, &mipheight);
	while ((int) glt->height > mipheight)
	{
		TexMgr_MipMapH (data, glt->width, glt->height, glt->depth);
		glt->height >>= 1;
		if (glt->flags & TEXPREF_ALPHA && !(glt->flags & (TEXPREF_CUBEMAP|TEXPREF_ARRAY))) // QVR: Vulkan
			TexMgr_AlphaEdgeFix ((byte *)data, glt->width, glt->height);
	}
	while ((int) glt->width > mipwidth)
	{
		TexMgr_MipMapW (data, glt->width, glt->height, glt->depth);
		glt->width >>= 1;
		if (glt->flags & TEXPREF_ALPHA && !(glt->flags & (TEXPREF_CUBEMAP|TEXPREF_ARRAY))) // QVR: Vulkan
			TexMgr_AlphaEdgeFix ((byte *)data, glt->width, glt->height);
	}

	// QVR BEGIN: a skin's normal map made on a job, uploaded at its join (TexMgr_CommitNormalMap)
	if (normalmap && texmgr_normalasync &&
		VR_SkinNormalsPost (glt, (byte *) data, normalmap_kind[glt - gltextures_base], normalmap_worldwidth[glt - gltextures_base]))
	{
		texmgr_normalposted = true;
		return;
	}
	if (normalmap) // QVR: made from the shading, or an authored one's heights (vr/vr_normalmaps.cpp)
		normalmap_kind[glt - gltextures_base] = (byte) VR_MakeNormalMap (glt, (byte *) data, normalmap_kind[glt - gltextures_base], normalmap_worldwidth[glt - gltextures_base]);
	TexMgr_Upload32 (glt, data, t0, heightsOnly);
}

/*
================
TexMgr_Upload32 -- QVR: TexMgr_LoadImage32's upload, its mipmaps and filter modes (glt's size final); also a skin's
normal map made on a job, at its join (TexMgr_CommitNormalMap)
================
*/
static void TexMgr_Upload32 (gltexture_t *glt, unsigned *data, double t0, qboolean heightsOnly)
{
	int	miplevel, mipwidth, mipheight;
	qvk_format format;
	int normalmap = NORMALMAP_TYPE (normalmap_kind[glt - gltextures_base]); // QVR
	qboolean heights = (normalmap_kind[glt - gltextures_base] & NORMALMAP_HEIGHTS) != 0; // QVR: the world's normal maps carry heights
	byte *coveragemip = NULL; // QVR: an alpha-tested texture's mip with its coverage kept (vr_alpha_coverage)
	float coverage = 0.f;
	int mark = 0;
	if (normalmap && texmgr_tweak[glt - gltextures_base]) // QVR (textweaks): its relief's strength, in its slopes and heights
		VR_TexTweakReliefBake (texmgr_tweak[glt - gltextures_base], (byte *) data, glt->width * glt->height, heights);
	if (heights && !(normalmap_kind[glt - gltextures_base] & NORMALMAP_SKIN)) // QVR: the world's: how high water stands on it (the wet ground's puddles)
	{
		if (!heightsOnly)
			VR_PuddleLevels ((const byte *) data, glt->width * glt->height, normalmap_puddles[glt - gltextures_base]);
		VR_KeepHeights (glt, (const byte *) data); // QVR (bloodrelief: in small, for the CPU; vr/vr_surfheight.cpp)
	}
	if (heightsOnly)
		return;
	// QVR END

	// upload
	// QVR BEGIN: normal maps: x and y only, half the memory (the shaders make z); heights for parallax
	format = normalmap && !heights ? QVK_RG8 : QVK_RGBA8;
	if (!normalmap && !(glt->flags & TEXPREF_HASALPHA) && glt->source_format == SRC_INDEXED)
	{
		// (a colour of three channels reads as opaque: the palette's last colour has no alpha; of SRC_RGBA it is 255 already,
		// or TexMgr_LoadImage32 found it and set TEXPREF_ALPHA)
		int i, n = glt->width * glt->height;
		for (i = 0; i < n; i++)
			((byte *) data)[4 * i + 3] = 255;
	}
	// QVR END
	mark = Hunk_LowMark ();
	TexMgr_UploadBegin (glt, format); // QVR: its image, all levels at once
	TexMgr_UploadLevel (glt, 0, glt->width, glt->height, data);

	// upload mipmaps
	if (glt->flags & TEXPREF_MIPMAP)
	{
		if (glt->flags & (TEXPREF_CUBEMAP|TEXPREF_ARRAY))
		{
			qvk_mips (qvk_stream_cmd (QVK_BEFORE), glt->image, -1); // QVR: Vulkan
		}
		else
		{
			mipwidth = glt->width;
			mipheight = glt->height;

			// QVR BEGIN: Tracy builds only (the CPU's mips)
			if (TexMgr_AlphaTested (glt) && VR_AlphaMipCoverage () && glt->width * glt->height > 1) // QVR
			{
				coverage = VR_AlphaCoverage ((const byte *) data, glt->width * glt->height);
				coveragemip = (byte *) Hunk_Alloc (q_max (1, glt->width * glt->height / 2) * 4);
			}

			VR_TRACY_SCOPE ("texture mips made and uploaded"); // QVR: Tracy builds only (self time: the CPU's mips)
			double tmips = Sys_DoubleTime (), tmade = 0.0; // QVR: load timing (vr_startup_times: the mips' share)
			if (VR_TexMipsMode () && glt->depth == 1) // QVR: made by row bands on the job pool, the same bytes (vr_tex_mips_jobs)
				tmade = TexMgr_UploadMipsBands (glt, (byte *) data, coveragemip, coverage);
			else
			// QVR END
			for (miplevel=1; mipwidth > 1 || mipheight > 1; miplevel++)
			{
				double tlevel = Sys_DoubleTime (); // QVR: load timing
				if (mipheight > 1)
				{
					TexMgr_MipMapH (data, mipwidth, mipheight, glt->depth);
					mipheight >>= 1;
				}
				if (mipwidth > 1)
				{
					TexMgr_MipMapW (data, mipwidth, mipheight, glt->depth);
					mipwidth >>= 1;
				}
				tmade += Sys_DoubleTime () - tlevel; // QVR: load timing
				// QVR BEGIN: mips: the next level made from this one as it was
				if (coveragemip) // QVR: the next level is made from this one as it was
					VR_AlphaCoverageMip ((const byte *) data, coveragemip, mipwidth * mipheight, coverage);
				TexMgr_UploadLevel (glt, miplevel, mipwidth, mipheight, coveragemip ? (const void *) coveragemip : data);
				// QVR END
			}
			// QVR BEGIN: load timing (vr_startup_times: the mips' share)
			VR_TimeAdd ("textures' mips made and uploaded", Sys_DoubleTime () - tmips); // QVR: load timing (vr_startup_times)
			VR_TimeAdd ("textures' mips made (the CPU's levels)", tmade); // QVR: ... of which the levels made (vr_tex_mips_jobs)
			// QVR END
		}
	}
	TexMgr_UploadEnd (); // QVR: the uploads' time counted (vr_startup_times)
	Hunk_FreeToLowMark (mark);
	// QVR BEGIN: the filtering kept with an image baked in place (textweaks); load timing

	// set filter modes
	if (!texmgr_inplace) // QVR (textweaks): (kept with its image)
		TexMgr_SetFilterModes (glt);
	VR_TimeAdd ("textures processed and uploaded (all)", Sys_DoubleTime () - t0); // QVR
	if (VR_PerfRecording()) // QVR: the perf recorder (a mid-game upload is a hitch's cause)
		VR_PerfEvent (VR_PERF_TEXTURE, (Sys_DoubleTime () - t0) * 1000.0, glt->name);
	// QVR END
}

/*
================
TexMgr_LoadImage8 -- handles 8bit source data, then passes it to LoadImage32
================
*/
static void TexMgr_LoadImage8 (gltexture_t *glt, byte *data, qboolean heightsOnly) // QVR: CPU relief
{
	extern cvar_t gl_fullbrights;
	qboolean padw = false, padh = false;
	byte padbyte;
	unsigned int *usepal;
	int i;

	data = VR_CleanSkin (glt->name, data, glt->width, glt->height, 1); // QVR: a weapon's skin without its painted blood (vr_gore_clean_skins)
	data = VR_SkinEdgeFill (glt->name, data, glt->width, glt->height, 1); // QVR: its triangles' edge texels filled (vr_skin_edge_fill)

	// HACK HACK HACK -- taken from tomazquake
	if (strstr(glt->name, "shot1sid") &&
	    glt->width == 32 && glt->height == 32 &&
	    CRC_Block(data, 1024) == 65393)
	{
		// This texture in b_shell1.bsp has some of the first 32 pixels painted white.
		// They are invisible in software, but look really ugly in GL. So we just copy
		// 32 pixels from the bottom to make it look nice.
		memcpy (data, data + 32*31, 32);
	}

	// detect false alpha cases
	if (glt->flags & TEXPREF_ALPHA && !(glt->flags & TEXPREF_CONCHARS))
	{
		for (i = 0; i < (int) (glt->width * glt->height * glt->depth); i++)
			if (data[i] == 255) //transparent index
				break;
		if (i == (int) (glt->width * glt->height * glt->depth))
			glt->flags -= TEXPREF_ALPHA;
	}

	// choose palette and padbyte
	if (glt->flags & TEXPREF_ALPHABRIGHT)
	{
		usepal = gl_fullbrights.value ? d_8to24table_alphabright : d_8to24table_opaque;
		padbyte = 0;
	}
	else if (glt->flags & TEXPREF_FULLBRIGHT)
	{
		if (glt->flags & TEXPREF_ALPHA)
			usepal = d_8to24table_fbright_fence;
		else
			usepal = d_8to24table_fbright;
		padbyte = 0;
	}
	else if (glt->flags & TEXPREF_NOBRIGHT && gl_fullbrights.value)
	{
		if (glt->flags & TEXPREF_ALPHA)
			usepal = d_8to24table_nobright_fence;
		else
			usepal = d_8to24table_nobright;
		padbyte = 0;
	}
	else if (glt->flags & TEXPREF_CONCHARS)
	{
		usepal = d_8to24table_conchars;
		padbyte = 0;
	}
	else
	{
		usepal = d_8to24table;
		padbyte = 255;
	}
	usepal = VR_SightPalette (glt->name, usepal); // QVR: a sighted weapon's skin, its sights recoloured (vr_sight_hue)

	// pad each dimention, but only if it's not going to be downsampled later
	if (glt->flags & TEXPREF_PAD)
	{
		if ((int) glt->width < TexMgr_SafeTextureSize(glt->width))
		{
			data = TexMgr_PadImageW (data, glt->width, glt->height, padbyte);
			glt->width = TexMgr_Pad(glt->width);
			padw = true;
		}
		if ((int) glt->height < TexMgr_SafeTextureSize(glt->height))
		{
			data = TexMgr_PadImageH (data, glt->width, glt->height, padbyte);
			glt->height = TexMgr_Pad(glt->height);
			padh = true;
		}
	}

	// convert to 32bit
	// QVR BEGIN: the sight's front post in its own colour (vr_sight_front_hue_shift)
	{
		byte *data8 = data; // (8to32 copies into the hunk: the indices stay readable)
		data = (byte *)TexMgr_8to32(data, glt->width * glt->height * glt->depth, usepal);
		VR_SightFront (glt->name, data8, (unsigned *)data, glt->width, glt->height, glt->source_width, glt->source_height); // QVR: its front post in its own colour (vr_sight_front_hue_shift)
	}
	// QVR END

	// fix edges
	if (glt->flags & TEXPREF_ALPHA)
		TexMgr_AlphaEdgeFix (data, glt->width, glt->height);
	else
	{
		if (padw)
			TexMgr_PadEdgeFixW (data, glt->source_width, glt->source_height);
		if (padh)
			TexMgr_PadEdgeFixH (data, glt->source_width, glt->source_height);
	}

	// upload it
	TexMgr_LoadImage32 (glt, (unsigned *)data, heightsOnly); // QVR: CPU relief
}

/*
================
TexMgr_LoadLightmap -- handles lightmap data
================
*/
static void TexMgr_LoadLightmap (gltexture_t *glt, byte *data)
{
	// upload it
	TexMgr_UploadBegin (glt, QVK_RGBA8); // QVR: Vulkan
	TexMgr_UploadLevel (glt, 0, glt->width, glt->height, data);

	// set filter modes
	TexMgr_SetFilterModes (glt);
}

// QVR BEGIN (brushgrow): a lightmap made taller in place
/*
================
TexMgr_GrowLightmap -- QVR (brushgrow): a lightmap texture (SRC_LIGHTMAP) made `height` rows tall, its width kept:
the rows it had copied on the GPU into a new image, only the new rows uploaded, from `data` (the new size's texels, its
copy from now on: reloads read it). false: not done (not a lightmap, not taller): the caller makes it again whole.
The copy runs after this frame's uploads: what else is to be written into the old rows goes in before this call.
================
*/
qboolean TexMgr_GrowLightmap (gltexture_t *glt, int height, byte *data)
{
	qvk_image	old;
	int			oldh;

	if (!glt || glt->source_format != SRC_LIGHTMAP || (glt->flags & (TEXPREF_CUBEMAP | TEXPREF_ARRAY)) ||
		height <= glt->height || !glt->image.id || !data)
		return false;
	old = glt->image;
	oldh = glt->height;
	glt->image.id = 0;
	glt->height = height;
	glt->source_height = height;
	glt->source_offset = (src_offset_t) data;
	TexMgr_UploadBegin (glt, QVK_RGBA8);
	qvk_copy (qvk_stream_cmd (QVK_BEFORE), glt->image, 0, 0, 0, 0, old, 0, 0, (qvk_rect) {0, 0, glt->width, oldh});
	qvk_image_write (glt->image, 0, 0, (qvk_rect) {0, oldh, glt->width, height - oldh}, data + (size_t) oldh * glt->width * 4, glt->width * 4);
	qvk_image_destroy (&old);
	TexMgr_SetFilterModes (glt);
	return true;
}
// QVR END

/*
================
TexMgr_LoadImageEx -- the one entry point for loading all textures
================
*/
gltexture_t *TexMgr_LoadImageEx (qmodel_t *owner, const char *name, int width, int height, int depth, enum srcformat format,
			       byte *data, const char *source_file, src_offset_t source_offset, unsigned flags)
{
	unsigned short crc = 0;
	gltexture_t *glt = NULL;
	int mark;

	if (isDedicated)
		return NULL;

	// cubemaps/arrays are only partially implemented, disable unsupported flags
	if (flags & (TEXPREF_ARRAY | TEXPREF_CUBEMAP))
		flags = (flags & ~(TEXPREF_OVERWRITE | TEXPREF_PAD)) | TEXPREF_NOPICMIP;

	// cache check
	if (data && (flags & TEXPREF_OVERWRITE))
	{
		switch (format)
		{
		case SRC_INDEXED:
			crc = CRC_Block(data, width * height * depth);
			break;
		case SRC_LIGHTMAP:
			crc = CRC_Block(data, width * height * depth * lightmap_bytes);
			break;
		case SRC_RGBA:
			crc = CRC_Block(data, width * height * depth * 4);
			break;
		default: /* not reachable but avoids compiler warnings */
			crc = 0;
			break;
		}

		if ((glt = TexMgr_FindTexture (owner, name)) && glt->source_crc == crc)
			return glt;
	}

	if (!glt)
		glt = TexMgr_NewTexture ();

	// copy data
	glt->owner = owner; // QVR: Vulkan
	q_strlcpy (glt->name, name, sizeof(glt->name));
	glt->width = width;
	glt->height = height;
	glt->depth = depth; // QVR: Vulkan
	glt->flags = flags;
	glt->shirt = -1;
	glt->pants = -1;
	q_strlcpy (glt->source_file, source_file, sizeof(glt->source_file));
	glt->source_offset = source_offset;
	glt->source_format = format;
	glt->source_width = width;
	glt->source_height = height;
	glt->source_crc = crc;

	//upload it
	mark = Hunk_LowMark();

	switch (glt->source_format)
	{
	case SRC_INDEXED:
		TexMgr_LoadImage8 (glt, data, false); // QVR: GPU upload
		break;
	case SRC_LIGHTMAP:
		TexMgr_LoadLightmap (glt, data);
		break;
	case SRC_RGBA:
		TexMgr_LoadImage32 (glt, (unsigned *)data, false); // QVR: GPU upload
		break;
	} // QVR: Vulkan

	Hunk_FreeToLowMark(mark);

	return glt;
}

#include "vr/iw/gl_texmgr_normalmaps.c" // QVR: normal maps as textures and the textures' memory count (moved out as it was)
/*
================
TexMgr_LoadImage
================
*/
gltexture_t *TexMgr_LoadImage (qmodel_t *owner, const char *name, int width, int height, enum srcformat format,
			       byte *data, const char *source_file, src_offset_t source_offset, unsigned flags)
{
	VR_TRACY_SCOPE("Texture preparation"); // QVR: the preparation's profiler zone (Tracy)
	return TexMgr_LoadImageEx (owner, name, width, height, 1, format, data, source_file, source_offset, flags);
}


/*
================================================================================

	COLORMAPPING AND TEXTURE RELOADING

================================================================================
*/

/*
================
TexMgr_ReloadImage -- reloads a texture, and colormaps it if needed
================
*/
static void TexMgr_ReloadImageMode (gltexture_t *glt, int shirt, int pants, qboolean heightsOnly) // QVR: CPU relief
{
	byte	translation[256];
	byte	*src, *dst, *data = NULL, *translated;
	int		mark, size, i;
	enum srcformat fmt = glt->source_format;

	// QVR BEGIN (splitprof): uploaded another way, its images kept aside (and its key) go
	if (!heightsOnly && !texmgr_variantreload) // QVR
	{
		TexMgr_VariantsDrop (glt);
		texmgr_variantkey[glt - gltextures_base] = 0;
	}
	// QVR END

//
// get source data
//
	mark = Hunk_LowMark ();

	if (glt->source_file[0] && glt->source_offset) {
		//lump inside file
		FILE *f;
		int sz;
		COM_FOpenFile(glt->source_file, &f, NULL);
		if (!f) goto invalid;
		fseek (f, glt->source_offset, SEEK_CUR);
		size = glt->source_width * glt->source_height;
		/* should be SRC_INDEXED, but no harm being paranoid:  */
		if (glt->source_format == SRC_RGBA) {
			size *= 4;
		}
		else if (glt->source_format == SRC_LIGHTMAP) {
			size *= lightmap_bytes;
		}
		data = (byte *) Hunk_Alloc (size); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)
		sz = (int) fread (data, 1, size, f);
		fclose (f);
		if (sz != size) {
			Hunk_FreeToLowMark(mark);
			Host_Error("Read error for %s", glt->name);
		}
	}
	else if (glt->source_file[0] && !glt->source_offset) {
		if (!texmgr_inplace || !(data = VR_TexTweakImage (glt->source_file, (int *)&glt->source_width, (int *)&glt->source_height, &fmt))) // QVR (textweaks): decoded once while its look is edited
		data = Image_LoadImage (glt->source_file, (int *)&glt->source_width, (int *)&glt->source_height, &fmt); //simple file
	}
	else if (!glt->source_file[0] && glt->source_offset) {
		data = (byte *) glt->source_offset; //image in memory
		// QVR BEGIN: a copy (the upload mipmaps RGBA in place; the source must stay whole: vr/vr_geomod_rock.cpp's relief maps)
		if (glt->source_format == SRC_RGBA)
		{
			size = glt->source_width * glt->source_height * 4;
			data = (byte *) memcpy (Hunk_Alloc (size), data, size);
		}
		// QVR END
	}
	if (!data && shirt > -1 && pants > -1) {
invalid:	Con_Printf ("TexMgr_ReloadImage: invalid source for %s\n", glt->name);
		Hunk_FreeToLowMark(mark);
		return;
	}

	// QVR BEGIN: missing or changed relief source
	if (heightsOnly && (!data || fmt != glt->source_format))
	{
		Hunk_FreeToLowMark (mark);
		return;
	}
	// QVR END
	if (fmt != glt->source_format)
		Sys_Error ("Texture %s changed format from %i to %i", glt->name, glt->source_format, fmt);

	glt->width = glt->source_width;
	glt->height = glt->source_height;
//
// apply shirt and pants colors
//
// if shirt and pants are -1,-1, use existing shirt and pants colors
// if existing shirt and pants colors are -1,-1, don't bother colormapping
	if (shirt > -1 && pants > -1)
	{
		if (glt->source_format == SRC_INDEXED)
		{
			glt->shirt = shirt;
			glt->pants = pants;
		}
		else
			Con_DPrintf ("TexMgr_ReloadImage: can't colormap a non SRC_INDEXED texture: %s\n", glt->name);
	}
	if (glt->shirt > -1 && glt->pants > -1)
	{
		//create new translation table
		for (i = 0; i < 256; i++)
			translation[i] = i;

		shirt = glt->shirt * 16;
		if (shirt < 128)
		{
			for (i = 0; i < 16; i++)
				translation[TOP_RANGE+i] = shirt + i;
		}
		else
		{
			for (i = 0; i < 16; i++)
				translation[TOP_RANGE+i] = shirt+15-i;
		}

		pants = glt->pants * 16;
		if (pants < 128)
		{
			for (i = 0; i < 16; i++)
				translation[BOTTOM_RANGE+i] = pants + i;
		}
		else
		{
			for (i = 0; i < 16; i++)
				translation[BOTTOM_RANGE+i] = pants+15-i;
		}

		//translate texture
		size = glt->width * glt->height;
		dst = translated = (byte *) Hunk_Alloc (size); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)
		src = data;

		for (i = 0; i < size; i++)
			*dst++ = translation[*src++];

		data = translated;
	}
//
// upload it
//
	// QVR BEGIN: textweaks: baked in place: its image stays
	if (texmgr_inplace && !data) // its source gone: it keeps its image
	{
		Hunk_FreeToLowMark (mark);
		return;
	}
	if (!heightsOnly && !texmgr_inplace) // (TexMgr_UploadBegin keeps its image, or makes a new one)
		TexMgr_DeleteImage (glt);
	// QVR END

	switch (glt->source_format)
	{
	case SRC_INDEXED:
		TexMgr_LoadImage8 (glt, data, heightsOnly); // QVR: CPU relief
		break;
	case SRC_LIGHTMAP:
		TexMgr_LoadLightmap (glt, data);
		break;
	case SRC_RGBA:
		TexMgr_LoadImage32 (glt, (unsigned *)data, heightsOnly); // QVR: CPU relief
		break;
	}

	// QVR BEGIN: textweaks: the same texture
	if (heightsOnly || texmgr_inplace)
	{
		Hunk_FreeToLowMark (mark);
		return;
	}
	// QVR END

	Hunk_FreeToLowMark(mark);
}

// QVR BEGIN: reuse the source, mip and normal conversion without touching the live GPU texture.
void TexMgr_ReloadImage (gltexture_t *glt, int shirt, int pants)
{
	TexMgr_ReloadImageMode (glt, shirt, pants, false);
}

int TexMgr_HeightSlot (const gltexture_t *nm)
{
	return (int)(nm - gltextures_base);
}

void TexMgr_ReadHeights (gltexture_t *nm)
{
	gltexture_t saved = *nm;
	int slot = TexMgr_HeightSlot (nm);
	byte kind = normalmap_kind[slot];
	TexMgr_ReloadImageMode (nm, -1, -1, true);
	normalmap_kind[slot] = kind;
	*nm = saved;
}
// QVR END

#include "vr/iw/gl_texmgr_tweaks.c" // QVR (textweaks): a map texture's look baked into its texels
/*
================
TexMgr_ReloadImages -- reloads all texture images. called only by vid_restart
================
*/
void TexMgr_ReloadImages (void)
{
	gltexture_t *glt;
	VR_LoadJobsJoin (); // QVR: the skins' normal maps made on jobs uploaded first (vr/vr_normalmaps.cpp)

// ericw -- tricky bug: if the hunk is almost full, an allocation in TexMgr_ReloadImage
// triggers cache items to be freed, which calls back into TexMgr to free the
// texture. If this frees 'glt' in the loop below, the active_gltextures
// list gets corrupted.
// A test case is jam3_tronyn.bsp with -heapsize 65536, and do several mode
// switches/fullscreen toggles
// 2015-09-04 -- Cache_Flush workaround was causing issues (http://sourceforge.net/p/quakespasm/bugs/10/)
// switching to a boolean flag.
	in_reload_images = true;

	for (glt = active_gltextures; glt; glt = glt->next) // QVR: Vulkan
		TexMgr_ReloadImage (glt, -1, -1); // QVR: Vulkan

	in_reload_images = false;
}

// QVR BEGIN: the sights' textures reloaded by name (vr_sights.cpp)
/*
================
TexMgr_ReloadImagesNamed -- QVR: reloads the textures whose names start with `prefix` (vr_sights.cpp: a sighted
weapon's skins, as vr_sight_hue changes)
================
*/
void TexMgr_ReloadImagesNamed (const char *prefix)
{
	gltexture_t *glt;
	size_t len = strlen (prefix);
	VR_LoadJobsJoin (); // QVR: the skins' normal maps made on jobs uploaded first (vr/vr_normalmaps.cpp)

	in_reload_images = true; // no texture freed under the walk (see TexMgr_ReloadImages)
	for (glt = active_gltextures; glt; glt = glt->next)
		if (!q_strncasecmp (glt->name, prefix, (int) len))
			TexMgr_ReloadImage (glt, -1, -1);
	in_reload_images = false;
}

/*
================
TexMgr_SwapImagesNamed -- QVR (splitprof): the textures whose names start with `prefix` given their image for `key`
(nonzero: vr_sights.cpp's colour, a splitscreen seat's): the one kept aside for it if there is one, else uploaded as
TexMgr_ReloadImagesNamed does; the image each leaves is kept aside under its own key (gl_texmgr_variants.c)
================
*/
void TexMgr_SwapImagesNamed (const char *const *prefixes, int numprefixes, unsigned int key)
{
	int i;
	VR_LoadJobsJoin (); // the skins' normal maps made on jobs uploaded first (vr/vr_normalmaps.cpp)

	// the textures named so, found again only when a texture was made or freed since (a walk of them all and the names
	// compared, twice a frame with 2 seats, cost more than the swaps)
	if (texmgr_swapprefixes != prefixes || texmgr_swapcount != numgltextures || texmgr_swapfrees != texmgr_frees)
	{
		gltexture_t *glt;
		texmgr_swapprefixes = prefixes;
		texmgr_swapcount = numgltextures;
		texmgr_swapfrees = texmgr_frees;
		texmgr_swapnum = 0;
		for (glt = active_gltextures; glt && texmgr_swapnum < TEXSWAPLIST; glt = glt->next)
			for (i = 0; i < numprefixes; i++)
				if (!q_strncasecmp (glt->name, prefixes[i], (int) strlen (prefixes[i])))
				{
					texmgr_swaplist[texmgr_swapnum++] = glt;
					break;
				}
	}

	in_reload_images = true; // no texture freed under the walk (see TexMgr_ReloadImages)
	for (i = 0; i < texmgr_swapnum; i++)
	{
		gltexture_t *glt = texmgr_swaplist[i];
		unsigned int was = texmgr_variantkey[glt - gltextures_base];
		texvariant_t got;
		if (was == key)
			continue;
		if (TexMgr_VariantPop (glt, key, &got)) // (taken out before the one it leaves goes in: see TexMgr_VariantPop)
		{
			TexMgr_VariantStash (glt);
			TexMgr_VariantApply (glt, &got);
			texmgr_variantswaps++;
			continue;
		}
		TexMgr_VariantStash (glt);
		texmgr_variantreload = true;
		TexMgr_ReloadImage (glt, -1, -1);
		texmgr_variantreload = false;
		texmgr_variantuploads++;
		if (glt->image.id)
			texmgr_variantkey[glt - gltextures_base] = key;
		else if (TexMgr_VariantPop (glt, was, &got)) // (its source unreadable: it keeps the image it had, as a reload does)
			TexMgr_VariantApply (glt, &got);
	}
	in_reload_images = false;
}

// QVR END
/*
================
TexMgr_ReloadNobrightImages -- reloads all texture that were loaded with the nobright palette.  called when gl_fullbrights changes // QVR: Vulkan
================
*/
void TexMgr_ReloadNobrightImages (void) // QVR: Vulkan
{
	gltexture_t *glt; // QVR: Vulkan

	for (glt = active_gltextures; glt; glt = glt->next) // QVR: Vulkan
		if (glt->flags & (TEXPREF_NOBRIGHT|TEXPREF_ALPHABRIGHT))
			TexMgr_ReloadImage(glt, -1, -1);
}

#include "vr/iw/gl_texmgr_reloadalpha.c" // QVR: the alpha-tested textures reloaded, their mips made again (vr_alpha_coverage) (moved out as it was)
/*
================
TexMgr_Use -- the texture as a draw's block or a view takes it: marked as used this frame (TexMgr_FrameUsage); of // QVR: Vulkan
NULL: nulltexture's
================
*/
qvk_tex TexMgr_Use (gltexture_t *glt) // QVR: Vulkan
{
// QVR BEGIN: Vulkan
	if (!glt)
		glt = nulltexture;
	glt->visframe = r_framecount;
	return glt->texnum;
// QVR END
}

// QVR BEGIN: Vulkan: the palette's table and its remapping by qvk
/*
================================================================================

	PALETTIZATION

================================================================================
*/

qvk_tex			gl_palette_lut; // the nearest colour of 128 x 128 x 128 (QVK_R8UI, 3D)
static qvk_image	palette_lut;
static qvk_buffer	palette_buffer[2]; // original + postprocessed

static unsigned int cached_palette[256];
static softemu_metric_t cached_softemu_metric = SOFTEMU_METRIC_INVALID;
static float cached_gamma;
static float cached_contrast;
static vec4_t cached_blendcolor;

/*
================
GLPalette_InvalidateRemapped
================
*/
static void GLPalette_InvalidateRemapped (void)
{
	int i;
	cached_gamma = -1.f;
	cached_contrast = -1.f;
	for (i = 0; i < 4; i++)
		cached_blendcolor[i] = -1.f;
}

/*
================
GLPalette_DeleteResources
================
*/
void GLPalette_DeleteResources (void)
{
	gl_palette_lut = 0;
	qvk_image_destroy (&palette_lut);
	qvk_buffer_destroy (&palette_buffer[1]);
	qvk_buffer_destroy (&palette_buffer[0]);
}

/*
================
GLPalette_CreateResources
================
*/
void GLPalette_CreateResources (void)
{
	const qvk_image_desc desc = {.name = "palette lut", .format = QVK_R8UI, .kind = QVK_3D, .width = 128, .height = 128, .depth = 128, .use = QVK_STORED};

	palette_lut = qvk_image_create (&desc);
	gl_palette_lut = qvk_sample (palette_lut, QVK_NEAREST);
	palette_buffer[0] = qvk_buffer_create ("src palette buffer", sizeof (d_8to24table), NULL);
	palette_buffer[1] = qvk_buffer_create ("remapped palette buffer", sizeof (d_8to24table), NULL);

	memset (cached_palette, 0, sizeof (cached_palette));
	cached_softemu_metric = SOFTEMU_METRIC_INVALID;
	GLPalette_InvalidateRemapped ();
}

/*
================
GLPalette_Range -- the 256 colours GLPalette_Postprocess chose, for a shader's PaletteBuffer
================
*/
qvk_range GLPalette_Range (int palette)
{
	return qvk_all (palette_buffer[palette ? 1 : 0]);
}

/*
================
GLPalette_UpdateLookupTable
================
*/
void GLPalette_UpdateLookupTable (void)
{
	softemu_metric_t metric;
	qvk_cmd *c;

	if (r_softemu_metric.value < 0.f)
	{
		qboolean oklab =
			softemu != SOFTEMU_BANDED ||
			cls.state != ca_connected ||
			cls.signon != SIGNONS ||
			!cl.worldmodel ||
			cl.worldmodel->litfile
		;
		metric = oklab ? SOFTEMU_METRIC_OKLAB : SOFTEMU_METRIC_NAIVE;
	}
	else
	{
		metric = (int)r_softemu_metric.value;
		metric = CLAMP (0, (int)metric, SOFTEMU_METRIC_COUNT - 1);
	}

	SDL_assert ((unsigned)metric < SOFTEMU_METRIC_COUNT);

	if (cached_softemu_metric == metric && !memcmp (cached_palette, d_8to24table, sizeof (cached_palette)))
		return;

	cached_softemu_metric = metric;
	memcpy (cached_palette, d_8to24table, sizeof (cached_palette));
	GLPalette_InvalidateRemapped ();

	qvk_buffer_write (palette_buffer[0], 0, d_8to24table, sizeof (d_8to24table));
	c = qvk_stream_cmd (QVK_BEFORE);
	qvk_label_begin (c, "cs: palette lut");
	{
		// (all 128 slices at once: a group is a row of 128, and the shader takes its slice from the group's own z)
		const qvk_block_palette_init block = {.Offset = 0};
		const qvk_bind		 source = {0, qvk_all (palette_buffer[0])};
		const qvk_bind_image lut = {0, palette_lut, 0};
		const qvk_dispatch_desc d = {.program = (uint16_t) QVK_PALETTE_INIT_AT (metric), .block = &block, .blocksize = sizeof (block),
			.storage = &source, .numstorage = 1, .images = &lut, .numimages = 1, .x = 1, .y = 128, .z = 128};
		qvk_dispatch (c, &d);
	}
	qvk_label_end (c);
}

/*
================
GLPalette_Postprocess

Applies viewblend, gamma, and contrast if needed

Returns index of palette buffer to use (GLPalette_Range):
0 = original palette
1 = postprocessed palette
================
*/
int GLPalette_Postprocess (void)
{
	const float *blend;

	if (!softemu)
		return 0;

	blend = (V_SeatView ()->blend[3] && gl_polyblend.value) ? V_SeatView ()->blend : vec4_origin; // QVR: splitscreen: the seat's view blend (was v_blend)

	/* can we use the original palette? */
	if (vid_gamma.value == 1.f &&
		vid_contrast.value == 1.f &&
		blend[3] == 0.f)
		return 0;

	/* no change since last time? */
	if (cached_gamma == vid_gamma.value &&
		cached_contrast == vid_contrast.value &&
		memcmp (cached_blendcolor, blend, 4 * sizeof (float)) == 0)
		return 1;

	cached_gamma = vid_gamma.value;
	cached_contrast = vid_contrast.value;
	memcpy (cached_blendcolor, blend, 4 * sizeof (float));

	{
		const qvk_block_palette_postprocess block = {.BlendColor = {blend[0], blend[1], blend[2], blend[3]},
			.GammmaContrast = {vid_gamma.value, CLAMP (1.0f, vid_contrast.value, 2.0f)}};
		const qvk_bind buffers[2] = {{0, qvk_all (palette_buffer[0])}, {1, qvk_all (palette_buffer[1])}};
		const qvk_dispatch_desc d = {.program = QVK_PALETTE_POSTPROCESS, .block = &block, .blocksize = sizeof (block),
			.storage = buffers, .numstorage = 2, .x = 256/64, .y = 1, .z = 1};
		qvk_cmd *c = qvk_stream_cmd (QVK_BEFORE);
		qvk_label_begin (c, "Postprocess palette");
		qvk_dispatch (c, &d);
		qvk_label_end (c);
	}

	return 1;
}

// QVR END
// QVR BEGIN: Tracy builds only: the textures' memory (TexMgr_TracyBytes)
#ifdef QVR_TRACY
double TexMgr_TracyBytes(void)
{
    gltexture_t *glt;
    double bytes = 0;
    for(glt = active_gltextures; glt; glt = glt->next)
        bytes += (double)glt->width * glt->height * glt->depth * (glt->flags & TEXPREF_CUBEMAP ? 6 : 1)
            * 4 * (glt->flags & TEXPREF_MIPMAP ? 4.0 / 3.0 : 1);
    return bytes;
}
#endif
// QVR END
