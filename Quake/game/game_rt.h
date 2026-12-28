// game_rt.h -- the runtime of the game code (Quake/game: the C++ that FTEQCC's -cppout wrote from our QuakeC, committed
// as source at the switch, 2026-11-29; was Quake/vr/qccpp/qccpp_rt.h; docs/vr-port/QC_TO_CPP.md). Each macro is one
// interpreter statement exactly as pr_exec.c / pr_exec_run.c run it: the same float steps in the same order (no FMA
// contraction: the generated files build with -ffp-contract=off),
// the same memory (the VM's globals and edict fields), the same checks, errors and edict-index hooks. Since qcconv2
// (QC_TO_CPP.md section 8) a typed function's value is returned in C++ (OFS_RETURN only where a reader needs it: the
// table's thunks, the engine), calls carry no statement numbers, entries and exits are inline, builtins are called
// straight (qcpp_builtins) or as C++ functions (namespace qbi). No statement counts since qcprofile (2026-12-01): the
// game code is profiled as C++ (Tracy zones, vr_profile), and only loops count their iterations (the runaway check).
#pragma once

// QVR_TESTS: the tests (the *_test.cpp files, the test impulses, the Debug menu rows' game side) are built in; a
// release build defines QVR_NO_TESTS and leaves them out (CMake's -DQVR_NO_TESTS=ON: the preset
// release-dist), as QuakeC's -DQVR_NO_TESTS did. Game code that calls into a test wraps the call in #ifdef QVR_TESTS.
#ifndef QVR_NO_TESTS
	#define QVR_TESTS
#endif

#include <glm/vec3.hpp>

// (not quakedef.h: the game code needs the VM, its edicts and builtins, and sv.state; includes-4)
#include "q_defs.h" /* QVR (includes-9; zanclelib: none of the C library now, QCPP_SEQ is ZA_STRCMP): a game file that calls more includes it */
#include "progs.h"
#include "server.h"
#include "vr/vr_svtickprof.h" /* QVR: the tick profiler's parts (qcpp_builtin, game_bicore.h) */

extern "C"
{
	void VR_EdictIndex_Address (int ofs, int watched); // (vr_api.h, which C++ includes with glm)
	void VR_EdictIndex_Stored (int ofs);
	void VR_EdictIndex_Thinks (edict_t* ed); // QCPP_STATE's .nextthink (SV_Physics's awake edicts)

	// pr_exec_run.c: the game code's own entry, exit and builtin call
	void QCCpp_EnterFn (qcvm_t* vm, int fnum);
	void QCCpp_LeaveFn (qcvm_t* vm);
	void QCCpp_BuiltinFn (dfunction_t* f);
}

// vr_qccpp.cpp
void QCCpp_CallDynamic (qcvm_t* vm, int fnum);
[[noreturn]] void QCCpp_Runaway (int s);
[[noreturn]] void QCCpp_WorldError (int s);
[[noreturn]] void QCCpp_ArrayError (float index, int size); // (game_ent.h's arrayIndex)
[[noreturn]] void QCCpp_StackOverflow ();
#define QCPP_MAXFUNCS 32768 // (our progs: ~24,800 functions)
extern builtin_t qcpp_builtins[QCPP_MAXFUNCS]; // each builtin's engine function by progs function number, or nullptr

