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
// sv_user.c -- server code for moving users

// QVR BEGIN: includes (the quakedef.h split: this file's own)
#include "q_defs.h"
#include <string.h>
#include <math.h>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "progs_private.h"
#include "server.h"
#include "console.h"
#include "movement_roll.h"
// QVR: server logic is independent of the current view
#include "world.h"
// QVR: local input policy lives in host.c
#include "host.h"
#include "vr/vr_api_core.h"
#include "vr/vr_api_coopsave.h" // QVR
#include "vr/vr_api_host.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_phys.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
// QVR END

edict_t	*sv_player;

extern	cvar_t	sv_friction;
cvar_t	sv_edgefriction = {"edgefriction", "2", CVAR_NONE};
extern	cvar_t	sv_stopspeed;

static	vec3_t		forward, right, up;

// world
float	*angles;
float	*origin;
float	*velocity;

qboolean	onground;

usercmd_t	cmd;

cvar_t	sv_idealpitchscale = {"sv_idealpitchscale","0.8",CVAR_NONE};
cvar_t	sv_altnoclip = {"sv_altnoclip","1",CVAR_ARCHIVE}; //johnfitz

/*
===============
SV_SetIdealPitch
===============
*/
#define	MAX_FORWARD	6
void SV_SetIdealPitch (edict_t *ent) // QVR: ent, not sv_player, all through it
{
	float	angleval, sinval, cosval;
	trace_t	tr;
	vec3_t	top, bottom;
	float	z[MAX_FORWARD];
	int		i, j;
	int		step, dir, steps;

	if (!((int)ent->v.flags & FL_ONGROUND)) // QVR
		return;

	angleval = ent->v.angles[YAW] * M_PI*2 / 360; // QVR
	sinval = sin(angleval);
	cosval = cos(angleval);

	for (i=0 ; i<MAX_FORWARD ; i++)
	{
		top[0] = ent->v.origin[0] + cosval*(i+3)*12; // QVR
		top[1] = ent->v.origin[1] + sinval*(i+3)*12; // QVR
		top[2] = ent->v.origin[2] + ent->v.view_ofs[2]; // QVR

		bottom[0] = top[0];
		bottom[1] = top[1];
		bottom[2] = top[2] - 160;

		tr = SV_Move (top, vec3_origin, vec3_origin, bottom, 1, ent); // QVR
		if (tr.allsolid)
			return;	// looking at a wall, leave ideal the way is was

		if (tr.fraction == 1)
			return;	// near a dropoff

		z[i] = top[2] + tr.fraction*(bottom[2]-top[2]);
	}

	dir = 0;
	steps = 0;
	for (j=1 ; j<i ; j++)
	{
		step = z[j] - z[j-1];
		if (step > -ON_EPSILON && step < ON_EPSILON)
			continue;

		if (dir && ( step-dir > ON_EPSILON || step-dir < -ON_EPSILON ) )
			return;		// mixed changes

		steps++;
		dir = step;
	}

	if (!dir)
	{
		ent->v.idealpitch = 0; // QVR
		return;
	}

	if (steps < 2)
		return;
	ent->v.idealpitch = -dir * sv_idealpitchscale.value; // QVR
}


/*
==================
SV_UserFriction

==================
*/
void SV_UserFriction (void)
{
	float	*vel;
	float	speed, newspeed, control;
	// QVR: was vec3_t start, stop; trace_t trace (the edge test: VR_HullOverDropoff)
	float	friction;

	vel = velocity;

	speed = sqrt(vel[0]*vel[0] +vel[1]*vel[1]);
	if (!speed)
		return;

// if the leading edge is over a dropoff, increase friction
	if (VR_HullOverDropoff (sv_player, origin, vel, speed)) // QVR: from the narrow box's edge, floor under a point in solid (vr_hull_edge_probe)
		friction = sv_friction.value*sv_edgefriction.value;
	else
		friction = sv_friction.value;

// apply friction
	control = speed < sv_stopspeed.value ? sv_stopspeed.value : speed;
	newspeed = speed - host_frametime*control*friction;

	if (newspeed < 0)
		newspeed = 0;
	newspeed /= speed;

	vel[0] = vel[0] * newspeed;
	vel[1] = vel[1] * newspeed;
	vel[2] = vel[2] * newspeed;
}

