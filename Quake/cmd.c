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
// cmd.c -- Quake script command processing module

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_version.h"
#include "q_defs.h"
#include <string.h>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "host_local.h"
#include "console.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_tracy.h" // QVR: profiling scopes (compiled out of normal builds)
#include "vr/vr_api_host.h"
#include "vr/vr_api_config.h"
#include "vr/vr_api_runtime.h" // QVR: VR_StepSlowCommand (the start-up trace)
#include "cvar_type.h"
// QVR END

// QVR: declared in cmd.h

#define	MAX_ALIAS_NAME	32

#define CMDLINE_LENGTH 4096 //johnfitz -- mirrored in common.c (QVR: was 256: long -basedir paths cut the + commands)

typedef struct cmdalias_s
{
	struct cmdalias_s	*next;
	char	name[MAX_ALIAS_NAME];
	char	*value;
} cmdalias_t;

cmdalias_t	*cmd_alias;

// QVR BEGIN: the aliases and commands defined (vr_limits)
// QVR: the aliases and commands defined (vr_limits)
int Cmd_AliasCount (void)
{
	int n = 0;
	const cmdalias_t *a;
	for (a = cmd_alias; a; a = a->next)
		n++;
	return n;
}

// QVR END
qboolean	cmd_wait;

//=============================================================================

/*
============
Cmd_Wait_f

Causes execution of the remainder of the command buffer to be delayed until
next frame.  This allows commands like:
bind g "impulse 5 ; +attack ; wait ; -attack ; impulse 2"
============
*/
void Cmd_Wait_f (void)
{
	cmd_wait = true;
}

/*
===============
Cmd_CfgMarker_f
===============
*/
static qboolean in_cfg_exec = false;
// QVR BEGIN: the saved config was too large to run (Cmd_Exec_f)
qboolean config_not_loaded = false; // QVR: the saved config was too large to run (Cmd_Exec_f)
// QVR: text run once ahead of the command line's +commands, after the configs quake.rc runs (Cmd_StuffCmds_f): the
// Quest's vr_quest_check or first run's vr_standalone_preset 0 (host.c), which else ran after them all, after a +exec'd file's waits too (QUEST_OPTIMISATIONS.md 6zk)
const char *cmd_before_stuffcmds = NULL;
// QVR END
static void Cmd_CfgMarker_f (void)
{
	in_cfg_exec = false;
}

/*
=============================================================================

						COMMAND BUFFER

=============================================================================
*/

sizebuf_t	cmd_text;

// QVR BEGIN: the command buffer grows as needed (Cbuf_Reserve). It was a fixed 256 KiB, then 4 MiB:...
// QVR: the command buffer grows as needed (Cbuf_Reserve). It was a fixed 256 KiB, then 4 MiB: Quake VR's saved config
// passed 256 KiB (the per-weapon settings), and a config larger than the buffer was not run at all ("Cbuf_AddText:
// overflow"), every setting at its default, then saved so at quit. Cbuf_Execute reads from cbuf_start instead of moving
// the rest of the buffer down after every line (quadratic with a large config: 10,000 lines each moving ~130 KiB).
static int	cbuf_start;
cmdlimits_t	cmd_limits;

// QVR: splitscreen (docs/vr-port/SPLITSCREEN.md, phase 2): text runs as the seat that queued it. A key's bind queued by
// seat 1's controller must press seat 1's +forward, though the buffer runs later in the host frame. Where the queueing
// seat changes, the buffer gets a marker line ("_seat <n>", Cbuf_MarkSeat); Cbuf_Execute runs each line as the seat
// the last marker before it named (cbuf_headseat), and makes the seat that called it current again after. With one
// seat nothing is ever marked: the buffer is as it was.
static int	cbuf_headseat;	// seat-shared: the command buffer's own (the seat its next line runs as)
static int	cbuf_tailseat;	// seat-shared: the command buffer's own (the seat its last text runs as)

static void Cbuf_Seat_f (void)
{
	const host_local_t *seats = Host_LocalClient ();
	if (seats)
	{
		cbuf_headseat = CLAMP (0, Q_atoi (Cmd_Argv (1)), seats->count - 1);
		seats->selectSeat (cbuf_headseat);
	}
}

// QVR END
/*
============
Cbuf_Init
============
*/
void Cbuf_Init (void)
{
	// QVR BEGIN: a buffer Cbuf_Reserve grows (was SZ_Alloc of 1<<18 bytes, a fixed size)
	cmd_text.maxsize = 1<<20; // QVR: a buffer Cbuf_Reserve grows (was SZ_Alloc of 1<<18 bytes, a fixed size)
	cmd_text.cursize = 0;
	cmd_text.data = (byte *) VR_HeapMalloc (cmd_text.maxsize);
	if (!cmd_text.data)
		Sys_Error ("Cbuf_Init: out of memory");
	// QVR END
}

#include "vr/iw/cmd_cbuf.c" // QVR: the command buffer that grows (Cbuf_Reserve) and its seat markers (splitscreen) (moved out as it was)


