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
// sv_edict.c -- entity dictionary

// QVR BEGIN: includes (the quakedef.h split: this file's own)
#include "vr/iw/pr_extfields.h" // QVR
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progdefs.h"
#include "progs.h"
#include "progs_private.h"
#include "savedata.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "host.h"
#include "host_local.h"
#include "vr/vr_alloccount.h"
#include "SDL_assert.h"
#include "SDL_atomic.h"
#include "SDL_stdinc.h"
#include "vr/vr_tracy.h"
// QVR BEGIN: resolve builtin names on the VM side of the profiler boundary
#ifdef QVR_TRACY
static const char *PR_TracyBuiltin (int number)
{
    for (int j = 0; j < pr_numbuiltindefs; ++j)
        if (pr_builtindefs[j].number == number)
            return pr_builtindefs[j].name;
    return NULL;
}
#endif
// QVR END
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_progs.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
// QVR END

// QVR: no renderer dependencies in the server command

const int type_size[NUM_TYPE_SIZES] = {
	1,					// ev_void
	1,	// sizeof(string_t) / 4		// ev_string
	1,					// ev_float
	3,					// ev_vector
	1,					// ev_entity
	1,					// ev_field
	1,	// sizeof(func_t) / 4		// ev_function
	1	// sizeof(void *) / 4		// ev_pointer
};

static ddef_t	*ED_FieldAtOfs (int ofs);
static qboolean	ED_ParseEpair (void *base, ddef_t *key, const char *s, qboolean zoned);

cvar_t	nomonsters = {"nomonsters", "0", CVAR_NONE};
cvar_t	gamecfg = {"gamecfg", "0", CVAR_NONE};
cvar_t	scratch1 = {"scratch1", "0", CVAR_NONE};
cvar_t	scratch2 = {"scratch2", "0", CVAR_NONE};
cvar_t	scratch3 = {"scratch3", "0", CVAR_NONE};
cvar_t	scratch4 = {"scratch4", "0", CVAR_NONE};
cvar_t	savedgamecfg = {"savedgamecfg", "0", CVAR_ARCHIVE};
cvar_t	saved1 = {"saved1", "0", CVAR_ARCHIVE};
cvar_t	saved2 = {"saved2", "0", CVAR_ARCHIVE};
cvar_t	saved3 = {"saved3", "0", CVAR_ARCHIVE};
cvar_t	saved4 = {"saved4", "0", CVAR_ARCHIVE};

/*
=================
PR_HashInit
=================
*/
static void PR_HashInit (prhashtable_t *table, int capacity, const char *name)
{
	capacity *= 2; // 50% load factor
	table->capacity = capacity;
	table->strings = (const char **) Hunk_AllocName (sizeof(*table->strings) * capacity, name);
	table->indices = (int         *) Hunk_AllocName (sizeof(*table->indices) * capacity, name);
}

/*
=================
PR_HashGet
=================
*/
static int PR_HashGet (prhashtable_t *table, const char *key)
{
	unsigned pos = COM_HashString (key) % table->capacity, end = pos;

	do
	{
		const char *s = table->strings[pos];
		if (!s)
			return -1;
		if (0 == strcmp(s, key))
			return table->indices[pos];

		++pos;
		if (pos == table->capacity)
			pos = 0;
	}
	while (pos != end);

	return -1;
}

/*
=================
PR_HashAdd
=================
*/
static void PR_HashAdd (prhashtable_t *table, int skey, int value)
{
	const char *name = PR_GetString (skey);
	unsigned pos = COM_HashString (name) % table->capacity, end = pos;

	do
	{
		if (!table->strings[pos])
		{
			table->strings[pos] = name;
			table->indices[pos] = value;
			return;
		}

		++pos;
		if (pos == table->capacity)
			pos = 0;
	}
	while (pos != end);

	Sys_Error ("PR_HashAdd failed");
}

/*
===============
PR_InitHashTables
===============
*/
static void PR_InitHashTables (void)
{
	int i;

	PR_HashInit (&qcvm_priv->ht_fields, qcvm->progs->numfielddefs, "ht_fields"); // QVR: progs_private.h
	for (i = 0; i < qcvm->progs->numfielddefs; i++)
		PR_HashAdd (&qcvm_priv->ht_fields, qcvm->fielddefs[i].s_name, i); // QVR: progs_private.h

	PR_HashInit (&qcvm_priv->ht_functions, qcvm->progs->numfunctions, "ht_functions"); // QVR: progs_private.h
	for (i = 0; i < qcvm->progs->numfunctions; i++)
		PR_HashAdd (&qcvm_priv->ht_functions, qcvm->functions[i].s_name, i); // QVR: progs_private.h

	PR_HashInit (&qcvm_priv->ht_globals, qcvm->progs->numglobaldefs, "ht_globals"); // QVR: progs_private.h
	for (i = 0; i < qcvm->progs->numglobaldefs; i++)
		PR_HashAdd (&qcvm_priv->ht_globals, qcvm->globaldefs[i].s_name, i); // QVR: progs_private.h
}

/*
=================
ED_AddToFreeList
=================
*/
static void ED_AddToFreeList (edict_t *ed)
{
	ed->free = true;
	VR_EdictIndex_Touch (ed); // QVR
	if ((byte *)ed <= (byte *)qcvm->edicts + q_max (svs.maxclients, 1) * qcvm->edict_size)
		return;
	if (ed->freechain.prev)
		RemoveLink (&ed->freechain);
	InsertLinkBefore (&ed->freechain, &qcvm->free_edicts);
}

/*
=================
ED_RemoveFromFreeList
=================
*/
static void ED_RemoveFromFreeList (edict_t *ed)
{
	ed->free = false;
	VR_EdictIndex_Touch (ed); // QVR
	if (ed->freechain.prev)
	{
		RemoveLink (&ed->freechain);
		ed->freechain.prev = ed->freechain.next = NULL;
	}
}

// QVR BEGIN: a life count for each entity, so one kept past the frame can be told from the next with its number
// (vr/vr_entref.hpp). Goes up through every map and game: no two entities ever have the same. 0: none.
void ED_NewLife (edict_t *e)
{
	if (!++svs.vr_lives)
		svs.vr_lives = 1;
	e->vr_life = svs.vr_lives;
}
// QVR END

/*
=================
ED_ClearEdict

Sets everything to NULL
=================
*/
void ED_ClearEdict (edict_t *e)
{
	if (!e->free)
		SV_UnlinkEdict (e);
	else
		ED_RemoveFromFreeList (e);
	memset (&e->v, 0, qcvm->progs->entityfields * 4);
	// QVR BEGIN
	e->thinkcount = 0;
	e->thinkdefer = 0;
	ED_NewLife (e);
	VR_EdictIndex_Touch (e);
	// QVR END
}

/*
=================
ED_Alloc

Either finds a free edict, or allocates a new one.
Try to avoid reusing an entity that was recently freed, because it
can cause the client to think the entity morphed into something else
instead of being removed and recreated, which can cause interpolated
angles and bad trails.
=================
*/
edict_t *ED_Alloc (void)
{
	edict_t		*e;

	if (qcvm->free_edicts.next != &qcvm->free_edicts)
	{
		e = STRUCT_FROM_LINK (qcvm->free_edicts.next, edict_t, freechain);
		if (!e->free)
			Host_Error ("ED_Alloc: free list entity still in use");
		// the first couple seconds of server time can involve a lot of
		// freeing and allocating, so relax the replacement policy
		if (e->freetime < 2 || qcvm->time - e->freetime > 0.5)
		{
			ED_ClearEdict (e);
			VR_OnEdictAlloc (e); // QVR: when it was made (.vr_born)
			SV_PushGridAllocated (e); // QVR: a pusher candidate for the rest of the tick (sv_phys.c)
			return e;
		}
	}

	if (qcvm->num_edicts == qcvm->max_edicts) //johnfitz -- use sv.max_edicts instead of MAX_EDICTS
		Host_Error ("ED_Alloc: no free edicts (max_edicts is %i)", qcvm->max_edicts);

	e = EDICT_NUM(qcvm->num_edicts++);
	memset(e, 0, qcvm->edict_size); // ericw -- switched sv.edicts to malloc(), so we are accessing uninitialized memory and must fully zero it, not just ED_ClearEdict
	e->baseline.scale = ENTSCALE_DEFAULT;
	// QVR BEGIN
	ED_NewLife (e);
	VR_EdictIndex_Touch (e);
	VR_OnEdictAlloc (e);
	SV_PushGridAllocated (e);
	// QVR END

	return e;
}

/*
=================
ED_Free

Marks the edict as free
FIXME: walk all entities and NULL out references to this entity
=================
*/
void ED_Free (edict_t *ed)
{
	VR_OnEdictFree (ed); // QVR: its wounds, if any, cleared on the clients (a new entity in its slot starts clean)
	VR_SoundLoopsFreed (ed); // QVR: and a loop still playing on it stopped (vr/vr_server.cpp)
	SV_UnlinkEdict (ed);		// unlink from world bsp
	ED_AddToFreeList (ed);

	ed->v.model = 0;
	ed->v.takedamage = 0;
	ed->v.modelindex = 0;
	ed->v.colormap = 0;
	ed->v.skin = 0;
	ed->v.frame = 0;
	VectorCopy (vec3_origin, ed->v.origin);
	VectorCopy (vec3_origin, ed->v.angles);
	ed->v.nextthink = -1;
	ed->v.solid = 0;
	ed->alpha = ENTALPHA_DEFAULT; //johnfitz -- reset alpha for next entity
	ed->scale = ENTSCALE_DEFAULT;

	ed->freetime = qcvm->time;
}

//===========================================================================

// QVR: was ED_GlobalAtOfs (only the interpreter's trace asked it)

/*
============
ED_FieldAtOfs
============
*/
static ddef_t *ED_FieldAtOfs (int ofs)
{
	if (ofs < 0 || ofs > qcvm->maxfieldofs)
		return NULL;

	ofs = qcvm->ofstofield[ofs];
	if (ofs < 0)
		return NULL;

	return &qcvm->fielddefs[ofs];
}

/*
============
ED_FindField
============
*/
static ddef_t *ED_FindField (const char *name)
{
	ddef_t		*def;
	int			i;

	if (qcvm_priv->ht_fields.capacity > 0) // QVR: progs_private.h
	{
		int index = PR_HashGet (&qcvm_priv->ht_fields, name); // QVR: progs_private.h
		if (index < 0)
			return NULL;
		return qcvm->fielddefs + index;
	}

	for (i = 0; i < qcvm->progs->numfielddefs; i++)
	{
		def = &qcvm->fielddefs[i];
		if ( !strcmp(PR_GetString(def->s_name), name) )
			return def;
	}
	return NULL;
}

// QVR BEGIN: the field an imported ruleset's QuakeC has for a map key Quake VR has no field of that type for: <prefix><key>
// (ad_<key>, cu_<key>: vr_rules.cpp VR_Rules_KeyPrefix). In a map
// played by that ruleset; elsewhere AD's only, for a key no field of Quake VR's has (AD's artifacts, pickups and
// ladders spawn in any map).
static ddef_t *ED_FindRulesetKeyField (const char *keyname, ddef_t *ours)
{
	const char *prefix = VR_Rules_KeyPrefix ();
	ddef_t *own = prefix ? ED_FindField (va ("%s%s", prefix, keyname)) : NULL;
	if (own && !(ours && (ours->type & ~DEF_SAVEGLOBAL) == (own->type & ~DEF_SAVEGLOBAL)))
		return own; // (the same key both ways: Quake VR's field is the key's)
	if (prefix && !strcmp (prefix, "ad_"))
		return NULL;
	return ours ? NULL : ED_FindField (va ("ad_%s", keyname)); // (outside AD's rules: a key no field of ours takes)
}

// QVR: a map key naming a function the progs lacks (Dwell's d2end: "think" "bmodel_vanish", a function of Dwell's own
// progs) is skipped with a warning, once a name, not a Host_Error that ends the map (DWELL.md 6).
static char ed_missingfunction[64];

// QVR BEGIN: functions a released build's save can name that the game has since renamed
// QVR: functions a released build's save can name that the game has since renamed (upgrade11: 1.1.0's saves in 1.2;
// Misc/quakevr/upgrade11_test.sh). AD's delayed monsters (AD_MonsterPrepare) became every ruleset's (VR_SF_*, Dwell
// P1b): a 1.1 AD save's monsters still waiting for their trigger lost their "use" and never appeared. The Mjolnir's
// own pain frames went with its third-person model (f5dd639e1): the plain ones.
static const struct { const char *from, *to; } ed_renamedfunctions[] = {
	{"AD_MonsterActivate", "VR_SF_MonsterActivate"},
	{"AD_MonsterRunStart", "VR_SF_MonsterRunStart"},
	{"player_hampain1", "player_pain1"}, {"player_hampain2", "player_pain2"}, {"player_hampain3", "player_pain3"},
	{"player_hampain4", "player_pain4"}, {"player_hampain5", "player_pain5"}, {"player_hampain6", "player_pain6"},
};

static const char *ED_RenamedFunction (const char *name)
{
	size_t i;
	for (i = 0; i < countof (ed_renamedfunctions); i++)
		if (!strcmp (name, ed_renamedfunctions[i].from))
			return ed_renamedfunctions[i].to;
	return NULL;
}
// QVR END
// QVR END

/*
============
ED_FindFieldOffset
============
*/
int ED_FindFieldOffset (const char *name)
{
	ddef_t		*def = ED_FindField(name);
	if (!def)
		return -1;
	return def->ofs;
}


/*
============
ED_FindGlobal
============
*/
static ddef_t *ED_FindGlobal (const char *name)
{
	ddef_t		*def;
	int			i;

	if (qcvm_priv->ht_globals.capacity > 0) // QVR: progs_private.h
	{
		int index = PR_HashGet (&qcvm_priv->ht_globals, name); // QVR: progs_private.h
		if (index < 0)
			return NULL;
		return qcvm->globaldefs + index;
	}

	for (i = 0; i < qcvm->progs->numglobaldefs; i++)
	{
		def = &qcvm->globaldefs[i];
		if ( !strcmp(PR_GetString(def->s_name), name) )
			return def;
	}
	return NULL;
}

