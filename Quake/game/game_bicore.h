// game_bicore.h -- the engine's value cores of the hottest builtins (docs/vr-port/GAME_CPP_IDIOMS.md step 5), typed:
// pr_cmds.c's PFC_* (Quake/pr_bicore.h), the work its PF_* did, on values. game_bi.h's wrappers of the signature
// table's `core` builtins call these with no OFS_PARM stores (the value still left in OFS_RETURN by the wrapper, for the
// readers after a bare call). The vectors are passed by address (the core copies them first).
#pragma once

#include "game_types.h"
#include "pr_bicore.h"

#include <glm/vec3.hpp>

namespace game::bi
{
// makevectors's three vectors (the v_forward / v_right / v_up globals it set)
struct Vectors
{
	glm::vec3 forward, right, up;
};

// Sets a tuning constant (vr_tunables.inc) by name: what a test uses where cvar_set silently does nothing (it prints
// "TUNING CONSTANT" now, and qvr_checks rejects it). A release build's constants are constants: nothing is set.
inline void tune_set (Str name, Str val)
{
	PFC_tune_set (name.id (), val.id ());
}
} // namespace game::bi

namespace game::bi::core
{
inline Vectors makevectors (const glm::vec3& angles)
{
	PFC_makevectors (&angles.x);
	const globalvars_t* const g = pr_global_struct;
	return Vectors {glm::vec3 (g->v_forward[0], g->v_forward[1], g->v_forward[2]),
	                glm::vec3 (g->v_right[0], g->v_right[1], g->v_right[2]),
	                glm::vec3 (g->v_up[0], g->v_up[1], g->v_up[2])};
}
inline void setorigin (Ent e, const glm::vec3& o)
{
	const SvProfScope prof (SVP_BI_SETORIGIN); // (vr_svtickprof)
	PFC_setorigin (e.ofs (), &o.x);
}
inline void setsize (Ent e, const glm::vec3& mn, const glm::vec3& mx)
{
	PFC_setsize (e.ofs (), &mn.x, &mx.x);
}
inline float vectoyaw (const glm::vec3& v)
{
	return PFC_vectoyaw (&v.x);
}
inline glm::vec3 vectoangles (const glm::vec3& v)
{
	glm::vec3 r;
	PFC_vectoangles (&v.x, &r.x);
	return r;
}
inline void traceline (const glm::vec3& v1, const glm::vec3& v2, float nomonsters, Ent e)
{
	const SvProfScope prof (SVP_BI_TRACELINE); // (vr_svtickprof)
	PFC_traceline (&v1.x, &v2.x, nomonsters, e.ofs ());
}
inline Ent checkclient ()
{
	return Ent (PFC_checkclient ());
}
inline Ent findradius (const glm::vec3& org, float rad)
{
	const SvProfScope prof (SVP_BI_FINDRADIUS); // (vr_svtickprof)
	return Ent (PFC_findradius (&org.x, rad));
}
inline Ent spawn ()
{
	const SvProfScope prof (SVP_BI_SPAWN); // (vr_svtickprof)
	return Ent (PFC_spawn ());
}
inline void remove (Ent e)
{
	const SvProfScope prof (SVP_BI_REMOVE); // (vr_svtickprof)
	PFC_remove (e.ofs ());
}
inline Ent find (Ent start, int field, Str match)
{
	const SvProfScope prof (SVP_BI_FIND); // (vr_svtickprof)
	return Ent (PFC_find (start.ofs (), field, match.id ()));
}
inline float pointcontents (const glm::vec3& p)
{
	const SvProfScope prof (SVP_BI_POINTCONTENTS); // (vr_svtickprof)
	return PFC_pointcontents (&p.x);
}
inline Ent nextent (Ent start)
{
	return Ent (PFC_nextent (start.ofs ()));
}
// (qcidiom9) the movement builtins: self moves, as the builtin read it
inline float walkmove (float yaw, float dist)
{
	const SvProfScope prof (SVP_BI_WALKMOVE); // (vr_svtickprof)
	return PFC_walkmove (yaw, dist);
}
inline float droptofloor ()
{
	const SvProfScope prof (SVP_BI_DROPTOFLOOR); // (vr_svtickprof)
	return PFC_droptofloor ();
}
inline float checkbottom (Ent e)
{
	const SvProfScope prof (SVP_BI_CHECKBOTTOM); // (vr_svtickprof)
	return PFC_checkbottom (e.ofs ());
}
inline void ChangeYaw ()
{
	PFC_changeyaw ();
}
// movetogoal's value is whatever OFS_RETURN holds after it (0 off the ground, else what was there: the builtin
// writes it only then); the wrapper writes it back, unchanged
inline float movetogoal (float dist)
{
	const SvProfScope prof (SVP_BI_MOVETOGOAL); // (vr_svtickprof)
	PFC_movetogoal (dist);
	return qcvm->globals[OFS_RETURN];
}
// (qcidiom11) setmodel, cvar_set, ftos/vtos (a tempstring), and the VR builtins tracebox, makeforward, isragdoll
inline void setmodel (Ent e, Str m)
{
	const SvProfScope prof (SVP_BI_SETMODEL); // (vr_svtickprof)
	PFC_setmodel (e.ofs (), m.id ());
}
inline void cvar_set (Str var, Str val)
{
	PFC_cvar_set (var.id (), val.id ());
}
inline Str ftos (float v)
{
	return Str (PFC_ftos (v));
}
inline Str vtos (const glm::vec3& v)
{
	return Str (PFC_vtos (&v.x));
}
inline void tracebox (const glm::vec3& v1, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& v2, float nomonsters, Ent e)
{
	const SvProfScope prof (SVP_BI_TRACEBOX); // (vr_svtickprof)
	PFC_tracebox (&v1.x, &mins.x, &maxs.x, &v2.x, nomonsters, e.ofs ());
}
inline void makeforward (const glm::vec3& angles)
{
	PFC_makeforward (&angles.x);
}
inline float isragdoll (Ent e)
{
	return PFC_isragdoll (e.ofs ());
}
} // namespace game::bi::core

