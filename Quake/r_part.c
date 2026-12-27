/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "render.h"
#include "client.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "r_passes.h"
#include "qvk_programs.h"
#include "vr/vr_api_client.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END

#define MAX_PARTICLES			16384	// default max # of particles at one
										//  time
#define ABSOLUTE_MIN_PARTICLES	512		// no fewer than this no matter what's
										//  on the command line

static int	ramp1[8] = {0x6f, 0x6d, 0x6b, 0x69, 0x67, 0x65, 0x63, 0x61};
static int	ramp2[8] = {0x6f, 0x6e, 0x6d, 0x6c, 0x6b, 0x6a, 0x68, 0x66};
static int	ramp3[8] = {0x6d, 0x6b, 6, 5, 4, 3};

particle_t	*particles;
int			r_numparticles, r_numactiveparticles;

static float uvscale;
static float texturescalefactor; //johnfitz -- compensate for apparent size of different particle textures

cvar_t	r_particles = {"r_particles","2", CVAR_ARCHIVE}; //johnfitz

typedef struct particlevert_t {
	vec3_t		pos;
	byte		color[4]; // QVR: QVK_V_POINTS
} particlevert_t;

// QVR BEGIN: the classic particle pool is shared. Each view still supplies its own projection and shading.
static struct {
	uint64_t frame;
	qvk_range vertices[2]; // normal, wireframe
} particleUpload; // seat-shared: invalidated when a seat rolls back its extra effects
// QVR END

extern cvar_t r_showtris; // QVR: depth range of the wireframe draw

/*
===============
R_SetParticleTexture_f -- johnfitz
===============
*/
static void R_SetParticleTexture_f (cvar_t *var)
{
	switch ((int)(r_particles.value))
	{
	case 1:
		uvscale = 1;
		texturescalefactor = 1.27;
		break;
	case 2:
		uvscale = 0.25;
		texturescalefactor = 1.0;
		break;
	}
}

// QVR BEGIN: splitscreen: the particles in use, and those spawned since there were n taken back (CL_SeatFxEnd)
int R_ParticleCount (void)
{
	return r_numactiveparticles;
}

void R_ParticleTruncate (int n)
{
	if (n >= 0 && n < r_numactiveparticles)
	{
		r_numactiveparticles = n;
		particleUpload.frame = 0;
	}
}
// QVR END

/*
===============
R_AllocParticle
===============
*/
particle_t *R_AllocParticle (void)
{
	if (!CL_SeatDrawn ()) // QVR: splitscreen: a seat not drawn spawns nothing (the drawn seats feed the one pool once: CL_SeatEffectFirst)
		return NULL;
	if (r_numactiveparticles < r_numparticles)
	{
		particle_t *p = &particles[r_numactiveparticles++];
		p->spawn = cl.time - 0.001;
		return p;
	}
	return NULL;
}

/*
===============
R_InitParticles
===============
*/
void R_InitParticles (void)
{
	int		i;

	i = COM_CheckParm ("-particles");

	if (i && i < com_argc - 1)
	{
		r_numparticles = atoi(com_argv[i + 1]);
		if (r_numparticles < ABSOLUTE_MIN_PARTICLES)
			r_numparticles = ABSOLUTE_MIN_PARTICLES;
	}
	else
	{
		r_numparticles = MAX_PARTICLES;
	}

	particles = (particle_t *)
			Hunk_AllocName (r_numparticles * sizeof(particle_t), "particles");
	R_ClearParticles (); // QVR: reset the shared upload too

	Cvar_RegisterVariable (&r_particles); //johnfitz
	Cvar_SetCallback (&r_particles, R_SetParticleTexture_f);
	R_SetParticleTexture_f (&r_particles); // set default
}

/*
===============
R_EntityParticles
===============
*/
static vec3_t	avelocities[NUMVERTEXNORMALS];
static float	beamlength = 16;

