// qccpp_rt.h -- the runtime of the C++ that FTEQCC's -cppout writes from our QuakeC (Tools/fteqcc/qcc_cpp.c;
// docs/vr-port/QC_TO_CPP.md). Each macro is one interpreter statement exactly as pr_exec.c / vr_qcexec_loop.inc run
// it: the same float steps in the same order (no FMA contraction: the generated files build with -ffp-contract=off),
// the same memory (the VM's globals and edict fields), the same checks, errors, profile counts and edict-index hooks.
// Calls and returns keep the VM's stack and locals stack (PR_RunError's trace, recursion, nested VM calls).
#pragma once

#include <glm/vec3.hpp> // (before quakedef.h: its countof macro)

extern "C" {
#include "quakedef.h"
void VR_EdictIndex_Address (int ofs, int watched); // (vr_api.h, which C++ includes with glm)
void VR_EdictIndex_Stored (int ofs);

// vr_qcexec.c (in pr_exec.c): the interpreter's own entry, exit and builtin call
void QCCpp_EnterFn (qcvm_t *vm, int fnum);
void QCCpp_LeaveFn (qcvm_t *vm);
void QCCpp_EnterFrame (qcvm_t *vm, int fnum);
void QCCpp_LeaveFrame (qcvm_t *vm);
void QCCpp_BuiltinFn (dfunction_t *f);
}

// vr_qccpp.cpp
void QCCpp_CallDynamic (qcvm_t *vm, int fnum);
[[noreturn]] void QCCpp_Runaway (int s);
[[noreturn]] void QCCpp_WorldError (int s);

using QCppFn = void (*) ();
struct QCppFunction
{
	const char *name; // the progs function's name (saves, spawn functions, think/touch pointers resolve by it)
	QCppFn fn;		  // nullptr: a builtin
};
struct QCppField
{
	const char *name;
	unsigned ofs, type;
};
struct QCppProgs
{
	unsigned hash; // FNV-1a of the statements and every function's first statement (vr_qccpp.cpp checks it)
	int numstatements, numfunctions;
	unsigned numglobals;
	int numfields;
	const QCppFunction *functions;
	const QCppField *fields;
};

#define QCPP_LIMIT 0x1000000 // the runaway limit: statements per outermost call (pr_exec.c)

// operands: a global's float, its bits, a vector at it
#define F(o) (qg[o])
#define I(o) (((int *)qg)[o])
#define V(o) (qg + (o))

// a function's entry (PR_EnterFunction: the stack frame, the locals saved, the parameters copied)
#define QCPP_ENTER(fn)                \
	qcvm_t *const vm = qcvm;          \
	float *const qg = vm->globals;    \
	(void)qg;                         \
	QCCpp_EnterFn (vm, fn)

// a basic block of n statements from statement s: the profile count and the runaway check
#define QCPP_COUNT(n, s)                               \
	do                                                 \
	{                                                  \
		if ((vm->qcpp_prof += (n)) > QCPP_LIMIT)       \
			QCCpp_Runaway (s);                         \
	} while (0)

// the statements since the last call or return, credited to the running function (the `profile` command)
#define QCPP_CREDIT()                                               \
	(vm->xfunction->profile += vm->qcpp_prof - vm->qcpp_mark, vm->qcpp_mark = vm->qcpp_prof)

#define QCPP_CALL(s, n, f)        \
	do                            \
	{                             \
		QCPP_CREDIT ();           \
		vm->xstatement = (s);     \
		vm->argc = (n);           \
		f ();                     \
	} while (0)
#define QCPP_BUILTIN(s, n, fn)                        \
	do                                                \
	{                                                 \
		QCPP_CREDIT ();                               \
		vm->xstatement = (s);                         \
		vm->argc = (n);                               \
		QCCpp_BuiltinFn (vm->functions + (fn));       \
	} while (0)
#define QCPP_CALLD(s, n, fv)          \
	do                                \
	{                                 \
		QCPP_CREDIT ();               \
		vm->xstatement = (s);         \
		vm->argc = (n);               \
		QCCpp_CallDynamic (vm, (fv)); \
	} while (0)
