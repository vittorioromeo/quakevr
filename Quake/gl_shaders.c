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

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_version.h"
#include "q_stdinc.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr/vr_profile.h"
#include "glquake.h"
#include "host.h"
#include "q_gl.h"
#include "vr/vr_glsl.h"
// QVR END
#include "gl_shaders.h"
#include "q_ctype.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_render.h" // QVR: VR_PrecompileProgramsBegin, VR_PrecompileProgramsPoll

glprogs_t glprogs;
static GLuint gl_programs[256]; // QVR: 256 (the multiview twins)
static GLuint gl_current_program;
static int gl_num_programs;

// QVR BEGIN: a shader's or program's label for the GL debuggers, cut to what every driver takes (GL_MAX_LABEL_LENGTH is 256 at
// least): the models' longer names were a GL_INVALID_VALUE each
static void GL_LabelProgram (GLenum type, GLuint id, const char *name)
{
	const size_t length = strlen (name);
	GL_ObjectLabelFunc (type, id, (GLsizei) q_min (length, (size_t) 255), name);
}
// QVR END

#include "vr/iw/gl_shaders_cache.c" // QVR: the program registry, binary cache, keys and the driver's limits (moved out as it was)

/*
=============
GL_InitError
=============
*/
static void GL_InitError (const char *message, ...)
{
	const char *fmt;
	char buf[4096];
	size_t len;
	va_list argptr;

	va_start (argptr, message);
	q_vsnprintf (buf, sizeof (buf), message, argptr);
	va_end (argptr);

	len = strlen (buf);
	while (len && q_isspace (buf[len - 1]))
		buf[--len] = '\0';

	// QVR BEGIN: -glescompat: an ES shader error listed and counted, not fatal
	if (VR_GLESShaderError (buf)) // QVR: -glescompat: listed and counted, not fatal (every program checked in one run)
		return;

	fmt =
	// QVR END
		"Your system appears to meet the minimum requirements,\n"
		"however an error was encountered during OpenGL initialization.\n"
		"This could be caused by a driver or an engine bug.\n"
		"Please report this issue, including the following details:\n"
		"\n"
		"%s\n"
		"\n"
		"Engine:	Ironwail " IRONWAIL_VER_STRING " (%d-bit)\n"
		"OpenGL:	%s\n"
		"GPU:   	%s\n"
		"Vendor:	%s\n"
#if defined(_WIN32)
		"\n"
		"(Note: you can press Ctrl+C to copy this text to clipboard)"
#endif
	;

	Sys_Error (
		fmt,
		buf,
		(int) sizeof (void *) * 8,
		gl_version,
		gl_renderer,
		gl_vendor
	);
}

/*
=============
AppendString
=============
*/
static qboolean AppendString (char **dst, const char *dstend, const char *str, int len)
{
	int avail = dstend - *dst;
	if (len < 0)
		len = Q_strlen (str);
	if (len + 1 > avail)
		return false;
	memcpy (*dst, str, len);
	(*dst)[len] = 0;
	*dst += len;
	return true;
}

