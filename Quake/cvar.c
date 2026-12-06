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
// cvar.c -- dynamic variable tracking

// QVR BEGIN: includes (the includes rounds); no fixed cvar count (MAX_CVARS)
#include "q_defs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_client.h"
#include "cvar_type.h"

// QVR: no fixed cvar count (was MAX_CVARS: 4096, then 8192 and 16384 as the weapons' and props' per-slot settings grew,
// round 21; overflowing it was a Sys_Error at start). The list and the hash map grow as needed; the list is sorted by
// name lazily (Cvar_EnsureSorted: once after a batch of registrations, not an insertion sort per cvar, which was
// quadratic with tens of thousands of cvars).
// QVR END
static int			cvar_count;
// QVR BEGIN: no fixed count: the list and the hash map grow (Cvar_Reserve)
static int			cvar_capacity; // QVR: no fixed count: the list and the hash map grow (Cvar_Reserve)
static cvar_t		**cvar_list;
static size_t		cvar_hash_capacity;
static cvar_t		**cvar_hashmap;
static qboolean		cvar_sorted = true;
// QVR END
static char			cvar_null_string[] = "";

// QVR BEGIN: Cvar_Count (vr_limits)
int Cvar_Count (void) // QVR: (vr_limits)
{
	return cvar_count;
}

// QVR END
/*
============
Cvar_AddToHashMap
============
*/
static void Cvar_AddToHashMap (cvar_t *var)
{
	size_t capacity = cvar_hash_capacity; // QVR: it grows
	size_t pos = COM_HashString (var->name) % capacity, end = pos;

	do
	{
		if (!cvar_hashmap[pos])
		{
			cvar_hashmap[pos] = var;
			return;
		}

		++pos;
		if (pos == capacity)
			pos = 0;
	}
	while (pos != end);

	Sys_Error ("Cvar_AddToHashMap failed");
}

#include "vr/iw/cvar_reserve.c" // QVR: no fixed cvar count: the list and the hash map grow, sorted lazily (Cvar_Reserve, Cvar_EnsureSorted) (moved out as it was)

//==============================================================================
//
//  USER COMMANDS
//
//==============================================================================

void Cvar_Reset (const char *name); //johnfitz

/*
============
Cvar_List_f -- johnfitz
============
*/
void Cvar_List_f (void)
{
	cvar_t	*cvar;
	const char 	*partial;
	int		i, len, count;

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

	count = 0;
	Cvar_EnsureSorted (); // QVR: in order first
	for (i = 0; i < cvar_count; i++)
	{
		cvar = cvar_list[i];
		if (partial && Q_strncmp(partial, cvar->name, len))
		{
			continue;
		}
		Con_SafePrintf ("%s%s %s \"%s\"\n",
			(cvar->flags & CVAR_ARCHIVE) ? "*" : " ",
			(cvar->flags & CVAR_NOTIFY)  ? "s" : " ",
			cvar->name,
			cvar->string);
		count++;
	}

	Con_SafePrintf ("%i cvars", count);
	if (partial)
	{
		Con_SafePrintf (" beginning with \"%s\"", partial);
	}
	Con_SafePrintf ("\n");
}

/*
============
Cvar_Inc_f -- johnfitz
============
*/
void Cvar_Inc_f (void)
{
	switch (Cmd_Argc())
	{
	default:
	case 1:
		Con_Printf("inc <cvar> [amount] : increment cvar\n");
		break;
	case 2:
		Cvar_SetValue (Cmd_Argv(1), Cvar_VariableValue(Cmd_Argv(1)) + 1);
		break;
	case 3:
		Cvar_SetValue (Cmd_Argv(1), Cvar_VariableValue(Cmd_Argv(1)) + Q_atof(Cmd_Argv(2)));
		break;
	}
}

/*
============
Cvar_Toggle_f -- johnfitz
============
*/
void Cvar_Toggle_f (void)
{
	switch (Cmd_Argc())
	{
	default:
	case 1:
		Con_Printf("toggle <cvar> : toggle cvar\n");
		break;
	case 2:
		if (Cvar_VariableValue(Cmd_Argv(1)))
			Cvar_Set (Cmd_Argv(1), "0");
		else
			Cvar_Set (Cmd_Argv(1), "1");
		break;
	}
}

/*
============
Cvar_HasValue
============
*/
static qboolean Cvar_HasValue (const cvar_t *var, const char *value)
{
	float f;
	if (sscanf (value, "%f", &f) == 1)
		return f == var->value;
	return !strcmp (value, var->string);
}

