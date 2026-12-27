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
// r_misc.c

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "q_debug_boxes.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "SDL_assert.h"
#include "r_passes.h"
#include "SDL_stdinc.h"
#include "SDL_cpuinfo.h"
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
#include "vr/vr_tracy.h"
// QVR END

//johnfitz -- new cvars
extern cvar_t r_clearcolor;
extern cvar_t r_flatlightstyles;
extern cvar_t r_lerplightstyles;
extern cvar_t gl_fullbrights;
extern cvar_t gl_farclip;
extern cvar_t gl_overbright_models;
extern cvar_t r_waterwarp;
extern cvar_t r_oldskyleaf;
extern cvar_t r_drawworld;
extern cvar_t r_showtris;
extern cvar_t r_showbboxes;
extern cvar_t r_showbboxes_think;
extern cvar_t r_showbboxes_health;
extern cvar_t r_showbboxes_links;
extern cvar_t r_showbboxes_targets;
extern cvar_t r_showfields;
extern cvar_t r_showfields_align;
extern cvar_t r_lerpmodels;
extern cvar_t r_lerpmove;
extern cvar_t r_nolerp_list;
extern cvar_t r_noshadow_list;
extern cvar_t r_showskel;
//johnfitz
extern cvar_t gl_zfix; // QuakeSpasm z-fighting fix
extern cvar_t r_alphasort;
extern cvar_t r_oit;
extern cvar_t r_dither;

#if defined(USE_SIMD)
extern cvar_t r_simd;
#endif
qboolean use_simd;

extern gltexture_t *playertextures[MAX_SCOREBOARD]; //johnfitz

extern char r_showbboxes_filter_strings[MAXCMDLINE];
extern qboolean r_showbboxes_filter_byindex;

/*
====================
R_ShowbboxesFilter_f
====================
*/
static void R_ShowbboxesFilter_f (void)
{
	if (Cmd_Argc () >= 2)
	{
		int i, len, ofs;
		r_showbboxes_filter_byindex = false;
		for (i = 1, ofs = 0; i < Cmd_Argc (); i++)
		{
			const char *arg = Cmd_Argv (i);
			if (!*arg)
				continue;
			len = strlen (arg) + 1;
			if (ofs + len + 1 > (int) countof (r_showbboxes_filter_strings))
			{
				Con_Warning ("overflow at \"%s\"\n", arg);
				break;
			}
			r_showbboxes_filter_byindex |= (arg[0] == '#');
			memcpy (&r_showbboxes_filter_strings[ofs], arg, len);
			ofs += len;
		}
		r_showbboxes_filter_strings[ofs++] = '\0';
	}
	else
	{
		const char *p = r_showbboxes_filter_strings;
		Con_SafePrintf ("\"r_showbboxes_filter\" is");
		if (!*p)
			Con_SafePrintf (" \"\"");
		else do
		{
			Con_SafePrintf (" \"%s\"", p);
			p += strlen (p) + 1;
		} while (*p);
		Con_SafePrintf ("\n");
	}
}

/*
====================
R_ShowbboxesFilter_Completion_f -- tab completion for r_showbboxes_filter
====================
*/
// QVR BEGIN: linked entity completion uses the same snapshot as the overlay.
extern debug_boxes_t bbox_edicts;

static void R_CompleteLinked (const char *partial, const char *format)
{
	for (int i = 0; i < (int)VEC_SIZE (bbox_edicts.linked); i++)
	{
		const debug_box_t *ed = &bbox_edicts.boxes[bbox_edicts.linked[i]];
		Con_AddToTabList (va (format, ed->number), partial, bbox_edicts.names + ed->name);
	}
}

static void R_CompleteEdict (const char *partial)
{
	if (Cmd_Argc () <= 2)
		R_CompleteLinked (partial, "%d");
}

static void R_CompleteClass (const char *name, const char *partial)
{
	Con_AddToTabList (name, partial, "#");
}

static void R_ShowbboxesFilter_Completion_f (const char *partial)
{
	if (*partial == '#')
		R_CompleteLinked (partial, "#%d");
	else
		Host_DebugQueries ()->classnames (CL_SeatIndex (), partial, R_CompleteClass); // QVR: local inspector
}
// QVR END

