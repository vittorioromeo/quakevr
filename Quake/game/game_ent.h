// game_ent.h -- the idiomatic layer over the game's VM state, for game code rewritten from the mechanical translation
// (docs/vr-port/GAME_CPP_IDIOMS.md): an entity as a typed value (Ent: reads through `e->field`, stores through
// `e.set (&qfields::field, v)`), a VM string (Str), a function reference (Fn), a game function's VM frame as a scope
// (FnFrame) and the globals as a reference (glob<QG_VIEW> ()). Every operation is the memory access, check and hook of the
// game_rt.h macro it replaces (QSETF/QSETI/QSETV3's world check and edict-index hooks, QCPP_ENTERF/QCPP_LEAVE's frame,
// QCPP_SNOT, QCPP_ENOT, QI truth tests), so a file rewritten on it behaves bit for bit as before: the saves (fields by
// name), the function table (numbers by name) and the engine's view of the VM are unchanged. Header-only, no state.
#pragma once

#include "game_rt.h"
#include "game_types.h"
#include "game_fields.h"
// (not game_globals.h: glob<View> () reads a file's view of the globals, self () / other () SelfOther below)


namespace game
{

// The VM's globals (QuakeC's time, self, other, ...) as the file's view of them (G's type, game_rt.h):
// `glob<QG_VIEW> ().time`.
template <typename View> inline View &glob ()
{
	return *(View *)qcvm->globals;
}

// QuakeC's truth of a float (`if (f)`, `!f`): its bits, as the VM's IF/IFNOT test them, so -0 is true. A field that
// becomes a whole number (an int or enum, GAME_CPP_IDIOMS.md step 4) compares with 0 instead.
inline bool truthy (float f)
{
	return QI (f) != 0;
}

// Str, Fn and Ent are game_types.h's (the members of game_fields.h and game_globals.h carry them); Ent's field access:
// a member's field offset in ints (what QSETF's fld:: constants were), from the edict itself, so the compiler folds it
// to the constant without offsetof on a member pointer.
template <typename T> inline int Ent::index (T qfields::*m) const
{
	const qfields *const f = E (ofs_);
	return (int)((const int *)&(f->*m) - (const int *)f);
}
inline Str Ent::str (int qfields::*m) const
{
	return Str (E (ofs_)->*m);
}
inline Ent Ent::ent (int qfields::*m) const
{
	return Ent (E (ofs_)->*m);
}
inline Fn Ent::fn (int qfields::*m) const
{
	return Fn (E (ofs_)->*m);
}
inline Str Ent::str (Str qfields::*m) const
{
	return E (ofs_)->*m;
}
inline Ent Ent::ent (Ent qfields::*m) const
{
	return E (ofs_)->*m;
}
inline Fn Ent::fn (Fn qfields::*m) const
{
	return E (ofs_)->*m;
}
inline void Ent::set (float qfields::*m, float v) const
{
	qcpp_setf (qcvm, ofs_, index (m), 0, v);
}
inline void Ent::set (glm::vec3 qfields::*m, const glm::vec3 &v) const
{
	qcpp_setv (qcvm, ofs_, index (m), 0, v);
}
inline void Ent::set (int qfields::*m, int v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v);
}
inline void Ent::set (Str qfields::*m, Str v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v.id ());
}
inline void Ent::set (Ent qfields::*m, Ent v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v.ofs ());
}
inline void Ent::set (Fn qfields::*m, Fn v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v.num ());
}

// QuakeC's `self` and `other`, as entities: qglobals' first named members, read through a view of just them
// (game_gview_check.cpp asserts their offsets and types against qglobals)
struct SelfOther
{
	int _0[28];
	Ent self{}; // 28 (the VM's memory, never constructed: {} for game_types.py's rule)
	Ent other{}; // 29
};
inline Ent self ()
{
	return glob<SelfOther> ().self;
}
inline Ent other ()
{
	return glob<SelfOther> ().other;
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