/*
==============
SV_Accelerate
==============
*/
#include "vr/vr_movement_settings.h" // QVR: movement tuning shared with prediction
void SV_Accelerate (float wishspeed, const vec3_t wishdir)
{
	int			i;
	float		addspeed, accelspeed, currentspeed;

	currentspeed = DotProduct (velocity, wishdir);
	addspeed = wishspeed - currentspeed;
	if (addspeed <= 0)
		return;
	accelspeed = sv_accelerate.value*host_frametime*wishspeed;
	if (accelspeed > addspeed)
		accelspeed = addspeed;

	for (i=0 ; i<3 ; i++)
		velocity[i] += accelspeed*wishdir[i];
}

void SV_AirAccelerate (float wishspeed, vec3_t wishveloc)
{
	int			i;
	float		addspeed, wishspd, accelspeed, currentspeed;

	wishspd = VectorNormalize (wishveloc);
	if (wishspd > 30)
		wishspd = 30;
	currentspeed = DotProduct (velocity, wishveloc);
	addspeed = wishspd - currentspeed;
	if (addspeed <= 0)
		return;
//	accelspeed = sv_accelerate.value * host_frametime;
	accelspeed = sv_accelerate.value*wishspeed * host_frametime;
	if (accelspeed > addspeed)
		accelspeed = addspeed;

	for (i=0 ; i<3 ; i++)
		velocity[i] += accelspeed*wishveloc[i];
}


void DropPunchAngle (void)
{
	float	len;

	len = VectorNormalize (sv_player->v.punchangle);

	len -= 10*host_frametime;
	if (len < 0)
		len = 0;
	VectorScale (sv_player->v.punchangle, len, sv_player->v.punchangle);
}

/*
===================
SV_WaterMove

===================
*/
void SV_WaterMove (void)
{
	int		i;
	vec3_t	wishvel;
	float	speed, newspeed, wishspeed, addspeed, accelspeed;

//
// user intentions
//
	AngleVectors (VR_MoveAngles (sv_player, sv_player->v.v_angle), forward, right, up); // QVR

	for (i=0 ; i<3 ; i++)
		wishvel[i] = forward[i]*cmd.forwardmove + right[i]*cmd.sidemove;

	if (!cmd.forwardmove && !cmd.sidemove && !cmd.upmove)
		wishvel[2] -= 60;		// drift towards bottom
	else
		wishvel[2] += cmd.upmove;

	wishspeed = VectorLength(wishvel);
	float carrymax = sv_maxspeed.value * VR_CarryMoveScale (sv_player); // QVR: cap sprint/diagonal carry speed too
	if (wishspeed > carrymax)
	{
		VectorScale (wishvel, carrymax/wishspeed, wishvel); // QVR: was sv_maxspeed.value (carrymax, above)
		wishspeed = carrymax; // QVR
	}
	wishspeed *= 0.7;

//
// water friction
//
	speed = VectorLength (velocity);
	if (speed)
	{
		newspeed = speed - host_frametime * speed * sv_friction.value;
		if (newspeed < 0)
			newspeed = 0;
		VectorScale (velocity, newspeed/speed, velocity);
	}
	else
		newspeed = 0;

//
// water acceleration
//
	if (!wishspeed)
		return;

	addspeed = wishspeed - newspeed;
	if (addspeed <= 0)
		return;

	VectorNormalize (wishvel);
	accelspeed = sv_accelerate.value * wishspeed * host_frametime;
	if (accelspeed > addspeed)
		accelspeed = addspeed;

	for (i=0 ; i<3 ; i++)
		velocity[i] += accelspeed * wishvel[i];
}

void SV_WaterJump (void)
{
	if (qcvm->time > sv_player->v.teleport_time
	|| !sv_player->v.waterlevel)
	{
		sv_player->v.flags = (int)sv_player->v.flags & ~FL_WATERJUMP;
		sv_player->v.teleport_time = 0;
	}
	sv_player->v.velocity[0] = sv_player->v.movedir[0];
	sv_player->v.velocity[1] = sv_player->v.movedir[1];
}