// OP_RETURN / OP_DONE: the value to OFS_RETURN (in this order: OP_DONE's a=0 overlaps it), then the exit
#define QCPP_RETURN(a, s)                          \
	do                                             \
	{                                              \
		QCPP_CREDIT ();                            \
		vm->xstatement = (s);                      \
		qg[OFS_RETURN] = qg[(a)];                  \
		qg[OFS_RETURN + 1] = qg[(a) + 1];          \
		qg[OFS_RETURN + 2] = qg[(a) + 2];          \
		QCCpp_LeaveFn (vm);                        \
	} while (0)

// vectors (element by element, as the VM: an operand may be the result)
#define QCPP_DOT(a, b) (qg[(a)] * qg[(b)] + qg[(a) + 1] * qg[(b) + 1] + qg[(a) + 2] * qg[(b) + 2])
#define QCPP_VADD(c, a, b) \
	(qg[(c)] = qg[(a)] + qg[(b)], qg[(c) + 1] = qg[(a) + 1] + qg[(b) + 1], qg[(c) + 2] = qg[(a) + 2] + qg[(b) + 2])
#define QCPP_VSUB(c, a, b) \
	(qg[(c)] = qg[(a)] - qg[(b)], qg[(c) + 1] = qg[(a) + 1] - qg[(b) + 1], qg[(c) + 2] = qg[(a) + 2] - qg[(b) + 2])
#define QCPP_MULFV(c, a, b) \
	(qg[(c)] = qg[(a)] * qg[(b)], qg[(c) + 1] = qg[(a)] * qg[(b) + 1], qg[(c) + 2] = qg[(a)] * qg[(b) + 2])
#define QCPP_MULVF(c, a, b) \
	(qg[(c)] = qg[(b)] * qg[(a)], qg[(c) + 1] = qg[(b)] * qg[(a) + 1], qg[(c) + 2] = qg[(b)] * qg[(a) + 2])
#define QCPP_VSTORE(b, a) (qg[(b)] = qg[(a)], qg[(b) + 1] = qg[(a) + 1], qg[(b) + 2] = qg[(a) + 2])
#define QCPP_VEQ(a, b) ((qg[(a)] == qg[(b)]) && (qg[(a) + 1] == qg[(b) + 1]) && (qg[(a) + 2] == qg[(b) + 2]))
#define QCPP_VNE(a, b) ((qg[(a)] != qg[(b)]) || (qg[(a) + 1] != qg[(b) + 1]) || (qg[(a) + 2] != qg[(b) + 2]))
#define QCPP_VNOT(a) (!qg[(a)] && !qg[(a) + 1] && !qg[(a) + 2])

// strings (OP_NE_S keeps strcmp's value, as the VM does)
#define QCPP_SEQ(a, b) (!strcmp (PR_GetString (a), PR_GetString (b)))
#define QCPP_SNE(a, b) ((float)strcmp (PR_GetString (a), PR_GetString (b)))
#define QCPP_SNOT(a) (!(a) || !*PR_GetString (a))
#define QCPP_ENOT(a) (PROG_TO_EDICT (a) == vm->edicts)

// edict fields: e an entity (byte offset), f a field (int offset)
#define QCPP_FLD(e, f) ((int *)&PROG_TO_EDICT (e)->v + (f))
#define QCPP_LOAD(e, f) (*QCPP_FLD (e, f))
#define QCPP_LOADV(c, e, f)                        \
	do                                             \
	{                                              \
		const float *const p_ = (const float *)QCPP_FLD (e, f); \
		qg[(c)] = p_[0];                           \
		qg[(c) + 1] = p_[1];                       \
		qg[(c) + 2] = p_[2];                       \
	} while (0)

static inline int QCPP_ADDRESS_impl (qcvm_t *vm, int e, int f, int s)
{
	edict_t *const ed = PROG_TO_EDICT (e);
	if (ed == vm->edicts && sv.state == ss_active)
		QCCpp_WorldError (s);
	const int r = (int)((byte *)((int *)&ed->v + f) - (byte *)vm->edicts);
	if (vm->fieldwatch && (unsigned)f < (unsigned)vm->fieldwatch_n && vm->fieldwatch[f])
		VR_EdictIndex_Address (r, vm->fieldwatch[f]);
	return r;
}
#define QCPP_ADDRESS(e, f, s) QCPP_ADDRESS_impl (vm, (e), (f), (s))

