/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
Copyright (C) 2010-2019 QuakeSpasm developers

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

#ifndef QUAKEDEFS_H
#define QUAKEDEFS_H

// quakedef.h -- primary header for client

// QVR BEGIN: includes (the includes rounds: quakedef.h split into the q_*.h headers; the umbrella over them)
#include "q_version.h"

#ifndef RC_INVOKED // skip the rest of the file when compiling resources
#include "q_defs.h"

#include "q_limits.h"
#include "q_items.h"

#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"

#include "protocol.h"
#include "net.h"

#include "cmd.h"
#include "crc.h"

#include "platform.h"
// QVR (build speed; includes-1: for every file, not only the VR module's): only the SDL headers these engine headers
// use, not all of SDL (SDL.h, whose SDL_audio.h brought SDL_endian.h and with it <intrin.h>); a file that calls SDL
// includes "q_sdl.h" (SDL.h) itself.
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_assert.h>
#include <SDL2/SDL_atomic.h>
#include <SDL2/SDL_version.h>
#else
#include "SDL_stdinc.h"
#include "SDL_assert.h"
#include "SDL_atomic.h"
#include "SDL_version.h"
#endif
#include "q_gl.h" // (includes-2: OpenGL; the GL headers include it themselves)

#include "progs.h"
#include "savedata.h"
#include "server.h"

#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "render.h"
#include "view.h"
#include "sbar.h"
#include "q_sound.h"
#include "client.h"

#include "gl_model.h"
#include "world.h"

#include "gl_texmgr.h"	// QVR: first, with keys.h: they define the enums image.h and input.h name (a forward-declared enum is a Microsoft extension to C, a warning in clang-cl)
#include "keys.h"	// QVR
#include "image.h"	//johnfitz
#include "gl_texmgr.h"	//johnfitz
#include "input.h"
#include "keys.h"
#include "menu.h"
#include "cdaudio.h"
#include "glquake.h"

#include "host.h"
#include "filelist.h"
#include "download.h"

#include "vr/vr_alloccount.h"

#endif /* RC_INVOKED */
// QVR END

#endif	/* QUAKEDEFS_H */

