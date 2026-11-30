// game_types.h -- the VM's typed values: a string (Str), an entity (Ent) and a function reference (Fn), each the int
// the VM stores (same size, alignment and layout: the static_asserts), so game_fields.h's and game_globals.h's members
// carry their QuakeC type (Misc/quakevr/game_types.py writes those from the tables; GAME_CPP_IDIOMS.md step 3) while
// saves, entvars_t and the engine see the same ints. game_ent.h adds the field access (Ent's reads and stores, its
// typed readers), the globals as a reference and the frame.
//
// The transition: the 1.2 M lines of the mechanical translation read and store these members as ints, so the
// conversions to and from int are implicit, and an entity or function compares with an int as the int did. A file
// made explicit compiles with QVR_GAME_TYPES_STRICT (Misc/quakevr/game_types_strict.py compiles each file alone with
// it and lists what still leans on the implicit forms); the named forms are id () / ofs () / num (), the constructors,
// and bits () for a VM value passed or stored as a float's bits.
#pragma once

#include "game_rt.h"

#include <string.h>

#ifdef QVR_GAME_TYPES_STRICT
#define QVR_GAME_IMPLICIT explicit
#else
#define QVR_GAME_IMPLICIT
#endif

namespace game
{

using ::qcpp_i; // (game_rt.h's int one, beside this namespace's typed ones below)

// A VM string (string_t: an offset in the progs' string table, or an engine string). Saves keep its text; QuakeC
// compares strings by contents, so does operator==.
class Str
{
public:
	constexpr Str () = default;
	constexpr QVR_GAME_IMPLICIT Str (int id) : id_ (id) {}
	// a converted string immediate (QSTR (ofs, "text")): the string_t in the global at ofs
	static Str imm (int ofs) { return Str (((const int *)qcvm->globals)[ofs]); }
	// a static string the code makes (PR_SetEngineString: the pointer is kept, never copied)
	static Str engine (const char *s) { return Str (PR_SetEngineString (s)); }

	constexpr int id () const { return id_; }
	constexpr QVR_GAME_IMPLICIT operator int () const { return id_; }
	// the string_t as a float's bits (a builtin parameter or a float slot the VM copied it through)
	float bits () const { return QF (id_); }
	const char *c_str () const { return PR_GetString (id_); }
	// QuakeC's `!s` / `s == NULLSTR` (QCPP_SNOT)
	bool empty () const { return !id_ || !*PR_GetString (id_); }
	// (no file compared two string_t ints with == when the members were typed: the translation compares through
	// QCPP_SEQ, so this changed nothing)
	friend bool operator== (Str a, Str b) { return !strcmp (a.c_str (), b.c_str ()); }
#ifndef QVR_GAME_TYPES_STRICT
	// (the transition: a string_t compares with an int as the int did, by its number)
	friend constexpr bool operator== (Str a, int b) { return a.id_ == b; }
#endif

private:
	int id_ = 0;
};

// A function reference (a think, touch, use or th_* field; a function global): its progs function number, the index
// of its game_table.cpp line. Saves keep it by name; 0 is no function.
class Fn
{
public:
	constexpr Fn () = default;
	constexpr QVR_GAME_IMPLICIT Fn (int num) : num_ (num) {}
	constexpr int num () const { return num_; }
	constexpr QVR_GAME_IMPLICIT operator int () const { return num_; }
	float bits () const { return QF (num_); }
	constexpr explicit operator bool () const { return num_ != 0; }
	friend constexpr bool operator== (Fn a, Fn b) { return a.num_ == b.num_; }
#ifndef QVR_GAME_TYPES_STRICT
	// (the transition: a number compares as the int did)
	friend constexpr bool operator== (Fn a, int b) { return a.num_ == b; }
#endif

private:
	int num_ = 0;
};

// An entity: its edict as the VM refers to it (the byte offset entity fields, globals and saves hold; 0 is world).
// Reads: `e->origin` (qfields, typed); str (), ent (), fn () read an int field typed. Stores: `e.set (&qfields::origin,
// v)`, the same as QSETF/QSETI/QSETV3 (the "assignment to world entity" error while the server runs, the edict index's
// watch and store hooks). The access is defined in game_ent.h, after qfields.
class Ent
{
public:
	constexpr Ent () = default;
	constexpr QVR_GAME_IMPLICIT Ent (int ofs) : ofs_ (ofs) {}

