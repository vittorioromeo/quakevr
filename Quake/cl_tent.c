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
// cl_tent.c -- client side temporary entities

// QVR BEGIN: includes (the includes rounds); the seats' temp entities (client.h), the sounds shared
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_content.h"
#include "vr/vr_api_render.h"

// QVR: num_temp_entities, cl_temp_entities, cl_beams: the current seat's (client.h, splitscreen phase 5)

// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_wizhit;
// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_knighthit;
// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_tink1;
// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_ric1;
// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_ric2;
// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_ric3;
// seat-shared: the sounds' buffers
sfx_t			*cl_sfx_r_exp3;
// QVR END

/*
=================
CL_ParseTEnt
=================
*/
void CL_InitTEnts (void)
{
	cl_sfx_wizhit = S_PrecacheSound ("wizard/hit.wav");
	cl_sfx_knighthit = S_PrecacheSound ("hknight/hit.wav");
	cl_sfx_tink1 = S_PrecacheSound ("weapons/tink1.wav");
	cl_sfx_ric1 = S_PrecacheSound ("weapons/ric1.wav");
	cl_sfx_ric2 = S_PrecacheSound ("weapons/ric2.wav");
	cl_sfx_ric3 = S_PrecacheSound ("weapons/ric3.wav");
	cl_sfx_r_exp3 = S_PrecacheSound ("weapons/r_exp3.wav");
}

/*
=================
CL_ParseBeam
=================
*/
static void CL_ParseBeam (qmodel_t *m, qboolean lightning) // QVR: distinguish fire from grapple ropes
{
	int		ent;
	vec3_t	start, end;
	beam_t	*b;
	int		i;

	ent = MSG_ReadShort ();
	int arc = 0; // QVR: effect carried by a lightning beam, separate from a rope's slack
	ent = VR_ParseBeamEntity (ent, lightning ? &arc : NULL); // QVR

	start[0] = MSG_ReadCoord (cl.protocolflags);
	start[1] = MSG_ReadCoord (cl.protocolflags);
	start[2] = MSG_ReadCoord (cl.protocolflags);

	end[0] = MSG_ReadCoord (cl.protocolflags);
	end[1] = MSG_ReadCoord (cl.protocolflags);
	end[2] = MSG_ReadCoord (cl.protocolflags);
	// QVR BEGIN: ozone and one shared foliage interaction per received beam
	VR_ImpactBeam (m, ent, start, end); // QVR: the thunderbolt's ozone haze where it plays
	if (!CL_SeatFxRepeat ())
	{
		if (lightning)
		{
			VR_LightningBurn (start, end);
			if (arc)
				VR_BeamSparks (arc, start, end);
		}
		else
			VR_AmbWebsShot (start, end);
	}
	// QVR END

// override any beam with the same entity
	for (i=0, b=cl_beams ; i< MAX_BEAMS ; i++, b++)
		if (b->entity == ent)
		{
			b->entity = ent;
			b->model = m;
			b->starttime = cl.time - 0.001;
			b->endtime = cl.time + VR_BeamLife (ent); // QVR: (0.2; the Crystal Lance's bolt lingers)
			VectorCopy (start, b->start);
			VectorCopy (end, b->end);
			return;
		}

// find a free beam
	for (i=0, b=cl_beams ; i< MAX_BEAMS ; i++, b++)
	{
		if (!b->model || b->starttime > cl.time || b->endtime < cl.time)
		{
			b->entity = ent;
			b->model = m;
			b->starttime = cl.time - 0.001;
			b->endtime = cl.time + VR_BeamLife (ent); // QVR: (0.2; the Crystal Lance's bolt lingers)
			VectorCopy (start, b->start);
			VectorCopy (end, b->end);
			return;
		}
	}

	//johnfitz -- less spammy overflow message
	if (!dev_overflows.beams || dev_overflows.beams + CONSOLE_RESPAM_TIME < realtime )
	{
		Con_Printf ("Beam list overflow!\n");
		dev_overflows.beams = realtime;
	}
	//johnfitz
}

// QVR BEGIN: splitscreen: a temporary entity's shared marks fed once (seats in tiles: the first seat this frame to read it; its
// particles: CL_SeatFxEnd's): the decal, the impact's (by the surface's material) and the heat haze. One seat: always.
static void CL_SeatDecalTE (int type, vec3_t pos)
{
	if (CL_SeatEffectFirst (SEATFX_VR, 0x7100 + type, pos))
		VR_DecalTempEntity (type, pos);
}

static void CL_SeatImpactTE (int type, vec3_t pos)
{
	if (CL_SeatEffectFirst (SEATFX_VR, 0x7200 + type, pos))
		VR_ImpactTempEntity (type, pos);
}

