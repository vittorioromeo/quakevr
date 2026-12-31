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
// r_main.c

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SDL_assert.h" /* VEC_POP (common.h); was host.h's */
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progdefs.h"
#include "q_debug_boxes.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "render.h"
#include "view.h"
#include "sbar.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "keys.h"
#include "menu.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_core.h"
#include "vr/vr_api_fs.h"
#include "refdef.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
#include "vr/vr_api_client.h"
#include "r_passes_local.h"
#include "qvk_programs.h"
// QVR END

qboolean	r_cache_thrash;		// compatability

gpuframedata_t r_framedata;

vec3_t		*r_pointfile;

int			r_visframecount;	// bumped when going to a new PVS
int			r_framecount;		// used for dlight push checking

mplane_t	frustum[4];
float		r_matview[16];
float		r_matproj[16];
float		r_matviewproj[16];

//johnfitz -- rendering statistics
int rs_brushpolys, rs_aliaspolys, rs_skypolys;
int rs_dynamiclightmaps, rs_brushpasses, rs_aliaspasses, rs_skypasses;

//
// view origin
//
vec3_t	vup;
vec3_t	vpn;
vec3_t	vright;
vec3_t	r_origin;

float r_fovx, r_fovy; //johnfitz -- rendering fov may be different becuase of r_waterwarp and r_stereo
qboolean water_warp;

// QVR: was r_alias.c's r_alias_opaque_pass; its draws number themselves
//
// screen size info
//
refdef_t	r_refdef;

mleaf_t		*r_viewleaf, *r_oldviewleaf;

int		d_lightstylevalue[256];	// 8.8 fraction of base light value


cvar_t	r_norefresh = {"r_norefresh","0",CVAR_NONE};
cvar_t	r_drawentities = {"r_drawentities","1",CVAR_NONE};
cvar_t	r_drawviewmodel = {"r_drawviewmodel","1",CVAR_NONE};
cvar_t	r_speeds = {"r_speeds","0",CVAR_NONE};
cvar_t	r_pos = {"r_pos","0",CVAR_NONE};
cvar_t	r_fullbright = {"r_fullbright","0",CVAR_NONE};
cvar_t	r_lightmap = {"r_lightmap","0",CVAR_NONE};
cvar_t	r_wateralpha = {"r_wateralpha","1",CVAR_ARCHIVE};
cvar_t	r_litwater = {"r_litwater","1",CVAR_NONE};
cvar_t	r_dynamic = {"r_dynamic","1",CVAR_ARCHIVE};
cvar_t	r_perf_off = {"r_perf_off","0",CVAR_NONE}; // QVR (questopt5-7): the renderer's speed-ups off by bit, for A/B (1 blob shadows' floor cache, 2 the dynamic lightmap's merged uploads, 4 the alias cull stats always counted, 8 the dynamic lightmap's blocks sent even when the texture holds them; questopt5-8: 128 the alias forms off (every opaque batch the full program: a measure), 256 the opaque world models not put in order of program; questopt5-9: 512 a posed model's box made anew in each eye, 1024 the light grid read anew each frame, 2048 the dynamic lightmap's uploads merged up to 4096 texels not written, not 1024, 4096 the light grid's reads kept also read anew and compared: vr_model_light_grid_info; questopt5-10: 8192 a posed model's box not kept by its pose serial, 16384 the ragdolls drawn found by a walk of their list, 32768 the posed boxes kept also made anew and compared: r_alias_posed_box_info, 65536 the models' light directions traced again where they were sampled, 131072 those kept also traced and compared: vr_model_light_dir_info, 262144 the armour's matrices made each time, not kept by their pose serial; questopt5-11: 524288 the joints' leather made as before: its skin samples and corners found again in each push pass; questopt5-12: 1048576 an alias batch for each skin; questopt5-15: 33554432 every world face walks the live decals, not only those a mark reaches, 67108864 none walks (a measure: the marks gone); eyerepeat: 134217728 the second eye finishes the models' light and makes the view entities' instance data again, 268435456 every phase timed on the GPU each frame, not 1 in 8; occlusion: 4194304 the models behind walls drawn; marksplit: 536870912 the unlit world's unmarked faces drawn with the marks' code too)
cvar_t	r_novis = {"r_novis","0",CVAR_ARCHIVE};
#if defined(USE_SIMD)
cvar_t	r_simd = {"r_simd","1",CVAR_ARCHIVE};
#endif
cvar_t	r_alphasort = {"r_alphasort","1",CVAR_ARCHIVE};
cvar_t	r_oit = {"r_oit","1",CVAR_ARCHIVE};
cvar_t	r_dither = {"r_dither", "1.0", CVAR_ARCHIVE};

// QVR: synchronization belongs to the Vulkan queue.
cvar_t	gl_clear = {"gl_clear","1",CVAR_NONE};
cvar_t	gl_polyblend = {"gl_polyblend","1",CVAR_NONE};
// QVR: player textures use the texture manager's mip levels.
cvar_t	gl_nocolors = {"gl_nocolors","0",CVAR_NONE};

//johnfitz -- new cvars
cvar_t	r_clearcolor = {"r_clearcolor","2",CVAR_ARCHIVE};
cvar_t	r_flatlightstyles = {"r_flatlightstyles", "0", CVAR_NONE};
cvar_t	r_lerplightstyles = {"r_lerplightstyles", "1", CVAR_ARCHIVE}; // 0=off; 1=skip abrupt transitions; 2=always lerp
cvar_t	gl_fullbrights = {"gl_fullbrights", "1", CVAR_ARCHIVE};
cvar_t	gl_farclip = {"gl_farclip", "65536", CVAR_ARCHIVE};
cvar_t	gl_overbright_models = {"gl_overbright_models", "1", CVAR_ARCHIVE};
cvar_t	r_oldskyleaf = {"r_oldskyleaf", "0", CVAR_NONE};
cvar_t	r_drawworld = {"r_drawworld", "1", CVAR_NONE};
cvar_t	r_showtris = {"r_showtris", "0", CVAR_NONE};
cvar_t	r_showbboxes = {"r_showbboxes", "0", CVAR_NONE};
cvar_t	r_showbboxes_think = {"r_showbboxes_think", "0", CVAR_NONE}; // 0=show all; 1=thinkers only; -1=non-thinkers only
cvar_t	r_showbboxes_health = {"r_showbboxes_health", "0", CVAR_NONE}; // 0=show all; 1=healthy only; -1=non-healthy only
cvar_t	r_showbboxes_links = {"r_showbboxes_links", "3", CVAR_NONE}; // 0=off; 1=outgoing only; 2=incoming only; 3=incoming+outgoing
cvar_t	r_showbboxes_targets = {"r_showbboxes_targets", "1", CVAR_NONE};
cvar_t	r_showfields = {"r_showfields", "0", CVAR_NONE};
cvar_t	r_showfields_align = {"r_showfields_align", "1", CVAR_ARCHIVE}; // 0=entity pos; 1=bottom-right
// QVR: r_lerpmodels and r_lerpmove are shared with server animation in alias_settings.c.
cvar_t	r_nolerp_list = {"r_nolerp_list", "progs/flame.mdl,progs/flame2.mdl,progs/braztall.mdl,progs/brazshrt.mdl,progs/longtrch.mdl,progs/flame_pyre.mdl,progs/v_saw.mdl,progs/v_xfist.mdl,progs/h2stuff/newfire.mdl", CVAR_NONE};
cvar_t	r_noshadow_list = {"r_noshadow_list", "progs/flame2.mdl,progs/flame.mdl,progs/bolt1.mdl,progs/bolt2.mdl,progs/bolt3.mdl,progs/laser.mdl", CVAR_NONE};
cvar_t	r_showskel = {"r_showskel", "0", CVAR_NONE};

extern cvar_t vid_fsaa; // QVR: (the scene's samples: framebufs.scene.samples)
//johnfitz
extern cvar_t	r_softemu_dither_screen;
extern cvar_t	r_softemu_dither_texture;

cvar_t	gl_zfix = {"gl_zfix", "1", CVAR_ARCHIVE}; // QuakeSpasm z-fighting fix

cvar_t	r_lavaalpha = {"r_lavaalpha","0",CVAR_ARCHIVE}; // QVR: saved, like r_wateralpha (the menu's Transparency sliders)
cvar_t	r_telealpha = {"r_telealpha","0",CVAR_ARCHIVE}; // QVR
cvar_t	r_slimealpha = {"r_slimealpha","0",CVAR_ARCHIVE}; // QVR

float	map_wateralpha, map_lavaalpha, map_telealpha, map_slimealpha;
float	map_fallbackalpha;

qboolean r_fullbright_cheatsafe, r_lightmap_cheatsafe, r_drawworld_cheatsafe; //johnfitz

// QVR: was cvar_t r_scale = {"r_scale", "1", CVAR_ARCHIVE}; (flatscale: vr_flat_render_scale replaced r_scale)
// QVR BEGIN: the Vulkan port: the images are r_passes.c's, its passes and the core's (vk/qvk.h)
//==============================================================================
//
// THE WINDOW'S IMAGES
//
//==============================================================================

// What a view through r_refdef draws into. The window's, an eye's and a gate's have their own: their sizes differ.
typedef struct
{
	r_targets_t targets;   // of a scene that is warped, scaled or resolved on its way to `composite`
	qvk_image	composite; // the size of vid: the view, what is drawn over it, then the post-process's source
	qvk_image	zbuffer;   // of a scene that is drawn into `composite` itself
	uint64_t	targetsused, compositeused, zbufferused; // frames
} camera_t;

static camera_t cameras[R_VIEW_STILL + 1];

static r_viewkind_t R_CameraKind (void) { return VR_PortalDrawing () ? R_VIEW_PORTAL : VR_RenderingEye () ? R_VIEW_EYE : R_VIEW_FLAT; }

static void R_CameraImage (qvk_image *image, uint64_t *used, const char *name, qvk_format format, uint32_t use)
{
	const float black[4] = {0.f, 0.f, 0.f, 0.f};
	const qvk_image_desc d = {.name = name, .format = format, .kind = QVK_2D_ARRAY, .use = QVK_DRAWN | use,
							  .width = framebufs.width, .height = framebufs.height}; // (vid's are a tile's while a seat draws)
	*used = qvk_frame_number ();
	if (qvk_image_ensure (image, &d))
		qvk_image_clear (*image, black); // (a frame without a view, a view that leaves a border: nothing is read that was never written)
}

