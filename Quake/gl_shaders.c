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
#include "gl_shaders.h"
#include "q_ctype.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_render.h" // QVR: VR_PrecompileProgramsBegin, VR_PrecompileProgramsPoll

glprogs_t glprogs;
static GLuint gl_programs[256]; // QVR: 256 (the multiview twins)
static GLuint gl_current_program;
static int gl_num_programs;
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

	if (VR_GLESShaderError (buf)) // QVR: -glescompat: listed and counted, not fatal (every program checked in one run)
		return;

	fmt =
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
static int GL_ShaderStrings (GLenum type, const char *source, const char *extradefs, char *header, size_t headersize, const char **strings)
{ // QVR: a shader's strings (GL_CreateShader; the program cache's key, GL_ProgramKey)
	int numstrings = 0;
	q_snprintf (header, headersize,
		"#version 430\n"
		"\n"
		"#define BINDLESS %d\n"
		"#define REVERSED_Z %d\n"
		"#define QVR_SHADER_AB %d\n" // QVR: tests (vr_shader_reload)
		"#define QVR_MP %s\n", // QVR: qworld, the ES profile's medium precision for colours and light terms (vr_gl_mediump: lite bit 29); nothing elsewhere
		gl_bindless_able,
		gl_clipcontrol_able,
		gl_shader_ab,
		(gl_world_lite & (1 << 29)) ? "mediump" : ""
	);
	strings[numstrings++] = header;
	// QVR: a multiview twin (single-pass stereo): both eyes from each draw. The fragment shader's view comes from the
	// vertex shader as a flat input (QvrViewIndex: the source's main renamed, a main of ours sets it and calls it), not
	// from gl_ViewID_OVR: on the Quest's Adreno the fragment shaders' gl_ViewID_OVR read the right eye's values for parts of
	// the left eye's (its fog and light clusters: black far hills against the sky and stray pixels on lit floors in the
	// left eye; questopt6d found, questopt6e fixed). The PC's drivers draw the same either way.
	if (gl_multiview_compile)
		strings[numstrings++] = type == GL_VERTEX_SHADER ?
			"#extension GL_OVR_multiview2 : require\nlayout(num_views = 2) in;\n#define QVR_MULTIVIEW 1\n#define QVR_VIEW int(gl_ViewID_OVR)\n#define main QvrViewMain\n" :
			"#extension GL_OVR_multiview2 : require\n#define QVR_MULTIVIEW 1\nlayout(location=30) flat in int QvrViewIndex;\n#define QVR_VIEW QvrViewIndex\n";

	if (extradefs && *extradefs)
		strings[numstrings++] = extradefs;
	strings[numstrings++] = source;
	if (gl_multiview_compile && type == GL_VERTEX_SHADER)
		strings[numstrings++] = "\n#undef main\nlayout(location=30) flat out int QvrViewIndex; // (30: no shader's own; ES 3.2 drivers have 32)\n\nvoid main()\n{\n\tQvrViewIndex = int(gl_ViewID_OVR);\n\tQvrViewMain();\n}\n";
	return numstrings;
}

static GLuint GL_CreateShader (GLenum type, const char *source, const char *extradefs, const char *name)
{
	const char *strings[16];
	const char *typestr = NULL;
	char header[256];
	int numstrings;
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

	numstrings = GL_ShaderStrings (type, source, extradefs, header, sizeof (header), strings);

	VR_GLStep ("compile %s %s shader", name, typestr); // QVR: breadcrumbs (vr/vr_glsafe.cpp)
	shader = GL_CreateShaderFunc (type);
	GL_ObjectLabelFunc (GL_SHADER, shader, -1, name);
	VR_GLShaderSource (shader, numstrings, strings); // QVR: -glescompat: as ES 3.2 GLSL (vr/vr_glsafe.cpp)
	GL_CompileShaderFunc (shader);
	if (gl_multiview_async) // QVR: a twin made in the background: not waited for (GL_MultiviewPending)
		return shader;
	if (gl_shaders_deferred && !gl_multiview_compile && !gl_arrays_compile) // QVR: its status read at GL_CreateShaders' end (GL_DeferredCheck)
		return shader;
	GL_GetShaderivFunc (shader, GL_COMPILE_STATUS, &status);

	if (status != GL_TRUE)
	{
		char infolog[1024];
		memset(infolog, 0, sizeof(infolog));
		GL_GetShaderInfoLogFunc (shader, sizeof(infolog), NULL, infolog);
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
	GL_ObjectLabelFunc (GL_PROGRAM, program, -1, name);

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

	// QVR: a name cut short lost its last defines without a word (a feature compiled in that was meant out; a define cut
	// before its value, a compile error): stop instead
	if (q_vsnprintf (eval, sizeof (eval), name, argptr) >= (int) sizeof (eval))
		Sys_Error ("GL_CreateProgram: the program's name and defines are over %d characters:\n%s", (int) sizeof (eval) - 1, eval);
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

	{ // QVR: a graphics program's sources kept for its multiview twin (GL_MultiviewProgram)
		// QVR: OpenGL ES links no graphics program without a fragment shader (the depth-only ones: the sky stencil, the
		// world's depth pre-pass): an empty one there (the Quest's Adreno refuses the link; QUEST_OPTIMISATIONS.md, C4b)
		const qboolean emptyfrag = count == 2 && types[0] == GL_VERTEX_SHADER && sources[0] && !sources[1] && GL_VertexOnlyEmptyFrag ();
		const char *emptysource = "void main() {}\n";
		unsigned long long key = 0;
		GLuint program = 0;
		const double perft0 = vr_perf_recording ? Sys_DoubleTime () : 0.0; // QVR: the perf recorder (a mid-game compile is a hitch)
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
		if (vr_perf_recording && !gl_shaders_queueing)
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
			// (and their forms, which the ES profile draws them with: questopt6d; the body's is a view entity's, per eye)
			src->ported = !strncmp (name, "world|", 6) || !strncmp (name, "world pdo|", 10) || !strncmp (name, "world depth", 11) ||
				!strncmp (name, "world decal retro|", 18) || !strncmp (name, "world pdo decal retro|", 22) || !strncmp (name, "alias|", 6) ||
				!strncmp (name, "alias opaque|", 13) || !strncmp (name, "alias plain|", 12) || !strncmp (name, "alias gore|", 11) ||
				!strncmp (name, "alias skin|", 11) || !strncmp (name, "alias lean|", 11);
			gl_multiview_unprepared = gl_multiview_unprepared || src->ported;
		}
		else if (count == 2 && !gl_multiview_compile)
			gl_progsources_dropped++;
		return program;
	}
}

