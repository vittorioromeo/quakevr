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
*/

#ifndef Q_VERSION_H
#define Q_VERSION_H

// The engine's version numbers and names (quakedef.h's, includes-1): no declarations, so the resource script can include it too.

#define VERSION          1.09
#define GLQUAKE_VERSION  1.00
#define D3DQUAKE_VERSION 0.01
#define WINQUAKE_VERSION 0.996
#define LINUX_VERSION    1.30
#define X11_VERSION      1.10

#define FITZQUAKE_VERSION    0.85 // johnfitz
#define QUAKESPASM_VERSION   0.96
#define QUAKESPASM_VER_PATCH 3 // helper to print a string like 0.94.7
#ifndef QUAKESPASM_VER_SUFFIX
    #define QUAKESPASM_VER_SUFFIX // optional version suffix string literal like "-beta1"
#endif

#define IRONWAIL_VER_MAJOR 0
#define IRONWAIL_VER_MINOR 8
#define IRONWAIL_VER_PATCH 2
#ifndef IRONWAIL_VER_SUFFIX
    #define IRONWAIL_VER_SUFFIX "" // optional version suffix string literal like "-beta1"
#endif

#define QS_STRINGIFY_(x) #x
#define QS_STRINGIFY(x)  QS_STRINGIFY_(x)

// combined version string like "0.92.1-beta1"
#define QUAKESPASM_VER_STRING \
    QS_STRINGIFY(QUAKESPASM_VERSION) "." QS_STRINGIFY(QUAKESPASM_VER_PATCH) QUAKESPASM_VER_SUFFIX
#define IRONWAIL_VER_STRING          \
    QS_STRINGIFY(IRONWAIL_VER_MAJOR) \
    "." QS_STRINGIFY(IRONWAIL_VER_MINOR) "." QS_STRINGIFY(IRONWAIL_VER_PATCH) IRONWAIL_VER_SUFFIX

// SDL version the code was compiled with
#define Q_SDL_COMPILED_VERSION_STRING \
    QS_STRINGIFY(SDL_MAJOR_VERSION) "." QS_STRINGIFY(SDL_MINOR_VERSION) "." QS_STRINGIFY(SDL_PATCHLEVEL)

// QVR: the window title and the console's corner banner name Quake VR (the version command and the
// startup log still list QuakeSpasm and Ironwail with their versions)
#define CONSOLE_TITLE_STRING "Quake VR: UNLEASHED"
#define WINDOW_TITLE_STRING  "Quake VR: UNLEASHED | by Vittorio Romeo"
#define CONFIG_NAME          "ironwail.cfg"
#define SCREENSHOT_PREFIX    "ironwail"
#define ENGINE_PAK           "ironwail.pak"
#define ENGINE_USERDIR_WIN   "Ironwail"
#define ENGINE_USERDIR_OSX   "Ironwail"
#define ENGINE_USERDIR_UNIX  ".ironwail"

// define	PARANOID			// speed sapping error checking

#define GAMENAME "id1" // directory to look in by default

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef __cplusplus
}
#endif
#endif /* Q_VERSION_H */
