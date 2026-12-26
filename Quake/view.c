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
// view.c -- player eye positioning

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_defs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"
#include <math.h>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "movement_roll.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "r_passes.h"
#include "qvk_programs.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_phys.h"
#include "vr/vr_api_client.h"
#include "cvar_type.h"
#include "vr/vr_api_render.h"
// QVR END

/*

The view is allowed to move slightly from it's true position for bobbing,
but if it exceeds 8 pixels linear distance (spherical, not box), the list of
entities sent from the server may not include everything in the pvs, especially
when crossing a water boudnary.

*/

cvar_t	scr_ofsx = {"scr_ofsx","0", CVAR_NONE};
cvar_t	scr_ofsy = {"scr_ofsy","0", CVAR_NONE};
cvar_t	scr_ofsz = {"scr_ofsz","0", CVAR_NONE};

cvar_t	cl_rollspeed = {"cl_rollspeed", "200", CVAR_NONE};
cvar_t	cl_rollangle = {"cl_rollangle", "2.0", CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's comfort)

cvar_t	cl_bob = {"cl_bob","0.02", CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's comfort)
cvar_t	cl_bobcycle = {"cl_bobcycle","0.6", CVAR_NONE};
cvar_t	cl_bobup = {"cl_bobup","0.5", CVAR_NONE};

cvar_t	v_kicktime = {"v_kicktime", "0.5", CVAR_NONE};
cvar_t	v_kickroll = {"v_kickroll", "0.6", CVAR_NONE};
cvar_t	v_kickpitch = {"v_kickpitch", "0.6", CVAR_NONE};
cvar_t	v_gunkick = {"v_gunkick", "2", CVAR_ARCHIVE}; //johnfitz

cvar_t	v_iyaw_cycle = {"v_iyaw_cycle", "2", CVAR_NONE};
cvar_t	v_iroll_cycle = {"v_iroll_cycle", "0.5", CVAR_NONE};
cvar_t	v_ipitch_cycle = {"v_ipitch_cycle", "1", CVAR_NONE};
cvar_t	v_iyaw_level = {"v_iyaw_level", "0.3", CVAR_NONE};
cvar_t	v_iroll_level = {"v_iroll_level", "0.1", CVAR_NONE};
cvar_t	v_ipitch_level = {"v_ipitch_level", "0.3", CVAR_NONE};

cvar_t	v_idlescale = {"v_idlescale", "0", CVAR_NONE};

cvar_t	crosshair = {"crosshair", "0", CVAR_ARCHIVE|CVAR_SEATPREF}; // QVR: (splitopts: each player's)
// QVR: seat-shared: the crosshair cvar's character (a preference)
char	crosshair_char = '\0';

cvar_t	gl_cshiftpercent = {"gl_cshiftpercent", "100", CVAR_ARCHIVE};
cvar_t	gl_cshiftpercent_contents = {"gl_cshiftpercent_contents", "100", CVAR_ARCHIVE}; // QuakeSpasm
cvar_t	gl_cshiftpercent_damage = {"gl_cshiftpercent_damage", "100", CVAR_ARCHIVE}; // QuakeSpasm
cvar_t	gl_cshiftpercent_bonus = {"gl_cshiftpercent_bonus", "100", CVAR_ARCHIVE}; // QuakeSpasm
cvar_t	gl_cshiftpercent_powerup = {"gl_cshiftpercent_powerup", "100", CVAR_ARCHIVE}; // QuakeSpasm

cvar_t	r_viewmodel_quake = {"r_viewmodel_quake", "0", CVAR_ARCHIVE};

// QVR: splitscreen phase 3: v_punchangles, the hit's kick (v_dmg_*), v_blend, cshift_empty and the gun's and the step's
// smoothing statics are the seat's view (seatview_t, client.h): the draws pass the seat's, messages and commands change
// the current seat's.

// QVR BEGIN: only the local view uses camera comfort settings
float V_CalcRoll (vec3_t angles, vec3_t velocity)
{
	return Movement_Roll (angles, velocity, cl_rollangle.value, cl_rollspeed.value);
}
// QVR END


/*
===============
V_CalcBob

===============
*/
float V_CalcBob (void)
{
	float	bob;
	float	cycle;

	if (!cl_bobcycle.value) /* Avoid divide-by-zero, don't bob */
		return 0.0f;

	cycle = cl.time - (int)(cl.time/cl_bobcycle.value)*cl_bobcycle.value;
	cycle /= cl_bobcycle.value;
	if (cycle < cl_bobup.value)
		cycle = M_PI * cycle / cl_bobup.value;
	else
		cycle = M_PI + M_PI*(cycle-cl_bobup.value)/(1.0 - cl_bobup.value);

// bob is proportional to velocity in the xy plane
// (don't count Z, or jumping messes it up)

	bob = sqrt(cl.velocity[0]*cl.velocity[0] + cl.velocity[1]*cl.velocity[1]) * cl_bob.value;
//Con_Printf ("speed: %5.1f\n", VectorLength(cl.velocity));
	bob = bob*0.3 + bob*0.7*sin(cycle);
	if (bob > 4)
		bob = 4;
	else if (bob < -7)
		bob = -7;
	return bob;
}


//=============================================================================


cvar_t	v_centermove = {"v_centermove", "0.15", CVAR_NONE};
cvar_t	v_centerspeed = {"v_centerspeed","500", CVAR_NONE};


void V_StartPitchDrift (void)
{
	cl.lastcenterstart = cl.time;
#if 1
	if (cl.laststop == cl.time)
	{
		return;		// something else is keeping it from drifting
	}
#endif
	if (cl.nodrift || !cl.pitchvel)
	{
		cl.pitchvel = v_centerspeed.value;
		cl.nodrift = false;
		cl.driftmove = 0;
	}
}

void V_StopPitchDrift (void)
{
	cl.laststop = cl.time;
	cl.nodrift = true;
	cl.pitchvel = 0;
}

/*
===============
V_DriftPitch

Moves the client pitch angle towards cl.idealpitch sent by the server.

If the user is adjusting pitch manually, either with lookup/lookdown,
mlook and mouse, or klook and keyboard, pitch drifting is constantly stopped.

Drifting is enabled when the center view key is hit, mlook is released and
lookspring is non 0, or when
===============
*/
void V_DriftPitch (void)
{
	float		delta, move;

	if (CL_NoclipActive() || !cl.onground || cls.demoplayback ) // QVR: seat-local noclip

	{
		cl.driftmove = 0;
		cl.pitchvel = 0;
		return;
	}

// don't count small mouse motion
	if (cl.nodrift)
	{
		if ( fabs(cl.cmd.forwardmove) < cl_forwardspeed.value)
			cl.driftmove = 0;
		else
			cl.driftmove += host_frametime;

		if ( cl.driftmove > v_centermove.value)
		{
			if (lookspring.value)
				V_StartPitchDrift ();
		}
		return;
	}

	delta = cl.idealpitch - cl.viewangles[PITCH];

	if (!delta)
	{
		cl.pitchvel = 0;
		return;
	}

	move = host_frametime * cl.pitchvel;
	cl.pitchvel += host_frametime * v_centerspeed.value;

//Con_Printf ("move: %f (%f)\n", move, host_frametime);

	if (delta > 0)
	{
		if (move > delta)
		{
			cl.pitchvel = 0;
			move = delta;
		}
		cl.viewangles[PITCH] += move;
	}
	else if (delta < 0)
	{
		if (move > -delta)
		{
			cl.pitchvel = 0;
			move = -delta;
		}
		cl.viewangles[PITCH] -= move;
	}
}

/*
==============================================================================

	VIEW BLENDING

==============================================================================
*/

// QVR BEGIN: was cshift_t cshift_empty (splitscreen: per seat, seatview_t contents); const: read-only (the seat_state check)
static const cshift_t cshift_water = { {130,80,50}, 128 };
static const cshift_t cshift_slime = { {0,25,5}, 150 };
static const cshift_t cshift_lava = { {255,80,0}, 150 };
// QVR END

// QVR: was static float v_dmg_time, v_dmg_roll, v_dmg_pitch; float v_blend[4]; (splitscreen: per seat, seatview_t)

//johnfitz -- deleted BuildGammaTable(), V_CheckGamma(), gammatable[], and ramps[][]

/*
============
V_ResetEffects
============
*/
void V_ResetEffects (void)
{
	// QVR BEGIN: splitscreen: the seat's view state; was the v_dmg_*, v_blend and cshift_empty globals
	seatview_t *sv = V_SeatView (); // QVR: splitscreen: the current seat's
	sv->contents.percent = 0;
	memset (sv->blend, 0, sizeof (sv->blend));
	sv->dmg_time = 0.f;
	sv->dmg_roll = 0.f;
	sv->dmg_pitch = 0.f;
	// QVR END
}

/*
===============
V_ParseDamage
===============
*/
void V_ParseDamage (void)
{
	seatview_t *sv = V_SeatView (); // QVR: splitscreen: the current seat's
	int		armor, blood;
	vec3_t	from;
	int		i;
	vec3_t	forward, right, up;
	entity_t	*ent;
	float	side;
	float	count;

	armor = MSG_ReadByte ();
	blood = MSG_ReadByte ();
	for (i=0 ; i<3 ; i++)
		from[i] = MSG_ReadCoord (cl.protocolflags);

	VR_OnDamage (armor, blood, from); // QVR

	count = blood*0.5 + armor*0.5;
	if (count < 10)
		count = 10;

	cl.faceanimtime = cl.time + 0.2;		// but sbar face into pain frame

	cl.cshifts[CSHIFT_DAMAGE].percent += 3*count;
	if (cl.cshifts[CSHIFT_DAMAGE].percent < 0)
		cl.cshifts[CSHIFT_DAMAGE].percent = 0;
	if (cl.cshifts[CSHIFT_DAMAGE].percent > 150)
		cl.cshifts[CSHIFT_DAMAGE].percent = 150;

	if (armor > blood)
	{
		cl.cshifts[CSHIFT_DAMAGE].destcolor[0] = 200;
		cl.cshifts[CSHIFT_DAMAGE].destcolor[1] = 100;
		cl.cshifts[CSHIFT_DAMAGE].destcolor[2] = 100;
	}
	else if (armor)
	{
		cl.cshifts[CSHIFT_DAMAGE].destcolor[0] = 220;
		cl.cshifts[CSHIFT_DAMAGE].destcolor[1] = 50;
		cl.cshifts[CSHIFT_DAMAGE].destcolor[2] = 50;
	}
	else
	{
		cl.cshifts[CSHIFT_DAMAGE].destcolor[0] = 255;
		cl.cshifts[CSHIFT_DAMAGE].destcolor[1] = 0;
		cl.cshifts[CSHIFT_DAMAGE].destcolor[2] = 0;
	}

//
// calculate view angle kicks
//
	ent = &cl_entities[cl.viewentity];

	VectorSubtract (from, ent->origin, from);
	VectorNormalize (from);

	AngleVectors (ent->angles, forward, right, up);

	side = DotProduct (from, right);
	sv->dmg_roll = count*side*v_kickroll.value; // QVR: splitscreen: the seat's

	side = DotProduct (from, forward);
	sv->dmg_pitch = count*side*v_kickpitch.value; // QVR: splitscreen: the seat's

	sv->dmg_time = v_kicktime.value; // QVR: splitscreen: the seat's
}


/*
==================
V_cshift_f
==================
*/
void V_cshift_f (void)
{
	// QVR BEGIN: splitscreen: the seat's contents shift; was cshift_empty
	seatview_t *sv = V_SeatView (); // QVR: splitscreen: the current seat's
	sv->contents.destcolor[0] = atoi(Cmd_Argv(1));
	sv->contents.destcolor[1] = atoi(Cmd_Argv(2));
	sv->contents.destcolor[2] = atoi(Cmd_Argv(3));
	sv->contents.percent = atoi(Cmd_Argv(4));
	// QVR END
}


/*
==================
V_BonusFlash_f

When you run over an item, the server sends this command
==================
*/
void V_BonusFlash_f (void)
{
	cl.cshifts[CSHIFT_BONUS].destcolor[0] = 215;
	cl.cshifts[CSHIFT_BONUS].destcolor[1] = 186;
	cl.cshifts[CSHIFT_BONUS].destcolor[2] = 69;
	cl.cshifts[CSHIFT_BONUS].percent = 50;
}

/*
=============
V_SetContentsColor

Underwater, lava, etc each has a color shift
=============
*/
void V_SetContentsColor (int contents)
{
	switch (contents)
	{
	case CONTENTS_EMPTY:
	case CONTENTS_SOLID:
	case CONTENTS_SKY: //johnfitz -- no blend in sky
		cl.cshifts[CSHIFT_CONTENTS] = V_SeatView ()->contents; // QVR: splitscreen: the seat's
		break;
	case CONTENTS_LAVA:
		cl.cshifts[CSHIFT_CONTENTS] = cshift_lava;
		break;
	case CONTENTS_SLIME:
		cl.cshifts[CSHIFT_CONTENTS] = cshift_slime;
		break;
	default:
		cl.cshifts[CSHIFT_CONTENTS] = cshift_water;
	}
}

/*
=============
V_CalcPowerupCshift
=============
*/
void V_CalcPowerupCshift (void)
{
	if (cl.items & IT_QUAD)
	{
		cl.cshifts[CSHIFT_POWERUP].destcolor[0] = 0;
		cl.cshifts[CSHIFT_POWERUP].destcolor[1] = 0;
		cl.cshifts[CSHIFT_POWERUP].destcolor[2] = 255;
		cl.cshifts[CSHIFT_POWERUP].percent = 30;
	}
	else if (cl.items & IT_SUIT)
	{
		cl.cshifts[CSHIFT_POWERUP].destcolor[0] = 0;
		cl.cshifts[CSHIFT_POWERUP].destcolor[1] = 255;
		cl.cshifts[CSHIFT_POWERUP].destcolor[2] = 0;
		cl.cshifts[CSHIFT_POWERUP].percent = 20;
	}
	else if (cl.items & IT_INVISIBILITY)
	{
		cl.cshifts[CSHIFT_POWERUP].destcolor[0] = 100;
		cl.cshifts[CSHIFT_POWERUP].destcolor[1] = 100;
		cl.cshifts[CSHIFT_POWERUP].destcolor[2] = 100;
		cl.cshifts[CSHIFT_POWERUP].percent = 100;
	}
	else if (cl.items & IT_INVULNERABILITY)
	{
		cl.cshifts[CSHIFT_POWERUP].destcolor[0] = 255;
		cl.cshifts[CSHIFT_POWERUP].destcolor[1] = 255;
		cl.cshifts[CSHIFT_POWERUP].destcolor[2] = 0;
		cl.cshifts[CSHIFT_POWERUP].percent = 30;
	}
	else
		cl.cshifts[CSHIFT_POWERUP].percent = 0;
}

/*
=============
V_CalcBlend
=============
*/
void V_CalcBlend (void)
{
	seatview_t *sv = V_SeatView (); // QVR: splitscreen: the current seat's
	static const cvar_t	* const cshiftpercent_cvars[NUM_CSHIFTS] =
	{
		&gl_cshiftpercent_contents,
		&gl_cshiftpercent_damage,
		&gl_cshiftpercent_bonus,
		&gl_cshiftpercent_powerup
	};

	float	r, g, b, a, a2;
	int		j;

	r = 0;
	g = 0;
	b = 0;
	a = 0;

	for (j=0 ; j<NUM_CSHIFTS ; j++)
	{
		if (!gl_cshiftpercent.value)
			continue;

		//johnfitz -- only apply leaf contents color shifts during intermission
		if (cl.intermission && j != CSHIFT_CONTENTS)
			continue;
		//johnfitz

		a2 = ((cl.cshifts[j].percent * gl_cshiftpercent.value) / 100.0) / 255.0;
		// QuakeSpasm -- also scale by the specific gl_cshiftpercent_* cvar
		a2 *= (cshiftpercent_cvars[j]->value / 100.0);
		// QuakeSpasm
		if (!a2)
			continue;
		a = a + a2*(1-a);
		a2 = a2/a;
		r = r*(1-a2) + cl.cshifts[j].destcolor[0]*a2;
		g = g*(1-a2) + cl.cshifts[j].destcolor[1]*a2;
		b = b*(1-a2) + cl.cshifts[j].destcolor[2]*a2;
	}
	// QVR BEGIN: AD support's screen tint; splitscreen: the seat's blend (was v_blend)
	if (gl_cshiftpercent.value && !cl.intermission)
		VR_AD_TintBlend (&r, &g, &b, &a, gl_cshiftpercent.value); // QVR: AD support: Arcane Dimensions' screen tint (vr_ad.cpp)

	sv->blend[0] = r/255.0;
	sv->blend[1] = g/255.0;
	sv->blend[2] = b/255.0;
	sv->blend[3] = a;
	if (sv->blend[3] > 1)
		sv->blend[3] = 1;
	if (sv->blend[3] < 0)
		sv->blend[3] = 0;
	VR_GateTransitionBlend (V_SeatView ()->blend); // QVR: the violet of the hub's portal (vr/vr_gatetransition.cpp)
	// QVR END
}

/*
=============
V_UpdateBlend -- johnfitz -- V_UpdatePalette cleaned up and renamed
=============
*/
void V_UpdateBlend (void)
{
	int		i, j;
	float	frametime = fabs (cl.time - cl.oldtime); // time can go backwards when rewinding demos
	qboolean	blend_changed;

	V_CalcPowerupCshift ();

	blend_changed = VR_GateTransitionBlending (); // QVR: (was false)

	for (i=0 ; i<NUM_CSHIFTS ; i++)
	{
		if (cl.cshifts[i].percent != cl.prev_cshifts[i].percent)
		{
			blend_changed = true;
			cl.prev_cshifts[i].percent = cl.cshifts[i].percent;
		}
		for (j=0 ; j<3 ; j++)
			if (cl.cshifts[i].destcolor[j] != cl.prev_cshifts[i].destcolor[j])
			{
				blend_changed = true;
				cl.prev_cshifts[i].destcolor[j] = cl.cshifts[i].destcolor[j];
			}
	}

// drop the damage value
	cl.cshifts[CSHIFT_DAMAGE].percent -= frametime*150;
	if (cl.cshifts[CSHIFT_DAMAGE].percent <= 0)
		cl.cshifts[CSHIFT_DAMAGE].percent = 0;

// drop the bonus value
	cl.cshifts[CSHIFT_BONUS].percent -= frametime*100;
	if (cl.cshifts[CSHIFT_BONUS].percent <= 0)
		cl.cshifts[CSHIFT_BONUS].percent = 0;

	if (blend_changed)
		V_CalcBlend ();
}

// QVR: the draw's state
static const qvk_state viewblend = {.program = QVK_VIEWBLEND, .vertex = QVK_V_NONE, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE};

/*
============
V_PolyBlend -- johnfitz -- moved here from gl_rmain.c
============
*/
static void V_PolyBlend (seatview_t *sv) // QVR: splitscreen: the seat's blend
{
	if (!gl_polyblend.value || !sv->blend[3]) // QVR: splitscreen: the seat's
		return;

	if (softemu)
	{
		// If softemu is active then it's generally best to perform color shifting through
		// palette remapping, which is consistent with the old software renderers, and also
		// avoids palettization artifacts (e.g. underwater).

		// However, a black v_cshift is sometimes used as a background for centerprint text
		// to make it easier to read (e.g. books in Arcane Dimensions). Applying the effect
		// at the end of the frame would defeat its purpose (and make the UI harder to use),
		// so we detect this case and apply the effect here.
		int maxcolor = q_max (sv->contents.destcolor[0], q_max (sv->contents.destcolor[1], sv->contents.destcolor[2])); // QVR: splitscreen: the seat's
		if (!sv->contents.percent || maxcolor > 0)
			return;
	}
	else
	{
		// If we're already rendering to an intermediate image (for warp/scale/MSAA) // QVR: was FBO
		// then we can apply the color blending when blitting the intermediate texture
		// (to save the memory bandwidth an extra full-screen alpha blend would consume)
		if (GL_NeedsSceneEffects ())
			return;
	}

	// QVR BEGIN: a pass of its own over the finished view
	{
		const qvk_view none = {0};
		const qvk_pass p = {.name = "view blend", .color = {{.image = R_WindowTarget (), .load = QVK_LOAD}}, .area = R_WindowRect ()};
		qvk_block_viewblend b = {0};
		qvk_cmd *c = R_BeginPass (QVK_VIEWS, &p, 1, NULL);
		if (c)
		{
			memcpy (b.Color, sv->blend, sizeof (b.Color));
			VR_BloodBlock (b.Blood, b.BloodViewport, b.BloodSize); // QVR: zero when no peripheral effect is active
			qvk_set_view (c, &none);
			qvk_draw (c, &(qvk_draw_desc) {.state = &viewblend, .block = &b, .blocksize = sizeof (b), .count = 3});
			R_EndPass (c);
		}
	}
	// QVR END

	sv->blend[3] = 0.f; // make sure this doesn't get applied again later in the pipeline // QVR: splitscreen: the seat's
}

/*
==============================================================================

	VIEW RENDERING

==============================================================================
*/

float angledelta (float a)
{
	a = anglemod(a);
	if (a > 180)
		a -= 360;
	return a;
}

/*
==================
CalcGunAngle
==================
*/
static void CalcGunAngle (seatview_t *sv) // QVR: splitscreen: the seat's gun angles
{
	float	yaw, pitch, move;
	// QVR: was static float oldyaw, oldpitch; (splitscreen: per seat, seatview_t gunyaw/gunpitch)

	yaw = r_refdef.viewangles[YAW];
	pitch = -r_refdef.viewangles[PITCH];

	yaw = angledelta(yaw - r_refdef.viewangles[YAW]) * 0.4;
	if (yaw > 10)
		yaw = 10;
	if (yaw < -10)
		yaw = -10;
	pitch = angledelta(-pitch - r_refdef.viewangles[PITCH]) * 0.4;
	if (pitch > 10)
		pitch = 10;
	if (pitch < -10)
		pitch = -10;
	move = host_frametime*20;
	if (yaw > sv->gunyaw) // QVR: splitscreen: the seat's
	{
		if (sv->gunyaw + move < yaw) // QVR: splitscreen: the seat's
			yaw = sv->gunyaw + move;
	}
	else
	{
		if (sv->gunyaw - move > yaw) // QVR: splitscreen: the seat's
			yaw = sv->gunyaw - move;
	}

	if (pitch > sv->gunpitch) // QVR: splitscreen: the seat's
	{
		if (sv->gunpitch + move < pitch) // QVR: splitscreen: the seat's
			pitch = sv->gunpitch + move;
	}
	else
	{
		if (sv->gunpitch - move > pitch) // QVR: splitscreen: the seat's
			pitch = sv->gunpitch - move;
	}

	sv->gunyaw = yaw; // QVR: splitscreen: the seat's
	sv->gunpitch = pitch;

	cl.viewent.angles[YAW] = r_refdef.viewangles[YAW] + yaw;
	cl.viewent.angles[PITCH] = - (r_refdef.viewangles[PITCH] + pitch);

	cl.viewent.angles[ROLL] -= v_idlescale.value * sin(cl.time*v_iroll_cycle.value) * v_iroll_level.value;
	cl.viewent.angles[PITCH] -= v_idlescale.value * sin(cl.time*v_ipitch_cycle.value) * v_ipitch_level.value;
	cl.viewent.angles[YAW] -= v_idlescale.value * sin(cl.time*v_iyaw_cycle.value) * v_iyaw_level.value;
}

/*
==============
V_BoundOffsets
==============
*/
void V_BoundOffsets (void)
{
	entity_t	*ent;

	ent = &cl_entities[cl.viewentity];

// absolutely bound refresh reletive to entity clipping hull
// so the view can never be inside a solid wall

	if (r_refdef.vieworg[0] < ent->origin[0] - 14)
		r_refdef.vieworg[0] = ent->origin[0] - 14;
	else if (r_refdef.vieworg[0] > ent->origin[0] + 14)
		r_refdef.vieworg[0] = ent->origin[0] + 14;
	if (r_refdef.vieworg[1] < ent->origin[1] - 14)
		r_refdef.vieworg[1] = ent->origin[1] - 14;
	else if (r_refdef.vieworg[1] > ent->origin[1] + 14)
		r_refdef.vieworg[1] = ent->origin[1] + 14;
	if (r_refdef.vieworg[2] < ent->origin[2] - 22)
		r_refdef.vieworg[2] = ent->origin[2] - 22;
	else if (r_refdef.vieworg[2] > ent->origin[2] + 30)
		r_refdef.vieworg[2] = ent->origin[2] + 30;
}

/*
==============
V_AddIdle

Idle swaying
==============
*/
void V_AddIdle (void)
{
	r_refdef.viewangles[ROLL] += v_idlescale.value * sin(cl.time*v_iroll_cycle.value) * v_iroll_level.value;
	r_refdef.viewangles[PITCH] += v_idlescale.value * sin(cl.time*v_ipitch_cycle.value) * v_ipitch_level.value;
	r_refdef.viewangles[YAW] += v_idlescale.value * sin(cl.time*v_iyaw_cycle.value) * v_iyaw_level.value;
}


/*
==============
V_CalcViewRoll

Roll is induced by movement and damage
==============
*/
static void V_CalcViewRoll (seatview_t *sv) // QVR: splitscreen: the seat's view
{
	float		side;

	side = V_CalcRoll (cl_entities[cl.viewentity].angles, cl.velocity);
	r_refdef.viewangles[ROLL] += side;

	if (sv->dmg_time > 0) // QVR: splitscreen: the seat's
	{
		r_refdef.viewangles[ROLL] += sv->dmg_time/v_kicktime.value*sv->dmg_roll; // QVR: splitscreen: the seat's
		r_refdef.viewangles[PITCH] += sv->dmg_time/v_kicktime.value*sv->dmg_pitch;
		sv->dmg_time -= fabs (cl.time - cl.oldtime);
	}

	if (cl.stats[STAT_HEALTH] <= 0)
	{
		r_refdef.viewangles[ROLL] = 80;	// dead view angle
		return;
	}
}

/*
==================
V_CalcIntermissionRefdef

==================
*/
void V_CalcIntermissionRefdef (void)
{
	entity_t	*ent, *view;
	float		old;

// ent is the player model (visible when out of body)
	ent = &cl_entities[cl.viewentity];
// view is the weapon model (only visible from inside body)
	view = &cl.viewent;

	VectorCopy (ent->origin, r_refdef.vieworg);
	VectorCopy (ent->angles, r_refdef.viewangles);
	view->model = NULL;

// allways idle in intermission
	old = v_idlescale.value;
	v_idlescale.value = 1;
	V_AddIdle ();
	v_idlescale.value = old;
}

/*
==================
V_CalcRefdef
==================
*/
static void V_CalcRefdef (seatview_t *sv) // QVR: splitscreen: the seat's view
{
	entity_t	*ent, *view;
	int			i;
	vec3_t		forward, right, up;
	vec3_t		angles;
	float		bob;
	// QVR: was static float oldz; (splitscreen: per seat, seatview_t stepz)

	V_DriftPitch ();

// ent is the player model (visible when out of body)
	ent = &cl_entities[cl.viewentity];
// view is the weapon model (only visible from inside body)
	view = &cl.viewent;


// transform the view offset by the model's matrix to get the offset from
// model origin for the view
	ent->angles[YAW] = cl.viewangles[YAW];	// the model should face the view dir
	ent->angles[PITCH] = -cl.viewangles[PITCH];	// the model should face the view dir

	bob = V_CalcBob () * VR_FlatBobScale (); // QVR: flatscreen play's slide has no walk bob (vr_flat_slide_bob; vr/vr_flatplay.cpp)
	sv->bob = bob; // QVR: flatbob: the flat body is posed off the eye without it (flatplay::bodyRide)

// refresh position
	VectorCopy (ent->origin, r_refdef.vieworg);
	r_refdef.vieworg[2] += cl.viewheight + bob;

// never let it sit exactly on a node line, because a water plane can
// dissapear when viewed with the eye exactly on it.
// the server protocol only specifies to 1/16 pixel, so add 1/32 in each axis
	r_refdef.vieworg[0] += 1.0/32;
	r_refdef.vieworg[1] += 1.0/32;
	r_refdef.vieworg[2] += 1.0/32;

	VectorCopy (cl.viewangles, r_refdef.viewangles);
	V_CalcViewRoll (sv); // QVR: splitscreen: the seat's
	V_AddIdle ();

// offsets
	angles[PITCH] = -ent->angles[PITCH]; // because entity pitches are actually backward
	angles[YAW] = ent->angles[YAW];
	angles[ROLL] = ent->angles[ROLL];

	AngleVectors (angles, forward, right, up);

	if (cl.maxclients <= 1) //johnfitz -- moved cheat-protection here from V_RenderView
		for (i=0 ; i<3 ; i++)
			r_refdef.vieworg[i] += scr_ofsx.value*forward[i] + scr_ofsy.value*right[i] + scr_ofsz.value*up[i];

	V_BoundOffsets ();

// set up gun position
	VectorCopy (cl.viewangles, view->angles);

	CalcGunAngle (sv); // QVR: splitscreen: the seat's

	VectorCopy (ent->origin, view->origin);
	view->origin[2] += cl.viewheight;

	for (i=0 ; i<3 ; i++)
		view->origin[i] += forward[i]*bob*0.4;
	view->origin[2] += bob;

	//johnfitz -- removed all gun position fudging code (was used to keep gun from getting covered by sbar)
	//MarkV -- restored this with r_viewmodel_quake cvar
	if (r_viewmodel_quake.value)
	{
		if (scr_viewsize.value == 110)
			view->origin[2] += 1;
		else if (scr_viewsize.value == 100)
			view->origin[2] += 2;
		else if (scr_viewsize.value == 90)
			view->origin[2] += 1;
		else if (scr_viewsize.value == 80)
			view->origin[2] += 0.5;
	}

	if (ent->lerpflags & LERP_FINISH)
	{
		view->lerpflags |= LERP_FINISH;
		view->lerpfinish = ent->lerpfinish;
	}
	else
		view->lerpflags &= ~LERP_FINISH;

	view->model = cl.model_precache[cl.stats[STAT_WEAPON]];
	view->frame = cl.stats[STAT_WEAPONFRAME];
	view->colormap = vid.colormap;
	view->scale = ENTSCALE_DEFAULT;

//johnfitz -- v_gunkick
	if (v_gunkick.value == 1) //original quake kick
		VectorAdd (r_refdef.viewangles, cl.punchangle, r_refdef.viewangles);
	if (v_gunkick.value == 2) //lerped kick
	{
		float punchblend = (cl.time - cl.punchtime) / 0.1f;

		if (punchblend < 0.0f) punchblend = 0.0f;
		if (punchblend > 1.0f) punchblend = 1.0f;

		r_refdef.viewangles[0] += sv->punchangles[1][0] + (sv->punchangles[0][0] - sv->punchangles[1][0]) * punchblend; // QVR: splitscreen: the seat's
		r_refdef.viewangles[1] += sv->punchangles[1][1] + (sv->punchangles[0][1] - sv->punchangles[1][1]) * punchblend;
		r_refdef.viewangles[2] += sv->punchangles[1][2] + (sv->punchangles[0][2] - sv->punchangles[1][2]) * punchblend;
	}
//johnfitz

	// QVR BEGIN: lifts: the view rides a rising plat (vr_view_lift_follow)
	// QVR: carried up by a lift (a rise no faster than vr_view_lift_follow units a second) the view rides with it; only a
	// step's jump is smoothed (at Quake's 80 units a second the eye fell up to 12 units behind a rising plat)
	{
		float rise = ent->origin[2] - sv->liftz;
		sv->liftz = ent->origin[2];
		if (cl.onground && rise > 0)
			sv->stepz += VR_ViewLiftRise (rise, (float)(cl.time - cl.oldtime));
	}
	// QVR END

// smooth out stair step ups
	if (!CL_NoclipActive() && cl.onground && ent->origin[2] - sv->stepz > 0) //johnfitz -- added exception for noclip // QVR: splitscreen: the seat's // QVR: seat-local noclip

	{
		float steptime;

		steptime = cl.time - cl.oldtime;
		if (steptime < 0)
			//FIXME	I_Error ("steptime < 0");
			steptime = 0;

		// QVR BEGIN: splitscreen: the seat's step smoothing (was static oldz; smooth exponential follow so 16 u stairs at full run speed never hit a hard clamp and jolt)
		sv->stepz += (ent->origin[2] - sv->stepz) * (1.0f - expf (-11.5f * steptime));
		if (sv->stepz > ent->origin[2])
			sv->stepz = ent->origin[2];
		if (ent->origin[2] - sv->stepz > 36)
			sv->stepz = ent->origin[2] - 36;
		r_refdef.vieworg[2] += sv->stepz - ent->origin[2];
		view->origin[2] += sv->stepz - ent->origin[2];
		// QVR END
	}
	else
		sv->stepz = ent->origin[2]; // QVR: splitscreen: the seat's

	if (chase_active.value)
		Chase_UpdateForDrawing (); //johnfitz

	// QVR BEGIN: the tools' and the flatscreen cameras
	VR_RagtoolView (r_refdef.vieworg, r_refdef.viewangles); // QVR: the ragdoll tool's orbit camera
	VR_RigStudioView (r_refdef.vieworg, r_refdef.viewangles); // QVR: the Rig Studio's camera (vr/vr_rigstudio.cpp)
	VR_FlatViewDrop (r_refdef.vieworg, r_refdef.viewangles); // QVR: a flatscreen player holding his crouch (Left Ctrl) sees from lower, and from where vr_flat_cam_fwd / _up / _side put his eye in this view's own frame (vr/vr_flatplay.cpp)
	VR_FlatViewLean (r_refdef.vieworg, r_refdef.viewangles); // QVR: a flatscreen player leaning (Q / E): his eye moved sideways, the view rolled (vr/vr_flatmove.cpp)
	VR_FlatThirdPersonView (r_refdef.vieworg, r_refdef.viewangles, bob); // QVR: vr_flat_tp, the over-the-shoulder camera (vr/vr_flattp.cpp); off, the view is left as it is
	VR_FlatDeathView (r_refdef.vieworg, r_refdef.viewangles); // QVR: dead, in the ragdoll's head as in the headset (vr/vr_deathview.cpp)
	VR_FlatOrbitView (r_refdef.vieworg, r_refdef.viewangles); // QVR: vr_flat_orbit, a test aid: looking back at his own pose
	VR_WeaponStudioView (r_refdef.vieworg, r_refdef.viewangles); // QVR: the Weapon Studio's camera, flown out of his eyes while its window is open and its camera is on (vr/vr_weaponstudio.cpp); while it is off -- the default -- the view above is left as it is
	VR_FlatFlycamView (r_refdef.vieworg, r_refdef.viewangles); // QVR: the flatscreen fly camera (vr_flat_flycam; vr/vr_flycam.cpp): his own eye remembered, then the view flown free while it is on
	VR_ReloadStudioView (r_refdef.vieworg, r_refdef.viewangles); // QVR: the Reload Studio's orbit camera round him while its window and its camera are on (vr/vr_reloadstudio.cpp); else the view is left as it is
	VR_DeathStudioView (r_refdef.vieworg, r_refdef.viewangles); // QVR: the Death Studio's orbit camera round its subject while its window is open (vr/vr_deathstudio.cpp)
	VR_LegsCamView (r_refdef.vieworg, r_refdef.viewangles); // QVR: vr_body_legs_cam's camera following the body, looking at its legs (vr/vr_avatar_legstest.cpp); else the view is left
	// QVR END
}

/*
==================
V_RestoreAngles

Resets the viewentity angles to the last values received from the server
(undoing the manual adjustments performed by V_CalcRefdef)
==================
*/
void V_RestoreAngles (void)
{
	entity_t *ent = &cl_entities[cl.viewentity];
	VectorCopy (ent->msg_angles[0], ent->angles);
}

/*
==================
V_RenderView

The player's clipping box goes from (-16 -16 -24) to (16 16 32) from
the entity origin, so any view position inside that will be valid
==================
*/
#include "vr/iw/view_setupview.c" // QVR: V_SetupView, the view's refdef and entities without drawing (split out of V_RenderView) (moved out as it was)
// QVR: was extern vrect_t scr_vrect; (unused)

void V_RenderView (void)
{
	if (con_forcedup)
		return;

	// QVR BEGIN: single-pass stereo's view set up before the pass; portals; profiling scope
	if (!VR_StereoSingleViewReady ()) // QVR: single-pass stereo: the eye's view was set up before the multiview pass
		V_SetupView (); // QVR: split out
	{
		VR_TRACY_SCOPE ("view: portals for view"); // QVR: profiling builds only
		VR_RenderPortalForView (); // each eye, flat-screen and spectator use their own portal view
	}
	// QVR END

	// QVR BEGIN: profiling scope
	{
		VR_TRACY_SCOPE ("view: R_RenderView"); // QVR: profiling builds only
		R_RenderView ();
	}
	// QVR END

	VR_RagtoolOverlay (); // QVR: the ragdoll tool's lines over the flat view (in a headset: the eye's UI pass)

	// QVR BEGIN: profiling scope; splitscreen: the seat's blend
	{
		VR_TRACY_SCOPE ("view: poly blend"); // QVR: profiling builds only
		V_PolyBlend (V_SeatView ()); //johnfitz -- moved here from R_Renderview (); (QVR: the seat's)
	}
	// QVR END
}

/*
==============================================================================

	INIT

==============================================================================
*/

/*
=============
V_Crosshair_f

Called when crosshair changes
=============
*/
static void V_Crosshair_f (cvar_t *var)
{
	int i;
	if (var->string && *var->string && sscanf (var->string, "%d", &i) != 1)
	{
		Cvar_SetValueQuick (var, -(float)(unsigned char)*var->string); // custom character
		return;
	}

	if (!var->value)
		crosshair_char = '\0';
	else if (var->value < 0)
		crosshair_char = ((int) -var->value) & 255; // custom character index
	else if (var->value > 1)
		crosshair_char = 15; // Dot crosshair
	else
		crosshair_char = '+'; // Standard Quake crosshair
}

/*
=============
V_Init
=============
*/
void V_Init (void)
{
	Cmd_AddCommand ("v_cshift", V_cshift_f);
	Cmd_AddCommand ("bf", V_BonusFlash_f);
	Cmd_AddCommand ("centerview", V_StartPitchDrift);

	Cvar_RegisterVariable (&v_centermove);
	Cvar_RegisterVariable (&v_centerspeed);

	Cvar_RegisterVariable (&v_iyaw_cycle);
	Cvar_RegisterVariable (&v_iroll_cycle);
	Cvar_RegisterVariable (&v_ipitch_cycle);
	Cvar_RegisterVariable (&v_iyaw_level);
	Cvar_RegisterVariable (&v_iroll_level);
	Cvar_RegisterVariable (&v_ipitch_level);

	Cvar_RegisterVariable (&v_idlescale);
	Cvar_RegisterVariable (&crosshair);
	Cvar_SetCallback (&crosshair, V_Crosshair_f);
	Cvar_RegisterVariable (&gl_cshiftpercent);
	Cvar_RegisterVariable (&gl_cshiftpercent_contents); // QuakeSpasm
	Cvar_RegisterVariable (&gl_cshiftpercent_damage); // QuakeSpasm
	Cvar_RegisterVariable (&gl_cshiftpercent_bonus); // QuakeSpasm
	Cvar_RegisterVariable (&gl_cshiftpercent_powerup); // QuakeSpasm

	Cvar_RegisterVariable (&scr_ofsx);
	Cvar_RegisterVariable (&scr_ofsy);
	Cvar_RegisterVariable (&scr_ofsz);
	Cvar_RegisterVariable (&cl_rollspeed);
	Cvar_RegisterVariable (&cl_rollangle);
	Cvar_RegisterVariable (&cl_bob);
	Cvar_RegisterVariable (&cl_bobcycle);
	Cvar_RegisterVariable (&cl_bobup);

	Cvar_RegisterVariable (&v_kicktime);
	Cvar_RegisterVariable (&v_kickroll);
	Cvar_RegisterVariable (&v_kickpitch);
	Cvar_RegisterVariable (&v_gunkick); //johnfitz

	Cvar_RegisterVariable (&r_viewmodel_quake); //MarkV
}