/*
===================
SV_NoclipMove -- johnfitz

new, alternate noclip. old noclip is still handled in SV_AirMove
===================
*/
void SV_NoclipMove (void)
{
	// QVR BEGIN: a headset's flies as its stick walks
	vec3_t	level;

	if (VR_NoclipAngles (sv_player, level)) // QVR: a headset's flies as its stick walks (the head's yaw), up by upmove
		AngleVectors (level, forward, right, up);
	else
		AngleVectors (sv_player->v.v_angle, forward, right, up);
	// QVR END

	velocity[0] = forward[0]*cmd.forwardmove + right[0]*cmd.sidemove;
	velocity[1] = forward[1]*cmd.forwardmove + right[1]*cmd.sidemove;
	velocity[2] = forward[2]*cmd.forwardmove + right[2]*cmd.sidemove;
	velocity[2] += cmd.upmove*2; //doubled to match running speed

	if (VectorLength (velocity) > sv_maxspeed.value)
	{
		VectorNormalize (velocity);
		VectorScale (velocity, sv_maxspeed.value, velocity);
	}
}

/*
===================
SV_AirMove
===================
*/
void SV_AirMove (void)
{
	int			i;
	vec3_t		wishvel, wishdir;
	float		wishspeed;
	float		fmove, smove;
	float		maxspeed; // QVR

	// QVR BEGIN: the head steers. Walking takes its yaw alone: pitched, forward's level part shrank (320 asked at 320 the most:
	// looking 30 degrees down ran 277) and a diagonal turned towards the side; rolled, the side tilted. Flying, it all counts.
	{
		const float *steer = VR_MoveAngles (sv_player, sv_player->v.angles);
		vec3_t steerangles;
		VectorCopy (steer, steerangles);
		if ((int)sv_player->v.movetype == MOVETYPE_WALK)
			steerangles[PITCH] = steerangles[ROLL] = 0.f;
		AngleVectors (steerangles, forward, right, up);
	}
	// QVR END

	fmove = cmd.forwardmove;
	smove = cmd.sidemove;

// hack to not let you back into teleporter
	if (qcvm->time < sv_player->v.teleport_time && fmove < 0)
		fmove = 0;

	for (i=0 ; i<3 ; i++)
		wishvel[i] = forward[i]*fmove + right[i]*smove;

	if ( (int)sv_player->v.movetype != MOVETYPE_WALK)
		wishvel[2] = cmd.upmove;
	else
		wishvel[2] = 0;

	VectorCopy (wishvel, wishdir);
	wishspeed = VectorNormalize(wishdir);
	// QVR BEGIN: tired, carrying, heavy or crouched, slower (vr_stamina_speed); straight at a live enemy near, slower
	maxspeed = sv_maxspeed.value;
	if (sv_player->v.movetype != MOVETYPE_NOCLIP)
	{
		maxspeed *= VR_StaminaSpeedScale (sv_player) * VR_CarryMoveScale (sv_player) * VR_HeavyMoveScale (sv_player);
		maxspeed = VR_CrouchSpeedMax (sv_player, maxspeed); // QVR: crouched, slower, under the stealth AI's footsteps
		{ // QVR: a headset's real crouch slows every speed asked, the walk too (armsprint3; vr_crouch_speed_scale)
			const float crouchstick = VR_CrouchStickScale (sv_player);
			VectorScale (wishvel, crouchstick, wishvel);
			wishspeed *= crouchstick;
		}
	}
	if (wishspeed > maxspeed)
	{
		VectorScale (wishvel, maxspeed/wishspeed, wishvel);
		wishspeed = maxspeed;
	}
	if (sv_player->v.movetype == MOVETYPE_WALK) // straight at a live enemy near it, slower (vr_closequarters)
	{
		VR_CloseQuartersMove (sv_player, wishvel);
		VR_WallJumpWish (sv_player, wishvel); // just after a wall jump: no steering back into the wall (walljump3)
		VectorCopy (wishvel, wishdir);
		wishspeed = VectorNormalize (wishdir);
	}
	// QVR END

	if ( sv_player->v.movetype == MOVETYPE_NOCLIP)
	{	// noclip
		VectorCopy (wishvel, velocity);
	}
	else if (VR_SlideMove (sv_player, onground != 0, wishdir, wishspeed, velocity))
	{	// QVR: a slide (vr/vr_slide.cpp; flatscreen or vr_slide): its own friction and slope, no walk
	}
	else if ( onground )
	{
		SV_UserFriction ();
		SV_Accelerate (wishspeed, wishdir);
	}
	else
	{	// not on ground, so little effect on velocity
		SV_AirAccelerate (wishspeed, wishvel);
	}
}

