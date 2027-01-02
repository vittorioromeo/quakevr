// test_h2ops.cpp -- differential test of rt/h2_rt.h against uHexen2/Hexenwail's interpreter (ref_vm.c).
//
// For each Hexen II opcode (60, 66-97) and many random states: run the reference case on one copy of the memory
// and the C++ statement qcc_cpp.c writes for it (cg_statement's form: operands as F()/I() globals; the merged form of
// the cycle states, cycle_wrapped as their first argument) on another, with the C library's RNG seeded alike, then
// require the same memory bit for bit, the same error (or none), for the pointer stores the edict-index watch once
// with the pointer, and for the states (STATE, CSTATE, CWSTATE, THINKTIME) the edict index told once of the entity
// whose nextthink changed. Exits 1 on the first mismatch, printing the case.
#include <glm/vec3.hpp>

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

extern "C" {
#include "h2ops_state.h"
int ref_exec (int op, int sa, int sb, int sc, int fn, float *globals, test_edict_t *edicts, int numglobals,
			  int svstate, char *err, int errsize);
}

// ---- the engine and game_rt.h, as much of them as h2_rt.h touches ----
typedef unsigned char byte;
typedef test_edict_t edict_t;
struct dprograms_t
{
	unsigned numglobals;
};
struct qcvm_t
{
	edict_t *edicts;
	float *globals;
	dprograms_t *progs;
	int watchpending;
	int xstatement;
};
static qcvm_t *qcvm;
enum { ss_loading = 1, ss_active = 2 };
static struct { int state; } sv;
struct VMError
{
	std::string msg;
};
static int watch_calls, watch_ofs, thinks_calls;
static const edict_t *thinks_ed;
static void VR_EdictIndex_Stored (int ofs) { watch_calls++, watch_ofs = ofs; }
static void VR_EdictIndex_Thinks (edict_t *ed) { thinks_calls++, thinks_ed = ed; }
[[noreturn]] static void PR_RunError (const char *fmt, ...)
{
	char buf[256];
	va_list ap;
	va_start (ap, fmt);
	vsnprintf (buf, sizeof (buf), fmt, ap);
	va_end (ap);
	throw VMError{buf};
}
[[noreturn]] static void QCCpp_WorldError (int s)
{
	qcvm->xstatement = s;
	throw VMError{"assignment to world entity"};
}
#define PROG_TO_EDICT(e) ((edict_t *)((byte *)qcvm->edicts + (e)))
typedef h2_globals_t qglobals;		 // (the globals at Hexen II's offsets, which the operands name)
static h2_globals_t *pr_global_struct; // (the engine's: self and time; edict_t's v is entvars_t, here Hexen II's)
static inline constexpr int qcpp_i (int v) { return v; }
static inline float QF (int i) { return __builtin_bit_cast (float, i); }
#define F(o) (qg[o])
#define I(o) (((int *)qg)[o])
#define OFS_RETURN 1

#include "rt/h2_rt.h"