static void CL_SeatHazeTE (vec3_t pos, float strength)
{
	if (CL_SeatEffectFirst (SEATFX_VR, 0x7300 + (int) (strength * 100.f), pos))
		VR_HazeExplosion (pos, strength);
}
// A rocket's or a grenade's explosion (TE_EXPLOSION, TE_EXPLOSION2) at `pos`, its light `dl` already made: the light
// tuned, its heat haze, the grass's blast ring and burn, the cobwebs and the hanging moss near it burnt.
static void CL_ExplosionQVR (vec3_t pos, dlight_t *dl)
{
	VR_TuneDlight (QVR_DLIGHT_EXPLOSION, 0, dl);
	CL_SeatHazeTE (pos, 1.f); // heat haze (vr/vr_haze.cpp)
	if (CL_SeatEffectFirst (SEATFX_VR, 0x7401, pos))
		VR_RubbleBlast (pos);
	VR_GrassImpulse (pos, 180.f, 1.8f); // grass blast shockwave (vr/vr_grass.cpp)
	VR_GrassBurn (pos, 1.f); // the grass under it burnt (vr/vr_grassburn.cpp)
	VR_AmbWebsHit (pos, 120.f, true); // the cobwebs near it burnt (vr/vr_amb_webs.cpp)
	VR_MossBurn (pos, 1.f); // the hanging moss near it burnt (vr/vr_amb_moss.cpp)
	VR_TreeBoughsBurn (pos, 1.f); // the trees' boughs near it set alight (vr/vr_treeboughs.cpp)
}
// QVR END

/*
=================
CL_ParseTEnt
=================
*/
void CL_ParseTEnt (void)
{
	int		type;
	vec3_t	pos;
	dlight_t	*dl;
	int		rnd;
	int		colorStart, colorLength;

	type = MSG_ReadByte ();
	switch (type)
	{
	case TE_WIZSPIKE:			// spike hitting wall
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_MONSTERSPIKE, pos); // QVR: a mark
		R_RunParticleEffect (pos, vec3_origin, 20, 30);
		VR_ProjectileImpactLight (0, pos); // QVR: a green flash
		S_StartSound (-1, 0, cl_sfx_wizhit, pos, 1, 1);
		break;

	case TE_KNIGHTSPIKE:			// spike hitting wall
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_MONSTERSPIKE, pos); // QVR: a mark
		R_RunParticleEffect (pos, vec3_origin, 226, 20);
		VR_ProjectileImpactLight (1, pos); // QVR: a fiery flash
		S_StartSound (-1, 0, cl_sfx_knighthit, pos, 1, 1);
		break;

	case TE_SPIKE:			// spike hitting wall
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_SPIKE, pos); // QVR: a mark
		R_RunParticleEffect (pos, vec3_origin, 0, 10);
		CL_SeatImpactTE (QVR_DECAL_TE_SPIKE, pos); // QVR: by the surface's material
		VR_GrassImpulse (pos, 48.f, 0.65f); // QVR: grass blast ripple (vr/vr_grass.cpp)
		VR_AmbWebsHit (pos, 4.f, false); // QVR: a cobweb it hit torn (vr/vr_amb_webs.cpp)
		if ( rand() % 5 )
			S_StartSound (-1, 0, cl_sfx_tink1, pos, 1, 1);
		else
		{
			rnd = rand() & 3;
			if (rnd == 1)
				S_StartSound (-1, 0, cl_sfx_ric1, pos, 1, 1);
			else if (rnd == 2)
				S_StartSound (-1, 0, cl_sfx_ric2, pos, 1, 1);
			else
				S_StartSound (-1, 0, cl_sfx_ric3, pos, 1, 1);
		}
		break;
	case TE_SUPERSPIKE:			// super spike hitting wall
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_SUPERSPIKE, pos); // QVR: a mark
		R_RunParticleEffect (pos, vec3_origin, 0, 20);
		CL_SeatImpactTE (QVR_DECAL_TE_SUPERSPIKE, pos); // QVR: by the surface's material
		VR_GrassImpulse (pos, 52.f, 0.7f); // QVR: grass blast ripple (vr/vr_grass.cpp)
		VR_AmbWebsHit (pos, 4.f, false); // QVR: a cobweb it hit torn (vr/vr_amb_webs.cpp)

		if ( rand() % 5 )
			S_StartSound (-1, 0, cl_sfx_tink1, pos, 1, 1);
		else
		{
			rnd = rand() & 3;
			if (rnd == 1)
				S_StartSound (-1, 0, cl_sfx_ric1, pos, 1, 1);
			else if (rnd == 2)
				S_StartSound (-1, 0, cl_sfx_ric2, pos, 1, 1);
			else
				S_StartSound (-1, 0, cl_sfx_ric3, pos, 1, 1);
		}
		break;

	case TE_GUNSHOT:			// bullet hitting wall
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_GUNSHOT, pos); // QVR: a mark
		R_RunParticleEffect (pos, vec3_origin, 0, 20);
		CL_SeatImpactTE (QVR_DECAL_TE_GUNSHOT, pos); // QVR: by the surface's material
		VR_GrassShotImpact (pos);
		VR_AmbWebsHit (pos, 4.f, false); // QVR: a cobweb it hit torn (vr/vr_amb_webs.cpp)
		break;

	case TE_EXPLOSION:			// rocket explosion
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_EXPLOSION, pos); // QVR: a mark
		R_ParticleExplosion (pos);
		dl = CL_AllocDlight (0);
		VectorCopy (pos, dl->origin);
		dl->radius = 350;
		dl->die = cl.time + 0.5;
		dl->decay = 300;
		CL_ExplosionQVR (pos, dl); // QVR: its light tuned, haze, the grass's blast ring and burn, webs, moss
		S_StartSound (-1, 0, cl_sfx_r_exp3, pos, 1, 1);
		break;

	case TE_TAREXPLOSION:			// tarbaby explosion
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		R_BlobExplosion (pos);
		CL_SeatHazeTE (pos, 0.8f); // QVR: heat haze (vr/vr_haze.cpp)
		VR_GrassImpulse (pos, 150.f, 1.5f); // QVR: grass blast shockwave (vr/vr_grass.cpp)

		S_StartSound (-1, 0, cl_sfx_r_exp3, pos, 1, 1);
		break;

	case TE_LIGHTNING1:				// lightning bolts
		CL_ParseBeam (Mod_ForName("progs/bolt.mdl", true), true); // QVR: lightning
		break;

	case TE_LIGHTNING2:				// lightning bolts
		CL_ParseBeam (Mod_ForName("progs/bolt2.mdl", true), true); // QVR: lightning
		break;

	case TE_LIGHTNING3:				// lightning bolts
		CL_ParseBeam (Mod_ForName("progs/bolt3.mdl", true), true); // QVR: lightning
		break;

