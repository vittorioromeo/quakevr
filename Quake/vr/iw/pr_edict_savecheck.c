// QVR: pr_savedata_check: a snapshot for a save compared with the game it is of, and what it takes.
// Not compiled on its own: pr_edict.c includes it (Quake/vr/iw/README.md).

/*
QVR: pr_savedata_check: a snapshot is made as for a save, several times over, and nothing is written. Every edict is then
unpacked and compared with the live one: free or not, its alpha, every byte of its fields, its number as an entity value.
ED_Write reads nothing else, so the same bytes are the same text. The globals and the engine's strings too. Prints the
sizes, the times and "pr_savedata_check: N passed, M failed" (N: what was compared).
*/
static void SaveData_Check (const qcvm_t *vm)
{
	savedata_t *save = (savedata_t *) VR_HeapCalloc (1, sizeof (*save));
	double ms[5], begin;
	int i, live = 0, passed = 0, failed = 0;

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
		const edict_t *was = SaveData_LiveEdict (vm, i);
		const edict_t *kept = SaveData_UnpackEdict (save, i);
		qboolean same = !was->free == !kept->free && SAVE_NUM_FOR_EDICT (save, i * vm->edict_size) == i;
		if (same && !was->free)
			same = was->alpha == kept->alpha && !memcmp (&was->v, &kept->v, vm->progs->entityfields * 4);
		if (!same)
			Con_Printf ("pr_savedata_check: FAIL: edict %i differs\n", i);
		live += !was->free;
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

	Con_Printf ("pr_savedata_check: %i edicts (%i in use) of %i bytes, %.1f MB: kept in %.1f MB; made in %.2f ms, then %.2f %.2f %.2f %.2f\n",
		vm->num_edicts, live, vm->edict_size, (double) vm->num_edicts * vm->edict_size / 1048576.0, SaveData_Bytes (save) / 1048576.0,
		ms[0], ms[1], ms[2], ms[3], ms[4]);
	Con_Printf ("pr_savedata_check: %i passed, %i failed\n", passed, failed);
	SaveData_Clear (save);
	VR_HeapFree (save);
}
