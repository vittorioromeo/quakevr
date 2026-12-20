// Process-lifetime host operations. Never retain a client or an edict here.
#pragma once
#include "host_local.h"
#include "q_debug_boxes.h"
#include "cvar_type.h"
#include <setjmp.h>
typedef struct
{
	const host_local_t *view;
	void (*unwind) (void);
	void (*shutdown) (qboolean crash);
	void (*clearMemory) (void);
	float *(*viewFrame) (int *index);
	debug_queries_t debug;
} host_session_t;

void Host_BindSession (host_session_t session);
const host_session_t *Host_Session (void);
extern double host_lastrealtime;
extern jmp_buf host_abortserver;
extern cvar_t sv_autoload;

void Host_QueueInit (void);
void Host_QueueDrain (void);
void Host_QueueDestroy (void);
