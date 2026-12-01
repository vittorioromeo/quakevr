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

#ifndef Q_LIMITS_H
#define Q_LIMITS_H

// The engine's fixed limits and constants (quakedef.h's, includes-1).

#define MINIMUM_MEMORY          0x550000
#define MINIMUM_MEMORY_LEVELPAK (MINIMUM_MEMORY + 0x100000)

#define MAX_NUM_ARGVS 256 // QVR: was 50 (the arguments after it were dropped silently)

// up / down
#define PITCH 0

// left / right
#define YAW 1

// fall over
#define ROLL 2


#define MAX_QPATH 64 // max length of a quake game pathname

#define ON_EPSILON 0.1 // point on plane side epsilon

#define DIST_EPSILON (0.03125) // 1/32 epsilon to keep floating point happy (moved from world.c)

#define MAX_MSGLEN   64000 // max length of a reliable message //ericw -- was 32000
#define MAX_DATAGRAM 64000 // max length of unreliable message //johnfitz -- was 1024

#define DATAGRAM_MTU 1400 // johnfitz -- actual limit for unreliable messages to nonlocal clients

//
// per-level limits
//
#define MIN_EDICTS 256 // johnfitz -- lowest allowed value for max_edicts cvar
#define MAX_EDICTS \
    32000 // johnfitz -- highest allowed value for max_edicts cvar
          // ents past 8192 can't play sounds in the standard protocol
#define MAX_LIGHTSTYLES 64
#define MAX_MODELS      4096 // johnfitz -- was 256
#define MAX_SOUNDS      2048 // johnfitz -- was 256

#define SAVEGAME_COMMENT_LENGTH 39

#define MAX_STYLESTRING 64


#define MAX_SCOREBOARD     16
#define MAX_SCOREBOARDNAME 32

#define SOUND_CHANNELS 8

#define NUM_SPAWN_PARMS 16

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef __cplusplus
}
#endif
#endif /* Q_LIMITS_H */
