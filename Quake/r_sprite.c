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
//r_sprite.c -- sprite model rendering

// QVR BEGIN: includes (includes rounds: quakedef.h split)
#include "q_defs.h"
#include <string.h>
#include <math.h>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "spritegn.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "r_passes.h"
#include "qvk_programs.h"
#include "vr/vr_api_render.h"
// QVR END

typedef struct spritevert_t {
	vec3_t		pos;
	float		uv[2];
} spritevert_t;

#define MAX_BATCH_SPRITES	1024

static int numbatchquads = 0;
static spritevert_t batchverts[4 * MAX_BATCH_SPRITES];
static gltexture_t *batchtexture;
static qmodel_t *batchmodel;
static qboolean batchshowtris;

extern cvar_t r_showtris;

// QVR BEGIN: soft sprites (vr/vr_particles.cpp): left by the opaque pass, drawn after the translucent one, fading out close in
// front of the scene (premultiplied, writing depth where they are, as in the opaque pass)
static entity_t **softsprites;
static int numsoftsprites;
static qboolean softpass;
static qvk_tex softdistances;
static float batchsoftfade;
static float batchalpha = 1.f; // QVR: the entity's alpha (soft pass only; see-through: no depth written)
static entity_t *batchentity; // QVR: retro textures (vr/vr_retro.cpp)
static qboolean badspritesaid; // QVR: R_DrawSpriteModel_Real's skip, said once (developer 1)
static mspriteframe_t *batchframe; // QVR
// QVR END

/*
================
R_GetSpriteFrame
================
*/
mspriteframe_t *R_GetSpriteFrame (entity_t *currentent)
{
	msprite_t		*psprite;
	mspritegroup_t	*pspritegroup;
	mspriteframe_t	*pspriteframe;
	int				i, numframes, frame;
	float			*pintervals, fullinterval, targettime, time;

	psprite = (msprite_t *) currentent->model->cache.data;
	frame = currentent->frame;
	if (!psprite || psprite->numframes <= 0) // QVR: none to draw (R_DrawSpriteModel_Real skips it)
		return NULL;

	if ((frame >= psprite->numframes) || (frame < 0))
	{
		Con_DPrintf ("R_DrawSprite: no such frame %d for '%s'\n", frame, currentent->model->name);
		frame = 0;
	}

	if (psprite->frames[frame].type == SPR_SINGLE)
	{
		pspriteframe = psprite->frames[frame].frameptr;
	}
	else if (psprite->frames[frame].type == SPR_ANGLED)
	{
		// erysdren - angled sprites code backported from FTEQW
		vec3_t axis[3];
		AngleVectors(currentent->angles, axis[0], axis[1], axis[2]);
		{
			float f = DotProduct(vpn, axis[0]);
			float r = DotProduct(vright, axis[0]);
			int dir = (atan2(r, f)+1.125*M_PI)*(4/M_PI);
			pspritegroup = (mspritegroup_t *)psprite->frames[frame].frameptr;
			if (!pspritegroup) // QVR
				return NULL;
			pspriteframe = pspritegroup->frames[dir&7];
		}
	}
	else
	{
		pspritegroup = (mspritegroup_t *)psprite->frames[frame].frameptr;
		if (!pspritegroup || pspritegroup->numframes <= 0) // QVR
			return NULL;
		pintervals = pspritegroup->intervals;
		numframes = pspritegroup->numframes;
		fullinterval = pintervals[numframes-1];

		time = cl.time + currentent->syncbase;

	// when loading in Mod_LoadSpriteGroup, we guaranteed all interval values
	// are positive, so we don't have to worry about division by 0
		targettime = time - ((int)(time / fullinterval)) * fullinterval;

		for (i = 0; i < (numframes-1); i++)
		{
			if (pintervals[i] > targettime)
				break;
		}

		pspriteframe = pspritegroup->frames[i];
	}

	return pspriteframe;
}

