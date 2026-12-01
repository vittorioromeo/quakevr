// QVR: the temporary stack (zone.h, Temp_Alloc): a frame's short-lived lists.
// Moved as it was out of zone.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
===============================================================================

TEMPORARY STACK (QVR: zone.h, Temp_Alloc)

A frame's short-lived lists, once hunk temporaries (one heap block each since "nohunk": combat_48 went from 11 to 35
heap calls a frame): grow-only chunks, kept. A mark is the bytes below the top, counted across the chunks in order (a
chunk's base: the sizes of those before it); an allocation that doesn't fit the chunk in use goes to the next one (made,
or remade larger: none above the top is in use).
===============================================================================
*/

#define TEMP_CHUNKS			16
#define TEMP_CHUNK_MIN		(256 * 1024)	// the first chunk: SV_PushMove's lists for 8,192 edicts are 160 KiB
#define TEMP_CHUNK_MAX		(64 * 1024 * 1024)

typedef struct
{
	byte	*data;
	int		size;
	int		base;	// the marks it starts at
} tempchunk_t;

static tempchunk_t	temp_chunks[TEMP_CHUNKS];
static int			temp_count;		// chunks made
static int			temp_cur;		// the chunk in use
static int			temp_used;		// its bytes in use
static int			temp_peak;		// the most marks ever (hunk_print)

int Temp_Mark (void)
{
	return temp_count ? temp_chunks[temp_cur].base + temp_used : 0;
}

void *Temp_Alloc (size_t size)
{
	int		need, next, i;
	byte	*p;

	Zone_CheckThread ();
	if (size > TEMP_CHUNK_MAX)
		Sys_Error ("Temp_Alloc: %u bytes are too many", (unsigned) size);
	need = q_max ((int) ((size + 15) & ~(size_t) 15), 16);
	while (!temp_count || temp_used + need > temp_chunks[temp_cur].size)
	{
		next = temp_count ? temp_cur + 1 : 0;
		if (next < temp_count && temp_chunks[next].size < need)
		{
			for (i = next; i < temp_count; i++) // too small: it and those after it go (above the top: unused)
				VR_HeapFree (temp_chunks[i].data);
			temp_count = next;
		}
		if (next == temp_count)
		{
			tempchunk_t *c;
			if (temp_count == TEMP_CHUNKS)
				Sys_Error ("Temp_Alloc: more than %i chunks", TEMP_CHUNKS);
			c = &temp_chunks[temp_count];
			c->size = q_max (need, q_min (TEMP_CHUNK_MIN << q_min (next, 8), TEMP_CHUNK_MAX));
			c->base = next ? temp_chunks[next - 1].base + temp_chunks[next - 1].size : 0;
			if (c->base > 0x7fffffff - c->size)
				Sys_Error ("Temp_Alloc: more than 2 GiB");
			c->data = (byte *) VR_HeapMalloc ((size_t) c->size);
			if (!c->data)
				Sys_Error ("Temp_Alloc: failed on %i bytes", c->size);
			temp_count++;
		}
		temp_cur = next;
		temp_used = 0;
	}
	p = temp_chunks[temp_cur].data + temp_used;
	temp_used += need;
	if (Temp_Mark () > temp_peak)
		temp_peak = Temp_Mark ();
	return p;
}

void Temp_FreeToMark (int mark)
{
	int i;

	Zone_CheckThread ();
	if (mark < 0 || mark > Temp_Mark ())
		Sys_Error ("Temp_FreeToMark: bad mark %i (top %i)", mark, Temp_Mark ());
	for (i = 0; i < temp_count && mark > temp_chunks[i].base + temp_chunks[i].size; i++)
		;
	if (i == temp_count) // (none made: mark 0)
		return;
	temp_cur = i;
	temp_used = mark - temp_chunks[i].base;
}

void Temp_Usage (int *chunks, int *bytes, int *peak)
{
	int i;
	*chunks = temp_count;
	*bytes = 0;
	for (i = 0; i < temp_count; i++)
		*bytes += temp_chunks[i].size;
	*peak = temp_peak;
}
