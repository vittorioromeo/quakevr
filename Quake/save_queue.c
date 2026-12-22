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
// Single producer and one background writer. The producer waits before reusing
// its snapshot and publishes it only after the world is fully captured.
#include "q_sdl.h"
#include "sys.h"
#include "host.h"
#include "host_local.h"
#include "common.h"
#include "save_queue.h"
#include <string.h>

typedef struct
{
	SDL_Thread *thread;
	SDL_mutex *mutex;
	SDL_cond *changed;
	qboolean pending, stop;
	char path[MAX_OSPATH]; // the last submitted save (the main thread's alone)
	void (*writeSnapshot)(void);
	void (*idle)(void);
} save_queue_t;
static save_queue_t saves;

static int SaveQueue_Worker (void *unused)
{
	(void)unused;
	SDL_LockMutex (saves.mutex);
	for (;;)
	{
		while (!saves.pending && !saves.stop)
			SDL_CondWait (saves.changed, saves.mutex);
		if (saves.stop)
			break;
		SDL_UnlockMutex (saves.mutex);
		saves.writeSnapshot ();
		SDL_LockMutex (saves.mutex);
		saves.pending = false;
		SDL_CondBroadcast (saves.changed);
	}
	SDL_UnlockMutex (saves.mutex);
	return 0;
}

void SaveQueue_Init (void (*writeSnapshot)(void), void (*idle)(void))
{
	saves.writeSnapshot = writeSnapshot;
	saves.idle = idle;
	saves.mutex = SDL_CreateMutex ();
	saves.changed = SDL_CreateCond ();
	if (!saves.mutex || !saves.changed)
		Sys_Error ("Could not initialize the save queue: %s", SDL_GetError ());
	saves.thread = SDL_CreateThread (SaveQueue_Worker, "SaveThread", NULL);
	if (!saves.thread)
		Sys_Error ("Could not start the save thread: %s", SDL_GetError ());
}

void Host_WaitForSaveThread (void)
{
	if (!saves.thread)
		return;
	SDL_LockMutex (saves.mutex);
	while (saves.pending)
		SDL_CondWait (saves.changed, saves.mutex);
	SDL_UnlockMutex (saves.mutex);
}

qboolean Host_IsSaving (void)
{
	qboolean pending;
	if (!saves.thread)
		return false;
	SDL_LockMutex (saves.mutex);
	pending = saves.pending;
	SDL_UnlockMutex (saves.mutex);
	if (!pending)
		saves.idle ();
	return pending;
}

qboolean Host_IsSavingTo (const char *path)
{
	return Host_IsSaving () && !strcmp (saves.path, path);
}

void SaveQueue_Submit (const char *path)
{
	SDL_LockMutex (saves.mutex);
	q_strlcpy (saves.path, path, sizeof (saves.path));
	saves.pending = true;
	SDL_CondSignal (saves.changed);
	SDL_UnlockMutex (saves.mutex);
}

qboolean SaveQueue_Shutdown (void)
{
	if (!saves.thread)
		return false;
	Host_WaitForSaveThread ();
	SDL_LockMutex (saves.mutex);
	saves.stop = true;
	SDL_CondSignal (saves.changed);
	SDL_UnlockMutex (saves.mutex);
	SDL_WaitThread (saves.thread, NULL);
	SDL_DestroyCond (saves.changed);
	SDL_DestroyMutex (saves.mutex);
	memset (&saves, 0, sizeof (saves));
	return true;
}

/*
===============
Host_SeatsMaySave

QVR: splitscreen (docs/vr-port/SPLITSCREEN.md, phase 6; his answer, 2026-11-21): while more than one seat plays, a game
is saved as a network coop game is, by the level-start autosave alone (Host_CheckCoopAutosave's "autosave/coop~...").
===============
*/
qboolean Host_SeatsMaySave (const char *name)
{
	const host_local_t *local = Host_LocalClient ();
	return !local || local->seatsPlaying () <= 1 || !q_strncasecmp (name, "autosave/coop~", 14);
}