/*
=================
R_FlushSpriteInstances
=================
*/
// QVR BEGIN: draw sprite batches with the shared quad buffer
static void R_FlushSpriteInstances (void)
{
	qvk_block_sprites block = {0};
	qvk_state state = {.program = QVK_SPRITES_AT (softemu == SOFTEMU_COARSE && !batchshowtris), .vertex = QVK_V_POS_UV,
					   .blend = softpass ? QVK_BLEND_PREMUL : QVK_BLEND_NONE,
					   .z = batchshowtris || (softpass && batchalpha < 1.f) ? QVK_Z_TEST : QVK_Z_WRITE};
	qvk_draw_desc draw = {.state = &state, .block = &block, .blocksize = sizeof (block), .indexbytes = 2,
						  .count = (uint32_t) numbatchquads * 6};
	if (!numbatchquads)
		return;

	if (batchshowtris)
	{
		state.flags = QVK_WIRE;
		state.offset = -3;
		draw.zrange = r_showtris.value == 1.f ? QVK_RANGE_NEAR : QVK_RANGE_FULL;
	}
	else if (((msprite_t *) batchmodel->cache.data)->type == SPR_ORIENTED)
		state.offset = -1; // decal
	block.Soft[0] = softpass && softdistances ? batchsoftfade : 0.f;
	block.Soft[1] = softpass ? 1.f : 0.f;
	block.Soft[2] = softpass ? batchalpha : 1.f;
	block.Tex_ = TexMgr_Use (batchshowtris ? whitetexture : batchtexture);
	VR_RetroSprite (batchentity, batchframe, batchshowtris, block.RetroSprite);
	draw.vertices[0] = qvk_upload (batchverts, sizeof (*batchverts) * 4 * numbatchquads);
	draw.indices = R_QuadIndices ();
	qvk_draw (R_OpenPass (NULL), &draw);
	numbatchquads = 0;
}
// QVR END

/*
=================
R_DrawSpriteModel_Real
=================
*/
static void R_DrawSpriteModel_Real (entity_t *e, qboolean showtris)
{
	msprite_t		*psprite;
	mspriteframe_t	*frame;
	vec3_t			v_forward, v_right, v_up;
	float			*s_up, *s_right;
	float			angle, sr, cr;
	spritevert_t	*verts;
	float			scale = ENTSCALE_DECODE(e->scale);
	// QVR BEGIN: soft sprites' fade and alpha; the old explosion sprite not drawn
	float			softfade = 0.f; // QVR
	float			alpha; // QVR

	// QVR: the old Quake explosion sprite (QuakeC's BecomeExplosion and the expansions' copies) is not drawn: the
	// explosion's particles and debris (vr_particles.cpp, vr_explosiondebris.cpp) are the explosion.
	if (!strcmp (e->model->name, "progs/s_explod.spr"))
		return;
	// QVR END

	frame = R_GetSpriteFrame (e);
	psprite = (msprite_t *) e->model->cache.data;
	if (!frame || !frame->gltexture) // QVR BEGIN: a sprite with no frame to draw: skipped, not a crash
	{
		if (!badspritesaid)
			Con_DPrintf ("R_DrawSpriteModel: '%s' frame %d has no picture: not drawn\n", e->model->name, e->frame);
		badspritesaid = true;
		return;
	}
	// QVR END

	switch(psprite->type)
	{
	case SPR_VP_PARALLEL_UPRIGHT: //faces view plane, up is towards the heavens
		v_up[0] = 0;
		v_up[1] = 0;
		v_up[2] = 1;
		CrossProduct(vpn, v_up, v_right);
		VectorNormalizeFast(v_right);
		s_up = v_up;
		s_right = v_right;
		break;
	case SPR_FACING_UPRIGHT: //faces camera origin, up is towards the heavens
		VectorSubtract(e->origin, r_origin, v_forward);
		v_forward[2] = 0;
		VectorNormalizeFast(v_forward);
		v_right[0] = v_forward[1];
		v_right[1] = -v_forward[0];
		v_right[2] = 0;
		v_up[0] = 0;
		v_up[1] = 0;
		v_up[2] = 1;
		s_up = v_up;
		s_right = v_right;
		break;
	case SPR_VP_PARALLEL: //faces view plane, up is towards the top of the screen
		s_up = vup;
		s_right = vright;
		break;
	case SPR_ORIENTED: //pitch yaw roll are independent of camera
		AngleVectors (e->angles, v_forward, v_right, v_up);
		s_up = v_up;
		s_right = v_right;
		break;
	case SPR_VP_PARALLEL_ORIENTED: //faces view plane, but obeys roll value
		angle = e->angles[ROLL] * M_PI_DIV_180;
		sr = sin(angle);
		cr = cos(angle);
		v_right[0] = vright[0] * cr + vup[0] * sr;
		v_right[1] = vright[1] * cr + vup[1] * sr;
		v_right[2] = vright[2] * cr + vup[2] * sr;
		v_up[0] = vright[0] * -sr + vup[0] * cr;
		v_up[1] = vright[1] * -sr + vup[1] * cr;
		v_up[2] = vright[2] * -sr + vup[2] * cr;
		s_up = v_up;
		s_right = v_right;
		break;
	default:
		return;
	}

	// QVR BEGIN: soft sprites' fade; its alpha (AD's see-through flames)
	if (softpass && softdistances && psprite->type != SPR_ORIENTED) // QVR: not those lying on walls
		softfade = VR_SoftSpriteFade (0.5f * q_max (frame->right - frame->left, frame->up - frame->down) * scale);

	// QVR: its alpha (AD's see-through flames, vr_adgun_stream_alpha): in the soft pass, premultiplied
	alpha = softpass ? ENTALPHA_DECODE (e->alpha) : 1.f;
	// QVR END

	if (numbatchquads)
		if (numbatchquads == countof(batchverts) / 4 || batchmodel != e->model || batchtexture != frame->gltexture
			|| batchsoftfade != softfade || batchalpha != alpha) // QVR
			R_FlushSpriteInstances ();

	if (!numbatchquads)
	{
		batchmodel = e->model;
		batchtexture = frame->gltexture;
		batchshowtris = showtris;
		// QVR BEGIN: the batch's soft fade, alpha, entity and frame
		batchsoftfade = softfade; // QVR
		batchalpha = alpha; // QVR
		batchentity = e; // QVR: retro textures (its model's set)
		batchframe = frame; // QVR
		// QVR END
	}
	verts = batchverts + numbatchquads * 4;
	++numbatchquads;

	VectorMA (e->origin, frame->down * scale, s_up, verts[0].pos);
	VectorMA (verts[0].pos, frame->left * scale, s_right, verts[0].pos);
	verts[0].uv[0] = 0.f;
	verts[0].uv[1] = frame->tmax;

	VectorMA (verts[0].pos, (frame->up - frame->down) * scale, s_up, verts[1].pos);
	verts[1].uv[0] = 0.f;
	verts[1].uv[1] = 0.f;

	VectorMA (verts[1].pos, (frame->right - frame->left) * scale, s_right, verts[2].pos);
	verts[2].uv[0] = frame->smax;
	verts[2].uv[1] = 0.f;

	VectorMA (verts[2].pos, (frame->down - frame->up) * scale, s_up, verts[3].pos);
	verts[3].uv[0] = frame->smax;
	verts[3].uv[1] = frame->tmax;
}