// PGM 01/21/97
	case TE_BEAM:				// grappling hook beam
		CL_ParseBeam (Mod_ForName("progs/beam.mdl", true), false); // QVR: rope
		break;
// PGM 01/21/97

	case TE_LAVASPLASH:
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		R_LavaSplash (pos);
		break;

	case TE_TELEPORT:
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		R_TeleportSplash (pos);
		break;

	case TE_EXPLOSION2:				// color mapped explosion
		pos[0] = MSG_ReadCoord (cl.protocolflags);
		pos[1] = MSG_ReadCoord (cl.protocolflags);
		pos[2] = MSG_ReadCoord (cl.protocolflags);
		CL_SeatDecalTE (QVR_DECAL_TE_EXPLOSION, pos); // QVR: a mark
		colorStart = MSG_ReadIndex (1, 256, "TE_EXPLOSION2: colour"); // QVR: into the palette
		colorLength = MSG_ReadByte ();
		if (colorLength < 1) // QVR: 0 divided by zero (R_ParticleExplosion2)
			colorLength = 1;
		R_ParticleExplosion2 (pos, colorStart, colorLength);
		dl = CL_AllocDlight (0);
		VectorCopy (pos, dl->origin);
		dl->radius = 350;
		dl->die = cl.time + 0.5;
		dl->decay = 300;
		CL_ExplosionQVR (pos, dl); // QVR: its light tuned, haze, the grass's blast ring and burn, webs, moss
		S_StartSound (-1, 0, cl_sfx_r_exp3, pos, 1, 1);
		break;

	default:
		Host_Error ("CL_ParseTEnt: bad type %i", type); // QVR (MP_PLAN B18): a bad server message ends the game, not the program
	}
}


/*
=================
CL_NewTempEntity
=================
*/
// QVR BEGIN: shared defaults for world and preview models
static entity_t *CL_InitTempEntity (entity_t *ent)
{
	memset (ent, 0, sizeof(*ent));
	ent->scale = ENTSCALE_DEFAULT;
	ent->colormap = vid.colormap;
	return ent;
}

// QVR: a separate per-seat queue, consumed only by R_SortEntities. A preview
// cannot displace a real temporary entity or be discovered by world effects.
entity_t *CL_NewPreviewEntity (void)
{
	if (cl_numpreviews == MAX_TEMP_ENTITIES)
		return NULL;
	return CL_InitTempEntity (&cl_previews[cl_numpreviews++]);
}
// QVR END