/*
=============
GL_CreateShader
=============
*/
#include "vr/iw/gl_shaders_strings.c" // QVR: a shader's strings, shared by GL_CreateShader and the program cache's key (moved out as it was)
static GLuint GL_CreateShader (GLenum type, const char *source, const char *extradefs, const char *name)
{
	const char *strings[16];
	const char *typestr = NULL;
	char header[256];
	int numstrings; // QVR: was int numstrings = 0; (GL_ShaderStrings counts them)
	GLint status;
	GLuint shader;

	switch (type)
	{
		case GL_VERTEX_SHADER:
			typestr = "vertex";
			break;
		case GL_FRAGMENT_SHADER:
			typestr = "fragment";
			break;
		case GL_COMPUTE_SHADER:
			typestr = "compute";
			break;
		default:
			Sys_Error ("GL_CreateShader: unknown type 0x%X for %s", type, name);
			break;
	}

	numstrings = GL_ShaderStrings (type, source, extradefs, header, sizeof (header), strings); // QVR: was the header and the strings put together here (GL_ShaderStrings: shared with the program cache's key)

	VR_GLStep ("compile %s %s shader", name, typestr); // QVR: breadcrumbs (vr/vr_glsafe.cpp)
	shader = GL_CreateShaderFunc (type);
	GL_LabelProgram (GL_SHADER, shader, name); // QVR: cut to the limit
	VR_GLShaderSource (shader, numstrings, strings); // QVR: -glescompat: as ES 3.2 GLSL (vr/vr_glsafe.cpp)
	GL_CompileShaderFunc (shader);
	// QVR BEGIN: a multiview twin made in the background: not waited for (GL_MultiviewPending)
	if (gl_multiview_async) // QVR: a twin made in the background: not waited for (GL_MultiviewPending)
		return shader;
	if (gl_shaders_deferred && !gl_multiview_compile && !gl_arrays_compile) // QVR: its status read at GL_CreateShaders' end (GL_DeferredCheck)
		return shader;
	// QVR END
	GL_GetShaderivFunc (shader, GL_COMPILE_STATUS, &status);

	if (status != GL_TRUE)
	{
		char infolog[1024];
		memset(infolog, 0, sizeof(infolog));
		GL_GetShaderInfoLogFunc (shader, sizeof(infolog), NULL, infolog);
		// QVR BEGIN: an array twin that fails leaves its pass on the bound path
		if (gl_arrays_compile) // QVR: an array twin that fails leaves its pass on the bound path
		{
			Con_Printf ("array twin of %s: %s shader:\n%s\n", name, typestr, infolog);
			VR_GLESShaderError (NULL);
			gl_arrays_compile = 2;
			return shader;
		}
		if (gl_multiview_compile) // QVR: a twin that fails leaves its pass per eye
		{
			Con_Printf ("multiview twin of %s: %s shader:\n%s\n", name, typestr, infolog);
			VR_GLESShaderError (NULL); // (-glescompat: counted)
			gl_multiview_compile = 2;
			return shader;
		}
		// QVR END
		GL_InitError ("Error compiling %s %s shader:\n\n%s", name, typestr, infolog);
	}

	return shader;
}

