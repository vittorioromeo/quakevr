/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

// filelist.c -- local content, downloads and completion lists.
#include "q_version.h"
#include "q_stdinc.h"
#include "q_limits.h"
#include "q_items.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "vr/vr_textedit.h"
#include "vr/vr_profile.h"
#include "host.h"
#include "host_local.h"
#include "filelist.h"
#include "download.h"
#include "vr/vr_alloccount.h"
#include "q_sdl.h"
#include "vr/vr_tracy.h"
#include "q_ctype.h"
// QVR: was json.h (the add-on list)
#include "miniz.h" // QVR: (a download's gzip)
#include "vr/vr_api_host.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_content.h"
#include "cvar_type.h"
#include <time.h>
#ifndef WITHOUT_CURL
#include "q_winsock.h" // (before curl.h, whose <winsock2.h> is all of <windows.h>; inet_pton, sockaddr_in6: Download_LocalHost)
#include <curl/curl.h>
#ifndef _WIN32
#include <arpa/inet.h>
#include <netinet/in.h>
#endif
#endif
#define MAX_URL	2048

//==============================================================================
//johnfitz -- extramaps management
//==============================================================================

/*
==================
FileList_AddWithData
==================
*/
static filelist_item_t *FileList_AddWithData (const char *name, const void *data, size_t datasize, filelist_item_t **list)
{
	filelist_item_t	*item,*cursor,*prev;

	// ignore duplicate
	for (item = *list; item; item = item->next)
		if (!q_strcasecmp (name, item->name))
			return item;

	item = (filelist_item_t *) VR_HeapMalloc (sizeof(filelist_item_t) + datasize); // QVR: was malloc (counted: vr_alloccount)
	if (!item)
		Sys_Error ("FileList_AddWithData: out of memory on %" SDL_PRIu64 " bytes (%s)", (uint64_t)(sizeof(filelist_item_t) + datasize), name);
	q_strlcpy (item->name, name, sizeof(item->name));
	if (datasize)
	{
		if (data)
			memcpy (item + 1, data, datasize);
		else
			memset (item + 1, 0, datasize);
	}

	// insert each entry in alphabetical order
	if (*list == NULL ||
	    q_strnaturalcmp (item->name, (*list)->name) < 0) //insert at front
	{
		item->next = *list;
		*list = item;
	}
	else //insert later
	{
		prev = *list;
		cursor = (*list)->next;
		while (cursor && (q_strnaturalcmp (item->name, cursor->name) > 0))
		{
			prev = cursor;
			cursor = cursor->next;
		}
		item->next = prev->next;
		prev->next = item;
	}

	return item;
}

/*
==================
FileList_Add
==================
*/
static void FileList_Add (const char *name, filelist_item_t **list)
{
	FileList_AddWithData (name, NULL, 0, list);
}

/*
==================
FileList_Clear
==================
*/
static void FileList_Clear (filelist_item_t **list)
{
	filelist_item_t *blah;

	while (*list)
	{
		blah = (*list)->next;
		VR_HeapFree (*list); // QVR: was free (counted)
		*list = blah;
	}
}

/*
==================
RightPad
==================
*/
static const char *RightPad (const char *str, size_t minlen, char c, char *buf, size_t capacity)
{
	size_t len = strlen (str);

	minlen = q_min (minlen, capacity - 1);
	if (len >= minlen)
		return str;

	memcpy (buf, str, len);
	for (; len < minlen; len++)
		buf[len] = c;
	buf[len] = '\0';

	return buf;
}

filelist_item_t *extralevels;
filelist_item_t **extralevels_sorted;
size_t maxlevelnamelen;
int extralevels_generation; // QVR: bumped whenever the list is cleared or rebuilt (a game/campaign switch)

typedef struct {
	SDL_Thread *thread;
	SDL_atomic_t cancel;
} map_parser_t;
static map_parser_t map_parser;