/*
=============
R_TrimTargets -- QVR

What no view used for some seconds goes: MSAA or the warp switched off, the headset put down.
=============
*/
void R_TrimTargets (void)
{
	const uint64_t now = qvk_frame_number ();
	int i;
	for (i = 0; i < (int) countof (cameras); i++)
	{
		camera_t *cam = &cameras[i];
		if (cam->targetsused + R_IDLE_FRAMES < now)
			R_FreeTargets (&cam->targets);
		if (cam->composite.id && cam->compositeused + R_IDLE_FRAMES < now)
			qvk_image_destroy (&cam->composite);
		if (cam->zbuffer.id && cam->zbufferused + R_IDLE_FRAMES < now)
			qvk_image_destroy (&cam->zbuffer);
	}
	R_TrimSideTargets ();
	VR_TrimParticleTargets (R_IDLE_FRAMES);
	VR_TrimTemporalTargets (R_IDLE_FRAMES);
	VR_TrimUpscaleTargets (R_IDLE_FRAMES);
	VR_TrimFlatLookTargets (R_IDLE_FRAMES);
	VR_PortalTrimTargets (); // QVR: the views through teleporters' (vr/vr_portals_view.cpp)
}

/*
=============
R_WindowTarget -- QVR

The image that the 3D view ends in and that everything 2D is drawn over: "composite colors" when the post-process
is still to come (R_PostProcess), else the window's own.
=============
*/
qvk_image R_WindowTarget (void)
{
	camera_t *cam = &cameras[R_CameraKind ()];
	if (!R_NeedsPostprocess ())
		return qvk_window_image ();
	R_CameraImage (&cam->composite, &cam->compositeused, "composite colors", (qvk_format) framebufs.format, QVK_COPIED);
	return cam->composite;
}

/*
=============
R_WindowRect -- QVR

Where in it the 3D view lies, a seat's tile in splitscreen.
=============
*/
qvk_rect R_WindowRect (void)
{
	const vrect_t *view = &r_refdef.vrect;
	return (qvk_rect) {glx + view->x, gly + glheight - view->y - view->height, view->width, view->height};
}

//==============================================================================
//
// POSTPROCESSING
//
//==============================================================================

static const float NOISESCALE = 9.f / 255.f;

/*
=============
R_PostProcess

The window's: V8 of the frame (r_passes.c). An eye's is asked of R_DrawPost by who draws the eyes.
=============
*/
void R_PostProcess (void)
{
	const qvk_rect area = {glx, gly, glwidth, glheight};
	r_view_t v = {.kind = R_VIEW_FLAT, .eyes = 1, .samples = 1, .width = glwidth, .height = glheight, .stream = QVK_WINDOW};

	if (!R_NeedsPostprocess () || VR_RenderingEye ())
		return;
	v.composite = R_WindowTarget ();
	v.output = VR_PostProcessTarget (); // QVR: the window's HDR target
	if (!v.output.id)
		v.output = qvk_window_image ();
	R_DrawPost (&v, QVK_WINDOW, &area);
}

static const qvk_state poststates[3] = {
	{.program = QVK_POSTPROCESS_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE},
	{.program = QVK_POSTPROCESS_AT (1), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE},
	{.program = QVK_POSTPROCESS_AT (2), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE},
};

// VR_PostWater coalesces dry tiles into one window draw. Split it again for seat blends.
// Match wet draws by rectangle: inactive seats leave holes in the seat numbers.
static int R_PaletteTiles (vr_postwater_t *water, int draws, int *seats, int *first)
{
	const qboolean dry = draws == 1;
	int area = 0;
	for (int seat = 0; seat < MAX_SPLITSEATS; seat++)
	{
		vrect_t tile;
		int x, y;
		if (!CL_SeatPlays (seat))
			continue;
		SCR_SeatRect (seat, &tile);
		x = glx + tile.x;
		y = gly + glheight - tile.y - tile.height;
		if (dry)
		{
			vr_postwater_t *d = &water[draws];
			*d = water[0];
			d->scissor[0] = x;
			d->scissor[1] = y;
			d->scissor[2] = tile.width;
			d->scissor[3] = tile.height;
			seats[draws++] = seat;
			area += tile.width * tile.height;
		}
		else
		{
			for (int i = 0; i < draws; i++)
			{
				const int *r = water[i].scissor;
				if (r[0] == x && r[1] == y && r[2] == tile.width && r[3] == tile.height)
					seats[i] = seat;
			}
		}
	}
	if (dry && area == glwidth * glheight)
		*first = 1; // no uncovered part needs the untinted window draw
	return draws;
}

/*
=============
VR_PostDraw -- QVR

One draw over the whole of its area; of the window in splitscreen, a seat's view under water, one a tile. VR_PostTone
(vr/vr_tonemap.cpp) fills Tone, Dither, SlowLook, VisorMask, Bloom and the grade; E8 the under-water view of the eyes (the
window's is here).
=============
*/
static const float *R_PostBlend (const r_view_t *v, bool split, int slot)
{
	if (split)
		return slot < MAX_SPLITSEATS ? V_SeatViewOf (slot)->blend : NULL;
	return v->kind == R_VIEW_EYE ? v->eye_blend : V_SeatView ()->blend;
}

#ifndef QVR_RELEASE
bool R_TestPostInputs (void)
{
	const qvk_rect areas[] = {{960, 270, 960, 540}, {0, 0, 960, 540}, {0, 0, 480, 270}};
	const r_view_t eyes[2] = {{.kind = R_VIEW_EYE, .eye_blend = {1, 0, 0, 1}}, {.kind = R_VIEW_EYE, .eye = 1, .eye_blend = {0, 1, 0, 1}}};
	float blood[4], viewport[4], size[4];
	for (int i = 0; i < (int) countof (areas); ++i)
	{
		const qvk_rect a = areas[i];
		VR_BloodBlock (blood, viewport, size, a);
		if (viewport[0] != a.x || viewport[1] != a.y ||
			fabsf (a.w * viewport[2] - 1.f) > 1e-6f || fabsf (a.h * viewport[3] - 1.f) > 1e-6f)
			return false;
	}
	for (int i = 3; i >= 0; --i)
		if (R_PostBlend (&eyes[i & 1], false, 0)[i & 1] != 1.f)
			return false;
	return true;
}
#endif

void VR_PostDraw (qvk_cmd *c, const r_view_t *v)
{
	const qvk_image_desc *from = qvk_image_info (v->composite);
	const float w = (float) q_max (from->width, 1), h = (float) q_max (from->height, 1);
	const int variant = q_min ((int) softemu, 2);
	qvk_block_postprocess b = {0};
	vr_postwater_t water[MAX_SPLITSEATS + 1];
	int draws = v->kind == R_VIEW_FLAT ? VR_PostWater (water) : 1;
	const bool split = variant && v->kind == R_VIEW_FLAT && SCR_SeatsDrawn () > 1;
	int seats[MAX_SPLITSEATS + 1], first = 0;
	int i;
	float gamma = vid_gamma.value;
	float contrast = q_min (2.0f, q_max (1.0f, vid_contrast.value));

	VR_PostProcessGamma (&gamma, &contrast); // QVR: an eye's are the headset's own (vr_gamma, vr_contrast)
	b.Params[0] = gamma;
	b.Params[1] = contrast;
	b.Params[2] = 1.f / r_refdef.scale;
	b.Params[3] = (softemu == SOFTEMU_FINE) ? NOISESCALE * r_dither.value * r_softemu_dither_screen.value : 0.f;
	b.PostView[0] = (float) v->width;
	b.PostView[1] = (float) v->height;
	b.SceneMap[0] = b.PostView[0] / w; // (QvrViewUV: the drawn part, half a texel)
	b.SceneMap[1] = b.PostView[1] / h;
	b.SceneMap[2] = 0.5f / w;
	b.SceneMap[3] = 0.5f / h;
	b.BloomMap[0] = b.BloomMap[1] = 1.f;
	b.GammaTexture_ = qvk_sample (v->composite, QVK_NEAREST);
	b.WaterScene_ = qvk_sample (v->composite, QVK_LINEAR);
	b.PaletteLUT_ = gl_palette_lut;
	VR_PostTone (&b, v); // QVR: the tone curve, grade, dither, bullet time's look and glow
	if (v->kind == R_VIEW_EYE)
		VR_EyePostWater (&b, v);
	if (split)
	{
		for (i = 0; i < draws; i++)
			seats[i] = MAX_SPLITSEATS;
		draws = R_PaletteTiles (water, draws, seats, &first);
	}
	for (i = first; i < draws; i++)
	{
		qvk_rect scissor = {0};
		qvk_bind palette = {0};
		if (variant)
		{
			const int slot = split ? seats[i] : MAX_SPLITSEATS + (v->kind == R_VIEW_EYE ? 1 + (v->eye & 1) : 0);
			const float *blend = R_PostBlend (v, split, slot);
			palette.r = RPalette_Postprocess (slot, blend, gamma, contrast);
		}
		if (v->kind == R_VIEW_FLAT)
		{
			const vr_postwater_t *d = &water[i];
			memcpy (b.WaterParams[0], d->params, sizeof (b.WaterParams[0]));
			memcpy (b.WaterProj[0], d->proj, sizeof (b.WaterProj[0]));
			memcpy (b.WaterTile, d->tile, sizeof (b.WaterTile));
			VectorCopy (d->fwd, b.WaterFwd[0].v);
			VectorCopy (d->left, b.WaterLeft[0].v);
			VectorCopy (d->up, b.WaterUp[0].v);
			scissor = (qvk_rect) {d->scissor[0], d->scissor[1], d->scissor[2], d->scissor[3]};
		}
		qvk_draw (c, &(qvk_draw_desc) {.state = &poststates[variant], .block = &b, .blocksize = sizeof (b), .storage = &palette, .numstorage = variant ? 1 : 0, .scissor = scissor, .count = 3});
	}
}
// QVR END

