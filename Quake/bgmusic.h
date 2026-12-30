/*
 * Background music handling for Quakespasm (adapted from uHexen2)
 * Handles streaming music as raw sound samples and runs the midi driver
 *
 * Copyright (C) 1999-2005 Id Software, Inc.
 * Copyright (C) 2010-2012 O.Sezer <sezero@users.sourceforge.net>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 *
 */

#ifndef _BGMUSIC_H_
#define _BGMUSIC_H_

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_defs.h"
#include "cvar.h"

// QVR END
extern qboolean	bgmloop;
extern cvar_t	bgm_extmusic;

qboolean BGM_Init (void);
void BGM_Shutdown (void);

void BGM_Play (const char *filename);
void BGM_Stop (void);
void BGM_Update (void);
void BGM_Pause (void);
void BGM_Resume (void);

// QVR BEGIN: pause-reason bitmask and click-free music target gain for S_PaintChannels
#define BGM_PAUSE_USER       (1u << 0)
#define BGM_PAUSE_DISCONNECT (1u << 1)
#define BGM_PAUSE_VIDEO      (1u << 2)
#define BGM_PAUSE_XR         (1u << 3)
#define BGM_PAUSE_GAME       (1u << 4)
void BGM_PauseFor (unsigned int reason);
void BGM_ResumeFor (unsigned int reason);
float BGM_DesiredGain (void);
// QVR END

void BGM_PlayCDtrack (byte track, qboolean looping);

#endif	/* _BGMUSIC_H_ */

