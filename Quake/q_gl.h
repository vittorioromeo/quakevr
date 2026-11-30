/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#ifndef Q_GL_H
#define Q_GL_H

// QVR (build speed, includes-2): OpenGL's types and declarations (SDL_opengl.h), for the GL headers and files only
// (was in quakedef.h for every file).

// QVR (build speed): APIENTRY as windows.h defines it (minwindef.h, the same tokens, so a later <windows.h> agrees),
// so that SDL_opengl.h, which includes windows.h only to get it, does not put windows.h into every file (a tenth of
// a second to 0.4 s each). A file that uses the Windows API includes "q_windows.h" itself.
#if defined(_WIN32) && !defined(APIENTRY)
#define WINAPI      __stdcall
#define APIENTRY    WINAPI
#endif
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL_opengl.h>
#else
#include "SDL_opengl.h"
#endif
#ifndef APIENTRY
#define	APIENTRY
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif
#endif /* Q_GL_H */