// The statement as qcc_cpp.c's cg_statement writes it for operands a, b, c (statement s, function fn).
static void cpp_exec (int op, int a, int b, int c, int fn, int s)
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	qglobals *const G = (qglobals *)qg;
	switch (op)
	{
	case 60: QCPP_H2_STATE (F (a), I (b)); break;
	case 66: F (b) *= F (a); break;
	case 70: F (b) /= F (a); break;
	case 72: F (b) += F (a); break;
	case 76: F (b) -= F (a); break;
	case 67: QCPP_H2_MULSTORE_VF (b, a); break;
	case 73: QCPP_H2_ADDSTORE_V (b, a); break;
	case 77: QCPP_H2_SUBSTORE_V (b, a); break;
	case 88: F (b) = (float)((int)F (b) | (int)F (a)); break;
	case 90: F (b) = (float)((int)F (b) & ~(int)F (a)); break;
	case 68: F (c) = QCPP_H2_MULSTOREP_F (I (b), F (a)); break;
	case 71: F (c) = QCPP_H2_DIVSTOREP_F (I (b), F (a)); break;
	case 74: F (c) = QCPP_H2_ADDSTOREP_F (I (b), F (a)); break;
	case 78: F (c) = QCPP_H2_SUBSTOREP_F (I (b), F (a)); break;
	case 69: QCPP_H2_MULSTOREP_VO (c, I (b), a); break;
	case 75: QCPP_H2_ADDSTOREP_VO (c, I (b), a); break;
	case 79: QCPP_H2_SUBSTOREP_VO (c, I (b), a); break;
	case 80: F (c) = QCPP_H2_FETCH_GBL_F (a, F (b), s); break;
	case 82: case 83: case 84: I (c) = QCPP_H2_FETCH_GBL_I (a, F (b), s); break;
	case 81: QCPP_H2_FETCH_GBL_VO (c, a, F (b), s); break;
	case 85: QCPP_H2_CSTATE (G->cycle_wrapped, F (a), F (b), fn); break;
	case 86: QCPP_H2_CWSTATE (G->cycle_wrapped, F (a), F (b), fn); break;
	case 87: QCPP_H2_THINKTIME (I (a), F (b), s); break;
	case 89: QCPP_H2_BITSETSTOREP_F (I (b), F (a)); break;
	case 91: QCPP_H2_BITCLRSTOREP_F (I (b), F (a)); break;
	case 92: F (OFS_RETURN) = QCPP_H2_RAND0 (); break;
	case 93: F (OFS_RETURN) = QCPP_H2_RAND1 (F (a)); break;
	case 94: F (OFS_RETURN) = QCPP_H2_RAND2 (F (a), F (b)); break;
	case 95: QCPP_H2_VSET (OFS_RETURN, QCPP_H2_RANDV0 ()); break;
	case 96: QCPP_H2_VSET (OFS_RETURN, QCPP_H2_RANDV1 (QCPP_H2_V (a))); break;
	case 97: QCPP_H2_VSET (OFS_RETURN, QCPP_H2_RANDV2 (QCPP_H2_V (a), QCPP_H2_V (b))); break;
	default: std::abort ();
	}
}

// ---- the states ----
struct Mem
{
	float g[NGLOBALS];
	test_edict_t ed[NEDICTS];
};

static unsigned long long rng = 88172645463325252ull;
static unsigned rnd () { return (unsigned)((rng = rng * 6364136223846793005ull + 1442695040888963407ull) >> 33); }
static int rint_ (int lo, int hi) { return lo + (int)(rnd () % (unsigned)(hi - lo + 1)); }

static float rfloat ()
{
	static const float pool[] = {0.0f,	-0.0f, 1.0f,	-1.0f, 0.5f,	 2.0f,	  3.0f,	   7.9f,	  -2.5f,	255.0f,
								 256.0f, 1e6f,	1e-3f, 0.05f, 16777217.0f, -1e7f, 3.0e9f, 1e-38f, 0.1f, 65535.5f};
	switch (rnd () % 4)
	{
	case 0: return pool[rnd () % (sizeof (pool) / sizeof (pool[0]))];
	case 1: return (float)rint_ (-40, 300);
	case 2: return (float)rint_ (-20, 20) + 0.25f * (float)rint_ (0, 3);
	default: return ((float)(int)rnd () / 65536.0f) * (rnd () % 2 ? 1 : -1);
	}
}
static void fill (Mem &m)
{
	for (float &f : m.g)
		f = rfloat ();
	for (auto &e : m.ed)
	{
		for (int &h : e.header)
			h = (int)rnd ();
		float *v = (float *)&e.v;
		for (int i = 0; i < ENTFIELDS; i++)
			v[i] = rfloat ();
		e.v.frame = (float)rint_ (-3, 24) + (rnd () % 5 ? 0.0f : 0.5f);
		e.v.weaponframe = (float)rint_ (-3, 24) + (rnd () % 5 ? 0.0f : 0.5f);
		e.v.think = rint_ (0, 3000);
	}
}
static int edict_prog (Mem &m, int k) { return (int)((byte *)&m.ed[k] - (byte *)m.ed); }
static int field_ptr (Mem &m, int k, int f) { return (int)((byte *)&m.ed[k].v + 4 * f - (byte *)m.ed); }

