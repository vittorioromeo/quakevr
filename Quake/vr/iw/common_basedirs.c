// QVR: the base directories found beside the exe and the game folder's root (COM_AddExeBaseDir...).
// Moved as it was out of common.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
=================
COM_AddExeBaseDir

QVR: started without -basedir (QuakeVR.bat, ironwail.exe itself, a launcher's or Steam's entry for it: not the
installer's shortcuts, which pass "-basedir <Quake> -basedir <Quake VR>"), Quake is found as Ironwail finds it (the
current folder, Steam, GOG, Epic) and the exe's own folder, an install's, was no base dir: the quakevr searched was
another one (VR_GameDirectoryRoot: the last base dir that has one), a leftover in the Quake folder (a source build's link
or copy, an old zip install: its progs.dat ran with this engine) or in Ironwail's Saved Games folder (no progs.dat: id's
ran, Quake VR's gameplay off, guns only props). The exe's folder, when its quakevr has the game code, is added as the
last base dir: its quakevr is the one searched, and its config the one saved.
=================
*/
qboolean COM_SamePath (const char *a, const char *b) // QVR: also Cmd_Exec_f, vr_input.cpp
{
	for (;; ++a, ++b)
	{
		while (Sys_IsPathSep (a[0]) && (Sys_IsPathSep (a[1]) || !a[1]))
			++a; // (repeated and trailing separators)
		while (Sys_IsPathSep (b[0]) && (Sys_IsPathSep (b[1]) || !b[1]))
			++b;
		if (!*a || !*b)
			return !*a && !*b;
		if (Sys_IsPathSep (*a) ? !Sys_IsPathSep (*b) : q_tolower (*a) != q_tolower (*b))
			return false;
	}
}

// A base dir's quakevr folder has Quake VR's game: its progs.dat (the interpreter build's, or an older install's), its
// data folder's weapons.txt (every build ships it; the C++ build's game code is in the engine, no progs.dat), or a
// pak0.pak (or PAK0.PAK). Not a folder with only a config and saves (Ironwail's Saved Games user dir).
qboolean COM_HasVRGameData (const char *base) // QVR: also vr_gamedir.cpp
{
	char path[MAX_OSPATH];
	if (Sys_FileType (va ("%s/quakevr/progs.dat", base)) == FS_ENT_FILE ||
		Sys_FileType (va ("%s/quakevr/data/weapons.txt", base)) == FS_ENT_FILE)
		return true;
	q_snprintf (path, sizeof (path), "%s/quakevr/pak0.pak", base);
	return Sys_MatchFileCase (path);
}

static void COM_AddExeBaseDir (void)
{
	int i;
	const char *dir = host_parms->exedir;
	if (COM_CheckParm ("-basedir") || !dir || !*dir)
		return;
	if (!COM_HasVRGameData (dir))
		return;
	for (i = 0; i < com_numbasedirs; i++)
		if (COM_SamePath (com_basedirs[i], dir))
			return;
	COM_AddBaseDir (dir);
	Con_Printf ("VR: no -basedir: the exe's own folder added as the last base dir (its quakevr): %s\n", dir);
}

/*
=================
COM_AddVRGameArg

QVR: Quake VR's own game folder (quakevr: its game code, its data folder's txt files, models, sounds) is mandatory. A start without
"-game quakevr" (ironwail.exe double-clicked, a player's own shortcut, a launcher's entry: id1 alone, every weapon's,
prop's and monster's value 0, "tinyworld" in ROUND26) gets it, where the shipped launches put it: after the campaign
folders given (-game hipnotic/rogue/ad/mg1...: Quake VR's campaigns, mounted by quakevr: "-game ad -game quakevr" as
the Quest's), before the first other mod's ("-game quakevr -game <mod>": the mod over Quake VR, QuakeVR.bat's). No base
dir with Quake VR's game data (a broken install): none added, and the player told (VR_NoteGameDataMissing).
=================
*/
// Where "quakevr" goes in a list of game folders (the -game arguments in order; a game command's, the Mods menu's,
// COM_WithVRGame): after the campaign folders leading it (id1, hipnotic, rogue, ad...), before the first other mod's.
// -1: quakevr is in it already.
static int COM_VRGameInsertAt (const char **games, int count)
{
	int i, at = -1;
	for (i = 0; i < count; i++)
	{
		if (!q_strcasecmp (games[i], "quakevr"))
			return -1;
		if (at < 0 && !VR_IsCampaignDirectory (games[i]))
			at = i;
	}
	return at < 0 ? count : at;
}