/*
====================
R_ShowbboxesFilterClear_f
====================
*/
static void R_ShowbboxesFilterClear_f (void)
{
	r_showbboxes_filter_strings[0] = '\0';
	r_showbboxes_filter_byindex = false;
}

/*
====================
R_Fullbrights_f -- johnfitz -- QVR: the renderer's fullbrights
====================
*/
static void R_Fullbrights_f (cvar_t *var) // QVR: the renderer's fullbrights
{
	TexMgr_ReloadNobrightImages ();
}

/*
====================
R_SetClearColor_f -- johnfitz
====================
*/
static void R_SetClearColor_f (cvar_t *var)
{
	byte	*rgb;
	int		s;

	s = (int)r_clearcolor.value & 0xFF;
	rgb = (byte*)(d_8to24table + s);
	// QVR BEGIN: the scene's passes clear to it (r_passes.c)
	r_clearvalue[0] = rgb[0] / 255.f;
	r_clearvalue[1] = rgb[1] / 255.f;
	r_clearvalue[2] = rgb[2] / 255.f;
	r_clearvalue[3] = 0.f;
	// QVR END
}

/*
===============
R_Model_ExtraFlags_List_f -- johnfitz -- called when r_nolerp_list or r_noshadow_list cvar changes
===============
*/
static void R_Model_ExtraFlags_List_f (cvar_t *var)
{
	int i;
	for (i=0; i < MAX_MODELS; i++)
		Mod_SetExtraFlags (cl.model_precache[i]);
}

#if defined(USE_SIMD)
/*
====================
R_SIMD_f
====================
*/
static void R_SIMD_f (cvar_t *var)
{
#if defined(USE_SSE2)
	use_simd = SDL_HasSSE() && SDL_HasSSE2() && (var->value != 0.0f);
#else
	#error not implemented
#endif
}
#endif

/*
====================
R_SetWateralpha_f -- ericw
====================
*/
static void R_SetWateralpha_f (cvar_t *var)
{
	if (cls.signon == SIGNONS && cl.worldmodel && !(cl.worldmodel->contentstransparent&SURF_DRAWWATER) && var->value < 1)
		Con_Warning("Map does not appear to be water-vised\n");
	R_UpdateLiquidAlpha (); // QVR: as at map load (was: this value on any map, until the next)
}

/*
====================
R_SetLavaalpha_f -- ericw
====================
*/
static void R_SetLavaalpha_f (cvar_t *var)
{
	if (cls.signon == SIGNONS && cl.worldmodel && !(cl.worldmodel->contentstransparent&SURF_DRAWLAVA) && var->value && var->value < 1)
		Con_Warning("Map does not appear to be lava-vised\n");
	R_UpdateLiquidAlpha (); // QVR: as at map load (was: this value on any map, until the next)
}

/*
====================
R_SetTelealpha_f -- ericw
====================
*/
static void R_SetTelealpha_f (cvar_t *var)
{
	if (cls.signon == SIGNONS && cl.worldmodel && !(cl.worldmodel->contentstransparent&SURF_DRAWTELE) && var->value && var->value < 1)
		Con_Warning("Map does not appear to be tele-vised\n");
	R_UpdateLiquidAlpha (); // QVR: as at map load (was: this value on any map, until the next)
}

/*
====================
R_SetSlimealpha_f -- ericw
====================
*/
static void R_SetSlimealpha_f (cvar_t *var)
{
	if (cls.signon == SIGNONS && cl.worldmodel && !(cl.worldmodel->contentstransparent&SURF_DRAWSLIME) && var->value && var->value < 1)
		Con_Warning("Map does not appear to be slime-vised\n");
	// QVR BEGIN: the liquids' alphas from the settings, the map's vis and its keys (was: the cvar's value on any map)
	R_UpdateLiquidAlpha (); // QVR: as at map load (was: this value on any map, until the next)
}

// QVR: the map's own liquid alphas (its worldspawn keys wateralpha, lavaalpha, telealpha, slimealpha; < 0: none)
static float worldspawn_wateralpha = -1.f, worldspawn_lavaalpha = -1.f, worldspawn_telealpha = -1.f, worldspawn_slimealpha = -1.f;