/*
============
Cvar_Cycle_f -- johnfitz
============
*/
void Cvar_Cycle_f (void)
{
	int i;
	cvar_t *var;

	if (Cmd_Argc() < 3)
	{
		Con_Printf ("%s <cvar> <value list>: cycle cvar through a list of values\n", Cmd_Argv (0));
		return;
	}

	var = Cvar_FindVar (Cmd_Argv (1));
	if (!var)
	{
		Con_Printf ("Cvar \"%s\" not found\n", Cmd_Argv (1));
		return;
	}

	//loop through the args until you find one that matches the current cvar value.
	//yes, this will get stuck on a list that contains the same value twice.
	//it's not worth dealing with, and i'm not even sure it can be dealt with.
	if (!q_strcasecmp (Cmd_Argv (0), "cycle")) // forward
	{
		for (i = 2; i < Cmd_Argc(); i++)
			if (Cvar_HasValue (var, Cmd_Argv (i)))
				break;
		if (++i >= Cmd_Argc ())
			i = 2;
	}
	else // backward
	{
		for (i = Cmd_Argc() - 1; i >= 2; i--)
			if (Cvar_HasValue (var, Cmd_Argv (i)))
				break;
		if (--i < 2)
			i = Cmd_Argc () - 1;
	}

	Cvar_SetQuick (var, Cmd_Argv (i));
}

/*
============
Cvar_Reset_f -- johnfitz
============
*/
void Cvar_Reset_f (void)
{
	switch (Cmd_Argc())
	{
	default:
	case 1:
		Con_Printf ("reset <cvar> : reset cvar to default\n");
		break;
	case 2:
		Cvar_Reset (Cmd_Argv(1));
		break;
	}
}

/*
============
Cvar_ResetAll_f -- johnfitz
============
*/
void Cvar_ResetAll_f (void)
{
	int i;

	Cvar_EnsureSorted (); // QVR: in order first
	for (i = 0; i < cvar_count; i++)
		Cvar_Reset (cvar_list[i]->name);
}

/*
============
Cvar_ResetCfg_f -- QuakeSpasm
============
*/
void Cvar_ResetCfg_f (void)
{
	int i;

	Cvar_EnsureSorted (); // QVR: in order first
	for (i = 0; i < cvar_count; i++)
		if (cvar_list[i]->flags & CVAR_ARCHIVE)
			Cvar_Reset (cvar_list[i]->name);
}

//==============================================================================
//
//  INIT
//
//==============================================================================

/*
============
Cvar_Init -- johnfitz
============
*/

void Cvar_Init (void)
{
	Cmd_AddCommand ("cvarlist", Cvar_List_f);
	Cmd_AddCommand ("toggle", Cvar_Toggle_f);
	Cmd_AddCommand ("cycle", Cvar_Cycle_f);
	Cmd_AddCommand ("cycleback", Cvar_Cycle_f);
	Cmd_AddCommand ("inc", Cvar_Inc_f);
	Cmd_AddCommand ("reset", Cvar_Reset_f);
	Cmd_AddCommand ("resetall", Cvar_ResetAll_f);
	Cmd_AddCommand ("resetcfg", Cvar_ResetCfg_f);
}

//==============================================================================
//
//  CVAR FUNCTIONS
//
//==============================================================================

/*
============
Cvar_FindVar
============
*/
static cvar_t *Cvar_FindVarExact (const char *var_name) // QVR: the exact lookup; Cvar_FindVar (below) wraps it
{
	size_t capacity, pos, end;

	if (!cvar_count)
		return NULL;

	capacity = cvar_hash_capacity; // QVR: it grows
	pos = COM_HashString (var_name) % capacity;
	end = pos;

	do
	{
		cvar_t *var = cvar_hashmap[pos];
		if (!var)
			return NULL;
		if (0 == strcmp(var->name, var_name))
			return var;

		++pos;
		if (pos == capacity)
			pos = 0;
	}
	while (pos != end);

	return NULL;
}

// QVR BEGIN: a renamed setting's old name (old configs, binds, scripts) is the new one
cvar_t *Cvar_FindVar (const char *var_name)
{
	cvar_t		*var = Cvar_FindVarExact (var_name);
	const char	*alias;

	if (var || !cvar_count)
		return var;
	alias = VR_CvarAlias (var_name); // QVR: a renamed setting's old name (old configs, binds, scripts) is the new one
	if (alias)
		return Cvar_FindVarExact (alias);
	return VR_CvarStandIn (var_name); // QVR: a data table's value by its old cvar name (vr_wofs_/vr_prop_<key>_NN)
}

