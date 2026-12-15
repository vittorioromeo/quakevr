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
	void (*addCompletion) (const char *name, const char *partial, const char *type);
	void (*link) (const char *addr, const char *msg);
	qboolean (*writeConfig) (const char *name);
	void (*waitConfig) (int review);
	void (*clearPrints) (void);
	void (*clearBoxes) (void);
	void (*clearSky) (void);
	void (*clearSeats) (void);
	void (*endLoading) (void);
	void (*endGame) (qboolean error);
} host_local_t;

extern const host_local_t cl_host;
const host_local_t *Host_LocalClient (void);
