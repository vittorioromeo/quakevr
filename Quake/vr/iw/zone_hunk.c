// QVR: the hunk and the cache over the heap (archive/ROUND25.md, "nohunk"): their block header and checks.
// Moved as it was out of zone.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==============================================================================

						HUNK AND CACHE MEMORY

QVR: the hunk and the cache are the heap now (archive/ROUND25.md, "nohunk"; vkQuake's route: its 85d526c replaced the zone, the
hunk and the cache with plain allocation over mimalloc). There is no big block any more (-heapsize, -minmemory: gone),
no segments, and the cache no longer lives in the hunk's free space (it never moves or evicts).

The hunk keeps its lifetimes: every Hunk_Alloc is a heap block of its own, pushed on a stack; Hunk_LowMark is the
bytes on the stack (headers included), and Hunk_FreeToLowMark (mark) frees every block pushed since that mark, newest
first. So the level's data still goes at Host_ClearMemory, a loader's temporary buffers at its own free, as before.
The blocks are no longer one contiguous range: the loaders that built a model on the hunk and copied the range to the
cache (alias models, the VR rigs) hand their blocks to the cache instead (Hunk_MoveToCache): the offsets between them
(aliashdr_t's intptr_t fields) stay valid, as nothing moves.

The cache is owned blocks: Cache_Alloc allocates, Cache_Free frees, Cache_Check is the pointer (no LRU, no purge);
Cache_Flush (a game change) frees them all.

Every block has a header (its size, its name, a sentinel, the links) checked on free and by Hunk_Check; Debug builds
add a tail word after the caller's (16-byte rounded) bytes, checked on free and by Hunk_Check (an overrun).
==============================================================================
*/

#define	HUNK_SENTINEL	0x1df001ed
#define	CACHE_SENTINEL	0x1dca11ed
#define	FREED_SENTINEL	0x1dfee1ed	// a freed block (a double free)

#define MEMNAME_LEN		32
typedef struct memblock_s
{
	struct memblock_s	*hprev;		// hunk: the block under it; a cache entry's owned blocks: the next one
	struct memblock_s	*cprev, *cnext;	// cache: the entries' list
	struct memblock_s	*owned;		// cache: the hunk blocks it took over (Hunk_MoveToCache), chained by hprev
	cache_user_t		*user;		// cache: its owner
	int					size;		// this block: the header, the caller's bytes rounded to 16 (and the Debug tail)
	int					mark;		// hunk: Hunk_LowMark before it
	int					total;		// cache: its bytes with the owned blocks'
	int					sentinel;
	char				name[MEMNAME_LEN];
} memblock_t;

#define MEMHDR			((int) ((sizeof (memblock_t) + 15) & ~15))	// the caller's bytes keep the heap's 16-byte alignment
#define MEMDATA(b)		((void *) ((byte *) (b) + MEMHDR))
#define MEMBLOCK(p)		((memblock_t *) ((byte *) (p) - MEMHDR))

#ifndef NDEBUG
#define MEM_TAIL		((int) sizeof (int))	// Debug: the sentinel after the caller's bytes
#else
#define MEM_TAIL		0
#endif

static memblock_t	*hunk_top;			// the newest hunk block
static int			hunk_low_used;		// the hunk's bytes (Hunk_LowMark)
static int			hunk_peak;			// the most ever (vr_limits)
static int			hunk_count;			// hunk blocks
static int			hunk_keep_mark;		// QVR: Hunk_KeepLoaded: frees stop here
static memblock_t	cache_head;			// the cache entries' list head
static size_t		cache_used, cache_peak;	// the cache's bytes (headers included) and the most ever (vr_limits)
static int			cache_count;		// cache entries

/*
===================
Mem_CheckBlock -- a block's sentinel and (Debug) tail
===================
*/
static void Mem_CheckBlock (const memblock_t *b, int sentinel, const char *who)
{
	if (b->sentinel == FREED_SENTINEL)
		Sys_Error ("%s: a freed block", who);
	if (b->sentinel != sentinel)
		Sys_Error ("%s: trashed sentinel", who);
	if (b->size < MEMHDR + MEM_TAIL)
		Sys_Error ("%s: bad size", who);
#ifndef NDEBUG
	{
		int tail;
		memcpy (&tail, (const byte *) b + b->size - MEM_TAIL, sizeof (tail));
		if (tail != sentinel)
			Sys_Error ("%s: %s's tail was overwritten (an overrun of its %i bytes)", who, b->name[0] ? b->name : "a block",
				b->size - MEMHDR - MEM_TAIL);
	}
#endif
}

/*
===================
Mem_NewBlock -- a block of `size` caller's bytes (zeroed if `clear`), its header filled
===================
*/
static memblock_t *Mem_NewBlock (int size, const char *name, int sentinel, qboolean clear, const char *who)
{
	memblock_t	*b;
	size_t		total = (size_t) MEMHDR + (((size_t) size + 15) & ~(size_t) 15) + MEM_TAIL;

	if (total > 0x7fffffff)
		Sys_Error ("%s: %i bytes are too many", who, size);
	b = (memblock_t *) (clear || Mem_Guarded () ? Mem_Calloc (total) : VR_HeapMalloc (total));
	if (!b)
		Sys_Error ("%s: failed on %i bytes", who, size);
	if (!clear)
		memset (b, 0, sizeof (*b));
	b->size = (int) total;
	b->sentinel = sentinel;
	if (name)
		q_strlcpy (b->name, name, MEMNAME_LEN);
#ifndef NDEBUG
	memcpy ((byte *) b + total - MEM_TAIL, &sentinel, sizeof (sentinel));
#endif
	return b;
}

static void Mem_FreeBlock (memblock_t *b, int sentinel, const char *who)
{
	Mem_CheckBlock (b, sentinel, who);
	b->sentinel = FREED_SENTINEL;
	Mem_Release (b, (size_t) b->size);
}