// The game's tables, from which the engine builds the server's progs at each load (vr_qccpp.cpp VR_QCCpp_BuiltinProgs:
// there is no progs.dat and no fixed image since vmimage, docs/vr-port/QC_TO_CPP.md section 12): game_table.cpp's
// functions and fields, game_defs.cpp's global definitions and initial values.
// Adding a function, global or field is a line in these tables (CODE_STYLE.md, "Game
// code: globals, fields and functions").
namespace game
{
struct FrameTable; // (game_ent.h)
}
using QCppFn = void (*) ();
namespace qct
{
void frameStep (); // the C++ of every frame function's row: a mark, never called (game_ent.h's Frame)
}
// its caller plays the row by its number; a frame function's model frame and next function (false: not one)
void QCCpp_PlayFrame (int fnum);
bool QCCpp_FrameOf (int fnum, int* frame, int* next);
// a text's string_t in the loaded server progs' string table (game_types.h's QS ("text")), and which load that is
int QCCpp_Text (const char* text);
extern unsigned qcpp_textload;
struct QCppFirst // a function's third column
{
	int n = 1; // dfunction_t's first_statement: 1 for the C++, a builtin's -number, 0 a builtin bound by name (#0)
	const game::FrameTable* frames = nullptr; // a frame function's: the table that has its row
	constexpr QCppFirst (int first) : n (first)
	{
	}
	constexpr QCppFirst (const game::FrameTable& table) : frames (&table)
	{
	}
};
struct QCppFunction // a progs function (dfunction_t), by its number
{
	const char* name; // the progs function's name (saves, spawn functions, think/touch pointers resolve by it)
	QCppFn fn; // its C++; nullptr: a builtin, or a release's test function (QVR_TEST_FN: its name blanked)
	QCppFirst first = 1;
	// the VM frame of a function entered by QCCpp_EnterFn (its locals saved, its parameters copied there); 0 otherwise
	int parm_start = 0, locals = 0, numparms = 0;
	unsigned char parm_size[8] = {};
};
struct QCppDef // a global's or field's definition (ddef_t)
{
	const char* name;
	unsigned ofs, type; // offset (in ints) in qglobals or qfields; ev_* type, DEF_SAVEGLOBAL for a global saves keep
};
using QCppField = QCppDef;
struct QCppInitF // globals' initial values, one slot after the other from ofs (0: none): floats (a vector is three)
{
	unsigned ofs;
	float v[16];
};
struct QCppInitI // function numbers, field offsets or raw bits
{
	unsigned ofs;
	int v[16];
};
struct QCppInitS // strings (a string_t is the built string table's; nullptr: none)
{
	unsigned ofs;
	const char* v[16];
};
struct QCppDefs // game_defs.cpp
{
	unsigned numglobals; // sizeof (qglobals) in ints
	const QCppDef* globaldefs;
	int numglobaldefs;
	const QCppInitF* floats;
	int numfloats;
	const QCppInitI* ints;
	int numints;
	const QCppInitS* strings;
	int numstrings;
};

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
struct QCppProgs // game_table.cpp
{
	int numfunctions;
	unsigned entityfields; // sizeof (qfields) in ints
	int numfields;
	const QCppFunction* functions;
	const QCppField* fields;
};

// the runaway limit: loop iterations per outermost or nested run (QCPP_LOOP, FnFrame::loop: qcpp_iters). Each
// iteration ran at least one statement, so it never stops a loop the interpreter's statement limit (the same number)
// let finish. A plain count, never a timer: a replay or a state hash runs the same.
#define QCPP_LIMIT 0x1000000

// a VM value as the int the VM stores (an entity's offset, a string_t, a function number): an int as itself, and
// game_types.h's Str, Ent and Fn by their overloads, so the macros below take the typed members (GAME_CPP_IDIOMS.md
// step 3)
static inline constexpr int qcpp_i (int v)
{
	return v;
}

// operands: a global's float, its bits, a vector at it
#define F(o) (qg[o])
#define I(o) (((int*)qg)[o])
#define V(o) (qg + (o))

// a function's entry (PR_EnterFunction: the stack frame, the locals saved, the parameters copied)
#define QCPP_ENTER(fn)             \
	qcvm_t* const vm = qcvm;       \
	float* const qg = vm->globals; \
	(void)qg;                      \
	QCCpp_EnterFn (vm, fn)

// (nothing is credited at a call: no statement counts)
#define QCPP_CREDIT() ((void)0)

#define QCPP_CALL(s, n, f)    \
	do                        \
	{                         \
		QCPP_CREDIT ();       \
		vm->xstatement = (s); \
		vm->argc = (n);       \
		f ();                 \
	} while (0)
