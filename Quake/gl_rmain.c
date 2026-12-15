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
#include "progs.h"
#include "server.h"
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
#include "q_gl.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_core.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_client.h"
#include "refdef.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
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

extern byte *SV_FatPVS (vec3_t org, qmodel_t *worldmodel);
extern qboolean SV_EdictInPVS (edict_t *test, byte *pvs);
extern qboolean r_alias_opaque_pass; // QVR: r_alias.c (questperf2)
extern qboolean SV_BoxInPVS (vec3_t mins, vec3_t maxs, byte *pvs, mnode_t *node);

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
cvar_t	r_perf_off = {"r_perf_off","0",CVAR_NONE}; // QVR (questopt5-7): the renderer's speed-ups off by bit, for A/B (1 blob shadows' floor cache, 2 the dynamic lightmap's merged uploads, 4 the alias cull stats always counted, 8 the dynamic lightmap's blocks sent even when the texture holds them; questopt5-8: 16 the SSBO bindings above 7 bound again even when they hold the range, 32 the alias shadow clip plane sent for each batch, 64 GL_CLIP_DISTANCE1 off after each alias batch, 128 the alias forms off (every opaque batch the full program: a measure), 256 the opaque world models not put in order of program; questopt5-9: 512 a posed model's box made anew in each eye, 1024 the light grid read anew each frame, 2048 the dynamic lightmap's uploads merged up to 4096 texels not written, not 1024, 4096 the light grid's reads kept also read anew and compared: vr_model_light_grid_info; questopt5-10: 8192 a posed model's box not kept by its pose serial, 16384 the ragdolls drawn found by a walk of their list, 32768 the posed boxes kept also made anew and compared: r_alias_posed_box_info, 65536 the models' light directions traced again where they were sampled, 131072 those kept also traced and compared: vr_model_light_dir_info, 262144 the armour's matrices made each time, not kept by their pose serial; questopt5-11: 524288 the joints' leather made as before: its skin samples and corners found again in each push pass; questopt5-12: 1048576 the alias batches drawn by their own offsets in the mesh pools, their attributes set for each, not by base vertex, 2097152 their poses read through their own range bound, not the whole pool; questopt5-13: 4194304 no alias texture bound after a view's first batch (a measure: wrong skins); questopt5-15: 33554432 every world face walks the live decals, not only those a mark reaches, 67108864 none walks (a measure: the marks gone); eyerepeat: 134217728 the second eye finishes the models' light and makes the view entities' instance data again, 268435456 every phase timed on the GPU each frame, not 1 in 8)
cvar_t	r_novis = {"r_novis","0",CVAR_ARCHIVE};
#if defined(USE_SIMD)
cvar_t	r_simd = {"r_simd","1",CVAR_ARCHIVE};
#endif
cvar_t	r_alphasort = {"r_alphasort","1",CVAR_ARCHIVE};
cvar_t	r_oit = {"r_oit","1",CVAR_ARCHIVE};
cvar_t	r_dither = {"r_dither", "1.0", CVAR_ARCHIVE};

cvar_t	gl_finish = {"gl_finish","0",CVAR_NONE};
cvar_t	gl_clear = {"gl_clear","1",CVAR_NONE};
cvar_t	gl_polyblend = {"gl_polyblend","1",CVAR_NONE};
cvar_t	gl_playermip = {"gl_playermip","0",CVAR_NONE};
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
cvar_t	r_lerpmodels = {"r_lerpmodels", "3", CVAR_ARCHIVE}; // QVR: 3 (Smooth, vr/vr_animsmooth.cpp) by default (approved 2026-10-25; configVersion 204 moves configs at 1)
cvar_t	r_lerpmove = {"r_lerpmove", "1", CVAR_ARCHIVE};
cvar_t	r_nolerp_list = {"r_nolerp_list", "progs/flame.mdl,progs/flame2.mdl,progs/braztall.mdl,progs/brazshrt.mdl,progs/longtrch.mdl,progs/flame_pyre.mdl,progs/v_saw.mdl,progs/v_xfist.mdl,progs/h2stuff/newfire.mdl", CVAR_NONE};
cvar_t	r_noshadow_list = {"r_noshadow_list", "progs/flame2.mdl,progs/flame.mdl,progs/bolt1.mdl,progs/bolt2.mdl,progs/bolt3.mdl,progs/laser.mdl", CVAR_NONE};
cvar_t	r_showskel = {"r_showskel", "0", CVAR_NONE};

extern cvar_t	r_vfog;
extern cvar_t	vid_fsaa;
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
//==============================================================================
//
// FRAMEBUFFERS
//
//==============================================================================

glframebufs_t framebufs;
int gl_framebufs_serial; // QVR (flatscale); seat-shared: the GL framebuffers' making

/*
=============
GL_CreateFBOAttachment
=============
*/
static GLuint GL_CreateFBOAttachmentSized (GLenum format, int samples, GLenum filter, const char *name, int width, int height); // QVR (flatscale)
static GLuint GL_CreateFBOAttachment (GLenum format, int samples, GLenum filter, const char *name)
// QVR BEGIN: flatscale: the attachments sized (the scene's targets can be larger than the window)
{
	return GL_CreateFBOAttachmentSized (format, samples, filter, name, vid.width, vid.height);
}

static GLuint GL_CreateFBOAttachmentSized (GLenum format, int samples, GLenum filter, const char *name, int width, int height)
// QVR END
{
	GLenum target = samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D;
	GLuint texnum;

	glGenTextures (1, &texnum);
	GL_BindNative (GL_TEXTURE0, target, texnum);
	GL_ObjectLabelFunc (GL_TEXTURE, texnum, -1, name);
	if (samples > 1)
	{
		GL_TexStorage2DMultisampleFunc (target, samples, format, width, height, GL_FALSE); // QVR: flatscale: its own size (was vid.width, vid.height)
	}
	else
	{
		// QVR BEGIN: the eyes' scene foveated (vr_gl_foveation), before its storage
		int foveation = VR_SceneAttachmentFoveation (name); // QVR: the eyes' scene foveated (vr_gl_foveation), before its storage
		if (foveation)
			glTexParameteri (target, 0x8BFB, foveation); // GL_TEXTURE_FOVEATED_FEATURE_BITS_QCOM
		GL_TexStorage2DFunc (target, 1, format, width, height);
		// QVR END
		glTexParameteri (target, GL_TEXTURE_MAG_FILTER, filter);
		glTexParameteri (target, GL_TEXTURE_MIN_FILTER, filter);
	}
	glTexParameteri (target, GL_TEXTURE_MAX_LEVEL, 0);

	return texnum;
}

/*
=============
GL_CreateFBO
=============
*/
static GLuint GL_CreateFBO (GLenum target, const GLuint *colors, int numcolors, GLuint depth, GLuint stencil, const char *name)
{
	GLenum status;
	GLuint fbo;
	GLenum buffers[8];
	int i;

	if (numcolors > (int)countof (buffers))
		Sys_Error ("GL_CreateFBO: too many color buffers (%d)", numcolors);

	GL_GenFramebuffersFunc (1, &fbo);
	GL_BindFramebufferFunc (GL_FRAMEBUFFER, fbo);
	GL_ObjectLabelFunc (GL_FRAMEBUFFER, fbo, -1, name);

	for (i = 0; i < numcolors; i++)
	{
		GL_FramebufferTexture2DFunc (GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, target, colors[i], 0);
		buffers[i] = GL_COLOR_ATTACHMENT0 + i;
	}
	GL_DrawBuffersFunc (numcolors, buffers);

	if (depth)
		GL_FramebufferTexture2DFunc (GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, target, depth, 0);
	if (stencil)
		GL_FramebufferTexture2DFunc (GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, target, stencil, 0);

	status = GL_CheckFramebufferStatusFunc (GL_FRAMEBUFFER);
	if (status != GL_FRAMEBUFFER_COMPLETE && !VR_SceneFoveationIncomplete (status, name)) // QVR: foveated eye targets made again without it
		Sys_Error ("Failed to create %s (status code 0x%X)", name, status);

	return fbo;
}

/*
=============
GL_CreateSimpleFBO
=============
*/
static GLuint GL_CreateSimpleFBO (GLenum target, GLuint colors, GLuint depth, GLuint stencil, const char *name)
{
	return GL_CreateFBO (target, colors ? &colors : NULL, colors ? 1 : 0, depth, stencil, name);
}