#include "vr/iw/pr_edict_svglobals.c" // QVR: the server's QC float globals by name for the engine (PR_ServerGlobalFloat, PR_SetServerGlobalFloat) (moved out as it was)


/*
============
ED_FindFunction
============
*/
static dfunction_t *ED_FindFunction (const char *fn_name)
{
	dfunction_t		*func;
	int				i;

	if (qcvm_priv->ht_functions.capacity > 0) // QVR: progs_private.h
	{
		int index = PR_HashGet (&qcvm_priv->ht_functions, fn_name); // QVR: progs_private.h
		if (index < 0)
			return NULL;
		return qcvm->functions + index;
	}

	for (i = 0; i < qcvm->progs->numfunctions; i++)
	{
		func = &qcvm->functions[i];
		if ( !strcmp(PR_GetString(func->s_name), fn_name) )
			return func;
	}
	return NULL;
}

// QVR BEGIN: ED_FindFunction for the VR module (vr_ad.cpp: AD support, which classnames only AD's QuakeC spawns)
dfunction_t *VR_ED_FindFunction (const char *fn_name)
{
	return ED_FindFunction (fn_name);
}
// QVR END

/*
============
GetEdictFieldValue
============
*/
eval_t *GetEdictFieldValue(edict_t *ed, int fldofs)
{
	if (fldofs < 0)
		return NULL;

	return (eval_t *)((char *)&ed->v + fldofs*4);
}

/*
============
GetEdictFieldValueByName
============
*/
eval_t *GetEdictFieldValueByName(edict_t *ed, const char *name)
{
	return GetEdictFieldValue(ed, ED_FindFieldOffset(name));
}

// QVR BEGIN: GetEdictFieldValueByName of the fields the server asks of every entity every frame, their places known
// since the progs were loaded (extfields) instead of found by name each time
eval_t *GetEdictAlpha (edict_t *ed) { return GetEdictFieldValue (ed, qcvm->extfields.alpha); }
eval_t *GetEdictScale (edict_t *ed) { return GetEdictFieldValue (ed, qcvm->extfields.scale); }
eval_t *GetEdictGravity (edict_t *ed) { return GetEdictFieldValue (ed, qcvm->extfields.gravity); }
// QVR END

/*
============
PR_FloatFormat
============
*/
static const char *PR_FloatFormat (float f)
{
	return fabs (f - round (f)) < 0.05f ? "% 5.0f  " : "% 7.1f";
}

/*
============
PR_ValueString
(etype_t type, eval_t *val)

Returns a string describing *data in a type specific manner
=============
*/
static const char *PR_ValueString (int type, eval_t *val)
{
	static char	line[512];
	char		fmt[64];
	const char	*str;
	ddef_t		*def;
	dfunction_t	*f;
	edict_t		*ed;

	type &= ~DEF_SAVEGLOBAL;

	switch (type)
	{
	case ev_string:
		q_snprintf (line, sizeof(line), "%s", PR_GetString(val->string));
		break;
	case ev_entity:
		ed = PROG_TO_EDICT(val->edict);
		str = PR_GetString(ed->v.classname);
		q_snprintf (line, sizeof(line), *str ? "entity %i (%s)" : "entity %i", NUM_FOR_EDICT(ed), PR_GetString(ed->v.classname));
		break;
	case ev_function:
		f = qcvm->functions + val->function;
		q_snprintf (line, sizeof(line), "%s()", PR_GetString(f->s_name));
		break;
	case ev_field:
		def = ED_FieldAtOfs ( val->_int );
		q_snprintf (line, sizeof(line), ".%s", PR_GetString(def->s_name));
		break;
	case ev_void:
		q_snprintf (line, sizeof(line), "void");
		break;
	case ev_float:
		// Note: leading space, so that float fields are aligned with the first value in vector fields
		q_snprintf (fmt, sizeof(fmt), " %s", PR_FloatFormat (val->_float));
		q_snprintf (line, sizeof(line), fmt, val->_float);
		break;
	case ev_vector:
		q_snprintf (fmt, sizeof(fmt), "'%s %s %s'", PR_FloatFormat (val->vector[0]), PR_FloatFormat (val->vector[1]), PR_FloatFormat (val->vector[2]));
		q_snprintf (line, sizeof(line), fmt, val->vector[0], val->vector[1], val->vector[2]);
		break;
	case ev_pointer:
		q_snprintf (line, sizeof(line), "pointer");
		break;
	default:
		q_snprintf (line, sizeof(line), "bad type %i", type);
		break;
	}

	return line;
}

/*
============
PR_UglyValueString
(etype_t type, eval_t *val)

Returns a string describing *data in a type specific manner
Easier to parse than PR_ValueString
=============
*/
static const char *PR_UglyValueString (int type, eval_t *val)
{
	static char	line[1024];
	ddef_t		*def;
	dfunction_t	*f;

	type &= ~DEF_SAVEGLOBAL;

	switch (type)
	{
	case ev_string:
		q_snprintf (line, sizeof(line), "%s", PR_GetString(val->string));
		break;
	case ev_entity:
		q_snprintf (line, sizeof(line), "%i", NUM_FOR_EDICT(PROG_TO_EDICT(val->edict)));
		break;
	case ev_function:
		f = qcvm->functions + val->function;
		q_snprintf (line, sizeof(line), "%s", PR_GetString(f->s_name));
		break;
	case ev_field:
		def = ED_FieldAtOfs ( val->_int );
		q_snprintf (line, sizeof(line), "%s", PR_GetString(def->s_name));
		break;
	case ev_void:
		q_snprintf (line, sizeof(line), "void");
		break;
	case ev_float:
		COM_ExactFloats (line, sizeof(line), &val->_float, 1); // QVR: was "%f"
		break;
	case ev_vector:
		COM_ExactFloats (line, sizeof(line), val->vector, 3); // QVR: was "%f %f %f"
		break;
	default:
		q_snprintf (line, sizeof(line), "bad type %i", type);
		break;
	}

	return line;
}

/*
============
PR_GetSaveString

Same as PR_GetString, except it uses known strings from a saved snapshot
instead of the current VM state
============
*/
char pr_save_error[128]; // QVR: the first reason a save stopped (the save thread writes it once; "Save error." says it)

static const char *PR_GetSaveString (savedata_t *save, int num)
{
	if (num >= 0 && num < qcvm->stringssize)
		return qcvm->strings + num;
	else if (num < 0 && num >= -save->numknownstrings)
	{
		if (!save->knownstrings[-1 - num])
		{
			if (SDL_AtomicCAS (&save->abort, 0, -1)) // QVR: the first reason kept (pr_save_error)
				q_snprintf (pr_save_error, sizeof (pr_save_error), "string %d: a freed engine string", num);
			return "";
		}
		return save->knownstrings[-1 - num];
	}
	else
	{
		if (SDL_AtomicCAS (&save->abort, 0, -1)) // QVR: the first reason kept (pr_save_error)
			q_snprintf (pr_save_error, sizeof (pr_save_error), "string %d out of range (%d strings, %d engine strings)",
				num, qcvm->stringssize, save->numknownstrings);
		return "";
	}
}

/*
============
PR_UglySaveValueString

Same as PR_UglyValueString, except it uses data from a saved snapshot
instead of the current VM state
============
*/
static const char *PR_UglySaveValueString (savedata_t *save, int type, eval_t *val)
{
	static char	line[1024];
	ddef_t		*def;
	dfunction_t	*f;

	type &= ~DEF_SAVEGLOBAL;

	switch (type)
	{
	case ev_string:
		q_snprintf (line, sizeof(line), "%s", PR_GetSaveString(save, val->string));
		break;
	case ev_entity:
		q_snprintf (line, sizeof(line), "%i", SAVE_NUM_FOR_EDICT(save, val->edict)); // QVR: was through the edict's address
		break;
	case ev_function:
		f = qcvm->functions + val->function;
		q_snprintf (line, sizeof(line), "%s", PR_GetSaveString(save, f->s_name));
		break;
	case ev_field:
		def = ED_FieldAtOfs ( val->_int );
		q_snprintf (line, sizeof(line), "%s", PR_GetSaveString(save, def->s_name));
		break;
	case ev_void:
		q_snprintf (line, sizeof(line), "void");
		break;
	case ev_float:
		COM_ExactFloats (line, sizeof(line), &val->_float, 1); // QVR: was "%f"
		break;
	case ev_vector:
		COM_ExactFloats (line, sizeof(line), val->vector, 3); // QVR: was "%f %f %f"
		break;
	default:
		q_snprintf (line, sizeof(line), "bad type %i", type);
		break;
	}

	return line;
}

// QVR: was PR_GlobalString, PR_GlobalStringNoContents (the interpreter's trace)

/*
=============
ED_IsRelevantField

Returns true if the field should be printed by the edict command:
- not a _x/_y_z variable
- non-zero contents
=============
*/
qboolean ED_IsRelevantField (edict_t *ed, ddef_t *d)
{
	// QVR: was const char *name; size_t l; and the name's '_' test (below)
	int			*v;
	int			type;
	int			i;

	if (!(d->type & DEF_SAVEGLOBAL))
		return false;	// skip _x, _y, _z vars (QVR: only a vector's; PR_FindSavegameFields)

	type = d->type & ~DEF_SAVEGLOBAL;
	if (type >= NUM_TYPE_SIZES)
		return false;

	// if the value is still all 0, skip the field
	v = (int *)((char *)&ed->v + d->ofs*4);
	for (i = 0; i < type_size[type]; i++)
		if (v[i])
			return true;

	return false;
}

/*
=============
ED_AppendFlagString
=============
*/
static void ED_AppendFlagString (char *dst, size_t dstsize, const char *desc)
{
	if (*dst)
		q_strlcat (dst, " | ", dstsize);
	q_strlcat (dst, desc, dstsize);
}

/*
=============
ED_FieldValueString
=============
*/
const char *ED_FieldValueString (edict_t *ed, ddef_t *d)
{
	static char str[1024];
	int ofs = d->ofs*4;
	eval_t *val = (eval_t *)((char *)&ed->v + ofs);

	// .movetype
	if (ofs == offsetof (entvars_t, movetype) && val->_float == (int)val->_float)
	{
		switch ((int)val->_float)
		{
		#define MOVETYPE_CASE(x)	case x: return #x
		MOVETYPE_CASE (MOVETYPE_NONE);
		MOVETYPE_CASE (MOVETYPE_ANGLENOCLIP);
		MOVETYPE_CASE (MOVETYPE_ANGLECLIP);
		MOVETYPE_CASE (MOVETYPE_WALK);
		MOVETYPE_CASE (MOVETYPE_STEP);
		MOVETYPE_CASE (MOVETYPE_FLY);
		MOVETYPE_CASE (MOVETYPE_TOSS);
		MOVETYPE_CASE (MOVETYPE_PUSH);
		MOVETYPE_CASE (MOVETYPE_NOCLIP);
		MOVETYPE_CASE (MOVETYPE_FLYMISSILE);
		MOVETYPE_CASE (MOVETYPE_BOUNCE);
		MOVETYPE_CASE (MOVETYPE_GIB);
		#undef MOVETYPE_CASE
		default:
			break;
		}
	}

	// .solid
	if (ofs == offsetof (entvars_t, solid) && val->_float == (int)val->_float)
	{
		switch ((int)val->_float)
		{
		#define SOLID_CASE(x)	case x: return #x
		SOLID_CASE (SOLID_NOT);
		SOLID_CASE (SOLID_TRIGGER);
		SOLID_CASE (SOLID_BBOX);
		SOLID_CASE (SOLID_SLIDEBOX);
		SOLID_CASE (SOLID_BSP);
		#undef SOLID_CASE
		default:
			break;
		}
	}

	// .deadflag
	if (ofs == offsetof (entvars_t, deadflag) && val->_float == (int)val->_float)
	{
		switch ((int)val->_float)
		{
		#define DEAD_CASE(x)	case x: return #x
		DEAD_CASE (DEAD_NO);
		DEAD_CASE (DEAD_DYING);
		DEAD_CASE (DEAD_DEAD);
		DEAD_CASE (DEAD_RESPAWNABLE);
		#undef DEAD_CASE
		default:
			break;
		}
	}

	// .takedamage
	if (ofs == offsetof (entvars_t, takedamage) && val->_float == (int)val->_float)
	{
		switch ((int)val->_float)
		{
		#define TAKEDAMAGE_CASE(x)	case x: return #x
		TAKEDAMAGE_CASE (DAMAGE_NO);
		TAKEDAMAGE_CASE (DAMAGE_YES);
		TAKEDAMAGE_CASE (DAMAGE_AIM);
		#undef TAKEDAMAGE_CASE
		default:
			break;
		}
	}

	// bitfield: .flags, .spawnflags, .effects
	if ((ofs == offsetof (entvars_t, flags) || ofs == offsetof (entvars_t, spawnflags) || ofs == offsetof (entvars_t, effects)) && val->_float == (int)val->_float)
	{
		int bits = (int)val->_float;
		str[0] = '\0';

		#define BIT_CASE(f) do { if (bits & (int)f) { bits ^= (int)f; ED_AppendFlagString (str, sizeof (str), #f); } } while (0)

		if (ofs == offsetof (entvars_t, flags))
		{
			BIT_CASE (FL_FLY);
			BIT_CASE (FL_CONVEYOR);
			BIT_CASE (FL_CLIENT);
			BIT_CASE (FL_INWATER);
			BIT_CASE (FL_MONSTER);
			BIT_CASE (FL_GODMODE);
			BIT_CASE (FL_NOTARGET);
			BIT_CASE (FL_ITEM);
			BIT_CASE (FL_ONGROUND);
			BIT_CASE (FL_PARTIALGROUND);
			BIT_CASE (FL_WATERJUMP);
			BIT_CASE (FL_JUMPRELEASED);
		}
		else if (ofs == offsetof (entvars_t, spawnflags))
		{
			BIT_CASE (SPAWNFLAG_NOT_EASY);
			BIT_CASE (SPAWNFLAG_NOT_MEDIUM);
			BIT_CASE (SPAWNFLAG_NOT_HARD);
			BIT_CASE (SPAWNFLAG_NOT_DEATHMATCH);
		}
		else if (ofs == offsetof (entvars_t, effects))
		{
			BIT_CASE (EF_BRIGHTFIELD);
			BIT_CASE (EF_MUZZLEFLASH);
			BIT_CASE (EF_BRIGHTLIGHT);
			BIT_CASE (EF_DIMLIGHT);
		}

		#undef BIT_CASE

		while (bits)
		{
			int lowest = bits & -bits;
			bits ^= lowest;
			ED_AppendFlagString (str, sizeof (str), va ("%d", lowest));
		}

		return str;
	}

	// .nextthink
	if (ofs == offsetof (entvars_t, nextthink) && val->_float)
	{
		return va (" %7.1f (%+.2f)", val->_float, val->_float - qcvm->time);
	}

	// generic field
	return PR_ValueString (d->type, val);
}


