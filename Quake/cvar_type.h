/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

// cvar_type.h -- QVR (includes-5): the cvar type alone (cvar.h's cvarflags_t, cvar_t: no includes), for the
// headers that only declare cvars (vr_cvars.hpp's thousands of `extern cvar_t`).

#ifndef CVAR_TYPE_H
#define CVAR_TYPE_H

#ifdef __cplusplus
extern "C"
{
#endif

    typedef enum
    {
        CVAR_NONE        = 0,
        CVAR_ARCHIVE     = (1U << 0), // if set, causes it to be saved to config
        CVAR_NOTIFY      = (1U << 1), // changes will be broadcasted to all players (q1)
        CVAR_SERVERINFO  = (1U << 2), // added to serverinfo will be sent to clients (q1/net_dgrm.c and qwsv)
        CVAR_USERINFO    = (1U << 3), // added to userinfo, will be sent to server (qwcl)
        CVAR_CHANGED     = (1U << 4),
        CVAR_ROM         = (1U << 6),
        CVAR_LOCKED      = (1U << 8),  // locked temporarily
        CVAR_REGISTERED  = (1U << 10), // the var is added to the list of variables
        CVAR_CALLBACK    = (1U << 16), // var has a callback
        CVAR_USERDEFINED = (1U << 17), // cvar was created by the user/mod, and needs to be saved a bit differently.
        CVAR_AUTOCVAR    = (1U << 18), // cvar changes need to feed back to qc global changes.
        CVAR_SEATPREF = (1U << 19), // QVR: splitscreen: a per-player preference, a value per seat (vr/vr_seatlook.cpp)
        CVAR_COUNTER  = (1U << 20), // QVR: the engine's own running count, not a setting: not in cvar_changes (cvar.h)
    } cvarflags_t;

    struct cvar_s; // (defined below)
    typedef void (*cvarcallback_t)(struct cvar_s*);
    typedef void (*cvarcompletion_t)(struct cvar_s*, const char*);

    typedef struct cvar_s
    {
        const char*      name;
        const char*      string;
        cvarflags_t      flags;
        float            value;
        const char*      default_string; // johnfitz -- remember defaults for reset function
        cvarcallback_t   callback;
        cvarcompletion_t completion;
        struct cvar_s*   next;
    } cvar_t;

#ifdef __cplusplus
}
#endif

#endif /* CVAR_TYPE_H */