	constexpr int ofs () const { return ofs_; }
	constexpr QVR_GAME_IMPLICIT operator int () const { return ofs_; }
	// the entity as a float's bits (a builtin parameter or a float slot the VM copied it through)
	float bits () const { return QF (ofs_); }
	edict_t *ed () const { return PROG_TO_EDICT (ofs_); }
	const qfields *operator->() const { return E (ofs_); }
	// QuakeC's `if (e)` / `!e` (QCPP_ENOT: world is the edict at offset 0)
	constexpr bool isWorld () const { return ofs_ == 0; }
	constexpr explicit operator bool () const { return ofs_ != 0; }
	friend constexpr bool operator== (Ent a, Ent b) { return a.ofs_ == b.ofs_; }
#ifndef QVR_GAME_TYPES_STRICT
	// (the transition: an offset compares as the int did)
	friend constexpr bool operator== (Ent a, int b) { return a.ofs_ == b; }
#endif

	Str str (int qfields::*m) const;
	Ent ent (int qfields::*m) const;
	Fn fn (int qfields::*m) const;
	Str str (Str qfields::*m) const;
	Ent ent (Ent qfields::*m) const;
	Fn fn (Fn qfields::*m) const;

	void set (float qfields::*m, float v) const;
	void set (glm::vec3 qfields::*m, const glm::vec3 &v) const;
	void set (int qfields::*m, int v) const;
	void set (int qfields::*m, Str v) const { set (m, v.id ()); }
	void set (int qfields::*m, Ent v) const { set (m, v.ofs_); }
	void set (int qfields::*m, Fn v) const { set (m, v.num ()); }
	void set (Str qfields::*m, Str v) const;
	void set (Ent qfields::*m, Ent v) const;
	void set (Fn qfields::*m, Fn v) const;

private:
	// a member's field offset in ints (what QSETF's fld:: constants were)
	template <typename T> int index (T qfields::*m) const;

	int ofs_ = 0;
};

// The translation's macros (E, QSETx, QCPP_SEQ, QCALLD, QCPP_STATE: game_rt.h's qcpp_i) and a call's parameters
// (qcpp_parms) take the typed values as the ints the VM stores; found by argument-dependent lookup.
constexpr int qcpp_i (Str s)
{
	return s.id ();
}
constexpr int qcpp_i (Ent e)
{
	return e.ofs ();
}
constexpr int qcpp_i (Fn f)
{
	return f.num ();
}
inline void qcpp_parm (float *qg, int o, Str v)
{
	((int *)qg)[o] = v.id ();
}
inline void qcpp_parm (float *qg, int o, Ent v)
{
	((int *)qg)[o] = v.ofs ();
}
inline void qcpp_parm (float *qg, int o, Fn v)
{
	((int *)qg)[o] = v.num ();
}

static_assert (sizeof (Str) == sizeof (int) && alignof (Str) == alignof (int), "a Str is the VM's int");
static_assert (sizeof (Ent) == sizeof (int) && alignof (Ent) == alignof (int), "an Ent is the VM's int");
static_assert (sizeof (Fn) == sizeof (int) && alignof (Fn) == alignof (int), "an Fn is the VM's int");
static_assert (__is_standard_layout (Str) && __is_trivially_copyable (Str), "Str: the VM's bits");
static_assert (__is_standard_layout (Ent) && __is_trivially_copyable (Ent), "Ent: the VM's bits");
static_assert (__is_standard_layout (Fn) && __is_trivially_copyable (Fn), "Fn: the VM's bits");

} // namespace game