/*
====================
GL_WorldArraysRegister -- QVR

An array twin (`twin`, made from `src` with `macros`) among the programs with sources, as a ported pass's own, so that
the multiview pass draws its multiview twin (QVR_WORLD_ARRAYS and QVR_MULTIVIEW: GL_MultiviewProgram, made ahead by
GL_MultiviewPrepare, checked by GL_MultiviewCheck). Without it the pass drew the array twin itself: the driver drew the
first view into both layers (the right eye's world seen from the left eye under the ES profile; questopt6d). False:
no room for it (the sources' list full, or its macros too long): the caller keeps the bound path.
====================
*/
static qboolean GL_WorldArraysRegister (const glprogsource_t *src, GLuint twin, const char *macros)
{
	glprogsource_t *entry;
	if (gl_num_progsources >= (int) countof (gl_progsources) || strlen (macros) >= sizeof (entry->macros))
		return false;
	entry = &gl_progsources[gl_num_progsources++];
	memset (entry, 0, sizeof (*entry));
	entry->program = twin;
	entry->sources[0] = src->sources[0];
	entry->sources[1] = src->sources[1];
	q_strlcpy (entry->macros, macros, sizeof (entry->macros));
	q_strlcpy (entry->name, src->name, sizeof (entry->name));
	entry->ported = true;
	entry->arraytried = true; // (an array twin has none of its own)
	gl_multiview_unprepared = true;
	return true;
}

/*
====================
GL_WorldArraysProgram -- QVR

The twin of world program `program` drawing with the world's textures in arrays (QVR_WORLD_ARRAYS: the bound path's
draw of many calls, vr/vr_worldarrays.cpp), made the first time it is asked for; 0 for a program without one (not a
world program, the liquids', or a twin that failed to compile: its pass stays on the bound path). `depthonly`: the
program reads no texture (the depth pre-pass): any call may join its draws.
====================
*/
GLuint GL_WorldArraysProgram (GLuint program, qboolean *depthonly)
{
	GLenum types[2] = {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER};
	char macros[1024 + 64];
	GLuint shaders[2];
	glprogsource_t *src = NULL;
	int i, realcount;

	*depthonly = false;
	for (i = 0; i < gl_num_progsources && !src; i++)
		if (gl_progsources[i].program == program)
			src = &gl_progsources[i];
	if (!src || !program)
		return 0;
	*depthonly = src->sources[1] == NULL;
	if (src->arraytried)
		return src->arraytwin;
	src->arraytried = true;
	if (strncmp (src->name, "world|", 6) && strncmp (src->name, "world pdo|", 10) && strncmp (src->name, "world depth", 11) &&
		strncmp (src->name, "world decal retro|", 18) && strncmp (src->name, "world pdo decal retro|", 22))
		return 0;
	if (strstr (src->name, "MODE " QS_STRINGIFY (WORLDSHADER_WATER))) // the liquids' (translucent, in their order) stay as they are
		return 0;
	q_snprintf (macros, sizeof (macros), "%s#define QVR_WORLD_ARRAYS 1\n", src->macros);
	gl_arrays_compile = 1;
	{
		const qboolean emptyfrag = !src->sources[1] && GL_VertexOnlyEmptyFrag ();
		const unsigned long long key = GL_TwinProgramKey (src->sources, macros, emptyfrag);
		if (key && (src->arraytwin = GL_ProgramFromCache (key, src->name)) != 0) // (the program cache)
		{
			gl_arrays_compile = 0;
			if (!GL_WorldArraysRegister (src, src->arraytwin, macros))
				src->arraytwin = 0;
			return src->arraytwin;
		}
		gl_progcache_key = key; // (its binary kept once linked: GL_CreateProgramFromShaders)
	}
	for (i = 0, realcount = 0; i < 2; i++)
		if (src->sources[i])
			shaders[realcount++] = GL_CreateShader (types[i], src->sources[i], macros, src->name);
	if (realcount == 1 && GL_VertexOnlyEmptyFrag ()) // (the depth pre-pass's twin: an empty fragment shader, as above)
		shaders[realcount++] = GL_CreateShader (GL_FRAGMENT_SHADER, "void main() {}\n", macros, src->name);
	if (gl_arrays_compile == 1)
		src->arraytwin = GL_CreateProgramFromShaders (shaders, realcount, src->name);
	else
		for (i = 0; i < realcount; i++)
			GL_DeleteShaderFunc (shaders[i]);
	gl_progcache_key = 0;
	if (gl_arrays_compile != 1)
		src->arraytwin = 0;
	gl_arrays_compile = 0;
	if (src->arraytwin && !GL_WorldArraysRegister (src, src->arraytwin, macros))
		src->arraytwin = 0; // (its program stays among gl_programs: freed with them)
	return src->arraytwin;
}

int GL_WorldRigLightsOff (void) // QVR: the world's programs skip the rig's small lights (C4v; vr_rig_lights_world 0)
{
	return (gl_world_lite & (1 << 27)) != 0;
}

/*
====================
GL_WorldArraysMergeProgram -- QVR

The compute program putting a draw's calls' indices one after another (world_arrays_merge_compute_shader), made the
first time it is needed (only the bound path with the world's textures in arrays uses it).
====================
*/
GLuint GL_WorldArraysMergeProgram (void)
{
	if (!glprogs.world_arrays_merge && !gl_arrays_merge_tried)
	{
		GLuint program;
		gl_arrays_merge_tried = true;
		gl_arrays_compile = 1;
		program = GL_CreateComputeProgram (world_arrays_merge_compute_shader, "world arrays merge");
		glprogs.world_arrays_merge = gl_arrays_compile == 1 ? program : 0;
		gl_arrays_compile = 0;
	}
	return glprogs.world_arrays_merge;
}