/*
============
Cbuf_AddText

Adds command text at the end of the buffer
============
*/
void Cbuf_AddText (const char *text)
{
	int		l;

	l = Q_strlen (text);

	Cbuf_MarkSeat (); // QVR: splitscreen: run as the seat queueing it

	if (!Cbuf_Reserve (l)) // QVR: the buffer grows
	{
		// QVR: only out of memory (Cbuf_Reserve says so)
		return;
	}

	SZ_Write (&cmd_text, text, Q_strlen (text));
}
void Cbuf_AddTextLen (const char *text, int l)
{
	Cbuf_MarkSeat (); // QVR: splitscreen: run as the seat queueing it
	if (!Cbuf_Reserve (l)) // QVR: the buffer grows
	{
		// QVR: only out of memory (Cbuf_Reserve says so)
		return;
	}

	SZ_Write (&cmd_text, text, l);
}


#include "vr/iw/cmd_pending.c" // QVR: the text still to run (Cbuf_Pending, Cbuf_TailToFront: vr_mock_key, vr_waitquiton) (moved out as it was)

/*
============
Cbuf_InsertText

Adds command text immediately after the current command
Adds a \n to the text
FIXME: actually change the command buffer to do less copying
============
*/
void Cbuf_InsertText (const char *text)
{
	char	*temp;
	int		templen;
	int		head = cbuf_headseat, tailseat = cbuf_tailseat; // QVR: splitscreen (cbuf_headseat)

// copy off any commands still remaining in the exec buffer
	Cbuf_Compact (); // QVR: without the text already run
	templen = cmd_text.cursize;
	if (templen)
	{
		// QVR BEGIN: was Z_Malloc: a large remainder (a config) could exhaust the zone
		temp = (char *) VR_HeapMalloc (templen); // QVR: was Z_Malloc: a large remainder (a config) could exhaust the zone
		if (!temp)
		{
			Con_Printf ("\x02" "Cbuf_InsertText: out of memory\n");
			return;
		}
		// QVR END
		Q_memcpy (temp, cmd_text.data, templen);
		SZ_Clear (&cmd_text);
	}
	else
		temp = NULL;	// shut up compiler

// add the entire text of the file
	// QVR: splitscreen: inserted by another seat than the read position's, it runs as that seat (Cbuf_AddText marks
	// it), and the rest as before (a marker back)
	cbuf_tailseat = head;
	Cbuf_AddText (text);
	// QVR BEGIN: room for the rest (the buffer grows; out of memory, the rest is lost)
	if (!Cbuf_Reserve (1 + templen)) // QVR: room for the rest (the buffer grows; out of memory, the rest is lost)
	{
		VR_HeapFree (temp);
		return;
	}
	// QVR END
	SZ_Write (&cmd_text, "\n", 1);
	if (Cbuf_SeatAtEnd () != head) // QVR: (the text may hold markers of its own: Cbuf_TailToFront's)
		Cbuf_WriteSeat (head);
	cbuf_tailseat = templen ? tailseat : head; // QVR
// add the copied off data
	if (templen)
	{
		SZ_Write (&cmd_text, temp, templen);
		VR_HeapFree (temp); // QVR: was Z_Free (malloc'd)
	}
}

// QVR BEGIN: a name from outside in a command (cmd.h)
const char *Cmd_Quote (const char *text)
{
	char	name[512]; // (half of what va holds: the command has room for its closing quote and its line's end)
	size_t	n = 0;

	for (; *text && n < sizeof (name) - 1; text++)
		name[n++] = *text == '"' ? '\'' : (*text == '\n' || *text == '\r') ? ' ' : *text;
	name[n] = 0;
	return va ("\"%s\"", name);
}
// QVR END

//Spike: for renderer/server isolation
void Cbuf_Waited(void)
{
	cmd_wait = false;
}

/*
============
Cbuf_Execute

Spike: reworked 'wait' for renderer/server rate independance
============
*/
int cbuf_executing; // QVR: Cbuf_Execute's depth: a config's commands running (GL_WorldLiteCheck waits for their end; Host_Frame's abort resets it)