void R_EntityParticles (entity_t *ent)
{
	int		i;
	particle_t	*p;
	float		angle;
	float		sp, sy, cp, cy;
//	float		sr, cr;
//	int		count;
	vec3_t		forward;
	float		dist;

	if (!CL_SeatEffectFirst (SEATFX_BRIGHTFIELD, (int)(ent - cl_entities), NULL)) // QVR: splitscreen: once per entity
		return;
	dist = 64;
//	count = 50;

	if (!avelocities[0][0])
	{
		for (i = 0; i < NUMVERTEXNORMALS; i++)
		{
			avelocities[i][0] = (rand() & 255) * 0.01;
			avelocities[i][1] = (rand() & 255) * 0.01;
			avelocities[i][2] = (rand() & 255) * 0.01;
		}
	}

	for (i = 0; i < NUMVERTEXNORMALS; i++)
	{
		angle = cl.time * avelocities[i][0];
		sy = sin(angle);
		cy = cos(angle);
		angle = cl.time * avelocities[i][1];
		sp = sin(angle);
		cp = cos(angle);
		angle = cl.time * avelocities[i][2];
	//	sr = sin(angle);
	//	cr = cos(angle);

		forward[0] = cp*cy;
		forward[1] = cp*sy;
		forward[2] = -sp;

		if (!(p = R_AllocParticle ()))
			return;

		p->die = cl.time + 0.01;
		p->color = 0x6f;
		p->type = pt_explode;

		p->org[0] = ent->origin[0] + r_avertexnormals[i][0]*dist + forward[0]*beamlength;
		p->org[1] = ent->origin[1] + r_avertexnormals[i][1]*dist + forward[1]*beamlength;
		p->org[2] = ent->origin[2] + r_avertexnormals[i][2]*dist + forward[2]*beamlength;
	}
}

/*
===============
R_ClearParticles
===============
*/
void R_ClearParticles (void)
{
	particleUpload.frame = 0; // QVR: a new pool may have the same size
	r_numactiveparticles = 0;
}

/*
===============
R_ParseParticleEffect

Parse an effect out of the server message
===============
*/
void R_ParseParticleEffect (void)
{
	vec3_t		org, dir;
	int			i, count, msgcount, color;

	for (i=0 ; i<3 ; i++)
		org[i] = MSG_ReadCoord (cl.protocolflags);
	for (i=0 ; i<3 ; i++)
		dir[i] = MSG_ReadChar () * (1.0/16);
	msgcount = MSG_ReadByte ();
	color = MSG_ReadIndex (1, 256, "svc_particle: colour"); // QVR: into the palette

	if (msgcount == 255)
		count = 1024;
	else
		count = msgcount;

	R_RunParticleEffect (org, dir, color, count);
}

/*
===============
R_ParticleExplosion
===============
*/
void R_ParticleExplosion (vec3_t org)
{
	int			i, j;
	particle_t	*p;

	// QVR BEGIN: splitscreen: the shared pool fed once per event; Quake VR's particles
	if (!CL_SeatEffectFirst (SEATFX_EXPLOSION, 0, org)) // QVR: splitscreen: the shared pool fed once per event
		return;
	if (VR_ParticleExplosion (org)) // QVR: Quake VR's particles
		return;
	// QVR END

	for (i=0 ; i<1024 ; i++)
	{
		if (!(p = R_AllocParticle ()))
			return;

		p->die = cl.time + 5;
		p->color = ramp1[0];
		p->ramp = rand()&3;
		if (i & 1)
		{
			p->type = pt_explode;
			for (j=0 ; j<3 ; j++)
			{
				p->org[j] = org[j] + ((rand()%32)-16);
				p->vel[j] = (rand()%512)-256;
			}
		}
		else
		{
			p->type = pt_explode2;
			for (j=0 ; j<3 ; j++)
			{
				p->org[j] = org[j] + ((rand()%32)-16);
				p->vel[j] = (rand()%512)-256;
			}
		}
	}
}