/*
==================
FileList_Print

Prints all items in list (containing substr, if any)
Note: types array contains singular/plural forms for the list type
==================
*/
static void FileList_Print (filelist_item_t *list, const char *types[2], const char *substr)
{
	char padded[1024];
	int				i;
	filelist_item_t	*item;
	const char		*desc;
	char			buf[256], buf2[256];
	char			padchar = QCHAR_COLORED ('.');
	size_t			ofsdesc = list == extralevels ? maxlevelnamelen + 2 : 0;

	if (substr && *substr)
	{
		for (item = list, i = 0; item; item = item->next)
		{
			if (list == extralevels && ExtraMaps_GetType (item) >= MAPTYPE_ID_START)
				continue;
			desc = ofsdesc ? ExtraMaps_GetMessage (item) : NULL;
			if (!desc)
				desc = "";
			if (q_strcasestr (item->name, substr) || q_strcasestr (desc, substr))
			{
				const char *tinted_name = COM_TintSubstring (item->name, substr, buf, sizeof (buf));
				const char *tinted_desc = COM_TintSubstring (desc, substr, buf2, sizeof (buf2));
				if (*desc)
					Con_SafePrintf ("   %s%c%s\n", RightPad (tinted_name, ofsdesc, padchar, padded, sizeof (padded)), padchar, tinted_desc);
				else
					Con_SafePrintf ("   %s\n", tinted_name);
				i++;
			}
		}

		if (i)
			Con_SafePrintf ("%i %s containing \"%s\"\n", i, types[i!=1], substr);
		else
			Con_SafePrintf ("no %s found containing \"%s\"\n", types[1], substr);
	}
	else
	{
		for (item = list, i = 0; item; item = item->next)
		{
			if (list == extralevels && ExtraMaps_GetType (item) >= MAPTYPE_ID_START)
				continue;
			desc = ofsdesc ? ExtraMaps_GetMessage (item) : NULL;
			if (desc && *desc)
				Con_SafePrintf ("   %s%c%s\n", RightPad (item->name, ofsdesc, padchar, padded, sizeof (padded)), padchar, desc);
			else
				Con_SafePrintf ("   %s\n", item->name);
			i++;
		}

		if (i)
			Con_SafePrintf ("%i %s\n", i, types[i!=1]);
		else
			Con_SafePrintf ("no %s found\n", types[1]);
	}
}

/*
==================
ExtraMaps_Categorize
==================
*/
static maptype_t ExtraMaps_Categorize (const char *name, const searchpath_t *source)
{
	size_t len = strlen (name);
	maptype_t base;
	qboolean is_start, is_end, is_dm;

	if (!source)
	{
		switch (name[0])
		{
		case 'd':
			if (name[1] == 'm')
				return MAPTYPE_ID_DM;
			break;
		case 's':
			if (!strcmp (name + 1, "tart"))
				return MAPTYPE_ID_START;
			break;
		case 'e':
			if (name[1] >= '1' && name[1] <= '4')
				return MAPTYPE_ID_EP1_LEVEL + (name[1] - '1');
			if (!strcmp (name + 1, "nd"))
				return MAPTYPE_ID_END;
			break;
		default:
			break;
		}
		return MAPTYPE_ID_LEVEL;
	}

	is_start = (len >= 5 && (!memcmp (name + len - 5, "start", 5) ||
		!memcmp (name, "start", 5) || !memcmp (name + len - 5, "intro", 5)));
	is_end = (len >= 3 && !memcmp (name + len - 3, "end", 3));
	while (len > 0 && (unsigned int)(name[len - 1] - '0') <= 9)
		len--;
	is_dm = (len >= 2 && !memcmp (name + len - 2, "dm", 2));

	if (source->path_id != com_searchpaths->path_id)
	{
		if (is_start)
			return MAPTYPE_CUSTOM_ID_START;
		if (is_end)
			return MAPTYPE_CUSTOM_ID_END;
		if (is_dm)
			return MAPTYPE_CUSTOM_ID_DM;
		return MAPTYPE_CUSTOM_ID_LEVEL;
	}

	base = *source->filename ? MAPTYPE_CUSTOM_MOD_START : MAPTYPE_MOD_START;
	if (is_start)
		return base + MAPTYPE_CUSTOM_MOD_START;
	if (is_end)
		return base + MAPTYPE_CUSTOM_MOD_END;
	if (is_dm)
		return base + MAPTYPE_CUSTOM_MOD_DM;
	return base + MAPTYPE_CUSTOM_MOD_LEVEL;
}

