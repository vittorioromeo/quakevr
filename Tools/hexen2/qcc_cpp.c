// qcc_cpp.c -- Quake VR's C++ backend for FTEQCC (docs/vr-port/QC_TO_CPP.md). GPL-2.0-or-later, as FTEQCC.
//
// "-cppout <dir>" makes the compile also write the progs it just compiled as C++: one .cpp per QuakeC source file
// (its functions, in source order), qc_funcs.h (every function's declaration) and qc_table.cpp (the function table by
// progs index with the names, the field table, the progs hash the engine checks before it runs any of it).
//
// It works from the compiler's own statements (the same ones progs.dat gets, after every optimisation) with their
// symbols, so globals, locals, fields and functions keep their QuakeC names, and each line of QuakeC is a comment
// above its C++. Every statement becomes exactly what the engine's interpreter does for it (pr_exec.c), on the same
// memory (the VM's globals and edicts, through the macros of Quake/vr/qccpp/qccpp_rt.h): saves, MP and the engine's
// own reads of fields and globals see no difference, and vr_qc_cpp 0/1 can switch at any frame. Calls between
// QuakeC functions are direct C++ calls; builtins go through the engine's builtin table as the VM's calls do.
//
// Hooked into QCC_WriteData (qccmain.c, Tools/fteqcc/cpp.patch): QCC_CppGen_Maybe before the globals are written.
//
// Hexen II (Tools/hexen2/README.md): with -Th2 -Ffte32 it writes Hexen II progs too. Its opcodes (66-97, and 60 with
// Hexen II's frame time) become the macros of Tools/hexen2/rt/h2_rt.h; tests/ checks every one against uHexen2's
// interpreter. The output keeps the old runtime's form (the includes below, qccpp_h2.h included last): h2_merge.py
// rewrites it onto Quake/game's runtime, layout and tables, with h2_rt.h as Quake/game/h2/h2_rt.h.

#include "qcc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>

void QCC_CppGen_Maybe (const QCC_dstatement32_t *st, const dfunction_t *df);

static const QCC_dstatement32_t *cg_st;
static const dfunction_t *cg_df;
static char cg_dir[1024];
static int cg_errors;
static int cg_h2 (void);
static int cg_h2argc (int s);
static int cg_h2argkind (int s, int which);
static const char *cg_langname (void);
static int cg_fnnow; // the function being written (Hexen II's cycle states make it self's think)
static int cg_hassw; // it has a Hexen II switch (its value: the local qcpp_sw)
static int cg_nh2[105]; // the live statements of each Hexen II opcode written (the stats line)
static int cg_nh2args[3]; // Hexen II's call arguments from b and c: written, into a vector parameter, callee unknown
static void cg_h2argcheck (int s, int fn, int ak, int kind);
enum { K_F, K_I, K_V, K_ANY, K_ADDR, K_B }; // (K_ADDR: a folded ADDRESS, its arguments; K_B: a bool temp)
typedef struct cgbuf_s cgbuf_t;
static void cg_writefile (const char *name, const cgbuf_t *b);

// ---- small growable text buffer ----
struct cgbuf_s { char *p; size_t n, cap; };
static void cb_putn (cgbuf_t *b, const char *s, size_t n)
{
	if (b->n + n + 1 > b->cap)
	{
		size_t c = b->cap ? b->cap * 2 : 65536;
		while (c < b->n + n + 1)
			c *= 2;
		b->p = (char *)realloc (b->p, c);
		b->cap = c;
	}
	memcpy (b->p + b->n, s, n);
	b->n += n;
	b->p[b->n] = 0;
}
static void cb_puts (cgbuf_t *b, const char *s) { cb_putn (b, s, strlen (s)); }
static void cb_printf (cgbuf_t *b, const char *fmt, ...)
{
	char tmp[4096];
	va_list va;
	int n;
	va_start (va, fmt);
	n = vsnprintf (tmp, sizeof (tmp), fmt, va);
	va_end (va);
	if (n < 0)
		return;
	if ((size_t)n >= sizeof (tmp)) // (a long expression: printed again into a buffer its size)
	{
		char *big = (char *)malloc ((size_t)n + 1);
		va_start (va, fmt);
		vsnprintf (big, (size_t)n + 1, fmt, va);
		va_end (va);
		cb_putn (b, big, (size_t)n);
		free (big);
		return;
	}
	cb_putn (b, tmp, (size_t)n);
}

// ---- names ----
static const char *const cg_keywords[] = {
	"alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor", "bool", "break", "case", "catch", "char",
	"class", "compl", "concept", "const", "consteval", "constexpr", "constinit", "const_cast", "continue", "co_await",
	"co_return", "co_yield", "decltype", "default", "delete", "do", "double", "dynamic_cast", "else", "enum", "explicit",
	"export", "extern", "false", "float", "for", "friend", "goto", "if", "inline", "int", "long", "mutable", "namespace",
	"new", "noexcept", "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private", "protected", "public",
	"register", "reinterpret_cast", "requires", "return", "short", "signed", "sizeof", "static", "static_assert",
	"static_cast", "struct", "switch", "template", "this", "thread_local", "throw", "true", "try", "typedef", "typeid",
	"typename", "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
	"main", "NULL", "errno", "assert", "min", "max", "F", "I", "V", "qg", "vm", "g", "fld", "qc", "glm", "QI", "QF",
	"QV", "QSETV", "qdot", "qveq", "qvne", "qvnot", "v_", "e_", "p_",
	// the engine's lowercase macros (Quake/*.h: client state behind splitscreen seats, sockets...) and the C/Windows
	// headers' ones a QuakeC local may be called
	"cl", "cls", "cl_beams", "cl_dlights", "cl_entities", "cl_entityupdates", "cl_lightstyle", "cl_max_edicts",
	"cl_numvisedicts", "cl_static_entities", "cl_temp_entities", "cl_visedicts", "clc_bad", "clc_disconnect", "clc_move",
	"clc_nop", "clc_stringcmd", "closesocket", "countof", "h_errno", "hstrerror", "inet_ntoa", "ioctlsocket", "nanmask",
	"num_temp_entities", "offsetof", "paintedtime", "q_max", "q_min", "selectsocket", "snd_channels", "socketerror",
	"soundtime", "host_bigendian", "near", "far", "small", "hyper", "interface", "pascal", "cdecl", "stdin", "stdout",
	"stderr", "isnan", "isinf", "isfinite", "signbit", "fpclassify", "qcvm", "sv", "svs", "pr_global_struct", NULL};

// A usable name for a symbol, or 0 (temps, immediates, compiler-made names).
static int cg_named (const char *n)
{
	if (!n || !*n || !strcmp (n, "IMMEDIATE"))
		return 0;
	if (!((n[0] >= 'a' && n[0] <= 'z') || (n[0] >= 'A' && n[0] <= 'Z') || n[0] == '_'))
		return 0;
	if (!strncmp (n, "tmp", 3) || !strncmp (n, "temp", 4) || !strncmp (n, "<", 1))
		return 0;
	return 1;
}

static void cg_sanitize (const char *n, char *out, size_t outsz)
{
	size_t i = 0, j;
	for (; *n && i + 2 < outsz; n++)
	{
		char c = *n;
		out[i++] = ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') ? c : '_';
	}
	out[i] = 0;
	if (i && out[i - 1] == '_' && i >= 2 && out[i - 2] == '_')
		; // (double underscores are reserved in C++, but these names stay inside namespaces: harmless)
	for (j = 0; cg_keywords[j]; j++)
		if (!strcmp (out, cg_keywords[j]))
		{
			if (i + 2 < outsz)
				out[i] = '_', out[i + 1] = 0, i++;
			break;
		}
	// an ALL_CAPS name may be one of the engine's macros (MOVE_HITGIBS, TE_LIGHTNING2...): suffixed, as a keyword
	if (out[i ? i - 1 : 0] != '_' || !i)
	{
		int upper = 0, lower = 0;
		for (j = 0; j < i; j++)
			upper |= out[j] >= 'A' && out[j] <= 'Z', lower |= out[j] >= 'a' && out[j] <= 'z';
		if (upper && !lower && i + 2 < outsz)
			out[i] = '_', out[i + 1] = 0;
	}
}

// Name sets: one name per offset (the first name seen for it); another offset with a name already taken gets
// "<name>_<ofs>". Hashed both ways (offset -> entry, name -> taken): millions of operands look up here.
typedef struct { char *name; unsigned ofs; } cgname_t;
typedef struct { cgname_t *e; int n, cap; int *byofs, *byname; int hcap; } cgnames_t;

static unsigned cg_strhash (const char *s)
{
	unsigned h = 2166136261u;
	for (; *s; s++)
		h = (h ^ (unsigned char)*s) * 16777619u;
	return h;
}
static void cg_nameset_rehash (cgnames_t *s, int hcap)
{
	int i;
	free (s->byofs);
	free (s->byname);
	s->hcap = hcap;
	s->byofs = (int *)malloc (sizeof (int) * hcap);
	s->byname = (int *)malloc (sizeof (int) * hcap);
	memset (s->byofs, -1, sizeof (int) * hcap);
	memset (s->byname, -1, sizeof (int) * hcap);
	for (i = 0; i < s->n; i++)
	{
		unsigned h = (s->e[i].ofs * 2654435761u) & (hcap - 1);
		while (s->byofs[h] >= 0)
			h = (h + 1) & (hcap - 1);
		s->byofs[h] = i;
		h = cg_strhash (s->e[i].name) & (hcap - 1);
		while (s->byname[h] >= 0)
			h = (h + 1) & (hcap - 1);
		s->byname[h] = i;
	}
}
static int cg_nameset_taken (const cgnames_t *s, const char *name)
{
	unsigned h;
	if (!s->hcap)
		return 0;
	for (h = cg_strhash (name) & (s->hcap - 1); s->byname[h] >= 0; h = (h + 1) & (s->hcap - 1))
		if (!strcmp (s->e[s->byname[h]].name, name))
			return 1;
	return 0;
}

static const char *cg_nameset_get (cgnames_t *s, const char *raw, unsigned ofs)
{
	char base[256], cand[300];
	unsigned h;
	if (s->hcap)
		for (h = (ofs * 2654435761u) & (s->hcap - 1); s->byofs[h] >= 0; h = (h + 1) & (s->hcap - 1))
			if (s->e[s->byofs[h]].ofs == ofs)
				return s->e[s->byofs[h]].name;
	cg_sanitize (raw, base, sizeof (base));
	if (cg_nameset_taken (s, base))
		snprintf (cand, sizeof (cand), "%s_%u", base, ofs);
	else
		snprintf (cand, sizeof (cand), "%s", base);
	if (s->n == s->cap)
	{
		s->cap = s->cap ? s->cap * 2 : 64;
		s->e = (cgname_t *)realloc (s->e, sizeof (cgname_t) * s->cap);
	}
	s->e[s->n].name = strdup (cand);
	s->e[s->n].ofs = ofs;
	s->n++;
	if (s->n * 2 > s->hcap)
		cg_nameset_rehash (s, s->hcap ? s->hcap * 2 : 128);
	else
	{
		const int i = s->n - 1;
		for (h = (ofs * 2654435761u) & (s->hcap - 1); s->byofs[h] >= 0; h = (h + 1) & (s->hcap - 1))
			;
		s->byofs[h] = i;
		for (h = cg_strhash (cand) & (s->hcap - 1); s->byname[h] >= 0; h = (h + 1) & (s->hcap - 1))
			;
		s->byname[h] = i;
	}
	return s->e[s->n - 1].name;
}
static void cg_nameset_clear (cgnames_t *s)
{
	int i;
	for (i = 0; i < s->n; i++)
		free (s->e[i].name);
	s->n = 0;
	if (s->hcap)
	{
		memset (s->byofs, -1, sizeof (int) * s->hcap);
		memset (s->byname, -1, sizeof (int) * s->hcap);
	}
}

static char **cg_fname; // C++ name of each function (index), NULL for builtins
// typed signatures (step 1.8): a function with fixed parameters is a C++ function of them, returning its value
// (`float VR_AG_Walk (float yaw, float d)`); qct::name is its thunk for the function table (the engine's calls, the
// function values' calls: the parameters from OFS_PARM*). qcconv2: the value is returned in C++ only (the thunk leaves
// it in OFS_RETURN for the engine).
static unsigned char *cg_sig; // per function: typed
// per function: a void function with a `return x;` (FTEQCC's ArrayGet* are declared void and return the element):
// its returns keep the VM's OFS_RETURN copies (OP_DONE's too), and its callers read the value from there
static unsigned char *cg_voidret;
static signed char *cg_pk;	  // per function * 8: a parameter's kind (K_F, K_I, K_V)
static signed char *cg_rk;	  // per function: the return kind, or -1 (void)
static const char *const cg_ktype[6] = {"float", "int", "glm::vec3", "", "", "bool"};
static const char *fr_retread (void);
static void fr_parmname (cgbuf_t *b, int src);

// ---- source lines (each QuakeC line as a comment above its C++) ----
static char *cg_srcname, *cg_srcdata;
static char **cg_srclines;
static int cg_srcnum;

static void cg_loadsrc (const char *fname)
{
	FILE *f;
	long len;
	int i;
	if (cg_srcname && !strcmp (cg_srcname, fname))
		return;
	free (cg_srcname);
	free (cg_srcdata);
	free (cg_srclines);
	cg_srcname = strdup (fname);
	cg_srcdata = NULL;
	cg_srclines = NULL;
	cg_srcnum = 0;
	f = fopen (fname, "rb");
	if (!f)
		return;
	fseek (f, 0, SEEK_END);
	len = ftell (f);
	fseek (f, 0, SEEK_SET);
	cg_srcdata = (char *)malloc (len + 1);
	len = (long)fread (cg_srcdata, 1, len, f);
	cg_srcdata[len] = 0;
	fclose (f);
	for (i = 0; i < len; i++)
		if (cg_srcdata[i] == '\n')
			cg_srcnum++;
	cg_srclines = (char **)malloc (sizeof (char *) * (cg_srcnum + 2));
	cg_srcnum = 0;
	cg_srclines[cg_srcnum++] = cg_srcdata;
	for (i = 0; i < len; i++)
		if (cg_srcdata[i] == '\n')
		{
			cg_srcdata[i] = 0;
			cg_srclines[cg_srcnum++] = cg_srcdata + i + 1;
		}
}