void Cbuf_Execute (void)
{
	int		i, len; // QVR: len
	char	*text;
	char	stackline[1024]; // QVR: a line of any length: here, or malloc'd
	char	*line;
	int		quotes, comment;
	const host_local_t *seats = Host_LocalClient (); // QVR: none on dedicated
	int		caller = seats ? seats->current () : 0; // QVR: splitscreen: current again after (cbuf_headseat)

	cbuf_executing++; // QVR
	while (cmd_text.cursize > cbuf_start && !cmd_wait) // QVR: from the read position (cbuf_start)
	{
		if (seats) seats->selectSeat (cbuf_headseat); // QVR: splitscreen: each line as the seat that queued it (a nested run may have left another current)

// find a \n or ; line break
		text = (char *)cmd_text.data + cbuf_start; // QVR
		len = cmd_text.cursize - cbuf_start;

		quotes = 0;
		comment = 0;
		for (i=0 ; i< len ; i++) // QVR: len
		{
			if (text[i] == '"')
				quotes++;
			if (text[i] == '/' && i + 1 < len && text[i + 1] == '/') // QVR: not past the text
				comment = true;
			if (!(quotes&1) && !comment && text[i] == ';')
				break;	// don't break if inside a quoted string
			if (text[i] == '\n')
				break;
		}

		// QVR BEGIN: any length (was cut at 1023 characters, silently: a long cvar value lost its end)
		// QVR: any length (was cut at 1023 characters, silently: a long cvar value lost its end)
		line = i < (int) sizeof (stackline) ? stackline : (char *) VR_HeapMalloc (i + 1);
		if (!line)
			Sys_Error ("Cbuf_Execute: out of memory for a %d-character command", i);
		memcpy (line, text, i);
		line[i] = 0;
		if (i > cmd_limits.longest_line)
			cmd_limits.longest_line = i;
		// QVR END

// delete the text from the command buffer (QVR: by moving the read position; Cbuf_Compact before any insertion)
// this is necessary because commands (exec, alias) can insert data at the
// beginning of the text buffer

		if (i == len) // QVR: len, cbuf_start
			cmd_text.cursize = cbuf_start = 0;
		else
			cbuf_start += i + 1; // QVR: the read position moves (was a memmove of the rest)

// execute the command line
		// QVR BEGIN: trace the command and attribute any menu to its initiating seat
		{
			double t0 = Sys_DoubleTime (); // QVR: the start-up trace notes a slow command (a config line's cost)
			Cmd_ExecuteString (line, src_command);
			VR_StepSlowCommand (line, Sys_DoubleTime () - t0); // QVR
		}
		if (seats) seats->menuOpened (); // QVR: splitopts: a menu this command opened is its seat's
		if (line != stackline) // QVR
			VR_HeapFree (line);
		// QVR END
	}
	// QVR BEGIN: the buffer read from cbuf_start, emptied once all of it ran
	cbuf_executing--; // QVR
	if (cbuf_start >= cmd_text.cursize) // QVR: all of it run
	{
		cmd_text.cursize = cbuf_start = 0;
		cbuf_headseat = cbuf_tailseat = 0; // QVR: splitscreen: empty, nothing marked
	}
	if (seats) seats->selectSeat (caller); // QVR
	// QVR END
}

/*
==============================================================================

						SCRIPT COMMANDS

==============================================================================
*/

/*
===============
Cmd_StuffCmds_f -- johnfitz -- rewritten to read the "cmdline" cvar, for use with dynamic mod loading

Adds command line parameters as script statements
Commands lead with a +, and continue until a - or another +
quake +prog jctest.qp +cmd amlev1
quake -nosound +cmd amlev1
===============
*/
void Cmd_StuffCmds_f (void)
{
	extern cvar_t cmdline;
	char	cmds[CMDLINE_LENGTH];
	int		i, j, plus;

	plus = false;	// On Unix, argv[0] is command name

	for (i = 0, j = 0; cmdline.string[i]; i++)
	{
		if (cmdline.string[i] == '+')
		{
			plus = true;
			if (j > 0)
			{
				cmds[j-1] = ';';
				cmds[j++] = ' ';
			}
		}
		else if (cmdline.string[i] == '-' &&
			(i==0 || cmdline.string[i-1] == ' ')) //johnfitz -- allow hypenated map names with +map
				plus = false;
		else if (plus)
			cmds[j++] = cmdline.string[i];
	}
	cmds[j] = 0;

	Cbuf_InsertText (cmds);
	// QVR BEGIN: ahead of them (inserted after: runs first), once
	if (cmd_before_stuffcmds) // QVR: ahead of them (inserted after: runs first), once
	{
		Cbuf_InsertText (cmd_before_stuffcmds);
		cmd_before_stuffcmds = NULL;
	}
}

/*
===============
Cmd_ForeignStartupConfig

QVR (1.0.1): the start-up's autoexec.cfg and legacy config.cfg are Quake VR's own: run only from its game folder
(com_gamedir, the install's quakevr). One found only elsewhere on the search path (id1 next to a GOG or Steam Quake,
a re-release folder, another base dir) is another source port's, and its gamepad bindings (LTRIGGER +jump, the grips
cycling weapons) turned a player's controllers into a gamepad's. Skipped, said once per start;
vr_foreign_configs 1 runs it as before. True: skip it.
===============
*/
static qboolean foreign_config_said[2];

// vr_foreign_configs 1, or -foreignconfigs on the command line (a saved setting can't reach a fresh install's
// config.cfg; the test kits' scripts are an id1/autoexec.cfg)
qboolean Cmd_ForeignConfigsAllowed (void)
{
	return Cvar_VariableValue ("vr_foreign_configs") != 0.f || COM_CheckParm ("-foreignconfigs");
}

static qboolean Cmd_ForeignStartupConfig (const char *name, int which)
{
	const searchpath_t *s;
	char found[MAX_OSPATH];
	int i;

	if (Cmd_ForeignConfigsAllowed ())
		return false;
	if (Sys_FileType (va ("%s/%s", com_gamedir, name)) == FS_ENT_FILE)
		return false;

	found[0] = 0;
	for (s = com_searchpaths; s && !found[0]; s = s->next)
	{
		if (s->pack)
		{
			for (i = 0; i < s->pack->numfiles; i++)
				if (!q_strcasecmp (s->pack->files[i].name, name))
				{
					q_strlcpy (found, s->pack->filename, sizeof (found));
					found[COM_SkipPath (found) - found] = 0; // (its folder)
					if (COM_SamePath (found, com_gamedir))
						return false; // a pak in the game folder itself
					q_snprintf (found, sizeof (found), "%s (in %s)", name, s->pack->filename);
					break;
				}
		}
		else if (Sys_FileType (va ("%s/%s", s->filename, name)) == FS_ENT_FILE)
			q_snprintf (found, sizeof (found), "%s/%s", s->filename, name);
	}
	if (!found[0])
		return false; // nowhere: "couldn't exec", as before

	if (!foreign_config_said[which])
	{
		foreign_config_said[which] = true;
		Con_Printf ("Quake VR: skipped %s: not in Quake VR's own folder (%s), another game's or source port's "
			"(vr_foreign_configs 1 runs it)\n", found, com_gamedir);
	}
	return true;
	// QVR END
}

