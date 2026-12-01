// QVR: the shader sets made over the loading panel's frames and their lite forms (QUEST_OPTIMISATIONS.md).
// Moved as it was out of gl_shaders.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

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

