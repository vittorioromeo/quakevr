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
// zone.c

// QVR BEGIN: includes (the includes rounds: explicit headers for quakedef.h's split)
#include "q_defs.h"
#include <stdlib.h>
#include <string.h>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr/vr_alloccount.h"
#include "SDL_thread.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_runtime.h" // QVR: vr_server_thread_check's VR_MAIN_ACCESS
// QVR END

#define	ZONEID	0x1d4a11
#include "vr/iw/zone_heap.c" // QVR: the zone over the heap ("nozone"); was its memblock_t, memzone_t, mainzone and rover


/*
========================
Z_Free
========================
*/
// QVR BEGIN: Z_Free and Z_Malloc over the heap ("nozone"); was Z_TagMalloc, Z_CheckHeap and Z_Realloc (the old zone's)
void Z_Free (void *ptr)
{
	zblock_t	*block;

	Zone_CheckThread ();
	VR_MAIN_ACCESS ("Z_Free"); // QVR: vr_server_thread_check (vr/vr_servertick.cpp)
	if (!ptr)
		return;

	block = (zblock_t *) ptr - 1;
	if (block->id == ZONEFREED)
		Sys_Error ("Z_Free: freed a freed pointer");
	if (block->id != ZONEID)
		Sys_Error ("Z_Free: freed a pointer without ZONEID");
#ifndef NDEBUG
	{
		int tail;
		memcpy (&tail, (byte *) block + block->size - ZONE_TAIL, sizeof (tail));
		if (tail != ZONEID)
			Sys_Error ("Z_Free: a block's tail was overwritten (an overrun of %i bytes)", (int) (block->size - sizeof (zblock_t) - ZONE_TAIL));
	}
#endif

	VR_TracyFree (ptr);
#ifdef QVR_TRACY
	block->prev->next = block->next;
	block->next->prev = block->prev;
#endif
	zone_used -= block->size;
	zone_count--;
	block->id = ZONEFREED;
	Mem_Release (block, block->size);
}


/*
========================
Z_Malloc
========================
*/
void *Z_Malloc (int size)
{
	zblock_t	*block;
	size_t		total;

	Zone_CheckThread ();
	VR_MAIN_ACCESS ("Z_Malloc"); // QVR: vr_server_thread_check
	if (size < 0)
		Sys_Error ("Z_Malloc: bad size %i", size);

	total = sizeof (zblock_t) + (size_t) size + ZONE_TAIL;
	block = (zblock_t *) Mem_Calloc (total);
	if (!block)
		Sys_Error ("Z_Malloc: failed on allocation of %i bytes", size);
	block->size = total;
	block->id = ZONEID;
#ifndef NDEBUG
	{
		const int tail = ZONEID;
		memcpy ((byte *) block + total - ZONE_TAIL, &tail, sizeof (tail));
	}
#endif
#ifdef QVR_TRACY
	block->next = zone_live.next;
	block->prev = &zone_live;
	block->next->prev = block;
	zone_live.next = block;
#endif

	zone_used += total;
	zone_count++;
	if (zone_used > zone_peak)
		zone_peak = zone_used;

	VR_TracyAlloc (block + 1, total, 0, 0);
	return block + 1;
}
// QVR END

char *Z_Strdup (const char *s)
{
	size_t sz = strlen(s) + 1;
	char *ptr = (char *) Z_Malloc (sz);
	memcpy (ptr, s, sz);
	return ptr;
}
// QVR: was Z_Print (the old zone's walk: gone with it)


//============================================================================

#include "vr/iw/zone_hunk.c" // QVR: the hunk over the heap ("nohunk"); was hunk_t, its segments, Hunk_Size, Hunk_GetName


/*
==============
Hunk_Check

Run consistency and sentinel trashing checks (QVR: every hunk block's and cache block's)
==============
*/
// QVR BEGIN: Hunk_Check and Hunk_Print over the block stack ("nohunk")
void Hunk_Check (void)
{
	const memblock_t *b, *o;

	for (b = hunk_top; b; b = b->hprev)
		Mem_CheckBlock (b, HUNK_SENTINEL, "Hunk_Check");
	for (b = cache_head.cnext; b && b != &cache_head; b = b->cnext)
	{
		Mem_CheckBlock (b, CACHE_SENTINEL, "Hunk_Check (cache)");
		for (o = b->owned; o; o = o->hprev)
			Mem_CheckBlock (o, HUNK_SENTINEL, "Hunk_Check (a cache entry's hunk block)");
	}
}