static void COM_AddVRGameArg (void)
{
	const char *games[MAX_NUM_ARGVS];
	int argat[MAX_NUM_ARGVS];
	int i, n = 0, at, found;
	char lookedin[1024];
	for (i = 1; i < com_argc - 1; i++)
	{
		if (q_strcasecmp (com_argv[i], "-game"))
			continue;
		argat[n] = i;
		games[n++] = com_argv[++i];
	}
	at = COM_VRGameInsertAt (games, n);
	if (at < 0)
		return; // (Setup's shortcut, QuakeVR.bat, Steam's, the Quest's, the tests')
	at = at < n ? argat[at] : com_argc;
	*lookedin = 0;
	for (i = 0; i < com_numbasedirs; i++)
	{
		if (COM_HasVRGameData (com_basedirs[i]))
			break;
		if (*lookedin)
			q_strlcat (lookedin, "; ", sizeof (lookedin));
		q_strlcat (lookedin, com_basedirs[i], sizeof (lookedin));
	}
	if (i == com_numbasedirs)
	{
		// The folder named to the player: where Quake VR should be: the last -basedir given (Setup's shortcut's
		// second, its install folder), else the exe's (a zip's, Setup's), not a base dir (it had no quakevr).
		const char *where = host_parms->exedir && *host_parms->exedir ? host_parms->exedir : com_basedirs[0];
		for (i = 1; i < com_argc - 1; i++)
			if (!q_strcasecmp (com_argv[i], "-basedir"))
				where = com_argv[i + 1];
		Con_Warning ("VR: Quake VR's game data wasn't found: no quakevr folder with its game code in %s%s%s. Reinstall "
			"with QuakeVR-Setup or start from its shortcut (a zip install: QuakeVR.bat, or ironwail.exe in the folder "
			"that has quakevr).\n", lookedin, COM_CheckParm ("-basedir") ? "" : ", nor in the exe's folder ",
			COM_CheckParm ("-basedir") ? "" : where);
		VR_NoteGameDataMissing (where);
		return;
	}
	if (com_argc + 2 > MAX_NUM_ARGVS)
	{
		Con_Warning ("VR: the command line is too long to add \"-game quakevr\": Quake VR's game folder not mounted\n");
		return;
	}
	found = i;
	for (i = com_argc; i >= at; i--) // (argvdummy, at com_argv[com_argc], moved too)
		com_argv[i + 2] = com_argv[i];
	com_argv[at] = "-game";
	com_argv[at + 1] = "quakevr";
	com_argc += 2;
	Con_Printf ("VR: no \"-game quakevr\" on the command line: Quake VR's game folder added%s (%s/quakevr)\n",
		at + 2 < com_argc ? ", under the mod given" : "", com_basedirs[found]);
}