#define QCPP_BUILTIN(s, n, fn)                                  \
	do                                                          \
	{                                                           \
		vm->xstatement = (s);                                   \
		vm->argc = (n);                                         \
		if (qcpp_builtins[(fn)]) /* (straight: qcpp_builtin) */ \
			qcpp_builtins[(fn)]();                              \
		else                                                    \
			QCCpp_BuiltinFn (vm->functions + (fn));             \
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
#define QCPP_RETURN(a, s)                 \
	do                                    \
	{                                     \
		QCPP_CREDIT ();                   \
		vm->xstatement = (s);             \
		qg[OFS_RETURN] = qg[(a)];         \
		qg[OFS_RETURN + 1] = qg[(a) + 1]; \
		qg[OFS_RETURN + 2] = qg[(a) + 2]; \
		QCCpp_LeaveFn (vm);               \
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
#define QCPP_VEQ(a, b)    ((qg[(a)] == qg[(b)]) && (qg[(a) + 1] == qg[(b) + 1]) && (qg[(a) + 2] == qg[(b) + 2]))
#define QCPP_VNE(a, b)    ((qg[(a)] != qg[(b)]) || (qg[(a) + 1] != qg[(b) + 1]) || (qg[(a) + 2] != qg[(b) + 2]))
#define QCPP_VNOT(a)      (!qg[(a)] && !qg[(a) + 1] && !qg[(a) + 2])

// strings (OP_NE_S keeps strcmp's value, as the VM does)
#define QCPP_SEQ(a, b) (!ZA_STRCMP (PR_GetString (qcpp_i (a)), PR_GetString (qcpp_i (b))))
#define QCPP_SNE(a, b) ((float)ZA_STRCMP (PR_GetString (qcpp_i (a)), PR_GetString (qcpp_i (b))))
#define QCPP_SNOT(a)   (!qcpp_i (a) || !*PR_GetString (qcpp_i (a)))
#define QCPP_ENOT(a)   (PROG_TO_EDICT (qcpp_i (a)) == vm->edicts)

// edict fields: e an entity (byte offset), f a field (int offset)
#define QCPP_FLD(e, f)  ((int*)&PROG_TO_EDICT (qcpp_i (e))->v + (f))
#define QCPP_LOAD(e, f) (*QCPP_FLD (e, f))
#define QCPP_LOADV(c, e, f)                                    \
	do                                                         \
	{                                                          \
		const float* const p_ = (const float*)QCPP_FLD (e, f); \
		qg[(c)] = p_[0];                                       \
		qg[(c) + 1] = p_[1];                                   \
		qg[(c) + 2] = p_[2];                                   \
	} while (0)

static inline int QCPP_ADDRESS_impl (qcvm_t* vm, int e, int f, int s)
{
	edict_t* const ed = PROG_TO_EDICT (e);
	if (ed == vm->edicts && sv.state == ss_active)
		QCCpp_WorldError (s);
	const int r = (int)((byte*)((int*)&ed->v + f) - (byte*)vm->edicts);
	if (vm->fieldwatch && (unsigned)f < (unsigned)vm->fieldwatch_n && vm->fieldwatch[f])
		VR_EdictIndex_Address (r, vm->fieldwatch[f]);
	return r;
}
#define QCPP_ADDRESS(e, f, s) QCPP_ADDRESS_impl (vm, qcpp_i (e), (f), (s))

static inline void QCPP_STOREP_impl (qcvm_t* vm, int p, int v)
{
	*(int*)((byte*)vm->edicts + p) = v;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_STOREP(p, v) QCPP_STOREP_impl (vm, (p), qcpp_i (v))
static inline void QCPP_STOREPV_impl (qcvm_t* vm, const float* qg, int p, int a)
{
	float* const d = (float*)((byte*)vm->edicts + p);
	d[0] = qg[a];
	d[1] = qg[a + 1];
	d[2] = qg[a + 2];
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_STOREPV(p, a) QCPP_STOREPV_impl (vm, qg, (p), (a))

// ---- frame mode (qcc_cpp.c's fr_*: a function's locals, parameters and temps as C++ locals) ----
// The entry and exit without the locals stack (the frame is the C++ function's own: a typed function's parameters
// are C++ parameters, an untyped one's are copied from OFS_PARM* by its declarations): the VM's stack frame (depth,
// xfunction: PR_RunError's trace, the nested-call depth checks) inline. Profiling is the C++'s own: Tracy zones in
// the game functions that cost (QVR_TRACY_SCOPE), the engine's entry into each (VR_QCCpp_Run), vr_profile's "quakec".
static inline void qcpp_enter (qcvm_t* vm, int fn)
{
	const int d = vm->depth;
	vm->stack[d].s = vm->xstatement;
	vm->stack[d].f = vm->xfunction;
	vm->depth = d + 1;
	if (d + 1 >= MAX_STACK_DEPTH)
		QCCpp_StackOverflow ();
	vm->xfunction = vm->functions + fn;
}
static inline void qcpp_leave (qcvm_t* vm)
{
	const int d = vm->depth - 1;
	vm->depth = d;
	vm->xfunction = vm->stack[d].f;
}
#define QCPP_ENTERF(fn)              \
	qcvm_t* const vm = qcvm;         \
	float* const qg = vm->globals;   \
	QG_VIEW* const G = (QG_VIEW*)qg; \
	(void)qg;                        \
	(void)G;                         \
	qcpp_enter (vm, fn)
#define QCPP_LEAVE() qcpp_leave (vm)
// the translation's locals (vm, qg, G) without the frame: a function rewritten on game_ent.h (its frame a
// game::FnFrame, GAME_CPP_IDIOMS.md step 2) whose body still uses the macros that read them
#define QCPP_VM()                    \
	qcvm_t* const vm = qcvm;         \
	float* const qg = vm->globals;   \
	QG_VIEW* const G = (QG_VIEW*)qg; \
	(void)vm;                        \
	(void)qg;                        \
	(void)G
// a loop iteration: its count and the runaway check (QCPP_LIMIT)
#define QCPP_LOOP()                        \
	do                                     \
	{                                      \
		if (++vm->qcpp_iters > QCPP_LIMIT) \
			QCCpp_Runaway (0);             \
	} while (0)
// a typed function's return: the value (evaluated first: a call in it runs in this frame), then the exit
template <typename T>
static inline T qcpp_ret (qcvm_t* vm, const T& v)
{
	qcpp_leave (vm);
	return v;
}
#define QRET(e) qcpp_ret (vm, (e))

// typed access (game_globals.h's qglobals as G->name, game_fields.h's qfields as E(e)->name; both edited by hand)
struct qglobals;
// G's type: the file's view of the globals (gview/<file>.h #defines it to its struct: only the globals the file names,
// at qglobals' offsets; Misc/quakevr/game_gview.py), qglobals (incomplete here) in a file that names none
#ifndef QG_VIEW
	#define QG_VIEW qglobals
#endif
struct qfields;
#define E(e) ((qfields*)&PROG_TO_EDICT (qcpp_i (e))->v)
// a field store with its ADDRESS (the world check, the edict index's watch and store hooks, as OP_ADDRESS then
// OP_STOREP_*): e the entity, f the field's offset, s the ADDRESS's statement
static inline void qcpp_setf (qcvm_t* vm, int e, int f, int s, float v)
{
	const int p = QCPP_ADDRESS_impl (vm, e, f, s);
	*(float*)((byte*)vm->edicts + p) = v;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
static inline void qcpp_seti (qcvm_t* vm, int e, int f, int s, int v)
{
	const int p = QCPP_ADDRESS_impl (vm, e, f, s);
	*(int*)((byte*)vm->edicts + p) = v;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
static inline void qcpp_setv (qcvm_t* vm, int e, int f, int s, const glm::vec3& v)
{
	const int p = QCPP_ADDRESS_impl (vm, e, f, s);
	float* const d = (float*)((byte*)vm->edicts + p);
	d[0] = v.x;
	d[1] = v.y;
	d[2] = v.z;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QSETF(e, f, s, v)  qcpp_setf (vm, qcpp_i (e), (f), (s), (v))
#define QSETI(e, f, s, v)  qcpp_seti (vm, qcpp_i (e), (f), (s), qcpp_i (v))
#define QSETV3(e, f, s, v) qcpp_setv (vm, qcpp_i (e), (f), (s), (v))
// a return of a global's three slots to OFS_RETURN (OP_DONE's a=0 overlaps OFS_RETURN: in this order, as the VM);
// QCPP_RETURNG with the exit, QCPP_DONEG without (OP_DONE's copy where a reader of OFS_RETURN needs it)
static inline void qcpp_retg (float* qg, int a)
{
	qg[OFS_RETURN] = qg[a];
	qg[OFS_RETURN + 1] = qg[a + 1];
	qg[OFS_RETURN + 2] = qg[a + 2];
}
#define QCPP_RETURNG(a)      \
	do                       \
	{                        \
		qcpp_retg (qg, (a)); \
		QCPP_LEAVE ();       \
	} while (0)
#define QCPP_DONEG() qcpp_retg (qg, 0)
// a vector to OFS_RETURN, where a later read of the slot expects it, and as the value
static inline glm::vec3 qcpp_slotv (float* qg, const glm::vec3& v)
{
	qg[OFS_RETURN] = v.x;
	qg[OFS_RETURN + 1] = v.y;
	qg[OFS_RETURN + 2] = v.z;
	return v;
}

// calls as expressions (qcc_cpp.c's step 1.7): the arguments to OFS_PARM0.. in order (the VM's parameter stores, all
// made before the call: no argument reads a parameter, nothing between the VM's stores and the call changed what they
// read), the profile credit, xstatement and argc as QCPP_CALL, then the return value from OFS_RETURN (which keeps it,
// as the VM's does). A C++ bool can't be an argument (a comparison passes as the float the VM stores: float(a < b)).
static inline void qcpp_parm (float* qg, int o, float v)
{
	qg[o] = v;
}
static inline void qcpp_parm (float* qg, int o, int v)
{
	((int*)qg)[o] = v;
}
static inline void qcpp_parm (float* qg, int o, const glm::vec3& v)
{
	qg[o] = v.x;
	qg[o + 1] = v.y;
	qg[o + 2] = v.z;
}
void qcpp_parm (float* qg, int o, bool v) = delete;
void qcpp_parm (float* qg, int o, double v) = delete;
template <typename... A>
static inline void qcpp_parms (qcvm_t* vm, const A&... a)
{
	int o = OFS_PARM0;
	((qcpp_parm (vm->globals, o, a), o += 3), ...);
	vm->argc = (int)sizeof...(A);
}
template <typename... A>
static inline void qcpp_call (qcvm_t* vm, QCppFn fn, const A&... a)
{
	qcpp_parms (vm, a...);
	fn ();
}
// a builtin: its engine function straight (qcpp_builtins), or the interpreter's call (QCCpp_BuiltinFn: an
// extension's check)
template <typename... A>
static inline void qcpp_builtin (qcvm_t* vm, int fnum, const A&... a)
{
	qcpp_parms (vm, a...);
	const SvProfScope prof (SVP_COUNT + fnum); // (vr_svtickprof's part; off: a load and a branch)
	const builtin_t f = qcpp_builtins[fnum];
	if (f)
		f ();
	else
		QCCpp_BuiltinFn (vm->functions + fnum);
}
template <typename... A>
static inline void qcpp_calld (qcvm_t* vm, int fv, const A&... a)
{
	qcpp_parms (vm, a...);
	QCCpp_CallDynamic (vm, fv);
}
static inline glm::vec3 qcpp_retv (const float* qg)
{
	return glm::vec3 (qg[OFS_RETURN], qg[OFS_RETURN + 1], qg[OFS_RETURN + 2]);
}
#define QCALL(fn, ...)  qcpp_call (vm, &fn __VA_OPT__ (, ) __VA_ARGS__)
#define QCALLF(fn, ...) (QCALL (fn __VA_OPT__ (, ) __VA_ARGS__), qg[OFS_RETURN])
#define QCALLI(fn, ...) (QCALL (fn __VA_OPT__ (, ) __VA_ARGS__), ((int*)qg)[OFS_RETURN])
#define QCALLV(fn, ...) (QCALL (fn __VA_OPT__ (, ) __VA_ARGS__), qcpp_retv (qg))
#ifdef QVR_BI_PROBE
// game_bi.py's probe: each QBUILTIN names its argument types in a deprecation warning (the compiler's types at the
// call, for the conversion to bi::)
template <int N, typename... A>
[[deprecated]] inline void qcpp_bi_probe (const A&...)
{
}
	#define QBUILTIN(fn, ...) (qcpp_bi_probe<(fn)> (__VA_ARGS__), qcpp_builtin (vm, (fn)__VA_OPT__ (, ) __VA_ARGS__))
#else
	#define QBUILTIN(fn, ...) qcpp_builtin (vm, (fn)__VA_OPT__ (, ) __VA_ARGS__)
#endif
#define QBUILTINF(fn, ...) (QBUILTIN (fn __VA_OPT__ (, ) __VA_ARGS__), qg[OFS_RETURN])
#define QBUILTINI(fn, ...) (QBUILTIN (fn __VA_OPT__ (, ) __VA_ARGS__), ((int*)qg)[OFS_RETURN])
#define QBUILTINV(fn, ...) (QBUILTIN (fn __VA_OPT__ (, ) __VA_ARGS__), qcpp_retv (qg))
#define QCALLD(fv, ...)    qcpp_calld (vm, qcpp_i (fv) __VA_OPT__ (, ) __VA_ARGS__)
#define QCALLDF(fv, ...)   (QCALLD (fv __VA_OPT__ (, ) __VA_ARGS__), qg[OFS_RETURN])
#define QCALLDI(fv, ...)   (QCALLD (fv __VA_OPT__ (, ) __VA_ARGS__), ((int*)qg)[OFS_RETURN])
#define QCALLDV(fv, ...)   (QCALLD (fv __VA_OPT__ (, ) __VA_ARGS__), qcpp_retv (qg))
// (a typed QuakeC function is called as itself: `qc::VR_AG_StepDir (yaw)`, its value returned in C++; the generator
// writes each argument in its parameter's type, bit casts included)

// The builtins as C++ functions (qcc_cpp.c's cg_bis: by name and the progs' builtin number): the engine's PF_* exactly
// (pr_cmds.c, vr_builtins.cpp: the same double steps), on values instead of OFS_PARM*/OFS_RETURN.
float VR_QC_CvarHGet (float h); // (vr_builtins.cpp: PF_cvar_hget's value)
float VR_QC_ClientPref (int player, float h); // (vr_builtins.cpp; bi::clientpref)
// vr_agpose_rigbase (rigauto3, vr_agrigbase.cpp): whether it is on; its generation (1 at first, bumped by every change
// of it: VR_AM_Row's rows filled again); kind `kind`'s rest arms (model `model`) derived from its rig, the grunt's
// (`refModel`, its row's arms in io[0..12]: shoulder r, l, arm, grip r, l) carried to it: io[0..12] the kind's, io[13..18]
// its fit's scale and shift. False: none (no rig), io kept.
float VR_QC_AgRigBaseOn ();
float VR_QC_AgRigBaseGen ();
bool VR_QC_AgRigBase (float kind, const char* model, const char* refModel, float* io);
// The chainsaw in one hand (the ogre's: vr_agonesaw.hpp), posed by the engine's code (vr_builtins_agpose.inc) for the
// game's pose too: humanoid g's right saw p and its left hand (`gun` in it, or world); its body. False: not one.
bool VR_QC_AgOneSaw (edict_t* g, edict_t* p, edict_t* gun);
bool VR_QC_AgOneSawTorso (edict_t* g);
extern const float* const* vr_qc_cvar_fast; // (vr_builtins.cpp: each handle's value)
extern int vr_qc_cvar_count;
namespace qbi
{
static inline float random ()
{
	return PR_RandomNumber ();
}
static inline glm::vec3 normalize (const glm::vec3& v)
{
	double t = (double)v.x * v.x + (double)v.y * v.y + (double)v.z * v.z;
	t = ZA_MATH_SQRT (t);
	if (t == 0)
		return glm::vec3 (0.0f);
	t = 1 / t;
	return glm::vec3 ((float)(v.x * t), (float)(v.y * t), (float)(v.z * t));
}
static inline float vlen (const glm::vec3& v)
{
	return (float)ZA_MATH_SQRT ((double)v.x * v.x + (double)v.y * v.y + (double)v.z * v.z);
}
static inline float rint (float f)
{
	return f > 0 ? (float)(int)(f + 0.5) : (float)(int)(f - 0.5);
}
static inline float floor (float f)
{
	return (float)ZA_MATH_FLOOR ((double)f);
}
static inline float ceil (float f)
{
	return (float)ZA_MATH_CEIL ((double)f);
}
static inline float fabs (float f)
{
	return (float)ZA_MATH_FABS ((double)f);
}
static inline float sin (float f)
{
	return (float)ZA_MATH_SIN ((double)f);
}
static inline float cos (float f)
{
	return (float)ZA_MATH_COS ((double)f);
}
static inline float sqrt (float f)
{
	return (float)ZA_MATH_SQRT ((double)f);
}
template <typename... A>
static inline float min_ (float r, A... a)
{
	((r = r > a ? a : r), ...);
	return r;
}
template <typename... A>
static inline float max_ (float r, A... a)
{
	((r = r < a ? a : r), ...);
	return r;
}
static inline float cvar_hget (float h)
{
	// the value read straight (vr_qc_cvar_fast); a bad handle: VR_QC_CvarHGet
	const int i = (int)h;
	if ((unsigned)i < (unsigned)vr_qc_cvar_count)
		if (const float* v = vr_qc_cvar_fast[i])
			return *v;
	return VR_QC_CvarHGet (h);
}
} // namespace qbi

// OP_DONE (a function's end, a void `return;`): globals 0-2 to OFS_RETURN, as the VM
#define QCPP_DONE() QCPP_RETURNG (0)

// a switch on a float (qc_passes.py's switch: `if (x == 1) ... else if (x == 2) ...` chains): x as an int when it is
// exactly that whole number, else a value no case has (a fraction, NaN, out of range: the chain's last arm)
static inline int qcpp_case (float x)
{
	if (x >= -16777216.0f && x <= 16777216.0f)
	{
		const int k = (int)x;
		if ((float)k == x)
			return k;
	}
	return -0x7fffffff - 1;
}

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
#define QSETV(o, v)               \
	do                            \
	{                             \
		const glm::vec3 v_ = (v); \
		qg[(o)] = v_.x;           \
		qg[(o) + 1] = v_.y;       \
		qg[(o) + 2] = v_.z;       \
	} while (0)
static inline float qdot (const glm::vec3& a, const glm::vec3& b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline bool qveq (const glm::vec3& a, const glm::vec3& b)
{
	return a.x == b.x && a.y == b.y && a.z == b.z;
}
static inline bool qvne (const glm::vec3& a, const glm::vec3& b)
{
	return a.x != b.x || a.y != b.y || a.z != b.z;
}
static inline bool qvnot (const glm::vec3& a)
{
	return !a.x && !a.y && !a.z;
}
#define QCPP_LOADF(e, f) (*(const float*)QCPP_FLD (e, f))
static inline glm::vec3 QCPP_LOADV3_impl (const int* p)
{
	const float* const f = (const float*)p;
	return glm::vec3 (f[0], f[1], f[2]);
}
#define QCPP_LOADV3(e, f) QCPP_LOADV3_impl (QCPP_FLD (e, f))
static inline void QCPP_STOREPV3_impl (qcvm_t* vm, int p, const glm::vec3& v)
{
	float* const d = (float*)((byte*)vm->edicts + p);
	d[0] = v.x;
	d[1] = v.y;
	d[2] = v.z;
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_STOREPV3(p, v) QCPP_STOREPV3_impl (vm, (p), (v))

// OP_STATE: self's next think in 0.1 s, its frame and think
#define QCPP_STATE(fr_, th_)                                         \
	do                                                               \
	{                                                                \
		edict_t* const ed_ = PROG_TO_EDICT (pr_global_struct->self); \
		ed_->v.nextthink = pr_global_struct->time + 0.1;             \
		ed_->v.frame = (fr_);                                        \
		ed_->v.think = qcpp_i (th_);                                 \
		VR_EdictIndex_Thinks (ed_);                                  \
	} while (0)