/*
===================
SV_ClientThink

the move fields specify an intended velocity in pix/sec
the angle fields specify an exact angular motion in degrees
===================
*/
void SV_ClientThink (void)
{
	vec3_t		v_angle;

	if (sv_player->v.movetype == MOVETYPE_NONE)
		return;

	onground = (int)sv_player->v.flags & FL_ONGROUND;

	origin = sv_player->v.origin;
	velocity = sv_player->v.velocity;

	DropPunchAngle ();

//
// if dead, behave differently
//
	if (VR_SV_LiesDead (sv_player)) // QVR: a co-op arena's fallen player flies a camera (vr/vr_fallencam.hpp)
		return;

//
// angles
// show 1/3 the pitch angle and all the roll angle
	cmd = host_client->cmd;
	angles = sv_player->v.angles;

	VectorAdd (sv_player->v.v_angle, sv_player->v.punchangle, v_angle);
	// QVR: Quake's default model lean for every player, independent of the host's camera settings.
	angles[ROLL] = Movement_Roll (sv_player->v.angles, sv_player->v.velocity, 2.f, 200.f)*4;
	if (!sv_player->v.fixangle)
	{
		angles[PITCH] = -v_angle[PITCH]/3;
		angles[YAW] = v_angle[YAW];
	}

	if (VR_PredictThink (sv_player)) // QVR: a remote client's walk runs his moves one by one in the physics (vr/vr_predict.cpp, B8)
		return;

	if ( (int)sv_player->v.flags & FL_WATERJUMP )
	{
		SV_WaterJump ();
		VR_ClassicWallJump (sv_player, onground != 0); // QVR: none out of the water, the jump key followed (walljump3)
		return;
	}
//
// walk
//
	//johnfitz -- alternate noclip
	if (sv_player->v.movetype == MOVETYPE_NOCLIP && sv_altnoclip.value)
		SV_NoclipMove ();
	else if (sv_player->v.waterlevel >= 2 && sv_player->v.movetype != MOVETYPE_NOCLIP)
	{
		float scale = VR_WaterStickScale (sv_player, true) * VR_CarryMoveScale (sv_player); // QVR: swimming: the stick slowed, strokes
		cmd.forwardmove *= scale; cmd.sidemove *= scale; cmd.upmove *= scale; // QVR
		SV_WaterMove ();
		VR_AfterWaterMove (sv_player, cmd.forwardmove, cmd.sidemove, cmd.upmove); // QVR
		VR_ClassicWallJump (sv_player, onground != 0); // QVR: none swimming, the jump key followed (walljump3)
	}
	else
	{
		float scale = VR_WaterStickScale (sv_player, false) * VR_CarryMoveScale (sv_player); // QVR: wading in shallow water
		cmd.forwardmove *= scale; cmd.sidemove *= scale; cmd.upmove *= scale; // QVR
		SV_AirMove ();
		VR_AfterCrawlMove (sv_player, cmd.forwardmove, cmd.sidemove); // QVR: lying down, the arms' crawl
		VR_ClassicWallJump (sv_player, onground != 0); // QVR: a wall jump (vr/vr_walljump.hpp; his moves run theirs)
	} // QVR
	//johnfitz
}


