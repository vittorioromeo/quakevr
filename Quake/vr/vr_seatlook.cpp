// vr_seatlook.cpp -- splitscreen (splitmenu, item 11; SPLITSCREEN.md section 38): each seat's own look; splitopts
// (section 41): each seat's own preferences, generically.
//
// splitopts (his words 2026-11-29: the player effects hue each player's; "fix these issues systematically ... scales to
// any number of players"): what was the look's list is now one flag, CVAR_SEATPREF (cvar.h), a per-player preference:
// every QVR_PREF and QVR_OWN setting (vr_cvars.cpp), the engine's player settings marked so (sensitivity, joy_ look,
// fov, crosshair, hudstyle, scr_sbaralpha, cl_bob, cl_rollangle, _cl_name, _cl_color) and every row of the player's own
// menu pages (menu::markSeatPrefPages: Player Appearance, Ranger Head, Colours, Visor). Each is swapped in for its seat
// exactly as the look was (below), saved per seat (seat_look lines), sent by its seat's client (QVR_PREF), and read by
// whatever runs or draws as that seat (its menu, its view, its HUD). A swap runs the setting's callback where the two
// seats' values differ, so state made from it (hudstyle, the crosshair's character, the iron sights' skins: lazily,
// VR_SightsApply) follows the seat.
//
// His words (2026-11-28): "Player customization settings are shared, it would be nice if each player could customize
// their own character." The look is the player's name and colours and every setting of Options > Player Appearance
// (and its Ranger Head page): qvr::menu::seatLook* lists them, the page's own rows. Seat 1's are the cvars, as ever (his
// config unchanged). Each seat 2-4 keeps its own value of a setting once its player changed it (its seat menu's
// Customize page), and follows seat 1's for the others.
//
// How: while a seat 2-4 is current (seat::Scope, makeCurrent: its client frame, its tile's drawing, its keys), its own
// values are in the cvars, seat 1's kept aside: one exchange of each owned cvar's string and value as the seat comes in,
// the same exchange as it goes (lookSwitched). So everything that reads a cvar for "this player" reads the seat's: its
// own body in its tile, its avatar calibration and preferences sent up by its client, its name and colour at sign-on and
// the "name" and "color" commands it forwards. No callback runs at the exchange (none of the look's settings has one but
// the voice's, left out: its sounds are the window's). The config is written as seat 1 (host.c), the seats' own values
// after their bindings as `seat_look <2-4> <cvar> "<value>"` lines.

#include "cvar_type.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "vr_seat.hpp"

#include "cvars/vr_cvars_player.hpp"
#include "vr_menu.hpp"
#include "Zancle/Base/Strcmp.hpp"

#include <stdio.h>

extern "C" cvar_t cl_name;  // cl_main.c: _cl_name
extern "C" cvar_t cl_color; // cl_main.c: _cl_color