/*
===============
R_ParticleExplosion2
===============
*/
void R_ParticleExplosion2 (vec3_t org, int colorStart, int colorLength)
{
	int			i, j;
	particle_t	*p;
	int			colorMod = 0;

	// QVR BEGIN: splitscreen: the shared pool fed once per event; Quake VR's particles
	if (!CL_SeatEffectFirst (SEATFX_EXPLOSION2, colorStart, org)) // QVR: splitscreen: the shared pool fed once per event
		return;
	if (VR_ParticleExplosion2 (org, colorStart, colorLength)) // QVR: Quake VR's particles
		return;
	// QVR END

	for (i=0; i<512; i++)
	{
		if (!(p = R_AllocParticle ()))
			return;

		p->die = cl.time + 0.3;
		p->color = (colorStart + (colorMod % colorLength)) & 255; // QVR: within the palette (255 + 254 was sent and read past it)
		colorMod++;

		p->type = pt_blob;
		for (j=0 ; j<3 ; j++)
		{
			p->org[j] = org[j] + ((rand()%32)-16);
			p->vel[j] = (rand()%512)-256;
		}
	}
}

/*
===============
R_BlobExplosion
===============
*/
void R_BlobExplosion (vec3_t org)
{
	int			i, j;
	particle_t	*p;

	// QVR BEGIN: splitscreen: the shared pool fed once per event; Quake VR's particles
	if (!CL_SeatEffectFirst (SEATFX_BLOB, 0, org)) // QVR: splitscreen: the shared pool fed once per event
		return;
	if (VR_BlobExplosion (org)) // QVR: Quake VR's particles
		return;
	// QVR END

	for (i=0 ; i<1024 ; i++)
	{
		if (!(p = R_AllocParticle ()))
			return;

		p->die = cl.time + 1 + (rand()&8)*0.05;

		if (i & 1)
		{
			p->type = pt_blob;
			p->color = 66 + rand()%6;
			for (j=0 ; j<3 ; j++)
			{
				p->org[j] = org[j] + ((rand()%32)-16);
				p->vel[j] = (rand()%512)-256;
			}
		}
		else
		{
			p->type = pt_blob2;
			p->color = 150 + rand()%6;
			for (j=0 ; j<3 ; j++)
			{
				p->org[j] = org[j] + ((rand()%32)-16);
				p->vel[j] = (rand()%512)-256;
			}
		}
	}
}

/*
===============
R_RunParticleEffect
===============
*/
void R_RunParticleEffect (vec3_t org, vec3_t dir, int color, int count)
{
	int			i, j;
	particle_t	*p;

	// QVR BEGIN: splitscreen: the shared pool fed once per event; Quake VR's particles
	if (!CL_SeatEffectFirst (SEATFX_EFFECT, color * 1024 + count, org)) // QVR: splitscreen: the shared pool fed once per event
		return;
	if (VR_RunParticleEffect (org, dir, color, count)) // QVR: Quake VR's particles
		return;
	// QVR END

	for (i=0 ; i<count ; i++)
	{
		if (!(p = R_AllocParticle ()))
			return;

		if (count == 1024)
		{	// rocket explosion
			p->die = cl.time + 5;
			p->color = ramp1[0];
			p->ramp = rand()&3;
			if (i & 1)
			{
				p->type = pt_explode;
				for (j=0 ; j<3 ; j++)
				{
					p->org[j] = org[j] + ((rand()%32)-16);
					p->vel[j] = (rand()%512)-256;
				}
			}
			else
			{
				p->type = pt_explode2;
				for (j=0 ; j<3 ; j++)
				{
					p->org[j] = org[j] + ((rand()%32)-16);
					p->vel[j] = (rand()%512)-256;
				}
			}
		}
		else
		{
			p->die = cl.time + 0.1*(rand()%5);
			p->color = (color&~7) + (rand()&7);
			p->type = pt_slowgrav;
			for (j=0 ; j<3 ; j++)
			{
				p->org[j] = org[j] + ((rand()&15)-8);
				p->vel[j] = dir[j]*15;// + (rand()%300)-150;
			}
		}
	}
}