/*
=================
R_CullBox -- johnfitz -- replaced with new function from lordhavoc

Returns true if the box is completely outside the frustum
=================
*/
qboolean R_CullBox (vec3_t emins, vec3_t emaxs)
{
	// QVR BEGIN: layered shadow selection can test a face without replacing the view frustum.
	return R_CullBoxPlanes (frustum, emins, emaxs);
}

qboolean R_CullBoxPlanes (const mplane_t *planes, vec3_t emins, vec3_t emaxs)
{
	int i;
	const mplane_t *p;
	// QVR END
	byte signbits;
	float vec[3];
	for (i = 0;i < 4;i++)
	{
		p = planes + i; // QVR: explicit face
		signbits = p->signbits;
		vec[0] = ((signbits & 1) ? emins : emaxs)[0];
		vec[1] = ((signbits & 2) ? emins : emaxs)[1];
		vec[2] = ((signbits & 4) ? emins : emaxs)[2];
		if (p->normal[0]*vec[0] + p->normal[1]*vec[1] + p->normal[2]*vec[2] < p->dist)
			return true;
	}
	return false;
}

/*
===============
R_GetEntityBounds -- johnfitz -- uses correct bounds based on rotation
===============
*/
void R_GetEntityBounds (const entity_t *e, vec3_t mins, vec3_t maxs)
{
	vec_t scalefactor, *minbounds, *maxbounds;

	if (VR_BrushOffsetBounds (e, mins, maxs)) return; // QVR: a brush drawn off its origin (model_offset: func_explode as a prop)

	if (e->angles[0] || e->angles[2]) //pitch or roll
	{
		minbounds = e->model->rmins;
		maxbounds = e->model->rmaxs;
	}
	else if (e->angles[1]) //yaw
	{
		minbounds = e->model->ymins;
		maxbounds = e->model->ymaxs;
	}
	else //no rotation
	{
		minbounds = e->model->mins;
		maxbounds = e->model->maxs;
	}

	scalefactor = VR_EntityScale(e); // QVR: and a prop's Size
	if (scalefactor != 1.0f)
	{
		VectorMA (e->origin, scalefactor, minbounds, mins);
		VectorMA (e->origin, scalefactor, maxbounds, maxs);
	}
	else
	{
		VectorAdd (e->origin, minbounds, mins);
		VectorAdd (e->origin, maxbounds, maxs);
	}
}

/*
===============
R_CullModelForEntity -- johnfitz -- uses correct bounds based on rotation
===============
*/
qboolean R_CullModelForEntity (entity_t *e)
{
	vec3_t mins, maxs;

	R_GetEntityBounds (e, mins, maxs);

	return R_CullBox (mins, maxs);
}

// QVR: R_EntityMatrix is shared with simulation in mathlib.c

/*
=============
R_GetAlphaMode
=============
*/
alphamode_t R_GetAlphaMode (void)
{
	if (r_oit.value)
		return ALPHAMODE_OIT;
	return r_alphasort.value ? ALPHAMODE_SORTED : ALPHAMODE_BASIC;
}

/*
=============
R_GetEffectiveAlphaMode
=============
*/
alphamode_t R_GetEffectiveAlphaMode (void)
{
	if (map_checks.value)
		return ALPHAMODE_BASIC;
	return R_GetAlphaMode ();
}

/*
=============
R_SetAlphaMode
=============
*/
void R_SetAlphaMode (alphamode_t mode)
{
	Cvar_SetValueQuick (&r_oit, mode == ALPHAMODE_OIT);
	if (mode != ALPHAMODE_OIT)
		Cvar_SetValueQuick (&r_alphasort, mode == ALPHAMODE_SORTED);
}


//==============================================================================
//
// SETUP FRAME
//
//==============================================================================

static uint32_t visedict_keys[MAX_VISEDICTS];
static uint16_t visedict_order[2][MAX_VISEDICTS];
static entity_t *cl_sorted_visedicts[MAX_VISEDICTS + 1]; // +1 for worldspawn
// QVR BEGIN: R_MarkSurfaces adds view-dependent statics and R_SortEntities compacts the list in place.
// Preserve the frame's input for the next eye, portal or spectator view (rendering is sequential).
static struct
{
	entity_t *list[MAX_VISEDICTS];
	int count;
	bool kept; // in a round: each of its views begins with them
} r_view_visedicts;

void R_RestoreViewEntities (void)
{
	cl_numvisedicts = r_view_visedicts.count; // R_AddStaticModels only appends
}

static void R_VisedictsBack (void)
{
	R_RestoreViewEntities ();
	memcpy (cl_visedicts, r_view_visedicts.list, r_view_visedicts.count * sizeof(r_view_visedicts.list[0]));
}
// QVR END
static int cl_modtype_ofs[mod_numtypes*2 + 1]; // x2: opaque/translucent; +1: total in last slot

// QVR: was framesetup (the framebuffers of the view being drawn): the passes' targets are r_view_t's

/*
=============
R_SortEntities
=============
*/
static void R_SortEntities (void)
{
	int i, j, pass, drawcount; // QVR: includes draw-only previews
	int bins[1 << (MODSORT_BITS/2)];
	int typebins[mod_numtypes*2];
	alphamode_t alphamode = R_GetEffectiveAlphaMode ();

	if (!r_drawentities.value)
		cl_numvisedicts = 0;

	// remove entities with no or invisible models
	for (i = 0, j = 0; i < cl_numvisedicts; i++)
	{
		entity_t *ent = cl_visedicts[i];
		if (!ent->model || ent->alpha == ENTALPHA_ZERO)
			continue;
		if (VR_EntityModelStale (ent)) // QVR: an emptied model slot (a campaign switch) or a brush model freed with its map is not drawn (questcrash)
			continue;
		if (ent->model->type == mod_brush && ((R_CullModelForEntity (ent) && !R_BModelPortalSplit (ent)) || VR_GroupDrawSkip (ent, 0))) // QVR: (its half through a teleporter; vr_debug_group_draw)
			continue;
		cl_visedicts[j++] = ent;
	}
	cl_numvisedicts = j;

	// QVR BEGIN: use the spare tail as sort scratch only. Keep the public count
	// unchanged for all world queries, including those during a view pass.
	drawcount = cl_numvisedicts;
	if (r_drawentities.value)
	{
		for (i = 0; i < cl_numpreviews && drawcount < MAX_VISEDICTS; i++)
		{
			entity_t *ent = &cl_previews[i];
			if (ent->model && ent->alpha != ENTALPHA_ZERO && !VR_EntityModelStale (ent) &&
				(ent->model->type != mod_brush || !R_CullModelForEntity (ent)))
				cl_visedicts[drawcount++] = ent;
		}
	}
	// QVR END

	memset (typebins, 0, sizeof(typebins));
	if (r_drawworld.value)
		typebins[mod_brush * 2 + 0]++; // count worldspawn

	// fill entity sort key array, initial order, and per-type counts
	for (i = 0; i < drawcount; i++) // QVR: include previews
	{
		entity_t *ent = cl_visedicts[i];
		qboolean translucent = !ENTALPHA_OPAQUE (ent->alpha);

		if (translucent && alphamode == ALPHAMODE_SORTED)
		{
			float dist, delta;
			vec3_t mins, maxs;

			R_GetEntityBounds (ent, mins, maxs);
			for (j = 0, dist = 0.f; j < 3; j++)
			{
				delta = CLAMP (mins[j], r_refdef.vieworg[j], maxs[j]) - r_refdef.vieworg[j];
				dist += delta * delta;
			}
			dist = sqrt (dist);
			visedict_keys[i] = ~CLAMP (0, (int)dist, MODSORT_MASK);
		}
		else if (translucent && alphamode != ALPHAMODE_OIT)
		{
			// Note: -1 (0xfffff) for non-static entities (firstleaf=0),
			// so they are sorted after static ones
			visedict_keys[i] = ent->firstleaf - 1;
		}
		else
		{
			if (ent->model->type == mod_alias)
				visedict_keys[i] = ent->model->sortkey | (ent->skinnum & MODSORT_FRAMEMASK);
			else
				visedict_keys[i] = ent->model->sortkey | (ent->frame & MODSORT_FRAMEMASK);
		}

		if ((unsigned)ent->model->type >= (unsigned)mod_numtypes)
			Sys_Error ("Model '%s' has invalid type %d", ent->model->name, ent->model->type);
		typebins[ent->model->type * 2 + translucent]++;

		visedict_order[0][i] = i;
	}

	// convert typebin counts into offsets
	for (i = 0, j = 0; i < countof(typebins); i++)
	{
		int tmp = typebins[i];
		cl_modtype_ofs[i] = typebins[i] = j;
		j += tmp;
	}
	cl_modtype_ofs[i] = j;

	// LSD-first radix sort: 2 passes x MODSORT_BITS/2 bits
	for (pass = 0; pass < 2; pass++)
	{
		uint16_t *src = visedict_order[pass];
		uint16_t *dst = visedict_order[pass ^ 1];
		const int mask = countof (bins) - 1;
		int shift = pass * (MODSORT_BITS/2);
		int sum;

		// count number of entries in each bin
		memset (bins, 0, sizeof(bins));
		for (i = 0; i < drawcount; i++) // QVR: include previews
			bins[(visedict_keys[i] >> shift) & mask]++;

		// turn bin counts into offsets
		sum = 0;
		for (i = 0; i < countof (bins); i++)
		{
			int tmp = bins[i];
			bins[i] = sum;
			sum += tmp;
		}

		// reorder
		for (i = 0; i < drawcount; i++) // QVR: include previews
			dst[bins[(visedict_keys[src[i]] >> shift) & mask]++] = src[i];
	}

	// write sorted list
	if (r_drawworld.value)
		cl_sorted_visedicts[typebins[mod_brush * 2 + 0]++] = &cl_entities[0]; // add the world as the first brush entity
	for (i = 0; i < drawcount; i++) // QVR: include previews
	{
		entity_t *ent = cl_visedicts[visedict_order[0][i]];
		qboolean translucent = !ENTALPHA_OPAQUE (ent->alpha);
		cl_sorted_visedicts[typebins[ent->model->type * 2 + translucent]++] = ent;
	}
}