/*
==============
Hunk_Print

If "all" is specified, every single allocation is printed.
Otherwise, allocations with the same name will be totaled up before printing.
==============
*/
void Hunk_Print (qboolean all)
{
	const memblock_t	**blocks, *b;
	int					i, n, count, sum;

	Hunk_Check ();
	blocks = (const memblock_t **) VR_HeapMalloc ((size_t) q_max (hunk_count, 1) * sizeof (*blocks));
	if (!blocks)
		return;
	n = 0;
	for (b = hunk_top; b && n < hunk_count; b = b->hprev)
		blocks[n++] = b; // newest first: printed oldest first

	Con_SafePrintf ("\n");
	if (all)
		Con_SafePrintf ("      mark :       size : name\n");
	else
		Con_SafePrintf ("allocs :       size : name\n");
	Con_SafePrintf ("---------------------------------\n");

	count = sum = 0;
	for (i = n - 1; i >= 0; i--)
	{
		const char *name = blocks[i]->name[0] ? blocks[i]->name : "unknown";
		count++;
		sum += blocks[i]->size;
		if (all)
			Con_SafePrintf ("%10i : %10i : %s\n", blocks[i]->mark, blocks[i]->size, name);
		if (!i || strncmp (name, blocks[i - 1]->name[0] ? blocks[i - 1]->name : "unknown", MEMNAME_LEN - 1) != 0)
		{
			if (!all)
				Con_SafePrintf ("%6i : %10i : %s\n", count, sum, name);
			count = sum = 0;
		}
	}
	VR_HeapFree ((void *) blocks);

	Con_SafePrintf ("---------------------------------\n");
	Con_SafePrintf ("%6i : %10i : USED (the heap: no maximum%s)\n", n, hunk_low_used, Mem_Guarded () ? "; -memguard" : "");
	Con_SafePrintf ("%6i : %10i : CACHE (%s)\n", cache_count, (int) q_min (cache_used, (size_t) 0x7fffffff), "cache_print: each");
	{
		int chunks, bytes, peak;
		Temp_Usage (&chunks, &bytes, &peak);
		Con_SafePrintf ("%6i : %10i : TEMP chunks (the temporary stack: %i at most)\n", chunks, bytes, peak);
	}
}
// QVR END

/*
===================
Hunk_Print_f -- johnfitz -- console command to call hunk_print
===================
*/
void Hunk_Print_f (void)
{
	Hunk_Print (Cmd_Argc () > 1 && !q_strcasecmp (Cmd_Argv (1), "all")); // QVR: was Hunk_Print (false) ("hunk_print all")
}

// QVR: was Hunk_SegForOfs, Hunk_SegForPtr (the hunk's segments: gone)

/*
===================
Hunk_AllocInternal
===================
*/
// QVR BEGIN: a heap block pushed on the hunk's stack ("nohunk"); was the segments' fill and growth
static void *Hunk_AllocInternal (int size, const char *name)
{
	memblock_t	*b;

	Zone_CheckThread ();
	if (size == 0)
		return NULL;
	if (size < 0)
		Sys_Error ("Hunk_Alloc: bad size: %i", size);

	// Always zeroed (the old NoFill variants are gone: they were identical), as the old hunk's fresh pages mostly were. Non-zeroed blocks once made
	// E1M1 draw 38% slower ("nohunk"): vr_extmaps' signature read past its buffer, fixed ("hunkfollow"); not zeroing them
	// gained nothing measurable after that (map loads within noise), so they stay zeroed: calloc skips fresh pages.
	b = Mem_NewBlock (size, name, HUNK_SENTINEL, true, "Hunk_Alloc");
	if (hunk_low_used > 0x7fffffff - b->size)
		Sys_Error ("Hunk_Alloc: more than 2 GiB on the hunk");
	b->mark = hunk_low_used;
	b->hprev = hunk_top;
	hunk_top = b;
	hunk_low_used += b->size;
	hunk_count++;
	if (hunk_low_used > hunk_peak)
		hunk_peak = hunk_low_used;

	VR_TracyAlloc (MEMDATA (b), b->size, 1, hunk_low_used);
	return MEMDATA (b);
}
// QVR END