/* id1/pak0.pak from 2021 re-release doesn't have a default.cfg
 * embedding Quakespasm's customized default.cfg for that...  */
#include "default_cfg.h"

/*
===============
Cmd_Exec_f
===============
*/
void Cmd_Exec_f (void)
{
	const char *path;
	const char	*f;
	int			mark;
	qboolean	new_config = false; // QVR

	if (Cmd_Argc () < 2)
	{
		Con_Printf ("exec <filename> [pls] : execute a script file\n");
		return;
	}

	mark = Hunk_LowMark ();
	path = Cmd_Argv (1);

	// QVR BEGIN: -noautoexec: a second copy of the game (the motion review's re-evaluation) runs its own...
	// QVR: -noautoexec: a second copy of the game (the motion review's re-evaluation) runs its own script, not the
	// player's (which could start anything, a re-evaluation among them). -evalcopy implies -noautoexec, so a copy asked
	// for with -evalcopy alone skips it too (said once: COM_CheckParmImplied).
	if (!q_strcasecmp (path, "autoexec.cfg") && COM_CheckParmImplied ("-noautoexec", "-evalcopy", "the evaluation's copy runs its own script, not the player's autoexec.cfg"))
		return;
	if (!q_strcasecmp (path, "autoexec.cfg") && Cmd_ForeignStartupConfig ("autoexec.cfg", 0))
		return;

	// QVR END
	// HACK:
	// "exec config.cfg" will execute ironwail.cfg
	// "exec config.cfg pls" will execute config.cfg
	if (Cmd_Argc () == 2 && !strcmp (path, "config.cfg"))
	{
		// QVR BEGIN: the saved config is the game folder's own (com_gamedir's, where it is written), not one...
		// QVR: the saved config is the game folder's own (com_gamedir's, where it is written), not one found elsewhere on
		// the search path: Ironwail's in id1, or another base dir's quakevr (an older install, a link to a checkout) made
		// a new install start with that config's settings and without its first start (VR Calibration, the tutorial).
		if (Sys_FileType (va ("%s/%s", com_gamedir, CONFIG_NAME)) == FS_ENT_FILE)
			f = (const char *)COM_LoadHunkFile (CONFIG_NAME, NULL);
		else
			f = NULL, new_config = true;
		// QVR END
		if (f)
		{
			path = CONFIG_NAME;
			goto exec;
		}
		// QVR BEGIN: no saved config: Quake's own config.cfg (its binds) only from Quake VR's folder...
		// QVR: no saved config: Quake's own config.cfg (its binds) only from Quake VR's folder (vr_foreign_configs)
		if (Cmd_ForeignStartupConfig ("config.cfg", 1))
		{
			Cbuf_InsertText ("\nvr_migrate_config new\n");
			return;
		}
		// QVR END
	}

	f = (const char *)COM_LoadHunkFile (path, NULL);
	if (!f && !strcmp(Cmd_Argv(1), "default.cfg")) {
		f = default_cfg;	/* see above.. */
	}
	if (!f)
	{
		Con_Printf ("couldn't exec %s\n", path);
		// QVR: no saved config (a first start): its settings are the current version's (vr_cvars.cpp)
		if (!strcmp (Cmd_Argv (1), "config.cfg") || !strcmp (path, CONFIG_NAME))
			Cbuf_InsertText ("\nvr_migrate_config new\n");
		return;
	}
exec:
	Con_Printf ("execing %s\n", path);

	if (!in_cfg_exec)
	{
		in_cfg_exec = true;
		// Note: this will be executed *after* the config
		Cbuf_InsertText ("__cfgmarker");
	}
	// QVR BEGIN: a saved config the command buffer could not hold (it grows: only out of memory) is not...
	if (!strcmp (path, CONFIG_NAME))
	{
		// QVR: a saved config the command buffer could not hold (it grows: only out of memory) is not run: then it is not
		// written over at quit either (Host_WriteConfiguration), so the player's settings are kept in the file.
		if (!Cbuf_Reserve ((int) strlen (f) + 64))
		{
			Con_Printf ("\x02%s could not be run (%d bytes): your settings were not loaded, and it will not be saved "
				"over\n", path, (int) strlen (f));
			config_not_loaded = true;
		}
		Cbuf_InsertText ("\nvr_migrate_config\n"); // QVR: after the saved config, changed defaults reach it
	}
	else if (new_config)
		Cbuf_InsertText ("\nvr_migrate_config new\n"); // QVR: Quake's own config.cfg (its binds) at a first start
	// QVR END
	Cbuf_InsertText (f);
	if (f != default_cfg) {
		Hunk_FreeToLowMark (mark);
	}
}