/*
===============
R_LavaSplash
===============
*/
void R_LavaSplash (vec3_t org)
{
	int			i, j, k;
	particle_t	*p;
	float		vel;
	vec3_t		dir;

	// QVR BEGIN: splitscreen: the shared pool fed once per event; Quake VR's particles
	if (!CL_SeatEffectFirst (SEATFX_LAVA, 0, org)) // QVR: splitscreen: the shared pool fed once per event
		return;
	if (VR_LavaSplash (org)) // QVR: Quake VR's particles
		return;
	// QVR END

	for (i=-16 ; i<16 ; i++)
		for (j=-16 ; j<16 ; j++)
			for (k=0 ; k<1 ; k++)
			{
				if (!(p = R_AllocParticle ()))
					return;

				p->die = cl.time + 2 + (rand()&31) * 0.02;
				p->color = 224 + (rand()&7);
				p->type = pt_slowgrav;

				dir[0] = j*8 + (rand()&7);
				dir[1] = i*8 + (rand()&7);
				dir[2] = 256;

				p->org[0] = org[0] + dir[0];
				p->org[1] = org[1] + dir[1];
				p->org[2] = org[2] + (rand()&63);

				VectorNormalize (dir);
				vel = 50 + (rand()&63);
				VectorScale (dir, vel, p->vel);
			}
}

/*
===============
R_TeleportSplash
===============
*/
void R_TeleportSplash (vec3_t org)
{
	int			i, j, k;
	particle_t	*p;
	float		vel;
	vec3_t		dir;

	// QVR BEGIN: splitscreen: the shared pool fed once per event; Quake VR's particles
	if (!CL_SeatEffectFirst (SEATFX_TELEPORT, 0, org)) // QVR: splitscreen: the shared pool fed once per event
		return;
	if (VR_TeleportSplash (org)) // QVR: Quake VR's particles
		return;
	// QVR END

	for (i=-16 ; i<16 ; i+=4)
	{
		for (j=-16 ; j<16 ; j+=4)
		{
			for (k=-24 ; k<32 ; k+=4)
			{
				if (!(p = R_AllocParticle ()))
					return;

				p->die = cl.time + 0.2 + (rand()&7) * 0.02;
				p->color = 7 + (rand()&7);
				p->type = pt_slowgrav;

				dir[0] = j*8;
				dir[1] = i*8;
				dir[2] = k*8;

				p->org[0] = org[0] + i + (rand()&3);
				p->org[1] = org[1] + j + (rand()&3);
				p->org[2] = org[2] + k + (rand()&3);

				VectorNormalize (dir);
				vel = 50 + (rand()&63);
				VectorScale (dir, vel, p->vel);
			}
		}
	}
}

/*
===============
R_RocketTrail

FIXME -- rename function and use #defined types instead of numbers
===============
*/
void R_RocketTrail (vec3_t start, vec3_t end, int type)
{
	vec3_t		vec;
	float		len;
	int			j;
	particle_t	*p;
	int			dec;
	static int	tracercount;

	VectorSubtract (end, start, vec);
	len = VectorNormalize (vec);
	if (type < 128)
		dec = 3;
	else
	{
		dec = 1;
		type -= 128;
	}

	while (len > 0)
	{
		len -= dec;

		if (!(p = R_AllocParticle ()))
			return;

		VectorCopy (vec3_origin, p->vel);
		p->die = cl.time + 2;

		switch (type)
		{
			case 0:	// rocket trail
				p->ramp = (rand()&3);
				p->color = ramp3[(int)p->ramp];
				p->type = pt_fire;
				for (j=0 ; j<3 ; j++)
					p->org[j] = start[j] + ((rand()%6)-3);
				break;

			case 1:	// smoke smoke
				p->ramp = (rand()&3) + 2;
				p->color = ramp3[(int)p->ramp];
				p->type = pt_fire;
				for (j=0 ; j<3 ; j++)
					p->org[j] = start[j] + ((rand()%6)-3);
				break;

			case 2:	// blood
				p->type = pt_grav;
				p->color = 67 + (rand()&3);
				for (j=0 ; j<3 ; j++)
					p->org[j] = start[j] + ((rand()%6)-3);
				break;

			case 3:
			case 5:	// tracer
				p->die = cl.time + 0.5;
				p->type = pt_static;
				if (type == 3)
					p->color = 52 + ((tracercount&4)<<1);
				else
					p->color = 230 + ((tracercount&4)<<1);

				tracercount++;

				VectorCopy (start, p->org);
				if (tracercount & 1)
				{
					p->vel[0] = 30*vec[1];
					p->vel[1] = 30*-vec[0];
				}
				else
				{
					p->vel[0] = 30*-vec[1];
					p->vel[1] = 30*vec[0];
				}
				break;

			case 4:	// slight blood
				p->type = pt_grav;
				p->color = 67 + (rand()&3);
				for (j=0 ; j<3 ; j++)
					p->org[j] = start[j] + ((rand()%6)-3);
				len -= 3;
				break;

			case 6:	// voor trail
				p->color = 9*16 + 8 + (rand()&3);
				p->type = pt_static;
				p->die = cl.time + 0.3;
				for (j=0 ; j<3 ; j++)
					p->org[j] = start[j] + ((rand()&15)-8);
				break;
		}

		VectorAdd (start, vec, start);
	}
}