typedef struct levelinfo_s
{
	SDL_atomic_t	type;
	const char		*message;
} levelinfo_t;

/*
==================
ExtraMaps_GetInfo
==================
*/
static const levelinfo_t *ExtraMaps_GetInfo (const filelist_item_t *item)
{
	return (const levelinfo_t *) (item + 1);
}

/*
==================
ExtraMaps_GetType
==================
*/
maptype_t ExtraMaps_GetType (const filelist_item_t *item)
{
	const levelinfo_t *info = ExtraMaps_GetInfo (item);
	return SDL_AtomicGet ((SDL_atomic_t *) &info->type);
}

/*
==================
ExtraMaps_GetMessage
==================
*/
const char *ExtraMaps_GetMessage (const filelist_item_t *item)
{
	const levelinfo_t *info = ExtraMaps_GetInfo (item);
	return (const char *) SDL_AtomicGetPtr ((void **) &info->message);
}

/*
==================
ExtraMaps_IsStart
==================
*/
qboolean ExtraMaps_IsStart (maptype_t type)
{
	return
		type == MAPTYPE_CUSTOM_MOD_START ||
		type == MAPTYPE_MOD_START ||
		type == MAPTYPE_CUSTOM_ID_START ||
		type == MAPTYPE_ID_START
	;
}

/*
==================
ExtraMaps_Sort
==================
*/
static void ExtraMaps_Sort (void)
{
	int counts[MAPTYPE_COUNT];
	int i, sum;
	filelist_item_t *item;

	memset (counts, 0, sizeof (counts));
	for (item = extralevels; item; item = item->next)
		counts[ExtraMaps_GetType (item)]++;

	for (i = sum = 0; i < MAPTYPE_COUNT; i++)
	{
		int tmp = counts[i];
		counts[i] = sum;
		sum += tmp;
	}
	sum++; // NULL terminator

	extralevels_sorted = (filelist_item_t **) VR_HeapRealloc (extralevels_sorted, sizeof (*extralevels_sorted) * sum); // QVR: was realloc (counted)
	if (!extralevels_sorted)
		Sys_Error ("ExtraMaps_Sort: out of memory on %d items", sum);

	for (item = extralevels; item; item = item->next)
		extralevels_sorted[counts[ExtraMaps_GetType (item)]++] = item;
	extralevels_sorted[sum - 1] = NULL;
}

/*
==================
ExtraMaps_Add
==================
*/
static void ExtraMaps_Add (const char *name, const searchpath_t *source)
{
	levelinfo_t info;
	memset (&info, 0, sizeof (info));
	info.type.value = ExtraMaps_Categorize (name, source);
	FileList_AddWithData (name, &info, sizeof (info), &extralevels);
	maxlevelnamelen = q_max (maxlevelnamelen, strlen (name));
}

/*
==================
ExtraMaps_ParseDescriptions
==================
*/
static int ExtraMaps_ParseDescriptions (void *unused)
{
	char buf[1024];
	int i;

	for (i = 0; extralevels_sorted[i]; i++)
	{
		filelist_item_t	*item = extralevels_sorted[i];
		levelinfo_t		*extra = (levelinfo_t *) (item + 1);

		if (SDL_AtomicGet (&map_parser.cancel))
			return 1;

		if (!Mod_LoadMapDescription (buf, sizeof (buf), item->name))
			SDL_AtomicSet (&extra->type, MAPTYPE_BMODEL);
		SDL_AtomicSetPtr ((void **) &extra->message, buf[0] ? VR_HeapStrdup (buf) : ""); // QVR: was strdup (counted)
	}

	return 0;
}

/*
==================
ExtraMaps_WaitForParsingThread
==================
*/
static void ExtraMaps_WaitForParsingThread (void)
{
	if (map_parser.thread)
	{
		SDL_WaitThread (map_parser.thread, NULL);
		map_parser.thread = NULL;
		SDL_AtomicSet (&map_parser.cancel, 0);
	}
}

