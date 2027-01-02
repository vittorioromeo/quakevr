/* ref_vm.c -- the reference: uHexen2/Hexenwail's interpreter cases for opcodes 60 and 66-97, verbatim
 * (ref_cases.inc, cut out of engine/h2shared/pr_exec.c by extract_ref.py), on the test's memory. */
#include <setjmp.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char byte;
#define COMPILE_TIME_ASSERT(name, x) _Static_assert (x, #name) /* (Hexenwail's q_stdinc.h) */
#include "h2_pr_comp.h" /* Hexenwail's common/pr_comp.h: the opcode numbers, dprograms_t, dstatement_t */
#include "h2ops_state.h"

typedef union eval_s
{
	int string;
	float _float;
	float vector[3];
	int function;
	int _int;
	int edict;
} eval_t;
typedef test_edict_t edict_t;

_Static_assert (OP_STATE == 60 && OP_MULSTORE_F == 66 && OP_FETCH_GBL_F == 80 && OP_CSTATE == 85 &&
					OP_THINKTIME == 87 && OP_BITSET == 88 && OP_RAND0 == 92 && OP_RANDV2 == 97,
				"Hexenwail's opcode numbers are the ones qcc_cpp.c switches on");

#define HX_FRAME_TIME 0.05
#define PR_InQuakeCode() false
#define ss_active 2
static struct { edict_t *edicts; int state; } sv;
static struct { int *self; float *time; float *cycle_wrapped; } sv_globals;
static float *pr_globals;
static dprograms_t progs_s, *progs = &progs_s;
static dfunction_t pr_functions[4096], *pr_xfunction;
static dstatement_t *pr_statements;
static int pr_xstatement;
#define G_FLOAT(o) (pr_globals[o])
#define G_INT(o) (((int *)pr_globals)[o])
#define PROG_TO_EDICT(e) ((edict_t *)((byte *)sv.edicts + (e)))

static jmp_buf ref_jmp;
static char ref_err[256];
static void PR_RunError (const char *fmt, ...)
{
	va_list ap;
	va_start (ap, fmt);
	vsnprintf (ref_err, sizeof (ref_err), fmt, ap);
	va_end (ap);
	longjmp (ref_jmp, 1);
}

/* 0: ran; 1: PR_RunError (its message in err); -1: not an opcode here */
int ref_exec (int op, int sa, int sb, int sc, int fn, float *globals, test_edict_t *edicts, int numglobals,
			  int svstate, char *err, int errsize)
{
	dstatement_t stmt;
	dstatement_t *st = &stmt;
	eval_t *ptr, *a, *b, *c;
	edict_t *ed;
	h2_globals_t *g = (h2_globals_t *)globals;
	memset (&stmt, 0, sizeof (stmt));
	stmt.op = (unsigned short)op;
	stmt.a = sa;
	stmt.b = sb;
	stmt.c = sc;
	pr_statements = st;
	pr_globals = globals;
	progs->numglobals = numglobals;
	sv.edicts = edicts;
	sv.state = svstate;
	sv_globals.self = &g->self;
	sv_globals.time = &g->time;
	sv_globals.cycle_wrapped = &g->cycle_wrapped;
	pr_xfunction = pr_functions + fn;
	a = (eval_t *)&pr_globals[st->a];
	b = (eval_t *)&pr_globals[st->b];
	c = (eval_t *)&pr_globals[st->c];
	(void)ptr;
	(void)ed;
	if (setjmp (ref_jmp))
	{
		snprintf (err, errsize, "%s", ref_err);
		return 1;
	}
	switch (st->op)
	{
#include "ref_cases.inc"
	default:
		return -1;
	}
	return 0;
}