// The typed prints (GAME_CPP_IDIOMS.md step 8, qcidiom13): QuakeC's `dprint ("x="); dprint (ftos (x)); dprint ("\n");`
// as `game::dprint (qstr::x_eq, x, qstr::nl);`. Each piece is printed as its own one-argument builtin call printed it
// (the same text, the same Con_DPrintf / SV_BroadcastPrintf calls in the same order): a string as it is, a float as
// ftos formats it, a vector as vtos, with no OFS_PARM store and no dispatch. The arguments are evaluated before the
// first piece is printed: Misc/quakevr/game_prints.py merges only pieces that read no state a print changes.
// A number still goes through ftos's tempstring and leaves its string in OFS_RETURN, as the QuakeC did: the tempstring
// ring's first use of a buffer takes an engine string slot, so skipping it renumbers every later engine string (the same
// texts, other ids in the entities' string fields: the state hashes differ; beasts_bare, qcidiom13). PFC_ftostext /
// PFC_vtostext are the text alone, for new code that never made the tempstring.
namespace game
{
namespace detail
{
template <void (*P) (const char* const*, int)>
void printPiece (Str s)
{
	const char* t = s.c_str ();
	P (&t, 1);
}
template <void (*P) (const char* const*, int)>
void printPiece (float v)
{
	const Str s (PFC_ftos (v));
	((int*)qcvm->globals)[OFS_RETURN] = s.id ();
	printPiece<P> (s);
}
template <void (*P) (const char* const*, int)>
void printPiece (const glm::vec3& v)
{
	const Str s (PFC_vtos (&v.x));
	((int*)qcvm->globals)[OFS_RETURN] = s.id ();
	printPiece<P> (s);
}
} // namespace detail

template <typename... A>
void dprint (const A&... a)
{
	(detail::printPiece<PFC_dprint> (a), ...);
}
template <typename... A>
void bprint (const A&... a)
{
	(detail::printPiece<PFC_bprint> (a), ...);
}
} // namespace game