/*
=============
ED_Print

For debugging
=============
*/
void ED_Print (edict_t *ed)
{
	ddef_t	*d;
	int		i, l;
	char	field[4096], buf[4096], *p;

	if (ed->free)
	{
		Con_SafePrintf ("FREE\n");
		return;
	}

	q_snprintf (buf, sizeof (buf), "\nEDICT %i:\n", NUM_FOR_EDICT(ed)); //johnfitz -- was Con_Printf
	p = buf + strlen (buf);
	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		d = &qcvm->fielddefs[i];
		if (!ED_IsRelevantField (ed, d))
			continue;

		q_snprintf (field, sizeof (field), "%-14s %s\n", PR_GetString (d->s_name), ED_FieldValueString (ed, d)); // johnfitz -- was Con_Printf
		l = strlen (field);
		if (l + 1 > buf + sizeof (buf) - p)
		{
			Con_SafePrintf ("%s", buf);
			p = buf;
		}

		memcpy (p, field, l + 1);
		p += l;
	}

	Con_SafePrintf ("%s", buf);
}

/*
=============
ED_Write

For savegames
=============
*/
void ED_Write (savedata_t *save, edict_t *ed, int num) // QVR: num: the snapshot unpacks each edict to the same place
{
	ddef_t	*d;
	int		*v;
	int		i, j;
	int		type;

	fprintf (save->file, "{ // #%d\n", num); // QVR: was SAVE_NUM_FOR_EDICT

	if (ed->free)
	{
		fprintf (save->file, "}\n");
		return;
	}

	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		d = &qcvm->fielddefs[i];
		if (!(d->type & DEF_SAVEGLOBAL))
			continue;
		v = (int *)((char *)&ed->v + d->ofs*4);

	// if the value is still all 0, skip the field
		type = d->type & ~DEF_SAVEGLOBAL;

		if (type >= NUM_TYPE_SIZES)
			continue;

		for (j = 0; j < type_size[type]; j++)
		{
			if (v[j])
				break;
		}
		if (j == type_size[type])
			continue;

		fprintf (save->file, "\"%s\" \"%s\"\n",
			PR_GetSaveString (save,d->s_name), PR_UglySaveValueString (save, d->type, (eval_t *)v)
		);
	}

	//johnfitz -- save entity alpha manually when progs.dat doesn't know about alpha
	if (qcvm->extfields.alpha<0 && ed->alpha != ENTALPHA_DEFAULT)
		fprintf (save->file, "\"alpha\" \"%f\"\n", ENTALPHA_TOSAVE(ed->alpha));
	//johnfitz

	fprintf (save->file, "}\n");
}

void ED_PrintNum (int ent)
{
	ED_Print (EDICT_NUM(ent));
}

/*
=============
ED_PrintEdicts

For debugging, prints all the entities in the current server
=============
*/
void ED_PrintEdicts (void)
{
	int		i;
	qcvm_t	*oldqcvm;

	if (!sv.active)
		return;

	PR_PushQCVM(&sv.qcvm, &oldqcvm);
	Con_Printf ("%i entities\n", qcvm->num_edicts);
	for (i = 0; i < qcvm->num_edicts; i++)
		ED_PrintNum (i);
	PR_PopQCVM(oldqcvm);
}

/*
=============
ED_PrintEdict_f

For debugging, prints a single edicy
=============
*/
static void ED_PrintEdict_f (void)
{
	int		i;
	qcvm_t	*oldqcvm;

	if (!sv.active)
		return;

	i = Q_atoi (Cmd_Argv(1));
	if (i < 0 || i >= sv.qcvm.num_edicts) // QVR: checked before the push (the early return left the VM pushed: the next push ended the game)
	{
		Con_Printf("Bad edict number %d (%d edicts)\n", i, sv.qcvm.num_edicts); // QVR: which
		return;
	}
	PR_PushQCVM(&sv.qcvm, &oldqcvm); // QVR
	ED_PrintNum (i);
	PR_PopQCVM(oldqcvm);
}

// QVR: edict tab completion registered by R_Init

/*
=============
ED_Count

For debugging
=============
*/
static void ED_Count (void)
{
	edict_t	*ent;
	int		i, active, models, solid, step;
	qcvm_t	*oldqcvm;

	if (!sv.active)
		return;

	PR_PushQCVM(&sv.qcvm, &oldqcvm);
	active = models = solid = step = 0;
	for (i = 0; i < qcvm->num_edicts; i++)
	{
		ent = EDICT_NUM(i);
		if (ent->free)
			continue;
		active++;
		if (ent->v.solid)
			solid++;
		if (ent->v.model)
			models++;
		if (ent->v.movetype == MOVETYPE_STEP)
			step++;
	}

	Con_Printf ("num_edicts:%3i\n", qcvm->num_edicts);
	Con_Printf ("active    :%3i\n", active);
	Con_Printf ("view      :%3i\n", models);
	Con_Printf ("touch     :%3i\n", solid);
	Con_Printf ("step      :%3i\n", step);
	PR_PopQCVM(oldqcvm);
}


/*
==============================================================================

ARCHIVING GLOBALS

FIXME: need to tag constants, doesn't really work
==============================================================================
*/

/*
=============
ED_WriteGlobals
=============
*/
void ED_WriteGlobals (savedata_t *save)
{
	ddef_t		*def;
	int			i;
	int			type;

	fprintf (save->file, "{\n");
	for (i = 0; i < qcvm->progs->numglobaldefs; i++)
	{
		def = &qcvm->globaldefs[i];
		type = def->type;
		if ( !(def->type & DEF_SAVEGLOBAL) )
			continue;
		type &= ~DEF_SAVEGLOBAL;

		if (type != ev_string && type != ev_float && type != ev_entity)
			continue;

		fprintf (save->file, "\"%s\" \"%s\"\n",
			PR_GetSaveString (save, def->s_name),
			PR_UglySaveValueString (save, type, (eval_t *)&save->globals[def->ofs])
		);
	}
	fprintf (save->file, "}\n");
}

/*
=============
ED_ParseGlobals
=============
*/
const char *ED_ParseGlobals (const char *data)
{
	char	keyname[64];
	ddef_t	*key;

	while (1)
	{
	// parse key
		data = COM_Parse (data);
		if (com_token[0] == '}')
			break;
		if (!data)
			Host_Error ("ED_ParseEntity: EOF without closing brace");

		q_strlcpy (keyname, com_token, sizeof(keyname));

	// parse value
		data = COM_Parse (data);
		if (!data)
			Host_Error ("ED_ParseEntity: EOF without closing brace");

		if (com_token[0] == '}')
			Host_Error ("ED_ParseEntity: closing brace without data");

		key = ED_FindGlobal (keyname);
		if (!key)
		{
			Con_Printf ("'%s' is not a global\n", keyname);
			continue;
		}

		if (!ED_ParseEpair ((void *)qcvm->globals, key, com_token, false))
			Host_Error ("ED_ParseGlobals: parse error");
	}
	return data;
}

//============================================================================


/*
=============
ED_NewString
=============
*/
static string_t ED_NewString (const char *string)
{
	char	*new_p;
	int		i, l;
	string_t	num;

	l = strlen(string) + 1;
	num = PR_AllocString (l, &new_p);

	for (i = 0; i < l; i++)
	{
		if (string[i] == '\\' && i < l-1)
		{
			i++;
			if (string[i] == 'n')
				*new_p++ = '\n';
			else
				*new_p++ = '\\';
		}
		else
			*new_p++ = string[i];
	}

	return num;
}

static void ED_RezoneString (string_t *ref, const char *str)
{
	char *buf;
	size_t len = strlen(str)+1;
	size_t id;

	if (*ref)
	{	//if the reference is already a zoned string then free it first.
		id = -1-*ref;
		if (id < qcvm_priv->knownzonesize && (qcvm_priv->knownzone[id>>3] & (1u<<(id&7)))) // QVR: progs_private.h
		{	//okay, it was zoned.
			qcvm_priv->knownzone[id>>3] &= ~(1u<<(id&7)); // QVR: progs_private.h
			buf = (char*)PR_GetString(*ref);
			PR_ClearEngineString(*ref);
			Z_Free(buf);
		}
//		else
//			Con_Warning("ED_RezoneString: string wasn't strzoned\n");	//warnings would trigger from the default cvar value that autocvars are initialised with
	}

	buf = Z_Malloc(len);
	memcpy(buf, str, len);
	id = -1-(*ref = PR_SetEngineString(buf));
	//make sure its flagged as zoned so we can clean up properly after.
	// QVR BEGIN: flags known string id as zoned (PR_UnzoneAll frees it). The bitmap grows with realloc()...
	PR_MarkZonedString(id);
}

/*
QVR: flags known string id as zoned (PR_UnzoneAll frees it). The bitmap grows with realloc() (freed with free(), the
new bytes zeroed), no longer Z_Realloc (archive/ROUND25.md, "Save crash: Z_Realloc"; "norealloc").
*/
void PR_MarkZonedString (size_t id)
{
	if (id >= qcvm_priv->knownzonesize)
	{
		size_t newsize = (id+32)&~(size_t)7;
		size_t oldbytes = (qcvm_priv->knownzonesize+7)>>3, newbytes = (newsize+7)>>3;
		unsigned char *zone = (unsigned char *) realloc (qcvm_priv->knownzone, newbytes);
		if (!zone)
			Sys_Error ("PR_MarkZonedString: failed on allocation of %i bytes", (int)newbytes);
		memset (zone + oldbytes, 0, newbytes - oldbytes);
		qcvm_priv->knownzone = zone;
		qcvm_priv->knownzonesize = newsize;
	}
	qcvm_priv->knownzone[id>>3] |= 1u<<(id&7);
}
// QVR END

/*
=============
ED_ParseEval

Can parse either fields or globals
returns false if error
=============
*/
static qboolean ED_ParseEpair (void *base, ddef_t *key, const char *s, qboolean zoned)
{
	int		i;
	char	string[256]; // QVR: was 128 (COM_ExactFloats: three numbers of up to 60 characters)
	ddef_t	*def;
	char	*v, *w;
	char	*end;
	void	*d;
	dfunction_t	*func;

	d = (void *)((int *)base + key->ofs);

	switch (key->type & ~DEF_SAVEGLOBAL)
	{
	case ev_string:
		if (zoned)	//zoned version allows us to change the strings more freely
			ED_RezoneString((string_t *)d, s);
		else
			*(string_t *)d = ED_NewString(s);
		break;

	case ev_float:
		*(float *)d = atof (s);
		break;

	case ev_vector:
		q_strlcpy (string, s, sizeof(string));
		end = (char *)string + strlen(string);
		v = string;
		w = string;

		for (i = 0; i < 3 && (w <= end); i++) // ericw -- added (w <= end) check
		{
		// set v to the next space (or 0 byte), and change that char to a 0 byte
			while (*v && *v != ' ')
				v++;
			*v = 0;
			((float *)d)[i] = atof (w);
			w = v = v+1;
		}
		// ericw -- fill remaining elements to 0 in case we hit the end of string
		// before reading 3 floats.
		if (i < 3)
		{
			Con_DWarning ("Avoided reading garbage for \"%s\" \"%s\"\n", PR_GetString(key->s_name), s);
			for (; i < 3; i++)
				((float *)d)[i] = 0.0f;
		}
		break;

	case ev_entity:
		// QVR BEGIN: a reference outside the edicts (a damaged or foreign save) is the world, not a Host_Error
		i = atoi (s);
		if (i < 0 || i >= qcvm->max_edicts)
		{
			Con_DWarning ("\"%s\" refers to entity %i, out of range: the world instead\n", PR_GetString (key->s_name), i);
			i = 0;
		}
		*(int *)d = EDICT_TO_PROG(EDICT_NUM(i));
		// QVR END
		break;

	case ev_field:
		def = ED_FindField (s);
		if (!def)
		{
			//johnfitz -- HACK -- suppress error becuase fog/sky fields might not be mentioned in defs.qc
			if (strncmp(s, "sky", 3) && strcmp(s, "fog"))
				Con_DPrintf ("Can't find field %s\n", s);
			return false;
		}
		*(int *)d = G_INT(def->ofs);
		break;

	case ev_function:
		func = ED_FindFunction (s);
		if (!func)
		{
			Con_Printf ("Can't find function %s\n", s);
			return false;
		}
		*(func_t *)d = func - qcvm->functions;
		break;

	default:
		break;
	}
	return true;
}

#include "vr/iw/pr_edict_secondname.c" // QVR: ED_PromoteSecondName: Quoth's second and third names (targetname2, targetname3) (moved out as it was)