/*
===================
SV_ReadClientMove
===================
*/
void SV_ReadClientMove (usercmd_t *move)
{
	// QVR BEGIN: the move read into locals and run by VR_ApplyClientMove (below: pings, angles, buttons, impulse;
	// a remote client's QVR_CLC_MOVES run each through it too)
	int		i;
	vec3_t	angle;
	float	time;
	int		forward, side, up, bits;

// read ping time
	time = MSG_ReadFloat ();

// read current angles
	for (i=0 ; i<3 ; i++)
		//johnfitz -- 16-bit angles for PROTOCOL_FITZQUAKE
		if (sv.protocol == PROTOCOL_NETQUAKE)
			angle[i] = MSG_ReadAngle (sv.protocolflags);
		else
			angle[i] = MSG_ReadAngle16 (sv.protocolflags);
		//johnfitz

// read movement
	forward = MSG_ReadShort ();
	side = MSG_ReadShort ();
	up = MSG_ReadShort ();

// read buttons
	bits = MSG_ReadByte ();
	i = MSG_ReadByte ();

	(void) move; // (host_client->cmd: VR_ApplyClientMove's)
	VR_ApplyClientMove (host_client, time, angle, forward, side, up, bits, i);
	VR_ReadMoveExtras (host_client); // QVR
}

// QVR: a move's NetQuake part run on client `client` (SV_ReadClientMove's, split from its reading: vr/vr_netmove.cpp's
// moves run through it too)
void VR_ApplyClientMove (client_t *client, float time, const float *angle, int forward, int side, int up, int bits, int impulse)
{
	// QVR: (review A13) the move's time is the client's: a NaN or huge one clamped to 0..10 s (the status line's int)
	float	ping = qcvm->time - time;
	if (!(ping >= 0.f))
		ping = 0.f;
	else if (ping > 10.f)
		ping = 10.f;
	client->ping_times[client->num_pings%NUM_PING_TIMES] = ping;
	client->num_pings++;

	VectorCopy (angle, client->edict->v.v_angle);

	client->cmd.forwardmove = forward;
	client->cmd.sidemove = side;
	client->cmd.upmove = up;

	// QVR: every move since the server's last frame counts (a press and release between two frames was lost: the last
	// move won), the buttons ORed (MP_PLAN.md, B2)
	if (VR_MoveMerges (client))
		bits |= ((int)client->edict->v.button0 & 1) | (((int)client->edict->v.button2 & 1) << 1);
	client->edict->v.button0 = bits & 1;
	client->edict->v.button2 = (bits & 2)>>1;

	VR_QueueImpulse (client, impulse); // (two moves in a server frame, each with one: the second took the first's place)
	// QVR END
}