/*
====================
GL_MultiviewMake -- QVR

The multiview twin of `src`'s program compiled and linked; `async`: not waited for (GL_MultiviewPending tells when it
is done, and whether it failed).
====================
*/
static void GL_MultiviewMake (glprogsource_t *src, qboolean async)
{
	GLenum types[2] = {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER};
	GLuint shaders[2];
	int j, realcount;
	const qboolean emptyfrag = !src->sources[1] && GL_VertexOnlyEmptyFrag ();
	unsigned long long key;
	src->tried = true;
	gl_multiview_compile = 1;
	key = GL_TwinProgramKey (src->sources, src->macros, emptyfrag); // (the multiview header in: gl_multiview_compile)
	src->twinkey = 0;
	if (key && (src->twin = GL_ProgramFromCache (key, src->name)) != 0) // (the program cache)
	{
		src->pending = false;
		gl_multiview_compile = 0;
		return;
	}
	gl_multiview_async = async;
	gl_progcache_key = async ? 0 : key; // (a background link's binary is read when it is done: GL_MultiviewPending)
	src->twinkey = async ? key : 0;
	for (j = 0, realcount = 0; j < 2; j++)
		if (src->sources[j])
			shaders[realcount++] = GL_CreateShader (types[j], src->sources[j], src->macros, src->name);
	if (realcount == 1 && GL_VertexOnlyEmptyFrag ()) // (a vertex-only program: an empty fragment shader, as above)
		shaders[realcount++] = GL_CreateShader (GL_FRAGMENT_SHADER, "void main() {}\n", src->macros, src->name);
	if (gl_multiview_compile == 1)
		src->twin = GL_CreateProgramFromShaders (shaders, realcount, src->name);
	else
		for (j = 0; j < realcount; j++)
			GL_DeleteShaderFunc (shaders[j]);
	gl_progcache_key = 0;
	if (gl_multiview_compile != 1)
		src->twin = 0;
	src->pending = async && src->twin;
	gl_multiview_pending += src->pending;
	gl_multiview_compile = 0;
	gl_multiview_async = false;
}

/*
====================
GL_MultiviewProgram -- QVR

The multiview twin of `program` (single-pass stereo); `program` itself when it has none (a pass not ported, or a twin
that failed to compile or is still compiling: counted in gl_multiview_missing). The twins are made ahead
(GL_MultiviewPrepare): one made here is a program made since.
====================
*/
static GLuint GL_MultiviewProgram (GLuint program)
{
	int i;
	for (i = 0; i < gl_num_progsources; i++)
	{
		glprogsource_t *src = &gl_progsources[i];
		if (src->program != program)
			continue;
		if (!src->ported) // (a pass drawn there that is not ported: its draws would fill both layers from the first view)
		{
			gl_multiview_missing++;
			src->missing++;
			break;
		}
		if (!src->tried)
			GL_MultiviewMake (src, false);
		if (src->twin && !src->pending)
			return src->twin;
		gl_multiview_missing++;
		src->missing++;
		break;
	}
	return program; // (a compute program, or one of Quake VR's own)
}

/*
====================
GL_MultiviewPrepare -- QVR

Every ported program's twin begun now (single-pass stereo turned on, or on at start: vr/vr_stereo_single.cpp), so none
is compiled mid-game the first time its pass draws. `async` (the driver has GL_KHR_parallel_shader_compile): compiled
by the driver's threads in the background; until GL_MultiviewPending says they are all done, the frames are two-pass.
Returns how many were begun (0: all were already).
====================
*/
int GL_MultiviewPrepare (int async)
{
	int i, made = 0;
	if (!gl_multiview_unprepared)
		return 0;
	gl_multiview_unprepared = false;
	for (i = 0; i < gl_num_progsources; i++)
	{
		glprogsource_t *src = &gl_progsources[i];
		if (src->ported && !src->tried)
		{
			GL_MultiviewMake (src, async != 0);
			made++;
		}
	}
	return made;
}

/*
====================
GL_MultiviewPending -- QVR

How many twins are still compiling in the background (GL_MultiviewPrepare). Those done are checked: a twin that failed
is reported and dropped (its pass then draws per eye in no frame: the multiview pass counts it as missing).
====================
*/
int GL_MultiviewPending (void)
{
	int i;
	if (!gl_multiview_pending)
		return 0;
	gl_multiview_pending = 0;
	for (i = 0; i < gl_num_progsources; i++)
	{
		glprogsource_t *src = &gl_progsources[i];
		GLint done = GL_TRUE, status = GL_TRUE;
		if (!src->pending)
			continue;
		GL_GetProgramivFunc (src->twin, GL_COMPLETION_STATUS_KHR, &done);
		if (!done)
		{
			gl_multiview_pending++;
			continue;
		}
		src->pending = false;
		GL_GetProgramivFunc (src->twin, GL_LINK_STATUS, &status);
		if (status != GL_TRUE)
		{
			char infolog[1024];
			memset (infolog, 0, sizeof (infolog));
			GL_GetProgramInfoLogFunc (src->twin, sizeof (infolog), NULL, infolog);
			Con_Printf ("multiview twin of %s: link:\n%s\n", src->name, infolog);
			src->twin = 0;
		}
		else if (src->twinkey) // QVR: its binary kept, now that it is linked (the program cache)
			GL_ProgramToCache (src->twin, src->twinkey);
		src->twinkey = 0;
	}
	return gl_multiview_pending;
}

/*
====================
GL_MultiviewStats -- QVR

The twins made so far, and the programs the multiview pass used without one (since the last call).
====================
*/
void GL_MultiviewStats (int *twins, int *missing)
{
	int i;
	*twins = 0;
	for (i = 0; i < gl_num_progsources; i++)
	{
		if (gl_progsources[i].twin)
			++*twins;
		if (gl_progsources[i].missing)
			Con_Printf ("  %s: %s, %d uses\n", gl_progsources[i].name, gl_progsources[i].ported ? "its twin failed" : "not ported",
				gl_progsources[i].missing);
		gl_progsources[i].missing = 0;
	}
	*missing = gl_multiview_missing;
	gl_multiview_missing = 0;
}