/*
====================
R_UpdateLiquidAlpha -- QVR

The liquids' alphas (map_*) from the Transparency settings (r_wateralpha, r_lavaalpha, r_telealpha, r_slimealpha), at
map load and as one of them changes, so what the menu shows is what applies: each only on the liquids the map is
vised for (r_novis: all), the others opaque. The map's own worldspawn keys win over them only with
vr_map_liquid_alpha (Ironwail's rule; by default the player's settings do).
====================
*/
void R_UpdateLiquidAlpha (void)
{
	int vised = SURF_DRAWWATER | SURF_DRAWLAVA | SURF_DRAWTELE | SURF_DRAWSLIME;
	qboolean keys = VR_MapLiquidAlpha ();

	if (cl.worldmodel && !r_novis.value)
		vised = cl.worldmodel->contentstransparent;

	map_fallbackalpha = r_wateralpha.value;
	map_wateralpha = (vised & SURF_DRAWWATER) ? r_wateralpha.value : 1;
	map_lavaalpha = (vised & SURF_DRAWLAVA) ? r_lavaalpha.value : 1;
	map_telealpha = (vised & SURF_DRAWTELE) ? r_telealpha.value : 1;
	map_slimealpha = (vised & SURF_DRAWSLIME) ? r_slimealpha.value : 1;

	if (keys && worldspawn_wateralpha >= 0)
		map_wateralpha = worldspawn_wateralpha;
	if (keys && worldspawn_lavaalpha >= 0)
		map_lavaalpha = worldspawn_lavaalpha;
	if (keys && worldspawn_telealpha >= 0)
		map_telealpha = worldspawn_telealpha;
	if (keys && worldspawn_slimealpha >= 0)
		map_slimealpha = worldspawn_slimealpha;
}

/*
====================
R_SetNovis_f -- QVR: every liquid see-through at its setting from now on (or back to the map's vis)
====================
*/
static void R_SetNovis_f (cvar_t *var)
{
	R_UpdateLiquidAlpha ();
	// QVR END
}

/*
====================
R_WaterAlphaForTextureType -- QVR: the renderer's water opacity
====================
*/
float R_WaterAlphaForTextureType (textype_t type) // QVR: the renderer's water opacity
{
	if (type == TEXTYPE_LAVA)
		return map_lavaalpha > 0 ? map_lavaalpha : map_fallbackalpha;
	else if (type == TEXTYPE_TELE)
		return map_telealpha > 0 ? map_telealpha : map_fallbackalpha;
	else if (type == TEXTYPE_SLIME)
		return map_slimealpha > 0 ? map_slimealpha : map_fallbackalpha;
	else
		return map_wateralpha;
}