/*
====================
ED_ParseEdict

Parses an edict out of the given string, returning the new position
ed should be a properly initialized empty edict.
Used for initial level load and for savegames.
====================
*/
const char *ED_ParseEdict (const char *data, edict_t *ent)
{
	ddef_t		*key;
	char		keyname[256];
	qboolean	anglehack, init;
	int		n;

	init = false;

	// clear it
	if (ent != qcvm->edicts)	// hack
		memset (&ent->v, 0, qcvm->progs->entityfields * 4);

	// go through all the dictionary pairs
	while (1)
	{
		// parse key
		data = COM_Parse (data);
		if (com_token[0] == '}')
			break;
		if (!data)
			Host_Error ("ED_ParseEntity: EOF without closing brace");

		// anglehack is to allow QuakeEd to write single scalar angles
		// and allow them to be turned into vectors. (FIXME...)
		if (!strcmp(com_token, "angle"))
		{
			strcpy (com_token, "angles");
			anglehack = true;
		}
		else
			anglehack = false;

		// FIXME: change light to _light to get rid of this hack
		if (!strcmp(com_token, "light"))
			strcpy (com_token, "light_lev");	// hack for single light def

		q_strlcpy (keyname, com_token, sizeof(keyname));

		// another hack to fix keynames with trailing spaces
		n = strlen(keyname);
		while (n && keyname[n-1] == ' ')
		{
			keyname[n-1] = 0;
			n--;
		}

		// parse value
		// HACK: we allow truncation when reading the wad field,
		// otherwise maps using lots of wads with absolute paths
		// could cause a parse error
		data = COM_ParseEx (data, !strcmp (keyname, "wad") ? CPE_ALLOWTRUNC : CPE_NOTRUNC);
		if (!data)
			Host_Error ("ED_ParseEntity: EOF without closing brace");

		if (com_token[0] == '}')
			Host_Error ("ED_ParseEntity: closing brace without data");

		init = true;

		// keynames with a leading underscore are used for utility comments,
		// and are immediately discarded by quake
		if (keyname[0] == '_')
			continue;

		//johnfitz -- hack to support .alpha even when progs.dat doesn't know about it
		if (!strcmp(keyname, "alpha"))
			ent->alpha = ENTALPHA_ENCODE(Q_atof(com_token));
		//johnfitz

		key = ED_FindField (keyname);
		// QVR BEGIN: in an AD or Copper map, its field takes a key Quake VR has none (of that type) for
		if (qcvm == &sv.qcvm) // QVR: in an AD or Copper map, its field takes a key Quake VR has none (of that type) for
		{
			ddef_t *rkey = ED_FindRulesetKeyField (keyname, key);
			if (rkey)
				key = rkey;
		}
		// QVR END
		if (!key)
		{
			//johnfitz -- HACK -- suppress error becuase fog/sky/alpha fields might not be mentioned in defs.qc
			if (strncmp(keyname, "sky", 3) && strcmp(keyname, "fog") && strcmp(keyname, "alpha"))
				Con_DPrintf ("\"%s\" is not a field\n", keyname); //johnfitz -- was Con_Printf
			continue;
		}

		if (anglehack)
		{
			char	temp[sizeof (com_token)]; // QVR: was [32] and a strcpy: a longer "angle" value (a map's) overflowed it
			q_strlcpy (temp, com_token, sizeof (temp));
			q_snprintf (com_token, sizeof (com_token), "0 %s 0", temp);
		}

		// QVR BEGIN: a map's function key names its mod's function by the mod's own name (an info_notnull's...
		if ((key->type & ~DEF_SAVEGLOBAL) == ev_function && !ED_FindFunction (com_token) && VR_Rules_KeyPrefix () &&
			ED_FindFunction (va ("%s%s", VR_Rules_KeyPrefix (), com_token)))
		{
			// QVR: a map's function key names its mod's function by the mod's own name (an info_notnull's "use"
			// "func_void" in a Copper map): the imported ruleset's renamed one (cu_func_void)
			char renamed[sizeof (com_token)];
			q_snprintf (renamed, sizeof (renamed), "%s%s", VR_Rules_KeyPrefix (), com_token);
			q_strlcpy (com_token, renamed, sizeof (com_token));
		}
		// QVR BEGIN: an older build's save names a function by its old name (ed_renamedfunctions)
		if ((key->type & ~DEF_SAVEGLOBAL) == ev_function && !ED_FindFunction (com_token) && ED_RenamedFunction (com_token) &&
			ED_FindFunction (ED_RenamedFunction (com_token)))
		{
			// QVR: an older build's save names a function by its old name (ed_renamedfunctions)
			Con_DPrintf ("save: %s is %s now\n", com_token, ED_RenamedFunction (com_token));
			q_strlcpy (com_token, ED_RenamedFunction (com_token), sizeof (com_token));
		}
		// QVR END
		if ((key->type & ~DEF_SAVEGLOBAL) == ev_function && !ED_FindFunction (com_token)) // QVR: see ed_missingfunction
		{
			if (q_strcasecmp (ed_missingfunction, com_token))
			{
				q_strlcpy (ed_missingfunction, com_token, sizeof (ed_missingfunction));
				Con_Printf ("Warning: key \"%s\" names a function this progs lacks (%s): ignored\n", keyname, com_token);
			}
			continue;
		}
		// QVR END
		if (!ED_ParseEpair ((void *)&ent->v, key, com_token, qcvm != &sv.qcvm))
			Host_Error ("ED_ParseEdict: parse error");
		// QVR BEGIN: a spawner's monster by name too (Hipnotic's func_spawn asks for both, "spawnclassname"...
		if (!strcmp (keyname, "spawnfunction") && (key->type & ~DEF_SAVEGLOBAL) == ev_function)
		{
			// QVR: a spawner's monster by name too (Hipnotic's func_spawn asks for both, "spawnclassname" the same
			// value; Quoth's info_multispawn names only the function, QUOTH.md): the classname it spawns, unless set
			ddef_t *named = ED_FindField ("spawnclassname");
			if (named && (named->type & ~DEF_SAVEGLOBAL) == ev_string && !*PR_GetString (((int *)&ent->v)[named->ofs]))
			{
				const char *plain = com_token;
				const char *prefix = VR_Rules_KeyPrefix ();
				if (prefix && !strncmp (plain, prefix, strlen (prefix)))
					plain += strlen (prefix); // (the map's own name, not the imported function's: ad_monster_drole)
				ED_ParseEpair ((void *)&ent->v, named, plain, qcvm != &sv.qcvm);
			}
		}
		// QVR END
	}

	if (qcvm == &sv.qcvm && init)
		ED_PromoteSecondName (ent); // QVR: Quoth's second names, before its spawn function reads targetname
	VR_EdictIndex_Touch (ent); // QVR: every field set from the text
	if (!init)
		ED_Free (ent);

	return data;
}

/*
================
ED_IsSkillSelector
================
*/
static qboolean ED_IsSkillSelector (const edict_t *ent)
{
	int skill;
	const char *classname = PR_GetString (ent->v.classname);

	if (strcmp (classname, "trigger_setskill") == 0 || strcmp (classname, "target_setskill") == 0)
		return true;
	if (strcmp (classname, "info_command") == 0 && (int)ent->v.message != 0 && sscanf (PR_GetString (ent->v.message), "skill %d", &skill) == 1)
		return true;

	return false;
}


/*
================
ED_LoadFromFile

The entities are directly placed in the array, rather than allocated with
ED_Alloc, because otherwise an error loading the map would have entity
number references out of order.

Creates a server's entity / program execution context by
parsing textual entity definitions out of an ent file.

Used for both fresh maps and savegame loads.  A fresh map would also need
to call ED_CallSpawnFunctions () to let the objects initialize themselves.
================
*/
// QVR BEGIN: the spawn function for a classname by the map's ruleset (vr_rules.cpp VR_Rules_SpawnName): Quake VR's, or an
// imported ruleset's version (AD's ad_<classname>) where that ruleset plays it, or outside it for the classnames it
// spawns anywhere (AD's artifacts, pickups, ladders and monsters); NULL: none.
static dfunction_t *ED_SpawnFunction (const char *classname)
{
	const char *name = VR_Rules_SpawnName (classname, ED_FindFunction (classname) != NULL);
	return name ? ED_FindFunction (name) : NULL;
}

// QVR: an Enemy Count copy waiting for the map to spawn: its monster's keys in the map's text, its monster, which copy
typedef struct
{
	const char	*keys;
	int		orig;
	int		k;
	dfunction_t	*func;
} edcopy_t;

static void ED_CallSpawn (edict_t *ent, dfunction_t *func)
{
	SV_ReserveSignonSpace (512);

	pr_global_struct->self = EDICT_TO_PROG(ent);
	PR_ExecuteProgram (func - qcvm->functions);
	VR_OnEntitySpawned (ent); // QVR
}
// QVR END

void ED_LoadFromFile (const char *data)
{
	const char	*classname;
	const char	*entkeys; // QVR: the entity's keys' text (Enemy Count's copies)
	dfunction_t	*func;
	edict_t		*ent = NULL;
	int		inhibit = 0;
	// QVR BEGIN: Enemy Count's copies to spawn after the map
	int		copies, k;
	string_t	mapclass;
	edcopy_t	*pending = NULL; // QVR: Enemy Count's copies to spawn after the map
	int		npending = 0, maxpending = 0;

	const host_local_t *local = Host_LocalClient ();
	int		entcount = 0, entdone = 0; // QVR: the loading panel's count (flatloadbar)
	qboolean	quoted = false;
	const char	*scan;
	// QVR END

	pr_global_struct->time = qcvm->time;

	// QVR BEGIN: the entities, their braces outside quotes (a few hundred KB: well under a ms)
	for (scan = data; local && *scan; scan++)
	{
		if (*scan == '"')
			quoted = !quoted;
		else if (*scan == '{' && !quoted)
			entcount++;
	}
	// QVR END

	// parse ents
	while (1)
	{
		if (local) // QVR BEGIN: only the local loading panel consumes progress
			local->loadCount (entdone, entcount);
		// QVR END
		// parse the opening brace
		data = COM_Parse (data);
		if (!data)
			break;
		if (com_token[0] != '{')
			Host_Error ("ED_LoadFromFile: found %s when expecting {",com_token);
		entdone++; // QVR

		if (!ent)
			ent = EDICT_NUM(0);
		else
			ent = ED_Alloc ();
		entkeys = data; // QVR: its keys, parsed again for the run's copies of a monster (below)
		data = ED_ParseEdict (data, ent);

		if (!ent->v.classname)
		{
			Con_SafePrintf ("No classname for:\n"); //johnfitz -- was Con_Printf
			ED_Print (ent);
			ED_Free (ent);
			continue;
		}

		classname = PR_GetString (ent->v.classname);

		if (sv.mapchecks.active)
		{
			int skillflags = (int)ent->v.spawnflags & (SPAWNFLAG_NOT_EASY|SPAWNFLAG_NOT_MEDIUM|SPAWNFLAG_NOT_HARD);
			if (!(skillflags & SPAWNFLAG_NOT_EASY))
				sv.mapchecks.skill_ents[0]++;
			if (!(skillflags & SPAWNFLAG_NOT_MEDIUM))
				sv.mapchecks.skill_ents[1]++;
			if (!(skillflags & SPAWNFLAG_NOT_HARD))
				sv.mapchecks.skill_ents[2]++;

			if (strcmp (classname, "trigger_changelevel") == 0)
			{
				ddef_t *mapfield = ED_FindField ("map");
				sv.mapchecks.trigger_changelevel++;
				if (mapfield && (mapfield->type & ~DEF_SAVEGLOBAL) == ev_string)
				{
					eval_t		*val = GetEdictFieldValue (ent, mapfield->ofs);
					const char	*map = COM_SkipSpace (PR_GetString (val->string));
					if (*map)
					{
						sv.mapchecks.changelevel = map;
						sv.mapchecks.valid_changelevel++;
					}
				}
			}
			else if (ED_IsSkillSelector (ent))
				sv.mapchecks.skill_triggers++;
			else if (strcmp (classname, "info_intermission") == 0)
				sv.mapchecks.intermission++;
			else if (strcmp (classname, "info_player_coop") == 0)
				sv.mapchecks.coop_spawns++;
			else if (strcmp (classname, "info_player_deathmatch") == 0)
				sv.mapchecks.dm_spawns++;
		}

		// remove things from different skill levels or deathmatch
		if (deathmatch.value)
		{
			if (((int)ent->v.spawnflags & SPAWNFLAG_NOT_DEATHMATCH))
			{
				ED_Free (ent);
				inhibit++;
				continue;
			}
		}
		else if ((current_skill == 0 && ((int)ent->v.spawnflags & SPAWNFLAG_NOT_EASY))
				|| (current_skill == 1 && ((int)ent->v.spawnflags & SPAWNFLAG_NOT_MEDIUM))
				|| (current_skill >= 2 && ((int)ent->v.spawnflags & SPAWNFLAG_NOT_HARD)) )
		{
			ED_Free (ent);
			inhibit++;
			continue;
		}

		// remove monsters if nomonsters is set
		if (sv.nomonsters && !Q_strncmp (classname, "monster_", 8))
		{
			ED_Free (ent);
			inhibit++;
			continue;
		}


		// QVR BEGIN: the run's enemy mutators (QC vr_run_enemyrandom.qc, vr_run_enemycount.qc; MUTATORS.md): a map's monster
		// swapped for another kind before it spawns (Randomized Enemies), the number of copies of it to spawn after it
		// (Enemy Count). A kind with no spawn function here: the map's own.
		mapclass = ent->v.classname;
		copies = VR_Run_MonsterSpawning (ent);
		classname = PR_GetString (ent->v.classname);
		// QVR END

//
// immediately call spawn function
//
	// look for the spawn function
		// QVR BEGIN: read by the client from the map (vr_worldui.cpp)
		func = ED_SpawnFunction (classname);
		if (!func && ent->v.classname != mapclass)
		{
			ent->v.classname = mapclass;
			VR_EdictIndex_Touch (ent);
			classname = PR_GetString (mapclass);
			func = ED_SpawnFunction (classname);
		}

		if (!func && classname && !q_strcasecmp (classname, QVR_WORLDUI_CLASS)) // QVR: read by the client from the map (vr_worldui.cpp)
		{
			ED_Free (ent);
			continue;
		}
		// QVR END

		if (!func)
		{
			Con_SafePrintf ("No spawn function for:\n"); //johnfitz -- was Con_Printf
			ED_Print (ent);
			ED_Free (ent);
			continue;
		}

		// QVR BEGIN: the start-up trace notes a slow spawn function (startupfast)
		{
			double spawnstart = Sys_DoubleTime (); // QVR: the start-up trace notes a slow spawn function (startupfast)
			ED_CallSpawn (ent, func); // QVR: was SV_ReserveSignonSpace and the spawn function's run (ED_CallSpawn: its hooks)
			if (Sys_DoubleTime () - spawnstart >= 0.02) // QVR
				VR_StepSlowCommand (va ("spawn %s", PR_GetString (func->s_name)), Sys_DoubleTime () - spawnstart); // QVR
		}
		// QVR END

		// QVR BEGIN: a swapped-in kind whose spawn function removed it (its data short of what its probe said: AD's kinds set
		// their model later, so a missing model is no sign) is refused on this map (QC VR_Run_KindRefused: the monster count as before it) and the
		// monster's keys spawn again, swapped without that kind (or as the map's own): a counted monster never goes
		for (k = 0; k < 4 && ent->v.classname != mapclass && ent->free; k++)
		{
			VR_Run_MonsterRefused (ent);
			if (!ent->free)
				ED_Free (ent);
			ent = ED_Alloc ();
			ED_ParseEdict (entkeys, ent);
			copies = k < 3 ? VR_Run_MonsterSpawning (ent) : 0; // (the last try: the map's own kind)
			if (k == 3)
				ent->v.classname = mapclass;
			func = ED_SpawnFunction (PR_GetString (ent->v.classname));
			if (!func)
			{
				ent->v.classname = mapclass;
				func = ED_SpawnFunction (PR_GetString (mapclass));
			}
			if (!func)
			{
				ED_Free (ent);
				break;
			}
			ED_CallSpawn (ent, func);
		}
		if (ent->free)
			continue;

		// QVR: Enemy Count's copies, spawned once the whole map has (below: their room is found among all of it)
		for (k = 1; k <= copies; k++)
		{
			if (npending == maxpending)
			{
				maxpending = maxpending ? maxpending * 2 : 64;
				pending = (edcopy_t *) realloc (pending, maxpending * sizeof (*pending));
				if (!pending)
					Sys_Error ("ED_LoadFromFile: out of memory for the copies");
			}
			pending[npending].keys = entkeys;
			pending[npending].orig = NUM_FOR_EDICT (ent);
			pending[npending].k = k;
			pending[npending].func = func;
			npending++;
		}
		// QVR END
	}

	// QVR BEGIN: Enemy Count's copies: each its monster's own keys parsed again, placed beside it by QC with the whole map
	// spawned (none: no room, or its monster gone)
	for (k = 0; k < npending; k++)
	{
		edict_t *orig = EDICT_NUM (pending[k].orig);
		edict_t *copy;
		if (orig->free)
			continue;
		copy = ED_Alloc ();
		ED_ParseEdict (pending[k].keys, copy);
		if (!VR_Run_MonsterCopy (copy, orig, pending[k].k))
		{
			ED_Free (copy);
			continue;
		}
		ED_CallSpawn (copy, pending[k].func);
		if (!copy->free)
			VR_Run_MonsterCopied (copy, orig);
	}
	free (pending);
	// QVR END

	Con_DPrintf ("%i entities inhibited\n", inhibit);
}