/*
=============
GL_CreateProgramFromShaders
=============
*/
static GLuint GL_CreateProgramFromShaders (const GLuint *shaders, int numshaders, const char *name)
{
	GLuint program;
	GLint status;
	gldeferred_t *deferred = NULL; // QVR: its statuses read at GL_CreateShaders' end (GL_DeferredCheck)

	program = GL_CreateProgramFunc ();
	GL_LabelProgram (GL_PROGRAM, program, name); // QVR

	// QVR BEGIN: the program cache: its binary kept at GL_DeferredCheck
	if (gl_shaders_deferred && !gl_multiview_compile && !gl_arrays_compile) // QVR
	{
		int i;
		if (gl_num_deferred == countof (gl_deferred) || numshaders > (int) countof (gl_deferred[0].shaders))
			Sys_Error ("gl_deferred overflow");
		deferred = &gl_deferred[gl_num_deferred++];
		deferred->program = program;
		deferred->numshaders = numshaders;
		for (i = 0; i < numshaders; i++)
			deferred->shaders[i] = shaders[i]; // (deleted below: kept while attached, their status still there to read)
		q_strlcpy (deferred->name, name, sizeof (deferred->name));
		deferred->key = gl_progcache_key; // QVR: its binary kept at GL_DeferredCheck
	}

	// QVR END
	while (numshaders-- > 0)
	{
		GL_AttachShaderFunc (program, *shaders);
		GL_DeleteShaderFunc (*shaders);
		++shaders;
	}

	VR_GLStep ("link %s", name); // QVR: breadcrumbs (vr/vr_glsafe.cpp)
	if (gl_progcache_key) // QVR: its binary to be kept (GL_ProgramToCache)
		GL_ProgramParameteriFunc (program, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
	GL_LinkProgramFunc (program);
	status = GL_TRUE;
	if (!gl_multiview_async && !deferred) // QVR: a twin made in the background: its status later (GL_MultiviewPending); deferred: GL_DeferredCheck
		GL_GetProgramivFunc (program, GL_LINK_STATUS, &status);

	if (status != GL_TRUE)
	{
		char infolog[1024];
		memset(infolog, 0, sizeof(infolog));
		GL_GetProgramInfoLogFunc (program, sizeof(infolog), NULL, infolog);
		// QVR BEGIN: the world's array twins (QVR_WORLD_ARRAYS)
		if (gl_arrays_compile) // QVR: an array twin
		{
			Con_Printf ("array twin of %s: link:\n%s\n", name, infolog);
			gl_arrays_compile = 2;
		}
		else if (gl_multiview_compile) // QVR: a twin
		{
			Con_Printf ("multiview twin of %s: link:\n%s\n", name, infolog);
			gl_multiview_compile = 2;
		}
		else
		GL_InitError ("Error linking %s program:\n\n%s\n\n(%s)", name, infolog, GL_StorageBlockLimits ()); // QVR: the limits
		// QVR END
	}
	else if (gl_progcache_key && !deferred && !gl_multiview_async) // QVR: the program cache (deferred: GL_DeferredCheck)
		GL_ProgramToCache (program, gl_progcache_key);

	GL_ProgramRegister (program); // QVR

	return program;
}

#include "vr/iw/gl_shaders_queue.c" // QVR: the deferred link checks and the queued program compiles (moved out as it was)
/*
====================
GL_CreateProgramFromSources
====================
*/
static GLuint GL_CreateProgramFromSources (int count, const GLchar **sources, const GLenum *types, const char *name, va_list argptr)
{
	char macros[1024];
	char eval[1024]; // QVR: as macros (a name's defines: the Quest preset's plain models' reach 335 characters)
	char *pipe;
	int i, realcount;
	GLuint shaders[2];

	if (count <= 0 || count > 2)
		Sys_Error ("GL_CreateProgramFromSources: invalid source count (%d)", count);

	// QVR BEGIN: a name cut short lost its last defines without a word (a feature compiled in that was meant out; a define cut
	// before its value, a compile error): stop instead
	if (q_vsnprintf (eval, sizeof (eval), name, argptr) >= (int) sizeof (eval))
		Sys_Error ("GL_CreateProgram: the program's name and defines are over %d characters:\n%s", (int) sizeof (eval) - 1, eval);
	// QVR END
	macros[0] = 0;

	pipe = strchr (name, '|');
	if (pipe) // parse symbol list and generate #defines
	{
		char *dst = macros;
		char *dstend = macros + sizeof (macros);
		char *src = eval + 1 + (pipe - name);

		while (*src == ' ')
			src++;

		while (*src)
		{
			char *srcend = src + 1;
			while (*srcend && *srcend != ';')
				srcend++;

			if (!AppendString (&dst, dstend, "#define ", 8) ||
				!AppendString (&dst, dstend, src, srcend - src) ||
				!AppendString (&dst, dstend, "\n", 1))
				Sys_Error ("GL_CreateProgram: symbol overflow for %s", eval);

			src = srcend;
			while (*src == ';' || *src == ' ')
				src++;
		}

		AppendString (&dst, dstend, "\n", 1);
	}

	name = eval;

	// QVR BEGIN: the program cache, the shader queue and the multiview twins' sources (was: realcount = 0; the shaders made; return GL_CreateProgramFromShaders)
	{ // QVR: a graphics program's sources kept for its multiview twin (GL_MultiviewProgram)
		// QVR: OpenGL ES links no graphics program without a fragment shader (the depth-only ones: the sky stencil, the
		// world's depth pre-pass): an empty one there (the Quest's Adreno refuses the link; QUEST_OPTIMISATIONS.md, C4b)
		const qboolean emptyfrag = count == 2 && types[0] == GL_VERTEX_SHADER && sources[0] && !sources[1] && GL_VertexOnlyEmptyFrag ();
		const char *emptysource = "void main() {}\n";
		unsigned long long key = 0;
		GLuint program = 0;
		const double perft0 = VR_PerfRecording() ? Sys_DoubleTime () : 0.0; // QVR: the perf recorder (a mid-game compile is a hitch)
		qboolean compiled = false;
		if (gl_shaders_queueing && !gl_multiview_compile && !gl_arrays_compile && !gl_multiview_async) // QVR: the queued set (GL_ShadersPump)
			program = GL_QueueProgram (count, sources, types, macros, name, emptyfrag);
		else if (gl_progcache_on && !gl_multiview_compile && !gl_arrays_compile && !gl_multiview_async) // QVR: the program cache
		{
			for (i = 0; i < count; i++)
				if (sources[i])
					key = GL_ProgramKey (key, types[i], sources[i], macros);
			if (emptyfrag)
				key = GL_ProgramKey (key, GL_FRAGMENT_SHADER, emptysource, macros);
			program = GL_ProgramFromCache (key, name);
		}
		if (!program)
		{
			realcount = 0;
			for (i = 0; i < count; i++)
				if (sources[i])
					shaders[realcount++] = GL_CreateShader (types[i], sources[i], macros, name);
			if (emptyfrag)
				shaders[realcount++] = GL_CreateShader (GL_FRAGMENT_SHADER, emptysource, macros, name);
			gl_progcache_key = key;
			program = GL_CreateProgramFromShaders (shaders, realcount, name);
			gl_progcache_key = 0;
			compiled = true;
		}
		if (VR_PerfRecording() && !gl_shaders_queueing)
			VR_PerfEvent (compiled ? VR_PERF_SHADER : VR_PERF_SHADERBIN, (Sys_DoubleTime () - perft0) * 1000.0, name);
		if (count == 2 && !gl_multiview_compile && gl_num_progsources < (int) countof (gl_progsources))
		{
			glprogsource_t *src = &gl_progsources[gl_num_progsources++];
			memset (src, 0, sizeof (*src));
			src->program = program;
			src->sources[0] = sources[0];
			src->sources[1] = sources[1];
			q_strlcpy (src->macros, macros, sizeof (src->macros));
			q_strlcpy (src->name, name, sizeof (src->name));
			// the ported passes' (STEREO.md): the world's solid and fence surfaces and its depth pre-pass, the alias models
			// (and their forms, which the ES profile draws them with: questopt6d; the body's is a view entity's, per eye) and
			// their depth pre-pass (mvalias: without it the pass shaded each covered pixel of a model about twice)
			src->ported = !strncmp (name, "world|", 6) || !strncmp (name, "world pdo|", 10) || !strncmp (name, "world depth", 11) ||
				!strncmp (name, "alias depth|", 12) ||
				!strncmp (name, "world boughs|", 13) || !strncmp (name, "world decal retro|", 18) || !strncmp (name, "world pdo decal retro|", 22) || !strncmp (name, "alias|", 6) ||
				!strncmp (name, "alias opaque|", 13) || !strncmp (name, "alias plain|", 12) || !strncmp (name, "alias gore|", 11) ||
				!strncmp (name, "alias skin|", 11) || !strncmp (name, "alias lean|", 11);
			gl_multiview_unprepared = gl_multiview_unprepared || src->ported;
		}
		else if (count == 2 && !gl_multiview_compile)
			gl_progsources_dropped++;
		return program;
	}
	// QVR END
}

#include "vr/iw/gl_shaders_multiview.c" // QVR: the world's array twins and the multiview twins (single-pass stereo) (moved out as it was)
/*
====================
GL_CreateProgram

Compiles and returns GLSL program.
====================
*/
static FUNC_PRINTF(3,4) GLuint GL_CreateProgram (const GLchar *vertSource, const GLchar *fragSource, const char *name, ...)
{
	const GLchar *sources[2] = {vertSource, fragSource};
	GLenum types[2] = {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER};
	va_list argptr;
	GLuint program;
	const double start = Sys_DoubleTime (); // QVR

	va_start (argptr, name);
	program = GL_CreateProgramFromSources (2, sources, types, name, argptr);
	va_end (argptr);

	// QVR BEGIN: a program made in play is a hitch (a lazily made variant: GL_WorldDecalRetroProgram's translucent ones)
	if (cls.state == ca_connected && cls.signon == SIGNONS)
	{
		char macros[256];
		va_start (argptr, name);
		q_vsnprintf (macros, sizeof (macros), name, argptr);
		va_end (argptr);
		Con_DPrintf ("GL program made in play: %s, %.0f ms\n", macros, (Sys_DoubleTime () - start) * 1000.0);
	}
	// QVR END

	return program;
}

/*
====================
GL_CreateComputeProgram

Compiles and returns GLSL program.
====================
*/
static FUNC_PRINTF(2,3) GLuint GL_CreateComputeProgram (const GLchar *source, const char *name, ...)
{
	GLenum type = GL_COMPUTE_SHADER;
	va_list argptr;
	GLuint program;

	va_start (argptr, name);
	program = GL_CreateProgramFromSources (1, &source, &type, name, argptr);
	va_end (argptr);

	return program;
}

/*
====================
GL_UseProgram
====================
*/
void GL_UseProgram (GLuint program)
{
	if (gl_multiview_draw && program) // QVR: the multiview pass (single-pass stereo): the program's twin
		program = GL_MultiviewProgram (program);
	if (program == gl_current_program)
		return;
	gl_current_program = program;
	GL_UseProgramFunc (program);
}

// QVR BEGIN: questopt5-8: the bound program read back without a glGet
/*
====================
GL_CurrentProgram -- QVR (questopt5-8)

The program GL_UseProgram bound last (a uniform's cache by program: VR_AliasShadowClip)
====================
*/
GLuint GL_CurrentProgram (void)
{
	return gl_current_program;
}

// QVR END
/*
====================
GL_ClearCachedProgram

This must be called if you do anything that could make the cached program
invalid (e.g. manually binding, destroying the context).
====================
*/
void GL_ClearCachedProgram (void)
{
	gl_current_program = 0;
	GL_UseProgramFunc (0);
}

/*
=============
GL_CreateShaders
=============
*/
#include "vr/iw/gl_shaders_deferred.c" // QVR: the driver's threads compile a set: its statuses checked once, at its end (moved out as it was)
void GL_CreateShaders (void)
{
	// QVR BEGIN: GL_CreateShaders split in three: begin, the set (GL_CreateShadersAll, also queued), end; the driver's threads
	GL_CreateShadersBegin ();
	gl_shaders_deferred = gl_parallel_compile_able; // QVR: the driver's threads (GL_DeferredCheck at the end)
	GL_CreateShadersAll ();
	GL_DeferredCheck ();
	gl_shaders_deferred = false;
	GL_CreateShadersEnd ();
}

#include "vr/iw/gl_shaders_async.c" // QVR: the shader sets made over the loading panel's frames and their lite forms (QUEST_OPTIMISATIONS.md) (moved out as it was)
static void GL_CreateShadersAll (void)
{
	int palettize, dither, mode, alphatest, warp, oit, form;
	// QVR END

	gl_world_lite = VR_GLESWorldLiteFirst (); // QVR: the start's first set: the lite form the last session made last (its settings come with the config after it)

	glprogs.gui = GL_CreateProgram (gui_vertex_shader, gui_fragment_shader, "gui");
	glprogs.viewblend = GL_CreateProgram (viewblend_vertex_shader, viewblend_fragment_shader, "viewblend");
	for (warp = 0; warp < 2; warp++)
		glprogs.warpscale[warp] = GL_CreateProgram (warpscale_vertex_shader, warpscale_fragment_shader, "view warp/scale|WARP %d", warp);
	for (palettize = 0; palettize < 3; palettize++)
		glprogs.postprocess[palettize] = GL_CreateProgram (postprocess_vertex_shader, postprocess_fragment_shader, "postprocess|PALETTIZE %d", palettize);

	for (mode = 0; mode < 2; mode++)
		glprogs.oit_resolve[mode] = GL_CreateProgram (oit_resove_vertex_shader, oit_resove_fragment_shader, "oit resolve|MSAA %d", mode);

	gl_shaders_lazy = VR_GLESForm (VR_GLES_FORM_GLSL); // QVR: the ES profile's start set (GL_ShadersLazyStart)
	for (oit = 0; oit < 2; oit++)
		for (dither = 0; dither < 3; dither++)
			for (mode = 0; mode < 3; mode++)
				// QVR BEGIN: the world without the lights' loop, for views no light reaches its surfaces in (C4t)
				if (GL_ShadersLazyStart (oit, dither, 0))
					GL_WorldProgram (oit, dither, mode);
	for (dither = 0; dither < 3; dither++) // QVR: the world without the lights' loop, for views no light reaches its surfaces in (C4t, QUEST_OPTIMISATIONS.md 6z: Adreno pays ~4 ms for the loop compiled in)
		for (mode = 0; mode < 2; mode++)
			glprogs.world_unlit[dither][mode] = GL_WorldUnlitForms ()
				? GL_CreateProgram (world_vertex_shader, world_fragment_shader, "world|OIT 0; DITHER %d; MODE %d; QVR_NOLIGHTS 1%s%s", dither, mode,
					mode == WORLDSHADER_SOLID ? "; NO_DECAL_RETRO 1" : "", GL_WorldLiteDefines ())
				: 0;
	GL_WorldUnlitNoMarksProgram (0); // QVR: and without the marks' code (the other dithers' when asked for)
	for (dither = 0; dither < 3; dither++) // QVR: the opaque world writing its parallax hits' depth (vr_parallax_depth_write)
		glprogs.world_pdo[dither] = GL_CreateProgram (world_vertex_shader, world_fragment_shader, "world pdo|OIT 0; DITHER %d; MODE %d; PDO 1; NO_DECAL_RETRO 1", dither, WORLDSHADER_SOLID);
				// QVR END

	for (dither = 0; dither < 2; dither++)
	{
		for (oit = 0; oit < 2; oit++)
		{
			// QVR BEGIN: the ES profile's start set: these made when first asked for (GL_ShadersLazyStart)
			if (GL_ShadersLazyStart (oit, dither, 0))
			{
				GL_WaterProgram (oit, dither);
				GL_ParticlesProgram (oit, dither);
			}
			// QVR END
		}
		for (mode = 0; mode < 2; mode++)
			glprogs.skycubemap[mode][dither] = GL_CreateProgram (sky_cubemap_vertex_shader, sky_cubemap_fragment_shader, "sky cubemap|ANIM %d; DITHER %d", mode, dither);
		glprogs.skylayers[dither] = GL_CreateProgram (sky_layers_vertex_shader, sky_layers_fragment_shader, "sky layers|DITHER %d", dither);
		glprogs.skyboxside[dither] = GL_CreateProgram (sky_boxside_vertex_shader, sky_boxside_fragment_shader, "skybox side|DITHER %d", dither);
		glprogs.sprites[dither] = GL_CreateProgram (sprites_vertex_shader, sprites_fragment_shader, "sprites|DITHER %d", dither);
	}
	glprogs.skystencil = GL_CreateProgram (skystencil_vertex_shader, NULL, "sky stencil");
	glprogs.world_depth = GL_CreateProgram (world_vertex_shader, NULL, "world depth|OIT 0; DITHER 0; MODE %d", WORLDSHADER_SOLID); // QVR
	glprogs.world_depth_pdo = GL_CreateProgram (world_vertex_shader, world_depth_fragment_shader, "world depth pdo|OIT 0; DITHER 0; MODE %d; PDO 1", WORLDSHADER_SOLID); // QVR: pixel depth offset (vr_parallax_depth_write)
	glprogs.world_depth_holes = GL_CreateProgram (world_vertex_shader, world_depth_holes_fragment_shader, "world depth holes|OIT 0; DITHER 0; MODE %d", WORLDSHADER_SOLID); // QVR: while the carved world has boxes (vr/vr_geomod_draw.cpp): the pre-pass discards the world's own fragments in them too

	int poseverttype;
	for (oit = 0; oit < 2; oit++)
		for (mode = 0; mode < 3; mode++)
			for (alphatest = 0; alphatest < 2; alphatest++)
				// QVR BEGIN: the opaque models' forms (GL_AliasFormProgram; the ES profile's)
				for (poseverttype = 0; poseverttype < 3; poseverttype++)
					if (GL_ShadersLazyStart (oit, 0, mode))
						GL_AliasProgram (oit, mode, alphatest, poseverttype);
	for (form = 0; form < ALIASFORM_COUNT; form++) // QVR: the opaque models' forms (GL_AliasFormProgram; the ES profile's)
		for (mode = 0; mode < 3; mode++)
			for (poseverttype = 0; poseverttype < 3; poseverttype++)
				if (GL_AliasFormAvailable (form) && GL_ShadersLazyStart (0, 0, mode) && (VR_GLESForm (VR_GLES_FORM_GLSL) || form != ALIASFORM_OPAQUE)) // (the PC's: plain, gore, skin; the others when asked for)
				{
					int variant;
					for (variant = 0; variant < 4; variant++) // qtune: the variants made here (GL_AliasFormVariants)
						if ((variant & ~GL_AliasFormVariants ()) == 0 && (variant == 0 || (form >= ALIASFORM_PLAIN && form <= ALIASFORM_SKIN) || form == ALIASFORM_LEAN))
							GL_AliasFormProgramV (form, variant, mode, poseverttype);
				}
	for (poseverttype = 0; poseverttype < 3; poseverttype++) // QVR; MODE 0 (standard) in these: an undefined name in #if is an error in GLSL (strict drivers)
		glprogs.alias_depth[poseverttype] = GL_CreateProgram (alias_vertex_shader, NULL, "alias depth|MODE 0; POSEVERTTYPE %d", poseverttype);
	for (poseverttype = 0; poseverttype < 3; poseverttype++) // QVR: into all their faces at once (vr/vr_lighting.cpp)
		glprogs.alias_depth_layered[poseverttype] = gl_viewport_layer_able ?
			GL_CreateProgram (alias_vertex_shader, NULL, "alias depth layered|MODE 0; POSEVERTTYPE %d; LAYERED %d", poseverttype, gl_viewport_layer_able) : 0;
	for (poseverttype = 0; poseverttype < 3; poseverttype++) // QVR: wounds painted on models (vr/vr_wounds.cpp)
		glprogs.woundpaint[poseverttype] = GL_CreateProgram (alias_vertex_shader, wound_paint_fragment_shader, "wound paint|MODE 0; POSEVERTTYPE %d; WOUNDPAINT 1", poseverttype);
	glprogs.woundpaintbox = GL_CreateProgram (wound_paint_box_vertex_shader, wound_paint_fragment_shader, "wound paint box"); // QVR: a held brush model's (vr/vr_wounds.cpp)
				// QVR END

	glprogs.debug3d = GL_CreateProgram (debug3d_vertex_shader, debug3d_fragment_shader, "debug3d");
	// QVR BEGIN: the ambient effects grown on the world (vr/vr_grass.cpp, vr/vr_amb_moss.cpp)
	glprogs.grass = GL_CreateProgram (grass_vertex_shader, grass_fragment_shader, "grass"); // vr/vr_grass.cpp
	glprogs.grass_shadow = GL_CreateProgram (grass_vertex_shader, NULL, "grass shadow|GRASS_SHADOW 1"); // QVR: vr/vr_grass.cpp (grassshade)
	glprogs.grass_contact = GL_CreateProgram (grass_contact_vertex_shader, grass_contact_fragment_shader, "grass contact"); // QVR: vr/vr_grass.cpp (grassshade)
	// QVR BEGIN: ambshafts: the ambient light shafts and dust motes
	glprogs.amb_shafts = GL_CreateProgram (amb_shafts_vertex_shader, amb_shafts_fragment_shader, "ambient light shafts"); // QVR: vr/vr_amb_shafts.cpp
	glprogs.amb_sunvol = GL_CreateProgram (amb_sunvol_vertex_shader, amb_sunvol_fragment_shader, "ambient sun volume"); // QVR: vr/vr_amb_sunvol.cpp (shafts3)
	glprogs.amb_sunvol_cached = GL_CreateProgram (amb_sunvol_vertex_shader, amb_sunvol_fragment_shader, "ambient sun volume cached|SUN_DUST_CACHE"); // QVR: vr_amb_sunvol.cpp
	glprogs.amb_sunvol_fetch = VR_SunVolumeFetchAble () ? GL_CreateProgram (amb_sunvol_vertex_shader, amb_sunvol_fragment_shader, "ambient sun volume fetch|SUNVOL_FETCH") : 0; // QVR: its scene depth read in the tile (questcrash)
	glprogs.amb_sunvol_composite = GL_CreateProgram (amb_sunvol_composite_vertex_shader, amb_sunvol_composite_fragment_shader, "ambient sun volume composite"); // QVR: half-res sun volume composite (vr_amb_sunvol.cpp)
	glprogs.amb_motes = GL_CreateProgram (amb_motes_vertex_shader, amb_motes_fragment_shader, "ambient dust motes"); // QVR: vr/vr_amb_motes.cpp
	glprogs.rain = GL_CreateProgram (rain_vertex_shader, rain_fragment_shader, "rain"); // QVR: vr/vr_rain.cpp
	glprogs.carvedtext = GL_CreateProgram (carvedtext_vertex_shader, carvedtext_fragment_shader, "carved text"); // vr/vr_carvedtext.cpp (hubtext)
	glprogs.moss = GL_CreateProgram (moss_vertex_shader, moss_fragment_shader, "moss"); // vr/vr_amb_moss.cpp (ambmoss)
	glprogs.ambwebs = GL_CreateProgram (ambwebs_vertex_shader, ambwebs_fragment_shader, "ambwebs"); // vr/vr_amb_webs.cpp, vr/vr_amb_flies.cpp
	// QVR END

	glprogs.clear_indirect = GL_WorldUnlitForms () // QVR: the ES profile's clears the world's lit commands too (C4v; the PC's with vr_gl_pc_forms 4)
		? GL_CreateComputeProgram (clear_indirect_compute_shader, "clear indirect draw params|QVR_LITSPLIT 1")
		: GL_CreateComputeProgram (clear_indirect_compute_shader, "clear indirect draw params");
	glprogs.gather_indirect = GL_CreateComputeProgram (gather_indirect_compute_shader, "indirect draw gather");
	glprogs.cull_mark = GL_WorldUnlitForms () // QVR: the ES profile's: the world's lit surfaces to their own commands (C4v; the PC's with vr_gl_pc_forms 4)
		? GL_CreateComputeProgram (cull_mark_compute_shader, "cull/mark|QVR_LITSPLIT 1")
		: GL_CreateComputeProgram (cull_mark_compute_shader, "cull/mark");
	glprogs.cluster_lights = GL_CreateComputeProgram (cluster_lights_compute_shader, "light cluster");
	for (mode = 0; mode < 3; mode++)
		glprogs.palette_init[mode] = GL_CreateComputeProgram (palette_init_compute_shader, "palette init|MODE %d", mode);
	glprogs.palette_postprocess = GL_CreateComputeProgram (palette_postprocess_compute_shader, "palette postprocess");
}

#include "vr/iw/gl_shaders_programs.c" // QVR: the decal retro programs and the lazy program getters (world, alias forms, water, particles) (moved out as it was)
/*
=============
GL_DeleteShaders
=============
*/
void GL_DeleteShaders (void)
{
	int i;
	for (i = 0; i < gl_num_programs; i++)
	{
		GL_DeleteProgramFunc (gl_programs[i]);
		gl_programs[i] = 0;
	}
	gl_num_programs = 0;
	// QVR BEGIN: the multiview, queue and arrays state reset with the programs
	gl_num_progsources = 0; // QVR: (the twins were among gl_programs)
	gl_progsources_dropped = 0; // QVR
	gl_multiview_pending = 0; // QVR
	gl_arrays_merge_tried = false; // QVR
	gl_num_queue = gl_queue_submitted = gl_queue_done = gl_queue_compiling = 0; // QVR: a queued set's (its programs among gl_programs)
	gl_queue_active = false; // QVR
	// QVR END

	GL_UseProgramFunc (0);
	gl_current_program = 0;

	memset (&glprogs, 0, sizeof(glprogs));
}

#include "vr/iw/gl_shaders_reload.c" // QVR: tests: vr_shader_reload compiles the engine's shaders again (moved out as it was)