/*
===============
R_Init
===============
*/
void R_Init (void)
{
	cmd_function_t *cmd;

	Cmd_AddCommand ("timerefresh", R_TimeRefresh_f);
	Cmd_AddCommand ("vr_world_fragments", R_WorldFragments_f); // QVR: (r_world.c)
	Cmd_AddCommand ("vr_world_culled", R_WorldCulled_f); // QVR: (r_world.c)
	R_PassesInit (); // QVR: (r_passes.c)
	Cmd_AddCommand ("pointfile", R_ReadPointFile_f);
	// QVR BEGIN: the interactive client supplies completion for the server command
	cmd = Cmd_FindCommand ("edict");
	if (cmd)
		cmd->completion = R_CompleteEdict;
	// QVR END
	cmd = Cmd_AddCommand ("r_showbboxes_filter", R_ShowbboxesFilter_f);
	if (cmd)
		cmd->completion = R_ShowbboxesFilter_Completion_f;
	Cmd_AddCommand ("r_showbboxes_filter_clear", R_ShowbboxesFilterClear_f);

	Cvar_RegisterVariable (&r_norefresh);
	Cvar_RegisterVariable (&r_lightmap);
	Cvar_RegisterVariable (&r_fullbright);
	Cvar_RegisterVariable (&r_drawentities);
	Cvar_RegisterVariable (&r_drawviewmodel);
	Cvar_RegisterVariable (&r_wateralpha);
	Cvar_SetCallback (&r_wateralpha, R_SetWateralpha_f);
	Cvar_RegisterVariable (&r_litwater);
	Cvar_RegisterVariable (&r_dynamic);
	// QVR BEGIN: questopt5: the perf switches, the alias mesh pools and their info commands
#ifndef QVR_RELEASE
	Cvar_RegisterVariable (&r_perf_off);
	Cvar_SetCallback (&r_perf_off, R_PerfMaskChanged);
	R_PerfMaskChanged (&r_perf_off);
#endif
	RMesh_PoolInit (); // QVR (questopt5-12)
	Cmd_AddCommand ("r_alias_posed_box_info", R_AliasPosedBoxInfo_f); // QVR (questopt5-10)
	Cmd_AddCommand ("vr_model_light_dir_info", VR_ModelLightDirInfo_f); // QVR (questopt5-10: vr/vr_modellight.cpp)
	// QVR END
	Cvar_RegisterVariable (&r_novis);
	Cvar_SetCallback (&r_novis, R_SetNovis_f); // QVR: the liquids' alphas follow it
#if defined(USE_SIMD)
	Cvar_RegisterVariable (&r_simd);
	Cvar_SetCallback (&r_simd, R_SIMD_f);
	R_SIMD_f(&r_simd);
#endif
	Cvar_RegisterVariable (&r_speeds);
	Cvar_RegisterVariable (&r_pos);
	Cvar_RegisterVariable (&r_alphasort);
	Cvar_RegisterVariable (&r_oit);
	Cvar_RegisterVariable (&r_dither);

	Cvar_RegisterVariable (&gl_finish);
	Cvar_RegisterVariable (&gl_clear);
	Cvar_RegisterVariable (&gl_polyblend);
	Cvar_RegisterVariable (&gl_playermip);
	Cvar_RegisterVariable (&gl_nocolors);

	//johnfitz -- new cvars
	Cvar_RegisterVariable (&r_clearcolor);
	Cvar_SetCallback (&r_clearcolor, R_SetClearColor_f);
	Cvar_RegisterVariable (&r_waterwarp);
	Cvar_RegisterVariable (&r_flatlightstyles);
	Cvar_RegisterVariable (&r_lerplightstyles);
	Cvar_RegisterVariable (&r_oldskyleaf);
	Cvar_RegisterVariable (&r_drawworld);
	Cvar_RegisterVariable (&r_showtris);
	Cvar_RegisterVariable (&r_showbboxes);
	Cvar_RegisterVariable (&r_showbboxes_think);
	Cvar_RegisterVariable (&r_showbboxes_health);
	Cvar_RegisterVariable (&r_showbboxes_links);
	Cvar_RegisterVariable (&r_showbboxes_targets);
	Cvar_RegisterVariable (&r_showfields);
	Cvar_RegisterVariable (&r_showfields_align);
	Cvar_RegisterVariable (&gl_farclip);
	Cvar_RegisterVariable (&gl_fullbrights);
	Cvar_SetCallback (&gl_fullbrights, R_Fullbrights_f); // QVR: the renderer's fullbrights
	Cvar_RegisterVariable (&gl_overbright_models);
	Cvar_RegisterVariable (&r_lerpmodels);
	Cvar_RegisterVariable (&r_lerpmove);
	Cvar_RegisterVariable (&r_nolerp_list);
	Cvar_SetCallback (&r_nolerp_list, R_Model_ExtraFlags_List_f);
	Cvar_RegisterVariable (&r_noshadow_list);
	Cvar_SetCallback (&r_noshadow_list, R_Model_ExtraFlags_List_f);
	Cvar_RegisterVariable (&r_showskel);
	//johnfitz

	Cvar_RegisterVariable (&gl_zfix); // QuakeSpasm z-fighting fix
	Cvar_RegisterVariable (&r_lavaalpha);
	Cvar_RegisterVariable (&r_telealpha);
	Cvar_RegisterVariable (&r_slimealpha);
	// QVR: was Cvar_RegisterVariable (&r_scale); (flatscale: vr_flat_render_scale replaced r_scale)
	Cvar_SetCallback (&r_lavaalpha, R_SetLavaalpha_f);
	Cvar_SetCallback (&r_telealpha, R_SetTelealpha_f);
	Cvar_SetCallback (&r_slimealpha, R_SetSlimealpha_f);

	R_InitParticles ();
	R_SetClearColor_f (&r_clearcolor); //johnfitz

	Sky_Init (); //johnfitz
	Fog_Init (); //johnfitz
}

