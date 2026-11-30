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

#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <string.h>
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "vr/vr_profile.h"
#include "host.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_proto.h"

// QVR (vmremove, 2026-11-29): no QuakeC interpreter. The game code is C++ (Quake/game, docs/vr-port/QC_TO_CPP.md),
// run through its function table (vr/vr_qccpp.cpp); this file keeps the VM's frames the C++ still uses (the stack
// for errors and the profilers, an untyped function's saved locals), the builtin call and the error path.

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


/*
============
PR_Profile_f

============
*/
void PR_Profile_f (void)
{
	int		i, num, shown;
	double	total = 0;
	int		pmax;
	dfunction_t	*f, *best;

	if (!sv.active)
		return;

	shown = Cmd_Argc () > 1 ? Q_atoi (Cmd_Argv (1)) : 10; // QVR: "profile [n]" prints the n costliest (all are zeroed)

	PR_SwitchQCVM(&sv.qcvm);

	num = 0;
	do
	{
		pmax = 0;
		best = NULL;
		for (i = 0; i < qcvm->progs->numfunctions; i++)
		{
			f = &qcvm->functions[i];
			if (f->profile > pmax)
			{
				pmax = f->profile;
				best = f;
			}
		}
		if (best)
		{
			if (num < shown)
				Con_Printf("%7i %s\n", best->profile, PR_GetString(best->s_name));
			total += best->profile;
			num++;
			best->profile = 0;
		}
	} while (best);
	Con_Printf("%7.0f profile total (QC instructions since the last profile)\n", total); // QVR

	PR_SwitchQCVM(NULL);
}

#include "vr/iw/pr_exec_profile.c" // QVR: the per-function QuakeC profiler (vr_qcprofile, profile_qc) (moved out as it was)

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

	PR_StackTrace();

	Con_Printf("%s\n", string);

	qcvm->depth = 0;	// dump the stack so host_error can shutdown functions

	Host_Error("Program error");
}