// QVR END
cvar_t *Cvar_FindVarAfter (const char *prev_name, unsigned int with_flags)
{
	cvar_t	*var;

	if (!cvar_count)
		return NULL;

	Cvar_EnsureSorted (); // QVR: in order first
	if (*prev_name)
	{
		var = Cvar_FindVar (prev_name);
		if (!var)
			return NULL;
		var = var->next;
	}
	else
		var = cvar_list[0];

	// search for the next cvar matching the needed flags
	while (var)
	{
		if ((var->flags & with_flags) || !with_flags)
			break;
		var = var->next;
	}
	return var;
}

/*
============
Cvar_LockVar
============
*/
void Cvar_LockVar (const char *var_name)
{
	cvar_t	*var = Cvar_FindVar (var_name);
	if (var)
		var->flags |= CVAR_LOCKED;
}

void Cvar_UnlockVar (const char *var_name)
{
	cvar_t	*var = Cvar_FindVar (var_name);
	if (var)
		var->flags &= ~CVAR_LOCKED;
}

void Cvar_UnlockAll (void)
{
	int i;
	for (i = 0; i < cvar_count; i++)
		cvar_list[i]->flags &= ~CVAR_LOCKED;
}

/*
============
Cvar_VariableValue
============
*/
float	Cvar_VariableValue (const char *var_name)
{
	cvar_t	*var;

	var = Cvar_FindVar (var_name);
	if (!var)
	// QVR BEGIN: a tuning constant (vr_tunables.inc), read by name
	{
		const cvar_t *tunable = VR_TunableFind (var_name); // QVR: a tuning constant (vr_tunables.inc), read by name
		return tunable ? Q_atof (tunable->string) : 0;
	}
	// QVR END
	return Q_atof (var->string);
}


/*
============
Cvar_VariableString
============
*/
const char *Cvar_VariableString (const char *var_name)
{
	cvar_t *var;

	var = Cvar_FindVar (var_name);
	if (!var)
	// QVR BEGIN: a tuning constant (vr_tunables.inc), read by name
	{
		const cvar_t *tunable = VR_TunableFind (var_name); // QVR: a tuning constant (vr_tunables.inc), read by name
		return tunable ? tunable->string : cvar_null_string;
	}
	// QVR END
	return var->string;
}


/*
============
Cvar_Reset -- johnfitz
============
*/
void Cvar_Reset (const char *name)
{
	cvar_t	*var;

	var = Cvar_FindVar (name);
	if (!var)
		Con_Printf ("variable \"%s\" not found\n", name);
	else
		Cvar_SetQuick (var, var->default_string);
}

unsigned int cvar_changes; // seat-shared: QVR, the cvars are the process's (cvar.h)

void Cvar_SetQuick (cvar_t *var, const char *value)
{
	VR_MAIN_ACCESS ("Cvar_SetQuick"); // QVR: vr_server_thread_check (vr/vr_servertick.cpp)
	if (var->flags & (CVAR_ROM|CVAR_LOCKED))
		return;
	if (CL_SeatIndex () > 0)
		VR_SeatLookSetting (var); // QVR: splitmenu: a seat 2-4's player's look set while it is current becomes its own
	if (!(var->flags & CVAR_REGISTERED))
	// QVR BEGIN: a tuning constant's stand-in (the Tunables page) sets the constant; a data table's (a...
	{
		// QVR: a tuning constant's stand-in (the Tunables page) sets the constant; a data table's (a weapon's value:
		// Weapon Offsets, Held Object Offsets, the config's vr_wofs_/vr_prop_ lines) its value
		if (!VR_TunableSetVar (var, value))
			VR_StandInSet (var, value);
	// QVR END
		return;
	} // QVR: C++ linkage (the whole header)

	if (!var->string)
		var->string = Z_Strdup (value);
	else
	{
		int	len;

		if (!strcmp(var->string, value))
			return;	// no change

		cvar_changes++; // QVR (cvar.h)
		VR_NoteCvarChanging (var, value); // QVR: the settings changed this session, for voice notes (vr_notectx.cpp)

		var->flags |= CVAR_CHANGED;
		len = Q_strlen (value);
		if (len != Q_strlen(var->string))
		{
			Z_Free ((void *)var->string);
			var->string = (char *) Z_Malloc (len + 1);
		}
		memcpy ((char *)var->string, value, len + 1);
	}

	var->value = Q_atof (var->string);

	//johnfitz -- save initial value for "reset" command
	if (!var->default_string)
		var->default_string = Z_Strdup (var->string);
	//johnfitz -- during initialization, update default too
	else if (!host_initialized)
	{
	//	Sys_Printf("changing default of %s: %s -> %s\n",
	//		   var->name, var->default_string, var->string);
		Z_Free ((void *)var->default_string);
		var->default_string = Z_Strdup (var->string);
	}
	//johnfitz

	if (var->callback)
		var->callback (var);

	if (var->flags & CVAR_AUTOCVAR)
		PR_AutoCvarChanged(var);
}