/*
===============
Cmd_Echo_f

Just prints the rest of the line to the console
===============
*/
void Cmd_Echo_f (void)
{
	int		i;

	for (i=1 ; i<Cmd_Argc() ; i++)
		Con_Printf ("%s ",Cmd_Argv(i));
	Con_Printf ("\n");
}

/*
===============
Cmd_Alias_f -- johnfitz -- rewritten

Creates a new command that executes a command string (possibly ; seperated)
===============
*/
void Cmd_Alias_f (void)
{
	cmdalias_t	*a;
	char		cmd[1024];
	int			i, c;
	const char	*s;


	switch (Cmd_Argc())
	{
	case 1: //list all aliases
		for (a = cmd_alias, i = 0; a; a=a->next, i++)
			Con_SafePrintf ("   %s: %s", a->name, a->value);
		if (i)
			Con_SafePrintf ("%i alias command(s)\n", i);
		else
			Con_SafePrintf ("no alias commands found\n");
		break;
	case 2: //output current alias string
		for (a = cmd_alias ; a ; a=a->next)
			if (!strcmp(Cmd_Argv(1), a->name))
				Con_Printf ("   %s: %s", a->name, a->value);
		break;
	default: //set alias string
		s = Cmd_Argv(1);
		if (strlen(s) >= MAX_ALIAS_NAME)
		{
			Con_Printf ("Alias name is too long\n");
			return;
		}

		// if the alias already exists, reuse it
		for (a = cmd_alias ; a ; a=a->next)
		{
			if (!strcmp(s, a->name))
			{
				Z_Free (a->value);
				break;
			}
		}

		if (!a)
		{
			a = (cmdalias_t *) Z_Malloc (sizeof(cmdalias_t));
			a->next = cmd_alias;
			cmd_alias = a;
		}
		strcpy (a->name, s);

		// copy the rest of the command line
		cmd[0] = 0;		// start out with a null string
		c = Cmd_Argc();
		for (i = 2; i < c; i++)
		{
			q_strlcat (cmd, Cmd_Argv(i), sizeof(cmd));
			if (i != c - 1)
				q_strlcat (cmd, " ", sizeof(cmd));
		}
		if (q_strlcat(cmd, "\n", sizeof(cmd)) >= sizeof(cmd))
		{
			Con_Printf("alias value too long!\n");
			cmd[0] = '\n';	// nullify the string
			cmd[1] = 0;
		}

		a->value = Z_Strdup (cmd);
		break;
	}
}

/*
===============
Cmd_Unalias_f -- johnfitz
===============
*/
void Cmd_Unalias_f (void)
{
	cmdalias_t	*a, *prev;

	switch (Cmd_Argc())
	{
	default:
	case 1:
		Con_Printf("unalias <name> : delete alias\n");
		break;
	case 2:
		prev = NULL;
		for (a = cmd_alias; a; a = a->next)
		{
			if (!strcmp(Cmd_Argv(1), a->name))
			{
				if (prev)
					prev->next = a->next;
				else
					cmd_alias  = a->next;

				Z_Free (a->value);
				Z_Free (a);
				return;
			}
			prev = a;
		}
		Con_Printf ("No alias named %s\n", Cmd_Argv(1));
		break;
	}
}

qboolean Cmd_AliasExists (const char *aliasname)
{
	cmdalias_t *a;
	for (a=cmd_alias ; a ; a=a->next)
	{
		if (!q_strcasecmp (aliasname, a->name))
			return true;
	}
	return false;
}

/*
===============
Cmd_Unaliasall_f -- johnfitz
===============
*/
void Cmd_Unaliasall_f (void)
{
	cmdalias_t	*blah;

	while (cmd_alias)
	{
		blah = cmd_alias->next;
		Z_Free(cmd_alias->value);
		Z_Free(cmd_alias);
		cmd_alias = blah;
	}
}

/*
=============================================================================

					COMMAND EXECUTION

=============================================================================
*/

#define	MAX_ARGS		1024 // QVR: was 80 (more were dropped silently; now also a warning, Cmd_AddArg)

static	int			cmd_argc;
// QVR BEGIN: a zone block for every token of every command was too much for the input and preference commands sent all the time
// Keep token addresses stable until the next command. Common input commands
// and player preference updates fit inline. Long scripts retain the old limit.
static struct
{
	char *args[MAX_ARGS];
	char text[2048];
	size_t used;
	int stored; // contiguous prefix in text, the rest owned by the zone
} cmd_argv;
// QVR END
static	char		cmd_null_string[] = "";
static	const char	*cmd_args = NULL;

cmd_source_t	cmd_source;

//johnfitz -- better tab completion
//static	cmd_function_t	*cmd_functions;		// possible commands to execute
cmd_function_t	*cmd_functions;		// possible commands to execute
//johnfitz

// QVR BEGIN: the commands defined (vr_limits)
int Cmd_CommandCount (void) // QVR (vr_limits)
{
	int n = 0;
	const cmd_function_t *cmd;
	for (cmd = cmd_functions; cmd; cmd = cmd->next)
		n++;
	return n;
}

