/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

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

// vr_api_types.h -- vr_api.h's base (includes12): the few engine headers every area needs and the
// engine types they name, forward. Each vr_api_<area>.h includes it.

#ifndef QVR_VR_API_TYPES_H
#define QVR_VR_API_TYPES_H

// The engine headers it uses (C and C++ alike: each has its own extern "C"; includes-3)
#include "q_defs.h"
#include "q_filefwd.h" // QVR (includes-8): FILE without <stdio.h>
#include "cvar_type.h"
typedef struct gltexture_s gltexture_t; // (pointers only: the texture manager is gl_texmgr.h)


struct client_s;
struct edict_s;
struct qmodel_s;
struct sizebuf_s;
struct entity_s; // (render.h)

// QVR (includes12): the engine types it names, forward (pointers and the like only): not progs.h, world.h, q_sound.h,
// modelgen.h, wad.h, zone.h, sys.h, pr_comp.h (a user that needs one includes it). The anonymous ones are tagged with
// their typedef's name (C++ names unchanged).
typedef struct edict_s               edict_t;
typedef struct trace_t               trace_t;
typedef struct qpic_t                qpic_t;
typedef struct sfx_s                 sfx_t;
typedef struct sfxcache_s            sfxcache_t;
typedef struct channel_t             channel_t;
typedef struct portable_samplepair_t portable_samplepair_t;
typedef struct stvert_t              stvert_t;
typedef struct dtriangle_s           dtriangle_t;
typedef struct trivertx_t            trivertx_t;
typedef struct cache_user_s          cache_user_t;
typedef int                          func_t;     // pr_comp.h
typedef int64_t                      qfileofs_t; // sys.h

#endif // QVR_VR_API_TYPES_H