/*
====================
PR_EnterFunction

QVR: the slow path of the game code's entry (QCCpp_EnterFn: a profiler on, a stack at its end)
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
	VR_TracyQC(f);
	if (qcprof.active) // QVR: vr_qcprofile
	{
		qcprof.stack[qcvm->depth].t0 = QCPROF_TICKS ();
		qcprof.stack[qcvm->depth].child = 0;
	}
	return 0;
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

	if (qcprof.active) // QVR: vr_qcprofile
	{
		const int fn = (int)(qcvm->xfunction - qcvm->functions);
		const unsigned long long dt = QCPROF_TICKS () - qcprof.stack[qcvm->depth].t0;
		qcprof.incl[fn] += dt;
		qcprof.self[fn] += dt - qcprof.stack[qcvm->depth].child;
		qcprof.calls[fn]++;
		qcprof.stack[qcvm->depth - 1].child += dt;
	}

	VR_TracyQCEnd();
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
	uint32_t extnum = qcvm->builtin_ext[builtin];
	uint32_t checked, advertised;

	if (!extnum)
		return;

	checked = GetBit (qcvm->checked_ext, extnum);
	advertised = GetBit (qcvm->advertised_ext, extnum);
	if (checked && advertised)
		return;

	if (GetBit (qcvm->warned_builtin[checked], builtin))
		return;
	SetBit (qcvm->warned_builtin[checked], builtin);

	Con_DWarning (checked ?
		"[%s] \"%s\" ignored when calling %s (%s: %s)\n" :
		"[%s] check \"%s\" before calling %s (%s: %s)\n",
		(qcvm == &cl.qcvm) ? "CL" : "SV",
		pr_extnames[extnum], PR_GetString (func->s_name),
		PR_GetString (qcvm->xfunction->s_file), PR_GetString (qcvm->xfunction->s_name)
	);
}

#if defined(__clang__) || defined(__GNUC__)
#define QX_NOINLINE __attribute__((noinline))
#else
#define QX_NOINLINE
#endif

// A builtin's call (its checks, Tracy zone, vr_qcprofile and vr_profile_fine timing).
static QX_NOINLINE void QCExec_Builtin (dfunction_t *newf)
{
	int i = -newf->first_statement;
	if (i >= qcvm->numbuiltins)
		PR_RunError("Bad builtin call number %d", i);
	PR_CheckBuiltinExtension (newf);
	VR_TracyQC(newf);
	if (qcprof.active) // QVR: vr_qcprofile: the builtin's own time (QuakeC it calls out), in its caller's self too
	{
		const unsigned long long child0 = qcprof.stack[qcvm->depth].child, t0 = QCPROF_TICKS ();
		qcvm->builtins[i]();
		{
			const unsigned long long dt = QCPROF_TICKS () - t0;
			const int fn = (int)(newf - qcvm->functions);
			const unsigned long long self = dt - (qcprof.stack[qcvm->depth].child - child0);
			qcprof.self[fn] += self;
			qcprof.incl[fn] += dt;
			qcprof.calls[fn]++;
			QCProf_Pair ((int)(qcvm->xfunction - qcvm->functions), fn, self);
		}
	}
	else if (vr_profile_fine) // QVR: vr_profile_detail 2 times each builtin call (QuakeC it calls is timed apart)
	{
		int inqc = vr_profile_inqc;
		vr_profile_inqc = 0;
		VR_ProfileBegin ("qc builtin");
		qcvm->builtins[i]();
		VR_ProfileEnd ();
		vr_profile_inqc = inqc;
	}
	else
		qcvm->builtins[i]();
	VR_TracyQCEnd();
}

// The game code's entry into an untyped function and its return (QCCpp_EnterFn/LeaveFn): PR_EnterFunction's
// and PR_LeaveFunction's work with the VM in a register (their every qcvm-> is a reload: their stores through the
// globals may alias it), the locals saved and put back by memcpy, each parameter copied in one go. The same state
// after, in the same order. Anything off the common path goes to those functions as it is: vr_qcprofile (latched per
// outermost call: the same for a call and its return), a Tracy build, a stack at either end (their errors).
#if defined(QVR_TRACY)
#define QX_FAST_OK() 0
#else
#define QX_FAST_OK() (!qcprof.active)
#endif

// n ints from s to d: a function's locals, saved on entry and put back on return (qcconv: most functions have a few,
// and memcpy with a variable size is a library call, whose register spills cost more than the copy).
static inline void QCExec_CopyInts (int *d, const int *s, int n)
{
	switch (n)
	{
	case 8: d[7] = s[7]; // fall through
	case 7: d[6] = s[6]; // fall through
	case 6: d[5] = s[5]; // fall through
	case 5: d[4] = s[4]; // fall through
	case 4: d[3] = s[3]; // fall through
	case 3: d[2] = s[2]; // fall through
	case 2: d[1] = s[1]; // fall through
	case 1: d[0] = s[0]; // fall through
	case 0: break;
	default: memcpy (d, s, (size_t)n * sizeof (int));
	}
}

static inline int QCExec_Enter (qcvm_t *vm, dfunction_t *f)
{
	int *const g = (int *)vm->globals;
	const int c = f->locals, depth = vm->depth, used = vm->localstack_used, np = f->numparms;
	int i, o = f->parm_start;
	if (!QX_FAST_OK () || depth + 1 >= MAX_STACK_DEPTH || used + c > LOCALSTACK_SIZE)
		return PR_EnterFunction (f);
	vm->stack[depth].s = vm->xstatement;
	vm->stack[depth].f = vm->xfunction;
	vm->depth = depth + 1;
	QCExec_CopyInts (vm->localstack + used, g + o, c); // save off the locals the function steps on
	vm->localstack_used = used + c;
	for (i = 0; i < np; i++) // copy the parameters (OFS_PARM0's slots are 3 apart; the locals far above them)
	{
		const int n = f->parm_size[i];
		const int *const src = g + OFS_PARM0 + i * 3;
		if (n == 1)
			g[o] = src[0];
		else if (n == 3)
			g[o] = src[0], g[o + 1] = src[1], g[o + 2] = src[2];
		else
			memcpy (g + o, src, (size_t)n * sizeof (int));
		o += n;
	}
	vm->xfunction = f;
	return 0;
}

static inline int QCExec_Leave (qcvm_t *vm)
{
	dfunction_t *const f = vm->xfunction;
	const int depth = vm->depth, used = vm->localstack_used - f->locals;
	if (!QX_FAST_OK () || depth <= 0 || used < 0)
		return PR_LeaveFunction ();
	vm->localstack_used = used;
	QCExec_CopyInts ((int *)vm->globals + f->parm_start, vm->localstack + used, f->locals);
	vm->depth = depth - 1;
	vm->xfunction = vm->stack[depth - 1].f;
	return vm->stack[depth - 1].s;
}
#undef QX_FAST_OK

// The C++ QuakeC's calls and returns (vr_qccpp.cpp, qccpp/qccpp_rt.h): the same entry, exit and builtin call.
void QCCpp_EnterFn (qcvm_t *vm, int fnum)
{
	QCExec_Enter (vm, vm->functions + fnum);
}

void QCCpp_LeaveFn (qcvm_t *vm)
{
	QCExec_Leave (vm);
}

// The C++ in frame mode (qcc_cpp.c's fr_*: its locals and parameters are C++ locals, copied from OFS_PARM* by the
// function itself): PR_EnterFunction and PR_LeaveFunction without the locals stack and the parameter copy. These are
// the slow path (qcpp_slow: a profiler on); qccpp_rt.h's qcpp_enter / qcpp_leave inline the rest. n: the entry's
// statement count, credited to the function's `profile` here (only while a profiler runs).
void QCCpp_EnterFrame (qcvm_t *vm, int fnum, int n)
{
	dfunction_t *const f = vm->functions + fnum;
	const int depth = vm->depth;
	f->profile += n;
	vm->stack[depth].s = vm->xstatement;
	vm->stack[depth].f = vm->xfunction;
	vm->depth = depth + 1;
	if (depth + 1 >= MAX_STACK_DEPTH)
		PR_RunError ("stack overflow");
	vm->xfunction = f;
	VR_TracyQC (f);
	if (qcprof.active) // vr_qcprofile
	{
		qcprof.stack[vm->depth].t0 = QCPROF_TICKS ();
		qcprof.stack[vm->depth].child = 0;
	}
}

void QCCpp_LeaveFrame (qcvm_t *vm)
{
	const int depth = vm->depth;
	if (depth <= 0)
		Host_Error ("prog stack underflow");
	if (qcprof.active) // vr_qcprofile
	{
		const int fn = (int)(vm->xfunction - vm->functions);
		const unsigned long long dt = QCPROF_TICKS () - qcprof.stack[depth].t0;
		qcprof.incl[fn] += dt;
		qcprof.self[fn] += dt - qcprof.stack[depth].child;
		qcprof.calls[fn]++;
		qcprof.stack[depth - 1].child += dt;
	}
	VR_TracyQCEnd ();
	vm->depth = depth - 1;
	vm->xfunction = vm->stack[depth - 1].f;
}

void QCCpp_BuiltinFn (dfunction_t *f)
{
	QCExec_Builtin (f);
}

// The C++'s slow path at an outermost call (vr_qccpp.cpp latches it in vm->qcpp_slow): a profiler that needs the
// interpreter's hooks at every entry, exit and builtin call (vr_qcprofile, vr_profile_detail 2's builtin times, Tracy).
int QCCpp_SlowPath (void)
{
#if defined(QVR_TRACY)
	return 1;
#else
	return qcprof.active || vr_profile_fine;
#endif
}

// vr_qcexec_time [label|stop]: QuakeC's time a frame (every outermost call into a VM, builtins included: vr_profile's
// "quakec") and its statements a frame since the last call, printed and started again; the first call starts it,
// "stop" ends it. One clock read either side of each outermost call while on.
static struct
{
	int on;
	unsigned long long ticks, tsc0;
	double time0, instr0;
	int frame0;
} qcexec_time; // seat-shared: the QuakeC VM's clock (vr_qcexec_time, one process)

static void QCExec_TimeReset (void)
{
	qcexec_time.ticks = 0;
	qcexec_time.tsc0 = QCPROF_TICKS ();
	qcexec_time.time0 = Sys_DoubleTime ();
	qcexec_time.instr0 = sv.qcvm.instr_total;
	qcexec_time.frame0 = host_framecount;
}

void PR_QCTime_f (void)
{
	const char *label = Cmd_Argc () > 1 ? Cmd_Argv (1) : "";
	if (qcexec_time.on && strcmp (label, "stop") != 0)
	{
		const double secs = Sys_DoubleTime () - qcexec_time.time0;
		const unsigned long long ticks = QCPROF_TICKS () - qcexec_time.tsc0;
		const double tickms = ticks ? secs * 1000.0 / (double)ticks : 0.0;
		const int frames = q_max (1, host_framecount - qcexec_time.frame0);
		const double ms = qcexec_time.ticks * tickms / frames, stmts = (sv.qcvm.instr_total - qcexec_time.instr0) / frames;
		Con_Printf ("vr_qcexec_time %s: %d frames, game code %.4f ms a frame, %.0f statements a frame (%.2f ns "
			"each with builtins), %.3f ms a frame in all\n", label, frames, ms, stmts,
			stmts > 0 ? ms * 1e6 / stmts : 0.0, secs * 1000.0 / frames);
	}
	qcexec_time.on = strcmp (label, "stop") != 0;
	QCExec_TimeReset ();
}

// The game code's call of function fnum (the engine's entry: think, touch, the spawn functions, the client hooks):
// its C++ through the function table, or a builtin. A function without C++ (a release's test function) is an error.
static void PR_ExecuteProgramRun (func_t fnum)
{
	if (!fnum || fnum >= qcvm->progs->numfunctions)
	{
		if (pr_global_struct->self)
			ED_Print (PROG_TO_EDICT(pr_global_struct->self));
		Host_Error ("PR_ExecuteProgram: NULL function");
	}
	if (qcvm->functions[fnum].first_statement < 0)
	{
		QCExec_Builtin (qcvm->functions + fnum);
		return;
	}
	if (!VR_QCCpp_Run (fnum))
		PR_RunError ("%s: no C++ for it (a test function in a release build)", PR_GetString (qcvm->functions[fnum].s_name));
}

// QVR: the profiler's "quakec" scope round the outermost call (vr_profile_report); with profiling off, one test.
void PR_ExecuteProgram (func_t fnum)
{
	const qboolean timed = qcexec_time.on && qcvm->depth == 0; // QVR: vr_qcexec_time
	const unsigned long long t0 = timed ? QCPROF_TICKS () : 0;
	VR_TRACY_SCOPE("QC VM");
	VR_TracyText(qcvm == &sv.qcvm ? "server QC VM" : "client QC VM");
	const qboolean outer_sv = qcvm->depth == 0 && qcvm == &sv.qcvm;
	if (outer_sv) // QVR: QuakeC is between broadcast messages (a full sv.datagram drops whole ones)
		VR_BroadcastQCRun ();
	if (qcvm->depth == 0) // QVR: vr_qcprofile
		QCProf_Latch ();
	if ((vr_profile_on || vr_perf_recording) && !vr_profile_inqc) // QVR: profile, the perf recorder (the rest in PR_ExecuteProgramRun)
	{
		vr_profile_inqc = 1;
		VR_ProfileBegin ("quakec");
		PR_ExecuteProgramRun (fnum);
		VR_ProfileEnd ();
		vr_profile_inqc = 0; // (a Host_Error jumping out leaves it set: VR_OnHostError clears it)
	}
	else
		PR_ExecuteProgramRun (fnum);
	if (timed)
		qcexec_time.ticks += QCPROF_TICKS () - t0;
	if (outer_sv && sv.qcvm.watchpending) // QVR: the edict index reads the edicts of OP_ADDRESSes never stored into
		VR_EdictIndex_TopLevelDone ();
}