void PR_UnzoneAll(void)
{	//called to clean up all zoned strings.
	while (qcvm_priv->knownzonesize --> 0) // QVR: progs_private.h
	{
		size_t id = qcvm_priv->knownzonesize; // QVR: progs_private.h
		if (qcvm_priv->knownzone[id>>3] & (1u<<(id&7)))
		{
			string_t s = -1-(int)id;
			char *ptr = (char*)PR_GetString(s);
			PR_ClearEngineString(s);
			Z_Free(ptr);
		}
	}
	free(qcvm_priv->knownzone); // QVR: realloc'd (PR_MarkZonedString)
	qcvm_priv->knownzonesize = 0;
	qcvm_priv->knownzone = NULL;
}

/*
===============
PR_ShutdownExtensions

called at map end
===============
*/
void PR_ShutdownExtensions (void)
{
	PR_UnzoneAll();
	// QVR: no client VM picture cache
}

THREAD_LOCAL qcvm_t			*qcvm;
THREAD_LOCAL globalvars_t	*pr_global_struct;

void PR_SwitchQCVM(qcvm_t *nvm)
{
	if (qcvm && nvm)
		Sys_Error("PR_SwitchQCVM: A qcvm was already active");
	qcvm = nvm;
	if (qcvm)
		pr_global_struct = (globalvars_t*)qcvm->globals;
	else
		pr_global_struct = NULL;
}

void PR_PushQCVM(qcvm_t *newvm, qcvm_t **oldvm)
{
	*oldvm = qcvm;
	PR_SwitchQCVM(NULL);
	PR_SwitchQCVM(newvm);
}

void PR_PopQCVM(qcvm_t *oldvm)
{
	PR_SwitchQCVM(NULL);
	PR_SwitchQCVM(oldvm);
}

void PR_ClearProgs(qcvm_t *vm)
{
	qcvm_t *oldvm = qcvm;
	if (!vm->progs)
		return;	//wasn't loaded.
	if (vm == &sv.qcvm)
		Host_WaitForSaveThread ();
	qcvm = NULL;
	PR_SwitchQCVM(vm);
	PR_ShutdownExtensions();

	free ((void *)qcvm_priv->knownstrings); // QVR: realloc'd (PR_AllocStringSlot)
	VR_HeapFree(qcvm->edicts); // ericw -- sv.edicts switched to use malloc()
	if (qcvm->fielddefs != (ddef_t *)((byte *)qcvm->progs + qcvm->progs->ofs_fielddefs))
		VR_HeapFree(qcvm->fielddefs); // QVR: the counted heap (was free/malloc/realloc)
	memset(qcvm, 0, sizeof(*qcvm));

	qcvm = NULL;
	PR_SwitchQCVM(oldvm);
}

static func_t PR_FindExtFunction(const char *entryname)
{	//depends on 0 being an invalid function,
	dfunction_t *func = ED_FindFunction(entryname);
	if (func)
		return func - qcvm->functions;
	return 0;
}

// QVR: no client VM extension globals

void PR_AutoCvarChanged(cvar_t *var)
{
	char *n;
	ddef_t *glob;
	qcvm_t *oldqcvm = qcvm;
	PR_SwitchQCVM(NULL);
	if (sv.active)
	{
		PR_SwitchQCVM(&sv.qcvm);
		n = va("autocvar_%s", var->name);
		glob = ED_FindGlobal(n);
		if (glob)
		{
			if (!ED_ParseEpair ((void *)qcvm->globals, glob, var->string, true))
				Con_Warning("EXT: Unable to configure %s\n", n);
		}
		PR_SwitchQCVM(NULL);
	}
	// QVR: only the server VM has autocvars
	PR_SwitchQCVM(oldqcvm);
}

/*
===============
PR_EnableExtensions

called at map start
===============
*/
void PR_EnableExtensions (void)
{
	unsigned int i;
	unsigned int numautocvars = 0;

	if (!pr_checkextension.value && qcvm == &sv.qcvm)
	{
		Con_DPrintf("not enabling qc extensions\n");
		return;
	}

	// QVR: the one supported server command hook
	qcvm->extfuncs.SV_ParseClientCommand = PR_FindExtFunction("SV_ParseClientCommand");

	//autocvars
	for (i = 0; i < (unsigned int)qcvm->progs->numglobaldefs; i++)
	{
		const char *n = PR_GetString(qcvm->globaldefs[i].s_name);
		if (!strncmp(n, "autocvar_", 9))
		{
			//really crappy approach
			cvar_t *var = Cvar_Create(n + 9, PR_UglyValueString (qcvm->globaldefs[i].type, (eval_t*)(qcvm->globals + qcvm->globaldefs[i].ofs)));
			numautocvars++;
			if (!var)
				continue;	//name conflicts with a command?

			if (!ED_ParseEpair ((void *)qcvm->globals, &qcvm->globaldefs[i], var->string, true))
				Con_Warning("EXT: Unable to configure %s\n", n);
			var->flags |= CVAR_AUTOCVAR;
		}
	}
	if (numautocvars)
		Con_DPrintf2("Found %i autocvars\n", numautocvars);
}

//makes sure extension fields are actually registered so they can be used for mappers without qc changes. eg so scale can be used.
static void PR_MergeEngineFieldDefs (void)
{
	struct {
		const char *fname;
		etype_t type;
		int newidx;
	} extrafields[] =
	{	//table of engine fields to add. we'll be using ED_FindFieldOffset for these later.
		//this is useful for fields that should be defined for mappers which are not defined by the mod.
		//future note: mutators will need to edit the mutator's globaldefs table too. remember to handle vectors and their 3 globals too.
		{"alpha",			ev_float},	//just because we can (though its already handled in a weird hacky way)
		{"scale",			ev_float},	//hurrah for being able to rescale entities.
		{"emiteffectnum",	ev_float},	//constantly emitting particles, even without moving.
		{"traileffectnum",	ev_float},	//custom effect for trails
		//{"glow_size",		ev_float},	//deprecated particle trail rubbish
		//{"glow_color",	ev_float},	//deprecated particle trail rubbish
		{"tag_entity",		ev_float},	//for setattachment to not bug out when omitted.
		{"tag_index",		ev_float},	//for setattachment to not bug out when omitted.
		{"modelflags",		ev_float},	//deprecated rubbish to fill the high 8 bits of effects.
		//{"vw_index",		ev_float},	//modelindex2
		//{"pflags",		ev_float},	//for rtlights
		//{"drawflags",		ev_float},	//hexen2 compat
		//{"abslight",		ev_float},	//hexen2 compat
		{"colormod",		ev_vector},	//lighting tints
		//{"glowmod",		ev_vector},	//fullbright tints
		//{"fatness",		ev_float},	//bloated rendering...
		//{"gravitydir",	ev_vector},	//says which direction gravity should act for this ent...

	};
	int maxofs = qcvm->progs->entityfields;
	int maxdefs = qcvm->progs->numfielddefs;
	unsigned int j, a;

	//figure out where stuff goes
	for (j = 0; j < countof(extrafields); j++)
	{
		extrafields[j].newidx = ED_FindFieldOffset(extrafields[j].fname);
		if (extrafields[j].newidx < 0)
		{
			extrafields[j].newidx = maxofs;
			maxdefs++;
			if (extrafields[j].type == ev_vector)
				maxdefs+=3;
			maxofs+=type_size[extrafields[j].type];
		}
	}

	if (maxdefs != qcvm->progs->numfielddefs)
	{	//we now know how many entries we need to add...
		ddef_t *olddefs = qcvm->fielddefs;
		qcvm->fielddefs = VR_HeapMalloc(maxdefs * sizeof(*qcvm->fielddefs)); // QVR: the counted heap (was free/malloc/realloc)
		if (!qcvm->fielddefs)
			Sys_Error ("PR_MergeEngineFieldDefs: out of memory (%d defs)", maxdefs);
		memcpy(qcvm->fielddefs, olddefs, qcvm->progs->numfielddefs*sizeof(*qcvm->fielddefs));
		if (olddefs != (ddef_t *)((byte *)qcvm->progs + qcvm->progs->ofs_fielddefs))
			VR_HeapFree(olddefs); // QVR: the counted heap (was free/malloc/realloc)

		//allocate the extra defs
		for (j = 0; j < countof(extrafields); j++)
		{
			if (extrafields[j].newidx >= qcvm->progs->entityfields && extrafields[j].newidx < maxofs)
			{	//looks like its new. make sure ED_FindField can find it.
				qcvm->fielddefs[qcvm->progs->numfielddefs].ofs = extrafields[j].newidx;
				qcvm->fielddefs[qcvm->progs->numfielddefs].type = extrafields[j].type;
				qcvm->fielddefs[qcvm->progs->numfielddefs].s_name = ED_NewString(extrafields[j].fname);
				qcvm->progs->numfielddefs++;

				if (extrafields[j].type == ev_vector)
				{	//vectors are weird and annoying.
					for (a = 0; a < 3; a++)
					{
						qcvm->fielddefs[qcvm->progs->numfielddefs].ofs = extrafields[j].newidx+a;
						qcvm->fielddefs[qcvm->progs->numfielddefs].type = ev_float;
						qcvm->fielddefs[qcvm->progs->numfielddefs].s_name = ED_NewString(va("%s_%c", extrafields[j].fname, 'x'+a));
						qcvm->progs->numfielddefs++;
					}
				}
			}
		}
		qcvm->progs->entityfields = maxofs;
	}
}

extern void PF_Fixme (void);

/*
===============
PR_InitBuiltins
===============
*/
static void PR_InitBuiltins (void)
{
	dfunction_t	*func;
	const char	*name;
	int			i, j;

	for (i = 0; i < MAX_BUILTINS; i++)
		qcvm->builtins[i] = PF_Fixme;

	for (i = MAX_BUILTINS - 2, j = 0; j < pr_numbuiltindefs; j++)
	{
		builtindef_t *def = &pr_builtindefs[j];
		builtin_t func = def->ssqcfunc; // QVR: server VM only
		if (!def->number)
			def->number = i--;
		if (func)
		{
			qcvm->builtins[def->number] = func;
			qcvm_priv->builtin_ext[def->number] = def->ext; // QVR: progs_private.h
		}
	}

	qcvm->numbuiltins = MAX_BUILTINS;

	// remap progs functions with id 0
	for (i = 0; i < qcvm->progs->numfunctions; i++)
	{
		func = &qcvm->functions[i];
		if (func->first_statement || func->parm_start || func->locals)
			continue;

		name = PR_GetString (func->s_name);
		for (j = 0; j < pr_numbuiltindefs; j++)
		{
			builtindef_t *def = &pr_builtindefs[j];
			if (!strcmp (name, def->name))
			{
				func->first_statement = -def->number;
				break;
			}
		}
	}
}