/*
=============
GL_CreateFrameBuffers
=============
*/
void GL_CreateFrameBuffers (void)
{
	// QVR BEGIN: the eyes' scene is float with vr_tonemap
	GLenum color_format = VR_SceneColorFormat (GL_RGB10_A2); // QVR: the eyes' is float with vr_tonemap
	GLenum depth_format = VR_SceneDepthFormat (GL_DEPTH24_STENCIL8); // QVR: the eyes' is float (vr_depth_float)
	// QVR (flatscale): the scene's targets larger than the window's for vr_flat_render_scale above 1 (1 for the eyes')
	float factor = VR_SceneTargetFactor ();
	int scenew = q_max (1, (int) ceilf (vid.width * factor));
	int sceneh = q_max (1, (int) ceilf (vid.height * factor));
	framebufs.scene_width = scenew;
	framebufs.scene_height = sceneh;
	framebufs.scene_factor = factor;
	gl_framebufs_serial++;
	// QVR END

	/* query MSAA limits */
	glGetIntegerv (GL_MAX_COLOR_TEXTURE_SAMPLES, &framebufs.max_color_tex_samples);
	glGetIntegerv (GL_MAX_DEPTH_TEXTURE_SAMPLES, &framebufs.max_depth_tex_samples);
	framebufs.max_samples = q_min (framebufs.max_color_tex_samples, framebufs.max_depth_tex_samples);

	/* main framebuffer (color + depth + stencil) */
	framebufs.composite.color_tex = GL_CreateFBOAttachment (color_format, 1, GL_NEAREST, "composite colors");
	framebufs.composite.depth_stencil_tex = GL_CreateFBOAttachment (depth_format, 1, GL_NEAREST, "composite depth/stencil");
	framebufs.composite.fbo = GL_CreateSimpleFBO (GL_TEXTURE_2D,
		framebufs.composite.color_tex,
		framebufs.composite.depth_stencil_tex,
		framebufs.composite.depth_stencil_tex,
		"composite fbo"
	);

	/* scene framebuffer (color + depth + stencil, potentially multisampled) */
	framebufs.scene.samples = VR_SceneSamples (Q_nextPow2 ((int) q_max (1.f, vid_fsaa.value))); // QVR
	framebufs.scene.samples = CLAMP (1, framebufs.scene.samples, framebufs.max_samples);
	if (framebufs.scene.samples > 1 && VR_GLSafeOff (VR_GLSAFE_MSAA)) // QVR: safe mode (vr/vr_glsafe.cpp)
		framebufs.scene.samples = 1;

	framebufs.scene.color_tex = GL_CreateFBOAttachmentSized (color_format, framebufs.scene.samples, GL_NEAREST, "scene colors", scenew, sceneh); // QVR: flatscale: the scene's targets' size (VR_SceneTargetFactor)
	framebufs.scene.depth_stencil_tex = GL_CreateFBOAttachmentSized (depth_format, framebufs.scene.samples, GL_NEAREST, "scene depth/stencil", scenew, sceneh);
	framebufs.scene.fbo = GL_CreateSimpleFBO (framebufs.scene.samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D,
		framebufs.scene.color_tex,
		framebufs.scene.depth_stencil_tex,
		framebufs.scene.depth_stencil_tex,
		"scene fbo"
	);

	/* weighted blended order-independent transparency (accum + revealage, potentially multisampled */
	framebufs.oit.accum_tex = GL_CreateFBOAttachmentSized (GL_RGBA16F, framebufs.scene.samples, GL_NEAREST, "oit accum", scenew, sceneh); // QVR: flatscale: the scene's targets' size (VR_SceneTargetFactor)
	framebufs.oit.revealage_tex = GL_CreateFBOAttachmentSized (GL_R8, framebufs.scene.samples, GL_NEAREST, "oit revealage", scenew, sceneh);
	framebufs.oit.fbo_scene = GL_CreateFBO (framebufs.scene.samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D,
		framebufs.oit.mrt, 2,
		framebufs.scene.depth_stencil_tex,
		framebufs.scene.depth_stencil_tex,
		"oit scene fbo"
	);

	/* resolved scene framebuffer (color only) */
	if (framebufs.scene.samples > 1)
	{
		framebufs.resolved_scene.color_tex = GL_CreateFBOAttachmentSized (color_format, 1, GL_NEAREST, "resolved scene colors", scenew, sceneh); // QVR: flatscale: the scene's targets' size (VR_SceneTargetFactor)
		framebufs.resolved_scene.fbo = GL_CreateSimpleFBO (GL_TEXTURE_2D, framebufs.resolved_scene.color_tex, 0, 0, "resolved scene fbo");
	}
	else
	{
		framebufs.resolved_scene.color_tex = 0;
		framebufs.resolved_scene.fbo = 0;

		framebufs.oit.fbo_composite = GL_CreateFBO (GL_TEXTURE_2D,
			framebufs.oit.mrt, 2,
			framebufs.composite.depth_stencil_tex,
			framebufs.composite.depth_stencil_tex,
			"oit composite fbo"
		);
	}

	GL_BindFramebufferFunc (GL_FRAMEBUFFER, 0);
	GL_BindNative (GL_TEXTURE0, GL_TEXTURE_2D, 0);
}

/*
=============
GL_DeleteFrameBuffers
=============
*/
void GL_DeleteFrameBuffers (void)
{
	GL_DeleteFramebuffersFunc (1, &framebufs.resolved_scene.fbo);
	GL_DeleteFramebuffersFunc (1, &framebufs.oit.fbo_composite);
	GL_DeleteFramebuffersFunc (1, &framebufs.oit.fbo_scene);
	GL_DeleteFramebuffersFunc (1, &framebufs.scene.fbo);
	GL_DeleteFramebuffersFunc (1, &framebufs.composite.fbo);
	GL_BindFramebufferFunc (GL_FRAMEBUFFER, 0);

	GL_DeleteNativeTexture (framebufs.resolved_scene.color_tex);
	GL_DeleteNativeTexture (framebufs.oit.revealage_tex);
	GL_DeleteNativeTexture (framebufs.oit.accum_tex);
	GL_DeleteNativeTexture (framebufs.scene.depth_stencil_tex);
	GL_DeleteNativeTexture (framebufs.scene.color_tex);
	GL_DeleteNativeTexture (framebufs.composite.depth_stencil_tex);
	GL_DeleteNativeTexture (framebufs.composite.color_tex);

	memset (&framebufs, 0, sizeof (framebufs));
}

//==============================================================================
//
// POSTPROCESSING
//
//==============================================================================

static const float NOISESCALE = 9.f / 255.f;

extern GLuint gl_palette_lut;
extern GLuint gl_palette_buffer[2];

/*
=============
GL_PostProcess
=============
*/
void GL_PostProcess (void)
{
	int palidx, variant;
	float dither, gamma, contrast; // QVR: gamma, contrast: the headset's (VR_PostProcessGamma)
	int tiles, i; // QVR: splitscreen: the seats' tiles drawn (VR_PostProcessWater; 0: the window in one draw)
	if (!GL_NeedsPostprocess ())
		return;

	// QVR BEGIN: an eye's gamma and contrast are the headset's own (vr_gamma, vr_contrast)
	gamma = vid_gamma.value;
	contrast = q_min (2.0f, q_max (1.0f, vid_contrast.value));
	VR_PostProcessGamma (&gamma, &contrast); // QVR: an eye's are the headset's own (vr_gamma, vr_contrast)

	// QVR END
	GL_BeginGroup ("Postprocess");
	VR_ProfileBeginGPU ("post-process"); // QVR: profile (uwseat: splitscreen's tile draws)

	palidx =  GLPalette_Postprocess ();
	dither = (softemu == SOFTEMU_FINE) ? NOISESCALE * r_dither.value * r_softemu_dither_screen.value : 0.f;

	GL_BindFramebufferFunc (GL_FRAMEBUFFER, VR_PostProcessTarget ()); // QVR: 0 unless rendering an eye
	glViewport (glx, gly, glwidth, glheight);

	variant = q_min ((int)softemu, 2);
	GL_UseProgram (glprogs.postprocess[variant]);
	GL_SetState (GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
	GL_BindNative (GL_TEXTURE0, GL_TEXTURE_2D, framebufs.composite.color_tex);
	GL_BindNative (GL_TEXTURE1, GL_TEXTURE_3D, gl_palette_lut);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 0, gl_palette_buffer[palidx], 0, 256 * sizeof (GLuint));
	if (variant != 2) // some AMD drivers optimize out the uniform in variant #2
		// QVR BEGIN: the view's drawn and allocated sizes (vr/vr_stereo.cpp: dynamic resolution)
		GL_Uniform4fFunc (0, gamma, contrast, 1.f/r_refdef.scale, dither);
	VR_PostProcessView (); // QVR: the view's drawn and allocated sizes (vr/vr_stereo.cpp: under dynamic resolution, a part of the targets is drawn)
	GL_Uniform1fFunc (1, VR_PostProcessBloom ()); // QVR: an eye's glow (vr_bloom.cpp)
	tiles = VR_PostProcessWater (); // QVR: an eye's underwater wobble (vr/vr_water.cpp); splitscreen: each seat's tile its own (uwseat)
	if (variant == 0)
		VR_PostProcessTone (); // QVR: an eye's tone curve, grade and dither (vr/vr_tonemap.cpp)

	for (i = 0; i < q_max (tiles, 1); i++) // QVR: splitscreen: a draw a seat's tile (scissored), with its own view's warp
	{
		if (tiles)
			VR_PostProcessWaterTile (i);
		glDrawArrays (GL_TRIANGLES, 0, 3);
	}
	if (tiles)
		glDisable (GL_SCISSOR_TEST);
	VR_ProfileEnd (); // QVR: profile
	// QVR END

	GL_EndGroup ();
}