// QVR END
/*
============
Cmd_IsReservedName

Returns true if name starts with 2 underscores
============
*/
qboolean Cmd_IsReservedName (const char *name)
{
	return name[0] == '_' && name[1] == '_';
}

/*
============
Cmd_IsGamepadAltModifier
============
*/
qboolean Cmd_IsGamepadAltModifier (const char *name)
{
	return name && !strcmp (name, "+altmodifier");
}

/*
============
Cmd_List_f -- johnfitz
============
*/
void Cmd_List_f (void)
{
	cmd_function_t	*cmd;
	const char	*partial;
	int		len, count;

	if (Cmd_Argc() > 1)
	{
		partial = Cmd_Argv (1);
		len = Q_strlen(partial);
	}
	else
	{
		partial = NULL;
		len = 0;
	}

	count=0;
	for (cmd=cmd_functions ; cmd ; cmd=cmd->next)
	{
		if (cmd->srctype == src_server)
			continue;
		if (Cmd_IsReservedName (cmd->name))
			continue;
		if (partial && Q_strncmp (partial,cmd->name, len))
			continue;
		Con_SafePrintf ("   %s\n", cmd->name);
		count++;
	}

	Con_SafePrintf ("%i commands", count);
	if (partial)
	{
		Con_SafePrintf (" beginning with \"%s\"", partial);
	}
	Con_SafePrintf ("\n");
}

/*
============
Cmd_ListAllContaining

scans through each command and cvar names+descriptions for the given substring
we don't support descriptions, so this isn't really all that useful, but even without the sake of consistency it still combines cvars+commands under a single command.
============
*/
static void Cmd_ListAllContaining (const char *substr)
{
	char tmpbuf[256];
	int hits = 0;
	cmd_function_t	*cmd;
	cvar_t *var;
	const char *plural;

	for (cmd=cmd_functions ; cmd ; cmd=cmd->next)
	{
		if (cmd->srctype != src_server && q_strcasestr(cmd->name, substr) && !Cmd_IsReservedName(cmd->name))
		{
			hits++;
			Con_SafePrintf ("   %s\n", COM_TintSubstring(cmd->name, substr, tmpbuf, sizeof(tmpbuf)));
		}
	}
	
	for (var=Cvar_FindVarAfter("", 0) ; var ; var=var->next)
	{
		if (q_strcasestr(var->name, substr))
		{
			hits++;
			Con_SafePrintf ("   %s (current value: \"%s\")\n", COM_TintSubstring(var->name, substr, tmpbuf, sizeof(tmpbuf)), var->string);
		}
	}

	plural = (hits == 1) ? "" : "s";
	if (!hits)
		Con_SafePrintf ("no cvars/commands contain '%s'\n", substr);
	else
		Con_SafePrintf ("%d cvar%s/command%s containing '%s'\n", hits, plural, plural, substr);
}

/*
============
Cmd_Apropos_f
============
*/
void Cmd_Apropos_f (void)
{
	const char *substr = Cmd_Argv (1);
	if (!*substr)
	{
		Con_SafePrintf ("%s <substring> : search through commands and cvars for the given substring\n", Cmd_Argv(0));
		return;
	}
	Cmd_ListAllContaining (substr);
}

/*
============
Cmd_Init
============
*/
void Cmd_Init (void)
{
	Cmd_AddCommand ("cmdlist", Cmd_List_f); //johnfitz
	Cmd_AddCommand ("unalias", Cmd_Unalias_f); //johnfitz
	Cmd_AddCommand ("unaliasall", Cmd_Unaliasall_f); //johnfitz

	Cmd_AddCommand ("stuffcmds",Cmd_StuffCmds_f);
	Cmd_AddCommand ("exec",Cmd_Exec_f);
	Cmd_AddCommand ("echo",Cmd_Echo_f);
	Cmd_AddCommand ("alias",Cmd_Alias_f);
	Cmd_AddCommand ("cmd", Cmd_ForwardToServer);
	Cmd_AddCommand ("wait", Cmd_Wait_f);
	Cmd_AddCommand ("_seat", Cbuf_Seat_f); // QVR: splitscreen: the command buffer's seat markers (cbuf_headseat)

	Cmd_AddCommand ("apropos", Cmd_Apropos_f);
	Cmd_AddCommand ("find", Cmd_Apropos_f);

	Cmd_AddCommand ("__cfgmarker", Cmd_CfgMarker_f);
}

/*
============
Cmd_Argc
============
*/
int	Cmd_Argc (void)
{
	return cmd_argc;
}

/*
============
Cmd_Argv
============
*/
const char	*Cmd_Argv (int arg)
{
	if (arg < 0 || arg >= cmd_argc)
		return cmd_null_string;
	return cmd_argv.args[arg]; // QVR: the tokens share a struct with their inline text
}

/*
============
Cmd_Args
============
*/
const char	*Cmd_Args (void)
{
	return cmd_args;
}

/*
============
Cmd_AddArg
============
*/
static qboolean cmd_args_warned; // QVR: Cmd_AddArg's warning, once per command