void Cvar_SetValueQuick (cvar_t *var, const float value)
{
	char	val[32], *ptr = val;

	if (value == (float)((int)value))
		q_snprintf (val, sizeof(val), "%i", (int)value);
	else
	{
		q_snprintf (val, sizeof(val), "%f", value);
		// kill trailing zeroes
		while (*ptr)
			ptr++;
		while (--ptr > val && *ptr == '0' && ptr[-1] != '.')
			*ptr = '\0';
	}

	Cvar_SetQuick (var, val);
}

/*
============
Cvar_Set
============
*/
void Cvar_Set (const char *var_name, const char *value)
{
	cvar_t		*var;

	var = Cvar_FindVar (var_name);
	if (!var)
	{	// there is an error in C code if this happens
		// QVR BEGIN: a tuning constant is no cvar, so this set never applies: say it loudly (scripts grep "TUNING CONSTANT")
		if (VR_IsTunable (var_name))
			Con_Printf ("Cvar_Set: %s is a TUNING CONSTANT, not a cvar: NOT SET to %s (use `tune %s <value>`; the game code's tune_set)\n",
						var_name, value, var_name);
		else
			Con_Printf ("Cvar_Set: variable %s not found\n", var_name);
		// QVR END
		return;
	}

	Cvar_SetQuick (var, value);
}

/*
============
Cvar_SetValue
============
*/
void Cvar_SetValue (const char *var_name, const float value)
{
	char	val[32], *ptr = val;

	if (value == (float)((int)value))
		q_snprintf (val, sizeof(val), "%i", (int)value);
	else
	{
		q_snprintf (val, sizeof(val), "%f", value);
		// kill trailing zeroes
		while (*ptr)
			ptr++;
		while (--ptr > val && *ptr == '0' && ptr[-1] != '.')
			*ptr = '\0';
	}

	Cvar_Set (var_name, val);
}

/*
============
Cvar_SetROM
============
*/
void Cvar_SetROM (const char *var_name, const char *value)
{
	cvar_t *var = Cvar_FindVar (var_name);
	if (var)
	{
		var->flags &= ~CVAR_ROM;
		Cvar_SetQuick (var, value);
		var->flags |= CVAR_ROM;
	}
}

/*
============
Cvar_SetValueROM
============
*/
void Cvar_SetValueROM (const char *var_name, const float value)
{
	cvar_t *var = Cvar_FindVar (var_name);
	if (var)
	{
		var->flags &= ~CVAR_ROM;
		Cvar_SetValueQuick (var, value);
		var->flags |= CVAR_ROM;
	}
}