/*
====================
GL_MultiviewCheck -- QVR

vr_multiview_check (vr/vr_stereo_single.cpp, docs/vr-port/CODE_STYLE.md, "Rendering stays multiview-ready"): every
graphics program's multiview twin, its pass ported or not, compiled and linked into a program thrown away after
(nothing kept, the real twins untouched). All are begun first and read after, so the driver's threads can compile them
side by side. `report` is called for each: its name, ported or not, built or not and the driver's log. Returns how many
graphics programs were made with no room left to keep their sources (they can have no twin).
====================
*/
int GL_MultiviewCheck (void (*report) (const char *name, int ported, int ok, const char *log, void *ctx), void *ctx)
{
	const GLenum types[2] = {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER};
	GLuint programs[countof (gl_progsources)];
	GLuint shaders[countof (gl_progsources)][2];
	int i, j;

	gl_multiview_compile = 1;
	gl_multiview_async = true; // (GL_CreateShader: no status read there)
	for (i = 0; i < gl_num_progsources; i++)
	{
		const glprogsource_t *src = &gl_progsources[i];
		programs[i] = GL_CreateProgramFunc ();
		for (j = 0; j < 2; j++)
		{
			shaders[i][j] = src->sources[j] ? GL_CreateShader (types[j], src->sources[j], src->macros, src->name) : 0;
			if (shaders[i][j])
				GL_AttachShaderFunc (programs[i], shaders[i][j]);
		}
		GL_LinkProgramFunc (programs[i]);
	}
	gl_multiview_compile = 0;
	gl_multiview_async = false;

	for (i = 0; i < gl_num_progsources; i++)
	{
		char log[1024];
		GLint status = GL_FALSE;
		log[0] = 0;
		GL_GetProgramivFunc (programs[i], GL_LINK_STATUS, &status);
		for (j = 0; j < 2 && status != GL_TRUE && !log[0]; j++) // the first failing shader's log, else the link's
		{
			GLint compiled = GL_TRUE;
			if (!shaders[i][j])
				continue;
			GL_GetShaderivFunc (shaders[i][j], GL_COMPILE_STATUS, &compiled);
			if (compiled != GL_TRUE)
				GL_GetShaderInfoLogFunc (shaders[i][j], sizeof (log), NULL, log);
		}
		if (status != GL_TRUE && !log[0])
			GL_GetProgramInfoLogFunc (programs[i], sizeof (log), NULL, log);
		report (gl_progsources[i].name, gl_progsources[i].ported, status == GL_TRUE, log, ctx);
		for (j = 0; j < 2; j++)
			if (shaders[i][j])
				GL_DeleteShaderFunc (shaders[i][j]);
		GL_DeleteProgramFunc (programs[i]);
	}
	return gl_progsources_dropped;
}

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

	// QVR: a program made in play is a hitch (a lazily made variant: GL_WorldDecalRetroProgram's translucent ones)
	if (cls.state == ca_connected && cls.signon == SIGNONS)
	{
		char macros[256];
		va_start (argptr, name);
		q_vsnprintf (macros, sizeof (macros), name, argptr);
		va_end (argptr);
		Con_DPrintf ("GL program made in play: %s, %.0f ms\n", macros, (Sys_DoubleTime () - start) * 1000.0);
	}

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
/*
=============
GL_DeferredCheck -- QVR

The deferred programs' statuses (gl_shaders_deferred), in the order they were made: each one's shaders' compile, then
its link; the first failure reported as GL_CreateShader and GL_CreateProgramFromShaders would have.
=============
*/
static void GL_DeferredCheck (void)
{
	int i;
	for (i = 0; i < gl_num_deferred; i++)
		GL_DeferredCheckOne (&gl_deferred[i]);
	gl_num_deferred = 0;
}

static void GL_CreateShadersAll (void);

static const char *gl_shaders_why = "start-up"; // QVR: why the next GL_CreateShaders runs (VR_GLShadersBegin: the start-up's sets counted)

static void GL_CreateShadersBegin (void)
{
	VR_GLShadersBegin (gl_shaders_why); // QVR: a set's begin and end in gl_startup.log (a start stopped mid-compile is no failed start)
	gl_shaders_why = "start-up";
	gl_progcache_on = VR_ProgCacheOn () != 0; // QVR: the program cache (vr_program_cache; vr/vr_diskcache.cpp)
	if (gl_progcache_on)
		VR_ProgCacheBegin (gl_vendor, gl_renderer, gl_version);
}

static void GL_CreateShadersEnd (void)
{
	if (gl_progcache_on)
		VR_ProgCacheEnd (); // (the pack written when a program was made)
	VR_GLShadersEnd (gl_world_lite, gl_num_programs); // QVR
}

void GL_CreateShaders (void)
{
	GL_CreateShadersBegin ();
	gl_shaders_deferred = gl_parallel_compile_able; // QVR: the driver's threads (GL_DeferredCheck at the end)
	GL_CreateShadersAll ();
	GL_DeferredCheck ();
	gl_shaders_deferred = false;
	GL_CreateShadersEnd ();
}

/*
=============
GL_ShadersAsyncOn -- QVR

Whether the start-up's set, and the settings' remakes (GL_WorldLiteCheck), are queued (GL_CreateShadersAsync) instead
of made in one call: under the OpenGL ES profile (the Quest; -glescompat), unless "-shadersasync 0"; "-shadersasync"
(1) on the PC's own GLSL too; else the environment's QVR_SHADERS_ASYNC (0 or 1) when set.
=============
*/
qboolean GL_ShadersAsyncOn (void)
{
	int i = COM_CheckParm ("-shadersasync");
	const char *env = getenv ("QVR_SHADERS_ASYNC"); // (tests: gles_render_test's PC run as its ES one)
	if (i)
		return i + 1 < com_argc && com_argv[i + 1][0] != '-' ? atoi (com_argv[i + 1]) != 0 : true;
	if (env && *env)
		return atoi (env) != 0;
	return VR_GLESForm (VR_GLES_FORM_GLSL) != 0;
}