static void cg_comment_text (cgbuf_t *b, const char *s, size_t maxlen)
{
	size_t n = 0, end;
	char c;
	while (*s == ' ' || *s == '\t')
		s++;
	end = strlen (s);
	while (end && (s[end - 1] == '\r' || s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\\'))
		end--;
	for (; n < end && n < maxlen; n++)
	{
		c = s[n];
		if ((unsigned char)c >= 0x80 || c < 0x20)
			c = c == '\t' ? ' ' : '.';
		if (c == '?' && n + 1 < end && s[n + 1] == '?')
			c = '.'; // no trigraph
		if (c == '*' && n + 1 < end && s[n + 1] == '/')
			c = '.';
		cb_putn (b, &c, 1);
	}
}

// ---- operands ----
static cgnames_t cg_gnames, cg_lnames, cg_fldnames, cg_bnames; // per file, per function, per file, per file
static cgbuf_t cg_ldecl; // the current function's local constants

static const QCC_sref_t *cg_sref (int s, int which)
{
	return which == 0 ? &statements[s].a : which == 1 ? &statements[s].b : &statements[s].c;
}
static unsigned cg_ofs (int s, int which)
{
	return which == 0 ? cg_st[s].a : which == 1 ? cg_st[s].b : cg_st[s].c;
}

// The offset expression of operand which of statement s ("g::time", "l_dist + 1", "1234").
static void cg_ofsexpr (cgbuf_t *b, int s, int which)
{
	const QCC_sref_t *r = cg_sref (s, which);
	unsigned ofs = cg_ofs (s, which);
	const QCC_def_t *d = r->sym;
	if (d && cg_named (d->name) && d->ofs + r->ofs == ofs)
	{
		const char *n;
		if (d->scope && !d->isstatic)
		{
			int before = cg_lnames.n;
			char tmp[300];
			snprintf (tmp, sizeof (tmp), "l_%s", d->name);
			n = cg_nameset_get (&cg_lnames, tmp, d->ofs);
			if (cg_lnames.n != before)
				cb_printf (&cg_ldecl, "\tconstexpr int %s = %u;\n", n, d->ofs);
			cb_puts (b, n);
		}
		else
		{
			n = cg_nameset_get (&cg_gnames, d->name, d->ofs);
			cb_printf (b, "g::%s", n);
		}
		if (r->ofs)
			cb_printf (b, " + %u", r->ofs);
		return;
	}
	cb_printf (b, "%u", ofs);
}

static int cg_is_immediate (int s, int which)
{
	const QCC_sref_t *r = cg_sref (s, which);
	return r->sym && r->sym->name && !strcmp (r->sym->name, "IMMEDIATE");
}

// A float literal that is exactly the bits of v, or 0 if there is none (NaN, infinity).
static int cg_floatlit (float v, char *out, size_t outsz)
{
	unsigned bits, bits2;
	float back;
	memcpy (&bits, &v, 4);
	if (!isfinite (v))
		return 0;
	snprintf (out, outsz, "%.9g", v);
	back = strtof (out, NULL);
	memcpy (&bits2, &back, 4);
	if (bits != bits2)
		return 0;
	if (!strchr (out, '.') && !strchr (out, 'e') && !strchr (out, 'E'))
		strncat (out, ".0", outsz - strlen (out) - 1);
	strncat (out, "f", outsz - strlen (out) - 1);
	return 1;
}

// A float operand as an rvalue or lvalue: "F(g::time)", or a literal for an immediate read.
static void cg_f (cgbuf_t *b, int s, int which, int rvalue)
{
	char lit[64];
	if (rvalue && cg_is_immediate (s, which))
	{
		float v = qcc_pr_globals[cg_ofs (s, which)]._float;
		if (cg_floatlit (v, lit, sizeof (lit)))
		{
			cb_puts (b, lit);
			return;
		}
	}
	cb_puts (b, "F(");
	cg_ofsexpr (b, s, which);
	cb_puts (b, ")");
}
static void cg_i (cgbuf_t *b, int s, int which)
{
	cb_puts (b, "I(");
	cg_ofsexpr (b, s, which);
	cb_puts (b, ")");
}

// A field operand (OP_LOAD_*/OP_ADDRESS's b): the field's offset as a constant when the global is the field's def.
static void cg_field_ak (cgbuf_t *b, int s, int which)
{
	const QCC_sref_t *r = cg_sref (s, which);
	const QCC_def_t *d = r->sym;
	unsigned ofs = cg_ofs (s, which);
	if (d && d->constant && cg_named (d->name) && d->type && d->type->type == ev_field && !r->ofs && d->ofs == ofs)
	{
		const char *n = cg_nameset_get (&cg_fldnames, d->name, (unsigned)qcc_pr_globals[ofs]._int);
		cb_printf (b, "fld::%s", n);
		return;
	}
	cg_i (b, s, which);
}
static void cg_field (cgbuf_t *b, int s) { cg_field_ak (b, s, 1); }

// A comment showing an immediate string or vector (the C++ reads it from the globals, as the VM does).
static int fr_on;
static void cg_immcomment (cgbuf_t *b, int s, int which, int op)
{
	unsigned ofs = cg_ofs (s, which);
	if (!cg_is_immediate (s, which) || fr_on)
		return;
	if (op == 12 || op == 17 || op == 33 || op == 39 || op == 46)
	{
		int so = qcc_pr_globals[ofs].string;
		if (so > 0 && so < strofs)
		{
			cb_puts (b, " // \"");
			cg_comment_text (b, strings + so, 60);
			cb_puts (b, "\"");
		}
	}
	else if (op == 7 || op == 9 || op == 11 || op == 16 || op == 32 || op == 38 || op == 45)
		cb_printf (b, " // '%g %g %g'", qcc_pr_globals[ofs]._float, qcc_pr_globals[ofs + 1]._float,
				   qcc_pr_globals[ofs + 2]._float);
}

static unsigned char *cg_gwritten; // per global slot: some statement writes it (mem_build)

// The function a constant call operand names, or -1.
static int cg_callee (int s)
{
	const QCC_sref_t *r = cg_sref (s, 0);
	const QCC_def_t *d = r->sym;
	unsigned ofs = cg_ofs (s, 0);
	int fn;
	if (cg_gwritten && ofs >= RESERVED_OFS && ofs < numpr_globals && !cg_gwritten[ofs] && !cg_is_immediate (s, 0) &&
		(!d || !d->scope || d->isstatic))
	{
		// a function global nothing writes (a builtin declared `= #0`: the VM calls the function it holds; saves keep
		// no function globals): that function
		fn = qcc_pr_globals[ofs].function;
		if (fn > 0 && fn < numfunctions)
			return fn;
	}
	if (!d || !d->constant || !d->type || d->type->type != ev_function || r->ofs || d->ofs != ofs)
		return -1;
	if (d->scope && !d->isstatic)
		return -1;
	fn = qcc_pr_globals[ofs].function;
	if (fn <= 0 || fn >= numfunctions)
		return -1;
	return fn;
}

static const char *cg_fnname (int fn)
{
	// (builtins have no name in the progs' function table with -O3: the compiler's own name then)
	const char *n = strings + cg_df[fn].s_name;
	return *n || !functions[fn].name ? n : functions[fn].name;
}

// ---- one statement ----
static void cg_statement (cgbuf_t *b, int s)
{
	const int op = (int)cg_st[s].op;
	const char *const binf[] = {NULL, "*", NULL, NULL, NULL, "/", "+", NULL, "-"};
	cb_puts (b, "\t");
	switch (op)
	{
	case 1: case 5: case 6: case 8: // MUL_F DIV_F ADD_F SUB_F
		cg_f (b, s, 2, 0); cb_puts (b, " = "); cg_f (b, s, 0, 1); cb_printf (b, " %s ", binf[op]); cg_f (b, s, 1, 1);
		cb_puts (b, ";");
		break;
	case 2: // MUL_V (dot)
		cg_f (b, s, 2, 0); cb_puts (b, " = QCPP_DOT("); cg_ofsexpr (b, s, 0); cb_puts (b, ", "); cg_ofsexpr (b, s, 1);
		cb_puts (b, ");");
		break;
	case 3: case 4: case 7: case 9: // MUL_FV MUL_VF ADD_V SUB_V
		cb_puts (b, op == 3 ? "QCPP_MULFV(" : op == 4 ? "QCPP_MULVF(" : op == 7 ? "QCPP_VADD(" : "QCPP_VSUB(");
		cg_ofsexpr (b, s, 2); cb_puts (b, ", "); cg_ofsexpr (b, s, 0); cb_puts (b, ", "); cg_ofsexpr (b, s, 1);
		cb_puts (b, ");");
		break;
	case 10: case 15: case 20: case 21: case 22: case 23: case 62: case 63: // EQ_F NE_F LE GE LT GT AND OR
	{
		const char *o = op == 10 ? "==" : op == 15 ? "!=" : op == 20 ? "<=" : op == 21 ? ">=" : op == 22 ? "<" :
						op == 23 ? ">" : op == 62 ? "&&" : "||";
		cg_f (b, s, 2, 0); cb_puts (b, " = "); cg_f (b, s, 0, 1); cb_printf (b, " %s ", o); cg_f (b, s, 1, 1);
		cb_puts (b, ";");
		break;
	}
	case 11: case 16: case 12: case 17: // EQ_V NE_V EQ_S NE_S
		cg_f (b, s, 2, 0);
		cb_puts (b, op == 11 ? " = QCPP_VEQ(" : op == 16 ? " = QCPP_VNE(" : op == 12 ? " = QCPP_SEQ(" : " = QCPP_SNE(");
		if (op == 11 || op == 16)
		{
			cg_ofsexpr (b, s, 0); cb_puts (b, ", "); cg_ofsexpr (b, s, 1);
		}
		else
		{
			cg_i (b, s, 0); cb_puts (b, ", "); cg_i (b, s, 1);
		}
		cb_puts (b, ");");
		cg_immcomment (b, s, 0, op);
		cg_immcomment (b, s, 1, op);
		break;
	case 13: case 14: case 18: case 19: // EQ_E EQ_FNC NE_E NE_FNC
		cg_f (b, s, 2, 0); cb_puts (b, " = "); cg_i (b, s, 0); cb_puts (b, op <= 14 ? " == " : " != "); cg_i (b, s, 1);
		cb_puts (b, ";");
		break;
	case 24: case 26: case 27: case 28: case 29: // LOAD_F LOAD_S LOAD_ENT LOAD_FLD LOAD_FNC
		cg_i (b, s, 2); cb_puts (b, " = QCPP_LOAD("); cg_i (b, s, 0); cb_puts (b, ", "); cg_field (b, s); cb_puts (b, ");");
		break;
	case 25: // LOAD_V
		cb_puts (b, "QCPP_LOADV("); cg_ofsexpr (b, s, 2); cb_puts (b, ", "); cg_i (b, s, 0); cb_puts (b, ", ");
		cg_field (b, s); cb_puts (b, ");");
		break;
	case 30: // ADDRESS
		cg_i (b, s, 2); cb_puts (b, " = QCPP_ADDRESS("); cg_i (b, s, 0); cb_puts (b, ", "); cg_field (b, s);
		cb_printf (b, ", %d);", s);
		break;
	case 31: case 33: case 34: case 35: case 36: // STORE_F STORE_S STORE_ENT STORE_FLD STORE_FNC (bit copies)
	{
		char lit[64];
		if (op == 31 && cg_is_immediate (s, 0) && cg_floatlit (qcc_pr_globals[cg_st[s].a]._float, lit, sizeof (lit)))
		{
			cg_f (b, s, 1, 0); cb_printf (b, " = %s;", lit);
		}
		else
		{
			cg_i (b, s, 1); cb_puts (b, " = "); cg_i (b, s, 0); cb_puts (b, ";");
		}
		cg_immcomment (b, s, 0, op);
		break;
	}
	case 32: // STORE_V
		cb_puts (b, "QCPP_VSTORE("); cg_ofsexpr (b, s, 1); cb_puts (b, ", "); cg_ofsexpr (b, s, 0); cb_puts (b, ");");
		cg_immcomment (b, s, 0, op);
		break;
	case 37: case 39: case 40: case 41: case 42: // STOREP_*
		cb_puts (b, "QCPP_STOREP("); cg_i (b, s, 1); cb_puts (b, ", "); cg_i (b, s, 0); cb_puts (b, ");");
		cg_immcomment (b, s, 0, op);
		break;
	case 38: // STOREP_V
		cb_puts (b, "QCPP_STOREPV("); cg_i (b, s, 1); cb_puts (b, ", "); cg_ofsexpr (b, s, 0); cb_puts (b, ");");
		cg_immcomment (b, s, 0, op);
		break;
	case 0: case 43: // DONE RETURN
		cb_puts (b, "QCPP_RETURN("); cg_ofsexpr (b, s, 0); cb_printf (b, ", %d); return%s;", s, fr_retread ());
		break;
	case 44: // NOT_F
		cg_f (b, s, 2, 0); cb_puts (b, " = !"); cg_f (b, s, 0, 1); cb_puts (b, ";");
		break;
	case 45: // NOT_V
		cg_f (b, s, 2, 0); cb_puts (b, " = QCPP_VNOT("); cg_ofsexpr (b, s, 0); cb_puts (b, ");");
		break;
	case 46: case 47: case 48: // NOT_S NOT_ENT NOT_FNC
		cg_f (b, s, 2, 0); cb_puts (b, op == 46 ? " = QCPP_SNOT(" : op == 47 ? " = QCPP_ENOT(" : " = !(");
		cg_i (b, s, 0); cb_puts (b, ");");
		cg_immcomment (b, s, 0, op);
		break;
	case 49: case 50: // IF IFNOT (on the bits, as the VM)
		cb_puts (b, op == 49 ? "if (" : "if (!"); cg_i (b, s, 0); cb_printf (b, ") goto s%d;", s + (int)cg_st[s].b);
		break;
	case 61: // GOTO
		cb_printf (b, "goto s%d;", s + (int)cg_st[s].a);
		break;
	case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: // CALL0-8
	{
		const int fn = cg_callee (s);
		int ak;
		for (ak = cg_h2argc (s) >= 2 ? 2 : cg_h2argc (s); ak >= 1; ak--)
		{
			// Hexen II: the first arguments from c then b, as the VM copies them; each a typed store of its own width
			const int kind = cg_h2argkind (s, ak);
			cg_h2argcheck (s, fn, ak, kind);
			if (kind == K_V)
			{
				cb_printf (b, "QSETV(OFS_PARM%d, QV(", ak - 1); cg_ofsexpr (b, s, ak); cb_puts (b, ")); ");
			}
			else if (kind == K_F)
			{
				cb_printf (b, "F(OFS_PARM%d) = ", ak - 1); cg_f (b, s, ak, 1); cb_puts (b, "; ");
			}
			else
			{
				cb_printf (b, "I(OFS_PARM%d) = ", ak - 1);
				cg_field_ak (b, s, ak);
				cb_puts (b, "; ");
			}
		}
		if (fn > 0 && cg_df[fn].first_statement <= 0)
			cb_printf (b, "QCPP_BUILTIN(%d, %d, %d); // %s", s, op - 51, fn, cg_fnname (fn));
		else if (fn > 0 && cg_fname[fn])
			cb_printf (b, "QCPP_CALL(%d, %d, %s::%s);", s, op - 51, cg_sig[fn] ? "qct" : "qc", cg_fname[fn]);
		else
		{
			cb_printf (b, "QCPP_CALLD(%d, %d, ", s, op - 51); cg_i (b, s, 0); cb_puts (b, ");");
		}
		break;
	}
	case 60: // STATE (Hexen II's: its fields' offsets, HX_FRAME_TIME)
		cb_puts (b, cg_h2 () ? "QCPP_H2_STATE(" : "QCPP_STATE("); cg_f (b, s, 0, 1); cb_puts (b, ", "); cg_i (b, s, 1);
		cb_puts (b, ");");
		break;
	// Hexen II (uHexen2's pr_exec.c; the macros: Tools/hexen2/rt/h2_rt.h)
	case 66: case 70: case 72: case 76: // MULSTORE_F DIVSTORE_F ADDSTORE_F SUBSTORE_F: b op= a
		cg_f (b, s, 1, 0); cb_printf (b, " %s= ", op == 66 ? "*" : op == 70 ? "/" : op == 72 ? "+" : "-"); cg_f (b, s, 0, 1);
		cb_puts (b, ";");
		break;
	case 67: case 73: case 77: // MULSTORE_VF ADDSTORE_V SUBSTORE_V (by offset: the VM's component order)
		cb_puts (b, op == 67 ? "QCPP_H2_MULSTORE_VF(" : op == 73 ? "QCPP_H2_ADDSTORE_V(" : "QCPP_H2_SUBSTORE_V(");
		cg_ofsexpr (b, s, 1); cb_puts (b, ", "); cg_ofsexpr (b, s, 0); cb_puts (b, ");");
		break;
	case 88: case 90: // BITSETSTORE_F BITCLRSTORE_F
		cg_f (b, s, 1, 0); cb_puts (b, " = (float)((int)"); cg_f (b, s, 1, 1); cb_puts (b, op == 88 ? " | (int)" : " & ~(int)");
		cg_f (b, s, 0, 1); cb_puts (b, ");");
		break;
	case 68: case 71: case 74: case 78: // MULSTOREP_F DIVSTOREP_F ADDSTOREP_F SUBSTOREP_F: c = (e.f op= a)
		cg_f (b, s, 2, 0);
		cb_puts (b, op == 68 ? " = QCPP_H2_MULSTOREP_F(" : op == 71 ? " = QCPP_H2_DIVSTOREP_F(" : op == 74 ? " = QCPP_H2_ADDSTOREP_F(" : " = QCPP_H2_SUBSTOREP_F(");
		cg_i (b, s, 1); cb_puts (b, ", "); cg_f (b, s, 0, 1); cb_puts (b, ");");
		break;
	case 69: case 75: case 79: // MULSTOREP_VF ADDSTOREP_V SUBSTOREP_V (by offset: the VM's component order)
		cb_puts (b, op == 69 ? "QCPP_H2_MULSTOREP_VO(" : op == 75 ? "QCPP_H2_ADDSTOREP_VO(" : "QCPP_H2_SUBSTOREP_VO(");
		cg_ofsexpr (b, s, 2); cb_puts (b, ", "); cg_i (b, s, 1); cb_puts (b, ", "); cg_ofsexpr (b, s, 0); cb_puts (b, ");");
		break;
	case 80: case 82: case 83: case 84: // FETCH_GBL_F/S/E/FNC: c = a[b]
		if (op == 80)
			cg_f (b, s, 2, 0), cb_printf (b, " = QCPP_H2_FETCH_GBL_F(%u, ", cg_ofs (s, 0));
		else
			cg_i (b, s, 2), cb_printf (b, " = QCPP_H2_FETCH_GBL_I(%u, ", cg_ofs (s, 0));
		cg_f (b, s, 1, 1); cb_printf (b, ", %d);", s);
		break;
	case 81: // FETCH_GBL_V (by offset: the VM's component order)
		cb_puts (b, "QCPP_H2_FETCH_GBL_VO("); cg_ofsexpr (b, s, 2); cb_printf (b, ", %u, ", cg_ofs (s, 0));
		cg_f (b, s, 1, 1); cb_printf (b, ", %d);", s);
		break;
	case 85: case 86: // CSTATE CWSTATE (self's think: this function)
		cb_puts (b, op == 85 ? "QCPP_H2_CSTATE(" : "QCPP_H2_CWSTATE("); cg_f (b, s, 0, 1); cb_puts (b, ", "); cg_f (b, s, 1, 1);
		cb_printf (b, ", %d);", cg_fnnow);
		break;
	case 87: // THINKTIME
		cb_puts (b, "QCPP_H2_THINKTIME("); cg_i (b, s, 0); cb_puts (b, ", "); cg_f (b, s, 1, 1); cb_printf (b, ", %d);", s);
		break;
	case 89: case 91: // BITSETSTOREP_F BITCLRSTOREP_F (no c)
		cb_puts (b, op == 89 ? "QCPP_H2_BITSETSTOREP_F(" : "QCPP_H2_BITCLRSTOREP_F("); cg_i (b, s, 1); cb_puts (b, ", ");
		cg_f (b, s, 0, 1); cb_puts (b, ");");
		break;
	case 92: cb_puts (b, "F(OFS_RETURN) = QCPP_H2_RAND0();"); break; // RAND*: OFS_RETURN, whatever c names
	case 93: cb_puts (b, "F(OFS_RETURN) = QCPP_H2_RAND1("); cg_f (b, s, 0, 1); cb_puts (b, ");"); break;
	case 94:
		cb_puts (b, "F(OFS_RETURN) = QCPP_H2_RAND2("); cg_f (b, s, 0, 1); cb_puts (b, ", "); cg_f (b, s, 1, 1); cb_puts (b, ");");
		break;
	case 95: cb_puts (b, "QCPP_H2_VSET(OFS_RETURN, QCPP_H2_RANDV0());"); break;
	case 96: cb_puts (b, "QCPP_H2_VSET(OFS_RETURN, QCPP_H2_RANDV1(QCPP_H2_V("); cg_ofsexpr (b, s, 0); cb_puts (b, ")));"); break;
	case 97:
		cb_puts (b, "QCPP_H2_VSET(OFS_RETURN, QCPP_H2_RANDV2(QCPP_H2_V("); cg_ofsexpr (b, s, 0); cb_puts (b, "), QCPP_H2_V(");
		cg_ofsexpr (b, s, 1); cb_puts (b, ")));");
		break;
	case 98: // SWITCH_F: its value (the VM's switch register), then its case table
		cb_puts (b, "qcpp_sw = "); cg_f (b, s, 0, 1); cb_printf (b, "; goto s%d;", s + (int)cg_st[s].b);
		break;
	case 103: // CASE (the float switch's: the only one Hexen II runs)
		cb_puts (b, "if (qcpp_sw == "); cg_f (b, s, 0, 1); cb_printf (b, ") goto s%d;", s + (int)cg_st[s].b);
		break;
	case 104: // CASERANGE
		cb_puts (b, "if (qcpp_sw >= "); cg_f (b, s, 0, 1); cb_puts (b, " && qcpp_sw <= "); cg_f (b, s, 1, 1);
		cb_printf (b, ") goto s%d;", s + (int)cg_st[s].c);
		break;
	case 64: case 65: // BITAND BITOR (memory operands: no compile-time float-to-int folding)
		cb_puts (b, "F("); cg_ofsexpr (b, s, 2); cb_puts (b, ") = (float)((int)F("); cg_ofsexpr (b, s, 0);
		cb_puts (b, op == 64 ? ") & (int)F(" : ") | (int)F("); cg_ofsexpr (b, s, 1); cb_puts (b, "));");
		break;
	default:
		externs->Printf ("qcc_cpp: statement %d: opcode %d has no C++ form\n", s, op);
		cg_errors++;
		cb_printf (b, "#error \"opcode %d\"", op);
	}
	cb_puts (b, "\n");
}

enum { CG_TARGET = 1, CG_LIVE = 2 }; // (cg_function's per-statement flags)
static int cg_isjump (int op) { return op == 49 || op == 50 || op == 61 || op == 98 || op == 103 || op == 104; }
// A statement's successors (next[], the jump's last; *jumpk: the jump's index, -1 none). Hexen II's switch: SWITCH_F
// (98) jumps (b) to its case table, CASE (103, b) and CASERANGE (104, c) jump on a match or fall through to the next.
static int cg_next (int s, int next[2], int *jumpk)
{
	const int op = (int)cg_st[s].op;
	int nn = 0, jk = -1;
	if (op == 49 || op == 50 || op == 103)
		next[nn++] = s + 1, jk = nn, next[nn++] = s + (int)cg_st[s].b;
	else if (op == 104)
		next[nn++] = s + 1, jk = nn, next[nn++] = s + (int)cg_st[s].c;
	else if (op == 61)
		jk = nn, next[nn++] = s + (int)cg_st[s].a;
	else if (op == 98)
		jk = nn, next[nn++] = s + (int)cg_st[s].b;
	else if (op != 0 && op != 43)
		next[nn++] = s + 1;
	if (jumpk)
		*jumpk = jk;
	return nn;
}
static int cg_endsblock (int op) { return cg_isjump (op) || (op >= 51 && op <= 59) || op == 0 || op == 43; }

// ---- frame mode (QC_TO_CPP.md 6, step 1.3): a function's locals, parameters and temps as C++ locals ----
//
// The VM keeps a function's locals (its parameters, named locals and locked temps: [parm_start, +locals)) in global
// slots, saved on entry and put back on exit, and its other temps in a global temp area that no call keeps (FTEQCC
// locks a temp that lives across a call into the locals). So within one call a frame slot is the function's own:
// it becomes a C++ local, the parameters are copied in from OFS_PARM* at entry (as PR_EnterFunction does) and the
// locals stack goes. A slot some path reads before writing it (FTEQCC gives such a function private locals) starts
// with its global slot's value, which is what the VM reads there (nothing writes it in C++ mode). Slots read or
// written as a vector (3 at a time) are one glm::vec3. A function whose slots fit none of this keeps the global
// slots (counted in the generator's last line).
typedef struct
{
	char *name;
	int kind, base, n; // K_F/K_I: one slot; K_V: three
	int read;		   // some statement reads it
	int init;		   // 1: some slot is read before written on a path (initialised from the global slots)
	int temp;		   // a compiler temp (t0, v0...), not a QuakeC local
	int rused, wused;  // read / written by name in the C++ (not every read and write: folds)
} cgvar_t;
typedef struct { signed char w, rw, kind; } fracc_t; // an operand's access: width in slots, 1 read / 2 write, K_*

static int fr_fn, fr_ps, fr_nl, fr_epoch, fr_nfunc, fr_nfallback, fr_ninit;
static int *fr_stamp, *fr_var, *fr_vbase, *fr_idx; // per global slot (valid when fr_stamp == fr_epoch)
static unsigned char *fr_comp, *fr_flag;			// component in its var; read-before-write flag
static const QCC_def_t **fr_def;					// the named local def at the slot
static int *fr_slots, fr_nslots;					// this function's frame slots (index -> slot)
static cgvar_t *fr_vars;
static int fr_nvars, fr_capvars;
static cgnames_t fr_names;
static unsigned char *fr_keep; // per function: another function reaches one of its locals by its slot (QCC_CppGen_Maybe)

static void fr_access_op (int op, int retw, fracc_t a[3])
{
	static const fracc_t none = {0, 0, 0};
#define FR(i, w_, rw_, k_) (a[i].w = (w_), a[i].rw = (rw_), a[i].kind = (k_))
	a[0] = a[1] = a[2] = none;
	switch (op)
	{
	case 1: case 5: case 6: case 8: case 10: case 15: case 20: case 21: case 22: case 23: case 62: case 63: case 64: case 65:
		FR (0, 1, 1, K_F); FR (1, 1, 1, K_F); FR (2, 1, 2, K_F); break;
	case 2: FR (0, 3, 1, K_V); FR (1, 3, 1, K_V); FR (2, 1, 2, K_F); break;
	case 3: FR (0, 1, 1, K_F); FR (1, 3, 1, K_V); FR (2, 3, 2, K_V); break;
	case 4: FR (0, 3, 1, K_V); FR (1, 1, 1, K_F); FR (2, 3, 2, K_V); break;
	case 7: case 9: FR (0, 3, 1, K_V); FR (1, 3, 1, K_V); FR (2, 3, 2, K_V); break;
	case 11: case 16: FR (0, 3, 1, K_V); FR (1, 3, 1, K_V); FR (2, 1, 2, K_F); break;
	case 12: case 17: case 13: case 14: case 18: case 19: case 24:
		FR (0, 1, 1, K_I); FR (1, 1, 1, K_I); FR (2, 1, 2, K_F); break;
	case 26: case 27: case 28: case 29: case 30: FR (0, 1, 1, K_I); FR (1, 1, 1, K_I); FR (2, 1, 2, K_I); break;
	case 25: FR (0, 1, 1, K_I); FR (1, 1, 1, K_I); FR (2, 3, 2, K_V); break;
	case 31: FR (0, 1, 1, K_F); FR (1, 1, 2, K_F); break;
	case 33: case 34: case 35: case 36: FR (0, 1, 1, K_I); FR (1, 1, 2, K_I); break;
	case 32: FR (0, 3, 1, K_V); FR (1, 3, 2, K_V); break;
	case 37: FR (0, 1, 1, K_F); FR (1, 1, 1, K_I); break;
	case 39: case 40: case 41: case 42: FR (0, 1, 1, K_I); FR (1, 1, 1, K_I); break;
	case 38: FR (0, 3, 1, K_V); FR (1, 1, 1, K_I); break;
	case 0: case 43: FR (0, retw, 1, K_ANY); break;
	case 44: FR (0, 1, 1, K_F); FR (2, 1, 2, K_F); break;
	case 45: FR (0, 3, 1, K_V); FR (2, 1, 2, K_F); break;
	case 46: case 47: case 48: FR (0, 1, 1, K_I); FR (2, 1, 2, K_F); break;
	case 49: case 50: FR (0, 1, 1, K_ANY); break;
	case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: FR (0, 1, 1, K_I); break;
	case 60: FR (0, 1, 1, K_F); FR (1, 1, 1, K_I); break;
	// Hexen II (uHexen2's pr_exec.c). The entity field a pointer store changes and RAND's OFS_RETURN are no operand:
	// fr_h2side keeps every fold and parameter window from crossing them. The read-modify-write stores (b op= a)
	// read and write b: a function where b is a frame slot keeps the global slots (fr_build), so b is read here.
	case 66: case 70: case 72: case 76: case 88: case 90: FR (0, 1, 1, K_F); FR (1, 1, 1, K_F); break;
	case 67: FR (0, 1, 1, K_F); FR (1, 3, 1, K_V); break;
	case 73: case 77: FR (0, 3, 1, K_V); FR (1, 3, 1, K_V); break;
	case 68: case 71: case 74: case 78: FR (0, 1, 1, K_F); FR (1, 1, 1, K_I); FR (2, 1, 2, K_F); break;
	case 69: FR (0, 1, 1, K_F); FR (1, 1, 1, K_I); FR (2, 3, 2, K_V); break;
	case 75: case 79: FR (0, 3, 1, K_V); FR (1, 1, 1, K_I); FR (2, 3, 2, K_V); break;
	case 80: case 82: case 83: case 84: FR (1, 1, 1, K_F); FR (2, 1, 2, op == 80 ? K_F : K_I); break; // (a: the array's base, by offset)
	case 81: FR (1, 1, 1, K_F); FR (2, 3, 2, K_V); break;
	case 85: case 86: FR (0, 1, 1, K_F); FR (1, 1, 1, K_F); break;
	case 87: FR (0, 1, 1, K_I); FR (1, 1, 1, K_F); break;
	case 89: case 91: FR (0, 1, 1, K_F); FR (1, 1, 1, K_I); break;
	case 93: FR (0, 1, 1, K_F); break;
	case 94: FR (0, 1, 1, K_F); FR (1, 1, 1, K_F); break;
	case 96: FR (0, 3, 1, K_V); break;
	case 97: FR (0, 3, 1, K_V); FR (1, 3, 1, K_V); break;
	case 98: case 103: FR (0, 1, 1, K_F); break; // SWITCH_F CASE
	case 104: FR (0, 1, 1, K_F); FR (1, 1, 1, K_F); break; // CASERANGE
	default: break;
	}
#undef FR
}

// Hexen II's calls pass their first two arguments in b and c (FTEQCC's OP_CALLnH, written as CALLn), which the VM
// copies to OFS_PARM1 then OFS_PARM0, three slots each, before the call (uHexen2's pr_exec.c). The argument's kind
// and width: its type.
static int cg_h2argkind (int s, int which)
{
	const QCC_sref_t *r = cg_sref (s, which);
	const QCC_type_t *t = r->cast;
	if (!t)
		return K_F;
	return t->type == ev_vector ? K_V : t->type == ev_float ? K_F : K_I;
}
static int cg_h2argc (int s)
{
	const int op = (int)cg_st[s].op;
	return cg_h2 () && op >= 52 && op <= 59 ? op - 51 : 0;
}
// A Hexen II call argument written as a store of its own width, where the VM copies three slots: right unless the
// callee's parameter is a vector (then it reads the two slots past a scalar). Counted for the stats line (translate_h2.sh
// fails on one); so is a callee whose parameters are unknown (a function value of no function type).
static void cg_h2argcheck (int s, int fn, int ak, int kind)
{
	const QCC_sref_t *r = cg_sref (s, 0);
	const QCC_type_t *ft = fn > 0 ? functions[fn].type : r->cast ? r->cast : r->sym ? r->sym->type : NULL;
	cg_nh2args[0]++;
	if (!ft || ft->type != ev_function)
		cg_nh2args[2]++;
	else if (kind != K_V && (unsigned)(ak - 1) < ft->num_parms && ft->params[ak - 1].type &&
			 ft->params[ak - 1].type->type == ev_vector)
		cg_nh2args[1]++;
}
// A statement's operand accesses (fr_access_op's, and a Hexen II call's arguments).
static void fr_access (int s, int retw, fracc_t a[3])
{
	const int n = cg_h2argc (s);
	int k;
	fr_access_op ((int)cg_st[s].op, retw, a);
	for (k = 1; k <= 2 && k <= n; k++)
	{
		const int kind = cg_h2argkind (s, k);
		a[k].w = (signed char)(kind == K_V ? 3 : 1), a[k].rw = 1, a[k].kind = (signed char)kind;
	}
}

// Hexen II's statements with an effect no operand names: a pointer store's entity field, a cycle state's or
// THINKTIME's fields (frame, weaponframe, think, nextthink) and cycle_wrapped, RAND's OFS_RETURN (and rand()'s
// sequence). A fold or a parameter store never moves across one.
static int fr_h2side (int op) { return (op >= 66 && op <= 79) || (op >= 85 && op <= 97); }
// The read-modify-write stores (b op= a, no c).
static int fr_h2rmw (int op) { return op == 66 || op == 67 || op == 70 || op == 72 || op == 73 || op == 76 || op == 77 || op == 88 || op == 90; }
static int cg_h2 (void) { return qcc_targetformat_ishexen2 (); }
static const char *cg_langname (void) { return cg_h2 () ? "Hexen II's HexenC" : "Quake VR's QuakeC"; }

// The width the function's return copies from a frame operand (its declared return type; a void function's
// `return x` copies one).
static int fr_retw (int fn)
{
	const QCC_type_t *t = functions[fn].type;
	if (t && t->aux_type && t->aux_type->type == ev_vector)
		return 3;
	return 1;
}

static int fr_isframe (unsigned slot) { return fr_stamp[slot] == fr_epoch; }
// The kind of the function's return value (K_F: a float; K_I: an entity, string, function...).
static int fr_retkind (int fn)
{
	const QCC_type_t *t = functions[fn].type;
	return t && t->aux_type && t->aux_type->type != ev_float && t->aux_type->type != ev_vector ? K_I : K_F;
}

// The named local def an operand names at its slot (scoped, not static, a QuakeC name), or NULL.
static const QCC_def_t *fr_opdef (int s, int which)
{
	const QCC_sref_t *r = cg_sref (s, which);
	const QCC_def_t *d = r->sym;
	if (!d || !cg_named (d->name) || !strncmp (d->name, "locked_", 7) || !d->scope || d->isstatic)
		return NULL;
	if (d->ofs + r->ofs != cg_ofs (s, which))
		return NULL;
	return d;
}

// Builds the frame of function fn over its live statements: 1, or 0 when it does not fit (the global slots stay).
static int fr_build (int fn, int first, int end, const unsigned char *label)
{
	const int retw = fr_retw (fn);
	int s, k, i, nw, changed;
	unsigned *bits, *in;
	fracc_t acc[3];

	fr_epoch++;
	fr_fn = fn;
	fr_ps = (int)cg_df[fn].parm_start;
	fr_nl = cg_df[fn].locals;
	fr_nslots = 0;
	fr_nvars = 0;
	cg_nameset_clear (&fr_names);
	// 1. the frame slots: the locals region, and every slot an operand names through a temp
#define FR_ADD(sl)                                                                       \
	do                                                                                   \
	{                                                                                    \
		const unsigned sl_ = (sl);                                                       \
		if (sl_ < numpr_globals && fr_stamp[sl_] != fr_epoch)                            \
		{                                                                                \
			fr_stamp[sl_] = fr_epoch;                                                    \
			fr_vbase[sl_] = -1;                                                          \
			fr_var[sl_] = -1;                                                            \
			fr_def[sl_] = NULL;                                                          \
			fr_flag[sl_] = 0;                                                            \
			fr_idx[sl_] = fr_nslots;                                                     \
			fr_slots[fr_nslots++] = (int)sl_;                                            \
		}                                                                                \
	} while (0)
	if (fr_keep[fn])
		return 0; // (a local array another function reaches by its slots, FTEQCC's ArrayGet/ArraySet: the VM's frame)
	for (k = 0; k < fr_nl; k++)
		FR_ADD ((unsigned)(fr_ps + k));
	for (s = first; s < end; s++)
	{
		if (!(label[s] & CG_LIVE))
			continue;
		fr_access (s, retw, acc);
		for (k = 0; k < 3; k++)
		{
			const QCC_sref_t *r = cg_sref (s, k);
			if (acc[k].w && r->sym && r->sym->temp)
				for (i = 0; i < acc[k].w; i++)
					FR_ADD (cg_ofs (s, k) + i);
		}
	}
#undef FR_ADD
	// Hexen II: a read-modify-write store on a frame slot, or an indexed read (FETCH_GBL) of a local array, needs the
	// VM's frame (the first is two accesses on one operand; the second reaches slots by a run-time index)
	for (s = first; s < end; s++)
	{
		const int op = (int)cg_st[s].op;
		if (!(label[s] & CG_LIVE))
			continue;
		if ((fr_h2rmw (op) && fr_isframe (cg_ofs (s, 1))) || (op >= 80 && op <= 84 && fr_isframe (cg_ofs (s, 0))))
			return 0;
		// a Hexen II call's argument of a type that is neither one slot nor a vector (an int64, a double, a struct;
		// no type): the VM's three-slot copy, by offset, in the global slots
		for (k = 1; k <= 2 && k <= cg_h2argc (s); k++)
		{
			const QCC_type_t *t = cg_sref (s, k)->cast;
			if (!t || (t->type != ev_vector && t->size != 1))
				return 0;
		}
	}
	// the function's own locals (its parameters' names too, used or not), vectors over their components' names
	{
		const QCC_def_t *d;
		for (d = functions[fn].firstlocal; d; d = d->nextlocal)
			if (cg_named (d->name) && strncmp (d->name, "locked_", 7) && !d->isstatic && d->type &&
				d->ofs < numpr_globals && fr_isframe (d->ofs) &&
				(!fr_def[d->ofs] || (d->type->type == ev_vector && fr_def[d->ofs]->type->type != ev_vector)))
				fr_def[d->ofs] = d;
	}
	// 2. vectors: the base of each 3-slot access (and of each named vector local); two bases for a slot don't fit
	for (s = first; s < end; s++)
	{
		if (!(label[s] & CG_LIVE))
			continue;
		fr_access (s, retw, acc);
		for (k = 0; k < 3; k++)
		{
			const unsigned o = cg_ofs (s, k);
			const QCC_def_t *d;
			if (!acc[k].w || !fr_isframe (o))
				continue;
			if (acc[k].kind == K_V)
			{
				for (i = 0; i < 3; i++)
				{
					if (!fr_isframe (o + i))
						return 0; // (a vector half in the frame)
					if (fr_vbase[o + i] >= 0 && fr_vbase[o + i] != (int)o)
						return 0;
					fr_vbase[o + i] = (int)o;
				}
			}
			else if (acc[k].kind == K_ANY && acc[k].w == 3)
			{
				for (i = 0; i < 3; i++)
					if (!fr_isframe (o + i))
						return 0;
			}
			d = fr_opdef (s, k);
			if (d && !fr_def[o])
				fr_def[o] = d;
		}
	}
	for (k = 0; k < fr_nslots; k++)
	{
		const int sl = fr_slots[k];
		const QCC_def_t *d = fr_def[sl];
		if (d && d->type && d->type->type == ev_vector && (unsigned)sl == d->ofs)
		{
			for (i = 0; i < 3; i++)
				if (!fr_isframe (sl + i) || (fr_vbase[sl + i] >= 0 && fr_vbase[sl + i] != sl))
					break;
			if (i == 3)
				for (i = 0; i < 3; i++)
					fr_vbase[sl + i] = sl;
		}
	}
	// 3. the vars: a vector at each base, a scalar at every other slot (its kind: the def's type, else its first
	// write's, else its first access's)
	for (k = 0; k < fr_nslots; k++)
	{
		const int sl = fr_slots[k];
		cgvar_t *v;
		if (fr_var[sl] >= 0 || (fr_vbase[sl] >= 0 && fr_vbase[sl] != sl))
			continue;
		if (fr_nvars == fr_capvars)
		{
			fr_capvars = fr_capvars ? fr_capvars * 2 : 64;
			fr_vars = (cgvar_t *)realloc (fr_vars, sizeof (cgvar_t) * fr_capvars);
		}
		v = &fr_vars[fr_nvars];
		memset (v, 0, sizeof (*v));
		v->base = sl;
		v->kind = fr_vbase[sl] == sl ? K_V : K_ANY;
		v->n = v->kind == K_V ? 3 : 1;
		for (i = 0; i < v->n; i++)
			fr_var[sl + i] = fr_nvars, fr_comp[sl + i] = (unsigned char)i;
		if (v->kind != K_V && fr_def[sl] && fr_def[sl]->type)
			v->kind = fr_def[sl]->type->type == ev_float || fr_def[sl]->type->type == ev_vector ? K_F : K_I;
		fr_nvars++;
	}
	for (s = first; s < end; s++)
	{
		if (!(label[s] & CG_LIVE))
			continue;
		fr_access (s, retw, acc);
		for (nw = 2; nw >= 1; nw--) // writes first, then reads
			for (k = 0; k < 3; k++)
			{
				const unsigned o = cg_ofs (s, k);
				cgvar_t *v;
				if (acc[k].rw != nw || acc[k].w != 1 || !fr_isframe (o) || acc[k].kind == K_ANY)
					continue;
				v = &fr_vars[fr_var[o]];
				if (v->kind == K_ANY)
					v->kind = acc[k].kind;
			}
	}
	for (i = 0; i < fr_nvars; i++)
		if (fr_vars[i].kind == K_ANY)
			fr_vars[i].kind = K_I;
	// (bool temps: decided after the read-before-write flags, below)
	// 4. reads before writes: a forward must-be-written analysis over the live statements (the parameters are
	// written at entry)
	nw = (fr_nslots + 31) / 32;
	if (nw)
	{
		const int ns = end - first;
		int o = fr_ps;
		bits = (unsigned *)malloc (sizeof (unsigned) * (size_t)nw * (size_t)(ns + 1));
		in = (unsigned *)malloc (sizeof (unsigned) * (size_t)nw);
		for (s = 0; s < ns * nw; s++)
			bits[s] = ~0u;
		for (k = 0; k < nw; k++)
			bits[k] = 0; // the entry
		for (k = 0; k < (int)cg_df[fn].numparms; k++)
			for (i = 0; i < cg_df[fn].parm_size[k]; i++, o++)
				if (fr_isframe ((unsigned)o))
					bits[fr_idx[o] / 32] |= 1u << (fr_idx[o] % 32);
		do
		{
			changed = 0;
			for (s = first; s < end; s++)
			{
				const int op = (int)cg_st[s].op;
				int next[2], nn = 0, j;
				if (!(label[s] & CG_LIVE))
					continue;
				memcpy (in, bits + (size_t)(s - first) * nw, sizeof (unsigned) * nw);
				fr_access (s, retw, acc);
				for (k = 0; k < 3; k++)
					if (acc[k].rw == 2)
						for (i = 0; i < acc[k].w; i++)
							if (fr_isframe (cg_ofs (s, k) + i))
							{
								const int x = fr_idx[cg_ofs (s, k) + i];
								in[x / 32] |= 1u << (x % 32);
							}
				nn = cg_next (s, next, NULL);
				for (j = 0; j < nn; j++)
				{
					unsigned *t;
					if (next[j] <= first || next[j] >= end) // (the entry is never a target's in-set: kept 0)
						continue;
					t = bits + (size_t)(next[j] - first) * nw;
					for (k = 0; k < nw; k++)
						if (t[k] & ~in[k])
							t[k] &= in[k], changed = 1;
				}
			}
		} while (changed);
		for (s = first; s < end; s++)
		{
			const unsigned *b = bits + (size_t)(s - first) * nw;
			if (!(label[s] & CG_LIVE))
				continue;
			fr_access (s, retw, acc);
			for (k = 0; k < 3; k++)
				if (acc[k].rw == 1)
					for (i = 0; i < acc[k].w; i++)
					{
						const unsigned o = cg_ofs (s, k) + i;
						if (!fr_isframe (o))
							continue;
						fr_vars[fr_var[o]].read = 1;
						if (!(b[fr_idx[o] / 32] & (1u << (fr_idx[o] % 32))))
							fr_flag[o] = 1, fr_vars[fr_var[o]].init = 1;
					}
		}
		free (bits);
		free (in);
	}
	// bool temps (step 1.6): a float temp whose every write is a comparison (0 or 1) and every read a truth (IF and
	// IFNOT on its bits, AND, OR, NOT: the same for 0 and 1) is a C++ bool
	{
		unsigned char *ok = (unsigned char *)malloc ((size_t)fr_nvars + 1);
		for (i = 0; i < fr_nvars; i++)
		{
			const cgvar_t *v = &fr_vars[i];
			ok[i] = v->kind == K_F && !v->init && !fr_def[v->base];
		}
		for (s = first; s < end; s++)
		{
			const int op = (int)cg_st[s].op;
			const int isbool = (op >= 10 && op <= 16) || (op >= 18 && op <= 23) || (op >= 44 && op <= 48) || op == 62 || op == 63;
			if (!(label[s] & CG_LIVE))
				continue;
			fr_access (s, retw, acc);
			for (k = 0; k < 3; k++)
			{
				const unsigned o = cg_ofs (s, k);
				if (!acc[k].w || !fr_isframe (o))
					continue;
				if (acc[k].rw == 2 && !isbool)
					ok[fr_var[o]] = 0;
				if (acc[k].rw == 1 && !(op == 49 || op == 50 || op == 62 || op == 63 || op == 44))
					ok[fr_var[o]] = 0;
				if (acc[k].w != 1)
					ok[fr_var[o]] = 0;
			}
		}
		for (i = 0; i < fr_nvars; i++)
			if (ok[i])
				fr_vars[i].kind = K_B;
		free (ok);
	}
	// 5. names: the QuakeC def's, temps t0, t1... in slot order; vectors without a def v0, v1...
	{
		int nt = 0, nv = 0;
		for (i = 0; i < fr_nvars; i++)
		{
			cgvar_t *v = &fr_vars[i];
			const QCC_def_t *d = fr_def[v->base];
			char tmp[300];
			v->temp = 0;
			if (d && (v->kind != K_V || (d->type && d->type->type == ev_vector)))
				snprintf (tmp, sizeof (tmp), "%s", d->name);
			else if (v->kind == K_V)
				snprintf (tmp, sizeof (tmp), "v%d", nv++), v->temp = 1;
			else
				snprintf (tmp, sizeof (tmp), "t%d", nt++), v->temp = 1;
			v->name = (char *)cg_nameset_get (&fr_names, tmp, (unsigned)v->base);
			if (v->init)
				fr_ninit++;
		}
	}
	return 1;
}

// ---- folding (step 1.2): a temp written by a pure expression and read once, in the same basic block, is that
// expression at its read ----
//
// D (the write) folds into U (the first read after it) when: D is a pure expression (arithmetic, comparisons, loads,
// copies: no call, store through a pointer or ADDRESS), it writes the whole temp, U reads it once and as wide, no label
// or call lies between them, nothing between them writes what D's expression reads (frame slots, globals; edict memory
// when it loads a field: a STOREP or STATE), and the temp's value is dead after U (backward liveness). The expression
// is then evaluated at U, in the same order (C++'s operands of one expression are D's own operations, in D's order;
// every float operation stays one float operation: no FMA contraction, no excess precision on x64 or arm64).
// QCPP_COUNT counts statements per block as before (folding never crosses a block).
typedef struct
{
	int nf, ng, loads, allf, allg;
	int f[24], g[8];
} frrs_t; // a read set: frame slots, global slots (or all of either), edict memory
static unsigned char *fr_foldv; // per statement: folded into a later one
static int *fr_loopn;			// per statement: the size of the loop it heads (0: none)
static unsigned char *fr_rusedsave; // (cg_function: the vars' rused around a dropped store)
// calls as expressions (step 1.7): a call's parameter stores become its arguments, its return value its reader's
static unsigned char *fr_argv;	 // per statement: 1 + the parameter it stores, folded into its call's arguments
static unsigned char *fr_callv;	 // per statement (a call): 1 its arguments folded; 2 and itself into the next statement
static unsigned char *fr_hascall; // per statement: the next after a call, reading its return (stays where it is)
static int fr_ncalls, fr_nretcalls;
static cgbuf_t fr_args[8]; // a folded call's arguments
static cgbuf_t fr_retcall; // a call folded into the next statement: "QCALL*" without its kind letter, then "(s, f, args)"
static int fr_retcallon, fr_retcallrk; // (fr_retcallrk: a typed callee's return kind, -1 void; -2 untyped)
static int fr_retcallvr;			   // (the typed void callee returns through OFS_RETURN: cg_voidret)
static int fr_argk[8];
static int mem_constfield (int s);
typedef struct
{
	int stmt, simple, bad, w;
	frrs_t rs;
} frparm_t;
static frrs_t *fr_rs;			 // per var: the pending fold's read set
static unsigned char *fr_pendon; // per var: a folded write waits for its read (analysis)
static cgbuf_t *fr_pend;		 // per var: the folded expression (emission)
static int *fr_pendk;			 // per var: its kind, or -1
static unsigned char *fr_pendb; // per var: the folded expression is a C++ bool
static int fr_capfold, fr_nfolded, fr_ndead;

static int fr_foldable (int op)
{
	return (op >= 1 && op <= 29) || (op >= 31 && op <= 36) || (op >= 44 && op <= 48) || (op >= 62 && op <= 65);
}
static void fr_rs_addf (frrs_t *r, int slot)
{
	int i;
	for (i = 0; i < r->nf; i++)
		if (r->f[i] == slot)
			return;
	if (r->nf < (int)(sizeof (r->f) / sizeof (r->f[0])))
		r->f[r->nf++] = slot;
	else
		r->allf = 1;
}
static void fr_rs_addg (frrs_t *r, int slot)
{
	int i;
	for (i = 0; i < r->ng; i++)
		if (r->g[i] == slot)
			return;
	if (r->ng < (int)(sizeof (r->g) / sizeof (r->g[0])))
		r->g[r->ng++] = slot;
	else
		r->allg = 1;
}
static void fr_rs_union (frrs_t *r, const frrs_t *o)
{
	int i;
	for (i = 0; i < o->nf; i++)
		fr_rs_addf (r, o->f[i]);
	for (i = 0; i < o->ng; i++)
		fr_rs_addg (r, o->g[i]);
	r->loads |= o->loads, r->allf |= o->allf, r->allg |= o->allg;
}
static int fr_rs_hasf (const frrs_t *r, int slot)
{
	int i;
	if (r->allf)
		return 1;
	for (i = 0; i < r->nf; i++)
		if (r->f[i] == slot)
			return 1;
	return 0;
}
static int fr_rs_hasg (const frrs_t *r, int slot)
{
	int i;
	if (r->allg)
		return 1;
	for (i = 0; i < r->ng; i++)
		if (r->g[i] == slot)
			return 1;
	return 0;
}

// The window of a call's parameter stores (since the block's start): each store's read set (its pending folds'
// too), spoiled by a later write to it; a parameter read, an irregular store or a second store spoils all.
static void fr_window (int s, int op, const fracc_t acc[3], frparm_t parms[8], int *wbad, int *wparmread)
{
	int k, i, j;
	for (k = 0; k < 3; k++) // (reads of the parameters: the window spoils)
		if (acc[k].rw == 1)
			for (i = 0; i < acc[k].w; i++)
			{
				const unsigned o = cg_ofs (s, k) + i;
				if (!fr_isframe (o) && o >= OFS_PARM0 && o < RESERVED_OFS)
					*wparmread = 1;
			}
	for (j = 0; j < 8; j++) // (writes over what a store read)
	{
		frparm_t *q = &parms[j];
		if (!q->stmt)
			continue;
		for (k = 0; k < 3; k++)
			if (acc[k].rw == 2)
				for (i = 0; i < acc[k].w; i++)
				{
					const unsigned o = cg_ofs (s, k) + i;
					if (fr_isframe (o) ? fr_rs_hasf (&q->rs, (int)o) : fr_rs_hasg (&q->rs, (int)o))
						q->bad = 1;
				}
		if (q->rs.loads && ((op >= 37 && op <= 42) || op == 60))
			q->bad = 1;
		if (op == 30 || (op >= 37 && op <= 42) || op == 60 || fr_h2side (op))
			q->bad = 1; // (side effects between a store and its call: the stores stay)
	}
	if ((fr_foldable (op) || op == 30))
	{
		const int dk = (op >= 31 && op <= 36) ? 1 : 2;
		const unsigned d = cg_ofs (s, dk);
		if (!fr_isframe (d) && d >= OFS_PARM0 && d < RESERVED_OFS)
		{
			const int pk = (int)(d - OFS_PARM0) / 3;
			frparm_t *q = &parms[pk];
			if (op == 30 || (d - OFS_PARM0) % 3 || q->stmt || fr_hascall[s] != 0 && 0)
				*wbad = 1;
			if ((d - OFS_PARM0) % 3 || q->stmt || op == 30)
				return;
			memset (q, 0, sizeof (*q));
			q->stmt = s;
			q->w = acc[dk].w;
			q->simple = !fr_hascall[s];
			for (k = 0; k < 3; k++)
				if (acc[k].rw == 1)
					for (i = 0; i < acc[k].w; i++)
					{
						const unsigned o = cg_ofs (s, k) + i;
						if (fr_isframe (o))
						{
							fr_rs_addf (&q->rs, (int)o);
							if (fr_pendon[fr_var[o]])
								fr_rs_union (&q->rs, &fr_rs[fr_var[o]]), q->simple = 0;
						}
						else if (!cg_is_immediate (s, k))
							fr_rs_addg (&q->rs, (int)o), q->simple = 0;
					}
			if (op >= 24 && op <= 29)
				q->rs.loads = 1, q->simple = 0;
			if (!(op >= 31 && op <= 36))
				q->simple = 0; // (an expression: not a plain copy)
		}
		else
			for (i = 0; i < acc[dk].w; i++) // (another write to a parameter: irregular)
				if (!fr_isframe (d + i) && d + i >= OFS_PARM0 && d + i < RESERVED_OFS)
					*wbad = 1;
	}
}

// Call c's folding: its arguments from the window (every parameter 0..n-1 stored once, nothing spoiled; a store
// with a call in it only beside plain copies of locals and constants, whose order around that call is free), and
// its return value into the next statement when that one reads OFS_RETURN once beside locals and constants only.
static int fr_retreadlater (int s); // (below)
static void fr_callfold (int c, int op, int end, const unsigned char *label, int retw, frparm_t parms[8], int wbad,
						 int wparmread)
{
	const int n = op - 51, fn0 = cg_callee (c);
	int k, nested = 0, plain = 1;
	fracc_t ua[3];
	if (wbad || wparmread || cg_h2argc (c))
		return; // (a Hexen II call's first arguments are its operands, not stores: the call stays a statement)
	for (k = 0; k < 8; k++)
	{
		if ((k < n) != (parms[k].stmt != 0))
			return;
		if (k < n && parms[k].bad)
			return;
		if (k < n)
			nested += fr_hascall[parms[k].stmt] != 0, plain &= parms[k].simple || fr_hascall[parms[k].stmt];
	}
	if (nested > 1 || (nested && !plain))
		return;
	{
		const int fn = cg_callee (c);
		if (fn > 0 && cg_fname[fn] && cg_sig[fn])
			for (k = 0; k < n; k++)
				if (parms[k].w != (cg_pk[fn * 8 + k] == K_V ? 3 : 1))
					return;
	}
	fr_callv[c] = 1;
	fr_ncalls++;
	for (k = 0; k < n; k++)
		fr_argv[parms[k].stmt] = (unsigned char)(k + 1);
	// the return value: read once by the statement after the call
	{
		const int u = c + 1, uop = u < end ? (int)cg_st[u].op : -1;
		int reads = 0, others = 1;
		if (u >= end || !(label[u] & CG_LIVE) || (label[u] & CG_TARGET))
			return;
		if (!(fr_foldable (uop) || uop == 49 || uop == 50 ||
			  (uop == 43 && cg_sig[fr_fn] && cg_rk[fr_fn] >= 0 && cg_ofs (u, 0) == OFS_RETURN)))
			return; // (an untyped function's return copies OFS_RETURN by offset: the call stays a statement before
					// it; a typed one returns the call's value: `return QRET(f(x));`, qcconv2)
		fr_access (u, retw, ua);
		for (k = 0; k < 3; k++)
		{
			const unsigned o = cg_ofs (u, k);
			if (ua[k].rw != 1)
				continue;
			if (!fr_isframe (o) && o >= 1 && o < 4)
			{
				reads += o == OFS_RETURN && (ua[k].w == 1 || ua[k].w == 3) ? 1 : 2;
				continue;
			}
			if (fr_isframe (o) || cg_is_immediate (u, k) || (k == 1 && uop >= 24 && uop <= 29 && mem_constfield (u) >= 0))
				continue;
			others = 0;
		}
		for (k = 0; k < 3; k++)
			if (ua[k].rw == 2 && !fr_isframe (cg_ofs (u, k)) && cg_ofs (u, k) < 4 && (uop != 0 && uop != 43))
				others = 0;
		if (reads != 1 || !others)
			return;
		// qcconv2: a typed or C++ builtin's value is not left in OFS_RETURN; a second reader after this one (FTEQCC's
		// `entity g = f(); vr_agt_grunt = g;` reads OFS_RETURN twice) needs the call to store it: no fold then
		if (fn0 > 0 && ((cg_fname[fn0] && cg_sig[fn0]) || cg_df[fn0].first_statement <= 0) && fr_retreadlater (u))
			return;
		fr_callv[c] = 2;
		fr_hascall[u] = 1;
		fr_nretcalls++;
	}
}

static void fr_folds (int first, int end, const unsigned char *label)
{
	const int retw = fr_retw (fr_fn), ns = end - first, nw = (fr_nslots + 31) / 32;
	unsigned *live, *tmp;
	int s, k, i, changed, wbad, wparmread;
	fracc_t acc[3];
	frparm_t parms[8];

	for (s = first; s < end; s++)
		fr_foldv[s] = 0, fr_argv[s] = fr_callv[s] = fr_hascall[s] = 0;
	if (fr_nvars > fr_capfold)
	{
		const int old = fr_capfold;
		fr_capfold = fr_nvars * 2;
		fr_rs = (frrs_t *)realloc (fr_rs, sizeof (frrs_t) * fr_capfold);
		fr_pendon = (unsigned char *)realloc (fr_pendon, fr_capfold);
		fr_pend = (cgbuf_t *)realloc (fr_pend, sizeof (cgbuf_t) * fr_capfold);
		fr_pendk = (int *)realloc (fr_pendk, sizeof (int) * fr_capfold);
		fr_pendb = (unsigned char *)realloc (fr_pendb, fr_capfold);
		fr_rusedsave = (unsigned char *)realloc (fr_rusedsave, fr_capfold);
		memset (fr_pend + old, 0, sizeof (cgbuf_t) * (fr_capfold - old));
	}
	for (i = 0; i < fr_nvars; i++)
		fr_pendon[i] = 0, fr_pendk[i] = -1;
	if (!nw)
		return;
	// backward liveness: live[s] = the slots read at or after s before a write (live-in)
	live = (unsigned *)calloc ((size_t)nw * (size_t)(ns + 1), sizeof (unsigned));
	tmp = (unsigned *)malloc (sizeof (unsigned) * nw);
	do
	{
		changed = 0;
		for (s = end - 1; s >= first; s--)
		{
			const int op = (int)cg_st[s].op;
			int next[2], nn = 0, j;
			unsigned *l = live + (size_t)(s - first) * nw;
			if (!(label[s] & CG_LIVE))
				continue;
			memset (tmp, 0, sizeof (unsigned) * nw);
			nn = cg_next (s, next, NULL);
			for (j = 0; j < nn; j++)
				if (next[j] >= first && next[j] < end)
					for (k = 0; k < nw; k++)
						tmp[k] |= live[(size_t)(next[j] - first) * nw + k];
			fr_access (s, retw, acc);
			for (k = 0; k < 3; k++)
				if (acc[k].rw == 2)
					for (i = 0; i < acc[k].w; i++)
						if (fr_isframe (cg_ofs (s, k) + i))
						{
							const int x = fr_idx[cg_ofs (s, k) + i];
							tmp[x / 32] &= ~(1u << (x % 32));
						}
			for (k = 0; k < 3; k++)
				if (acc[k].rw == 1)
					for (i = 0; i < acc[k].w; i++)
						if (fr_isframe (cg_ofs (s, k) + i))
						{
							const int x = fr_idx[cg_ofs (s, k) + i];
							tmp[x / 32] |= 1u << (x % 32);
						}
			for (k = 0; k < nw; k++)
				if (l[k] != tmp[k])
					l[k] = tmp[k], changed = 1;
		}
	} while (changed);

	memset (parms, 0, sizeof (parms));
	wbad = wparmread = 0;
	for (s = first; s < end; s++)
	{
		const int op = (int)cg_st[s].op;
		if (!(label[s] & CG_LIVE))
			continue;
		fr_access (s, retw, acc);
		if (label[s] & CG_TARGET) // (a block starts: the window with it)
			memset (parms, 0, sizeof (parms)), wbad = wparmread = 0;
		fr_window (s, op, acc, parms, &wbad, &wparmread);
		if (op >= 51 && op <= 59)
		{
			fr_callfold (s, op, end, label, retw, parms, wbad, wparmread);
			memset (parms, 0, sizeof (parms)), wbad = wparmread = 0;
		}
		if (fr_foldable (op) || op == 30)
		{
			const int dk = (op >= 31 && op <= 36) ? 1 : 2; // the written operand
			const unsigned xo = cg_ofs (s, dk);
			const int xw = acc[dk].w;
			if (fr_isframe (xo))
			{
				const int xv = fr_var[xo];
				const cgvar_t *X = &fr_vars[xv];
				frrs_t rs;
				int u, ok = X->temp && X->base == (int)xo && X->n == xw && !fr_hascall[s], found = 0;
				memset (&rs, 0, sizeof (rs));
				for (k = 0; k < 3 && ok; k++) // D's read set (with the pending folds it consumes)
					if (acc[k].rw == 1)
						for (i = 0; i < acc[k].w; i++)
						{
							const unsigned o = cg_ofs (s, k) + i;
							if (fr_isframe (o))
							{
								fr_rs_addf (&rs, (int)o);
								if (fr_pendon[fr_var[o]])
									fr_rs_union (&rs, &fr_rs[fr_var[o]]);
							}
							else if (!cg_is_immediate (s, k))
								fr_rs_addg (&rs, (int)o);
						}
				if (op >= 24 && op <= 29)
					rs.loads = 1;
				for (u = s + 1; ok && u < end; u++)
				{
					fracc_t ua[3];
					int reads = 0, rwidth = 0, writesx = 0;
					if (!(label[u] & CG_LIVE) || (label[u] & CG_TARGET))
					{
						ok = 0;
						break;
					}
					fr_access (u, retw, ua);
					for (k = 0; k < 3; k++)
					{
						const unsigned o = cg_ofs (u, k);
						if (!ua[k].w || !fr_isframe (o) || fr_var[o] != xv)
							continue;
						if (ua[k].rw == 1)
							reads++, rwidth = ua[k].w, writesx |= 0;
						else
							writesx = 1;
						if (fr_comp[o] != 0 && ua[k].rw == 1)
							rwidth = -1; // (a component of a vector temp)
					}
					if (reads)
					{
						// U: read once, as wide, and the value dead after it (an ADDRESS: by a STOREP, as its pointer)
						const unsigned *lo = NULL;
						const int uop0 = (int)cg_st[u].op;
						int dead = 1, j;
						if (reads != 1 || rwidth != xw)
							ok = 0;
						else if (op == 30 && !(uop0 >= 37 && uop0 <= 42 && fr_isframe (cg_ofs (u, 1)) &&
											   fr_var[cg_ofs (u, 1)] == xv && !(fr_isframe (cg_ofs (u, 0)) &&
																				fr_var[cg_ofs (u, 0)] == xv)))
							ok = 0;
						else if (!writesx)
						{
							int next[2];
							const int nn = cg_next (u, next, NULL);
							for (j = 0; j < nn && dead; j++)
								if (next[j] >= first && next[j] < end)
								{
									lo = live + (size_t)(next[j] - first) * nw;
									for (i = 0; i < xw; i++)
									{
										const int x = fr_idx[xo + i];
										if (lo[x / 32] & (1u << (x % 32)))
											dead = 0;
									}
								}
							ok = dead;
						}
						found = ok;
						break;
					}
					if (writesx)
					{
						ok = 0;
						break;
					}
					// u lies between D and U: it must not write what D reads
					for (k = 0; k < 3 && ok; k++)
						if (ua[k].rw == 2)
							for (i = 0; i < ua[k].w; i++)
							{
								const unsigned o = cg_ofs (u, k) + i;
								if (fr_isframe (o) ? fr_rs_hasf (&rs, (int)o) : fr_rs_hasg (&rs, (int)o))
									ok = 0;
							}
					{
						const int uop = (int)cg_st[u].op;
						if (rs.loads && ((uop >= 37 && uop <= 42) || uop == 60))
							ok = 0;
						if (cg_endsblock (uop) || fr_h2side (uop))
							ok = 0;
						// an ADDRESS (its world check and the edict index's watch) moves to its STOREP only over
						// statements that change nothing but frame slots
						if (op == 30 && (uop == 30 || (uop >= 37 && uop <= 42) || uop == 60))
							ok = 0;
						for (k = 0; k < 3 && op == 30; k++)
							if (ua[k].rw == 2 && !fr_isframe (cg_ofs (u, k)))
								ok = 0;
					}
				}
				if (ok && found)
				{
					fr_foldv[s] = 1;
					fr_pendon[xv] = 1;
					fr_rs[xv] = rs;
					fr_nfolded++;
					// (D's own reads consume the pending folds it read: below)
				}
				else if (op != 30 && X->temp && !fr_hascall[s] && s + 1 < end && (label[s + 1] & CG_LIVE))
				{
					// a pure write to a temp nothing reads (the logic ops' first value, overwritten): dropped
					const unsigned *lo = live + (size_t)(s + 1 - first) * nw;
					int dead = 1;
					for (i = 0; i < xw; i++)
					{
						const int x = fr_idx[xo + i];
						if (lo[x / 32] & (1u << (x % 32)))
							dead = 0;
					}
					if (dead)
						fr_foldv[s] = 2, fr_ndead++;
				}
			}
		}
		for (k = 0; k < 3; k++)
			if (acc[k].rw == 1)
				for (i = 0; i < acc[k].w; i++)
				{
					const unsigned o = cg_ofs (s, k) + i;
					if (fr_isframe (o) && !(fr_foldv[s] && fr_var[o] == fr_var[cg_ofs (s, (op >= 31 && op <= 36) ? 1 : 2)]))
						fr_pendon[fr_var[o]] = 0;
				}
	}
	free (live);
	free (tmp);
}

// ---- typed globals and fields (step 1.4): qc_globals.h's struct qglobals over the VM's globals (G->time), and
// qc_fields.h's struct qfields over an edict's fields (E(e)->origin), vectors as glm::vec3 ----
//
// Members are the named globals the code uses (by their defs, at their offsets) and every field def; a slot no member
// claims is padding (locals, temps, immediates: read by offset). Vectors claim three slots, arrays theirs.
typedef struct
{
	const char *name; // the member (NULL: no member)
	int kind;		  // K_F or K_I (a slot's own kind: a vector's component is K_F)
	int base;		  // the member's first slot
	int esize, n;	  // element size (1, 3: glm::vec3, or a struct's) and count (1: not an array)
	int constfield;	  // a field def's global (its value is the field's offset: fld::name)
} cgmem_t;
static cgmem_t *gl_mem, *fl_mem;
static int fl_n;
static cgnames_t gl_names, fl_names;

static int mem_claim (cgmem_t *m, int nslots, int base, int esize, int n, int kind, const char *raw, cgnames_t *ns)
{
	int i;
	const char *name;
	if (base < 0 || base + esize * n > nslots)
		return 0;
	for (i = 0; i < esize * n; i++)
		if (m[base + i].name)
			return 0;
	name = cg_nameset_get (ns, raw, (unsigned)base);
	for (i = 0; i < esize * n; i++)
	{
		m[base + i].name = name;
		m[base + i].kind = esize == 3 ? K_F : kind;
		m[base + i].base = base;
		m[base + i].esize = esize;
		m[base + i].n = n;
	}
	return 1;
}

// The path of slot o's member ("time", "v_forward.y", "arr[2]", "varr[1].z").
static void mem_path (cgbuf_t *b, const cgmem_t *m, int o)
{
	const int k = o - m[o].base;
	cb_puts (b, m[o].name);
	if (m[o].n > 1)
		cb_printf (b, "[%d]", k / m[o].esize);
	if (m[o].esize == 3)
		cb_puts (b, k % 3 == 0 ? ".x" : k % 3 == 1 ? ".y" : ".z");
	else if (m[o].esize > 1)
		cb_printf (b, "[%d]", k % m[o].esize);
}
// The path of the vector at slot o, or 0 (not a vector member's element start).
static int mem_vpath (cgbuf_t *b, const cgmem_t *m, int o)
{
	const int k = o - m[o].base;
	if (!m[o].name || m[o].esize != 3 || k % 3)
		return 0;
	cb_puts (b, m[o].name);
	if (m[o].n > 1)
		cb_printf (b, "[%d]", k / 3);
	return 1;
}

static void mem_decl (cgbuf_t *b, const cgmem_t *m, int nslots, int from)
{
	int o = from;
	while (o < nslots)
	{
		if (!m[o].name)
		{
			int e = o;
			while (e < nslots && !m[e].name)
				e++;
			cb_printf (b, "\tint _%d[%d];\n", o, e - o);
			o = e;
			continue;
		}
		cb_printf (b, "\t%s %s", m[o].esize == 3 ? "glm::vec3" : m[o].kind == K_F ? "float" : "int", m[o].name);
		if (m[o].n > 1)
			cb_printf (b, "[%d]", m[o].n);
		if (m[o].esize != 1 && m[o].esize != 3)
			cb_printf (b, "[%d]", m[o].esize);
		cb_printf (b, "; // %d\n", o);
		o += m[o].esize * m[o].n;
	}
}

static int cg_typesize (const QCC_type_t *t)
{
	if (!t)
		return 1;
	if (t->type == ev_vector)
		return 3;
	if ((t->type == ev_struct || t->type == ev_union) && t->size > 0)
		return (int)t->size;
	return 1;
}

// Builds the member tables from the global defs the statements name and from the field defs; writes the headers.
static void mem_build (void)
{
	int s, k, pass;
	fracc_t acc[3];
	gl_mem = (cgmem_t *)calloc (numpr_globals + 4, sizeof (cgmem_t));
	cg_gwritten = (unsigned char *)calloc (numpr_globals + 4, 1);
	for (s = 0; s < numstatements; s++)
	{
		fr_access (s, 3, acc);
		for (k = 0; k < 3; k++)
			if (acc[k].rw == 2)
			{
				int i;
				for (i = 0; i < acc[k].w; i++)
					if (cg_ofs (s, k) + i < numpr_globals)
						cg_gwritten[cg_ofs (s, k) + i] = 1;
			}
	}
	for (pass = 0; pass < 2; pass++) // vectors and arrays first, then the rest
		for (s = 0; s < numstatements; s++)
			for (k = 0; k < 3; k++)
			{
				const QCC_sref_t *r = cg_sref (s, k);
				const QCC_def_t *d = r->sym;
				int es, n, kind;
				if (!d || !d->type || !cg_named (d->name) || (d->scope && !d->isstatic) || d->temp)
					continue;
				if (d->ofs + r->ofs != cg_ofs (s, k) || d->ofs < RESERVED_OFS || d->ofs >= numpr_globals)
					continue;
				if (gl_mem[d->ofs].name)
					continue;
				es = cg_typesize (d->type);
				n = d->arraysize > 1 ? d->arraysize : 1;
				if ((pass == 0) != (es > 1 || n > 1))
					continue;
				kind = d->type->type == ev_float || d->type->type == ev_vector ? K_F : K_I;
				if (mem_claim (gl_mem, numpr_globals, d->ofs, es, n, kind, d->name, &gl_names))
					gl_mem[d->ofs].constfield = d->constant && d->type->type == ev_field && n == 1;
			}
	fl_n = 0;
	for (k = 0; k < numfielddefs; k++)
	{
		const int t = fields[k].type & 0x7fff;
		const int e = (int)fields[k].ofs + (t == ev_vector ? 3 : 1);
		if (e > fl_n)
			fl_n = e;
	}
	fl_mem = (cgmem_t *)calloc (fl_n + 4, sizeof (cgmem_t));
	for (pass = 0; pass < 2; pass++)
		for (k = 0; k < numfielddefs; k++)
		{
			const int t = fields[k].type & 0x7fff;
			const char *n = strings + fields[k].s_name;
			if ((pass == 0) != (t == ev_vector) || !cg_named (n))
				continue;
			mem_claim (fl_mem, fl_n, (int)fields[k].ofs, t == ev_vector ? 3 : 1, 1, t == ev_float ? K_F : K_I, n,
					   &fl_names);
		}
	{
		cgbuf_t h = {0};
		cb_printf (&h, "// Generated by FTEQCC -cppout (Tools/fteqcc/qcc_cpp.c) from %s: do not edit.\n"
					 "#pragma once\n\n// The VM's globals: G->name in a function (OFS_RETURN, OFS_PARM*, locals, temps and "
					 "immediates are\n// padding, read by offset).\nstruct qglobals\n{\n", cg_langname ());
		cb_printf (&h, "\tint _0[%d]; // OFS_NULL, OFS_RETURN, OFS_PARM0..7\n", RESERVED_OFS);
		mem_decl (&h, gl_mem, numpr_globals, RESERVED_OFS);
		cb_printf (&h, "};\nstatic_assert (sizeof (qglobals) == %u * 4);\n", numpr_globals);
		cg_writefile ("qc_globals.h", &h);
		h.n = 0;
		cb_printf (&h, "// Generated by FTEQCC -cppout (Tools/fteqcc/qcc_cpp.c) from %s: do not edit.\n"
					 "#pragma once\n\n// An edict's fields (E(e)->name; entvars_t's are the first).\nstruct qfields\n{\n", cg_langname ());
		mem_decl (&h, fl_mem, fl_n, 0);
		cb_printf (&h, "};\nstatic_assert (sizeof (qfields) == %d * 4);\n", fl_n);
		cg_writefile ("qc_fields.h", &h);
		free (h.p);
	}
}

// The field slot a constant field operand names (LOAD_*/ADDRESS's b), or -1.
static int mem_constfield (int s)
{
	const QCC_sref_t *r = cg_sref (s, 1);
	const QCC_def_t *d = r->sym;
	const unsigned ofs = cg_ofs (s, 1);
	int f;
	if (!d || !d->constant || !d->type || d->type->type != ev_field || r->ofs || d->ofs != ofs)
		return -1;
	f = qcc_pr_globals[ofs]._int;
	return f >= 0 && f < fl_n && fl_mem[f].name ? f : -1;
}

// A global's value by its member (as kind), or 0 when it has none.
static int mem_gread (cgbuf_t *b, unsigned o, int kind)
{
	const cgmem_t *m = &gl_mem[o];
	if (o >= numpr_globals || !m->name)
		return 0;
	if (kind == K_V)
	{
		if (m->esize != 3 || ((int)o - m->base) % 3)
			return 0;
		cb_puts (b, "G->");
		mem_vpath (b, gl_mem, (int)o);
		return 1;
	}
	if (m->constfield && (int)o == m->base) // (the field's offset: a constant)
	{
		const char *n = cg_nameset_get (&cg_fldnames, m->name, (unsigned)qcc_pr_globals[o]._int);
		cb_printf (b, kind == K_I ? "fld::%s" : "QF(fld::%s)", n);
		return 1;
	}
	if (kind != m->kind)
		cb_puts (b, kind == K_I ? "QI(" : "QF(");
	cb_puts (b, "G->");
	mem_path (b, gl_mem, (int)o);
	if (kind != m->kind)
		cb_puts (b, ")");
	return 1;
}
// The reserved globals by name: OFS_RETURN, OFS_PARM0 + 1...
static int mem_reserved (cgbuf_t *b, unsigned o)
{
	if (o >= 1 && o <= 3)
		cb_puts (b, "OFS_RETURN");
	else if (o >= OFS_PARM0 && o < RESERVED_OFS)
		cb_printf (b, "OFS_PARM%d", (o - OFS_PARM0) / 3);
	else
		return 0;
	if ((o >= 1 && o <= 3 ? o - 1 : (o - OFS_PARM0) % 3))
		cb_printf (b, " + %d", o >= 1 && o <= 3 ? o - 1 : (o - OFS_PARM0) % 3);
	return 1;
}

// ---- frame mode operands: expressions of a kind, and stores ----
// An immediate string or vector as text: QSTR(ofs, "its text") (the string_t, with its text for the reader) and a
// glm::vec3 of literals (when each element's literal has its exact bits); 0 for the other immediates.
static int fr_immediate (cgbuf_t *b, int s, int which, int kind)
{
	const QCC_def_t *d = cg_sref (s, which)->sym;
	const unsigned o = cg_ofs (s, which);
	if (!d->type)
		return 0;
	if (d->type->type == ev_string && kind != K_V)
	{
		const int so = qcc_pr_globals[o].string;
		const char *t = so > 0 && so < strofs ? strings + so : "";
		int n;
		cb_printf (b, kind == K_F ? "QF(QSTR(%u, \"" : "QSTR(%u, \"", o);
		for (n = 0; t[n] && n < 60; n++)
		{
			const unsigned char c = (unsigned char)t[n];
			if (c == '"' || c == '\\')
				cb_printf (b, "\\%c", c);
			else if (c == '\n')
				cb_puts (b, "\\n");
			else if (c == '?' && t[n + 1] == '?')
				cb_puts (b, "."); // (no trigraph)
			else if (c >= 0x20 && c < 0x7f)
				cb_putn (b, (const char *)&c, 1);
			else
				cb_puts (b, ".");
		}
		cb_puts (b, t[n] ? "...\")" : "\")");
		if (kind == K_F)
			cb_puts (b, ")");
		return 1;
	}
	if (d->type->type == ev_vector && kind == K_V)
	{
		char l0[64], l1[64], l2[64];
		if (!cg_floatlit (qcc_pr_globals[o]._float, l0, sizeof (l0)) ||
			!cg_floatlit (qcc_pr_globals[o + 1]._float, l1, sizeof (l1)) ||
			!cg_floatlit (qcc_pr_globals[o + 2]._float, l2, sizeof (l2)))
			return 0;
		cb_printf (b, "glm::vec3(%s, %s, %s)", l0, l1, l2);
		return 1;
	}
	return 0;
}

static const char *const fr_comps[3] = {".x", ".y", ".z"};

static void fr_slotexpr (cgbuf_t *b, unsigned o, int kind)
{
	cgvar_t *v = &fr_vars[fr_var[o]];
	v->rused = 1;
	const int vk = v->kind == K_V ? K_F : v->kind == K_B ? kind : v->kind;
	if (kind == K_I && vk == K_F)
		cb_puts (b, "QI(");
	else if (kind == K_F && vk == K_I)
		cb_puts (b, "QF(");
	cb_puts (b, v->name);
	if (v->kind == K_V)
		cb_puts (b, fr_comps[fr_comp[o]]);
	if (kind != vk)
		cb_puts (b, ")");
}

// A store of e (of kind ekind: K_F or K_I) to a frame slot.
static void fr_wslot (cgbuf_t *b, unsigned o, int ekind, const char *e)
{
	cgvar_t *v = &fr_vars[fr_var[o]];
	v->wused = 1;
	const int vk = v->kind == K_V ? K_F : v->kind == K_B ? ekind : v->kind;
	cb_puts (b, v->name);
	if (v->kind == K_V)
		cb_puts (b, fr_comps[fr_comp[o]]);
	if (ekind == vk)
		cb_printf (b, " = %s;", e);
	else
		cb_printf (b, " = %s(%s);", ekind == K_F ? "QI" : "QF", e);
}

// An expression needs no parentheses as an operand: no operator outside parentheses (a name, a member path like
// E(G->self)->angles.y, a literal, a call).
static int fr_atomic (const char *e)
{
	const char *p = e;
	int depth = 0;
	if (*p >= '0' && *p <= '9')
	{
		for (; *p; p++)
			if (!((*p >= '0' && *p <= '9') || *p == '.' || *p == 'e' || *p == 'f' || ((*p == '-' || *p == '+') && p[-1] == 'e')))
				return 0;
		return 1;
	}
	for (; *p; p++)
	{
		const char c = *p;
		if (c == '(' || c == '[')
			depth++;
		else if (c == ')' || c == ']')
			depth--;
		else if (depth == 0)
		{
			if (c == '-' && p[1] == '>')
				p++;
			else if (c == ':' && p[1] == ':')
				p++;
			else if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.'))
				return 0;
		}
	}
	return 1;
}

static int fr_bare = 1; // the operand being written stands alone (a call's argument, a whole right-hand side)
static int fr_wantf;	 // the operand must be a float, not a C++ bool (a vector's scale)
static int fr_curbool;	 // the statement being written makes a bool (a comparison: 0 or 1 as the VM's float)

// An operand's value as kind (K_F, K_I or K_V).
static void fr_r (cgbuf_t *b, int s, int which, int kind)
{
	const unsigned o = cg_ofs (s, which);
	if (fr_isframe (o) && fr_pendk[fr_var[o]] >= 0)
	{
		// a folded temp: its expression (as the kind read: bit casts compose)
		const int v = fr_var[o], ek = fr_pendk[v];
		const char *e = fr_pend[v].p;
		if (ek == K_ADDR)
			cb_printf (b, kind == K_I ? "QCPP_ADDRESS(%s)" : "QF(QCPP_ADDRESS(%s))", e);
		else if (ek == kind && fr_pendb[v] && fr_wantf)
			cb_printf (b, "float(%s)", e);
		else if (ek == kind)
			cb_printf (b, fr_bare || fr_atomic (e) ? "%s" : "(%s)", e);
		else
			cb_printf (b, "%s(%s)", kind == K_I ? "QI" : "QF", e);
		fr_pendk[v] = -1;
		return;
	}
	if (fr_isframe (o))
	{
		if (kind == K_V)
		{
			cgvar_t *v = &fr_vars[fr_var[o]];
			if (v->kind == K_V && v->base == (int)o)
				cb_puts (b, v->name), v->rused = 1;
			else
			{
				cb_puts (b, "glm::vec3(");
				fr_slotexpr (b, o, K_F); cb_puts (b, ", "); fr_slotexpr (b, o + 1, K_F); cb_puts (b, ", ");
				fr_slotexpr (b, o + 2, K_F); cb_puts (b, ")");
			}
		}
		else
			fr_slotexpr (b, o, kind);
		return;
	}
	if (o == OFS_RETURN && fr_retcallon && (kind == K_F || kind == K_I || kind == K_V))
	{
		const char *p = fr_retcall.p, *paren = strchr (p, '(');
		if (fr_retcallrk == -2) // (the untyped call's form for the kind read: QCALLF...)
		{
			cb_putn (b, p, (size_t)(paren - p));
			cb_puts (b, kind == K_F ? "F" : kind == K_I ? "I" : "V");
			cb_puts (b, paren);
		}
		else if (fr_retcallrk == kind)
			cb_puts (b, p);
		else if (fr_retcallrk >= 0 && fr_retcallrk != K_V && kind != K_V)
			cb_printf (b, "%s(%s)", kind == K_I ? "QI" : "QF", p);
		else if (fr_retcallrk == K_V) // (a vector read as a float: its first slot)
			cb_printf (b, kind == K_I ? "QI(%s.x)" : "%s.x", p);
		else if (fr_retcallrk >= 0) // (a scalar read as a vector: the slot it returns in, then the global's three)
			cb_printf (b, "(%s(OFS_RETURN) = %s, QV(OFS_RETURN))", fr_retcallrk == K_F ? "F" : "I", p);
		else if (fr_retcallvr) // (a void callee that returns through OFS_RETURN: ArrayGet*)
			cb_printf (b, "(%s, %s(OFS_RETURN))", p, kind == K_F ? "F" : kind == K_I ? "I" : "QV");
		else // (a void callee's OFS_RETURN: its OP_DONE copy, then the global)
			cb_printf (b, "(%s, QCPP_DONEG(), %s(OFS_RETURN))", p, kind == K_F ? "F" : kind == K_I ? "I" : "QV");
		fr_retcallon = 0;
		return;
	}
	if (!cg_is_immediate (s, which) && mem_gread (b, o, kind))
		return;
	if (cg_is_immediate (s, which) && fr_immediate (b, s, which, kind))
		return;
	if (kind == K_V)
	{
		cb_puts (b, "QV(");
		if (!mem_reserved (b, o))
			cg_ofsexpr (b, s, which);
		cb_puts (b, ")");
	}
	else if (kind == K_F && (cg_is_immediate (s, which) || o >= RESERVED_OFS))
		cg_f (b, s, which, 1);
	else if (kind == K_F)
	{
		cb_puts (b, "F(");
		if (!mem_reserved (b, o))
			cg_ofsexpr (b, s, which);
		cb_puts (b, ")");
	}
	else
	{
		cb_puts (b, "I(");
		if (cg_is_immediate (s, which) || !mem_reserved (b, o))
			cg_ofsexpr (b, s, which);
		cb_puts (b, ")");
	}
}

// A store of the expression e (of kind ekind) to operand which: one statement, without the tab and newline.
static void fr_w (cgbuf_t *b, int s, int which, int ekind, const char *e)
{
	const unsigned o = cg_ofs (s, which);
	if (fr_foldv[s] == 2)
		return; // (a dead store: dropped)
	if (fr_argv[s])
	{
		// a parameter store: the call's argument (a comparison's bool as the float the VM stores)
		const int k = fr_argv[s] - 1;
		fr_args[k].n = 0;
		cb_printf (&fr_args[k], ekind == K_F && fr_curbool ? "float(%s)" : "%s", e);
		fr_argk[k] = ekind;
		return;
	}
	if (fr_isframe (o) && fr_foldv[s])
	{
		// folded: the expression waits for the temp's one read
		const int v = fr_var[o];
		fr_pend[v].n = 0;
		cb_puts (&fr_pend[v], e);
		fr_pendk[v] = ekind;
		fr_pendb[v] = (unsigned char)fr_curbool;
		return;
	}
	if (fr_isframe (o))
	{
		cgvar_t *v = &fr_vars[fr_var[o]];
		if (ekind == K_V)
		{
			if (v->kind == K_V && v->base == (int)o)
				cb_printf (b, "%s = %s;", v->name, e), v->wused = 1;
			else
			{
				int i;
				cb_printf (b, "{ const glm::vec3 v_ = %s;", e);
				for (i = 0; i < 3; i++)
				{
					cb_puts (b, " ");
					fr_wslot (b, o + i, K_F, i == 0 ? "v_.x" : i == 1 ? "v_.y" : "v_.z");
				}
				cb_puts (b, " };");
			}
			return;
		}
		fr_wslot (b, o, ekind, e);
		return;
	}
	if (o < numpr_globals && gl_mem[o].name && !gl_mem[o].constfield)
	{
		const cgmem_t *m = &gl_mem[o];
		if (ekind == K_V && m->esize == 3 && !(((int)o - m->base) % 3))
		{
			cb_puts (b, "G->");
			mem_vpath (b, gl_mem, (int)o);
			cb_printf (b, " = %s;", e);
			return;
		}
		if (ekind != K_V)
		{
			cb_puts (b, "G->");
			mem_path (b, gl_mem, (int)o);
			if (ekind == m->kind)
				cb_printf (b, " = %s;", e);
			else
				cb_printf (b, " = %s(%s);", ekind == K_F ? "QI" : "QF", e);
			return;
		}
	}
	if (ekind == K_V)
	{
		cb_puts (b, "QSETV(");
		if (!mem_reserved (b, o))
			cg_ofsexpr (b, s, which);
		cb_printf (b, ", %s);", e);
	}
	else
	{
		cb_puts (b, ekind == K_F ? "F(" : "I(");
		if (!mem_reserved (b, o))
			cg_ofsexpr (b, s, which);
		cb_printf (b, ") = %s;", e);
	}
}

static cgbuf_t fr_eb[4]; // operand and expression scratch
static int fr_pexact[8];	// a typed function's parameter k is var fr_pexact[k] itself (-1: p<k>, copied)
static cgbuf_t cg_thunks;	// the current file's thunks (namespace qct)
// An operand's own kind (a frame var's, a member's, an immediate's type), or deflt.
static int fr_natkind (int s, int which, int deflt)
{
	const unsigned o = cg_ofs (s, which);
	const QCC_sref_t *r = cg_sref (s, which);
	if (fr_isframe (o))
	{
		const cgvar_t *v = &fr_vars[fr_var[o]];
		if (fr_pendk[fr_var[o]] == K_F || fr_pendk[fr_var[o]] == K_I)
			return fr_pendk[fr_var[o]];
		return v->kind == K_I ? K_I : K_F;
	}
	if (cg_is_immediate (s, which))
		return r->sym->type && r->sym->type->type != ev_float && r->sym->type->type != ev_vector ? K_I : K_F;
	if (o < numpr_globals && gl_mem[o].name)
		return gl_mem[o].constfield ? K_I : gl_mem[o].kind;
	return deflt;
}
static const char *fr_op (int i, int s, int which, int kind)
{
	fr_eb[i].n = 0;
	fr_r (&fr_eb[i], s, which, kind);
	return fr_eb[i].p;
}
// An operand of an operator (a folded expression in parentheses unless atomic).
static const char *fr_opp (int i, int s, int which, int kind)
{
	const char *r;
	fr_bare = 0;
	r = fr_op (i, s, which, kind);
	fr_bare = 1;
	return r;
}
// A field operand (LOAD_*/ADDRESS's b): its constant name, or the value of the global or local holding it.
static const char *fr_fieldop (int i, int s)
{
	const QCC_def_t *d = cg_sref (s, 1)->sym;
	fr_eb[i].n = 0;
	if (fr_isframe (cg_ofs (s, 1)) || !d || !d->constant || !d->type || d->type->type != ev_field)
		fr_r (&fr_eb[i], s, 1, K_I);
	else
		cg_field (&fr_eb[i], s);
	return fr_eb[i].p;
}

// A typed function's return value after the VM's OFS_RETURN copy (" F(OFS_RETURN)"...), or "" (void, untyped).
static const char *fr_retread (void)
{
	const int rk = cg_sig[fr_fn] ? cg_rk[fr_fn] : -1;
	return rk == K_F ? " F(OFS_RETURN)" : rk == K_I ? " I(OFS_RETURN)" : rk == K_V ? " QV(OFS_RETURN)" : "";
}

// qcconv2: a typed call at statement s whose value some later statement reads from OFS_RETURN (in statement order,
// up to the next call or return: FTEQCC reads a call's value before its next call), so the call stores it there.
static const unsigned char *fr_lab; // (cg_function's labels and end, for the emission's look-ahead)
static int fr_end, fr_nretstores;
static int fr_retreadlater (int s)
{
	int t, k;
	for (t = s + 1; t < fr_end; t++)
	{
		const int op = (int)cg_st[t].op;
		fracc_t acc[3];
		if (!(fr_lab[t] & CG_LIVE))
			continue;
		if (op == 0 || (op == 43 && cg_ofs (t, 0) == 0))
			return 0; // (OP_DONE's copy of globals 0-2: a void return, garbage for a non-void one)
		fr_access (t, fr_retw (fr_fn), acc);
		for (k = 0; k < 3; k++)
		{
			const unsigned o = cg_ofs (t, k);
			if (acc[k].rw == 1 && !fr_isframe (o) && o < 4 && o + (unsigned)acc[k].w > 1)
				return 1;
		}
		if ((op >= 51 && op <= 59) || op == 0 || op == 43)
			return 0;
		for (k = 0; k < 3; k++)
		{
			const unsigned o = cg_ofs (t, k);
			if (acc[k].rw == 2 && !fr_isframe (o) && o < 4 && o + (unsigned)acc[k].w > 1)
				return 0;
		}
	}
	return 0;
}

// qcconv2: the builtins the runtime has as C++ functions (qccpp_rt.h's namespace qbi: the engine's PF_* exactly, on
// values: no OFS_PARM*/OFS_RETURN round trip), by name and the progs' builtin number (the engine binds a numbered
// builtin by its number, a `#0` one by its name); n: the arguments (-1: 1 to 8, min/max).
typedef struct
{
	const char *name;
	int num, n, rk, pk;
	const char *cpp;
} cgbi_t;
static const cgbi_t cg_bis[] = {
	{"random", 7, 0, K_F, K_F, "random"},	{"normalize", 9, 1, K_V, K_V, "normalize"}, {"vlen", 12, 1, K_F, K_V, "vlen"},
	{"rint", 36, 1, K_F, K_F, "rint"},		{"floor", 37, 1, K_F, K_F, "floor"},		{"ceil", 38, 1, K_F, K_F, "ceil"},
	{"fabs", 43, 1, K_F, K_F, "fabs"},		{"sin", 60, 1, K_F, K_F, "sin"},			{"cos", 61, 1, K_F, K_F, "cos"},
	{"sqrt", 62, 1, K_F, K_F, "sqrt"},		{"min", 94, -1, K_F, K_F, "min_"},			{"max", 95, -1, K_F, K_F, "max_"},
	{"cvar_hget", 0, 1, K_F, K_F, "cvar_hget"},
};
static int fr_nbi;
static const cgbi_t *cg_inlinebi (int fn, int nargs)
{
	const char *name = cg_fnname (fn);
	const int num = -cg_df[fn].first_statement;
	size_t i;
	for (i = 0; i < sizeof (cg_bis) / sizeof (cg_bis[0]); i++)
		if (cg_bis[i].num == num && !strcmp (cg_bis[i].name, name) &&
			(cg_bis[i].n == nargs || (cg_bis[i].n < 0 && nargs >= 1)))
			return &cg_bis[i];
	return NULL;
}

// A return's operand is a scalar / a vector by its def (no def: neither; the VM's 3-slot copy then).
static int fr_scalarop (int s)
{
	const QCC_def_t *d = cg_sref (s, 0)->sym;
	return d && d->type && d->type->type != ev_vector && d->type->type != ev_struct && d->type->type != ev_union &&
		   d->arraysize <= 1;
}
static int fr_vectorop (int s)
{
	const QCC_def_t *d = cg_sref (s, 0)->sym;
	return d && d->type && d->type->type == ev_vector && !cg_sref (s, 0)->ofs;
}

// One statement in frame mode (cg_statement's forms on the frame's C++ locals).
static void fr_statement (cgbuf_t *b, int s)
{
	const int op = (int)cg_st[s].op;
	const char *const binf[] = {NULL, "*", NULL, NULL, NULL, "/", "+", NULL, "-"};
	cgbuf_t *x = &fr_eb[3];
	const char *A, *B;
	char lit[64];
	x->n = 0;
	fr_curbool = (op >= 10 && op <= 16) || (op >= 18 && op <= 23) || (op >= 44 && op <= 48) || op == 62 || op == 63;
	cb_puts (b, "\t");
	switch (op)
	{
	case 1: case 5: case 6: case 8: // MUL_F DIV_F ADD_F SUB_F
		A = fr_opp (0, s, 0, K_F); B = fr_opp (1, s, 1, K_F);
		cb_printf (x, "%s %s %s", A, binf[op], B); fr_w (b, s, 2, K_F, x->p);
		break;
	case 2: // MUL_V (dot)
		A = fr_op (0, s, 0, K_V); B = fr_op (1, s, 1, K_V);
		cb_printf (x, "qdot(%s, %s)", A, B); fr_w (b, s, 2, K_F, x->p);
		break;
	case 3: case 4: case 7: case 9: // MUL_FV MUL_VF ADD_V SUB_V
		fr_wantf = op == 3;
		A = fr_opp (0, s, 0, op == 3 ? K_F : K_V);
		fr_wantf = op == 4;
		B = fr_opp (1, s, 1, op == 4 ? K_F : K_V);
		fr_wantf = 0;
		cb_printf (x, "%s %s %s", A, op == 7 ? "+" : op == 9 ? "-" : "*", B); fr_w (b, s, 2, K_V, x->p);
		break;
	case 10: case 15: case 20: case 21: case 22: case 23: case 62: case 63: // EQ_F NE_F LE GE LT GT AND OR
	{
		const char *o = op == 10 ? "==" : op == 15 ? "!=" : op == 20 ? "<=" : op == 21 ? ">=" : op == 22 ? "<" :
						op == 23 ? ">" : op == 62 ? "&&" : "||";
		A = fr_opp (0, s, 0, K_F); B = fr_opp (1, s, 1, K_F);
		cb_printf (x, "%s %s %s", A, o, B); fr_w (b, s, 2, K_F, x->p);
		break;
	}
	case 11: case 16: // EQ_V NE_V
		A = fr_op (0, s, 0, K_V); B = fr_op (1, s, 1, K_V);
		cb_printf (x, "%s(%s, %s)", op == 11 ? "qveq" : "qvne", A, B); fr_w (b, s, 2, K_F, x->p);
		cg_immcomment (b, s, 0, op);
		cg_immcomment (b, s, 1, op);
		break;
	case 12: case 17: // EQ_S NE_S
		A = fr_op (0, s, 0, K_I); B = fr_op (1, s, 1, K_I);
		cb_printf (x, "%s(%s, %s)", op == 12 ? "QCPP_SEQ" : "QCPP_SNE", A, B); fr_w (b, s, 2, K_F, x->p);
		cg_immcomment (b, s, 0, op);
		cg_immcomment (b, s, 1, op);
		break;
	case 13: case 14: case 18: case 19: // EQ_E EQ_FNC NE_E NE_FNC
		A = fr_opp (0, s, 0, K_I); B = fr_opp (1, s, 1, K_I);
		cb_printf (x, "%s %s %s", A, op <= 14 ? "==" : "!=", B); fr_w (b, s, 2, K_F, x->p);
		break;
	case 24: case 26: case 27: case 28: case 29: // LOAD_F LOAD_S LOAD_ENT LOAD_FLD LOAD_FNC
	{
		const int fs = mem_constfield (s), ek = op == 24 ? K_F : K_I;
		A = fr_op (0, s, 0, K_I);
		if (fs >= 0) // the field's member
		{
			const int mk = fl_mem[fs].kind;
			cb_printf (x, "%sE(%s)->", mk == ek ? "" : ek == K_I ? "QI(" : "QF(", A);
			mem_path (x, fl_mem, fs);
			if (mk != ek)
				cb_puts (x, ")");
		}
		else
		{
			B = fr_fieldop (1, s);
			cb_printf (x, "%s(%s, %s)", op == 24 ? "QCPP_LOADF" : "QCPP_LOAD", A, B);
		}
		fr_w (b, s, 2, ek, x->p);
		break;
	}
	case 25: // LOAD_V
	{
		const int fs = mem_constfield (s);
		A = fr_op (0, s, 0, K_I);
		if (fs >= 0 && fl_mem[fs].esize == 3 && fl_mem[fs].base == fs)
			cb_printf (x, "E(%s)->%s", A, fl_mem[fs].name);
		else
		{
			B = fr_fieldop (1, s);
			cb_printf (x, "QCPP_LOADV3(%s, %s)", A, B);
		}
		fr_w (b, s, 2, K_V, x->p);
		break;
	}
	case 30: // ADDRESS (folded into its STOREP: the arguments of QSETF/QSETI/QSETV)
		A = fr_op (0, s, 0, K_I); B = fr_fieldop (1, s);
		if (fr_foldv[s])
		{
			cb_printf (x, "%s, %s, %d", A, B, s);
			fr_w (b, s, 2, K_ADDR, x->p);
		}
		else
		{
			cb_printf (x, "QCPP_ADDRESS(%s, %s, %d)", A, B, s);
			fr_w (b, s, 2, K_I, x->p);
		}
		break;
	case 31: case 33: case 34: case 35: case 36: // STORE_F STORE_S STORE_ENT STORE_FLD STORE_FNC (bit copies)
	{
		const int ck = fr_natkind (s, 0, op == 31 ? K_F : K_I); // (in the source's own kind)
		if (cg_ofs (s, 0) == cg_ofs (s, 1) && !fr_foldv[s])
		{
			fr_op (0, s, 0, ck); // (its read: a pending fold is consumed)
			cb_puts (b, "// (a copy to itself)");
			break;
		}
		if (ck == K_F && cg_is_immediate (s, 0) && cg_floatlit (qcc_pr_globals[cg_st[s].a]._float, lit, sizeof (lit)))
			fr_w (b, s, 1, K_F, lit);
		else
			fr_w (b, s, 1, ck, fr_op (0, s, 0, ck));
		cg_immcomment (b, s, 0, op);
		break;
	}
	case 32: // STORE_V
		fr_w (b, s, 1, K_V, fr_op (0, s, 0, K_V));
		cg_immcomment (b, s, 0, op);
		break;
	case 37: case 38: case 39: case 40: case 41: case 42: // STOREP_* (a field store: QSET* with its ADDRESS)
	{
		const unsigned bo = cg_ofs (s, 1);
		const int addr = fr_isframe (bo) && fr_pendk[fr_var[bo]] == K_ADDR;
		A = fr_op (0, s, 0, op == 38 ? K_V : addr && op == 37 ? K_F : K_I);
		if (addr)
		{
			const int v = fr_var[bo];
			fr_pendk[v] = -1;
			cb_printf (b, "%s(%s, %s);", op == 38 ? "QSETV3" : op == 37 ? "QSETF" : "QSETI", fr_pend[v].p, A);
		}
		else
		{
			B = fr_op (1, s, 1, K_I);
			cb_printf (b, "%s(%s, %s);", op == 38 ? "QCPP_STOREPV3" : "QCPP_STOREP", B, A);
		}
		cg_immcomment (b, s, 0, op);
		break;
	}
	case 0: case 43: // DONE RETURN
	{
		const unsigned a = cg_ofs (s, 0);
		const int rk = cg_sig[fr_fn] ? cg_rk[fr_fn] : -1;
		// qcconv2: a typed function returns its value in C++ (QRET: the value, then the exit), not through
		// OFS_RETURN: its callers take the C++ value, and the table's thunk stores it there for the engine and the
		// function values. Returns of another width than the declared type's (FTEQCC's ArrayGet* of a vector array is
		// declared float and returns a vector) and returns of garbage (a non-void function's `return;`) keep the VM's
		// slot copies below.
		if (rk >= 0 && a != 0)
		{
			int val = 0;
			if (a == OFS_RETURN && fr_retcallon)
				val = 1; // (a call folded into its return)
			else if (!fr_isframe (a))
				val = rk == K_V ? fr_retw (fr_fn) == 3 && fr_vectorop (s) : fr_retw (fr_fn) == 1 && fr_scalarop (s);
			else
			{
				const cgvar_t *v = &fr_vars[fr_var[a]];
				val = rk == K_V ? v->kind == K_V && v->base == (int)a : v->kind != K_V;
			}
			if (val)
			{
				cb_printf (b, "return QRET(%s);", fr_op (0, s, 0, rk));
				break;
			}
		}
		if (rk < 0 && cg_sig[fr_fn] && !a && !cg_voidret[fr_fn])
		{
			cb_puts (b, "QCPP_LEAVE(); return;"); // (a typed void function: its thunk makes OP_DONE's copy)
			break;
		}
		if (!fr_isframe (a) && a != 0 && fr_retw (fr_fn) == 1 && fr_scalarop (s))
		{
			const int rk1 = fr_retkind (fr_fn);
			cb_printf (b, "%s(OFS_RETURN) = %s; ", rk1 == K_F ? "F" : "I", fr_op (0, s, 0, rk1));
			cb_printf (b, "QCPP_LEAVE(); return%s;", fr_retread ());
			break;
		}
		if (!fr_isframe (a) && a != 0 && fr_retw (fr_fn) == 3 && fr_vectorop (s))
		{
			cb_printf (b, "QSETV(OFS_RETURN, %s); QCPP_LEAVE(); return%s;", fr_op (0, s, 0, K_V), fr_retread ());
			break;
		}
		if (!fr_isframe (a))
		{
			if (!a)
				cb_printf (b, "QCPP_DONE(); return%s;", fr_retread ());
			else
			{
				cb_puts (b, "QCPP_RETURNG("); cg_ofsexpr (b, s, 0); cb_printf (b, "); return%s;", fr_retread ());
			}
			break;
		}
		{
			const cgvar_t *v = &fr_vars[fr_var[a]];
			const int w = fr_retw (fr_fn);
			if (v->kind == K_V && v->base == (int)a)
				cb_printf (b, "QSETV(OFS_RETURN, %s); ", fr_op (0, s, 0, K_V));
			else if (w == 1 && v->kind != K_V)
			{
				const int vk = v->kind;
				cb_printf (b, "%s(OFS_RETURN) = %s; ", vk == K_F ? "F" : "I", fr_op (0, s, 0, vk));
			}
			else
			{
				int k;
				for (k = 0; k < w; k++)
				{
					cb_printf (b, "I(OFS_RETURN + %d) = ", k);
					if (fr_isframe (a + k))
						fr_slotexpr (b, a + k, K_I);
					else
						cb_printf (b, "I(%u)", a + k);
					cb_puts (b, "; ");
				}
			}
			cb_printf (b, "QCPP_LEAVE(); return%s;", fr_retread ());
		}
		break;
	}
	case 44: // NOT_F
		cb_printf (x, "!%s", fr_opp (0, s, 0, K_F)); fr_w (b, s, 2, K_F, x->p);
		break;
	case 45: // NOT_V
		cb_printf (x, "qvnot(%s)", fr_op (0, s, 0, K_V)); fr_w (b, s, 2, K_F, x->p);
		break;
	case 46: case 47: case 48: // NOT_S NOT_ENT NOT_FNC
		cb_printf (x, "%s(%s)", op == 46 ? "QCPP_SNOT" : op == 47 ? "QCPP_ENOT" : "!", fr_op (0, s, 0, K_I));
		fr_w (b, s, 2, K_F, x->p);
		cg_immcomment (b, s, 0, op);
		break;
	case 49: case 50: // IF IFNOT (on the bits, as the VM; a comparison's 0 or 1 is its truth: as it is)
	{
		const unsigned ao = cg_ofs (s, 0);
		const int pb = fr_isframe (ao) && fr_pendk[fr_var[ao]] == K_F && fr_pendb[fr_var[ao]];
		if (pb)
			fr_pendk[fr_var[ao]] = K_I; // (read as the bits' kind: the expression as it is)
		cb_printf (b, op == 49 ? "if (%s) goto s%d;" : "if (!%s) goto s%d;", op == 49 ? fr_op (0, s, 0, K_I) : fr_opp (0, s, 0, K_I),
				   s + (int)cg_st[s].b);
		break;
	}
	case 61: // GOTO
		cb_printf (b, "goto s%d;", s + (int)cg_st[s].a);
		break;
	case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: // CALL0-8
	{
		const int fn = cg_callee (s);
		if (fr_callv[s]) // QCALL(s, qc::f, args), QBUILTIN(s, qb::name, args), QCALLD(s, function value, args)
		{
			// qcconv2: a typed function called as itself (`qc::f(a, b)`: its value in C++); a builtin, an untyped
			// function or a function value with its arguments to OFS_PARM* (QBUILTIN: the builtin's engine function
			// straight). No statement numbers, no profile credit: the counts credit the function itself.
			cgbuf_t *const c = &fr_retcall;
			int k, typed = 0, nargs = 0;
			const cgbi_t *const bi = fn > 0 && cg_df[fn].first_statement <= 0 ? cg_inlinebi (fn, op - 51) : NULL;
			c->n = 0;
			if (bi) // (a builtin the runtime has as a C++ function: qbi::vlen(v), its value returned)
				cb_printf (c, "qbi::%s(", bi->cpp), typed = 2;
			else if (fn > 0 && cg_df[fn].first_statement <= 0)
				cb_printf (c, "QBUILTIN(qb::%s", cg_nameset_get (&cg_bnames, cg_fnname (fn), (unsigned)fn));
			else if (fn > 0 && cg_fname[fn] && cg_sig[fn])
				cb_printf (c, "qc::%s(", cg_fname[fn]), typed = 1; // (fewer arguments: the rest below)
			else if (fn > 0 && cg_fname[fn])
				cb_printf (c, "QCALL(qc::%s", cg_fname[fn]);
			else
				cb_printf (c, "QCALLD(%s", fr_op (0, s, 0, K_I));
			fr_retcallrk = typed == 1 ? cg_rk[fn] : typed == 2 ? bi->rk : -2;
			fr_retcallvr = typed == 1 && cg_voidret[fn];
			fr_nbi += typed == 2;
			for (k = 0; k < op - 51; k++)
			{
				// (a typed callee's parameter in its kind: bit casts)
				const int pk = typed == 2 ? bi->pk : fr_retcallrk != -2 ? cg_pk[fn * 8 + k] : fr_argk[k];
				cb_puts (c, typed && !nargs++ ? "" : ", ");
				if (pk != fr_argk[k] && pk != K_V && fr_argk[k] != K_V)
					cb_printf (c, "%s(%s)", pk == K_I ? "QI" : "QF", fr_args[k].p);
				else
					cb_puts (c, fr_args[k].p);
			}
			// a typed callee's parameters past the call's arguments: what the VM's entry copies, the slots' values
			for (k = op - 51; typed == 1 && k < (int)cg_df[fn].numparms; k++)
			{
				const int pk = cg_pk[fn * 8 + k];
				cb_printf (c, "%s%s(OFS_PARM%d)", !nargs++ ? "" : ", ", pk == K_F ? "F" : pk == K_I ? "I" : "QV", k);
			}
			cb_puts (c, ")");
			if (fr_callv[s] == 2)
			{
				fr_retcallon = 1; // (the next statement's read of OFS_RETURN)
				b->n--, b->p[b->n] = 0; // (no line: the tab)
				return;
			}
			// a typed call's value where a later statement of the block reads OFS_RETURN (the VM's slot after the
			// call: its return's copy, or a void function's OP_DONE copy)
			if (typed && fr_retreadlater (s))
			{
				const int rk = fr_retcallrk;
				if (rk == K_V)
					cb_printf (b, "QSETV(OFS_RETURN, %s);", c->p);
				else if (rk >= 0)
					cb_printf (b, "%s(OFS_RETURN) = %s;", rk == K_F ? "F" : "I", c->p);
				else if (fr_retcallvr)
					cb_printf (b, "%s;", c->p); // (it leaves its value in OFS_RETURN itself)
				else
					cb_printf (b, "%s; QCPP_DONEG();", c->p);
				fr_nretstores++;
				break;
			}
			cb_printf (b, "%s;", c->p);
			break;
		}
		{
			int ak;
			for (ak = cg_h2argc (s) >= 2 ? 2 : cg_h2argc (s); ak >= 1; ak--)
			{
				// Hexen II: the first arguments from c then b, as the VM copies them (a global's three slots by offset)
				// (a global by name: G->x, fld::x, a literal, QSTR; a typed store of the argument's own width, which is
				// all a callee reads: cg_h2argcheck)
				const int kind = cg_h2argkind (s, ak);
				cg_h2argcheck (s, fn, ak, kind);
				if (kind == K_V)
					cb_printf (b, "QSETV(OFS_PARM%d, %s); ", ak - 1, fr_op (0, s, ak, K_V));
				else
					cb_printf (b, "%s(OFS_PARM%d) = %s; ", kind == K_F ? "F" : "I", ak - 1, fr_op (0, s, ak, kind));
			}
		}
		if (fn > 0 && cg_df[fn].first_statement <= 0)
			cb_printf (b, "QCPP_BUILTIN(%d, %d, %d); // %s", s, op - 51, fn, cg_fnname (fn));
		else if (fn > 0 && cg_fname[fn])
			cb_printf (b, "QCPP_CALL(%d, %d, %s::%s);", s, op - 51, cg_sig[fn] ? "qct" : "qc", cg_fname[fn]);
		else
			cb_printf (b, "QCPP_CALLD(%d, %d, %s);", s, op - 51, fr_op (0, s, 0, K_I));
		break;
	}
	case 60: // STATE (Hexen II's: its fields' offsets, HX_FRAME_TIME)
		A = fr_op (0, s, 0, K_F); B = fr_op (1, s, 1, K_I);
		cb_printf (b, "%s(%s, %s);", cg_h2 () ? "QCPP_H2_STATE" : "QCPP_STATE", A, B);
		break;
	// Hexen II (uHexen2's pr_exec.c; the macros: Tools/hexen2/rt/h2_rt.h). b of a read-modify-write store and a of
	// FETCH_GBL are globals here (fr_build), never frame slots.
	case 66: case 70: case 72: case 76: // MULSTORE_F DIVSTORE_F ADDSTORE_F SUBSTORE_F: b op= a
		A = fr_opp (0, s, 0, K_F); B = fr_opp (1, s, 1, K_F);
		cb_printf (x, "%s %s %s", B, op == 66 ? "*" : op == 70 ? "/" : op == 72 ? "+" : "-", A); fr_w (b, s, 1, K_F, x->p);
		break;
	case 67: case 73: case 77: // MULSTORE_VF ADDSTORE_V SUBSTORE_V
		if (!fr_isframe (cg_ofs (s, 0)))
		{
			// a global a may overlap b (a global here): by offset, the VM's component order
			cb_printf (b, "%s(%u, %u);", op == 67 ? "QCPP_H2_MULSTORE_VF" : op == 73 ? "QCPP_H2_ADDSTORE_V" : "QCPP_H2_SUBSTORE_V",
					   cg_ofs (s, 1), cg_ofs (s, 0));
			break;
		}
		A = fr_opp (0, s, 0, op == 67 ? K_F : K_V); B = fr_opp (1, s, 1, K_V);
		cb_printf (x, "%s %s %s", B, op == 67 ? "*" : op == 73 ? "+" : "-", A); fr_w (b, s, 1, K_V, x->p);
		break;
	case 88: case 90: // BITSETSTORE_F BITCLRSTORE_F
		A = fr_opp (0, s, 0, K_F); B = fr_opp (1, s, 1, K_F);
		cb_printf (x, "(float)((int)%s %s(int)%s)", B, op == 88 ? "| " : "& ~", A); fr_w (b, s, 1, K_F, x->p);
		break;
	case 68: case 71: case 74: case 78: // MULSTOREP_F DIVSTOREP_F ADDSTOREP_F SUBSTOREP_F: c = (e.f op= a)
		A = fr_op (0, s, 0, K_F); B = fr_op (1, s, 1, K_I);
		cb_printf (x, "QCPP_H2_%sSTOREP_F(%s, %s)", op == 68 ? "MUL" : op == 71 ? "DIV" : op == 74 ? "ADD" : "SUB", B, A);
		fr_w (b, s, 2, K_F, x->p);
		break;
	case 69: case 75: case 79: // MULSTOREP_VF ADDSTOREP_V SUBSTOREP_V
		if (!fr_isframe (cg_ofs (s, 0)) && !fr_isframe (cg_ofs (s, 2)))
		{
			// c and a both globals may overlap: by offset, the VM's component order
			B = fr_op (1, s, 1, K_I);
			cb_printf (b, "%s(%u, %s, %u);", op == 69 ? "QCPP_H2_MULSTOREP_VO" : op == 75 ? "QCPP_H2_ADDSTOREP_VO" : "QCPP_H2_SUBSTOREP_VO",
					   cg_ofs (s, 2), B, cg_ofs (s, 0));
			break;
		}
		A = fr_op (0, s, 0, op == 69 ? K_F : K_V); B = fr_op (1, s, 1, K_I);
		cb_printf (x, "QCPP_H2_%sSTOREP_V(%s, %s)", op == 69 ? "MUL" : op == 75 ? "ADD" : "SUB", B, A);
		fr_w (b, s, 2, K_V, x->p);
		break;
	case 80: case 82: case 83: case 84: // FETCH_GBL_F/S/E/FNC: c = a[b]
		B = fr_op (1, s, 1, K_F);
		cb_printf (x, "QCPP_H2_FETCH_GBL_%s(%u, %s, %d)", op == 80 ? "F" : "I", cg_ofs (s, 0), B, s);
		fr_w (b, s, 2, op == 80 ? K_F : K_I, x->p);
		break;
	case 81: // FETCH_GBL_V (c a global may overlap the array: by offset, the VM's component order)
		B = fr_op (1, s, 1, K_F);
		if (!fr_isframe (cg_ofs (s, 2)))
		{
			cb_printf (b, "QCPP_H2_FETCH_GBL_VO(%u, %u, %s, %d);", cg_ofs (s, 2), cg_ofs (s, 0), B, s);
			break;
		}
		cb_printf (x, "QCPP_H2_FETCH_GBL_V(%u, %s, %d)", cg_ofs (s, 0), B, s);
		fr_w (b, s, 2, K_V, x->p);
		break;
	case 85: case 86: // CSTATE CWSTATE (self's think: this function)
		A = fr_op (0, s, 0, K_F); B = fr_op (1, s, 1, K_F);
		cb_printf (b, "%s(%s, %s, %d);", op == 85 ? "QCPP_H2_CSTATE" : "QCPP_H2_CWSTATE", A, B, fr_fn);
		break;
	case 87: // THINKTIME
		A = fr_op (0, s, 0, K_I); B = fr_op (1, s, 1, K_F);
		cb_printf (b, "QCPP_H2_THINKTIME(%s, %s, %d);", A, B, s);
		break;
	case 89: case 91: // BITSETSTOREP_F BITCLRSTOREP_F (no c)
		A = fr_op (0, s, 0, K_F); B = fr_op (1, s, 1, K_I);
		cb_printf (b, "%s(%s, %s);", op == 89 ? "QCPP_H2_BITSETSTOREP_F" : "QCPP_H2_BITCLRSTOREP_F", B, A);
		break;
	case 92: cb_puts (b, "F(OFS_RETURN) = QCPP_H2_RAND0();"); break; // RAND*: OFS_RETURN, whatever c names
	case 93: A = fr_op (0, s, 0, K_F); cb_printf (b, "F(OFS_RETURN) = QCPP_H2_RAND1(%s);", A); break;
	case 94:
		A = fr_op (0, s, 0, K_F); B = fr_op (1, s, 1, K_F);
		cb_printf (b, "F(OFS_RETURN) = QCPP_H2_RAND2(%s, %s);", A, B);
		break;
	case 95: cb_puts (b, "QCPP_H2_VSET(OFS_RETURN, QCPP_H2_RANDV0());"); break;
	case 96: A = fr_op (0, s, 0, K_V); cb_printf (b, "QCPP_H2_VSET(OFS_RETURN, QCPP_H2_RANDV1(%s));", A); break;
	case 97:
		A = fr_op (0, s, 0, K_V); B = fr_op (1, s, 1, K_V);
		cb_printf (b, "QCPP_H2_VSET(OFS_RETURN, QCPP_H2_RANDV2(%s, %s));", A, B);
		break;
	case 98: // SWITCH_F: its value (the VM's switch register), then its case table
		cb_printf (b, "qcpp_sw = %s; goto s%d;", fr_op (0, s, 0, K_F), s + (int)cg_st[s].b);
		break;
	case 103: // CASE (the float switch's: the only one Hexen II runs)
		cb_printf (b, "if (qcpp_sw == %s) goto s%d;", fr_opp (0, s, 0, K_F), s + (int)cg_st[s].b);
		break;
	case 104: // CASERANGE
		A = fr_opp (0, s, 0, K_F); B = fr_opp (1, s, 1, K_F);
		cb_printf (b, "if (qcpp_sw >= %s && qcpp_sw <= %s) goto s%d;", A, B, s + (int)cg_st[s].c);
		break;
	case 64: case 65: // BITAND BITOR (no compile-time float-to-int folding)
		A = fr_opp (0, s, 0, K_F); B = fr_opp (1, s, 1, K_F);
		cb_printf (x, "(float)((int)%s %s (int)%s)", A, op == 64 ? "&" : "|", B); fr_w (b, s, 2, K_F, x->p);
		break;
	default:
		externs->Printf ("qcc_cpp: statement %d: opcode %d has no C++ form\n", s, op);
		cg_errors++;
		cb_printf (b, "#error \"opcode %d\"", op);
	}
	cb_puts (b, "\n");
}

// A parameter slot's value from the typed function's C++ parameter (src: its OFS_PARM* slot) as kind, or from the
// slot (an untyped function's).
static void fr_parmval (cgbuf_t *b, int src, int kind)
{
	const int k = (src - OFS_PARM0) / 3, j = (src - OFS_PARM0) % 3;
	if (!cg_sig[fr_fn])
	{
		cb_printf (b, "%s(", kind == K_F ? "F" : kind == K_I ? "I" : "QV");
		fr_parmname (b, src);
		cb_puts (b, ")");
		return;
	}
	{
		const int pk = cg_pk[fr_fn * 8 + k], sk = pk == K_V ? K_F : pk;
		if (kind == K_V)
			cb_printf (b, "p%d", k);
		else if (pk == K_V)
			cb_printf (b, kind == K_I ? "QI(p%d.%c)" : "p%d.%c", k, "xyz"[j]);
		else
			cb_printf (b, sk == kind ? "p%d" : kind == K_I ? "QI(p%d)" : "QF(p%d)", k);
	}
}

// The parameter slot OFS_PARM* that the VM copies into frame slot o at entry, or -1.
static int fr_parmsrc (int o)
{
	int k, i, p = fr_ps;
	for (k = 0; k < (int)cg_df[fr_fn].numparms; k++)
		for (i = 0; i < cg_df[fr_fn].parm_size[k]; i++, p++)
			if (p == o)
				return OFS_PARM0 + k * 3 + i;
	return -1;
}
static void fr_parmname (cgbuf_t *b, int src)
{
	const int k = (src - OFS_PARM0) / 3, i = (src - OFS_PARM0) % 3;
	if (i)
		cb_printf (b, "OFS_PARM%d + %d", k, i);
	else
		cb_printf (b, "OFS_PARM%d", k);
}

// The frame's declarations: parameters from OFS_PARM*, slots read before written from their global slots.
static void fr_decls (cgbuf_t *out)
{
	static const char *const tn[6] = {"float", "int", "glm::vec3", "", "", "bool"};
	static const int kinds[4] = {K_F, K_I, K_V, K_B};
	int i, k, kind, ki;
	cgbuf_t later = {0}, pl = {0};
	for (ki = 0; ki < 4; ki++)
	{
		kind = kinds[ki];
		int plain = 0;
		for (i = 0; i < fr_nvars; i++)
		{
			const cgvar_t *v = &fr_vars[i];
			int src0 = fr_parmsrc (v->base), contiguous = 1, anyparm = 0;
			if (v->kind != kind || (!v->rused && !v->wused))
				continue;
			for (k = 0; k < 8 && cg_sig[fr_fn]; k++)
				if (fr_pexact[k] == i)
					break;
			if (cg_sig[fr_fn] && k < 8)
				continue; // (the C++ parameter itself)
			for (k = 0; k < v->n; k++)
			{
				const int src = fr_parmsrc (v->base + k);
				anyparm |= src >= 0;
				contiguous &= src >= 0 && src == src0 + k;
			}
			if (contiguous || (!anyparm && v->init))
			{
				cb_printf (out, "\t%s%s %s = ", v->rused ? "" : "[[maybe_unused]] ", tn[kind], v->name);
				if (contiguous)
					fr_parmval (out, src0, kind);
				else
					cb_printf (out, "%s(%d)", kind == K_F ? "F" : kind == K_I ? "I" : "QV", v->base);
				cb_puts (out, v->init && !contiguous ? "; // (read before written on a path: the VM's slot)\n" : ";\n");
				continue;
			}
			if (anyparm) // (a parameter split over vars, or a var over parameters: slot by slot)
				for (k = 0; k < v->n; k++)
				{
					const int src = fr_parmsrc (v->base + k);
					char e[64];
					if (src < 0 && !fr_flag[v->base + k])
						continue;
					if (src >= 0)
					{
						cgbuf_t pv = {0};
						fr_parmval (&pv, src, v->kind == K_I ? K_I : K_F);
						snprintf (e, sizeof (e), "%s", pv.p);
						free (pv.p);
					}
					else
						snprintf (e, sizeof (e), "%s(%d)", v->kind == K_I ? "I" : "F", v->base + k);
					cb_puts (&later, "\t");
					fr_wslot (&later, (unsigned)(v->base + k), v->kind == K_I ? K_I : K_F, e);
					cb_puts (&later, "\n");
				}
			if (!v->rused)
			{
				cb_printf (out, "\t[[maybe_unused]] %s %s;\n", tn[kind], v->name);
				continue;
			}
			cb_printf (&pl, plain ? ", %s" : "\t%s %s", plain ? v->name : tn[kind], v->name);
			plain++;
		}
		if (plain)
		{
			cb_putn (out, pl.p, pl.n);
			cb_puts (out, ";\n");
			pl.n = 0;
		}
	}
	if (later.n)
		cb_putn (out, later.p, later.n);
	free (later.p);
	free (pl.p);
}

// The length of the straight-line block from statement s (to a jump, call or return, or the next label).
static int cg_blocklen (int s, int end, const unsigned char *label)
{
	int e = s + 1;
	while (e < end && !(label[e] & CG_TARGET) && !cg_endsblock ((int)cg_st[e - 1].op))
		e++;
	return e - s;
}

// ---- one function ----
static void cg_function (cgbuf_t *out, int fn, int first, int end, unsigned char *label)
{
	cgbuf_t body = {0};
	int s, lastline = -1, blockstart, nlive;
	const QCC_function_t *f = &functions[fn];
	const char *fname = f->filen ? f->filen : "";

	cg_nameset_clear (&cg_lnames);
	cg_ldecl.n = 0;
	if (cg_ldecl.p)
		cg_ldecl.p[0] = 0;

	// Which statements run (CG_LIVE: reached from the entry by falling through or a jump) and which are jump targets
	// of those (CG_TARGET: a label). Statements no path reaches (QuakeC's implicit `return` after an explicit one,
	// code after a `return` in a block, and jumps out of such code) are left out, so the C++ has no unreachable code
	// (MSVC C4702) and no unused labels; they never run, so nothing the VM does changes.
	for (s = first; s < end; s++)
		label[s] = 0;
	{
		int *stack = (int *)malloc (sizeof (int) * (size_t)(end - first + 1)), sp = 0;
		label[first] |= CG_LIVE;
		stack[sp++] = first;
		while (sp)
		{
			const int at = stack[--sp];
			int next[2], jk, k;
			const int nn = cg_next (at, next, &jk);
			for (k = 0; k < nn; k++)
			{
				const int t = next[k];
				const int jump = k == jk;
				if (t < first || t >= end)
				{
					if (jump || t != end) // (falling off the end: the next function's code, an error below)
					{
						externs->Printf ("qcc_cpp: %s: jump out of the function at statement %d\n", cg_fnname (fn), at);
						cg_errors++;
					}
					else
					{
						externs->Printf ("qcc_cpp: %s: runs past its last statement\n", cg_fnname (fn));
						cg_errors++;
					}
					continue;
				}
				if (jump)
					label[t] |= CG_TARGET;
				if (!(label[t] & CG_LIVE))
				{
					label[t] |= CG_LIVE;
					stack[sp++] = t;
				}
			}
		}
		free (stack);
	}
	fr_lab = label; // (fr_retreadlater's look-ahead, in the folds and the emission)
	fr_end = end;
	fr_on = fr_build (fn, first, end, label);
	if (fr_on)
		fr_folds (first, end, label);
	fr_nfunc++;
	fr_nfallback += !fr_on;
	// the live statements (a call's count) and each loop's size at its header (the jump back's source - header + 1)
	nlive = 0;
	for (s = first; s < end; s++)
		fr_loopn[s] = 0;
	for (s = first; s < end; s++)
	{
		const int op = (int)cg_st[s].op;
		int next[2], nn, j;
		if (!(label[s] & CG_LIVE))
			continue;
		nlive++;
		nn = cg_next (s, next, NULL);
		for (j = 0; j < nn; j++)
			if (next[j] <= s && next[j] >= first)
				fr_loopn[next[j]] = 1;
	}
	for (s = first; s < end; s++) // (each loop header's count: its block)
		if (fr_loopn[s])
			fr_loopn[s] = cg_blocklen (s, end, label);
	nlive = cg_blocklen (first, end, label); // (frame mode: counted by QCPP_ENTERF)
	fr_lab = label;
	fr_end = end;
	cg_fnnow = fn;
	cg_hassw = 0;
	for (s = first; s < end; s++)
		if (label[s] & CG_LIVE)
		{
			const unsigned op = cg_st[s].op;
			cg_hassw |= op == 98;
			if ((op >= 66 && op <= 104) || (op == 60 && cg_h2 ()))
				cg_nh2[op]++;
		}
	cg_loadsrc (fname);
	blockstart = 1;
	for (s = first; s < end; s++)
	{
		const int line = (int)statements[s].linenum;
		if (!(label[s] & CG_LIVE))
			continue;
		if (line != lastline && line > 0)
		{
			lastline = line;
			if (line <= cg_srcnum)
			{
				cb_puts (&body, "\t// ");
				cg_comment_text (&body, cg_srclines[line - 1], 160);
				cb_puts (&body, "\n");
			}
		}
		if (label[s] & CG_TARGET)
		{
			cb_printf (&body, "s%d:\n", s);
			blockstart = 1;
		}
		if (fr_on)
		{
			// step 1.5: one count a call (the function's statements) and one a loop iteration (the loop's), the
			// runaway limit checked there; `profile`, thinkcost() and instr_total read these counts
			if (fr_loopn[s])
				cb_printf (&body, "\tQCPP_LOOP(%d);\n", fr_loopn[s]);
			blockstart = 0;
		}
		if (blockstart)
		{
			int e = s + 1;
			while (e < end && !(label[e] & CG_TARGET) && !cg_endsblock ((int)cg_st[e - 1].op))
				e++;
			cb_printf (&body, "\tQCPP_COUNT(%d, %d);\n", e - s, s);
			blockstart = 0;
		}
		if (fr_on && !fr_foldv[s] && (fr_argv[s] || fr_callv[s] == 2))
		{
			cgbuf_t *const dummy = &fr_eb[2]; // (an argument, or a call its reader writes)
			dummy->n = 0;
			fr_wantf = fr_argv[s] != 0;
			fr_statement (dummy, s);
			fr_wantf = 0;
		}
		else if (fr_on && fr_foldv[s])
		{
			cgbuf_t *const dummy = &fr_eb[2]; // (fr_statement leaves the expression with its temp)
			int k;
			dummy->n = 0;
			for (k = 0; k < fr_nvars && fr_foldv[s] == 2; k++) // (a dropped store's reads name nothing)
				fr_rusedsave[k] = (unsigned char)fr_vars[k].rused;
			fr_statement (dummy, s);
			for (k = 0; k < fr_nvars && fr_foldv[s] == 2; k++)
				fr_vars[k].rused = fr_rusedsave[k];
		}
		else if (fr_on)
			fr_statement (&body, s);
		else
			cg_statement (&body, s);
		if (fr_on && fr_retcallon && fr_callv[s] != 2)
		{
			externs->Printf ("qcc_cpp: %s: statement %d did not take the call before it\n", cg_fnname (fn), s);
			cg_errors++;
			fr_retcallon = 0;
		}
		if (cg_endsblock ((int)cg_st[s].op))
			blockstart = 1;
	}

	if (!cg_sig[fn] && fr_on)
		cb_printf (out, "\n// %s:%d\nvoid %s ()\n{\n\tQCPP_ENTERF(%d, %d);\n", fname, f->line, cg_fname[fn], fn, nlive);
	else if (!cg_sig[fn])
		cb_printf (out, "\n// %s:%d\nvoid %s ()\n{\n\tQCPP_ENTER(%d);\n", fname, f->line, cg_fname[fn], fn);
	else
	{
		int k, o = (int)cg_df[fn].parm_start;
		cb_printf (out, "\n// %s:%d\n%s %s (", fname, f->line, cg_rk[fn] < 0 ? "void" : cg_ktype[(int)cg_rk[fn]], cg_fname[fn]);
		for (k = 0; k < 8; k++)
			fr_pexact[k] = -1;
		for (k = 0; k < (int)cg_df[fn].numparms; k++)
		{
			const int pk = cg_pk[fn * 8 + k], w = cg_df[fn].parm_size[k];
			int used = 0, i;
			cb_printf (out, k ? ", %s" : "%s", cg_ktype[pk]);
			fr_pexact[k] = -1;
			if (fr_on)
			{
				for (i = 0; i < w; i++)
					if (fr_isframe ((unsigned)(o + i)) && fr_var[o + i] >= 0 &&
						(fr_vars[fr_var[o + i]].rused || fr_vars[fr_var[o + i]].wused))
						used = 1;
				if (used && fr_isframe ((unsigned)o) && fr_var[o] >= 0 && fr_vars[fr_var[o]].base == o && fr_vars[fr_var[o]].n == w &&
					(fr_vars[fr_var[o]].kind == pk || (fr_vars[fr_var[o]].kind == K_V && pk == K_V)))
					fr_pexact[k] = fr_var[o];
			}
			if (fr_pexact[k] >= 0)
				cb_printf (out, " %s", fr_vars[fr_pexact[k]].name);
			else if (used || !fr_on)
				cb_printf (out, " p%d", k);
			o += w;
		}
		cb_puts (out, ")\n{\n");
		if (fr_on)
			cb_printf (out, "\tQCPP_ENTERF(%d, %d);\n", fn, nlive);
		else
		{
			// (the global slots' frame: the parameters to OFS_PARM*, for the VM's entry to copy)
			cb_puts (out, "\tqcvm_t *const vm = qcvm;\n\tfloat *const qg = vm->globals;\n");
			for (k = 0; k < (int)cg_df[fn].numparms; k++)
				cb_printf (out, "\tqcpp_parm (qg, OFS_PARM%d, p%d);\n", k, k);
			cb_printf (out, "\tQCCpp_EnterFn (vm, %d);\n", fn);
		}
		// its thunk (the table's: the parameters from OFS_PARM*, the value to OFS_RETURN as the VM's return, a void
		// function's OP_DONE copy)
		cb_printf (&cg_thunks, "void %s ()\n{\n%s\t%sqc::%s (", cg_fname[fn],
				   cg_df[fn].numparms || cg_rk[fn] >= 0 || !cg_voidret[fn] ? "\tfloat *const qg = qcvm->globals;\n" : "",
				   cg_rk[fn] == K_V ? "const glm::vec3 r = " : cg_rk[fn] == K_F ? "F(OFS_RETURN) = " : cg_rk[fn] == K_I ? "I(OFS_RETURN) = " : "",
				   cg_fname[fn]);
		for (k = 0; k < (int)cg_df[fn].numparms; k++)
		{
			const int pk = cg_pk[fn * 8 + k];
			cb_printf (&cg_thunks, "%s%s(OFS_PARM%d)", k ? ", " : "", pk == K_F ? "F" : pk == K_I ? "I" : "QV", k);
		}
		cb_puts (&cg_thunks, cg_rk[fn] == K_V ? ");\n\tQSETV(OFS_RETURN, r);\n}\n" : cg_rk[fn] < 0 && !cg_voidret[fn] ? ");\n\tQCPP_DONEG();\n}\n" : ");\n}\n");
	}
	if (cg_hassw)
		cb_puts (out, "\tfloat qcpp_sw; // the switch's value (Hexen II's OP_SWITCH_F register)\n");
	if (cg_ldecl.n)
		cb_puts (out, cg_ldecl.p);
	if (fr_on)
		fr_decls (out);
	cb_putn (out, body.p, body.n);
	cb_puts (out, "}\n");
	free (body.p);
}

static void cg_writefile (const char *name, const cgbuf_t *b)
{
	char path[1200];
	FILE *f;
	snprintf (path, sizeof (path), "%s/%s", cg_dir, name);
	// unchanged files are left alone (their timestamps: MSBuild recompiles only what changed)
	f = fopen (path, "rb");
	if (f)
	{
		long len;
		fseek (f, 0, SEEK_END);
		len = ftell (f);
		if (len == (long)b->n)
		{
			char *old = (char *)malloc (len + 1);
			fseek (f, 0, SEEK_SET);
			if (fread (old, 1, len, f) == (size_t)len && !memcmp (old, b->p, len))
			{
				free (old);
				fclose (f);
				return;
			}
			free (old);
		}
		fclose (f);
	}
	f = fopen (path, "wb");
	if (!f)
	{
		externs->Printf ("qcc_cpp: can't write %s\n", path);
		cg_errors++;
		return;
	}
	fwrite (b->p, 1, b->n, f);
	fclose (f);
}

static unsigned cg_fnv (unsigned h, const void *p, size_t n)
{
	const unsigned char *c = (const unsigned char *)p;
	size_t i;
	for (i = 0; i < n; i++)
		h = (h ^ c[i]) * 16777619u;
	return h;
}

static int cg_cmp_start (const void *a, const void *b)
{
	const int fa = *(const int *)a, fb = *(const int *)b;
	return cg_df[fa].first_statement - cg_df[fb].first_statement;
}

void QCC_CppGen_Maybe (const QCC_dstatement32_t *st, const dfunction_t *df)
{
	int p = QCC_CheckParm ("-cppout"), i, j, nq = 0, nfiles = 0;
	int *order, *ends;
	unsigned char *label;
	cgnames_t fnames = {0}, filenames = {0};
	cgbuf_t hdr = {0}, tab = {0}, list = {0};
	unsigned hash = 2166136261u;
	const char *curfile = NULL;
	cgbuf_t file = {0}, funcs = {0};
	char outname[512];

	if (!p || p + 1 >= myargc)
		return;
	if (!st || !df)
	{
		externs->Printf ("qcc_cpp: -cppout needs the 32-bit progs format (fte32)\n");
		return;
	}
	snprintf (cg_dir, sizeof (cg_dir), "%s", myargv[p + 1]);
	cg_st = st;
	cg_df = df;
	cg_errors = 0;

	// the C++ name of each function
	cg_fname = (char **)calloc (numfunctions, sizeof (char *));
	for (i = 1; i < numfunctions; i++)
		if (df[i].first_statement > 0)
		{
			const char *raw = strings + df[i].s_name;
			cg_fname[i] = strdup (cg_nameset_get (&fnames, cg_named (raw) ? raw : "fn", (unsigned)i));
		}

	// functions in statement order; each runs to the next one's first statement
	order = (int *)malloc (sizeof (int) * numfunctions);
	ends = (int *)calloc (numfunctions, sizeof (int));
	for (i = 1; i < numfunctions; i++)
		if (df[i].first_statement > 0)
			order[nq++] = i;
	qsort (order, nq, sizeof (int), cg_cmp_start);
	for (i = 0; i < nq; i++)
		ends[order[i]] = i + 1 < nq ? df[order[i + 1]].first_statement : numstatements;
	label = (unsigned char *)calloc (numstatements + 1, 1);
	fr_stamp = (int *)calloc (numpr_globals + 4, sizeof (int));
	fr_var = (int *)calloc (numpr_globals + 4, sizeof (int));
	fr_vbase = (int *)calloc (numpr_globals + 4, sizeof (int));
	fr_idx = (int *)calloc (numpr_globals + 4, sizeof (int));
	fr_slots = (int *)calloc (numpr_globals + 4, sizeof (int));
	fr_comp = (unsigned char *)calloc (numpr_globals + 4, 1);
	fr_flag = (unsigned char *)calloc (numpr_globals + 4, 1);
	fr_def = (const QCC_def_t **)calloc (numpr_globals + 4, sizeof (*fr_def));
	fr_keep = (unsigned char *)calloc (numfunctions + 1, 1);
	for (i = 0; i < nq; i++)
	{
		const int f = order[i], ps = (int)df[f].parm_start, nl = df[f].locals;
		int s2, w;
		for (s2 = df[f].first_statement; s2 < ends[f]; s2++)
			for (w = 0; w < 3; w++)
			{
				const QCC_sref_t *r = cg_sref (s2, w);
				const unsigned o = cg_ofs (s2, w);
				if (r->sym && r->sym->scope && !r->sym->isstatic && !r->sym->temp && r->sym->scope != &functions[f] &&
					o < numpr_globals && ((int)o < ps || (int)o >= ps + nl))
					if (r->sym->scope >= functions && r->sym->scope < functions + numfunctions)
						fr_keep[r->sym->scope - functions] = 1;
			}
	}
	fr_epoch = fr_nfunc = fr_nfallback = fr_ninit = fr_nfolded = fr_ndead = 0;
	fr_foldv = (unsigned char *)calloc (numstatements + 1, 1);
	fr_loopn = (int *)calloc (numstatements + 1, sizeof (int));
	fr_argv = (unsigned char *)calloc (numstatements + 1, 1);
	fr_callv = (unsigned char *)calloc (numstatements + 1, 1);
	fr_hascall = (unsigned char *)calloc (numstatements + 2, 1);
	fr_ncalls = fr_nretcalls = fr_nretstores = fr_nbi = 0;
	mem_build ();

	// the typed signatures: fixed parameters (no varargs), as many as the progs' function has, as wide
	cg_sig = (unsigned char *)calloc (numfunctions, 1);
	cg_pk = (signed char *)calloc ((size_t)numfunctions * 8, 1);
	cg_rk = (signed char *)calloc (numfunctions, 1);
	for (i = 1; i < numfunctions; i++)
	{
		const QCC_type_t *t = functions[i].type;
		int k, ok;
		if (!cg_fname[i] || !t || t->type != ev_function)
			continue;
		ok = !t->vargs && (int)t->num_parms == (int)df[i].numparms && df[i].numparms <= 8;
		for (k = 0; ok && k < (int)df[i].numparms; k++)
		{
			const QCC_type_t *pt = t->params[k].type;
			const int w = pt && pt->type == ev_vector ? 3 : 1;
			ok = pt && w == df[i].parm_size[k] && pt->type != ev_struct && pt->type != ev_union;
			cg_pk[i * 8 + k] = (signed char)(!pt ? K_I : pt->type == ev_vector ? K_V : pt->type == ev_float ? K_F : K_I);
		}
		cg_rk[i] = (signed char)(!t->aux_type || t->aux_type->type == ev_void ? -1 :
								 t->aux_type->type == ev_vector ? K_V : t->aux_type->type == ev_float ? K_F : K_I);
		cg_sig[i] = (unsigned char)ok;
	}
	cg_voidret = (unsigned char *)calloc (numfunctions, 1);
	for (i = 0; i < nq; i++)
	{
		const int f = order[i];
		int s2;
		if (!cg_sig[f] || cg_rk[f] >= 0)
			continue;
		for (s2 = df[f].first_statement; s2 < ends[f]; s2++)
			if (st[s2].op == 43 && st[s2].a != 0)
				cg_voidret[f] = 1;
	}

	// qc_funcs.h: every function (the typed ones with their thunks)
	cb_printf (&hdr, "// Generated by FTEQCC -cppout (Tools/fteqcc/qcc_cpp.c) from %s: do not edit.\n#pragma once\n"
				   "#include <glm/vec3.hpp>\n\nnamespace qc\n{\n", cg_langname ());
	for (i = 1; i < numfunctions; i++)
		if (cg_fname[i])
		{
			int k;
			if (!cg_sig[i])
			{
				cb_printf (&hdr, "void %s ();\n", cg_fname[i]);
				continue;
			}
			cb_printf (&hdr, "%s %s (", cg_rk[i] < 0 ? "void" : cg_ktype[(int)cg_rk[i]], cg_fname[i]);
			for (k = 0; k < (int)df[i].numparms; k++)
				cb_printf (&hdr, k ? ", %s" : "%s", cg_ktype[(int)cg_pk[i * 8 + k]]);
			cb_puts (&hdr, ");\n");
		}
	cb_puts (&hdr, "} // namespace qc\nnamespace qct\n{\n");
	for (i = 1; i < numfunctions; i++)
		if (cg_fname[i] && cg_sig[i])
			cb_printf (&hdr, "void %s ();\n", cg_fname[i]);
	cb_puts (&hdr, "} // namespace qct\n");
	cg_writefile ("qc_funcs.h", &hdr);

	// one .cpp per source file, its functions in statement order
	for (i = 0; i <= nq; i++)
	{
		const char *fileof = i < nq ? (functions[order[i]].filen ? functions[order[i]].filen : "unknown") : NULL;
		if (curfile && (!fileof || strcmp (fileof, curfile)))
		{
			cgbuf_t whole = {0};
			char base[256];
			int k;
			cb_puts (&whole, "// Generated by FTEQCC -cppout (Tools/fteqcc/qcc_cpp.c) from ");
			cb_puts (&whole, curfile);
			cb_puts (&whole, ": do not edit.\n#include \"qccpp_rt.h\"\n#include \"qc_funcs.h\"\n#include \"qc_globals.h\"\n#include \"qc_fields.h\"\n");
			if (cg_h2 ())
				cb_puts (&whole, "#include \"qccpp_h2.h\"\n");
			cb_puts (&whole, "\nnamespace\n{\nnamespace g\n{\n");
			for (k = 0; k < cg_gnames.n; k++)
				cb_printf (&whole, "constexpr int %s = %u;\n", cg_gnames.e[k].name, cg_gnames.e[k].ofs);
			cb_puts (&whole, "} // namespace g\nnamespace fld\n{\n");
			for (k = 0; k < cg_fldnames.n; k++)
				cb_printf (&whole, "constexpr int %s = %u;\n", cg_fldnames.e[k].name, cg_fldnames.e[k].ofs);
			cb_puts (&whole, "} // namespace fld\nnamespace qb\n{\n");
			for (k = 0; k < cg_bnames.n; k++)
				cb_printf (&whole, "constexpr int %s = %u;\n", cg_bnames.e[k].name, cg_bnames.e[k].ofs);
			cb_puts (&whole, "} // namespace qb\n} // namespace\n\nnamespace qc\n{\n");
			cb_putn (&whole, file.p, file.n);
			cb_puts (&whole, "} // namespace qc\n");
			if (cg_thunks.n)
			{
				cb_puts (&whole, "\n// The function table's entries of the typed functions (the parameters from OFS_PARM*).\nnamespace qct\n{\n");
				cb_putn (&whole, cg_thunks.p, cg_thunks.n);
				cb_puts (&whole, "} // namespace qct\n");
				cg_thunks.n = 0;
			}
			cg_sanitize (curfile, base, sizeof (base));
			// stable names (an added QuakeC file renames no other: MSBuild recompiles only what changed); a name
			// may repeat (a second run of functions from the same file): numbered then
			snprintf (outname, sizeof (outname), "qc_%s.cpp", cg_nameset_get (&filenames, base, (unsigned)nfiles++));
			cg_writefile (outname, &whole);
			cb_printf (&list, "%s\n", outname);
			free (whole.p);
			file.n = 0;
			cg_nameset_clear (&cg_gnames);
			cg_nameset_clear (&cg_fldnames);
			cg_nameset_clear (&cg_bnames);
		}
		if (!fileof)
			break;
		curfile = fileof;
		cg_function (&file, order[i], df[order[i]].first_statement, ends[order[i]], label);
	}

	// qc_table.cpp: the function table (progs index -> C++ function and name), the fields, the progs hash
	for (i = 0; i < numstatements; i++)
		hash = cg_fnv (hash, &st[i], sizeof (st[i]));
	for (i = 0; i < numfunctions; i++)
	{
		// (a builtin's number counts as 0: the engine renumbers builtins by name at load)
		const int fs = df[i].first_statement > 0 ? df[i].first_statement : 0;
		hash = cg_fnv (hash, &fs, sizeof (int));
	}
	cb_puts (&tab, "// Generated by FTEQCC -cppout (Tools/fteqcc/qcc_cpp.c): do not edit.\n#include \"qccpp_rt.h\"\n"
				   "#include \"qc_funcs.h\"\n\n");
	cb_printf (&tab, "extern const QCppProgs qcpp_progs;\nstatic const QCppFunction qcpp_functions[%d] = {\n", numfunctions);
	for (i = 0; i < numfunctions; i++)
	{
		if (cg_fname[i])
			cb_printf (&tab, "\t{\"%s\", &%s::%s},\n", strings + df[i].s_name, cg_sig[i] ? "qct" : "qc", cg_fname[i]);
		else
			cb_printf (&tab, "\t{\"%s\", nullptr},\n", i ? strings + df[i].s_name : "");
	}
	cb_puts (&tab, "};\n");
	cb_printf (&tab, "static const QCppField qcpp_fields[%d] = {\n", numfielddefs ? numfielddefs : 1);
	for (i = 0; i < numfielddefs; i++)
		cb_printf (&tab, "\t{\"%s\", %u, %u},\n", strings + fields[i].s_name, fields[i].ofs, fields[i].type);
	if (!numfielddefs)
		cb_puts (&tab, "\t{\"\", 0, 0},\n");
	cb_puts (&tab, "};\n");
	cb_printf (&tab, "const QCppProgs qcpp_progs = {0x%08xu, %d, %d, %u, %d, qcpp_functions, qcpp_fields};\n", hash,
			   numstatements, numfunctions, numpr_globals, numfielddefs);
	cg_writefile ("qc_table.cpp", &tab);
	// qc_sources.txt: the files this compile wrote (the build compiles these, not every .cpp in the folder: a file
	// left from an older compile, its QuakeC file renamed or removed, stays out)
	cb_puts (&list, "qc_table.cpp\n");
	cg_writefile ("qc_sources.txt", &list);

	externs->Printf ("qcc_cpp: %d functions in %d files written to %s (hash %08x)%s\n", nq, nfiles, cg_dir, hash,
					 cg_errors ? " WITH ERRORS" : "");
	externs->Printf ("qcc_cpp: calls: %d with their arguments, %d of them in their reader, %d typed ones store their value "
					 "to OFS_RETURN for a later read, %d builtins as C++ functions (qbi::)\n", fr_ncalls, fr_nretcalls,
					 fr_nretstores, fr_nbi);
	externs->Printf ("qcc_cpp: frames: %d of %d functions with C++ locals (%d keep the global slots), %d locals "
					 "start from their global slot; %d temps folded into expressions, %d dead temp stores dropped\n",
					 fr_nfunc - fr_nfallback, fr_nfunc, fr_nfallback, fr_ninit, fr_nfolded, fr_ndead);
	if (cg_h2 ())
	{
		int n = 0;
		for (j = 66; j <= 104; j++)
			n += cg_nh2[j];
		externs->Printf ("qcc_cpp: Hexen II: %d statements of its opcodes (66-104) and %d STATE, by opcode:", n, cg_nh2[60]);
		for (j = 66; j <= 104; j++)
			if (cg_nh2[j])
				externs->Printf (" %d:%d", j, cg_nh2[j]);
		externs->Printf ("\n");
		externs->Printf ("qcc_cpp: Hexen II calls: %d arguments from b and c, %d of them a scalar into a vector parameter, "
						 "%d to a callee of unknown parameters\n", cg_nh2args[0], cg_nh2args[1], cg_nh2args[2]);
	}
	memset (cg_nh2, 0, sizeof (cg_nh2));
	memset (cg_nh2args, 0, sizeof (cg_nh2args));
	for (j = 0; j < numfunctions; j++)
		free (cg_fname[j]);
	free (cg_fname);
	free (order);
	free (ends);
	free (label);
	free (hdr.p);
	free (tab.p);
	free (file.p);
	free (funcs.p);
	free (list.p);
	cg_nameset_clear (&fnames);
	cg_nameset_clear (&filenames);
}