// QVR BEGIN: the Vulkan port: a view (r_passes.h) is made from r_refdef, set up, its blocks uploaded; r_passes.c draws it
static int SignbitsForPlane (mplane_t *out)
{
	int	bits, j;

	// for fast box on planeside test

	bits = 0;
	for (j=0 ; j<3 ; j++)
	{
		if (out->normal[j] < 0)
			bits |= 1<<j;
	}
	return bits;
}

/*
=============
R_FrustumMatrix

Reversed Z, with the coordinate system conversion baked in
=============
*/
static void R_FrustumMatrix (float matrix[16], float fovx, float fovy, float n, float f)
{
	const float w = 1.0f / tanf(fovx * 0.5f);
	const float h = 1.0f / tanf(fovy * 0.5f);

	memset(matrix, 0, 16 * sizeof(float));

	matrix[0*4 + 2] = -n / (f - n);
	matrix[0*4 + 3] = 1.f;
	matrix[1*4 + 0] = -w;
	matrix[2*4 + 1] = h;
	matrix[3*4 + 2] = f * n / (f - n);
}

/*
=============
R_ViewMatrices -- QVR

The projection and view matrices of r_refdef's view at fov fovx x fovy (R_ViewFromRefdef's; R_StereoViewMatrices).
=============
*/
static void R_ViewMatrices (float fovx, float fovy, float proj[16], float view[16], float *outznear)
{
	float w, h, d;
	float znear, zfar;
	float translation[16];
	float rotation[16];

	// reduce near clip distance at high FOV's to avoid seeing through walls
	w = 1.f / tanf (DEG2RAD (fovx) * 0.5f);
	h = 1.f / tanf (DEG2RAD (fovy) * 0.5f);
	d = 12.f * q_min (w, h);
	znear = CLAMP (0.5f, d, 4.f);
	zfar = gl_farclip.value;

	R_FrustumMatrix (proj, DEG2RAD(fovx), DEG2RAD(fovy), znear, zfar);
	VR_OverrideProjection (proj); // QVR

	// View matrix
	RotationMatrix(view, DEG2RAD(-r_refdef.viewangles[ROLL]), 0);
	RotationMatrix(rotation, DEG2RAD(-r_refdef.viewangles[PITCH]), 1);
	MatrixMultiply(view, rotation, use_simd);
	RotationMatrix(rotation, DEG2RAD(-r_refdef.viewangles[YAW]), 2);
	MatrixMultiply(view, rotation, use_simd);

	TranslationMatrix(translation, -r_refdef.vieworg[0], -r_refdef.vieworg[1], -r_refdef.vieworg[2]);
	MatrixMultiply(view, translation, use_simd);
	*outznear = znear;
}

/*
=============
R_StereoViewMatrices -- QVR

The current eye's projection, view and view-projection, from r_refdef as its V_SetupView left it (before R_RenderView's
own touches: the water's fov, a teleporter's near plane, the jitter).
=============
*/
void R_StereoViewMatrices (float proj[16], float view[16], float viewproj[16])
{
	float znear;
	R_ViewMatrices (r_refdef.fov_x, r_refdef.fov_y, proj, view, &znear);
	memcpy (viewproj, proj, 16 * sizeof (float));
	MatrixMultiply (viewproj, view, use_simd);
}

/*
=============
R_NeedsSceneEffects

Whether the 3D view is drawn into targets of its own, not into R_WindowTarget itself
=============
*/
qboolean R_NeedsSceneEffects (void)
{
	return framebufs.scene.samples > 1 || water_warp || r_refdef.scale != 1 || VR_BloodActive () || VR_FlatTaaActive (); // QVR
}

/*
=============
R_NeedsPostprocess
=============
*/
qboolean R_NeedsPostprocess (void)
{
	return vid_gamma.value != 1.f || vid_contrast.value != 1.f || softemu || R_GetEffectiveAlphaMode () == ALPHAMODE_OIT
		|| VR_RenderingEye () || VR_PortalDrawing () // QVR: an offscreen camera always has a target
		|| VR_FlatBulletTimeLook () // QVR: flatscreen play's bullet time look, drawn by the post-process
		|| VR_WaterPostProcess () // QVR: a flat screen's view under water: its wobble (vr/vr_water.cpp)
		|| VR_FlatLook () // QVR: flatscreen play's look, drawn over the view in the post-process's target (vr/vr_flatlook.cpp)
		|| VR_FlatNearPlane () > 0.f; // QVR: as today, though the window's own image would do since its depth is ours
}

#include "vr/iw/gl_rmain_sceneviewport.c" // QVR: flatscale: the scene's viewport and drawn size (moved out as it was)

/*
===============
R_SetupEye

All that depends on where the view is alone: r_origin, vpn, vright and vup are set. Before its targets are chosen: under
water it may or may not be warped (water_warp).
===============
*/
static void R_SetupEye (void)
{
	VR_ProfileBegin ("view frame data"); // QVR: profile (R_SetupView's parts)
	R_AnimateLight ();

	r_framecount++;
	VectorCopy (r_origin, r_framedata.eyepos);
	r_framedata.time = cl.time;
	if (softemu == SOFTEMU_COARSE)
	{
		r_framedata.screendither = NOISESCALE * r_dither.value * r_softemu_dither_screen.value;
		r_framedata.texturedither = NOISESCALE * r_dither.value * r_softemu_dither_texture.value;

		// r_fullbright replaces the actual lightmap texture with a 2x2 50% grey one.
		// Since texture-space dithering is applied on a scale of 1/16 of a lightmap texel,
		// this would lead to massively overscaled dithering patterns, so we disable
		// texture-space dithering in this case.
		if (r_fullbright_cheatsafe)
			r_framedata.texturedither = 0.f;
	}
	else if (softemu == SOFTEMU_OFF)
	{
		r_framedata.screendither = VR_SceneDither (r_dither.value * (1.f/255.f)); // QVR: the eyes dither last (vr_dither)
		r_framedata.texturedither = 0.f;
	}
	else // FINE (screen-space dithering applied during postprocessing), or BANDED (no dithering)
	{
		r_framedata.screendither = 0.f;
		r_framedata.texturedither = 0.f;
	}
	r_framedata.scenetone[0] = VR_SceneTone (); // QVR: above 1 in the eyes' float scene (vr_tonemap)
	VR_EntityGlowColor (&r_framedata.scenetone[1]); // QVR: the force grab glow's colour (the player's hue, vr/vr_fgfx.cpp)
	VR_WoundFrameData (&r_framedata.water3[2]); // QVR: your own wounds' relief (vr/vr_wounds.cpp)
	VR_RetroLightFrameData (&r_framedata.retrolight[0][0]); // QVR: retro lighting (vr/vr_retrolight.cpp)

	Fog_SetupFrame (); //johnfitz
	Sky_SetupFrame ();
	VR_ProfileEnd (); // QVR
	VR_ProfileBegin ("view leaf"); // QVR: profile

// current viewleaf
	r_oldviewleaf = r_viewleaf;
	r_viewleaf = Mod_PointInLeaf (r_origin, cl.worldmodel);
	r_viewleaf = VR_PortalViewLeaf (r_viewleaf); // QVR: through a teleporter, the destination's (its PVS, its contents; vr/vr_portals.cpp)

	V_SetContentsColor (VR_LiquidContents (cl.worldmodel, r_origin, r_viewleaf->contents)); // QVR: liquid contents from the view's spot (VR_LiquidContents: vr_liquid_contents.cpp)
	V_CalcBlend ();

	//johnfitz -- calculate r_fovx and r_fovy here
	r_fovx = r_refdef.fov_x;
	r_fovy = r_refdef.fov_y;
	water_warp = false;
	if (r_waterwarp.value)
	{
		int contents = Mod_PointInLeaf (r_origin, cl.worldmodel)->contents;
		contents = VR_LiquidContents (cl.worldmodel, r_origin, contents); // QVR: liquid contents from the view's spot (VR_LiquidContents: vr_liquid_contents.cpp)
		qboolean forced = M_ForcedUnderwater ();
		if (contents == CONTENTS_WATER || contents == CONTENTS_SLIME || contents == CONTENTS_LAVA || cl.forceunderwater || forced)
		{
			double t = forced ? realtime : cl.time;
			if (r_waterwarp.value > 1.f)
			{
				//variance is a percentage of width, where width = 2 * tan(fov / 2) otherwise the effect is too dramatic at high FOV and too subtle at low FOV.  what a mess!
				r_fovx = atan(tan(DEG2RAD(r_refdef.fov_x) / 2) * (0.97 + sin(t * 1.5) * 0.03)) * 2 / M_PI_DIV_180;
				r_fovy = atan(tan(DEG2RAD(r_refdef.fov_y) / 2) * (1.03 - sin(t * 1.5) * 0.03)) * 2 / M_PI_DIV_180;
			}
			else
			{
				water_warp = true;
			}
		}
	}
	//johnfitz
	VR_WaterView (r_viewleaf->contents, &water_warp); // QVR: liquids' settings, the underwater view (vr/vr_water.cpp)
	VR_DetailView (); // QVR: detail textures (vr/vr_detail.cpp)
	VR_ProfileEnd (); // QVR
}

/*
===============
R_ViewFromRefdef -- QVR

r_refdef's view: its place, matrices and frustum, and what is known of it only here (the water's fov, the near plane).
===============
*/
void R_ViewFromRefdef (r_view_t *v)
{
	float znear, logznear, logzfar;

	VectorCopy (r_refdef.vieworg, r_origin);
	AngleVectors (r_refdef.viewangles, vpn, vright, vup);
	R_SetupEye ();

	R_ViewMatrices (r_fovx, r_fovy, r_matproj, r_matview, &znear); // QVR: (shared with R_StereoViewMatrices)
	VR_TemporalProjection (r_matproj, r_matview); // QVR: the eye's sub-pixel jitter (vr_taa), its motion vectors' block
	memcpy (r_matviewproj, r_matproj, sizeof (r_matviewproj));
	MatrixMultiply (r_matviewproj, r_matview, use_simd); // QVR: renderer preference

	logznear = log2f (znear);
	logzfar = log2f (gl_farclip.value);
	r_framedata.zlogscale = LIGHT_TILES_Z / (logzfar - logznear);
	r_framedata.zlogbias = -r_framedata.zlogscale * logznear;

	v->kind = R_CameraKind ();
	v->seat = CL_SeatIndex ();
	v->eyes = 1;
	v->stream = QVK_VIEWS;
	memcpy (v->viewproj[0], r_matviewproj, sizeof (r_matviewproj));
	VectorCopy (r_origin, v->origin[0]);
	R_ViewFrustum (v);
}