/*
=============
GL_CreateShadersAsync -- QVR

The set queued (above: GL_ShadersPump makes it, frame by frame); with `vrprograms`, Quake VR's own passes' programs too
(VR_PrecompileProgramsBegin: the driver's threads compile them meanwhile, polled at each pump).
=============
*/
void GL_CreateShadersAsync (qboolean vrprograms)
{
	GL_CreateShadersBegin ();
	gl_num_queue = gl_queue_submitted = gl_queue_done = gl_queue_compiling = 0;
	gl_shaders_queueing = true;
	GL_CreateShadersAll ();
	gl_shaders_queueing = false;
	gl_queue_active = true;
	gl_queue_t0 = gl_queue_last = gl_queue_flushed = Sys_DoubleTime ();
	gl_queue_maxwork = gl_queue_maxgap = gl_queue_maxsubmit = gl_queue_maxcheck = 0.0;
	gl_queue_frames = 0;
	gl_vr_programs_pending = vrprograms && VR_PrecompileProgramsBegin ();
}

qboolean GL_ShadersPending (void)
{
	return gl_queue_active;
}

/*
=============
GL_ShadersProgress -- QVR

The pending set's programs done and in all (Quake VR's own counted as one batch), and the last one done's name.
=============
*/
void GL_ShadersProgress (int *done, int *total, const char **last)
{
	int i;
	*done = gl_queue_done;
	*total = gl_num_queue;
	*last = "";
	for (i = gl_num_queue - 1; i >= 0; i--)
		if (gl_queue[i].state == 2)
		{
			*last = gl_queue[i].d.name;
			break;
		}
}

/*
=============
GL_ShadersCompiling -- QVR

How many of the pending set's programs handed to the driver so far were not in the program cache (compiled from their
sources): a first start's (or a changed set's) long wait, which starts the VR session early for the loading panel
(vr/vr_shaderload.cpp). 0 while every program so far came from the cache.
=============
*/
int GL_ShadersCompiling (void)
{
	int i, n = 0;
	for (i = 0; i < gl_num_queue; i++)
		n += gl_queue[i].state >= 1 && !gl_queue[i].cached;
	return n;
}

static void GL_ShadersFinish (void)
{
	const double ms = (Sys_DoubleTime () - gl_queue_t0) * 1000.0;
	double t0, endms;
	int i, j, cached = 0, bytes = 0, slow[4] = {-1, -1, -1, -1};
	char slowest[400];
	gl_queue_active = false;
	for (i = 0; i < gl_num_queue; i++)
	{
		const glqueued_t *q = &gl_queue[i];
		cached += q->cached;
		bytes += q->cached ? 0 : q->bytes;
		for (j = 0; j < (int) countof (slow); j++)
			if (slow[j] < 0 || q->ms > gl_queue[slow[j]].ms)
			{
				memmove (&slow[j + 1], &slow[j], sizeof (slow[0]) * (countof (slow) - 1 - j));
				slow[j] = i;
				break;
			}
	}
	slowest[0] = 0;
	for (j = 0; j < (int) countof (slow) && slow[j] >= 0; j++)
		q_strlcat (slowest, va ("%s%s %.0f ms", j ? ", " : "", gl_queue[slow[j]].d.name, gl_queue[slow[j]].ms), sizeof (slowest));
	t0 = Sys_DoubleTime ();
	GL_CreateShadersEnd ();
	endms = (Sys_DoubleTime () - t0) * 1000.0;
	VR_StepNote ("GL shaders queued: %d programs (%d from the program cache, %d compiled: %d KB of sources) in %.0f ms over %d frames, %s; "
		"the longest frame's work %.1f ms (a submit %.1f ms, a check %.1f ms; the end %.1f ms), longest between frames %.1f ms; slowest: %s",
		gl_num_queue, cached, gl_num_queue - cached, bytes / 1024, ms, gl_queue_frames, gl_parallel_compile_able ? "the driver's threads" : "one at a time",
		gl_queue_maxwork, gl_queue_maxsubmit, gl_queue_maxcheck, endms, gl_queue_maxgap, slowest);
	Con_SafePrintf ("GL shaders queued: %d programs (%d cached, %d compiled, %d KB) in %.0f ms over %d frames (%s); longest frame work %.1f ms "
		"(submit %.1f, check %.1f, end %.1f), gap %.1f ms\n", gl_num_queue, cached, gl_num_queue - cached, bytes / 1024, ms, gl_queue_frames,
		gl_parallel_compile_able ? "parallel" : "one at a time", gl_queue_maxwork, gl_queue_maxsubmit, gl_queue_maxcheck, endms, gl_queue_maxgap);
	gl_queue_maxwork = q_max (gl_queue_maxwork, endms); // (this frame's: GL_ShadersPump adds the rest after)
	Con_DPrintf ("GL shaders queued: slowest %s\n", slowest);
	VR_ShadersLoaded (gl_num_queue, gl_queue_frames, ms, gl_queue_maxwork, gl_queue_maxgap);
}

/*
=============
GL_ShadersPump -- QVR

Once a frame while the queued set is pending: the programs the driver finished checked (statuses, the program cache),
more handed to it for up to `budget` seconds (one at least); the set finished when all are done (and Quake VR's own:
VR_PrecompileProgramsPoll). Returns whether it is still pending.
=============
*/
qboolean GL_ShadersPump (double budget)
{
	const double t0 = Sys_DoubleTime ();
	int i, submitted = 0;
	if (!gl_queue_active)
		return false;
	if (gl_queue_frames++) // (not the first: the rest of the start-up, Host_Init, before it)
		gl_queue_maxgap = q_max (gl_queue_maxgap, (t0 - gl_queue_last) * 1000.0);
	for (i = 0; i < gl_queue_submitted && gl_queue_compiling > 0; i++)
	{
		glqueued_t *q = &gl_queue[i];
		GLint done = GL_FALSE;
		if (q->state != 1)
			continue;
		GL_GetProgramivFunc (q->d.program, GL_COMPLETION_STATUS_KHR, &done);
		if (done)
		{
			const double c0 = Sys_DoubleTime ();
			GL_DeferredCheckOne (&q->d);
			gl_queue_maxcheck = q_max (gl_queue_maxcheck, (Sys_DoubleTime () - c0) * 1000.0);
			gl_queue_compiling--;
			GL_QueuedDone (q);
		}
	}
	while (gl_queue_submitted < gl_num_queue && gl_queue_compiling < 64 && (!submitted || Sys_DoubleTime () - t0 < budget))
	{
		const double s0 = Sys_DoubleTime ();
		GL_QueuedSubmit (&gl_queue[gl_queue_submitted++]);
		gl_queue_maxsubmit = q_max (gl_queue_maxsubmit, (Sys_DoubleTime () - s0) * 1000.0);
		submitted++;
	}
	if (gl_progcache_on && t0 - gl_queue_flushed > 10.0) // the binaries made so far kept (a start stopped mid-set keeps them)
	{
		gl_queue_flushed = t0;
		VR_ProgCacheFlush ();
	}
	if (gl_vr_programs_pending)
		gl_vr_programs_pending = VR_PrecompileProgramsPoll () != 0;
	if (gl_queue_done == gl_num_queue && !gl_vr_programs_pending)
		GL_ShadersFinish ();
	gl_queue_last = Sys_DoubleTime ();
	gl_queue_maxwork = q_max (gl_queue_maxwork, (gl_queue_last - t0) * 1000.0);
	return gl_queue_active;
}

