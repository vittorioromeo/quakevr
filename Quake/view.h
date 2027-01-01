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

#ifndef _QUAKE_VIEW_H
#define _QUAKE_VIEW_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "cvar.h"

#ifdef __cplusplus
extern "C" {
#endif

// QVR END
extern	cvar_t		vid_gamma;
extern	cvar_t		vid_contrast;

// QVR: was extern float v_blend[4]; (splitscreen: per seat, client_seat.h blend)
void V_Init (void);
void V_SetupView (void); // QVR: update view and hand poses without drawing
void V_RenderView (void);
void V_CalcBlend (void);
void V_UpdateBlend (void);
void V_ResetEffects (void);
float V_CalcRoll (vec3_t angles, vec3_t velocity);
void V_RestoreAngles (void);

#ifdef __cplusplus // QVR: C linkage for the C++ files
}
#endif
#endif	/* _QUAKE_VIEW_H */

