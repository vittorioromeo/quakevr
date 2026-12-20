// QVR: the world's array twins and the multiview twins (single-pass stereo).
// Moved as it was out of gl_shaders.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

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
		strncmp (src->name, "world boughs|", 13) && strncmp (src->name, "world decal retro|", 18) && strncmp (src->name, "world pdo decal retro|", 22))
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
			// (a vertex-only program under ES: the empty fragment shader its real twin gets, GL_MultiviewMake; without
			// it the twin never links on the Quest and the check failed every depth-only pass: questprof)
			if (j == 1 && !shaders[i][j] && shaders[i][0] && GL_VertexOnlyEmptyFrag ())
				shaders[i][j] = GL_CreateShader (GL_FRAGMENT_SHADER, "void main() {}\n", src->macros, src->name);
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

