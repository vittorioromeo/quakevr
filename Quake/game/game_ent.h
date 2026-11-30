// game_ent.h -- the idiomatic layer over the game's VM state, for game code rewritten from the mechanical translation
// (docs/vr-port/GAME_CPP_IDIOMS.md): an entity as a typed value (Ent: reads through `e->field`, stores through
// `e.set (&qfields::field, v)`), a VM string (Str), a function reference (Fn), a game function's VM frame as a scope
// (FnFrame) and the globals as a reference (glob ()). Every operation is the memory access, check and hook of the
// game_rt.h macro it replaces (QSETF/QSETI/QSETV3's world check and edict-index hooks, QCPP_ENTERF/QCPP_LEAVE's frame,
// QCPP_SNOT, QCPP_ENOT, QI truth tests), so a file rewritten on it behaves bit for bit as before: the saves (fields by
// name), the function table (numbers by name) and the engine's view of the VM are unchanged. Header-only, no state.
#pragma once

#include "game_rt.h"
#include "game_fields.h"
#include "game_globals.h"

#include <string.h>

namespace game
{

// The VM's globals (QuakeC's time, self, other, ...): `glob ().time`.
inline qglobals &glob ()
{
	return *(qglobals *)qcvm->globals;
}

// QuakeC's truth of a float (`if (f)`, `!f`): its bits, as the VM's IF/IFNOT test them, so -0 is true. A field that
// becomes a whole number (an int or enum, GAME_CPP_IDIOMS.md step 4) compares with 0 instead.
inline bool truthy (float f)
{
	return QI (f) != 0;
}

// A VM string (string_t: an offset in the progs' string table, or an engine string). Saves keep its text; QuakeC
// compares strings by contents, so does operator==.
class Str
{
public:
	constexpr Str () = default;
	constexpr explicit Str (int id) : id_ (id) {}
	// a converted string immediate (QSTR (ofs, "text")): the string_t in the global at ofs
	static Str imm (int ofs) { return Str (((const int *)qcvm->globals)[ofs]); }
	// a static string the code makes (PR_SetEngineString: the pointer is kept, never copied)
	static Str engine (const char *s) { return Str (PR_SetEngineString (s)); }

	int id () const { return id_; }
	const char *c_str () const { return PR_GetString (id_); }
	// QuakeC's `!s` / `s == NULLSTR` (QCPP_SNOT)
	bool empty () const { return !id_ || !*PR_GetString (id_); }
	friend bool operator== (Str a, Str b) { return !strcmp (a.c_str (), b.c_str ()); }
	friend bool operator!= (Str a, Str b) { return !(a == b); }

private:
	int id_ = 0;
};

// A function reference (a think, touch, use or th_* field; a function global): its progs function number, the index
// of its game_table.cpp line. Saves keep it by name; 0 is no function.
class Fn
{
public:
	constexpr Fn () = default;
	constexpr explicit Fn (int num) : num_ (num) {}
	constexpr int num () const { return num_; }
	constexpr explicit operator bool () const { return num_ != 0; }
	friend constexpr bool operator== (Fn a, Fn b) { return a.num_ == b.num_; }
	friend constexpr bool operator!= (Fn a, Fn b) { return a.num_ != b.num_; }

private:
	int num_ = 0;
};

// An entity: its edict as the VM refers to it (the byte offset entity fields, globals and saves hold; 0 is world).
// Reads: `e->origin` (qfields, typed: float, glm::vec3, and int for a string, entity or function until step 3 retypes
// them; str (), ent (), fn () read those typed). Stores: `e.set (&qfields::origin, v)`, the same as QSETF/QSETI/
// QSETV3 (the "assignment to world entity" error while the server runs, the edict index's watch and store hooks).
class Ent
{
public:
	constexpr Ent () = default;
	constexpr explicit Ent (int ofs) : ofs_ (ofs) {}

	constexpr int ofs () const { return ofs_; }
	edict_t *ed () const { return PROG_TO_EDICT (ofs_); }
	const qfields *operator->() const { return E (ofs_); }
	// QuakeC's `if (e)` / `!e` (QCPP_ENOT: world is the edict at offset 0)
	constexpr bool isWorld () const { return ofs_ == 0; }
	constexpr explicit operator bool () const { return ofs_ != 0; }
	friend constexpr bool operator== (Ent a, Ent b) { return a.ofs_ == b.ofs_; }
	friend constexpr bool operator!= (Ent a, Ent b) { return a.ofs_ != b.ofs_; }

