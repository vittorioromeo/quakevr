// QVR: the zone over the heap (archive/ROUND25.md, "nozone"): its thread check, block header, -memguard, Z_Usage.
// Moved as it was out of zone.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

#define	ZONEFREED	0x1d4a10	// QVR: a freed block's id (Z_Free's double-free check)


// QVR: vr_zone_threadcheck 1: the hunk, the cache and the zone used from any thread but the main one crash at once, with
// that thread's stack (qvr_crash.txt). None of them is thread-safe: even Cache_Check (Mod_Extradata) relinks the cache's
// LRU list, and a pool worker's (ragdoll rigs at a map load) corrupted it, and through it the map's data on the hunk
// (archive/ROUND21.md, "Map load crash: the cache's LRU list from the pool").
cvar_t vr_zone_threadcheck = {"vr_zone_threadcheck", "0", CVAR_NONE};
static SDL_threadID zone_main_thread;
static FUNC_NOINLINE void Zone_WrongThread (void)
{
	*(volatile int *)16 = 0; // (the crash handler prints this thread's stack: the caller is the culprit)
}
static inline void Zone_CheckThread (void)
{
	if (vr_zone_threadcheck.value && zone_main_thread && SDL_ThreadID () != zone_main_thread)
		Zone_WrongThread ();
}

void Memory_InitCvars (void)
{
	Cvar_RegisterVariable (&vr_zone_threadcheck);
}


/*
==============================================================================

						ZONE MEMORY ALLOCATION

QVR: the zone is the engine's heap now (archive/ROUND25.md, "nozone"): Z_Malloc, Z_Free and Z_Strdup are thin wrappers over
VR_HeapCalloc / VR_HeapFree (calloc and free, counted by vr_alloc_sites). The old zone was a first-fit allocator in a
fixed block at the bottom of the hunk (32 MiB, -zone): it walked its free list from a rover, a full zone was a
Sys_Error, and its Z_Realloc once corrupted a save (archive/ROUND25.md, "Save crash: Z_Realloc").

Every block keeps a small header: its size (the bytes in use for vr_limits and Tracy) and ZONEID, checked on Z_Free (a
pointer from elsewhere, a double free). Debug builds add a tail word after the caller's bytes, checked on Z_Free (an
overrun). Tracy builds link the live blocks (Memory_TracySnapshot, Memory_TracyValidate walk them).
Z_Free (NULL) does nothing. Like the hunk and the cache, it is for the main thread (vr_zone_threadcheck): the counts
and Tracy's ledger are not locked.
==============================================================================
*/

typedef struct zblock_s
{
#ifdef QVR_TRACY
	struct zblock_s	*prev, *next;	// the live blocks (Tracy's snapshot and validation)
#endif
	size_t	size;	// the whole block: this header, the caller's bytes (and the Debug tail)
	int		id;		// ZONEID while allocated, ZONEFREED once freed
	int		pad;	// (16-byte multiple: the caller's bytes keep calloc's alignment)
} zblock_t;

#ifndef NDEBUG
#define ZONE_TAIL	sizeof (int)	// Debug: ZONEID after the caller's bytes
#else
#define ZONE_TAIL	0
#endif

/*
QVR: -memguard (a debugging aid, archive/ROUND25.md "uafsweep"): every zone, hunk and cache block on pages of its own
(VR_PageGuardAlloc), its free decommitting them and never handing the address out again: a pointer kept past its
block's free (a dangling cl_entities after Host_ClearMemory, a model's data after Cache_Flush) faults at its first use,
and the crash report has that use's stack, instead of reading whatever reused the memory. Slow and address-hungry: test
runs only; or the environment's QVR_MEMGUARD=1 (the kit's scripts, bench.sh's runs: every child game). Decided at the first block (after COM_InitArgv), never changed (a block is freed the way it was made).
*/
static int		mem_guard = -1;

static qboolean Mem_Guarded (void)
{
	if (mem_guard < 0)
		mem_guard = COM_CheckParm ("-memguard") != 0 || (getenv ("QVR_MEMGUARD") && atoi (getenv ("QVR_MEMGUARD")));
	return mem_guard != 0;
}

static void *Mem_Calloc (size_t total)
{
	return Mem_Guarded () ? VR_PageGuardAlloc (total) : VR_HeapCalloc (1, total);
}

static void Mem_Release (void *p, size_t total)
{
	if (Mem_Guarded ())
		VR_PageGuardFree (p, total);
	else
		VR_HeapFree (p);
}

static size_t	zone_used, zone_peak; // QVR: bytes in use (headers included) and the most ever (vr_limits)
static size_t	zone_count; // blocks in use
#ifdef QVR_TRACY
static zblock_t	zone_live = {&zone_live, &zone_live, 0, 0, 0}; // the live blocks' list head
#endif

/*
========================
Z_Usage -- QVR
========================
*/
void Z_Usage (size_t *used, size_t *peak, size_t *count)
{
	*used = zone_used;
	*peak = zone_peak;
	*count = zone_count;
}
