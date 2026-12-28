// game_types.h -- the VM's typed values: a string (Str), an entity (Ent) and a function reference (Fn), each the int
// the VM stores (same size, alignment and layout: the static_asserts), so game_fields.h's and game_globals.h's members
// carry their QuakeC type (GAME_CPP_IDIOMS.md step 3; the build makes the engine's definitions from it) while
// saves, entvars_t and the engine see the same ints. game_ent.h adds the field access (Ent's reads and stores, its
// typed readers), the globals as a reference and the frame.
//
// Strict (qcidiom7): no implicit conversion to or from int and no compare with an int. The named forms: id () / ofs ()
// / num () for the int (an untyped qc:: parameter, an int local, arithmetic), the explicit constructors Str (i) /
// Ent (i) / Fn (i) for an int stored typed, and bits () for a VM value passed or stored as a float's bits
// (Misc/quakevr/game_types_explicit.py gives a file's errors these forms; game_types.py keeps this header strict).
#pragma once

#include "game_rt.h"

#include "Zancle/Base/Strcmp.hpp"
#include "vr/vr_prefcvar.hpp"
#include "vr/vr_tunable_type.hpp"

namespace qvr::clientprefs
{
float of (const cvar_t& var, const edict_t* player); // (vr_clientprefs.hpp)
}


namespace game
{

using ::qcpp_i; // (game_rt.h's int one, beside this namespace's typed ones below)

// A VM string (string_t: an offset in the progs' string table, or an engine string). Saves keep its text; QuakeC
// compares strings by contents, so does operator==.
class Str
{
public:
	constexpr Str () = default;
	constexpr explicit Str (int id) : id_ (id)
	{
	}
	// a static string the code makes (PR_SetEngineString: the pointer is kept, never copied)
	static Str engine (const char* s)
	{
		return Str (PR_SetEngineString (s));
	}

	constexpr int id () const
	{
		return id_;
	}
	// the string_t as a float's bits (a builtin parameter or a float slot the VM copied it through)
	float bits () const
	{
		return QF (id_);
	}
	const char* c_str () const
	{
		return PR_GetString (id_);
	}
	// QuakeC's `!s` / `s == NULLSTR` (QCPP_SNOT)
	bool empty () const
	{
		return !id_ || !*PR_GetString (id_);
	}
	// (no file compared two string_t ints with == when the members were typed: the translation compares through
	// QCPP_SEQ, so this changed nothing)
	friend bool operator== (Str a, Str b)
	{
		return !ZA_STRCMP (a.c_str (), b.c_str ());
	}

private:
	int id_; // (no initialiser: a trivial default constructor; `T x{}` is 0)
};

// A text the game code names where it uses it, QS ("progs/vr_rock1.mdl"): its string_t in the loaded progs' string table,
// looked up at the first use after a load (QCCpp_Text: equal texts have one string_t) and kept.
class Text
{
public:
	constexpr explicit Text (const char* text) : text_ (text)
	{
	}
	Str str ()
	{
		if (load_ != qcpp_textload) [[unlikely]]
		{
			id_ = QCCpp_Text (text_);
			load_ = qcpp_textload;
		}
		return Str (id_);
	}

private:
	const char* text_;
	int id_ = 0;
	unsigned load_ = 0;
};
#define QS(text)                                    \
	([] () -> game::Str                             \
	{                                               \
		static constinit game::Text qs_text {text}; \
		return qs_text.str ();                      \
	}())

// A function reference (a think, touch, use or th_* field; a function global): its progs function number, the index
// of its game_table.cpp line. Saves keep it by name; 0 is no function.
class Fn
{
public:
	constexpr Fn () = default;
	constexpr explicit Fn (int num) : num_ (num)
	{
	}
	constexpr int num () const
	{
		return num_;
	}
	float bits () const
	{
		return QF (num_);
	}
	constexpr explicit operator bool () const
	{
		return num_ != 0;
	}
	friend constexpr bool operator== (Fn a, Fn b)
	{
		return a.num_ == b.num_;
	}

private:
	int num_; // (no initialiser: a trivial default constructor; `T x{}` is 0)
};

// An entity: its edict as the VM refers to it (the byte offset entity fields, globals and saves hold; 0 is world).
// Reads: `e->origin` (qfields, typed); str (), ent (), fn () read an int field typed. Stores: `e.set (&qfields::origin,
// v)`, the same as QSETF/QSETI/QSETV3 (the "assignment to world entity" error while the server runs, the edict index's
// watch and store hooks). The access is defined in game_ent.h, after qfields.
class Ent
{
public:
	constexpr Ent () = default;
	constexpr explicit Ent (int ofs) : ofs_ (ofs)
	{
	}