/*
===============
R_TranslatePlayerSkin -- johnfitz -- rewritten.  also, only handles new colors, not new skins
===============
*/
void R_TranslatePlayerSkin (int playernum)
{
	int			top, bottom;

	top = (cl.scores[playernum].colors & 0xf0)>>4;
	bottom = cl.scores[playernum].colors &15;

	//FIXME: if gl_nocolors is on, then turned off, the textures may be out of sync with the scoreboard colors.
	if (!gl_nocolors.value)
	{
		if (playertextures[playernum])
			TexMgr_ReloadImage (playertextures[playernum], top, bottom);
	}
}

/*
===============
R_TranslateNewPlayerSkin -- johnfitz -- split off of TranslatePlayerSkin -- this is called when
the skin or model actually changes, instead of just new colors
added bug fix from bengt jardup
===============
*/
void R_TranslateNewPlayerSkin (int playernum)
{
	char		name[64];
	byte		*pixels;
	aliashdr_t	*paliashdr;
	entity_t	*e;
	int		skinnum;

//get correct texture pixels
	e = &cl_entities[1+playernum];

	if (!e->model || e->model->type != mod_alias)
		return;

	paliashdr = (aliashdr_t *)Mod_Extradata (e->model);

	skinnum = e->skinnum;

	//TODO: move these tests to the place where skinnum gets received from the server
	if (skinnum < 0 || skinnum >= paliashdr->numskins)
	{
		Con_DPrintf("(%d): Invalid player skin #%d\n", playernum, skinnum);
		skinnum = 0;
	}

	pixels = (byte *)paliashdr + paliashdr->texels[skinnum]; // This is not a persistent place!

//upload new image
	q_snprintf(name, sizeof(name), "player_%i", playernum);
	playertextures[playernum] = TexMgr_LoadImage (e->model, name, paliashdr->skinwidth, paliashdr->skinheight,
		paliashdr->gltextures[skinnum][0]->source_format, pixels, paliashdr->gltextures[skinnum][0]->source_file, paliashdr->gltextures[skinnum][0]->source_offset, TEXPREF_PAD | TEXPREF_OVERWRITE);

//now recolor it
	R_TranslatePlayerSkin (playernum);
}

/*
===============
R_NewGame -- johnfitz -- handle a game switch
===============
*/
void R_NewGame (void)
{
	int i;

	//clear playertexture pointers (the textures themselves were freed by texmgr_newgame)
	for (i=0; i<MAX_SCOREBOARD; i++)
		playertextures[i] = NULL;
}

// QVR BEGIN: the players' coloured skins freed before TexMgr_NewGame
/*
=============
R_FreePlayerTextures -- QVR: the players' coloured skins freed before TexMgr_NewGame (it keeps a kept player model's
textures, and these are made again on demand)
=============
*/
void R_FreePlayerTextures (void)
{
	int i;

	for (i = 0; i < MAX_SCOREBOARD; i++)
	{
		if (playertextures[i])
			TexMgr_FreeTexture (playertextures[i]);
		playertextures[i] = NULL;
	}
}