/*
===============
R_EyeMatrices -- QVR

An eye's projection and view matrix out of the whole, which is all that a view keeps.
===============
*/
void R_EyeMatrices (const r_view_t *v, int eye, float proj[16], float view[16])
{
	const float *origin = v->origin[eye];
	float inverse[16], axes[3][3];
	int i;

	if (eye == 0 && !memcmp (r_matviewproj, v->viewproj[0], sizeof (r_matviewproj))) // (as they were made: not a bit is lost)
	{
		memmove (proj, r_matproj, sizeof (r_matproj)); // (R_GlobalsFromView gives these very ones)
		memmove (view, r_matview, sizeof (r_matview));
		return;
	}
	if (eye == 0)
		memcpy (axes, v->axes, sizeof (axes));
	else
	{
		r_view_t one = {.eyes = 1};
		memcpy (one.viewproj[0], v->viewproj[eye], sizeof (one.viewproj[0]));
		VectorCopy (origin, one.origin[0]);
		R_ViewFrustum (&one);
		memcpy (axes, one.axes, sizeof (axes));
	}

	// The view matrix: forward, left, up. The projection is what is left of the whole without it.
	memset (view, 0, 16 * sizeof (float));
	memset (inverse, 0, sizeof (inverse));
	for (i = 0; i < 3; i++)
	{
		inverse[0*4 + i] = view[i*4 + 0] = axes[0][i];
		inverse[1*4 + i] = view[i*4 + 1] = -axes[1][i];
		inverse[2*4 + i] = view[i*4 + 2] = axes[2][i];
		inverse[3*4 + i] = origin[i];
	}
	view[3*4 + 0] = -DotProduct (axes[0], origin);
	view[3*4 + 1] = DotProduct (axes[1], origin);
	view[3*4 + 2] = -DotProduct (axes[2], origin);
	view[3*4 + 3] = inverse[3*4 + 3] = 1.f;
	memcpy (proj, v->viewproj[eye], 16 * sizeof (float));
	MatrixMultiply (proj, inverse, use_simd);
}

/*
===============
R_GlobalsFromView -- QVR

A view that wasn't made from r_refdef (through a gate), or was, before another one was set up: r_origin to r_matviewproj
out of the view itself, of the first eye when it has two.
===============
*/
static void R_GlobalsFromView (const r_view_t *v)
{
	VectorCopy (v->origin[0], r_refdef.vieworg);
	VectorCopy (v->origin[0], r_origin);
	VectorCopy (v->axes[0], vpn);
	VectorCopy (v->axes[1], vright);
	VectorCopy (v->axes[2], vup);
	R_SetupEye ();

	R_EyeMatrices (v, 0, r_matproj, r_matview);
	memcpy (r_matviewproj, v->viewproj[0], sizeof (r_matviewproj));
}

/*
===============
R_SetupView -- johnfitz -- this is the stuff that needs to be done once per frame, even in stereo mode

QVR: once a view, right before R_DrawView
===============
*/
void R_SetupView (r_view_t *v)
{
	int i;

	VR_PortalSetup (v); // QVR: through a teleporter: r_refdef there (vr/vr_portals_view.cpp)
	if (r_view_visedicts.kept)
		R_VisedictsBack ();
	VR_ViewSetup (v); // QVR: an eye's own r_refdef again (vr/vr_stereo.cpp)
	if (memcmp (r_matviewproj, v->viewproj[0], sizeof (r_matviewproj)) || !VectorCompare (r_origin, v->origin[0]))
		R_GlobalsFromView (v);
	memcpy (r_framedata.viewproj, r_matviewproj, sizeof (r_framedata.viewproj));
	for (i = 0; i < 4; i++)
	{
		VectorCopy (v->frustum[i], frustum[i].normal);
		frustum[i].dist = v->frustum[i][3];
		frustum[i].type = PLANE_ANYZ;
		frustum[i].signbits = SignbitsForPlane (&frustum[i]);
	}
	VR_DebugViewTrace (v->eyes == 2); // QVR: vr_debug_views (vr/vr_viewtrace.cpp)

	VR_ProfileBegin ("decals frame"); // QVR: profile
	VR_DecalsFrame (r_framedata.decalclock); // QVR: the decals on the world (vr/vr_decals.cpp)
	VR_DecalCarveFrame (r_framedata.decalcarve); // QVR: ... carved (vr/vr_decals.cpp)
	VR_BloodSheenFrame (r_framedata.bloodsheen); // QVR: ... wet blood sheen (vr/vr_decals.cpp)
	r_framedata.bloodinfo[1] = VR_BloodReliefFrame (); // QVR: ... following the textures' relief (vr/vr_decals.cpp)
	VR_PermDecalsFrame (r_framedata.permdecals); // QVR: and those baked for good (vr/vr_permdecals.cpp)
	VR_ProfileEnd (); // QVR

	VR_ProfileBegin ("mark surfaces"); // QVR: profile
	R_MarkSurfaces (v); //johnfitz -- create texture chains from PVS
	VR_ProfileEnd (); // QVR

	VR_ProfileBegin ("sort entities"); // QVR: profile
	R_SortEntities ();
	VR_ProfileEnd (); // QVR

	v->set.image[QVK_VI_WOUNDS] = VR_WoundTexture (); // QVR: vr/vr_wounds.cpp
	v->set.image[QVK_VI_WOUNDS_FINE] = VR_WoundFineTexture ();
	v->set.image[QVK_VI_WOUNDS_BLOOD] = VR_WoundBloodTexture ();
	VR_ShadowView (v); // QVR: vr/vr_lighting.cpp

	VR_ProfileBegin ("lights"); // QVR: profile
	R_PushDlights ();
	VR_ProfileEnd (); // QVR
	VR_ProfileBegin ("world lit cull"); // QVR: profile
	R_MarkSurfacesLate (); // QVR: the ES profile's world cull, knowing the lights reaching the world (C4v)
	VR_ProfileEnd (); // QVR
	// QVR: shootlights2: where the brush models are (their broken lamps moved with them)
	VR_ShootlightsBrushEntities (cl_sorted_visedicts + cl_modtype_ofs[2*mod_brush], cl_modtype_ofs[2*mod_brush + 1] - cl_modtype_ofs[2*mod_brush]);

	//johnfitz -- cheat-protect some draw modes
	r_fullbright_cheatsafe = r_lightmap_cheatsafe = false;
	r_drawworld_cheatsafe = true;
	if (cl.maxclients == 1)
	{
		if (!r_drawworld.value) r_drawworld_cheatsafe = false;

		if (r_fullbright.value) r_fullbright_cheatsafe = true;
		else if (r_lightmap.value) r_lightmap_cheatsafe = true;
	}
	if (!cl.worldmodel->lightdata)
	{
		r_fullbright_cheatsafe = true;
		r_lightmap_cheatsafe = false;
	}
	//johnfitz
}

/*
===============
R_FrameBlock -- QVR

r_framedata as the shaders' FrameDataUBO has it: without the matrix and the eye's place, which are QvrEyes'.
===============
*/
static void R_FrameBlock (byte *out)
{
	const byte *from = (const byte *) &r_framedata;

#define SAME(member, field) COMPILE_TIME_ASSERT (frameblock_##field, offsetof (qvk_data_FrameDataUBO, member) - offsetof (qvk_data_FrameDataUBO, Fog) == offsetof (gpuframedata_t, field) - offsetof (gpuframedata_t, fogdata))
	SAME (WindDir, winddir);
	SAME (DlightAngle, dlightangle);
#undef SAME
	COMPILE_TIME_ASSERT (frameblock_time, offsetof (qvk_data_FrameDataUBO, ShadowFlags) - offsetof (qvk_data_FrameDataUBO, Time) == offsetof (gpuframedata_t, shadowflags) - offsetof (gpuframedata_t, time));
	COMPILE_TIME_ASSERT (frameblock_rest, sizeof (qvk_data_FrameDataUBO) - offsetof (qvk_data_FrameDataUBO, LightTweak) == sizeof (gpuframedata_t) - offsetof (gpuframedata_t, lighttweak));
	memcpy (out + offsetof (qvk_data_FrameDataUBO, Fog), from + offsetof (gpuframedata_t, fogdata), offsetof (gpuframedata_t, eyepos) - offsetof (gpuframedata_t, fogdata));
	memcpy (out + offsetof (qvk_data_FrameDataUBO, Time), from + offsetof (gpuframedata_t, time), offsetof (gpuframedata_t, lighttweak) - offsetof (gpuframedata_t, time));
	memcpy (out + offsetof (qvk_data_FrameDataUBO, LightTweak), from + offsetof (gpuframedata_t, lighttweak), sizeof (gpuframedata_t) - offsetof (gpuframedata_t, lighttweak));
}

/*
===============
R_ViewUploads -- QVR

The view's frame block and lights. Their places are known before the gathers, whose dispatches read them; what they hold may
still change in a gather, so it is written after them.
===============
*/
void R_ViewUploads (r_view_t *v, bool gathered)
{
	// R_PushDlights has finished before the first gather. Lights[] is an unsized array, so reserve only the active prefix.
	const uint32_t lightbytes = (uint32_t) (sizeof (r_lightbuffer.lightstyles) + sizeof (r_lightbuffer.lights[0]) * q_max (r_framedata.numlights, 1));
	if (!gathered)
	{
		v->set.block[QVK_VB_FRAME] = qvk_upload (NULL, sizeof (qvk_data_FrameDataUBO));
		v->set.storage[QVK_VS_LIGHTS] = qvk_upload (NULL, lightbytes);
		VR_TemporalView (v); // QVR: its motion vectors' block (vr/vr_temporal.cpp)
		return;
	}

	r_framedata.lightmapscale[0] = 1.f; // QVR (brushgrow): the world vertices' lightmap v to the texture's height now
	r_framedata.lightmapscale[1] = R_LightmapVScale ();
	COMPILE_TIME_ASSERT (carvelook_rows, Q_COUNTOF (r_framedata.carvelook) == QVR_GEOMOD_LOOKS);
	VR_GeomodLooksFrame (r_framedata.carvelook); // QVR: carvetex, the carved insides' tuned looks
	COMPILE_TIME_ASSERT (wind_rows, Q_COUNTOF (r_framedata.wind) == 6);
	VR_WindFrame (r_framedata.wind); // QVR: the map's gusts of wind (vr/vr_wind.cpp)
	COMPILE_TIME_ASSERT (bolt_rows, Q_COUNTOF (r_framedata.bolt) == QVR_BOLT_SEGMENTS);
	VR_LightningFrame (r_framedata.flash, r_framedata.bolt); // QVR: lightning (vr/vr_lightning.cpp)
	R_FrameBlock ((byte *) qvk_ptr (v->set.block[QVK_VB_FRAME]));
	if (lightbytes > v->set.storage[QVK_VS_LIGHTS].size)
		Sys_Error ("A gather added lights after R_PushDlights");
	memcpy (qvk_ptr (v->set.storage[QVK_VS_LIGHTS]), &r_lightbuffer, lightbytes);

	v->set.image[QVK_VI_ENV_CUBE] = VR_EnvCubeTexture ();
	VR_RetroUpload (v); // QVR: retro textures' settings and palette (vr/vr_retro.cpp)
}

