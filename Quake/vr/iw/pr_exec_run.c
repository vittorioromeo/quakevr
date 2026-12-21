// QVR: PR_ExecuteProgram: the game code's C++ run (no interpreter), its calls and returns and the builtin call.
// Moved as it was out of pr_exec.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

#if defined(__clang__) || defined(__GNUC__)
#define QX_NOINLINE __attribute__((noinline))
#else
#define QX_NOINLINE
#endif

// A builtin's call through the interpreter (its checks): the engine's call of a builtin, and the game code's call of
// one without a straight entry (qcpp_builtins: an extension's check).
static QX_NOINLINE void QCExec_Builtin (dfunction_t *newf)
{
	int i = -newf->first_statement;
	if (i >= qcvm->numbuiltins)
		PR_RunError("Bad builtin call number %d", i);
	PR_CheckBuiltinExtension (newf);
	qcvm->builtins[i]();
}

// The game code's entry into an untyped function and its return (QCCpp_EnterFn/LeaveFn): PR_EnterFunction's
// and PR_LeaveFunction's work with the VM in a register (their every qcvm-> is a reload: their stores through the
// globals may alias it), the locals saved and put back by memcpy, each parameter copied in one go. The same state
// after, in the same order. Anything off the common path goes to those functions as it is: a stack at either end
// (their errors).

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
	if (depth + 1 >= MAX_STACK_DEPTH || used + c > LOCALSTACK_SIZE)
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
	if (depth <= 0 || used < 0)
		return PR_LeaveFunction ();
	vm->localstack_used = used;
	QCExec_CopyInts ((int *)vm->globals + f->parm_start, vm->localstack + used, f->locals);
	vm->depth = depth - 1;
	vm->xfunction = vm->stack[depth - 1].f;
	return vm->stack[depth - 1].s;
}

// The C++ QuakeC's calls and returns (vr_qccpp.cpp, qccpp/qccpp_rt.h): the same entry, exit and builtin call.
void QCCpp_EnterFn (qcvm_t *vm, int fnum)
{
	QCExec_Enter (vm, vm->functions + fnum);
}

void QCCpp_LeaveFn (qcvm_t *vm)
{
	QCExec_Leave (vm);
}

void QCCpp_BuiltinFn (dfunction_t *f)
{
	QCExec_Builtin (f);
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

#ifdef __ANDROID__
#include <sys/resource.h> // AQPROBE
static long VR_AQMajorFaults (void) // AQPROBE: the process's pages read in from storage so far
{
	struct rusage ru;
	getrusage (RUSAGE_SELF, &ru);
	return ru.ru_majflt;
}
#else
static long VR_AQMajorFaults (void) // AQPROBE
{
	return 0;
}
#endif

// QVR: the profiler's "quakec" scope round the outermost call (vr_profile_report); with profiling off, one test.
void PR_ExecuteProgram (func_t fnum)
{
	VR_TRACY_SCOPE("QC VM");
	VR_TracyText("server QC VM");
	const qcvm_t *const vm = qcvm;
	const qboolean outer_sv = vm->depth == 0;
	if (outer_sv) // QVR: QuakeC is between broadcast messages (a full sv.datagram drops whole ones)
		VR_BroadcastQCRun ();
	if ((vr_profile_on || VR_PerfRecording()) && !vr_profile_inqc) // QVR: profile, the perf recorder (the rest in PR_ExecuteProgramRun)
	{
		const double aq0 = Sys_DoubleTime (); // AQPROBE
		const long aqF0 = VR_AQMajorFaults (); // AQPROBE
		vr_profile_inqc = 1;
		VR_ProfileBegin ("quakec");
		PR_ExecuteProgramRun (fnum);
		VR_ProfileEnd ();
		if (Sys_DoubleTime () - aq0 > 0.002) // AQPROBE
			Con_Printf ("AQPROBE qc %s %.2f ms, %ld major page faults\n", PR_GetString (vm->functions[fnum].s_name), (Sys_DoubleTime () - aq0) * 1000.0, VR_AQMajorFaults () - aqF0);
		vr_profile_inqc = 0; // (a Host_Error jumping out leaves it set: VR_OnHostError clears it)
	}
	else
		PR_ExecuteProgramRun (fnum);
	if (outer_sv && vm->watchpending) // QVR: the edict index reads the edicts of OP_ADDRESSes never stored into
		VR_EdictIndex_TopLevelDone ();
}