// QVR BEGIN: a `= #0` builtin neither the engine's table nor the VR builtins (VR_OnProgsLoaded) bound...
/*
===============
PR_WarnUnboundBuiltins

QVR: a `= #0` builtin neither the engine's table nor the VR builtins (VR_OnProgsLoaded) bound stays at statement 0
and silently returns 0 (strstrofs did, so `strstrofs(...) >= 0` was always true): name them under `developer`.
===============
*/
static void PR_WarnUnboundBuiltins (void)
{
	int i;
	if (qcvm != &sv.qcvm)
		return; // (a client VM's progs never get the VR builtins: VR_OnProgsLoaded binds the server's only)
	for (i = 1; i < qcvm->progs->numfunctions; i++)
	{
		const dfunction_t *func = &qcvm->functions[i];
		const char *name = PR_GetString (func->s_name);
		if (!func->first_statement && !func->parm_start && !func->locals && name[0])
			Con_DWarning ("builtin \"%s\" (#0) not implemented: calls to it return 0\n", name);
	}
}
// QVR END

/*
===============
PR_HasGlobal
===============
*/
static qboolean PR_HasGlobal (const char *name, float value)
{
	ddef_t *g = ED_FindGlobal (name);
	return g && (g->type & ~DEF_SAVEGLOBAL) == ev_float && G_FLOAT (g->ofs) == value;
}


/*
===============
PR_FindSupportedEffects

Checks for the presence of Quake 2021 release effects flags and returns a mask
with the correspondings bits either on or off depending on the result, in order
to avoid conflicts (e.g. Arcane Dimensions uses bit 32 for its explosions)
===============
*/
static int PR_FindSupportedEffects (void)
{
	qboolean isqex = 
		PR_HasGlobal ("EF_QUADLIGHT", EF_QEX_QUADLIGHT) &&
		(PR_HasGlobal ("EF_PENTLIGHT", EF_QEX_PENTALIGHT) || PR_HasGlobal ("EF_PENTALIGHT", EF_QEX_PENTALIGHT))
	;
	return isqex ? -1 : -1 & ~(EF_QEX_QUADLIGHT|EF_QEX_PENTALIGHT|EF_QEX_CANDLELIGHT);
}


/*
===============
PR_PatchRereleaseBuiltins

Quake 2021 release update 1 adds bprint/sprint/centerprint builtins with new id's
(see https://steamcommunity.com/games/2310/announcements/detail/2943653788150871156)
This function patches them back to use the old indices
===============
*/
static void PR_PatchRereleaseBuiltins (void)
{
	dfunction_t *f;
	if ((f = ED_FindFunction ("centerprint")) != NULL && f->first_statement == -90)
		f->first_statement = -73;
	if ((f = ED_FindFunction ("bprint")) != NULL && f->first_statement == -91)
		f->first_statement = -23;
	if ((f = ED_FindFunction ("sprint")) != NULL && f->first_statement == -92)
		f->first_statement = -24;
}

/*
===============
PR_FindSavegameFields

Determines which fields should be stored in savefiles
===============
*/
// QVR BEGIN: whether the field is a vector field's _x, _y or _z (a float named so, at that vector's offset plus 0, 1 or 2):
// saved as part of the vector. The stock test (any name whose next-to-last character is '_') also dropped plain fields
// such as vr_kd_chance_h from every save, so a loaded game's monsters had no knockdown chance and no shove, leg grab or
// lift made an active ragdoll (archive/ROUND22.md, "No active ragdolls after a load").
static qboolean PR_IsVectorComponentField (const ddef_t *field)
{
	const char *name = PR_GetString (field->s_name);
	size_t len = strlen (name);
	int axis, i;
	if (len < 3 || name[len - 2] != '_' || (field->type & ~DEF_SAVEGLOBAL) != ev_float)
		return false;
	axis = name[len - 1] - 'x';
	if (axis < 0 || axis > 2)
		return false;
	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		const ddef_t *v = &qcvm->fielddefs[i];
		if ((v->type & ~DEF_SAVEGLOBAL) == ev_vector && v->ofs + axis == field->ofs)
		{
			const char *vname = PR_GetString (v->s_name);
			if (strlen (vname) == len - 2 && !strncmp (vname, name, len - 2))
				return true;
		}
	}
	return false;
}
// QVR END

static void PR_FindSavegameFields (void)
{
	int i;
	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		ddef_t *field = &qcvm->fielddefs[i];
		if (!PR_IsVectorComponentField (field)) // skip _x, _y, _z vars (QVR: was the name's '_' test, above)
			field->type |= DEF_SAVEGLOBAL;
	}
}

/*
===============
PR_FindEntityFields

Finds all the .entity fields (used by r_showbboxes & co for identifying entity links)
===============
*/
static void PR_FindEntityFields (void)
{
	int i, count;

	count = 0;
	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		ddef_t *field = &qcvm->fielddefs[i];
		if ((field->type & ~DEF_SAVEGLOBAL) == ev_entity)
			count++;
	}

	qcvm->numentityfields = count;
	qcvm->entityfieldofs = (int *) Hunk_AllocName (qcvm->numentityfields * sizeof (int), "entityfieldofs");
	qcvm->entityfields = (ddef_t **) Hunk_AllocName (qcvm->numentityfields * sizeof (ddef_t*), "entityfields");

	count = 0;
	for (i = 1; i < qcvm->progs->numfielddefs; i++)
	{
		ddef_t *field = &qcvm->fielddefs[i];
		if ((field->type & ~DEF_SAVEGLOBAL) == ev_entity)
		{
			qcvm->entityfieldofs[count] = field->ofs*4;
			qcvm->entityfields[count] = field;
			count++;
		}
	}
}

/*
===============
PR_CompareFunction
===============
*/
static int PR_CompareFunction (const void *pa, const void *pb)
{
	const dfunction_t *fa = &qcvm->functions[*(const int *)pa];
	const dfunction_t *fb = &qcvm->functions[*(const int *)pb];
	return fa->first_statement - fb->first_statement;
}

/*
===============
PR_FindFunctionRanges
===============
*/
static void PR_FindFunctionRanges (void)
{
	int		i, mark;
	int		*order;

	qcvm->functionsizes = (int *) Hunk_AllocName (qcvm->progs->numfunctions * sizeof (*order), "func_sizes");
	mark = Hunk_LowMark ();

	order = (int *) Hunk_Alloc (qcvm->progs->numfunctions * sizeof (*order)); // QVR: was Hunk_AllocNoFill (zone.c has none now)
	for (i = 0; i < qcvm->progs->numfunctions; i++)
		order[i] = i;
	qsort (order, qcvm->progs->numfunctions, sizeof (*order), &PR_CompareFunction);

	for (i = 0; i < qcvm->progs->numfunctions; i++)
	{
		dfunction_t *f = &qcvm->functions[order[i]];
		if (f->first_statement <= 0)
			continue;
		if (i == qcvm->progs->numfunctions - 1)
			qcvm->functionsizes[order[i]] = qcvm->progs->numstatements - f->first_statement;
		else
			qcvm->functionsizes[order[i]] = qcvm->functions[order[i + 1]].first_statement - f->first_statement;
	}

	Hunk_FreeToLowMark (mark);
}

/*
===============
PR_FillOffsetTables
===============
*/
static void PR_FillOffsetTables (void)
{
	int		pass, i, maxofs, *data;
	struct
	{
		int			**offsets;
		int			*maxofs;
		int			numdefs;
		ddef_t		*defs;
		const char	*allocname;
	}
	passes[] =
	{
		{ &qcvm->ofstofield,	&qcvm->maxfieldofs,		qcvm->progs->numfielddefs,	qcvm->fielddefs,	"ofstofield"	},
		// QVR: was ofstoglobal too (ED_GlobalAtOfs, for the interpreter's trace)
	};

	for (pass = 0; pass < (int) Q_COUNTOF (passes); pass++)
	{
		// find maximum offset
		for (i = 1, maxofs = 0; i < passes[pass].numdefs; i++)
			maxofs = q_max (maxofs, passes[pass].defs[i].ofs);
		*passes[pass].maxofs = maxofs;

		// alloc table and fill it with -1
		data = *passes[pass].offsets = (int *) Hunk_AllocName ((maxofs + 1) * sizeof (int), passes[pass].allocname); // QVR: was Hunk_AllocNameNoFill
		for (i = 0; i <= maxofs; i++)
			data[i] = -1;

		// fill actual offsets in descending order so that earlier defs are written last
		// this preserves the behavior of ED_FieldAtOfs/ED_GlobalAtOfs, which stopped at the first match
		for (i = passes[pass].numdefs - 1; i > 0; i--)
			data[passes[pass].defs[i].ofs] = i;
	}
}