/*
===================
SV_ReadClientMessage

Returns false if the client should be killed
===================
*/
qboolean SV_ReadClientMessage (void)
{
	int		ret;
	int		ccmd;
	const char	*s;

	do
	{
nextmsg:
		// QVR: (B20) a remote client's datagrams overtaken on the way still read, for their moves alone
		if (host_client->netconnection)
			NET_AcceptStale (host_client->netconnection, VR_AcceptsStaleMoves (host_client));
		ret = NET_GetMessage (host_client->netconnection);
		if (ret == -1)
		{
			Sys_Printf ("SV_ReadClientMessage: NET_GetMessage failed\n");
			return false;
		}
		if (!ret)
			return true;

		MSG_BeginReading ();

		// QVR BEGIN: (B20) only its QVR_CLC_MOVES (idempotent by their numbers: the moves a newer one's...
		if (net_stalemessage)
		{
			// QVR: (B20) only its QVR_CLC_MOVES (idempotent by their numbers: the moves a newer one's repeats no longer
			// carried fill the move buffer's gap); anything else in it, or a malformed one, dropped as NetQuake did
			if (MSG_ReadChar () == QVR_CLC_MOVES)
				VR_ReadStaleQvrMoves (host_client);
			goto nextmsg;
		}
		// QVR END

		while (1)
		{
			if (!host_client->active)
				return false;	// a command caused an error

			if (msg_badread)
			{
				Sys_Printf ("SV_ReadClientMessage: badread\n");
				return false;
			}

			ccmd = MSG_ReadChar ();

			switch (ccmd)
			{
			case -1:
				goto nextmsg;		// end of message

			default:
				Sys_Printf ("SV_ReadClientMessage: unknown command char\n");
				return false;

			case clc_nop:
//				Sys_Printf ("clc_nop\n");
				break;

			case clc_stringcmd:
				s = MSG_ReadString ();
				if (q_strncasecmp(s, "spawn", 5) && q_strncasecmp(s, "begin", 5) && q_strncasecmp(s, "prespawn", 8) && qcvm->extfuncs.SV_ParseClientCommand)
				{	//the spawn/begin/prespawn are because of numerous mods that disobey the rules.
					//at a minimum, we must be able to join the server, so that we can see any sprints/bprints (because dprint sucks, yes there's proper ways to deal with this, but moders don't always know them).
					client_t *ohc = host_client;
					qboolean checked = GetBit (qcvm_priv->checked_ext, KRIMZON_SV_PARSECLIENTCOMMAND); // QVR: progs_private.h
					// disable warnings for KRIMZON_SV_PARSECLIENTCOMMAND temporarily
					// by marking the extension as checked and advertised
					SetBit (qcvm_priv->checked_ext, KRIMZON_SV_PARSECLIENTCOMMAND); // QVR: progs_private.h
					SetBit (qcvm_priv->advertised_ext, KRIMZON_SV_PARSECLIENTCOMMAND);
					G_INT(OFS_PARM0) = PR_SetEngineString(s);
					pr_global_struct->time = qcvm->time;
					pr_global_struct->self = EDICT_TO_PROG(host_client->edict);
					PR_ExecuteProgram(qcvm->extfuncs.SV_ParseClientCommand);
					// re-enable warnings
					ClearBit (qcvm_priv->advertised_ext, KRIMZON_SV_PARSECLIENTCOMMAND); // QVR: progs_private.h
					if (!checked)
						ClearBit (qcvm_priv->checked_ext, KRIMZON_SV_PARSECLIENTCOMMAND); // QVR: progs_private.h
					host_client = ohc;
					break;
				}
				ret = 0;
				if (q_strncasecmp(s, "status", 6) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "god", 3) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "infstamina", 10) == 0)
					ret = 1; // QVR: infinite stamina, god's rules (host_cmd.c)
				else if (q_strncasecmp(s, "notarget", 8) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "fly", 3) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "name", 4) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "noclip", 6) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "setpos", 6) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "say", 3) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "say_team", 8) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "tell", 4) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "color", 5) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "kill", 4) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "pause", 5) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "spawn", 5) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "begin", 5) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "prespawn", 8) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "kick", 4) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "ping", 4) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "give", 4) == 0)
					ret = 1;
				else if (q_strncasecmp(s, "ban", 3) == 0)
					ret = 1;
				// QVR BEGIN: Debug > Cheats and Recording's (vr_cheats.cpp: not in deathmatch)
				else if (q_strncasecmp(s, "vr_scene_clean", 14) == 0 || q_strncasecmp(s, "vr_scene_count", 14) == 0)
					ret = 1; // QVR: Debug > Cheats and Recording's (vr_cheats.cpp: not in deathmatch)
				else if (q_strncasecmp(s, "vr_nav_follow_ask ", 18) == 0)
					ret = 1; // QVR: vr_nav_follow, the debug autopilot after another player (vr_navfollow.cpp: not in deathmatch)
				else if (q_strncasecmp(s, "vr_wheel_pick ", 14) == 0)
					ret = 1; // QVR: the headset's weapon wheel's pick: a holster's weapon into a hand (vr_weaponwheel.cpp, QC VR_Wheel_Pick)
				else if (q_strncasecmp(s, "vr_melee_do ", 12) == 0)
					ret = 1; // QVR: the melee practice room's panel: Spawn Enemy, Clear, Refill Health (vr_meleeroom.cpp: not in deathmatch)
				else if (q_strncasecmp(s, "vr_nav_botpaths ", 16) == 0)
					ret = 1; // QVR: the bots' navmesh paths sent him for his vr_nav_debug (vr_navfollow.cpp)
				else if (q_strncasecmp(s, "vr_meleearcs_want ", 18) == 0)
					ret = 1; // QVR: Show Melee Arcs' armed swings sent him for his vr_enemy_melee_arc_show (vr_meleeshow.cpp)
				else if (q_strncasecmp(s, "vr_avatarcal ", 13) == 0)
					ret = 1; // QVR: the player's avatar calibration, kept and passed on (vr_mpavatar.cpp)
				else if (q_strncasecmp(s, "vr_voicechat_listen ", 20) == 0)
					ret = 1; // QVR: the voices he muted and his voice chat off: the relay skips them for him (vr_voicerelay.cpp)
				else if (q_strncasecmp(s, "vr_hue ", 7) == 0)
					ret = 1; // QVR: splitmenu2: the player's Player Effects Hue, sent with the colour table (vr_playercolour.cpp)
				else if (q_strncasecmp(s, "vr_scheme ", 10) == 0)
					ret = 1; // QVR: nameicons: the player's control scheme, sent with the colour table (vr_playerscheme.cpp)
				else if (q_strncasecmp(s, "vr_prefs ", 9) == 0)
					ret = 1; // QVR: the player's per-player preferences, kept for his slot (vr_clientprefs.cpp)
				else if (q_strncasecmp(s, "vr_rig ", 7) == 0)
					ret = 1; // QVR: the player's fists as his client poses them (vr_clientprefs.cpp)
				else if (q_strncasecmp(s, "vr_legfit ", 10) == 0)
					ret = 1; // QVR: the player's tracked leg calibration (vr_clientprefs.cpp)
				else if (q_strncasecmp(s, "vr_rigframe ", 12) == 0)
					ret = 1; // QVR: the player's palm frames as his client measures them (vr_clientprefs.cpp)
				else if (q_strncasecmp(s, "vr_heldpose ", 12) == 0)
					ret = 1; // QVR: the player's held weapons' drawn pose as his client draws them (vr_heldpose.cpp)
				else if (q_strncasecmp(s, "vr_grabspot ", 12) == 0)
					ret = 1; // QVR: the hotspot of a weapon lying about his empty hand is near (vr_heldpose.cpp, B3f)
				else if (q_strncasecmp(s, "vr_magpoll ", 11) == 0)
					ret = 1; // QVR: his magnetic holsters' presses (vr_heldpose.cpp, B3f)
				else if (q_strncasecmp(s, "vr_lagcomp_shot ", 16) == 0)
					ret = 1; // QVR: a test shot, judged and reported, nothing hurt (vr_lagcomp.cpp, B8b)
				else if (q_strncasecmp(s, "vr_lagcomp_punch ", 17) == 0)
					ret = 1; // QVR: a test punch, the same (B8c)
				else if (q_strcasecmp(s, "vr_mapcheck_ask") == 0)
					ret = 1; // QVR: a joining client asks for the map files' hashes (vr_mapcheck.cpp)
				else if (q_strcasecmp(s, "vr_ladder_replica") == 0)
					ret = 1; // QVR: remote ladder pose updates
				else if (q_strcasecmp(s, "vr_aim_replica") == 0)
					ret = 1; // QVR: subscribe to the portal geometry and its trigger changes
				else if (q_strcasecmp(s, "vr_geomod_replica") == 0)
					ret = 1; // QVR: a joining client replays the carved world's edits (vr_geomod_net.cpp)
				else if (q_strncasecmp(s, "vr_geomod_resend ", 17) == 0)
					ret = 1; // QVR: ... and asks for an edit's pieces as they are (its replay came out otherwise)
				else if (q_strncasecmp(s, "vr_geomod_room ", 15) == 0)
					ret = 1; // QVR: ... and says how many of its pieces it has room for
				else if (q_strcasecmp(s, "vr_map_labels") == 0)
					ret = 1; // QVR: per-map setup screens and toolgun labels
				else if (q_strcasecmp(s, "vr_flail_view") == 0)
					ret = 1; // QVR: opt in to this connection's held flail samples
				else if (q_strncasecmp(s, "vr_toolact ", 11) == 0)
					ret = 1; // QVR: a toolgun action, served for him (holding the toolgun) or refused (vr_toolact.cpp, toolsync)

				if (ret == 1 && !VR_ClientCommandBudget (s))
					ret = 2; // QVR: over his commands' budget (vr_server.cpp): dropped, the message read on
				// QVR END
				if (ret == 1)
					SV_RunClientCommand (host_client, s); // QVR: client origin
				else if (ret == 0) // QVR: was else (ret 2: dropped quietly, above)
					Con_DPrintf("%s tried to %s\n", host_client->name, s);
				break;

			case clc_disconnect:
			//	Sys_Printf ("SV_ReadClientMessage: client disconnected\n");
				return false;

			case clc_move:
				SV_ReadClientMove (&host_client->cmd);
				break;

			// QVR BEGIN: private player snapshots and voice frames
			case QVR_CLC_PLAYER_SAVE:
				if (!VR_ReadPlayerSave ((int)(host_client - svs.clients), host_client->spawned))
					return false;
				break;

			case QVR_CLC_VOICE: // QVR: a client's voice frames (vr/vr_voicerelay.cpp, B10v)
				if (!VR_ReadVoice (host_client))
				{
					Sys_Printf ("SV_ReadClientMessage: a malformed QVR_CLC_VOICE\n");
					return false;
				}
				break;

			case QVR_CLC_MOVES: // QVR: a remote client's moves, quantized deltas with repeats (vr/vr_netmove.cpp)
				if (!VR_ReadQvrMoves (host_client))
				{
					Sys_Printf ("SV_ReadClientMessage: a malformed QVR_CLC_MOVES\n");
					return false;
				}
				break;
			// QVR END
			}
		}
	} while (ret == 1);

	return true;
}