/*
=============
GL_WorldLiteDefines -- QVR

The world programs' extra defines for their lite form under the ES profile (gl_world_lite: VR_GLESWorldLite's bits).
=============
*/
static const char *const gl_world_lite_names[8] = // QVR: VR_GLESWorldLite's bits, in order (vr_api.h)
{
	"; QVR_LITE_NOPARALLAX 1", "; QVR_LITE_NOCARVE 1", "; QVR_LITE_NOBUMP 1", "; QVR_LITE_NOAO 1",
	"; QVR_LITE_NOCAUSTICS 1", "; QVR_LITE_NORETROLIGHT 1", "; QVR_LITE_NORETRO 1", "; QVR_LITE_NODETAIL 1",
};
static char gl_world_lite_defines[512]; // the defines of gl_world_lite's bits (GL_WorldLiteDefines)

/*
=============
GL_LightsLiteDefines -- QVR

The lights' loops' lite form (C4l; QUEST_OPTIMISATIONS.md 6s: VR_GLESWorldLite's bits 19-23, vr_gl_lights_lite) appended to
`out`: no map lights' shadows (the world's only: the models' loop skips those lights), no DarkPlaces falloff, the shadow
filter's kernel as a constant, no portal lights (the world's only), one filter's code for spot and point lights.
=============
*/
static void GL_LightsLiteDefines (char *out, size_t size, qboolean world)
{
	if (world && (gl_world_lite & (1 << 19)))
		q_strlcat (out, "; QVR_LITE_NOMAPSHADOW 1", size);
	if (gl_world_lite & (1 << 20))
		q_strlcat (out, "; QVR_LITE_NODLFALLOFF 1", size);
	if (gl_world_lite & (1 << 21))
		q_strlcat (out, va ("; QVR_LITE_SHADOWFILT %d", (gl_world_lite >> 22) & 3), size);
	if (world && (gl_world_lite & (1 << 24)))
		q_strlcat (out, "; QVR_LITE_NOPORTALLIGHT 1", size);
	if (gl_world_lite & (1 << 25))
		q_strlcat (out, "; QVR_LITE_ONEFILTER 1", size);
	if (gl_world_lite & (1 << 26)) // C4p: plain lights alone (vr_gl_lights_plain); C4q: the models' loop too
		q_strlcat (out, "; QVR_LITE_PLAINLIGHT 1", size);
	if (world && (gl_world_lite & (1 << 27))) // C4v: the rig's small lights not on the world (vr_rig_lights_world 0)
		q_strlcat (out, "; QVR_LITE_RIGNOWORLD 1", size);
}

static const char *GL_WorldLiteDefines (void)
{
	int i;
	gl_world_lite_defines[0] = 0;
	for (i = 0; i < (int)countof (gl_world_lite_names); i++)
		if (gl_world_lite & (1 << i))
			q_strlcat (gl_world_lite_defines, gl_world_lite_names[i], sizeof (gl_world_lite_defines));
	GL_LightsLiteDefines (gl_world_lite_defines, sizeof (gl_world_lite_defines), true);
	return gl_world_lite_defines;
}

static char gl_alias_lite_defines[320]; // the models' share of them (GL_AliasLiteDefines)

/*
=============
GL_AliasLiteDefines -- QVR

The models' programs' lite form (C4j; QUEST_OPTIMISATIONS.md 6q): of the world's switches, the two whose code the models' shader
has and whose settings turn it off for every model: parallax mapping (bit 1: vr_parallax or vr_normalmaps 0, as
VR_ParallaxDepth gives every model 0) and retro lighting (bit 32: vr_retrolight 0, its frame data all 0); bit 256:
vr_gl_alias_lite on. C4x (QUEST_OPTIMISATIONS.md 6zd): bit 8, the dynamic occlusion (vr_ao_dynamic and vr_ao_brush 0: no
occluder, vr_ao.cpp build), out of the models' programs too (QVR_ALITE_NOAO), as out of the world's: the same picture
(DynamicAO gives 1 without occluders); its gain on the Quest 3 under the launch-to-launch noise (~0.1 ms).
=============
*/
static const char *GL_AliasLiteDefines (void)
{
	gl_alias_lite_defines[0] = 0;
	if (!(gl_world_lite & 256)) // vr_gl_alias_lite 0
		return gl_alias_lite_defines;
	if (gl_world_lite & 1)
		q_strlcat (gl_alias_lite_defines, gl_world_lite_names[0], sizeof (gl_alias_lite_defines));
	if (gl_world_lite & 8)
		q_strlcat (gl_alias_lite_defines, "; QVR_ALITE_NOAO 1", sizeof (gl_alias_lite_defines));
	if (gl_world_lite & 32)
		q_strlcat (gl_alias_lite_defines, gl_world_lite_names[5], sizeof (gl_alias_lite_defines));
	GL_LightsLiteDefines (gl_alias_lite_defines, sizeof (gl_alias_lite_defines), false);
	return gl_alias_lite_defines;
}

static const char *const gl_alias_plain_names[10] = // QVR: VR_AliasPlainNeeds' bits, in order (vr_api_render.h); the last two probes only
{
	"; QVR_APLAIN_NOSKIN 1", "; QVR_APLAIN_NOGLOW 1", "; QVR_APLAIN_NOWOUNDS 1", "; QVR_APLAIN_NODENTS 1", "; QVR_APLAIN_NOSTUMP 1",
	"; QVR_APLAIN_NOBUMP 1", "; QVR_APLAIN_NOMORPH 1", "; QVR_APLAIN_NORIM 1", "; QVR_APLAIN_NOAO 1", "; QVR_APLAIN_NODLIGHTS 1",
};
static char gl_alias_plain_defines[320]; // GL_AliasPlainDefines