/*
=================
R_CullBox -- johnfitz -- replaced with new function from lordhavoc

Returns true if the box is completely outside the frustum
=================
*/
qboolean R_CullBox (vec3_t emins, vec3_t emaxs)
{
	int i;
	mplane_t *p;
	byte signbits;
	float vec[3];
	for (i = 0;i < 4;i++)
	{
		p = frustum + i;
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

/*
===============
R_EntityMatrix
===============
*/
void R_EntityMatrix (float matrix[16], vec3_t origin, vec3_t angles, unsigned char scale)
{
	float scalefactor	= ENTSCALE_DECODE(scale);
	float yaw			= DEG2RAD(angles[YAW]);
	float pitch			= angles[PITCH];
	float roll			= angles[ROLL];
	if (pitch == 0.f && roll == 0.f)
	{
		float sy = sin(yaw) * scalefactor;
		float cy = cos(yaw) * scalefactor;

		// First column
		matrix[ 0] = cy;
		matrix[ 1] = sy;
		matrix[ 2] = 0.f;
		matrix[ 3] = 0.f;

		// Second column
		matrix[ 4] = -sy;
		matrix[ 5] = cy;
		matrix[ 6] = 0.f;
		matrix[ 7] = 0.f;

		// Third column
		matrix[ 8] = 0.f;
		matrix[ 9] = 0.f;
		matrix[10] = scalefactor;
		matrix[11] = 0.f;
	}
	else
	{
		float sy, sp, sr, cy, cp, cr;
		pitch = DEG2RAD(pitch);
		roll = DEG2RAD(roll);
		sy = sin(yaw);
		sp = sin(pitch);
		sr = sin(roll);
		cy = cos(yaw);
		cp = cos(pitch);
		cr = cos(roll);

		// https://www.symbolab.com/solver/matrix-multiply-calculator FTW!

		// First column
		matrix[ 0] = scalefactor * cy*cp;
		matrix[ 1] = scalefactor * sy*cp;
		matrix[ 2] = scalefactor * sp;
		matrix[ 3] = 0.f;

		// Second column
		matrix[ 4] = scalefactor * (-cy*sp*sr - cr*sy);
		matrix[ 5] = scalefactor * (cr*cy - sy*sp*sr);
		matrix[ 6] = scalefactor * cp*sr;
		matrix[ 7] = 0.f;

		// Third column
		matrix[ 8] = scalefactor * (sy*sr - cr*cy*sp);
		matrix[ 9] = scalefactor * (-cy*sr - cr*sy*sp);
		matrix[10] = scalefactor * cr*cp;
		matrix[11] = 0.f;
	}

	// Fourth column
	matrix[12] = origin[0];
	matrix[13] = origin[1];
	matrix[14] = origin[2];
	matrix[15] = 1.f;
}

/*
=============
GL_PolygonOffset -- johnfitz

negative offset moves polygon closer to camera
=============
*/
void GL_PolygonOffset (int offset)
{
	if (gl_clipcontrol_able)
		offset = -offset;

	if (offset > 0)
	{
		glEnable (GL_POLYGON_OFFSET_FILL);
		glEnable (GL_POLYGON_OFFSET_LINE);
		glPolygonOffset(1, offset);
	}
	else if (offset < 0)
	{
		glEnable (GL_POLYGON_OFFSET_FILL);
		glEnable (GL_POLYGON_OFFSET_LINE);
		glPolygonOffset(-1, offset);
	}
	else
	{
		glDisable (GL_POLYGON_OFFSET_FILL);
		glDisable (GL_POLYGON_OFFSET_LINE);
	}
}

/*
=============
GL_DepthRange

Wrapper around glDepthRange that handles clip control/reversed Z differences
=============
*/
void GL_DepthRange (zrange_t range)
{
	switch (range)
	{
	default:
	case ZRANGE_FULL:
		GL_DepthRangefFunc (0.f, 1.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		break;

	case ZRANGE_VIEWMODEL:
		if (gl_clipcontrol_able)
			GL_DepthRangefFunc (0.7f, 1.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		else
			GL_DepthRangefFunc (0.f, 0.3f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		break;

	case ZRANGE_NEAR:
		if (gl_clipcontrol_able)
			GL_DepthRangefFunc (1.f, 1.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		else
			GL_DepthRangefFunc (0.f, 0.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		break;
	}
}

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
// QVR: R_MarkSurfaces adds view-dependent statics and R_SortEntities compacts the list in place.
// Preserve the frame's input for the next eye, portal or spectator view (rendering is sequential).
static entity_t *r_view_visedicts[MAX_VISEDICTS];
static int cl_modtype_ofs[mod_numtypes*2 + 1]; // x2: opaque/translucent; +1: total in last slot

typedef struct framesetup_s
{
	GLuint		scene_fbo;
	GLuint		oit_fbo;
} framesetup_t;

static framesetup_t framesetup;

/*
=============
R_SortEntities
=============
*/
static void R_SortEntities (void)
{
	int i, j, pass;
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

	memset (typebins, 0, sizeof(typebins));
	if (r_drawworld.value)
		typebins[mod_brush * 2 + 0]++; // count worldspawn

	// fill entity sort key array, initial order, and per-type counts
	for (i = 0; i < cl_numvisedicts; i++)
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
		for (i = 0; i < cl_numvisedicts; i++)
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
		for (i = 0; i < cl_numvisedicts; i++)
			dst[bins[(visedict_keys[src[i]] >> shift) & mask]++] = src[i];
	}

	// write sorted list
	if (r_drawworld.value)
		cl_sorted_visedicts[typebins[mod_brush * 2 + 0]++] = &cl_entities[0]; // add the world as the first brush entity
	for (i = 0; i < cl_numvisedicts; i++)
	{
		entity_t *ent = cl_visedicts[visedict_order[0][i]];
		qboolean translucent = !ENTALPHA_OPAQUE (ent->alpha);
		cl_sorted_visedicts[typebins[ent->model->type * 2 + translucent]++] = ent;
	}
}

int SignbitsForPlane (mplane_t *out)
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
GL_FrustumMatrix
=============
*/
static void GL_FrustumMatrix(float matrix[16], float fovx, float fovy, float n, float f)
{
	const float w = 1.0f / tanf(fovx * 0.5f);
	const float h = 1.0f / tanf(fovy * 0.5f);

	memset(matrix, 0, 16 * sizeof(float));

	if (gl_clipcontrol_able)
	{
		// reversed Z projection matrix with the coordinate system conversion baked in
		matrix[0*4 + 2] = -n / (f - n);
		matrix[0*4 + 3] = 1.f;
		matrix[1*4 + 0] = -w;
		matrix[2*4 + 1] = h;
		matrix[3*4 + 2] = f * n / (f - n);
	}
	else
	{
		// standard projection matrix with the coordinate system conversion baked in
		matrix[0*4 + 2] = (f + n) / (f - n);
		matrix[0*4 + 3] = 1.f;
		matrix[1*4 + 0] = -w;
		matrix[2*4 + 1] = h;
		matrix[3*4 + 2] = -2.f * f * n / (f - n);
	}
}

/*
===============
ExtractFrustumPlane

Extracts the normalized frustum plane from the given view-projection matrix
that corresponds to a value of 'ndcval' on the 'axis' axis in NDC space.
===============
*/
void ExtractFrustumPlane (float mvp[16], int axis, float ndcval, qboolean flip, mplane_t *out)
{
	float scale;
	out->normal[0] =  (mvp[0*4 + axis] - ndcval * mvp[0*4 + 3]);
	out->normal[1] =  (mvp[1*4 + axis] - ndcval * mvp[1*4 + 3]);
	out->normal[2] =  (mvp[2*4 + axis] - ndcval * mvp[2*4 + 3]);
	out->dist      = -(mvp[3*4 + axis] - ndcval * mvp[3*4 + 3]);

	scale = (flip ? -1.f : 1.f) / sqrtf (DotProduct (out->normal, out->normal));
	out->normal[0] *= scale;
	out->normal[1] *= scale;
	out->normal[2] *= scale;
	out->dist      *= scale;

	out->type      = PLANE_ANYZ;
	out->signbits  = SignbitsForPlane (out);
}

/*
===============
R_SetFrustum
===============
*/
// QVR BEGIN: R_SetFrustum's matrices in a function of their own, shared with R_StereoViewMatrices
/*
=============
R_ViewMatrices -- QVR

The projection and view matrices of r_refdef's view at fov fovx x fovy (R_SetFrustum's; R_StereoViewMatrices).
=============
*/
static void R_ViewMatrices (float fovx, float fovy, float proj[16], float view[16], float *outznear)
// QVR END
{
	float w, h, d;
	float znear, zfar;
	// QVR: was float logznear, logzfar; (in R_SetFrustum below: R_ViewMatrices has the matrices)
	float translation[16];
	float rotation[16];

	// reduce near clip distance at high FOV's to avoid seeing through walls
	w = 1.f / tanf (DEG2RAD (fovx) * 0.5f); // QVR: R_ViewMatrices' own fov (was r_fovx, r_fovy)
	h = 1.f / tanf (DEG2RAD (fovy) * 0.5f);
	d = 12.f * q_min (w, h);
	znear = CLAMP (0.5f, d, 4.f);
	zfar = gl_farclip.value;

	GL_FrustumMatrix(proj, DEG2RAD(fovx), DEG2RAD(fovy), znear, zfar);
	VR_OverrideProjection (proj); // QVR

	// View matrix
	RotationMatrix(view, DEG2RAD(-r_refdef.viewangles[ROLL]), 0); // QVR: R_ViewMatrices' own matrix (was r_matview)
	RotationMatrix(rotation, DEG2RAD(-r_refdef.viewangles[PITCH]), 1);
	MatrixMultiply(view, rotation, use_simd); // QVR: R_ViewMatrices' own matrix (was r_matview)
	RotationMatrix(rotation, DEG2RAD(-r_refdef.viewangles[YAW]), 2);
	MatrixMultiply(view, rotation, use_simd); // QVR: R_ViewMatrices' own matrix (was r_matview)

	TranslationMatrix(translation, -r_refdef.vieworg[0], -r_refdef.vieworg[1], -r_refdef.vieworg[2]);
	// QVR BEGIN: R_SetFrustum split around R_ViewMatrices (shared with R_StereoViewMatrices)
	MatrixMultiply(view, translation, use_simd); // QVR: renderer preference
	*outznear = znear;
}

/*
=============
R_StereoViewMatrices -- QVR

Single-pass stereo (vr/vr_stereo_single.cpp): the current eye's projection, view and view-projection, from r_refdef as
its V_SetupView left it (R_SetFrustum's, before R_SetupView).
=============
*/
void R_StereoViewMatrices (float proj[16], float view[16], float viewproj[16])
{
	float znear;
	R_ViewMatrices (r_refdef.fov_x, r_refdef.fov_y, proj, view, &znear);
	memcpy (viewproj, proj, 16 * sizeof (float));
	MatrixMultiply (viewproj, view, use_simd); // QVR: renderer preference
}

void R_SetFrustum (void)
{
	float znear, zfar;
	float logznear, logzfar;

	R_ViewMatrices (r_fovx, r_fovy, r_matproj, r_matview, &znear); // QVR: (shared with R_StereoViewMatrices)
	zfar = gl_farclip.value;
	VR_PortalClip (r_matproj, r_matview); // QVR: through a teleporter, the near plane its plane (vr/vr_portals.cpp)
	VR_TemporalProjection (r_matproj, r_matview); // QVR: the eye's sub-pixel jitter (vr_taa), its motion vectors' block
	// QVR END

	// View projection matrix
	memcpy(r_matviewproj, r_matproj, 16 * sizeof(float));
	MatrixMultiply(r_matviewproj, r_matview, use_simd); // QVR: renderer preference

	ExtractFrustumPlane (r_matviewproj, 0,  1.f, true,  &frustum[0]); // right
	ExtractFrustumPlane (r_matviewproj, 0, -1.f, false, &frustum[1]); // left
	ExtractFrustumPlane (r_matviewproj, 1, -1.f, false, &frustum[2]); // bottom
	ExtractFrustumPlane (r_matviewproj, 1,  1.f, true,  &frustum[3]); // top
	if (VR_StereoSinglePhase () == 1) // QVR: single-pass stereo's pass: a frustum holding both eyes' (vr/vr_stereo_single.cpp)
		VR_StereoSingleFrustum (frustum);

	logznear = log2f (znear);
	logzfar = log2f (zfar);
	memcpy (r_framedata.viewproj, r_matviewproj, 16 * sizeof (float));
	r_framedata.zlogscale = LIGHT_TILES_Z / (logzfar - logznear);
	r_framedata.zlogbias = -r_framedata.zlogscale * logznear;
}

/*
=============
GL_NeedsSceneEffects
=============
*/
qboolean GL_NeedsSceneEffects (void)
{
	return framebufs.scene.samples > 1 || water_warp || r_refdef.scale != 1 || VR_BloodActive () || VR_FlatTaaActive (); // QVR
}

/*
=============
GL_NeedsPostprocess
=============
*/
qboolean GL_NeedsPostprocess (void)
{
	// QVR BEGIN: an offscreen camera always has a target
	return vid_gamma.value != 1.f || vid_contrast.value != 1.f || softemu || R_GetEffectiveAlphaMode () == ALPHAMODE_OIT
		|| VR_RenderingEye () || VR_PortalDrawing () // QVR: an offscreen camera always has a target
		|| VR_FlatBulletTimeLook () // QVR: flatscreen play's bullet time look, drawn by the post-process
		|| VR_WaterPostProcess () // QVR: a flat screen's view under water: its wobble (vr/vr_water.cpp)
		|| VR_FlatLook () // QVR: flatscreen play's look, drawn over the view in the post-process's target (vr/vr_flatlook.cpp)
		|| VR_FlatNearPlane () > 0.f; // QVR: the window's own depth is not the float one flatscreen play's near plane asks
	// QVR END
}

/*
=============
R_SetupGL
=============
*/
#include "vr/iw/gl_rmain_sceneviewport.c" // QVR: flatscale: the scene's viewport and drawn size without a glGet (moved out as it was)
void R_SetupGL (void)
{
	int viewport[4];
	VR_StereoSingleEyeTargets (); // QVR: single-pass stereo: an eye's view after the pass renders on in its layer (vr/vr_stereo_single.cpp)
	if (!GL_NeedsSceneEffects ())
	{
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, GL_NeedsPostprocess () ? framebufs.composite.fbo : 0u);
		framesetup.scene_fbo = framebufs.composite.fbo;
		framesetup.oit_fbo = framebufs.oit.fbo_composite;
	// QVR: was glViewport (glx + r_refdef.vrect.x, ...); (R_SceneViewport below, for both)
	}
	else
	{
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, framebufs.scene.fbo);
		framesetup.scene_fbo = framebufs.scene.fbo;
		framesetup.oit_fbo = framebufs.oit.fbo_scene;
	// QVR: was glViewport (0, 0, r_refdef.vrect.width / r_refdef.scale, ...); (R_SceneViewport below, for both)
	}
	// QVR BEGIN: the scene's viewport without a glGet (R_SceneViewport); back to the translucent pass's target
	R_SceneViewport (viewport);
	glViewport (viewport[0], viewport[1], viewport[2], viewport[3]);
}

/*
=============
R_RestoreTranslucentTarget -- QVR

Back to the translucent pass's framebuffer and the scene's viewport, after a pass of vr/vr_water.cpp's there (no
glGet: it would wait for the GPU).
=============
*/
void R_RestoreTranslucentTarget (void)
{
	R_SetupGL ();
	if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, framesetup.oit_fbo);
	// QVR END
}

/*
=============
R_Clear -- johnfitz -- rewritten and gutted
=============
*/
void R_Clear (void)
{
	GLbitfield clearbits = GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT;
	if (gl_clear.value)
		clearbits |= GL_COLOR_BUFFER_BIT;

	GL_SetState (glstate & ~GLS_NO_ZWRITE); // make sure depth writes are enabled
	GL_SampleShading (true); // QVR: (vr_gl_sample_shading changed: by the scene's start)
	glStencilMask (~0u);
	// QVR BEGIN: splitscreen: the view's own tile cleared, the other seats' drawn tiles kept
	if (SCR_SeatsDrawn () > 1) // QVR: splitscreen: the view's own tile cleared, the other seats' drawn tiles kept
	{
		int viewport[4];
		R_SceneViewport (viewport);
		glEnable (GL_SCISSOR_TEST);
		glScissor (viewport[0], viewport[1], viewport[2], viewport[3]);
		glClear (clearbits);
		glDisable (GL_SCISSOR_TEST);
		return;
	}
	// QVR END
	glClear (clearbits);
}

/*
===============
R_SetupScene -- johnfitz -- this is the stuff that needs to be done once per eye in stereo mode
===============
*/
void R_SetupScene (void)
{
	R_SetupGL ();
}

/*
===============
R_UploadFrameData
===============
*/
void R_UploadFrameData (void)
{
	GLuint	buf;
	GLbyte	*ofs;
	size_t	size;

	size = sizeof(r_lightbuffer.lightstyles) + sizeof(r_lightbuffer.lights[0]) * q_max (r_framedata.numlights, 1); // avoid zero-length array
	GL_Upload (GL_SHADER_STORAGE_BUFFER, &r_lightbuffer, size, &buf, &ofs);
	GL_BindBufferRange (GL_SHADER_STORAGE_BUFFER, 0, buf, (GLintptr)ofs, size);

	// QVR BEGIN: the frame data's lightmap scale (brushgrow) and the carved insides' looks (carvetex)
	r_framedata.lightmapscale[0] = 1.f; // QVR (brushgrow): the world vertices' lightmap v to the texture's height now
	r_framedata.lightmapscale[1] = R_LightmapVScale ();
	COMPILE_TIME_ASSERT (carvelook_rows, Q_COUNTOF (r_framedata.carvelook) == QVR_GEOMOD_LOOKS);
	VR_GeomodLooksFrame (r_framedata.carvelook); // QVR: carvetex, the carved insides' tuned looks
	// QVR END
	GL_Upload (GL_UNIFORM_BUFFER, &r_framedata, sizeof (r_framedata), &buf, &ofs);
	GL_BindBufferRange (GL_UNIFORM_BUFFER, 0, buf, (GLintptr)ofs, sizeof (r_framedata));
	VR_GLProbeUpload ("frame data", buf, (size_t)ofs, &r_framedata, sizeof (r_framedata)); // QVR: vr_gl_probe

	VR_RetroUpload (); // QVR: retro textures' settings (vr/vr_retro.cpp), uniform block 3
}

/*
===============
R_SetupView -- johnfitz -- this is the stuff that needs to be done once per frame, even in stereo mode
===============
*/
void R_SetupView (void)
{
	VR_ProfileBegin ("view frame data"); // QVR: profile (R_SetupView's parts)
	R_AnimateLight ();

	r_framecount++;
	r_framedata.eyepos[0] = r_refdef.vieworg[0];
	r_framedata.eyepos[1] = r_refdef.vieworg[1];
	r_framedata.eyepos[2] = r_refdef.vieworg[2];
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
	// QVR BEGIN: above 1 in the eyes' float scene (vr_tonemap)
	r_framedata.scenetone[0] = VR_SceneTone (); // QVR: above 1 in the eyes' float scene (vr_tonemap)
	VR_EntityGlowColor (&r_framedata.scenetone[1]); // QVR: the force grab glow's colour (the player's hue, vr/vr_fgfx.cpp)
	VR_WoundFrameData (&r_framedata.water3[2]); // QVR: your own wounds' relief (vr/vr_wounds.cpp)
	VR_RetroLightFrameData (&r_framedata.retrolight[0][0]); // QVR: retro lighting (vr/vr_retrolight.cpp)
	// QVR END

	Fog_SetupFrame (); //johnfitz
	Sky_SetupFrame ();
	VR_ProfileEnd (); // QVR
	VR_ProfileBegin ("view leaf"); // QVR: profile

// build the transformation matrix for the given view angles
	VectorCopy (r_refdef.vieworg, r_origin);
	AngleVectors (r_refdef.viewangles, vpn, vright, vup);

// current viewleaf
	r_oldviewleaf = r_viewleaf;
	r_viewleaf = Mod_PointInLeaf (r_origin, cl.worldmodel);
	r_viewleaf = VR_PortalViewLeaf (r_viewleaf); // QVR: through a teleporter, the destination's (its PVS, its contents; vr/vr_portals.cpp)

	V_SetContentsColor (VR_LiquidContents (cl.worldmodel, r_origin, r_viewleaf->contents)); // QVR: liquid contents from the view's spot (VR_LiquidContents: vr_water.cpp)
	V_CalcBlend ();

	//johnfitz -- calculate r_fovx and r_fovy here
	r_fovx = r_refdef.fov_x;
	r_fovy = r_refdef.fov_y;
	water_warp = false;
	if (r_waterwarp.value)
	{
		int contents = Mod_PointInLeaf (r_origin, cl.worldmodel)->contents;
		contents = VR_LiquidContents (cl.worldmodel, r_origin, contents); // QVR: liquid contents from the view's spot (VR_LiquidContents: vr_water.cpp)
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

	R_SetFrustum ();
	// QVR BEGIN: the decals' frame (vr/vr_decals.cpp, vr/vr_permdecals.cpp), profiled
	VR_ProfileBegin ("decals frame"); // QVR: profile
	VR_DecalsFrame (r_framedata.decalclock); // QVR: the decals on the world (vr/vr_decals.cpp)
	VR_DecalCarveFrame (r_framedata.decalcarve); // QVR: ... carved (vr/vr_decals.cpp)
	VR_PermDecalsFrame (r_framedata.permdecals); // QVR: and those baked for good (vr/vr_permdecals.cpp)
	VR_ProfileEnd (); // QVR
	// QVR END

	VR_ProfileBegin ("mark surfaces"); // QVR: profile
	R_MarkSurfaces (); //johnfitz -- create texture chains from PVS
	VR_ProfileEnd (); // QVR

	VR_ProfileBegin ("sort entities"); // QVR: profile
	R_SortEntities ();
	VR_ProfileEnd (); // QVR

	VR_RenderShadowMaps (); // QVR: vr/vr_lighting.cpp

	VR_ProfileBeginGPU ("lights"); // QVR: profile (clustering)
	R_PushDlights ();
	// QVR BEGIN: the ES profile's late world cull (C4v), profiled
	VR_ProfileEnd (); // QVR
	VR_ProfileBegin ("world lit cull"); // QVR: profile
	R_MarkSurfacesLate (); // QVR: the ES profile's world cull, knowing the lights reaching the world (C4v)
	VR_ProfileEnd (); // QVR
	// QVR END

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
R_DrawWater
=============
*/
static void R_DrawWater (qboolean translucent)
{
	entity_t **entlist = cl_sorted_visedicts;
	int *ofs = cl_modtype_ofs + 2 * mod_brush;

	if (translucent)
	{
		// all entities can have translucent water
		R_DrawBrushModels_Water (entlist + ofs[0], ofs[2] - ofs[0], true);
	}
	else
	{
		// only opaque entities can have opaque water
		R_DrawBrushModels_Water (entlist + ofs[0], ofs[1] - ofs[0], false);
	}

}

/*
=============
R_DrawEntitiesOnList
=============
*/
#include "vr/iw/gl_rmain_zoned.c" // QVR: the model fragment counts and the zoned brush and alias passes (moved out as it was)
void R_DrawEntitiesOnList (qboolean alphapass) //johnfitz -- added parameter
{
	int		*ofs;
	int		stereophase; // QVR
	entity_t **entlist = cl_sorted_visedicts;
	entity_t **aliasents; // QVR
	int		aliascount, firstcount = 0; // QVR

	GL_BeginGroup (alphapass ? "Translucent entities" : "Opaque entities");
	r_alias_opaque_pass = !alphapass; // QVR: the opaque pass's alias batches numbered (vr_debug_alias_first; questperf2)
	if (!alphapass)
		VR_DebugAliasBatchesBegin ();

	ofs = cl_modtype_ofs + (alphapass ? 1 : 0);
	// QVR BEGIN: single-pass stereo: the multiview pass draws the opaque scene once for both eyes
	stereophase = alphapass ? 0 : VR_StereoSinglePhase (); // QVR: single-pass stereo: the multiview pass (1) draws the opaque
	// world, brush models and the alias models away from the eyes; an eye's own view after it (2) the rest
	aliasents = entlist + ofs[2*mod_alias]; // QVR: the alias models this pass draws after the world
	aliascount = ofs[2*mod_alias +1] - ofs[2*mod_alias ];
	if (stereophase) // QVR: the alias models each pass takes
	{
		int i, n = 0;
		for (i = 0; i < aliascount; i++)
			if (!VR_StereoSingleTakesAlias (aliasents[i]) == (stereophase == 2))
				r_stereo_alias[n++] = aliasents[i];
		aliasents = r_stereo_alias;
		aliascount = n;
	}
	else if (!alphapass) // QVR: your own opaque models drawn before the world (R_AliasDrawsFirst)
	{
		int i, n = 0, covers = 0;
		for (i = 0; i < aliascount; i++)
		{
			const int level = R_AliasDrawsFirst (aliasents[i]);
			if (level)
				r_first_alias[firstcount++] = aliasents[i];
			else
				r_rest_alias[n++] = aliasents[i];
			if (level == 2) // armour shells before their wearers (vr_alias_near_first): moved to the front
			{
				entity_t *tmp = r_first_alias[covers];
				r_first_alias[covers++] = r_first_alias[firstcount - 1];
				r_first_alias[firstcount - 1] = tmp;
			}
		}
		if (firstcount)
		{
			aliasents = r_rest_alias;
			aliascount = n;
			VR_ProfileBeginGPU ("alias"); // QVR: profile
			VR_GPUZoneBegin ("alias: player models first");
			R_DrawAliasModelsZoned (r_first_alias, firstcount, alphapass);
			VR_GPUZoneEnd ();
			VR_ProfileEnd (); // QVR
		}
		VR_LrzProbe (6); // QVR: vr_debug_lrz_probe 6: after your own models drawn first (questperf2)
	}
	VR_ProfileBeginGPU (alphapass ? "brush" : "world+brush"); // QVR: profile
	if (!stereophase || (stereophase == 1) == (VR_StereoSingleTakesBrush () != 0)) // QVR
	{
		if (modelfragments.left > 0 && !alphapass) // QVR: (vr_model_fragments)
			R_ModelFragmentsBegin ();
		R_DrawBrushModelsZoned (entlist + ofs[2*mod_brush ], ofs[2*mod_brush +1] - ofs[2*mod_brush ]);
		if (modelfragments.left > 0 && !alphapass)
			R_ModelFragmentsEnd (MF_BRUSH, 1);
	}
	VR_ProfileEnd (); // QVR
	if (!alphapass)
		VR_LrzProbe (7); // QVR: vr_debug_lrz_probe 7: after the world and the brush models (questperf2)
	VR_ProfileBeginGPU ("alias"); // QVR: profile
	if (!alphapass) // QVR (questopt5-8): by program (the translucent ones keep their sorted order)
		aliasents = R_AliasSortByProgram (aliasents, aliascount);
	R_DrawAliasModelsZoned (aliasents, aliascount, alphapass);
	// QVR END
	if (!alphapass)
		// QVR BEGIN: the models' fragment counts (vr_model_fragments)
		R_AliasSortDone (aliasents); // QVR
	VR_ProfileEnd (); // QVR
	if (modelfragments.left > 0 && !alphapass) // QVR: (vr_model_fragments)
		R_ModelFragmentsPassDone ();
	VR_ProfileBeginGPU ("sprite models"); // QVR: profile
	if (!alphapass && stereophase != 1) // QVR: (per eye)
		// QVR END
		R_DrawSpriteModels (entlist + cl_modtype_ofs[2*mod_sprite], cl_modtype_ofs[2*mod_sprite+2] - cl_modtype_ofs[2*mod_sprite]);
	VR_ProfileEnd (); // QVR
	r_alias_opaque_pass = false; // QVR

	GL_EndGroup ();
}

/*
=============
R_IsViewModelVisible
=============
*/
static qboolean R_IsViewModelVisible (void)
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

/*
=============
R_DrawViewModel -- johnfitz -- gutted
=============
*/
void R_DrawViewModel (void)
{
	entity_t *e = &cl.viewent;

	if (!R_IsViewModelVisible ())
		return;

	GL_BeginGroup ("View model");

	// hack the depth range to prevent view model from poking into walls
	GL_DepthRange (ZRANGE_VIEWMODEL);
	R_DrawAliasModels (&e, 1);
	GL_DepthRange (ZRANGE_FULL);

	GL_EndGroup ();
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

/*
================
R_FlushDebugGeometry
================
*/
void R_FlushDebugGeometry (void)
{
	if (numdebugverts && numdebugidx)
	{
		GLuint	buf;
		GLbyte	*ofs;
		unsigned int state;

		GL_UseProgram (glprogs.debug3d);
		state = GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(2);
		if (!debugztest)
			state |= GLS_NO_ZTEST;
		GL_SetState (state);

		GL_Upload (GL_ARRAY_BUFFER, debugverts, sizeof (debugverts[0]) * numdebugverts, &buf, &ofs);
		GL_BindBuffer (GL_ARRAY_BUFFER, buf);
		GL_VertexAttribPointerFunc (0, 3, GL_FLOAT, GL_FALSE, sizeof (debugverts[0]), ofs + offsetof (debugvert_t, pos));
		GL_VertexAttribPointerFunc (1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof (debugverts[0]), ofs + offsetof (debugvert_t, color));

		GL_Upload (GL_ELEMENT_ARRAY_BUFFER, debugidx, sizeof (debugidx[0]) * numdebugidx, &buf, &ofs);
		GL_BindBuffer (GL_ELEMENT_ARRAY_BUFFER, buf);
		glDrawElements (GL_LINES, numdebugidx, GL_UNSIGNED_SHORT, ofs);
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
static void R_EmitEdictLink (const edict_t *from, const edict_t *to, showbboxflags_t flags)
{
	vec3_t vec_from, vec_to;

	if (!flags)
		return;

	VectorCopy (from->v.origin, vec_from);
	if (!VectorCompare (from->v.mins, from->v.maxs))
	{
		VectorMA (vec_from, 0.5f, from->v.mins, vec_from);
		VectorMA (vec_from, 0.5f, from->v.maxs, vec_from);
	}

	VectorCopy (to->v.origin, vec_to);
	if (!VectorCompare (to->v.mins, to->v.maxs))
	{
		VectorMA (vec_to, 0.5f, to->v.mins, vec_to);
		VectorMA (vec_to, 0.5f, to->v.maxs, vec_to);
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

static qboolean R_ShowBoundingBoxesFilter (edict_t *ed)
{
	char entnum[16] = "";
	const char *classname = NULL;
	const char *filter_p = r_showbboxes_filter_strings;

	if (!r_showbboxes_filter_strings[0])
		return true;

	if (r_showbboxes_filter_byindex)
		q_snprintf (entnum, sizeof (entnum), "%d", NUM_FOR_EDICT (ed));

	if (ed->v.classname)
		classname = PR_GetString (ed->v.classname);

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

static edict_t **bbox_edicts = NULL;		// all edicts shown by r_showbboxes & co
edict_t **bbox_linked = NULL;				// focused edict, followed by edicts linked from/to it

/*
================
R_AddHighlightedEntity
================
*/
static void R_AddHighlightedEntity (edict_t *ed, showbboxflags_t flags)
{
	if (ed->showbboxframe != r_framecount)
	{
		ed->showbboxframe = r_framecount;
		ed->showbboxflags = SHOWBBOX_LINK_NONE;
		VEC_PUSH (bbox_edicts, ed);
	}

	if (!(ed->showbboxflags & flags) && (int)r_showbboxes_links.value & flags)
	{
		VEC_PUSH (bbox_linked, ed);
		ed->showbboxflags |= flags;
	}
}

/*
================
R_ClearBoundingBoxes
================
*/
void R_ClearBoundingBoxes (void)
{
	VEC_CLEAR (bbox_edicts);
	VEC_CLEAR (bbox_linked);
}

/*
================
R_ShowBoundingBoxes -- johnfitz

draw bounding boxes -- the server-side boxes, not the renderer cullboxes
================
*/
static void R_ShowBoundingBoxes (void)
{
	extern		edict_t *sv_player;
	byte		*pvs;
	vec3_t		mins,maxs;
	edict_t		*ed, *focused;
	int			i, j, mode;
	uint32_t	color;
	qcvm_t 		*oldvm;	//in case we ever draw a scene from within csqc.
	float		dist, bestdist, extend;
	vec3_t		rcpdelta;

	VEC_CLEAR (bbox_edicts);
	VEC_CLEAR (bbox_linked);
	focused = NULL;

	mode = abs ((int)r_showbboxes.value);
	if ((!mode && !r_showfields.value) || cl.maxclients > 1 || !r_drawentities.value || !sv.active)
		return;

	GL_BeginGroup ("Show bounding boxes");

	R_SetDebugGeometryZTest (false);

	oldvm = qcvm;
	PR_SwitchQCVM(NULL);
	PR_SwitchQCVM(&sv.qcvm);

	// Use PVS if r_showbboxes >= 2, or if r_showbboxes is 0 (which means r_showfields is active)
	if (mode >= 2 || mode == 0)
	{
		vec3_t org;
		VectorAdd (sv_player->v.origin, sv_player->v.view_ofs, org);
		pvs = SV_FatPVS (org, sv.worldmodel);
	}
	else
		pvs = NULL;

	// Compute ray reciprocal delta
	for (i = 0; i < 3; i++)
		rcpdelta[i] = 1.f / (gl_farclip.value * vpn[i]);

	// Iterate over all server entities
	bestdist = FLT_MAX;
	for (i=1, ed=NEXT_EDICT(qcvm->edicts) ; i<qcvm->num_edicts ; i++, ed=NEXT_EDICT(ed))
	{
		if (ed == sv_player || ed->free)
			continue; // don't draw player's own bbox or freed edicts

		if (r_showbboxes_think.value && (ed->v.nextthink <= 0) == (r_showbboxes_think.value > 0))
			continue;

		if (r_showbboxes_health.value && (ed->v.health <= 0) == (r_showbboxes_health.value > 0))
			continue;

		// Compute bounding box (16 units wide for point entities)
		extend = VectorCompare (ed->v.mins, ed->v.maxs) ? 8.f : 0.f;
		for (j = 0; j < 3; j++)
		{
			mins[j] = ed->v.origin[j] + ed->v.mins[j] - extend;
			maxs[j] = ed->v.origin[j] + ed->v.maxs[j] + extend;
		}

		// Frustum culling
		if (R_CullBox (mins, maxs))
			continue;

		// Classname or edict num filter
		if (!R_ShowBoundingBoxesFilter(ed))
			continue;

		// PVS filter
		if (pvs)
		{
			qboolean inpvs =
				ed->num_leafs ?
					SV_EdictInPVS (ed, pvs) :
					SV_BoxInPVS (ed->v.absmin, ed->v.absmax, pvs, sv.worldmodel->nodes)
			;
			if (!inpvs)
				continue;
		}

		// Keep track of the closest bounding box intersecting the center ray
		// Note: if we're inside the box (dist == 0), we ignore this entity
		if (RayVsBox (r_origin, rcpdelta, mins, maxs, &dist) && dist > 0.f && dist < bestdist)
		{
			bestdist = dist;
			focused = ed;
		}

		// Add edict to list
		R_AddHighlightedEntity (ed, SHOWBBOX_LINK_NONE);
	}

	if (focused)
		VEC_PUSH (bbox_linked, focused);

	if (focused && r_showbboxes_links.value)
	{
		// Find outgoing links (entity field references other than .chain)
		if ((int)r_showbboxes_links.value & SHOWBBOX_LINK_OUTGOING)
		{
			for (i = 0; i < qcvm->numentityfields; i++)
			{
				eval_t *val = (eval_t *)((char *)&focused->v + qcvm->entityfieldofs[i]);
				if (qcvm->entityfieldofs[i] == offsetof (entvars_t, chain) || !val->edict)
					continue;
				ed = PROG_TO_EDICT (val->edict);
				if (ed == focused || ed->free || ed == sv_player)
					continue;
				R_AddHighlightedEntity (ed, SHOWBBOX_LINK_OUTGOING);
			}
		}

		// Inspect all other edicts to find incoming links
		// (either entity field references or target/targetname matches)
		if ((int)r_showbboxes_links.value & SHOWBBOX_LINK_INCOMING || r_showbboxes_targets.value)
		{
			const char *focus_target = PR_GetString (focused->v.target);
			const char *focus_targetname = PR_GetString (focused->v.targetname);

			for (i=1, ed=NEXT_EDICT(qcvm->edicts) ; i<qcvm->num_edicts ; i++, ed=NEXT_EDICT(ed))
			{
				if (ed == sv_player || ed->free || ed == focused)
					continue;

				// Check target/targetname matches
				if (r_showbboxes_targets.value && (*focus_target || *focus_targetname))
				{
					const char *target = PR_GetString (ed->v.target);
					const char *targetname = PR_GetString (ed->v.targetname);

					if (*focus_targetname && !strcmp (focus_targetname, target))
						R_AddHighlightedEntity (ed, SHOWBBOX_LINK_INCOMING);
					if (*focus_target && !strcmp (focus_target, targetname))
						R_AddHighlightedEntity (ed, SHOWBBOX_LINK_OUTGOING);
				}

				// Check for entity field references (other than .chain)
				if ((int)r_showbboxes_links.value & SHOWBBOX_LINK_INCOMING)
				{
					for (j = 0; j < qcvm->numentityfields; j++)
					{
						eval_t *val = (eval_t *)((char *)&ed->v + qcvm->entityfieldofs[j]);
						if (qcvm->entityfieldofs[j] == offsetof (entvars_t, chain) || !val->edict) // QVR: field index, not entity index
							continue;
						if (PROG_TO_EDICT (val->edict) == focused)
							R_AddHighlightedEntity (ed, SHOWBBOX_LINK_INCOMING);
					}
				}
			}
		}

		// Draw all links
		for (j = 0; j < (int) VEC_SIZE (bbox_linked); j++)
			R_EmitEdictLink (focused, bbox_linked[j], bbox_linked[j]->showbboxflags);
	}

	// Draw all the matching edicts
	for (i = 0; i < (int) VEC_SIZE (bbox_edicts); i++)
	{
		ed = bbox_edicts[i];

		if (ed == focused)
			color = 0xffffffff;
		else if (ed->showbboxflags)
			color = 0xaaaaaaaa;
		else if (r_showbboxes.value > 0.f)
		{
			int modelindex = (int)ed->v.modelindex;
			color = 0x7f800080;
			if (modelindex >= 0 && modelindex < MAX_MODELS && sv.models[modelindex])
			{
				switch (sv.models[modelindex]->type)
				{
					case mod_brush:  color = 0x7fff8080; break;
					case mod_alias:  color = 0x7f408080; break;
					case mod_sprite: color = 0x7f4040ff; break;
					default:
						break;
				}
			}
			if (ed->v.health > 0)
				color = 0x7f0000ff;
		}
		else if (r_showbboxes.value < 0.f)
			color = 0x7fffffff;
		else
			color = 0x5f7f7f7f;

		if (VectorCompare (ed->v.mins, ed->v.maxs))
		{
			//point entity
			R_EmitWirePoint (ed->v.origin, color);
		}
		else
		{
			//box entity
			VectorAdd (ed->v.mins, ed->v.origin, mins);
			VectorAdd (ed->v.maxs, ed->v.origin, maxs);
			R_EmitWireBox (mins, maxs, color);
		}
	}

	VEC_CLEAR (bbox_edicts);

	PR_SwitchQCVM(NULL);
	PR_SwitchQCVM(oldvm);

	R_FlushDebugGeometry ();

	Sbar_Changed (); //so we don't get dots collecting on the statusbar

	GL_EndGroup ();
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

	GL_BeginGroup ("Skeletons");

	R_SetDebugGeometryZTest (false);

	ofs = cl_modtype_ofs;
	R_DrawAliasModels_ShowSkel (entlist + ofs[2*mod_alias ], ofs[2*mod_alias +2] - ofs[2*mod_alias ]);

	R_FlushDebugGeometry ();

	GL_EndGroup ();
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

	GL_BeginGroup ("Point file");
	R_SetDebugGeometryZTest (true);
	for (i = 1; i < VEC_SIZE (r_pointfile); i++)
		R_EmitArrow (r_pointfile[i - 1], r_pointfile[i], 0xff3f3f7f);
	R_FlushDebugGeometry ();
	GL_EndGroup ();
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
================
*/
void R_ShowTris (void)
{
	int		*ofs;
	entity_t **entlist = cl_sorted_visedicts;

	if (r_showtris.value < 1 || r_showtris.value > 2 || cl.maxclients > 1)
		return;

	GL_BeginGroup ("Show tris");

	Fog_DisableGFog (); //johnfitz
	R_UploadFrameData ();

	if (r_showtris.value == 1)
		GL_DepthRange (ZRANGE_NEAR);
	VR_GLPolygonMode (GL_LINE); // QVR: ES: none (filled)
	GL_PolygonOffset (OFFSET_SHOWTRIS);

	ofs = cl_modtype_ofs;
	R_DrawBrushModels_ShowTris  (entlist + ofs[2*mod_brush ], ofs[2*mod_brush +2] - ofs[2*mod_brush ]);
	R_DrawAliasModels_ShowTris  (entlist + ofs[2*mod_alias ], ofs[2*mod_alias +2] - ofs[2*mod_alias ]);
	R_DrawSpriteModels_ShowTris (entlist + ofs[2*mod_sprite], ofs[2*mod_sprite+2] - ofs[2*mod_sprite]);

	// viewmodel
	if (R_IsViewModelVisible ())
	{
		entity_t *e = &cl.viewent;

		if (r_showtris.value != 1.f)
			GL_DepthRange (ZRANGE_VIEWMODEL);

		R_DrawAliasModels_ShowTris (&e, 1);

		GL_DepthRange (ZRANGE_FULL);
	}

	R_DrawParticles_ShowTris ();

	VR_GLPolygonMode (GL_FILL); // QVR: OpenGL ES has no glPolygonMode (VR_GLPolygonMode)
	GL_PolygonOffset (OFFSET_NONE);
	if (r_showtris.value == 1)
		GL_DepthRange (ZRANGE_FULL);

	Sbar_Changed (); //so we don't get dots collecting on the statusbar

	GL_EndGroup ();
}

/*
================
R_BeginTranslucency
================
*/
// QVR BEGIN: this view's OIT targets cleared (at the first translucent draw)
static qboolean r_oit_cleared; // QVR: this view's OIT targets cleared (at the first translucent draw)
static qboolean r_oit_inpass; // QVR: between R_BeginTranslucency and R_EndTranslucency (the OIT targets bound)
int r_oit_views, r_oit_viewsdrawn; // QVR: views with the OIT pass, and those with something translucent (vr_oit_stats)
static int r_oit_firstby[5]; // QVR: ... which kind of draw came first (R_PrepareOITDraw's site)

/*
================
R_PrepareOITDraw -- QVR

Before a draw into the OIT targets (bound): their clear, once a view, at the first such draw. A view with nothing
translucent clears nothing and skips the resolve.
================
*/
void R_PrepareOITDraw (int site)
// QVR END
{
	static const float zeroes[4] = {0.f, 0.f, 0.f, 0.f};
	static const float ones[4] = {1.f, 1.f, 1.f, 1.f};

	// QVR BEGIN: OIT targets cleared only when a view draws something translucent; their stats (vr_oit_stats)
	if (r_oit_cleared || !r_oit_inpass)
		return;
	r_oit_cleared = true;
	r_oit_viewsdrawn++;
	r_oit_firstby[site >= 0 && site < 5 ? site : 0]++;
	GL_ClearBufferfvFunc (GL_COLOR, 0, zeroes);
	GL_ClearBufferfvFunc (GL_COLOR, 1, ones);
}

void R_OITStats (void)
{
	Con_Printf ("oit: %d views, %d drew something translucent (cleared and resolved), %d skipped\n", r_oit_views,
		r_oit_viewsdrawn, r_oit_views - r_oit_viewsdrawn);
	Con_Printf ("oit: the first translucent draw: models %d, particles %d, brush models %d, liquids %d\n", r_oit_firstby[1],
		r_oit_firstby[2], r_oit_firstby[3], r_oit_firstby[4]);
	r_oit_views = r_oit_viewsdrawn = 0;
	memset (r_oit_firstby, 0, sizeof (r_oit_firstby));
}

	// QVR END
static void R_BeginTranslucency (void)
{
	GL_BeginGroup ("Translucent objects");

	if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
	{
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, framesetup.oit_fbo);
		// QVR BEGIN: OIT: cleared at the first translucent draw (was: GL_ClearBufferfvFunc here, every view)
		r_oit_cleared = false;
		r_oit_inpass = true;
		r_oit_views++;
		// QVR END

		glEnable (GL_STENCIL_TEST);
		glStencilMask (2);
		glStencilFunc (GL_ALWAYS, 2, 2);
		glStencilOp (GL_KEEP, GL_KEEP, GL_REPLACE);
	}
}

/*
================
R_EndTranslucency
================
*/
static void R_EndTranslucency (void)
{
	// QVR BEGIN: nothing drawn into them (cleared at the first draw)
	r_oit_inpass = false;
	if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT && !r_oit_cleared) // QVR: nothing drawn into them (cleared at the first draw)
	{
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, framesetup.scene_fbo);
		glStencilFunc (GL_EQUAL, 2, 2); // (the stencil state the resolve leaves)
		glStencilOp (GL_KEEP, GL_KEEP, GL_KEEP);
		glDisable (GL_STENCIL_TEST);
	}
	else if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
	// QVR END
	{
		GL_BeginGroup  ("OIT resolve");

		GL_BindFramebufferFunc (GL_FRAMEBUFFER, framesetup.scene_fbo);

		glStencilFunc (GL_EQUAL, 2, 2);
		glStencilOp (GL_KEEP, GL_KEEP, GL_KEEP);

		GL_UseProgram (glprogs.oit_resolve[framebufs.scene.samples > 1]);
		GL_SetState (GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
		GL_BindNative (GL_TEXTURE0, framebufs.scene.samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D, framebufs.oit.accum_tex);
		GL_BindNative (GL_TEXTURE1, framebufs.scene.samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D, framebufs.oit.revealage_tex);

		glDrawArrays (GL_TRIANGLES, 0, 3);

		glDisable (GL_STENCIL_TEST);

		GL_EndGroup ();
	}

	GL_EndGroup (); // translucent objects
}

/*
================
R_RenderScene
================
*/
void R_RenderScene (void)
{
	VR_ProfileBeginGPU ("scene setup"); // QVR: profile
	R_PreMergeBModelCalls (); // QVR: the arrays' merges before the clear: no compute between the scene's draws (qfov3)
	R_SetupScene (); //johnfitz -- this does everything that should be done once per call to RenderScene

	// QVR BEGIN: single-pass stereo: an eye's view after the multiview pass goes on in its layer (cleared there, its hidden
	// area and what the pass drew) instead of a clear (vr/vr_stereo_single.cpp)
	if (!VR_StereoSingleSceneBegun ())
	{
	VR_ProfileBegin ("clear"); // QVR: profile
	// QVR END
	R_Clear ();
	// QVR BEGIN: vr_debug_lrz_probe (Debug > Profiling)
	VR_ProfileEnd (); // QVR
	VR_LrzProbe (1); // QVR: vr_debug_lrz_probe (Debug > Profiling)
	VR_DrawHiddenArea (); // QVR: the lenses' hidden area, skipped by what follows
	VR_DrawPortalMask (); // QVR: through a teleporter, all but the gate skipped (vr/vr_portals.cpp)
	}
	VR_LrzProbe (2); // QVR
	// QVR END

	Fog_EnableGFog (); //johnfitz
	VR_ProfileEnd (); // QVR

	VR_ProfileBegin ("sound mix"); // QVR: profile
	S_MixKick (true); // don't let sound get messed up if going slow -- QVR: on the thread pool, joined by S_Update (snd_mixasync)
	VR_ProfileEnd (); // QVR

	R_DrawEntitiesOnList (false); //johnfitz -- false means this is the pass for nonalpha entities
	VR_LrzProbe (3); // QVR

	VR_ProfileBeginGPU ("particles"); // QVR: profile
	R_DrawParticles (false);
	VR_ProfileEnd (); // QVR

	VR_DrawSceneOpaque (); // QVR: world text

	VR_ProfileBeginGPU ("sky"); // QVR: profile
	Sky_DrawSky (); //johnfitz
	VR_ProfileEnd (); // QVR
	VR_LrzProbe (4); // QVR

	VR_ProfileBeginGPU ("water"); // QVR: profile
	R_DrawWater (false);
	VR_ProfileEnd (); // QVR

	VR_ProfileBeginGPU ("translucent"); // QVR: profile
	R_BeginTranslucency ();

	VR_ProfileBeginGPU ("water"); // QVR: profile
	R_DrawWater (true);
	VR_ProfileEnd (); // QVR

	R_DrawEntitiesOnList (true); //johnfitz -- true means this is the pass for alpha entities

	VR_ProfileBeginGPU ("particles"); // QVR: profile
	R_DrawParticles (true);
	VR_ProfileEnd (); // QVR

	R_EndTranslucency ();
	// QVR BEGIN: the haze and the particles have no motion vectors (vr/vr_temporal.cpp)
	VR_ProfileEnd (); // QVR

	VR_TemporalReactive (1); // QVR: the haze and the particles have no motion vectors (vr/vr_temporal.cpp)
	VR_ProfileBeginGPU ("heat haze"); // QVR: profile
	VR_DrawHeatHaze (); // QVR: the air shimmering over lava, round explosions and flames (vr/vr_haze.cpp)
	VR_ProfileEnd (); // QVR
	// QVR END

	// QVR BEGIN: the particles and the arena x-ray, no motion vectors (vr/vr_temporal.cpp)
	VR_DrawSceneTranslucent (); // QVR: particles
	VR_DrawArenaXray (); // QVR: the arena's last foes, outlined through walls (vr/vr_arenaxray.cpp)
	VR_TemporalReactive (0); // QVR

	VR_ProfileBeginGPU ("view model"); // QVR: profile
	// QVR END
	R_DrawViewModel (); //johnfitz -- moved here from R_RenderView -- il8r -- moved for oit reasons
	VR_ProfileEnd (); // QVR
	VR_LrzProbe (5); // QVR

	R_ShowTris (); //johnfitz

	R_ShowBoundingBoxes (); //johnfitz

	R_ShowSkeletons ();

	R_ShowPointFile ();
// QVR BEGIN: vr_gl_probe 3 to 5 (Debug > Startup)

	{ // QVR: vr_gl_probe 3 to 5 (Debug > Startup)
		extern GLuint gl_bmodel_vbo, gl_bmodel_ibo;
		extern size_t gl_bmodel_ibo_size;
		VR_GLProbeSceneEnd (gl_bmodel_vbo, gl_bmodel_ibo, (int)sizeof (glvert_t), (int)q_min (gl_bmodel_ibo_size / 4, (size_t)65536));
	}
// QVR END
}

/*
================
R_WarpScaleView

The 3D view's water warp, flashes and blood, and its scale: QVR (flatscale) the window's view drawn at
vr_flat_render_scale (r_refdef.scale its inverse) is brought back to r_refdef.vrect here, by its upscaler
(vr_flat_upscale), as a gate's deeper view is (portals::scaleAt).
================
*/
void R_WarpScaleView (void)
{
	int srcx, srcy, srcw, srch;
	int targetw, targeth; // QVR (flatscale)
	float smax, tmax;
	qboolean msaa = framebufs.scene.samples > 1;
	qboolean needwarpscale;
	qboolean upscale; // QVR (flatscale)
	GLuint fbodest;
	double t;

	if (!GL_NeedsSceneEffects ())
		return;

	srcx = glx + r_refdef.vrect.x;
	srcy = gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height;
	R_SceneDrawnSize (&srcw, &srch); // QVR (flatscale)

	needwarpscale = r_refdef.scale != 1 || water_warp || VR_BloodActive () || (V_SeatView ()->blend[3] && gl_polyblend.value && !softemu)
		|| VR_FlatTaaActive (); // QVR: flat TAA's scene in its own target: copied to the window here (vr/vr_temporal.cpp)
	fbodest = GL_NeedsPostprocess () ? framebufs.composite.fbo : 0;

	if (msaa)
	{
		GL_BeginGroup ("MSAA resolve");

		GL_BindFramebufferFunc (GL_READ_FRAMEBUFFER, framebufs.scene.fbo);
		if (needwarpscale)
		{
			GL_BindFramebufferFunc (GL_DRAW_FRAMEBUFFER, framebufs.resolved_scene.fbo);
			GL_BlitFramebufferFunc (0, 0, srcw, srch, 0, 0, srcw, srch, GL_COLOR_BUFFER_BIT, GL_NEAREST);
		}
		else
		{
			GL_BindFramebufferFunc (GL_DRAW_FRAMEBUFFER, fbodest);
			GL_BlitFramebufferFunc (0, 0, srcw, srch, srcx, srcy, srcx + srcw, srcy + srch, GL_COLOR_BUFFER_BIT, GL_NEAREST);
		}

		GL_EndGroup ();
	}

	GL_BindFramebufferFunc (GL_FRAMEBUFFER, fbodest);
	glViewport (srcx, srcy, r_refdef.vrect.width, r_refdef.vrect.height);

	if (!needwarpscale)
		return;

	GL_BeginGroup ("Warp/scale view");

	// QVR BEGIN: splitscreen (split11): the targets' size, not a seat's tile's (gl_screen.c); flatscale: as made (larger than
	// the window with vr_flat_render_scale above 1)
	if (framebufs.scene_width > 0)
	{
		targetw = framebufs.scene_width;
		targeth = framebufs.scene_height;
	}
	else
		SCR_SceneTargetSize (&targetw, &targeth);
	smax = srcw/(float)targetw;
	tmax = srch/(float)targeth;

	// QVR (flatscale): the window's view upscaled (vr_flat_upscale: Bilinear, FSR, NIS): warped at its own size into
	// the upscaler's source, then resampled into r_refdef.vrect (vr/vr_upscale.cpp). Nearest: the warp's own taps.
	upscale = VR_FlatUpscaling (srcw, srch, r_refdef.vrect.width, r_refdef.vrect.height);
	// splitshadow (the perf audit's P-B): nothing to warp (r_refdef.scale alone): the scene's own image upscaled, no copy
	if (upscale && !water_warp && !VR_BloodActive () && !(V_SeatView ()->blend[3] && gl_polyblend.value && !softemu)
		&& !VR_FlatTaaActive ())
	{
		VR_FlatUpscaleResolve (msaa ? framebufs.resolved_scene.color_tex : framebufs.scene.color_tex,
			msaa ? framebufs.resolved_scene.fbo : framebufs.scene.fbo, srcw, srch, targetw, targeth, fbodest, srcx, srcy,
			r_refdef.vrect.width, r_refdef.vrect.height);
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, fbodest);
		glViewport (srcx, srcy, r_refdef.vrect.width, r_refdef.vrect.height);
		GL_EndGroup ();
		return;
	}
	if (upscale)
	{
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, VR_FlatUpscaleSource (targetw, targeth));
		glViewport (0, 0, srcw, srch);
	}
	// QVR END

	GL_UseProgram (glprogs.warpscale[water_warp]);
	GL_SetState (GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));

	t = M_ForcedUnderwater () ? realtime : cl.time;
	GL_Uniform4fFunc (0, smax, tmax, water_warp ? 1.f/256.f : 0.f, (float)t);
	VR_BloodBind (); // QVR: before the existing color shift (black fades stay black)
	if (V_SeatView ()->blend[3] && gl_polyblend.value && !softemu)
		GL_Uniform4fvFunc (1, 1, V_SeatView ()->blend);
	else
		GL_Uniform4fFunc (1, 0.f, 0.f, 0.f, 0.f);
	GL_BindNative (GL_TEXTURE0, GL_TEXTURE_2D, msaa ? framebufs.resolved_scene.color_tex : framebufs.scene.color_tex);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, water_warp && msaa ? GL_LINEAR : GL_NEAREST);
	glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, water_warp && msaa ? GL_LINEAR : GL_NEAREST);

	glDrawArrays (GL_TRIANGLES, 0, 3);

	// QVR BEGIN: flatscale: the upscaler brings the scene back to the window's size (vr_flat_render_scale)
	if (upscale)
	{
		VR_FlatUpscaleResolve (0, 0, srcw, srch, targetw, targeth, fbodest, srcx, srcy, r_refdef.vrect.width, r_refdef.vrect.height);
		GL_BindFramebufferFunc (GL_FRAMEBUFFER, fbodest);
		glViewport (srcx, srcy, r_refdef.vrect.width, r_refdef.vrect.height);
	}
	// QVR END

	GL_EndGroup ();
}

#include "vr/iw/gl_rmain_stereosingle.c" // QVR: single-pass stereo's multiview pass (vr/vr_stereo_single.cpp) (moved out as it was)
/*
================
R_RenderView
================
*/
void R_RenderView (void)
{
	double	time1, time2;
	int		view_numvisedicts; // QVR: single-pass stereo: the view's entities kept (R_RenderStereoSingle)

	if (r_norefresh.value)
		return;

	if (!cl.worldmodel)
		Sys_Error ("R_RenderView: NULL worldmodel");

	time1 = 0; /* avoid compiler warning */
	if (r_speeds.value)
	{
		glFinish ();
		time1 = Sys_DoubleTime ();

		//johnfitz -- rendering statistics
		rs_brushpolys = rs_aliaspolys = rs_skypolys =
		rs_dynamiclightmaps = rs_aliaspasses = rs_skypasses = rs_brushpasses = 0;
	}
	else if (gl_finish.value)
		glFinish ();

	// QVR BEGIN: single-pass stereo: the view's entities kept for its pass (R_RenderStereoSingle); the portal view
	view_numvisedicts = cl_numvisedicts;
	memcpy (r_view_visedicts, cl_visedicts, view_numvisedicts * sizeof(cl_visedicts[0]));

	VR_ProfileBeginGPU ("setup view"); // QVR: profile
	VR_ProfileBegin ("portal view"); // QVR: profile
	VR_PortalView (); // QVR: the view through a teleporter moved there (vr/vr_portals.cpp)
	VR_ProfileEnd (); // QVR
	// QVR END
	R_SetupView (); //johnfitz -- this does everything that should be done once per frame
	VR_DebugViewTrace (0); // QVR: vr_debug_views (vr/vr_viewtrace.cpp)
	VR_ProfileEnd (); // QVR
	VR_ProfileBeginGPU ("scene"); // QVR: profile
	R_RenderScene ();
	// QVR BEGIN: temporal anti-aliasing (vr/vr_temporal.cpp), before the warp and post-processing
	VR_ProfileEnd (); // QVR
	if (framesetup.scene_fbo == framebufs.scene.fbo) // QVR: temporal anti-aliasing (vr/vr_temporal.cpp), before the warp and post-processing
		VR_TemporalResolve (framebufs.scene.fbo, framebufs.scene.color_tex, framebufs.scene.depth_stencil_tex);
	else
		VR_TemporalResolve (framebufs.composite.fbo, framebufs.composite.color_tex, framebufs.composite.depth_stencil_tex);
	VR_ProfileBeginGPU ("resolve/warp"); // QVR: profile
	// QVR END
	R_WarpScaleView ();
	// QVR BEGIN: flatscreen play's glow, grade and vignette, before the HUD (vr/vr_flatlook.cpp)
	VR_ProfileEnd (); // QVR
	VR_FlatLookApply (); // QVR: flatscreen play's glow, grade and vignette, before the HUD (vr/vr_flatlook.cpp)
	VR_FrameGenView (); // QVR: DLSS Frame Generation's HUD-less copy: the view before the visor HUD and crosshair (vr/vr_dlssfg.cpp)
	VR_DrawVisor (GL_NeedsPostprocess () ? framebufs.composite.fbo : 0u, glx + r_refdef.vrect.x, // QVR: flatscreen play's visor HUD (vr/vr_visor.cpp)
		gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height, r_refdef.vrect.width, r_refdef.vrect.height);
	VR_DrawFlatCrosshair (GL_NeedsPostprocess () ? framebufs.composite.fbo : 0u, glx + r_refdef.vrect.x, // QVR: and its crosshair (vr/vr_flatxhair.cpp)
		gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height, r_refdef.vrect.width, r_refdef.vrect.height);

	memcpy (cl_visedicts, r_view_visedicts, view_numvisedicts * sizeof(cl_visedicts[0]));
	cl_numvisedicts = view_numvisedicts;
	// QVR END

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

