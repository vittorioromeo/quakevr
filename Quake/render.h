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

#ifndef _QUAKE_RENDER_H
#define _QUAKE_RENDER_H

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_defs.h"
#include "protocol.h"
#include "vid.h"
// QVR END

// refresh.h -- public interface to refresh functions

#define	MAXCLIPPLANES	11

#define	TOP_RANGE		16			// soldier uniform colors
#define	BOTTOM_RANGE	96

// QVR BEGIN: C linkage for the C++ files
#ifdef __cplusplus
extern "C" {
#endif
// QVR END

//=============================================================================

typedef struct lightcache_s {
	int					surfidx; // < 0: black surface; == 0: no cache; > 0: 1+index of surface
	vec3_t				pos;
	short				ds;
	short				dt;
} lightcache_t;

//johnfitz -- for lerping
#define LERP_MOVESTEP	(1<<0) //this is a MOVETYPE_STEP entity, enable movement lerp
#define LERP_RESETANIM	(1<<1) //disable anim lerping until next anim frame
#define LERP_RESETANIM2	(1<<2) //set this and previous flag to disable anim lerping for two anim frames
#define LERP_RESETMOVE	(1<<3) //disable movement lerping until next origin/angles change
#define LERP_FINISH		(1<<4) //use lerpfinish time from server update instead of assuming interval of 0.1
#define LERP_MOVEFRAME	(1<<5) // QVR: moved every server frame (U_QVR_MOVEFRAME: a stepping monster in the air): its move drawn over the time between messages
//johnfitz

typedef struct entity_s
{
	qboolean				forcelink;		// model changed

	int						update_type;

	entity_state_t			baseline;		// to fill in defaults in updates

	double					msgtime;		// time of last update
	vec3_t					msg_origins[2];	// last two updates (0 is newest)
	vec3_t					origin;
	vec3_t					msg_angles[2];	// last two updates (0 is newest)
	vec3_t					angles;
	struct qmodel_s			*model;			// NULL = no model
	int						frame;
	float					syncbase;		// for client-side animations
	byte					*colormap;
	int						effects;		// light, particles, etc
	int						skinnum;		// for Alias models
	byte                    qvr_colour_player; // QVR: one-based scoreboard index from the last update, zero for the default palette
	unsigned short          qvr_fuse; // QVR: dynamite only, decoded from its single-skin model update

	int						firstleaf;		// for sorting static entities

// FIXME: could turn these into a union

	byte					alpha;			//johnfitz -- alpha
	byte					scale;
	byte					lerpflags;		//johnfitz -- lerping
	float					lerpstart;		//johnfitz -- animation lerping
	float					lerptime;		//johnfitz -- animation lerping
	float					lerpfinish;		//johnfitz -- lerping -- server sent us a more accurate interval, use it instead of 0.1
	float					animlerpfinish;	// QVR: lerpfinish as the message that changed its pose said (R_FrameLerpFinish)
	short					previouspose;	//johnfitz -- animation lerping
	short					currentpose;	//johnfitz -- animation lerping
//	short					futurepose;		//johnfitz -- animation lerping
	short					animfrom;		// QVR: r_lerpmodels 3 (vr/vr_animsmooth.cpp): the pose this lerp set out from (previouspose, kept when a finished lerp collapses it)
	short					animpose0;		// QVR: ... the pose the lerp before it set out from (its spline's first key)
	float					animspan0;		// QVR: ... the time between that lerp's start and this one's (0: none, or held: this one starts from rest)
	float					movelerpstart;	//johnfitz -- transform lerping
	float					movelerpfinish;	// QVR: the end of the move lerp, as the message that moved it said (0: the 0.1 s Quake assumes)
	vec3_t					previousorigin;	//johnfitz -- transform lerping
	vec3_t					currentorigin;	//johnfitz -- transform lerping
	vec3_t					previousangles;	//johnfitz -- transform lerping
	vec3_t					currentangles;	//johnfitz -- transform lerping

	lightcache_t			lightcache;		// alias light trace cache

	float					traildelay;		// time left until next particle trail update
	vec3_t					trailorg;		// previous particle trail point
} entity_t;

#include "refdef.h" // QVR: was the refdef_t struct here (now refdef.h: includes split)


//
// refresh
//

#if !defined(QVR_SHARED_TU) && !defined(QVR_SERVER_TU) // QVR: entity layout is shared, renderer entry points and current eye are not
extern	refdef_t	r_refdef;
extern vec3_t	r_origin, vpn, vright, vup;


void R_Init (void);
void R_RenderView (void);		// must set r_refdef first
void R_ClearEfrags (void);
void R_CheckEfrags (void); //johnfitz
void R_AddEfrags (entity_t *ent);
void R_AddStaticModels (const byte *vis);

void R_NewMap (void);


void R_ParseParticleEffect (void);
void R_RunParticleEffect (vec3_t org, vec3_t dir, int color, int count);
void R_RocketTrail (vec3_t start, vec3_t end, int type);
void R_EntityParticles (entity_t *ent);
void R_BlobExplosion (vec3_t org);
void R_ParticleExplosion (vec3_t org);
void R_ParticleExplosion2 (vec3_t org, int colorStart, int colorLength);
void R_LavaSplash (vec3_t org);
void R_TeleportSplash (vec3_t org);

void R_PushDlights (void);
#endif // QVR: renderer

#ifdef __cplusplus // QVR: C linkage for the C++ files
}
#endif
#endif	/* _QUAKE_RENDER_H */