/*
===================
Hunk_AllocName
===================
*/
void *Hunk_AllocName (int size, const char *name)
{
	return Hunk_AllocInternal (size, name); // QVR: was (size, name, HF_CLEAR); the NoFill variants are gone (always zeroed)
}

/*
===================
Hunk_Alloc
===================
*/
void *Hunk_Alloc (int size)
{
	return Hunk_AllocName (size, NULL);
}

// QVR: was Hunk_AllocNoFill (gone: every hunk block is zeroed)
int	Hunk_LowMark (void)
{
	return hunk_low_used;
}

#include "vr/iw/zone_usage.c" // QVR: the hunk's and cache's usage (vr_limits), the models kept on the hunk

// QVR BEGIN: the hunk's free over its block stack ("nohunk"), never under a kept model
void Hunk_FreeToLowMark (int mark)
{
	Zone_CheckThread ();

	if (mark < 0 || mark > hunk_low_used)
		Sys_Error ("Hunk_FreeToLowMark: bad mark %i", mark);

	// QVR: never under a model kept on the hunk (Hunk_KeepLoaded): one loaded inside this temporary allocation (a late
	// precache from QuakeC run in a touch or a push, which hold their lists here) stays, and the list under it until the
	// map's end (Hunk_ClearKeep)
	if (mark < hunk_keep_mark && hunk_keep_mark <= hunk_low_used)
	{
		Con_DPrintf ("Hunk_FreeToLowMark: %i bytes held under a model loaded inside them, until the map's end\n",
			hunk_keep_mark - mark);
		mark = hunk_keep_mark;
	}

	VR_TracyHunkReset (mark);
	while (hunk_top && hunk_top->mark >= mark)
	{
		memblock_t *b = hunk_top;
		hunk_top = b->hprev;
		hunk_count--;
		Mem_FreeBlock (b, HUNK_SENTINEL, "Hunk_FreeToLowMark");
	}
	hunk_low_used = hunk_top ? hunk_top->mark + hunk_top->size : 0;
	if (hunk_low_used != mark)
		Sys_Error ("Hunk_FreeToLowMark: bad mark %i (inside a block: %i)", mark, hunk_low_used);
}
// QVR END

char *Hunk_Strdup (const char *s, const char *name)
{
	size_t sz = strlen(s) + 1;
	char *ptr = (char *) Hunk_AllocName (sz, name); // QVR: was Hunk_AllocNameNoFill
	memcpy (ptr, s, sz);
	return ptr;
}

#include "vr/iw/zone_temp.c" // QVR: the temporary stack (zone.h, Temp_Alloc)

/*
===============================================================================

CACHE MEMORY

===============================================================================
*/

#include "vr/iw/zone_cache.c" // QVR: the cache's entries ("nohunk"); was cache_system_t, Cache_Move, Cache_FreeLow, its LRU, Cache_TryAlloc

// QVR BEGIN: the cache's entry list; Cache_FlushExcept (a campaign switch)
/*
============
Cache_Flush

Throw everything out, so new data will be demand cached
============
*/
void Cache_Flush (void)
{
	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	while (cache_head.cnext && cache_head.cnext != &cache_head)
		Cache_Free (cache_head.cnext->user, true); // reclaim the space //johnfitz -- added second argument
}

/*
============
Cache_FlushExcept -- QVR: Cache_Flush, but the entries `keep` accepts stay (a campaign switch's kept alias models)
============
*/
void Cache_FlushExcept (qboolean (*keep) (cache_user_t *c))
{
	memblock_t	*b, *next;

	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	for (b = cache_head.cnext; b && b != &cache_head; b = next)
	{
		next = b->cnext;
		if (!keep (b->user))
			Cache_Free (b->user, true);
	}
}
// QVR END

/*
============
Cache_Print

============
*/
// QVR BEGIN: the cache's entry list and its total
void Cache_Print (void)
{
	const memblock_t	*b;

	for (b = cache_head.cnext; b && b != &cache_head; b = b->cnext)
		Con_Printf ("%8i : %s\n", b->total, b->name);
	Con_Printf ("%8i : %i entries\n", (int) q_min (cache_used, (size_t) 0x7fffffff), cache_count);
}
// QVR END