/*
=============
GL_AliasPlainDefines -- QVR

The models' plain form (glprogs.alias_plain, C4k; QUEST_OPTIMISATIONS.md 6r): the features it compiles out (gl_world_lite's bits
from 9 up: VR_GLESWorldLite, vr_gl_alias_plain_mask), but those of `keep` (the gore form's: VR_ALIAS_GORE_NEEDS).
=============
*/
static const char *GL_AliasPlainDefinesV (int keep, int variant)
{
	int i, mask = (gl_world_lite >> 9) & ~keep;
	gl_alias_plain_defines[0] = 0;
	for (i = 0; i < (int)countof (gl_alias_plain_names); i++)
		if (mask & (1 << i))
			q_strlcat (gl_alias_plain_defines, gl_alias_plain_names[i], sizeof (gl_alias_plain_defines));
	if (gl_world_lite & (1 << 28)) // C4y: lit at their vertices (vr_gl_alias_vlight; vr_glsl_alias.h QVR_ALIAS_VS_VLIGHT)
		q_strlcat (gl_alias_plain_defines, "; QVR_APLAIN_VLIGHT 1", sizeof (gl_alias_plain_defines));
	if (variant & ALIASVAR_NOFB) // qtune: no fullbright texture read (gl_shaders.h)
		q_strlcat (gl_alias_plain_defines, "; QVR_APLAIN_NOFB 1", sizeof (gl_alias_plain_defines));
	if ((variant & ALIASVAR_FLAT) && !(mask & 512)) // qtune: the dynamic lights' loop compiled out (vr_glsl_alias.h), not only skipped
		q_strlcat (gl_alias_plain_defines, gl_alias_plain_names[9], sizeof (gl_alias_plain_defines));
	return gl_alias_plain_defines;
}

static const char *GL_AliasPlainDefines (int keep)
{
	return GL_AliasPlainDefinesV (keep, 0);
}

/*
=============
GL_AliasLeanDefines -- QVR (questspikes3)

The world's models' lean form (glprogs.alias_lean, vr_gl_alias_lean): every plain-form feature compiled out whatever
vr_gl_alias_plain_mask says, but the glows and the wounds (the coarse masks' one fetch); no sheen; the elite marker
kept (vr_glsl_alias.h QVR_ALIAS_LEAN). Its own light per pixel (the ambient cube; no bumps, no dynamic occlusion);
ALIASVAR_LEANVLIGHT (vr_models_lean 2, a probe): worked out at the vertices (QVR_APLAIN_VLIGHT).
=============
*/
static const char *GL_AliasLeanDefines (int variant)
{
	const int outs = 1 | 8 | 16 | 32 | 64 | 128 | 256; // skin, dents, stumps, bumps, morphs, rim/reflections, dynamic occlusion
	int i;
	gl_alias_plain_defines[0] = 0;
	for (i = 0; i < (int)countof (gl_alias_plain_names) - 1; i++)
		if ((outs & (1 << i)) && i != 7) // (the rim's: QVR_ALIAS_LEAN keeps the elite marker in its place)
			q_strlcat (gl_alias_plain_defines, gl_alias_plain_names[i], sizeof (gl_alias_plain_defines));
	q_strlcat (gl_alias_plain_defines, "; QVR_ALIAS_LEAN 1", sizeof (gl_alias_plain_defines));
	if (variant & ALIASVAR_LEANVLIGHT)
		q_strlcat (gl_alias_plain_defines, "; QVR_APLAIN_VLIGHT 1", sizeof (gl_alias_plain_defines));
	if (variant & ALIASVAR_NOFB)
		q_strlcat (gl_alias_plain_defines, "; QVR_APLAIN_NOFB 1", sizeof (gl_alias_plain_defines));
	if (variant & ALIASVAR_FLAT) // the lights added flat on the CPU: neither the pixels' nor the vertices' loop
		q_strlcat (gl_alias_plain_defines, gl_alias_plain_names[9], sizeof (gl_alias_plain_defines));
	return gl_alias_plain_defines;
}

/*
=============
GL_AliasFormVariants -- QVR (qtune)

The plain, gore and skin forms' variants made (ALIASVAR_*): bit 29 of the lite bits no fullbright read
(vr_gl_alias_nofb), bit 30 no dynamic lights' loop (vr_gl_alias_flat with the models' lights added flat: VR_GLESWorldLite).
=============
*/
int GL_AliasFormVariants (void)
{
	return ((gl_world_lite >> 29) & 1 ? ALIASVAR_NOFB : 0) | ((gl_world_lite >> 30) & 1 ? ALIASVAR_FLAT : 0);
}

/*
=============
GL_WorldLiteCheck -- QVR

Once a frame, before anything draws: the shaders made again when the world programs' lite form no longer fits the
settings (a feature it compiled out turned on, or one turned off: QUEST_OPTIMISATIONS.md 6n). The program cache gives back the
ones made before. Never on the PC's own GLSL (VR_GLESWorldLite 0 there).
=============
*/
void GL_WorldLiteCheck (void)
{
	int lite;
	qboolean defines;
	if (!host_initialized || host_framecount == 0 || cbuf_executing || !gl_num_programs) // the start-up's (first frame's) or a config's commands not all run: their settings all in first (a print mid-exec draws: one remake after them, not one a print)
		return;
	lite = VR_GLESWorldLite ();
	defines = VR_GLESDefineChanged (); // QVR: vr_gles_define's probes (C4m)
	if (lite == gl_world_lite && !defines)
		return;
	Con_DPrintf ("world programs' lite form %d -> %d%s: shaders made again\n", gl_world_lite, lite, defines ? ", vr_gles_define changed" : "");
	gl_shaders_why = defines ? "vr_gles_define changed" : "the settings changed the lite form";
	GL_DeleteShaders ();
	if (GL_ShadersAsyncOn ()) // QVR: queued: the loading panel's frames until done (SCR_UpdateScreen draws nothing meanwhile)
		GL_CreateShadersAsync (false);
	else
		GL_CreateShaders ();
}