/*
===============
CL_RunParticles -- johnfitz -- all the particle behavior, separated from R_DrawParticles
===============
*/
void CL_RunParticles (void)
{
	particle_t		*p;
	int				i, cur, active;
	float			time1, time2, time3, dvel, frametime, grav;
	extern	cvar_t	sv_gravity;

	frametime = cl.time - cl.oldtime;
	time3 = frametime * 15;
	time2 = frametime * 10;
	time1 = frametime * 5;
	grav = frametime * sv_gravity.value * 0.05;
	dvel = 4*frametime;

	for (cur = active = 0, p = particles; cur < r_numactiveparticles; cur++, p++)
	{
		if (p->die < cl.time || p->spawn > cl.time)
			continue;

		p->org[0] += p->vel[0]*frametime;
		p->org[1] += p->vel[1]*frametime;
		p->org[2] += p->vel[2]*frametime;

		switch (p->type)
		{
		case pt_static:
			break;
		case pt_fire:
			p->ramp += time1;
			if (p->ramp >= 6)
				p->die = -1;
			else
				p->color = ramp3[(int)p->ramp];
			p->vel[2] += grav;
			break;

		case pt_explode:
			p->ramp += time2;
			if (p->ramp >=8)
				p->die = -1;
			else
				p->color = ramp1[(int)p->ramp];
			for (i=0 ; i<3 ; i++)
				p->vel[i] += p->vel[i]*dvel;
			p->vel[2] -= grav;
			break;

		case pt_explode2:
			p->ramp += time3;
			if (p->ramp >=8)
				p->die = -1;
			else
				p->color = ramp2[(int)p->ramp];
			for (i=0 ; i<3 ; i++)
				p->vel[i] -= p->vel[i]*frametime;
			p->vel[2] -= grav;
			break;

		case pt_blob:
			for (i=0 ; i<3 ; i++)
				p->vel[i] += p->vel[i]*dvel;
			p->vel[2] -= grav;
			break;

		case pt_blob2:
			for (i=0 ; i<2 ; i++)
				p->vel[i] -= p->vel[i]*dvel;
			p->vel[2] -= grav;
			break;

		case pt_grav:
		case pt_slowgrav:
			p->vel[2] -= grav;
			break;
		}

		if (cur != active)
			particles[active] = *p;
		active++;
	}

	r_numactiveparticles = active;
	particleUpload.frame = 0; // QVR: the next view needs the new positions and colours
}

// QVR BEGIN: instance quads from the frame upload buffer in the opaque or translucent pass
// The positions and colours are the only instance attributes. Fill mapped frame memory directly.
bool R_Particles_Gather (r_view_t *v)
{
	if (!r_particles.value || !r_numactiveparticles)
		return false;
	if ((int) r_particles.value != 2)
	{
		v->oit |= !v->direct && R_GetEffectiveAlphaMode () == ALPHAMODE_OIT;
		return false; // R_ParticlesTranslucent_Draw
	}
	return true;
}