/*
===============
PR_LoadProgs
===============
*/
qboolean PR_LoadProgs (const char *filename, qboolean fatal)
{
	int			i, builtincrc; // QVR: was int i (the built-in image's CRC)
	qboolean	known, is32; // QVR: FTE's extended kinds (below)

	PR_ClearProgs(qcvm);	//just in case.

	// QVR BEGIN (vmremove): no QuakeC interpreter. The server's progs is the game code's built-in image (vr_qccpp.cpp: its
	// tables, CRC progs.dat's at the switch); no progs file is read: CSQC's csprogs.dat is never loaded, and a mod's own
	// progs.dat is refused (fatal: the server's spawn ends with the reason, VR_QCCpp_BuiltinProgs)
	builtincrc = -1;
	qcvm->progs = (dprograms_t *)VR_QCCpp_BuiltinProgs (filename, &com_filesize, &builtincrc, fatal);
	// QVR END
	if (!qcvm->progs)
		return false;
	Con_DPrintf ("Programs occupy %" SDL_PRIs64 "K.\n", com_filesize/1024);

	qcvm->crc = (unsigned short)builtincrc;
	VR_StepNote ("%s: %" SDL_PRIs64 " bytes, CRC %u", filename, com_filesize, (unsigned) qcvm->crc); // QVR: the start-up trace

	// byte swap the header
	for (i = 0; i < (int) sizeof(*qcvm->progs) / 4; i++)
		((int *)qcvm->progs)[i] = LittleLong ( ((int *)qcvm->progs)[i] );

	// QVR BEGIN: id's version 6 (16-bit statements and defs), or FTE's extended version 7 in its 16- or 32-bit kind (our
	// own progs: FTEQCC -Ffte32). A compressed one, or another kind, is refused like a wrong version.
	known = qcvm->progs->version == PROG_VERSION;
	is32 = false;
	if (qcvm->progs->version == PROG_EXTENDEDVERSION && com_filesize >= (int)(sizeof(dprograms_t) + sizeof(dprograms_ext_t)))
	{
		dprograms_ext_t *ext = (dprograms_ext_t *)(qcvm->progs + 1);
		for (i = 0; i < (int) sizeof(*ext) / 4; i++)
			((int *)ext)[i] = LittleLong ( ((int *)ext)[i] );
		if (!ext->blockscompressed && (ext->secondaryversion == PROG_SECONDARYVERSION16 || ext->secondaryversion == PROG_SECONDARYVERSION32))
		{
			known = true;
			is32 = ext->secondaryversion == PROG_SECONDARYVERSION32;
		}
	}
	qcvm->progs32 = is32;
	if (known)
		Con_DPrintf ("%s: %s statements and defs, %d globals\n", filename, is32 ? "32-bit (FTE32)" : "16-bit", qcvm->progs->numglobals);

	if (!known)
	{
		if (fatal)
			Host_Error ("%s has wrong version number (%i should be %i, or %i in FTE's uncompressed 16/32-bit kind)", filename, qcvm->progs->version, PROG_VERSION, PROG_EXTENDEDVERSION);
		else
		{
			Con_Printf("%s ABI set not supported\n", filename);
			qcvm->progs = NULL;
			return false;
		}
	}
	// QVR END

	if (qcvm->progs->crc != PROGHEADER_CRC) // QVR: (the built-in image's: progdefs.h out of date)
		Host_Error ("%s system vars have been modified, progdefs.h is out of date", filename);

	qcvm->functions = (dfunction_t *)((byte *)qcvm->progs + qcvm->progs->ofs_functions);
	qcvm->strings = (char *)qcvm->progs + qcvm->progs->ofs_strings;
	if (qcvm->progs->ofs_strings + qcvm->progs->numstrings >= com_filesize)
		Host_Error ("progs.dat strings go past end of file\n");

	// initialize the strings
	qcvm_priv->numknownstrings = 0; // QVR: progs_private.h
	qcvm_priv->maxknownstrings = 0;
	qcvm->stringssize = qcvm->progs->numstrings;
	free ((void *)qcvm_priv->knownstrings); // QVR: realloc'd (PR_AllocStringSlot)
	qcvm_priv->knownstrings = NULL;
	qcvm_priv->firstfreeknownstring = NULL;
	PR_SetEngineString("");
	// QVR: was the defs' and statements' pointers set here (below, by the kind)

	qcvm->globals = (float *)((byte *)qcvm->progs + qcvm->progs->ofs_globals);
	pr_global_struct = (globalvars_t*)qcvm->globals;

	// QVR BEGIN: byte swap the lumps; a 16-bit progs' statements and defs are widened into the 32-bit in-memory form (its field
	// defs on the heap, as PR_MergeEngineFieldDefs and PR_ClearProgs expect of defs not in the file)
	if (is32)
	{
		qcvm->globaldefs = (ddef_t *)((byte *)qcvm->progs + qcvm->progs->ofs_globaldefs);
		qcvm->fielddefs = (ddef_t *)((byte *)qcvm->progs + qcvm->progs->ofs_fielddefs);
		qcvm->statements = (dstatement_t *)((byte *)qcvm->progs + qcvm->progs->ofs_statements);
		for (i = 0; i < qcvm->progs->numstatements; i++)
		{
			qcvm->statements[i].op = LittleLong(qcvm->statements[i].op);
			qcvm->statements[i].a = LittleLong(qcvm->statements[i].a);
			qcvm->statements[i].b = LittleLong(qcvm->statements[i].b);
			qcvm->statements[i].c = LittleLong(qcvm->statements[i].c);
		}
		for (i = 0; i < qcvm->progs->numglobaldefs; i++)
		{
			qcvm->globaldefs[i].type = LittleLong (qcvm->globaldefs[i].type);
			qcvm->globaldefs[i].ofs = LittleLong (qcvm->globaldefs[i].ofs);
			qcvm->globaldefs[i].s_name = LittleLong (qcvm->globaldefs[i].s_name);
		}
		for (i = 0; i < qcvm->progs->numfielddefs; i++)
		{
			qcvm->fielddefs[i].type = LittleLong (qcvm->fielddefs[i].type);
			qcvm->fielddefs[i].ofs = LittleLong (qcvm->fielddefs[i].ofs);
			qcvm->fielddefs[i].s_name = LittleLong (qcvm->fielddefs[i].s_name);
		}
	}
	else
	{
		const dstatement16_t *st16 = (const dstatement16_t *)((byte *)qcvm->progs + qcvm->progs->ofs_statements);
		const ddef16_t *gd16 = (const ddef16_t *)((byte *)qcvm->progs + qcvm->progs->ofs_globaldefs);
		const ddef16_t *fd16 = (const ddef16_t *)((byte *)qcvm->progs + qcvm->progs->ofs_fielddefs);
		qcvm->statements = (dstatement_t *) Hunk_AllocName (qcvm->progs->numstatements * sizeof(dstatement_t), "progsst");
		qcvm->globaldefs = (ddef_t *) Hunk_AllocName (qcvm->progs->numglobaldefs * sizeof(ddef_t), "progsdef");
		qcvm->fielddefs = (ddef_t *) VR_HeapMalloc (q_max(qcvm->progs->numfielddefs, 1) * sizeof(ddef_t)); // QVR: the counted heap (was free/malloc/realloc)
		if (!qcvm->fielddefs)
			Sys_Error ("PR_LoadProgs: out of memory (%d field defs)", qcvm->progs->numfielddefs);
		for (i = 0; i < qcvm->progs->numstatements; i++)
		{
			dstatement_t *st = &qcvm->statements[i];
			st->op = (unsigned short)LittleShort(st16[i].op);
			st->a = (unsigned short)LittleShort(st16[i].a);
			st->b = (unsigned short)LittleShort(st16[i].b);
			st->c = (unsigned short)LittleShort(st16[i].c);
			// the jumps are signed: OP_GOTO's a, OP_IF/OP_IFNOT's b (pr_exec.c reads them as (int))
			if (st->op == OP_GOTO)
				st->a = (unsigned int)(int)(short)st->a;
			else if (st->op == OP_IF || st->op == OP_IFNOT)
				st->b = (unsigned int)(int)(short)st->b;
		}
		for (i = 0; i < qcvm->progs->numglobaldefs; i++)
		{
			qcvm->globaldefs[i].type = (unsigned short)LittleShort (gd16[i].type);
			qcvm->globaldefs[i].ofs = (unsigned short)LittleShort (gd16[i].ofs);
			qcvm->globaldefs[i].s_name = LittleLong (gd16[i].s_name);
		}
		for (i = 0; i < qcvm->progs->numfielddefs; i++)
		{
			qcvm->fielddefs[i].type = (unsigned short)LittleShort (fd16[i].type);
			qcvm->fielddefs[i].ofs = (unsigned short)LittleShort (fd16[i].ofs);
			qcvm->fielddefs[i].s_name = LittleLong (fd16[i].s_name);
		}
	}

	for (i = 0; i < qcvm->progs->numfunctions; i++)
	{
		qcvm->functions[i].first_statement = LittleLong (qcvm->functions[i].first_statement);
		qcvm->functions[i].parm_start = LittleLong (qcvm->functions[i].parm_start);
		qcvm->functions[i].s_name = LittleLong (qcvm->functions[i].s_name);
		qcvm->functions[i].s_file = LittleLong (qcvm->functions[i].s_file);
		qcvm->functions[i].numparms = LittleLong (qcvm->functions[i].numparms);
		qcvm->functions[i].locals = LittleLong (qcvm->functions[i].locals);
	}

	for (i = 0; i < qcvm->progs->numfielddefs; i++)
	{
		if (qcvm->fielddefs[i].type & DEF_SAVEGLOBAL)
			Host_Error ("PR_LoadProgs: pr_fielddefs[i].type & DEF_SAVEGLOBAL");
	}
	// QVR END

	for (i = 0; i < qcvm->progs->numglobals; i++)
		((int *)qcvm->globals)[i] = LittleLong (((int *)qcvm->globals)[i]);

	//spike: detect extended fields from progs
	PR_MergeEngineFieldDefs ();
#define QCEXTFIELD(n,t) qcvm->extfields.n = ED_FindFieldOffset (#n);
	QCEXTFIELDS_ALL
	QCEXTFIELDS_GAME
	QCEXTFIELDS_SS
#undef QCEXTFIELD

	qcvm->edict_size = qcvm->progs->entityfields * 4 + sizeof(edict_t) - sizeof(entvars_t);
	// round off to next highest whole word address (esp for Alpha)
	// this ensures that pointers in the engine data area are always
	// properly aligned
	qcvm->edict_size += sizeof(void *) - 1;
	qcvm->edict_size &= ~(sizeof(void *) - 1);

	PR_InitHashTables ();
	PR_InitBuiltins ();
	PR_PatchRereleaseBuiltins ();
	PR_EnableExtensions ();
	PR_FindSavegameFields ();
	PR_FindEntityFields ();
	PR_FindFunctionRanges ();
	PR_FillOffsetTables ();

	qcvm->effects_mask = PR_FindSupportedEffects ();

	// QVR BEGIN: the VR builtins bound, the game code's image checked, unbound builtins told, Tracy's names
	VR_OnProgsLoaded (); // QVR
	VR_QCCpp_ProgsLoaded (); // QVR: the game code checks this progs is its image at the next call
	PR_WarnUnboundBuiltins (); // QVR: after the VR builtins are bound
// QVR BEGIN: register the loaded function table after VR_OnProgsLoaded bound the VR builtins
#ifdef QVR_TRACY
    VR_TracyQCProgs (qcvm, qcvm->functions, qcvm->progs->numfunctions, PR_GetString, PR_TracyBuiltin);
#endif
// QVR END
	// QVR END

	return true;
}

/*
===============
ED_Nomonsters_f
===============
*/
static void ED_Nomonsters_f (cvar_t *cvar)
{
	if (cvar->value)
		Con_Warning ("\"%s\" can break gameplay.\n", cvar->name);
}

static void PR_KnownStringsCheck_f (void); // QVR: (vr/iw/pr_edict_kscheck.c)
static void PR_SaveDataCheck_f (void); // QVR: (vr/iw/pr_edict_savecheck.c)

/*
===============
PR_Init
===============
*/
void PR_Init (void)
{
	Cmd_AddCommand ("edict", ED_PrintEdict_f); // QVR: completion installed by the renderer
	Cmd_AddCommand ("edicts", ED_PrintEdicts);
	Cmd_AddCommand ("edictcount", ED_Count);
	Cmd_AddCommand ("pr_knownstrings_check", PR_KnownStringsCheck_f); // QVR: archive/ROUND25.md "norealloc"
	Cmd_AddCommand ("pr_savedata_check", PR_SaveDataCheck_f); // QVR: a save's snapshot against the live game
	Cvar_RegisterVariable (&nomonsters);
	Cvar_SetCallback (&nomonsters, ED_Nomonsters_f);
	Cvar_RegisterVariable (&gamecfg);
	Cvar_RegisterVariable (&scratch1);
	Cvar_RegisterVariable (&scratch2);
	Cvar_RegisterVariable (&scratch3);
	Cvar_RegisterVariable (&scratch4);
	Cvar_RegisterVariable (&savedgamecfg);
	Cvar_RegisterVariable (&saved1);
	Cvar_RegisterVariable (&saved2);
	Cvar_RegisterVariable (&saved3);
	Cvar_RegisterVariable (&saved4);
}


edict_t *EDICT_NUM(int n)
{
	if (n < 0 || n >= qcvm->max_edicts)
		Host_Error ("EDICT_NUM: bad number %i", n);
	return (edict_t *)((byte *)qcvm->edicts + (n)*qcvm->edict_size);
}

int NUM_FOR_EDICT(edict_t *e)
{
	int		b;

	b = (byte *)e - (byte *)qcvm->edicts;
	b = b / qcvm->edict_size;

	if (b < 0 || b >= qcvm->num_edicts)
		Host_Error ("NUM_FOR_EDICT: bad pointer");
	return b;
}

// QVR BEGIN: NUM_FOR_EDICT without the Host_Error, for code that may be handed an edict outside the...
/*
QVR: NUM_FOR_EDICT without the Host_Error, for code that may be handed an edict outside the live ones (hooks run while
a saved game's edicts are parsed, state kept across a load): the number of an edict of the current VM's array below
`qcvm->num_edicts`, or -1.
*/
int NUM_FOR_EDICT_CHECKED (const edict_t *e)
{
	ptrdiff_t b;

	if (!qcvm || !qcvm->edicts || !e)
		return -1;
	b = (const byte *)e - (const byte *)qcvm->edicts;
	if (b < 0 || b % qcvm->edict_size != 0)
		return -1;
	b /= qcvm->edict_size;
	return b < qcvm->num_edicts ? (int)b : -1;
}
// QVR END

int SAVE_NUM_FOR_EDICT (savedata_t *save, int prog) // QVR: prog: an entity value (EDICT_TO_PROG); was the edict in the snapshot
{
	int		b;

	b = prog / qcvm->edict_size; // QVR

	if (b < 0 || b >= save->num_edicts)
	{
		if (SDL_AtomicCAS (&save->abort, 0, -1)) // QVR: the reason (pr_save_error)
			q_snprintf (pr_save_error, sizeof (pr_save_error), "an edict reference %d out of range (%d edicts)", b, save->num_edicts);
		return 0;
	}

	return b;
}

//===========================================================================


#define	PR_STRING_ALLOCSLOTS	256

static int PR_AllocStringSlot (void)
{
	ptrdiff_t i;

	// QVR BEGIN: progs_private.h
	if (qcvm_priv->firstfreeknownstring)
	{
		i = qcvm_priv->firstfreeknownstring - qcvm_priv->knownstrings;
		if (i < 0 || i >= qcvm_priv->maxknownstrings)
			Sys_Error ("PR_AllocStringSlot failed: invalid free list index %" SDL_PRIs64 "/%i\n", (int64_t)i, qcvm_priv->maxknownstrings);
		qcvm_priv->firstfreeknownstring = (const char **) *qcvm_priv->firstfreeknownstring;
		// QVR END
	}
	else
	{
		i = qcvm_priv->numknownstrings++;
		if (i >= qcvm_priv->maxknownstrings)
		// QVR BEGIN: realloc() (freed with free()), no longer Z_Realloc (archive/ROUND25.md, "Save crash:...
		{	// QVR: realloc() (freed with free()), no longer Z_Realloc (archive/ROUND25.md, "Save crash: Z_Realloc"; "norealloc")
			int newmax = qcvm_priv->maxknownstrings + PR_STRING_ALLOCSLOTS;
			const char **knownstrings;
			Con_DPrintf2 ("PR_AllocStringSlot: realloc'ing for %d slots\n", newmax);
			knownstrings = (const char **) realloc ((void *)qcvm_priv->knownstrings, newmax * sizeof(char *));
			if (!knownstrings)
				Sys_Error ("PR_AllocStringSlot: failed on allocation of %d slots", newmax);
			memset ((void *)(knownstrings + qcvm_priv->maxknownstrings), 0, PR_STRING_ALLOCSLOTS * sizeof(char *));
			qcvm_priv->knownstrings = knownstrings;
			qcvm_priv->maxknownstrings = newmax;
		// QVR END
		}
	}

	return (int)i;
}

static qboolean PR_IsValidString (const char *p)
{
	uintptr_t d;
	if (!p)
		return false;
	// pointers inside the knownstrings array make up the free list and shouldn't be treated as actual strings
	d = (uintptr_t) p - (uintptr_t) qcvm_priv->knownstrings; // QVR: progs_private.h
	return d >= qcvm_priv->maxknownstrings * sizeof (*qcvm_priv->knownstrings);
}

const char *PR_GetString (int num)
{
	if (num >= 0 && num < qcvm->stringssize)
		return qcvm->strings + num;
	else if (num < 0 && num >= -qcvm_priv->numknownstrings) // QVR: progs_private.h
	{
		if (!qcvm_priv->knownstrings[-1 - num]) // QVR: progs_private.h
		{
			Host_Error ("PR_GetString: attempt to get a non-existant string %d\n", num);
			return "";
		}
		return qcvm_priv->knownstrings[-1 - num]; // QVR: progs_private.h
	}
	else
	{
		Host_Error("PR_GetString: invalid string offset %d\n", num);
		return "";
	}
}

void PR_ClearEngineString (int num)
{
	if (num < 0 && num >= -qcvm_priv->numknownstrings) // QVR: progs_private.h
	{
		num = -1 - num;
		if (qcvm == &sv.qcvm)
			VR_EdictIndex_StringSlot (num, 0); // QVR
		// QVR BEGIN: progs_private.h
		qcvm_priv->knownstrings[num] = (const char*) qcvm_priv->firstfreeknownstring;
		qcvm_priv->firstfreeknownstring = &qcvm_priv->knownstrings[num];
		// QVR END
	}
}