// QVR: the unlit world's programs and the cull's split by surface are made (the ES profile's; the PC's with
// vr_gl_pc_forms 4: the set's lite form has VR_GL_PCFORM_UNLIT_BIT). r_world.c's clear goes by it too.
qboolean GL_WorldUnlitForms (void)
{
	return VR_GLESForm (VR_GLES_FORM_GLSL) || (gl_world_lite & VR_GL_PCFORM_UNLIT_BIT) != 0;
}

static void GL_CreateShadersAll (void)
{
	int palettize, dither, mode, alphatest, warp, oit, form;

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
				if (GL_ShadersLazyStart (oit, dither, 0))
					GL_WorldProgram (oit, dither, mode);
	for (dither = 0; dither < 3; dither++) // QVR: the world without the lights' loop, for views no light reaches its surfaces in (C4t, QUEST_OPTIMISATIONS.md 6z: Adreno pays ~4 ms for the loop compiled in)
		for (mode = 0; mode < 2; mode++)
			glprogs.world_unlit[dither][mode] = GL_WorldUnlitForms ()
				? GL_CreateProgram (world_vertex_shader, world_fragment_shader, "world|OIT 0; DITHER %d; MODE %d; QVR_NOLIGHTS 1%s%s", dither, mode,
					mode == WORLDSHADER_SOLID ? "; NO_DECAL_RETRO 1" : "", GL_WorldLiteDefines ())
				: 0;
	for (dither = 0; dither < 3; dither++) // QVR: the opaque world writing its parallax hits' depth (vr_parallax_depth_write)
		glprogs.world_pdo[dither] = GL_CreateProgram (world_vertex_shader, world_fragment_shader, "world pdo|OIT 0; DITHER %d; MODE %d; PDO 1; NO_DECAL_RETRO 1", dither, WORLDSHADER_SOLID);

	for (dither = 0; dither < 2; dither++)
	{
		for (oit = 0; oit < 2; oit++)
		{
			if (GL_ShadersLazyStart (oit, dither, 0))
			{
				GL_WaterProgram (oit, dither);
				GL_ParticlesProgram (oit, dither);
			}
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

	int poseverttype;
	for (oit = 0; oit < 2; oit++)
		for (mode = 0; mode < 3; mode++)
			for (alphatest = 0; alphatest < 2; alphatest++)
				for (poseverttype = 0; poseverttype < 3; poseverttype++)
					if (GL_ShadersLazyStart (oit, 0, mode))
						GL_AliasProgram (oit, mode, alphatest, poseverttype);
	for (form = 0; form < ALIASFORM_COUNT; form++) // QVR: the opaque models' forms (GL_AliasFormProgram; the ES profile's)
		for (mode = 0; mode < 3; mode++)
			for (poseverttype = 0; poseverttype < 3; poseverttype++)
				if (GL_AliasFormAvailable (form) && GL_ShadersLazyStart (0, 0, mode) && (VR_GLESForm (VR_GLES_FORM_GLSL) || (form != ALIASFORM_OPAQUE && form != ALIASFORM_BODY))) // (the PC's: plain, gore, skin; the others when asked for)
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

	glprogs.debug3d = GL_CreateProgram (debug3d_vertex_shader, debug3d_fragment_shader, "debug3d");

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
	gl_num_progsources = 0; // QVR: (the twins were among gl_programs)
	gl_progsources_dropped = 0; // QVR
	gl_multiview_pending = 0; // QVR
	gl_arrays_merge_tried = false; // QVR
	gl_num_queue = gl_queue_submitted = gl_queue_done = gl_queue_compiling = 0; // QVR: a queued set's (its programs among gl_programs)
	gl_queue_active = false; // QVR

	GL_UseProgramFunc (0);
	gl_current_program = 0;

	memset (&glprogs, 0, sizeof(glprogs));
}

/*
=============
GL_ReloadShaders_f

QVR: tests: "vr_shader_reload [n]" compiles the engine's shaders again (gl_shaders.h, vr_glsl.h, vr_retro.h...), with
QVR_SHADER_AB n (0 by default): a change under "#if QVR_SHADER_AB" compared with the code before it in one run, on
the same frame (e.g. paused), for image diffs and timings.
=============
*/
void GL_ReloadShaders_f (void)
{
	gl_shader_ab = Cmd_Argc () > 1 ? atoi (Cmd_Argv (1)) : 0;
	gl_shaders_why = "vr_shader_reload";
	GL_DeleteShaders ();
	GL_CreateShaders ();
	Con_Printf ("shaders compiled again (QVR_SHADER_AB %d)\n", gl_shader_ab);
}

/*
=============
GL_ReloadShadersQueued_f

QVR: "vr_shader_reload_queued" (Debug > Startup): the set made again as a start under OpenGL ES makes it (queued, the
loading panel until done: QUEST_OPTIMISATIONS.md 6zi), on any profile; its timings in the "GL shaders queued" line.
=============
*/
void GL_ReloadShadersQueued_f (void)
{
	if (gl_queue_active)
		return;
	gl_shaders_why = "vr_shader_reload_queued";
	GL_DeleteShaders ();
	GL_CreateShadersAsync (false);
}

/*
=============
VR_InTileFragmentGLSL -- QVR

The in-tile pass's fragment shader (vr/vr_tonemap.cpp drawInTile): over an eye drawn straight into its swapchain
image, the post-process's steps after the tone curve (bullet time's look, the comfort vignette, the grade, the dither),
each pixel read where the scene left it (GL_EXT_shader_framebuffer_fetch: in the tile, on a tiler). The post-process's
own uniforms and snippets (vr/vr_glsl.h), so both look the same.
=============
*/
const char *VR_InTileFragmentGLSL (void)
{
	return
		"#version 430\n"
		"#extension GL_EXT_shader_framebuffer_fetch : require\n"
		NOISE_FUNCTIONS
		QVR_POSTPROCESS_UNIFORMS
		"layout(location=0) inout vec4 out_fragcolor; // (the pixel as the scene left it)\n"
		"\n"
		"void main()\n"
		"{\n"
		"	vec2 pp_size = PostView.xy;\n"
		QVR_POSTPROCESS_GRADE_DITHER
		"	out_fragcolor.a = 1.0;\n"
		"}\n";
}
