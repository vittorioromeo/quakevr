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
// Scheduled autosaves are evaluated on the server VM after sending client messages.
#include "q_stdinc.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "host.h"
#include "vr/vr_game_settings.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_content.h"
#include "vr/vr_host_status.h" // QVR: VR_ArenaNoSave

extern cvar_t sv_autosave, sv_autosave_interval;

#include "vr/iw/host_autosave.c"

void SV_CheckAutosave (void)
{
	float health_change, speed, elapsed, score;
	char autosavename[MAX_QPATH];

	if (svs.maxclients > 1) // QVR: coop's, at each level's start (MP_PLAN.md B4b)
	{
		Host_CheckCoopAutosave ();
		return;
	}

	if (!sv_autosave.value || sv_autosave_interval.value <= 0.f || svs.maxclients != 1)
		return;
	// A tick can run before the first connection or after a disconnect. Never reuse
	// the last player that happened to run a command.
	const client_t *solo = svs.clients;
	edict_t *player = solo ? solo->edict : NULL;
	if (!player || !solo->active || !solo->spawned || player->v.health <= 0.f || VR_ServerIntermission ())
		return;

	if (!VR_AutosaveAllowed (sv.name)) // QVR: none on Quake VR's own maps (the hub, the tutorial...: vr_continue.cpp)
		return;
	if (VR_RunIronman () || VR_ArenaNoSave ()) // QVR: none in an Ironman run or an arena (its saves are refused: vr_runsetup.cpp)
		return;
	// QVR: none in Setup's preparation (-prepare, vr_prepare.cpp): it loads the newer campaigns' start maps, and their
	// level-start autosaves made Continue offer a game the player never played.
	if (COM_PrepareRun ()) // (-preparerelight alone too)
		return;

	// Track new secrets
	if (pr_global_struct->found_secrets != sv.autosave.prev_secrets)
	{
		sv.autosave.prev_secrets = pr_global_struct->found_secrets;
		sv.autosave.secret_boost = 1.f;
	}
	else
		sv.autosave.secret_boost = q_max (0.f, sv.autosave.secret_boost - host_frametime / 1.5f);

	// Track health changes
	if (!sv.autosave.prev_health)
		sv.autosave.prev_health = player->v.health;
	health_change = player->v.health - sv.autosave.prev_health;
	if (health_change < 0.f)
		if (health_change < -3.f || player->v.health < 100.f || player->v.watertype == CONTENTS_SLIME || player->v.watertype == CONTENTS_LAVA)
			sv.autosave.hurt_time = qcvm->time;
	sv.autosave.prev_health = player->v.health;

	// Track attacking
	if (player->v.button0)
		sv.autosave.shoot_time = qcvm->time;

	// Time spent with cheats active doesn't count
	if (player->v.movetype == MOVETYPE_NOCLIP || (int)player->v.flags & (FL_GODMODE|FL_NOTARGET))
	{
		sv.autosave.cheat += host_frametime;
		return;
	}

	// One save at level start, after the player has spawned and the world has settled.
	// It waits until it is safe (Host_AutosaveWait: an ambush at the level's start), nothing else saved meanwhile.
	if (!sv.autosave.level_started && qcvm->time >= 2.5)
	{
		if (!Cvar_VariableValue ("vr_autosave_level_start"))
			sv.autosave.level_started = true;
		else
		{
			if (Host_AutosaveWait (player))
				return;
			sv.autosave.level_started = true;
			VR_AutosaveName (sv.name, autosavename, sizeof (autosavename));
			sv.autosave.time = qcvm->time;
			sv.autosave.cheat = 0;
			Cbuf_InsertText (va ("save %s 0 rotate\n", Cmd_Quote (autosavename))); // (next, before any queued command)
			return;
		}
	}

	// Don't save if the player has been hurt recently
	if (qcvm->time - sv.autosave.hurt_time < 3.f)
		return;

	// Don't save if the player has fired recently
	if (qcvm->time - sv.autosave.shoot_time < 3.f)
		return;

	// Only save when the player slows down a bit
	speed = VectorLength (player->v.velocity);
	if (speed > 100.f)
		return;

	// Copper's func_void holds the player at the bottom for a bit before inflicting damage,
	// so we can't assume it's safe to save just because we're no longer falling
	if ((int)player->v.movetype == MOVETYPE_NONE)
		return;

	// Don't save too often
	elapsed = qcvm->time - sv.autosave.time - sv.autosave.cheat;
	if (elapsed < 3.f)
		return;

	// Compute a normalized autosave score

	// Base value is the fraction of the autosave interval already passed
	score = elapsed / sv_autosave_interval.value;
	// Scale down the score if health + armor is below 100 (save less often with lower health)
	score *= q_min (100.f, (player->v.health + player->v.armortype * player->v.armorvalue)) / 100.f;
	// Boost the score right after picking up health
	score += q_max (0.f, health_change) / 100.f;
	// Lower score a bit based on speed (favor standing still/slowing down)
	score -= (speed / 100.f) * 0.25f;
	// Boost the score after finding a secret
	score += sv.autosave.secret_boost * 0.25f;
	// Boost the score after teleporting
	score += CLAMP (0.f, 1.f - (qcvm->time - player->v.teleport_time) / 1.5f, 1.f) * 0.5f;

	// Only save if the score is high enough
	if (score < 1.f)
		return;

	if (Host_AutosaveWait (player))
		return;

	sv.autosave.time = qcvm->time;
	sv.autosave.cheat = 0;
	VR_AutosaveName (sv.name, autosavename, sizeof (autosavename)); // QVR: autosave/<folder>~<map> for the other campaigns, <package>~<map> for a map package
	Cbuf_AddText (va ("save %s 0 rotate\n", Cmd_Quote (autosavename))); // QVR: rotate: the older ones kept (vr_autosave_slots)
}