#include "vr/iw/r_sprite_copies.c" // QVR: R_DrawSpriteModelCopies: AD's flame and poison sprites drawn again along their way (moved out as it was)

// QVR BEGIN: schedule opaque and soft sprites
// A soft batch must be visible to the particles gather before any scene pass begins.
bool R_Sprites_Gather (r_view_t *v)
{
	int opaque, translucent;
	const bool fade = !v->direct && v->kind != R_VIEW_PORTAL && VR_SoftSprites ();
	entity_t **blended;
	softsprites = R_GetVisEntities (mod_sprite, false, &opaque);
	blended = R_GetVisEntities (mod_sprite, true, &translucent);
	// Hard sprites still need the blended pass for entity alpha. Leave the
	// opaque ones here so they can occlude the rest of the scene as usual.
	numsoftsprites = fade ? opaque + translucent : translucent;
	if (!fade)
		softsprites = blended;
	return !fade && opaque > 0;
}

void R_Sprites_Draw (qvk_cmd *c, const r_view_t *v)
{
	int i, opaque;
	entity_t **ents = R_GetVisEntities (mod_sprite, false, &opaque);
	(void) c, (void) v;
	for (i = 0; i < opaque; i++)
		R_DrawSpriteModelCopies (ents[i], false);
	R_FlushSpriteInstances ();
}
// QVR END

#include "vr/iw/r_sprite_soft.c" // QVR: soft sprites: R_SoftSpritesPending, R_DrawSpriteModelsSoft (vr/vr_particles.cpp) (moved out as it was)

/*
=================
R_DrawSpriteModels_ShowTris
=================
*/
void R_DrawSpriteModels_ShowTris (entity_t **ents, int count)
{
	int i;
	for (i = 0; i < count; i++)
		R_DrawSpriteModel_Real (ents[i], true);
	R_FlushSpriteInstances ();
}