/*
===============
R_Uploads_Frame -- QVR

The round's first hook. What this file uploads is each view's own (R_ViewUploads); what all of them share goes here.
===============
*/
void R_Uploads_Frame (const r_view_t *views, int count)
{
	(void) views;
	(void) count;
}

//==============================================================================
//
// RENDER VIEW
//
//==============================================================================

/*
=============
R_GetVisEntities
=============
*/
entity_t **R_GetVisEntities (modtype_t type, qboolean translucent, int *outcount)
{
	entity_t **entlist = cl_sorted_visedicts;
	int *ofs = cl_modtype_ofs + type * 2 + (translucent ? 1 : 0);
	*outcount = ofs[1] - ofs[0];
	return entlist + ofs[0];
}

/*
=============
R_IsViewModelVisible
=============
*/
qboolean R_IsViewModelVisible (void)
{
	entity_t *e = &cl.viewent;
	if (VR_HideViewModel ()) // QVR: VR draws its own weapons
		return false;
	if (!r_drawviewmodel.value || !r_drawentities.value || chase_active.value || scr_viewsize.value >= 130)
		return false;

	if (cl.items & IT_INVISIBILITY || cl.stats[STAT_HEALTH] <= 0)
		return false;

	if (!e->model)
		return false;

	//johnfitz -- this fixes a crash
	if (e->model->type != mod_alias)
		return false;

	return true;
}

typedef struct debugvert_s
{
	vec3_t		pos;
	uint32_t	color;
} debugvert_t;

static debugvert_t	debugverts[4096];
static uint16_t		debugidx[8192];
static int			numdebugverts = 0;
static int			numdebugidx = 0;
static qboolean		debugztest = false;

static const qvk_state linestates[2] = {
	{.program = QVK_DEBUG3D, .vertex = QVK_V_POS_COLOR, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF, .topology = QVK_LINES},
	{.program = QVK_DEBUG3D, .vertex = QVK_V_POS_COLOR, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST, .topology = QVK_LINES},
};

/*
================
R_FlushDebugGeometry -- into the pass that is open
================
*/
void R_FlushDebugGeometry (void)
{
	qvk_cmd *c = R_OpenPass (NULL);

	if (c && numdebugverts && numdebugidx)
	{
		const qvk_draw_desc d = {
			.state = &linestates[debugztest ? 1 : 0],
			.vertices = {qvk_upload (debugverts, sizeof (debugverts[0]) * numdebugverts)},
			.indices = qvk_upload (debugidx, sizeof (debugidx[0]) * numdebugidx),
			.indexbytes = 2,
			.count = (uint32_t) numdebugidx,
		};
		qvk_draw (c, &d);
	}

	numdebugverts = 0;
	numdebugidx = 0;
}

/*
================
R_SetDebugGeometryZTest
================
*/
void R_SetDebugGeometryZTest (qboolean ztest)
{
	if (debugztest == ztest)
		return;
	R_FlushDebugGeometry ();
	debugztest = ztest;
}

/*
================
R_AddDebugGeometry
================
*/
static void R_AddDebugGeometry (const debugvert_t verts[], int numverts, const uint16_t idx[], int numidx)
{
	int i;

	if (numdebugverts + numverts > countof (debugverts) ||
		numdebugidx + numidx > countof (debugidx))
		R_FlushDebugGeometry ();

	for (i = 0; i < numidx; i++)
		debugidx[numdebugidx + i] = idx[i] + numdebugverts;
	numdebugidx += numidx;

	for (i = 0; i < numverts; i++)
		debugverts[numdebugverts + i] = verts[i];
	numdebugverts += numverts;
}

/*
================
R_EmitLine
================
*/
void R_EmitLine (const vec3_t a, const vec3_t b, uint32_t color)
{
	debugvert_t verts[2];
	uint16_t idx[2];

	VectorCopy (a, verts[0].pos);
	VectorCopy (b, verts[1].pos);
	verts[0].color = color;
	verts[1].color = color;
	idx[0] = 0;
	idx[1] = 1;

	R_AddDebugGeometry (verts, 2, idx, 2);
}

/*
================
R_EmitWirePoint -- johnfitz -- draws a wireframe cross shape for point entities
================
*/
void R_EmitWirePoint (const vec3_t origin, uint32_t color)
{
	const float Size = 8.f;
	int i;
	for (i = 0; i < 3; i++)
	{
		vec3_t a, b;
		VectorCopy (origin, a);
		VectorCopy (origin, b);
		a[i] -= Size;
		b[i] += Size;
		R_EmitLine (a, b, color);
	}
}

/*
================
R_EmitWireBox -- johnfitz -- draws one axis aligned bounding box
================
*/
static const uint16_t boxidx[12*2] = { 0,1, 0,2, 0,4, 1,3, 1,5, 2,3, 2,6, 3,7, 4,5, 4,6, 5,7, 6,7, };

void R_EmitWireBox (const vec3_t mins, const vec3_t maxs, uint32_t color)
{
	int i;
	debugvert_t v[8];

	for (i = 0; i < 8; i++)
	{
		v[i].pos[0] = i & 1 ? mins[0] : maxs[0];
		v[i].pos[1] = i & 2 ? mins[1] : maxs[1];
		v[i].pos[2] = i & 4 ? mins[2] : maxs[2];
		v[i].color = color;
	}

	R_AddDebugGeometry (v, countof (v), boxidx, countof (boxidx));
}

/*
================
R_EmitArrow
================
*/
void R_EmitArrow (const vec3_t from, const vec3_t to, uint32_t color)
{
	float	frac, len;
	vec3_t	center, dir, side, tmp;

	R_EmitLine (from, to, color);

	VectorSubtract (to, from, dir);
	len = VectorNormalize (dir);
	if (len < 1e-2f)
	{
		VectorCopy (vup, dir);
		VectorCopy (vright, side);
	}
	else
	{
		VectorSubtract (from, r_origin, tmp);
		CrossProduct (dir, tmp, side);
		VectorNormalize (side);
	}

	frac = realtime - floor (realtime);
	VectorLerp (from, to, frac, center);

	VectorMA (center, 8.f, side, tmp);
	VectorMA (tmp, -8.f, dir, tmp);
	R_EmitLine (tmp, center, color);

	VectorMA (tmp, -16.f, side, tmp);
	R_EmitLine (tmp, center, color);
}

/*
================
R_EmitEdictLink
================
*/
static void R_EmitEdictLink (const debug_box_t *from, const debug_box_t *to, int flags)
{
	vec3_t vec_from, vec_to;

	if (!flags)
		return;

	VectorCopy (from->origin, vec_from);
	if (!VectorCompare (from->mins, from->maxs))
	{
		VectorMA (vec_from, 0.5f, from->mins, vec_from);
		VectorMA (vec_from, 0.5f, from->maxs, vec_from);
	}

	VectorCopy (to->origin, vec_to);
	if (!VectorCompare (to->mins, to->maxs))
	{
		VectorMA (vec_to, 0.5f, to->mins, vec_to);
		VectorMA (vec_to, 0.5f, to->maxs, vec_to);
	}

	if (flags == SHOWBBOX_LINK_BOTH)
		R_EmitLine (vec_from, vec_to, 0x7f7f3f7f);
	else if (flags == SHOWBBOX_LINK_OUTGOING)
		R_EmitArrow (vec_from, vec_to, 0x7f7f3f3f);
	else if (flags == SHOWBBOX_LINK_INCOMING)
		R_EmitArrow (vec_to, vec_from, 0x7f3f3f7f);
}

/*
================
R_ShowBoundingBoxesFilter

r_showbboxes_filter artifact =trigger_secret #42
================
*/
char r_showbboxes_filter_strings[MAXCMDLINE];
qboolean r_showbboxes_filter_byindex;

static qboolean R_ShowBoundingBoxesFilter (int number, const char *classname)
{
	char entnum[16] = "";
	const char *filter_p = r_showbboxes_filter_strings;

	if (r_showbboxes_filter_byindex)
		q_snprintf (entnum, sizeof (entnum), "%d", number);

	for (filter_p = r_showbboxes_filter_strings; *filter_p; filter_p += strlen (filter_p) + 1)
	{
		if (*filter_p == '#')
		{
			if (!strcmp (entnum, filter_p + 1))
				return true;
			continue;
		}

		if (!classname)
			continue;

		if (*filter_p == '=')
		{
			if (!strcmp (classname, filter_p + 1))
				return true;
			continue;
		}

		if (strstr (classname, filter_p) != NULL)
			return true;
	}

	return false;
}

debug_boxes_t bbox_edicts; // single-player debug view, cleared on every view and map change

void R_ClearBoundingBoxes (void)
{
	VEC_CLEAR (bbox_edicts.boxes);
	VEC_CLEAR (bbox_edicts.linked);
	VEC_CLEAR (bbox_edicts.names);
	VEC_CLEAR (bbox_edicts.fields);
}

