// QVR: a pak's directory by name (COM_PackHash) and the file system probes.
// Moved as it was out of common.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

static int COM_FindFileRun (const char *filename, int *handle, FILE **file, unsigned int *path_id, qboolean *nowhere);

/*
QVR: a pak's directory by name. Every lookup used to strcmp each entry of every pak in the search path, and most of a
map load's are misses (the external textures, materials and normal maps probed): Arcane Dimensions' paks hold
thousands of entries, 170+ ms of a warm ad_tfuma load (profile 2026-10-16). Each name's first entry, as the scan found.
*/
static unsigned int COM_PackHash (const char *name)
{
	unsigned int h = 2166136261u; // FNV-1a
	for (; *name; name++)
		h = (h ^ (unsigned char) *name) * 16777619u;
	return h;
}

// QVR: the length of `name` without its extension (up to its last '.' after its last '/'), -1 if it has none
static int COM_StemLength (const char *name)
{
	const char *dot = strrchr (name, '.');
	if (!dot || strchr (dot, '/'))
		return -1;
	return (int) (dot - name);
}

static unsigned int COM_PackStemHash (const char *name, int length)
{
	unsigned int h = 2166136261u; // FNV-1a
	for (; length > 0; name++, length--)
		h = (h ^ (unsigned char) *name) * 16777619u;
	return h;
}

static void COM_PackIndex (pack_t *pack)
{
	unsigned int size = 16, slot;
	int i, j;
	while (size < 2u * (unsigned int) pack->numfiles)
		size <<= 1;
	pack->hash = (int *) calloc (size, sizeof (int));
	if (!pack->hash)
		Sys_Error ("COM_PackIndex: out of memory (%s)", pack->filename);
	pack->hashmask = size - 1;
	for (i = 0; i < pack->numfiles; i++)
	{
		for (slot = COM_PackHash (pack->files[i].name) & pack->hashmask; (j = pack->hash[slot]) != 0; slot = (slot + 1) & pack->hashmask)
			if (!strcmp (pack->files[j - 1].name, pack->files[i].name))
				break; // a later duplicate: the first one stays found
		if (!j)
			pack->hash[slot] = i + 1;
	}
	// QVR: the names without their extensions, for COM_StemNowhere (an image's five lookups, png to lmp, answered at once)
	pack->stemhash = (int *) calloc (size, sizeof (int));
	if (!pack->stemhash)
		Sys_Error ("COM_PackIndex: out of memory (%s)", pack->filename);
	for (i = 0; i < pack->numfiles; i++)
	{
		const char *name = pack->files[i].name;
		int length = COM_StemLength (name);
		if (length < 0)
			continue;
		for (slot = COM_PackStemHash (name, length) & pack->hashmask; (j = pack->stemhash[slot]) != 0; slot = (slot + 1) & pack->hashmask)
			if (COM_StemLength (pack->files[j - 1].name) == length && !strncmp (pack->files[j - 1].name, name, length))
				break; // (the stem's there already)
		if (!j)
			pack->stemhash[slot] = i + 1;
	}
}

// QVR: whether the pak has a file named `stem` + "." + an extension (exactly, as COM_PackFind's names)
static qboolean COM_PackHasStem (const pack_t *pack, const char *stem, int length)
{
	unsigned int slot;
	int j;
	for (slot = COM_PackStemHash (stem, length) & pack->hashmask; (j = pack->stemhash[slot]) != 0; slot = (slot + 1) & pack->hashmask)
		if (COM_StemLength (pack->files[j - 1].name) == length && !strncmp (pack->files[j - 1].name, stem, length))
			return true;
	return false;
}

/*
QVR: COM_StemNowhere -- true when no search path has a file named `stem` + "." + any extension: Image_LoadImage's lookups
of `stem`.png, .tga, .jpg, .pcx and .lmp would all miss, so it makes none (most of a load's lookups: 12900 misses of
2300 images on vrtesthall, 2026-10-30). False when it can't tell: outside the file system cache's windows (the loose
folders not listed: VR_FileCacheHas), an owned pack's name (VR_OwnedFile), or a name the paths can't be built for.
Every search path is asked, also those a lookup skips (VR_SkipSearchPath): a superset, so "nowhere" holds for each.
*/
qboolean COM_StemNowhere (const char *stem)
{
	searchpath_t *search;
	char netpath[MAX_OSPATH];
	int length = (int) strlen (stem);
	// (a file `stem`.png is a name whose part before its last '.' is `stem`, a '.' in the stem or not: progs/ogre.mdl_0)
	if (!VR_FileCacheWindow () || !q_strncasecmp (stem, "owned/", 6) || !q_strncasecmp (stem, "sound/owned/", 12) ||
		length + 5 >= MAX_QPATH)
		return false;
	for (search = com_searchpaths; search; search = search->next)
	{
		if (search->pack)
		{
			if (COM_PackHasStem (search->pack, stem, length))
				return false;
		}
		else
		{
			if ((size_t) q_snprintf (netpath, sizeof (netpath), "%s/%s", search->filename, stem) >= sizeof (netpath))
				return false;
			if (VR_FileCacheHasStem (netpath) != 0)
				return false;
		}
	}
	return true;
}

// The index of the pak's first entry named `name` (exactly, as strcmp), -1 if it has none.
static int COM_PackFind (const pack_t *pack, const char *name)
{
	unsigned int slot;
	int j;
	for (slot = COM_PackHash (name) & pack->hashmask; (j = pack->hash[slot]) != 0; slot = (slot + 1) & pack->hashmask)
		if (!strcmp (pack->files[j - 1].name, name))
			return j - 1;
	return -1;
}

// QVR (vr_modelwatch.cpp): the pak has a file named `name`.
qboolean COM_PackHasFile (const pack_t *pack, const char *name)
{
	return COM_PackFind (pack, name) >= 0;
}

// QVR: a loose folder asked for a file (outside the file system cache's windows): a zone of its own, so that a capture
// shows any lookup that reaches the disk during play (TRACY.md)
static int COM_ProbeFileType (const char *netpath)
{
	VR_TRACY_SCOPE("File system probe");
	VR_TracyText(netpath);
	return Sys_FileType (netpath);
}