	Str str (int qfields::*m) const { return Str (E (ofs_)->*m); }
	Ent ent (int qfields::*m) const { return Ent (E (ofs_)->*m); }
	Fn fn (int qfields::*m) const { return Fn (E (ofs_)->*m); }

	void set (float qfields::*m, float v) const { qcpp_setf (qcvm, ofs_, index (m), 0, v); }
	void set (glm::vec3 qfields::*m, const glm::vec3 &v) const { qcpp_setv (qcvm, ofs_, index (m), 0, v); }
	void set (int qfields::*m, int v) const { qcpp_seti (qcvm, ofs_, index (m), 0, v); }
	void set (int qfields::*m, Str v) const { set (m, v.id ()); }
	void set (int qfields::*m, Ent v) const { set (m, v.ofs_); }
	void set (int qfields::*m, Fn v) const { set (m, v.num ()); }

private:
	// a member's field offset in ints (what QSETF's fld:: constants were): from the edict itself, so the compiler
	// folds it to the constant without offsetof on a member pointer
	template <typename T> int index (T qfields::*m) const
	{
		const qfields *const f = E (ofs_);
		return (int)((const int *)&(f->*m) - (const int *)f);
	}

	int ofs_ = 0;
};

// QuakeC's `self` and `other`, as entities.
inline Ent self ()
{
	return Ent (glob ().self);
}
inline Ent other ()
{
	return Ent (glob ().other);
}

// A call through a function reference (QCALLD: a think, touch or use; the interpreter's dynamic call, which checks the
// number and runs a builtin or the C++).
inline void call (Fn f)
{
	qcpp_calld (qcvm, f.num ());
}

// A void function's table thunk after its call: OP_DONE's copy of globals 0-2 to OFS_RETURN (QCPP_DONEG), which a
// reader of OFS_RETURN after any call sees.
inline void doneReturn ()
{
	qcpp_retg (qcvm->globals, 0);
}

// Builtins as typed C++ calls (GAME_CPP_IDIOMS.md step 5): the engine's PF_* through QBUILTIN's path (its progs
// function number: the builtin's game_table.cpp index; a profiler's hooks while one runs). The pure ones (math,
// vectors) are qbi:: (game_rt.h); these marshal through OFS_PARM*/OFS_RETURN until the engine side takes values.
namespace bi
{
inline Ent spawn ()
{
	qcpp_builtin (qcvm, 13);
	return Ent (((const int *)qcvm->globals)[OFS_RETURN]);
}
inline void remove (Ent e)
{
	qcpp_builtin (qcvm, 14, e.ofs ());
}
} // namespace bi

// A game function's VM frame for its duration (QCPP_ENTERF ... QCPP_LEAVE on every return): the call stack
// PR_RunError traces, the statements thinkcost () and instr_total count (n: the entry block's), a profiler's hooks.
// num is the function's number (its game_table.cpp index; a rewritten file's `fnum::` constants). Leaving restores
// the depth it found (not depth - 1), so an unwind through it would leave the stack as the engine had it: a Host_Error's
// longjmp runs no destructors in our build (exceptions off), as it ran no QCPP_LEAVE before.
class FnFrame
{
public:
	FnFrame (int num, int n) : vm_ (qcvm), depth_ (qcvm->depth) { qcpp_enter (vm_, num, n); }
	~FnFrame ()
	{
		if (vm_->qcpp_slow)
		{
			// (not left already: a QCPP_DONE / QCPP_RETURN* before its return leaves too; left twice, a profiled run's
			// stack underflowed: ad_boil_checktarget, ad_sepulcher all woken, questopt5-10)
			if (vm_->depth > depth_)
				QCCpp_LeaveFrame (vm_);
			return;
		}
		vm_->depth = depth_;
		vm_->xfunction = vm_->stack[depth_].f;
	}
	FnFrame (const FnFrame &) = delete;
	FnFrame &operator= (const FnFrame &) = delete;

	// a loop iteration's count and the runaway check (QCPP_LOOP)
	void loop (int n) const
	{
		if ((vm_->qcpp_prof += n) > QCPP_LIMIT)
			QCCpp_Runaway (0);
		if (vm_->qcpp_slow)
			vm_->xfunction->profile += n;
	}

private:
	qcvm_t *const vm_;
	const int depth_;
};

} // namespace game