static void R_ShowBoundingBoxes (void)
{
	debug_query_t query;
	const debug_box_t *ed, *focused = NULL;
	int i;
	vec3_t mins, maxs;
	uint32_t color;

	if (VEC_SIZE (bbox_edicts.boxes))
		R_ClearBoundingBoxes ();
	query.mode = abs ((int)r_showbboxes.value);
	if ((!query.mode && !r_showfields.value) || cl.maxclients > 1 || !r_drawentities.value)
		return;

	query.seat = CL_SeatIndex ();
	query.think = r_showbboxes_think.value;
	query.health = r_showbboxes_health.value;
	query.links = (int)r_showbboxes_links.value;
	query.targets = r_showbboxes_targets.value != 0;
	query.fields = r_showfields.value != 0;
	query.culled = R_CullBox;
	query.matches = r_showbboxes_filter_strings[0] ? R_ShowBoundingBoxesFilter : NULL;
	VectorCopy (r_origin, query.eye);
	for (i = 0; i < 3; i++)
		query.reciprocal[i] = 1.f / (gl_farclip.value * vpn[i]);
	Host_DebugQueries ()->boxes (&query, &bbox_edicts); // QVR: caller-owned snapshot
	if (!VEC_SIZE (bbox_edicts.boxes))
		return;

	R_SetDebugGeometryZTest (false);
	if (VEC_SIZE (bbox_edicts.linked))
	{
		focused = &bbox_edicts.boxes[bbox_edicts.linked[0]];
		for (i = 1; i < (int)VEC_SIZE (bbox_edicts.linked); i++)
		{
			ed = &bbox_edicts.boxes[bbox_edicts.linked[i]];
			R_EmitEdictLink (focused, ed, ed->links);
		}
	}

	// Draw all the matching edicts
	for (i = 0; i < (int) VEC_SIZE (bbox_edicts.boxes); i++)
	{
		ed = &bbox_edicts.boxes[i];

		if (ed == focused)
			color = 0xffffffff;
		else if (ed->links)
			color = 0xaaaaaaaa;
		else if (r_showbboxes.value > 0.f)
		{
			color = 0x7f800080;
			switch (ed->modeltype)
			{
				case mod_brush:  color = 0x7fff8080; break;
				case mod_alias:  color = 0x7f408080; break;
				case mod_sprite: color = 0x7f4040ff; break;
				default: break;
			}
			if (ed->alive)
				color = 0x7f0000ff;
		}
		else if (r_showbboxes.value < 0.f)
			color = 0x7fffffff;
		else
			color = 0x5f7f7f7f;

		if (VectorCompare (ed->mins, ed->maxs))
		{
			//point entity
			R_EmitWirePoint (ed->origin, color);
		}
		else
		{
			//box entity
			VectorAdd (ed->mins, ed->origin, mins);
			VectorAdd (ed->maxs, ed->origin, maxs);
			R_EmitWireBox (mins, maxs, color);
		}
	}

	R_FlushDebugGeometry ();

	Sbar_Changed (); //so we don't get dots collecting on the statusbar
}

/*
===============
R_ShowSkeletons
===============
*/
static void R_ShowSkeletons (void)
{
	int		*ofs;
	entity_t **entlist = cl_sorted_visedicts;

	if (!r_showskel.value || cl.maxclients > 1)
		return;

	R_SetDebugGeometryZTest (false);

	ofs = cl_modtype_ofs;
	R_DrawAliasModels_ShowSkel (entlist + ofs[2*mod_alias ], ofs[2*mod_alias +2] - ofs[2*mod_alias ]);

	R_FlushDebugGeometry ();
}

/*
===============
R_ShowPointFile
===============
*/
static void R_ShowPointFile (void)
{
	size_t i;

	if (VEC_SIZE (r_pointfile) == 0)
		return;

	R_SetDebugGeometryZTest (true);
	for (i = 1; i < VEC_SIZE (r_pointfile); i++)
		R_EmitArrow (r_pointfile[i - 1], r_pointfile[i], 0xff3f3f7f);
	R_FlushDebugGeometry ();
}

/*
===============
Collinear
===============
*/
static qboolean Collinear (const vec3_t a, const vec3_t b, const vec3_t c)
{
	return Distance (a, b) + Distance (b, c) < Distance (a, c) * 1.00001f;
}

/*
===============
R_ReadPointFile_f
===============
*/
void R_ReadPointFile_f (void)
{
	FILE		*f;
	vec3_t		org;
	int			r, n;
	qboolean	leakmode;
	char		name[MAX_QPATH];

	VEC_CLEAR (r_pointfile);

	if (cls.state != ca_connected)
		return;			// need an active map.

	q_snprintf (name, sizeof(name), "maps/%s.pts", cl.mapname);
	leakmode = Cmd_Argc () >= 2 && !strcmp (Cmd_Argv (1), "leak");

	COM_FOpenFile (name, &f, NULL);
	if (!f)
	{
		Con_Printf ("couldn't open %s\n", name);
		return;
	}

	if (!leakmode)
		Con_Printf ("Reading %s...\n", name);
	org[0] = org[1] = org[2] = 0; // silence pesky compiler warnings

	for (r = 0; fscanf (f,"%f %f %f\n", &org[0], &org[1], &org[2]) == 3; r++)
	{
		Vec_Append ((void **) &r_pointfile, sizeof (r_pointfile[0]), &org, 1);
		n = (int) VEC_SIZE (r_pointfile);
		if (n >= 3 && Collinear (r_pointfile[n-3], r_pointfile[n-2], r_pointfile[n-1]))
		{
			VectorCopy (r_pointfile[n-1], r_pointfile[n-2]);
			VEC_POP (r_pointfile);
		}
	}

	fclose (f);

	if (leakmode)
		Con_Warning ("map appears to have leaks!\n");
	else
		Con_Printf ("%i points read (%i significant)\n", r, (int) VEC_SIZE (r_pointfile));
}

/*
================
R_ShowTris -- johnfitz

QVR: the owners' R_Draw*_ShowTris, into the pass that is open, with a view whose frame block has no fog
================
*/
static void R_ShowTris (qvk_cmd *c, const r_view_t *v)
{
	int		*ofs = cl_modtype_ofs;
	entity_t **entlist = cl_sorted_visedicts;
	float	fog[4];
	qvk_view nofog = v->set;

	if (r_showtris.value < 1 || r_showtris.value > 2 || cl.maxclients > 1)
		return;

	memcpy (fog, r_framedata.fogdata, sizeof (fog));
	Fog_DisableGFog (); //johnfitz
	nofog.block[QVK_VB_FRAME] = qvk_upload (NULL, sizeof (qvk_data_FrameDataUBO));
	R_FrameBlock ((byte *) qvk_ptr (nofog.block[QVK_VB_FRAME]));
	memcpy (r_framedata.fogdata, fog, sizeof (fog));
	qvk_set_view (c, &nofog);

	R_DrawBrushModels_ShowTris  (entlist + ofs[2*mod_brush ], ofs[2*mod_brush +2] - ofs[2*mod_brush ]);
	R_DrawAliasModels_ShowTris  (entlist + ofs[2*mod_alias ], ofs[2*mod_alias +2] - ofs[2*mod_alias ]);
	R_DrawSpriteModels_ShowTris (entlist + ofs[2*mod_sprite], ofs[2*mod_sprite+2] - ofs[2*mod_sprite]);

	// viewmodel
	if (R_IsViewModelVisible ())
	{
		entity_t *e = &cl.viewent;
		R_DrawAliasModels_ShowTris (&e, 1);
	}

	R_DrawParticles_ShowTris ();
	qvk_set_view (c, &v->set);

	Sbar_Changed (); //so we don't get dots collecting on the statusbar
}

/*
================
R_DebugLines_Draw -- QVR

The scene's last hook: the triangles, the boxes, the skeletons and the point file
================
*/
void R_DebugLines_Draw (qvk_cmd *c, const r_view_t *v)
{
	R_ShowTris (c, v); //johnfitz

	R_ShowBoundingBoxes (); //johnfitz

	R_ShowSkeletons ();

	R_ShowPointFile ();
}

static int oit_views, oit_viewsdrawn; // QVR: views, and those with something translucent (vr_oit_stats)

void R_OITStats (void)
{
	Con_Printf ("oit: %d views, %d drew something translucent (cleared and resolved), %d skipped\n", oit_views, oit_viewsdrawn, oit_views - oit_viewsdrawn);
	oit_views = oit_viewsdrawn = 0;
}

static const qvk_state warpstates[2] = {
	{.program = QVK_WARPSCALE_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE},
	{.program = QVK_WARPSCALE_AT (1), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE},
};