/*
==================
ExtraMaps_Init
==================
*/
void ExtraMaps_Init (void)
{
	char			mapname[32];
	char			ignorepakdir[32];
	searchpath_t	*search;
	pack_t			*pak;
	int				i;

	// we don't want to list the maps in id1 pakfiles,
	// because these are not "add-on" levels
	q_snprintf (ignorepakdir, sizeof(ignorepakdir), "/%s/", GAMENAME);

	for (search = com_searchpaths; search; search = search->next)
	{
		if (*search->filename) //directory
		{
			char		dir[MAX_OSPATH];
			findfile_t	*find;

			q_snprintf (dir, sizeof (dir), "%s/maps", search->filename);
			for (find = Sys_FindFirst (dir, "bsp"); find; find = Sys_FindNext (find))
			{
				if (find->attribs & FA_DIRECTORY)
					continue;
				COM_StripExtension (find->name, mapname, sizeof (mapname));
				ExtraMaps_Add (mapname, search);
			}
		}
		else //pakfile
		{
			qboolean isbase = (strstr(search->pack->filename, ignorepakdir) != NULL);
			for (i = 0, pak = search->pack; i < pak->numfiles; i++)
			{
				if (pak->files[i].filelen > 32*1024 &&				// don't list files under 32k (ammo boxes etc)
					!strncmp (pak->files[i].name, "maps/", 5) &&	// don't list files outside of maps/
					!strchr (pak->files[i].name + 5, '/') &&		// don't list files in subdirectories
					!strcmp (COM_FileGetExtension (pak->files[i].name), "bsp"))
				{
					COM_StripExtension (pak->files[i].name + 5, mapname, sizeof (mapname));
					ExtraMaps_Add (mapname, isbase ? NULL : search);
				}
			}
		}
	}

	ExtraMaps_Sort ();
	extralevels_generation++; // QVR

	SDL_AtomicSet (&map_parser.cancel, 0);
	map_parser.thread = SDL_CreateThread (ExtraMaps_ParseDescriptions, "Map parser", NULL);
}

/*
==================
ExtraMaps_Clear
==================
*/
void ExtraMaps_Clear (void)
{
	filelist_item_t *item;

	SDL_AtomicSet (&map_parser.cancel, 1);
	ExtraMaps_WaitForParsingThread ();

	maxlevelnamelen = 0;
	for (item = extralevels; item; item = item->next)
	{
		levelinfo_t *extra = (levelinfo_t *) (item + 1);
		if (extra->message && *extra->message)
		{
			VR_HeapFree ((void *)extra->message); // QVR: was free (counted)
			extra->message = NULL;
		}
	}

	FileList_Clear(&extralevels);
	// QVR BEGIN: the sorted view points at the freed items: empty until ExtraMaps_Init sorts the new ones; whoever kept items
	// from it (the Maps menu) sees the new generation and rebuilds.
	if (extralevels_sorted)
		extralevels_sorted[0] = NULL;
	extralevels_generation++;
	// QVR END
}

/*
==================
ExtraMaps_ShutDown
==================
*/
void ExtraMaps_ShutDown (void)
{
	ExtraMaps_Clear ();
}

/*
==================
Host_Maps_f
==================
*/
static void Host_Maps_f (void)
{
	const char *types[] = {"map", "maps"};
	FileList_Print (extralevels, types, Cmd_Argc () >= 2 ? Cmd_Argv (1) : NULL);
}

//==============================================================================
//johnfitz -- modlist management
//==============================================================================

// QVR: was the add-on server's address and the known mods' full names (nothing installs or lists from them)

#include "vr/iw/host_cmd_downloadfence.c" // QVR: download_t is in a header now (the VR map index downloads too); local and off-machine hosts refused (Download_LocalHost, -loopbackonly, B24) (moved out as it was)
#include "vr/iw/filelist_downloadgzip.c" // QVR: text asked for gzipped (download_t.gzip_max)

