// Quake/r_openpass.c -- the passes that are open now, innermost last (r_passes.h). gfx::, the 2D batch and other helpers don't
// know who opened the pass they draw into: they ask R_OpenPass. A stream has one open pass at most, so passes nest when their
// streams differ (a shadow atlas asked for in BEFORE while a view of VIEWS is drawn), and at most one a stream is open.
#include "q_defs.h"
#include "console.h"
#include "r_passes.h"
#include "vr/vr_profile.h"

typedef struct
{
	qvk_cmd		   *cmd;
	const r_view_t *view; // whose pass it is; NULL: no view's (a canvas, an atlas)
	const char	   *name;
	qvk_stream		stream;
} openpass_t;

static openpass_t openpasses[QVK_STREAMS];
static int		  numopenpasses;

// NULL (and a line that says why): the stream has a pass open already, or the core refused it. Nothing is open then, so what the
// caller would draw goes nowhere: R_EndPass (NULL) is allowed and does nothing.
qvk_cmd *R_BeginPass (qvk_stream s, const qvk_pass *chain, int count, const r_view_t *v)
{
	openpass_t *open;
	int			i;

	for (i = 0; i < numopenpasses; i++)
	{
		if (openpasses[i].stream == s)
		{
			Con_Warning ("R_BeginPass: \"%s\" begins while \"%s\" is open in the same stream\n", chain[0].name, openpasses[i].name);
			return NULL;
		}
	}
	open = &openpasses[numopenpasses];
	open->cmd = qvk_pass_begin (s, chain, count);
	if (!open->cmd)
		return NULL;
	open->view = v;
	open->name = chain[0].name;
	open->stream = s;
	numopenpasses++;
	R_PassSeen (s, chain, count);
	VR_ProfilePassBegin (open->cmd, open->name, s, !v || (v->kind != R_VIEW_EYE && v->kind != R_VIEW_PORTAL) ? 0 : v->eyes == 2 ? 3 : 1 << (v->eye & 1));
	if (vr_glpass_trace)
		VR_GPUPassNote (open->cmd, open->name, s);
	return open->cmd;
}

// The pass begun last ends first. Another one is ended too (the core needs its end), but whoever drew since drew into the wrong
// pass: said.
void R_EndPass (qvk_cmd *c)
{
	int i;

	if (!c)
		return;
	for (i = numopenpasses - 1; i >= 0 && openpasses[i].cmd != c; i--)
		;
	if (i < 0)
	{
		Con_Warning ("R_EndPass: this pass isn't open\n");
		return;
	}
	if (i != numopenpasses - 1)
		Con_Warning ("R_EndPass: \"%s\" ends before \"%s\", which began inside it\n", openpasses[i].name, openpasses[numopenpasses - 1].name);
	if (vr_glpass_trace)
		VR_GPUPassNoteEnd (c);
	VR_ProfilePassEnd (c); // (before: what it timed inside ends inside)
	qvk_pass_end (c);
	for (numopenpasses--; i < numopenpasses; i++)
		openpasses[i] = openpasses[i + 1];
}

// An error's longjmp skips every R_EndPass on its way: without this the streams would stay taken till the program ends.
void R_AbortPasses (void)
{
	numopenpasses = 0;
	VR_ProfilePassesAbort ();
	qvk_passes_abort ();
}

qvk_cmd *R_OpenPass (const r_view_t **v)
{
	const openpass_t *open = numopenpasses ? &openpasses[numopenpasses - 1] : NULL;
	if (v)
		*v = open ? open->view : NULL;
	return open ? open->cmd : NULL;
}
