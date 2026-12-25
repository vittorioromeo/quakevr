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
// host.c -- coordinates spawning and killing of local servers

// Process-wide clock, launch parameters and settings used on both sides.
// The host still registers the cvars and is the sole driver of the clock.
#include "host.h"
#include "q_devstats.h"
#include "common.h" // va
#include "vr/vr_game_settings.h"

quakeparms_t *host_parms;

qboolean	host_initialized;		// true if into command execution

double		host_frametime;
double		host_rawframetime;
double		realtime;				// without any filtering or bounding

int		host_framecount;

byte		*host_colormap;
double	host_netinterval; // QVR: double (a float's 1/72 is a little over it: an exact 1/72 s frame never reached it)
// QVR: the server's fixed tick (archive/ROUND21.md, "Server tick rate"): 1 runs the server in ticks of host_netinterval (1/72
// s) at any frame rate, the leftover time carried, several ticks in a frame that's behind; 0 the old way (a server
// frame once 1/72 s had built up, given all of it: half the headset's rate at 72, 80, 90 or 144 Hz).
cvar_t	host_fixedtick = {"host_fixedtick", "1", CVAR_NONE};
cvar_t	host_maxfps = {"host_maxfps", "250", CVAR_ARCHIVE}; //johnfitz
cvar_t	host_timescale = {"host_timescale", "0", CVAR_NONE}; //johnfitz
cvar_t	max_edicts = {"max_edicts", "16384", CVAR_NONE}; //johnfitz //ericw -- changed from 2048 to 8192, removed CVAR_ARCHIVE
cvar_t	developer = {"developer","0",CVAR_NONE};
cvar_t	map_checks = {"map_checks","0",CVAR_NONE};
cvar_t	fraglimit = {"fraglimit","0",CVAR_NOTIFY|CVAR_SERVERINFO};
cvar_t	timelimit = {"timelimit","0",CVAR_NOTIFY|CVAR_SERVERINFO};
cvar_t	teamplay = {"teamplay","0",CVAR_NOTIFY|CVAR_SERVERINFO};
cvar_t	skill = {"skill","1",CVAR_NONE};			// 0 - 3

// QVR: what the scoreboards, the level bar, the window's title and the server's status line call it
const char *Host_SkillName (int level)
{
	switch (level)
	{
	case 0: return "Easy";
	case 1: return "Normal";
	case 2: return "Hard";
	case 3: return "Nightmare";
	default: return va ("%d", level);
	}
}

cvar_t	deathmatch = {"deathmatch","0",CVAR_NONE};	// 0, 1, or 2
cvar_t	coop = {"coop","0",CVAR_NONE};			// 0 or 1
cvar_t devstats = {"devstats","0",CVAR_NONE}; //johnfitz -- track developer statistics that vary every frame
devstats_t dev_stats, dev_peakstats;
overflowtimes_t dev_overflows; //this stores the last time overflow messages were displayed, not the last time overflows occured

// Movement prediction and the server use the same registered defaults.
#include "vr/vr_movement_settings.h"
cvar_t	sv_maxspeed = {"sv_maxspeed", "320", CVAR_NOTIFY|CVAR_SERVERINFO};
cvar_t	sv_accelerate = {"sv_accelerate", "10", CVAR_NONE};
cvar_t	sv_friction = {"sv_friction","4",CVAR_NOTIFY|CVAR_SERVERINFO};
cvar_t	sv_stopspeed = {"sv_stopspeed","100",CVAR_NONE};
cvar_t	sv_gravity = {"sv_gravity","800",CVAR_NOTIFY|CVAR_SERVERINFO};
