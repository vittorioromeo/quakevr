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

// q_types.h -- QVR (includes-5): Quake's plain types (byte, qboolean, vec3_t, ...) without the C library
// q_stdinc.h brings; headers that need only these (client_seat.h, refdef.h) include this.

#ifndef Q_TYPES_H
#define Q_TYPES_H

typedef unsigned char byte;

/* some structures have qboolean members and the x86 asm code expect
 * those members to be 4 bytes long.  i.e.: qboolean must be 32 bits.  */
typedef int qboolean;

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef vec_t vec5_t[5];
typedef int   fixed4_t;
typedef int   fixed8_t;
typedef int   fixed16_t;

/* natvis helpers */
typedef struct
{
    float data[2];
} float2_t;
typedef struct
{
    float data[3];
} float3_t;
typedef struct
{
    float data[4];
} float4_t;

#endif /* Q_TYPES_H */