void Cmd_AddArg (const char *arg)
{
	if (cmd_argc < MAX_ARGS)
	{
		// QVR BEGIN: no zone block for a token that fits inline (was Z_Strdup for each)
		size_t bytes = strlen (arg) + 1;
		if (cmd_argc == cmd_argv.stored && bytes <= sizeof(cmd_argv.text) - cmd_argv.used)
		{
			cmd_argv.args[cmd_argc] = cmd_argv.text + cmd_argv.used;
			memcpy (cmd_argv.args[cmd_argc], arg, bytes);
			cmd_argv.used += bytes;
			cmd_argv.stored++;
		}
		else
			cmd_argv.args[cmd_argc] = Z_Strdup (arg);
		// QVR END
		cmd_argc++;
		// QVR BEGIN: loud (the extra arguments were dropped silently)
		if (cmd_argc > cmd_limits.max_argc)
			cmd_limits.max_argc = cmd_argc;
	}
	else if (!cmd_args_warned) // QVR: loud (the extra arguments were dropped silently)
	{
		Con_Printf ("\x02" "%s: more than %d arguments; the rest are ignored\n", cmd_argv.args[0], MAX_ARGS);
		cmd_args_warned = true; // once per command (Cmd_TokenizeString)
		// QVR END
	}
}

/*
============
Cmd_TokenizeString

Parses the given string into command line tokens.
============
*/
void Cmd_TokenizeString (const char *text)
{
	int		i;
	const char	*token; // QVR: VR_ParseToken's

// clear the args from the last string
	// QVR BEGIN: only the tokens that did not fit inline are the zone's (was every one)
	for (i=cmd_argv.stored ; i<cmd_argc ; i++)
		Z_Free (cmd_argv.args[i]);
	cmd_argv.used = 0;
	cmd_argv.stored = 0;
	// QVR END

	cmd_argc = 0;
	cmd_args_warned = false; // QVR
	cmd_args = NULL;

	while (1)
	{
// skip whitespace up to a /n
		while (*text && *text <= ' ' && *text != '\n')
		{
			text++;
		}

		if (*text == '\n')
		{	// a newline seperates commands in the buffer
			text++;
			break;
		}

		if (!*text)
			return;

		if (cmd_argc == 1)
			 cmd_args = text;

		text = VR_ParseToken (text, &token); // QVR: was COM_Parse (an argument cut at 1023 characters; vr_cmdtoken.cpp)
		if (!text)
			return;

		if ((int) strlen (token) > cmd_limits.longest_token) // QVR (vr_limits)
			cmd_limits.longest_token = (int) strlen (token);
		Cmd_AddArg (token);
	}
}

/*
============
Cmd_AddCommand

spike -- added an extra arg for client (also renamed and made a macro)
============
*/
cmd_function_t *Cmd_AddCommand2 (const char *cmd_name, xcommand_t function, cmd_source_t srctype, qboolean qcinterceptable)
{
	cmd_function_t	*cmd;
	cmd_function_t	*cursor,*prev; //johnfitz -- sorted list insert

// fail if the command is a variable name
	if (Cvar_VariableString(cmd_name)[0])
	{
		Con_Printf ("Cmd_AddCommand: %s already defined as a var\n", cmd_name);
		return NULL;
	}

// fail if the command already exists
	for (cmd=cmd_functions ; cmd ; cmd=cmd->next)
	{
		if (!Q_strcmp (cmd_name, cmd->name) && cmd->srctype == srctype)
		{
			if (cmd->function != function && function)
				Con_Printf ("Cmd_AddCommand: %s already defined\n", cmd_name);
			return NULL;
		}
	}

	if (host_initialized)
	{
		cmd = (cmd_function_t *) VR_HeapMalloc(sizeof(*cmd) + strlen(cmd_name)+1); // QVR: the counted heap (vr_alloc_sites)
		if (!cmd)
			Sys_Error ("Cmd_AddCommand2: out of memory (%s)", cmd_name);
		cmd->name = strcpy((char*)(cmd + 1), cmd_name);
		cmd->dynamic = true;
	}
	else
	{
		cmd = (cmd_function_t *) Hunk_Alloc (sizeof(*cmd));
		cmd->name = cmd_name;
		cmd->dynamic = false;
	}
	cmd->function = function;
	cmd->srctype = srctype;
	cmd->qcinterceptable = qcinterceptable;

	//johnfitz -- insert each entry in alphabetical order
	if (cmd_functions == NULL || strcmp(cmd->name, cmd_functions->name) < 0) //insert at front
	{
		cmd->next = cmd_functions;
		cmd_functions = cmd;
	}
	else //insert later
	{
		prev = cmd_functions;
		cursor = cmd_functions->next;
		while ((cursor != NULL) && (strcmp(cmd->name, cursor->name) > 0))
		{
			prev = cursor;
			cursor = cursor->next;
		}
		cmd->next = prev->next;
		prev->next = cmd;
	}
	//johnfitz

	return cmd;
}
void Cmd_RemoveCommand (cmd_function_t *cmd)
{
	cmd_function_t **link;
	for (link = &cmd_functions; *link; link = &(*link)->next)
	{
		if (*link == cmd)
		{
			*link = cmd->next;
			VR_HeapFree(cmd); // QVR: the counted heap (vr_alloc_sites)
			return;
		}
	}
	Sys_Error ("Cmd_RemoveCommand unable to remove command %s",cmd->name);
}