namespace qvr::seat
{

namespace
{

constexpr int maxLookVars = 512; // (the settings a seat has made its own: the flagged ones it set)

struct LookVar
{
    cvar_t* var = nullptr;
    bool    own[maxSeats]{}; // seat s has its own value (seat 0: never; its are the cvar's)
    char*   str[maxSeats]{}; // seat s's own string while it is not current; while it is, seat 0's (the exchange)
    float   val[maxSeats]{}; // ... and its value
};

struct LookState
{
    LookVar vars[maxLookVars];
    int     count      = 0;
    int     in         = 0;     // the seat whose own values are in the cvars now (0: seat 1's alone)
    bool    marked     = false; // the player's own menu pages' rows flagged (menu::markSeatPrefPages, once)
    bool    exchanging = false; // a swap's callbacks running (VR_SeatPrefsExchanging)
};
LookState look; // seat-shared: every seat's own look, by seat (the cvars hold the current seat's)

[[nodiscard]] LookVar* find(const cvar_t* var)
{
    for (int i = 0; i < look.count; i++)
    {
        if (look.vars[i].var == var)
        {
            return &look.vars[i];
        }
    }
    return nullptr;
}

[[nodiscard]] LookVar* findOrAdd(cvar_t* var)
{
    LookVar* v = find(var);
    if (!v && look.count < maxLookVars)
    {
        v      = &look.vars[look.count++];
        v->var = var;
    }
    return v;
}

void ensureMarked()
{
    if (!look.marked)
    {
        look.marked = true;
        menu::markSeatPrefPages();
    }
}

// Seat s's own values and the cvars' exchanged (in, or back out: the same step); then the callbacks of the ones that
// differ, so what they made follows (splitopts)
void exchange(const int s)
{
    for (int i = 0; i < look.count; i++)
    {
        LookVar& v = look.vars[i];
        if (v.own[s])
        {
            const char* str = v.var->string;
            v.var->string   = v.str[s];
            v.str[s]        = const_cast<char*>(str);
            const float val = v.var->value;
            v.var->value    = v.val[s];
            v.val[s]        = val;
        }
    }
    look.exchanging = true;
    for (int i = 0; i < look.count; i++)
    {
        LookVar& v = look.vars[i];
        if (v.own[s] && v.var->callback && ZA_STRCMP(v.var->string, v.str[s]) != 0)
        {
            v.var->callback(v.var);
        }
    }
    look.exchanging = false;
}

[[nodiscard]] int seatArg(const int i)
{
    const int s = Cmd_Argc() > i ? Q_atoi(Cmd_Argv(i)) - 1 : -1;
    return s >= 1 && s < maxSeats ? s : -1;
}

// Seat s's value of `var` set (its own from now on): in the cvar while it is current, else kept aside.
void setOwn(const int s, cvar_t* var, const char* value)
{
    LookVar* v = findOrAdd(var);
    if (!v)
    {
        return;
    }
    if (s == look.in)
    {
        if (!v->own[s])
        {
            v->own[s] = true; // (the cvar's value, seat 0's, goes aside as the exchange keeps it)
            v->str[s] = Z_Strdup(var->string);
            v->val[s] = var->value;
        }
        Cvar_SetQuick(var, value);
        return;
    }
    if (v->own[s])
    {
        Z_Free(v->str[s]);
    }
    v->own[s] = true;
    v->str[s] = Z_Strdup(value);
    v->val[s] = Q_atof(value);
}

// seat_look <2-4> <cvar> [value]: that seat's own value of one of the look's settings (printed without a value)
void seatLook_f()
{
    const int s   = seatArg(1);
    cvar_t*   var = Cmd_Argc() > 2 ? Cvar_FindVar(Cmd_Argv(2)) : nullptr;
    if (s < 0 || !var || !lookVar(var))
    {
        Con_Printf(
            "seat_look <2-%d> <cvar> [value] : that seat's own name (_cl_name), colours (_cl_color) or other "
            "per-player preference (vr_seat_prefs lists them)\n",
            maxSeats);
        return;
    }
    if (Cmd_Argc() < 4)
    {
        Con_Printf("seat %d: \"%s\" is \"%s\"%s\n", s + 1, var->name, lookString(s, var), lookOwns(s, var) ? "" : " (seat 1's)");
        return;
    }
    setOwn(s, var, Cmd_Argv(3));
}

// seat_look_reset <2-4>: that seat's own look forgotten (it follows seat 1's again)
void seatLookReset_f()
{
    const int s = seatArg(1);
    if (s < 0)
    {
        Con_Printf("seat_look_reset <2-%d> : that seat's own look forgotten (seat 1's again)\n", maxSeats);
        return;
    }
    lookReset(s);
}

} // namespace

void lookSwitched(const int to)
{
    if (look.in == to)
    {
        return;
    }
    if (look.in > 0)
    {
        exchange(look.in); // (seat 1's back in the cvars)
    }
    look.in = to > 0 && to < maxSeats ? to : 0;
    if (look.in > 0)
    {
        exchange(look.in);
    }
}

bool lookVar(const cvar_t* var)
{
    ensureMarked();
    return var == &cl_name || var == &cl_color || (var->flags & CVAR_SEATPREF) != 0;
}

void lookOwn(cvar_t* var)
{
    const int s = current().index;
    if (s <= 0 || s >= maxSeats || lookOwns(s, var))
    {
        return;
    }
    if (var == &cl_name)
    {
        // (its name until now: seat 1's with its number, CL_SeatName)
        char name[64];
        CL_SeatName(s, name, sizeof(name));
        setOwn(s, var, name);
        return;
    }
    setOwn(s, var, var->string);
}

bool lookOwns(const int s, const cvar_t* var)
{
    const LookVar* v = s > 0 && s < maxSeats ? find(var) : nullptr;
    return v && v->own[s];
}

const char* lookString(const int s, const cvar_t* var)
{
    const LookVar* v = find(var);
    if (s > 0 && s < maxSeats && v && v->own[s])
    {
        return s == look.in ? var->string : v->str[s];
    }
    // seat 0's: aside while a seat with its own value is current
    return v && look.in > 0 && v->own[look.in] ? v->str[look.in] : var->string;
}

void lookReset(const int s)
{
    if (s <= 0 || s >= maxSeats)
    {
        return;
    }
    const int was = look.in;
    lookSwitched(0);
    for (int i = 0; i < look.count; i++)
    {
        LookVar& v = look.vars[i];
        if (v.own[s])
        {
            Z_Free(v.str[s]);
            v.str[s] = nullptr;
            v.own[s] = false;
        }
    }
    lookSwitched(was);
}

void lookDefaultHue(const int s)
{
    // splitmenu2 (his words 2026-11-30: "make every splitscreen seat have a different starting hue by default, so that
    // the markers have different colours, that can then be customized by the players themselves"): a seat without a hue
    // of its own takes seat 1's turned s quarters of the wheel (seat 2 a quarter on, 3 half, 4 three quarters), as its
    // own: kept and saved (seat_look) until its player changes it.
    if (s <= 0 || s >= maxSeats || lookOwns(s, &vr_player_hue))
    {
        return;
    }
    const float h1 = Q_atof(lookString(0, &vr_player_hue));
    const int   h  = (static_cast<int>(h1 + 0.5f) + s * 90) % 360;
    setOwn(s, &vr_player_hue, va("%d", h < 0 ? h + 360 : h));
}

namespace
{
// vr_seat_prefs: the per-player preferences listed (CVAR_SEATPREF), with the count
void seatPrefs_f()
{
    ensureMarked();
    int n = 0;
    for (cvar_t* v = Cvar_FindVarAfter("", 0); v; v = v->next)
    {
        if (lookVar(v))
        {
            Con_Printf("%s%s", n % 4 ? " " : (n ? "\n" : ""), v->name);
            n++;
        }
    }
    Con_Printf("\nvr_seat_prefs: %d per-player preferences\n", n);
}
} // namespace

void registerLookCommands()
{
    Cmd_AddCommand("vr_seat_prefs", seatPrefs_f);
    Cmd_AddCommand("seat_look", seatLook_f);
    Cmd_AddCommand("seat_look_reset", seatLookReset_f);
}

} // namespace qvr::seat

