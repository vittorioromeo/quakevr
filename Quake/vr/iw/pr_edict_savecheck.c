// QVR: pr_savedata_check: a snapshot for a save compared with the game it is of, and what it takes.
// Not compiled on its own: pr_edict.c includes it (Quake/vr/iw/README.md).

/*
QVR: pr_savedata_check: a snapshot is made as for a save, several times over, and nothing is written. Every edict is then
unpacked and compared with the live one: free or not, its alpha, every byte of its fields, its number as an entity value.
ED_Write reads nothing else, so the same bytes are the same text. The globals and the engine's strings too. Then the same
for edicts made up (SaveData_CheckMadeUp). Prints the sizes, the times and "pr_savedata_check: N passed, M failed" (N: what
was compared).
*/
static qboolean SaveData_SameEdict (savedata_t *save, const qcvm_t *vm, int num)
{
	const edict_t *was = SaveData_LiveEdict (vm, num);
	const edict_t *kept = SaveData_UnpackEdict (save, num);
	if (!was->free != !kept->free || SAVE_NUM_FOR_EDICT (save, num * vm->edict_size) != num)
		return false;
	return was->free || (was->alpha == kept->alpha && !memcmp (&was->v, &kept->v, vm->progs->entityfields * 4));
}

// What a game's edicts may never show: nothing in use, everything, a free one full of leavings, and one word alone, the
// last of each block by turns (the fields' last block is a part of one: its last word is the fields' last). The blocks and
// the room for an edict end in bytes that must stay as they are. Returns how many failed of *count.
static int SaveData_CheckMadeUp (const qcvm_t *like, int *count)
{
	enum { EMPTY, FULL, LEAVINGS, WORDS, GUARD = 64 };
	const int words = like->progs->entityfields, blockwords = SAVE_BLOCK / 4;
	qcvm_t *vm = (qcvm_t *) VR_HeapCalloc (1, sizeof (*vm));
	savedata_t *save = (savedata_t *) VR_HeapCalloc (1, sizeof (*save));
	size_t blockbytes;
	int i, failed = 0;

	if (!vm || !save)
		Sys_Error ("pr_savedata_check: out of memory");
	vm->progs = like->progs;
	vm->edict_size = like->edict_size;
	vm->num_edicts = WORDS + (words + blockwords - 1) / blockwords;
	vm->edicts = (edict_t *) VR_HeapCalloc (vm->num_edicts, vm->edict_size);
	if (!vm->edicts)
		Sys_Error ("pr_savedata_check: out of memory");
	for (i = 0; i < vm->num_edicts; i++)
	{
		edict_t *ed = (edict_t *) SaveData_LiveEdict (vm, i);
		if (i == FULL || i == LEAVINGS)
			memset (&ed->v, 0xff, words * 4);
		else if (i >= WORDS)
			((int *) &ed->v)[q_min ((i - WORDS + 1) * blockwords, words) - 1] = i;
		ed->free = i == LEAVINGS;
		ed->alpha = (unsigned char) i;
	}

	blockbytes = SaveData_ScanEdicts (save, vm);
	save->buffer = save->blocks = (byte *) VR_HeapMalloc (blockbytes + GUARD);
	save->edict = (edict_t *) VR_HeapMalloc (vm->edict_size + GUARD);
	if (!save->buffer || !save->edict)
		Sys_Error ("pr_savedata_check: out of memory");
	memset (save->blocks + blockbytes, 0x5a, GUARD);
	memset (save->edict, 0x5a, vm->edict_size + GUARD);
	SaveData_PackEdicts (save, vm);

	for (i = 0; i < vm->num_edicts; i++)
		if (!SaveData_SameEdict (save, vm, i))
		{
			Con_Printf ("pr_savedata_check: FAIL: made up edict %i differs\n", i);
			failed++;
		}
	for (i = 0; i < GUARD; i++)
		if (save->blocks[blockbytes + i] != 0x5a || ((byte *) save->edict)[vm->edict_size + i] != 0x5a)
			break;
	// (a block for each word alone, and the full one's)
	if (i < GUARD || blockbytes != (size_t) (vm->num_edicts - WORDS) * 2 * SAVE_BLOCK)
	{
		Con_Printf ("pr_savedata_check: FAIL: made up edicts: %i bytes of blocks, or written past their end\n", (int) blockbytes);
		failed++;
	}
	*count = vm->num_edicts + 1;

	VR_HeapFree (save->edict);
	SaveData_Clear (save);
	VR_HeapFree (save);
	VR_HeapFree (vm->edicts);
	VR_HeapFree (vm);
	return failed;
}

static void SaveData_Check (const qcvm_t *vm)
{
	savedata_t *save = (savedata_t *) VR_HeapCalloc (1, sizeof (*save));
	double ms[5], begin;
	int i, live = 0, passed = 0, failed = 0, madeup;

	if (!save)
		Sys_Error ("pr_savedata_check: out of memory");
	Host_WaitForSaveThread (); // (the lines a save writes are the last fill's)
	for (i = 0; i < (int) countof (ms); i++)
	{
		begin = Sys_DoubleTime ();
		SaveData_Fill (save);
		ms[i] = (Sys_DoubleTime () - begin) * 1000.0;
	}

	for (i = 0; i < vm->num_edicts; i++)
	{
		const qboolean same = SaveData_SameEdict (save, vm, i);
		if (!same)
			Con_Printf ("pr_savedata_check: FAIL: edict %i differs\n", i);
		live += !SaveData_LiveEdict (vm, i)->free;
		passed += same;
		failed += !same;
	}
	for (i = 0; i < QCVM_PRIVATE (vm)->numknownstrings; i++)
	{
		const char *was = SaveData_KnownString (i, false), *kept = save->knownstrings[i];
		const qboolean same = was && kept ? !strcmp (was, kept) : was == kept;
		if (!same)
			Con_Printf ("pr_savedata_check: FAIL: engine string %i differs\n", i);
		passed += same;
		failed += !same;
	}
	i = !memcmp (save->globals, vm->globals, vm->progs->numglobals * sizeof (*vm->globals));
	passed += i;
	failed += !i;
	i = SaveData_CheckMadeUp (vm, &madeup);
	passed += madeup - i;
	failed += i;

	Con_Printf ("pr_savedata_check: %i edicts (%i in use) of %i bytes, %.1f MB: kept in %.1f MB; made in %.2f ms, then %.2f %.2f %.2f %.2f\n",
		vm->num_edicts, live, vm->edict_size, (double) vm->num_edicts * vm->edict_size / 1048576.0, SaveData_Bytes (save) / 1048576.0,
		ms[0], ms[1], ms[2], ms[3], ms[4]);
	Con_Printf ("pr_savedata_check: %i passed, %i failed\n", passed, failed);
	SaveData_Clear (save);
	VR_HeapFree (save);
}