int PR_SetEngineString (const char *s)
{
	int		i;
	// QVR BEGIN: by the pointer's hash, the slot last found for it (any VM's: always checked against the VM's own table)
	static int	hints[256];
	int		*hint = &hints[((uint32_t)(uintptr_t)s * 2654435761u) >> 24];
	// QVR END

	if (!s)
		return 0;
#if 0	/* can't: sv.model_precache & sv.sound_precache points to pr_strings */
	if (s >= pr_strings && s <= pr_strings + pr_stringssize)
		Host_Error("PR_SetEngineString: \"%s\" in pr_strings area\n", s);
#else
	if (s >= qcvm->strings && s <= qcvm->strings + qcvm->stringssize - 2)
		return (int)(s - qcvm->strings);
#endif
	// QVR BEGIN: the slot this pointer had last, if it still has it (a pointer has one slot): the search below walked
	// thousands of slots for every weapon setting the game's code asks by name (6% of a frame in ad_sepulcher, Quest)
	if (*hint < qcvm_priv->numknownstrings && qcvm_priv->knownstrings[*hint] == s)
		return -1 - *hint;
	for (i = 0; i < qcvm_priv->numknownstrings; i++)
	{
		if (qcvm_priv->knownstrings[i] == s)
			return -1 - (*hint = i); // (remembered)
	}
	// QVR END
	// new unknown engine string
	//Con_DPrintf ("PR_SetEngineString: new engine string %p\n", s);
	i = PR_AllocStringSlot ();
	// QVR BEGIN: progs_private.h; remembered
	qcvm_priv->knownstrings[i] = s;
	*hint = i;
	// QVR END
	if (qcvm == &sv.qcvm)
		VR_EdictIndex_StringSlot (i, 0); // QVR: an engine pointer: its text may change
	return -1 - i;
}

// QVR BEGIN (geomodperf4): an engine string whose text never changes (a constant, as the runtime brushes' classname):
// the server's edict index lists its edicts under its text, instead of comparing them at every find() (volatile: a
// run of blasts made a thousand such edicts, each walked by each find)
int PR_SetConstEngineString (const char *s)
{
	const int n = PR_SetEngineString (s);
	if (n < 0 && qcvm == &sv.qcvm)
		VR_EdictIndex_StringSlot (-1 - n, 1);
	return n;
}
// QVR END

int PR_AllocString (int size, char **ptr)
{
	int		i;

	if (!size)
		return 0;
	i = PR_AllocStringSlot ();
	qcvm_priv->knownstrings[i] = (char *)Hunk_AllocName(size, "string"); // QVR: progs_private.h
	if (ptr)
		*ptr = (char *) qcvm_priv->knownstrings[i];
	if (qcvm == &sv.qcvm)
		VR_EdictIndex_StringSlot (i, 1); // QVR: written once by its maker (ED_NewString, Box3D's names), then never
	return -1 - i;
}

#include "vr/iw/pr_edict_kscheck.c" // QVR: pr_knownstrings_check: the known-string table's growth checked (moved out as it was)
//===========================================================================

#include "vr/iw/pr_edict_savepack.c" // QVR: the snapshot's edicts, packed: SaveData_ScanEdicts, SaveData_PackEdicts, SaveData_UnpackEdict

void SaveData_Init (savedata_t *save)
{
	memset (save, 0, sizeof (*save)); // QVR: (its buffer, 48 MB here before, is made by a map's first save: SaveData_Fill)
}

void SaveData_Clear (savedata_t *save)
{
	if (save->file)
		fclose (save->file);
	SaveData_Release (save); // QVR: was the buffer alone
	memset (save, 0, sizeof (*save));
}

// QVR BEGIN: a known string's pointer a save can read: valid (PR_IsValidString) and plausible (never the never-mapped first
// 64 KB, never above user space's 48 bits). A pointer that isn't (a corrupted slot: the old Z_Realloc's trailer once wrote
// ZONEID over one, archive/ROUND25.md "Save crash: Z_Realloc") is saved as no string, told with Con_DPrintf (warn), and a
// Debug build stops on its assertion.
static const char *SaveData_KnownString (int i, qboolean warn)
{
	const char *str = qcvm_priv->knownstrings[i];
	uintptr_t u = (uintptr_t) str;
	if (!PR_IsValidString (str))
		return NULL;
#if defined(__aarch64__) || defined(_M_ARM64)
	// arm64's top byte is ignored by its loads (TBI) and Android's malloc keeps a tag there (0xb4...: heap tagging,
	// scudo): every malloc'd engine string looked bad, and the Quest's saves failed ("a freed engine string": C4r,
	// QUEST_OPTIMISATIONS.md 6x)
	u &= ((uintptr_t) 1 << 56) - 1;
#endif
	if (u < 0x10000 || (uint64_t) u >> 48)
	{
		if (warn)
		{
			Con_DPrintf ("SaveData_Fill: known string %i has a bad pointer %p: saved as none\n", i, (const void *) str);
			SDL_assert (!"SaveData_Fill: a known string's pointer is bad");
		}
		return NULL;
	}
	return str;
}
// QVR END

// QVR BEGIN: `str` copied into the snapshot at *ofs (was written out for each kind of string)
static const char *SaveData_KeepString (savedata_t *save, size_t *ofs, const char *str)
{
	const size_t len = strlen (str) + 1;
	char *kept = (char *) save->buffer + *ofs;
	memcpy (kept, str, len);
	*ofs += len;
	return kept;
}
// QVR END

void SaveData_Fill (savedata_t *save)
{
	int i;
	// QVR BEGIN: was int
	size_t ofs, size, blockbytes;
	// QVR END

	// QVR BEGIN: dedicated hosts have no client stats. Snapshot the current VM before asynchronous save I/O.
	const char *title = PR_GetString (qcvm->edicts->v.message);
	char kills[SAVEGAME_COMMENT_LENGTH - 22 + 1];
	q_strlcpy (save->mapname, sv.name, sizeof (save->mapname));
	if (!title || !*title)
		title = save->mapname;
	q_snprintf (kills, sizeof (kills), "kills:%3i/%3i", (int)pr_global_struct->killed_monsters,
		(int)pr_global_struct->total_monsters);
	q_snprintf (save->comment, sizeof (save->comment), "%-22.22s%-17s", title, kills);
	for (i = 0; i < SAVEGAME_COMMENT_LENGTH; ++i)
		if (save->comment[i] == ' ' || save->comment[i] == '\r' || save->comment[i] == '\n')
			save->comment[i] = '_';
	// QVR END
	for (i = 0; i < NUM_SPAWN_PARMS; i++)
		save->spawn_parms[i] = svs.clients->spawn_parms[i];
	save->skill = current_skill;
	save->time = qcvm->time;
	// QVR BEGIN: the campaign, the map package, the titles
	VR_SaveContext (save->vrcontext, sizeof (save->vrcontext), title, save->time); // QVR: the campaign, the map package, the titles
	VR_SaveVisualLines (&save->vrdecals, &save->vrwet, &save->vrfx); // QVR: null on dedicated hosts
	save->vrbrushes = VR_SaveBrushLines (); // QVR: the runtime brushes (vr/vr_brushes.cpp)
	save->vrcoop = VR_SaveCoopLines (); // QVR: a coop game's per-player blocks (vr/vr_coopsave.cpp)
	save->vrpermanent = VR_SavePermanentLines (); // QVR: the map's permanent entities (vr/vr_permanent.cpp)
	// QVR END

	/* determine buffer size */
	size = sizeof (*save->knownstrings) * qcvm_priv->numknownstrings; // QVR: progs_private.h
	size += sizeof (*save->globals) * qcvm->progs->numglobals;
	// QVR BEGIN: was every edict whole
	blockbytes = SaveData_ScanEdicts (save, qcvm);
	size += qcvm->edict_size + blockbytes;
	// QVR END

	for (i = 0; i < MAX_LIGHTSTYLES; i++)
		if (sv.lightstyles[i])
			size += strlen (sv.lightstyles[i]) + 1;

	// QVR BEGIN: the model precache list
	for (i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
		size += strlen (sv.model_precache[i]) + 1;
	for (i = 1; i < MAX_SOUNDS && sv.sound_precache[i]; i++) // QVR: and the sound precache list
		size += strlen (sv.sound_precache[i]) + 1;
	// QVR END

	for (i = 0; i < qcvm_priv->numknownstrings; i++)
	{
		const char *str = SaveData_KnownString (i, true); // QVR: was the slot read as it was (SaveData_KnownString checks it)
		if (str)
			size += strlen (str) + 1;
	}

	/* allocate memory */
	save->buffer = (byte *) SaveData_Room (save->buffer, &save->buffersize, size); // QVR: was realloc'd, half as much again

	ofs = 0;

	/* known strings (pointers only) */
	save->knownstrings = (const char **) (save->buffer + ofs);
	ofs += sizeof (*save->knownstrings) * qcvm_priv->numknownstrings; // QVR: progs_private.h
	save->numknownstrings = qcvm_priv->numknownstrings;

	// QVR BEGIN: the room an edict is unpacked to (here for its alignment)
	save->edict = (edict_t *) (save->buffer + ofs);
	ofs += qcvm->edict_size;
	// QVR END

	/* globals */
	save->globals = (float *) (save->buffer + ofs);
	ofs += sizeof (*save->globals) * qcvm->progs->numglobals;
	memcpy (save->globals, qcvm->globals, sizeof (*save->globals) * qcvm->progs->numglobals);

	/* edicts */
	// QVR BEGIN: was every edict whole
	save->blocks = save->buffer + ofs;
	ofs += blockbytes;
	SaveData_PackEdicts (save, qcvm);
	// QVR END

	/* lightstyles */
	for (i = 0; i < MAX_LIGHTSTYLES; i++)
	{
		const char *style = sv.lightstyles[i]; // QVR: (SaveData_KeepString)
		save->lightstyles[i] = style ? SaveData_KeepString (save, &ofs, style) : "m"; // QVR
	}

	// QVR BEGIN: the model precache list (the saved .modelindex values index it)
	/* QVR: the model precache list (the saved .modelindex values index it) */
	save->nummodels = 0;
	for (i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
	{
		save->models[i] = SaveData_KeepString (save, &ofs, sv.model_precache[i]);
		save->nummodels = i;
	}
	/* QVR: the sound precache list (the late ones, precached mid-game, are precached again at the load) */
	save->numsounds = 0;
	for (i = 1; i < MAX_SOUNDS && sv.sound_precache[i]; i++)
	{
		save->sounds[i] = SaveData_KeepString (save, &ofs, sv.sound_precache[i]);
		save->numsounds = i;
	}
	save->progscrc = qcvm->crc;
	// QVR END

	/* known strings (contents) */
	for (i = 0; i < qcvm_priv->numknownstrings; i++) // QVR: progs_private.h
	{
		const char *str = SaveData_KnownString (i, false); // QVR: (above)
		save->knownstrings[i] = str ? SaveData_KeepString (save, &ofs, str) : NULL;
	}
}

#include "vr/iw/pr_edict_savecheck.c" // QVR: pr_savedata_check: a snapshot compared with the live game
// QVR BEGIN
static void PR_SaveDataCheck_f (void)
{
	qcvm_t *oldqcvm;

	if (!sv.active)
		return;
	PR_PushQCVM (&sv.qcvm, &oldqcvm);
	SaveData_Check (qcvm);
	PR_PopQCVM (oldqcvm);
}
// QVR END

void SaveData_WriteHeader (savedata_t *save)
{
	int i;

	fprintf (save->file, "%i\n", SAVEGAME_VERSION);
	fprintf (save->file, "%s\n", save->comment);

	// QVR BEGIN: exact (was "%f": 6 decimals)
	for (i = 0; i < NUM_SPAWN_PARMS; i++)
	{
		char parm[64];
		COM_ExactFloats (parm, sizeof (parm), &save->spawn_parms[i], 1);
		fprintf (save->file, "%s\n", parm);
	}
	// QVR END

	fprintf (save->file, "%d\n", save->skill);
	fprintf (save->file, "%s\n", save->mapname);
	fprintf (save->file, "%f\n", save->time);

	for (i = 0; i < MAX_LIGHTSTYLES; i++)
		fprintf (save->file, "%s\n", save->lightstyles[i]);

	// QVR BEGIN: the build, the format and the model list (comments: COM_Parse skips them; VR_ReadSaveInfo reads them)
	fprintf (save->file, "// qvr_save %d progs %04x build %s\n", save->vrcoop && *save->vrcoop ? VR_SAVE_FORMAT : VR_SAVE_FORMAT_SINGLE,
		save->progscrc, VR_BuildVersion ());
	for (i = 1; i <= save->nummodels; i++)
		fprintf (save->file, "// qvr_model %d %s\n", i, save->models[i]);
	fputs (save->vrcontext, save->file); // QVR: // qvr_campaign, qvr_package, ... (vr_continue.cpp)
	// QVR: the sound list, after the context (the save menu reads the context from the file's head)
	for (i = 1; i <= save->numsounds; i++)
		fprintf (save->file, "// qvr_sound %s\n", save->sounds[i]);
	if (save->vrbrushes)
		fputs (save->vrbrushes, save->file); // QVR: // qvrb lines: the runtime brushes
	if (save->vrdecals)
		fputs (save->vrdecals, save->file); // QVR: // qvrdecals and qvrd lines: the permanent decals
	if (save->vrcoop)
		fputs (save->vrcoop, save->file); // QVR: // qvr_coop and qvr_coopslot lines: the players' blocks
	if (save->vrwet)
		fputs (save->vrwet, save->file); // QVR: // qvrwet lines: what is wet
	if (save->vrpermanent)
		fputs (save->vrpermanent, save->file); // QVR: // qvrperm and qvrperme lines: the map's permanent entities
	if (save->vrfx)
		fputs (save->vrfx, save->file); // QVR: // qvrfx and qvrf lines: the grass's, moss's and cobwebs' marks
	// QVR END

	ED_WriteGlobals (save);
}