entity_t *CL_NewTempEntity (void)
{
	entity_t	*ent;

	if (cl_numvisedicts == MAX_VISEDICTS)
		return NULL;
	if (num_temp_entities == MAX_TEMP_ENTITIES)
	{
		VR_LimitHit (QVR_LIMIT_TEMPENTS); // QVR: counted and warned (was silent: the entity not drawn)
		return NULL;
	} // QVR
	ent = CL_InitTempEntity (&cl_temp_entities[num_temp_entities++]);
	cl_visedicts[cl_numvisedicts] = ent;
	cl_numvisedicts++;
	return ent; // QVR: CL_InitTempEntity sets scale and colormap
}


/*
=================
CL_UpdateTEnts
=================
*/
void CL_UpdateTEnts (void)
{
	float		beamscale; // QVR
	int			i, j; //johnfitz -- use j instead of using i twice, so we don't corrupt memory
	beam_t		*b;
	vec3_t		dist, org;
	float		d;
	entity_t	*ent;
	float		yaw, pitch;
	float		forward;
	int			rope, drawnhand, first; // QVR
	vec3_t		bstart, bend; // QVR: the beam's ends as drawn this frame (the server's kept: VR_UpdateBeam moves these)

	num_temp_entities = 0;
	cl_numpreviews = 0; // QVR: rebuild previews each frame

	srand ((int) (cl.time * 1000)); //johnfitz -- freeze beams when paused

	VR_ForgetEndedRopes (); // QVR

// update lightning
	for (i=0, b=cl_beams ; i< MAX_BEAMS ; i++, b++)
	{
		if (!b->model || b->starttime > cl.time || b->endtime < cl.time)
			continue;

	// if coming from the player, update the start position
		if (b->entity == cl.viewentity)
		{
			VectorCopy (cl_entities[cl.viewentity].origin, b->start);
		}
		// QVR BEGIN: its gun has left the hand (thrown, dropped, holstered): no beam from the empty hand
		if (VR_BeamGone (b->entity)) // QVR: its gun has left the hand (thrown, dropped, holstered): no beam from the empty hand
		{
			b->model = NULL;
			continue;
		}
		// QVR: moved as drawn from where the server put them, each frame (moved in place, a rope's start went from gun
		// to gun lying about, and its end crept after the hook)
		VectorCopy (b->start, bstart);
		VectorCopy (b->end, bend);
		rope = VR_UpdateBeam (b->entity, bstart, bend, &drawnhand); // QVR
		first = num_temp_entities;
		if (VR_DrawRope (b->entity, b->model, bstart, bend)) // QVR: a grappling hook's rope, drawn in one piece (vr/vr_rope.cpp)
			continue;
		// QVR END

	// calculate pitch and yaw
		VectorSubtract (bend, bstart, dist); // QVR: the ends as drawn

		if (dist[1] == 0 && dist[0] == 0)
		{
			yaw = 0;
			if (dist[2] > 0)
				pitch = 90;
			else
				pitch = 270;
		}
		else
		{
			yaw = (int) (atan2(dist[1], dist[0]) * 180 / M_PI);
			if (yaw < 0)
				yaw += 360;

			forward = sqrt (dist[0]*dist[0] + dist[1]*dist[1]);
			pitch = (int) (atan2(dist[2], forward) * 180 / M_PI);
			if (pitch < 0)
				pitch += 360;
		}

	// add new entities for the lightning
		VectorCopy (bstart, org); // QVR
		d = VectorNormalize(dist);
		beamscale = VR_BeamScale (b->model); // QVR: thinner beams (1 outside VR)
		while (d > 0)
		{
			ent = CL_NewTempEntity ();
			if (!ent)
				break; // QVR: keep the part of the beam that fit
			VectorCopy (org, ent->origin);
			ent->model = b->model;
			ent->angles[0] = pitch;
			ent->angles[1] = yaw;
			ent->angles[2] = rope ? 0 : rand()%360; // QVR
			ent->scale = ENTSCALE_ENCODE (beamscale); // QVR

			//johnfitz -- use j instead of using i twice, so we don't corrupt memory
			for (j=0 ; j<3 ; j++)
				org[j] += dist[j]*30*beamscale; // QVR
			d -= 30*beamscale; // QVR
		}
		// QVR BEGIN: lights and Quad arcs, and the segments the drawn muzzle carries this frame
		if (!rope)
			VR_BeamDrawn (i, b->model, bstart, bend, drawnhand, cl_temp_entities + first, num_temp_entities - first);
		if (d > 0)
			return;
		// QVR END
	}
}
