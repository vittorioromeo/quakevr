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
#include "game_bi.h" // the builtins as typed calls, game::bi:: (generated from Misc/quakevr/game_bi.txt)
// (not game_globals.h: glob<View> () reads a file's view of the globals, self () / other () SelfOther below)


namespace game
{

// The VM's globals (QuakeC's time, self, other, ...) as the file's view of them (G's type, game_rt.h):
// `glob<QG_VIEW> ().time`.
template <typename View>
inline View& glob ()
{
	return *(View*)qcvm->globals;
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
template <typename T>
inline int Ent::index (T qfields::* m) const
{
	const qfields* const f = E (ofs_);
	return (int)((const int*)&(f->*m) - (const int*)f);
}
inline Str Ent::str (int qfields::* m) const
{
	return Str (E (ofs_)->*m);
}
inline Ent Ent::ent (int qfields::* m) const
{
	return Ent (E (ofs_)->*m);
}
inline Fn Ent::fn (int qfields::* m) const
{
	return Fn (E (ofs_)->*m);
}
inline Str Ent::str (Str qfields::* m) const
{
	return E (ofs_)->*m;
}
inline Ent Ent::ent (Ent qfields::* m) const
{
	return E (ofs_)->*m;
}
inline Fn Ent::fn (Fn qfields::* m) const
{
	return E (ofs_)->*m;
}
inline void Ent::set (float qfields::* m, float v) const
{
	qcpp_setf (qcvm, ofs_, index (m), 0, v);
}
inline void Ent::set (glm::vec3 qfields::* m, const glm::vec3& v) const
{
	qcpp_setv (qcvm, ofs_, index (m), 0, v);
}
inline void Ent::set (int qfields::* m, int v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v);
}
inline void Ent::set (Str qfields::* m, Str v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v.id ());
}
inline void Ent::set (Ent qfields::* m, Ent v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v.ofs ());
}
inline void Ent::set (Fn qfields::* m, Fn v) const
{
	qcpp_seti (qcvm, ofs_, index (m), 0, v.num ());
}

// QuakeC's `void() f = [frame, think] {...}` prefix (OP_STATE, QCPP_STATE) on this entity: nextthink = time + 0.1 (the
// sum in double, as the VM's), frame, think, then the edict index's think hook; straight to entvars like the opcode (no
// world check). game_flow.py --state writes `self.state (frame, G->next)` where self is the global.
inline void Ent::state (float frame, Fn think) const
{
	edict_t* const ed = PROG_TO_EDICT (ofs_);
	ed->v.nextthink = pr_global_struct->time + 0.1;
	ed->v.frame = frame;
	ed->v.think = think.num ();
	VR_EdictIndex_Thinks (ed);
}

// QuakeC's `self` and `other`, as entities: qglobals' first named members, read through a view of just them
// (game_gview_check.cpp asserts their offsets and types against qglobals)
struct SelfOther
{
	int _0[28];
	Ent self {}; // 28 (the VM's memory, never constructed: {} for game_types.py's rule)
	Ent other {}; // 29
};
inline Ent self ()
{
	return glob<SelfOther> ().self;
}
inline Ent other ()
{
	return glob<SelfOther> ().other;
}

// QuakeC's `oself = self; self = e; ...; self = oself;` as a scope (GAME_CPP_IDIOMS.md step 7): self is e until the
// scope ends, then what it was. (game_self.py converts a swap only where the restore ends the swap's block and nothing
// between leaves it early: the same writes at the same points.)
class SelfScope
{
public:
	explicit SelfScope (Ent e) : old_ (glob<SelfOther> ().self)
	{
		glob<SelfOther> ().self = e;
	}
	~SelfScope ()
	{
		glob<SelfOther> ().self = old_;
	}
	SelfScope (const SelfScope&) = delete;
	SelfScope& operator= (const SelfScope&) = delete;

private:
	Ent old_ {};
};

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

// A game function's VM frame for its duration (QCPP_ENTERF ... QCPP_LEAVE on every return): the call stack
// PR_RunError traces and the nested-call depth check (no statement counts since qcprofile: profile with Tracy).
// num is the function's number (its game_table.cpp index: `fnum::<name>`, which the build's view gives the file). Leaving restores
// the depth it found (not depth - 1), so an unwind through it would leave the stack as the engine had it: a Host_Error's
// longjmp runs no destructors in our build (exceptions off), as it ran no QCPP_LEAVE before.
class FnFrame
{
public:
	explicit FnFrame (int num) : vm_ (qcvm), depth_ (qcvm->depth)
	{
		qcpp_enter (vm_, num);
	}
	~FnFrame ()
	{
		vm_->depth = depth_;
		vm_->xfunction = vm_->stack[depth_].f;
	}
	FnFrame (const FnFrame&) = delete;
	FnFrame& operator= (const FnFrame&) = delete;

	// a loop iteration: its count and the runaway check (QCPP_LOOP)
	void loop () const
	{
		if (++vm_->qcpp_iters > QCPP_LIMIT)
			QCCpp_Runaway (0);
	}
	// the same as a loop's condition: `while (frame.turn () && i < n)`
	bool turn () const
	{
		loop ();
		return true;
	}

private:
	qcvm_t* const vm_;
	const int depth_;
};

// a function's opening: the translation's locals (vm, qg, G) and its frame, under its file's number for it
#define QCPP_FN(name) \
	QCPP_VM ();       \
	const game::FnFrame frame (fnum::name)

// A frame function (QuakeC's `void() army_run2 = [$run2, army_run3] {ai_run(15);};`) is a row of its file's table, `static
// constexpr game::Frame frames_<file>[]`: playing it shows `frame`, thinks `next` 0.1 s later and does `action` (nullptr:
// nothing). A game_table.cpp line covers it with the rows beside it: `QCPP_FRAMES (<file>, army_run1, 8)`. A think is set to it as to any function
// (`self.set (&qfields::think, G->army_run2)`); called at once it is `game::playFrame (G->army_run2)`.
struct Frame
{
	int fn; // its number (fnum::)
	float frame; // the model's
	int next; // the next one's number
	void (*action) (Ent self) = nullptr;
};
struct FrameTable // a file's
{
	const Frame* frames;
	int count;
};
const Frame* findFrame (int fn); // nullptr: not a frame function (game_table.cpp)
void playFrame (Fn fn, Ent self = game::self ());

// The element of a QuakeC array (a member of the globals: `float ad_mapvar[6]`) that a float index names: cut to a whole
// number; outside [0, size) the game stops with an error, as QuakeC's arrays did. A table of mixed types is read by its
// offset: `F (g::VR_WEAPONS_ + game::arrayIndex (wid * 13.0f, 767))`.
inline int arrayIndex (float index, int size)
{
	if (!(index >= 0.0f && index < (float)size)) // (NaN too)
		QCCpp_ArrayError (index, size);
	return (int)index;
}
template <typename T, int N>
inline T at (const T (&array)[N], float index)
{
	return array[arrayIndex (index, N)];
}
template <typename T, int N>
inline T& ref (T (&array)[N], float index) // (to store in: game::ref (G->ad_mapvar, bank) = v)
{
	return array[arrayIndex (index, N)];
}

} // namespace game
