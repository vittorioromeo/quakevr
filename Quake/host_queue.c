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
#include "q_stdinc.h"
#include "sys.h"
#include "q_sdl.h"
#include "mathlib.h"
#include "host.h"
#include "host_session.h"
#include "vr/vr_alloccount.h"
#include <string.h>
//==============================================================================
//
// Main thread APC queue
//
//==============================================================================

typedef struct asyncproc_s
{
	void				(*func) (void *param);
	void				*param;
} asyncproc_t;

typedef struct asyncqueue_s
{
	size_t				head;
	size_t				tail;
	size_t				capacity;
	qboolean			teardown;
	SDL_mutex			*mutex;
	SDL_cond			*notfull;
	asyncproc_t			*procs;
} asyncqueue_t;

static asyncqueue_t		async_queue;

void Host_QueueInit (void)
{
	asyncqueue_t *queue = &async_queue;
	size_t capacity = 1024;
	memset (queue, 0, sizeof (*queue));

	if (!capacity)
		capacity = 1024;
	else
		capacity = Q_nextPow2 (capacity);
	queue->capacity = capacity;
	capacity *= sizeof (queue->procs[0]);
	queue->procs = (asyncproc_t *) VR_HeapMalloc (capacity); // QVR: the counted heap (vr_alloc_sites)
	if (!queue->procs)
		Sys_Error ("AsyncQueue_Init: malloc failed on %" SDL_PRIu64 " bytes", (uint64_t) capacity);

	queue->mutex = SDL_CreateMutex ();
	if (!queue->mutex)
		Sys_Error ("AsyncQueue_Init: could not create mutex");

	queue->notfull = SDL_CreateCond ();
	if (!queue->notfull)
		Sys_Error ("AsyncQueue_Init: could not create condition variable");
}

static void AsyncQueue_Push (asyncqueue_t *queue, void (*func) (void *param), void *param)
{
	asyncproc_t *proc;

	if (!queue->mutex)
		return;
	SDL_LockMutex (queue->mutex);
	while (!queue->teardown && queue->tail - queue->head >= queue->capacity)
		SDL_CondWait (queue->notfull, queue->mutex);

	if (!queue->teardown)
	{
		proc = &queue->procs[(queue->tail++) & (queue->capacity - 1)];
		proc->func = func;
		proc->param = param;
	}

	SDL_UnlockMutex (queue->mutex);
}

void Host_QueueDrain (void)
{
	asyncqueue_t *queue = &async_queue;
	SDL_LockMutex (queue->mutex);
	while (queue->head != queue->tail)
	{
		asyncproc_t *proc = &queue->procs[(queue->head++) & (queue->capacity - 1)];
		proc->func (proc->param);
		SDL_CondSignal (queue->notfull);
	}
	SDL_UnlockMutex (queue->mutex);
}

void Host_QueueDestroy (void)
{
	asyncqueue_t *queue = &async_queue;
	if (!queue->mutex)
		return;

	SDL_LockMutex (queue->mutex);
	queue->teardown = true;
	SDL_UnlockMutex (queue->mutex);
	SDL_CondBroadcast (queue->notfull);

	Host_QueueDrain ();

	SDL_DestroyCond (queue->notfull);
	SDL_DestroyMutex (queue->mutex);
	memset (queue, 0, sizeof (*queue));
}

void Host_InvokeOnMainThread (void (*func) (void *param), void *param)
{
	AsyncQueue_Push (&async_queue, func, param);
}
