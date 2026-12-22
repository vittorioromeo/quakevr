// QVR: a save's edicts packed (SaveData_Fill, on the main thread) and unpacked one at a time (the save thread).
// Not compiled on its own: pr_edict.c includes it (Quake/vr/iw/README.md).
//
// An edict is about 18 KB, nearly all of it zero (780 bytes in use on average in ad_tears), and the whole block is 80 to
// 140 MB in a big map. So a snapshot keeps only what ED_Write reads: whether an edict is free, its alpha, and of its
// fields the blocks of SAVE_BLOCK bytes that aren't all zero, with a bit a block saying which those are. First every
// edict is scanned (which blocks, so how many in all), then the blocks are copied: the memory is made to measure.

#define SAVE_BLOCK	64	// bytes (16 fields): smaller ones pack a little tighter and take longer to scan

typedef struct savededict_s
{
	int			firstblock;	// in savedata_t.blocks; its others follow
	qboolean	free;		// (none kept)
	unsigned char alpha;
} savededict_t;

static const edict_t *SaveData_LiveEdict (const qcvm_t *vm, int num)
{
	return (const edict_t *) ((const byte *) vm->edicts + (size_t) num * vm->edict_size);
}

// The bits of an edict's blocks: savedata_t.maskwords of them.
static uint64_t *SaveData_Mask (const savedata_t *save, int num)
{
	return save->masks + (size_t) num * save->maskwords;
}

static qboolean SaveData_BlockUsed (const byte *block)
{
	uint64_t words[SAVE_BLOCK / sizeof (uint64_t)], any = 0;
	size_t i;
	memcpy (words, block, sizeof (words));
	for (i = 0; i < countof (words); i++)
		any |= words[i];
	return any != 0;
}

// Which blocks of an edict's fields are kept, as bits; how many.
static int SaveData_ScanFields (const byte *fields, int fieldbytes, uint64_t *mask)
{
	const int whole = fieldbytes / SAVE_BLOCK, rest = fieldbytes % SAVE_BLOCK;
	int i, blocks = 0;

	for (i = 0; i < whole; i++)
	{
		uint64_t used;
		__builtin_prefetch (fields + i * SAVE_BLOCK + 4096); // (a page ahead: a fifth less time on the PC)
		used = SaveData_BlockUsed (fields + i * SAVE_BLOCK);
		mask[i / 64] |= used << (i % 64);
		blocks += (int) used;
	}
	if (rest)
	{
		byte last[SAVE_BLOCK] = {0}; // (the next edict starts within it)
		memcpy (last, fields + whole * SAVE_BLOCK, rest);
		if (SaveData_BlockUsed (last))
		{
			mask[whole / 64] |= (uint64_t) 1 << (whole % 64);
			blocks++;
		}
	}
	return blocks;
}

// Room for `need` bytes in memory kept from save to save: made anew if it is too small, its content dropped.
static void *SaveData_Room (void *old, int *have, size_t need)
{
	if (need <= (size_t) *have)
		return old;
	VR_HeapFree (old);
	*have = (int) (need + need / 16);
	old = VR_HeapMalloc (*have);
	if (!old)
		Sys_Error ("SaveData_Fill: failed to allocate %d bytes", *have);
	return old;
}

// Before the snapshot's buffer is made: how many bytes the edicts' blocks take in it.
static size_t SaveData_ScanEdicts (savedata_t *save, const qcvm_t *vm)
{
	size_t masksize;
	int num, blocks = 0;

	save->num_edicts = vm->num_edicts;
	save->fieldbytes = vm->progs->entityfields * 4;
	save->maskwords = (save->fieldbytes + SAVE_BLOCK * 64 - 1) / (SAVE_BLOCK * 64);
	masksize = (size_t) save->num_edicts * save->maskwords * sizeof (*save->masks);
	save->masks = (uint64_t *) SaveData_Room (save->masks, &save->tablesize, masksize + save->num_edicts * sizeof (*save->edicts));
	save->edicts = (savededict_t *) ((byte *) save->masks + masksize);
	memset (save->masks, 0, masksize);

	for (num = 0; num < save->num_edicts; num++)
	{
		const edict_t *ed = SaveData_LiveEdict (vm, num);
		savededict_t *to = &save->edicts[num];
		to->firstblock = blocks;
		to->free = ed->free;
		to->alpha = ed->alpha;
		if (!ed->free)
			blocks += SaveData_ScanFields ((const byte *) &ed->v, save->fieldbytes, SaveData_Mask (save, num));
	}
	return (size_t) blocks * SAVE_BLOCK;
}

// An edict's kept blocks copied from its fields to the snapshot (pack) or back.
static void SaveData_CopyBlocks (const savedata_t *save, int num, byte *fields, qboolean pack)
{
	const uint64_t *mask = SaveData_Mask (save, num);
	byte *kept = save->blocks + (size_t) save->edicts[num].firstblock * SAVE_BLOCK;
	int word;

	for (word = 0; word < save->maskwords; word++)
	{
		uint64_t bits;
		for (bits = mask[word]; bits; bits &= bits - 1, kept += SAVE_BLOCK)
		{
			const int ofs = (word * 64 + __builtin_ctzll (bits)) * SAVE_BLOCK;
			const int len = q_min (SAVE_BLOCK, save->fieldbytes - ofs);
			if (pack)
				memcpy (kept, fields + ofs, len);
			else
				memcpy (fields + ofs, kept, len);
		}
	}
}

// The blocks copied to save->blocks (of the size SaveData_ScanEdicts gave).
static void SaveData_PackEdicts (savedata_t *save, const qcvm_t *vm)
{
	int num;
	for (num = 0; num < save->num_edicts; num++)
		SaveData_CopyBlocks (save, num, (byte *) &SaveData_LiveEdict (vm, num)->v, true);
}

// The snapshot's edict `num` as ED_Write reads it, in the room for one: valid until the next call.
edict_t *SaveData_UnpackEdict (savedata_t *save, int num)
{
	edict_t *ed = save->edict;

	ed->free = save->edicts[num].free;
	ed->alpha = save->edicts[num].alpha;
	memset (&ed->v, 0, save->fieldbytes);
	SaveData_CopyBlocks (save, num, (byte *) &ed->v, false);
	return ed;
}

void SaveData_Release (savedata_t *save)
{
	VR_HeapFree (save->buffer);
	VR_HeapFree (save->masks);
	save->buffer = NULL;
	save->masks = NULL;
	save->buffersize = save->tablesize = 0;
}

int SaveData_Bytes (const savedata_t *save)
{
	return save->buffersize + save->tablesize;
}
