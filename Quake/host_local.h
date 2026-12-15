// QVR: synchronous, optional presentation on hosts with a local client.
#pragma once
#include "q_defs.h"

typedef struct
{
	int count;
	int (*current) (void);
	int (*selectSeat) (int);
	void (*menuOpened) (void);
	void (*forward) (void);
	void (*print) (const char *msg, qboolean safe);
	void (*link) (const char *addr, const char *msg);
} host_local_t;
const host_local_t *Host_LocalClient (void);