// QVR END
/*
=============
R_ParseWorldspawn

called at map load
=============
*/
static void R_ParseWorldspawn (void)
{
	char key[128], value[4096];
	const char *data;

	// QVR: the map's keys kept, R_UpdateLiquidAlpha applies them with the settings (now, and as they change)
	worldspawn_wateralpha = worldspawn_lavaalpha = worldspawn_telealpha = worldspawn_slimealpha = -1.f;
	R_UpdateLiquidAlpha ();

	data = COM_Parse(cl.worldmodel->entities);
	if (!data)
		return; // error
	if (com_token[0] != '{')
		return; // error

	while (1)
	{
		data = COM_Parse(data);
		if (!data)
			return; // error
		if (com_token[0] == '}')
			break; // end of worldspawn
		if (com_token[0] == '_')
			q_strlcpy(key, com_token + 1, sizeof(key));
		else
			q_strlcpy(key, com_token, sizeof(key));
		while (key[0] && key[strlen(key)-1] == ' ') // remove trailing spaces
			key[strlen(key)-1] = 0;
		data = COM_ParseEx(data, CPE_ALLOWTRUNC);
		if (!data)
			return; // error
		q_strlcpy(value, com_token, sizeof(value));

		// QVR BEGIN: AD support (its water key); the map's own liquid alphas kept apart from the settings
		if (!strcmp("wateralpha", key) || !strcmp("water_alpha", key)) // QVR: AD support: Arcane Dimensions' key (its QuakeC set r_wateralpha)
		{
			worldspawn_wateralpha = q_max (0.f, atof(value)); // QVR: kept (was: map_wateralpha, over the setting)
			R_UpdateLiquidAlpha ();
		}
		// QVR END

		if (!strcmp("lavaalpha", key))
		// QVR BEGIN: the map's own liquid alphas kept apart from the settings
		{
			worldspawn_lavaalpha = q_max (0.f, atof(value)); // QVR: kept (was: map_lavaalpha, over the setting)
			R_UpdateLiquidAlpha ();
		}
		// QVR END

		if (!strcmp("telealpha", key))
		// QVR BEGIN: the map's own liquid alphas kept apart from the settings
		{
			worldspawn_telealpha = q_max (0.f, atof(value)); // QVR: kept (was: map_telealpha, over the setting)
			R_UpdateLiquidAlpha ();
		}
		// QVR END

		if (!strcmp("slimealpha", key))
		// QVR BEGIN: the map's own liquid alphas kept apart from the settings
		{
			worldspawn_slimealpha = q_max (0.f, atof(value)); // QVR: kept (was: map_slimealpha, over the setting)
			R_UpdateLiquidAlpha ();
		}
		// QVR END
	}
}


/*
===============
R_NewMap
===============
*/
void R_NewMap (void)
{
	int		i;

	for (i=0 ; i<256 ; i++)
		d_lightstylevalue[i] = 264;		// normal light value

	R_ClearEfrags ();
	r_viewleaf = NULL;
	R_ClearParticles ();
	VEC_CLEAR (r_pointfile);

	// QVR BEGIN: Vulkan brush buffers
	R_BuildLightmaps ();
	VR_TimeMark ("R_NewMap: lightmaps"); // QVR
	R_DeleteBModelBuffers ();
	R_BuildBModelVertexBuffer ();
	R_BuildBModelMarkBuffers ();
	VR_RuntimeBrushesUpload (); // QVR: the runtime brushes into their slots again (vr/vr_brushes.cpp)
	VR_TimeMark ("R_NewMap: brush model buffers"); // QVR
	// QVR END
	//ericw -- no longer load alias models into a VBO here, it's done in Mod_LoadAliasModel

	r_framecount = 0; //johnfitz -- paranoid?
	r_visframecount = 0; //johnfitz -- paranoid?

	Sky_NewMap (); //johnfitz -- skybox in worldspawn
	Fog_NewMap (); //johnfitz -- global fog in worldspawn
	R_ParseWorldspawn (); //ericw -- wateralpha, lavaalpha, telealpha, slimealpha in worldspawn
	VR_TimeMark ("R_NewMap: sky, fog, worldspawn"); // QVR
	VR_NewMap (); // QVR: the VR modules' per-map data rebuilt

	// Load pointfile if map has no vis data and either developer mode is on or the game was started from a map editing tool
	if (developer.value || map_checks.value)
		if (!cl.worldmodel->visdata && COM_FileExists (va ("maps/%s.pts", cl.mapname), NULL))
			Cbuf_AddText ("pointfile leak\n");
}

/*
====================
R_TimeRefresh_f

For program optimization
====================
*/
void R_TimeRefresh_f (void)
{
	int		i;
	double	start, stop, time;

	if (cls.state != ca_connected)
	{
		Con_Printf("Not connected to a server\n");
		return;
	}

	start = Sys_DoubleTime ();
	for (i = 0; i < 128; i++)
	{
		VID_BeginRendering(&glx, &gly, &glwidth, &glheight); // QVR: Vulkan frame boundary
		r_refdef.viewangles[1] = i*(360.0/128.0);
		R_RenderView ();
		VID_EndRendering (); // QVR: Vulkan frame boundary
	}

	qvk_wait_idle (); // QVR: was glFinish
	stop = Sys_DoubleTime ();
	time = stop-start;
	Con_Printf ("%lf seconds (%.1lf fps)\n", time, 128/time);
}

// QVR: vk/vk_frame.c now owns streamed buffers and frame synchronization.