/*
================
R_WarpScaleView

QVR: The 3D view's water warp, flashes and blood, and its scale: (flatscale) the window's view drawn at
vr_flat_render_scale (r_refdef.scale its inverse) is brought back to r_refdef.vrect here, by its upscaler
(vr_flat_upscale), as a gate's deeper view is (portals::scaleAt). From v->composite, the scene of one sample. Returns what
the flat look reads the view from (VR_FlatLookApply), 0: R_WindowTarget holds it.
================
*/
static qvk_tex R_WarpScaleView (const r_view_t *v)
{
	const float *blend = V_SeatView ()->blend;
	const bool tinted = blend[3] && gl_polyblend.value && !softemu;
	const bool changes = water_warp || VR_BloodActive () || tinted; // the warp changes the view's colours
	const qvk_image_desc *scene = qvk_image_info (v->composite);
	const int scenew = scene->width, sceneh = scene->height;
	const vrect_t *view = &r_refdef.vrect;
	qvk_rect to = R_WindowRect ();
	qvk_image target = R_WindowTarget (), source = {0};
	qvk_block_warpscale b = {0};
	qvk_tex looktex = 0; // the flat look's source: its texture (0: none)
	qvk_cmd *c;
	int srcw, srch;
	bool upscale;

	R_SceneDrawnSize (&srcw, &srch);
	// flatscreen play's look is next (vr/vr_flatlook.cpp): the view straight into the image it reads
	{
		const qvk_image look = VR_FlatLookSource (v->seat, &looktex);
		if (look.id)
		{
			target = look;
			to.x = to.y = 0;
		}
	}

	// The window's view upscaled (vr_flat_upscale: Bilinear, FSR, NIS): warped at its own size into the upscaler's source, then
	// resampled into r_refdef.vrect (vr/vr_upscale.cpp). Nearest: the warp's own taps.
	upscale = VR_FlatUpscaling (srcw, srch, view->width, view->height);
	// nothing to warp (r_refdef.scale alone): the scene's own image upscaled, no copy
	if (upscale && !changes)
	{
		VR_FlatUpscaleResolve (v->composite, srcw, srch, scenew, sceneh, target, to.x, to.y, to.w, to.h);
		return looktex;
	}
	// nothing to warp, scale or sharpen (flat TAA and DLSS alone bring one here): the look reads the scene itself
	if (looktex && !upscale && !changes && srcw == view->width && srch == view->height && srcw == scenew && srch == sceneh)
		return qvk_sample (v->composite, QVK_LINEAR);
	if (upscale)
		source = VR_FlatUpscaleSource (scenew, sceneh);

	{
		const qvk_rect whole = {0, 0, srcw, srch};
		const qvk_pass p = {.name = "warp and scale", .color = {{.image = upscale ? source : target, .load = QVK_DISCARD}}, .area = upscale ? whole : to};
		c = R_BeginPass (v->stream, &p, 1, v);
		if (!c)
			return looktex;
		VR_BloodBlock (b.Blood, b.BloodViewport, b.BloodSize, p.area);
	}
	b.UVScaleWarpTime[0] = srcw / (float) scenew;
	b.UVScaleWarpTime[1] = srch / (float) sceneh;
	b.UVScaleWarpTime[2] = water_warp ? 1.f/256.f : 0.f;
	b.UVScaleWarpTime[3] = (float) (M_ForcedUnderwater () ? realtime : cl.time);
	if (tinted)
		memcpy (b.BlendColor, blend, sizeof (b.BlendColor));
	b.Tex_ = qvk_sample (v->composite, water_warp && v->samples > 1 ? QVK_LINEAR : QVK_NEAREST);
	qvk_set_view (c, &v->set);
	qvk_draw (c, &(qvk_draw_desc) {.state = &warpstates[water_warp ? 1 : 0], .block = &b, .blocksize = sizeof (b), .count = 3});
	R_EndPass (c);

	if (upscale)
		VR_FlatUpscaleResolve ((qvk_image) {0}, srcw, srch, scenew, sceneh, target, to.x, to.y, to.w, to.h);
	return looktex;
}

/*
=================
R_SizeWindowTargets -- QVR

The sizes, format and samples of the window's targets, as the settings have them now. The images follow at the next view
(R_ViewTargets, R_CameraImage).
=================
*/
glframebufs_t framebufs;

void R_SizeWindowTargets (void)
{
	// With no window shown (the Quest's app in VR) a token's size. vid.width and vid.height stay the window's: the interface is
	// laid out by them.
	framebufs.token = VR_WindowTargetsToken ();
	framebufs.width = framebufs.token ? 16 : vid.width;
	framebufs.height = framebufs.token ? 16 : vid.height;
	framebufs.scene_factor = VR_SceneTargetFactor ();
	framebufs.scene_width = q_max (1, (int) ceilf (framebufs.width * framebufs.scene_factor));
	framebufs.scene_height = q_max (1, (int) ceilf (framebufs.height * framebufs.scene_factor));
	framebufs.format = VR_SceneColorFormat (QVK_RGB10A2); // (float with a tone of its own)
	VR_WindowTargetsDepth ();
	framebufs.max_samples = VR_GPUSafeOff (VR_GPU_SAFE_MSAA) ? 1 : qvk_device ()->max_samples;
	framebufs.scene.samples = CLAMP (1, VR_SceneSamples (Q_nextPow2 ((int) q_max (1.f, vid_fsaa.value))), framebufs.max_samples);
}

/*
================
R_ChooseTargets -- QVR

Where the view through r_refdef is drawn: into R_WindowTarget itself, or into a scene of its own that is warped, scaled or
resolved on its way there (R_NeedsSceneEffects). Whether it is.
================
*/
static bool R_ChooseTargets (r_view_t *v)
{
	camera_t *cam = &cameras[v->kind];
	int viewport[4];

	R_SceneViewport (viewport);
	v->area = (qvk_rect) {viewport[0], viewport[1], viewport[2], viewport[3]};
	v->width = viewport[2];
	v->height = viewport[3];
	v->samples = 1;
	if (R_NeedsSceneEffects ())
	{
		v->samples = CLAMP (1, framebufs.scene.samples, qvk_device ()->max_samples);
		cam->targetsused = qvk_frame_number ();
		R_ViewTargets (v, &cam->targets, framebufs.scene_width, framebufs.scene_height, (qvk_format) framebufs.format, VR_FlatTaaActive () ? R_TARGET_MOTION : 0);
		return true;
	}
	v->scene = v->composite = R_WindowTarget ();
	R_CameraImage (&cam->zbuffer, &cam->zbufferused, "composite depth/stencil", R_DepthFormat (), 0);
	v->zbuffer = v->depth1x = cam->zbuffer;
	return false;
}

/*
================
R_RenderRound -- QVR

What is round a round of views (r_passes.c): the views of one camera, or of both eyes, made from r_refdef
(R_ViewFromRefdef) and given their targets. Split out of R_RenderView, whose view is the round's only one.
================
*/
qboolean R_HideBegin (const r_view_t *views, int count, qboolean early) // QVR: what the world hides from a round's views (vr/vr_occlusion.cpp)
{
	return VR_OcclusionBegin (cl.worldmodel, views, count, early);
}

void R_RenderRound (r_view_t *views, int count)
{
	double	time1, time2;
	qboolean hides; // QVR
	int		i;

	if (r_norefresh.value)
		return;

	time1 = 0; /* avoid compiler warning */
	if (r_speeds.value)
	{
		time1 = Sys_DoubleTime ();

		//johnfitz -- rendering statistics
		rs_brushpolys = rs_aliaspolys = rs_skypolys =
		rs_dynamiclightmaps = rs_aliaspasses = rs_skypasses = rs_brushpasses = 0;
	}

	R_PassesTestFrame (); // QVR: vr_allpasses (r_passes_test.c)
	r_view_visedicts.count = cl_numvisedicts;
	memcpy (r_view_visedicts.list, cl_visedicts, r_view_visedicts.count * sizeof(r_view_visedicts.list[0]));
	r_view_visedicts.kept = true;
	hides = R_HideBegin (views, count, false); // QVR: worked out beside the round

	VR_ProfileBegin ("sound mix"); // QVR: profile
	S_MixKick (true); // don't let sound get messed up if going slow -- QVR: on the thread pool, joined by S_Update (snd_mixasync)
	VR_ProfileEnd (); // QVR

	VR_ProfileBeginGPU ("scene"); // QVR: profile
	R_DrawRound (views, count);
	if (hides) // QVR
		VR_OcclusionEnd ();
	R_AliasEyesTestFrame (&views[0]); // QVR: vr_alias_eyes (vr/iw/r_alias_eyestest.c)
	for (i = 0; i < count; i++)
	{
		oit_views++;
		oit_viewsdrawn += views[i].oit;
	}
	VR_ProfileEnd (); // QVR

	R_VisedictsBack ();
	r_view_visedicts.kept = false;

	//johnfitz -- modified r_speeds output
	time2 = Sys_DoubleTime ();
	if (r_pos.value)
		Con_Printf ("x %i y %i z %i (pitch %i yaw %i roll %i)\n",
					(int)cl_entities[cl.viewentity].origin[0],
					(int)cl_entities[cl.viewentity].origin[1],
					(int)cl_entities[cl.viewentity].origin[2],
					(int)cl.viewangles[PITCH],
					(int)cl.viewangles[YAW],
					(int)cl.viewangles[ROLL]);
	else if (r_speeds.value == 2)
		Con_Printf ("%3i ms  %4i/%4i wpoly %4i/%4i epoly %3i lmap %4i/%4i sky %1.1f mtex\n",
					(int)((time2-time1)*1000),
					rs_brushpolys,
					rs_brushpasses,
					rs_aliaspolys,
					rs_aliaspasses,
					rs_dynamiclightmaps,
					rs_skypolys,
					rs_skypasses,
					TexMgr_FrameUsage ());
	else if (r_speeds.value)
		Con_Printf ("%3i ms  %4i wpoly %4i epoly %3i lmap\n",
					(int)((time2-time1)*1000),
					rs_brushpolys,
					rs_aliaspolys,
					rs_dynamiclightmaps);
	//johnfitz
}

/*
================
R_RenderView
================
*/
void R_RenderView (void)
{
	r_view_t v = {0};
	qvk_tex	looktex = 0; // QVR: what the flat look reads the view from
	bool	effects;

	if (r_norefresh.value)
		return;

	if (!cl.worldmodel)
		Sys_Error ("R_RenderView: NULL worldmodel");

	VR_ProfileBeginGPU ("setup view"); // QVR: profile
	R_ViewFromRefdef (&v);
	effects = R_ChooseTargets (&v);
	VR_ProfileEnd (); // QVR

	R_RenderRound (&v, 1); // QVR

	VR_ProfileBeginGPU ("resolve/warp"); // QVR: profile
	if (effects)
		looktex = R_WarpScaleView (&v);
	VR_ProfileEnd (); // QVR
	// flatscreen play's glow, grade and vignette, before the HUD (vr/vr_flatlook.cpp)
	VR_GateTransitionDraw (); // QVR: where the hub's portal leads, over the view as one steps in and arrives (vr/vr_gatetransition.cpp)
	VR_FlatLookApply (v.seat, looktex); // QVR: flatscreen play's glow, grade and vignette, before the HUD (vr/vr_flatlook.cpp)
	VR_FrameGenView (); // QVR: DLSS Frame Generation's HUD-less copy: the view before the visor HUD and crosshair (vr/vr_dlssfg.cpp)
	{
		const qvk_image target = R_WindowTarget ();
		const qvk_rect r = R_WindowRect ();
		VR_DrawVisor (target, r.x, r.y, r.w, r.h); // QVR: flatscreen play's visor HUD (vr/vr_visor.cpp)
		VR_DrawFlatCrosshair (target, r.x, r.y, r.w, r.h); // QVR: and its crosshair (vr/vr_flatxhair.cpp)
	}
	// QVR END
}