	constexpr int ofs () const
	{
		return ofs_;
	}
	// the entity as a float's bits (a builtin parameter or a float slot the VM copied it through)
	float bits () const
	{
		return QF (ofs_);
	}
	edict_t* ed () const
	{
		return PROG_TO_EDICT (ofs_);
	}
	const qfields* operator->() const
	{
		return E (ofs_);
	}
	// QuakeC's `if (e)` / `!e` (QCPP_ENOT: world is the edict at offset 0)
	constexpr bool isWorld () const
	{
		return ofs_ == 0;
	}
	constexpr explicit operator bool () const
	{
		return ofs_ != 0;
	}
	friend constexpr bool operator== (Ent a, Ent b)
	{
		return a.ofs_ == b.ofs_;
	}

	Str str (int qfields::* m) const;
	Ent ent (int qfields::* m) const;
	Fn fn (int qfields::* m) const;
	Str str (Str qfields::* m) const;
	Ent ent (Ent qfields::* m) const;
	Fn fn (Fn qfields::* m) const;

	void set (float qfields::* m, float v) const;
	void set (glm::vec3 qfields::* m, const glm::vec3& v) const;
	void set (int qfields::* m, int v) const;
	void set (int qfields::* m, Str v) const
	{
		set (m, v.id ());
	}
	void set (int qfields::* m, Ent v) const
	{
		set (m, v.ofs_);
	}
	void set (int qfields::* m, Fn v) const
	{
		set (m, v.num ());
	}
	void set (Str qfields::* m, Str v) const;
	void set (Ent qfields::* m, Ent v) const;
	void set (Fn qfields::* m, Fn v) const;

	// QuakeC's frame function prefix `[frame, think]` (QCPP_STATE on self): nextthink, frame, think (game_ent.h)
	void state (float frame, Fn think) const;

private:
	// a member's field offset in ints (what QSETF's fld:: constants were)
	template <typename T>
	int index (T qfields::* m) const;

	int ofs_; // (no initialiser: a trivial default constructor; `T x{}` is 0)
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
inline void qcpp_parm (float* qg, int o, Str v)
{
	((int*)qg)[o] = v.id ();
}
inline void qcpp_parm (float* qg, int o, Ent v)
{
	((int*)qg)[o] = v.ofs ();
}
inline void qcpp_parm (float* qg, int o, Fn v)
{
	((int*)qg)[o] = v.num ();
}

static_assert (sizeof (Str) == sizeof (int) && alignof (Str) == alignof (int), "a Str is the VM's int");
static_assert (sizeof (Ent) == sizeof (int) && alignof (Ent) == alignof (int), "an Ent is the VM's int");
static_assert (sizeof (Fn) == sizeof (int) && alignof (Fn) == alignof (int), "an Fn is the VM's int");
static_assert (__is_standard_layout (Str) && __is_trivially_copyable (Str), "Str: the VM's bits");
static_assert (__is_standard_layout (Ent) && __is_trivially_copyable (Ent), "Ent: the VM's bits");
static_assert (__is_standard_layout (Fn) && __is_trivially_copyable (Fn), "Fn: the VM's bits");
// Trivially default-constructible (trivtypes, his words 2026-12-01): game_globals.h's ~30,000 and game_fields.h's typed
// members cost the compiler what plain ints do. An unset local holds garbage like an int's: write `Ent e{};` (world),
// `Str s{}`, `Fn f{}` (qvr_checks game_types fails a declaration without an initialiser outside those two headers).
static_assert (__is_trivially_constructible (Str) && __is_trivial (Str), "Str: trivially default-constructible");
static_assert (__is_trivially_constructible (Ent) && __is_trivial (Ent), "Ent: trivially default-constructible");
static_assert (__is_trivially_constructible (Fn) && __is_trivial (Fn), "Fn: trivially default-constructible");

} // namespace game

namespace game::bi
{
// Per-player preference `p` (qvr::PrefCvar: how a player holds, reloads, grabs, moves) as `player` chose it: their own when
// they sent it, else (a bot, one just joined, single player) the server's.
inline float clientpref (game::Ent player, const qvr::PrefCvar& p)
{
	return qvr::clientprefs::of (p, player.ed ());
}
// ... this game's own setting, nobody's in particular: what a test puts back, what a map's load goes by.
inline float hostpref (const qvr::PrefCvar& p)
{
	return p.ofThisSeat ();
}
// A setting with no variable of its own, by name: a data file's (quakevr/data), a client's on a dedicated server. Any
// other is read as itself: qvr::vr_x.value, or an engine's ::skill.value (the build's view declares the ones a file names).
inline float setting (const char* name)
{
	return VR_QC_Setting (name);
}
} // namespace game::bi