/*
============
Cvar_RegisterVariable

Adds a freestanding variable to the variable list.
============
*/
void Cvar_RegisterVariable (cvar_t *variable)
{
	char	*value; // QVR: any length (strdup)
	qboolean	set_rom;
	// QVR: no i (appended, not inserted in order: Cvar_EnsureSorted)

// first check to see if it has already been defined
	if (Cvar_FindVar (variable->name))
	{
		Con_Printf ("Can't register variable %s, already defined\n", variable->name);
		return;
	}

// check for overlap with a command
	if (Cmd_Exists (variable->name))
	{
		Con_Printf ("Cvar_RegisterVariable: %s is a command\n", variable->name);
		return;
	}

// QVR BEGIN: appended; sorted by name when the order is next needed (Cvar_EnsureSorted)
// link the variable in (QVR: appended; sorted by name when the order is next needed, Cvar_EnsureSorted)
	Cvar_Reserve ();
	variable->next = NULL;
	if (cvar_count > 0)
// QVR END
	{
		cvar_list[cvar_count - 1]->next = variable; // QVR: appended
		if (cvar_sorted && strcmp (cvar_list[cvar_count - 1]->name, variable->name) > 0)
			cvar_sorted = false;
	}
	cvar_list[cvar_count++] = variable; // QVR: appended
	Cvar_AddToHashMap (variable);
	variable->flags |= CVAR_REGISTERED;

// QVR BEGIN: any length (was a 512-byte copy, a longer value cut)
// copy the value off, because future sets will Z_Free it (QVR: any length; was a 512-byte copy, a longer value cut)
	value = VR_HeapStrdup (variable->string ? variable->string : ""); // QVR: counted
	if (!value)
		Sys_Error ("Cvar_RegisterVariable: out of memory");
// QVR END
	variable->string = NULL;
	variable->default_string = NULL;

	if (!(variable->flags & CVAR_CALLBACK))
		variable->callback = NULL;

// set it through the function to be consistent
	set_rom = (variable->flags & CVAR_ROM);
	variable->flags &= ~CVAR_ROM;
	Cvar_SetQuick (variable, value);
	if (set_rom)
		variable->flags |= CVAR_ROM;
	VR_HeapFree (value); // QVR: strdup'd
}

/*
============
Cvar_Create -- spike

Creates a cvar if it does not already exist, otherwise does nothing.
Must not be used until after all other cvars are registered.
Cvar will be persistent.
============
*/
cvar_t *Cvar_Create (const char *name, const char *value)
{
	cvar_t *newvar;
	newvar = Cvar_FindVar(name);
	if (newvar)
		return newvar;	//already exists.
	if (Cmd_Exists (name))
		return NULL;	//error! panic! oh noes!

	newvar = Z_Malloc(sizeof(cvar_t) + strlen(name)+1);
	newvar->name = (char*)(newvar+1);
	strcpy((char*)(newvar+1), name);
	newvar->flags = CVAR_USERDEFINED;

	newvar->string = value;
	Cvar_RegisterVariable(newvar);
	return newvar;
}

/*
============
Cvar_SetCallback

Set a callback function to the var
============
*/
void Cvar_SetCallback (cvar_t *var, cvarcallback_t func)
{
	var->callback = func;
	if (func)
		var->flags |= CVAR_CALLBACK;
	else	var->flags &= ~CVAR_CALLBACK;
}

/*
============
Cvar_SetCompletion

Set a completion function to the var
============
*/
void Cvar_SetCompletion (cvar_t *var, cvarcompletion_t func)
{
	var->completion = func;
}

/*
============
Cvar_Command

Handles variable inspection and changing from the console
============
*/
qboolean	Cvar_Command (void)
{
	cvar_t			*v;

// check variables
	v = Cvar_FindVar (Cmd_Argv(0));
	if (!v)
		return false;

// perform a variable print or set
	if (Cmd_Argc() == 1)
	{
		if (v->default_string)
		{
			if (!Q_strcmp (v->string, v->default_string))
				Con_Printf ("\"%s\" is \"%s\" (default)\n", v->name, v->string);
			else
				Con_Printf ("\"%s\" is \"%s\" (default: \"%s\")\n", v->name, v->string, v->default_string);
		}
		else
			Con_Printf ("\"%s\" is \"%s\"\n", v->name, v->string);
		return true;
	}

	Cvar_Set (v->name, Cmd_Argv(1));
	return true;
}


/*
============
Cvar_WriteVariables

Writes lines containing "set variable value" for all variables
with the archive flag set to true.
============
*/
void Cvar_WriteVariables (cfgtext_t *f) // QVR: into the config's text in memory (cfgtext.h)
{
	int i;

	// QVR BEGIN: in order first
	Cvar_EnsureSorted (); // QVR: in order first
	// QVR: a sparse config: the Quake VR settings back to their defaults first, then only those changed from them
	// (vr_cvars.cpp VR_ConfigSaves; docs/vr-port/CODE_STYLE.md, "Settings and the config")
	CfgText_Printf (f, "vr_config_defaults\n");
	// QVR END
	for (i = 0; i < cvar_count; i++)
	{
		cvar_t *var = cvar_list[i];
		if ((var->flags & CVAR_ARCHIVE) && VR_ConfigSaves (var)) // QVR
			CfgText_Printf (f, "%s \"%s\"\n", var->name, var->string);
	}
	VR_ConfigWriteTables (f); // QVR: the data tables' values changed from their data files (the weapons', the props')
}