/*
==================
SV_RunClients
==================
*/
void SV_RunClients (void)
{
	int				i;

	for (i=0, host_client = svs.clients ; i<svs.maxclients ; i++, host_client++)
	{
		if (!host_client->active)
			continue;

		sv_player = host_client->edict;
		VR_PredictBeginRead (host_client); // QVR: his moves queue as they are read (vr/vr_predict.cpp, B8)

		if (!SV_ReadClientMessage ())
		{
			SV_DropClient (false);	// client misbehaved...
			continue;
		}
		VR_RunBufferedMoves (host_client); // QVR: his moves one a tick, in order, as they were kept (vr/vr_netmove.cpp, B19)

		if (!host_client->spawned)
		{
		// clear client movement until a new packet is received
			memset (&host_client->cmd, 0, sizeof(host_client->cmd));
			VR_ClearImpulses (host_client); // QVR
			continue;
		}
		VR_LockstepRunMove (host_client); // QVR: the harness's lockstep: a stepping frame's one move of his, by number (B14b)

		VR_GiveImpulse (host_client); // QVR: the oldest impulse waiting, once the game code has taken the last one

// always pause in single player if in console or menus
// QVR: unless the game runs on under the menu (live preview): his moves (0 there: VR_AdjustMove) still think, so his
// friction stops him; without it the world moved him on at his last walking speed
		if (!sv.paused && !VR_LockstepHolds () && VR_HostAllowsInput (svs.maxclients > 1)) // QVR: the runtime's menu pauses; the harness's lockstep holds; splitscreen's menus (scr_splitpause)
			SV_ClientThink ();
	}
}


// QVR BEGIN: legacy handlers use host_client. Scope it to the sender, including nested QC commands.
void SV_RunClientCommand (client_t *sender, const char *text)
{
	const char *refused;
	client_t *previous = host_client;
	host_client = sender;
	if (!Cmd_FromClient (text, &refused) || refused)
	{
		Con_DPrintf ("%s tried to %s\n", sender->name, text);
		if (refused)
			SV_ClientPrintf ("%s: refused, only the server's console may\n", refused);
	}
	host_client = previous;
}
// QVR END
