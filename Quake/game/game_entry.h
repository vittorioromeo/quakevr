// game_entry.h -- how the engine calls a typed game function: game::entry<qc::f> is a function without parameters that
// reads f's from the VM's slots (OFS_PARM0...), calls it and stores its value (OFS_RETURN), as game_table.cpp's rows
// need. entrySelf is for a function whose first parameter is QuakeC's self rather than a parameter of its own.
#pragma once
#include "game_rt.h"
#include "game_ent.h"

#include "Zancle/Trait/IsSame.hpp"
#include "Zancle/Trait/RemoveCVRef.hpp"

namespace game
{
template <typename T>
T entryParm (float* qg, int ofs)
{
	if constexpr (ZA_IS_SAME (T, float))
		return F (ofs);
	else if constexpr (ZA_IS_SAME (T, glm::vec3))
		return QV (ofs);
	else
		return T (I (ofs)); // (Ent, Str, Fn, int)
}

inline void entryReturn (float* qg, float v)
{
	F (OFS_RETURN) = v;
}
inline void entryReturn (float* qg, int v)
{
	I (OFS_RETURN) = v;
}
inline void entryReturn (float* qg, Ent v)
{
	I (OFS_RETURN) = v.ofs ();
}
inline void entryReturn (float* qg, Str v)
{
	I (OFS_RETURN) = v.id ();
}
inline void entryReturn (float* qg, Fn v)
{
	I (OFS_RETURN) = v.num ();
}
inline void entryReturn (float* qg, const glm::vec3& v)
{
	QSETV (OFS_RETURN, v);
}

template <typename T, T... i>
struct EntrySeq // 0, 1, ... n - 1: a parameter's index
{
};
template <int n>
#if __has_builtin(__make_integer_seq)
using EntryCount = __make_integer_seq<EntrySeq, int, n>;
#else
using EntryCount = EntrySeq<int, __integer_pack (n)...>; // (GCC)
#endif

template <auto fn, typename R, typename... Parms, int... i>
void enter (R (*) (Parms...), EntrySeq<int, i...>)
{
	[[maybe_unused]] float* const qg = qcvm->globals;
	if constexpr (ZA_IS_SAME (R, void))
	{
		fn (entryParm<ZA_REMOVE_CVREF (Parms)> (qg, OFS_PARM0 + 3 * i)...);
		QCPP_DONEG ();
	}
	else
		entryReturn (qg, fn (entryParm<ZA_REMOVE_CVREF (Parms)> (qg, OFS_PARM0 + 3 * i)...));
}
template <auto fn, typename R, typename... Parms, int... i>
void enterSelf (R (*) (Ent, Parms...), EntrySeq<int, i...>)
{
	[[maybe_unused]] float* const qg = qcvm->globals;
	if constexpr (ZA_IS_SAME (R, void))
	{
		fn (self (), entryParm<ZA_REMOVE_CVREF (Parms)> (qg, OFS_PARM0 + 3 * i)...);
		QCPP_DONEG ();
	}
	else
		entryReturn (qg, fn (self (), entryParm<ZA_REMOVE_CVREF (Parms)> (qg, OFS_PARM0 + 3 * i)...));
}
template <typename R, typename... Parms>
constexpr int entryParms (R (*) (Parms...))
{
	return sizeof...(Parms);
}

template <auto fn>
void entry ()
{
	enter<fn> (fn, EntryCount<entryParms (fn)> {});
}
template <auto fn>
void entrySelf ()
{
	enterSelf<fn> (fn, EntryCount<entryParms (fn) - 1> {});
}
} // namespace game
