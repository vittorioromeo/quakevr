// vr_cvars_util.hpp -- cvar helpers that need no cvar by name: every cvar in turn, a cvar set for a scope, cvars kept
// and put back (vr_cvars.cpp). The cvars by name: vr_cvars.hpp.

#pragma once

extern "C"
{
#include "cvar_type.h"
#include "q_defs.h"
#include "cvar.h"
}

#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::cvars
{

// fn(cvar_t*) for every cvar the engine has, in its list's order (by name).
template <typename F>
void forEach(F&& fn)
{
    for (cvar_t* var = Cvar_FindVarAfter("", 0); var; var = var->next)
    {
        fn(var);
    }
}

// A Quake VR setting's kind in multiplayer: its vr_cvars.inc row's QVR_RULE, QVR_PREF or QVR_OWN (vr_cvars.hpp); Unset
// for a row with none and for every cvar that is not Quake VR's.
enum class Kind
{
    Unset,
    Rule,
    Pref,
    Own,
};
[[nodiscard]] Kind        kindOf(const cvar_t* var);
[[nodiscard]] const char* kindName(Kind kind); // "unset", "rule", "pref", "own"

// fn(cvar_t*, Kind) for every vr_cvars.inc setting whose row says its kind, in the table's order.
template <typename F>
void forEachWithKind(F&& fn);

// A studio's `count` sliders (cvars showing an entry's values; a slider moved is laid into it): whether the settings were
// reset (`resetall`, Reset All, a batch's vr_test_reset), not a slider moved, one at a time: several off what was `shown`
// at once, every one at its default. The studio then shows the entry's values again; laid in, the defaults overwrote it.
[[nodiscard]] bool slidersReset(cvar_t* const* sliders, const float* shown, int count);

// A cvar set for a scope (RAII): `value` now, its string before put back when the Override goes (a test's setting).
// The main thread's (cvars are). Never held across a call that can run QuakeC or reach Host_Error (CODE_STYLE.md,
// "Threads"): the error's longjmp skips the destructor; VR_OnHostError puts back the ones it skipped (putBackAll).
class Override
{
public:
    Override(cvar_t& var, float value);
    Override(cvar_t& var, const char* value);
    ~Override();
    Override(const Override&)            = delete;
    Override& operator=(const Override&) = delete;

    // VR_OnHostError (vr_hosterror.cpp): every Override still alive put back, the newest first, as their scopes' ends
    // would have (each named in the console). Returns how many.
    static int putBackAll();

private:
    cvar_t&    var;
    za::String was;
    Override*  older{nullptr}; // the Override made before this one and still alive (a list: putBackAll)
};

// Cvars' values kept before a run changes them (a playback, a scenario) and put back by restore(): the latest kept
// first, so a cvar kept twice ends at its first kept value. Not on destruction (a file's own one lives to the exit).
class Snapshot
{
public:
    void               keep(cvar_t& var);
    void               restore();
    [[nodiscard]] bool empty() const
    {
        return saved.empty();
    }
    [[nodiscard]] int size() const
    {
        return static_cast<int>(saved.size());
    }

private:
    struct Saved
    {
        cvar_t*    var;
        za::String value;
    };
    za::Vector<Saved> saved;
};

namespace detail
{
struct KindRow
{
    cvar_t* var;
    Kind    kind;
};
// The vr_cvars.inc rows with a kind (vr_cvars.cpp).
[[nodiscard]] const KindRow* kindRows(int& count);
} // namespace detail

template <typename F>
void forEachWithKind(F&& fn)
{
    int                    count = 0;
    const detail::KindRow* rows  = detail::kindRows(count);
    for (int i = 0; i < count; i++)
    {
        fn(rows[i].var, rows[i].kind);
    }
}

} // namespace qvr::cvars