/*
============
Cache_Report

============
*/
void Cache_Report (void)
{
	Con_DPrintf ("%4.1f megabyte data cache (the heap: no maximum)\n", cache_used / (float)(1024*1024)); // QVR: was (Hunk_Size () - hunk_low_used)
}

/*
============
Cache_Init

============
*/
void Cache_Init (void)
{
	cache_head.cnext = cache_head.cprev = &cache_head; // QVR: was next/prev and the LRU links

	Cmd_AddCommand ("flush", Cache_Flush);
	Cmd_AddCommand ("cache_print", Cache_Print); // QVR
}

/*
==============
Cache_Free

Frees the memory (QVR: and the hunk blocks it took over: Hunk_MoveToCache)
==============
*/
// QVR BEGIN: the cache's owned heap blocks ("nohunk"): no LRU, nothing purged; Cache_Peek
void Cache_Free (cache_user_t *c, qboolean freetextures) //johnfitz -- added second argument
{
	memblock_t	*b, *o;

	S_MixJoin (); // QVR: the pool's mix (S_MixKick) done first
	Zone_CheckThread ();

	if (!c->data)
		Sys_Error ("Cache_Free: not allocated");

	b = MEMBLOCK (c->data);
	Mem_CheckBlock (b, CACHE_SENTINEL, "Cache_Free");
	if (b->user != c)
		Sys_Error ("Cache_Free: %s is not this owner's", b->name);

	VR_TracyFree (c->data);
	b->cprev->cnext = b->cnext;
	b->cnext->cprev = b->cprev;
	cache_used -= (size_t) b->total;
	cache_count--;
	while ((o = b->owned) != NULL)
	{
		b->owned = o->hprev;
		Mem_FreeBlock (o, HUNK_SENTINEL, "Cache_Free (a hunk block it took over)");
	}
	Mem_FreeBlock (b, CACHE_SENTINEL, "Cache_Free");

	c->data = NULL;

	//johnfitz -- if a model becomes uncached, free the gltextures.  This only works
	//becuase the cache_user_t is the last component of the qmodel_t struct.  Should
	//fail harmlessly if *c is actually part of an sfx_t struct.  I FEEL DIRTY
	if (freetextures)
		TexMgr_FreeTexturesForOwner ((qmodel_t *)(c + 1) - 1);
}



/*
==============
Cache_Check
==============
*/
void *Cache_Check (cache_user_t *c)
{
	Zone_CheckThread ();
	return c->data; // QVR: no LRU to move it in (nothing is purged)
}


/*
==============
Cache_Peek -- QVR: the data, or NULL; from any thread (the sound mix on the thread pool, S_MixKick: the main thread
frees only after joining it)
==============
*/
void *Cache_Peek (const cache_user_t *c)
{
	return c->data;
}

/*
==============
Cache_Alloc
==============
*/
void *Cache_Alloc (cache_user_t *c, int size, const char *name)
{
	memblock_t	*b;

	Zone_CheckThread ();

	if (c->data)
		Sys_Error ("Cache_Alloc: already allocated");

	if (size <= 0)
		Sys_Error ("Cache_Alloc: size %i", size);

	b = Mem_NewBlock (size, name, CACHE_SENTINEL, true, "Cache_Alloc");
	b->user = c;
	b->total = b->size;
	Cache_Link (b);
	c->data = MEMDATA (b);

	VR_TracyAlloc (c->data, (unsigned long long) b->total, 2, 0);
	return c->data;
}
// QVR END

//============================================================================


// QVR: was Memory_InitZone (the old zone's: gone)
/*
========================
Memory_Init
========================
*/
// QVR BEGIN: no big block ("nozone", "nohunk"); was Memory_Init (buf, size)
void Memory_Init (void)
{
	zone_main_thread = SDL_ThreadID ();

	Cache_Init ();
	if (Mem_Guarded ())
		Sys_Printf ("-memguard: every zone, hunk and cache block on its own pages, never reused (a use after free faults)\n");
	// QVR: no big block any more: the zone, the hunk and the cache are the heap (archive/ROUND25.md, "nozone", "nohunk")

	Cmd_AddCommand ("hunk_print", Hunk_Print_f); //johnfitz
}
// QVR END


#include "vr/iw/zone_tracy.c" // QVR: the blocks for Tracy's memory view