// One range per look per frame for the normal pool. With a larger -particles limit
// draw further batches as before, keeping individual allocations bounded.
static qvk_range R_ParticleVertices (int first, int count, bool showtris)
{
	const uint32_t size = sizeof (particlevert_t) * count;
	const uint64_t frame = qvk_frame_number ();
	if (particleUpload.frame != frame)
	{
		particleUpload.frame = frame;
		particleUpload.vertices[0].size = particleUpload.vertices[1].size = 0;
	}
	if (!first && particleUpload.vertices[showtris].size == size)
		return particleUpload.vertices[showtris];

	const qvk_range vertices = qvk_upload (NULL, size);
	particlevert_t *out = qvk_ptr (vertices);
	for (int i = 0; i < count; ++i)
	{
		const particle_t *p = &particles[first + i];
		const uint32_t color = showtris ? UINT32_MAX : d_8to24table[(int) p->color];
		VectorCopy (p->org, out[i].pos);
		memcpy (out[i].color, &color, sizeof (color));
	}
	if (!first)
		particleUpload.vertices[showtris] = vertices;
	return vertices;
}

static void R_DrawParticles_Real (qvk_cmd *c, const r_view_t *v, bool alpha, bool oit, bool showtris)
{
	const float scale = texturescalefactor * 0.375f;
	qvk_block_particles block = {.Params = {scale * r_matproj[4], -scale * r_matproj[9], uvscale},
								 .RetroParticles = showtris ? 0.f : VR_RetroParticles ()};
	if (v && v->eyes == 2 && r_numactiveparticles)
	{
		// The two lenses can magnify a billboard differently even with the same near and far planes.
		float proj[16], view[16];
		R_EyeMatrices (v, 1, proj, view);
		block.RightScale[0] = scale * proj[4];
		block.RightScale[1] = -scale * proj[9];
	}
	const qvk_state state = {.program = QVK_PARTICLES_AT (oit, !showtris && softemu == SOFTEMU_COARSE), .vertex = QVK_V_POINTS,
							 .blend = oit ? QVK_BLEND_OIT : alpha ? QVK_BLEND_ALPHA : QVK_BLEND_NONE, .cull = QVK_CULL_NONE,
							 .z = alpha ? QVK_Z_TEST : QVK_Z_WRITE, .stencil = oit ? QVK_ST_MARK_OIT : QVK_ST_OFF,
							 .topology = QVK_TRIANGLE_STRIP, .flags = showtris ? QVK_WIRE : 0, .offset = showtris ? -3 : 0};
	qvk_draw_desc draw = {.state = &state, .block = &block, .blocksize = sizeof (block), .count = 4,
						  .zrange = showtris && r_showtris.value == 1.f ? QVK_RANGE_NEAR : QVK_RANGE_FULL};
	for (int first = 0; first < r_numactiveparticles; first += MAX_PARTICLES)
	{
		const int count = q_min (r_numactiveparticles - first, MAX_PARTICLES);
		draw.instances = count;
		draw.vertices[1] = R_ParticleVertices (first, count, showtris);
		qvk_draw (c, &draw);
	}
}

void R_Particles_Draw (qvk_cmd *c, const r_view_t *v)
{
	R_DrawParticles_Real (c, v, false, false, false);
}

void R_ParticlesTranslucent_Draw (qvk_cmd *c, const r_view_t *v)
{
	if (r_particles.value && (int) r_particles.value != 2 && r_numactiveparticles)
		R_DrawParticles_Real (c, v, true, v->accum.id != 0, false);
}

void R_DrawParticles_ShowTris (void)
{
	if (r_particles.value && r_numactiveparticles)
	{
		const r_view_t *v;
		qvk_cmd *c = R_OpenPass (&v);
		R_DrawParticles_Real (c, v, false, false, true);
	}
}
// QVR END