// A game switch's folders ("id1;<mod>": the game command's, the Mods menu's, a save's) with quakevr where
// COM_AddVRGameArg puts it ("id1;quakevr;<mod>", campaign folders under it): the mod over Quake VR, not id1's game
// code alone. False: unchanged (quakevr in it, or no base dir has Quake VR's game data: a broken install).
static qboolean COM_WithVRGame (const char *paths, char *out, size_t size)
{
	const char *games[64];
	char copy[1024];
	char *p;
	int i, n = 0, at;
	for (i = 0; i < com_numbasedirs && !COM_HasVRGameData (com_basedirs[i]); i++)
		;
	if (i == com_numbasedirs)
		return false;
	q_strlcpy (copy, paths, sizeof (copy));
	for (p = copy; p && *p && n < (int) countof (games); )
	{
		games[n++] = p;
		p = strchr (p, ';');
		if (p)
			*p++ = 0;
	}
	at = COM_VRGameInsertAt (games, n);
	if (at < 0)
		return false;
	*out = 0;
	for (i = 0; i <= n; i++)
	{
		const char *g = i == at ? "quakevr" : games[i < at ? i : i - 1];
		if (*out)
			q_strlcat (out, ";", size);
		q_strlcat (out, g, size);
	}
	return true;
}

/*
=================
COM_RecordedQuakeDir, COM_SetRecordedBaseDir

QVR: started without -basedir (QuakeVR.bat, ironwail.exe itself, Steam's entry for it): the Quake folder the player chose
in Setup, from its record beside the exe (install.json's QuakeDir), before the engine's own search. No record (a zip), a
broken one, or a folder that has no Quake any more: the search, as before. -preforiginal and -prefremaster choose
between a store's two versions: the search too.
=================
*/
static qboolean COM_RecordedQuakeDir (const char *exedir, char *out, size_t size)
{
	char path[MAX_OSPATH];
	const char *dir;
	char *text;
	json_t *json;

	*out = '\0';
	if (!exedir || !*exedir || (size_t) q_snprintf (path, sizeof (path), "%s/install.json", exedir) >= sizeof (path))
		return false;
	if (Sys_FileType (path) != FS_ENT_FILE)
		return false;
	text = (char *) COM_LoadMallocFile_TextMode_OSPath (path, NULL);
	if (!text)
		return false;
	json = JSON_Parse (text);
	VR_HeapFree (text);
	if (!json)
	{
		Con_Printf ("VR: Setup's record can't be read: %s\n", path);
		return false;
	}
	dir = JSON_FindString (json->root, "QuakeDir");
	if (dir && q_strlcpy (out, dir, size) >= size)
		*out = '\0';
	JSON_Free (json);
	return *out != '\0';
}

static qboolean COM_SetRecordedBaseDir (void)
{
	const char *const flavorargs[] = {"-preforiginal", "-original", "-prefremaster", "-remaster", "-remastered"};
	char dir[MAX_OSPATH];
	size_t i;
	for (i = 0; i < Q_COUNTOF (flavorargs); i++)
		if (COM_CheckParm (flavorargs[i]))
			return false;
	if (!COM_RecordedQuakeDir (host_parms->exedir, dir, sizeof (dir)))
		return false;
	if (!COM_SetBaseDir (dir))
	{
		Con_Printf ("VR: the Quake folder Setup recorded has no Quake now: %s\n", dir);
		return false;
	}
	Con_Printf ("VR: the Quake folder is Setup's: %s\n", dir);
	return true;
}

// vr_basedir_record <folder>: what a start of an exe in that folder would take from Setup's record (tests).
static void COM_BaseDirRecord_f (void)
{
	char dir[MAX_OSPATH];
	char pak[MAX_OSPATH];
	if (Cmd_Argc () != 2)
	{
		Con_Printf ("vr_basedir_record <folder>: the Quake folder in Setup's record (install.json) there\n");
		return;
	}
	if (!COM_RecordedQuakeDir (Cmd_Argv (1), dir, sizeof (dir)))
	{
		Con_Printf ("basedir record: none, the search\n");
		return;
	}
	q_snprintf (pak, sizeof (pak), "%s/" GAMENAME "/pak0.pak", dir);
	Con_Printf ("basedir record: %s\n", Sys_MatchFileCase (pak) ? dir : "no Quake there, the search");
}
