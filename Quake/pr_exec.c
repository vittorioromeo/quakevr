/*
Copyright (C) 1996-2001 Id Software, Inc.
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

// QVR BEGIN: includes (the quakedef.h split: this file's own)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <string.h>
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "progs_private.h"
#include "console.h"
#include "vr/vr_profile.h"
#include "host.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_proto.h"
// QVR END

// QVR (vmremove, 2026-11-29): no QuakeC interpreter. The game code is C++ (Quake/game, docs/vr-port/QC_TO_CPP.md),
// run through its function table (vr/vr_qccpp.cpp); this file keeps the VM's frames the C++ still uses (the stack
// for errors and the profilers, an untyped function's saved locals), the builtin call and the error path.
// QVR: was pr_opnames (the interpreter's trace)

static const char *const pr_extnames[QCEXT_COUNT] =
{
	"STD_QC",

	#define QCEXTENSION(name) #name,
	QCEXTENSIONS_ALL
	#undef QCEXTENSION
};

/*
=================
PR_FindExtensionByName
=================
*/
int PR_FindExtensionByName (const char *name)
{
	int i;
	for (i = 1; i < QCEXT_COUNT; i++)
		if (!strcmp (name, pr_extnames[i]))
			return i;
	return 0;
}

// QVR: was PR_GlobalString's declarations and PR_PrintStatement (the interpreter's trace)

/*
============
PR_StackTrace
============
*/
static void PR_StackTrace (void)
{
	int		i;
	dfunction_t	*f;

	if (qcvm->depth == 0)
	{
		Con_Printf("<NO STACK>\n");
		return;
	}

	qcvm->stack[qcvm->depth].f = qcvm->xfunction;
	for (i = qcvm->depth; i >= 0; i--)
	{
		f = qcvm->stack[i].f;
		if (!f)
		{
			Con_Printf("<NO FUNCTION>\n");
		}
		else
		{
			Con_Printf("%12s : %s\n", PR_GetString(f->s_file), PR_GetString(f->s_name));
		}
	}
}


// QVR: no `profile` command, vr_qcprofile or profile_qc since qcprofile (2026-12-01): the game code is C++, profiled
// with Tracy (its zones: the engine's entry into each game function, the costly game functions) and vr_profile.

/*
============
PR_RunError

Aborts the currently executing function
============
*/
void PR_RunError (const char *error, ...)
{
	va_list	argptr;
	char	string[1024];

	va_start (argptr, error);
	q_vsnprintf (string, sizeof(string), error, argptr);
	va_end (argptr);

	// QVR: was PR_PrintStatement (no statements to print)
	PR_StackTrace();

	Con_Printf("%s\n", string);

	qcvm->depth = 0;	// dump the stack so host_error can shutdown functions

	Host_Error("Program error");
}

/*
====================
PR_EnterFunction

QVR: the slow path of the game code's entry (QCCpp_EnterFn: a stack at its end)
====================
*/
static int PR_EnterFunction (dfunction_t *f)
{
	int	i, j, c, o;

	qcvm->stack[qcvm->depth].s = qcvm->xstatement;
	qcvm->stack[qcvm->depth].f = qcvm->xfunction;
	qcvm->depth++;
	if (qcvm->depth >= MAX_STACK_DEPTH)
		PR_RunError("stack overflow");

	// save off any locals that the new function steps on
	c = f->locals;
	if (qcvm->localstack_used + c > LOCALSTACK_SIZE)
		PR_RunError("PR_ExecuteProgram: locals stack overflow");

	for (i = 0; i < c ; i++)
		qcvm->localstack[qcvm->localstack_used + i] = ((int *)qcvm->globals)[f->parm_start + i];
	qcvm->localstack_used += c;

	// copy parameters
	o = f->parm_start;
	for (i = 0; i < f->numparms; i++)
	{
		for (j = 0; j < f->parm_size[i]; j++)
		{
			((int *)qcvm->globals)[o] = ((int *)qcvm->globals)[OFS_PARM0 + i*3 + j];
			o++;
		}
	}

	qcvm->xfunction = f;
	return 0; // QVR: was f->first_statement - 1 (no statements: the C++ runs the function)
}

/*
====================
PR_LeaveFunction
====================
*/
static int PR_LeaveFunction (void)
{
	int	i, c;

	if (qcvm->depth <= 0)
		Host_Error("prog stack underflow");

	// Restore locals from the stack
	c = qcvm->xfunction->locals;
	qcvm->localstack_used -= c;
	if (qcvm->localstack_used < 0)
		PR_RunError("PR_ExecuteProgram: locals stack underflow");

	for (i = 0; i < c; i++)
		((int *)qcvm->globals)[qcvm->xfunction->parm_start + i] = qcvm->localstack[qcvm->localstack_used + i];

	// up stack
	qcvm->depth--;
	qcvm->xfunction = qcvm->stack[qcvm->depth].f;
	return qcvm->stack[qcvm->depth].s;
}

/*
====================
PR_CheckBuiltinExtension
====================
*/
static void PR_CheckBuiltinExtension (dfunction_t *func)
{
	uint32_t builtin = -func->first_statement;
	uint32_t extnum = qcvm_priv->builtin_ext[builtin]; // QVR: progs_private.h
	uint32_t checked, advertised;

	if (!extnum)
		return;

	checked = GetBit (qcvm_priv->checked_ext, extnum); // QVR: progs_private.h
	advertised = GetBit (qcvm_priv->advertised_ext, extnum);
	if (checked && advertised)
		return;

	if (GetBit (qcvm_priv->warned_builtin[checked], builtin)) // QVR: progs_private.h
		return;
	SetBit (qcvm_priv->warned_builtin[checked], builtin); // QVR: progs_private.h

	Con_DWarning (checked ?
		"[%s] \"%s\" ignored when calling %s (%s: %s)\n" :
		"[%s] check \"%s\" before calling %s (%s: %s)\n",
		"SV", // QVR: server VM only
		pr_extnames[extnum], PR_GetString (func->s_name),
		PR_GetString (qcvm->xfunction->s_file), PR_GetString (qcvm->xfunction->s_name)
	);
}

// QVR: was PR_ExecuteProgram, the interpreter's loop (the game code is C++: vr_qccpp.cpp)
#include "vr/iw/pr_exec_run.c" // QVR: PR_ExecuteProgram: the game code's C++ run (no interpreter), its calls and returns and the builtin call (moved out as it was)