qboolean Download (const char *url, download_t *download) // QVR: was static (the VR map index's downloads)
{
#ifdef WITHOUT_CURL
	download->error = "download support disabled at compile time.";
	return false;
#else
	CURL				*curl;
	CURLM				*multi_handle;
	CURLMcode			mc;
	struct curl_slist	*header = NULL;
	int					i, still_running = 0;
	long				response_code = 0;
	dlgzip_t			*gzip = NULL; // QVR: (download->gzip_max)

	download->response = 0;
	download->error = NULL;

	// QVR BEGIN: (B24, tests) -loopbackonly: no download from off this machine
	if (COM_CheckParm ("-loopbackonly") && !Download_LoopbackURL (url)) // QVR: (B24, tests) net_main.c
	{
		download->error = "NET SAFETY: refused a download from off this machine (-loopbackonly)";
		return false;
	}
	// QVR END

	multi_handle = curl_multi_init ();
	if (!multi_handle)
	{
		download->error = "curl_multi_init failed";
		return false;
	}

	curl = curl_easy_init ();
	if (!curl)
	{
		download->error = "curl_easy_init failed";
		curl_multi_cleanup (multi_handle);
		return false;
	}

	curl_easy_setopt (curl, CURLOPT_URL, url);
	for (i = 0; i < download->num_headers; i++)
		header = curl_slist_append (header, download->headers[i]);
	// QVR BEGIN: text gzipped (filelist_downloadgzip.c)
	if (Download_WantsGzip (url, download) && (gzip = (dlgzip_t *) VR_HeapMalloc (sizeof (*gzip))) != NULL)
	{
		memset (gzip, 0, sizeof (*gzip));
		gzip->download = download;
		gzip->curl = curl;
		header = curl_slist_append (header, "Accept-Encoding: gzip");
	}
	// QVR END
	curl_easy_setopt (curl, CURLOPT_HTTPHEADER, header);
	curl_easy_setopt (curl, CURLOPT_WRITEFUNCTION, download->write_fn);
	curl_easy_setopt (curl, CURLOPT_WRITEDATA, download->write_data);
	// QVR BEGIN: the response's headers (vr/vr_slipseer.cpp's cache validators)
	if (download->header_fn) // QVR: the response's headers (vr/vr_slipseer.cpp's cache validators)
	{
		curl_easy_setopt (curl, CURLOPT_HEADERFUNCTION, download->header_fn);
		curl_easy_setopt (curl, CURLOPT_HEADERDATA, download->header_data);
	}
	if (gzip)
	{
		curl_easy_setopt (curl, CURLOPT_WRITEFUNCTION, Download_GzipWrite);
		curl_easy_setopt (curl, CURLOPT_WRITEDATA, gzip);
		curl_easy_setopt (curl, CURLOPT_HEADERFUNCTION, Download_GzipHeader);
		curl_easy_setopt (curl, CURLOPT_HEADERDATA, gzip);
	}
	// QVR END
	curl_easy_setopt (curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
	// QVR: was CURLOPT_ACCEPT_ENCODING "" (libcurl's own decoders: the vendored one has none; gzip_max instead)
	curl_easy_setopt (curl, CURLOPT_FOLLOWLOCATION, 1L);
	curl_easy_setopt (curl, CURLOPT_MAXREDIRS, 50L);
	// QVR BEGIN: a server that never answers, or a transfer that stalls, ends the download rather than holding its thread
	// (and its caller's one-job-at-a-time state) for good: 20 s to connect, under 1 byte/s for 30 s is a stall.
	curl_easy_setopt (curl, CURLOPT_CONNECTTIMEOUT, 20L);
	curl_easy_setopt (curl, CURLOPT_LOW_SPEED_LIMIT, 1L);
	curl_easy_setopt (curl, CURLOPT_LOW_SPEED_TIME, 30L);
	// QVR: a cancelled transfer whose host name is still being looked up (no network: the lookup can take many
	// seconds) lets the resolver's thread go instead of waiting for it, so quitting never waits on it either.
	curl_easy_setopt (curl, CURLOPT_QUICK_EXIT, 1L);
	download->refused_local = false;
	download->refused_offhost = false;
	if (COM_CheckParm ("-loopbackonly")) // QVR: (B24, tests) every connection checked (refuse_local's too)
	{
		curl_easy_setopt (curl, CURLOPT_OPENSOCKETFUNCTION, Download_OpenSocketLoopback);
		curl_easy_setopt (curl, CURLOPT_OPENSOCKETDATA, download);
	}
	else if (download->refuse_local) // QVR: no local address (Download_OpenSocket)
	{
		curl_easy_setopt (curl, CURLOPT_OPENSOCKETFUNCTION, Download_OpenSocket);
		curl_easy_setopt (curl, CURLOPT_OPENSOCKETDATA, download);
	}
	// QVR END
	//curl_easy_setopt (curl, CURLOPT_VERBOSE, 1L);

	mc = curl_multi_add_handle (multi_handle, curl);
	if (mc != CURLM_OK)
		goto done;

	do
	{
		mc = curl_multi_perform (multi_handle, &still_running);
		if (mc == CURLM_OK && still_running)
			mc = curl_multi_poll (multi_handle, NULL, 0, 1000, NULL);

		if (mc != CURLM_OK)
		{
			download->error = curl_multi_strerror (mc);
			break;
		}

		if (download->abort && SDL_AtomicGet (download->abort))
			break;
	} while (still_running);

	// QVR BEGIN: a cancelled transfer and the transfer's own failure said
	if (download->abort && SDL_AtomicGet (download->abort) && !download->error)
		download->error = "cancelled"; // QVR

	if (mc == CURLM_OK && !download->error)
	{
		// QVR: the transfer's own result (a timeout, a refused connection, a TLS failure: the multi API's calls all
		// succeed then, and the response code is 0).
		CURLMsg	*msg;
		int		left = 0;
		while ((msg = curl_multi_info_read (multi_handle, &left)) != NULL)
			if (msg->msg == CURLMSG_DONE && msg->easy_handle == curl && msg->data.result != CURLE_OK)
				download->error = curl_easy_strerror (msg->data.result);
	}
	// QVR END

	if (mc == CURLM_OK)
	{
		CURLcode code = curl_easy_getinfo (curl, CURLINFO_RESPONSE_CODE, &response_code);
		if (code != CURLE_OK)
			download->error = curl_easy_strerror (code);
		else
			download->response = response_code;
	}

	mc = curl_multi_remove_handle (multi_handle, curl);

done:
	if (mc != CURLM_OK && !download->error)
		download->error = curl_multi_strerror (mc);
	// QVR BEGIN: local and off-machine hosts refused (B24)
	if (gzip && (gzip->error || (!download->error && download->response == 200 && Download_GzipCutOff (gzip)))) // QVR
		download->error = gzip->error ? gzip->error : "the server's gzip data is cut off";
	if (download->refused_local && download->response != 200) // QVR
		download->error = "refused: the host is a local address";
	if (download->refused_offhost) // QVR: (B24)
		download->error = "NET SAFETY: refused a download's connection off this machine (-loopbackonly)";
	// QVR END

	if (header)
		curl_slist_free_all (header);
	curl_easy_cleanup (curl);
	curl_multi_cleanup (multi_handle);
	VR_HeapFree (gzip); // QVR

	return !download->error && !still_running && download->response == 200;
#endif
}

// QVR BEGIN: libcurl's global state kept across NET_Shutdown (its global inits are counted)
void Download_KeepGlobalState (void)
{
#ifndef WITHOUT_CURL
	// QVR: libcurl counts its global inits; the one NET_Shutdown undoes is then not the last, and a transfer that is
	// still running (curl's SSL backend, its sockets' winsock) keeps the state it reads until the process ends.
	curl_global_init (CURL_GLOBAL_DEFAULT);
#endif
}
// QVR END

// QVR: was each mod's details and the add-on server's list, downloaded at each start: nothing could install from it
// any more (no Mods screen since optfix). The mods found on disk: `game`'s completion, a save's mod (Modlist_IsInstalled).
filelist_item_t	*modlist;

static qboolean Modlist_Check (const char *modname, const char *base)
{
	const char	*assetdirs[] = {"maps", "progs", "gfx", "sound"};
	char		modpath[MAX_OSPATH];
	char		itempath[MAX_OSPATH];
	findfile_t	*find;
	size_t		i;

	q_snprintf (modpath, sizeof (modpath), "%s/%s", base, modname);

	q_snprintf (itempath, sizeof (itempath), "%s/pak0.pak", modpath);
	if (Sys_MatchFileCase (itempath)) // QVR: or PAK0.PAK
		return true;

	q_snprintf (itempath, sizeof (itempath), "%s/progs.dat", modpath);
	if (Sys_FileExists (itempath))
		return true;

	q_snprintf (itempath, sizeof (itempath), "%s/csprogs.dat", modpath);
	if (Sys_FileExists (itempath))
		return true;

	for (i = 0; i < countof (assetdirs); i++)
	{
		q_snprintf (itempath, sizeof (itempath), "%s/%s", modpath, assetdirs[i]);
		for (find = Sys_FindFirst (itempath, NULL); find; find = Sys_FindNext (find))
		{
			if (!strcmp (find->name, ".") || !strcmp (find->name, ".."))
				continue;
			Sys_FindClose (find);
			return true;
		}
	}

	return false;
}

static void Modlist_FindLocal (void)
{
	int			i;
	findfile_t	*find;

	for (i = 0; i < com_numbasedirs; i++)
	{
		for (find = Sys_FindFirst (com_basedirs[i], NULL); find; find = Sys_FindNext (find))
		{
			if (!(find->attribs & FA_DIRECTORY))
				continue;
			if (!strcmp (find->name, ".") || !strcmp (find->name, ".."))
				continue;
#ifndef _WIN32
			if (!q_strcasecmp (COM_FileGetExtension (find->name), "app")) // skip .app bundles on macOS
				continue;
#endif
			if (Modlist_Check (find->name, com_basedirs[i]))
			{
				COM_AddGameDirectory (find->name);
				FileList_Add (find->name, &modlist); // QVR: was Modlist_Add
				COM_ResetGameDirectories ("");
			}
		}
	}
}

void Modlist_Init (void)
{
	Modlist_FindLocal (); // QVR: was Modlist_FindOnline () before it
}

// QVR: was Modlist_ShutDown (its threads)

qboolean Modlist_IsInstalled (const char *game)
{
	filelist_item_t *item;
	for (item = modlist; item; item = item->next)
		if (q_strcasecmp (item->name, game) == 0) // QVR: was && its status (all are on disk)
			return true;
	return false;
}

//==============================================================================
//ericw -- demo list management
//==============================================================================

filelist_item_t	*demolist;

static void DemoList_Clear (void)
{
	FileList_Clear (&demolist);
}

void DemoList_Rebuild (void)
{
	DemoList_Clear ();
	DemoList_Init ();
}

// TODO: Factor out to a general-purpose file searching function
void DemoList_Init (void)
{
	char		demname[32];
	char		ignorepakdir[32];
	searchpath_t	*search;
	pack_t		*pak;
	int		i;

	// we don't want to list the demos in id1 pakfiles,
	// because these are not "add-on" demos
	q_snprintf (ignorepakdir, sizeof (ignorepakdir), "/%s/", GAMENAME);

	for (search = com_searchpaths; search; search = search->next)
	{
		if (*search->filename) //directory
		{
			findfile_t *find;
			for (find = Sys_FindFirst (search->filename, "dem"); find; find = Sys_FindNext (find))
			{
				if (find->attribs & FA_DIRECTORY)
					continue;
				COM_StripExtension (find->name, demname, sizeof (demname));
				FileList_Add (demname, &demolist);
			}
		}
		else //pakfile
		{
			if (!strstr(search->pack->filename, ignorepakdir))
			{ //don't list standard id demos
				for (i = 0, pak = search->pack; i < pak->numfiles; i++)
				{
					if (!strcmp (COM_FileGetExtension (pak->files[i].name), "dem"))
					{
						COM_StripExtension (pak->files[i].name, demname, sizeof (demname));
						FileList_Add (demname, &demolist);
					}
				}
			}
		}
	}
}

//==============================================================================
//save list management
//==============================================================================

filelist_item_t	*savelist;

static void SaveList_Clear (void)
{
	FileList_Clear (&savelist);
}

void SaveList_Rebuild (void)
{
	SaveList_Clear ();
	SaveList_Init ();
}

void SaveList_Init (void)
{
	char		dirname[MAX_OSPATH];
	char		savename[MAX_QPATH];
	findfile_t *find;

	for (find = Sys_FindFirst (com_gamedir, "sav"); find; find = Sys_FindNext (find))
	{
		if (find->attribs & FA_DIRECTORY)
			continue;
		COM_StripExtension (find->name, savename, sizeof (savename));
		FileList_Add (savename, &savelist);
	}

	if ((size_t) q_snprintf (dirname, sizeof (dirname), "%s/autosave", com_gamedir) < sizeof (dirname))
	{
		for (find = Sys_FindFirst (dirname, "sav"); find; find = Sys_FindNext (find))
		{
			char filename[MAX_QPATH];
			if (find->attribs & FA_DIRECTORY)
				continue;
			COM_StripExtension (find->name, filename, sizeof (filename));
			if ((size_t) q_snprintf (savename, sizeof (savename), "autosave/%s", filename) < sizeof (savename))
				FileList_Add (savename, &savelist);
		}
	}
}

//==============================================================================
//sky list management
//==============================================================================

filelist_item_t	*skylist;

static void SkyList_Clear (void)
{
	FileList_Clear (&skylist);
}

void SkyList_Rebuild (void)
{
	SkyList_Clear ();
	SkyList_Init ();
}

static qboolean SkyList_AddFile (const char *path)
{
	const char	prefix[] = "gfx/env/";
	const char	suffix[] = "up";
	const char	*ext;
	char		skyname[MAX_QPATH];
	size_t		len;

	// Check that the file is in the right directory
	// We need this for pak files, which are all passed to this function
	// without any kind of path filtering
	if (q_strncasecmp (path, prefix, sizeof (prefix) - 1) != 0)
		return false;
	path += sizeof (prefix) - 1;

	// Only accept TGA files
	ext = COM_FileGetExtension (path);
	if (q_strcasecmp (ext, "tga") != 0)
		return false;

	// Check that the image has the right suffix
	COM_StripExtension (path, skyname, sizeof (skyname));
	len = strlen (skyname);
	if (len < sizeof (suffix) - 1)
		return false;
	len -= sizeof (suffix) - 1;
	if (q_strcasecmp (skyname + len, suffix) != 0)
		return false;
	skyname[len] = '\0';

	// All ok, add skybox to the list
	FileList_Add (skyname, &skylist);

	return true;
}

static void SkyList_AddDirRec (const char *root, const char *relpath)
{
	findfile_t	*find;
	char		child[MAX_OSPATH];
	char		fullpath[MAX_OSPATH];

	q_snprintf (fullpath, sizeof (fullpath), "%s/%s", root, relpath);
	for (find = Sys_FindFirst (fullpath, NULL); find; find = Sys_FindNext (find))
	{
		q_snprintf (child, sizeof (child), "%s/%s", relpath, find->name);
		if (find->attribs & FA_DIRECTORY)
		{
			if (find->name[0] == '.')
				continue;
			SkyList_AddDirRec (root, child);
			continue;
		}
		SkyList_AddFile (child);
	}
}

void SkyList_Init (void)
{
	searchpath_t	*search;
	pack_t			*pak;
	int				i;

	for (search = com_searchpaths; search; search = search->next)
	{
		if (*search->filename) //directory
			SkyList_AddDirRec (search->filename, "gfx/env");
		else //pakfile
			for (i = 0, pak = search->pack; i < pak->numfiles; i++)
				SkyList_AddFile (pak->files[i].name);
	}
}

/*
==================
Host_Skies_f

list all potential skies
==================
*/
static void Host_Skies_f (void)
{
	const char *types[] = {"sky", "skies"};
	FileList_Print (skylist, types, Cmd_Argc () >= 2 ? Cmd_Argv (1) : NULL);
}

/*
==================
Host_Mods_f -- johnfitz

list all potential mod directories (contain either a pak file or a progs.dat)
==================
*/
static void Host_Mods_f (void)
{
	const char *types[] = {"mod", "mods"};
	FileList_Print (modlist, types, Cmd_Argc () >= 2 ? Cmd_Argv (1) : NULL);
}


void SaveList_Add (const char *name)
{
	FileList_Add (name, &savelist);
}

void FileList_RegisterCommands (void)
{
	Cmd_AddCommand ("maps", Host_Maps_f); //johnfitz
	Cmd_AddCommand ("mods", Host_Mods_f); //johnfitz
	Cmd_AddCommand ("games", Host_Mods_f); // as an alias to "mods" -- S.A. / QuakeSpasm
	Cmd_AddCommand ("skies", Host_Skies_f); //ericw
}