// keys.c's Key_WriteBindings, after the seats' bindings (the config is written as seat 1: host.c)
extern "C" void VR_SeatLookWrite(cfgtext_t* f)
{
    using namespace qvr::seat;
    for (int s = 1; s < maxSeats; s++)
    {
        for (int i = 0; i < look.count; i++)
        {
            if (look.vars[i].own[s])
            {
                CfgText_Printf(f, "seat_look %d %s \"%s\"\n", s + 1, look.vars[i].var->name, lookString(s, look.vars[i].var));
            }
        }
    }
}

// cvar.c's Cvar_SetQuick while a seat 2-4 is current: one of the look's settings set then (its Customize page, "seat 2
// name ...", "seat 2 color ...") becomes that seat's own first, so the set never reaches seat 1's
extern "C" void VR_SeatLookSetting(cvar_t* var)
{
    using namespace qvr::seat;
    const int s = current().index;
    if (s > 0 && s < maxSeats && !lookOwns(s, var) && lookVar(var))
    {
        lookOwn(var);
    }
}

// cl_main.c's CL_SignonReply and the join screen's names: seat s's own name, if it has one (else NULL)
extern "C" const char* VR_SeatLookName(const int seat)
{
    return qvr::seat::lookOwns(seat, &cl_name) ? qvr::seat::lookString(seat, &cl_name) : nullptr;
}

// ... and seat 1's name, whichever seat is current
extern "C" const char* VR_SeatLookName1()
{
    return qvr::seat::lookString(0, &cl_name);
}

extern "C" int VR_SeatPrefsExchanging()
{
    return qvr::seat::look.exchanging ? 1 : 0;
}