/*
============
Cmd_Find
============
*/
cmd_function_t *Cmd_FindCommand (const char *cmd_name)
{
	cmd_function_t	*cmd;

	for (cmd=cmd_functions ; cmd ; cmd=cmd->next)
		if (!q_strcasecmp (cmd_name,cmd->name))
			return cmd;

	return NULL;
}

/*
============
Cmd_Exists
============
*/
qboolean Cmd_Exists (const char *cmd_name)
{
	return Cmd_FindCommand (cmd_name) != NULL;
}


/*
============
Cmd_ExecuteString

A complete command line has been parsed, so try to execute it
FIXME: lookupnoadd the token to speed search?
============
*/
static qboolean Cmd_Dispatch (const char *text, cmd_source_t src, const char **refused) // QVR: origin-specific reply
{
	cmd_function_t	*cmd;
	cmdalias_t		*a;

	cmd_source = src;
	Cmd_TokenizeString (text);

// execute the command line
	if (!Cmd_Argc())
		return true;		// no tokens
	VR_TRACY_SCOPE ("console command"); // QVR: profiling builds: each command (map, exec, a cvar...) a zone, named in its text
	VR_TracyText (cmd_argv.args[0]);

// check functions
	for (cmd=cmd_functions ; cmd ; cmd=cmd->next)
	{
		if (!q_strcasecmp (cmd_argv.args[0],cmd->name)) // QVR: the tokens share a struct with their inline text
		{
			if (src == src_client && cmd->srctype != src_client)
			{
				*refused = cmd->name; // QVR: only Cmd_FromClient sets src_client
			}
			else if (src == src_command && cmd->srctype == src_server)
				continue;	//src_command can execute anything but server commands (which it ignores, allowing for alternative behaviour)
			else if (src == src_server && cmd->srctype != src_server)
				continue;	//src_server may only execute server commands (such commands must be safe to parse within the context of a network message, so no disconnect/connect/playdemo/etc)
			else if (cmd->function)
			// QVR BEGIN: a *_test command's verdict also under its own name (vr/vr_testverdict.cpp)
			{
				if (src == src_command)
					VR_TestCommandBegin (cmd->name);
				cmd->function ();
				if (src == src_command)
					VR_TestCommandEnd ();
			}
			// QVR END
			else
				Con_Printf ("gamecode not running, cannot \"%s\"\n", Cmd_Argv(0));
			return true;
		}
	}

	if (src == src_client)
	{	//spike -- please don't execute similarly named aliases, nor custom cvars...
		// QVR: SV_RunClientCommand logs the sender
		return false;
	}
	if (src != src_command)
		return false;

// check alias
	for (a=cmd_alias ; a ; a=a->next)
	{
		if (!q_strcasecmp (cmd_argv.args[0], a->name)) // QVR: the tokens share a struct with their inline text
		{
			Cbuf_InsertText (a->value);
			return true;
		}
	}

// check cvars
	if (Cmd_Argc () > 1 && Q_atof (Cmd_Argv (1)) != 0.f) // QVR: a *_test cvar starts the game's test (vr/vr_testverdict.cpp)
		VR_TestCvarSet (Cmd_Argv (0)); // QVR
	if (!Cvar_Command ())
	{
		// QVR BEGIN: a stale config line (vr_cvars.cpp retiredCvars)
		if (VR_TunableCommand ())
			;
		else if (VR_RetiredCvar (Cmd_Argv(0)))
			Con_DPrintf ("\"%s\": a removed Quake VR setting, ignored\n", Cmd_Argv(0)); // QVR: a stale config line (vr_cvars.cpp retiredCvars)
		else if (in_cfg_exec)
		// QVR END
			Con_Printf ("Unknown command \"%s\"\n", Cmd_Argv(0));
		else
			Cmd_ListAllContaining (Cmd_Argv(0));
	}

	return true;
}


// QVR BEGIN: only server dispatch accepts a client origin. Never treat its text as local.
qboolean Cmd_ExecuteString (const char *text, cmd_source_t src)
{
	return src != src_client && Cmd_Dispatch (text, src, NULL);
}

qboolean Cmd_FromClient (const char *text, const char **refused)
{
	*refused = NULL;
	return Cmd_Dispatch (text, src_client, refused);
}

int Cmd_LocalSeat (void)
{
	const host_local_t *local = Host_LocalClient ();
	return local && cmd_source == src_command ? local->current () : -1;
}

// Forward through the active connection, if this host has an interactive client.
void Cmd_ForwardToServer (void)
{
	const host_local_t *seats = Host_LocalClient ();
	if (seats)
		seats->forward ();
	else
		Con_Printf ("Can't \"%s\", not connected\n", Cmd_Argv(0));
}
// QVR END


/*
================
Cmd_CheckParm

Returns the position (1 to argc-1) in the command's argument list
where the given parameter apears, or 0 if not present
================
*/

int Cmd_CheckParm (const char *parm)
{
	int i;

	if (!parm)
		Sys_Error ("Cmd_CheckParm: null input\n");

	for (i = 1; i < Cmd_Argc (); i++)
		if ( !q_strcasecmp (parm, Cmd_Argv (i)) )
			return i;

	return 0;
}