static bool is_ptr_store (int op) { return (op >= 68 && op <= 69) || op == 71 || op == 74 || op == 75 || op == 78 || op == 79 || op == 89 || op == 91; }
static bool is_vec_ptr (int op) { return op == 69 || op == 75 || op == 79; }
static bool is_think (int op) { return op == 60 || op == 85 || op == 86 || op == 87; }

int main (int argc, char **argv)
{
	const int trials = argc > 1 ? atoi (argv[1]) : 20000;
	static const int ops[] = {60, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84,
							  85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97};
	long checked = 0, errors_both = 0, watched = 0, thinks = 0, think_stmts = 0;
	for (int op : ops)
		for (int t = 0; t < trials; t++)
		{
			static Mem m0, mr, mc;
			fill (m0);
			h2_globals_t *G0 = (h2_globals_t *)m0.g;
			G0->self = edict_prog (m0, rint_ (1, NEDICTS - 1));
			G0->time = (float)rint_ (0, 5000) * 0.1f;
			G0->cycle_wrapped = (float)rint_ (0, 1);
			int numglobals = NGLOBALS;
			// operands: three globals past the system ones (c sometimes b, as FTEQCC reuses a pointer temp)
			int a = rint_ (100, NGLOBALS - 4), b = rint_ (100, NGLOBALS - 4), c = rint_ (100, NGLOBALS - 4);
			if (rnd () % 3 == 0)
				c = b;
			const int fn = rint_ (1, 4000), s = rint_ (1, 60000);
			int svstate = rnd () % 4 ? ss_active : ss_loading;
			if (is_ptr_store (op))
			{
				// b: a pointer to an edict's field (the world's too: STOREP does not check, OP_ADDRESS did)
				const int k = rint_ (0, NEDICTS - 1), f = rint_ (0, ENTFIELDS - (is_vec_ptr (op) ? 3 : 1));
				while (a == b || (is_vec_ptr (op) && std::abs (a - b) < 3))
					a = rint_ (100, NGLOBALS - 4);
				((int *)m0.g)[b] = field_ptr (m0, k, f);
			}
			else if (op == 87)
			{
				((int *)m0.g)[a] = edict_prog (m0, rint_ (0, NEDICTS - 1)); // the world sometimes
				while (b == a)
					b = rint_ (100, NGLOBALS - 4);
			}
			else if (op == 60)
				((int *)m0.g)[b] = rint_ (0, 4000); // the think function
			else if (op >= 80 && op <= 84)
			{
				// a: the array's base (the count global before it), b: the index, near and past both bounds
				a = rnd () % 4 ? rint_ (100, 400) : rint_ (NGLOBALS - 12, NGLOBALS - 1);
				((int *)m0.g)[a - 1] = rint_ (-2, 12);
				do
					b = rint_ (100, NGLOBALS - 4);
				while (b == a - 1);
				m0.g[b] = (float)rint_ (-3, 14) + (rnd () % 4 ? 0.0f : 0.75f);
				if (rnd () % 8 == 0)
					m0.g[b] = rfloat (); // (any float: the int conversion as the VM does it)
				if (std::fabs (m0.g[b]) > 2e9f)
					m0.g[b] = 3.0f; // (out of int range: undefined in C and in the VM alike, not a contract)
			}
			else if (op == 85 || op == 86)
			{
				m0.g[a] = (float)rint_ (-2, 22) + (rnd () % 6 ? 0.0f : 0.5f);
				m0.g[b] = (float)rint_ (-2, 22) + (rnd () % 6 ? 0.0f : 0.5f);
			}
			else if ((op == 88 || op == 90) || (op == 89 || op == 91))
			{
				// the bit ops' (int) conversions: keep the floats in int range (beyond it: undefined in C)
				for (int k : {a, b})
					if (std::fabs (m0.g[k]) > 2e9f)
						m0.g[k] = 1024.0f;
			}
			if (op == 89 || op == 91)
				for (auto &e : m0.ed)
					for (int i = 0; i < ENTFIELDS; i++)
						if (std::fabs (((float *)&e.v)[i]) > 2e9f)
							((float *)&e.v)[i] = 7.0f;
			mr = m0, mc = m0;
			const unsigned seed = rnd ();

			char rerr[256] = "";
			srand (seed);
			const int rr = ref_exec (op, a, b, c, fn, mr.g, mr.ed, numglobals, svstate, rerr, sizeof (rerr));
			if (rr < 0)
			{
				printf ("FAIL op %d: the reference has no case\n", op);
				return 1;
			}

			dprograms_t progs{(unsigned)numglobals};
			qcvm_t vm{mc.ed, mc.g, &progs, 1, 0};
			qcvm = &vm;
			pr_global_struct = (h2_globals_t *)mc.g;
			sv.state = svstate;
			watch_calls = 0;
			thinks_calls = 0;
			thinks_ed = nullptr;
			std::string cerr;
			srand (seed);
			try
			{
				cpp_exec (op, a, b, c, fn, s);
			}
			catch (const VMError &e)
			{
				cerr = e.msg;
			}

			const bool rfail = rr == 1, cfail = !cerr.empty ();
			if (rfail != cfail || (rfail && cerr != rerr))
			{
				printf ("FAIL op %d trial %d: reference %s, C++ %s\n", op, t, rfail ? rerr : "ran", cfail ? cerr.c_str () : "ran");
				return 1;
			}
			if (cfail)
			{
				errors_both++;
				if (vm.xstatement != s)
				{
					printf ("FAIL op %d trial %d: the error's statement %d, not %d\n", op, t, vm.xstatement, s);
					return 1;
				}
				continue; // (the VM stops there: what it wrote before the error is not compared)
			}
			if (memcmp (&mr, &mc, sizeof (Mem)))
			{
				const unsigned *x = (const unsigned *)&mr, *y = (const unsigned *)&mc;
				for (size_t i = 0; i < sizeof (Mem) / 4; i++)
					if (x[i] != y[i])
					{
						float fx, fy;
						memcpy (&fx, &x[i], 4), memcpy (&fy, &y[i], 4);
						printf ("FAIL op %d trial %d: word %zu (%s) reference %08x (%g), C++ %08x (%g); a=%d b=%d c=%d\n", op, t, i,
								i < NGLOBALS ? "global" : "edict", x[i], fx, y[i], fy, a, b, c);
						return 1;
					}
			}
			const int want = is_ptr_store (op) ? 1 : 0;
			if (watch_calls != want || (want && watch_ofs != ((int *)m0.g)[b]))
			{
				printf ("FAIL op %d trial %d: the edict-index watch ran %d times (want %d)\n", op, t, watch_calls, want);
				return 1;
			}
			watched += watch_calls;
			// a state that ran set one entity's nextthink: self's (STATE, the cycles) or a's (THINKTIME)
			const edict_t *const thinker = op == 87 ? PROG_TO_EDICT (((int *)m0.g)[a]) : PROG_TO_EDICT (G0->self);
			if (thinks_calls != (is_think (op) ? 1 : 0) || (is_think (op) && thinks_ed != thinker))
			{
				printf ("FAIL op %d trial %d: the edict index told of %d thinks (want %d)\n", op, t, thinks_calls,
						is_think (op) ? 1 : 0);
				return 1;
			}
			thinks += thinks_calls;
			think_stmts += is_think (op);
			checked++;
		}
	printf ("ok: %zu opcodes, %ld states agree bit for bit (%ld of them the same run-time error), %ld watched stores\n",
			sizeof (ops) / sizeof (ops[0]), checked + errors_both, errors_both, watched);
	printf ("thinks: %ld edict-index thinks for %ld states run of STATE, CSTATE, CWSTATE and THINKTIME\n", thinks,
			think_stmts);
	return 0;
}
