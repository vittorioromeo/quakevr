/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#ifndef Q_SDL_H
#define Q_SDL_H

// QVR (build speed, includes-1): all of SDL, for the files that call it (the platform, input, sound and video layers).
// quakedef.h has only the few SDL headers the engine headers need: include this where SDL's API is used, nowhere else.

#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
    #include <SDL2/SDL.h>
#else
    #include "SDL.h"
#endif

#endif /* Q_SDL_H */