static inline void QCPP_STOREP_impl (qcvm_t *vm, int p, int v)
{
	*(int *)((byte *)vm->edicts + p) = v;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_STOREP(p, v) QCPP_STOREP_impl (vm, (p), (v))
static inline void QCPP_STOREPV_impl (qcvm_t *vm, const float *qg, int p, int a)
{
	float *const d = (float *)((byte *)vm->edicts + p);
	d[0] = qg[a];
	d[1] = qg[a + 1];
	d[2] = qg[a + 2];
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_STOREPV(p, a) QCPP_STOREPV_impl (vm, qg, (p), (a))

// ---- frame mode (qcc_cpp.c's fr_*: a function's locals, parameters and temps as C++ locals) ----
// The entry and exit without the locals stack (the frame is the C++ function's own: the parameters are copied from
// OFS_PARM* by the declarations after QCPP_ENTERF); the stack frame, xfunction, profiling and Tracy as before.
#define QCPP_ENTERF(fn)                          \
	qcvm_t *const vm = qcvm;                     \
	float *const qg = vm->globals;               \
	qglobals *const G = (qglobals *)qg;          \
	(void)qg;                                    \
	(void)G;                                     \
	QCCpp_EnterFrame (vm, fn)

// typed access (qc_globals.h's qglobals as G->name, qc_fields.h's qfields as E(e)->name; generated)
struct qglobals;
struct qfields;
#define E(e) ((qfields *)&PROG_TO_EDICT (e)->v)
// a field store with its ADDRESS (the world check, the edict index's watch and store hooks, as OP_ADDRESS then
// OP_STOREP_*): e the entity, f the field's offset, s the ADDRESS's statement
static inline void qcpp_setf (qcvm_t *vm, int e, int f, int s, float v)
{
	const int p = QCPP_ADDRESS_impl (vm, e, f, s);
	*(float *)((byte *)vm->edicts + p) = v;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
static inline void qcpp_seti (qcvm_t *vm, int e, int f, int s, int v)
{
	const int p = QCPP_ADDRESS_impl (vm, e, f, s);
	*(int *)((byte *)vm->edicts + p) = v;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
static inline void qcpp_setv (qcvm_t *vm, int e, int f, int s, const glm::vec3 &v)
{
	const int p = QCPP_ADDRESS_impl (vm, e, f, s);
	float *const d = (float *)((byte *)vm->edicts + p);
	d[0] = v.x;
	d[1] = v.y;
	d[2] = v.z;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QSETF(e, f, s, v) qcpp_setf (vm, (e), (f), (s), (v))
#define QSETI(e, f, s, v) qcpp_seti (vm, (e), (f), (s), (v))
#define QSETV3(e, f, s, v) qcpp_setv (vm, (e), (f), (s), (v))
#define QCPP_LEAVE(s)                 \
	do                                \
	{                                 \
		QCPP_CREDIT ();               \
		vm->xstatement = (s);         \
		QCCpp_LeaveFrame (vm);        \
	} while (0)
// a return of a global's three slots (OP_DONE's a=0 overlaps OFS_RETURN: in this order, as the VM)
#define QCPP_RETURNG(a, s)                         \
	do                                             \
	{                                              \
		qg[OFS_RETURN] = qg[(a)];                  \
		qg[OFS_RETURN + 1] = qg[(a) + 1];          \
		qg[OFS_RETURN + 2] = qg[(a) + 2];          \
		QCPP_LEAVE (s);                            \
	} while (0)

// calls as expressions (qcc_cpp.c's step 1.7): the arguments to OFS_PARM0.. in order (the VM's parameter stores, all
// made before the call: no argument reads a parameter, nothing between the VM's stores and the call changed what they
// read), the profile credit, xstatement and argc as QCPP_CALL, then the return value from OFS_RETURN (which keeps it,
// as the VM's does). A C++ bool can't be an argument (a comparison passes as the float the VM stores: float(a < b)).
static inline void qcpp_parm (float *qg, int o, float v)
{
	qg[o] = v;
}
static inline void qcpp_parm (float *qg, int o, int v)
{
	((int *)qg)[o] = v;
}
static inline void qcpp_parm (float *qg, int o, const glm::vec3 &v)
{
	qg[o] = v.x;
	qg[o + 1] = v.y;
	qg[o + 2] = v.z;
}
void qcpp_parm (float *qg, int o, bool v) = delete;
void qcpp_parm (float *qg, int o, double v) = delete;
template <typename... A> static inline void qcpp_parms (qcvm_t *vm, int s, const A &...a)
{
	int o = OFS_PARM0;
	((qcpp_parm (vm->globals, o, a), o += 3), ...);
	QCPP_CREDIT ();
	vm->xstatement = s;
	vm->argc = (int)sizeof...(A);
}
template <typename... A> static inline void qcpp_call (qcvm_t *vm, int s, QCppFn fn, const A &...a)
{
	qcpp_parms (vm, s, a...);
	fn ();
}
template <typename... A> static inline void qcpp_builtin (qcvm_t *vm, int s, int fnum, const A &...a)
{
	qcpp_parms (vm, s, a...);
	QCCpp_BuiltinFn (vm->functions + fnum);
}
template <typename... A> static inline void qcpp_calld (qcvm_t *vm, int s, int fv, const A &...a)
{
	qcpp_parms (vm, s, a...);
	QCCpp_CallDynamic (vm, fv);
}
static inline glm::vec3 qcpp_retv (const float *qg)
{
	return glm::vec3 (qg[OFS_RETURN], qg[OFS_RETURN + 1], qg[OFS_RETURN + 2]);
}
#define QCALL(s, fn, ...) qcpp_call (vm, (s), &fn __VA_OPT__ (, ) __VA_ARGS__)
#define QCALLF(s, fn, ...) (QCALL (s, fn __VA_OPT__ (, ) __VA_ARGS__), qg[OFS_RETURN])
#define QCALLI(s, fn, ...) (QCALL (s, fn __VA_OPT__ (, ) __VA_ARGS__), ((int *)qg)[OFS_RETURN])
#define QCALLV(s, fn, ...) (QCALL (s, fn __VA_OPT__ (, ) __VA_ARGS__), qcpp_retv (qg))
#define QBUILTIN(s, fn, ...) qcpp_builtin (vm, (s), (fn)__VA_OPT__ (, ) __VA_ARGS__)
#define QBUILTINF(s, fn, ...) (QBUILTIN (s, fn __VA_OPT__ (, ) __VA_ARGS__), qg[OFS_RETURN])
#define QBUILTINI(s, fn, ...) (QBUILTIN (s, fn __VA_OPT__ (, ) __VA_ARGS__), ((int *)qg)[OFS_RETURN])
#define QBUILTINV(s, fn, ...) (QBUILTIN (s, fn __VA_OPT__ (, ) __VA_ARGS__), qcpp_retv (qg))
#define QCALLD(s, fv, ...) qcpp_calld (vm, (s), (fv)__VA_OPT__ (, ) __VA_ARGS__)
#define QCALLDF(s, fv, ...) (QCALLD (s, fv __VA_OPT__ (, ) __VA_ARGS__), qg[OFS_RETURN])
#define QCALLDI(s, fv, ...) (QCALLD (s, fv __VA_OPT__ (, ) __VA_ARGS__), ((int *)qg)[OFS_RETURN])
#define QCALLDV(s, fv, ...) (QCALLD (s, fv __VA_OPT__ (, ) __VA_ARGS__), qcpp_retv (qg))

// a typed function's call (qcc_cpp.c's step 1.8): its arguments evaluated (nested calls first, as the VM), then the
// profile credit, xstatement and argc as QCPP_CALL, then the call; each argument exactly its parameter's type (the
// generator writes the bit casts)
template <typename T, typename U> struct qcpp_same
{
	static constexpr bool v = false;
};
template <typename T> struct qcpp_same<T, T>
{
	static constexpr bool v = true;
};
template <typename R, typename... P, typename... A> static inline R qcpp_tcall (qcvm_t *vm, int s, R (*fn) (P...), const A &...a)
{
	static_assert (sizeof...(P) == sizeof...(A) && (qcpp_same<P, A>::v && ...), "a typed call's argument types");
	QCPP_CREDIT ();
	vm->xstatement = s;
	vm->argc = (int)sizeof...(A);
	return fn (a...);
}
#define QC(s, fn, ...) qcpp_tcall (vm, (s), &fn __VA_OPT__ (, ) __VA_ARGS__)
// a call with fewer arguments than parameters (argc n; the rest passed from their OFS_PARM* slots, as the VM's entry)
template <typename R, typename... P, typename... A> static inline R qcpp_tcalln (qcvm_t *vm, int s, int n, R (*fn) (P...), const A &...a)
{
	static_assert (sizeof...(P) == sizeof...(A) && (qcpp_same<P, A>::v && ...), "a typed call's argument types");
	QCPP_CREDIT ();
	vm->xstatement = s;
	vm->argc = n;
	return fn (a...);
}
#define QCN(s, n, fn, ...) qcpp_tcalln (vm, (s), (n), &fn __VA_OPT__ (, ) __VA_ARGS__)

// an immediate string: its string_t (the progs string at offset o of the globals); text is for the reader
#define QSTR(o, text) I (o)

// OP_DONE (a function's end, a void `return;`): globals 0-2 to OFS_RETURN, as the VM
#define QCPP_DONE(s) QCPP_RETURNG (0, s)

// bits: a float's as an int and back (the VM's loads and stores copy bits)
static inline int QI (float f)
{
	return __builtin_bit_cast (int, f);
}
static inline float QF (int i)
{
	return __builtin_bit_cast (float, i);
}

// vectors as values (glm::vec3: element by element as the VM; OP_MUL_V's (a0*b0 + a1*b1) + a2*b2)
#define QV(o) glm::vec3 (qg[(o)], qg[(o) + 1], qg[(o) + 2])
#define QSETV(o, v)                     \
	do                                  \
	{                                   \
		const glm::vec3 v_ = (v);       \
		qg[(o)] = v_.x;                 \
		qg[(o) + 1] = v_.y;             \
		qg[(o) + 2] = v_.z;             \
	} while (0)
static inline float qdot (const glm::vec3 &a, const glm::vec3 &b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline bool qveq (const glm::vec3 &a, const glm::vec3 &b)
{
	return a.x == b.x && a.y == b.y && a.z == b.z;
}
static inline bool qvne (const glm::vec3 &a, const glm::vec3 &b)
{
	return a.x != b.x || a.y != b.y || a.z != b.z;
}
static inline bool qvnot (const glm::vec3 &a)
{
	return !a.x && !a.y && !a.z;
}
#define QCPP_LOADF(e, f) (*(const float *)QCPP_FLD (e, f))
static inline glm::vec3 QCPP_LOADV3_impl (const int *p)
{
	const float *const f = (const float *)p;
	return glm::vec3 (f[0], f[1], f[2]);
}
#define QCPP_LOADV3(e, f) QCPP_LOADV3_impl (QCPP_FLD (e, f))
static inline void QCPP_STOREPV3_impl (qcvm_t *vm, int p, const glm::vec3 &v)
{
	float *const d = (float *)((byte *)vm->edicts + p);
	d[0] = v.x;
	d[1] = v.y;
	d[2] = v.z;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_STOREPV3(p, v) QCPP_STOREPV3_impl (vm, (p), (v))

// OP_STATE: self's next think in 0.1 s, its frame and think
#define QCPP_STATE(fr_, th_)                                         \
	do                                                                   \
	{                                                                    \
		edict_t *const ed_ = PROG_TO_EDICT (pr_global_struct->self);     \
		ed_->v.nextthink = pr_global_struct->time + 0.1;                 \
		ed_->v.frame = (fr_);                                          \
		ed_->v.think = (th_);                                          \
	} while (0)
